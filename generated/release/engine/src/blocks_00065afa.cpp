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
__attribute__((noinline)) void fn_00465afa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 00465afa MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 00465afd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x465affu; recomp_jump(c, 0x465b19u); return; }  /* 00465aff JE 0x465b19 */
    c->eip = 0x465affu; recomp_jump(c, 0x465b01u); return;
}
__attribute__((noinline)) void fn_00465b01(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00465b01 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 00465b04 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(c->r[0]);  /* 00465b07 MOV EDX,dword ptr [EAX] */
    {   /* 00465b09 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 00465b0a MOV dword ptr [ECX],EDX */
    {   /* 00465b0c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465b11u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x465b0cu; recomp_jump(c, 0x465b11u); return;
}
__attribute__((noinline)) void fn_00465b11(X86 *RECOMP_CTX c) {
    {   /* 00465b11 ADD ESP,0x4 */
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
    {   /* 00465b14 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00465b15 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00465b16 RET 0x4 */
}
__attribute__((noinline)) void fn_00465b19(X86 *RECOMP_CTX c) {
    {   /* 00465b19 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[1], (uint32_t)(0x0u));  /* 00465b1a MOV dword ptr [ECX],0x0 */
    {   /* 00465b20 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00465b21 RET 0x4 */
}
__attribute__((noinline)) void fn_00465b24(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 00465b24 MOV EAX,dword ptr [EDX + 0x4] */
    {   /* 00465b27 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x465b29u; recomp_jump(c, 0x465b43u); return; }  /* 00465b29 JE 0x465b43 */
    c->eip = 0x465b29u; recomp_jump(c, 0x465b2bu); return;
}
__attribute__((noinline)) void fn_00465b2b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00465b2b MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 00465b2e MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32(c->r[0]);  /* 00465b31 MOV ECX,dword ptr [EAX] */
    {   /* 00465b33 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 00465b34 MOV dword ptr [EDX],ECX */
    {   /* 00465b36 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465b3bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x465b36u; recomp_jump(c, 0x465b3bu); return;
}
__attribute__((noinline)) void fn_00465b3b(X86 *RECOMP_CTX c) {
    {   /* 00465b3b ADD ESP,0x4 */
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
    {   /* 00465b3e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00465b3f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00465b40 RET 0x4 */
}
__attribute__((noinline)) void fn_00465b43(X86 *RECOMP_CTX c) {
    {   /* 00465b43 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[2], (uint32_t)(0x0u));  /* 00465b44 MOV dword ptr [EDX],0x0 */
    {   /* 00465b4a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00465b4b RET 0x4 */
}
__attribute__((noinline)) void fn_00465b4e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00465b4e MOV ECX,ESI */
    {   /* 00465b50 CALL 0x44a7a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465b55u);
        recomp_call(c, 0x44a7a0u);
    }
    c->eip = 0x465b50u; recomp_jump(c, 0x465b55u); return;
}
__attribute__((noinline)) void fn_00465b55(X86 *RECOMP_CTX c) {
    {   /* 00465b55 ADD EDI,0x10 */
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
    {   /* 00465b58 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x465b5au; recomp_jump(c, 0x465b70u); return; }  /* 00465b5a JE 0x465b70 */
    c->eip = 0x465b5au; recomp_jump(c, 0x465b5cu); return;
}
__attribute__((noinline)) void fn_00465b5c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00465b5c MOV ECX,EDI */
    {   /* 00465b5e CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x465b63u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x465b5eu; recomp_jump(c, 0x465b63u); return;
}
__attribute__((noinline)) void fn_00465b63(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00465b63 MOV ECX,EDI */
    {   /* 00465b65 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465b66 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x465b6bu);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x465b66u; recomp_jump(c, 0x465b6bu); return;
}
__attribute__((noinline)) void fn_00465b6b(X86 *RECOMP_CTX c) {
    {   /* 00465b6b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00465b6c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00465b6d RET 0x4 */
}
__attribute__((noinline)) void fn_00465b70(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 00465b70 MOV EAX,EDI */
    {   /* 00465b72 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00465b74 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x465b76u; recomp_jump(c, 0x465b63u); return; }  /* 00465b76 JE 0x465b63 */
    c->eip = 0x465b76u; recomp_jump(c, 0x465b78u); return;
}
__attribute__((noinline)) void fn_00465b78(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00465b78 MOV EDX,dword ptr [EAX] */
    {   /* 00465b7a TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x465b7cu; recomp_jump(c, 0x465b84u); return; }  /* 00465b7c JE 0x465b84 */
    c->eip = 0x465b7cu; recomp_jump(c, 0x465b7eu); return;
}
__attribute__((noinline)) void fn_00465b7e(X86 *RECOMP_CTX c) {
    {   /* 00465b7e CMP EDX,ESI */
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
    c->r[1] = c->r[0];  /* 00465b80 MOV ECX,EAX */
    if (c->eflags_zf) { c->eip = 0x465b82u; recomp_jump(c, 0x465b6bu); return; }  /* 00465b82 JE 0x465b6b */
    c->eip = 0x465b82u; recomp_jump(c, 0x465b84u); return;
}
__attribute__((noinline)) void fn_00465b84(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00465b84 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 00465b87 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x465b89u; recomp_jump(c, 0x465b78u); return; }  /* 00465b89 JNE 0x465b78 */
    c->eip = 0x465b89u; recomp_jump(c, 0x465b8bu); return;
}
__attribute__((noinline)) void fn_00465b8b(X86 *RECOMP_CTX c) {
    {   /* 00465b8b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x465b8du; recomp_jump(c, 0x465b63u); return; }  /* 00465b8d JE 0x465b63 */
    c->eip = 0x465b8du; recomp_jump(c, 0x465b8fu); return;
}
__attribute__((noinline)) void fn_00465b8f(X86 *RECOMP_CTX c) {
    {   /* 00465b8f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465b90 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x465b95u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x465b90u; recomp_jump(c, 0x465b95u); return;
}
__attribute__((noinline)) void fn_00465b95(X86 *RECOMP_CTX c) {
    {   /* 00465b95 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00465b96 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00465b97 RET 0x4 */
}
__attribute__((noinline)) void fn_00465ba0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00465ba0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00465ba4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465ba6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465ba8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465ba9 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465baeu);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x465ba9u; recomp_jump(c, 0x465baeu); return;
}
__attribute__((noinline)) void fn_00465bae(X86 *RECOMP_CTX c) {
    {   /* 00465bae ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00465bb1 RET */
}
__attribute__((noinline)) void fn_00465bc0(X86 *RECOMP_CTX c) {
    c->eip = 0x465bc0u; recomp_jump(c, 0x4650e0u); return;  /* 00465bc0 JMP 0x4650e0 */
}
__attribute__((noinline)) void fn_00465bd0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 00465bd0 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 00465bd4 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 00465bd6 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 00465bda PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465bdb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465bdc CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465be1u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x465bdcu; recomp_jump(c, 0x465be1u); return;
}
__attribute__((noinline)) void fn_00465be1(X86 *RECOMP_CTX c) {
    {   /* 00465be1 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00465be4 RET */
}
__attribute__((noinline)) void fn_00465bf0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 00465bf0 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 00465bf4 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 00465bf6 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 00465bfa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465bfb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465bfc CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465c01u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x465bfcu; recomp_jump(c, 0x465c01u); return;
}
__attribute__((noinline)) void fn_00465c01(X86 *RECOMP_CTX c) {
    {   /* 00465c01 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00465c04 RET */
}
__attribute__((noinline)) void fn_00465c30(X86 *RECOMP_CTX c) {
    {   /* 00465c30 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465c32 PUSH 0x9773e8 */
        uint32_t v_ = 0x9773e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00465c37 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00465c3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00465c3e MOV dword ptr FS:[0x0],ESP */
    {   /* 00465c45 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465c46 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00465c47 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 00465c49 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0x9f79a8u));  /* 00465c4d MOV dword ptr [ESI],0x9f79a8 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00465c53 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 00465c5b CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465c60u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x465c5bu; recomp_jump(c, 0x465c60u); return;
}
__attribute__((noinline)) void fn_00465c60(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00465c60 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 00465c62 MOV dword ptr [ESP + 0x10],0xffffffff */
    wr32(c->r[6], (uint32_t)(0x9f7988u));  /* 00465c6a MOV dword ptr [ESI],0x9f7988 */
    {   /* 00465c70 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465c75u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x465c70u; recomp_jump(c, 0x465c75u); return;
}
__attribute__((noinline)) void fn_00465c75(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00465c75 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00465c78 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465c79 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465c7eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x465c79u; recomp_jump(c, 0x465c7eu); return;
}
__attribute__((noinline)) void fn_00465c7e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00465c7e MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00465c82 ADD ESP,0x4 */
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
    {   /* 00465c85 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00465c86 MOV dword ptr FS:[0x0],ECX */
    {   /* 00465c8d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00465c90 RET */
}
__attribute__((noinline)) void fn_00465ca0(X86 *RECOMP_CTX c) {
    {   /* 00465ca0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465ca2 PUSH 0x9773e8 */
        uint32_t v_ = 0x9773e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00465ca7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00465cad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00465cae MOV dword ptr FS:[0x0],ESP */
    {   /* 00465cb5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465cb6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00465cb7 MOV EDI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x10u))) & 0xffu);  /* 00465cb9 MOV AL,byte ptr [EDI + 0x10] */
    {   /* 00465cbc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[7]));  /* 00465cbe MOV dword ptr [ESP + 0x4],EDI */
    wr32(c->r[7], (uint32_t)(0x9f79c8u));  /* 00465cc2 MOV dword ptr [EDI],0x9f79c8 */
    if (c->eflags_zf) { c->eip = 0x465cc8u; recomp_jump(c, 0x465cfeu); return; }  /* 00465cc8 JE 0x465cfe */
    c->eip = 0x465cc8u; recomp_jump(c, 0x465ccau); return;
}
__attribute__((noinline)) void fn_00465cca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 00465cca MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 00465ccd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465cce XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00465cd0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x465cd2u; recomp_jump(c, 0x465cfdu); return; }  /* 00465cd2 JBE 0x465cfd */
    c->eip = 0x465cd2u; recomp_jump(c, 0x465cd4u); return;
}
__attribute__((noinline)) void fn_00465cd4(X86 *RECOMP_CTX c) {
    {   /* 00465cd4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x465cd4u; recomp_jump(c, 0x465cd5u); return;
}
__attribute__((noinline)) void fn_00465cd5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 00465cd5 MOV EAX,dword ptr [EDI + 0x8] */
    c->r[6] = rd32((c->r[0] + c->r[3] * 4u));  /* 00465cd8 MOV ESI,dword ptr [EAX + EBX*0x4] */
    {   /* 00465cdb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x465cddu; recomp_jump(c, 0x465cf4u); return; }  /* 00465cdd JE 0x465cf4 */
    c->eip = 0x465cddu; recomp_jump(c, 0x465cdfu); return;
}
__attribute__((noinline)) void fn_00465cdf(X86 *RECOMP_CTX c) {
    ;  /* 00465cdf NOP */
    c->eip = 0x465cdfu; recomp_jump(c, 0x465ce0u); return;
}
__attribute__((noinline)) void fn_00465ce0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00465ce0 MOV EAX,ESI */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00465ce2 MOV EAX,dword ptr [EAX + 0x4] */
    c->r[6] = rd32(c->r[6]);  /* 00465ce5 MOV ESI,dword ptr [ESI] */
    {   /* 00465ce7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465ce8 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465cedu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x465ce8u; recomp_jump(c, 0x465cedu); return;
}
__attribute__((noinline)) void fn_00465ced(X86 *RECOMP_CTX c) {
    {   /* 00465ced ADD ESP,0x4 */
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
    {   /* 00465cf0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x465cf2u; recomp_jump(c, 0x465ce0u); return; }  /* 00465cf2 JNE 0x465ce0 */
    c->eip = 0x465cf2u; recomp_jump(c, 0x465cf4u); return;
}
__attribute__((noinline)) void fn_00465cf4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 00465cf4 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 00465cf7 INC EBX */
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
    {   /* 00465cf8 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x465cfau; recomp_jump(c, 0x465cd5u); return; }  /* 00465cfa JB 0x465cd5 */
    c->eip = 0x465cfau; recomp_jump(c, 0x465cfcu); return;
}
__attribute__((noinline)) void fn_00465cfc(X86 *RECOMP_CTX c) {
    {   /* 00465cfc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x465cfcu; recomp_jump(c, 0x465cfdu); return;
}
__attribute__((noinline)) void fn_00465cfd(X86 *RECOMP_CTX c) {
    {   /* 00465cfd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x465cfdu; recomp_jump(c, 0x465cfeu); return;
}
__attribute__((noinline)) void fn_00465cfe(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x9f79a8u));  /* 00465cfe MOV dword ptr [EDI],0x9f79a8 */
    c->r[1] = c->r[7];  /* 00465d04 MOV ECX,EDI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00465d06 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 00465d0e CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465d13u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x465d0eu; recomp_jump(c, 0x465d13u); return;
}
__attribute__((noinline)) void fn_00465d13(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00465d13 MOV ECX,EDI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 00465d15 MOV dword ptr [ESP + 0x10],0xffffffff */
    wr32(c->r[7], (uint32_t)(0x9f7988u));  /* 00465d1d MOV dword ptr [EDI],0x9f7988 */
    {   /* 00465d23 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465d28u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x465d23u; recomp_jump(c, 0x465d28u); return;
}
__attribute__((noinline)) void fn_00465d28(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 00465d28 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 00465d2b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465d2c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465d31u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x465d2cu; recomp_jump(c, 0x465d31u); return;
}
__attribute__((noinline)) void fn_00465d31(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00465d31 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00465d35 ADD ESP,0x4 */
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
    {   /* 00465d38 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00465d39 MOV dword ptr FS:[0x0],ECX */
    {   /* 00465d40 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00465d43 RET */
}
__attribute__((noinline)) void fn_00465d50(X86 *RECOMP_CTX c) {
    {   /* 00465d50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00465d51 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0x9f7988u));  /* 00465d53 MOV dword ptr [ESI],0x9f7988 */
    {   /* 00465d59 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465d5eu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x465d59u; recomp_jump(c, 0x465d5eu); return;
}
__attribute__((noinline)) void fn_00465d5e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00465d5e MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00465d61 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465d62 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465d67u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x465d62u; recomp_jump(c, 0x465d67u); return;
}
__attribute__((noinline)) void fn_00465d67(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 00465d67 MOV AL,byte ptr [ESP + 0xc] */
    {   /* 00465d6b ADD ESP,0x4 */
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
    {   /* 00465d6e TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x465d70u; recomp_jump(c, 0x465d7bu); return; }  /* 00465d70 JE 0x465d7b */
    c->eip = 0x465d70u; recomp_jump(c, 0x465d72u); return;
}
__attribute__((noinline)) void fn_00465d72(X86 *RECOMP_CTX c) {
    {   /* 00465d72 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465d73 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465d78u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x465d73u; recomp_jump(c, 0x465d78u); return;
}
__attribute__((noinline)) void fn_00465d78(X86 *RECOMP_CTX c) {
    {   /* 00465d78 ADD ESP,0x4 */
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
    c->eip = 0x465d78u; recomp_jump(c, 0x465d7bu); return;
}
__attribute__((noinline)) void fn_00465d7b(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00465d7b MOV EAX,ESI */
    {   /* 00465d7d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00465d7e RET 0x4 */
}
__attribute__((noinline)) void fn_00465d90(X86 *RECOMP_CTX c) {
    {   /* 00465d90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00465d91 MOV ESI,ECX */
    {   /* 00465d93 CALL 0x465c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x465d98u);
        recomp_call(c, 0x465c30u);
    }
    c->eip = 0x465d93u; recomp_jump(c, 0x465d98u); return;
}
__attribute__((noinline)) void fn_00465d98(X86 *RECOMP_CTX c) {
    {   /* 00465d98 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x465d9du; recomp_jump(c, 0x465da8u); return; }  /* 00465d9d JE 0x465da8 */
    c->eip = 0x465d9du; recomp_jump(c, 0x465d9fu); return;
}
__attribute__((noinline)) void fn_00465d9f(X86 *RECOMP_CTX c) {
    {   /* 00465d9f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465da0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465da5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x465da0u; recomp_jump(c, 0x465da5u); return;
}
__attribute__((noinline)) void fn_00465da5(X86 *RECOMP_CTX c) {
    {   /* 00465da5 ADD ESP,0x4 */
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
    c->eip = 0x465da5u; recomp_jump(c, 0x465da8u); return;
}
__attribute__((noinline)) void fn_00465da8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00465da8 MOV EAX,ESI */
    {   /* 00465daa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00465dab RET 0x4 */
}
__attribute__((noinline)) void fn_00465db0(X86 *RECOMP_CTX c) {
    {   /* 00465db0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00465db1 MOV ESI,ECX */
    {   /* 00465db3 CALL 0x465ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465db8u);
        recomp_call(c, 0x465ca0u);
    }
    c->eip = 0x465db3u; recomp_jump(c, 0x465db8u); return;
}
__attribute__((noinline)) void fn_00465db8(X86 *RECOMP_CTX c) {
    {   /* 00465db8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x465dbdu; recomp_jump(c, 0x465dc8u); return; }  /* 00465dbd JE 0x465dc8 */
    c->eip = 0x465dbdu; recomp_jump(c, 0x465dbfu); return;
}
__attribute__((noinline)) void fn_00465dbf(X86 *RECOMP_CTX c) {
    {   /* 00465dbf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465dc0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465dc5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x465dc0u; recomp_jump(c, 0x465dc5u); return;
}
__attribute__((noinline)) void fn_00465dc5(X86 *RECOMP_CTX c) {
    {   /* 00465dc5 ADD ESP,0x4 */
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
    c->eip = 0x465dc5u; recomp_jump(c, 0x465dc8u); return;
}
__attribute__((noinline)) void fn_00465dc8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00465dc8 MOV EAX,ESI */
    {   /* 00465dca POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00465dcb RET 0x4 */
}
__attribute__((noinline)) void fn_00465dd0(X86 *RECOMP_CTX c) {
    {   /* 00465dd0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00465dd1 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0x9f79ecu));  /* 00465dd3 MOV dword ptr [ESI],0x9f79ec */
    {   /* 00465dd9 CALL 0x4658a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465ddeu);
        recomp_call(c, 0x4658a0u);
    }
    c->eip = 0x465dd9u; recomp_jump(c, 0x465ddeu); return;
}
__attribute__((noinline)) void fn_00465dde(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x10u);  /* 00465dde LEA ECX,dword ptr [ESI + 0x10] */
    {   /* 00465de1 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x465de6u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x465de1u; recomp_jump(c, 0x465de6u); return;
}
__attribute__((noinline)) void fn_00465de6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00465de6 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0xeu);  /* 00465de9 SHR EAX,0xe */
    {   /* 00465dec TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x465deeu; recomp_jump(c, 0x465e0eu); return; }  /* 00465dee JNE 0x465e0e */
    c->eip = 0x465deeu; recomp_jump(c, 0x465df0u); return;
}
__attribute__((noinline)) void fn_00465df0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 00465df0 MOV ECX,dword ptr [0xad7800] */
    {   /* 00465df6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x465df8u; recomp_jump(c, 0x465e0eu); return; }  /* 00465df8 JE 0x465e0e */
    c->eip = 0x465df8u; recomp_jump(c, 0x465dfau); return;
}
__attribute__((noinline)) void fn_00465dfa(X86 *RECOMP_CTX c) {
    {   /* 00465dfa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465dfc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465dfd CALL 0x457540 */
        c->r[4] -= 4; wr32(c->r[4], 0x465e02u);
        recomp_call(c, 0x457540u);
    }
    c->eip = 0x465dfdu; recomp_jump(c, 0x465e02u); return;
}
__attribute__((noinline)) void fn_00465e02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 00465e02 MOV ECX,dword ptr [0xad7800] */
    {   /* 00465e08 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465e09 CALL 0x454890 */
        c->r[4] -= 4; wr32(c->r[4], 0x465e0eu);
        recomp_call(c, 0x454890u);
    }
    c->eip = 0x465e09u; recomp_jump(c, 0x465e0eu); return;
}
__attribute__((noinline)) void fn_00465e0e(X86 *RECOMP_CTX c) {
    {   /* 00465e0e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00465e0f RET */
}
__attribute__((noinline)) void fn_00465e10(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0x9f7accu));  /* 00465e10 MOV dword ptr [ECX],0x9f7acc */
    c->eip = 0x465e16u; recomp_jump(c, 0x465ca0u); return;  /* 00465e16 JMP 0x465ca0 */
}
__attribute__((noinline)) void fn_00465e20(X86 *RECOMP_CTX c) {
    {   /* 00465e20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00465e21 MOV ESI,ECX */
    {   /* 00465e23 CALL 0x465e10 */
        c->r[4] -= 4; wr32(c->r[4], 0x465e28u);
        recomp_call(c, 0x465e10u);
    }
    c->eip = 0x465e23u; recomp_jump(c, 0x465e28u); return;
}
__attribute__((noinline)) void fn_00465e28(X86 *RECOMP_CTX c) {
    {   /* 00465e28 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x465e2du; recomp_jump(c, 0x465e38u); return; }  /* 00465e2d JE 0x465e38 */
    c->eip = 0x465e2du; recomp_jump(c, 0x465e2fu); return;
}
__attribute__((noinline)) void fn_00465e2f(X86 *RECOMP_CTX c) {
    {   /* 00465e2f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465e30 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465e35u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x465e30u; recomp_jump(c, 0x465e35u); return;
}
__attribute__((noinline)) void fn_00465e35(X86 *RECOMP_CTX c) {
    {   /* 00465e35 ADD ESP,0x4 */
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
    c->eip = 0x465e35u; recomp_jump(c, 0x465e38u); return;
}
__attribute__((noinline)) void fn_00465e38(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00465e38 MOV EAX,ESI */
    {   /* 00465e3a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00465e3b RET 0x4 */
}
__attribute__((noinline)) void fn_00465e40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00465e40 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00465e44 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00465e45 MOV ESI,ECX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 00465e47 MOV dword ptr [ESI + 0x4],EAX */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 00465e4a SHL EAX,0x2 */
    {   /* 00465e4d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465e4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0x9f7988u));  /* 00465e4f MOV dword ptr [ESI],0x9f7988 */
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 00465e55 MOV dword ptr [ESI + 0xc],0x0 */
    {   /* 00465e5c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465e61u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x465e5cu; recomp_jump(c, 0x465e61u); return;
}
__attribute__((noinline)) void fn_00465e61(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00465e61 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 00465e64 SHL ECX,0x2 */
    c->r[2] = c->r[1];  /* 00465e67 MOV EDX,ECX */
    c->r[7] = c->r[0];  /* 00465e69 MOV EDI,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 00465e6b SHR ECX,0x2 */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 00465e6e MOV dword ptr [ESI + 0x8],EDI */
    {   /* 00465e71 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosd(c);  /* 00465e73 STOSD.REP */
    c->r[1] = c->r[2];  /* 00465e75 MOV ECX,EDX */
    {   /* 00465e77 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 00465e7a STOSB.REP */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 00465e7c MOV AL,byte ptr [ESP + 0x14] */
    {   /* 00465e80 ADD ESP,0x4 */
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
    wr8((c->r[6] + 0x10u), (uint8_t)((uint8_t)c->r[0]));  /* 00465e83 MOV byte ptr [ESI + 0x10],AL */
    {   /* 00465e86 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[6], (uint32_t)(0x9f79c8u));  /* 00465e87 MOV dword ptr [ESI],0x9f79c8 */
    c->r[0] = c->r[6];  /* 00465e8d MOV EAX,ESI */
    {   /* 00465e8f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00465e90 RET 0x8 */
}
__attribute__((noinline)) void fn_00465ea0(X86 *RECOMP_CTX c) {
    {   /* 00465ea0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00465ea1 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0x9f79ecu));  /* 00465ea3 MOV dword ptr [ESI],0x9f79ec */
    {   /* 00465ea9 CALL 0x4658a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465eaeu);
        recomp_call(c, 0x4658a0u);
    }
    c->eip = 0x465ea9u; recomp_jump(c, 0x465eaeu); return;
}
__attribute__((noinline)) void fn_00465eae(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x10u);  /* 00465eae LEA ECX,dword ptr [ESI + 0x10] */
    {   /* 00465eb1 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x465eb6u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x465eb1u; recomp_jump(c, 0x465eb6u); return;
}
__attribute__((noinline)) void fn_00465eb6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00465eb6 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0xeu);  /* 00465eb9 SHR EAX,0xe */
    {   /* 00465ebc TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x465ebeu; recomp_jump(c, 0x465edeu); return; }  /* 00465ebe JNE 0x465ede */
    c->eip = 0x465ebeu; recomp_jump(c, 0x465ec0u); return;
}
__attribute__((noinline)) void fn_00465ec0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 00465ec0 MOV ECX,dword ptr [0xad7800] */
    {   /* 00465ec6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x465ec8u; recomp_jump(c, 0x465edeu); return; }  /* 00465ec8 JE 0x465ede */
    c->eip = 0x465ec8u; recomp_jump(c, 0x465ecau); return;
}
__attribute__((noinline)) void fn_00465eca(X86 *RECOMP_CTX c) {
    {   /* 00465eca PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465ecc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465ecd CALL 0x457540 */
        c->r[4] -= 4; wr32(c->r[4], 0x465ed2u);
        recomp_call(c, 0x457540u);
    }
    c->eip = 0x465ecdu; recomp_jump(c, 0x465ed2u); return;
}
__attribute__((noinline)) void fn_00465ed2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 00465ed2 MOV ECX,dword ptr [0xad7800] */
    {   /* 00465ed8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465ed9 CALL 0x454890 */
        c->r[4] -= 4; wr32(c->r[4], 0x465edeu);
        recomp_call(c, 0x454890u);
    }
    c->eip = 0x465ed9u; recomp_jump(c, 0x465edeu); return;
}
__attribute__((noinline)) void fn_00465ede(X86 *RECOMP_CTX c) {
    {   /* 00465ede TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x465ee3u; recomp_jump(c, 0x465eeeu); return; }  /* 00465ee3 JE 0x465eee */
    c->eip = 0x465ee3u; recomp_jump(c, 0x465ee5u); return;
}
__attribute__((noinline)) void fn_00465ee5(X86 *RECOMP_CTX c) {
    {   /* 00465ee5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00465ee6 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x465eebu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x465ee6u; recomp_jump(c, 0x465eebu); return;
}
__attribute__((noinline)) void fn_00465eeb(X86 *RECOMP_CTX c) {
    {   /* 00465eeb ADD ESP,0x4 */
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
    c->eip = 0x465eebu; recomp_jump(c, 0x465eeeu); return;
}
__attribute__((noinline)) void fn_00465eee(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00465eee MOV EAX,ESI */
    {   /* 00465ef0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00465ef1 RET 0x4 */
}
__attribute__((noinline)) void fn_00465f00(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 00465f00 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 00465f04 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00465f05 MOV ESI,ECX */
    {   /* 00465f07 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00465f09 MOV EAX,dword ptr [ESI + 0x8] */
    if (c->eflags_zf) { c->eip = 0x465f0cu; recomp_jump(c, 0x465f5bu); return; }  /* 00465f0c JE 0x465f5b */
    c->eip = 0x465f0cu; recomp_jump(c, 0x465f0eu); return;
}
__attribute__((noinline)) void fn_00465f0e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00465f0e MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x1u);  /* 00465f10 SHR ECX,0x1 */
    {   /* 00465f12 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x465f15u; recomp_jump(c, 0x465f4eu); return; }  /* 00465f15 JNE 0x465f4e */
    c->eip = 0x465f15u; recomp_jump(c, 0x465f17u); return;
}
__attribute__((noinline)) void fn_00465f17(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0xeu);  /* 00465f17 SHR EAX,0xe */
    {   /* 00465f1a TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x465f1cu; recomp_jump(c, 0x465f4eu); return; }  /* 00465f1c JNE 0x465f4e */
    c->eip = 0x465f1cu; recomp_jump(c, 0x465f1eu); return;
}
__attribute__((noinline)) void fn_00465f1e(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16(0xab272eu));  /* 00465f1e MOVZX ECX,word ptr [0xab272e] */
    {   /* 00465f25 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00465f27 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x465f29u; recomp_jump(c, 0x465f3bu); return; }  /* 00465f29 JBE 0x465f3b */
    c->eip = 0x465f29u; recomp_jump(c, 0x465f2bu); return;
}
__attribute__((noinline)) void fn_00465f2b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xab2728u);  /* 00465f2b MOV EDX,dword ptr [0xab2728] */
    c->eip = 0x465f2bu; recomp_jump(c, 0x465f31u); return;
}
__attribute__((noinline)) void fn_00465f31(X86 *RECOMP_CTX c) {
    {   /* 00465f31 CMP dword ptr [EDX + EAX*0x4],ESI */
        uint32_t ad_ = (c->r[2] + c->r[0] * 4u);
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
    if (c->eflags_zf) { c->eip = 0x465f34u; recomp_jump(c, 0x465f4eu); return; }  /* 00465f34 JE 0x465f4e */
    c->eip = 0x465f34u; recomp_jump(c, 0x465f36u); return;
}
__attribute__((noinline)) void fn_00465f36(X86 *RECOMP_CTX c) {
    {   /* 00465f36 INC EAX */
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
    {   /* 00465f37 CMP EAX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x465f39u; recomp_jump(c, 0x465f31u); return; }  /* 00465f39 JB 0x465f31 */
    c->eip = 0x465f39u; recomp_jump(c, 0x465f3bu); return;
}
__attribute__((noinline)) void fn_00465f3b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x8u);  /* 00465f3b LEA EDX,dword ptr [ESP + 0x8] */
    {   /* 00465f3f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xab2724u;  /* 00465f40 MOV ECX,0xab2724 */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 00465f45 MOV dword ptr [ESP + 0xc],ESI */
    {   /* 00465f49 CALL 0x6e2480 */
        c->r[4] -= 4; wr32(c->r[4], 0x465f4eu);
        recomp_call(c, 0x6e2480u);
    }
    c->eip = 0x465f49u; recomp_jump(c, 0x465f4eu); return;
}
__attribute__((noinline)) void fn_00465f4e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00465f4e MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00465f51 OR EAX,0x2 */
        uint32_t r_ = (c->r[0] | 0x2u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 00465f54 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 00465f57 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00465f58 RET 0x4 */
}
__attribute__((noinline)) void fn_00465f5b(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0x1u);  /* 00465f5b SHR EAX,0x1 */
    {   /* 00465f5d TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x465f5fu; recomp_jump(c, 0x465fb7u); return; }  /* 00465f5f JE 0x465fb7 */
    c->eip = 0x465f5fu; recomp_jump(c, 0x465f61u); return;
}
__attribute__((noinline)) void fn_00465f61(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16(0xab272eu));  /* 00465f61 MOVZX EDX,word ptr [0xab272e] */
    {   /* 00465f68 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00465f6a TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x465f6cu; recomp_jump(c, 0x465fb7u); return; }  /* 00465f6c JBE 0x465fb7 */
    c->eip = 0x465f6cu; recomp_jump(c, 0x465f6eu); return;
}
__attribute__((noinline)) void fn_00465f6e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xab2728u);  /* 00465f6e MOV ECX,dword ptr [0xab2728] */
    c->eip = 0x465f6eu; recomp_jump(c, 0x465f74u); return;
}
__attribute__((noinline)) void fn_00465f74(X86 *RECOMP_CTX c) {
    {   /* 00465f74 CMP dword ptr [ECX + EAX*0x4],ESI */
        uint32_t ad_ = (c->r[1] + c->r[0] * 4u);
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
    if (c->eflags_zf) { c->eip = 0x465f77u; recomp_jump(c, 0x465f8bu); return; }  /* 00465f77 JE 0x465f8b */
    c->eip = 0x465f77u; recomp_jump(c, 0x465f79u); return;
}
__attribute__((noinline)) void fn_00465f79(X86 *RECOMP_CTX c) {
    {   /* 00465f79 INC EAX */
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
    {   /* 00465f7a CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x465f7cu; recomp_jump(c, 0x465f74u); return; }  /* 00465f7c JB 0x465f74 */
    c->eip = 0x465f7cu; recomp_jump(c, 0x465f7eu); return;
}
__attribute__((noinline)) void fn_00465f7e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00465f7e MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00465f81 AND EAX,0xfffffffd */
        uint32_t r_ = (c->r[0] & 0xfffffffdu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 00465f84 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 00465f87 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00465f88 RET 0x4 */
}
__attribute__((noinline)) void fn_00465f8b(X86 *RECOMP_CTX c) {
    {   /* 00465f8b CMP EAX,EDX */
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
    if (!c->eflags_cf) { c->eip = 0x465f8du; recomp_jump(c, 0x465fb7u); return; }  /* 00465f8d JAE 0x465fb7 */
    c->eip = 0x465f8du; recomp_jump(c, 0x465f8fu); return;
}
__attribute__((noinline)) void fn_00465f8f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + c->r[0] * 4u));  /* 00465f8f MOV EDX,dword ptr [ECX + EAX*0x4] */
    {   /* 00465f92 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + c->r[0] * 4u), (uint32_t)(0x0u));  /* 00465f94 MOV dword ptr [ECX + EAX*0x4],0x0 */
    if (c->eflags_zf) { c->eip = 0x465f9bu; recomp_jump(c, 0x465fa4u); return; }  /* 00465f9b JE 0x465fa4 */
    c->eip = 0x465f9bu; recomp_jump(c, 0x465f9du); return;
}
__attribute__((noinline)) void fn_00465f9d(X86 *RECOMP_CTX c) {
    {   /* 00465f9d DEC word ptr [0xab2730] */
        uint32_t ad_ = 0xab2730u;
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
    c->eip = 0x465f9du; recomp_jump(c, 0x465fa4u); return;
}
__attribute__((noinline)) void fn_00465fa4(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16(0xab272eu));  /* 00465fa4 MOVZX ECX,word ptr [0xab272e] */
    {   /* 00465fab DEC ECX */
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
    {   /* 00465fac CMP EAX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x465faeu; recomp_jump(c, 0x465fb7u); return; }  /* 00465fae JNE 0x465fb7 */
    c->eip = 0x465faeu; recomp_jump(c, 0x465fb0u); return;
}
__attribute__((noinline)) void fn_00465fb0(X86 *RECOMP_CTX c) {
    {   /* 00465fb0 DEC word ptr [0xab272e] */
        uint32_t ad_ = 0xab272eu;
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
    c->eip = 0x465fb0u; recomp_jump(c, 0x465fb7u); return;
}
__attribute__((noinline)) void fn_00465fb7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00465fb7 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00465fba AND EAX,0xfffffffd */
        uint32_t r_ = (c->r[0] & 0xfffffffdu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 00465fbd MOV dword ptr [ESI + 0x8],EAX */
    {   /* 00465fc0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00465fc1 RET 0x4 */
}
__attribute__((noinline)) void fn_00465fd0(X86 *RECOMP_CTX c) {
    {   /* 00465fd0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00465fd1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00465fd3 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00465fd6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00465fd7 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00465fdb CMP EDI,EAX */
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
    if (c->eflags_zf) { c->eip = 0x465fddu; recomp_jump(c, 0x466027u); return; }  /* 00465fdd JE 0x466027 */
    c->eip = 0x465fddu; recomp_jump(c, 0x465fdfu); return;
}
bool unit_00465afa(X86* c, uint32_t va) {
    switch (va) {
    case 0x465afa: fn_00465afa(c); return true;
    case 0x465b01: fn_00465b01(c); return true;
    case 0x465b11: fn_00465b11(c); return true;
    case 0x465b19: fn_00465b19(c); return true;
    case 0x465b24: fn_00465b24(c); return true;
    case 0x465b2b: fn_00465b2b(c); return true;
    case 0x465b3b: fn_00465b3b(c); return true;
    case 0x465b43: fn_00465b43(c); return true;
    case 0x465b4e: fn_00465b4e(c); return true;
    case 0x465b55: fn_00465b55(c); return true;
    case 0x465b5c: fn_00465b5c(c); return true;
    case 0x465b63: fn_00465b63(c); return true;
    case 0x465b6b: fn_00465b6b(c); return true;
    case 0x465b70: fn_00465b70(c); return true;
    case 0x465b78: fn_00465b78(c); return true;
    case 0x465b7e: fn_00465b7e(c); return true;
    case 0x465b84: fn_00465b84(c); return true;
    case 0x465b8b: fn_00465b8b(c); return true;
    case 0x465b8f: fn_00465b8f(c); return true;
    case 0x465b95: fn_00465b95(c); return true;
    case 0x465ba0: fn_00465ba0(c); return true;
    case 0x465bae: fn_00465bae(c); return true;
    case 0x465bc0: fn_00465bc0(c); return true;
    case 0x465bd0: fn_00465bd0(c); return true;
    case 0x465be1: fn_00465be1(c); return true;
    case 0x465bf0: fn_00465bf0(c); return true;
    case 0x465c01: fn_00465c01(c); return true;
    case 0x465c30: fn_00465c30(c); return true;
    case 0x465c60: fn_00465c60(c); return true;
    case 0x465c75: fn_00465c75(c); return true;
    case 0x465c7e: fn_00465c7e(c); return true;
    case 0x465ca0: fn_00465ca0(c); return true;
    case 0x465cca: fn_00465cca(c); return true;
    case 0x465cd4: fn_00465cd4(c); return true;
    case 0x465cd5: fn_00465cd5(c); return true;
    case 0x465cdf: fn_00465cdf(c); return true;
    case 0x465ce0: fn_00465ce0(c); return true;
    case 0x465ced: fn_00465ced(c); return true;
    case 0x465cf4: fn_00465cf4(c); return true;
    case 0x465cfc: fn_00465cfc(c); return true;
    case 0x465cfd: fn_00465cfd(c); return true;
    case 0x465cfe: fn_00465cfe(c); return true;
    case 0x465d13: fn_00465d13(c); return true;
    case 0x465d28: fn_00465d28(c); return true;
    case 0x465d31: fn_00465d31(c); return true;
    case 0x465d50: fn_00465d50(c); return true;
    case 0x465d5e: fn_00465d5e(c); return true;
    case 0x465d67: fn_00465d67(c); return true;
    case 0x465d72: fn_00465d72(c); return true;
    case 0x465d78: fn_00465d78(c); return true;
    case 0x465d7b: fn_00465d7b(c); return true;
    case 0x465d90: fn_00465d90(c); return true;
    case 0x465d98: fn_00465d98(c); return true;
    case 0x465d9f: fn_00465d9f(c); return true;
    case 0x465da5: fn_00465da5(c); return true;
    case 0x465da8: fn_00465da8(c); return true;
    case 0x465db0: fn_00465db0(c); return true;
    case 0x465db8: fn_00465db8(c); return true;
    case 0x465dbf: fn_00465dbf(c); return true;
    case 0x465dc5: fn_00465dc5(c); return true;
    case 0x465dc8: fn_00465dc8(c); return true;
    case 0x465dd0: fn_00465dd0(c); return true;
    case 0x465dde: fn_00465dde(c); return true;
    case 0x465de6: fn_00465de6(c); return true;
    case 0x465df0: fn_00465df0(c); return true;
    case 0x465dfa: fn_00465dfa(c); return true;
    case 0x465e02: fn_00465e02(c); return true;
    case 0x465e0e: fn_00465e0e(c); return true;
    case 0x465e10: fn_00465e10(c); return true;
    case 0x465e20: fn_00465e20(c); return true;
    case 0x465e28: fn_00465e28(c); return true;
    case 0x465e2f: fn_00465e2f(c); return true;
    case 0x465e35: fn_00465e35(c); return true;
    case 0x465e38: fn_00465e38(c); return true;
    case 0x465e40: fn_00465e40(c); return true;
    case 0x465e61: fn_00465e61(c); return true;
    case 0x465ea0: fn_00465ea0(c); return true;
    case 0x465eae: fn_00465eae(c); return true;
    case 0x465eb6: fn_00465eb6(c); return true;
    case 0x465ec0: fn_00465ec0(c); return true;
    case 0x465eca: fn_00465eca(c); return true;
    case 0x465ed2: fn_00465ed2(c); return true;
    case 0x465ede: fn_00465ede(c); return true;
    case 0x465ee5: fn_00465ee5(c); return true;
    case 0x465eeb: fn_00465eeb(c); return true;
    case 0x465eee: fn_00465eee(c); return true;
    case 0x465f00: fn_00465f00(c); return true;
    case 0x465f0e: fn_00465f0e(c); return true;
    case 0x465f17: fn_00465f17(c); return true;
    case 0x465f1e: fn_00465f1e(c); return true;
    case 0x465f2b: fn_00465f2b(c); return true;
    case 0x465f31: fn_00465f31(c); return true;
    case 0x465f36: fn_00465f36(c); return true;
    case 0x465f3b: fn_00465f3b(c); return true;
    case 0x465f4e: fn_00465f4e(c); return true;
    case 0x465f5b: fn_00465f5b(c); return true;
    case 0x465f61: fn_00465f61(c); return true;
    case 0x465f6e: fn_00465f6e(c); return true;
    case 0x465f74: fn_00465f74(c); return true;
    case 0x465f79: fn_00465f79(c); return true;
    case 0x465f7e: fn_00465f7e(c); return true;
    case 0x465f8b: fn_00465f8b(c); return true;
    case 0x465f8f: fn_00465f8f(c); return true;
    case 0x465f9d: fn_00465f9d(c); return true;
    case 0x465fa4: fn_00465fa4(c); return true;
    case 0x465fb0: fn_00465fb0(c); return true;
    case 0x465fb7: fn_00465fb7(c); return true;
    case 0x465fd0: fn_00465fd0(c); return true;
    default: return false;
    }
}
