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
__attribute__((noinline)) void fn_0047ce87(X86 *RECOMP_CTX c) {
    {   /* 0047ce87 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[6] + 0xcu))) & 0xffffu);  /* 0047ce89 MOV CX,word ptr [ESI + 0xc] */
    {   /* 0047ce8d XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[6] + 0x8u))) & 0xffffu);  /* 0047ce8f MOV DX,word ptr [ESI + 0x8] */
    {   /* 0047ce93 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ce94 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47ce94u; recomp_jump(c, 0x47ce95u); return;
}
__attribute__((noinline)) void fn_0047ce95(X86 *RECOMP_CTX c) {
    {   /* 0047ce95 CALL 0x4e5570 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ce9au);
        recomp_call(c, 0x4e5570u);
    }
    c->eip = 0x47ce95u; recomp_jump(c, 0x47ce9au); return;
}
__attribute__((noinline)) void fn_0047ce9a(X86 *RECOMP_CTX c) {
    {   /* 0047ce9a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ce9b CALL 0x857a30 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cea0u);
        recomp_call(c, 0x857a30u);
    }
    c->eip = 0x47ce9bu; recomp_jump(c, 0x47cea0u); return;
}
__attribute__((noinline)) void fn_0047cea0(X86 *RECOMP_CTX c) {
    {   /* 0047cea0 ADD ESP,0xc */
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
    wr8((c->r[6] + 0x1u), (uint8_t)(0x0u));  /* 0047cea3 MOV byte ptr [ESI + 0x1],0x0 */
    c->eip = 0x47cea7u; recomp_jump(c, 0x47d1a3u); return;  /* 0047cea7 JMP 0x47d1a3 */
}
__attribute__((noinline)) void fn_0047ceac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0047ceac MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0047ceaf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[6] + 0x4u);  /* 0047ceb1 LEA EBX,dword ptr [ESI + 0x4] */
    if (c->eflags_zf) { c->eip = 0x47ceb4u; recomp_jump(c, 0x47cebdu); return; }  /* 0047ceb4 JE 0x47cebd */
    c->eip = 0x47ceb4u; recomp_jump(c, 0x47ceb6u); return;
}
__attribute__((noinline)) void fn_0047ceb6(X86 *RECOMP_CTX c) {
    {   /* 0047ceb6 AND byte ptr [EAX + 0x100],0xfe */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xfeu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47ceb6u; recomp_jump(c, 0x47cebdu); return;
}
__attribute__((noinline)) void fn_0047cebd(X86 *RECOMP_CTX c) {
    {   /* 0047cebd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cebe PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cebf CALL 0x47c520 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cec4u);
        recomp_call(c, 0x47c520u);
    }
    c->eip = 0x47cebfu; recomp_jump(c, 0x47cec4u); return;
}
__attribute__((noinline)) void fn_0047cec4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0047cec4 MOV ECX,dword ptr [EBX] */
    {   /* 0047cec6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cec8u; recomp_jump(c, 0x47cf9du); return; }  /* 0047cec8 JE 0x47cf9d */
    c->eip = 0x47cec8u; recomp_jump(c, 0x47ceceu); return;
}
__attribute__((noinline)) void fn_0047cece(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[6] + 0x1u))) & 0xffu);  /* 0047cece MOV DL,byte ptr [ESI + 0x1] */
    {   /* 0047ced1 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47ced3u; recomp_jump(c, 0x47cf7au); return; }  /* 0047ced3 JNE 0x47cf7a */
    c->eip = 0x47ced3u; recomp_jump(c, 0x47ced9u); return;
}
__attribute__((noinline)) void fn_0047ced9(X86 *RECOMP_CTX c) {
    {   /* 0047ced9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cedbu; recomp_jump(c, 0x47cf82u); return; }  /* 0047cedb JE 0x47cf82 */
    c->eip = 0x47cedbu; recomp_jump(c, 0x47cee1u); return;
}
__attribute__((noinline)) void fn_0047cee1(X86 *RECOMP_CTX c) {
    {   /* 0047cee1 NEG ECX */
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
    {   /* 0047cee3 SBB ECX,ECX */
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
    {   /* 0047cee5 AND ECX,0xfffffffd */
        uint32_t r_ = (c->r[1] & 0xfffffffdu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047cee8 ADD ECX,0x4 */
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
    c->r[7] = c->r[1];  /* 0047ceeb MOV EDI,ECX */
    wr8((c->r[6] + 0x1u), (uint8_t)(0x1u));  /* 0047ceed MOV byte ptr [ESI + 0x1],0x1 */
    c->eip = 0x47ceedu; recomp_jump(c, 0x47cef1u); return;
}
__attribute__((noinline)) void fn_0047cef1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0047cef1 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0047cef5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cef7 CALL 0x4e5700 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cefcu);
        recomp_call(c, 0x4e5700u);
    }
    c->eip = 0x47cef7u; recomp_jump(c, 0x47cefcu); return;
}
__attribute__((noinline)) void fn_0047cefc(X86 *RECOMP_CTX c) {
    {   /* 0047cefc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47cefeu; recomp_jump(c, 0x47cf13u); return; }  /* 0047cefe JNE 0x47cf13 */
    c->eip = 0x47cefeu; recomp_jump(c, 0x47cf00u); return;
}
__attribute__((noinline)) void fn_0047cf00(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0047cf00 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0047cf04 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cf06 CALL 0x4e5700 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cf0bu);
        recomp_call(c, 0x4e5700u);
    }
    c->eip = 0x47cf06u; recomp_jump(c, 0x47cf0bu); return;
}
__attribute__((noinline)) void fn_0047cf0b(X86 *RECOMP_CTX c) {
    {   /* 0047cf0b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cf0du; recomp_jump(c, 0x47d1a3u); return; }  /* 0047cf0d JE 0x47d1a3 */
    c->eip = 0x47cf0du; recomp_jump(c, 0x47cf13u); return;
}
__attribute__((noinline)) void fn_0047cf13(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0047cf13 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0047cf17 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cf19 CALL 0x4e5700 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cf1eu);
        recomp_call(c, 0x4e5700u);
    }
    c->eip = 0x47cf19u; recomp_jump(c, 0x47cf1eu); return;
}
__attribute__((noinline)) void fn_0047cf1e(X86 *RECOMP_CTX c) {
    {   /* 0047cf1e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47cf20u; recomp_jump(c, 0x47cf2bu); return; }  /* 0047cf20 JNE 0x47cf2b */
    c->eip = 0x47cf20u; recomp_jump(c, 0x47cf22u); return;
}
__attribute__((noinline)) void fn_0047cf22(X86 *RECOMP_CTX c) {
    {   /* 0047cf22 CMP EDI,0x1 */
        uint32_t a_ = c->r[7], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cf25u; recomp_jump(c, 0x47d1a3u); return; }  /* 0047cf25 JE 0x47d1a3 */
    c->eip = 0x47cf25u; recomp_jump(c, 0x47cf2bu); return;
}
__attribute__((noinline)) void fn_0047cf2b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0047cf2b MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0047cf2f PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cf31 CALL 0x4e5700 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cf36u);
        recomp_call(c, 0x4e5700u);
    }
    c->eip = 0x47cf31u; recomp_jump(c, 0x47cf36u); return;
}
__attribute__((noinline)) void fn_0047cf36(X86 *RECOMP_CTX c) {
    {   /* 0047cf36 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47cf38u; recomp_jump(c, 0x47cf43u); return; }  /* 0047cf38 JNE 0x47cf43 */
    c->eip = 0x47cf38u; recomp_jump(c, 0x47cf3au); return;
}
__attribute__((noinline)) void fn_0047cf3a(X86 *RECOMP_CTX c) {
    {   /* 0047cf3a CMP EDI,0x2 */
        uint32_t a_ = c->r[7], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cf3du; recomp_jump(c, 0x47d1a3u); return; }  /* 0047cf3d JE 0x47d1a3 */
    c->eip = 0x47cf3du; recomp_jump(c, 0x47cf43u); return;
}
__attribute__((noinline)) void fn_0047cf43(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0047cf43 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0047cf47 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cf49 CALL 0x4e5700 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cf4eu);
        recomp_call(c, 0x4e5700u);
    }
    c->eip = 0x47cf49u; recomp_jump(c, 0x47cf4eu); return;
}
__attribute__((noinline)) void fn_0047cf4e(X86 *RECOMP_CTX c) {
    {   /* 0047cf4e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47cf50u; recomp_jump(c, 0x47cf5cu); return; }  /* 0047cf50 JNE 0x47cf5c */
    c->eip = 0x47cf50u; recomp_jump(c, 0x47cf52u); return;
}
__attribute__((noinline)) void fn_0047cf52(X86 *RECOMP_CTX c) {
    {   /* 0047cf52 CMP EDI,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x47cf55u; recomp_jump(c, 0x47cf5cu); return; }  /* 0047cf55 JNE 0x47cf5c */
    c->eip = 0x47cf55u; recomp_jump(c, 0x47cf57u); return;
}
__attribute__((noinline)) void fn_0047cf57(X86 *RECOMP_CTX c) {
    c->r[7] = 0x2u;  /* 0047cf57 MOV EDI,0x2 */
    c->eip = 0x47cf57u; recomp_jump(c, 0x47cf5cu); return;
}
__attribute__((noinline)) void fn_0047cf5c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0047cf5c MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0047cf60 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cf62 CALL 0x4e5700 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cf67u);
        recomp_call(c, 0x4e5700u);
    }
    c->eip = 0x47cf62u; recomp_jump(c, 0x47cf67u); return;
}
__attribute__((noinline)) void fn_0047cf67(X86 *RECOMP_CTX c) {
    {   /* 0047cf67 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47cf69u; recomp_jump(c, 0x47cfd6u); return; }  /* 0047cf69 JNE 0x47cfd6 */
    c->eip = 0x47cf69u; recomp_jump(c, 0x47cf6bu); return;
}
__attribute__((noinline)) void fn_0047cf6b(X86 *RECOMP_CTX c) {
    {   /* 0047cf6b CMP EDI,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x47cf6eu; recomp_jump(c, 0x47cfd6u); return; }  /* 0047cf6e JNE 0x47cfd6 */
    c->eip = 0x47cf6eu; recomp_jump(c, 0x47cf70u); return;
}
__attribute__((noinline)) void fn_0047cf70(X86 *RECOMP_CTX c) {
    c->r[7] = 0x1u;  /* 0047cf70 MOV EDI,0x1 */
    c->eip = 0x47cf75u; recomp_jump(c, 0x47d027u); return;  /* 0047cf75 JMP 0x47d027 */
}
__attribute__((noinline)) void fn_0047cf7a(X86 *RECOMP_CTX c) {
    {   /* 0047cf7a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47cf7cu; recomp_jump(c, 0x47d1a3u); return; }  /* 0047cf7c JNE 0x47d1a3 */
    c->eip = 0x47cf7cu; recomp_jump(c, 0x47cf82u); return;
}
__attribute__((noinline)) void fn_0047cf82(X86 *RECOMP_CTX c) {
    {   /* 0047cf82 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cf84u; recomp_jump(c, 0x47d1a3u); return; }  /* 0047cf84 JE 0x47d1a3 */
    c->eip = 0x47cf84u; recomp_jump(c, 0x47cf8au); return;
}
__attribute__((noinline)) void fn_0047cf8a(X86 *RECOMP_CTX c) {
    {   /* 0047cf8a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0xcu))) & 0xffffu);  /* 0047cf8c MOV AX,word ptr [ESI + 0xc] */
    {   /* 0047cf90 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[6] + 0x8u))) & 0xffffu);  /* 0047cf92 MOV CX,word ptr [ESI + 0x8] */
    {   /* 0047cf96 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cf97 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47cf98u; recomp_jump(c, 0x47ce95u); return;  /* 0047cf98 JMP 0x47ce95 */
}
__attribute__((noinline)) void fn_0047cf9d(X86 *RECOMP_CTX c) {
    {   /* 0047cf9d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47cf9fu; recomp_jump(c, 0x47cee1u); return; }  /* 0047cf9f JNE 0x47cee1 */
    c->eip = 0x47cf9fu; recomp_jump(c, 0x47cfa5u); return;
}
__attribute__((noinline)) void fn_0047cfa5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x1u))) & 0xffu);  /* 0047cfa5 MOV AL,byte ptr [ESI + 0x1] */
    {   /* 0047cfa8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cfaau; recomp_jump(c, 0x47cfccu); return; }  /* 0047cfaa JE 0x47cfcc */
    c->eip = 0x47cfaau; recomp_jump(c, 0x47cfacu); return;
}
__attribute__((noinline)) void fn_0047cfac(X86 *RECOMP_CTX c) {
    {   /* 0047cfac XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[6] + 0xcu))) & 0xffffu);  /* 0047cfae MOV DX,word ptr [ESI + 0xc] */
    {   /* 0047cfb2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x8u))) & 0xffffu);  /* 0047cfb4 MOV AX,word ptr [ESI + 0x8] */
    {   /* 0047cfb8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cfb9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cfba CALL 0x4e5570 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cfbfu);
        recomp_call(c, 0x4e5570u);
    }
    c->eip = 0x47cfbau; recomp_jump(c, 0x47cfbfu); return;
}
__attribute__((noinline)) void fn_0047cfbf(X86 *RECOMP_CTX c) {
    {   /* 0047cfbf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cfc0 CALL 0x857a30 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cfc5u);
        recomp_call(c, 0x857a30u);
    }
    c->eip = 0x47cfc0u; recomp_jump(c, 0x47cfc5u); return;
}
__attribute__((noinline)) void fn_0047cfc5(X86 *RECOMP_CTX c) {
    {   /* 0047cfc5 ADD ESP,0xc */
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
    wr8((c->r[6] + 0x1u), (uint8_t)(0x0u));  /* 0047cfc8 MOV byte ptr [ESI + 0x1],0x0 */
    c->eip = 0x47cfc8u; recomp_jump(c, 0x47cfccu); return;
}
__attribute__((noinline)) void fn_0047cfcc(X86 *RECOMP_CTX c) {
    c->r[7] = 0x2u;  /* 0047cfcc MOV EDI,0x2 */
    c->eip = 0x47cfd1u; recomp_jump(c, 0x47cef1u); return;  /* 0047cfd1 JMP 0x47cef1 */
}
__attribute__((noinline)) void fn_0047cfd6(X86 *RECOMP_CTX c) {
    {   /* 0047cfd6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47cfd8u; recomp_jump(c, 0x47cfefu); return; }  /* 0047cfd8 JNE 0x47cfef */
    c->eip = 0x47cfd8u; recomp_jump(c, 0x47cfdau); return;
}
__attribute__((noinline)) void fn_0047cfda(X86 *RECOMP_CTX c) {
    {   /* 0047cfda PUSH 0x185 */
        uint32_t v_ = 0x185u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cfdf PUSH 0x9f94d0 */
        uint32_t v_ = 0x9f94d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cfe4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cfe5 CALL 0x818730 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cfeau);
        recomp_call(c, 0x818730u);
    }
    c->eip = 0x47cfe5u; recomp_jump(c, 0x47cfeau); return;
}
__attribute__((noinline)) void fn_0047cfea(X86 *RECOMP_CTX c) {
    {   /* 0047cfea ADD ESP,0xc */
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
    c->eip = 0x47cfedu; recomp_jump(c, 0x47d059u); return;  /* 0047cfed JMP 0x47d059 */
}
__attribute__((noinline)) void fn_0047cfef(X86 *RECOMP_CTX c) {
    {   /* 0047cfef CMP EDI,0x2 */
        uint32_t a_ = c->r[7], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47cff2u; recomp_jump(c, 0x47d022u); return; }  /* 0047cff2 JNE 0x47d022 */
    c->eip = 0x47cff2u; recomp_jump(c, 0x47cff4u); return;
}
__attribute__((noinline)) void fn_0047cff4(X86 *RECOMP_CTX c) {
    {   /* 0047cff4 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[6] + 0xcu))) & 0xffffu);  /* 0047cff6 MOV CX,word ptr [ESI + 0xc] */
    {   /* 0047cffa XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[6] + 0x8u))) & 0xffffu);  /* 0047cffc MOV DX,word ptr [ESI + 0x8] */
    {   /* 0047d000 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 0047d001 MOV ECX,dword ptr [ESP + 0x44] */
    {   /* 0047d005 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d006 CALL 0x4e6cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d00bu);
        recomp_call(c, 0x4e6cc0u);
    }
    c->eip = 0x47d006u; recomp_jump(c, 0x47d00bu); return;
}
__attribute__((noinline)) void fn_0047d00b(X86 *RECOMP_CTX c) {
    {   /* 0047d00b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d00du; recomp_jump(c, 0x47d1a3u); return; }  /* 0047d00d JE 0x47d1a3 */
    c->eip = 0x47d00du; recomp_jump(c, 0x47d013u); return;
}
__attribute__((noinline)) void fn_0047d013(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb650u)) & 0xffu);  /* 0047d013 MOV AL,byte ptr [0xadb650] */
    {   /* 0047d018 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d01au; recomp_jump(c, 0x47d1a3u); return; }  /* 0047d01a JE 0x47d1a3 */
    c->eip = 0x47d01au; recomp_jump(c, 0x47d020u); return;
}
__attribute__((noinline)) void fn_0047d020(X86 *RECOMP_CTX c) {
    c->eip = 0x47d020u; recomp_jump(c, 0x47d059u); return;  /* 0047d020 JMP 0x47d059 */
}
__attribute__((noinline)) void fn_0047d022(X86 *RECOMP_CTX c) {
    {   /* 0047d022 CMP EDI,0x1 */
        uint32_t a_ = c->r[7], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d025u; recomp_jump(c, 0x47d036u); return; }  /* 0047d025 JNE 0x47d036 */
    c->eip = 0x47d025u; recomp_jump(c, 0x47d027u); return;
}
__attribute__((noinline)) void fn_0047d027(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb680u)) & 0xffu);  /* 0047d027 MOV AL,byte ptr [0xadb680] */
    {   /* 0047d02c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d02eu; recomp_jump(c, 0x47d1a3u); return; }  /* 0047d02e JE 0x47d1a3 */
    c->eip = 0x47d02eu; recomp_jump(c, 0x47d034u); return;
}
__attribute__((noinline)) void fn_0047d034(X86 *RECOMP_CTX c) {
    c->eip = 0x47d034u; recomp_jump(c, 0x47d059u); return;  /* 0047d034 JMP 0x47d059 */
}
__attribute__((noinline)) void fn_0047d036(X86 *RECOMP_CTX c) {
    {   /* 0047d036 CMP EDI,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x47d039u; recomp_jump(c, 0x47d059u); return; }  /* 0047d039 JNE 0x47d059 */
    c->eip = 0x47d039u; recomp_jump(c, 0x47d03bu); return;
}
__attribute__((noinline)) void fn_0047d03b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb650u)) & 0xffu);  /* 0047d03b MOV AL,byte ptr [0xadb650] */
    {   /* 0047d040 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d042u; recomp_jump(c, 0x47d04bu); return; }  /* 0047d042 JNE 0x47d04b */
    c->eip = 0x47d042u; recomp_jump(c, 0x47d044u); return;
}
__attribute__((noinline)) void fn_0047d044(X86 *RECOMP_CTX c) {
    c->r[7] = 0x1u;  /* 0047d044 MOV EDI,0x1 */
    c->eip = 0x47d049u; recomp_jump(c, 0x47d059u); return;  /* 0047d049 JMP 0x47d059 */
}
__attribute__((noinline)) void fn_0047d04b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb680u)) & 0xffu);  /* 0047d04b MOV AL,byte ptr [0xadb680] */
    {   /* 0047d050 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d052u; recomp_jump(c, 0x47d059u); return; }  /* 0047d052 JNE 0x47d059 */
    c->eip = 0x47d052u; recomp_jump(c, 0x47d054u); return;
}
__attribute__((noinline)) void fn_0047d054(X86 *RECOMP_CTX c) {
    c->r[7] = 0x2u;  /* 0047d054 MOV EDI,0x2 */
    c->eip = 0x47d054u; recomp_jump(c, 0x47d059u); return;
}
__attribute__((noinline)) void fn_0047d059(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8544u);  /* 0047d059 MOV ECX,dword ptr [0xad8544] */
    {   /* 0047d05f CMP EBP,ECX */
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
    if (c->eflags_cf) { c->eip = 0x47d061u; recomp_jump(c, 0x47d085u); return; }  /* 0047d061 JB 0x47d085 */
    c->eip = 0x47d061u; recomp_jump(c, 0x47d063u); return;
}
__attribute__((noinline)) void fn_0047d063(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad84c0u);  /* 0047d063 MOV EAX,dword ptr [0xad84c0] */
    {   /* 0047d068 ADD EAX,ECX */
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
    {   /* 0047d06a CMP EBP,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x47d06cu; recomp_jump(c, 0x47d085u); return; }  /* 0047d06c JAE 0x47d085 */
    c->eip = 0x47d06cu; recomp_jump(c, 0x47d06eu); return;
}
__attribute__((noinline)) void fn_0047d06e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0047d06e MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0047d072 CMP EDX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x47d074u; recomp_jump(c, 0x47d089u); return; }  /* 0047d074 JB 0x47d089 */
    c->eip = 0x47d074u; recomp_jump(c, 0x47d076u); return;
}
__attribute__((noinline)) void fn_0047d076(X86 *RECOMP_CTX c) {
    {   /* 0047d076 CMP EDX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x47d078u; recomp_jump(c, 0x47d089u); return; }  /* 0047d078 JAE 0x47d089 */
    c->eip = 0x47d078u; recomp_jump(c, 0x47d07au); return;
}
__attribute__((noinline)) void fn_0047d07a(X86 *RECOMP_CTX c) {
    {   /* 0047d07a CMP EDI,0x1 */
        uint32_t a_ = c->r[7], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d07du; recomp_jump(c, 0x47d1a3u); return; }  /* 0047d07d JE 0x47d1a3 */
    c->eip = 0x47d07du; recomp_jump(c, 0x47d083u); return;
}
__attribute__((noinline)) void fn_0047d083(X86 *RECOMP_CTX c) {
    c->eip = 0x47d083u; recomp_jump(c, 0x47d089u); return;  /* 0047d083 JMP 0x47d089 */
}
__attribute__((noinline)) void fn_0047d085(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0047d085 MOV EDX,dword ptr [ESP + 0x10] */
    c->eip = 0x47d085u; recomp_jump(c, 0x47d089u); return;
}
__attribute__((noinline)) void fn_0047d089(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0047d089 MOV EAX,dword ptr [EBX] */
    {   /* 0047d08b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d08du; recomp_jump(c, 0x47d0cfu); return; }  /* 0047d08d JNE 0x47d0cf */
    c->eip = 0x47d08du; recomp_jump(c, 0x47d08fu); return;
}
__attribute__((noinline)) void fn_0047d08f(X86 *RECOMP_CTX c) {
    {   /* 0047d08f PUSH 0x280 */
        uint32_t v_ = 0x280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d094 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d099u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47d094u; recomp_jump(c, 0x47d099u); return;
}
__attribute__((noinline)) void fn_0047d099(X86 *RECOMP_CTX c) {
    {   /* 0047d099 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0047d09c MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 0047d0a0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 0047d0a2 MOV dword ptr [ESP + 0x38],0x0 */
    if (c->eflags_zf) { c->eip = 0x47d0aau; recomp_jump(c, 0x47d0b7u); return; }  /* 0047d0aa JE 0x47d0b7 */
    c->eip = 0x47d0aau; recomp_jump(c, 0x47d0acu); return;
}
__attribute__((noinline)) void fn_0047d0ac(X86 *RECOMP_CTX c) {
    {   /* 0047d0ac PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0047d0ae MOV ECX,EAX */
    {   /* 0047d0b0 CALL 0x702600 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d0b5u);
        recomp_call(c, 0x702600u);
    }
    c->eip = 0x47d0b0u; recomp_jump(c, 0x47d0b5u); return;
}
__attribute__((noinline)) void fn_0047d0b5(X86 *RECOMP_CTX c) {
    c->eip = 0x47d0b5u; recomp_jump(c, 0x47d0b9u); return;  /* 0047d0b5 JMP 0x47d0b9 */
}
__attribute__((noinline)) void fn_0047d0b7(X86 *RECOMP_CTX c) {
    {   /* 0047d0b7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47d0b7u; recomp_jump(c, 0x47d0b9u); return;
}
__attribute__((noinline)) void fn_0047d0b9(X86 *RECOMP_CTX c) {
    {   /* 0047d0b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0047d0ba MOV ECX,EBX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0xffffffffu));  /* 0047d0bc MOV dword ptr [ESP + 0x3c],0xffffffff */
    {   /* 0047d0c4 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d0c9u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x47d0c4u; recomp_jump(c, 0x47d0c9u); return;
}
__attribute__((noinline)) void fn_0047d0c9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0047d0c9 MOV EDX,dword ptr [ESP + 0x10] */
    c->eip = 0x47d0cdu; recomp_jump(c, 0x47d0d6u); return;  /* 0047d0cd JMP 0x47d0d6 */
}
__attribute__((noinline)) void fn_0047d0cf(X86 *RECOMP_CTX c) {
    {   /* 0047d0cf AND byte ptr [EAX + 0x100],0xfe */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xfeu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47d0cfu; recomp_jump(c, 0x47d0d6u); return;
}
__attribute__((noinline)) void fn_0047d0d6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8544u);  /* 0047d0d6 MOV ECX,dword ptr [0xad8544] */
    {   /* 0047d0dc CMP EBP,ECX */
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
    if (c->eflags_cf) { c->eip = 0x47d0deu; recomp_jump(c, 0x47d101u); return; }  /* 0047d0de JB 0x47d101 */
    c->eip = 0x47d0deu; recomp_jump(c, 0x47d0e0u); return;
}
__attribute__((noinline)) void fn_0047d0e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad84c0u);  /* 0047d0e0 MOV EAX,dword ptr [0xad84c0] */
    {   /* 0047d0e5 ADD EAX,ECX */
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
    {   /* 0047d0e7 CMP EBP,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x47d0e9u; recomp_jump(c, 0x47d101u); return; }  /* 0047d0e9 JAE 0x47d101 */
    c->eip = 0x47d0e9u; recomp_jump(c, 0x47d0ebu); return;
}
__attribute__((noinline)) void fn_0047d0eb(X86 *RECOMP_CTX c) {
    {   /* 0047d0eb CMP EDX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x47d0edu; recomp_jump(c, 0x47d101u); return; }  /* 0047d0ed JB 0x47d101 */
    c->eip = 0x47d0edu; recomp_jump(c, 0x47d0efu); return;
}
__attribute__((noinline)) void fn_0047d0ef(X86 *RECOMP_CTX c) {
    {   /* 0047d0ef CMP EDX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x47d0f1u; recomp_jump(c, 0x47d101u); return; }  /* 0047d0f1 JAE 0x47d101 */
    c->eip = 0x47d0f1u; recomp_jump(c, 0x47d0f3u); return;
}
__attribute__((noinline)) void fn_0047d0f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0047d0f3 MOV EAX,dword ptr [EBX] */
    {   /* 0047d0f5 OR byte ptr [EAX + 0x100],0x1 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = 0x2u;  /* 0047d0fc MOV EDI,0x2 */
    c->eip = 0x47d0fcu; recomp_jump(c, 0x47d101u); return;
}
__attribute__((noinline)) void fn_0047d101(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0047d101 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0047d105 CDQ */
    c->r[1] = c->r[0];  /* 0047d106 MOV ECX,EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0047d108 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0047d10c XOR ECX,EDX */
        uint32_t r_ = (c->r[1] ^ c->r[2]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d10e SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0047d110 CDQ */
    {   /* 0047d111 XOR EAX,EDX */
        uint32_t r_ = (c->r[0] ^ c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d113 SUB EAX,EDX */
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
    {   /* 0047d115 CMP ECX,EAX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x47d117u; recomp_jump(c, 0x47d11bu); return; }  /* 0047d117 JBE 0x47d11b */
    c->eip = 0x47d117u; recomp_jump(c, 0x47d119u); return;
}
__attribute__((noinline)) void fn_0047d119(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0047d119 MOV EAX,ECX */
    c->eip = 0x47d119u; recomp_jump(c, 0x47d11bu); return;
}
__attribute__((noinline)) void fn_0047d11b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0047d11b MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0047d11f ADD ECX,0x2 */
        uint32_t a_ = c->r[1], b_ = 0x2u;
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
    {   /* 0047d122 CMP EAX,ECX */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x47d124u; recomp_jump(c, 0x47d12au); return; }  /* 0047d124 JA 0x47d12a */
    c->eip = 0x47d124u; recomp_jump(c, 0x47d126u); return;
}
__attribute__((noinline)) void fn_0047d126(X86 *RECOMP_CTX c) {
    {   /* 0047d126 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47d128u; recomp_jump(c, 0x47d13bu); return;  /* 0047d128 JMP 0x47d13b */
}
__attribute__((noinline)) void fn_0047d12a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0047d12a MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 0047d12e ADD EDX,0x4 */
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
    {   /* 0047d131 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d133 CMP EAX,EDX */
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
    c->r[1] = (c->r[1] & 0xffffff00u) | ((((!c->eflags_cf && !c->eflags_zf)) ? 1u : 0u) & 0xffu);  /* 0047d135 SETA CL */
    {   /* 0047d138 INC ECX */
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
    c->r[5] = c->r[1];  /* 0047d139 MOV EBP,ECX */
    c->eip = 0x47d139u; recomp_jump(c, 0x47d13bu); return;
}
__attribute__((noinline)) void fn_0047d13b(X86 *RECOMP_CTX c) {
    {   /* 0047d13b CMP EDI,0x2 */
        uint32_t a_ = c->r[7], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d13eu; recomp_jump(c, 0x47d160u); return; }  /* 0047d13e JE 0x47d160 */
    c->eip = 0x47d13eu; recomp_jump(c, 0x47d140u); return;
}
__attribute__((noinline)) void fn_0047d140(X86 *RECOMP_CTX c) {
    {   /* 0047d140 CMP EDI,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x47d143u; recomp_jump(c, 0x47d162u); return; }  /* 0047d143 JNE 0x47d162 */
    c->eip = 0x47d143u; recomp_jump(c, 0x47d145u); return;
}
__attribute__((noinline)) void fn_0047d145(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0047d145 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0047d149 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[6] + 0xcu))) & 0xffffu);  /* 0047d14b MOV DX,word ptr [ESI + 0xc] */
    {   /* 0047d14f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x8u))) & 0xffffu);  /* 0047d151 MOV AX,word ptr [ESI + 0x8] */
    {   /* 0047d155 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d156 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d157 CALL 0x4e6cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d15cu);
        recomp_call(c, 0x4e6cc0u);
    }
    c->eip = 0x47d157u; recomp_jump(c, 0x47d15cu); return;
}
__attribute__((noinline)) void fn_0047d15c(X86 *RECOMP_CTX c) {
    {   /* 0047d15c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d15eu; recomp_jump(c, 0x47d162u); return; }  /* 0047d15e JE 0x47d162 */
    c->eip = 0x47d15eu; recomp_jump(c, 0x47d160u); return;
}
__attribute__((noinline)) void fn_0047d160(X86 *RECOMP_CTX c) {
    {   /* 0047d160 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47d160u; recomp_jump(c, 0x47d162u); return;
}
__attribute__((noinline)) void fn_0047d162(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0047d162 MOV ECX,dword ptr [EBX] */
    c->r[2] = rd32(0xad8578u);  /* 0047d164 MOV EDX,dword ptr [0xad8578] */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0047d16a MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0047d16d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d16e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d16f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0047d170 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0047d173 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x50u));  /* 0047d174 MOV EDX,dword ptr [ESP + 0x50] */
    {   /* 0047d178 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d179 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xadad80u);  /* 0047d17a MOV ECX,dword ptr [0xadad80] */
    {   /* 0047d180 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d181 CALL 0x4b45e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d186u);
        recomp_call(c, 0x4b45e0u);
    }
    c->eip = 0x47d181u; recomp_jump(c, 0x47d186u); return;
}
__attribute__((noinline)) void fn_0047d186(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0047d186 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0047d189 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 0047d18c MOV EDX,dword ptr [ESP + 0x40] */
    {   /* 0047d190 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d191 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0047d192 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0047d196 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d197 CALL 0x47cbf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d19cu);
        recomp_call(c, 0x47cbf0u);
    }
    c->eip = 0x47d197u; recomp_jump(c, 0x47d19cu); return;
}
__attribute__((noinline)) void fn_0047d19c(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x24u));  /* 0047d19c MOV EBP,dword ptr [ESP + 0x24] */
    wr8(c->r[6], (uint8_t)(0x1u));  /* 0047d1a0 MOV byte ptr [ESI],0x1 */
    c->eip = 0x47d1a0u; recomp_jump(c, 0x47d1a3u); return;
}
__attribute__((noinline)) void fn_0047d1a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0047d1a3 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0047d1a7 MOV ESI,dword ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0047d1ab MOV EAX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0047d1af MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 0047d1b2 INC ECX */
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
    {   /* 0047d1b3 DEC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d1b4 CMP ECX,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0047d1b6 MOV dword ptr [ESP + 0x10],ECX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0047d1ba MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_cf) { c->eip = 0x47d1beu; recomp_jump(c, 0x47ce40u); return; }  /* 0047d1be JB 0x47ce40 */
    c->eip = 0x47d1beu; recomp_jump(c, 0x47d1c4u); return;
}
__attribute__((noinline)) void fn_0047d1c4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0047d1c4 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0047d1c8 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0047d1cc MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 0047d1cf INC EBP */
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
    {   /* 0047d1d0 DEC EDX */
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
    {   /* 0047d1d1 CMP EBP,EAX */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[5]));  /* 0047d1d3 MOV dword ptr [ESP + 0x24],EBP */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0047d1d7 MOV dword ptr [ESP + 0x1c],EDX */
    if (c->eflags_cf) { c->eip = 0x47d1dbu; recomp_jump(c, 0x47ce20u); return; }  /* 0047d1db JB 0x47ce20 */
    c->eip = 0x47d1dbu; recomp_jump(c, 0x47d1e1u); return;
}
__attribute__((noinline)) void fn_0047d1e1(X86 *RECOMP_CTX c) {
    {   /* 0047d1e1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047d1e2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x47d1e2u; recomp_jump(c, 0x47d1e3u); return;
}
__attribute__((noinline)) void fn_0047d1e3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8578u);  /* 0047d1e3 MOV ECX,dword ptr [0xad8578] */
    {   /* 0047d1e9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d1eb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d1ed CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d1f2u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x47d1edu; recomp_jump(c, 0x47d1f2u); return;
}
__attribute__((noinline)) void fn_0047d1f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8578u);  /* 0047d1f2 MOV ECX,dword ptr [0xad8578] */
    {   /* 0047d1f8 CALL 0x6fd410 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d1fdu);
        recomp_call(c, 0x6fd410u);
    }
    c->eip = 0x47d1f8u; recomp_jump(c, 0x47d1fdu); return;
}
__attribute__((noinline)) void fn_0047d1fd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad8578u);  /* 0047d1fd MOV EDX,dword ptr [0xad8578] */
    c->r[1] = rd32((c->r[2] + 0x104u));  /* 0047d203 MOV ECX,dword ptr [EDX + 0x104] */
    {   /* 0047d209 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d20b CALL 0x6fd340 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d210u);
        recomp_call(c, 0x6fd340u);
    }
    c->eip = 0x47d20bu; recomp_jump(c, 0x47d210u); return;
}
__attribute__((noinline)) void fn_0047d210(X86 *RECOMP_CTX c) {
    {   /* 0047d210 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d211 PUSH 0xb4f988 */
        uint32_t v_ = 0xb4f988u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d216 CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d21bu);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x47d216u; recomp_jump(c, 0x47d21bu); return;
}
__attribute__((noinline)) void fn_0047d21b(X86 *RECOMP_CTX c) {
    {   /* 0047d21b ADD ESP,0x8 */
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
    {   /* 0047d21e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d220 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x47d221u; recomp_jump(c, 0x47d287u); return; }  /* 0047d221 JE 0x47d287 */
    c->eip = 0x47d221u; recomp_jump(c, 0x47d223u); return;
}
__attribute__((noinline)) void fn_0047d223(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x180u)));  /* 0047d223 FLD float ptr [EAX + 0x180] */
    c->r[0] = rd32((c->r[0] + 0x184u));  /* 0047d229 MOV EAX,dword ptr [EAX + 0x184] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0047d22f MOV dword ptr [ESP + 0x34],EAX */
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0047d233 FLD float ptr [ESP + 0x34] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0047d237 FSUB ST1 */
    {   /* 0047d239 FMUL double ptr [0x9f94c8] */
        double v_ = rdf64(0x9f94c8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0047d23f FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xad84e8u));  /* 0047d241 FLD float ptr [0xad84e8] */
    {   /* 0047d247 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047d249 FNSTSW AX */
    {   /* 0047d24b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x47d24eu; recomp_jump(c, 0x47d258u); return; }  /* 0047d24e JP 0x47d258 */
    c->eip = 0x47d24eu; recomp_jump(c, 0x47d250u); return;
}
__attribute__((noinline)) void fn_0047d250(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0047d250 FSTP ST0 */
    fpush(c, (double)rdf32(0xad84e8u));  /* 0047d252 FLD float ptr [0xad84e8] */
    c->eip = 0x47d252u; recomp_jump(c, 0x47d258u); return;
}
__attribute__((noinline)) void fn_0047d258(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad84ecu));  /* 0047d258 FLD float ptr [0xad84ec] */
    {   /* 0047d25e FCOMP float ptr [ESP + 0x34] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x34u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047d262 FNSTSW AX */
    {   /* 0047d264 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x47d267u; recomp_jump(c, 0x47d271u); return; }  /* 0047d267 JP 0x47d271 */
    c->eip = 0x47d267u; recomp_jump(c, 0x47d269u); return;
}
__attribute__((noinline)) void fn_0047d269(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad84ecu));  /* 0047d269 FLD float ptr [0xad84ec] */
    c->eip = 0x47d26fu; recomp_jump(c, 0x47d275u); return;  /* 0047d26f JMP 0x47d275 */
}
__attribute__((noinline)) void fn_0047d271(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0047d271 FLD float ptr [ESP + 0x34] */
    c->eip = 0x47d271u; recomp_jump(c, 0x47d275u); return;
}
__attribute__((noinline)) void fn_0047d275(X86 *RECOMP_CTX c) {
    fpush_st(c, 1);  /* 0047d275 FLD ST1 */
    {   /* 0047d277 FSTP float ptr [0xad2044] */
        wrf32(0xad2044u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0047d27d FSUB ST1 */
    {   /* 0047d27f FSTP float ptr [0xad2048] */
        wrf32(0xad2048u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0047d285 FSTP ST0 */
    c->eip = 0x47d285u; recomp_jump(c, 0x47d287u); return;
}
__attribute__((noinline)) void fn_0047d287(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0047d287 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0047d28b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047d28c MOV dword ptr FS:[0x0],ECX */
    {   /* 0047d293 ADD ESP,0x2c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047d296 RET 0x4 */
}
__attribute__((noinline)) void fn_0047d2a0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0047d2a0 FLD float ptr [ESP + 0x4] */
    {   /* 0047d2a4 SUB ESP,0x8 */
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
    {   /* 0047d2a7 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0047d2aa CALL 0x963390 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d2afu);
        recomp_call(c, 0x963390u);
    }
    c->eip = 0x47d2aau; recomp_jump(c, 0x47d2afu); return;
}
__attribute__((noinline)) void fn_0047d2af(X86 *RECOMP_CTX c) {
    {   /* 0047d2af ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d2b2 RET */
}
__attribute__((noinline)) void fn_0047d2c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0047d2c0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0047d2c4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d2c6 PUSH 0xaafd30 */
        uint32_t v_ = 0xaafd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d2cb PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d2d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d2d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d2d3 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47d2d8u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47d2d3u; recomp_jump(c, 0x47d2d8u); return;
}
__attribute__((noinline)) void fn_0047d2d8(X86 *RECOMP_CTX c) {
    {   /* 0047d2d8 ADD ESP,0x14 */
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
    {   /* 0047d2db TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d2ddu; recomp_jump(c, 0x47d2e4u); return; }  /* 0047d2dd JE 0x47d2e4 */
    c->eip = 0x47d2ddu; recomp_jump(c, 0x47d2dfu); return;
}
__attribute__((noinline)) void fn_0047d2df(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[0] + 0x8u)));  /* 0047d2df MOVZX EAX,word ptr [EAX + 0x8] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d2e3 RET */
}
__attribute__((noinline)) void fn_0047d2e4(X86 *RECOMP_CTX c) {
    {   /* 0047d2e4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d2e6 RET */
}
__attribute__((noinline)) void fn_0047d2f0(X86 *RECOMP_CTX c) {
    {   /* 0047d2f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0047d2f1 FLD float ptr [ESP + 0x8] */
    {   /* 0047d2f5 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d2fau);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47d2f5u; recomp_jump(c, 0x47d2fau); return;
}
__attribute__((noinline)) void fn_0047d2fa(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 0047d2fa MOV dword ptr [ESP],EAX */
    fpush_int(c, (int32_t)rd32(c->r[4]));  /* 0047d2fd FILD dword ptr [ESP] */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0047d300 FLD float ptr [ESP + 0x8] */
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 0047d304 FSUBR ST1 */
    {   /* 0047d306 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047d30c FNSTSW AX */
    {   /* 0047d30e TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d311u; recomp_jump(c, 0x47d319u); return; }  /* 0047d311 JE 0x47d319 */
    c->eip = 0x47d311u; recomp_jump(c, 0x47d313u); return;
}
__attribute__((noinline)) void fn_0047d313(X86 *RECOMP_CTX c) {
    {   /* 0047d313 FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x47d313u; recomp_jump(c, 0x47d319u); return;
}
__attribute__((noinline)) void fn_0047d319(X86 *RECOMP_CTX c) {
    {   /* 0047d319 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d31a RET */
}
__attribute__((noinline)) void fn_0047d320(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0047d320 FLD float ptr [ESP + 0x4] */
    {   /* 0047d324 FDIV float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    fpush_st(c, 0);  /* 0047d328 FLD ST0 */
    {   /* 0047d32a CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d32fu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47d32au; recomp_jump(c, 0x47d32fu); return;
}
__attribute__((noinline)) void fn_0047d32f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0047d32f MOV ECX,EAX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 0047d331 MOV dword ptr [ESP + 0x4],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x4u)));  /* 0047d335 FILD dword ptr [ESP + 0x4] */
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 0047d339 FSUBR ST1 */
    {   /* 0047d33b FCOMP float ptr [0x9eb534] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb534u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047d341 FNSTSW AX */
    fdrop(c);  /* 0047d343 FSTP ST0 */
    {   /* 0047d345 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x47d348u; recomp_jump(c, 0x47d35bu); return; }  /* 0047d348 JP 0x47d35b */
    c->eip = 0x47d348u; recomp_jump(c, 0x47d34au); return;
}
__attribute__((noinline)) void fn_0047d34a(X86 *RECOMP_CTX c) {
    {   /* 0047d34a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d34c ADD ECX,EAX */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 0047d34e MOV dword ptr [ESP + 0x4],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x4u)));  /* 0047d352 FILD dword ptr [ESP + 0x4] */
    {   /* 0047d356 FMUL float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d35a RET */
}
__attribute__((noinline)) void fn_0047d35b(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0047d35b MOV EAX,0x1 */
    {   /* 0047d360 ADD ECX,EAX */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 0047d362 MOV dword ptr [ESP + 0x4],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x4u)));  /* 0047d366 FILD dword ptr [ESP + 0x4] */
    {   /* 0047d36a FMUL float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d36e RET */
}
__attribute__((noinline)) void fn_0047d370(X86 *RECOMP_CTX c) {
    {   /* 0047d370 TEST byte ptr [ECX + 0x7c],0x2 */
        uint32_t r_ = (rd8((c->r[1] + 0x7cu)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d374u; recomp_jump(c, 0x47d388u); return; }  /* 0047d374 JE 0x47d388 */
    c->eip = 0x47d374u; recomp_jump(c, 0x47d376u); return;
}
__attribute__((noinline)) void fn_0047d376(X86 *RECOMP_CTX c) {
    {   /* 0047d376 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 0047d379 CALL 0x4144d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d37eu);
        recomp_call(c, 0x4144d0u);
    }
    c->eip = 0x47d379u; recomp_jump(c, 0x47d37eu); return;
}
__attribute__((noinline)) void fn_0047d37e(X86 *RECOMP_CTX c) {
    {   /* 0047d37e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d380u; recomp_jump(c, 0x47d388u); return; }  /* 0047d380 JNE 0x47d388 */
    c->eip = 0x47d380u; recomp_jump(c, 0x47d382u); return;
}
__attribute__((noinline)) void fn_0047d382(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0047d382 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d387 RET */
}
__attribute__((noinline)) void fn_0047d388(X86 *RECOMP_CTX c) {
    {   /* 0047d388 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d38a RET */
}
__attribute__((noinline)) void fn_0047d390(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0047d390 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0047d393 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d394 CALL 0x4699a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d399u);
        recomp_call(c, 0x4699a0u);
    }
    c->eip = 0x47d394u; recomp_jump(c, 0x47d399u); return;
}
__attribute__((noinline)) void fn_0047d399(X86 *RECOMP_CTX c) {
    {   /* 0047d399 ADD ESP,0x4 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d39c RET */
}
__attribute__((noinline)) void fn_0047d3a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0047d3a0 MOV EAX,dword ptr [ECX + 0x8] */
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x4u)));  /* 0047d3a3 MOVZX EAX,byte ptr [EAX + 0x4] */
    {   /* 0047d3a7 ADD EAX,-0x13 */
        uint32_t a_ = c->r[0], b_ = 0xffffffedu;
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
    {   /* 0047d3aa CMP EAX,0x15 */
        uint32_t a_ = c->r[0], b_ = 0x15u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x47d3adu; recomp_jump(c, 0x47d3cfu); return; }  /* 0047d3ad JA 0x47d3cf */
    c->eip = 0x47d3adu; recomp_jump(c, 0x47d3afu); return;
}
__attribute__((noinline)) void fn_0047d3af(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x47d3e8u)));  /* 0047d3af MOVZX ECX,byte ptr [EAX + 0x47d3e8] */
    {   /* 0047d3b6 JMP dword ptr [ECX*0x4 + 0x47d3d8] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x47d3d8u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0047d3bd(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0047d3bd MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d3c2 RET */
}
__attribute__((noinline)) void fn_0047d3c3(X86 *RECOMP_CTX c) {
    c->r[0] = 0x2u;  /* 0047d3c3 MOV EAX,0x2 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d3c8 RET */
}
__attribute__((noinline)) void fn_0047d3c9(X86 *RECOMP_CTX c) {
    c->r[0] = 0x4u;  /* 0047d3c9 MOV EAX,0x4 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d3ce RET */
}
__attribute__((noinline)) void fn_0047d3cf(X86 *RECOMP_CTX c) {
    c->r[0] = 0x8u;  /* 0047d3cf MOV EAX,0x8 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d3d4 RET */
}
__attribute__((noinline)) void fn_0047d400(X86 *RECOMP_CTX c) {
    {   /* 0047d400 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d401 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d402 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d404 PUSH 0xaaf884 */
        uint32_t v_ = 0xaaf884u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047d409 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0047d40b MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0047d40e PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d413 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d415 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xbf800000u));  /* 0047d416 MOV dword ptr [ESP + 0x18],0xbf800000 */
    {   /* 0047d41e CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47d423u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47d41eu; recomp_jump(c, 0x47d423u); return;
}
__attribute__((noinline)) void fn_0047d423(X86 *RECOMP_CTX c) {
    {   /* 0047d423 ADD ESP,0x14 */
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
    {   /* 0047d426 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d428u; recomp_jump(c, 0x47d448u); return; }  /* 0047d428 JE 0x47d448 */
    c->eip = 0x47d428u; recomp_jump(c, 0x47d42au); return;
}
__attribute__((noinline)) void fn_0047d42a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0047d42a MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 0047d42d MOV dword ptr [ESP + 0x4],ECX */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0047d431 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 0047d434 MOV EDX,dword ptr [ECX] */
    {   /* 0047d436 CALL dword ptr [EDX + 0x78] */
        uint32_t t_ = rd32((c->r[2] + 0x78u));
        c->r[4] -= 4; wr32(c->r[4], 0x47d439u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47d436u; recomp_jump(c, 0x47d439u); return;
}
__attribute__((noinline)) void fn_0047d439(X86 *RECOMP_CTX c) {
    {   /* 0047d439 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d43bu; recomp_jump(c, 0x47d448u); return; }  /* 0047d43b JE 0x47d448 */
    c->eip = 0x47d43bu; recomp_jump(c, 0x47d43du); return;
}
__attribute__((noinline)) void fn_0047d43d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0047d43d FLD float ptr [0xa60f94] */
    {   /* 0047d443 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047d444 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047d445 RET 0xc */
}
__attribute__((noinline)) void fn_0047d448(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0047d448 FLD float ptr [ESP + 0x4] */
    {   /* 0047d44c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047d44d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047d44e RET 0xc */
}
__attribute__((noinline)) void fn_0047d460(X86 *RECOMP_CTX c) {
    c->r[0] = 0xbf800000u;  /* 0047d460 MOV EAX,0xbf800000 */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0047d465 MOV dword ptr [ECX + 0x8],EAX */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 0047d468 MOV dword ptr [ECX + 0xc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d46b RET */
}
__attribute__((noinline)) void fn_0047d470(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0047d470 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0047d474 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047d475 MOV ESI,ECX */
    {   /* 0047d477 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0047d479 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0047d47c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d481u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47d47cu; recomp_jump(c, 0x47d481u); return;
}
__attribute__((noinline)) void fn_0047d481(X86 *RECOMP_CTX c) {
    {   /* 0047d481 ADD ESP,0x4 */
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
    {   /* 0047d484 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d486u; recomp_jump(c, 0x47d4a4u); return; }  /* 0047d486 JE 0x47d4a4 */
    c->eip = 0x47d486u; recomp_jump(c, 0x47d488u); return;
}
__attribute__((noinline)) void fn_0047d488(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0047d488 MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0047d48c MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0047d492 MOV dword ptr [EAX + 0x4],0x0 */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0047d499 MOV dword ptr [ESI],EAX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0047d49b MOV dword ptr [ESI + 0x4],ECX */
    c->r[0] = c->r[6];  /* 0047d49e MOV EAX,ESI */
    {   /* 0047d4a0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0047d4a1 RET 0x8 */
}
__attribute__((noinline)) void fn_0047d4a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0047d4a4 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0047d4a8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0047d4aa MOV dword ptr [ESI],EAX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0047d4ac MOV dword ptr [ESI + 0x4],ECX */
    c->r[0] = c->r[6];  /* 0047d4af MOV EAX,ESI */
    {   /* 0047d4b1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0047d4b2 RET 0x8 */
}
__attribute__((noinline)) void fn_0047d4c0(X86 *RECOMP_CTX c) {
    {   /* 0047d4c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047d4c1 MOV ESI,ECX */
    c->r[1] = rd32(c->r[6]);  /* 0047d4c3 MOV ECX,dword ptr [ESI] */
    {   /* 0047d4c5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d4c7u; recomp_jump(c, 0x47d4ceu); return; }  /* 0047d4c7 JE 0x47d4ce */
    c->eip = 0x47d4c7u; recomp_jump(c, 0x47d4c9u); return;
}
__attribute__((noinline)) void fn_0047d4c9(X86 *RECOMP_CTX c) {
    {   /* 0047d4c9 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d4ceu);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x47d4c9u; recomp_jump(c, 0x47d4ceu); return;
}
__attribute__((noinline)) void fn_0047d4ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0047d4ce MOV EAX,dword ptr [ESI] */
    {   /* 0047d4d0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d4d1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d4d6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47d4d1u; recomp_jump(c, 0x47d4d6u); return;
}
__attribute__((noinline)) void fn_0047d4d6(X86 *RECOMP_CTX c) {
    {   /* 0047d4d6 ADD ESP,0x4 */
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
    wr32(c->r[6], (uint32_t)(0x0u));  /* 0047d4d9 MOV dword ptr [ESI],0x0 */
    {   /* 0047d4df POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d4e0 RET */
}
__attribute__((noinline)) void fn_0047d4f0(X86 *RECOMP_CTX c) {
    {   /* 0047d4f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d4f2 PUSH 0x97807b */
        uint32_t v_ = 0x97807bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0047d4f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0047d4fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0047d4fe MOV dword ptr FS:[0x0],ESP */
    {   /* 0047d505 SUB ESP,0x8 */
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
    {   /* 0047d508 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d509 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d50a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d50b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0047d50c MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0047d510 MOV EAX,dword ptr [EDI + 0x8] */
    c->r[6] = c->r[1];  /* 0047d513 MOV ESI,ECX */
    {   /* 0047d515 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0047d517 MOV dword ptr [ESP + 0x14],ESI */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0047d51b MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0047d51e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d523u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47d51eu; recomp_jump(c, 0x47d523u); return;
}
__attribute__((noinline)) void fn_0047d523(X86 *RECOMP_CTX c) {
    {   /* 0047d523 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d525 ADD ESP,0x4 */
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
    {   /* 0047d528 CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x47d52au; recomp_jump(c, 0x47d533u); return; }  /* 0047d52a JE 0x47d533 */
    c->eip = 0x47d52au; recomp_jump(c, 0x47d52cu); return;
}
__attribute__((noinline)) void fn_0047d52c(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 0047d52c MOV dword ptr [EAX],EBP */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 0047d52e MOV dword ptr [EAX + 0x4],EBP */
    c->eip = 0x47d531u; recomp_jump(c, 0x47d535u); return;  /* 0047d531 JMP 0x47d535 */
}
__attribute__((noinline)) void fn_0047d533(X86 *RECOMP_CTX c) {
    {   /* 0047d533 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47d533u; recomp_jump(c, 0x47d535u); return;
}
__attribute__((noinline)) void fn_0047d535(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0047d535 MOV dword ptr [ESI],EAX */
    c->r[3] = rd32(c->r[7]);  /* 0047d537 MOV EBX,dword ptr [EDI] */
    {   /* 0047d539 CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d53bu; recomp_jump(c, 0x47d5bcu); return; }  /* 0047d53b JE 0x47d5bc */
    c->eip = 0x47d53bu; recomp_jump(c, 0x47d53du); return;
}
__attribute__((noinline)) void fn_0047d53d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0047d53d LEA ECX,dword ptr [ECX] */
    c->eip = 0x47d53du; recomp_jump(c, 0x47d540u); return;
}
__attribute__((noinline)) void fn_0047d540(X86 *RECOMP_CTX c) {
    {   /* 0047d540 CMP dword ptr [EBX],EBP */
        uint32_t ad_ = c->r[3];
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
    if (c->eflags_zf) { c->eip = 0x47d542u; recomp_jump(c, 0x47d5bcu); return; }  /* 0047d542 JE 0x47d5bc */
    c->eip = 0x47d542u; recomp_jump(c, 0x47d544u); return;
}
__attribute__((noinline)) void fn_0047d544(X86 *RECOMP_CTX c) {
    {   /* 0047d544 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d546 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d54bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47d546u; recomp_jump(c, 0x47d54bu); return;
}
__attribute__((noinline)) void fn_0047d54b(X86 *RECOMP_CTX c) {
    {   /* 0047d54b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0047d54e MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0047d552 CMP EAX,EBP */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[5]));  /* 0047d554 MOV dword ptr [ESP + 0x20],EBP */
    if (c->eflags_zf) { c->eip = 0x47d558u; recomp_jump(c, 0x47d565u); return; }  /* 0047d558 JE 0x47d565 */
    c->eip = 0x47d558u; recomp_jump(c, 0x47d55au); return;
}
__attribute__((noinline)) void fn_0047d55a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0047d55a MOV ECX,EAX */
    {   /* 0047d55c CALL 0x41fd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d561u);
        recomp_call(c, 0x41fd70u);
    }
    c->eip = 0x47d55cu; recomp_jump(c, 0x47d561u); return;
}
__attribute__((noinline)) void fn_0047d561(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0047d561 MOV EDI,EAX */
    c->eip = 0x47d563u; recomp_jump(c, 0x47d567u); return;  /* 0047d563 JMP 0x47d567 */
}
__attribute__((noinline)) void fn_0047d565(X86 *RECOMP_CTX c) {
    {   /* 0047d565 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47d565u; recomp_jump(c, 0x47d567u); return;
}
__attribute__((noinline)) void fn_0047d567(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0047d567 MOV ECX,dword ptr [EBX] */
    {   /* 0047d569 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047d56a MOV ECX,EDI */
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 0047d56c MOV dword ptr [ESP + 0x24],0xffffffff */
    {   /* 0047d574 CALL 0x426e20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d579u);
        recomp_call(c, 0x426e20u);
    }
    c->eip = 0x47d574u; recomp_jump(c, 0x47d579u); return;
}
__attribute__((noinline)) void fn_0047d579(X86 *RECOMP_CTX c) {
    {   /* 0047d579 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d57bu; recomp_jump(c, 0x47d5b5u); return; }  /* 0047d57b JE 0x47d5b5 */
    c->eip = 0x47d57bu; recomp_jump(c, 0x47d57du); return;
}
__attribute__((noinline)) void fn_0047d57d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[6]);  /* 0047d57d MOV ESI,dword ptr [ESI] */
    {   /* 0047d57f CMP dword ptr [ESI + 0x4],EBP */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x47d582u; recomp_jump(c, 0x47d58cu); return; }  /* 0047d582 JE 0x47d58c */
    c->eip = 0x47d582u; recomp_jump(c, 0x47d584u); return;
}
__attribute__((noinline)) void fn_0047d584(X86 *RECOMP_CTX c) {
L_0047d584: ;
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047d584 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047d587 CMP dword ptr [ESI + 0x4],EBP */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    if (!c->eflags_zf) { recomp_jump(c, 0x0047d584u); }  /* 0047d58a JNE 0x47d584 */
    c->eip = 0x47d58au; recomp_jump(c, 0x47d58cu); return;
}
__attribute__((noinline)) void fn_0047d58c(X86 *RECOMP_CTX c) {
    {   /* 0047d58c CMP dword ptr [ESI],EBP */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x47d58eu; recomp_jump(c, 0x47d5afu); return; }  /* 0047d58e JE 0x47d5af */
    c->eip = 0x47d58eu; recomp_jump(c, 0x47d590u); return;
}
__attribute__((noinline)) void fn_0047d590(X86 *RECOMP_CTX c) {
    {   /* 0047d590 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d592 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d597u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47d592u; recomp_jump(c, 0x47d597u); return;
}
__attribute__((noinline)) void fn_0047d597(X86 *RECOMP_CTX c) {
    {   /* 0047d597 ADD ESP,0x4 */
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
    {   /* 0047d59a CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x47d59cu; recomp_jump(c, 0x47d5a8u); return; }  /* 0047d59c JE 0x47d5a8 */
    c->eip = 0x47d59cu; recomp_jump(c, 0x47d59eu); return;
}
__attribute__((noinline)) void fn_0047d59e(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0047d59e MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 0047d5a0 MOV dword ptr [EAX + 0x4],EBP */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0047d5a3 MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x47d5a6u; recomp_jump(c, 0x47d5b1u); return;  /* 0047d5a6 JMP 0x47d5b1 */
}
__attribute__((noinline)) void fn_0047d5a8(X86 *RECOMP_CTX c) {
    {   /* 0047d5a8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0047d5aa MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x47d5adu; recomp_jump(c, 0x47d5b1u); return;  /* 0047d5ad JMP 0x47d5b1 */
}
__attribute__((noinline)) void fn_0047d5af(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0047d5af MOV dword ptr [ESI],EDI */
    c->eip = 0x47d5afu; recomp_jump(c, 0x47d5b1u); return;
}
__attribute__((noinline)) void fn_0047d5b1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0047d5b1 MOV ESI,dword ptr [ESP + 0x10] */
    c->eip = 0x47d5b1u; recomp_jump(c, 0x47d5b5u); return;
}
__attribute__((noinline)) void fn_0047d5b5(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0047d5b5 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0047d5b8 CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d5bau; recomp_jump(c, 0x47d540u); return; }  /* 0047d5ba JNE 0x47d540 */
    c->eip = 0x47d5bau; recomp_jump(c, 0x47d5bcu); return;
}
__attribute__((noinline)) void fn_0047d5bc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0047d5bc MOV EDX,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 0047d5c0 MOV EAX,dword ptr [EDX + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0047d5c3 MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0047d5c7 MOV dword ptr [ESI + 0x4],EAX */
    {   /* 0047d5ca POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0047d5cb MOV EAX,ESI */
    {   /* 0047d5cd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047d5ce POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047d5cf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047d5d0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0047d5d7 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047d5da RET 0x4 */
}
__attribute__((noinline)) void fn_0047d5e0(X86 *RECOMP_CTX c) {
    {   /* 0047d5e0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[1]);  /* 0047d5e1 MOV EDI,dword ptr [ECX] */
    {   /* 0047d5e3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d5e5u; recomp_jump(c, 0x47d60bu); return; }  /* 0047d5e5 JE 0x47d60b */
    c->eip = 0x47d5e5u; recomp_jump(c, 0x47d5e7u); return;
}
__attribute__((noinline)) void fn_0047d5e7(X86 *RECOMP_CTX c) {
    {   /* 0047d5e7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47d5e7u; recomp_jump(c, 0x47d5e8u); return;
}
__attribute__((noinline)) void fn_0047d5e8(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0047d5e8 MOV ESI,dword ptr [EDI] */
    {   /* 0047d5ea TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d5ecu; recomp_jump(c, 0x47d60au); return; }  /* 0047d5ec JE 0x47d60a */
    c->eip = 0x47d5ecu; recomp_jump(c, 0x47d5eeu); return;
}
__attribute__((noinline)) void fn_0047d5ee(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0047d5ee MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0047d5f1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047d5f3 MOV ECX,ESI */
    {   /* 0047d5f5 CALL 0x41caf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d5fau);
        recomp_call(c, 0x41caf0u);
    }
    c->eip = 0x47d5f5u; recomp_jump(c, 0x47d5fau); return;
}
__attribute__((noinline)) void fn_0047d5fa(X86 *RECOMP_CTX c) {
    {   /* 0047d5fa TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d5fcu; recomp_jump(c, 0x47d606u); return; }  /* 0047d5fc JE 0x47d606 */
    c->eip = 0x47d5fcu; recomp_jump(c, 0x47d5feu); return;
}
__attribute__((noinline)) void fn_0047d5fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0047d5fe MOV EAX,dword ptr [ESI] */
    {   /* 0047d600 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047d602 MOV ECX,ESI */
    {   /* 0047d604 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x47d606u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47d604u; recomp_jump(c, 0x47d606u); return;
}
__attribute__((noinline)) void fn_0047d606(X86 *RECOMP_CTX c) {
    {   /* 0047d606 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d608u; recomp_jump(c, 0x47d5e8u); return; }  /* 0047d608 JNE 0x47d5e8 */
    c->eip = 0x47d608u; recomp_jump(c, 0x47d60au); return;
}
__attribute__((noinline)) void fn_0047d60a(X86 *RECOMP_CTX c) {
    {   /* 0047d60a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x47d60au; recomp_jump(c, 0x47d60bu); return;
}
__attribute__((noinline)) void fn_0047d60b(X86 *RECOMP_CTX c) {
    {   /* 0047d60b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d60c RET */
}
__attribute__((noinline)) void fn_0047d610(X86 *RECOMP_CTX c) {
    {   /* 0047d610 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d611 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[1]);  /* 0047d612 MOV EDI,dword ptr [ECX] */
    {   /* 0047d614 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d616 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d618u; recomp_jump(c, 0x47d654u); return; }  /* 0047d618 JE 0x47d654 */
    c->eip = 0x47d618u; recomp_jump(c, 0x47d61au); return;
}
__attribute__((noinline)) void fn_0047d61a(X86 *RECOMP_CTX c) {
    {   /* 0047d61a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47d61bu; recomp_jump(c, 0x47d620u); return;  /* 0047d61b JMP 0x47d620 */
}
__attribute__((noinline)) void fn_0047d620(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0047d620 MOV ESI,dword ptr [EDI] */
    {   /* 0047d622 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d624u; recomp_jump(c, 0x47d653u); return; }  /* 0047d624 JE 0x47d653 */
    c->eip = 0x47d624u; recomp_jump(c, 0x47d626u); return;
}
__attribute__((noinline)) void fn_0047d626(X86 *RECOMP_CTX c) {
    {   /* 0047d626 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047d628 MOV ECX,ESI */
    {   /* 0047d62a CALL 0x41e5c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d62fu);
        recomp_call(c, 0x41e5c0u);
    }
    c->eip = 0x47d62au; recomp_jump(c, 0x47d62fu); return;
}
__attribute__((noinline)) void fn_0047d62f(X86 *RECOMP_CTX c) {
    {   /* 0047d62f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d631u; recomp_jump(c, 0x47d64cu); return; }  /* 0047d631 JNE 0x47d64c */
    c->eip = 0x47d631u; recomp_jump(c, 0x47d633u); return;
}
__attribute__((noinline)) void fn_0047d633(X86 *RECOMP_CTX c) {
    {   /* 0047d633 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047d635 MOV ECX,ESI */
    {   /* 0047d637 CALL 0x41d4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d63cu);
        recomp_call(c, 0x41d4a0u);
    }
    c->eip = 0x47d637u; recomp_jump(c, 0x47d63cu); return;
}
__attribute__((noinline)) void fn_0047d63c(X86 *RECOMP_CTX c) {
    {   /* 0047d63c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d63eu; recomp_jump(c, 0x47d64cu); return; }  /* 0047d63e JNE 0x47d64c */
    c->eip = 0x47d63eu; recomp_jump(c, 0x47d640u); return;
}
__attribute__((noinline)) void fn_0047d640(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047d640 MOV ECX,ESI */
    {   /* 0047d642 CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d647u);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x47d642u; recomp_jump(c, 0x47d647u); return;
}
__attribute__((noinline)) void fn_0047d647(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 0047d647 MOVSX EAX,AX */
    {   /* 0047d64a ADD EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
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
    c->eip = 0x47d64au; recomp_jump(c, 0x47d64cu); return;
}
__attribute__((noinline)) void fn_0047d64c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0047d64c MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0047d64f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d651u; recomp_jump(c, 0x47d620u); return; }  /* 0047d651 JNE 0x47d620 */
    c->eip = 0x47d651u; recomp_jump(c, 0x47d653u); return;
}
__attribute__((noinline)) void fn_0047d653(X86 *RECOMP_CTX c) {
    {   /* 0047d653 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x47d653u; recomp_jump(c, 0x47d654u); return;
}
__attribute__((noinline)) void fn_0047d654(X86 *RECOMP_CTX c) {
    {   /* 0047d654 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[3];  /* 0047d655 MOV EAX,EBX */
    {   /* 0047d657 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d658 RET */
}
__attribute__((noinline)) void fn_0047d660(X86 *RECOMP_CTX c) {
    {   /* 0047d660 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d661 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[1]);  /* 0047d662 MOV ESI,dword ptr [ECX] */
    {   /* 0047d664 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d666 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d668u; recomp_jump(c, 0x47d697u); return; }  /* 0047d668 JE 0x47d697 */
    c->eip = 0x47d668u; recomp_jump(c, 0x47d66au); return;
}
__attribute__((noinline)) void fn_0047d66a(X86 *RECOMP_CTX c) {
    {   /* 0047d66a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47d66bu; recomp_jump(c, 0x47d670u); return;  /* 0047d66b JMP 0x47d670 */
}
__attribute__((noinline)) void fn_0047d670(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0047d670 MOV EDI,dword ptr [ESI] */
    {   /* 0047d672 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d674u; recomp_jump(c, 0x47d696u); return; }  /* 0047d674 JE 0x47d696 */
    c->eip = 0x47d674u; recomp_jump(c, 0x47d676u); return;
}
__attribute__((noinline)) void fn_0047d676(X86 *RECOMP_CTX c) {
    {   /* 0047d676 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047d678 MOV ECX,EDI */
    {   /* 0047d67a CALL 0x41e5c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d67fu);
        recomp_call(c, 0x41e5c0u);
    }
    c->eip = 0x47d67au; recomp_jump(c, 0x47d67fu); return;
}
__attribute__((noinline)) void fn_0047d67f(X86 *RECOMP_CTX c) {
    {   /* 0047d67f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d681u; recomp_jump(c, 0x47d68fu); return; }  /* 0047d681 JE 0x47d68f */
    c->eip = 0x47d681u; recomp_jump(c, 0x47d683u); return;
}
__attribute__((noinline)) void fn_0047d683(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047d683 MOV ECX,EDI */
    {   /* 0047d685 CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d68au);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x47d685u; recomp_jump(c, 0x47d68au); return;
}
__attribute__((noinline)) void fn_0047d68a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 0047d68a MOVSX EAX,AX */
    {   /* 0047d68d ADD EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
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
    c->eip = 0x47d68du; recomp_jump(c, 0x47d68fu); return;
}
__attribute__((noinline)) void fn_0047d68f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047d68f MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047d692 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d694u; recomp_jump(c, 0x47d670u); return; }  /* 0047d694 JNE 0x47d670 */
    c->eip = 0x47d694u; recomp_jump(c, 0x47d696u); return;
}
__attribute__((noinline)) void fn_0047d696(X86 *RECOMP_CTX c) {
    {   /* 0047d696 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x47d696u; recomp_jump(c, 0x47d697u); return;
}
__attribute__((noinline)) void fn_0047d697(X86 *RECOMP_CTX c) {
    {   /* 0047d697 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0047d698 MOV EAX,EBX */
    {   /* 0047d69a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d69b RET */
}
__attribute__((noinline)) void fn_0047d6a0(X86 *RECOMP_CTX c) {
    {   /* 0047d6a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d6a1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0047d6a2 MOV EBX,ECX */
    {   /* 0047d6a4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[3]);  /* 0047d6a5 MOV EDI,dword ptr [EBX] */
    {   /* 0047d6a7 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d6a9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d6abu; recomp_jump(c, 0x47d704u); return; }  /* 0047d6ab JE 0x47d704 */
    c->eip = 0x47d6abu; recomp_jump(c, 0x47d6adu); return;
}
__attribute__((noinline)) void fn_0047d6ad(X86 *RECOMP_CTX c) {
    {   /* 0047d6ad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[7];  /* 0047d6ae MOV EDI,EDI */
    c->eip = 0x47d6aeu; recomp_jump(c, 0x47d6b0u); return;
}
__attribute__((noinline)) void fn_0047d6b0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0047d6b0 MOV ESI,dword ptr [EDI] */
    {   /* 0047d6b2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d6b4u; recomp_jump(c, 0x47d703u); return; }  /* 0047d6b4 JE 0x47d703 */
    c->eip = 0x47d6b4u; recomp_jump(c, 0x47d6b6u); return;
}
__attribute__((noinline)) void fn_0047d6b6(X86 *RECOMP_CTX c) {
    {   /* 0047d6b6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047d6b8 MOV ECX,ESI */
    {   /* 0047d6ba CALL 0x41e5c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d6bfu);
        recomp_call(c, 0x41e5c0u);
    }
    c->eip = 0x47d6bau; recomp_jump(c, 0x47d6bfu); return;
}
__attribute__((noinline)) void fn_0047d6bf(X86 *RECOMP_CTX c) {
    {   /* 0047d6bf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d6c1u; recomp_jump(c, 0x47d6c4u); return; }  /* 0047d6c1 JNE 0x47d6c4 */
    c->eip = 0x47d6c1u; recomp_jump(c, 0x47d6c3u); return;
}
__attribute__((noinline)) void fn_0047d6c3(X86 *RECOMP_CTX c) {
    {   /* 0047d6c3 INC EBP */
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
    c->eip = 0x47d6c3u; recomp_jump(c, 0x47d6c4u); return;
}
__attribute__((noinline)) void fn_0047d6c4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0047d6c4 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[1] = c->r[6];  /* 0047d6c7 MOV ECX,ESI */
    {   /* 0047d6c9 CALL 0x41cb60 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d6ceu);
        recomp_call(c, 0x41cb60u);
    }
    c->eip = 0x47d6c9u; recomp_jump(c, 0x47d6ceu); return;
}
__attribute__((noinline)) void fn_0047d6ce(X86 *RECOMP_CTX c) {
    {   /* 0047d6ce CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x47d6d1u; recomp_jump(c, 0x47d6ffu); return; }  /* 0047d6d1 JNE 0x47d6ff */
    c->eip = 0x47d6d1u; recomp_jump(c, 0x47d6d3u); return;
}
__attribute__((noinline)) void fn_0047d6d3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047d6d3 MOV ECX,ESI */
    {   /* 0047d6d5 CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d6dau);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x47d6d5u; recomp_jump(c, 0x47d6dau); return;
}
__attribute__((noinline)) void fn_0047d6da(X86 *RECOMP_CTX c) {
    {   /* 0047d6da CMP AX,0x1 */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x47d6deu; recomp_jump(c, 0x47d6ffu); return; }  /* 0047d6de JLE 0x47d6ff */
    c->eip = 0x47d6deu; recomp_jump(c, 0x47d6e0u); return;
}
__attribute__((noinline)) void fn_0047d6e0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047d6e0 MOV ECX,ESI */
    {   /* 0047d6e2 CALL 0x41dff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d6e7u);
        recomp_call(c, 0x41dff0u);
    }
    c->eip = 0x47d6e2u; recomp_jump(c, 0x47d6e7u); return;
}
__attribute__((noinline)) void fn_0047d6e7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0047d6e7 MOV ECX,dword ptr [EBX] */
    {   /* 0047d6e9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d6ea CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d6efu);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x47d6eau; recomp_jump(c, 0x47d6efu); return;
}
__attribute__((noinline)) void fn_0047d6ef(X86 *RECOMP_CTX c) {
    {   /* 0047d6ef TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d6f1u; recomp_jump(c, 0x47d6fbu); return; }  /* 0047d6f1 JE 0x47d6fb */
    c->eip = 0x47d6f1u; recomp_jump(c, 0x47d6f3u); return;
}
__attribute__((noinline)) void fn_0047d6f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0047d6f3 MOV EAX,dword ptr [ESI] */
    {   /* 0047d6f5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047d6f7 MOV ECX,ESI */
    {   /* 0047d6f9 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x47d6fbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47d6f9u; recomp_jump(c, 0x47d6fbu); return;
}
__attribute__((noinline)) void fn_0047d6fb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[3]);  /* 0047d6fb MOV EDI,dword ptr [EBX] */
    {   /* 0047d6fd XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47d6fdu; recomp_jump(c, 0x47d6ffu); return;
}
__attribute__((noinline)) void fn_0047d6ff(X86 *RECOMP_CTX c) {
    {   /* 0047d6ff TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d701u; recomp_jump(c, 0x47d6b0u); return; }  /* 0047d701 JNE 0x47d6b0 */
    c->eip = 0x47d701u; recomp_jump(c, 0x47d703u); return;
}
__attribute__((noinline)) void fn_0047d703(X86 *RECOMP_CTX c) {
    {   /* 0047d703 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x47d703u; recomp_jump(c, 0x47d704u); return;
}
__attribute__((noinline)) void fn_0047d704(X86 *RECOMP_CTX c) {
    {   /* 0047d704 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[5];  /* 0047d705 MOV EAX,EBP */
    {   /* 0047d707 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047d708 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d709 RET */
}
__attribute__((noinline)) void fn_0047d710(X86 *RECOMP_CTX c) {
    {   /* 0047d710 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[1]);  /* 0047d711 MOV ESI,dword ptr [ECX] */
    {   /* 0047d713 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d715u; recomp_jump(c, 0x47d72du); return; }  /* 0047d715 JE 0x47d72d */
    c->eip = 0x47d715u; recomp_jump(c, 0x47d717u); return;
}
__attribute__((noinline)) void fn_0047d717(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0047d717 MOV ECX,dword ptr [ESI] */
    {   /* 0047d719 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d71bu; recomp_jump(c, 0x47d72du); return; }  /* 0047d71b JE 0x47d72d */
    c->eip = 0x47d71bu; recomp_jump(c, 0x47d71du); return;
}
__attribute__((noinline)) void fn_0047d71d(X86 *RECOMP_CTX c) {
    {   /* 0047d71d CALL 0x41d360 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d722u);
        recomp_call(c, 0x41d360u);
    }
    c->eip = 0x47d71du; recomp_jump(c, 0x47d722u); return;
}
__attribute__((noinline)) void fn_0047d722(X86 *RECOMP_CTX c) {
    {   /* 0047d722 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d724u; recomp_jump(c, 0x47d731u); return; }  /* 0047d724 JNE 0x47d731 */
    c->eip = 0x47d724u; recomp_jump(c, 0x47d726u); return;
}
__attribute__((noinline)) void fn_0047d726(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047d726 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047d729 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d72bu; recomp_jump(c, 0x47d717u); return; }  /* 0047d72b JNE 0x47d717 */
    c->eip = 0x47d72bu; recomp_jump(c, 0x47d72du); return;
}
__attribute__((noinline)) void fn_0047d72d(X86 *RECOMP_CTX c) {
    {   /* 0047d72d XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d72f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d730 RET */
}
__attribute__((noinline)) void fn_0047d731(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0047d731 MOV AL,0x1 */
    {   /* 0047d733 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d734 RET */
}
__attribute__((noinline)) void fn_0047d740(X86 *RECOMP_CTX c) {
    {   /* 0047d740 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[1]);  /* 0047d741 MOV ESI,dword ptr [ECX] */
    {   /* 0047d743 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d745 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x47d746u; recomp_jump(c, 0x47d76du); return; }  /* 0047d746 JE 0x47d76d */
    c->eip = 0x47d746u; recomp_jump(c, 0x47d748u); return;
}
__attribute__((noinline)) void fn_0047d748(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0047d748 MOV EDI,dword ptr [ESI] */
    {   /* 0047d74a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d74cu; recomp_jump(c, 0x47d76du); return; }  /* 0047d74c JE 0x47d76d */
    c->eip = 0x47d74cu; recomp_jump(c, 0x47d74eu); return;
}
__attribute__((noinline)) void fn_0047d74e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047d74e MOV ECX,EDI */
    {   /* 0047d750 CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d755u);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x47d750u; recomp_jump(c, 0x47d755u); return;
}
__attribute__((noinline)) void fn_0047d755(X86 *RECOMP_CTX c) {
    {   /* 0047d755 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d757u; recomp_jump(c, 0x47d766u); return; }  /* 0047d757 JE 0x47d766 */
    c->eip = 0x47d757u; recomp_jump(c, 0x47d759u); return;
}
__attribute__((noinline)) void fn_0047d759(X86 *RECOMP_CTX c) {
    {   /* 0047d759 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047d75b MOV ECX,EDI */
    {   /* 0047d75d CALL 0x41d4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d762u);
        recomp_call(c, 0x41d4a0u);
    }
    c->eip = 0x47d75du; recomp_jump(c, 0x47d762u); return;
}
__attribute__((noinline)) void fn_0047d762(X86 *RECOMP_CTX c) {
    {   /* 0047d762 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d764u; recomp_jump(c, 0x47d772u); return; }  /* 0047d764 JNE 0x47d772 */
    c->eip = 0x47d764u; recomp_jump(c, 0x47d766u); return;
}
__attribute__((noinline)) void fn_0047d766(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047d766 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047d769 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d76bu; recomp_jump(c, 0x47d748u); return; }  /* 0047d76b JNE 0x47d748 */
    c->eip = 0x47d76bu; recomp_jump(c, 0x47d76du); return;
}
__attribute__((noinline)) void fn_0047d76d(X86 *RECOMP_CTX c) {
    {   /* 0047d76d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047d76e XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d770 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d771 RET */
}
__attribute__((noinline)) void fn_0047d772(X86 *RECOMP_CTX c) {
    {   /* 0047d772 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0047d773 MOV AL,0x1 */
    {   /* 0047d775 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d776 RET */
}
__attribute__((noinline)) void fn_0047d780(X86 *RECOMP_CTX c) {
    {   /* 0047d780 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d781 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[1]);  /* 0047d782 MOV ESI,dword ptr [ECX] */
    {   /* 0047d784 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d786 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d788u; recomp_jump(c, 0x47d7b5u); return; }  /* 0047d788 JE 0x47d7b5 */
    c->eip = 0x47d788u; recomp_jump(c, 0x47d78au); return;
}
__attribute__((noinline)) void fn_0047d78a(X86 *RECOMP_CTX c) {
    {   /* 0047d78a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47d78bu; recomp_jump(c, 0x47d790u); return;  /* 0047d78b JMP 0x47d790 */
}
__attribute__((noinline)) void fn_0047d790(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0047d790 MOV EDI,dword ptr [ESI] */
    {   /* 0047d792 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d794u; recomp_jump(c, 0x47d7b4u); return; }  /* 0047d794 JE 0x47d7b4 */
    c->eip = 0x47d794u; recomp_jump(c, 0x47d796u); return;
}
__attribute__((noinline)) void fn_0047d796(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047d796 MOV ECX,EDI */
    {   /* 0047d798 CALL 0x41d360 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d79du);
        recomp_call(c, 0x41d360u);
    }
    c->eip = 0x47d798u; recomp_jump(c, 0x47d79du); return;
}
__attribute__((noinline)) void fn_0047d79d(X86 *RECOMP_CTX c) {
    {   /* 0047d79d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d79fu; recomp_jump(c, 0x47d7adu); return; }  /* 0047d79f JE 0x47d7ad */
    c->eip = 0x47d79fu; recomp_jump(c, 0x47d7a1u); return;
}
__attribute__((noinline)) void fn_0047d7a1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047d7a1 MOV ECX,EDI */
    {   /* 0047d7a3 CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d7a8u);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x47d7a3u; recomp_jump(c, 0x47d7a8u); return;
}
__attribute__((noinline)) void fn_0047d7a8(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 0047d7a8 MOVSX EAX,AX */
    {   /* 0047d7ab ADD EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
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
    c->eip = 0x47d7abu; recomp_jump(c, 0x47d7adu); return;
}
__attribute__((noinline)) void fn_0047d7ad(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047d7ad MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047d7b0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d7b2u; recomp_jump(c, 0x47d790u); return; }  /* 0047d7b2 JNE 0x47d790 */
    c->eip = 0x47d7b2u; recomp_jump(c, 0x47d7b4u); return;
}
__attribute__((noinline)) void fn_0047d7b4(X86 *RECOMP_CTX c) {
    {   /* 0047d7b4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x47d7b4u; recomp_jump(c, 0x47d7b5u); return;
}
__attribute__((noinline)) void fn_0047d7b5(X86 *RECOMP_CTX c) {
    {   /* 0047d7b5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0047d7b6 MOV EAX,EBX */
    {   /* 0047d7b8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d7b9 RET */
}
__attribute__((noinline)) void fn_0047d7c0(X86 *RECOMP_CTX c) {
    {   /* 0047d7c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d7c1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[1]);  /* 0047d7c2 MOV ESI,dword ptr [ECX] */
    {   /* 0047d7c4 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d7c6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d7c8u; recomp_jump(c, 0x47d7f5u); return; }  /* 0047d7c8 JE 0x47d7f5 */
    c->eip = 0x47d7c8u; recomp_jump(c, 0x47d7cau); return;
}
__attribute__((noinline)) void fn_0047d7ca(X86 *RECOMP_CTX c) {
    {   /* 0047d7ca PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47d7cbu; recomp_jump(c, 0x47d7d0u); return;  /* 0047d7cb JMP 0x47d7d0 */
}
__attribute__((noinline)) void fn_0047d7d0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0047d7d0 MOV EDI,dword ptr [ESI] */
    {   /* 0047d7d2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d7d4u; recomp_jump(c, 0x47d7f4u); return; }  /* 0047d7d4 JE 0x47d7f4 */
    c->eip = 0x47d7d4u; recomp_jump(c, 0x47d7d6u); return;
}
__attribute__((noinline)) void fn_0047d7d6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047d7d6 MOV ECX,EDI */
    {   /* 0047d7d8 CALL 0x41e500 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d7ddu);
        recomp_call(c, 0x41e500u);
    }
    c->eip = 0x47d7d8u; recomp_jump(c, 0x47d7ddu); return;
}
__attribute__((noinline)) void fn_0047d7dd(X86 *RECOMP_CTX c) {
    {   /* 0047d7dd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d7dfu; recomp_jump(c, 0x47d7edu); return; }  /* 0047d7df JE 0x47d7ed */
    c->eip = 0x47d7dfu; recomp_jump(c, 0x47d7e1u); return;
}
__attribute__((noinline)) void fn_0047d7e1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047d7e1 MOV ECX,EDI */
    {   /* 0047d7e3 CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d7e8u);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x47d7e3u; recomp_jump(c, 0x47d7e8u); return;
}
__attribute__((noinline)) void fn_0047d7e8(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 0047d7e8 MOVSX EAX,AX */
    {   /* 0047d7eb ADD EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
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
    c->eip = 0x47d7ebu; recomp_jump(c, 0x47d7edu); return;
}
__attribute__((noinline)) void fn_0047d7ed(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047d7ed MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047d7f0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d7f2u; recomp_jump(c, 0x47d7d0u); return; }  /* 0047d7f2 JNE 0x47d7d0 */
    c->eip = 0x47d7f2u; recomp_jump(c, 0x47d7f4u); return;
}
__attribute__((noinline)) void fn_0047d7f4(X86 *RECOMP_CTX c) {
    {   /* 0047d7f4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x47d7f4u; recomp_jump(c, 0x47d7f5u); return;
}
__attribute__((noinline)) void fn_0047d7f5(X86 *RECOMP_CTX c) {
    {   /* 0047d7f5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0047d7f6 MOV EAX,EBX */
    {   /* 0047d7f8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d7f9 RET */
}
__attribute__((noinline)) void fn_0047d800(X86 *RECOMP_CTX c) {
    {   /* 0047d800 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[1]);  /* 0047d801 MOV ESI,dword ptr [ECX] */
    {   /* 0047d803 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d805u; recomp_jump(c, 0x47d81du); return; }  /* 0047d805 JE 0x47d81d */
    c->eip = 0x47d805u; recomp_jump(c, 0x47d807u); return;
}
__attribute__((noinline)) void fn_0047d807(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0047d807 MOV ECX,dword ptr [ESI] */
    {   /* 0047d809 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d80bu; recomp_jump(c, 0x47d81du); return; }  /* 0047d80b JE 0x47d81d */
    c->eip = 0x47d80bu; recomp_jump(c, 0x47d80du); return;
}
__attribute__((noinline)) void fn_0047d80d(X86 *RECOMP_CTX c) {
    {   /* 0047d80d CALL 0x41e500 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d812u);
        recomp_call(c, 0x41e500u);
    }
    c->eip = 0x47d80du; recomp_jump(c, 0x47d812u); return;
}
__attribute__((noinline)) void fn_0047d812(X86 *RECOMP_CTX c) {
    {   /* 0047d812 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d814u; recomp_jump(c, 0x47d821u); return; }  /* 0047d814 JNE 0x47d821 */
    c->eip = 0x47d814u; recomp_jump(c, 0x47d816u); return;
}
__attribute__((noinline)) void fn_0047d816(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047d816 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047d819 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d81bu; recomp_jump(c, 0x47d807u); return; }  /* 0047d81b JNE 0x47d807 */
    c->eip = 0x47d81bu; recomp_jump(c, 0x47d81du); return;
}
__attribute__((noinline)) void fn_0047d81d(X86 *RECOMP_CTX c) {
    {   /* 0047d81d XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d81f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d820 RET */
}
__attribute__((noinline)) void fn_0047d821(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0047d821 MOV AL,0x1 */
    {   /* 0047d823 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d824 RET */
}
__attribute__((noinline)) void fn_0047d830(X86 *RECOMP_CTX c) {
    {   /* 0047d830 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d831 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0047d832 MOV EBP,ECX */
    {   /* 0047d834 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[5]);  /* 0047d835 MOV EDI,dword ptr [EBP] */
    {   /* 0047d838 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d83a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d83cu; recomp_jump(c, 0x47d87fu); return; }  /* 0047d83c JE 0x47d87f */
    c->eip = 0x47d83cu; recomp_jump(c, 0x47d83eu); return;
}
__attribute__((noinline)) void fn_0047d83e(X86 *RECOMP_CTX c) {
    {   /* 0047d83e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    ;  /* 0047d83f NOP */
    c->eip = 0x47d83fu; recomp_jump(c, 0x47d840u); return;
}
__attribute__((noinline)) void fn_0047d840(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0047d840 MOV ESI,dword ptr [EDI] */
    {   /* 0047d842 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d844u; recomp_jump(c, 0x47d87eu); return; }  /* 0047d844 JE 0x47d87e */
    c->eip = 0x47d844u; recomp_jump(c, 0x47d846u); return;
}
__attribute__((noinline)) void fn_0047d846(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047d846 MOV ECX,ESI */
    {   /* 0047d848 CALL 0x41d350 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d84du);
        recomp_call(c, 0x41d350u);
    }
    c->eip = 0x47d848u; recomp_jump(c, 0x47d84du); return;
}
__attribute__((noinline)) void fn_0047d84d(X86 *RECOMP_CTX c) {
    {   /* 0047d84d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d84fu; recomp_jump(c, 0x47d877u); return; }  /* 0047d84f JE 0x47d877 */
    c->eip = 0x47d84fu; recomp_jump(c, 0x47d851u); return;
}
__attribute__((noinline)) void fn_0047d851(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047d851 MOV ECX,ESI */
    {   /* 0047d853 CALL 0x41d350 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d858u);
        recomp_call(c, 0x41d350u);
    }
    c->eip = 0x47d853u; recomp_jump(c, 0x47d858u); return;
}
__attribute__((noinline)) void fn_0047d858(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0047d858 MOV EBX,EAX */
    {   /* 0047d85a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d85c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047d85d MOV ECX,ESI */
    {   /* 0047d85f CALL 0x41fcb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d864u);
        recomp_call(c, 0x41fcb0u);
    }
    c->eip = 0x47d85fu; recomp_jump(c, 0x47d864u); return;
}
__attribute__((noinline)) void fn_0047d864(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0047d864 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0047d867 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d869u; recomp_jump(c, 0x47d874u); return; }  /* 0047d869 JNE 0x47d874 */
    c->eip = 0x47d869u; recomp_jump(c, 0x47d86bu); return;
}
__attribute__((noinline)) void fn_0047d86b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047d86b MOV ECX,dword ptr [EBP] */
    {   /* 0047d86e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d86f CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d874u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x47d86fu; recomp_jump(c, 0x47d874u); return;
}
__attribute__((noinline)) void fn_0047d874(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[5]);  /* 0047d874 MOV EDI,dword ptr [EBP] */
    c->eip = 0x47d874u; recomp_jump(c, 0x47d877u); return;
}
__attribute__((noinline)) void fn_0047d877(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0047d877 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0047d87a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d87cu; recomp_jump(c, 0x47d840u); return; }  /* 0047d87c JNE 0x47d840 */
    c->eip = 0x47d87cu; recomp_jump(c, 0x47d87eu); return;
}
__attribute__((noinline)) void fn_0047d87e(X86 *RECOMP_CTX c) {
    {   /* 0047d87e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x47d87eu; recomp_jump(c, 0x47d87fu); return;
}
__attribute__((noinline)) void fn_0047d87f(X86 *RECOMP_CTX c) {
    {   /* 0047d87f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047d880 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[3];  /* 0047d881 MOV EAX,EBX */
    {   /* 0047d883 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d884 RET */
}
__attribute__((noinline)) void fn_0047d890(X86 *RECOMP_CTX c) {
    {   /* 0047d890 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d891 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d892 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d893 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d895 PUSH 0xab22e8 */
        uint32_t v_ = 0xab22e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047d89a MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0047d89c MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0047d89f PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d8a4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d8a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d8a7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47d8acu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47d8a7u; recomp_jump(c, 0x47d8acu); return;
}
__attribute__((noinline)) void fn_0047d8ac(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0047d8ac MOV EDI,EAX */
    {   /* 0047d8ae ADD ESP,0x14 */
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
    {   /* 0047d8b1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d8b3u; recomp_jump(c, 0x47d98cu); return; }  /* 0047d8b3 JE 0x47d98c */
    c->eip = 0x47d8b3u; recomp_jump(c, 0x47d8b9u); return;
}
__attribute__((noinline)) void fn_0047d8b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0047d8b9 MOV EAX,dword ptr [ESI] */
    {   /* 0047d8bb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d8bdu; recomp_jump(c, 0x47d959u); return; }  /* 0047d8bd JE 0x47d959 */
    c->eip = 0x47d8bdu; recomp_jump(c, 0x47d8c3u); return;
}
__attribute__((noinline)) void fn_0047d8c3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0047d8c3 MOV ESI,dword ptr [EAX] */
    {   /* 0047d8c5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d8c7u; recomp_jump(c, 0x47d959u); return; }  /* 0047d8c7 JE 0x47d959 */
    c->eip = 0x47d8c7u; recomp_jump(c, 0x47d8cdu); return;
}
__attribute__((noinline)) void fn_0047d8cd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047d8cd MOV ECX,ESI */
    {   /* 0047d8cf CALL 0x41d310 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d8d4u);
        recomp_call(c, 0x41d310u);
    }
    c->eip = 0x47d8cfu; recomp_jump(c, 0x47d8d4u); return;
}
__attribute__((noinline)) void fn_0047d8d4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0047d8d4 FLD float ptr [0x9f0cd8] */
    {   /* 0047d8da FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047d8dc FNSTSW AX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 0047d8de MOV AL,byte ptr [ESP + 0x10] */
    {   /* 0047d8e2 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x47d8e5u; recomp_jump(c, 0x47d936u); return; }  /* 0047d8e5 JNP 0x47d936 */
    c->eip = 0x47d8e5u; recomp_jump(c, 0x47d8e7u); return;
}
__attribute__((noinline)) void fn_0047d8e7(X86 *RECOMP_CTX c) {
    {   /* 0047d8e7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0047d8e9 MOV ECX,ESI */
    if (!c->eflags_zf) { c->eip = 0x47d8ebu; recomp_jump(c, 0x47d8f8u); return; }  /* 0047d8eb JNE 0x47d8f8 */
    c->eip = 0x47d8ebu; recomp_jump(c, 0x47d8edu); return;
}
__attribute__((noinline)) void fn_0047d8ed(X86 *RECOMP_CTX c) {
    {   /* 0047d8ed CALL 0x41d310 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d8f2u);
        recomp_call(c, 0x41d310u);
    }
    c->eip = 0x47d8edu; recomp_jump(c, 0x47d8f2u); return;
}
__attribute__((noinline)) void fn_0047d8f2(X86 *RECOMP_CTX c) {
    {   /* 0047d8f2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047d8f3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047d8f4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047d8f5 RET 0x4 */
}
__attribute__((noinline)) void fn_0047d8f8(X86 *RECOMP_CTX c) {
    {   /* 0047d8f8 CALL 0x41d310 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d8fdu);
        recomp_call(c, 0x41d310u);
    }
    c->eip = 0x47d8f8u; recomp_jump(c, 0x47d8fdu); return;
}
__attribute__((noinline)) void fn_0047d8fd(X86 *RECOMP_CTX c) {
    {   /* 0047d8fd FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[7]);  /* 0047d901 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0047d903 MOV ECX,EDI */
    {   /* 0047d905 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x47d908u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47d905u; recomp_jump(c, 0x47d908u); return;
}
__attribute__((noinline)) void fn_0047d908(X86 *RECOMP_CTX c) {
    {   /* 0047d908 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0047d90a MOV dword ptr [ESP + 0x8],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 0047d90e FILD dword ptr [ESP + 0x8] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x47d912u; recomp_jump(c, 0x47d91au); return; }  /* 0047d912 JGE 0x47d91a */
    c->eip = 0x47d912u; recomp_jump(c, 0x47d914u); return;
}
__attribute__((noinline)) void fn_0047d914(X86 *RECOMP_CTX c) {
    {   /* 0047d914 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x47d914u; recomp_jump(c, 0x47d91au); return;
}
__attribute__((noinline)) void fn_0047d91a(X86 *RECOMP_CTX c) {
    {   /* 0047d91a FDIVR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 0047d91e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d91f FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0047d925 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047d928 CALL 0x47d2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d92du);
        recomp_call(c, 0x47d2a0u);
    }
    c->eip = 0x47d928u; recomp_jump(c, 0x47d92du); return;
}
__attribute__((noinline)) void fn_0047d92d(X86 *RECOMP_CTX c) {
    {   /* 0047d92d ADD ESP,0x4 */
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
    {   /* 0047d930 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047d931 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047d932 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047d933 RET 0x4 */
}
__attribute__((noinline)) void fn_0047d936(X86 *RECOMP_CTX c) {
    {   /* 0047d936 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d938u; recomp_jump(c, 0x47d980u); return; }  /* 0047d938 JNE 0x47d980 */
    c->eip = 0x47d938u; recomp_jump(c, 0x47d93au); return;
}
__attribute__((noinline)) void fn_0047d93a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0047d93a MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0047d93c MOV ECX,EDI */
    {   /* 0047d93e CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x47d941u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47d93eu; recomp_jump(c, 0x47d941u); return;
}
__attribute__((noinline)) void fn_0047d941(X86 *RECOMP_CTX c) {
    {   /* 0047d941 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0047d943 MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0047d947 FILD dword ptr [ESP + 0x10] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x47d94bu; recomp_jump(c, 0x47d992u); return; }  /* 0047d94b JGE 0x47d992 */
    c->eip = 0x47d94bu; recomp_jump(c, 0x47d94du); return;
}
__attribute__((noinline)) void fn_0047d94d(X86 *RECOMP_CTX c) {
    {   /* 0047d94d FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0047d953 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047d954 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047d955 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047d956 RET 0x4 */
}
__attribute__((noinline)) void fn_0047d959(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 0047d959 MOV AL,byte ptr [ESP + 0x10] */
    {   /* 0047d95d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47d95fu; recomp_jump(c, 0x47d980u); return; }  /* 0047d95f JNE 0x47d980 */
    c->eip = 0x47d95fu; recomp_jump(c, 0x47d961u); return;
}
__attribute__((noinline)) void fn_0047d961(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0047d961 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0047d963 MOV ECX,EDI */
    {   /* 0047d965 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x47d968u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47d965u; recomp_jump(c, 0x47d968u); return;
}
__attribute__((noinline)) void fn_0047d968(X86 *RECOMP_CTX c) {
    {   /* 0047d968 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0047d96a MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0047d96e FILD dword ptr [ESP + 0x10] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x47d972u; recomp_jump(c, 0x47d992u); return; }  /* 0047d972 JGE 0x47d992 */
    c->eip = 0x47d972u; recomp_jump(c, 0x47d974u); return;
}
__attribute__((noinline)) void fn_0047d974(X86 *RECOMP_CTX c) {
    {   /* 0047d974 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0047d97a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047d97b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047d97c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047d97d RET 0x4 */
}
__attribute__((noinline)) void fn_0047d980(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9ec940u));  /* 0047d980 FLD float ptr [0x9ec940] */
    {   /* 0047d986 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047d987 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047d988 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047d989 RET 0x4 */
}
__attribute__((noinline)) void fn_0047d98c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0047d98c FLD float ptr [0x9f0cd8] */
    c->eip = 0x47d98cu; recomp_jump(c, 0x47d992u); return;
}
__attribute__((noinline)) void fn_0047d992(X86 *RECOMP_CTX c) {
    {   /* 0047d992 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047d993 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047d994 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047d995 RET 0x4 */
}
__attribute__((noinline)) void fn_0047d9a0(X86 *RECOMP_CTX c) {
    {   /* 0047d9a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d9a1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d9a3 PUSH 0xab2234 */
        uint32_t v_ = 0xab2234u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047d9a8 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0047d9aa MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0047d9ad PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d9b2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d9b4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d9b5 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47d9bau);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47d9b5u; recomp_jump(c, 0x47d9bau); return;
}
__attribute__((noinline)) void fn_0047d9ba(X86 *RECOMP_CTX c) {
    {   /* 0047d9ba ADD ESP,0x14 */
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
    {   /* 0047d9bd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d9bfu; recomp_jump(c, 0x47d9eau); return; }  /* 0047d9bf JE 0x47d9ea */
    c->eip = 0x47d9bfu; recomp_jump(c, 0x47d9c1u); return;
}
__attribute__((noinline)) void fn_0047d9c1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0047d9c1 MOV ECX,dword ptr [ESI] */
    {   /* 0047d9c3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d9c5u; recomp_jump(c, 0x47d9e4u); return; }  /* 0047d9c5 JE 0x47d9e4 */
    c->eip = 0x47d9c5u; recomp_jump(c, 0x47d9c7u); return;
}
__attribute__((noinline)) void fn_0047d9c7(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[1]);  /* 0047d9c7 MOV ESI,dword ptr [ECX] */
    {   /* 0047d9c9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d9cbu; recomp_jump(c, 0x47d9e4u); return; }  /* 0047d9cb JE 0x47d9e4 */
    c->eip = 0x47d9cbu; recomp_jump(c, 0x47d9cdu); return;
}
__attribute__((noinline)) void fn_0047d9cd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047d9cd MOV ECX,ESI */
    {   /* 0047d9cf CALL 0x41d330 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d9d4u);
        recomp_call(c, 0x41d330u);
    }
    c->eip = 0x47d9cfu; recomp_jump(c, 0x47d9d4u); return;
}
__attribute__((noinline)) void fn_0047d9d4(X86 *RECOMP_CTX c) {
    {   /* 0047d9d4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47d9d6u; recomp_jump(c, 0x47d9eau); return; }  /* 0047d9d6 JE 0x47d9ea */
    c->eip = 0x47d9d6u; recomp_jump(c, 0x47d9d8u); return;
}
__attribute__((noinline)) void fn_0047d9d8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047d9d8 MOV ECX,ESI */
    {   /* 0047d9da CALL 0x41d330 */
        c->r[4] -= 4; wr32(c->r[4], 0x47d9dfu);
        recomp_call(c, 0x41d330u);
    }
    c->eip = 0x47d9dau; recomp_jump(c, 0x47d9dfu); return;
}
__attribute__((noinline)) void fn_0047d9df(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0047d9df MOVZX EAX,AL */
    {   /* 0047d9e2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d9e3 RET */
}
__attribute__((noinline)) void fn_0047d9e4(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x4u)));  /* 0047d9e4 MOVZX EAX,byte ptr [EAX + 0x4] */
    {   /* 0047d9e8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d9e9 RET */
}
__attribute__((noinline)) void fn_0047d9ea(X86 *RECOMP_CTX c) {
    {   /* 0047d9ea OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047d9ed POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047d9ee RET */
}
__attribute__((noinline)) void fn_0047d9f0(X86 *RECOMP_CTX c) {
    {   /* 0047d9f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d9f1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d9f2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d9f3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047d9f5 PUSH 0xaafd30 */
        uint32_t v_ = 0xaafd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047d9fa MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0047d9fc MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0047d9ff PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047da04 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047da06 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047da07 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47da0cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47da07u; recomp_jump(c, 0x47da0cu); return;
}
__attribute__((noinline)) void fn_0047da0c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0047da0c MOV EDI,EAX */
    {   /* 0047da0e ADD ESP,0x14 */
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
    {   /* 0047da11 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47da13u; recomp_jump(c, 0x47da61u); return; }  /* 0047da13 JE 0x47da61 */
    c->eip = 0x47da13u; recomp_jump(c, 0x47da15u); return;
}
__attribute__((noinline)) void fn_0047da15(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0047da15 MOV EAX,dword ptr [ESI] */
    {   /* 0047da17 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47da19u; recomp_jump(c, 0x47da52u); return; }  /* 0047da19 JE 0x47da52 */
    c->eip = 0x47da19u; recomp_jump(c, 0x47da1bu); return;
}
__attribute__((noinline)) void fn_0047da1b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0047da1b MOV ESI,dword ptr [EAX] */
    {   /* 0047da1d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47da1fu; recomp_jump(c, 0x47da52u); return; }  /* 0047da1f JE 0x47da52 */
    c->eip = 0x47da1fu; recomp_jump(c, 0x47da21u); return;
}
__attribute__((noinline)) void fn_0047da21(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047da21 MOV ECX,ESI */
    {   /* 0047da23 CALL 0x41d3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47da28u);
        recomp_call(c, 0x41d3b0u);
    }
    c->eip = 0x47da23u; recomp_jump(c, 0x47da28u); return;
}
__attribute__((noinline)) void fn_0047da28(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0047da28 FLD float ptr [0x9f0cd8] */
    {   /* 0047da2e FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047da30 FNSTSW AX */
    {   /* 0047da32 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x47da35u; recomp_jump(c, 0x47da43u); return; }  /* 0047da35 JNP 0x47da43 */
    c->eip = 0x47da35u; recomp_jump(c, 0x47da37u); return;
}
__attribute__((noinline)) void fn_0047da37(X86 *RECOMP_CTX c) {
    {   /* 0047da37 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = c->r[6];  /* 0047da38 MOV ECX,ESI */
    {   /* 0047da3a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047da3b ADD ESP,0x4 */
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
    c->eip = 0x47da3eu; recomp_jump(c, 0x41d3b0u); return;  /* 0047da3e JMP 0x41d3b0 */
}
__attribute__((noinline)) void fn_0047da43(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[7] + 0x8u)));  /* 0047da43 MOVZX ECX,word ptr [EDI + 0x8] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 0047da47 MOV dword ptr [ESP + 0x8],ECX */
    {   /* 0047da4b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047da4c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    fpush_int(c, (int32_t)rd32(c->r[4]));  /* 0047da4d FILD dword ptr [ESP] */
    {   /* 0047da50 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047da51 RET */
}
__attribute__((noinline)) void fn_0047da52(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[7] + 0x8u)));  /* 0047da52 MOVZX EDX,word ptr [EDI + 0x8] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[2]));  /* 0047da56 MOV dword ptr [ESP + 0x8],EDX */
    {   /* 0047da5a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047da5b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    fpush_int(c, (int32_t)rd32(c->r[4]));  /* 0047da5c FILD dword ptr [ESP] */
    {   /* 0047da5f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047da60 RET */
}
__attribute__((noinline)) void fn_0047da61(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0047da61 FLD float ptr [0x9f0cd8] */
    {   /* 0047da67 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047da68 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047da69 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047da6a RET */
}
__attribute__((noinline)) void fn_0047da70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0047da70 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0047da76 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047da78 PUSH 0x977e0b */
        uint32_t v_ = 0x977e0bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047da7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0047da7e MOV dword ptr FS:[0x0],ESP */
    {   /* 0047da85 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0047da86 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0047da8a TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047da8c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047da8d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047da8e MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x47da90u; recomp_jump(c, 0x47db53u); return; }  /* 0047da90 JE 0x47db53 */
    c->eip = 0x47da90u; recomp_jump(c, 0x47da96u); return;
}
__attribute__((noinline)) void fn_0047da96(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0047da96 MOV EAX,dword ptr [ESI] */
    {   /* 0047da98 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47da9au; recomp_jump(c, 0x47dabeu); return; }  /* 0047da9a JE 0x47dabe */
    c->eip = 0x47da9au; recomp_jump(c, 0x47da9cu); return;
}
__attribute__((noinline)) void fn_0047da9c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0047da9c MOV EAX,dword ptr [EAX] */
    {   /* 0047da9e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47daa0u; recomp_jump(c, 0x47dabeu); return; }  /* 0047daa0 JE 0x47dabe */
    c->eip = 0x47daa0u; recomp_jump(c, 0x47daa2u); return;
}
__attribute__((noinline)) void fn_0047daa2(X86 *RECOMP_CTX c) {
    {   /* 0047daa2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0047daa3 MOV ECX,EAX */
    {   /* 0047daa5 CALL 0x420570 */
        c->r[4] -= 4; wr32(c->r[4], 0x47daaau);
        recomp_call(c, 0x420570u);
    }
    c->eip = 0x47daa5u; recomp_jump(c, 0x47daaau); return;
}
__attribute__((noinline)) void fn_0047daaa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0047daaa MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047daae MOV dword ptr FS:[0x0],ECX */
    {   /* 0047dab5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047dab6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047dab7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047dab8 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047dabb RET 0x4 */
}
__attribute__((noinline)) void fn_0047dabe(X86 *RECOMP_CTX c) {
    {   /* 0047dabe PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dac0 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47dac5u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47dac0u; recomp_jump(c, 0x47dac5u); return;
}
__attribute__((noinline)) void fn_0047dac5(X86 *RECOMP_CTX c) {
    {   /* 0047dac5 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0047dac8 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0047dacc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0047dace MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x47dad6u; recomp_jump(c, 0x47dae3u); return; }  /* 0047dad6 JE 0x47dae3 */
    c->eip = 0x47dad6u; recomp_jump(c, 0x47dad8u); return;
}
__attribute__((noinline)) void fn_0047dad8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0047dad8 MOV ECX,EAX */
    {   /* 0047dada CALL 0x41fd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x47dadfu);
        recomp_call(c, 0x41fd70u);
    }
    c->eip = 0x47dadau; recomp_jump(c, 0x47dadfu); return;
}
__attribute__((noinline)) void fn_0047dadf(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0047dadf MOV EDI,EAX */
    c->eip = 0x47dae1u; recomp_jump(c, 0x47dae5u); return;  /* 0047dae1 JMP 0x47dae5 */
}
__attribute__((noinline)) void fn_0047dae3(X86 *RECOMP_CTX c) {
    {   /* 0047dae3 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47dae3u; recomp_jump(c, 0x47dae5u); return;
}
__attribute__((noinline)) void fn_0047dae5(X86 *RECOMP_CTX c) {
    {   /* 0047dae5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047dae6 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0047dae8 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0047daf0 CALL 0x420570 */
        c->r[4] -= 4; wr32(c->r[4], 0x47daf5u);
        recomp_call(c, 0x420570u);
    }
    c->eip = 0x47daf0u; recomp_jump(c, 0x47daf5u); return;
}
__attribute__((noinline)) void fn_0047daf5(X86 *RECOMP_CTX c) {
    {   /* 0047daf5 CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x47daf8u; recomp_jump(c, 0x47db37u); return; }  /* 0047daf8 JNE 0x47db37 */
    c->eip = 0x47daf8u; recomp_jump(c, 0x47dafau); return;
}
__attribute__((noinline)) void fn_0047dafa(X86 *RECOMP_CTX c) {
    {   /* 0047dafa PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dafc CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47db01u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47dafcu; recomp_jump(c, 0x47db01u); return;
}
__attribute__((noinline)) void fn_0047db01(X86 *RECOMP_CTX c) {
    {   /* 0047db01 ADD ESP,0x4 */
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
    {   /* 0047db04 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47db06u; recomp_jump(c, 0x47db33u); return; }  /* 0047db06 JE 0x47db33 */
    c->eip = 0x47db06u; recomp_jump(c, 0x47db08u); return;
}
__attribute__((noinline)) void fn_0047db08(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0047db08 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0047db0e MOV dword ptr [EAX + 0x4],0x0 */
    {   /* 0047db15 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0047db16 MOV ECX,EAX */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0047db18 MOV dword ptr [ESI],EAX */
    {   /* 0047db1a CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47db1fu);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x47db1au; recomp_jump(c, 0x47db1fu); return;
}
__attribute__((noinline)) void fn_0047db1f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0047db1f MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047db23 MOV dword ptr FS:[0x0],ECX */
    {   /* 0047db2a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047db2b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047db2c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047db2d ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047db30 RET 0x4 */
}
__attribute__((noinline)) void fn_0047db33(X86 *RECOMP_CTX c) {
    {   /* 0047db33 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0047db35 MOV dword ptr [ESI],EAX */
    c->eip = 0x47db35u; recomp_jump(c, 0x47db37u); return;
}
__attribute__((noinline)) void fn_0047db37(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0047db37 MOV ECX,dword ptr [ESI] */
    {   /* 0047db39 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047db3a CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47db3fu);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x47db3au; recomp_jump(c, 0x47db3fu); return;
}
__attribute__((noinline)) void fn_0047db3f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0047db3f MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047db43 MOV dword ptr FS:[0x0],ECX */
    {   /* 0047db4a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047db4b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047db4c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047db4d ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047db50 RET 0x4 */
}
__attribute__((noinline)) void fn_0047db53(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0047db53 MOV ECX,dword ptr [ESI] */
    {   /* 0047db55 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47db57u; recomp_jump(c, 0x47db6du); return; }  /* 0047db57 JE 0x47db6d */
    c->eip = 0x47db57u; recomp_jump(c, 0x47db59u); return;
}
__attribute__((noinline)) void fn_0047db59(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[1]);  /* 0047db59 MOV ESI,dword ptr [ECX] */
    {   /* 0047db5b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47db5du; recomp_jump(c, 0x47db6du); return; }  /* 0047db5d JE 0x47db6d */
    c->eip = 0x47db5du; recomp_jump(c, 0x47db5fu); return;
}
__attribute__((noinline)) void fn_0047db5f(X86 *RECOMP_CTX c) {
    {   /* 0047db5f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047db60 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x47db65u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x47db60u; recomp_jump(c, 0x47db65u); return;
}
__attribute__((noinline)) void fn_0047db65(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0047db65 MOV EAX,dword ptr [ESI] */
    {   /* 0047db67 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047db69 MOV ECX,ESI */
    {   /* 0047db6b CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x47db6du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47db6bu; recomp_jump(c, 0x47db6du); return;
}
__attribute__((noinline)) void fn_0047db6d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0047db6d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0047db71 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047db72 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047db73 MOV dword ptr FS:[0x0],ECX */
    {   /* 0047db7a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047db7b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047db7e RET 0x4 */
}
__attribute__((noinline)) void fn_0047db90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0047db90 MOV EAX,dword ptr [ECX] */
    {   /* 0047db92 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047db94 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x47db95u; recomp_jump(c, 0x47dbb0u); return; }  /* 0047db95 JE 0x47dbb0 */
    c->eip = 0x47db95u; recomp_jump(c, 0x47db97u); return;
}
__attribute__((noinline)) void fn_0047db97(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0047db97 MOV ESI,dword ptr [EAX] */
    {   /* 0047db99 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47db9bu; recomp_jump(c, 0x47dbb0u); return; }  /* 0047db9b JE 0x47dbb0 */
    c->eip = 0x47db9bu; recomp_jump(c, 0x47db9du); return;
}
__attribute__((noinline)) void fn_0047db9d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047db9d MOV ECX,ESI */
    {   /* 0047db9f CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47dba4u);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x47db9fu; recomp_jump(c, 0x47dba4u); return;
}
__attribute__((noinline)) void fn_0047dba4(X86 *RECOMP_CTX c) {
    {   /* 0047dba4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47dba6u; recomp_jump(c, 0x47dbb0u); return; }  /* 0047dba6 JE 0x47dbb0 */
    c->eip = 0x47dba6u; recomp_jump(c, 0x47dba8u); return;
}
__attribute__((noinline)) void fn_0047dba8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047dba8 MOV ECX,ESI */
    {   /* 0047dbaa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x47dbabu; recomp_jump(c, 0x41d2b0u); return;  /* 0047dbab JMP 0x41d2b0 */
}
__attribute__((noinline)) void fn_0047dbb0(X86 *RECOMP_CTX c) {
    {   /* 0047dbb0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047dbb2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047dbb3 RET */
}
__attribute__((noinline)) void fn_0047dbc0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[1]);  /* 0047dbc0 MOV ECX,dword ptr [ECX] */
    {   /* 0047dbc2 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047dbc5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47dbc7u; recomp_jump(c, 0x47dbd7u); return; }  /* 0047dbc7 JE 0x47dbd7 */
    c->eip = 0x47dbc7u; recomp_jump(c, 0x47dbc9u); return;
}
__attribute__((noinline)) void fn_0047dbc9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[1]);  /* 0047dbc9 MOV ECX,dword ptr [ECX] */
    {   /* 0047dbcb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47dbcdu; recomp_jump(c, 0x47dbd7u); return; }  /* 0047dbcd JE 0x47dbd7 */
    c->eip = 0x47dbcdu; recomp_jump(c, 0x47dbcfu); return;
}
__attribute__((noinline)) void fn_0047dbcf(X86 *RECOMP_CTX c) {
    {   /* 0047dbcf CALL 0x41fb20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47dbd4u);
        recomp_call(c, 0x41fb20u);
    }
    c->eip = 0x47dbcfu; recomp_jump(c, 0x47dbd4u); return;
}
__attribute__((noinline)) void fn_0047dbd4(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0047dbd4 MOVSX EAX,AL */
    c->eip = 0x47dbd4u; recomp_jump(c, 0x47dbd7u); return;
}
__attribute__((noinline)) void fn_0047dbd7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047dbd7 RET */
}
__attribute__((noinline)) void fn_0047dbe0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0047dbe0 MOV EAX,dword ptr [ECX] */
    {   /* 0047dbe2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47dbe4u; recomp_jump(c, 0x47dc05u); return; }  /* 0047dbe4 JE 0x47dc05 */
    c->eip = 0x47dbe4u; recomp_jump(c, 0x47dbe6u); return;
}
__attribute__((noinline)) void fn_0047dbe6(X86 *RECOMP_CTX c) {
    {   /* 0047dbe6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[0]);  /* 0047dbe7 MOV ESI,dword ptr [EAX] */
    {   /* 0047dbe9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47dbebu; recomp_jump(c, 0x47dc04u); return; }  /* 0047dbeb JE 0x47dc04 */
    c->eip = 0x47dbebu; recomp_jump(c, 0x47dbedu); return;
}
__attribute__((noinline)) void fn_0047dbed(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047dbed MOV ECX,ESI */
    {   /* 0047dbef CALL 0x41fb20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47dbf4u);
        recomp_call(c, 0x41fb20u);
    }
    c->eip = 0x47dbefu; recomp_jump(c, 0x47dbf4u); return;
}
__attribute__((noinline)) void fn_0047dbf4(X86 *RECOMP_CTX c) {
    {   /* 0047dbf4 CMP AL,0xff */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47dbf6u; recomp_jump(c, 0x47dc04u); return; }  /* 0047dbf6 JE 0x47dc04 */
    c->eip = 0x47dbf6u; recomp_jump(c, 0x47dbf8u); return;
}
__attribute__((noinline)) void fn_0047dbf8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0047dbf8 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0047dbfc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047dbfd MOV ECX,ESI */
    {   /* 0047dbff CALL 0x41fa90 */
        c->r[4] -= 4; wr32(c->r[4], 0x47dc04u);
        recomp_call(c, 0x41fa90u);
    }
    c->eip = 0x47dbffu; recomp_jump(c, 0x47dc04u); return;
}
__attribute__((noinline)) void fn_0047dc04(X86 *RECOMP_CTX c) {
    {   /* 0047dc04 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x47dc04u; recomp_jump(c, 0x47dc05u); return;
}
__attribute__((noinline)) void fn_0047dc05(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047dc05 RET 0x4 */
}
__attribute__((noinline)) void fn_0047dc10(X86 *RECOMP_CTX c) {
    {   /* 0047dc10 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dc11 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047dc12 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 0047dc14 MOV EAX,dword ptr [ESI] */
    {   /* 0047dc16 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047dc18 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047dc1a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x47dc1bu; recomp_jump(c, 0x47dc38u); return; }  /* 0047dc1b JE 0x47dc38 */
    c->eip = 0x47dc1bu; recomp_jump(c, 0x47dc1du); return;
}
__attribute__((noinline)) void fn_0047dc1d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 0047dc1d MOV EDI,dword ptr [EAX] */
    {   /* 0047dc1f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47dc21u; recomp_jump(c, 0x47dc38u); return; }  /* 0047dc21 JE 0x47dc38 */
    c->eip = 0x47dc21u; recomp_jump(c, 0x47dc23u); return;
}
__attribute__((noinline)) void fn_0047dc23(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047dc23 MOV ECX,EDI */
    {   /* 0047dc25 CALL 0x41d3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47dc2au);
        recomp_call(c, 0x41d3d0u);
    }
    c->eip = 0x47dc25u; recomp_jump(c, 0x47dc2au); return;
}
__attribute__((noinline)) void fn_0047dc2a(X86 *RECOMP_CTX c) {
    {   /* 0047dc2a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47dc2cu; recomp_jump(c, 0x47dc38u); return; }  /* 0047dc2c JE 0x47dc38 */
    c->eip = 0x47dc2cu; recomp_jump(c, 0x47dc2eu); return;
}
__attribute__((noinline)) void fn_0047dc2e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047dc2e MOV ECX,EDI */
    {   /* 0047dc30 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047dc31 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047dc32 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x47dc33u; recomp_jump(c, 0x41d3d0u); return;  /* 0047dc33 JMP 0x41d3d0 */
}
__attribute__((noinline)) void fn_0047dc38(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0047dc38 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0047dc3b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dc3d PUSH 0xab1b34 */
        uint32_t v_ = 0xab1b34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dc42 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dc47 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dc49 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dc4a CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47dc4fu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47dc4au; recomp_jump(c, 0x47dc4fu); return;
}
__attribute__((noinline)) void fn_0047dc4f(X86 *RECOMP_CTX c) {
    {   /* 0047dc4f ADD ESP,0x14 */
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
    {   /* 0047dc52 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47dc54u; recomp_jump(c, 0x47dc60u); return; }  /* 0047dc54 JE 0x47dc60 */
    c->eip = 0x47dc54u; recomp_jump(c, 0x47dc56u); return;
}
__attribute__((noinline)) void fn_0047dc56(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0x70u))) & 0xffu);  /* 0047dc56 MOV AL,byte ptr [EAX + 0x70] */
    {   /* 0047dc59 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47dc5bu; recomp_jump(c, 0x47dc60u); return; }  /* 0047dc5b JE 0x47dc60 */
    c->eip = 0x47dc5bu; recomp_jump(c, 0x47dc5du); return;
}
__attribute__((noinline)) void fn_0047dc5d(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)((uint8_t)c->r[0]);  /* 0047dc5d MOVZX EBX,AL */
    c->eip = 0x47dc5du; recomp_jump(c, 0x47dc60u); return;
}
__attribute__((noinline)) void fn_0047dc60(X86 *RECOMP_CTX c) {
    {   /* 0047dc60 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047dc61 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0047dc62 MOV EAX,EBX */
    {   /* 0047dc64 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047dc65 RET */
}
__attribute__((noinline)) void fn_0047dd80(X86 *RECOMP_CTX c) {
    {   /* 0047dd80 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dd81 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dd82 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0047dd83 MOV EDI,ECX */
    c->r[0] = rd32(c->r[7]);  /* 0047dd85 MOV EAX,dword ptr [EDI] */
    {   /* 0047dd87 OR EBX,0xffffffff */
        uint32_t r_ = (c->r[3] | 0xffffffffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047dd8a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47dd8cu; recomp_jump(c, 0x47ddb6u); return; }  /* 0047dd8c JE 0x47ddb6 */
    c->eip = 0x47dd8cu; recomp_jump(c, 0x47dd8eu); return;
}
__attribute__((noinline)) void fn_0047dd8e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0047dd8e MOV ESI,dword ptr [EAX] */
    {   /* 0047dd90 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47dd92u; recomp_jump(c, 0x47ddb6u); return; }  /* 0047dd92 JE 0x47ddb6 */
    c->eip = 0x47dd92u; recomp_jump(c, 0x47dd94u); return;
}
__attribute__((noinline)) void fn_0047dd94(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047dd94 MOV ECX,ESI */
    {   /* 0047dd96 CALL 0x41d3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47dd9bu);
        recomp_call(c, 0x41d3d0u);
    }
    c->eip = 0x47dd96u; recomp_jump(c, 0x47dd9bu); return;
}
__attribute__((noinline)) void fn_0047dd9b(X86 *RECOMP_CTX c) {
    {   /* 0047dd9b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47dd9du; recomp_jump(c, 0x47ddb6u); return; }  /* 0047dd9d JE 0x47ddb6 */
    c->eip = 0x47dd9du; recomp_jump(c, 0x47dd9fu); return;
}
__attribute__((noinline)) void fn_0047dd9f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047dd9f MOV ECX,ESI */
    {   /* 0047dda1 CALL 0x41d3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47dda6u);
        recomp_call(c, 0x41d3d0u);
    }
    c->eip = 0x47dda1u; recomp_jump(c, 0x47dda6u); return;
}
__attribute__((noinline)) void fn_0047dda6(X86 *RECOMP_CTX c) {
    {   /* 0047dda6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dda7 CALL 0x4b30d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ddacu);
        recomp_call(c, 0x4b30d0u);
    }
    c->eip = 0x47dda7u; recomp_jump(c, 0x47ddacu); return;
}
__attribute__((noinline)) void fn_0047ddac(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0047ddac MOV EBX,EAX */
    {   /* 0047ddae ADD ESP,0x4 */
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
    {   /* 0047ddb1 CMP EBX,-0x1 */
        uint32_t a_ = c->r[3], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47ddb4u; recomp_jump(c, 0x47ddebu); return; }  /* 0047ddb4 JNE 0x47ddeb */
    c->eip = 0x47ddb4u; recomp_jump(c, 0x47ddb6u); return;
}
__attribute__((noinline)) void fn_0047ddb6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0047ddb6 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0047ddb9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ddbb PUSH 0xab1b34 */
        uint32_t v_ = 0xab1b34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ddc0 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ddc5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ddc7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ddc8 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47ddcdu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47ddc8u; recomp_jump(c, 0x47ddcdu); return;
}
__attribute__((noinline)) void fn_0047ddcd(X86 *RECOMP_CTX c) {
    {   /* 0047ddcd ADD ESP,0x14 */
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
    {   /* 0047ddd0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ddd2u; recomp_jump(c, 0x47ddebu); return; }  /* 0047ddd2 JE 0x47ddeb */
    c->eip = 0x47ddd2u; recomp_jump(c, 0x47ddd4u); return;
}
__attribute__((noinline)) void fn_0047ddd4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0x70u))) & 0xffu);  /* 0047ddd4 MOV AL,byte ptr [EAX + 0x70] */
    {   /* 0047ddd7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ddd9u; recomp_jump(c, 0x47ddebu); return; }  /* 0047ddd9 JE 0x47ddeb */
    c->eip = 0x47ddd9u; recomp_jump(c, 0x47dddbu); return;
}
__attribute__((noinline)) void fn_0047dddb(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint8_t)c->r[0]);  /* 0047dddb MOVZX ECX,AL */
    {   /* 0047ddde PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dddf CALL 0x4b30d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47dde4u);
        recomp_call(c, 0x4b30d0u);
    }
    c->eip = 0x47dddfu; recomp_jump(c, 0x47dde4u); return;
}
__attribute__((noinline)) void fn_0047dde4(X86 *RECOMP_CTX c) {
    {   /* 0047dde4 ADD ESP,0x4 */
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
    {   /* 0047dde7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047dde8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047dde9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047ddea RET */
}
__attribute__((noinline)) void fn_0047ddeb(X86 *RECOMP_CTX c) {
    {   /* 0047ddeb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047ddec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0047dded MOV EAX,EBX */
    {   /* 0047ddef POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047ddf0 RET */
}
__attribute__((noinline)) void fn_0047de00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0047de00 MOV EAX,dword ptr [ECX] */
    {   /* 0047de02 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047de03 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047de05 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47de07u; recomp_jump(c, 0x47de29u); return; }  /* 0047de07 JE 0x47de29 */
    c->eip = 0x47de07u; recomp_jump(c, 0x47de09u); return;
}
__attribute__((noinline)) void fn_0047de09(X86 *RECOMP_CTX c) {
    {   /* 0047de09 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[0]);  /* 0047de0a MOV ESI,dword ptr [EAX] */
    {   /* 0047de0c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47de0eu; recomp_jump(c, 0x47de24u); return; }  /* 0047de0e JE 0x47de24 */
    c->eip = 0x47de0eu; recomp_jump(c, 0x47de10u); return;
}
__attribute__((noinline)) void fn_0047de10(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047de10 MOV ECX,ESI */
    {   /* 0047de12 CALL 0x41d3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47de17u);
        recomp_call(c, 0x41d3f0u);
    }
    c->eip = 0x47de12u; recomp_jump(c, 0x47de17u); return;
}
__attribute__((noinline)) void fn_0047de17(X86 *RECOMP_CTX c) {
    {   /* 0047de17 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47de19u; recomp_jump(c, 0x47de24u); return; }  /* 0047de19 JE 0x47de24 */
    c->eip = 0x47de19u; recomp_jump(c, 0x47de1bu); return;
}
__attribute__((noinline)) void fn_0047de1b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047de1b MOV ECX,ESI */
    {   /* 0047de1d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047de1e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x47de1fu; recomp_jump(c, 0x41d3f0u); return;  /* 0047de1f JMP 0x41d3f0 */
}
__attribute__((noinline)) void fn_0047de24(X86 *RECOMP_CTX c) {
    {   /* 0047de24 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[7];  /* 0047de25 MOV EAX,EDI */
    {   /* 0047de27 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047de28 RET */
}
__attribute__((noinline)) void fn_0047de29(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0047de29 MOV EAX,EDI */
    {   /* 0047de2b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047de2c RET */
}
__attribute__((noinline)) void fn_0047de30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0047de30 MOV EAX,dword ptr [ECX] */
    {   /* 0047de32 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47de34u; recomp_jump(c, 0x47de5au); return; }  /* 0047de34 JE 0x47de5a */
    c->eip = 0x47de34u; recomp_jump(c, 0x47de36u); return;
}
__attribute__((noinline)) void fn_0047de36(X86 *RECOMP_CTX c) {
    {   /* 0047de36 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[0]);  /* 0047de37 MOV ESI,dword ptr [EAX] */
    {   /* 0047de39 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47de3bu; recomp_jump(c, 0x47de59u); return; }  /* 0047de3b JE 0x47de59 */
    c->eip = 0x47de3bu; recomp_jump(c, 0x47de3du); return;
}
__attribute__((noinline)) void fn_0047de3d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047de3d MOV ECX,ESI */
    {   /* 0047de3f CALL 0x41d3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47de44u);
        recomp_call(c, 0x41d3f0u);
    }
    c->eip = 0x47de3fu; recomp_jump(c, 0x47de44u); return;
}
__attribute__((noinline)) void fn_0047de44(X86 *RECOMP_CTX c) {
    {   /* 0047de44 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47de46u; recomp_jump(c, 0x47de59u); return; }  /* 0047de46 JNE 0x47de59 */
    c->eip = 0x47de46u; recomp_jump(c, 0x47de48u); return;
}
__attribute__((noinline)) void fn_0047de48(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0047de48 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0047de4c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047de4d MOV ECX,ESI */
    {   /* 0047de4f CALL 0x41da00 */
        c->r[4] -= 4; wr32(c->r[4], 0x47de54u);
        recomp_call(c, 0x41da00u);
    }
    c->eip = 0x47de4fu; recomp_jump(c, 0x47de54u); return;
}
__attribute__((noinline)) void fn_0047de54(X86 *RECOMP_CTX c) {
    {   /* 0047de54 CALL 0x56e720 */
        c->r[4] -= 4; wr32(c->r[4], 0x47de59u);
        recomp_call(c, 0x56e720u);
    }
    c->eip = 0x47de54u; recomp_jump(c, 0x47de59u); return;
}
__attribute__((noinline)) void fn_0047de59(X86 *RECOMP_CTX c) {
    {   /* 0047de59 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x47de59u; recomp_jump(c, 0x47de5au); return;
}
__attribute__((noinline)) void fn_0047de5a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047de5a RET 0x4 */
}
__attribute__((noinline)) void fn_0047de60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0047de60 MOV EAX,dword ptr [ECX] */
    {   /* 0047de62 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47de64u; recomp_jump(c, 0x47de86u); return; }  /* 0047de64 JE 0x47de86 */
    c->eip = 0x47de64u; recomp_jump(c, 0x47de66u); return;
}
__attribute__((noinline)) void fn_0047de66(X86 *RECOMP_CTX c) {
    {   /* 0047de66 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[0]);  /* 0047de67 MOV ESI,dword ptr [EAX] */
    {   /* 0047de69 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47de6bu; recomp_jump(c, 0x47de85u); return; }  /* 0047de6b JE 0x47de85 */
    c->eip = 0x47de6bu; recomp_jump(c, 0x47de6du); return;
}
__attribute__((noinline)) void fn_0047de6d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047de6d MOV ECX,ESI */
    {   /* 0047de6f CALL 0x41d3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47de74u);
        recomp_call(c, 0x41d3f0u);
    }
    c->eip = 0x47de6fu; recomp_jump(c, 0x47de74u); return;
}
__attribute__((noinline)) void fn_0047de74(X86 *RECOMP_CTX c) {
    {   /* 0047de74 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47de76u; recomp_jump(c, 0x47de85u); return; }  /* 0047de76 JE 0x47de85 */
    c->eip = 0x47de76u; recomp_jump(c, 0x47de78u); return;
}
__attribute__((noinline)) void fn_0047de78(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047de78 MOV ECX,ESI */
    {   /* 0047de7a CALL 0x41e030 */
        c->r[4] -= 4; wr32(c->r[4], 0x47de7fu);
        recomp_call(c, 0x41e030u);
    }
    c->eip = 0x47de7au; recomp_jump(c, 0x47de7fu); return;
}
__attribute__((noinline)) void fn_0047de7f(X86 *RECOMP_CTX c) {
    {   /* 0047de7f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x47de80u; recomp_jump(c, 0x56e720u); return;  /* 0047de80 JMP 0x56e720 */
}
__attribute__((noinline)) void fn_0047de85(X86 *RECOMP_CTX c) {
    {   /* 0047de85 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x47de85u; recomp_jump(c, 0x47de86u); return;
}
__attribute__((noinline)) void fn_0047de86(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047de86 RET */
}
__attribute__((noinline)) void fn_0047de90(X86 *RECOMP_CTX c) {
    {   /* 0047de90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[1]);  /* 0047de91 MOV ESI,dword ptr [ECX] */
    {   /* 0047de93 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047de95 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x47de96u; recomp_jump(c, 0x47deb7u); return; }  /* 0047de96 JE 0x47deb7 */
    c->eip = 0x47de96u; recomp_jump(c, 0x47de98u); return;
}
__attribute__((noinline)) void fn_0047de98(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0047de98 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[4] = c->r[4];  /* 0047de9c LEA ESP,dword ptr [ESP] */
    c->eip = 0x47de9cu; recomp_jump(c, 0x47dea0u); return;
}
__attribute__((noinline)) void fn_0047dea0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0047dea0 MOV ECX,dword ptr [ESI] */
    {   /* 0047dea2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47dea4u; recomp_jump(c, 0x47deb7u); return; }  /* 0047dea4 JE 0x47deb7 */
    c->eip = 0x47dea4u; recomp_jump(c, 0x47dea6u); return;
}
__attribute__((noinline)) void fn_0047dea6(X86 *RECOMP_CTX c) {
    {   /* 0047dea6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dea7 CALL 0x41d4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47deacu);
        recomp_call(c, 0x41d4a0u);
    }
    c->eip = 0x47dea7u; recomp_jump(c, 0x47deacu); return;
}
__attribute__((noinline)) void fn_0047deac(X86 *RECOMP_CTX c) {
    {   /* 0047deac TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47deaeu; recomp_jump(c, 0x47debeu); return; }  /* 0047deae JNE 0x47debe */
    c->eip = 0x47deaeu; recomp_jump(c, 0x47deb0u); return;
}
__attribute__((noinline)) void fn_0047deb0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047deb0 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047deb3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47deb5u; recomp_jump(c, 0x47dea0u); return; }  /* 0047deb5 JNE 0x47dea0 */
    c->eip = 0x47deb5u; recomp_jump(c, 0x47deb7u); return;
}
__attribute__((noinline)) void fn_0047deb7(X86 *RECOMP_CTX c) {
    {   /* 0047deb7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047deb8 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047deba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047debb RET 0x4 */
}
__attribute__((noinline)) void fn_0047debe(X86 *RECOMP_CTX c) {
    {   /* 0047debe POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0047debf MOV AL,0x1 */
    {   /* 0047dec1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047dec2 RET 0x4 */
}
__attribute__((noinline)) void fn_0047ded0(X86 *RECOMP_CTX c) {
    {   /* 0047ded0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ded1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[1]);  /* 0047ded2 MOV ESI,dword ptr [ECX] */
    {   /* 0047ded4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047ded6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x47ded7u; recomp_jump(c, 0x47def9u); return; }  /* 0047ded7 JE 0x47def9 */
    c->eip = 0x47ded7u; recomp_jump(c, 0x47ded9u); return;
}
__attribute__((noinline)) void fn_0047ded9(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0047ded9 MOV EBX,dword ptr [ESP + 0x10] */
    c->r[1] = c->r[1];  /* 0047dedd LEA ECX,dword ptr [ECX] */
    c->eip = 0x47deddu; recomp_jump(c, 0x47dee0u); return;
}
__attribute__((noinline)) void fn_0047dee0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0047dee0 MOV EDI,dword ptr [ESI] */
    {   /* 0047dee2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47dee4u; recomp_jump(c, 0x47def9u); return; }  /* 0047dee4 JE 0x47def9 */
    c->eip = 0x47dee4u; recomp_jump(c, 0x47dee6u); return;
}
__attribute__((noinline)) void fn_0047dee6(X86 *RECOMP_CTX c) {
    {   /* 0047dee6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047dee7 MOV ECX,EDI */
    {   /* 0047dee9 CALL 0x41d4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47deeeu);
        recomp_call(c, 0x41d4a0u);
    }
    c->eip = 0x47dee9u; recomp_jump(c, 0x47deeeu); return;
}
__attribute__((noinline)) void fn_0047deee(X86 *RECOMP_CTX c) {
    {   /* 0047deee TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47def0u; recomp_jump(c, 0x47df01u); return; }  /* 0047def0 JNE 0x47df01 */
    c->eip = 0x47def0u; recomp_jump(c, 0x47def2u); return;
}
__attribute__((noinline)) void fn_0047def2(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047def2 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047def5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47def7u; recomp_jump(c, 0x47dee0u); return; }  /* 0047def7 JNE 0x47dee0 */
    c->eip = 0x47def7u; recomp_jump(c, 0x47def9u); return;
}
__attribute__((noinline)) void fn_0047def9(X86 *RECOMP_CTX c) {
    {   /* 0047def9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047defa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0047defb MOV AL,0x1 */
    {   /* 0047defd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047defe RET 0x4 */
}
__attribute__((noinline)) void fn_0047df01(X86 *RECOMP_CTX c) {
    {   /* 0047df01 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047df03 MOV ECX,EDI */
    {   /* 0047df05 CALL 0x41e5c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47df0au);
        recomp_call(c, 0x41e5c0u);
    }
    c->eip = 0x47df05u; recomp_jump(c, 0x47df0au); return;
}
__attribute__((noinline)) void fn_0047df0a(X86 *RECOMP_CTX c) {
    {   /* 0047df0a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47df0cu; recomp_jump(c, 0x47df19u); return; }  /* 0047df0c JE 0x47df19 */
    c->eip = 0x47df0cu; recomp_jump(c, 0x47df0eu); return;
}
__attribute__((noinline)) void fn_0047df0e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047df0e MOV ECX,EDI */
    {   /* 0047df10 CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47df15u);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x47df10u; recomp_jump(c, 0x47df15u); return;
}
__attribute__((noinline)) void fn_0047df15(X86 *RECOMP_CTX c) {
    {   /* 0047df15 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47df17u; recomp_jump(c, 0x47def9u); return; }  /* 0047df17 JE 0x47def9 */
    c->eip = 0x47df17u; recomp_jump(c, 0x47df19u); return;
}
__attribute__((noinline)) void fn_0047df19(X86 *RECOMP_CTX c) {
    {   /* 0047df19 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047df1a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047df1b XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047df1d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047df1e RET 0x4 */
}
__attribute__((noinline)) void fn_0047df30(X86 *RECOMP_CTX c) {
    {   /* 0047df30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[1]);  /* 0047df31 MOV ESI,dword ptr [ECX] */
    {   /* 0047df33 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047df35 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x47df36u; recomp_jump(c, 0x47df50u); return; }  /* 0047df36 JE 0x47df50 */
    c->eip = 0x47df36u; recomp_jump(c, 0x47df38u); return;
}
__attribute__((noinline)) void fn_0047df38(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0047df38 MOV EDI,dword ptr [ESI] */
    {   /* 0047df3a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47df3cu; recomp_jump(c, 0x47df50u); return; }  /* 0047df3c JE 0x47df50 */
    c->eip = 0x47df3cu; recomp_jump(c, 0x47df3eu); return;
}
__attribute__((noinline)) void fn_0047df3e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047df3e MOV ECX,EDI */
    {   /* 0047df40 CALL 0x41d410 */
        c->r[4] -= 4; wr32(c->r[4], 0x47df45u);
        recomp_call(c, 0x41d410u);
    }
    c->eip = 0x47df40u; recomp_jump(c, 0x47df45u); return;
}
__attribute__((noinline)) void fn_0047df45(X86 *RECOMP_CTX c) {
    {   /* 0047df45 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47df47u; recomp_jump(c, 0x47df55u); return; }  /* 0047df47 JNE 0x47df55 */
    c->eip = 0x47df47u; recomp_jump(c, 0x47df49u); return;
}
__attribute__((noinline)) void fn_0047df49(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047df49 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047df4c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47df4eu; recomp_jump(c, 0x47df38u); return; }  /* 0047df4e JNE 0x47df38 */
    c->eip = 0x47df4eu; recomp_jump(c, 0x47df50u); return;
}
__attribute__((noinline)) void fn_0047df50(X86 *RECOMP_CTX c) {
    {   /* 0047df50 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047df51 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047df53 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047df54 RET */
}
__attribute__((noinline)) void fn_0047df55(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047df55 MOV ECX,EDI */
    {   /* 0047df57 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047df58 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x47df59u; recomp_jump(c, 0x41d410u); return;  /* 0047df59 JMP 0x41d410 */
}
__attribute__((noinline)) void fn_0047df60(X86 *RECOMP_CTX c) {
    {   /* 0047df60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[1]);  /* 0047df61 MOV ESI,dword ptr [ECX] */
    {   /* 0047df63 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047df65 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x47df66u; recomp_jump(c, 0x47df80u); return; }  /* 0047df66 JE 0x47df80 */
    c->eip = 0x47df66u; recomp_jump(c, 0x47df68u); return;
}
__attribute__((noinline)) void fn_0047df68(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0047df68 MOV EDI,dword ptr [ESI] */
    {   /* 0047df6a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47df6cu; recomp_jump(c, 0x47df80u); return; }  /* 0047df6c JE 0x47df80 */
    c->eip = 0x47df6cu; recomp_jump(c, 0x47df6eu); return;
}
__attribute__((noinline)) void fn_0047df6e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047df6e MOV ECX,EDI */
    {   /* 0047df70 CALL 0x41d430 */
        c->r[4] -= 4; wr32(c->r[4], 0x47df75u);
        recomp_call(c, 0x41d430u);
    }
    c->eip = 0x47df70u; recomp_jump(c, 0x47df75u); return;
}
__attribute__((noinline)) void fn_0047df75(X86 *RECOMP_CTX c) {
    {   /* 0047df75 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47df77u; recomp_jump(c, 0x47df85u); return; }  /* 0047df77 JNE 0x47df85 */
    c->eip = 0x47df77u; recomp_jump(c, 0x47df79u); return;
}
__attribute__((noinline)) void fn_0047df79(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047df79 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047df7c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47df7eu; recomp_jump(c, 0x47df68u); return; }  /* 0047df7e JNE 0x47df68 */
    c->eip = 0x47df7eu; recomp_jump(c, 0x47df80u); return;
}
__attribute__((noinline)) void fn_0047df80(X86 *RECOMP_CTX c) {
    {   /* 0047df80 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047df81 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047df83 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047df84 RET */
}
__attribute__((noinline)) void fn_0047df85(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047df85 MOV ECX,EDI */
    {   /* 0047df87 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047df88 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x47df89u; recomp_jump(c, 0x41d430u); return;  /* 0047df89 JMP 0x41d430 */
}
__attribute__((noinline)) void fn_0047df90(X86 *RECOMP_CTX c) {
    {   /* 0047df90 SUB ESP,0x14 */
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
    {   /* 0047df93 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047df94 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 0047df95 MOV ESI,dword ptr [ESP + 0x20] */
    c->r[3] = c->r[1];  /* 0047df99 MOV EBX,ECX */
    {   /* 0047df9b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0047df9c MOV EDI,dword ptr [EBX + 0x8] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x4u))) & 0xffu);  /* 0047df9f MOV AL,byte ptr [EDI + 0x4] */
    {   /* 0047dfa2 CMP AL,0x21 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x21u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0xbf800000u));  /* 0047dfa4 MOV dword ptr [ESP + 0xc],0xbf800000 */
    if (!c->eflags_zf) { c->eip = 0x47dfacu; recomp_jump(c, 0x47e089u); return; }  /* 0047dfac JNE 0x47e089 */
    c->eip = 0x47dfacu; recomp_jump(c, 0x47dfb2u); return;
}
__attribute__((noinline)) void fn_0047dfb2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0047dfb2 MOV EAX,dword ptr [ESI] */
    {   /* 0047dfb4 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047dfb6 MOV ECX,ESI */
    {   /* 0047dfb8 CALL dword ptr [EAX + 0x288] */
        uint32_t t_ = rd32((c->r[0] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x47dfbeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47dfb8u; recomp_jump(c, 0x47dfbeu); return;
}
__attribute__((noinline)) void fn_0047dfbe(X86 *RECOMP_CTX c) {
    {   /* 0047dfbe FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0047dfc2 MOV ECX,ESI */
    {   /* 0047dfc4 CALL 0x5e8b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x47dfc9u);
        recomp_call(c, 0x5e8b60u);
    }
    c->eip = 0x47dfc4u; recomp_jump(c, 0x47dfc9u); return;
}
__attribute__((noinline)) void fn_0047dfc9(X86 *RECOMP_CTX c) {
    {   /* 0047dfc9 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0047dfcd MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 0047dfd0 CMP byte ptr [EDI + 0x90],0x5 */
        uint32_t ad_ = (c->r[7] + 0x90u);
        uint32_t a_ = rd8(ad_), b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0047dfd7 MOV ECX,ESI */
    if (!c->eflags_zf) { c->eip = 0x47dfd9u; recomp_jump(c, 0x47dfe7u); return; }  /* 0047dfd9 JNE 0x47dfe7 */
    c->eip = 0x47dfd9u; recomp_jump(c, 0x47dfdbu); return;
}
__attribute__((noinline)) void fn_0047dfdb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0047dfdb MOV EDX,dword ptr [ESI] */
    {   /* 0047dfdd PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dfdf CALL dword ptr [EDX + 0x288] */
        uint32_t t_ = rd32((c->r[2] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x47dfe5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47dfdfu; recomp_jump(c, 0x47dfe5u); return;
}
__attribute__((noinline)) void fn_0047dfe5(X86 *RECOMP_CTX c) {
    c->eip = 0x47dfe5u; recomp_jump(c, 0x47dff1u); return;  /* 0047dfe5 JMP 0x47dff1 */
}
__attribute__((noinline)) void fn_0047dfe7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0047dfe7 MOV EAX,dword ptr [ESI] */
    {   /* 0047dfe9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dfeb CALL dword ptr [EAX + 0x288] */
        uint32_t t_ = rd32((c->r[0] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x47dff1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47dfebu; recomp_jump(c, 0x47dff1u); return;
}
__attribute__((noinline)) void fn_0047dff1(X86 *RECOMP_CTX c) {
    {   /* 0047dff1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047dff2 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32(c->r[6]);  /* 0047dff6 MOV EBP,dword ptr [ESI] */
    c->r[1] = c->r[7];  /* 0047dff8 MOV ECX,EDI */
    {   /* 0047dffa CALL 0x4b25b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47dfffu);
        recomp_call(c, 0x4b25b0u);
    }
    c->eip = 0x47dffau; recomp_jump(c, 0x47dfffu); return;
}
__attribute__((noinline)) void fn_0047dfff(X86 *RECOMP_CTX c) {
    {   /* 0047dfff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047e000 MOV ECX,ESI */
    {   /* 0047e002 CALL dword ptr [EBP + 0x288] */
        uint32_t t_ = rd32((c->r[5] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e008u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e002u; recomp_jump(c, 0x47e008u); return;
}
__attribute__((noinline)) void fn_0047e008(X86 *RECOMP_CTX c) {
    {   /* 0047e008 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[7] + 0x88u));  /* 0047e00c MOV EDX,dword ptr [EDI + 0x88] */
    c->r[1] = (c->r[7] + 0x88u);  /* 0047e012 LEA ECX,dword ptr [EDI + 0x88] */
    {   /* 0047e018 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e01bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e018u; recomp_jump(c, 0x47e01bu); return;
}
__attribute__((noinline)) void fn_0047e01b(X86 *RECOMP_CTX c) {
    {   /* 0047e01b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0047e01d MOV ECX,EBX */
    c->r[5] = (uint32_t)((uint16_t)c->r[0]);  /* 0047e01f MOVZX EBP,AX */
    {   /* 0047e022 CALL 0x47d890 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e027u);
        recomp_call(c, 0x47d890u);
    }
    c->eip = 0x47e022u; recomp_jump(c, 0x47e027u); return;
}
__attribute__((noinline)) void fn_0047e027(X86 *RECOMP_CTX c) {
    {   /* 0047e027 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e028 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e02c CALL 0x466570 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e031u);
        recomp_call(c, 0x466570u);
    }
    c->eip = 0x47e02cu; recomp_jump(c, 0x47e031u); return;
}
__attribute__((noinline)) void fn_0047e031(X86 *RECOMP_CTX c) {
    {   /* 0047e031 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0047e033 MOV dword ptr [ESP + 0x24],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 0047e037 FILD dword ptr [ESP + 0x24] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x47e03bu; recomp_jump(c, 0x47e043u); return; }  /* 0047e03b JGE 0x47e043 */
    c->eip = 0x47e03bu; recomp_jump(c, 0x47e03du); return;
}
__attribute__((noinline)) void fn_0047e03d(X86 *RECOMP_CTX c) {
    {   /* 0047e03d FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x47e03du; recomp_jump(c, 0x47e043u); return;
}
__attribute__((noinline)) void fn_0047e043(X86 *RECOMP_CTX c) {
    {   /* 0047e043 FDIVR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0047e047 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0047e04b MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0047e04f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e051 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e052 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0047e056 FLD float ptr [ESP + 0x34] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0047e05a MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0047e05e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e05f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e060 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e061 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e066u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e061u; recomp_jump(c, 0x47e066u); return;
}
__attribute__((noinline)) void fn_0047e066(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0047e066 FLD float ptr [ESP + 0x30] */
    {   /* 0047e06a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e06b CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e070u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e06bu; recomp_jump(c, 0x47e070u); return;
}
__attribute__((noinline)) void fn_0047e070(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 0047e070 FLD float ptr [ESP + 0x38] */
    {   /* 0047e074 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e075 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e07au);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e075u; recomp_jump(c, 0x47e07au); return;
}
__attribute__((noinline)) void fn_0047e07a(X86 *RECOMP_CTX c) {
    {   /* 0047e07a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e07b CALL 0x53b920 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e080u);
        recomp_call(c, 0x53b920u);
    }
    c->eip = 0x47e07bu; recomp_jump(c, 0x47e080u); return;
}
__attribute__((noinline)) void fn_0047e080(X86 *RECOMP_CTX c) {
    {   /* 0047e080 ADD ESP,0x24 */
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
    {   /* 0047e083 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x47e084u; recomp_jump(c, 0x47e110u); return;  /* 0047e084 JMP 0x47e110 */
}
__attribute__((noinline)) void fn_0047e089(X86 *RECOMP_CTX c) {
    {   /* 0047e089 CMP AL,0x22 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x22u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47e08bu; recomp_jump(c, 0x47e114u); return; }  /* 0047e08b JNE 0x47e114 */
    c->eip = 0x47e08bu; recomp_jump(c, 0x47e091u); return;
}
__attribute__((noinline)) void fn_0047e091(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0047e091 MOV EAX,dword ptr [ESI] */
    {   /* 0047e093 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047e095 MOV ECX,ESI */
    {   /* 0047e097 CALL dword ptr [EAX + 0x288] */
        uint32_t t_ = rd32((c->r[0] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e09du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e097u; recomp_jump(c, 0x47e09du); return;
}
__attribute__((noinline)) void fn_0047e09d(X86 *RECOMP_CTX c) {
    {   /* 0047e09d FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[6]);  /* 0047e0a1 MOV EDX,dword ptr [ESI] */
    {   /* 0047e0a3 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047e0a5 MOV ECX,ESI */
    {   /* 0047e0a7 CALL dword ptr [EDX + 0x288] */
        uint32_t t_ = rd32((c->r[2] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e0adu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e0a7u; recomp_jump(c, 0x47e0adu); return;
}
__attribute__((noinline)) void fn_0047e0ad(X86 *RECOMP_CTX c) {
    {   /* 0047e0ad FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0047e0b1 MOV ECX,ESI */
    {   /* 0047e0b3 CALL 0x5e8b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e0b8u);
        recomp_call(c, 0x5e8b60u);
    }
    c->eip = 0x47e0b3u; recomp_jump(c, 0x47e0b8u); return;
}
__attribute__((noinline)) void fn_0047e0b8(X86 *RECOMP_CTX c) {
    {   /* 0047e0b8 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[6]);  /* 0047e0bc MOV EAX,dword ptr [ESI] */
    {   /* 0047e0be PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047e0c0 MOV ECX,ESI */
    {   /* 0047e0c2 CALL dword ptr [EAX + 0x288] */
        uint32_t t_ = rd32((c->r[0] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e0c8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e0c2u; recomp_jump(c, 0x47e0c8u); return;
}
__attribute__((noinline)) void fn_0047e0c8(X86 *RECOMP_CTX c) {
    {   /* 0047e0c8 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[7] + 0x74u));  /* 0047e0cc MOV EDX,dword ptr [EDI + 0x74] */
    c->r[1] = (c->r[7] + 0x74u);  /* 0047e0cf LEA ECX,dword ptr [EDI + 0x74] */
    {   /* 0047e0d2 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e0d5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e0d2u; recomp_jump(c, 0x47e0d5u); return;
}
__attribute__((noinline)) void fn_0047e0d5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0047e0d5 FLD float ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0047e0d9 MOV ECX,dword ptr [ESP + 0x28] */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0047e0dd MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0047e0e1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e0e3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0047e0e4 MOVZX EAX,AX */
    {   /* 0047e0e7 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e0ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e0ed PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e0ee CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e0f3u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e0eeu; recomp_jump(c, 0x47e0f3u); return;
}
__attribute__((noinline)) void fn_0047e0f3(X86 *RECOMP_CTX c) {
    {   /* 0047e0f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0047e0f4 FLD float ptr [ESP + 0x2c] */
    {   /* 0047e0f8 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e0fdu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e0f8u; recomp_jump(c, 0x47e0fdu); return;
}
__attribute__((noinline)) void fn_0047e0fd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0047e0fd FLD float ptr [ESP + 0x28] */
    {   /* 0047e101 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e102 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e107u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e102u; recomp_jump(c, 0x47e107u); return;
}
__attribute__((noinline)) void fn_0047e107(X86 *RECOMP_CTX c) {
    {   /* 0047e107 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e108 CALL 0x53b920 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e10du);
        recomp_call(c, 0x53b920u);
    }
    c->eip = 0x47e108u; recomp_jump(c, 0x47e10du); return;
}
__attribute__((noinline)) void fn_0047e10d(X86 *RECOMP_CTX c) {
    {   /* 0047e10d ADD ESP,0x20 */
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
    c->eip = 0x47e10du; recomp_jump(c, 0x47e110u); return;
}
__attribute__((noinline)) void fn_0047e110(X86 *RECOMP_CTX c) {
    {   /* 0047e110 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x47e110u; recomp_jump(c, 0x47e114u); return;
}
__attribute__((noinline)) void fn_0047e114(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0047e114 MOV EAX,dword ptr [ESI] */
    {   /* 0047e116 PUSH 0x2a */
        uint32_t v_ = 0x2au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047e118 MOV ECX,ESI */
    {   /* 0047e11a CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e120u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e11au; recomp_jump(c, 0x47e120u); return;
}
__attribute__((noinline)) void fn_0047e120(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0047e120 MOV dword ptr [ESP + 0x28],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x28u)));  /* 0047e124 FILD dword ptr [ESP + 0x28] */
    {   /* 0047e128 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047e129 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047e12a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047e12b FADD float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0047e12e ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0047e131 RET 0x8 */
}
__attribute__((noinline)) void fn_0047e140(X86 *RECOMP_CTX c) {
    {   /* 0047e140 SUB ESP,0x8 */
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
    {   /* 0047e143 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0047e144 MOV EBX,ECX */
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 0047e146 MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 0047e149 CMP byte ptr [EAX + 0x4],0x14 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x14u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(0xbf800000u));  /* 0047e14d MOV dword ptr [ESP + 0x4],0xbf800000 */
    if (!c->eflags_zf) { c->eip = 0x47e155u; recomp_jump(c, 0x47e211u); return; }  /* 0047e155 JNE 0x47e211 */
    c->eip = 0x47e155u; recomp_jump(c, 0x47e15bu); return;
}
__attribute__((noinline)) void fn_0047e15b(X86 *RECOMP_CTX c) {
    {   /* 0047e15b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e15c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0047e15d MOV ESI,dword ptr [ESP + 0x18] */
    c->r[2] = rd32(c->r[6]);  /* 0047e161 MOV EDX,dword ptr [ESI] */
    {   /* 0047e163 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e164 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047e166 MOV ECX,ESI */
    {   /* 0047e168 CALL dword ptr [EDX + 0x288] */
        uint32_t t_ = rd32((c->r[2] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e16eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e168u; recomp_jump(c, 0x47e16eu); return;
}
__attribute__((noinline)) void fn_0047e16e(X86 *RECOMP_CTX c) {
    {   /* 0047e16e FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0047e172 MOV EDI,dword ptr [EBX + 0x8] */
    c->r[5] = rd32(c->r[6]);  /* 0047e175 MOV EBP,dword ptr [ESI] */
    c->r[1] = c->r[7];  /* 0047e177 MOV ECX,EDI */
    {   /* 0047e179 CALL 0x4ac380 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e17eu);
        recomp_call(c, 0x4ac380u);
    }
    c->eip = 0x47e179u; recomp_jump(c, 0x47e17eu); return;
}
__attribute__((noinline)) void fn_0047e17e(X86 *RECOMP_CTX c) {
    {   /* 0047e17e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047e17f MOV ECX,ESI */
    {   /* 0047e181 CALL dword ptr [EBP + 0x288] */
        uint32_t t_ = rd32((c->r[5] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e187u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e181u; recomp_jump(c, 0x47e187u); return;
}
__attribute__((noinline)) void fn_0047e187(X86 *RECOMP_CTX c) {
    {   /* 0047e187 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e18b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e18c CALL 0x466570 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e191u);
        recomp_call(c, 0x466570u);
    }
    c->eip = 0x47e18cu; recomp_jump(c, 0x47e191u); return;
}
__attribute__((noinline)) void fn_0047e191(X86 *RECOMP_CTX c) {
    {   /* 0047e191 ADD ESP,0x4 */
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
    {   /* 0047e194 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0047e196 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0047e19a FILD dword ptr [ESP + 0x1c] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x47e19eu; recomp_jump(c, 0x47e1a6u); return; }  /* 0047e19e JGE 0x47e1a6 */
    c->eip = 0x47e19eu; recomp_jump(c, 0x47e1a0u); return;
}
__attribute__((noinline)) void fn_0047e1a0(X86 *RECOMP_CTX c) {
    {   /* 0047e1a0 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x47e1a0u; recomp_jump(c, 0x47e1a6u); return;
}
__attribute__((noinline)) void fn_0047e1a6(X86 *RECOMP_CTX c) {
    {   /* 0047e1a6 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 0047e1aa FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0047e1b0 FLD float ptr [ESP + 0x1c] */
    {   /* 0047e1b4 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047e1b6 FNSTSW AX */
    {   /* 0047e1b8 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x47e1bbu; recomp_jump(c, 0x47e1c7u); return; }  /* 0047e1bb JP 0x47e1c7 */
    c->eip = 0x47e1bbu; recomp_jump(c, 0x47e1bdu); return;
}
__attribute__((noinline)) void fn_0047e1bd(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0047e1bd MOV dword ptr [ESP + 0x1c],0x0 */
    c->eip = 0x47e1c5u; recomp_jump(c, 0x47e1d8u); return;  /* 0047e1c5 JMP 0x47e1d8 */
}
__attribute__((noinline)) void fn_0047e1c7(X86 *RECOMP_CTX c) {
    {   /* 0047e1c7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0047e1c9 MOV ECX,EBX */
    {   /* 0047e1cb CALL 0x47d890 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e1d0u);
        recomp_call(c, 0x47d890u);
    }
    c->eip = 0x47e1cbu; recomp_jump(c, 0x47e1d0u); return;
}
__attribute__((noinline)) void fn_0047e1d0(X86 *RECOMP_CTX c) {
    {   /* 0047e1d0 FDIV float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 0047e1d4 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x47e1d4u; recomp_jump(c, 0x47e1d8u); return;
}
__attribute__((noinline)) void fn_0047e1d8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0047e1d8 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0047e1dc MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0047e1e0 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0047e1e4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0xe4u)));  /* 0047e1e5 MOVZX EAX,word ptr [EDI + 0xe4] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0047e1ec MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0047e1f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e1f1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x28u)));  /* 0047e1f2 FILD dword ptr [ESP + 0x28] */
    {   /* 0047e1f6 FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0047e1fc CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e201u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e1fcu; recomp_jump(c, 0x47e201u); return;
}
__attribute__((noinline)) void fn_0047e201(X86 *RECOMP_CTX c) {
    {   /* 0047e201 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e202 CALL 0x53bbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e207u);
        recomp_call(c, 0x53bbc0u);
    }
    c->eip = 0x47e202u; recomp_jump(c, 0x47e207u); return;
}
__attribute__((noinline)) void fn_0047e207(X86 *RECOMP_CTX c) {
    {   /* 0047e207 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e20b ADD ESP,0x10 */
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
    {   /* 0047e20e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047e20f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047e210 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x47e210u; recomp_jump(c, 0x47e211u); return;
}
__attribute__((noinline)) void fn_0047e211(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0047e211 FLD float ptr [ESP + 0x4] */
    {   /* 0047e215 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e21au);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e215u; recomp_jump(c, 0x47e21au); return;
}
__attribute__((noinline)) void fn_0047e21a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0047e21a MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0047e21e FILD dword ptr [ESP + 0x10] */
    {   /* 0047e222 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    fpush(c, (double)rdf32(c->r[4]));  /* 0047e223 FLD float ptr [ESP] */
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 0047e226 FSUBR ST1 */
    {   /* 0047e228 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047e22e FNSTSW AX */
    {   /* 0047e230 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e233u; recomp_jump(c, 0x47e23bu); return; }  /* 0047e233 JE 0x47e23b */
    c->eip = 0x47e233u; recomp_jump(c, 0x47e235u); return;
}
__attribute__((noinline)) void fn_0047e235(X86 *RECOMP_CTX c) {
    {   /* 0047e235 FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x47e235u; recomp_jump(c, 0x47e23bu); return;
}
__attribute__((noinline)) void fn_0047e23b(X86 *RECOMP_CTX c) {
    {   /* 0047e23b ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047e23e RET 0x4 */
}
__attribute__((noinline)) void fn_0047e250(X86 *RECOMP_CTX c) {
    {   /* 0047e250 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0047e251 MOV EBX,ECX */
    c->r[0] = rd32(c->r[3]);  /* 0047e253 MOV EAX,dword ptr [EBX] */
    {   /* 0047e255 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047e257 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e258 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x47e259u; recomp_jump(c, 0x47e277u); return; }  /* 0047e259 JE 0x47e277 */
    c->eip = 0x47e259u; recomp_jump(c, 0x47e25bu); return;
}
__attribute__((noinline)) void fn_0047e25b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0047e25b MOV ESI,dword ptr [EAX] */
    {   /* 0047e25d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e25fu; recomp_jump(c, 0x47e277u); return; }  /* 0047e25f JE 0x47e277 */
    c->eip = 0x47e25fu; recomp_jump(c, 0x47e261u); return;
}
__attribute__((noinline)) void fn_0047e261(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047e261 MOV ECX,ESI */
    {   /* 0047e263 CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e268u);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x47e263u; recomp_jump(c, 0x47e268u); return;
}
__attribute__((noinline)) void fn_0047e268(X86 *RECOMP_CTX c) {
    {   /* 0047e268 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e26au; recomp_jump(c, 0x47e277u); return; }  /* 0047e26a JE 0x47e277 */
    c->eip = 0x47e26au; recomp_jump(c, 0x47e26cu); return;
}
__attribute__((noinline)) void fn_0047e26c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047e26c MOV ECX,ESI */
    {   /* 0047e26e CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e273u);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x47e26eu; recomp_jump(c, 0x47e273u); return;
}
__attribute__((noinline)) void fn_0047e273(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0047e273 MOV ESI,EAX */
    c->eip = 0x47e275u; recomp_jump(c, 0x47e279u); return;  /* 0047e275 JMP 0x47e279 */
}
__attribute__((noinline)) void fn_0047e277(X86 *RECOMP_CTX c) {
    {   /* 0047e277 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47e277u; recomp_jump(c, 0x47e279u); return;
}
__attribute__((noinline)) void fn_0047e279(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 0047e279 MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 0047e27c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e27e PUSH 0xaafcd8 */
        uint32_t v_ = 0xaafcd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e283 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e288 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e28a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e28b CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47e290u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47e28bu; recomp_jump(c, 0x47e290u); return;
}
__attribute__((noinline)) void fn_0047e290(X86 *RECOMP_CTX c) {
    {   /* 0047e290 ADD ESP,0x14 */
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
    {   /* 0047e293 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 0047e295 MOV EDI,EAX */
    if (c->eflags_zf) { c->eip = 0x47e297u; recomp_jump(c, 0x47e2d0u); return; }  /* 0047e297 JE 0x47e2d0 */
    c->eip = 0x47e297u; recomp_jump(c, 0x47e299u); return;
}
__attribute__((noinline)) void fn_0047e299(X86 *RECOMP_CTX c) {
    {   /* 0047e299 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e29bu; recomp_jump(c, 0x47e2d0u); return; }  /* 0047e29b JE 0x47e2d0 */
    c->eip = 0x47e29bu; recomp_jump(c, 0x47e29du); return;
}
__attribute__((noinline)) void fn_0047e29d(X86 *RECOMP_CTX c) {
    {   /* 0047e29d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e29f PUSH 0xaaf6a0 */
        uint32_t v_ = 0xaaf6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e2a4 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e2a9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e2ab PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e2ac CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47e2b1u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47e2acu; recomp_jump(c, 0x47e2b1u); return;
}
__attribute__((noinline)) void fn_0047e2b1(X86 *RECOMP_CTX c) {
    {   /* 0047e2b1 ADD ESP,0x14 */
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
    {   /* 0047e2b4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e2b6u; recomp_jump(c, 0x47e2d0u); return; }  /* 0047e2b6 JE 0x47e2d0 */
    c->eip = 0x47e2b6u; recomp_jump(c, 0x47e2b8u); return;
}
__attribute__((noinline)) void fn_0047e2b8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0047e2b8 MOV ECX,EAX */
    {   /* 0047e2ba CALL 0x50f4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e2bfu);
        recomp_call(c, 0x50f4c0u);
    }
    c->eip = 0x47e2bau; recomp_jump(c, 0x47e2bfu); return;
}
__attribute__((noinline)) void fn_0047e2bf(X86 *RECOMP_CTX c) {
    {   /* 0047e2bf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047e2c0 MOV ECX,EDI */
    {   /* 0047e2c2 CALL 0x462f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e2c7u);
        recomp_call(c, 0x462f30u);
    }
    c->eip = 0x47e2c2u; recomp_jump(c, 0x47e2c7u); return;
}
__attribute__((noinline)) void fn_0047e2c7(X86 *RECOMP_CTX c) {
    {   /* 0047e2c7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e2c9u; recomp_jump(c, 0x47e2d0u); return; }  /* 0047e2c9 JE 0x47e2d0 */
    c->eip = 0x47e2c9u; recomp_jump(c, 0x47e2cbu); return;
}
__attribute__((noinline)) void fn_0047e2cb(X86 *RECOMP_CTX c) {
    {   /* 0047e2cb CMP byte ptr [EAX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x47e2ceu; recomp_jump(c, 0x47e2e1u); return; }  /* 0047e2ce JNE 0x47e2e1 */
    c->eip = 0x47e2ceu; recomp_jump(c, 0x47e2d0u); return;
}
__attribute__((noinline)) void fn_0047e2d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0047e2d0 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[3] + 0x8u));  /* 0047e2d4 MOV EDX,dword ptr [EBX + 0x8] */
    {   /* 0047e2d7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e2d8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e2d9 CALL 0x469670 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e2deu);
        recomp_call(c, 0x469670u);
    }
    c->eip = 0x47e2d9u; recomp_jump(c, 0x47e2deu); return;
}
__attribute__((noinline)) void fn_0047e2de(X86 *RECOMP_CTX c) {
    {   /* 0047e2de ADD ESP,0x8 */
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
    c->eip = 0x47e2deu; recomp_jump(c, 0x47e2e1u); return;
}
__attribute__((noinline)) void fn_0047e2e1(X86 *RECOMP_CTX c) {
    {   /* 0047e2e1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047e2e3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047e2e4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047e2e5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x47e2e6u; recomp_jump(c, 0x47e2edu); return; }  /* 0047e2e6 JE 0x47e2ed */
    c->eip = 0x47e2e6u; recomp_jump(c, 0x47e2e8u); return;
}
__attribute__((noinline)) void fn_0047e2e8(X86 *RECOMP_CTX c) {
    {   /* 0047e2e8 CMP byte ptr [EAX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x47e2ebu; recomp_jump(c, 0x47e2efu); return; }  /* 0047e2eb JNE 0x47e2ef */
    c->eip = 0x47e2ebu; recomp_jump(c, 0x47e2edu); return;
}
__attribute__((noinline)) void fn_0047e2ed(X86 *RECOMP_CTX c) {
    {   /* 0047e2ed XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47e2edu; recomp_jump(c, 0x47e2efu); return;
}
__attribute__((noinline)) void fn_0047e2ef(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047e2ef RET 0x4 */
}
__attribute__((noinline)) void fn_0047e300(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0047e300 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0047e303 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e305 PUSH 0xaaf928 */
        uint32_t v_ = 0xaaf928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e30a PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e30f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e311 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e312 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47e317u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47e312u; recomp_jump(c, 0x47e317u); return;
}
__attribute__((noinline)) void fn_0047e317(X86 *RECOMP_CTX c) {
    {   /* 0047e317 ADD ESP,0x14 */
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
    {   /* 0047e31a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e31cu; recomp_jump(c, 0x47e350u); return; }  /* 0047e31c JE 0x47e350 */
    c->eip = 0x47e31cu; recomp_jump(c, 0x47e31eu); return;
}
__attribute__((noinline)) void fn_0047e31e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[0] + 0x8u))) & 0xffffu);  /* 0047e31e MOV CX,word ptr [EAX + 0x8] */
    {   /* 0047e322 CMP CX,0xffff */
        uint32_t a_ = (uint16_t)c->r[1], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47e327u; recomp_jump(c, 0x47e33cu); return; }  /* 0047e327 JNE 0x47e33c */
    c->eip = 0x47e327u; recomp_jump(c, 0x47e329u); return;
}
__attribute__((noinline)) void fn_0047e329(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0047e329 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0047e32c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[1] + 0x1u);  /* 0047e32d LEA ESI,dword ptr [ECX + 0x1] */
    c->eip = 0x47e32du; recomp_jump(c, 0x47e330u); return;
}
__attribute__((noinline)) void fn_0047e330(X86 *RECOMP_CTX c) {
L_0047e330: ;
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0047e330 MOV DL,byte ptr [ECX] */
    {   /* 0047e332 INC ECX */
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
    {   /* 0047e333 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0047e330u); }  /* 0047e335 JNE 0x47e330 */
    c->eip = 0x47e335u; recomp_jump(c, 0x47e337u); return;
}
__attribute__((noinline)) void fn_0047e337(X86 *RECOMP_CTX c) {
    {   /* 0047e337 SUB ECX,ESI */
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
    {   /* 0047e339 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x47e33au; recomp_jump(c, 0x47e33fu); return;  /* 0047e33a JMP 0x47e33f */
}
__attribute__((noinline)) void fn_0047e33c(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[1]);  /* 0047e33c MOVZX ECX,CX */
    c->eip = 0x47e33cu; recomp_jump(c, 0x47e33fu); return;
}
__attribute__((noinline)) void fn_0047e33f(X86 *RECOMP_CTX c) {
    {   /* 0047e33f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e341u; recomp_jump(c, 0x47e350u); return; }  /* 0047e341 JE 0x47e350 */
    c->eip = 0x47e341u; recomp_jump(c, 0x47e343u); return;
}
__attribute__((noinline)) void fn_0047e343(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0047e343 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0047e346 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47e348u; recomp_jump(c, 0x47e355u); return; }  /* 0047e348 JNE 0x47e355 */
    c->eip = 0x47e348u; recomp_jump(c, 0x47e34au); return;
}
__attribute__((noinline)) void fn_0047e34a(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 0047e34a MOV EAX,0x9eb416 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047e34f RET */
}
__attribute__((noinline)) void fn_0047e350(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf0e0u);  /* 0047e350 MOV EAX,dword ptr [0xadf0e0] */
    c->eip = 0x47e350u; recomp_jump(c, 0x47e355u); return;
}
__attribute__((noinline)) void fn_0047e355(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047e355 RET */
}
__attribute__((noinline)) void fn_0047e360(X86 *RECOMP_CTX c) {
    {   /* 0047e360 SUB ESP,0xc */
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
    {   /* 0047e363 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e364 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e365 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e366 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e367 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e369 PUSH 0xab2218 */
        uint32_t v_ = 0xab2218u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0047e36e MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0047e370 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0047e373 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e378 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e37a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0xbf800000u));  /* 0047e37b MOV dword ptr [ESP + 0x24],0xbf800000 */
    {   /* 0047e383 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47e388u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47e383u; recomp_jump(c, 0x47e388u); return;
}
__attribute__((noinline)) void fn_0047e388(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0047e388 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0047e38b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e38d PUSH 0xaaf850 */
        uint32_t v_ = 0xaaf850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e392 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e397 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e399 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[0];  /* 0047e39a MOV EBP,EAX */
    {   /* 0047e39c CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47e3a1u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47e39cu; recomp_jump(c, 0x47e3a1u); return;
}
__attribute__((noinline)) void fn_0047e3a1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 0047e3a1 MOV EDX,dword ptr [EDI + 0x8] */
    {   /* 0047e3a4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e3a6 PUSH 0xaafd30 */
        uint32_t v_ = 0xaafd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e3ab PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e3b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e3b2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 0047e3b3 MOV EBX,EAX */
    {   /* 0047e3b5 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47e3bau);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47e3b5u; recomp_jump(c, 0x47e3bau); return;
}
__attribute__((noinline)) void fn_0047e3ba(X86 *RECOMP_CTX c) {
    {   /* 0047e3ba PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e3bc PUSH 0xaafd30 */
        uint32_t v_ = 0xaafd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e3c1 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 0047e3c6 MOV dword ptr [ESP + 0x5c],EAX */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0047e3ca MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0047e3cd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e3cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e3d0 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47e3d5u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47e3d0u; recomp_jump(c, 0x47e3d5u); return;
}
__attribute__((noinline)) void fn_0047e3d5(X86 *RECOMP_CTX c) {
    {   /* 0047e3d5 ADD ESP,0x50 */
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
    {   /* 0047e3d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e3dau; recomp_jump(c, 0x47e3e1u); return; }  /* 0047e3da JE 0x47e3e1 */
    c->eip = 0x47e3dau; recomp_jump(c, 0x47e3dcu); return;
}
__attribute__((noinline)) void fn_0047e3dc(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 0047e3dc MOV ESI,dword ptr [EAX + 0x4] */
    c->eip = 0x47e3dfu; recomp_jump(c, 0x47e3e3u); return;  /* 0047e3df JMP 0x47e3e3 */
}
__attribute__((noinline)) void fn_0047e3e1(X86 *RECOMP_CTX c) {
    {   /* 0047e3e1 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47e3e1u; recomp_jump(c, 0x47e3e3u); return;
}
__attribute__((noinline)) void fn_0047e3e3(X86 *RECOMP_CTX c) {
    {   /* 0047e3e3 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47e3e5u; recomp_jump(c, 0x47e4a5u); return; }  /* 0047e3e5 JNE 0x47e4a5 */
    c->eip = 0x47e3e5u; recomp_jump(c, 0x47e3ebu); return;
}
__attribute__((noinline)) void fn_0047e3eb(X86 *RECOMP_CTX c) {
    {   /* 0047e3eb TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e3edu; recomp_jump(c, 0x47e691u); return; }  /* 0047e3ed JE 0x47e691 */
    c->eip = 0x47e3edu; recomp_jump(c, 0x47e3f3u); return;
}
__attribute__((noinline)) void fn_0047e3f3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0xcu));  /* 0047e3f3 MOV EDX,dword ptr [EBX + 0xc] */
    c->r[1] = (c->r[3] + 0xcu);  /* 0047e3f6 LEA ECX,dword ptr [EBX + 0xc] */
    {   /* 0047e3f9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e3fa CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x47e3fcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e3fau; recomp_jump(c, 0x47e3fcu); return;
}
__attribute__((noinline)) void fn_0047e3fc(X86 *RECOMP_CTX c) {
    {   /* 0047e3fc FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x47e3fcu; recomp_jump(c, 0x47e400u); return;
}
__attribute__((noinline)) void fn_0047e400(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0047e400 MOV EAX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0047e404 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x20u))) & 0xffu);  /* 0047e408 MOV AL,byte ptr [ESP + 0x20] */
    {   /* 0047e40c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e40eu; recomp_jump(c, 0x47e691u); return; }  /* 0047e40e JE 0x47e691 */
    c->eip = 0x47e40eu; recomp_jump(c, 0x47e414u); return;
}
__attribute__((noinline)) void fn_0047e414(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 0047e414 MOV AL,byte ptr [ESP + 0x28] */
    {   /* 0047e418 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e41au; recomp_jump(c, 0x47e5b2u); return; }  /* 0047e41a JE 0x47e5b2 */
    c->eip = 0x47e41au; recomp_jump(c, 0x47e420u); return;
}
__attribute__((noinline)) void fn_0047e420(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0047e420 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0047e424 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad51d4u);  /* 0047e425 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0047e42b CALL 0x5d5280 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e430u);
        recomp_call(c, 0x5d5280u);
    }
    c->eip = 0x47e42bu; recomp_jump(c, 0x47e430u); return;
}
__attribute__((noinline)) void fn_0047e430(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xad51d4u);  /* 0047e430 MOV ESI,dword ptr [0xad51d4] */
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x11cu)));  /* 0047e436 FILD dword ptr [ESI + 0x11c] */
    {   /* 0047e43c FMUL double ptr [0x9f95c0] */
        double v_ = rdf64(0x9f95c0u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0047e442 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e444 FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));  /* 0047e448 FST float ptr [ESP + 0x10] */
    {   /* 0047e44c CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e451u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e44cu; recomp_jump(c, 0x47e451u); return;
}
__attribute__((noinline)) void fn_0047e451(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0047e451 MOV dword ptr [ESP + 0x20],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0047e455 FILD dword ptr [ESP + 0x20] */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0047e459 FLD float ptr [ESP + 0x10] */
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 0047e45d FSUBR ST1 */
    {   /* 0047e45f FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047e465 FNSTSW AX */
    {   /* 0047e467 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e46au; recomp_jump(c, 0x47e472u); return; }  /* 0047e46a JE 0x47e472 */
    c->eip = 0x47e46au; recomp_jump(c, 0x47e46cu); return;
}
__attribute__((noinline)) void fn_0047e46c(X86 *RECOMP_CTX c) {
    {   /* 0047e46c FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x47e46cu; recomp_jump(c, 0x47e472u); return;
}
__attribute__((noinline)) void fn_0047e472(X86 *RECOMP_CTX c) {
    {   /* 0047e472 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0047e476 FLD float ptr [ESP + 0x10] */
    {   /* 0047e47a FCOMP float ptr [ESP + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047e47e FNSTSW AX */
    {   /* 0047e480 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x47e483u; recomp_jump(c, 0x47e497u); return; }  /* 0047e483 JNP 0x47e497 */
    c->eip = 0x47e483u; recomp_jump(c, 0x47e485u); return;
}
__attribute__((noinline)) void fn_0047e485(X86 *RECOMP_CTX c) {
    {   /* 0047e485 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047e487 MOV ECX,ESI */
    {   /* 0047e489 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e48eu);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x47e489u; recomp_jump(c, 0x47e48eu); return;
}
__attribute__((noinline)) void fn_0047e48e(X86 *RECOMP_CTX c) {
    {   /* 0047e48e CMP EAX,0x4 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x47e491u; recomp_jump(c, 0x47e691u); return; }  /* 0047e491 JL 0x47e691 */
    c->eip = 0x47e491u; recomp_jump(c, 0x47e497u); return;
}
__attribute__((noinline)) void fn_0047e497(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0047e497 FLD float ptr [ESP + 0x14] */
    {   /* 0047e49b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047e49c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047e49d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047e49e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047e49f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047e4a2 RET 0xc */
}
__attribute__((noinline)) void fn_0047e4a5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0047e4a5 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0047e4a9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e4abu; recomp_jump(c, 0x47e5aau); return; }  /* 0047e4ab JE 0x47e5aa */
    c->eip = 0x47e4abu; recomp_jump(c, 0x47e4b1u); return;
}
__attribute__((noinline)) void fn_0047e4b1(X86 *RECOMP_CTX c) {
    {   /* 0047e4b1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e4b3u; recomp_jump(c, 0x47e5aau); return; }  /* 0047e4b3 JE 0x47e5aa */
    c->eip = 0x47e4b3u; recomp_jump(c, 0x47e4b9u); return;
}
__attribute__((noinline)) void fn_0047e4b9(X86 *RECOMP_CTX c) {
    {   /* 0047e4b9 CMP dword ptr [ESI + 0x34],0x3 */
        uint32_t ad_ = (c->r[6] + 0x34u);
        uint32_t a_ = rd32(ad_), b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47e4bdu; recomp_jump(c, 0x47e540u); return; }  /* 0047e4bd JNE 0x47e540 */
    c->eip = 0x47e4bdu; recomp_jump(c, 0x47e4c3u); return;
}
__attribute__((noinline)) void fn_0047e4c3(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[5] + 0x4u)));  /* 0047e4c3 FILD dword ptr [EBP + 0x4] */
    {   /* 0047e4c6 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 0047e4ca FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0047e4d0 FLD float ptr [ESP + 0x10] */
    {   /* 0047e4d4 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047e4d6 FNSTSW AX */
    {   /* 0047e4d8 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x47e4dbu; recomp_jump(c, 0x47e400u); return; }  /* 0047e4db JNP 0x47e400 */
    c->eip = 0x47e4dbu; recomp_jump(c, 0x47e4e1u); return;
}
__attribute__((noinline)) void fn_0047e4e1(X86 *RECOMP_CTX c) {
    {   /* 0047e4e1 ADD ESI,0x24 */
        uint32_t a_ = c->r[6], b_ = 0x24u;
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
    if (c->eflags_zf) { c->eip = 0x47e4e4u; recomp_jump(c, 0x47e400u); return; }  /* 0047e4e4 JE 0x47e400 */
    c->eip = 0x47e4e4u; recomp_jump(c, 0x47e4eau); return;
}
__attribute__((noinline)) void fn_0047e4ea(X86 *RECOMP_CTX c) {
    c->r[5] = 0x100u;  /* 0047e4ea MOV EBP,0x100 */
    ;  /* 0047e4ef NOP */
    c->eip = 0x47e4efu; recomp_jump(c, 0x47e4f0u); return;
}
__attribute__((noinline)) void fn_0047e4f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0047e4f0 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0047e4f3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e4f5u; recomp_jump(c, 0x47e400u); return; }  /* 0047e4f5 JE 0x47e400 */
    c->eip = 0x47e4f5u; recomp_jump(c, 0x47e4fbu); return;
}
__attribute__((noinline)) void fn_0047e4fb(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[1] + 0x1cu));  /* 0047e4fb MOV EBX,dword ptr [ECX + 0x1c] */
    {   /* 0047e4fe TEST dword ptr [EBX + 0x58],EBP */
        uint32_t r_ = (rd32((c->r[3] + 0x58u)) & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e501u; recomp_jump(c, 0x47e510u); return; }  /* 0047e501 JE 0x47e510 */
    c->eip = 0x47e501u; recomp_jump(c, 0x47e503u); return;
}
__attribute__((noinline)) void fn_0047e503(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xade710u));  /* 0047e503 FLD float ptr [0xade710] */
    {   /* 0047e509 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e50eu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e509u; recomp_jump(c, 0x47e50eu); return;
}
__attribute__((noinline)) void fn_0047e50e(X86 *RECOMP_CTX c) {
    c->eip = 0x47e50eu; recomp_jump(c, 0x47e515u); return;  /* 0047e50e JMP 0x47e515 */
}
__attribute__((noinline)) void fn_0047e510(X86 *RECOMP_CTX c) {
    {   /* 0047e510 CALL 0x412920 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e515u);
        recomp_call(c, 0x412920u);
    }
    c->eip = 0x47e510u; recomp_jump(c, 0x47e515u); return;
}
__attribute__((noinline)) void fn_0047e515(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0047e515 MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 0047e518 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0047e51a MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0047e51e FILD dword ptr [ESP + 0x14] */
    {   /* 0047e522 FMUL float ptr [EBX + 0x94] */
        double v_ = (double)rdf32((c->r[3] + 0x94u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0047e528 FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0047e52c FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x47e530u; recomp_jump(c, 0x47e400u); return; }  /* 0047e530 JE 0x47e400 */
    c->eip = 0x47e530u; recomp_jump(c, 0x47e536u); return;
}
__attribute__((noinline)) void fn_0047e536(X86 *RECOMP_CTX c) {
    {   /* 0047e536 ADD ESI,-0x4 */
        uint32_t a_ = c->r[6], b_ = 0xfffffffcu;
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
    if (!c->eflags_zf) { c->eip = 0x47e539u; recomp_jump(c, 0x47e4f0u); return; }  /* 0047e539 JNE 0x47e4f0 */
    c->eip = 0x47e539u; recomp_jump(c, 0x47e53bu); return;
}
__attribute__((noinline)) void fn_0047e53b(X86 *RECOMP_CTX c) {
    c->eip = 0x47e53bu; recomp_jump(c, 0x47e400u); return;  /* 0047e53b JMP 0x47e400 */
}
__attribute__((noinline)) void fn_0047e540(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0047e540 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0047e543 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e544 CALL 0x47d2c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e549u);
        recomp_call(c, 0x47d2c0u);
    }
    c->eip = 0x47e544u; recomp_jump(c, 0x47e549u); return;
}
__attribute__((noinline)) void fn_0047e549(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 0047e549 MOV EDX,dword ptr [ESI + 0x24] */
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 0047e54c MOVZX ECX,AX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0047e54f MOV dword ptr [ESP + 0x18],ECX */
    {   /* 0047e553 ADD ESP,0x4 */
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
    c->r[1] = (c->r[6] + 0x24u);  /* 0047e556 LEA ECX,dword ptr [ESI + 0x24] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0047e559 FILD dword ptr [ESP + 0x14] */
    {   /* 0047e55d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e55f FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e563 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x47e565u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e563u; recomp_jump(c, 0x47e565u); return;
}
__attribute__((noinline)) void fn_0047e565(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0047e565 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0047e568 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e56c CMP byte ptr [EAX + 0x4],0x15 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x15u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47e570u; recomp_jump(c, 0x47e584u); return; }  /* 0047e570 JNE 0x47e584 */
    c->eip = 0x47e570u; recomp_jump(c, 0x47e572u); return;
}
__attribute__((noinline)) void fn_0047e572(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(0xade3b0u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0047e57c FIADD dword ptr [EBP + 0x4] */
        double v_ = (double)(int32_t)rd32((c->r[5] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x47e57fu; recomp_jump(c, 0x47e3fcu); return;  /* 0047e57f JMP 0x47e3fc */
}
__attribute__((noinline)) void fn_0047e584(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 0047e584 MOV ECX,dword ptr [EBP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0047e587 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0047e58b MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0047e58f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0047e590 MOV dword ptr [ESP + 0x1c],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0047e594 FILD dword ptr [ESP + 0x1c] */
    {   /* 0047e598 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e599 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e59a FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e59d CALL 0x53cec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e5a2u);
        recomp_call(c, 0x53cec0u);
    }
    c->eip = 0x47e59du; recomp_jump(c, 0x47e5a2u); return;
}
__attribute__((noinline)) void fn_0047e5a2(X86 *RECOMP_CTX c) {
    {   /* 0047e5a2 ADD ESP,0xc */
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
    c->eip = 0x47e5a5u; recomp_jump(c, 0x47e3fcu); return;  /* 0047e5a5 JMP 0x47e3fc */
}
__attribute__((noinline)) void fn_0047e5aa(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[5] + 0x4u)));  /* 0047e5aa FILD dword ptr [EBP + 0x4] */
    c->eip = 0x47e5adu; recomp_jump(c, 0x47e3fcu); return;  /* 0047e5ad JMP 0x47e3fc */
}
__attribute__((noinline)) void fn_0047e5b2(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 0047e5b2 MOV ESI,dword ptr [ESP + 0x24] */
    c->r[1] = rd32(0xad51d4u);  /* 0047e5b6 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0047e5bc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e5bd CALL 0x5d5230 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e5c2u);
        recomp_call(c, 0x5d5230u);
    }
    c->eip = 0x47e5bdu; recomp_jump(c, 0x47e5c2u); return;
}
__attribute__((noinline)) void fn_0047e5c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0047e5c2 MOV ECX,dword ptr [0xad51d4] */
    fpush_int(c, (int32_t)rd32((c->r[1] + 0x11cu)));  /* 0047e5c8 FILD dword ptr [ECX + 0x11c] */
    {   /* 0047e5ce PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e5d0 FMUL double ptr [0x9f95c0] */
        double v_ = rdf64(0x9f95c0u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0047e5d6 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e5d8 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0047e5dc FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e5e0 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e5e5u);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x47e5e0u; recomp_jump(c, 0x47e5e5u); return;
}
__attribute__((noinline)) void fn_0047e5e5(X86 *RECOMP_CTX c) {
    {   /* 0047e5e5 CMP EAX,0x1 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x47e5e8u; recomp_jump(c, 0x47e612u); return; }  /* 0047e5e8 JGE 0x47e612 */
    c->eip = 0x47e5e8u; recomp_jump(c, 0x47e5eau); return;
}
__attribute__((noinline)) void fn_0047e5ea(X86 *RECOMP_CTX c) {
    {   /* 0047e5ea PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047e5ec MOV ECX,EDI */
    {   /* 0047e5ee CALL 0x47d890 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e5f3u);
        recomp_call(c, 0x47d890u);
    }
    c->eip = 0x47e5eeu; recomp_jump(c, 0x47e5f3u); return;
}
__attribute__((noinline)) void fn_0047e5f3(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0047e5f3 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047e5f9 FNSTSW AX */
    {   /* 0047e5fb TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47e5feu; recomp_jump(c, 0x47e610u); return; }  /* 0047e5fe JNE 0x47e610 */
    c->eip = 0x47e5feu; recomp_jump(c, 0x47e600u); return;
}
__attribute__((noinline)) void fn_0047e600(X86 *RECOMP_CTX c) {
    {   /* 0047e600 FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0047e606 FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0047e60a FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x47e60eu; recomp_jump(c, 0x47e612u); return;  /* 0047e60e JMP 0x47e612 */
}
__attribute__((noinline)) void fn_0047e610(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0047e610 FSTP ST0 */
    c->eip = 0x47e610u; recomp_jump(c, 0x47e612u); return;
}
__attribute__((noinline)) void fn_0047e612(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0047e612 FLD float ptr [ESP + 0x10] */
    {   /* 0047e616 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e61bu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e616u; recomp_jump(c, 0x47e61bu); return;
}
__attribute__((noinline)) void fn_0047e61b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0047e61b MOV dword ptr [ESP + 0x20],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0047e61f FILD dword ptr [ESP + 0x20] */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0047e623 FLD float ptr [ESP + 0x10] */
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 0047e627 FSUBR ST1 */
    {   /* 0047e629 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047e62f FNSTSW AX */
    {   /* 0047e631 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e634u; recomp_jump(c, 0x47e63cu); return; }  /* 0047e634 JE 0x47e63c */
    c->eip = 0x47e634u; recomp_jump(c, 0x47e636u); return;
}
__attribute__((noinline)) void fn_0047e636(X86 *RECOMP_CTX c) {
    {   /* 0047e636 FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x47e636u; recomp_jump(c, 0x47e63cu); return;
}
__attribute__((noinline)) void fn_0047e63c(X86 *RECOMP_CTX c) {
    {   /* 0047e63c FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0047e640 FLD float ptr [ESP + 0x10] */
    {   /* 0047e644 FCOMP float ptr [ESP + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047e648 FNSTSW AX */
    {   /* 0047e64a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e64du; recomp_jump(c, 0x47e661u); return; }  /* 0047e64d JE 0x47e661 */
    c->eip = 0x47e64du; recomp_jump(c, 0x47e64fu); return;
}
__attribute__((noinline)) void fn_0047e64f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0047e64f MOV ECX,dword ptr [0xad51d4] */
    {   /* 0047e655 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e657 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e65cu);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x47e657u; recomp_jump(c, 0x47e65cu); return;
}
__attribute__((noinline)) void fn_0047e65c(X86 *RECOMP_CTX c) {
    {   /* 0047e65c CMP EAX,0x4 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x47e65fu; recomp_jump(c, 0x47e669u); return; }  /* 0047e65f JL 0x47e669 */
    c->eip = 0x47e65fu; recomp_jump(c, 0x47e661u); return;
}
__attribute__((noinline)) void fn_0047e661(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0047e661 MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0047e665 MOV dword ptr [ESP + 0x10],EDX */
    c->eip = 0x47e665u; recomp_jump(c, 0x47e669u); return;
}
__attribute__((noinline)) void fn_0047e669(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047e669 MOV ECX,ESI */
    {   /* 0047e66b CALL 0x5ee470 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e670u);
        recomp_call(c, 0x5ee470u);
    }
    c->eip = 0x47e66bu; recomp_jump(c, 0x47e670u); return;
}
__attribute__((noinline)) void fn_0047e670(X86 *RECOMP_CTX c) {
    {   /* 0047e670 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0047e672 MOV dword ptr [ESP + 0x20],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0047e676 FILD dword ptr [ESP + 0x20] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x47e67au; recomp_jump(c, 0x47e682u); return; }  /* 0047e67a JGE 0x47e682 */
    c->eip = 0x47e67au; recomp_jump(c, 0x47e67cu); return;
}
__attribute__((noinline)) void fn_0047e67c(X86 *RECOMP_CTX c) {
    {   /* 0047e67c FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x47e67cu; recomp_jump(c, 0x47e682u); return;
}
__attribute__((noinline)) void fn_0047e682(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0047e682 FLD float ptr [ESP + 0x10] */
    {   /* 0047e686 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047e688 FNSTSW AX */
    {   /* 0047e68a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e68du; recomp_jump(c, 0x47e695u); return; }  /* 0047e68d JE 0x47e695 */
    c->eip = 0x47e68du; recomp_jump(c, 0x47e68fu); return;
}
__attribute__((noinline)) void fn_0047e68f(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0047e68f FSTP ST0 */
    c->eip = 0x47e68fu; recomp_jump(c, 0x47e691u); return;
}
__attribute__((noinline)) void fn_0047e691(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0047e691 FLD float ptr [ESP + 0x10] */
    c->eip = 0x47e691u; recomp_jump(c, 0x47e695u); return;
}
__attribute__((noinline)) void fn_0047e695(X86 *RECOMP_CTX c) {
    {   /* 0047e695 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047e696 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047e697 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047e698 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047e699 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047e69c RET 0xc */
}
__attribute__((noinline)) void fn_0047e6a0(X86 *RECOMP_CTX c) {
    {   /* 0047e6a0 SUB ESP,0x1c */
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
    {   /* 0047e6a3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e6a4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0047e6a5 MOV EDI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(0xbf800000u));  /* 0047e6a7 MOV dword ptr [ESP + 0x8],0xbf800000 */
    {   /* 0047e6af CALL 0x47d3a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e6b4u);
        recomp_call(c, 0x47d3a0u);
    }
    c->eip = 0x47e6afu; recomp_jump(c, 0x47e6b4u); return;
}
__attribute__((noinline)) void fn_0047e6b4(X86 *RECOMP_CTX c) {
    {   /* 0047e6b4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e6b6 PUSH 0xab2288 */
        uint32_t v_ = 0xab2288u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e6bb PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0047e6c0 MOV ESI,EAX */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0047e6c2 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0047e6c5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e6c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e6c8 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47e6cdu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47e6c8u; recomp_jump(c, 0x47e6cdu); return;
}
__attribute__((noinline)) void fn_0047e6cd(X86 *RECOMP_CTX c) {
    {   /* 0047e6cd ADD ESP,0x14 */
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
    {   /* 0047e6d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47e6d2u; recomp_jump(c, 0x47e904u); return; }  /* 0047e6d2 JNE 0x47e904 */
    c->eip = 0x47e6d2u; recomp_jump(c, 0x47e6d8u); return;
}
__attribute__((noinline)) void fn_0047e6d8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0047e6d8 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 0047e6de MOV EDX,dword ptr [ECX] */
    {   /* 0047e6e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e6e1 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e6e3 CALL dword ptr [EDX + 0x288] */
        uint32_t t_ = rd32((c->r[2] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e6e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e6e3u; recomp_jump(c, 0x47e6e9u); return;
}
__attribute__((noinline)) void fn_0047e6e9(X86 *RECOMP_CTX c) {
    {   /* 0047e6e9 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 0047e6ed MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 0047e6f3 MOV EAX,dword ptr [ECX] */
    {   /* 0047e6f5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e6f7 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e6fdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e6f7u; recomp_jump(c, 0x47e6fdu); return;
}
__attribute__((noinline)) void fn_0047e6fd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0047e6fd MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 0047e703 MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0047e705 MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0047e709 FILD dword ptr [ESP + 0x18] */
    {   /* 0047e70d PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e70f FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e713 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e719u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e713u; recomp_jump(c, 0x47e719u); return;
}
__attribute__((noinline)) void fn_0047e719(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0047e719 MOV ECX,dword ptr [0xad51d4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0047e71f MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0047e723 FILD dword ptr [ESP + 0x18] */
    {   /* 0047e727 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e72b CALL 0x5e8b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e730u);
        recomp_call(c, 0x5e8b60u);
    }
    c->eip = 0x47e72bu; recomp_jump(c, 0x47e730u); return;
}
__attribute__((noinline)) void fn_0047e730(X86 *RECOMP_CTX c) {
    {   /* 0047e730 CMP ESI,0x1 */
        uint32_t a_ = c->r[6], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047e733 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 0047e737 MOV ESI,dword ptr [EDI + 0x8] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x4u))) & 0xffu);  /* 0047e73a MOV AL,byte ptr [ESI + 0x4] */
    if (!c->eflags_zf) { c->eip = 0x47e73du; recomp_jump(c, 0x47e869u); return; }  /* 0047e73d JNE 0x47e869 */
    c->eip = 0x47e73du; recomp_jump(c, 0x47e743u); return;
}
__attribute__((noinline)) void fn_0047e743(X86 *RECOMP_CTX c) {
    {   /* 0047e743 CMP AL,0x21 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x21u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47e745u; recomp_jump(c, 0x47e7f2u); return; }  /* 0047e745 JNE 0x47e7f2 */
    c->eip = 0x47e745u; recomp_jump(c, 0x47e74bu); return;
}
__attribute__((noinline)) void fn_0047e74b(X86 *RECOMP_CTX c) {
    {   /* 0047e74b CMP byte ptr [ESI + 0x90],0x4 */
        uint32_t ad_ = (c->r[6] + 0x90u);
        uint32_t a_ = rd8(ad_), b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47e752u; recomp_jump(c, 0x47e761u); return; }  /* 0047e752 JNE 0x47e761 */
    c->eip = 0x47e752u; recomp_jump(c, 0x47e754u); return;
}
__attribute__((noinline)) void fn_0047e754(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0xbf800000u));  /* 0047e754 MOV dword ptr [ESP + 0xc],0xbf800000 */
    c->eip = 0x47e75cu; recomp_jump(c, 0x47e84eu); return;  /* 0047e75c JMP 0x47e84e */
}
__attribute__((noinline)) void fn_0047e761(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0047e761 MOV EAX,dword ptr [0xad51d4] */
    c->r[3] = rd32(c->r[0]);  /* 0047e766 MOV EBX,dword ptr [EAX] */
    c->r[1] = c->r[6];  /* 0047e768 MOV ECX,ESI */
    {   /* 0047e76a CALL 0x4b25b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e76fu);
        recomp_call(c, 0x4b25b0u);
    }
    c->eip = 0x47e76au; recomp_jump(c, 0x47e76fu); return;
}
__attribute__((noinline)) void fn_0047e76f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0047e76f MOV ECX,dword ptr [0xad51d4] */
    {   /* 0047e775 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e776 CALL dword ptr [EBX + 0x288] */
        uint32_t t_ = rd32((c->r[3] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e77cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e776u; recomp_jump(c, 0x47e77cu); return;
}
__attribute__((noinline)) void fn_0047e77c(X86 *RECOMP_CTX c) {
    {   /* 0047e77c FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[6] + 0x88u));  /* 0047e780 MOV EDX,dword ptr [ESI + 0x88] */
    c->r[1] = (c->r[6] + 0x88u);  /* 0047e786 LEA ECX,dword ptr [ESI + 0x88] */
    {   /* 0047e78c CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e78fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e78cu; recomp_jump(c, 0x47e78fu); return;
}
__attribute__((noinline)) void fn_0047e78f(X86 *RECOMP_CTX c) {
    {   /* 0047e78f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047e791 MOV ECX,EDI */
    c->r[3] = (uint32_t)((uint16_t)c->r[0]);  /* 0047e793 MOVZX EBX,AX */
    {   /* 0047e796 CALL 0x47d890 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e79bu);
        recomp_call(c, 0x47d890u);
    }
    c->eip = 0x47e796u; recomp_jump(c, 0x47e79bu); return;
}
__attribute__((noinline)) void fn_0047e79b(X86 *RECOMP_CTX c) {
    {   /* 0047e79b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e79c FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e7a0 CALL 0x466570 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e7a5u);
        recomp_call(c, 0x466570u);
    }
    c->eip = 0x47e7a0u; recomp_jump(c, 0x47e7a5u); return;
}
__attribute__((noinline)) void fn_0047e7a5(X86 *RECOMP_CTX c) {
    {   /* 0047e7a5 ADD ESP,0x4 */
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
    {   /* 0047e7a8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0047e7aa MOV dword ptr [ESP + 0x24],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 0047e7ae FILD dword ptr [ESP + 0x24] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x47e7b2u; recomp_jump(c, 0x47e7bau); return; }  /* 0047e7b2 JGE 0x47e7ba */
    c->eip = 0x47e7b2u; recomp_jump(c, 0x47e7b4u); return;
}
__attribute__((noinline)) void fn_0047e7b4(X86 *RECOMP_CTX c) {
    {   /* 0047e7b4 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x47e7b4u; recomp_jump(c, 0x47e7bau); return;
}
__attribute__((noinline)) void fn_0047e7ba(X86 *RECOMP_CTX c) {
    {   /* 0047e7ba FDIVR float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x90u))) & 0xffu);  /* 0047e7be MOV AL,byte ptr [ESI + 0x90] */
    {   /* 0047e7c4 CMP AL,0x5 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047e7c6 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { c->eip = 0x47e7cau; recomp_jump(c, 0x47e7dfu); return; }  /* 0047e7ca JNE 0x47e7df */
    c->eip = 0x47e7cau; recomp_jump(c, 0x47e7ccu); return;
}
__attribute__((noinline)) void fn_0047e7cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0047e7cc MOV EAX,dword ptr [ESP + 0xc] */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0047e7d0 FLD float ptr [ESP + 0x18] */
    {   /* 0047e7d4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e7d6 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e7db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e7dc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47e7ddu; recomp_jump(c, 0x47e823u); return;  /* 0047e7dd JMP 0x47e823 */
}
__attribute__((noinline)) void fn_0047e7df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0047e7df MOV EAX,dword ptr [ESP + 0xc] */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0047e7e3 FLD float ptr [ESP + 0x1c] */
    {   /* 0047e7e7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e7e9 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e7ee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e7ef PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47e7f0u; recomp_jump(c, 0x47e823u); return;  /* 0047e7f0 JMP 0x47e823 */
}
__attribute__((noinline)) void fn_0047e7f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0047e7f2 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 0047e7f8 MOV EDX,dword ptr [ECX] */
    {   /* 0047e7fa PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e7fc CALL dword ptr [EDX + 0x288] */
        uint32_t t_ = rd32((c->r[2] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e802u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e7fcu; recomp_jump(c, 0x47e802u); return;
}
__attribute__((noinline)) void fn_0047e802(X86 *RECOMP_CTX c) {
    {   /* 0047e802 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 0047e806 MOV EAX,dword ptr [ESI + 0x74] */
    c->r[1] = (c->r[6] + 0x74u);  /* 0047e809 LEA ECX,dword ptr [ESI + 0x74] */
    {   /* 0047e80c CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e80fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e80cu; recomp_jump(c, 0x47e80fu); return;
}
__attribute__((noinline)) void fn_0047e80f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0047e80f FLD float ptr [ESP + 0x18] */
    {   /* 0047e813 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e815 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0047e81a MOVZX EAX,AX */
    {   /* 0047e81d PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e822 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47e822u; recomp_jump(c, 0x47e823u); return;
}
__attribute__((noinline)) void fn_0047e823(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0047e823 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0047e827 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e828 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e82du);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e828u; recomp_jump(c, 0x47e82du); return;
}
__attribute__((noinline)) void fn_0047e82d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 0047e82d FLD float ptr [ESP + 0x24] */
    {   /* 0047e831 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e832 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e837u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e832u; recomp_jump(c, 0x47e837u); return;
}
__attribute__((noinline)) void fn_0047e837(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 0047e837 FLD float ptr [ESP + 0x38] */
    {   /* 0047e83b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e83c CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e841u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e83cu; recomp_jump(c, 0x47e841u); return;
}
__attribute__((noinline)) void fn_0047e841(X86 *RECOMP_CTX c) {
    {   /* 0047e841 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e842 CALL 0x53b920 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e847u);
        recomp_call(c, 0x53b920u);
    }
    c->eip = 0x47e842u; recomp_jump(c, 0x47e847u); return;
}
__attribute__((noinline)) void fn_0047e847(X86 *RECOMP_CTX c) {
    {   /* 0047e847 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e84b ADD ESP,0x20 */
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
    c->eip = 0x47e84bu; recomp_jump(c, 0x47e84eu); return;
}
__attribute__((noinline)) void fn_0047e84e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0047e84e MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0047e852 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e857 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e858 CALL 0x47d320 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e85du);
        recomp_call(c, 0x47d320u);
    }
    c->eip = 0x47e858u; recomp_jump(c, 0x47e85du); return;
}
__attribute__((noinline)) void fn_0047e85d(X86 *RECOMP_CTX c) {
    {   /* 0047e85d ADD ESP,0x8 */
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
    {   /* 0047e860 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047e861 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047e862 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047e863 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047e866 RET 0xc */
}
__attribute__((noinline)) void fn_0047e869(X86 *RECOMP_CTX c) {
    {   /* 0047e869 CMP AL,0x14 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x14u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47e86bu; recomp_jump(c, 0x47e91fu); return; }  /* 0047e86b JNE 0x47e91f */
    c->eip = 0x47e86bu; recomp_jump(c, 0x47e871u); return;
}
__attribute__((noinline)) void fn_0047e871(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0047e871 MOV EAX,dword ptr [0xad51d4] */
    c->r[3] = rd32(c->r[0]);  /* 0047e876 MOV EBX,dword ptr [EAX] */
    c->r[1] = c->r[6];  /* 0047e878 MOV ECX,ESI */
    {   /* 0047e87a CALL 0x4ac380 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e87fu);
        recomp_call(c, 0x4ac380u);
    }
    c->eip = 0x47e87au; recomp_jump(c, 0x47e87fu); return;
}
__attribute__((noinline)) void fn_0047e87f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0047e87f MOV ECX,dword ptr [0xad51d4] */
    {   /* 0047e885 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e886 CALL dword ptr [EBX + 0x288] */
        uint32_t t_ = rd32((c->r[3] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e88cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e886u; recomp_jump(c, 0x47e88cu); return;
}
__attribute__((noinline)) void fn_0047e88c(X86 *RECOMP_CTX c) {
    {   /* 0047e88c FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e890 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047e892 MOV ECX,EDI */
    {   /* 0047e894 CALL 0x47d890 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e899u);
        recomp_call(c, 0x47d890u);
    }
    c->eip = 0x47e894u; recomp_jump(c, 0x47e899u); return;
}
__attribute__((noinline)) void fn_0047e899(X86 *RECOMP_CTX c) {
    {   /* 0047e899 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e89d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e89e CALL 0x466570 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e8a3u);
        recomp_call(c, 0x466570u);
    }
    c->eip = 0x47e89eu; recomp_jump(c, 0x47e8a3u); return;
}
__attribute__((noinline)) void fn_0047e8a3(X86 *RECOMP_CTX c) {
    {   /* 0047e8a3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0047e8a5 MOV dword ptr [ESP + 0x28],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x28u)));  /* 0047e8a9 FILD dword ptr [ESP + 0x28] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x47e8adu; recomp_jump(c, 0x47e8b5u); return; }  /* 0047e8ad JGE 0x47e8b5 */
    c->eip = 0x47e8adu; recomp_jump(c, 0x47e8afu); return;
}
__attribute__((noinline)) void fn_0047e8af(X86 *RECOMP_CTX c) {
    {   /* 0047e8af FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x47e8afu; recomp_jump(c, 0x47e8b5u); return;
}
__attribute__((noinline)) void fn_0047e8b5(X86 *RECOMP_CTX c) {
    {   /* 0047e8b5 FDIVR float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0047e8b9 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0047e8bd MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0047e8c1 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0047e8c5 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0047e8c9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xe4u)));  /* 0047e8ca MOVZX ECX,word ptr [ESI + 0xe4] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 0047e8d1 MOV dword ptr [ESP + 0x28],ECX */
    {   /* 0047e8d5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e8d6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0047e8d7 FILD dword ptr [ESP + 0x30] */
    {   /* 0047e8db FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0047e8e1 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e8e6u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e8e1u; recomp_jump(c, 0x47e8e6u); return;
}
__attribute__((noinline)) void fn_0047e8e6(X86 *RECOMP_CTX c) {
    {   /* 0047e8e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e8e7 CALL 0x53bbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e8ecu);
        recomp_call(c, 0x53bbc0u);
    }
    c->eip = 0x47e8e7u; recomp_jump(c, 0x47e8ecu); return;
}
__attribute__((noinline)) void fn_0047e8ec(X86 *RECOMP_CTX c) {
    {   /* 0047e8ec FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047e8f0 ADD ESP,0x10 */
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
    {   /* 0047e8f3 CALL 0x47d2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e8f8u);
        recomp_call(c, 0x47d2f0u);
    }
    c->eip = 0x47e8f3u; recomp_jump(c, 0x47e8f8u); return;
}
__attribute__((noinline)) void fn_0047e8f8(X86 *RECOMP_CTX c) {
    {   /* 0047e8f8 ADD ESP,0x4 */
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
    {   /* 0047e8fb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047e8fc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047e8fd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047e8fe ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047e901 RET 0xc */
}
__attribute__((noinline)) void fn_0047e904(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 0047e904 FLD float ptr [EAX + 0x4] */
    {   /* 0047e907 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e90cu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x47e907u; recomp_jump(c, 0x47e90cu); return;
}
__attribute__((noinline)) void fn_0047e90c(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 0047e90c MOVZX EDX,AL */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0047e90f MOV dword ptr [ESP + 0x1c],EDX */
    {   /* 0047e913 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047e914 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0047e915 FILD dword ptr [ESP + 0x14] */
    {   /* 0047e919 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047e91c RET 0xc */
}
__attribute__((noinline)) void fn_0047e91f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0047e91f FLD float ptr [ESP + 0xc] */
    {   /* 0047e923 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047e924 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047e925 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047e926 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047e929 RET 0xc */
}
__attribute__((noinline)) void fn_0047e930(X86 *RECOMP_CTX c) {
    {   /* 0047e930 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e931 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e932 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e933 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e934 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e936 PUSH 0xab22e8 */
        uint32_t v_ = 0xab22e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047e93b MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0047e93d MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0047e940 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e945 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e947 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0xbf800000u));  /* 0047e948 MOV dword ptr [ESP + 0x20],0xbf800000 */
    {   /* 0047e950 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47e955u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47e950u; recomp_jump(c, 0x47e955u); return;
}
__attribute__((noinline)) void fn_0047e955(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0047e955 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0047e958 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e95a PUSH 0xab2234 */
        uint32_t v_ = 0xab2234u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e95f PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e964 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e966 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0047e967 MOV EDI,EAX */
    {   /* 0047e969 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47e96eu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47e969u; recomp_jump(c, 0x47e96eu); return;
}
__attribute__((noinline)) void fn_0047e96e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0047e96e MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0047e971 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e973 PUSH 0xab2fa4 */
        uint32_t v_ = 0xab2fa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e978 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e97d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047e97f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 0047e980 MOV EBX,EAX */
    {   /* 0047e982 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47e987u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47e982u; recomp_jump(c, 0x47e987u); return;
}
__attribute__((noinline)) void fn_0047e987(X86 *RECOMP_CTX c) {
    {   /* 0047e987 ADD ESP,0x3c */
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
    {   /* 0047e98a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e98cu; recomp_jump(c, 0x47e9c5u); return; }  /* 0047e98c JE 0x47e9c5 */
    c->eip = 0x47e98cu; recomp_jump(c, 0x47e98eu); return;
}
__attribute__((noinline)) void fn_0047e98e(X86 *RECOMP_CTX c) {
    {   /* 0047e98e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047e990 MOV ECX,ESI */
    {   /* 0047e992 CALL 0x47d890 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e997u);
        recomp_call(c, 0x47d890u);
    }
    c->eip = 0x47e992u; recomp_jump(c, 0x47e997u); return;
}
__attribute__((noinline)) void fn_0047e997(X86 *RECOMP_CTX c) {
    {   /* 0047e997 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[7]);  /* 0047e99b MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0047e99d MOV ECX,EDI */
    {   /* 0047e99f CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x47e9a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47e99fu; recomp_jump(c, 0x47e9a2u); return;
}
__attribute__((noinline)) void fn_0047e9a2(X86 *RECOMP_CTX c) {
    {   /* 0047e9a2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0047e9a4 MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0047e9a8 FILD dword ptr [ESP + 0xc] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x47e9acu; recomp_jump(c, 0x47e9b4u); return; }  /* 0047e9ac JGE 0x47e9b4 */
    c->eip = 0x47e9acu; recomp_jump(c, 0x47e9aeu); return;
}
__attribute__((noinline)) void fn_0047e9ae(X86 *RECOMP_CTX c) {
    {   /* 0047e9ae FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x47e9aeu; recomp_jump(c, 0x47e9b4u); return;
}
__attribute__((noinline)) void fn_0047e9b4(X86 *RECOMP_CTX c) {
    {   /* 0047e9b4 FDIVR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 0047e9b8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047e9b9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047e9ba POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047e9bb FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0047e9c1 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0047e9c2 RET 0x10 */
}
__attribute__((noinline)) void fn_0047e9c5(X86 *RECOMP_CTX c) {
    {   /* 0047e9c5 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e9c7u; recomp_jump(c, 0x47ea09u); return; }  /* 0047e9c7 JE 0x47ea09 */
    c->eip = 0x47e9c7u; recomp_jump(c, 0x47e9c9u); return;
}
__attribute__((noinline)) void fn_0047e9c9(X86 *RECOMP_CTX c) {
    {   /* 0047e9c9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47e9cbu; recomp_jump(c, 0x47ea09u); return; }  /* 0047e9cb JNE 0x47ea09 */
    c->eip = 0x47e9cbu; recomp_jump(c, 0x47e9cdu); return;
}
__attribute__((noinline)) void fn_0047e9cd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0047e9cd MOV AL,byte ptr [ESP + 0x14] */
    {   /* 0047e9d1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e9d3u; recomp_jump(c, 0x47e9f6u); return; }  /* 0047e9d3 JE 0x47e9f6 */
    c->eip = 0x47e9d3u; recomp_jump(c, 0x47e9d5u); return;
}
__attribute__((noinline)) void fn_0047e9d5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047e9d5 MOV ECX,ESI */
    {   /* 0047e9d7 CALL 0x47d9a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e9dcu);
        recomp_call(c, 0x47d9a0u);
    }
    c->eip = 0x47e9d7u; recomp_jump(c, 0x47e9dcu); return;
}
__attribute__((noinline)) void fn_0047e9dc(X86 *RECOMP_CTX c) {
    {   /* 0047e9dc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47e9deu; recomp_jump(c, 0x47ea09u); return; }  /* 0047e9de JE 0x47ea09 */
    c->eip = 0x47e9deu; recomp_jump(c, 0x47e9e0u); return;
}
__attribute__((noinline)) void fn_0047e9e0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047e9e0 MOV ECX,ESI */
    {   /* 0047e9e2 CALL 0x47d9a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47e9e7u);
        recomp_call(c, 0x47d9a0u);
    }
    c->eip = 0x47e9e2u; recomp_jump(c, 0x47e9e7u); return;
}
__attribute__((noinline)) void fn_0047e9e7(X86 *RECOMP_CTX c) {
    {   /* 0047e9e7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0047e9e8 MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0047e9ec FILD dword ptr [ESP + 0x10] */
    {   /* 0047e9f0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047e9f1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047e9f2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0047e9f3 RET 0x10 */
}
__attribute__((noinline)) void fn_0047e9f6(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[3] + 0x4u)));  /* 0047e9f6 MOVZX ECX,byte ptr [EBX + 0x4] */
    {   /* 0047e9fa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0047e9fb MOV dword ptr [ESP + 0x10],ECX */
    {   /* 0047e9ff POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047ea00 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 0047ea01 FILD dword ptr [ESP + 0x8] */
    {   /* 0047ea05 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0047ea06 RET 0x10 */
}
__attribute__((noinline)) void fn_0047ea09(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0047ea09 FLD float ptr [ESP + 0xc] */
    {   /* 0047ea0d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047ea0e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047ea0f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047ea10 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0047ea11 RET 0x10 */
}
__attribute__((noinline)) void fn_0047ea20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0047ea20 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0047ea26 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ea28 PUSH 0x977e0b */
        uint32_t v_ = 0x977e0bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ea2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 0047ea2e MOV AL,byte ptr [ESP + 0x10] */
    {   /* 0047ea32 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0047ea34 MOV dword ptr FS:[0x0],ESP */
    {   /* 0047ea3b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ea3c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ea3d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047ea3e MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x47ea40u; recomp_jump(c, 0x47eae1u); return; }  /* 0047ea40 JE 0x47eae1 */
    c->eip = 0x47ea40u; recomp_jump(c, 0x47ea46u); return;
}
__attribute__((noinline)) void fn_0047ea46(X86 *RECOMP_CTX c) {
    {   /* 0047ea46 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ea48 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ea4du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47ea48u; recomp_jump(c, 0x47ea4du); return;
}
__attribute__((noinline)) void fn_0047ea4d(X86 *RECOMP_CTX c) {
    {   /* 0047ea4d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0047ea50 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0047ea54 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0047ea56 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x47ea5eu; recomp_jump(c, 0x47ea6bu); return; }  /* 0047ea5e JE 0x47ea6b */
    c->eip = 0x47ea5eu; recomp_jump(c, 0x47ea60u); return;
}
__attribute__((noinline)) void fn_0047ea60(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0047ea60 MOV ECX,EAX */
    {   /* 0047ea62 CALL 0x41fd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ea67u);
        recomp_call(c, 0x41fd70u);
    }
    c->eip = 0x47ea62u; recomp_jump(c, 0x47ea67u); return;
}
__attribute__((noinline)) void fn_0047ea67(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0047ea67 MOV EDI,EAX */
    c->eip = 0x47ea69u; recomp_jump(c, 0x47ea6du); return;  /* 0047ea69 JMP 0x47ea6d */
}
__attribute__((noinline)) void fn_0047ea6b(X86 *RECOMP_CTX c) {
    {   /* 0047ea6b XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47ea6bu; recomp_jump(c, 0x47ea6du); return;
}
__attribute__((noinline)) void fn_0047ea6d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0047ea6d MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0047ea71 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ea72 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047ea74 MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0047ea76 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 0047ea7e CALL 0x41dc00 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ea83u);
        recomp_call(c, 0x41dc00u);
    }
    c->eip = 0x47ea7eu; recomp_jump(c, 0x47ea83u); return;
}
__attribute__((noinline)) void fn_0047ea83(X86 *RECOMP_CTX c) {
    {   /* 0047ea83 CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x47ea86u; recomp_jump(c, 0x47eac5u); return; }  /* 0047ea86 JNE 0x47eac5 */
    c->eip = 0x47ea86u; recomp_jump(c, 0x47ea88u); return;
}
__attribute__((noinline)) void fn_0047ea88(X86 *RECOMP_CTX c) {
    {   /* 0047ea88 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ea8a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ea8fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47ea8au; recomp_jump(c, 0x47ea8fu); return;
}
__attribute__((noinline)) void fn_0047ea8f(X86 *RECOMP_CTX c) {
    {   /* 0047ea8f ADD ESP,0x4 */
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
    {   /* 0047ea92 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ea94u; recomp_jump(c, 0x47eac1u); return; }  /* 0047ea94 JE 0x47eac1 */
    c->eip = 0x47ea94u; recomp_jump(c, 0x47ea96u); return;
}
__attribute__((noinline)) void fn_0047ea96(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0047ea96 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0047ea9c MOV dword ptr [EAX + 0x4],0x0 */
    {   /* 0047eaa3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0047eaa4 MOV ECX,EAX */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0047eaa6 MOV dword ptr [ESI],EAX */
    {   /* 0047eaa8 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47eaadu);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x47eaa8u; recomp_jump(c, 0x47eaadu); return;
}
__attribute__((noinline)) void fn_0047eaad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0047eaad MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047eab1 MOV dword ptr FS:[0x0],ECX */
    {   /* 0047eab8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047eab9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047eaba POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047eabb ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047eabe RET 0xc */
}
__attribute__((noinline)) void fn_0047eac1(X86 *RECOMP_CTX c) {
    {   /* 0047eac1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0047eac3 MOV dword ptr [ESI],EAX */
    c->eip = 0x47eac3u; recomp_jump(c, 0x47eac5u); return;
}
__attribute__((noinline)) void fn_0047eac5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0047eac5 MOV ECX,dword ptr [ESI] */
    {   /* 0047eac7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047eac8 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47eacdu);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x47eac8u; recomp_jump(c, 0x47eacdu); return;
}
__attribute__((noinline)) void fn_0047eacd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0047eacd MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047ead1 MOV dword ptr FS:[0x0],ECX */
    {   /* 0047ead8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047ead9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047eada POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047eadb ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047eade RET 0xc */
}
__attribute__((noinline)) void fn_0047eae1(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x20u));  /* 0047eae1 MOV EBP,dword ptr [ESP + 0x20] */
    {   /* 0047eae5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047eae6 MOV ECX,ESI */
    {   /* 0047eae8 CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x47eaedu);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x47eae8u; recomp_jump(c, 0x47eaedu); return;
}
__attribute__((noinline)) void fn_0047eaed(X86 *RECOMP_CTX c) {
    {   /* 0047eaed TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47eaefu; recomp_jump(c, 0x47eb3cu); return; }  /* 0047eaef JE 0x47eb3c */
    c->eip = 0x47eaefu; recomp_jump(c, 0x47eaf1u); return;
}
__attribute__((noinline)) void fn_0047eaf1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[6]);  /* 0047eaf1 MOV ESI,dword ptr [ESI] */
    {   /* 0047eaf3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47eaf5u; recomp_jump(c, 0x47eb3cu); return; }  /* 0047eaf5 JE 0x47eb3c */
    c->eip = 0x47eaf5u; recomp_jump(c, 0x47eaf7u); return;
}
__attribute__((noinline)) void fn_0047eaf7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0047eaf7 MOV EDI,dword ptr [ESI] */
    {   /* 0047eaf9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47eafbu; recomp_jump(c, 0x47eb3cu); return; }  /* 0047eafb JE 0x47eb3c */
    c->eip = 0x47eafbu; recomp_jump(c, 0x47eafdu); return;
}
__attribute__((noinline)) void fn_0047eafd(X86 *RECOMP_CTX c) {
    {   /* 0047eafd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047eafe MOV ECX,EDI */
    {   /* 0047eb00 CALL 0x41d4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47eb05u);
        recomp_call(c, 0x41d4a0u);
    }
    c->eip = 0x47eb00u; recomp_jump(c, 0x47eb05u); return;
}
__attribute__((noinline)) void fn_0047eb05(X86 *RECOMP_CTX c) {
    {   /* 0047eb05 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47eb07u; recomp_jump(c, 0x47eb24u); return; }  /* 0047eb07 JNE 0x47eb24 */
    c->eip = 0x47eb07u; recomp_jump(c, 0x47eb09u); return;
}
__attribute__((noinline)) void fn_0047eb09(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047eb09 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047eb0c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47eb0eu; recomp_jump(c, 0x47eaf7u); return; }  /* 0047eb0e JNE 0x47eaf7 */
    c->eip = 0x47eb0eu; recomp_jump(c, 0x47eb10u); return;
}
__attribute__((noinline)) void fn_0047eb10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0047eb10 MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047eb14 MOV dword ptr FS:[0x0],ECX */
    {   /* 0047eb1b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047eb1c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047eb1d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047eb1e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047eb21 RET 0xc */
}
__attribute__((noinline)) void fn_0047eb24(X86 *RECOMP_CTX c) {
    {   /* 0047eb24 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047eb25 MOV ECX,ESI */
    {   /* 0047eb27 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x47eb2cu);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x47eb27u; recomp_jump(c, 0x47eb2cu); return;
}
__attribute__((noinline)) void fn_0047eb2c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x24u))) & 0xffu);  /* 0047eb2c MOV AL,byte ptr [ESP + 0x24] */
    {   /* 0047eb30 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47eb32u; recomp_jump(c, 0x47eb3cu); return; }  /* 0047eb32 JE 0x47eb3c */
    c->eip = 0x47eb32u; recomp_jump(c, 0x47eb34u); return;
}
__attribute__((noinline)) void fn_0047eb34(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0047eb34 MOV EDX,dword ptr [EDI] */
    {   /* 0047eb36 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047eb38 MOV ECX,EDI */
    {   /* 0047eb3a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x47eb3cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47eb3au; recomp_jump(c, 0x47eb3cu); return;
}
__attribute__((noinline)) void fn_0047eb3c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0047eb3c MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0047eb40 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047eb41 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047eb42 MOV dword ptr FS:[0x0],ECX */
    {   /* 0047eb49 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047eb4a ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047eb4d RET 0xc */
}
__attribute__((noinline)) void fn_0047eb50(X86 *RECOMP_CTX c) {
    {   /* 0047eb50 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047eb51 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047eb52 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0047eb54 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0047eb57 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047eb58 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047eb5a CALL 0x462c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x47eb5fu);
        recomp_call(c, 0x462c50u);
    }
    c->eip = 0x47eb5au; recomp_jump(c, 0x47eb5fu); return;
}
__attribute__((noinline)) void fn_0047eb5f(X86 *RECOMP_CTX c) {
    {   /* 0047eb5f ADD ESP,0x4 */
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
    {   /* 0047eb62 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47eb64u; recomp_jump(c, 0x47eb76u); return; }  /* 0047eb64 JE 0x47eb76 */
    c->eip = 0x47eb64u; recomp_jump(c, 0x47eb66u); return;
}
__attribute__((noinline)) void fn_0047eb66(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0047eb66 MOV ECX,EAX */
    {   /* 0047eb68 CALL 0x462c40 */
        c->r[4] -= 4; wr32(c->r[4], 0x47eb6du);
        recomp_call(c, 0x462c40u);
    }
    c->eip = 0x47eb68u; recomp_jump(c, 0x47eb6du); return;
}
__attribute__((noinline)) void fn_0047eb6d(X86 *RECOMP_CTX c) {
    {   /* 0047eb6d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47eb6fu; recomp_jump(c, 0x47eb76u); return; }  /* 0047eb6f JNE 0x47eb76 */
    c->eip = 0x47eb6fu; recomp_jump(c, 0x47eb71u); return;
}
__attribute__((noinline)) void fn_0047eb71(X86 *RECOMP_CTX c) {
    {   /* 0047eb71 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047eb72 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0047eb73 RET 0x14 */
}
__attribute__((noinline)) void fn_0047eb76(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0047eb76 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0047eb79 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047eb7b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x47eb7cu; recomp_jump(c, 0x47eba8u); return; }  /* 0047eb7c JE 0x47eba8 */
    c->eip = 0x47eb7cu; recomp_jump(c, 0x47eb7eu); return;
}
__attribute__((noinline)) void fn_0047eb7e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0047eb7e MOV ECX,EAX */
    c->r[2] = rd32(c->r[1]);  /* 0047eb80 MOV EDX,dword ptr [ECX] */
    {   /* 0047eb82 CALL dword ptr [EDX + 0x78] */
        uint32_t t_ = rd32((c->r[2] + 0x78u));
        c->r[4] -= 4; wr32(c->r[4], 0x47eb85u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47eb82u; recomp_jump(c, 0x47eb85u); return;
}
__attribute__((noinline)) void fn_0047eb85(X86 *RECOMP_CTX c) {
    {   /* 0047eb85 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47eb87u; recomp_jump(c, 0x47eba8u); return; }  /* 0047eb87 JE 0x47eba8 */
    c->eip = 0x47eb87u; recomp_jump(c, 0x47eb89u); return;
}
__attribute__((noinline)) void fn_0047eb89(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0047eb89 MOV EAX,dword ptr [0xad51d4] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x200u))) & 0xffu);  /* 0047eb8e MOV CL,byte ptr [EAX + 0x200] */
    {   /* 0047eb94 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47eb96u; recomp_jump(c, 0x47ebadu); return; }  /* 0047eb96 JE 0x47ebad */
    c->eip = 0x47eb96u; recomp_jump(c, 0x47eb98u); return;
}
__attribute__((noinline)) void fn_0047eb98(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0047eb98 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0047eb9c CMP EBP,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x47eb9eu; recomp_jump(c, 0x47ebb5u); return; }  /* 0047eb9e JNE 0x47ebb5 */
    c->eip = 0x47eb9eu; recomp_jump(c, 0x47eba0u); return;
}
__attribute__((noinline)) void fn_0047eba0(X86 *RECOMP_CTX c) {
    {   /* 0047eba0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047eba1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047eba2 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047eba4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0047eba5 RET 0x14 */
}
__attribute__((noinline)) void fn_0047eba8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0047eba8 MOV EAX,dword ptr [0xad51d4] */
    c->eip = 0x47eba8u; recomp_jump(c, 0x47ebadu); return;
}
__attribute__((noinline)) void fn_0047ebad(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0047ebad MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0047ebb1 CMP EBP,EAX */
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
    if (c->eflags_zf) { c->eip = 0x47ebb3u; recomp_jump(c, 0x47ebccu); return; }  /* 0047ebb3 JE 0x47ebcc */
    c->eip = 0x47ebb3u; recomp_jump(c, 0x47ebb5u); return;
}
__attribute__((noinline)) void fn_0047ebb5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0047ebb5 MOV EAX,dword ptr [ESI] */
    {   /* 0047ebb7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ebb9u; recomp_jump(c, 0x47ebccu); return; }  /* 0047ebb9 JE 0x47ebcc */
    c->eip = 0x47ebb9u; recomp_jump(c, 0x47ebbbu); return;
}
__attribute__((noinline)) void fn_0047ebbb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0047ebbb MOV EAX,dword ptr [EAX] */
    {   /* 0047ebbd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ebbfu; recomp_jump(c, 0x47ebccu); return; }  /* 0047ebbf JE 0x47ebcc */
    c->eip = 0x47ebbfu; recomp_jump(c, 0x47ebc1u); return;
}
__attribute__((noinline)) void fn_0047ebc1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0047ebc1 MOV ECX,EAX */
    {   /* 0047ebc3 CALL 0x41dd60 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ebc8u);
        recomp_call(c, 0x41dd60u);
    }
    c->eip = 0x47ebc3u; recomp_jump(c, 0x47ebc8u); return;
}
__attribute__((noinline)) void fn_0047ebc8(X86 *RECOMP_CTX c) {
    {   /* 0047ebc8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47ebcau; recomp_jump(c, 0x47eba0u); return; }  /* 0047ebca JNE 0x47eba0 */
    c->eip = 0x47ebcau; recomp_jump(c, 0x47ebccu); return;
}
__attribute__((noinline)) void fn_0047ebcc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 0047ebcc MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 0047ebd0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ebd2u; recomp_jump(c, 0x47ebdcu); return; }  /* 0047ebd2 JE 0x47ebdc */
    c->eip = 0x47ebd2u; recomp_jump(c, 0x47ebd4u); return;
}
__attribute__((noinline)) void fn_0047ebd4(X86 *RECOMP_CTX c) {
    {   /* 0047ebd4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047ebd5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0047ebd6 MOV AL,0x1 */
    {   /* 0047ebd8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0047ebd9 RET 0x14 */
}
__attribute__((noinline)) void fn_0047ebdc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0047ebdc MOV AL,byte ptr [ESP + 0x14] */
    {   /* 0047ebe0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047ebe2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x47ebe3u; recomp_jump(c, 0x47ebffu); return; }  /* 0047ebe3 JNE 0x47ebff */
    c->eip = 0x47ebe3u; recomp_jump(c, 0x47ebe5u); return;
}
__attribute__((noinline)) void fn_0047ebe5(X86 *RECOMP_CTX c) {
    {   /* 0047ebe5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047ebe7 MOV ECX,ESI */
    {   /* 0047ebe9 CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ebeeu);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x47ebe9u; recomp_jump(c, 0x47ebeeu); return;
}
__attribute__((noinline)) void fn_0047ebee(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0047ebee MOV BL,AL */
    {   /* 0047ebf0 NEG BL */
        uint32_t b_ = (uint8_t)c->r[3], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047ebf2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047ebf3 SBB BL,BL */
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
    {   /* 0047ebf5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047ebf6 INC BL */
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
    {   /* 0047ebf8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0047ebf9 MOV AL,BL */
    {   /* 0047ebfb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0047ebfc RET 0x14 */
}
__attribute__((noinline)) void fn_0047ebff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0047ebff MOV EAX,dword ptr [ESI] */
    {   /* 0047ec01 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ec03u; recomp_jump(c, 0x47ec5au); return; }  /* 0047ec03 JE 0x47ec5a */
    c->eip = 0x47ec03u; recomp_jump(c, 0x47ec05u); return;
}
__attribute__((noinline)) void fn_0047ec05(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 0047ec05 MOV EDI,dword ptr [EAX] */
    {   /* 0047ec07 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ec09u; recomp_jump(c, 0x47ec5au); return; }  /* 0047ec09 JE 0x47ec5a */
    c->eip = 0x47ec09u; recomp_jump(c, 0x47ec0bu); return;
}
__attribute__((noinline)) void fn_0047ec0b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047ec0b MOV ECX,EDI */
    {   /* 0047ec0d CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ec12u);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x47ec0du; recomp_jump(c, 0x47ec12u); return;
}
__attribute__((noinline)) void fn_0047ec12(X86 *RECOMP_CTX c) {
    {   /* 0047ec12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ec14u; recomp_jump(c, 0x47ec5au); return; }  /* 0047ec14 JE 0x47ec5a */
    c->eip = 0x47ec14u; recomp_jump(c, 0x47ec16u); return;
}
__attribute__((noinline)) void fn_0047ec16(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047ec16 MOV ECX,EDI */
    {   /* 0047ec18 CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ec1du);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x47ec18u; recomp_jump(c, 0x47ec1du); return;
}
__attribute__((noinline)) void fn_0047ec1d(X86 *RECOMP_CTX c) {
    {   /* 0047ec1d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ec1fu; recomp_jump(c, 0x47ec5au); return; }  /* 0047ec1f JE 0x47ec5a */
    c->eip = 0x47ec1fu; recomp_jump(c, 0x47ec21u); return;
}
__attribute__((noinline)) void fn_0047ec21(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0047ec21 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 0047ec27 MOV EAX,dword ptr [ECX] */
    {   /* 0047ec29 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x47ec2fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47ec29u; recomp_jump(c, 0x47ec2fu); return;
}
__attribute__((noinline)) void fn_0047ec2f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047ec2f MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 0047ec31 MOV EDI,EAX */
    {   /* 0047ec33 CALL 0x47db90 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ec38u);
        recomp_call(c, 0x47db90u);
    }
    c->eip = 0x47ec33u; recomp_jump(c, 0x47ec38u); return;
}
__attribute__((noinline)) void fn_0047ec38(X86 *RECOMP_CTX c) {
    {   /* 0047ec38 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x47ec3au; recomp_jump(c, 0x47ec5au); return; }  /* 0047ec3a JE 0x47ec5a */
    c->eip = 0x47ec3au; recomp_jump(c, 0x47ec3cu); return;
}
__attribute__((noinline)) void fn_0047ec3c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0047ec3c MOV EDX,dword ptr [EBP] */
    {   /* 0047ec3f PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0047ec41 MOV ECX,EBP */
    {   /* 0047ec43 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x47ec49u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47ec43u; recomp_jump(c, 0x47ec49u); return;
}
__attribute__((noinline)) void fn_0047ec49(X86 *RECOMP_CTX c) {
    {   /* 0047ec49 CMP EAX,dword ptr [0xadd150] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadd150u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x47ec4fu; recomp_jump(c, 0x47ec5au); return; }  /* 0047ec4f JLE 0x47ec5a */
    c->eip = 0x47ec4fu; recomp_jump(c, 0x47ec51u); return;
}
__attribute__((noinline)) void fn_0047ec51(X86 *RECOMP_CTX c) {
    {   /* 0047ec51 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047ec52 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047ec53 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047ec54 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047ec56 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0047ec57 RET 0x14 */
}
__attribute__((noinline)) void fn_0047ec5a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0047ec5a MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0047ec5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ec5e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0047ec60 MOV ECX,EBP */
    {   /* 0047ec62 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ec67u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x47ec62u; recomp_jump(c, 0x47ec67u); return;
}
__attribute__((noinline)) void fn_0047ec67(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0047ec67 MOV ECX,EAX */
    {   /* 0047ec69 ADD ECX,0x68 */
        uint32_t a_ = c->r[1], b_ = 0x68u;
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
    {   /* 0047ec6c CALL 0x4620b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ec71u);
        recomp_call(c, 0x4620b0u);
    }
    c->eip = 0x47ec6cu; recomp_jump(c, 0x47ec71u); return;
}
__attribute__((noinline)) void fn_0047ec71(X86 *RECOMP_CTX c) {
    {   /* 0047ec71 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ec73u; recomp_jump(c, 0x47ec77u); return; }  /* 0047ec73 JE 0x47ec77 */
    c->eip = 0x47ec73u; recomp_jump(c, 0x47ec75u); return;
}
__attribute__((noinline)) void fn_0047ec75(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0047ec75 MOV BL,0x1 */
    c->eip = 0x47ec75u; recomp_jump(c, 0x47ec77u); return;
}
__attribute__((noinline)) void fn_0047ec77(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0047ec77 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0047ec7d PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ec7f CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ec84u);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x47ec7fu; recomp_jump(c, 0x47ec84u); return;
}
__attribute__((noinline)) void fn_0047ec84(X86 *RECOMP_CTX c) {
    {   /* 0047ec84 CMP EAX,0x2 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x47ec87u; recomp_jump(c, 0x47ec8bu); return; }  /* 0047ec87 JL 0x47ec8b */
    c->eip = 0x47ec87u; recomp_jump(c, 0x47ec89u); return;
}
__attribute__((noinline)) void fn_0047ec89(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0047ec89 MOV BL,0x1 */
    c->eip = 0x47ec89u; recomp_jump(c, 0x47ec8bu); return;
}
__attribute__((noinline)) void fn_0047ec8b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0047ec8b MOV EAX,dword ptr [ESI] */
    {   /* 0047ec8d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ec8fu; recomp_jump(c, 0x47ec95u); return; }  /* 0047ec8f JE 0x47ec95 */
    c->eip = 0x47ec8fu; recomp_jump(c, 0x47ec91u); return;
}
__attribute__((noinline)) void fn_0047ec91(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 0047ec91 MOV EDI,dword ptr [EAX] */
    c->eip = 0x47ec93u; recomp_jump(c, 0x47ec97u); return;  /* 0047ec93 JMP 0x47ec97 */
}
__attribute__((noinline)) void fn_0047ec95(X86 *RECOMP_CTX c) {
    {   /* 0047ec95 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47ec95u; recomp_jump(c, 0x47ec97u); return;
}
__attribute__((noinline)) void fn_0047ec97(X86 *RECOMP_CTX c) {
    {   /* 0047ec97 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047ec99 MOV ECX,ESI */
    {   /* 0047ec9b CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x47eca0u);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x47ec9bu; recomp_jump(c, 0x47eca0u); return;
}
__attribute__((noinline)) void fn_0047eca0(X86 *RECOMP_CTX c) {
    {   /* 0047eca0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47eca2u; recomp_jump(c, 0x47ecb5u); return; }  /* 0047eca2 JE 0x47ecb5 */
    c->eip = 0x47eca2u; recomp_jump(c, 0x47eca4u); return;
}
__attribute__((noinline)) void fn_0047eca4(X86 *RECOMP_CTX c) {
    {   /* 0047eca4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47eca6u; recomp_jump(c, 0x47ecb5u); return; }  /* 0047eca6 JE 0x47ecb5 */
    c->eip = 0x47eca6u; recomp_jump(c, 0x47eca8u); return;
}
__attribute__((noinline)) void fn_0047eca8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047eca8 MOV ECX,EDI */
    {   /* 0047ecaa CALL 0x41d4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ecafu);
        recomp_call(c, 0x41d4d0u);
    }
    c->eip = 0x47ecaau; recomp_jump(c, 0x47ecafu); return;
}
__attribute__((noinline)) void fn_0047ecaf(X86 *RECOMP_CTX c) {
    {   /* 0047ecaf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ecb1u; recomp_jump(c, 0x47ecb5u); return; }  /* 0047ecb1 JE 0x47ecb5 */
    c->eip = 0x47ecb1u; recomp_jump(c, 0x47ecb3u); return;
}
__attribute__((noinline)) void fn_0047ecb3(X86 *RECOMP_CTX c) {
    {   /* 0047ecb3 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47ecb3u; recomp_jump(c, 0x47ecb5u); return;
}
__attribute__((noinline)) void fn_0047ecb5(X86 *RECOMP_CTX c) {
    {   /* 0047ecb5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047ecb6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047ecb7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0047ecb8 MOV AL,BL */
    {   /* 0047ecba POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0047ecbb RET 0x14 */
}
__attribute__((noinline)) void fn_0047ecc0(X86 *RECOMP_CTX c) {
    {   /* 0047ecc0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047ecc1 MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0047ecc3 MOV ECX,dword ptr [0xad7800] */
    {   /* 0047ecc9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ecca XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047eccc CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ecd1u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x47ecccu; recomp_jump(c, 0x47ecd1u); return;
}
__attribute__((noinline)) void fn_0047ecd1(X86 *RECOMP_CTX c) {
    {   /* 0047ecd1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ecd3u; recomp_jump(c, 0x47ecdau); return; }  /* 0047ecd3 JE 0x47ecda */
    c->eip = 0x47ecd3u; recomp_jump(c, 0x47ecd5u); return;
}
__attribute__((noinline)) void fn_0047ecd5(X86 *RECOMP_CTX c) {
    c->r[7] = 0x6u;  /* 0047ecd5 MOV EDI,0x6 */
    c->eip = 0x47ecd5u; recomp_jump(c, 0x47ecdau); return;
}
__attribute__((noinline)) void fn_0047ecda(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[6]);  /* 0047ecda MOV ESI,dword ptr [ESI] */
    {   /* 0047ecdc ADD EDI,0xc */
        uint32_t a_ = c->r[7], b_ = 0xcu;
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
    {   /* 0047ecdf TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ece1u; recomp_jump(c, 0x47ed03u); return; }  /* 0047ece1 JE 0x47ed03 */
    c->eip = 0x47ece1u; recomp_jump(c, 0x47ece3u); return;
}
__attribute__((noinline)) void fn_0047ece3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0047ece3 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0047ece6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47ece8u; recomp_jump(c, 0x47ecefu); return; }  /* 0047ece8 JNE 0x47ecef */
    c->eip = 0x47ece8u; recomp_jump(c, 0x47eceau); return;
}
__attribute__((noinline)) void fn_0047ecea(X86 *RECOMP_CTX c) {
    {   /* 0047ecea CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x47ecedu; recomp_jump(c, 0x47ed03u); return; }  /* 0047eced JE 0x47ed03 */
    c->eip = 0x47ecedu; recomp_jump(c, 0x47ecefu); return;
}
__attribute__((noinline)) void fn_0047ecef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0047ecef MOV ECX,dword ptr [ESI] */
    {   /* 0047ecf1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ecf3 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ecf5 CALL 0x421ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ecfau);
        recomp_call(c, 0x421ca0u);
    }
    c->eip = 0x47ecf5u; recomp_jump(c, 0x47ecfau); return;
}
__attribute__((noinline)) void fn_0047ecfa(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047ecfa MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047ecfd ADD EDI,EAX */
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
    {   /* 0047ecff TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47ed01u; recomp_jump(c, 0x47ece3u); return; }  /* 0047ed01 JNE 0x47ece3 */
    c->eip = 0x47ed01u; recomp_jump(c, 0x47ed03u); return;
}
__attribute__((noinline)) void fn_0047ed03(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 0047ed03 MOV AL,byte ptr [0xad7838] */
    {   /* 0047ed08 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ed0au; recomp_jump(c, 0x47ed74u); return; }  /* 0047ed0a JE 0x47ed74 */
    c->eip = 0x47ed0au; recomp_jump(c, 0x47ed0cu); return;
}
__attribute__((noinline)) void fn_0047ed0c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0047ed0c MOV EAX,dword ptr [0xad7800] */
    c->r[6] = rd32((c->r[0] + 0x88u));  /* 0047ed11 MOV ESI,dword ptr [EAX + 0x88] */
    {   /* 0047ed17 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ed19u; recomp_jump(c, 0x47ed59u); return; }  /* 0047ed19 JE 0x47ed59 */
    c->eip = 0x47ed19u; recomp_jump(c, 0x47ed1bu); return;
}
__attribute__((noinline)) void fn_0047ed1b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0047ed1b MOV ECX,dword ptr [ESI] */
    {   /* 0047ed1d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ed1e CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ed23u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x47ed1eu; recomp_jump(c, 0x47ed23u); return;
}
__attribute__((noinline)) void fn_0047ed23(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x5u));  /* 0047ed23 MOV EDX,dword ptr [ESI + 0x5] */
    {   /* 0047ed26 ADD ESP,0x4 */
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
    {   /* 0047ed29 PUSH 0x9f95c8 */
        uint32_t v_ = 0x9f95c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ed2e PUSH 0x58c */
        uint32_t v_ = 0x58cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ed33 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[0]);  /* 0047ed34 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0047ed36 MOV ECX,EAX */
    {   /* 0047ed38 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x47ed3eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47ed38u; recomp_jump(c, 0x47ed3eu); return;
}
__attribute__((noinline)) void fn_0047ed3e(X86 *RECOMP_CTX c) {
    {   /* 0047ed3e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 0047ed3f MOV EAX,dword ptr [ESI] */
    c->r[1] = (uint32_t)((uint16_t)c->r[7]);  /* 0047ed41 MOVZX ECX,DI */
    {   /* 0047ed44 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ed45 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ed46 PUSH 0x9eec60 */
        uint32_t v_ = 0x9eec60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ed4b CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ed50u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x47ed4bu; recomp_jump(c, 0x47ed50u); return;
}
__attribute__((noinline)) void fn_0047ed50(X86 *RECOMP_CTX c) {
    {   /* 0047ed50 ADD ESP,0x1c */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[7]) & 0xffffu);  /* 0047ed53 MOV AX,DI */
    {   /* 0047ed56 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047ed57 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047ed58 RET */
}
__attribute__((noinline)) void fn_0047ed59(X86 *RECOMP_CTX c) {
    {   /* 0047ed59 PUSH 0x9f95c8 */
        uint32_t v_ = 0x9f95c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (uint32_t)((uint16_t)c->r[7]);  /* 0047ed5e MOVZX EDX,DI */
    {   /* 0047ed61 PUSH 0x58c */
        uint32_t v_ = 0x58cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ed66 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ed67 PUSH 0x9eec2c */
        uint32_t v_ = 0x9eec2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ed6c CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ed71u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x47ed6cu; recomp_jump(c, 0x47ed71u); return;
}
__attribute__((noinline)) void fn_0047ed71(X86 *RECOMP_CTX c) {
    {   /* 0047ed71 ADD ESP,0x10 */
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
    c->eip = 0x47ed71u; recomp_jump(c, 0x47ed74u); return;
}
__attribute__((noinline)) void fn_0047ed74(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[7]) & 0xffffu);  /* 0047ed74 MOV AX,DI */
    {   /* 0047ed77 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047ed78 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047ed79 RET */
}
__attribute__((noinline)) void fn_0047ed80(X86 *RECOMP_CTX c) {
    {   /* 0047ed80 SUB ESP,0x14 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 0047ed83 MOV AL,byte ptr [0xad7838] */
    {   /* 0047ed88 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ed89 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047ed8a MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0047ed8c MOV ECX,dword ptr [0xad7800] */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0047ed92 MOV dword ptr [ESP + 0x14],0x0 */
    c->r[5] = rd32((c->r[1] + 0x14u));  /* 0047ed9a MOV EBP,dword ptr [ECX + 0x14] */
    {   /* 0047ed9d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0047ed9e MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0047eda6 CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x47edabu);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x47eda6u; recomp_jump(c, 0x47edabu); return;
}
__attribute__((noinline)) void fn_0047edab(X86 *RECOMP_CTX c) {
    {   /* 0047edab TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47edadu; recomp_jump(c, 0x47ede2u); return; }  /* 0047edad JE 0x47ede2 */
    c->eip = 0x47edadu; recomp_jump(c, 0x47edafu); return;
}
__attribute__((noinline)) void fn_0047edaf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0047edaf MOV ECX,dword ptr [0xad7800] */
    {   /* 0047edb5 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0047edb7 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0047edbb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x4b4f4c42u));  /* 0047edbc MOV dword ptr [ESP + 0x1c],0x4b4f4c42 */
    {   /* 0047edc4 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47edc9u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x47edc4u; recomp_jump(c, 0x47edc9u); return;
}
__attribute__((noinline)) void fn_0047edc9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0047edc9 MOV ECX,dword ptr [0xad7800] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 0047edcf MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 0047edd2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0047edd4 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0047edd8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0047edd9 MOV dword ptr [ESP + 0x18],EDX */
    {   /* 0047eddd CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ede2u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x47edddu; recomp_jump(c, 0x47ede2u); return;
}
__attribute__((noinline)) void fn_0047ede2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0047ede2 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 0047ede5 MOV EDX,dword ptr [ECX + 0xc] */
    c->r[1] = rd32(0xad7800u);  /* 0047ede8 MOV ECX,dword ptr [0xad7800] */
    {   /* 0047edee PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 0047edf0 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0047edf4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 0047edf5 MOV dword ptr [ESP + 0x24],EDX */
    {   /* 0047edf9 CALL 0x45a020 */
        c->r[4] -= 4; wr32(c->r[4], 0x47edfeu);
        recomp_call(c, 0x45a020u);
    }
    c->eip = 0x47edf9u; recomp_jump(c, 0x47edfeu); return;
}
__attribute__((noinline)) void fn_0047edfe(X86 *RECOMP_CTX c) {
    {   /* 0047edfe PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 0047ee00 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0047ee03 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0047ee04 MOV ECX,dword ptr [0xad7800] */
    {   /* 0047ee0a CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ee0fu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x47ee0au; recomp_jump(c, 0x47ee0fu); return;
}
__attribute__((noinline)) void fn_0047ee0f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0047ee0f MOV ECX,dword ptr [0xad7800] */
    {   /* 0047ee15 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x10u);  /* 0047ee17 LEA EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0047ee1b MOV dword ptr [ESP + 0x10],0x0 */
    c->r[7] = rd32((c->r[1] + 0x14u));  /* 0047ee23 MOV EDI,dword ptr [ECX + 0x14] */
    {   /* 0047ee26 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ee27 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ee2cu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x47ee27u; recomp_jump(c, 0x47ee2cu); return;
}
__attribute__((noinline)) void fn_0047ee2c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[6]);  /* 0047ee2c MOV ESI,dword ptr [ESI] */
    {   /* 0047ee2e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ee30u; recomp_jump(c, 0x47ee54u); return; }  /* 0047ee30 JE 0x47ee54 */
    c->eip = 0x47ee30u; recomp_jump(c, 0x47ee32u); return;
}
__attribute__((noinline)) void fn_0047ee32(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0047ee32 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0047ee35 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47ee37u; recomp_jump(c, 0x47ee3eu); return; }  /* 0047ee37 JNE 0x47ee3e */
    c->eip = 0x47ee37u; recomp_jump(c, 0x47ee39u); return;
}
__attribute__((noinline)) void fn_0047ee39(X86 *RECOMP_CTX c) {
    {   /* 0047ee39 CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x47ee3cu; recomp_jump(c, 0x47ee54u); return; }  /* 0047ee3c JE 0x47ee54 */
    c->eip = 0x47ee3cu; recomp_jump(c, 0x47ee3eu); return;
}
__attribute__((noinline)) void fn_0047ee3e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0047ee3e MOV ECX,dword ptr [ESI] */
    {   /* 0047ee40 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ee42 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ee44 CALL 0x422270 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ee49u);
        recomp_call(c, 0x422270u);
    }
    c->eip = 0x47ee44u; recomp_jump(c, 0x47ee49u); return;
}
__attribute__((noinline)) void fn_0047ee49(X86 *RECOMP_CTX c) {
    {   /* 0047ee49 INC dword ptr [ESP + 0xc] */
        uint32_t ad_ = (c->r[4] + 0xcu);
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
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047ee4d MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047ee50 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47ee52u; recomp_jump(c, 0x47ee32u); return; }  /* 0047ee52 JNE 0x47ee32 */
    c->eip = 0x47ee52u; recomp_jump(c, 0x47ee54u); return;
}
__attribute__((noinline)) void fn_0047ee54(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0047ee54 MOV EAX,dword ptr [ESP + 0xc] */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0047ee58 MOV dword ptr [EDI],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 0047ee5a MOV AL,byte ptr [0xad7838] */
    {   /* 0047ee5f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ee61u; recomp_jump(c, 0x47eec8u); return; }  /* 0047ee61 JE 0x47eec8 */
    c->eip = 0x47ee61u; recomp_jump(c, 0x47ee63u); return;
}
__attribute__((noinline)) void fn_0047ee63(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0047ee63 MOV EAX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[0] + 0x88u));  /* 0047ee68 MOV EDI,dword ptr [EAX + 0x88] */
    {   /* 0047ee6e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[0] + 0x14u));  /* 0047ee70 MOV ESI,dword ptr [EAX + 0x14] */
    if (c->eflags_zf) { c->eip = 0x47ee73u; recomp_jump(c, 0x47eeaeu); return; }  /* 0047ee73 JE 0x47eeae */
    c->eip = 0x47ee73u; recomp_jump(c, 0x47ee75u); return;
}
__attribute__((noinline)) void fn_0047ee75(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0047ee75 MOV ECX,dword ptr [EDI] */
    {   /* 0047ee77 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ee78 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ee7du);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x47ee78u; recomp_jump(c, 0x47ee7du); return;
}
__attribute__((noinline)) void fn_0047ee7d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x5u));  /* 0047ee7d MOV EDX,dword ptr [EDI + 0x5] */
    {   /* 0047ee80 ADD ESP,0x4 */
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
    {   /* 0047ee83 PUSH 0x9f95c8 */
        uint32_t v_ = 0x9f95c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ee88 PUSH 0x5ab */
        uint32_t v_ = 0x5abu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ee8d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[0]);  /* 0047ee8e MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0047ee90 MOV ECX,EAX */
    {   /* 0047ee92 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x47ee98u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47ee92u; recomp_jump(c, 0x47ee98u); return;
}
__attribute__((noinline)) void fn_0047ee98(X86 *RECOMP_CTX c) {
    {   /* 0047ee98 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 0047ee99 MOV EAX,dword ptr [EDI] */
    {   /* 0047ee9b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ee9c SUB ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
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
    {   /* 0047ee9e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ee9f PUSH 0x9eed78 */
        uint32_t v_ = 0x9eed78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047eea4 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x47eea9u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x47eea4u; recomp_jump(c, 0x47eea9u); return;
}
__attribute__((noinline)) void fn_0047eea9(X86 *RECOMP_CTX c) {
    {   /* 0047eea9 ADD ESP,0x1c */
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
    c->eip = 0x47eeacu; recomp_jump(c, 0x47eec8u); return;  /* 0047eeac JMP 0x47eec8 */
}
__attribute__((noinline)) void fn_0047eeae(X86 *RECOMP_CTX c) {
    {   /* 0047eeae PUSH 0x9f95c8 */
        uint32_t v_ = 0x9f95c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047eeb3 PUSH 0x5ab */
        uint32_t v_ = 0x5abu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047eeb8 SUB ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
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
    {   /* 0047eeba PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047eebb PUSH 0x9eed44 */
        uint32_t v_ = 0x9eed44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047eec0 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x47eec5u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x47eec0u; recomp_jump(c, 0x47eec5u); return;
}
__attribute__((noinline)) void fn_0047eec5(X86 *RECOMP_CTX c) {
    {   /* 0047eec5 ADD ESP,0x10 */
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
    c->eip = 0x47eec5u; recomp_jump(c, 0x47eec8u); return;
}
__attribute__((noinline)) void fn_0047eec8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0047eec8 MOV ECX,dword ptr [0xad7800] */
    {   /* 0047eece CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x47eed3u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x47eeceu; recomp_jump(c, 0x47eed3u); return;
}
__attribute__((noinline)) void fn_0047eed3(X86 *RECOMP_CTX c) {
    {   /* 0047eed3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47eed5u; recomp_jump(c, 0x47ef0au); return; }  /* 0047eed5 JE 0x47ef0a */
    c->eip = 0x47eed5u; recomp_jump(c, 0x47eed7u); return;
}
__attribute__((noinline)) void fn_0047eed7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0047eed7 MOV ECX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0047eedd MOV EDI,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[1] + 0x14u));  /* 0047eee1 MOV ESI,dword ptr [ECX + 0x14] */
    c->r[2] = (c->r[7] + 0xffffu);  /* 0047eee4 LEA EDX,dword ptr [EDI + 0xffff] */
    {   /* 0047eeea CMP ESI,EDX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x47eeecu; recomp_jump(c, 0x47ef05u); return; }  /* 0047eeec JBE 0x47ef05 */
    c->eip = 0x47eeecu; recomp_jump(c, 0x47eeeeu); return;
}
__attribute__((noinline)) void fn_0047eeee(X86 *RECOMP_CTX c) {
    {   /* 0047eeee PUSH 0x5ab */
        uint32_t v_ = 0x5abu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047eef3 PUSH 0x9f95c8 */
        uint32_t v_ = 0x9f95c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047eef8 PUSH 0x9eecf8 */
        uint32_t v_ = 0x9eecf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047eefd CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ef02u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x47eefdu; recomp_jump(c, 0x47ef02u); return;
}
__attribute__((noinline)) void fn_0047ef02(X86 *RECOMP_CTX c) {
    {   /* 0047ef02 ADD ESP,0xc */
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
    c->eip = 0x47ef02u; recomp_jump(c, 0x47ef05u); return;
}
__attribute__((noinline)) void fn_0047ef05(X86 *RECOMP_CTX c) {
    {   /* 0047ef05 SUB ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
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
    wr16(c->r[7], (uint16_t)((uint16_t)c->r[6]));  /* 0047ef07 MOV word ptr [EDI],SI */
    c->eip = 0x47ef07u; recomp_jump(c, 0x47ef0au); return;
}
__attribute__((noinline)) void fn_0047ef0a(X86 *RECOMP_CTX c) {
    {   /* 0047ef0a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047ef0b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047ef0c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047ef0d ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047ef10 RET */
}
__attribute__((noinline)) void fn_0047ef20(X86 *RECOMP_CTX c) {
    {   /* 0047ef20 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ef22 PUSH 0x97807b */
        uint32_t v_ = 0x97807bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0047ef27 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0047ef2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0047ef2e MOV dword ptr FS:[0x0],ESP */
    {   /* 0047ef35 SUB ESP,0x14 */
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
    {   /* 0047ef38 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ef39 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ef3a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ef3b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0047ef3c MOV EBX,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0047ef3e MOV ECX,dword ptr [0xad7800] */
    {   /* 0047ef44 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0047ef46 MOV dword ptr [ESP + 0x10],EDI */
    {   /* 0047ef4a XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047ef4c CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ef51u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x47ef4cu; recomp_jump(c, 0x47ef51u); return;
}
__attribute__((noinline)) void fn_0047ef51(X86 *RECOMP_CTX c) {
    {   /* 0047ef51 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ef53u; recomp_jump(c, 0x47eff3u); return; }  /* 0047ef53 JE 0x47eff3 */
    c->eip = 0x47ef53u; recomp_jump(c, 0x47ef59u); return;
}
__attribute__((noinline)) void fn_0047ef59(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0047ef59 MOV ECX,dword ptr [0xad7800] */
    {   /* 0047ef5f PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0047ef61 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0047ef65 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ef66 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ef6bu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x47ef66u; recomp_jump(c, 0x47ef6bu); return;
}
__attribute__((noinline)) void fn_0047ef6b(X86 *RECOMP_CTX c) {
    {   /* 0047ef6b CMP dword ptr [ESP + 0x18],0x4b4f4c42 */
        uint32_t ad_ = (c->r[4] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x4b4f4c42u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ef73u; recomp_jump(c, 0x47efdeu); return; }  /* 0047ef73 JE 0x47efde */
    c->eip = 0x47ef73u; recomp_jump(c, 0x47ef75u); return;
}
__attribute__((noinline)) void fn_0047ef75(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0047ef75 MOV EAX,dword ptr [0xad7800] */
    c->r[6] = rd32((c->r[0] + 0x84u));  /* 0047ef7a MOV ESI,dword ptr [EAX + 0x84] */
    {   /* 0047ef80 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x47ef82u; recomp_jump(c, 0x47efbfu); return; }  /* 0047ef82 JE 0x47efbf */
    c->eip = 0x47ef82u; recomp_jump(c, 0x47ef84u); return;
}
__attribute__((noinline)) void fn_0047ef84(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0047ef84 MOV ECX,dword ptr [ESI] */
    {   /* 0047ef86 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ef87 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ef8cu);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x47ef87u; recomp_jump(c, 0x47ef8cu); return;
}
__attribute__((noinline)) void fn_0047ef8c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x5u));  /* 0047ef8c MOV EDX,dword ptr [ESI + 0x5] */
    c->r[1] = (uint32_t)(rd8((c->r[6] + 0x9u)));  /* 0047ef8f MOVZX ECX,byte ptr [ESI + 0x9] */
    {   /* 0047ef93 ADD ESP,0x4 */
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
    {   /* 0047ef96 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[0]);  /* 0047ef97 MOV EDX,dword ptr [EAX] */
    {   /* 0047ef99 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0047ef9a MOV ECX,EAX */
    {   /* 0047ef9c CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x47efa2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47ef9cu; recomp_jump(c, 0x47efa2u); return;
}
__attribute__((noinline)) void fn_0047efa2(X86 *RECOMP_CTX c) {
    {   /* 0047efa2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 0047efa3 MOV EAX,dword ptr [ESI] */
    {   /* 0047efa5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047efa6 PUSH 0x5b1 */
        uint32_t v_ = 0x5b1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047efab PUSH 0x9f95c8 */
        uint32_t v_ = 0x9f95c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047efb0 PUSH 0x9ef058 */
        uint32_t v_ = 0x9ef058u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047efb5 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47efbau);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x47efb5u; recomp_jump(c, 0x47efbau); return;
}
__attribute__((noinline)) void fn_0047efba(X86 *RECOMP_CTX c) {
    {   /* 0047efba ADD ESP,0x1c */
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
    c->eip = 0x47efbdu; recomp_jump(c, 0x47efdeu); return;  /* 0047efbd JMP 0x47efde */
}
__attribute__((noinline)) void fn_0047efbf(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x80u)));  /* 0047efbf MOVZX ECX,byte ptr [EAX + 0x80] */
    {   /* 0047efc6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047efc7 PUSH 0x5b1 */
        uint32_t v_ = 0x5b1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047efcc PUSH 0x9f95c8 */
        uint32_t v_ = 0x9f95c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047efd1 PUSH 0x9eeff8 */
        uint32_t v_ = 0x9eeff8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047efd6 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47efdbu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x47efd6u; recomp_jump(c, 0x47efdbu); return;
}
__attribute__((noinline)) void fn_0047efdb(X86 *RECOMP_CTX c) {
    {   /* 0047efdb ADD ESP,0x10 */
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
    c->eip = 0x47efdbu; recomp_jump(c, 0x47efdeu); return;
}
__attribute__((noinline)) void fn_0047efde(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0047efde MOV ECX,dword ptr [0xad7800] */
    c->r[5] = rd32((c->r[1] + 0x14u));  /* 0047efe4 MOV EBP,dword ptr [ECX + 0x14] */
    {   /* 0047efe7 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0047efe9 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0047efed PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047efee CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x47eff3u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x47efeeu; recomp_jump(c, 0x47eff3u); return;
}
__attribute__((noinline)) void fn_0047eff3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0047eff3 MOV ECX,dword ptr [0xad7800] */
    {   /* 0047eff9 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 0047effb LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0047efff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f000 CALL 0x457560 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f005u);
        recomp_call(c, 0x457560u);
    }
    c->eip = 0x47f000u; recomp_jump(c, 0x47f005u); return;
}
__attribute__((noinline)) void fn_0047f005(X86 *RECOMP_CTX c) {
    {   /* 0047f005 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x4u);  /* 0047f007 LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 0047f00a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0047f00b MOV ECX,dword ptr [0xad7800] */
    {   /* 0047f011 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f016u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x47f011u; recomp_jump(c, 0x47f016u); return;
}
__attribute__((noinline)) void fn_0047f016(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0047f016 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0047f01a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f01b PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f020 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f025 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f026 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f027 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f02cu);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x47f027u; recomp_jump(c, 0x47f02cu); return;
}
__attribute__((noinline)) void fn_0047f02c(X86 *RECOMP_CTX c) {
    {   /* 0047f02c ADD ESP,0x4 */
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
    {   /* 0047f02f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f030 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47f035u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47f030u; recomp_jump(c, 0x47f035u); return;
}
__attribute__((noinline)) void fn_0047f035(X86 *RECOMP_CTX c) {
    {   /* 0047f035 ADD ESP,0x14 */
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
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[0]));  /* 0047f038 MOV dword ptr [EBX + 0x8],EAX */
    {   /* 0047f03b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0047f03d LEA EAX,dword ptr [ESP + 0x18] */
    wr32(c->r[3], (uint32_t)(c->r[7]));  /* 0047f041 MOV dword ptr [EBX],EDI */
    c->r[1] = rd32(0xad7800u);  /* 0047f043 MOV ECX,dword ptr [0xad7800] */
    {   /* 0047f049 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f04a CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f04fu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x47f04au; recomp_jump(c, 0x47f04fu); return;
}
__attribute__((noinline)) void fn_0047f04f(X86 *RECOMP_CTX c) {
    {   /* 0047f04f CMP dword ptr [ESP + 0x14],EDI */
        uint32_t ad_ = (c->r[4] + 0x14u);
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
    if (c->eflags_zf) { c->eip = 0x47f053u; recomp_jump(c, 0x47f0bdu); return; }  /* 0047f053 JE 0x47f0bd */
    c->eip = 0x47f053u; recomp_jump(c, 0x47f055u); return;
}
__attribute__((noinline)) void fn_0047f055(X86 *RECOMP_CTX c) {
    {   /* 0047f055 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f057 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f05cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47f057u; recomp_jump(c, 0x47f05cu); return;
}
__attribute__((noinline)) void fn_0047f05c(X86 *RECOMP_CTX c) {
    {   /* 0047f05c ADD ESP,0x4 */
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
    {   /* 0047f05f CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x47f061u; recomp_jump(c, 0x47f06au); return; }  /* 0047f061 JE 0x47f06a */
    c->eip = 0x47f061u; recomp_jump(c, 0x47f063u); return;
}
__attribute__((noinline)) void fn_0047f063(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0047f063 MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 0047f065 MOV dword ptr [EAX + 0x4],EDI */
    c->eip = 0x47f068u; recomp_jump(c, 0x47f06cu); return;  /* 0047f068 JMP 0x47f06c */
}
__attribute__((noinline)) void fn_0047f06a(X86 *RECOMP_CTX c) {
    {   /* 0047f06a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47f06au; recomp_jump(c, 0x47f06cu); return;
}
__attribute__((noinline)) void fn_0047f06c(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(c->r[0]));  /* 0047f06c MOV dword ptr [EBX],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0047f06e MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0047f072 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x47f074u; recomp_jump(c, 0x47f0bdu); return; }  /* 0047f074 JLE 0x47f0bd */
    c->eip = 0x47f074u; recomp_jump(c, 0x47f076u); return;
}
__attribute__((noinline)) void fn_0047f076(X86 *RECOMP_CTX c) {
    {   /* 0047f076 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f078 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f07du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47f078u; recomp_jump(c, 0x47f07du); return;
}
__attribute__((noinline)) void fn_0047f07d(X86 *RECOMP_CTX c) {
    {   /* 0047f07d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0047f080 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0047f084 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047f086 CMP EAX,ESI */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 0047f088 MOV dword ptr [ESP + 0x2c],ESI */
    if (c->eflags_zf) { c->eip = 0x47f08cu; recomp_jump(c, 0x47f097u); return; }  /* 0047f08c JE 0x47f097 */
    c->eip = 0x47f08cu; recomp_jump(c, 0x47f08eu); return;
}
__attribute__((noinline)) void fn_0047f08e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0047f08e MOV ECX,EAX */
    {   /* 0047f090 CALL 0x41fd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f095u);
        recomp_call(c, 0x41fd70u);
    }
    c->eip = 0x47f090u; recomp_jump(c, 0x47f095u); return;
}
__attribute__((noinline)) void fn_0047f095(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0047f095 MOV ESI,EAX */
    c->eip = 0x47f095u; recomp_jump(c, 0x47f097u); return;
}
__attribute__((noinline)) void fn_0047f097(X86 *RECOMP_CTX c) {
    {   /* 0047f097 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f099 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f09b PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047f09d MOV ECX,ESI */
    wr32((c->r[4] + 0x38u), (uint32_t)(0xffffffffu));  /* 0047f09f MOV dword ptr [ESP + 0x38],0xffffffff */
    {   /* 0047f0a7 CALL 0x4245c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f0acu);
        recomp_call(c, 0x4245c0u);
    }
    c->eip = 0x47f0a7u; recomp_jump(c, 0x47f0acu); return;
}
__attribute__((noinline)) void fn_0047f0ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0047f0ac MOV ECX,dword ptr [EBX] */
    {   /* 0047f0ae PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f0af CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f0b4u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x47f0afu; recomp_jump(c, 0x47f0b4u); return;
}
__attribute__((noinline)) void fn_0047f0b4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0047f0b4 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0047f0b8 INC EDI */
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
    {   /* 0047f0b9 CMP EDI,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x47f0bbu; recomp_jump(c, 0x47f076u); return; }  /* 0047f0bb JL 0x47f076 */
    c->eip = 0x47f0bbu; recomp_jump(c, 0x47f0bdu); return;
}
__attribute__((noinline)) void fn_0047f0bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0047f0bd MOV ECX,dword ptr [0xad7800] */
    {   /* 0047f0c3 CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f0c8u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x47f0c3u; recomp_jump(c, 0x47f0c8u); return;
}
__attribute__((noinline)) void fn_0047f0c8(X86 *RECOMP_CTX c) {
    {   /* 0047f0c8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f0cau; recomp_jump(c, 0x47f1e8u); return; }  /* 0047f0ca JE 0x47f1e8 */
    c->eip = 0x47f0cau; recomp_jump(c, 0x47f0d0u); return;
}
__attribute__((noinline)) void fn_0047f0d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0047f0d0 MOV ECX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[1] + 0x84u));  /* 0047f0d6 MOV EDI,dword ptr [ECX + 0x84] */
    {   /* 0047f0dc TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[1] + 0x14u));  /* 0047f0de MOV ESI,dword ptr [ECX + 0x14] */
    if (c->eflags_zf) { c->eip = 0x47f0e1u; recomp_jump(c, 0x47f198u); return; }  /* 0047f0e1 JE 0x47f198 */
    c->eip = 0x47f0e1u; recomp_jump(c, 0x47f0e7u); return;
}
__attribute__((noinline)) void fn_0047f0e7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0047f0e7 MOV ECX,dword ptr [EDI] */
    {   /* 0047f0e9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f0ea CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f0efu);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x47f0eau; recomp_jump(c, 0x47f0efu); return;
}
__attribute__((noinline)) void fn_0047f0ef(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x14u)));  /* 0047f0ef MOVZX EDX,word ptr [ESP + 0x14] */
    c->r[1] = c->r[0];  /* 0047f0f4 MOV ECX,EAX */
    c->r[0] = (c->r[2] + c->r[5]);  /* 0047f0f6 LEA EAX,dword ptr [EDX + EBP*0x1] */
    {   /* 0047f0f9 ADD ESP,0x4 */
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
    {   /* 0047f0fc CMP ESI,EAX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x47f0feu; recomp_jump(c, 0x47f149u); return; }  /* 0047f0fe JBE 0x47f149 */
    c->eip = 0x47f0feu; recomp_jump(c, 0x47f100u); return;
}
__attribute__((noinline)) void fn_0047f100(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x5u));  /* 0047f100 MOV EAX,dword ptr [EDI + 0x5] */
    c->r[2] = (uint32_t)(rd8((c->r[7] + 0x9u)));  /* 0047f103 MOVZX EDX,byte ptr [EDI + 0x9] */
    {   /* 0047f107 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[1]);  /* 0047f108 MOV EAX,dword ptr [ECX] */
    {   /* 0047f10a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f10b CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x47f111u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47f10bu; recomp_jump(c, 0x47f111u); return;
}
__attribute__((noinline)) void fn_0047f111(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0047f111 MOV ECX,dword ptr [EDI] */
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x18u)));  /* 0047f113 MOVZX EDX,word ptr [ESP + 0x18] */
    {   /* 0047f118 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f119 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f11a PUSH 0x5d5 */
        uint32_t v_ = 0x5d5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f11f SUB ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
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
    {   /* 0047f121 PUSH 0x9f95c8 */
        uint32_t v_ = 0x9f95c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f126 SUB ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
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
    {   /* 0047f128 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f129 PUSH 0x9eef38 */
        uint32_t v_ = 0x9eef38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f12e CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f133u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x47f12eu; recomp_jump(c, 0x47f133u); return;
}
__attribute__((noinline)) void fn_0047f133(X86 *RECOMP_CTX c) {
    {   /* 0047f133 ADD ESP,0x20 */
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
    {   /* 0047f136 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047f137 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047f138 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047f139 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0047f13a MOV ECX,dword ptr [ESP + 0x14] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047f13e MOV dword ptr FS:[0x0],ECX */
    {   /* 0047f145 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047f148 RET */
}
__attribute__((noinline)) void fn_0047f149(X86 *RECOMP_CTX c) {
    if (!c->eflags_cf) { c->eip = 0x47f149u; recomp_jump(c, 0x47f1e8u); return; }  /* 0047f149 JAE 0x47f1e8 */
    c->eip = 0x47f149u; recomp_jump(c, 0x47f14fu); return;
}
__attribute__((noinline)) void fn_0047f14f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x5u));  /* 0047f14f MOV EAX,dword ptr [EDI + 0x5] */
    c->r[2] = (uint32_t)(rd8((c->r[7] + 0x9u)));  /* 0047f152 MOVZX EDX,byte ptr [EDI + 0x9] */
    {   /* 0047f156 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[1]);  /* 0047f157 MOV EAX,dword ptr [ECX] */
    {   /* 0047f159 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f15a CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x47f160u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47f15au; recomp_jump(c, 0x47f160u); return;
}
__attribute__((noinline)) void fn_0047f160(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0047f160 MOV ECX,dword ptr [EDI] */
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x18u)));  /* 0047f162 MOVZX EDX,word ptr [ESP + 0x18] */
    {   /* 0047f167 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f168 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f169 PUSH 0x5d5 */
        uint32_t v_ = 0x5d5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f16e SUB EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047f170 PUSH 0x9f95c8 */
        uint32_t v_ = 0x9f95c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f175 ADD EDX,EBP */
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
    {   /* 0047f177 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f178 PUSH 0x9eeeb8 */
        uint32_t v_ = 0x9eeeb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f17d CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f182u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x47f17du; recomp_jump(c, 0x47f182u); return;
}
__attribute__((noinline)) void fn_0047f182(X86 *RECOMP_CTX c) {
    {   /* 0047f182 ADD ESP,0x20 */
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
    {   /* 0047f185 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047f186 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047f187 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047f188 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0047f189 MOV ECX,dword ptr [ESP + 0x14] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047f18d MOV dword ptr FS:[0x0],ECX */
    {   /* 0047f194 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047f197 RET */
}
__attribute__((noinline)) void fn_0047f198(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x10u)));  /* 0047f198 MOVZX EAX,word ptr [ESP + 0x10] */
    c->r[2] = (c->r[0] + c->r[5]);  /* 0047f19d LEA EDX,dword ptr [EAX + EBP*0x1] */
    {   /* 0047f1a0 CMP ESI,EDX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x47f1a2u; recomp_jump(c, 0x47f1c2u); return; }  /* 0047f1a2 JBE 0x47f1c2 */
    c->eip = 0x47f1a2u; recomp_jump(c, 0x47f1a4u); return;
}
__attribute__((noinline)) void fn_0047f1a4(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[1] + 0x80u)));  /* 0047f1a4 MOVZX ECX,byte ptr [ECX + 0x80] */
    {   /* 0047f1ab PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f1ac PUSH 0x5d5 */
        uint32_t v_ = 0x5d5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f1b1 SUB ESI,EAX */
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
    {   /* 0047f1b3 PUSH 0x9f95c8 */
        uint32_t v_ = 0x9f95c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f1b8 SUB ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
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
    {   /* 0047f1ba PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f1bb PUSH 0x9eee60 */
        uint32_t v_ = 0x9eee60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47f1c0u; recomp_jump(c, 0x47f1e0u); return;  /* 0047f1c0 JMP 0x47f1e0 */
}
__attribute__((noinline)) void fn_0047f1c2(X86 *RECOMP_CTX c) {
    if (!c->eflags_cf) { c->eip = 0x47f1c2u; recomp_jump(c, 0x47f1e8u); return; }  /* 0047f1c2 JAE 0x47f1e8 */
    c->eip = 0x47f1c2u; recomp_jump(c, 0x47f1c4u); return;
}
__attribute__((noinline)) void fn_0047f1c4(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[1] + 0x80u)));  /* 0047f1c4 MOVZX EDX,byte ptr [ECX + 0x80] */
    {   /* 0047f1cb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f1cc PUSH 0x5d5 */
        uint32_t v_ = 0x5d5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f1d1 SUB EAX,ESI */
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
    {   /* 0047f1d3 PUSH 0x9f95c8 */
        uint32_t v_ = 0x9f95c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f1d8 ADD EAX,EBP */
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
    {   /* 0047f1da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f1db PUSH 0x9eee08 */
        uint32_t v_ = 0x9eee08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47f1dbu; recomp_jump(c, 0x47f1e0u); return;
}
__attribute__((noinline)) void fn_0047f1e0(X86 *RECOMP_CTX c) {
    {   /* 0047f1e0 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f1e5u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x47f1e0u; recomp_jump(c, 0x47f1e5u); return;
}
__attribute__((noinline)) void fn_0047f1e5(X86 *RECOMP_CTX c) {
    {   /* 0047f1e5 ADD ESP,0x14 */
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
    c->eip = 0x47f1e5u; recomp_jump(c, 0x47f1e8u); return;
}
__attribute__((noinline)) void fn_0047f1e8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0047f1e8 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0047f1ec POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047f1ed POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047f1ee POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047f1ef POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047f1f0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0047f1f7 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047f1fa RET */
}
__attribute__((noinline)) void fn_0047f200(X86 *RECOMP_CTX c) {
    {   /* 0047f200 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f201 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0047f202 MOV EDI,ECX */
    c->r[6] = rd32(c->r[7]);  /* 0047f204 MOV ESI,dword ptr [EDI] */
    {   /* 0047f206 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f208u; recomp_jump(c, 0x47f238u); return; }  /* 0047f208 JE 0x47f238 */
    c->eip = 0x47f208u; recomp_jump(c, 0x47f20au); return;
}
__attribute__((noinline)) void fn_0047f20a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0047f20a LEA EBX,dword ptr [EBX] */
    c->eip = 0x47f20au; recomp_jump(c, 0x47f210u); return;
}
__attribute__((noinline)) void fn_0047f210(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0047f210 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0047f213 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f215u; recomp_jump(c, 0x47f21cu); return; }  /* 0047f215 JNE 0x47f21c */
    c->eip = 0x47f215u; recomp_jump(c, 0x47f217u); return;
}
__attribute__((noinline)) void fn_0047f217(X86 *RECOMP_CTX c) {
    {   /* 0047f217 CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x47f21au; recomp_jump(c, 0x47f238u); return; }  /* 0047f21a JE 0x47f238 */
    c->eip = 0x47f21au; recomp_jump(c, 0x47f21cu); return;
}
__attribute__((noinline)) void fn_0047f21c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0047f21c MOV ECX,dword ptr [ESI] */
    {   /* 0047f21e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f220u; recomp_jump(c, 0x47f231u); return; }  /* 0047f220 JE 0x47f231 */
    c->eip = 0x47f220u; recomp_jump(c, 0x47f222u); return;
}
__attribute__((noinline)) void fn_0047f222(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0047f222 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0047f225 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f226 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f228 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f22a PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f22c CALL 0x425d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f231u);
        recomp_call(c, 0x425d00u);
    }
    c->eip = 0x47f22cu; recomp_jump(c, 0x47f231u); return;
}
__attribute__((noinline)) void fn_0047f231(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047f231 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047f234 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f236u; recomp_jump(c, 0x47f210u); return; }  /* 0047f236 JNE 0x47f210 */
    c->eip = 0x47f236u; recomp_jump(c, 0x47f238u); return;
}
__attribute__((noinline)) void fn_0047f238(X86 *RECOMP_CTX c) {
    {   /* 0047f238 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047f239 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047f23a RET */
}
__attribute__((noinline)) void fn_0047f240(X86 *RECOMP_CTX c) {
    {   /* 0047f240 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f241 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f242 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f243 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f244 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0047f245 MOV EDI,ECX */
    c->r[0] = rd32(c->r[7]);  /* 0047f247 MOV EAX,dword ptr [EDI] */
    {   /* 0047f249 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047f24b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f24du; recomp_jump(c, 0x47f2a6u); return; }  /* 0047f24d JE 0x47f2a6 */
    c->eip = 0x47f24du; recomp_jump(c, 0x47f24fu); return;
}
__attribute__((noinline)) void fn_0047f24f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0047f24f MOV ESI,dword ptr [EAX] */
    {   /* 0047f251 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f253u; recomp_jump(c, 0x47f2a6u); return; }  /* 0047f253 JE 0x47f2a6 */
    c->eip = 0x47f253u; recomp_jump(c, 0x47f255u); return;
}
__attribute__((noinline)) void fn_0047f255(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047f255 MOV ECX,ESI */
    {   /* 0047f257 CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f25cu);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x47f257u; recomp_jump(c, 0x47f25cu); return;
}
__attribute__((noinline)) void fn_0047f25c(X86 *RECOMP_CTX c) {
    {   /* 0047f25c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f25eu; recomp_jump(c, 0x47f2a6u); return; }  /* 0047f25e JE 0x47f2a6 */
    c->eip = 0x47f25eu; recomp_jump(c, 0x47f260u); return;
}
__attribute__((noinline)) void fn_0047f260(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047f260 MOV ECX,ESI */
    {   /* 0047f262 CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f267u);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x47f262u; recomp_jump(c, 0x47f267u); return;
}
__attribute__((noinline)) void fn_0047f267(X86 *RECOMP_CTX c) {
    {   /* 0047f267 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f269u; recomp_jump(c, 0x47f2a6u); return; }  /* 0047f269 JE 0x47f2a6 */
    c->eip = 0x47f269u; recomp_jump(c, 0x47f26bu); return;
}
__attribute__((noinline)) void fn_0047f26b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0047f26b MOV EAX,dword ptr [EDI] */
    {   /* 0047f26d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f26fu; recomp_jump(c, 0x47f28du); return; }  /* 0047f26f JE 0x47f28d */
    c->eip = 0x47f26fu; recomp_jump(c, 0x47f271u); return;
}
__attribute__((noinline)) void fn_0047f271(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0047f271 MOV ESI,dword ptr [EAX] */
    {   /* 0047f273 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f275u; recomp_jump(c, 0x47f28du); return; }  /* 0047f275 JE 0x47f28d */
    c->eip = 0x47f275u; recomp_jump(c, 0x47f277u); return;
}
__attribute__((noinline)) void fn_0047f277(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047f277 MOV ECX,ESI */
    {   /* 0047f279 CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f27eu);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x47f279u; recomp_jump(c, 0x47f27eu); return;
}
__attribute__((noinline)) void fn_0047f27e(X86 *RECOMP_CTX c) {
    {   /* 0047f27e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f280u; recomp_jump(c, 0x47f28du); return; }  /* 0047f280 JE 0x47f28d */
    c->eip = 0x47f280u; recomp_jump(c, 0x47f282u); return;
}
__attribute__((noinline)) void fn_0047f282(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047f282 MOV ECX,ESI */
    {   /* 0047f284 CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f289u);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x47f284u; recomp_jump(c, 0x47f289u); return;
}
__attribute__((noinline)) void fn_0047f289(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0047f289 MOV ESI,EAX */
    c->eip = 0x47f28bu; recomp_jump(c, 0x47f28fu); return;  /* 0047f28b JMP 0x47f28f */
}
__attribute__((noinline)) void fn_0047f28d(X86 *RECOMP_CTX c) {
    {   /* 0047f28d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47f28du; recomp_jump(c, 0x47f28fu); return;
}
__attribute__((noinline)) void fn_0047f28f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0047f28f MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 0047f295 MOV EAX,dword ptr [ECX] */
    {   /* 0047f297 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x47f29du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47f297u; recomp_jump(c, 0x47f29du); return;
}
__attribute__((noinline)) void fn_0047f29d(X86 *RECOMP_CTX c) {
    {   /* 0047f29d CMP ESI,EAX */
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
    if (c->eflags_zf) { c->eip = 0x47f29fu; recomp_jump(c, 0x47f2a6u); return; }  /* 0047f29f JE 0x47f2a6 */
    c->eip = 0x47f29fu; recomp_jump(c, 0x47f2a1u); return;
}
__attribute__((noinline)) void fn_0047f2a1(X86 *RECOMP_CTX c) {
    c->r[5] = 0x1u;  /* 0047f2a1 MOV EBP,0x1 */
    c->eip = 0x47f2a1u; recomp_jump(c, 0x47f2a6u); return;
}
__attribute__((noinline)) void fn_0047f2a6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0047f2a6 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0047f2a9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f2ab PUSH 0xaafd30 */
        uint32_t v_ = 0xaafd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f2b0 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f2b5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f2b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f2b8 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47f2bdu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47f2b8u; recomp_jump(c, 0x47f2bdu); return;
}
__attribute__((noinline)) void fn_0047f2bd(X86 *RECOMP_CTX c) {
    {   /* 0047f2bd ADD ESP,0x14 */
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
    {   /* 0047f2c0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f2c2u; recomp_jump(c, 0x47f2ceu); return; }  /* 0047f2c2 JE 0x47f2ce */
    c->eip = 0x47f2c2u; recomp_jump(c, 0x47f2c4u); return;
}
__attribute__((noinline)) void fn_0047f2c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0047f2c4 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0047f2c7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f2c9u; recomp_jump(c, 0x47f2ceu); return; }  /* 0047f2c9 JE 0x47f2ce */
    c->eip = 0x47f2c9u; recomp_jump(c, 0x47f2cbu); return;
}
__attribute__((noinline)) void fn_0047f2cb(X86 *RECOMP_CTX c) {
    {   /* 0047f2cb OR EBP,0x2 */
        uint32_t r_ = (c->r[5] | 0x2u) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47f2cbu; recomp_jump(c, 0x47f2ceu); return;
}
__attribute__((noinline)) void fn_0047f2ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0047f2ce MOV EAX,dword ptr [EDI] */
    {   /* 0047f2d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f2d2u; recomp_jump(c, 0x47f2f3u); return; }  /* 0047f2d2 JE 0x47f2f3 */
    c->eip = 0x47f2d2u; recomp_jump(c, 0x47f2d4u); return;
}
__attribute__((noinline)) void fn_0047f2d4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0047f2d4 MOV ESI,dword ptr [EAX] */
    {   /* 0047f2d6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f2d8u; recomp_jump(c, 0x47f2f3u); return; }  /* 0047f2d8 JE 0x47f2f3 */
    c->eip = 0x47f2d8u; recomp_jump(c, 0x47f2dau); return;
}
__attribute__((noinline)) void fn_0047f2da(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047f2da MOV ECX,ESI */
    {   /* 0047f2dc CALL 0x41d3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f2e1u);
        recomp_call(c, 0x41d3f0u);
    }
    c->eip = 0x47f2dcu; recomp_jump(c, 0x47f2e1u); return;
}
__attribute__((noinline)) void fn_0047f2e1(X86 *RECOMP_CTX c) {
    {   /* 0047f2e1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f2e3u; recomp_jump(c, 0x47f2f3u); return; }  /* 0047f2e3 JE 0x47f2f3 */
    c->eip = 0x47f2e3u; recomp_jump(c, 0x47f2e5u); return;
}
__attribute__((noinline)) void fn_0047f2e5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047f2e5 MOV ECX,ESI */
    {   /* 0047f2e7 CALL 0x41d3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f2ecu);
        recomp_call(c, 0x41d3f0u);
    }
    c->eip = 0x47f2e7u; recomp_jump(c, 0x47f2ecu); return;
}
__attribute__((noinline)) void fn_0047f2ec(X86 *RECOMP_CTX c) {
    {   /* 0047f2ec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f2eeu; recomp_jump(c, 0x47f2f3u); return; }  /* 0047f2ee JE 0x47f2f3 */
    c->eip = 0x47f2eeu; recomp_jump(c, 0x47f2f0u); return;
}
__attribute__((noinline)) void fn_0047f2f0(X86 *RECOMP_CTX c) {
    {   /* 0047f2f0 OR EBP,0x4 */
        uint32_t r_ = (c->r[5] | 0x4u) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47f2f0u; recomp_jump(c, 0x47f2f3u); return;
}
__attribute__((noinline)) void fn_0047f2f3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0047f2f3 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0047f2f6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f2f8 PUSH 0xab22e8 */
        uint32_t v_ = 0xab22e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f2fd PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f302 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f304 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f305 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x47f30au);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x47f305u; recomp_jump(c, 0x47f30au); return;
}
__attribute__((noinline)) void fn_0047f30a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0047f30a MOV EBX,EAX */
    {   /* 0047f30c ADD ESP,0x14 */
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
    {   /* 0047f30f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f311u; recomp_jump(c, 0x47f37cu); return; }  /* 0047f311 JE 0x47f37c */
    c->eip = 0x47f311u; recomp_jump(c, 0x47f313u); return;
}
__attribute__((noinline)) void fn_0047f313(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0047f313 MOV EAX,dword ptr [EDI] */
    {   /* 0047f315 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f317u; recomp_jump(c, 0x47f34fu); return; }  /* 0047f317 JE 0x47f34f */
    c->eip = 0x47f317u; recomp_jump(c, 0x47f319u); return;
}
__attribute__((noinline)) void fn_0047f319(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0047f319 MOV ESI,dword ptr [EAX] */
    {   /* 0047f31b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f31du; recomp_jump(c, 0x47f34fu); return; }  /* 0047f31d JE 0x47f34f */
    c->eip = 0x47f31du; recomp_jump(c, 0x47f31fu); return;
}
__attribute__((noinline)) void fn_0047f31f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047f31f MOV ECX,ESI */
    {   /* 0047f321 CALL 0x41d310 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f326u);
        recomp_call(c, 0x41d310u);
    }
    c->eip = 0x47f321u; recomp_jump(c, 0x47f326u); return;
}
__attribute__((noinline)) void fn_0047f326(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0047f326 FLD float ptr [0x9f0cd8] */
    {   /* 0047f32c FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047f32e FNSTSW AX */
    {   /* 0047f330 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x47f333u; recomp_jump(c, 0x47f33eu); return; }  /* 0047f333 JNP 0x47f33e */
    c->eip = 0x47f333u; recomp_jump(c, 0x47f335u); return;
}
__attribute__((noinline)) void fn_0047f335(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047f335 MOV ECX,ESI */
    {   /* 0047f337 CALL 0x41d310 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f33cu);
        recomp_call(c, 0x41d310u);
    }
    c->eip = 0x47f337u; recomp_jump(c, 0x47f33cu); return;
}
__attribute__((noinline)) void fn_0047f33c(X86 *RECOMP_CTX c) {
    c->eip = 0x47f33cu; recomp_jump(c, 0x47f368u); return;  /* 0047f33c JMP 0x47f368 */
}
__attribute__((noinline)) void fn_0047f33e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0047f33e MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0047f340 MOV ECX,EBX */
    {   /* 0047f342 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x47f345u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47f342u; recomp_jump(c, 0x47f345u); return;
}
__attribute__((noinline)) void fn_0047f345(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0047f345 MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0047f349 FILD dword ptr [ESP + 0x10] */
    c->eip = 0x47f34du; recomp_jump(c, 0x47f35eu); return;  /* 0047f34d JMP 0x47f35e */
}
__attribute__((noinline)) void fn_0047f34f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0047f34f MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0047f351 MOV ECX,EBX */
    {   /* 0047f353 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x47f356u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47f353u; recomp_jump(c, 0x47f356u); return;
}
__attribute__((noinline)) void fn_0047f356(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0047f356 MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0047f35a FILD dword ptr [ESP + 0x10] */
    c->eip = 0x47f35au; recomp_jump(c, 0x47f35eu); return;
}
__attribute__((noinline)) void fn_0047f35e(X86 *RECOMP_CTX c) {
    {   /* 0047f35e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x47f360u; recomp_jump(c, 0x47f368u); return; }  /* 0047f360 JGE 0x47f368 */
    c->eip = 0x47f360u; recomp_jump(c, 0x47f362u); return;
}
__attribute__((noinline)) void fn_0047f362(X86 *RECOMP_CTX c) {
    {   /* 0047f362 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x47f362u; recomp_jump(c, 0x47f368u); return;
}
__attribute__((noinline)) void fn_0047f368(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0047f368 FLD float ptr [0xa60f94] */
    fxch(c, 1);  /* 0047f36e FXCH ST0,ST1 */
    {   /* 0047f370 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0047f372 FNSTSW AX */
    {   /* 0047f374 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x47f377u; recomp_jump(c, 0x47f37cu); return; }  /* 0047f377 JP 0x47f37c */
    c->eip = 0x47f377u; recomp_jump(c, 0x47f379u); return;
}
__attribute__((noinline)) void fn_0047f379(X86 *RECOMP_CTX c) {
    {   /* 0047f379 OR EBP,0x8 */
        uint32_t r_ = (c->r[5] | 0x8u) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47f379u; recomp_jump(c, 0x47f37cu); return;
}
__attribute__((noinline)) void fn_0047f37c(X86 *RECOMP_CTX c) {
    {   /* 0047f37c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047f37d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 0047f37e MOV EAX,EBP */
    {   /* 0047f380 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047f381 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047f382 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047f383 RET */
}
__attribute__((noinline)) void fn_0047f390(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0047f390 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0047f396 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f398 PUSH 0x977e0b */
        uint32_t v_ = 0x977e0bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f39d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0047f39e MOV EAX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0047f3a2 MOV dword ptr FS:[0x0],ESP */
    {   /* 0047f3a9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047f3aa MOV ESI,ECX */
    {   /* 0047f3ac PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0047f3ae MOV dword ptr [ESI + 0x4],EAX */
    {   /* 0047f3b1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f3b6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47f3b1u; recomp_jump(c, 0x47f3b6u); return;
}
__attribute__((noinline)) void fn_0047f3b6(X86 *RECOMP_CTX c) {
    {   /* 0047f3b6 ADD ESP,0x4 */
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
    {   /* 0047f3b9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f3bbu; recomp_jump(c, 0x47f3ccu); return; }  /* 0047f3bb JE 0x47f3cc */
    c->eip = 0x47f3bbu; recomp_jump(c, 0x47f3bdu); return;
}
__attribute__((noinline)) void fn_0047f3bd(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0047f3bd MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0047f3c3 MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x47f3cau; recomp_jump(c, 0x47f3ceu); return;  /* 0047f3ca JMP 0x47f3ce */
}
__attribute__((noinline)) void fn_0047f3cc(X86 *RECOMP_CTX c) {
    {   /* 0047f3cc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47f3ccu; recomp_jump(c, 0x47f3ceu); return;
}
__attribute__((noinline)) void fn_0047f3ce(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0047f3ce MOV dword ptr [ESI],EAX */
    c->r[0] = rd32(0xad8588u);  /* 0047f3d0 MOV EAX,dword ptr [0xad8588] */
    {   /* 0047f3d5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f3d7u; recomp_jump(c, 0x47f412u); return; }  /* 0047f3d7 JNE 0x47f412 */
    c->eip = 0x47f3d7u; recomp_jump(c, 0x47f3d9u); return;
}
__attribute__((noinline)) void fn_0047f3d9(X86 *RECOMP_CTX c) {
    {   /* 0047f3d9 PUSH 0x58 */
        uint32_t v_ = 0x58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f3db CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f3e0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47f3dbu; recomp_jump(c, 0x47f3e0u); return;
}
__attribute__((noinline)) void fn_0047f3e0(X86 *RECOMP_CTX c) {
    {   /* 0047f3e0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0047f3e3 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0047f3e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0047f3e9 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x47f3f1u; recomp_jump(c, 0x47f3fcu); return; }  /* 0047f3f1 JE 0x47f3fc */
    c->eip = 0x47f3f1u; recomp_jump(c, 0x47f3f3u); return;
}
__attribute__((noinline)) void fn_0047f3f3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0047f3f3 MOV ECX,EAX */
    {   /* 0047f3f5 CALL 0x4d4320 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f3fau);
        recomp_call(c, 0x4d4320u);
    }
    c->eip = 0x47f3f5u; recomp_jump(c, 0x47f3fau); return;
}
__attribute__((noinline)) void fn_0047f3fa(X86 *RECOMP_CTX c) {
    c->eip = 0x47f3fau; recomp_jump(c, 0x47f3feu); return;  /* 0047f3fa JMP 0x47f3fe */
}
__attribute__((noinline)) void fn_0047f3fc(X86 *RECOMP_CTX c) {
    {   /* 0047f3fc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47f3fcu; recomp_jump(c, 0x47f3feu); return;
}
__attribute__((noinline)) void fn_0047f3fe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0047f3fe MOV ECX,EAX */
    wr32((c->r[4] + 0xcu), (uint32_t)(0xffffffffu));  /* 0047f400 MOV dword ptr [ESP + 0xc],0xffffffff */
    wr32(0xad8588u, (uint32_t)(c->r[0]));  /* 0047f408 MOV dword ptr [0xad8588],EAX */
    {   /* 0047f40d CALL 0x4659d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f412u);
        recomp_call(c, 0x4659d0u);
    }
    c->eip = 0x47f40du; recomp_jump(c, 0x47f412u); return;
}
__attribute__((noinline)) void fn_0047f412(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0047f412 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = 0xbf800000u;  /* 0047f416 MOV EAX,0xbf800000 */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0047f41b MOV dword ptr [ESI + 0x8],EAX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0047f41e MOV dword ptr [ESI + 0xc],EAX */
    c->r[0] = c->r[6];  /* 0047f421 MOV EAX,ESI */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047f423 MOV dword ptr FS:[0x0],ECX */
    {   /* 0047f42a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047f42b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047f42e RET 0x4 */
}
__attribute__((noinline)) void fn_0047f440(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0047f440 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0047f446 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f448 PUSH 0x977e0b */
        uint32_t v_ = 0x977e0bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f44d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0047f44e MOV dword ptr FS:[0x0],ESP */
    {   /* 0047f455 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0047f456 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0047f45a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x44u);  /* 0047f45b LEA EDI,dword ptr [ESI + 0x44] */
    c->r[1] = c->r[7];  /* 0047f45e MOV ECX,EDI */
    {   /* 0047f460 CALL 0x41d1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f465u);
        recomp_call(c, 0x41d1f0u);
    }
    c->eip = 0x47f460u; recomp_jump(c, 0x47f465u); return;
}
__attribute__((noinline)) void fn_0047f465(X86 *RECOMP_CTX c) {
    {   /* 0047f465 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f467u; recomp_jump(c, 0x47f4a3u); return; }  /* 0047f467 JNE 0x47f4a3 */
    c->eip = 0x47f467u; recomp_jump(c, 0x47f469u); return;
}
__attribute__((noinline)) void fn_0047f469(X86 *RECOMP_CTX c) {
    {   /* 0047f469 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f46b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f470u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47f46bu; recomp_jump(c, 0x47f470u); return;
}
__attribute__((noinline)) void fn_0047f470(X86 *RECOMP_CTX c) {
    {   /* 0047f470 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0047f473 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0047f477 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0047f479 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x47f481u; recomp_jump(c, 0x47f48fu); return; }  /* 0047f481 JE 0x47f48f */
    c->eip = 0x47f481u; recomp_jump(c, 0x47f483u); return;
}
__attribute__((noinline)) void fn_0047f483(X86 *RECOMP_CTX c) {
    {   /* 0047f483 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0047f484 MOV ECX,EAX */
    {   /* 0047f486 CALL 0x47f390 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f48bu);
        recomp_call(c, 0x47f390u);
    }
    c->eip = 0x47f486u; recomp_jump(c, 0x47f48bu); return;
}
__attribute__((noinline)) void fn_0047f48b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0047f48b MOV ESI,EAX */
    c->eip = 0x47f48du; recomp_jump(c, 0x47f491u); return;  /* 0047f48d JMP 0x47f491 */
}
__attribute__((noinline)) void fn_0047f48f(X86 *RECOMP_CTX c) {
    {   /* 0047f48f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47f48fu; recomp_jump(c, 0x47f491u); return;
}
__attribute__((noinline)) void fn_0047f491(X86 *RECOMP_CTX c) {
    {   /* 0047f491 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047f492 MOV ECX,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0047f494 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0047f49c CALL 0x41d6a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f4a1u);
        recomp_call(c, 0x41d6a0u);
    }
    c->eip = 0x47f49cu; recomp_jump(c, 0x47f4a1u); return;
}
__attribute__((noinline)) void fn_0047f4a1(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0047f4a1 MOV EAX,ESI */
    c->eip = 0x47f4a1u; recomp_jump(c, 0x47f4a3u); return;
}
__attribute__((noinline)) void fn_0047f4a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0047f4a3 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0047f4a7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047f4a8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0047f4af POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047f4b0 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047f4b3 RET */
}
__attribute__((noinline)) void fn_0047f4c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0047f4c0 MOV EAX,dword ptr [ECX] */
    {   /* 0047f4c2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047f4c4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f4c5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0047f4c6 MOV DL,0x1 */
    if (c->eflags_zf) { c->eip = 0x47f4c8u; recomp_jump(c, 0x47f4eau); return; }  /* 0047f4c8 JE 0x47f4ea */
    c->eip = 0x47f4c8u; recomp_jump(c, 0x47f4cau); return;
}
__attribute__((noinline)) void fn_0047f4ca(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0047f4ca MOV ESI,dword ptr [ESP + 0xc] */
    c->r[7] = c->r[7];  /* 0047f4ce MOV EDI,EDI */
    c->eip = 0x47f4ceu; recomp_jump(c, 0x47f4d0u); return;
}
__attribute__((noinline)) void fn_0047f4d0(X86 *RECOMP_CTX c) {
    {   /* 0047f4d0 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f4d2u; recomp_jump(c, 0x47f4f1u); return; }  /* 0047f4d2 JE 0x47f4f1 */
    c->eip = 0x47f4d2u; recomp_jump(c, 0x47f4d4u); return;
}
__attribute__((noinline)) void fn_0047f4d4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0047f4d4 MOV ECX,dword ptr [EAX] */
    {   /* 0047f4d6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f4d8u; recomp_jump(c, 0x47f4e3u); return; }  /* 0047f4d8 JE 0x47f4e3 */
    c->eip = 0x47f4d8u; recomp_jump(c, 0x47f4dau); return;
}
__attribute__((noinline)) void fn_0047f4da(X86 *RECOMP_CTX c) {
    {   /* 0047f4da CMP dword ptr [ECX + 0x8],ESI */
        uint32_t ad_ = (c->r[1] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x47f4ddu; recomp_jump(c, 0x47f4e3u); return; }  /* 0047f4dd JNE 0x47f4e3 */
    c->eip = 0x47f4ddu; recomp_jump(c, 0x47f4dfu); return;
}
__attribute__((noinline)) void fn_0047f4df(X86 *RECOMP_CTX c) {
    {   /* 0047f4df XOR DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] ^ (uint8_t)c->r[2]) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47f4e1u; recomp_jump(c, 0x47f4e6u); return;  /* 0047f4e1 JMP 0x47f4e6 */
}
__attribute__((noinline)) void fn_0047f4e3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0047f4e3 MOV EAX,dword ptr [EAX + 0x4] */
    c->eip = 0x47f4e3u; recomp_jump(c, 0x47f4e6u); return;
}
__attribute__((noinline)) void fn_0047f4e6(X86 *RECOMP_CTX c) {
    {   /* 0047f4e6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f4e8u; recomp_jump(c, 0x47f4d0u); return; }  /* 0047f4e8 JNE 0x47f4d0 */
    c->eip = 0x47f4e8u; recomp_jump(c, 0x47f4eau); return;
}
__attribute__((noinline)) void fn_0047f4ea(X86 *RECOMP_CTX c) {
    {   /* 0047f4ea POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047f4eb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047f4ed POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047f4ee RET 0xc */
}
__attribute__((noinline)) void fn_0047f4f1(X86 *RECOMP_CTX c) {
    {   /* 0047f4f1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f4f3u; recomp_jump(c, 0x47f4eau); return; }  /* 0047f4f3 JE 0x47f4ea */
    c->eip = 0x47f4f3u; recomp_jump(c, 0x47f4f5u); return;
}
__attribute__((noinline)) void fn_0047f4f5(X86 *RECOMP_CTX c) {
    {   /* 0047f4f5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(c->r[0]);  /* 0047f4f6 MOV EBX,dword ptr [EAX] */
    {   /* 0047f4f8 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047f4fa PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x47f4fbu; recomp_jump(c, 0x47f53du); return; }  /* 0047f4fb JE 0x47f53d */
    c->eip = 0x47f4fbu; recomp_jump(c, 0x47f4fdu); return;
}
__attribute__((noinline)) void fn_0047f4fd(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 0047f4fd MOV EBP,dword ptr [ESP + 0x1c] */
    {   /* 0047f501 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f503u; recomp_jump(c, 0x47f53du); return; }  /* 0047f503 JE 0x47f53d */
    c->eip = 0x47f503u; recomp_jump(c, 0x47f505u); return;
}
__attribute__((noinline)) void fn_0047f505(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[3]);  /* 0047f505 MOV ESI,dword ptr [EBX] */
    {   /* 0047f507 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f509u; recomp_jump(c, 0x47f534u); return; }  /* 0047f509 JE 0x47f534 */
    c->eip = 0x47f509u; recomp_jump(c, 0x47f50bu); return;
}
__attribute__((noinline)) void fn_0047f50b(X86 *RECOMP_CTX c) {
    c->eip = 0x47f50bu; recomp_jump(c, 0x47f510u); return;  /* 0047f50b JMP 0x47f510 */
}
__attribute__((noinline)) void fn_0047f510(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0047f510 MOV EDI,dword ptr [ESI] */
    {   /* 0047f512 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f514u; recomp_jump(c, 0x47f52du); return; }  /* 0047f514 JE 0x47f52d */
    c->eip = 0x47f514u; recomp_jump(c, 0x47f516u); return;
}
__attribute__((noinline)) void fn_0047f516(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047f516 MOV ECX,EDI */
    {   /* 0047f518 CALL 0x41e360 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f51du);
        recomp_call(c, 0x41e360u);
    }
    c->eip = 0x47f518u; recomp_jump(c, 0x47f51du); return;
}
__attribute__((noinline)) void fn_0047f51d(X86 *RECOMP_CTX c) {
    {   /* 0047f51d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f51fu; recomp_jump(c, 0x47f52du); return; }  /* 0047f51f JE 0x47f52d */
    c->eip = 0x47f51fu; recomp_jump(c, 0x47f521u); return;
}
__attribute__((noinline)) void fn_0047f521(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047f521 MOV ECX,EDI */
    {   /* 0047f523 CALL 0x41e360 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f528u);
        recomp_call(c, 0x41e360u);
    }
    c->eip = 0x47f523u; recomp_jump(c, 0x47f528u); return;
}
__attribute__((noinline)) void fn_0047f528(X86 *RECOMP_CTX c) {
    {   /* 0047f528 CMP dword ptr [EAX + 0xc],EBP */
        uint32_t ad_ = (c->r[0] + 0xcu);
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
    if (c->eflags_zf) { c->eip = 0x47f52bu; recomp_jump(c, 0x47f53du); return; }  /* 0047f52b JE 0x47f53d */
    c->eip = 0x47f52bu; recomp_jump(c, 0x47f52du); return;
}
__attribute__((noinline)) void fn_0047f52d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047f52d MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047f530 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f532u; recomp_jump(c, 0x47f510u); return; }  /* 0047f532 JNE 0x47f510 */
    c->eip = 0x47f532u; recomp_jump(c, 0x47f534u); return;
}
__attribute__((noinline)) void fn_0047f534(X86 *RECOMP_CTX c) {
    {   /* 0047f534 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047f535 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047f536 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047f537 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047f539 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047f53a RET 0xc */
}
__attribute__((noinline)) void fn_0047f53d(X86 *RECOMP_CTX c) {
    {   /* 0047f53d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[3];  /* 0047f53e MOV EAX,EBX */
    {   /* 0047f540 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047f541 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047f542 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047f543 RET 0xc */
}
__attribute__((noinline)) void fn_0047f550(X86 *RECOMP_CTX c) {
    {   /* 0047f550 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f551 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(c->r[1]);  /* 0047f552 MOV EBP,dword ptr [ECX] */
    {   /* 0047f554 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047f556 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f557 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x47f558u; recomp_jump(c, 0x47f5c7u); return; }  /* 0047f558 JE 0x47f5c7 */
    c->eip = 0x47f558u; recomp_jump(c, 0x47f55au); return;
}
__attribute__((noinline)) void fn_0047f55a(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0047f55a MOV BL,byte ptr [ESP + 0x14] */
    c->r[7] = c->r[7];  /* 0047f55e MOV EDI,EDI */
    c->eip = 0x47f55eu; recomp_jump(c, 0x47f560u); return;
}
__attribute__((noinline)) void fn_0047f560(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[5]);  /* 0047f560 MOV EDI,dword ptr [EBP] */
    {   /* 0047f563 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f565u; recomp_jump(c, 0x47f5c7u); return; }  /* 0047f565 JE 0x47f5c7 */
    c->eip = 0x47f565u; recomp_jump(c, 0x47f567u); return;
}
__attribute__((noinline)) void fn_0047f567(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0047f567 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0047f56a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f56b CALL 0x462c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f570u);
        recomp_call(c, 0x462c50u);
    }
    c->eip = 0x47f56bu; recomp_jump(c, 0x47f570u); return;
}
__attribute__((noinline)) void fn_0047f570(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0047f570 MOV ESI,EAX */
    {   /* 0047f572 ADD ESP,0x4 */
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
    {   /* 0047f575 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f577u; recomp_jump(c, 0x47f5c0u); return; }  /* 0047f577 JE 0x47f5c0 */
    c->eip = 0x47f577u; recomp_jump(c, 0x47f579u); return;
}
__attribute__((noinline)) void fn_0047f579(X86 *RECOMP_CTX c) {
    {   /* 0047f579 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f57b PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047f57d MOV ECX,ESI */
    {   /* 0047f57f CALL 0x462bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f584u);
        recomp_call(c, 0x462bb0u);
    }
    c->eip = 0x47f57fu; recomp_jump(c, 0x47f584u); return;
}
__attribute__((noinline)) void fn_0047f584(X86 *RECOMP_CTX c) {
    {   /* 0047f584 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f586u; recomp_jump(c, 0x47f597u); return; }  /* 0047f586 JNE 0x47f597 */
    c->eip = 0x47f586u; recomp_jump(c, 0x47f588u); return;
}
__attribute__((noinline)) void fn_0047f588(X86 *RECOMP_CTX c) {
    {   /* 0047f588 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f58a PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047f58c MOV ECX,ESI */
    {   /* 0047f58e CALL 0x462bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f593u);
        recomp_call(c, 0x462bb0u);
    }
    c->eip = 0x47f58eu; recomp_jump(c, 0x47f593u); return;
}
__attribute__((noinline)) void fn_0047f593(X86 *RECOMP_CTX c) {
    {   /* 0047f593 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f595u; recomp_jump(c, 0x47f5c0u); return; }  /* 0047f595 JE 0x47f5c0 */
    c->eip = 0x47f595u; recomp_jump(c, 0x47f597u); return;
}
__attribute__((noinline)) void fn_0047f597(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0047f597 MOV ESI,dword ptr [EDI] */
    {   /* 0047f599 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f59bu; recomp_jump(c, 0x47f5c0u); return; }  /* 0047f59b JE 0x47f5c0 */
    c->eip = 0x47f59bu; recomp_jump(c, 0x47f59du); return;
}
__attribute__((noinline)) void fn_0047f59d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0047f59d LEA ECX,dword ptr [ECX] */
    c->eip = 0x47f59du; recomp_jump(c, 0x47f5a0u); return;
}
__attribute__((noinline)) void fn_0047f5a0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0047f5a0 MOV ECX,dword ptr [ESI] */
    {   /* 0047f5a2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f5a4u; recomp_jump(c, 0x47f5c0u); return; }  /* 0047f5a4 JE 0x47f5c0 */
    c->eip = 0x47f5a4u; recomp_jump(c, 0x47f5a6u); return;
}
__attribute__((noinline)) void fn_0047f5a6(X86 *RECOMP_CTX c) {
    {   /* 0047f5a6 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f5a8u; recomp_jump(c, 0x47f5aeu); return; }  /* 0047f5a8 JE 0x47f5ae */
    c->eip = 0x47f5a8u; recomp_jump(c, 0x47f5aau); return;
}
__attribute__((noinline)) void fn_0047f5aa(X86 *RECOMP_CTX c) {
    {   /* 0047f5aa PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47f5acu; recomp_jump(c, 0x47f5b0u); return;  /* 0047f5ac JMP 0x47f5b0 */
}
__attribute__((noinline)) void fn_0047f5ae(X86 *RECOMP_CTX c) {
    {   /* 0047f5ae PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47f5aeu; recomp_jump(c, 0x47f5b0u); return;
}
__attribute__((noinline)) void fn_0047f5b0(X86 *RECOMP_CTX c) {
    {   /* 0047f5b0 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f5b5u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x47f5b0u; recomp_jump(c, 0x47f5b5u); return;
}
__attribute__((noinline)) void fn_0047f5b5(X86 *RECOMP_CTX c) {
    {   /* 0047f5b5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f5b7u; recomp_jump(c, 0x47f5d0u); return; }  /* 0047f5b7 JNE 0x47f5d0 */
    c->eip = 0x47f5b7u; recomp_jump(c, 0x47f5b9u); return;
}
__attribute__((noinline)) void fn_0047f5b9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047f5b9 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0047f5bc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f5beu; recomp_jump(c, 0x47f5a0u); return; }  /* 0047f5be JNE 0x47f5a0 */
    c->eip = 0x47f5beu; recomp_jump(c, 0x47f5c0u); return;
}
__attribute__((noinline)) void fn_0047f5c0(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 0047f5c0 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 0047f5c3 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f5c5u; recomp_jump(c, 0x47f560u); return; }  /* 0047f5c5 JNE 0x47f560 */
    c->eip = 0x47f5c5u; recomp_jump(c, 0x47f5c7u); return;
}
__attribute__((noinline)) void fn_0047f5c7(X86 *RECOMP_CTX c) {
    {   /* 0047f5c7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047f5c8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047f5c9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047f5ca XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047f5cc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047f5cd RET 0x4 */
}
__attribute__((noinline)) void fn_0047f5d0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0047f5d0 MOV EAX,EDI */
    {   /* 0047f5d2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047f5d3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047f5d4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0047f5d5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047f5d6 RET 0x4 */
}
__attribute__((noinline)) void fn_0047f5e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0047f5e0 MOV EAX,dword ptr [ECX] */
    {   /* 0047f5e2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047f5e4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f5e5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f5e6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0047f5e7 MOV DL,0x1 */
    if (c->eflags_zf) { c->eip = 0x47f5e9u; recomp_jump(c, 0x47f60au); return; }  /* 0047f5e9 JE 0x47f60a */
    c->eip = 0x47f5e9u; recomp_jump(c, 0x47f5ebu); return;
}
__attribute__((noinline)) void fn_0047f5eb(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0047f5eb MOV ESI,dword ptr [ESP + 0x10] */
    ;  /* 0047f5ef NOP */
    c->eip = 0x47f5efu; recomp_jump(c, 0x47f5f0u); return;
}
__attribute__((noinline)) void fn_0047f5f0(X86 *RECOMP_CTX c) {
    {   /* 0047f5f0 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f5f2u; recomp_jump(c, 0x47f612u); return; }  /* 0047f5f2 JE 0x47f612 */
    c->eip = 0x47f5f2u; recomp_jump(c, 0x47f5f4u); return;
}
__attribute__((noinline)) void fn_0047f5f4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0047f5f4 MOV ECX,dword ptr [EAX] */
    {   /* 0047f5f6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f5f8u; recomp_jump(c, 0x47f603u); return; }  /* 0047f5f8 JE 0x47f603 */
    c->eip = 0x47f5f8u; recomp_jump(c, 0x47f5fau); return;
}
__attribute__((noinline)) void fn_0047f5fa(X86 *RECOMP_CTX c) {
    {   /* 0047f5fa CMP dword ptr [ECX + 0x8],ESI */
        uint32_t ad_ = (c->r[1] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x47f5fdu; recomp_jump(c, 0x47f603u); return; }  /* 0047f5fd JNE 0x47f603 */
    c->eip = 0x47f5fdu; recomp_jump(c, 0x47f5ffu); return;
}
__attribute__((noinline)) void fn_0047f5ff(X86 *RECOMP_CTX c) {
    {   /* 0047f5ff XOR DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] ^ (uint8_t)c->r[2]) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47f601u; recomp_jump(c, 0x47f606u); return;  /* 0047f601 JMP 0x47f606 */
}
__attribute__((noinline)) void fn_0047f603(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0047f603 MOV EAX,dword ptr [EAX + 0x4] */
    c->eip = 0x47f603u; recomp_jump(c, 0x47f606u); return;
}
__attribute__((noinline)) void fn_0047f606(X86 *RECOMP_CTX c) {
    {   /* 0047f606 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f608u; recomp_jump(c, 0x47f5f0u); return; }  /* 0047f608 JNE 0x47f5f0 */
    c->eip = 0x47f608u; recomp_jump(c, 0x47f60au); return;
}
__attribute__((noinline)) void fn_0047f60a(X86 *RECOMP_CTX c) {
    {   /* 0047f60a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047f60b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047f60c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047f60e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0047f60f RET 0x8 */
}
__attribute__((noinline)) void fn_0047f612(X86 *RECOMP_CTX c) {
    {   /* 0047f612 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f614u; recomp_jump(c, 0x47f60au); return; }  /* 0047f614 JE 0x47f60a */
    c->eip = 0x47f614u; recomp_jump(c, 0x47f616u); return;
}
__attribute__((noinline)) void fn_0047f616(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0047f616 MOV EAX,dword ptr [EAX] */
    {   /* 0047f618 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f61au; recomp_jump(c, 0x47f60au); return; }  /* 0047f61a JE 0x47f60a */
    c->eip = 0x47f61au; recomp_jump(c, 0x47f61cu); return;
}
__attribute__((noinline)) void fn_0047f61c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 0047f61c MOV EDI,dword ptr [EAX] */
    {   /* 0047f61e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f620u; recomp_jump(c, 0x47f60au); return; }  /* 0047f620 JE 0x47f60a */
    c->eip = 0x47f620u; recomp_jump(c, 0x47f622u); return;
}
__attribute__((noinline)) void fn_0047f622(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0047f622 MOV BL,byte ptr [ESP + 0x14] */
    c->eip = 0x47f622u; recomp_jump(c, 0x47f626u); return;
}
__attribute__((noinline)) void fn_0047f626(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0047f626 MOV ESI,dword ptr [EDI] */
    {   /* 0047f628 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f62au; recomp_jump(c, 0x47f60au); return; }  /* 0047f62a JE 0x47f60a */
    c->eip = 0x47f62au; recomp_jump(c, 0x47f62cu); return;
}
__attribute__((noinline)) void fn_0047f62c(X86 *RECOMP_CTX c) {
    {   /* 0047f62c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047f62e MOV ECX,ESI */
    {   /* 0047f630 CALL 0x41d4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f635u);
        recomp_call(c, 0x41d4a0u);
    }
    c->eip = 0x47f630u; recomp_jump(c, 0x47f635u); return;
}
__attribute__((noinline)) void fn_0047f635(X86 *RECOMP_CTX c) {
    {   /* 0047f635 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f637u; recomp_jump(c, 0x47f662u); return; }  /* 0047f637 JNE 0x47f662 */
    c->eip = 0x47f637u; recomp_jump(c, 0x47f639u); return;
}
__attribute__((noinline)) void fn_0047f639(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047f639 MOV ECX,ESI */
    {   /* 0047f63b CALL 0x41d4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f640u);
        recomp_call(c, 0x41d4d0u);
    }
    c->eip = 0x47f63bu; recomp_jump(c, 0x47f640u); return;
}
__attribute__((noinline)) void fn_0047f640(X86 *RECOMP_CTX c) {
    {   /* 0047f640 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f642u; recomp_jump(c, 0x47f648u); return; }  /* 0047f642 JE 0x47f648 */
    c->eip = 0x47f642u; recomp_jump(c, 0x47f644u); return;
}
__attribute__((noinline)) void fn_0047f644(X86 *RECOMP_CTX c) {
    {   /* 0047f644 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f646u; recomp_jump(c, 0x47f657u); return; }  /* 0047f646 JNE 0x47f657 */
    c->eip = 0x47f646u; recomp_jump(c, 0x47f648u); return;
}
__attribute__((noinline)) void fn_0047f648(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0047f648 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0047f64b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f64du; recomp_jump(c, 0x47f626u); return; }  /* 0047f64d JNE 0x47f626 */
    c->eip = 0x47f64du; recomp_jump(c, 0x47f64fu); return;
}
__attribute__((noinline)) void fn_0047f64f(X86 *RECOMP_CTX c) {
    {   /* 0047f64f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047f650 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047f651 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047f653 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0047f654 RET 0x8 */
}
__attribute__((noinline)) void fn_0047f657(X86 *RECOMP_CTX c) {
    {   /* 0047f657 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f659 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047f65b MOV ECX,ESI */
    {   /* 0047f65d CALL 0x41dc00 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f662u);
        recomp_call(c, 0x41dc00u);
    }
    c->eip = 0x47f65du; recomp_jump(c, 0x47f662u); return;
}
__attribute__((noinline)) void fn_0047f662(X86 *RECOMP_CTX c) {
    {   /* 0047f662 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0047f663 MOV EAX,ESI */
    {   /* 0047f665 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047f666 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0047f667 RET 0x8 */
}
__attribute__((noinline)) void fn_0047f670(X86 *RECOMP_CTX c) {
    {   /* 0047f670 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(c->r[1]);  /* 0047f671 MOV EBX,dword ptr [ECX] */
    {   /* 0047f673 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f675u; recomp_jump(c, 0x47f787u); return; }  /* 0047f675 JE 0x47f787 */
    c->eip = 0x47f675u; recomp_jump(c, 0x47f67bu); return;
}
__attribute__((noinline)) void fn_0047f67b(X86 *RECOMP_CTX c) {
    {   /* 0047f67b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f67c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f67d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[7];  /* 0047f67e MOV EDI,EDI */
    c->eip = 0x47f67eu; recomp_jump(c, 0x47f680u); return;
}
__attribute__((noinline)) void fn_0047f680(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[3]);  /* 0047f680 MOV EBP,dword ptr [EBX] */
    {   /* 0047f682 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f684u; recomp_jump(c, 0x47f779u); return; }  /* 0047f684 JE 0x47f779 */
    c->eip = 0x47f684u; recomp_jump(c, 0x47f68au); return;
}
__attribute__((noinline)) void fn_0047f68a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[5]);  /* 0047f68a MOV ESI,dword ptr [EBP] */
    {   /* 0047f68d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f68fu; recomp_jump(c, 0x47f70fu); return; }  /* 0047f68f JE 0x47f70f */
    c->eip = 0x47f68fu; recomp_jump(c, 0x47f695u); return;
}
__attribute__((noinline)) void fn_0047f695(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0047f695 MOV EDI,dword ptr [ESI] */
    {   /* 0047f697 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f699u; recomp_jump(c, 0x47f708u); return; }  /* 0047f699 JE 0x47f708 */
    c->eip = 0x47f699u; recomp_jump(c, 0x47f69bu); return;
}
__attribute__((noinline)) void fn_0047f69b(X86 *RECOMP_CTX c) {
    {   /* 0047f69b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047f69d MOV ECX,EDI */
    {   /* 0047f69f CALL 0x41d4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f6a4u);
        recomp_call(c, 0x41d4a0u);
    }
    c->eip = 0x47f69fu; recomp_jump(c, 0x47f6a4u); return;
}
__attribute__((noinline)) void fn_0047f6a4(X86 *RECOMP_CTX c) {
    {   /* 0047f6a4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f6a6u; recomp_jump(c, 0x47f708u); return; }  /* 0047f6a6 JE 0x47f708 */
    c->eip = 0x47f6a6u; recomp_jump(c, 0x47f6a8u); return;
}
__attribute__((noinline)) void fn_0047f6a8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0047f6a8 MOV AL,byte ptr [ESP + 0x14] */
    {   /* 0047f6ac TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f6aeu; recomp_jump(c, 0x47f6bbu); return; }  /* 0047f6ae JE 0x47f6bb */
    c->eip = 0x47f6aeu; recomp_jump(c, 0x47f6b0u); return;
}
__attribute__((noinline)) void fn_0047f6b0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047f6b0 MOV ECX,EDI */
    {   /* 0047f6b2 CALL 0x41d4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f6b7u);
        recomp_call(c, 0x41d4d0u);
    }
    c->eip = 0x47f6b2u; recomp_jump(c, 0x47f6b7u); return;
}
__attribute__((noinline)) void fn_0047f6b7(X86 *RECOMP_CTX c) {
    {   /* 0047f6b7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f6b9u; recomp_jump(c, 0x47f708u); return; }  /* 0047f6b9 JNE 0x47f708 */
    c->eip = 0x47f6b9u; recomp_jump(c, 0x47f6bbu); return;
}
__attribute__((noinline)) void fn_0047f6bb(X86 *RECOMP_CTX c) {
    {   /* 0047f6bb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047f6bd MOV ECX,EDI */
    {   /* 0047f6bf CALL 0x41e070 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f6c4u);
        recomp_call(c, 0x41e070u);
    }
    c->eip = 0x47f6bfu; recomp_jump(c, 0x47f6c4u); return;
}
__attribute__((noinline)) void fn_0047f6c4(X86 *RECOMP_CTX c) {
    {   /* 0047f6c4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047f6c6 MOV ECX,EDI */
    {   /* 0047f6c8 CALL 0x420790 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f6cdu);
        recomp_call(c, 0x420790u);
    }
    c->eip = 0x47f6c8u; recomp_jump(c, 0x47f6cdu); return;
}
__attribute__((noinline)) void fn_0047f6cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0047f6cd MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0047f6d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f6d2u; recomp_jump(c, 0x47f708u); return; }  /* 0047f6d2 JNE 0x47f708 */
    c->eip = 0x47f6d2u; recomp_jump(c, 0x47f6d4u); return;
}
__attribute__((noinline)) void fn_0047f6d4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0047f6d4 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0047f6d7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f6d9u; recomp_jump(c, 0x47f6f8u); return; }  /* 0047f6d9 JE 0x47f6f8 */
    c->eip = 0x47f6d9u; recomp_jump(c, 0x47f6dbu); return;
}
__attribute__((noinline)) void fn_0047f6db(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0047f6db MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0047f6de MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32(c->r[0]);  /* 0047f6e1 MOV EDX,dword ptr [EAX] */
    {   /* 0047f6e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0047f6e4 MOV dword ptr [ESI],EDX */
    {   /* 0047f6e6 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f6ebu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47f6e6u; recomp_jump(c, 0x47f6ebu); return;
}
__attribute__((noinline)) void fn_0047f6eb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0047f6eb MOV EAX,dword ptr [EDI] */
    {   /* 0047f6ed ADD ESP,0x4 */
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
    {   /* 0047f6f0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047f6f2 MOV ECX,EDI */
    {   /* 0047f6f4 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x47f6f6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47f6f4u; recomp_jump(c, 0x47f6f6u); return;
}
__attribute__((noinline)) void fn_0047f6f6(X86 *RECOMP_CTX c) {
    c->eip = 0x47f6f6u; recomp_jump(c, 0x47f70bu); return;  /* 0047f6f6 JMP 0x47f70b */
}
__attribute__((noinline)) void fn_0047f6f8(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 0047f6f8 MOV dword ptr [ESI],0x0 */
    c->r[0] = rd32(c->r[7]);  /* 0047f6fe MOV EAX,dword ptr [EDI] */
    {   /* 0047f700 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047f702 MOV ECX,EDI */
    {   /* 0047f704 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x47f706u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47f704u; recomp_jump(c, 0x47f706u); return;
}
__attribute__((noinline)) void fn_0047f706(X86 *RECOMP_CTX c) {
    c->eip = 0x47f706u; recomp_jump(c, 0x47f70bu); return;  /* 0047f706 JMP 0x47f70b */
}
__attribute__((noinline)) void fn_0047f708(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0047f708 MOV ESI,dword ptr [ESI + 0x4] */
    c->eip = 0x47f708u; recomp_jump(c, 0x47f70bu); return;
}
__attribute__((noinline)) void fn_0047f70b(X86 *RECOMP_CTX c) {
    {   /* 0047f70b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f70du; recomp_jump(c, 0x47f695u); return; }  /* 0047f70d JNE 0x47f695 */
    c->eip = 0x47f70du; recomp_jump(c, 0x47f70fu); return;
}
__attribute__((noinline)) void fn_0047f70f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0047f70f MOV EAX,dword ptr [EBP] */
    {   /* 0047f712 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f714u; recomp_jump(c, 0x47f779u); return; }  /* 0047f714 JE 0x47f779 */
    c->eip = 0x47f714u; recomp_jump(c, 0x47f716u); return;
}
__attribute__((noinline)) void fn_0047f716(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0047f716 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0047f719 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f71bu; recomp_jump(c, 0x47f779u); return; }  /* 0047f71b JNE 0x47f779 */
    c->eip = 0x47f71bu; recomp_jump(c, 0x47f71du); return;
}
__attribute__((noinline)) void fn_0047f71d(X86 *RECOMP_CTX c) {
    {   /* 0047f71d CMP dword ptr [EAX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x47f720u; recomp_jump(c, 0x47f779u); return; }  /* 0047f720 JNE 0x47f779 */
    c->eip = 0x47f720u; recomp_jump(c, 0x47f722u); return;
}
__attribute__((noinline)) void fn_0047f722(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 0047f722 MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 0047f725 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f727u; recomp_jump(c, 0x47f779u); return; }  /* 0047f727 JNE 0x47f779 */
    c->eip = 0x47f727u; recomp_jump(c, 0x47f729u); return;
}
__attribute__((noinline)) void fn_0047f729(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0047f729 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0047f72c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f72eu; recomp_jump(c, 0x47f745u); return; }  /* 0047f72e JE 0x47f745 */
    c->eip = 0x47f72eu; recomp_jump(c, 0x47f730u); return;
}
__attribute__((noinline)) void fn_0047f730(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0047f730 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[1]));  /* 0047f733 MOV dword ptr [EBX + 0x4],ECX */
    c->r[2] = rd32(c->r[0]);  /* 0047f736 MOV EDX,dword ptr [EAX] */
    {   /* 0047f738 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[3], (uint32_t)(c->r[2]));  /* 0047f739 MOV dword ptr [EBX],EDX */
    {   /* 0047f73b CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f740u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47f73bu; recomp_jump(c, 0x47f740u); return;
}
__attribute__((noinline)) void fn_0047f740(X86 *RECOMP_CTX c) {
    {   /* 0047f740 ADD ESP,0x4 */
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
    c->eip = 0x47f743u; recomp_jump(c, 0x47f74bu); return;  /* 0047f743 JMP 0x47f74b */
}
__attribute__((noinline)) void fn_0047f745(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(0x0u));  /* 0047f745 MOV dword ptr [EBX],0x0 */
    c->eip = 0x47f745u; recomp_jump(c, 0x47f74bu); return;
}
__attribute__((noinline)) void fn_0047f74b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0047f74b MOV ECX,EBP */
    {   /* 0047f74d CALL 0x47d5e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f752u);
        recomp_call(c, 0x47d5e0u);
    }
    c->eip = 0x47f74du; recomp_jump(c, 0x47f752u); return;
}
__attribute__((noinline)) void fn_0047f752(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047f752 MOV ECX,dword ptr [EBP] */
    {   /* 0047f755 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f757u; recomp_jump(c, 0x47f75eu); return; }  /* 0047f757 JE 0x47f75e */
    c->eip = 0x47f757u; recomp_jump(c, 0x47f759u); return;
}
__attribute__((noinline)) void fn_0047f759(X86 *RECOMP_CTX c) {
    {   /* 0047f759 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f75eu);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x47f759u; recomp_jump(c, 0x47f75eu); return;
}
__attribute__((noinline)) void fn_0047f75e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0047f75e MOV EAX,dword ptr [EBP] */
    {   /* 0047f761 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f762 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f767u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47f762u; recomp_jump(c, 0x47f767u); return;
}
__attribute__((noinline)) void fn_0047f767(X86 *RECOMP_CTX c) {
    {   /* 0047f767 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[5], (uint32_t)(0x0u));  /* 0047f768 MOV dword ptr [EBP],0x0 */
    {   /* 0047f76f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f774u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47f76fu; recomp_jump(c, 0x47f774u); return;
}
__attribute__((noinline)) void fn_0047f774(X86 *RECOMP_CTX c) {
    {   /* 0047f774 ADD ESP,0x8 */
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
    c->eip = 0x47f777u; recomp_jump(c, 0x47f77cu); return;  /* 0047f777 JMP 0x47f77c */
}
__attribute__((noinline)) void fn_0047f779(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0047f779 MOV EBX,dword ptr [EBX + 0x4] */
    c->eip = 0x47f779u; recomp_jump(c, 0x47f77cu); return;
}
__attribute__((noinline)) void fn_0047f77c(X86 *RECOMP_CTX c) {
    {   /* 0047f77c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f77eu; recomp_jump(c, 0x47f680u); return; }  /* 0047f77e JNE 0x47f680 */
    c->eip = 0x47f77eu; recomp_jump(c, 0x47f784u); return;
}
__attribute__((noinline)) void fn_0047f784(X86 *RECOMP_CTX c) {
    {   /* 0047f784 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047f785 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0047f786 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x47f786u; recomp_jump(c, 0x47f787u); return;
}
__attribute__((noinline)) void fn_0047f787(X86 *RECOMP_CTX c) {
    {   /* 0047f787 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047f788 RET 0x4 */
}
__attribute__((noinline)) void fn_0047f790(X86 *RECOMP_CTX c) {
    {   /* 0047f790 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f792 PUSH 0x977e6d */
        uint32_t v_ = 0x977e6du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0047f797 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0047f79d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0047f79e MOV dword ptr FS:[0x0],ESP */
    {   /* 0047f7a5 SUB ESP,0xc */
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
    {   /* 0047f7a8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f7a9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f7aa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f7ab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0047f7ac MOV EDI,ECX */
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0047f7ae MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 0047f7b1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0xbf800000u;  /* 0047f7b3 MOV EAX,0xbf800000 */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0047f7b8 MOV dword ptr [ESP + 0x18],EDI */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[0]));  /* 0047f7bc MOV dword ptr [EDI + 0x8],EAX */
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[0]));  /* 0047f7bf MOV dword ptr [EDI + 0xc],EAX */
    if (c->eflags_zf) { c->eip = 0x47f7c2u; recomp_jump(c, 0x47f857u); return; }  /* 0047f7c2 JE 0x47f857 */
    c->eip = 0x47f7c2u; recomp_jump(c, 0x47f7c8u); return;
}
__attribute__((noinline)) void fn_0047f7c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0047f7c8 MOV EAX,dword ptr [ECX] */
    {   /* 0047f7ca PUSH 0x8000000 */
        uint32_t v_ = 0x8000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f7cf CALL dword ptr [EAX + 0x40] */
        uint32_t t_ = rd32((c->r[0] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x47f7d2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47f7cfu; recomp_jump(c, 0x47f7d2u); return;
}
__attribute__((noinline)) void fn_0047f7d2(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 0047f7d2 MOV EBP,dword ptr [ESP + 0x2c] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0x4u))) & 0xffu);  /* 0047f7d6 MOV AL,byte ptr [EBP + 0x4] */
    {   /* 0047f7d9 CMP AL,0x16 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x16u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f7dbu; recomp_jump(c, 0x47f7e1u); return; }  /* 0047f7db JE 0x47f7e1 */
    c->eip = 0x47f7dbu; recomp_jump(c, 0x47f7ddu); return;
}
__attribute__((noinline)) void fn_0047f7dd(X86 *RECOMP_CTX c) {
    {   /* 0047f7dd CMP AL,0x14 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x14u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f7dfu; recomp_jump(c, 0x47f85bu); return; }  /* 0047f7df JNE 0x47f85b */
    c->eip = 0x47f7dfu; recomp_jump(c, 0x47f7e1u); return;
}
__attribute__((noinline)) void fn_0047f7e1(X86 *RECOMP_CTX c) {
    {   /* 0047f7e1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f7e2 CALL 0x462c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f7e7u);
        recomp_call(c, 0x462c50u);
    }
    c->eip = 0x47f7e2u; recomp_jump(c, 0x47f7e7u); return;
}
__attribute__((noinline)) void fn_0047f7e7(X86 *RECOMP_CTX c) {
    {   /* 0047f7e7 ADD ESP,0x4 */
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
    c->r[6] = c->r[0];  /* 0047f7ea MOV ESI,EAX */
    {   /* 0047f7ec PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f7ee PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047f7f0 MOV ECX,ESI */
    {   /* 0047f7f2 CALL 0x462bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f7f7u);
        recomp_call(c, 0x462bb0u);
    }
    c->eip = 0x47f7f2u; recomp_jump(c, 0x47f7f7u); return;
}
__attribute__((noinline)) void fn_0047f7f7(X86 *RECOMP_CTX c) {
    {   /* 0047f7f7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f7f9u; recomp_jump(c, 0x47f85bu); return; }  /* 0047f7f9 JNE 0x47f85b */
    c->eip = 0x47f7f9u; recomp_jump(c, 0x47f7fbu); return;
}
__attribute__((noinline)) void fn_0047f7fb(X86 *RECOMP_CTX c) {
    {   /* 0047f7fb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f7fd PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047f7ff MOV ECX,ESI */
    {   /* 0047f801 CALL 0x462bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f806u);
        recomp_call(c, 0x462bb0u);
    }
    c->eip = 0x47f801u; recomp_jump(c, 0x47f806u); return;
}
__attribute__((noinline)) void fn_0047f806(X86 *RECOMP_CTX c) {
    {   /* 0047f806 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f808u; recomp_jump(c, 0x47f85bu); return; }  /* 0047f808 JNE 0x47f85b */
    c->eip = 0x47f808u; recomp_jump(c, 0x47f80au); return;
}
__attribute__((noinline)) void fn_0047f80a(X86 *RECOMP_CTX c) {
    {   /* 0047f80a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f80c PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047f80e MOV ECX,ESI */
    {   /* 0047f810 CALL 0x462bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f815u);
        recomp_call(c, 0x462bb0u);
    }
    c->eip = 0x47f810u; recomp_jump(c, 0x47f815u); return;
}
__attribute__((noinline)) void fn_0047f815(X86 *RECOMP_CTX c) {
    {   /* 0047f815 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f817u; recomp_jump(c, 0x47f85bu); return; }  /* 0047f817 JNE 0x47f85b */
    c->eip = 0x47f817u; recomp_jump(c, 0x47f819u); return;
}
__attribute__((noinline)) void fn_0047f819(X86 *RECOMP_CTX c) {
    {   /* 0047f819 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f81b PUSH 0xd */
        uint32_t v_ = 0xdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047f81d MOV ECX,ESI */
    {   /* 0047f81f CALL 0x462bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f824u);
        recomp_call(c, 0x462bb0u);
    }
    c->eip = 0x47f81fu; recomp_jump(c, 0x47f824u); return;
}
__attribute__((noinline)) void fn_0047f824(X86 *RECOMP_CTX c) {
    {   /* 0047f824 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f826u; recomp_jump(c, 0x47f85bu); return; }  /* 0047f826 JNE 0x47f85b */
    c->eip = 0x47f826u; recomp_jump(c, 0x47f828u); return;
}
__attribute__((noinline)) void fn_0047f828(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0047f828 MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 0047f82c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f82eu; recomp_jump(c, 0x47f848u); return; }  /* 0047f82e JE 0x47f848 */
    c->eip = 0x47f82eu; recomp_jump(c, 0x47f830u); return;
}
__attribute__((noinline)) void fn_0047f830(X86 *RECOMP_CTX c) {
    {   /* 0047f830 CALL 0x41d360 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f835u);
        recomp_call(c, 0x41d360u);
    }
    c->eip = 0x47f830u; recomp_jump(c, 0x47f835u); return;
}
__attribute__((noinline)) void fn_0047f835(X86 *RECOMP_CTX c) {
    {   /* 0047f835 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f837u; recomp_jump(c, 0x47f848u); return; }  /* 0047f837 JE 0x47f848 */
    c->eip = 0x47f837u; recomp_jump(c, 0x47f839u); return;
}
__attribute__((noinline)) void fn_0047f839(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0047f839 MOV ECX,dword ptr [EDI + 0x4] */
    c->r[2] = rd32(c->r[1]);  /* 0047f83c MOV EDX,dword ptr [ECX] */
    {   /* 0047f83e PUSH 0x20000000 */
        uint32_t v_ = 0x20000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f843 CALL dword ptr [EDX + 0x48] */
        uint32_t t_ = rd32((c->r[2] + 0x48u));
        c->r[4] -= 4; wr32(c->r[4], 0x47f846u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47f843u; recomp_jump(c, 0x47f846u); return;
}
__attribute__((noinline)) void fn_0047f846(X86 *RECOMP_CTX c) {
    c->eip = 0x47f846u; recomp_jump(c, 0x47f85bu); return;  /* 0047f846 JMP 0x47f85b */
}
__attribute__((noinline)) void fn_0047f848(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0047f848 MOV ECX,dword ptr [EDI + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0047f84b MOV EAX,dword ptr [ECX] */
    {   /* 0047f84d PUSH 0x20000000 */
        uint32_t v_ = 0x20000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f852 CALL dword ptr [EAX + 0x40] */
        uint32_t t_ = rd32((c->r[0] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x47f855u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47f852u; recomp_jump(c, 0x47f855u); return;
}
__attribute__((noinline)) void fn_0047f855(X86 *RECOMP_CTX c) {
    c->eip = 0x47f855u; recomp_jump(c, 0x47f85bu); return;  /* 0047f855 JMP 0x47f85b */
}
__attribute__((noinline)) void fn_0047f857(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 0047f857 MOV EBP,dword ptr [ESP + 0x2c] */
    c->eip = 0x47f857u; recomp_jump(c, 0x47f85bu); return;
}
__attribute__((noinline)) void fn_0047f85b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0047f85b MOV EAX,dword ptr [EDI] */
    {   /* 0047f85d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0047f85f MOV DL,0x1 */
    if (c->eflags_zf) { c->eip = 0x47f861u; recomp_jump(c, 0x47f87du); return; }  /* 0047f861 JE 0x47f87d */
    c->eip = 0x47f861u; recomp_jump(c, 0x47f863u); return;
}
__attribute__((noinline)) void fn_0047f863(X86 *RECOMP_CTX c) {
    {   /* 0047f863 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f865u; recomp_jump(c, 0x47f891u); return; }  /* 0047f865 JE 0x47f891 */
    c->eip = 0x47f865u; recomp_jump(c, 0x47f867u); return;
}
__attribute__((noinline)) void fn_0047f867(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0047f867 MOV ECX,dword ptr [EAX] */
    {   /* 0047f869 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f86bu; recomp_jump(c, 0x47f876u); return; }  /* 0047f86b JE 0x47f876 */
    c->eip = 0x47f86bu; recomp_jump(c, 0x47f86du); return;
}
__attribute__((noinline)) void fn_0047f86d(X86 *RECOMP_CTX c) {
    {   /* 0047f86d CMP dword ptr [ECX + 0x8],EBP */
        uint32_t ad_ = (c->r[1] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x47f870u; recomp_jump(c, 0x47f876u); return; }  /* 0047f870 JNE 0x47f876 */
    c->eip = 0x47f870u; recomp_jump(c, 0x47f872u); return;
}
__attribute__((noinline)) void fn_0047f872(X86 *RECOMP_CTX c) {
    {   /* 0047f872 XOR DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] ^ (uint8_t)c->r[2]) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47f874u; recomp_jump(c, 0x47f879u); return;  /* 0047f874 JMP 0x47f879 */
}
__attribute__((noinline)) void fn_0047f876(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0047f876 MOV EAX,dword ptr [EAX + 0x4] */
    c->eip = 0x47f876u; recomp_jump(c, 0x47f879u); return;
}
__attribute__((noinline)) void fn_0047f879(X86 *RECOMP_CTX c) {
    {   /* 0047f879 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f87bu; recomp_jump(c, 0x47f863u); return; }  /* 0047f87b JNE 0x47f863 */
    c->eip = 0x47f87bu; recomp_jump(c, 0x47f87du); return;
}
__attribute__((noinline)) void fn_0047f87d(X86 *RECOMP_CTX c) {
    {   /* 0047f87d XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47f87du; recomp_jump(c, 0x47f87fu); return;
}
__attribute__((noinline)) void fn_0047f87f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0047f87f MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 0047f882 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0047f884 MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x47f888u; recomp_jump(c, 0x47f899u); return; }  /* 0047f888 JE 0x47f899 */
    c->eip = 0x47f888u; recomp_jump(c, 0x47f88au); return;
}
__attribute__((noinline)) void fn_0047f88a(X86 *RECOMP_CTX c) {
    {   /* 0047f88a CALL 0x4cd4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f88fu);
        recomp_call(c, 0x4cd4d0u);
    }
    c->eip = 0x47f88au; recomp_jump(c, 0x47f88fu); return;
}
__attribute__((noinline)) void fn_0047f88f(X86 *RECOMP_CTX c) {
    c->eip = 0x47f88fu; recomp_jump(c, 0x47f89bu); return;  /* 0047f88f JMP 0x47f89b */
}
__attribute__((noinline)) void fn_0047f891(X86 *RECOMP_CTX c) {
    {   /* 0047f891 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f893u; recomp_jump(c, 0x47f87du); return; }  /* 0047f893 JE 0x47f87d */
    c->eip = 0x47f893u; recomp_jump(c, 0x47f895u); return;
}
__attribute__((noinline)) void fn_0047f895(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[0]);  /* 0047f895 MOV EBX,dword ptr [EAX] */
    c->eip = 0x47f897u; recomp_jump(c, 0x47f87fu); return;  /* 0047f897 JMP 0x47f87f */
}
__attribute__((noinline)) void fn_0047f899(X86 *RECOMP_CTX c) {
    {   /* 0047f899 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47f899u; recomp_jump(c, 0x47f89bu); return;
}
__attribute__((noinline)) void fn_0047f89b(X86 *RECOMP_CTX c) {
    {   /* 0047f89b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0047f89c MOV ECX,EAX */
    {   /* 0047f89e CALL 0x463b00 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f8a3u);
        recomp_call(c, 0x463b00u);
    }
    c->eip = 0x47f89eu; recomp_jump(c, 0x47f8a3u); return;
}
__attribute__((noinline)) void fn_0047f8a3(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0047f8a3 MOV EBP,EAX */
    {   /* 0047f8a5 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[5];  /* 0047f8a7 MOV ESI,EBP */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x47f8a9u; recomp_jump(c, 0x47f8adu); return; }  /* 0047f8a9 JGE 0x47f8ad */
    c->eip = 0x47f8a9u; recomp_jump(c, 0x47f8abu); return;
}
__attribute__((noinline)) void fn_0047f8ab(X86 *RECOMP_CTX c) {
    {   /* 0047f8ab NEG EBP */
        uint32_t b_ = c->r[5], a_ = 0u;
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
    c->eip = 0x47f8abu; recomp_jump(c, 0x47f8adu); return;
}
__attribute__((noinline)) void fn_0047f8ad(X86 *RECOMP_CTX c) {
    {   /* 0047f8ad TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f8afu; recomp_jump(c, 0x47f8b4u); return; }  /* 0047f8af JE 0x47f8b4 */
    c->eip = 0x47f8afu; recomp_jump(c, 0x47f8b1u); return;
}
__attribute__((noinline)) void fn_0047f8b1(X86 *RECOMP_CTX c) {
    {   /* 0047f8b1 ADD ESI,dword ptr [EBX + 0x4] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[3] + 0x4u));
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
    c->eip = 0x47f8b1u; recomp_jump(c, 0x47f8b4u); return;
}
__attribute__((noinline)) void fn_0047f8b4(X86 *RECOMP_CTX c) {
    {   /* 0047f8b4 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047f8b6 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f8b8u; recomp_jump(c, 0x47f8d1u); return; }  /* 0047f8b8 JE 0x47f8d1 */
    c->eip = 0x47f8b8u; recomp_jump(c, 0x47f8bau); return;
}
__attribute__((noinline)) void fn_0047f8ba(X86 *RECOMP_CTX c) {
    {   /* 0047f8ba CMP dword ptr [EBX],0x0 */
        uint32_t ad_ = c->r[3];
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
    if (c->eflags_zf) { c->eip = 0x47f8bdu; recomp_jump(c, 0x47f8d1u); return; }  /* 0047f8bd JE 0x47f8d1 */
    c->eip = 0x47f8bdu; recomp_jump(c, 0x47f8bfu); return;
}
__attribute__((noinline)) void fn_0047f8bf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0047f8bf MOV ECX,EBX */
    {   /* 0047f8c1 CALL 0x47d660 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f8c6u);
        recomp_call(c, 0x47d660u);
    }
    c->eip = 0x47f8c1u; recomp_jump(c, 0x47f8c6u); return;
}
__attribute__((noinline)) void fn_0047f8c6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0047f8c6 MOV ECX,EBX */
    c->r[7] = c->r[0];  /* 0047f8c8 MOV EDI,EAX */
    {   /* 0047f8ca CALL 0x47d610 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f8cfu);
        recomp_call(c, 0x47d610u);
    }
    c->eip = 0x47f8cau; recomp_jump(c, 0x47f8cfu); return;
}
__attribute__((noinline)) void fn_0047f8cf(X86 *RECOMP_CTX c) {
    {   /* 0047f8cf ADD EDI,EAX */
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
    c->eip = 0x47f8cfu; recomp_jump(c, 0x47f8d1u); return;
}
__attribute__((noinline)) void fn_0047f8d1(X86 *RECOMP_CTX c) {
    {   /* 0047f8d1 SUB ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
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
    {   /* 0047f8d3 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0047f8d5 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x47f8d9u; recomp_jump(c, 0x47f938u); return; }  /* 0047f8d9 JE 0x47f938 */
    c->eip = 0x47f8d9u; recomp_jump(c, 0x47f8dbu); return;
}
__attribute__((noinline)) void fn_0047f8db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0047f8db MOV EAX,dword ptr [EBX] */
    {   /* 0047f8dd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f8dfu; recomp_jump(c, 0x47f938u); return; }  /* 0047f8df JE 0x47f938 */
    c->eip = 0x47f8dfu; recomp_jump(c, 0x47f8e1u); return;
}
__attribute__((noinline)) void fn_0047f8e1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0047f8e1 MOV EAX,dword ptr [EAX] */
    {   /* 0047f8e3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f8e5u; recomp_jump(c, 0x47f8f8u); return; }  /* 0047f8e5 JE 0x47f8f8 */
    c->eip = 0x47f8e5u; recomp_jump(c, 0x47f8e7u); return;
}
__attribute__((noinline)) void fn_0047f8e7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0047f8e7 MOV ECX,EAX */
    {   /* 0047f8e9 CALL 0x41d360 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f8eeu);
        recomp_call(c, 0x41d360u);
    }
    c->eip = 0x47f8e9u; recomp_jump(c, 0x47f8eeu); return;
}
__attribute__((noinline)) void fn_0047f8ee(X86 *RECOMP_CTX c) {
    {   /* 0047f8ee TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f8f0u; recomp_jump(c, 0x47f8f8u); return; }  /* 0047f8f0 JE 0x47f8f8 */
    c->eip = 0x47f8f0u; recomp_jump(c, 0x47f8f2u); return;
}
__attribute__((noinline)) void fn_0047f8f2(X86 *RECOMP_CTX c) {
    {   /* 0047f8f2 SUB EBP,EDI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0047f8f4 MOV dword ptr [ESP + 0x14],EBP */
    c->eip = 0x47f8f4u; recomp_jump(c, 0x47f8f8u); return;
}
__attribute__((noinline)) void fn_0047f8f8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x38u));  /* 0047f8f8 MOV EDI,dword ptr [ESP + 0x38] */
    {   /* 0047f8fc TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f8feu; recomp_jump(c, 0x47f938u); return; }  /* 0047f8fe JE 0x47f938 */
    c->eip = 0x47f8feu; recomp_jump(c, 0x47f900u); return;
}
__attribute__((noinline)) void fn_0047f900(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[3]);  /* 0047f900 MOV EBP,dword ptr [EBX] */
    {   /* 0047f902 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0047f903 MOV ECX,EBP */
    {   /* 0047f905 CALL 0x468910 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f90au);
        recomp_call(c, 0x468910u);
    }
    c->eip = 0x47f905u; recomp_jump(c, 0x47f90au); return;
}
__attribute__((noinline)) void fn_0047f90a(X86 *RECOMP_CTX c) {
    {   /* 0047f90a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f90cu; recomp_jump(c, 0x47f938u); return; }  /* 0047f90c JNE 0x47f938 */
    c->eip = 0x47f90cu; recomp_jump(c, 0x47f90eu); return;
}
__attribute__((noinline)) void fn_0047f90e(X86 *RECOMP_CTX c) {
    {   /* 0047f90e TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f910u; recomp_jump(c, 0x47f930u); return; }  /* 0047f910 JE 0x47f930 */
    c->eip = 0x47f910u; recomp_jump(c, 0x47f912u); return;
}
__attribute__((noinline)) void fn_0047f912(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[5]);  /* 0047f912 MOV ESI,dword ptr [EBP] */
    {   /* 0047f915 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f917u; recomp_jump(c, 0x47f930u); return; }  /* 0047f917 JE 0x47f930 */
    c->eip = 0x47f917u; recomp_jump(c, 0x47f919u); return;
}
__attribute__((noinline)) void fn_0047f919(X86 *RECOMP_CTX c) {
    {   /* 0047f919 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047f91a MOV ECX,ESI */
    {   /* 0047f91c CALL 0x41d060 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f921u);
        recomp_call(c, 0x41d060u);
    }
    c->eip = 0x47f91cu; recomp_jump(c, 0x47f921u); return;
}
__attribute__((noinline)) void fn_0047f921(X86 *RECOMP_CTX c) {
    {   /* 0047f921 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f923u; recomp_jump(c, 0x47f9deu); return; }  /* 0047f923 JE 0x47f9de */
    c->eip = 0x47f923u; recomp_jump(c, 0x47f929u); return;
}
__attribute__((noinline)) void fn_0047f929(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 0047f929 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 0047f92c TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f92eu; recomp_jump(c, 0x47f912u); return; }  /* 0047f92e JNE 0x47f912 */
    c->eip = 0x47f92eu; recomp_jump(c, 0x47f930u); return;
}
__attribute__((noinline)) void fn_0047f930(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 0047f930 MOV dword ptr [ESP + 0x38],0x0 */
    c->eip = 0x47f930u; recomp_jump(c, 0x47f938u); return;
}
__attribute__((noinline)) void fn_0047f938(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x38u));  /* 0047f938 MOV EBP,dword ptr [ESP + 0x38] */
    {   /* 0047f93c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047f93e TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0047f940 MOV BL,0x1 */
    if (!c->eflags_zf) { c->eip = 0x47f942u; recomp_jump(c, 0x47f950u); return; }  /* 0047f942 JNE 0x47f950 */
    c->eip = 0x47f942u; recomp_jump(c, 0x47f944u); return;
}
__attribute__((noinline)) void fn_0047f944(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0047f944 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0047f948 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x47f94au; recomp_jump(c, 0x47f9e7u); return; }  /* 0047f94a JG 0x47f9e7 */
    c->eip = 0x47f94au; recomp_jump(c, 0x47f950u); return;
}
__attribute__((noinline)) void fn_0047f950(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0047f950 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0047f954 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f956u; recomp_jump(c, 0x47f9f3u); return; }  /* 0047f956 JE 0x47f9f3 */
    c->eip = 0x47f956u; recomp_jump(c, 0x47f95cu); return;
}
__attribute__((noinline)) void fn_0047f95c(X86 *RECOMP_CTX c) {
    {   /* 0047f95c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047f95e MOV ECX,EDI */
    {   /* 0047f960 CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f965u);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x47f960u; recomp_jump(c, 0x47f965u); return;
}
__attribute__((noinline)) void fn_0047f965(X86 *RECOMP_CTX c) {
    {   /* 0047f965 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f967u; recomp_jump(c, 0x480020u); return; }  /* 0047f967 JNE 0x480020 */
    c->eip = 0x47f967u; recomp_jump(c, 0x47f96du); return;
}
__attribute__((noinline)) void fn_0047f96d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0047f96d MOV EAX,dword ptr [EDI] */
    {   /* 0047f96f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0047f971 MOV dword ptr [ESP + 0x38],EAX */
    if (c->eflags_zf) { c->eip = 0x47f975u; recomp_jump(c, 0x47fab1u); return; }  /* 0047f975 JE 0x47fab1 */
    c->eip = 0x47f975u; recomp_jump(c, 0x47f97bu); return;
}
__attribute__((noinline)) void fn_0047f97b(X86 *RECOMP_CTX c) {
    c->eip = 0x47f97bu; recomp_jump(c, 0x47f980u); return;  /* 0047f97b JMP 0x47f980 */
}
__attribute__((noinline)) void fn_0047f980(X86 *RECOMP_CTX c) {
    {   /* 0047f980 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f982u; recomp_jump(c, 0x47fab1u); return; }  /* 0047f982 JE 0x47fab1 */
    c->eip = 0x47f982u; recomp_jump(c, 0x47f988u); return;
}
__attribute__((noinline)) void fn_0047f988(X86 *RECOMP_CTX c) {
    {   /* 0047f988 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32(c->r[0]);  /* 0047f98a MOV ESI,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x47f98cu; recomp_jump(c, 0x47fa94u); return; }  /* 0047f98c JE 0x47fa94 */
    c->eip = 0x47f98cu; recomp_jump(c, 0x47f992u); return;
}
__attribute__((noinline)) void fn_0047f992(X86 *RECOMP_CTX c) {
    {   /* 0047f992 CMP EBP,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x47f994u; recomp_jump(c, 0x47fa94u); return; }  /* 0047f994 JNE 0x47fa94 */
    c->eip = 0x47f994u; recomp_jump(c, 0x47f99au); return;
}
__attribute__((noinline)) void fn_0047f99a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047f99a MOV ECX,ESI */
    {   /* 0047f99c CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f9a1u);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x47f99cu; recomp_jump(c, 0x47f9a1u); return;
}
__attribute__((noinline)) void fn_0047f9a1(X86 *RECOMP_CTX c) {
    {   /* 0047f9a1 CMP AX,0x1 */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x47f9a5u; recomp_jump(c, 0x47fa73u); return; }  /* 0047f9a5 JLE 0x47fa73 */
    c->eip = 0x47f9a5u; recomp_jump(c, 0x47f9abu); return;
}
__attribute__((noinline)) void fn_0047f9ab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0047f9ab MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0047f9af CMP byte ptr [EAX + 0x4],0x22 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x22u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47f9b3u; recomp_jump(c, 0x47fa73u); return; }  /* 0047f9b3 JE 0x47fa73 */
    c->eip = 0x47f9b3u; recomp_jump(c, 0x47f9b9u); return;
}
__attribute__((noinline)) void fn_0047f9b9(X86 *RECOMP_CTX c) {
    {   /* 0047f9b9 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f9bb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f9c0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47f9bbu; recomp_jump(c, 0x47f9c0u); return;
}
__attribute__((noinline)) void fn_0047f9c0(X86 *RECOMP_CTX c) {
    {   /* 0047f9c0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0047f9c3 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0047f9c7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x1u));  /* 0047f9c9 MOV dword ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x47f9d1u; recomp_jump(c, 0x47fa3au); return; }  /* 0047f9d1 JE 0x47fa3a */
    c->eip = 0x47f9d1u; recomp_jump(c, 0x47f9d3u); return;
}
__attribute__((noinline)) void fn_0047f9d3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0047f9d3 MOV ECX,EAX */
    {   /* 0047f9d5 CALL 0x41fd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f9dau);
        recomp_call(c, 0x41fd70u);
    }
    c->eip = 0x47f9d5u; recomp_jump(c, 0x47f9dau); return;
}
__attribute__((noinline)) void fn_0047f9da(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0047f9da MOV EDI,EAX */
    c->eip = 0x47f9dcu; recomp_jump(c, 0x47fa3cu); return;  /* 0047f9dc JMP 0x47fa3c */
}
__attribute__((noinline)) void fn_0047f9de(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[6]));  /* 0047f9de MOV dword ptr [ESP + 0x38],ESI */
    c->eip = 0x47f9e2u; recomp_jump(c, 0x47f938u); return;  /* 0047f9e2 JMP 0x47f938 */
}
__attribute__((noinline)) void fn_0047f9e7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0047f9e7 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0047f9eb TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47f9edu; recomp_jump(c, 0x47fb28u); return; }  /* 0047f9ed JNE 0x47fb28 */
    c->eip = 0x47f9edu; recomp_jump(c, 0x47f9f3u); return;
}
__attribute__((noinline)) void fn_0047f9f3(X86 *RECOMP_CTX c) {
    {   /* 0047f9f3 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047f9f5 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47f9fau);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47f9f5u; recomp_jump(c, 0x47f9fau); return;
}
__attribute__((noinline)) void fn_0047f9fa(X86 *RECOMP_CTX c) {
    {   /* 0047f9fa ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0047f9fd MOV dword ptr [ESP + 0x38],EAX */
    {   /* 0047fa01 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0047fa03 MOV dword ptr [ESP + 0x24],0x0 */
    if (c->eflags_zf) { c->eip = 0x47fa0bu; recomp_jump(c, 0x47fa1du); return; }  /* 0047fa0b JE 0x47fa1d */
    c->eip = 0x47fa0bu; recomp_jump(c, 0x47fa0du); return;
}
__attribute__((noinline)) void fn_0047fa0d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0047fa0d MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0047fa11 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fa13 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0047fa14 MOV ECX,EAX */
    {   /* 0047fa16 CALL 0x47d470 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fa1bu);
        recomp_call(c, 0x47d470u);
    }
    c->eip = 0x47fa16u; recomp_jump(c, 0x47fa1bu); return;
}
__attribute__((noinline)) void fn_0047fa1b(X86 *RECOMP_CTX c) {
    c->eip = 0x47fa1bu; recomp_jump(c, 0x47fa1fu); return;  /* 0047fa1b JMP 0x47fa1f */
}
__attribute__((noinline)) void fn_0047fa1d(X86 *RECOMP_CTX c) {
    {   /* 0047fa1d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47fa1du; recomp_jump(c, 0x47fa1fu); return;
}
__attribute__((noinline)) void fn_0047fa1f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0047fa1f MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32(c->r[2]);  /* 0047fa23 MOV ECX,dword ptr [EDX] */
    {   /* 0047fa25 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 0047fa26 MOV dword ptr [ESP + 0x28],0xffffffff */
    c->r[7] = c->r[0];  /* 0047fa2e MOV EDI,EAX */
    {   /* 0047fa30 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fa35u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x47fa30u; recomp_jump(c, 0x47fa35u); return;
}
__attribute__((noinline)) void fn_0047fa35(X86 *RECOMP_CTX c) {
    c->eip = 0x47fa35u; recomp_jump(c, 0x47fb28u); return;  /* 0047fa35 JMP 0x47fb28 */
}
__attribute__((noinline)) void fn_0047fa3a(X86 *RECOMP_CTX c) {
    {   /* 0047fa3a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47fa3au; recomp_jump(c, 0x47fa3cu); return;
}
__attribute__((noinline)) void fn_0047fa3c(X86 *RECOMP_CTX c) {
    {   /* 0047fa3c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047fa3d MOV ECX,EDI */
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 0047fa3f MOV dword ptr [ESP + 0x28],0xffffffff */
    c->r[5] = c->r[7];  /* 0047fa47 MOV EBP,EDI */
    {   /* 0047fa49 CALL 0x426ce0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fa4eu);
        recomp_call(c, 0x426ce0u);
    }
    c->eip = 0x47fa49u; recomp_jump(c, 0x47fa4eu); return;
}
__attribute__((noinline)) void fn_0047fa4e(X86 *RECOMP_CTX c) {
    {   /* 0047fa4e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047fa50 MOV ECX,EDI */
    {   /* 0047fa52 CALL 0x420790 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fa57u);
        recomp_call(c, 0x420790u);
    }
    c->eip = 0x47fa52u; recomp_jump(c, 0x47fa57u); return;
}
__attribute__((noinline)) void fn_0047fa57(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047fa57 MOV ECX,ESI */
    {   /* 0047fa59 CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fa5eu);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x47fa59u; recomp_jump(c, 0x47fa5eu); return;
}
__attribute__((noinline)) void fn_0047fa5e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047fa5e MOV ECX,ESI */
    {   /* 0047fa60 DEC EAX */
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
    {   /* 0047fa61 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fa62 CALL 0x420790 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fa67u);
        recomp_call(c, 0x420790u);
    }
    c->eip = 0x47fa62u; recomp_jump(c, 0x47fa67u); return;
}
__attribute__((noinline)) void fn_0047fa67(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0047fa67 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0047fa6b MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 0047fa6f XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47fa71u; recomp_jump(c, 0x47faa9u); return;  /* 0047fa71 JMP 0x47faa9 */
}
__attribute__((noinline)) void fn_0047fa73(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0047fa73 MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 0047fa77 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fa78 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047fa7a MOV ECX,ESI */
    {   /* 0047fa7c CALL 0x41dc00 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fa81u);
        recomp_call(c, 0x41dc00u);
    }
    c->eip = 0x47fa7cu; recomp_jump(c, 0x47fa81u); return;
}
__attribute__((noinline)) void fn_0047fa81(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0047fa81 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0047fa84 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047fa85 MOV ECX,ESI */
    {   /* 0047fa87 CALL 0x420790 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fa8cu);
        recomp_call(c, 0x420790u);
    }
    c->eip = 0x47fa87u; recomp_jump(c, 0x47fa8cu); return;
}
__attribute__((noinline)) void fn_0047fa8c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0047fa8c MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 0047fa90 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47fa92u; recomp_jump(c, 0x47faa9u); return;  /* 0047fa92 JMP 0x47faa9 */
}
__attribute__((noinline)) void fn_0047fa94(X86 *RECOMP_CTX c) {
    {   /* 0047fa94 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fa96u; recomp_jump(c, 0x47faa2u); return; }  /* 0047fa96 JE 0x47faa2 */
    c->eip = 0x47fa96u; recomp_jump(c, 0x47fa98u); return;
}
__attribute__((noinline)) void fn_0047fa98(X86 *RECOMP_CTX c) {
    {   /* 0047fa98 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47fa9au; recomp_jump(c, 0x47faa2u); return; }  /* 0047fa9a JNE 0x47faa2 */
    c->eip = 0x47fa9au; recomp_jump(c, 0x47fa9cu); return;
}
__attribute__((noinline)) void fn_0047fa9c(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[6];  /* 0047fa9c MOV EBP,ESI */
    {   /* 0047fa9e XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47faa0u; recomp_jump(c, 0x47faa9u); return;  /* 0047faa0 JMP 0x47faa9 */
}
__attribute__((noinline)) void fn_0047faa2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0047faa2 MOV EAX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0047faa5 MOV dword ptr [ESP + 0x38],EAX */
    c->eip = 0x47faa5u; recomp_jump(c, 0x47faa9u); return;
}
__attribute__((noinline)) void fn_0047faa9(X86 *RECOMP_CTX c) {
    {   /* 0047faa9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47faabu; recomp_jump(c, 0x47f980u); return; }  /* 0047faab JNE 0x47f980 */
    c->eip = 0x47faabu; recomp_jump(c, 0x47fab1u); return;
}
__attribute__((noinline)) void fn_0047fab1(X86 *RECOMP_CTX c) {
    {   /* 0047fab1 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fab3u; recomp_jump(c, 0x47fb20u); return; }  /* 0047fab3 JE 0x47fb20 */
    c->eip = 0x47fab3u; recomp_jump(c, 0x47fab5u); return;
}
__attribute__((noinline)) void fn_0047fab5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0047fab5 MOV ECX,EBP */
    {   /* 0047fab7 CALL 0x41d4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fabcu);
        recomp_call(c, 0x41d4d0u);
    }
    c->eip = 0x47fab7u; recomp_jump(c, 0x47fabcu); return;
}
__attribute__((noinline)) void fn_0047fabc(X86 *RECOMP_CTX c) {
    {   /* 0047fabc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47fabeu; recomp_jump(c, 0x47fb20u); return; }  /* 0047fabe JNE 0x47fb20 */
    c->eip = 0x47fabeu; recomp_jump(c, 0x47fac0u); return;
}
__attribute__((noinline)) void fn_0047fac0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0047fac0 MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 0047fac4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fac5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0047fac7 MOV ECX,EBP */
    {   /* 0047fac9 CALL 0x41dc00 */
        c->r[4] -= 4; wr32(c->r[4], 0x47faceu);
        recomp_call(c, 0x41dc00u);
    }
    c->eip = 0x47fac9u; recomp_jump(c, 0x47faceu); return;
}
__attribute__((noinline)) void fn_0047face(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0047face MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0047fad2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0047fad3 MOV ECX,EBP */
    {   /* 0047fad5 CALL 0x420790 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fadau);
        recomp_call(c, 0x420790u);
    }
    c->eip = 0x47fad5u; recomp_jump(c, 0x47fadau); return;
}
__attribute__((noinline)) void fn_0047fada(X86 *RECOMP_CTX c) {
    {   /* 0047fada CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (!c->eflags_zf) { c->eip = 0x47faddu; recomp_jump(c, 0x47fb00u); return; }  /* 0047fadd JNE 0x47fb00 */
    c->eip = 0x47faddu; recomp_jump(c, 0x47fadfu); return;
}
__attribute__((noinline)) void fn_0047fadf(X86 *RECOMP_CTX c) {
    {   /* 0047fadf PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fae1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fae6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47fae1u; recomp_jump(c, 0x47fae6u); return;
}
__attribute__((noinline)) void fn_0047fae6(X86 *RECOMP_CTX c) {
    {   /* 0047fae6 ADD ESP,0x4 */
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
    {   /* 0047fae9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47faebu; recomp_jump(c, 0x47fafcu); return; }  /* 0047faeb JE 0x47fafc */
    c->eip = 0x47faebu; recomp_jump(c, 0x47faedu); return;
}
__attribute__((noinline)) void fn_0047faed(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0047faed MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0047faf3 MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x47fafau; recomp_jump(c, 0x47fafeu); return;  /* 0047fafa JMP 0x47fafe */
}
__attribute__((noinline)) void fn_0047fafc(X86 *RECOMP_CTX c) {
    {   /* 0047fafc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47fafcu; recomp_jump(c, 0x47fafeu); return;
}
__attribute__((noinline)) void fn_0047fafe(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0047fafe MOV dword ptr [EDI],EAX */
    c->eip = 0x47fafeu; recomp_jump(c, 0x47fb00u); return;
}
__attribute__((noinline)) void fn_0047fb00(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0047fb00 MOV ECX,dword ptr [EDI] */
    c->r[0] = c->r[1];  /* 0047fb02 MOV EAX,ECX */
    {   /* 0047fb04 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fb06u; recomp_jump(c, 0x47fb13u); return; }  /* 0047fb06 JE 0x47fb13 */
    c->eip = 0x47fb06u; recomp_jump(c, 0x47fb08u); return;
}
__attribute__((noinline)) void fn_0047fb08(X86 *RECOMP_CTX c) {
    {   /* 0047fb08 CMP dword ptr [EAX],EBP */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x47fb0au; recomp_jump(c, 0x47fb19u); return; }  /* 0047fb0a JE 0x47fb19 */
    c->eip = 0x47fb0au; recomp_jump(c, 0x47fb0cu); return;
}
__attribute__((noinline)) void fn_0047fb0c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0047fb0c MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0047fb0f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47fb11u; recomp_jump(c, 0x47fb08u); return; }  /* 0047fb11 JNE 0x47fb08 */
    c->eip = 0x47fb11u; recomp_jump(c, 0x47fb13u); return;
}
__attribute__((noinline)) void fn_0047fb13(X86 *RECOMP_CTX c) {
    {   /* 0047fb13 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fb14 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fb19u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x47fb14u; recomp_jump(c, 0x47fb19u); return;
}
__attribute__((noinline)) void fn_0047fb19(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[5];  /* 0047fb19 MOV ESI,EBP */
    c->eip = 0x47fb1bu; recomp_jump(c, 0x47fbb5u); return;  /* 0047fb1b JMP 0x47fbb5 */
}
__attribute__((noinline)) void fn_0047fb20(X86 *RECOMP_CTX c) {
    {   /* 0047fb20 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fb22u; recomp_jump(c, 0x47fbb5u); return; }  /* 0047fb22 JE 0x47fbb5 */
    c->eip = 0x47fb22u; recomp_jump(c, 0x47fb28u); return;
}
__attribute__((noinline)) void fn_0047fb28(X86 *RECOMP_CTX c) {
    {   /* 0047fb28 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fb2a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fb2fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47fb2au; recomp_jump(c, 0x47fb2fu); return;
}
__attribute__((noinline)) void fn_0047fb2f(X86 *RECOMP_CTX c) {
    {   /* 0047fb2f ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0047fb32 MOV dword ptr [ESP + 0x38],EAX */
    {   /* 0047fb36 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x2u));  /* 0047fb38 MOV dword ptr [ESP + 0x24],0x2 */
    if (c->eflags_zf) { c->eip = 0x47fb40u; recomp_jump(c, 0x47fb4du); return; }  /* 0047fb40 JE 0x47fb4d */
    c->eip = 0x47fb40u; recomp_jump(c, 0x47fb42u); return;
}
__attribute__((noinline)) void fn_0047fb42(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0047fb42 MOV ECX,EAX */
    {   /* 0047fb44 CALL 0x41fd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fb49u);
        recomp_call(c, 0x41fd70u);
    }
    c->eip = 0x47fb44u; recomp_jump(c, 0x47fb49u); return;
}
__attribute__((noinline)) void fn_0047fb49(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0047fb49 MOV ESI,EAX */
    c->eip = 0x47fb4bu; recomp_jump(c, 0x47fb4fu); return;  /* 0047fb4b JMP 0x47fb4f */
}
__attribute__((noinline)) void fn_0047fb4d(X86 *RECOMP_CTX c) {
    {   /* 0047fb4d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47fb4du; recomp_jump(c, 0x47fb4fu); return;
}
__attribute__((noinline)) void fn_0047fb4f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0047fb4f MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 0047fb53 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fb54 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047fb56 MOV ECX,ESI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0xffffffffu));  /* 0047fb58 MOV dword ptr [ESP + 0x2c],0xffffffff */
    {   /* 0047fb60 CALL 0x41dc00 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fb65u);
        recomp_call(c, 0x41dc00u);
    }
    c->eip = 0x47fb60u; recomp_jump(c, 0x47fb65u); return;
}
__attribute__((noinline)) void fn_0047fb65(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0047fb65 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0047fb69 CMP EAX,0x1 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x47fb6cu; recomp_jump(c, 0x47fb76u); return; }  /* 0047fb6c JLE 0x47fb76 */
    c->eip = 0x47fb6cu; recomp_jump(c, 0x47fb6eu); return;
}
__attribute__((noinline)) void fn_0047fb6e(X86 *RECOMP_CTX c) {
    {   /* 0047fb6e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047fb6f MOV ECX,ESI */
    {   /* 0047fb71 CALL 0x420790 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fb76u);
        recomp_call(c, 0x420790u);
    }
    c->eip = 0x47fb71u; recomp_jump(c, 0x47fb76u); return;
}
__attribute__((noinline)) void fn_0047fb76(X86 *RECOMP_CTX c) {
    {   /* 0047fb76 CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (!c->eflags_zf) { c->eip = 0x47fb79u; recomp_jump(c, 0x47fb9cu); return; }  /* 0047fb79 JNE 0x47fb9c */
    c->eip = 0x47fb79u; recomp_jump(c, 0x47fb7bu); return;
}
__attribute__((noinline)) void fn_0047fb7b(X86 *RECOMP_CTX c) {
    {   /* 0047fb7b PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fb7d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fb82u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47fb7du; recomp_jump(c, 0x47fb82u); return;
}
__attribute__((noinline)) void fn_0047fb82(X86 *RECOMP_CTX c) {
    {   /* 0047fb82 ADD ESP,0x4 */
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
    {   /* 0047fb85 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fb87u; recomp_jump(c, 0x47fb98u); return; }  /* 0047fb87 JE 0x47fb98 */
    c->eip = 0x47fb87u; recomp_jump(c, 0x47fb89u); return;
}
__attribute__((noinline)) void fn_0047fb89(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0047fb89 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0047fb8f MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x47fb96u; recomp_jump(c, 0x47fb9au); return;  /* 0047fb96 JMP 0x47fb9a */
}
__attribute__((noinline)) void fn_0047fb98(X86 *RECOMP_CTX c) {
    {   /* 0047fb98 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47fb98u; recomp_jump(c, 0x47fb9au); return;
}
__attribute__((noinline)) void fn_0047fb9a(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0047fb9a MOV dword ptr [EDI],EAX */
    c->eip = 0x47fb9au; recomp_jump(c, 0x47fb9cu); return;
}
__attribute__((noinline)) void fn_0047fb9c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0047fb9c MOV ECX,dword ptr [EDI] */
    c->r[0] = c->r[1];  /* 0047fb9e MOV EAX,ECX */
    {   /* 0047fba0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fba2u; recomp_jump(c, 0x47fbafu); return; }  /* 0047fba2 JE 0x47fbaf */
    c->eip = 0x47fba2u; recomp_jump(c, 0x47fba4u); return;
}
__attribute__((noinline)) void fn_0047fba4(X86 *RECOMP_CTX c) {
    {   /* 0047fba4 CMP dword ptr [EAX],ESI */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x47fba6u; recomp_jump(c, 0x47fbb5u); return; }  /* 0047fba6 JE 0x47fbb5 */
    c->eip = 0x47fba6u; recomp_jump(c, 0x47fba8u); return;
}
__attribute__((noinline)) void fn_0047fba8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0047fba8 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0047fbab TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47fbadu; recomp_jump(c, 0x47fba4u); return; }  /* 0047fbad JNE 0x47fba4 */
    c->eip = 0x47fbadu; recomp_jump(c, 0x47fbafu); return;
}
__attribute__((noinline)) void fn_0047fbaf(X86 *RECOMP_CTX c) {
    {   /* 0047fbaf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fbb0 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fbb5u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x47fbb0u; recomp_jump(c, 0x47fbb5u); return;
}
__attribute__((noinline)) void fn_0047fbb5(X86 *RECOMP_CTX c) {
    {   /* 0047fbb5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fbb7u; recomp_jump(c, 0x47fbc5u); return; }  /* 0047fbb7 JE 0x47fbc5 */
    c->eip = 0x47fbb7u; recomp_jump(c, 0x47fbb9u); return;
}
__attribute__((noinline)) void fn_0047fbb9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 0047fbb9 MOV EDX,dword ptr [ESP + 0x40] */
    {   /* 0047fbbd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047fbbe MOV ECX,ESI */
    {   /* 0047fbc0 CALL 0x41dd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fbc5u);
        recomp_call(c, 0x41dd70u);
    }
    c->eip = 0x47fbc0u; recomp_jump(c, 0x47fbc5u); return;
}
__attribute__((noinline)) void fn_0047fbc5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 0047fbc5 MOV EDI,dword ptr [ESP + 0x34] */
    c->r[0] = rd32((c->r[7] + 0x58u));  /* 0047fbc9 MOV EAX,dword ptr [EDI + 0x58] */
    {   /* 0047fbcc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fbceu; recomp_jump(c, 0x480020u); return; }  /* 0047fbce JE 0x480020 */
    c->eip = 0x47fbceu; recomp_jump(c, 0x47fbd4u); return;
}
__attribute__((noinline)) void fn_0047fbd4(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x2cu));  /* 0047fbd4 MOV EBX,dword ptr [ESP + 0x2c] */
    {   /* 0047fbd8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fbd9 CALL 0x462c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fbdeu);
        recomp_call(c, 0x462c50u);
    }
    c->eip = 0x47fbd9u; recomp_jump(c, 0x47fbdeu); return;
}
__attribute__((noinline)) void fn_0047fbde(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0047fbde MOV EBP,EAX */
    c->r[0] = (uint32_t)(rd8((c->r[3] + 0x4u)));  /* 0047fbe0 MOVZX EAX,byte ptr [EBX + 0x4] */
    {   /* 0047fbe4 ADD EAX,-0x14 */
        uint32_t a_ = c->r[0], b_ = 0xffffffecu;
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
    {   /* 0047fbe7 ADD ESP,0x4 */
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
    {   /* 0047fbea CMP EAX,0xe */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x47fbedu; recomp_jump(c, 0x480015u); return; }  /* 0047fbed JA 0x480015 */
    c->eip = 0x47fbedu; recomp_jump(c, 0x47fbf3u); return;
}
__attribute__((noinline)) void fn_0047fbf3(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x480050u)));  /* 0047fbf3 MOVZX EAX,byte ptr [EAX + 0x480050] */
    {   /* 0047fbfa JMP dword ptr [EAX*0x4 + 0x480038] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x480038u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0047fc01(X86 *RECOMP_CTX c) {
    {   /* 0047fc01 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fc03 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0047fc05 MOV ECX,EBP */
    {   /* 0047fc07 CALL 0x462bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fc0cu);
        recomp_call(c, 0x462bb0u);
    }
    c->eip = 0x47fc07u; recomp_jump(c, 0x47fc0cu); return;
}
__attribute__((noinline)) void fn_0047fc0c(X86 *RECOMP_CTX c) {
    {   /* 0047fc0c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47fc0eu; recomp_jump(c, 0x47fc5du); return; }  /* 0047fc0e JNE 0x47fc5d */
    c->eip = 0x47fc0eu; recomp_jump(c, 0x47fc10u); return;
}
__attribute__((noinline)) void fn_0047fc10(X86 *RECOMP_CTX c) {
    {   /* 0047fc10 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fc12 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0047fc14 MOV ECX,EBP */
    {   /* 0047fc16 CALL 0x462bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fc1bu);
        recomp_call(c, 0x462bb0u);
    }
    c->eip = 0x47fc16u; recomp_jump(c, 0x47fc1bu); return;
}
__attribute__((noinline)) void fn_0047fc1b(X86 *RECOMP_CTX c) {
    {   /* 0047fc1b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47fc1du; recomp_jump(c, 0x47fc5du); return; }  /* 0047fc1d JNE 0x47fc5d */
    c->eip = 0x47fc1du; recomp_jump(c, 0x47fc1fu); return;
}
__attribute__((noinline)) void fn_0047fc1f(X86 *RECOMP_CTX c) {
    {   /* 0047fc1f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fc21 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0047fc23 MOV ECX,EBP */
    {   /* 0047fc25 CALL 0x462bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fc2au);
        recomp_call(c, 0x462bb0u);
    }
    c->eip = 0x47fc25u; recomp_jump(c, 0x47fc2au); return;
}
__attribute__((noinline)) void fn_0047fc2a(X86 *RECOMP_CTX c) {
    {   /* 0047fc2a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0047fc2c MOV ECX,dword ptr [EDI + 0x58] */
    if (c->eflags_zf) { c->eip = 0x47fc2fu; recomp_jump(c, 0x47fc4eu); return; }  /* 0047fc2f JE 0x47fc4e */
    c->eip = 0x47fc2fu; recomp_jump(c, 0x47fc31u); return;
}
__attribute__((noinline)) void fn_0047fc31(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0047fc31 MOV EDX,dword ptr [ECX] */
    {   /* 0047fc33 CALL dword ptr [EDX + 0x31c] */
        uint32_t t_ = rd32((c->r[2] + 0x31cu));
        c->r[4] -= 4; wr32(c->r[4], 0x47fc39u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47fc33u; recomp_jump(c, 0x47fc39u); return;
}
__attribute__((noinline)) void fn_0047fc39(X86 *RECOMP_CTX c) {
    {   /* 0047fc39 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47fc3bu; recomp_jump(c, 0x480015u); return; }  /* 0047fc3b JNE 0x480015 */
    c->eip = 0x47fc3bu; recomp_jump(c, 0x47fc41u); return;
}
__attribute__((noinline)) void fn_0047fc41(X86 *RECOMP_CTX c) {
    {   /* 0047fc41 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047fc42 MOV ECX,EDI */
    {   /* 0047fc44 CALL 0x4d2040 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fc49u);
        recomp_call(c, 0x4d2040u);
    }
    c->eip = 0x47fc44u; recomp_jump(c, 0x47fc49u); return;
}
__attribute__((noinline)) void fn_0047fc49(X86 *RECOMP_CTX c) {
    c->eip = 0x47fc49u; recomp_jump(c, 0x480015u); return;  /* 0047fc49 JMP 0x480015 */
}
__attribute__((noinline)) void fn_0047fc4e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0047fc4e MOV EAX,dword ptr [ECX] */
    {   /* 0047fc50 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fc52 CALL dword ptr [EAX + 0x318] */
        uint32_t t_ = rd32((c->r[0] + 0x318u));
        c->r[4] -= 4; wr32(c->r[4], 0x47fc58u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47fc52u; recomp_jump(c, 0x47fc58u); return;
}
__attribute__((noinline)) void fn_0047fc58(X86 *RECOMP_CTX c) {
    c->eip = 0x47fc58u; recomp_jump(c, 0x480015u); return;  /* 0047fc58 JMP 0x480015 */
}
__attribute__((noinline)) void fn_0047fc5d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0047fc5d MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0047fc60 MOV EDX,dword ptr [ECX] */
    {   /* 0047fc62 CALL dword ptr [EDX + 0x31c] */
        uint32_t t_ = rd32((c->r[2] + 0x31cu));
        c->r[4] -= 4; wr32(c->r[4], 0x47fc68u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47fc62u; recomp_jump(c, 0x47fc68u); return;
}
__attribute__((noinline)) void fn_0047fc68(X86 *RECOMP_CTX c) {
    {   /* 0047fc68 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47fc6au; recomp_jump(c, 0x480015u); return; }  /* 0047fc6a JNE 0x480015 */
    c->eip = 0x47fc6au; recomp_jump(c, 0x47fc70u); return;
}
__attribute__((noinline)) void fn_0047fc70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0047fc70 MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 0047fc74 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fc75 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047fc76 MOV ECX,EDI */
    {   /* 0047fc78 CALL 0x4d1f10 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fc7du);
        recomp_call(c, 0x4d1f10u);
    }
    c->eip = 0x47fc78u; recomp_jump(c, 0x47fc7du); return;
}
__attribute__((noinline)) void fn_0047fc7d(X86 *RECOMP_CTX c) {
    c->eip = 0x47fc7du; recomp_jump(c, 0x480015u); return;  /* 0047fc7d JMP 0x480015 */
}
__attribute__((noinline)) void fn_0047fc82(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0047fc82 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0047fc85 MOV EDX,dword ptr [ECX] */
    {   /* 0047fc87 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fc89 CALL dword ptr [EDX + 0xe8] */
        uint32_t t_ = rd32((c->r[2] + 0xe8u));
        c->r[4] -= 4; wr32(c->r[4], 0x47fc8fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47fc89u; recomp_jump(c, 0x47fc8fu); return;
}
__attribute__((noinline)) void fn_0047fc8f(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0047fc8f MOV EBP,EAX */
    {   /* 0047fc91 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fc93u; recomp_jump(c, 0x47fcd0u); return; }  /* 0047fc93 JE 0x47fcd0 */
    c->eip = 0x47fc93u; recomp_jump(c, 0x47fc95u); return;
}
__attribute__((noinline)) void fn_0047fc95(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0047fc95 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0047fc98 MOV EAX,dword ptr [ECX] */
    {   /* 0047fc9a CALL dword ptr [EAX + 0x134] */
        uint32_t t_ = rd32((c->r[0] + 0x134u));
        c->r[4] -= 4; wr32(c->r[4], 0x47fca0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47fc9au; recomp_jump(c, 0x47fca0u); return;
}
__attribute__((noinline)) void fn_0047fca0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047fca0 MOV ECX,dword ptr [EBP] */
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0047fca3 MOV BL,AL */
    {   /* 0047fca5 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fcaau);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x47fca5u; recomp_jump(c, 0x47fcaau); return;
}
__attribute__((noinline)) void fn_0047fcaa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047fcaa MOV ECX,dword ptr [EBP] */
    {   /* 0047fcad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fcae CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fcb3u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x47fcaeu; recomp_jump(c, 0x47fcb3u); return;
}
__attribute__((noinline)) void fn_0047fcb3(X86 *RECOMP_CTX c) {
    {   /* 0047fcb3 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0047fcb5 MOV ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[1]));  /* 0047fcb9 MOV dword ptr [EBP + 0x8],ECX */
    if (c->eflags_zf) { c->eip = 0x47fcbcu; recomp_jump(c, 0x47fd74u); return; }  /* 0047fcbc JE 0x47fd74 */
    c->eip = 0x47fcbcu; recomp_jump(c, 0x47fcc2u); return;
}
__attribute__((noinline)) void fn_0047fcc2(X86 *RECOMP_CTX c) {
    {   /* 0047fcc2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047fcc4 MOV ECX,EDI */
    {   /* 0047fcc6 CALL 0x5d5f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fccbu);
        recomp_call(c, 0x5d5f80u);
    }
    c->eip = 0x47fcc6u; recomp_jump(c, 0x47fccbu); return;
}
__attribute__((noinline)) void fn_0047fccb(X86 *RECOMP_CTX c) {
    c->eip = 0x47fccbu; recomp_jump(c, 0x47fd74u); return;  /* 0047fccb JMP 0x47fd74 */
}
__attribute__((noinline)) void fn_0047fcd0(X86 *RECOMP_CTX c) {
    {   /* 0047fcd0 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fcd2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fcd7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47fcd2u; recomp_jump(c, 0x47fcd7u); return;
}
__attribute__((noinline)) void fn_0047fcd7(X86 *RECOMP_CTX c) {
    {   /* 0047fcd7 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0047fcda MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 0047fcde TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3u));  /* 0047fce0 MOV dword ptr [ESP + 0x24],0x3 */
    if (c->eflags_zf) { c->eip = 0x47fce8u; recomp_jump(c, 0x47fcfbu); return; }  /* 0047fce8 JE 0x47fcfb */
    c->eip = 0x47fce8u; recomp_jump(c, 0x47fceau); return;
}
__attribute__((noinline)) void fn_0047fcea(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0047fcea MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 0047fcee PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fcef PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0047fcf0 MOV ECX,EAX */
    {   /* 0047fcf2 CALL 0x47d470 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fcf7u);
        recomp_call(c, 0x47d470u);
    }
    c->eip = 0x47fcf2u; recomp_jump(c, 0x47fcf7u); return;
}
__attribute__((noinline)) void fn_0047fcf7(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0047fcf7 MOV EBP,EAX */
    c->eip = 0x47fcf9u; recomp_jump(c, 0x47fcfdu); return;  /* 0047fcf9 JMP 0x47fcfd */
}
__attribute__((noinline)) void fn_0047fcfb(X86 *RECOMP_CTX c) {
    {   /* 0047fcfb XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47fcfbu; recomp_jump(c, 0x47fcfdu); return;
}
__attribute__((noinline)) void fn_0047fcfd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047fcfd MOV ECX,dword ptr [EBP] */
    {   /* 0047fd00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 0047fd01 MOV dword ptr [ESP + 0x28],0xffffffff */
    {   /* 0047fd09 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fd0eu);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x47fd09u; recomp_jump(c, 0x47fd0eu); return;
}
__attribute__((noinline)) void fn_0047fd0e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x58u));  /* 0047fd0e MOV EAX,dword ptr [EDI + 0x58] */
    c->r[6] = rd32(c->r[0]);  /* 0047fd11 MOV ESI,dword ptr [EAX] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0047fd13 MOV dword ptr [ESP + 0x2c],EAX */
    c->r[0] = rd32(c->r[7]);  /* 0047fd17 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0047fd19 MOV ECX,EDI */
    {   /* 0047fd1b CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x47fd21u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47fd1bu; recomp_jump(c, 0x47fd21u); return;
}
__attribute__((noinline)) void fn_0047fd21(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0047fd21 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0047fd25 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fd26 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fd27 CALL dword ptr [ESI + 0x100] */
        uint32_t t_ = rd32((c->r[6] + 0x100u));
        c->r[4] -= 4; wr32(c->r[4], 0x47fd2du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47fd27u; recomp_jump(c, 0x47fd2du); return;
}
__attribute__((noinline)) void fn_0047fd2d(X86 *RECOMP_CTX c) {
    {   /* 0047fd2d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47fd2fu; recomp_jump(c, 0x47fd5au); return; }  /* 0047fd2f JNE 0x47fd5a */
    c->eip = 0x47fd2fu; recomp_jump(c, 0x47fd31u); return;
}
__attribute__((noinline)) void fn_0047fd31(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047fd31 MOV ECX,dword ptr [EBP] */
    {   /* 0047fd34 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fd36u; recomp_jump(c, 0x47fd3du); return; }  /* 0047fd36 JE 0x47fd3d */
    c->eip = 0x47fd36u; recomp_jump(c, 0x47fd38u); return;
}
__attribute__((noinline)) void fn_0047fd38(X86 *RECOMP_CTX c) {
    {   /* 0047fd38 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fd3du);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x47fd38u; recomp_jump(c, 0x47fd3du); return;
}
__attribute__((noinline)) void fn_0047fd3d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047fd3d MOV ECX,dword ptr [EBP] */
    {   /* 0047fd40 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fd41 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fd46u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47fd41u; recomp_jump(c, 0x47fd46u); return;
}
__attribute__((noinline)) void fn_0047fd46(X86 *RECOMP_CTX c) {
    {   /* 0047fd46 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[5], (uint32_t)(0x0u));  /* 0047fd47 MOV dword ptr [EBP],0x0 */
    {   /* 0047fd4e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fd53u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47fd4eu; recomp_jump(c, 0x47fd53u); return;
}
__attribute__((noinline)) void fn_0047fd53(X86 *RECOMP_CTX c) {
    {   /* 0047fd53 ADD ESP,0x8 */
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
    {   /* 0047fd56 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47fd58u; recomp_jump(c, 0x47fd74u); return;  /* 0047fd58 JMP 0x47fd74 */
}
__attribute__((noinline)) void fn_0047fd5a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0047fd5a MOV ECX,EDI */
    {   /* 0047fd5c CALL 0x4ce760 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fd61u);
        recomp_call(c, 0x4ce760u);
    }
    c->eip = 0x47fd5cu; recomp_jump(c, 0x47fd61u); return;
}
__attribute__((noinline)) void fn_0047fd61(X86 *RECOMP_CTX c) {
    {   /* 0047fd61 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fd63u; recomp_jump(c, 0x47fd74u); return; }  /* 0047fd63 JE 0x47fd74 */
    c->eip = 0x47fd63u; recomp_jump(c, 0x47fd65u); return;
}
__attribute__((noinline)) void fn_0047fd65(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0047fd65 MOV EDX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[2] + 0x94u));  /* 0047fd68 MOV ECX,dword ptr [EDX + 0x94] */
    wr32((c->r[0] + 0xc0u), (uint32_t)(c->r[1]));  /* 0047fd6e MOV dword ptr [EAX + 0xc0],ECX */
    c->eip = 0x47fd6eu; recomp_jump(c, 0x47fd74u); return;
}
__attribute__((noinline)) void fn_0047fd74(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0047fd74 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0047fd77 MOV EDX,dword ptr [ECX] */
    {   /* 0047fd79 CALL dword ptr [EDX + 0x31c] */
        uint32_t t_ = rd32((c->r[2] + 0x31cu));
        c->r[4] -= 4; wr32(c->r[4], 0x47fd7fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47fd79u; recomp_jump(c, 0x47fd7fu); return;
}
__attribute__((noinline)) void fn_0047fd7f(X86 *RECOMP_CTX c) {
    {   /* 0047fd7f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47fd81u; recomp_jump(c, 0x480015u); return; }  /* 0047fd81 JNE 0x480015 */
    c->eip = 0x47fd81u; recomp_jump(c, 0x47fd87u); return;
}
__attribute__((noinline)) void fn_0047fd87(X86 *RECOMP_CTX c) {
    {   /* 0047fd87 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fd89u; recomp_jump(c, 0x480015u); return; }  /* 0047fd89 JE 0x480015 */
    c->eip = 0x47fd89u; recomp_jump(c, 0x47fd8fu); return;
}
__attribute__((noinline)) void fn_0047fd8f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0047fd8f MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0047fd92 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047fd93 MOV ECX,EDI */
    {   /* 0047fd95 CALL 0x4d8dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fd9au);
        recomp_call(c, 0x4d8dd0u);
    }
    c->eip = 0x47fd95u; recomp_jump(c, 0x47fd9au); return;
}
__attribute__((noinline)) void fn_0047fd9a(X86 *RECOMP_CTX c) {
    c->eip = 0x47fd9au; recomp_jump(c, 0x480015u); return;  /* 0047fd9a JMP 0x480015 */
}
__attribute__((noinline)) void fn_0047fd9f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0047fd9f MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0047fda2 MOV EDX,dword ptr [ECX] */
    {   /* 0047fda4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fda6 CALL dword ptr [EDX + 0xec] */
        uint32_t t_ = rd32((c->r[2] + 0xecu));
        c->r[4] -= 4; wr32(c->r[4], 0x47fdacu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47fda6u; recomp_jump(c, 0x47fdacu); return;
}
__attribute__((noinline)) void fn_0047fdac(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0047fdac MOV EBP,EAX */
    {   /* 0047fdae TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fdb0u; recomp_jump(c, 0x47fdc8u); return; }  /* 0047fdb0 JE 0x47fdc8 */
    c->eip = 0x47fdb0u; recomp_jump(c, 0x47fdb2u); return;
}
__attribute__((noinline)) void fn_0047fdb2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047fdb2 MOV ECX,dword ptr [EBP] */
    {   /* 0047fdb5 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fdbau);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x47fdb5u; recomp_jump(c, 0x47fdbau); return;
}
__attribute__((noinline)) void fn_0047fdba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047fdba MOV ECX,dword ptr [EBP] */
    {   /* 0047fdbd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fdbe CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fdc3u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x47fdbeu; recomp_jump(c, 0x47fdc3u); return;
}
__attribute__((noinline)) void fn_0047fdc3(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[3]));  /* 0047fdc3 MOV dword ptr [EBP + 0x8],EBX */
    c->eip = 0x47fdc6u; recomp_jump(c, 0x47fe3du); return;  /* 0047fdc6 JMP 0x47fe3d */
}
__attribute__((noinline)) void fn_0047fdc8(X86 *RECOMP_CTX c) {
    {   /* 0047fdc8 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fdca CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fdcfu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47fdcau; recomp_jump(c, 0x47fdcfu); return;
}
__attribute__((noinline)) void fn_0047fdcf(X86 *RECOMP_CTX c) {
    {   /* 0047fdcf ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0047fdd2 MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 0047fdd6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x4u));  /* 0047fdd8 MOV dword ptr [ESP + 0x24],0x4 */
    if (c->eflags_zf) { c->eip = 0x47fde0u; recomp_jump(c, 0x47fdf3u); return; }  /* 0047fde0 JE 0x47fdf3 */
    c->eip = 0x47fde0u; recomp_jump(c, 0x47fde2u); return;
}
__attribute__((noinline)) void fn_0047fde2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0047fde2 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0047fde6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fde7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0047fde8 MOV ECX,EAX */
    {   /* 0047fdea CALL 0x47d470 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fdefu);
        recomp_call(c, 0x47d470u);
    }
    c->eip = 0x47fdeau; recomp_jump(c, 0x47fdefu); return;
}
__attribute__((noinline)) void fn_0047fdef(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0047fdef MOV EBP,EAX */
    c->eip = 0x47fdf1u; recomp_jump(c, 0x47fdf5u); return;  /* 0047fdf1 JMP 0x47fdf5 */
}
__attribute__((noinline)) void fn_0047fdf3(X86 *RECOMP_CTX c) {
    {   /* 0047fdf3 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47fdf3u; recomp_jump(c, 0x47fdf5u); return;
}
__attribute__((noinline)) void fn_0047fdf5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047fdf5 MOV ECX,dword ptr [EBP] */
    {   /* 0047fdf8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 0047fdf9 MOV dword ptr [ESP + 0x28],0xffffffff */
    {   /* 0047fe01 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fe06u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x47fe01u; recomp_jump(c, 0x47fe06u); return;
}
__attribute__((noinline)) void fn_0047fe06(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0047fe06 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0047fe09 MOV EDX,dword ptr [ECX] */
    {   /* 0047fe0b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fe0c CALL dword ptr [EDX + 0x104] */
        uint32_t t_ = rd32((c->r[2] + 0x104u));
        c->r[4] -= 4; wr32(c->r[4], 0x47fe12u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47fe0cu; recomp_jump(c, 0x47fe12u); return;
}
__attribute__((noinline)) void fn_0047fe12(X86 *RECOMP_CTX c) {
    {   /* 0047fe12 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47fe14u; recomp_jump(c, 0x47fe3du); return; }  /* 0047fe14 JNE 0x47fe3d */
    c->eip = 0x47fe14u; recomp_jump(c, 0x47fe16u); return;
}
__attribute__((noinline)) void fn_0047fe16(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047fe16 MOV ECX,dword ptr [EBP] */
    {   /* 0047fe19 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fe1bu; recomp_jump(c, 0x47fe22u); return; }  /* 0047fe1b JE 0x47fe22 */
    c->eip = 0x47fe1bu; recomp_jump(c, 0x47fe1du); return;
}
__attribute__((noinline)) void fn_0047fe1d(X86 *RECOMP_CTX c) {
    {   /* 0047fe1d CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fe22u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x47fe1du; recomp_jump(c, 0x47fe22u); return;
}
__attribute__((noinline)) void fn_0047fe22(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0047fe22 MOV EAX,dword ptr [EBP] */
    {   /* 0047fe25 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fe26 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fe2bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47fe26u; recomp_jump(c, 0x47fe2bu); return;
}
__attribute__((noinline)) void fn_0047fe2b(X86 *RECOMP_CTX c) {
    {   /* 0047fe2b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[5], (uint32_t)(0x0u));  /* 0047fe2c MOV dword ptr [EBP],0x0 */
    {   /* 0047fe33 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fe38u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47fe33u; recomp_jump(c, 0x47fe38u); return;
}
__attribute__((noinline)) void fn_0047fe38(X86 *RECOMP_CTX c) {
    {   /* 0047fe38 ADD ESP,0x8 */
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
    {   /* 0047fe3b XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47fe3bu; recomp_jump(c, 0x47fe3du); return;
}
__attribute__((noinline)) void fn_0047fe3d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0047fe3d MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0047fe40 MOV EDX,dword ptr [ECX] */
    {   /* 0047fe42 CALL dword ptr [EDX + 0x31c] */
        uint32_t t_ = rd32((c->r[2] + 0x31cu));
        c->r[4] -= 4; wr32(c->r[4], 0x47fe48u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47fe42u; recomp_jump(c, 0x47fe48u); return;
}
__attribute__((noinline)) void fn_0047fe48(X86 *RECOMP_CTX c) {
    {   /* 0047fe48 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47fe4au; recomp_jump(c, 0x480015u); return; }  /* 0047fe4a JNE 0x480015 */
    c->eip = 0x47fe4au; recomp_jump(c, 0x47fe50u); return;
}
__attribute__((noinline)) void fn_0047fe50(X86 *RECOMP_CTX c) {
    {   /* 0047fe50 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fe52u; recomp_jump(c, 0x480015u); return; }  /* 0047fe52 JE 0x480015 */
    c->eip = 0x47fe52u; recomp_jump(c, 0x47fe58u); return;
}
__attribute__((noinline)) void fn_0047fe58(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0047fe58 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0047fe5b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047fe5c MOV ECX,EDI */
    {   /* 0047fe5e CALL 0x4d9110 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fe63u);
        recomp_call(c, 0x4d9110u);
    }
    c->eip = 0x47fe5eu; recomp_jump(c, 0x47fe63u); return;
}
__attribute__((noinline)) void fn_0047fe63(X86 *RECOMP_CTX c) {
    c->eip = 0x47fe63u; recomp_jump(c, 0x480015u); return;  /* 0047fe63 JMP 0x480015 */
}
__attribute__((noinline)) void fn_0047fe68(X86 *RECOMP_CTX c) {
    {   /* 0047fe68 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fe6a PUSH 0xd */
        uint32_t v_ = 0xdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0047fe6c MOV ECX,EBP */
    {   /* 0047fe6e CALL 0x462bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fe73u);
        recomp_call(c, 0x462bb0u);
    }
    c->eip = 0x47fe6eu; recomp_jump(c, 0x47fe73u); return;
}
__attribute__((noinline)) void fn_0047fe73(X86 *RECOMP_CTX c) {
    {   /* 0047fe73 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0047fe75 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0047fe78 MOV EDX,dword ptr [ECX] */
    {   /* 0047fe7a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x47fe7cu; recomp_jump(c, 0x47ff51u); return; }  /* 0047fe7c JE 0x47ff51 */
    c->eip = 0x47fe7cu; recomp_jump(c, 0x47fe82u); return;
}
__attribute__((noinline)) void fn_0047fe82(X86 *RECOMP_CTX c) {
    {   /* 0047fe82 CALL dword ptr [EDX + 0xf4] */
        uint32_t t_ = rd32((c->r[2] + 0xf4u));
        c->r[4] -= 4; wr32(c->r[4], 0x47fe88u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47fe82u; recomp_jump(c, 0x47fe88u); return;
}
__attribute__((noinline)) void fn_0047fe88(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0047fe88 MOV EBP,EAX */
    {   /* 0047fe8a TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fe8cu; recomp_jump(c, 0x47fea4u); return; }  /* 0047fe8c JE 0x47fea4 */
    c->eip = 0x47fe8cu; recomp_jump(c, 0x47fe8eu); return;
}
__attribute__((noinline)) void fn_0047fe8e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047fe8e MOV ECX,dword ptr [EBP] */
    {   /* 0047fe91 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fe96u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x47fe91u; recomp_jump(c, 0x47fe96u); return;
}
__attribute__((noinline)) void fn_0047fe96(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047fe96 MOV ECX,dword ptr [EBP] */
    {   /* 0047fe99 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fe9a CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fe9fu);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x47fe9au; recomp_jump(c, 0x47fe9fu); return;
}
__attribute__((noinline)) void fn_0047fe9f(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[3]));  /* 0047fe9f MOV dword ptr [EBP + 0x8],EBX */
    c->eip = 0x47fea2u; recomp_jump(c, 0x47ff17u); return;  /* 0047fea2 JMP 0x47ff17 */
}
__attribute__((noinline)) void fn_0047fea4(X86 *RECOMP_CTX c) {
    {   /* 0047fea4 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fea6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47feabu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47fea6u; recomp_jump(c, 0x47feabu); return;
}
__attribute__((noinline)) void fn_0047feab(X86 *RECOMP_CTX c) {
    {   /* 0047feab ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0047feae MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 0047feb2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x5u));  /* 0047feb4 MOV dword ptr [ESP + 0x24],0x5 */
    if (c->eflags_zf) { c->eip = 0x47febcu; recomp_jump(c, 0x47fecfu); return; }  /* 0047febc JE 0x47fecf */
    c->eip = 0x47febcu; recomp_jump(c, 0x47febeu); return;
}
__attribute__((noinline)) void fn_0047febe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0047febe MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0047fec2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fec3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0047fec4 MOV ECX,EAX */
    {   /* 0047fec6 CALL 0x47d470 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fecbu);
        recomp_call(c, 0x47d470u);
    }
    c->eip = 0x47fec6u; recomp_jump(c, 0x47fecbu); return;
}
__attribute__((noinline)) void fn_0047fecb(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0047fecb MOV EBP,EAX */
    c->eip = 0x47fecdu; recomp_jump(c, 0x47fed1u); return;  /* 0047fecd JMP 0x47fed1 */
}
__attribute__((noinline)) void fn_0047fecf(X86 *RECOMP_CTX c) {
    {   /* 0047fecf XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47fecfu; recomp_jump(c, 0x47fed1u); return;
}
__attribute__((noinline)) void fn_0047fed1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047fed1 MOV ECX,dword ptr [EBP] */
    {   /* 0047fed4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 0047fed5 MOV dword ptr [ESP + 0x28],0xffffffff */
    {   /* 0047fedd CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fee2u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x47feddu; recomp_jump(c, 0x47fee2u); return;
}
__attribute__((noinline)) void fn_0047fee2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0047fee2 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0047fee5 MOV EDX,dword ptr [ECX] */
    {   /* 0047fee7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047fee8 CALL dword ptr [EDX + 0x10c] */
        uint32_t t_ = rd32((c->r[2] + 0x10cu));
        c->r[4] -= 4; wr32(c->r[4], 0x47feeeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47fee8u; recomp_jump(c, 0x47feeeu); return;
}
__attribute__((noinline)) void fn_0047feee(X86 *RECOMP_CTX c) {
    {   /* 0047feee TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47fef0u; recomp_jump(c, 0x47ff17u); return; }  /* 0047fef0 JNE 0x47ff17 */
    c->eip = 0x47fef0u; recomp_jump(c, 0x47fef2u); return;
}
__attribute__((noinline)) void fn_0047fef2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047fef2 MOV ECX,dword ptr [EBP] */
    {   /* 0047fef5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47fef7u; recomp_jump(c, 0x47fefeu); return; }  /* 0047fef7 JE 0x47fefe */
    c->eip = 0x47fef7u; recomp_jump(c, 0x47fef9u); return;
}
__attribute__((noinline)) void fn_0047fef9(X86 *RECOMP_CTX c) {
    {   /* 0047fef9 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fefeu);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x47fef9u; recomp_jump(c, 0x47fefeu); return;
}
__attribute__((noinline)) void fn_0047fefe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0047fefe MOV EAX,dword ptr [EBP] */
    {   /* 0047ff01 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ff02 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ff07u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47ff02u; recomp_jump(c, 0x47ff07u); return;
}
__attribute__((noinline)) void fn_0047ff07(X86 *RECOMP_CTX c) {
    {   /* 0047ff07 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[5], (uint32_t)(0x0u));  /* 0047ff08 MOV dword ptr [EBP],0x0 */
    {   /* 0047ff0f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ff14u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47ff0fu; recomp_jump(c, 0x47ff14u); return;
}
__attribute__((noinline)) void fn_0047ff14(X86 *RECOMP_CTX c) {
    {   /* 0047ff14 ADD ESP,0x8 */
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
    c->eip = 0x47ff14u; recomp_jump(c, 0x47ff17u); return;
}
__attribute__((noinline)) void fn_0047ff17(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0047ff17 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0047ff1a MOV EDX,dword ptr [ECX] */
    {   /* 0047ff1c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ff1e CALL dword ptr [EDX + 0xf4] */
        uint32_t t_ = rd32((c->r[2] + 0xf4u));
        c->r[4] -= 4; wr32(c->r[4], 0x47ff24u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47ff1eu; recomp_jump(c, 0x47ff24u); return;
}
__attribute__((noinline)) void fn_0047ff24(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0047ff24 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[6] = c->r[0];  /* 0047ff27 MOV ESI,EAX */
    c->r[0] = rd32(c->r[1]);  /* 0047ff29 MOV EAX,dword ptr [ECX] */
    {   /* 0047ff2b CALL dword ptr [EAX + 0x31c] */
        uint32_t t_ = rd32((c->r[0] + 0x31cu));
        c->r[4] -= 4; wr32(c->r[4], 0x47ff31u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47ff2bu; recomp_jump(c, 0x47ff31u); return;
}
__attribute__((noinline)) void fn_0047ff31(X86 *RECOMP_CTX c) {
    {   /* 0047ff31 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47ff33u; recomp_jump(c, 0x480015u); return; }  /* 0047ff33 JNE 0x480015 */
    c->eip = 0x47ff33u; recomp_jump(c, 0x47ff39u); return;
}
__attribute__((noinline)) void fn_0047ff39(X86 *RECOMP_CTX c) {
    {   /* 0047ff39 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ff3bu; recomp_jump(c, 0x480015u); return; }  /* 0047ff3b JE 0x480015 */
    c->eip = 0x47ff3bu; recomp_jump(c, 0x47ff41u); return;
}
__attribute__((noinline)) void fn_0047ff41(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0047ff41 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0047ff44 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047ff45 MOV ECX,EDI */
    {   /* 0047ff47 CALL 0x4d8ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ff4cu);
        recomp_call(c, 0x4d8ff0u);
    }
    c->eip = 0x47ff47u; recomp_jump(c, 0x47ff4cu); return;
}
__attribute__((noinline)) void fn_0047ff4c(X86 *RECOMP_CTX c) {
    c->eip = 0x47ff4cu; recomp_jump(c, 0x480015u); return;  /* 0047ff4c JMP 0x480015 */
}
__attribute__((noinline)) void fn_0047ff51(X86 *RECOMP_CTX c) {
    {   /* 0047ff51 CALL dword ptr [EDX + 0x318] */
        uint32_t t_ = rd32((c->r[2] + 0x318u));
        c->r[4] -= 4; wr32(c->r[4], 0x47ff57u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47ff51u; recomp_jump(c, 0x47ff57u); return;
}
__attribute__((noinline)) void fn_0047ff57(X86 *RECOMP_CTX c) {
    c->eip = 0x47ff57u; recomp_jump(c, 0x480015u); return;  /* 0047ff57 JMP 0x480015 */
}
__attribute__((noinline)) void fn_0047ff5c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0047ff5c MOV ECX,dword ptr [EDI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0047ff5f MOV EAX,dword ptr [ECX] */
    {   /* 0047ff61 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ff63 CALL dword ptr [EAX + 0xf0] */
        uint32_t t_ = rd32((c->r[0] + 0xf0u));
        c->r[4] -= 4; wr32(c->r[4], 0x47ff69u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47ff63u; recomp_jump(c, 0x47ff69u); return;
}
__attribute__((noinline)) void fn_0047ff69(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0047ff69 MOV EBP,EAX */
    {   /* 0047ff6b TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ff6du; recomp_jump(c, 0x47ff85u); return; }  /* 0047ff6d JE 0x47ff85 */
    c->eip = 0x47ff6du; recomp_jump(c, 0x47ff6fu); return;
}
__attribute__((noinline)) void fn_0047ff6f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047ff6f MOV ECX,dword ptr [EBP] */
    {   /* 0047ff72 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ff77u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x47ff72u; recomp_jump(c, 0x47ff77u); return;
}
__attribute__((noinline)) void fn_0047ff77(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047ff77 MOV ECX,dword ptr [EBP] */
    {   /* 0047ff7a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ff7b CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ff80u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x47ff7bu; recomp_jump(c, 0x47ff80u); return;
}
__attribute__((noinline)) void fn_0047ff80(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[3]));  /* 0047ff80 MOV dword ptr [EBP + 0x8],EBX */
    c->eip = 0x47ff83u; recomp_jump(c, 0x47fff7u); return;  /* 0047ff83 JMP 0x47fff7 */
}
__attribute__((noinline)) void fn_0047ff85(X86 *RECOMP_CTX c) {
    {   /* 0047ff85 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ff87 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ff8cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x47ff87u; recomp_jump(c, 0x47ff8cu); return;
}
__attribute__((noinline)) void fn_0047ff8c(X86 *RECOMP_CTX c) {
    {   /* 0047ff8c ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0047ff8f MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 0047ff93 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x6u));  /* 0047ff95 MOV dword ptr [ESP + 0x24],0x6 */
    if (c->eflags_zf) { c->eip = 0x47ff9du; recomp_jump(c, 0x47ffadu); return; }  /* 0047ff9d JE 0x47ffad */
    c->eip = 0x47ff9du; recomp_jump(c, 0x47ff9fu); return;
}
__attribute__((noinline)) void fn_0047ff9f(X86 *RECOMP_CTX c) {
    {   /* 0047ff9f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ffa1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0047ffa2 MOV ECX,EAX */
    {   /* 0047ffa4 CALL 0x47d470 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ffa9u);
        recomp_call(c, 0x47d470u);
    }
    c->eip = 0x47ffa4u; recomp_jump(c, 0x47ffa9u); return;
}
__attribute__((noinline)) void fn_0047ffa9(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0047ffa9 MOV EBP,EAX */
    c->eip = 0x47ffabu; recomp_jump(c, 0x47ffafu); return;  /* 0047ffab JMP 0x47ffaf */
}
__attribute__((noinline)) void fn_0047ffad(X86 *RECOMP_CTX c) {
    {   /* 0047ffad XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47ffadu; recomp_jump(c, 0x47ffafu); return;
}
__attribute__((noinline)) void fn_0047ffaf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047ffaf MOV ECX,dword ptr [EBP] */
    {   /* 0047ffb2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 0047ffb3 MOV dword ptr [ESP + 0x28],0xffffffff */
    {   /* 0047ffbb CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ffc0u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x47ffbbu; recomp_jump(c, 0x47ffc0u); return;
}
__attribute__((noinline)) void fn_0047ffc0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0047ffc0 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0047ffc3 MOV EDX,dword ptr [ECX] */
    {   /* 0047ffc5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ffc6 CALL dword ptr [EDX + 0x108] */
        uint32_t t_ = rd32((c->r[2] + 0x108u));
        c->r[4] -= 4; wr32(c->r[4], 0x47ffccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47ffc6u; recomp_jump(c, 0x47ffccu); return;
}
__attribute__((noinline)) void fn_0047ffcc(X86 *RECOMP_CTX c) {
    {   /* 0047ffcc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47ffceu; recomp_jump(c, 0x47fff7u); return; }  /* 0047ffce JNE 0x47fff7 */
    c->eip = 0x47ffceu; recomp_jump(c, 0x47ffd0u); return;
}
__attribute__((noinline)) void fn_0047ffd0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0047ffd0 MOV ECX,dword ptr [EBP] */
    {   /* 0047ffd3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ffd5u; recomp_jump(c, 0x47ffdcu); return; }  /* 0047ffd5 JE 0x47ffdc */
    c->eip = 0x47ffd5u; recomp_jump(c, 0x47ffd7u); return;
}
__attribute__((noinline)) void fn_0047ffd7(X86 *RECOMP_CTX c) {
    {   /* 0047ffd7 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ffdcu);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x47ffd7u; recomp_jump(c, 0x47ffdcu); return;
}
__attribute__((noinline)) void fn_0047ffdc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0047ffdc MOV EAX,dword ptr [EBP] */
    {   /* 0047ffdf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ffe0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ffe5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47ffe0u; recomp_jump(c, 0x47ffe5u); return;
}
__attribute__((noinline)) void fn_0047ffe5(X86 *RECOMP_CTX c) {
    {   /* 0047ffe5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[5], (uint32_t)(0x0u));  /* 0047ffe6 MOV dword ptr [EBP],0x0 */
    {   /* 0047ffed CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47fff2u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47ffedu; recomp_jump(c, 0x47fff2u); return;
}
__attribute__((noinline)) void fn_0047fff2(X86 *RECOMP_CTX c) {
    {   /* 0047fff2 ADD ESP,0x8 */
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
    {   /* 0047fff5 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47fff5u; recomp_jump(c, 0x47fff7u); return;
}
__attribute__((noinline)) void fn_0047fff7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0047fff7 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0047fffa MOV EDX,dword ptr [ECX] */
    {   /* 0047fffc CALL dword ptr [EDX + 0x31c] */
        uint32_t t_ = rd32((c->r[2] + 0x31cu));
        c->r[4] -= 4; wr32(c->r[4], 0x480002u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47fffcu; recomp_jump(c, 0x480002u); return;
}
bool unit_0047ce87(X86* c, uint32_t va) {
    switch (va) {
    case 0x47ce87: fn_0047ce87(c); return true;
    case 0x47ce95: fn_0047ce95(c); return true;
    case 0x47ce9a: fn_0047ce9a(c); return true;
    case 0x47cea0: fn_0047cea0(c); return true;
    case 0x47ceac: fn_0047ceac(c); return true;
    case 0x47ceb6: fn_0047ceb6(c); return true;
    case 0x47cebd: fn_0047cebd(c); return true;
    case 0x47cec4: fn_0047cec4(c); return true;
    case 0x47cece: fn_0047cece(c); return true;
    case 0x47ced9: fn_0047ced9(c); return true;
    case 0x47cee1: fn_0047cee1(c); return true;
    case 0x47cef1: fn_0047cef1(c); return true;
    case 0x47cefc: fn_0047cefc(c); return true;
    case 0x47cf00: fn_0047cf00(c); return true;
    case 0x47cf0b: fn_0047cf0b(c); return true;
    case 0x47cf13: fn_0047cf13(c); return true;
    case 0x47cf1e: fn_0047cf1e(c); return true;
    case 0x47cf22: fn_0047cf22(c); return true;
    case 0x47cf2b: fn_0047cf2b(c); return true;
    case 0x47cf36: fn_0047cf36(c); return true;
    case 0x47cf3a: fn_0047cf3a(c); return true;
    case 0x47cf43: fn_0047cf43(c); return true;
    case 0x47cf4e: fn_0047cf4e(c); return true;
    case 0x47cf52: fn_0047cf52(c); return true;
    case 0x47cf57: fn_0047cf57(c); return true;
    case 0x47cf5c: fn_0047cf5c(c); return true;
    case 0x47cf67: fn_0047cf67(c); return true;
    case 0x47cf6b: fn_0047cf6b(c); return true;
    case 0x47cf70: fn_0047cf70(c); return true;
    case 0x47cf7a: fn_0047cf7a(c); return true;
    case 0x47cf82: fn_0047cf82(c); return true;
    case 0x47cf8a: fn_0047cf8a(c); return true;
    case 0x47cf9d: fn_0047cf9d(c); return true;
    case 0x47cfa5: fn_0047cfa5(c); return true;
    case 0x47cfac: fn_0047cfac(c); return true;
    case 0x47cfbf: fn_0047cfbf(c); return true;
    case 0x47cfc5: fn_0047cfc5(c); return true;
    case 0x47cfcc: fn_0047cfcc(c); return true;
    case 0x47cfd6: fn_0047cfd6(c); return true;
    case 0x47cfda: fn_0047cfda(c); return true;
    case 0x47cfea: fn_0047cfea(c); return true;
    case 0x47cfef: fn_0047cfef(c); return true;
    case 0x47cff4: fn_0047cff4(c); return true;
    case 0x47d00b: fn_0047d00b(c); return true;
    case 0x47d013: fn_0047d013(c); return true;
    case 0x47d020: fn_0047d020(c); return true;
    case 0x47d022: fn_0047d022(c); return true;
    case 0x47d027: fn_0047d027(c); return true;
    case 0x47d034: fn_0047d034(c); return true;
    case 0x47d036: fn_0047d036(c); return true;
    case 0x47d03b: fn_0047d03b(c); return true;
    case 0x47d044: fn_0047d044(c); return true;
    case 0x47d04b: fn_0047d04b(c); return true;
    case 0x47d054: fn_0047d054(c); return true;
    case 0x47d059: fn_0047d059(c); return true;
    case 0x47d063: fn_0047d063(c); return true;
    case 0x47d06e: fn_0047d06e(c); return true;
    case 0x47d076: fn_0047d076(c); return true;
    case 0x47d07a: fn_0047d07a(c); return true;
    case 0x47d083: fn_0047d083(c); return true;
    case 0x47d085: fn_0047d085(c); return true;
    case 0x47d089: fn_0047d089(c); return true;
    case 0x47d08f: fn_0047d08f(c); return true;
    case 0x47d099: fn_0047d099(c); return true;
    case 0x47d0ac: fn_0047d0ac(c); return true;
    case 0x47d0b5: fn_0047d0b5(c); return true;
    case 0x47d0b7: fn_0047d0b7(c); return true;
    case 0x47d0b9: fn_0047d0b9(c); return true;
    case 0x47d0c9: fn_0047d0c9(c); return true;
    case 0x47d0cf: fn_0047d0cf(c); return true;
    case 0x47d0d6: fn_0047d0d6(c); return true;
    case 0x47d0e0: fn_0047d0e0(c); return true;
    case 0x47d0eb: fn_0047d0eb(c); return true;
    case 0x47d0ef: fn_0047d0ef(c); return true;
    case 0x47d0f3: fn_0047d0f3(c); return true;
    case 0x47d101: fn_0047d101(c); return true;
    case 0x47d119: fn_0047d119(c); return true;
    case 0x47d11b: fn_0047d11b(c); return true;
    case 0x47d126: fn_0047d126(c); return true;
    case 0x47d12a: fn_0047d12a(c); return true;
    case 0x47d13b: fn_0047d13b(c); return true;
    case 0x47d140: fn_0047d140(c); return true;
    case 0x47d145: fn_0047d145(c); return true;
    case 0x47d15c: fn_0047d15c(c); return true;
    case 0x47d160: fn_0047d160(c); return true;
    case 0x47d162: fn_0047d162(c); return true;
    case 0x47d186: fn_0047d186(c); return true;
    case 0x47d19c: fn_0047d19c(c); return true;
    case 0x47d1a3: fn_0047d1a3(c); return true;
    case 0x47d1c4: fn_0047d1c4(c); return true;
    case 0x47d1e1: fn_0047d1e1(c); return true;
    case 0x47d1e3: fn_0047d1e3(c); return true;
    case 0x47d1f2: fn_0047d1f2(c); return true;
    case 0x47d1fd: fn_0047d1fd(c); return true;
    case 0x47d210: fn_0047d210(c); return true;
    case 0x47d21b: fn_0047d21b(c); return true;
    case 0x47d223: fn_0047d223(c); return true;
    case 0x47d250: fn_0047d250(c); return true;
    case 0x47d258: fn_0047d258(c); return true;
    case 0x47d269: fn_0047d269(c); return true;
    case 0x47d271: fn_0047d271(c); return true;
    case 0x47d275: fn_0047d275(c); return true;
    case 0x47d287: fn_0047d287(c); return true;
    case 0x47d2a0: fn_0047d2a0(c); return true;
    case 0x47d2af: fn_0047d2af(c); return true;
    case 0x47d2c0: fn_0047d2c0(c); return true;
    case 0x47d2d8: fn_0047d2d8(c); return true;
    case 0x47d2df: fn_0047d2df(c); return true;
    case 0x47d2e4: fn_0047d2e4(c); return true;
    case 0x47d2f0: fn_0047d2f0(c); return true;
    case 0x47d2fa: fn_0047d2fa(c); return true;
    case 0x47d313: fn_0047d313(c); return true;
    case 0x47d319: fn_0047d319(c); return true;
    case 0x47d320: fn_0047d320(c); return true;
    case 0x47d32f: fn_0047d32f(c); return true;
    case 0x47d34a: fn_0047d34a(c); return true;
    case 0x47d35b: fn_0047d35b(c); return true;
    case 0x47d370: fn_0047d370(c); return true;
    case 0x47d376: fn_0047d376(c); return true;
    case 0x47d37e: fn_0047d37e(c); return true;
    case 0x47d382: fn_0047d382(c); return true;
    case 0x47d388: fn_0047d388(c); return true;
    case 0x47d390: fn_0047d390(c); return true;
    case 0x47d399: fn_0047d399(c); return true;
    case 0x47d3a0: fn_0047d3a0(c); return true;
    case 0x47d3af: fn_0047d3af(c); return true;
    case 0x47d3bd: fn_0047d3bd(c); return true;
    case 0x47d3c3: fn_0047d3c3(c); return true;
    case 0x47d3c9: fn_0047d3c9(c); return true;
    case 0x47d3cf: fn_0047d3cf(c); return true;
    case 0x47d400: fn_0047d400(c); return true;
    case 0x47d423: fn_0047d423(c); return true;
    case 0x47d42a: fn_0047d42a(c); return true;
    case 0x47d439: fn_0047d439(c); return true;
    case 0x47d43d: fn_0047d43d(c); return true;
    case 0x47d448: fn_0047d448(c); return true;
    case 0x47d460: fn_0047d460(c); return true;
    case 0x47d470: fn_0047d470(c); return true;
    case 0x47d481: fn_0047d481(c); return true;
    case 0x47d488: fn_0047d488(c); return true;
    case 0x47d4a4: fn_0047d4a4(c); return true;
    case 0x47d4c0: fn_0047d4c0(c); return true;
    case 0x47d4c9: fn_0047d4c9(c); return true;
    case 0x47d4ce: fn_0047d4ce(c); return true;
    case 0x47d4d6: fn_0047d4d6(c); return true;
    case 0x47d4f0: fn_0047d4f0(c); return true;
    case 0x47d523: fn_0047d523(c); return true;
    case 0x47d52c: fn_0047d52c(c); return true;
    case 0x47d533: fn_0047d533(c); return true;
    case 0x47d535: fn_0047d535(c); return true;
    case 0x47d53d: fn_0047d53d(c); return true;
    case 0x47d540: fn_0047d540(c); return true;
    case 0x47d544: fn_0047d544(c); return true;
    case 0x47d54b: fn_0047d54b(c); return true;
    case 0x47d55a: fn_0047d55a(c); return true;
    case 0x47d561: fn_0047d561(c); return true;
    case 0x47d565: fn_0047d565(c); return true;
    case 0x47d567: fn_0047d567(c); return true;
    case 0x47d579: fn_0047d579(c); return true;
    case 0x47d57d: fn_0047d57d(c); return true;
    case 0x47d584: fn_0047d584(c); return true;
    case 0x47d58c: fn_0047d58c(c); return true;
    case 0x47d590: fn_0047d590(c); return true;
    case 0x47d597: fn_0047d597(c); return true;
    case 0x47d59e: fn_0047d59e(c); return true;
    case 0x47d5a8: fn_0047d5a8(c); return true;
    case 0x47d5af: fn_0047d5af(c); return true;
    case 0x47d5b1: fn_0047d5b1(c); return true;
    case 0x47d5b5: fn_0047d5b5(c); return true;
    case 0x47d5bc: fn_0047d5bc(c); return true;
    case 0x47d5e0: fn_0047d5e0(c); return true;
    case 0x47d5e7: fn_0047d5e7(c); return true;
    case 0x47d5e8: fn_0047d5e8(c); return true;
    case 0x47d5ee: fn_0047d5ee(c); return true;
    case 0x47d5fa: fn_0047d5fa(c); return true;
    case 0x47d5fe: fn_0047d5fe(c); return true;
    case 0x47d606: fn_0047d606(c); return true;
    case 0x47d60a: fn_0047d60a(c); return true;
    case 0x47d60b: fn_0047d60b(c); return true;
    case 0x47d610: fn_0047d610(c); return true;
    case 0x47d61a: fn_0047d61a(c); return true;
    case 0x47d620: fn_0047d620(c); return true;
    case 0x47d626: fn_0047d626(c); return true;
    case 0x47d62f: fn_0047d62f(c); return true;
    case 0x47d633: fn_0047d633(c); return true;
    case 0x47d63c: fn_0047d63c(c); return true;
    case 0x47d640: fn_0047d640(c); return true;
    case 0x47d647: fn_0047d647(c); return true;
    case 0x47d64c: fn_0047d64c(c); return true;
    case 0x47d653: fn_0047d653(c); return true;
    case 0x47d654: fn_0047d654(c); return true;
    case 0x47d660: fn_0047d660(c); return true;
    case 0x47d66a: fn_0047d66a(c); return true;
    case 0x47d670: fn_0047d670(c); return true;
    case 0x47d676: fn_0047d676(c); return true;
    case 0x47d67f: fn_0047d67f(c); return true;
    case 0x47d683: fn_0047d683(c); return true;
    case 0x47d68a: fn_0047d68a(c); return true;
    case 0x47d68f: fn_0047d68f(c); return true;
    case 0x47d696: fn_0047d696(c); return true;
    case 0x47d697: fn_0047d697(c); return true;
    case 0x47d6a0: fn_0047d6a0(c); return true;
    case 0x47d6ad: fn_0047d6ad(c); return true;
    case 0x47d6b0: fn_0047d6b0(c); return true;
    case 0x47d6b6: fn_0047d6b6(c); return true;
    case 0x47d6bf: fn_0047d6bf(c); return true;
    case 0x47d6c3: fn_0047d6c3(c); return true;
    case 0x47d6c4: fn_0047d6c4(c); return true;
    case 0x47d6ce: fn_0047d6ce(c); return true;
    case 0x47d6d3: fn_0047d6d3(c); return true;
    case 0x47d6da: fn_0047d6da(c); return true;
    case 0x47d6e0: fn_0047d6e0(c); return true;
    case 0x47d6e7: fn_0047d6e7(c); return true;
    case 0x47d6ef: fn_0047d6ef(c); return true;
    case 0x47d6f3: fn_0047d6f3(c); return true;
    case 0x47d6fb: fn_0047d6fb(c); return true;
    case 0x47d6ff: fn_0047d6ff(c); return true;
    case 0x47d703: fn_0047d703(c); return true;
    case 0x47d704: fn_0047d704(c); return true;
    case 0x47d710: fn_0047d710(c); return true;
    case 0x47d717: fn_0047d717(c); return true;
    case 0x47d71d: fn_0047d71d(c); return true;
    case 0x47d722: fn_0047d722(c); return true;
    case 0x47d726: fn_0047d726(c); return true;
    case 0x47d72d: fn_0047d72d(c); return true;
    case 0x47d731: fn_0047d731(c); return true;
    case 0x47d740: fn_0047d740(c); return true;
    case 0x47d748: fn_0047d748(c); return true;
    case 0x47d74e: fn_0047d74e(c); return true;
    case 0x47d755: fn_0047d755(c); return true;
    case 0x47d759: fn_0047d759(c); return true;
    case 0x47d762: fn_0047d762(c); return true;
    case 0x47d766: fn_0047d766(c); return true;
    case 0x47d76d: fn_0047d76d(c); return true;
    case 0x47d772: fn_0047d772(c); return true;
    case 0x47d780: fn_0047d780(c); return true;
    case 0x47d78a: fn_0047d78a(c); return true;
    case 0x47d790: fn_0047d790(c); return true;
    case 0x47d796: fn_0047d796(c); return true;
    case 0x47d79d: fn_0047d79d(c); return true;
    case 0x47d7a1: fn_0047d7a1(c); return true;
    case 0x47d7a8: fn_0047d7a8(c); return true;
    case 0x47d7ad: fn_0047d7ad(c); return true;
    case 0x47d7b4: fn_0047d7b4(c); return true;
    case 0x47d7b5: fn_0047d7b5(c); return true;
    case 0x47d7c0: fn_0047d7c0(c); return true;
    case 0x47d7ca: fn_0047d7ca(c); return true;
    case 0x47d7d0: fn_0047d7d0(c); return true;
    case 0x47d7d6: fn_0047d7d6(c); return true;
    case 0x47d7dd: fn_0047d7dd(c); return true;
    case 0x47d7e1: fn_0047d7e1(c); return true;
    case 0x47d7e8: fn_0047d7e8(c); return true;
    case 0x47d7ed: fn_0047d7ed(c); return true;
    case 0x47d7f4: fn_0047d7f4(c); return true;
    case 0x47d7f5: fn_0047d7f5(c); return true;
    case 0x47d800: fn_0047d800(c); return true;
    case 0x47d807: fn_0047d807(c); return true;
    case 0x47d80d: fn_0047d80d(c); return true;
    case 0x47d812: fn_0047d812(c); return true;
    case 0x47d816: fn_0047d816(c); return true;
    case 0x47d81d: fn_0047d81d(c); return true;
    case 0x47d821: fn_0047d821(c); return true;
    case 0x47d830: fn_0047d830(c); return true;
    case 0x47d83e: fn_0047d83e(c); return true;
    case 0x47d840: fn_0047d840(c); return true;
    case 0x47d846: fn_0047d846(c); return true;
    case 0x47d84d: fn_0047d84d(c); return true;
    case 0x47d851: fn_0047d851(c); return true;
    case 0x47d858: fn_0047d858(c); return true;
    case 0x47d864: fn_0047d864(c); return true;
    case 0x47d86b: fn_0047d86b(c); return true;
    case 0x47d874: fn_0047d874(c); return true;
    case 0x47d877: fn_0047d877(c); return true;
    case 0x47d87e: fn_0047d87e(c); return true;
    case 0x47d87f: fn_0047d87f(c); return true;
    case 0x47d890: fn_0047d890(c); return true;
    case 0x47d8ac: fn_0047d8ac(c); return true;
    case 0x47d8b9: fn_0047d8b9(c); return true;
    case 0x47d8c3: fn_0047d8c3(c); return true;
    case 0x47d8cd: fn_0047d8cd(c); return true;
    case 0x47d8d4: fn_0047d8d4(c); return true;
    case 0x47d8e7: fn_0047d8e7(c); return true;
    case 0x47d8ed: fn_0047d8ed(c); return true;
    case 0x47d8f2: fn_0047d8f2(c); return true;
    case 0x47d8f8: fn_0047d8f8(c); return true;
    case 0x47d8fd: fn_0047d8fd(c); return true;
    case 0x47d908: fn_0047d908(c); return true;
    case 0x47d914: fn_0047d914(c); return true;
    case 0x47d91a: fn_0047d91a(c); return true;
    case 0x47d92d: fn_0047d92d(c); return true;
    case 0x47d936: fn_0047d936(c); return true;
    case 0x47d93a: fn_0047d93a(c); return true;
    case 0x47d941: fn_0047d941(c); return true;
    case 0x47d94d: fn_0047d94d(c); return true;
    case 0x47d959: fn_0047d959(c); return true;
    case 0x47d961: fn_0047d961(c); return true;
    case 0x47d968: fn_0047d968(c); return true;
    case 0x47d974: fn_0047d974(c); return true;
    case 0x47d980: fn_0047d980(c); return true;
    case 0x47d98c: fn_0047d98c(c); return true;
    case 0x47d992: fn_0047d992(c); return true;
    case 0x47d9a0: fn_0047d9a0(c); return true;
    case 0x47d9ba: fn_0047d9ba(c); return true;
    case 0x47d9c1: fn_0047d9c1(c); return true;
    case 0x47d9c7: fn_0047d9c7(c); return true;
    case 0x47d9cd: fn_0047d9cd(c); return true;
    case 0x47d9d4: fn_0047d9d4(c); return true;
    case 0x47d9d8: fn_0047d9d8(c); return true;
    case 0x47d9df: fn_0047d9df(c); return true;
    case 0x47d9e4: fn_0047d9e4(c); return true;
    case 0x47d9ea: fn_0047d9ea(c); return true;
    case 0x47d9f0: fn_0047d9f0(c); return true;
    case 0x47da0c: fn_0047da0c(c); return true;
    case 0x47da15: fn_0047da15(c); return true;
    case 0x47da1b: fn_0047da1b(c); return true;
    case 0x47da21: fn_0047da21(c); return true;
    case 0x47da28: fn_0047da28(c); return true;
    case 0x47da37: fn_0047da37(c); return true;
    case 0x47da43: fn_0047da43(c); return true;
    case 0x47da52: fn_0047da52(c); return true;
    case 0x47da61: fn_0047da61(c); return true;
    case 0x47da70: fn_0047da70(c); return true;
    case 0x47da96: fn_0047da96(c); return true;
    case 0x47da9c: fn_0047da9c(c); return true;
    case 0x47daa2: fn_0047daa2(c); return true;
    case 0x47daaa: fn_0047daaa(c); return true;
    case 0x47dabe: fn_0047dabe(c); return true;
    case 0x47dac5: fn_0047dac5(c); return true;
    case 0x47dad8: fn_0047dad8(c); return true;
    case 0x47dadf: fn_0047dadf(c); return true;
    case 0x47dae3: fn_0047dae3(c); return true;
    case 0x47dae5: fn_0047dae5(c); return true;
    case 0x47daf5: fn_0047daf5(c); return true;
    case 0x47dafa: fn_0047dafa(c); return true;
    case 0x47db01: fn_0047db01(c); return true;
    case 0x47db08: fn_0047db08(c); return true;
    case 0x47db1f: fn_0047db1f(c); return true;
    case 0x47db33: fn_0047db33(c); return true;
    case 0x47db37: fn_0047db37(c); return true;
    case 0x47db3f: fn_0047db3f(c); return true;
    case 0x47db53: fn_0047db53(c); return true;
    case 0x47db59: fn_0047db59(c); return true;
    case 0x47db5f: fn_0047db5f(c); return true;
    case 0x47db65: fn_0047db65(c); return true;
    case 0x47db6d: fn_0047db6d(c); return true;
    case 0x47db90: fn_0047db90(c); return true;
    case 0x47db97: fn_0047db97(c); return true;
    case 0x47db9d: fn_0047db9d(c); return true;
    case 0x47dba4: fn_0047dba4(c); return true;
    case 0x47dba8: fn_0047dba8(c); return true;
    case 0x47dbb0: fn_0047dbb0(c); return true;
    case 0x47dbc0: fn_0047dbc0(c); return true;
    case 0x47dbc9: fn_0047dbc9(c); return true;
    case 0x47dbcf: fn_0047dbcf(c); return true;
    case 0x47dbd4: fn_0047dbd4(c); return true;
    case 0x47dbd7: fn_0047dbd7(c); return true;
    case 0x47dbe0: fn_0047dbe0(c); return true;
    case 0x47dbe6: fn_0047dbe6(c); return true;
    case 0x47dbed: fn_0047dbed(c); return true;
    case 0x47dbf4: fn_0047dbf4(c); return true;
    case 0x47dbf8: fn_0047dbf8(c); return true;
    case 0x47dc04: fn_0047dc04(c); return true;
    case 0x47dc05: fn_0047dc05(c); return true;
    case 0x47dc10: fn_0047dc10(c); return true;
    case 0x47dc1d: fn_0047dc1d(c); return true;
    case 0x47dc23: fn_0047dc23(c); return true;
    case 0x47dc2a: fn_0047dc2a(c); return true;
    case 0x47dc2e: fn_0047dc2e(c); return true;
    case 0x47dc38: fn_0047dc38(c); return true;
    case 0x47dc4f: fn_0047dc4f(c); return true;
    case 0x47dc56: fn_0047dc56(c); return true;
    case 0x47dc5d: fn_0047dc5d(c); return true;
    case 0x47dc60: fn_0047dc60(c); return true;
    case 0x47dd80: fn_0047dd80(c); return true;
    case 0x47dd8e: fn_0047dd8e(c); return true;
    case 0x47dd94: fn_0047dd94(c); return true;
    case 0x47dd9b: fn_0047dd9b(c); return true;
    case 0x47dd9f: fn_0047dd9f(c); return true;
    case 0x47dda6: fn_0047dda6(c); return true;
    case 0x47ddac: fn_0047ddac(c); return true;
    case 0x47ddb6: fn_0047ddb6(c); return true;
    case 0x47ddcd: fn_0047ddcd(c); return true;
    case 0x47ddd4: fn_0047ddd4(c); return true;
    case 0x47dddb: fn_0047dddb(c); return true;
    case 0x47dde4: fn_0047dde4(c); return true;
    case 0x47ddeb: fn_0047ddeb(c); return true;
    case 0x47de00: fn_0047de00(c); return true;
    case 0x47de09: fn_0047de09(c); return true;
    case 0x47de10: fn_0047de10(c); return true;
    case 0x47de17: fn_0047de17(c); return true;
    case 0x47de1b: fn_0047de1b(c); return true;
    case 0x47de24: fn_0047de24(c); return true;
    case 0x47de29: fn_0047de29(c); return true;
    case 0x47de30: fn_0047de30(c); return true;
    case 0x47de36: fn_0047de36(c); return true;
    case 0x47de3d: fn_0047de3d(c); return true;
    case 0x47de44: fn_0047de44(c); return true;
    case 0x47de48: fn_0047de48(c); return true;
    case 0x47de54: fn_0047de54(c); return true;
    case 0x47de59: fn_0047de59(c); return true;
    case 0x47de5a: fn_0047de5a(c); return true;
    case 0x47de60: fn_0047de60(c); return true;
    case 0x47de66: fn_0047de66(c); return true;
    case 0x47de6d: fn_0047de6d(c); return true;
    case 0x47de74: fn_0047de74(c); return true;
    case 0x47de78: fn_0047de78(c); return true;
    case 0x47de7f: fn_0047de7f(c); return true;
    case 0x47de85: fn_0047de85(c); return true;
    case 0x47de86: fn_0047de86(c); return true;
    case 0x47de90: fn_0047de90(c); return true;
    case 0x47de98: fn_0047de98(c); return true;
    case 0x47dea0: fn_0047dea0(c); return true;
    case 0x47dea6: fn_0047dea6(c); return true;
    case 0x47deac: fn_0047deac(c); return true;
    case 0x47deb0: fn_0047deb0(c); return true;
    case 0x47deb7: fn_0047deb7(c); return true;
    case 0x47debe: fn_0047debe(c); return true;
    case 0x47ded0: fn_0047ded0(c); return true;
    case 0x47ded9: fn_0047ded9(c); return true;
    case 0x47dee0: fn_0047dee0(c); return true;
    case 0x47dee6: fn_0047dee6(c); return true;
    case 0x47deee: fn_0047deee(c); return true;
    case 0x47def2: fn_0047def2(c); return true;
    case 0x47def9: fn_0047def9(c); return true;
    case 0x47df01: fn_0047df01(c); return true;
    case 0x47df0a: fn_0047df0a(c); return true;
    case 0x47df0e: fn_0047df0e(c); return true;
    case 0x47df15: fn_0047df15(c); return true;
    case 0x47df19: fn_0047df19(c); return true;
    case 0x47df30: fn_0047df30(c); return true;
    case 0x47df38: fn_0047df38(c); return true;
    case 0x47df3e: fn_0047df3e(c); return true;
    case 0x47df45: fn_0047df45(c); return true;
    case 0x47df49: fn_0047df49(c); return true;
    case 0x47df50: fn_0047df50(c); return true;
    case 0x47df55: fn_0047df55(c); return true;
    case 0x47df60: fn_0047df60(c); return true;
    case 0x47df68: fn_0047df68(c); return true;
    case 0x47df6e: fn_0047df6e(c); return true;
    case 0x47df75: fn_0047df75(c); return true;
    case 0x47df79: fn_0047df79(c); return true;
    case 0x47df80: fn_0047df80(c); return true;
    case 0x47df85: fn_0047df85(c); return true;
    case 0x47df90: fn_0047df90(c); return true;
    case 0x47dfb2: fn_0047dfb2(c); return true;
    case 0x47dfbe: fn_0047dfbe(c); return true;
    case 0x47dfc9: fn_0047dfc9(c); return true;
    case 0x47dfdb: fn_0047dfdb(c); return true;
    case 0x47dfe5: fn_0047dfe5(c); return true;
    case 0x47dfe7: fn_0047dfe7(c); return true;
    case 0x47dff1: fn_0047dff1(c); return true;
    case 0x47dfff: fn_0047dfff(c); return true;
    case 0x47e008: fn_0047e008(c); return true;
    case 0x47e01b: fn_0047e01b(c); return true;
    case 0x47e027: fn_0047e027(c); return true;
    case 0x47e031: fn_0047e031(c); return true;
    case 0x47e03d: fn_0047e03d(c); return true;
    case 0x47e043: fn_0047e043(c); return true;
    case 0x47e066: fn_0047e066(c); return true;
    case 0x47e070: fn_0047e070(c); return true;
    case 0x47e07a: fn_0047e07a(c); return true;
    case 0x47e080: fn_0047e080(c); return true;
    case 0x47e089: fn_0047e089(c); return true;
    case 0x47e091: fn_0047e091(c); return true;
    case 0x47e09d: fn_0047e09d(c); return true;
    case 0x47e0ad: fn_0047e0ad(c); return true;
    case 0x47e0b8: fn_0047e0b8(c); return true;
    case 0x47e0c8: fn_0047e0c8(c); return true;
    case 0x47e0d5: fn_0047e0d5(c); return true;
    case 0x47e0f3: fn_0047e0f3(c); return true;
    case 0x47e0fd: fn_0047e0fd(c); return true;
    case 0x47e107: fn_0047e107(c); return true;
    case 0x47e10d: fn_0047e10d(c); return true;
    case 0x47e110: fn_0047e110(c); return true;
    case 0x47e114: fn_0047e114(c); return true;
    case 0x47e120: fn_0047e120(c); return true;
    case 0x47e140: fn_0047e140(c); return true;
    case 0x47e15b: fn_0047e15b(c); return true;
    case 0x47e16e: fn_0047e16e(c); return true;
    case 0x47e17e: fn_0047e17e(c); return true;
    case 0x47e187: fn_0047e187(c); return true;
    case 0x47e191: fn_0047e191(c); return true;
    case 0x47e1a0: fn_0047e1a0(c); return true;
    case 0x47e1a6: fn_0047e1a6(c); return true;
    case 0x47e1bd: fn_0047e1bd(c); return true;
    case 0x47e1c7: fn_0047e1c7(c); return true;
    case 0x47e1d0: fn_0047e1d0(c); return true;
    case 0x47e1d8: fn_0047e1d8(c); return true;
    case 0x47e201: fn_0047e201(c); return true;
    case 0x47e207: fn_0047e207(c); return true;
    case 0x47e211: fn_0047e211(c); return true;
    case 0x47e21a: fn_0047e21a(c); return true;
    case 0x47e235: fn_0047e235(c); return true;
    case 0x47e23b: fn_0047e23b(c); return true;
    case 0x47e250: fn_0047e250(c); return true;
    case 0x47e25b: fn_0047e25b(c); return true;
    case 0x47e261: fn_0047e261(c); return true;
    case 0x47e268: fn_0047e268(c); return true;
    case 0x47e26c: fn_0047e26c(c); return true;
    case 0x47e273: fn_0047e273(c); return true;
    case 0x47e277: fn_0047e277(c); return true;
    case 0x47e279: fn_0047e279(c); return true;
    case 0x47e290: fn_0047e290(c); return true;
    case 0x47e299: fn_0047e299(c); return true;
    case 0x47e29d: fn_0047e29d(c); return true;
    case 0x47e2b1: fn_0047e2b1(c); return true;
    case 0x47e2b8: fn_0047e2b8(c); return true;
    case 0x47e2bf: fn_0047e2bf(c); return true;
    case 0x47e2c7: fn_0047e2c7(c); return true;
    case 0x47e2cb: fn_0047e2cb(c); return true;
    case 0x47e2d0: fn_0047e2d0(c); return true;
    case 0x47e2de: fn_0047e2de(c); return true;
    case 0x47e2e1: fn_0047e2e1(c); return true;
    case 0x47e2e8: fn_0047e2e8(c); return true;
    case 0x47e2ed: fn_0047e2ed(c); return true;
    case 0x47e2ef: fn_0047e2ef(c); return true;
    case 0x47e300: fn_0047e300(c); return true;
    case 0x47e317: fn_0047e317(c); return true;
    case 0x47e31e: fn_0047e31e(c); return true;
    case 0x47e329: fn_0047e329(c); return true;
    case 0x47e330: fn_0047e330(c); return true;
    case 0x47e337: fn_0047e337(c); return true;
    case 0x47e33c: fn_0047e33c(c); return true;
    case 0x47e33f: fn_0047e33f(c); return true;
    case 0x47e343: fn_0047e343(c); return true;
    case 0x47e34a: fn_0047e34a(c); return true;
    case 0x47e350: fn_0047e350(c); return true;
    case 0x47e355: fn_0047e355(c); return true;
    case 0x47e360: fn_0047e360(c); return true;
    case 0x47e388: fn_0047e388(c); return true;
    case 0x47e3a1: fn_0047e3a1(c); return true;
    case 0x47e3ba: fn_0047e3ba(c); return true;
    case 0x47e3d5: fn_0047e3d5(c); return true;
    case 0x47e3dc: fn_0047e3dc(c); return true;
    case 0x47e3e1: fn_0047e3e1(c); return true;
    case 0x47e3e3: fn_0047e3e3(c); return true;
    case 0x47e3eb: fn_0047e3eb(c); return true;
    case 0x47e3f3: fn_0047e3f3(c); return true;
    case 0x47e3fc: fn_0047e3fc(c); return true;
    case 0x47e400: fn_0047e400(c); return true;
    case 0x47e414: fn_0047e414(c); return true;
    case 0x47e420: fn_0047e420(c); return true;
    case 0x47e430: fn_0047e430(c); return true;
    case 0x47e451: fn_0047e451(c); return true;
    case 0x47e46c: fn_0047e46c(c); return true;
    case 0x47e472: fn_0047e472(c); return true;
    case 0x47e485: fn_0047e485(c); return true;
    case 0x47e48e: fn_0047e48e(c); return true;
    case 0x47e497: fn_0047e497(c); return true;
    case 0x47e4a5: fn_0047e4a5(c); return true;
    case 0x47e4b1: fn_0047e4b1(c); return true;
    case 0x47e4b9: fn_0047e4b9(c); return true;
    case 0x47e4c3: fn_0047e4c3(c); return true;
    case 0x47e4e1: fn_0047e4e1(c); return true;
    case 0x47e4ea: fn_0047e4ea(c); return true;
    case 0x47e4f0: fn_0047e4f0(c); return true;
    case 0x47e4fb: fn_0047e4fb(c); return true;
    case 0x47e503: fn_0047e503(c); return true;
    case 0x47e50e: fn_0047e50e(c); return true;
    case 0x47e510: fn_0047e510(c); return true;
    case 0x47e515: fn_0047e515(c); return true;
    case 0x47e536: fn_0047e536(c); return true;
    case 0x47e53b: fn_0047e53b(c); return true;
    case 0x47e540: fn_0047e540(c); return true;
    case 0x47e549: fn_0047e549(c); return true;
    case 0x47e565: fn_0047e565(c); return true;
    case 0x47e572: fn_0047e572(c); return true;
    case 0x47e584: fn_0047e584(c); return true;
    case 0x47e5a2: fn_0047e5a2(c); return true;
    case 0x47e5aa: fn_0047e5aa(c); return true;
    case 0x47e5b2: fn_0047e5b2(c); return true;
    case 0x47e5c2: fn_0047e5c2(c); return true;
    case 0x47e5e5: fn_0047e5e5(c); return true;
    case 0x47e5ea: fn_0047e5ea(c); return true;
    case 0x47e5f3: fn_0047e5f3(c); return true;
    case 0x47e600: fn_0047e600(c); return true;
    case 0x47e610: fn_0047e610(c); return true;
    case 0x47e612: fn_0047e612(c); return true;
    case 0x47e61b: fn_0047e61b(c); return true;
    case 0x47e636: fn_0047e636(c); return true;
    case 0x47e63c: fn_0047e63c(c); return true;
    case 0x47e64f: fn_0047e64f(c); return true;
    case 0x47e65c: fn_0047e65c(c); return true;
    case 0x47e661: fn_0047e661(c); return true;
    case 0x47e669: fn_0047e669(c); return true;
    case 0x47e670: fn_0047e670(c); return true;
    case 0x47e67c: fn_0047e67c(c); return true;
    case 0x47e682: fn_0047e682(c); return true;
    case 0x47e68f: fn_0047e68f(c); return true;
    case 0x47e691: fn_0047e691(c); return true;
    case 0x47e695: fn_0047e695(c); return true;
    case 0x47e6a0: fn_0047e6a0(c); return true;
    case 0x47e6b4: fn_0047e6b4(c); return true;
    case 0x47e6cd: fn_0047e6cd(c); return true;
    case 0x47e6d8: fn_0047e6d8(c); return true;
    case 0x47e6e9: fn_0047e6e9(c); return true;
    case 0x47e6fd: fn_0047e6fd(c); return true;
    case 0x47e719: fn_0047e719(c); return true;
    case 0x47e730: fn_0047e730(c); return true;
    case 0x47e743: fn_0047e743(c); return true;
    case 0x47e74b: fn_0047e74b(c); return true;
    case 0x47e754: fn_0047e754(c); return true;
    case 0x47e761: fn_0047e761(c); return true;
    case 0x47e76f: fn_0047e76f(c); return true;
    case 0x47e77c: fn_0047e77c(c); return true;
    case 0x47e78f: fn_0047e78f(c); return true;
    case 0x47e79b: fn_0047e79b(c); return true;
    case 0x47e7a5: fn_0047e7a5(c); return true;
    case 0x47e7b4: fn_0047e7b4(c); return true;
    case 0x47e7ba: fn_0047e7ba(c); return true;
    case 0x47e7cc: fn_0047e7cc(c); return true;
    case 0x47e7df: fn_0047e7df(c); return true;
    case 0x47e7f2: fn_0047e7f2(c); return true;
    case 0x47e802: fn_0047e802(c); return true;
    case 0x47e80f: fn_0047e80f(c); return true;
    case 0x47e823: fn_0047e823(c); return true;
    case 0x47e82d: fn_0047e82d(c); return true;
    case 0x47e837: fn_0047e837(c); return true;
    case 0x47e841: fn_0047e841(c); return true;
    case 0x47e847: fn_0047e847(c); return true;
    case 0x47e84e: fn_0047e84e(c); return true;
    case 0x47e85d: fn_0047e85d(c); return true;
    case 0x47e869: fn_0047e869(c); return true;
    case 0x47e871: fn_0047e871(c); return true;
    case 0x47e87f: fn_0047e87f(c); return true;
    case 0x47e88c: fn_0047e88c(c); return true;
    case 0x47e899: fn_0047e899(c); return true;
    case 0x47e8a3: fn_0047e8a3(c); return true;
    case 0x47e8af: fn_0047e8af(c); return true;
    case 0x47e8b5: fn_0047e8b5(c); return true;
    case 0x47e8e6: fn_0047e8e6(c); return true;
    case 0x47e8ec: fn_0047e8ec(c); return true;
    case 0x47e8f8: fn_0047e8f8(c); return true;
    case 0x47e904: fn_0047e904(c); return true;
    case 0x47e90c: fn_0047e90c(c); return true;
    case 0x47e91f: fn_0047e91f(c); return true;
    case 0x47e930: fn_0047e930(c); return true;
    case 0x47e955: fn_0047e955(c); return true;
    case 0x47e96e: fn_0047e96e(c); return true;
    case 0x47e987: fn_0047e987(c); return true;
    case 0x47e98e: fn_0047e98e(c); return true;
    case 0x47e997: fn_0047e997(c); return true;
    case 0x47e9a2: fn_0047e9a2(c); return true;
    case 0x47e9ae: fn_0047e9ae(c); return true;
    case 0x47e9b4: fn_0047e9b4(c); return true;
    case 0x47e9c5: fn_0047e9c5(c); return true;
    case 0x47e9c9: fn_0047e9c9(c); return true;
    case 0x47e9cd: fn_0047e9cd(c); return true;
    case 0x47e9d5: fn_0047e9d5(c); return true;
    case 0x47e9dc: fn_0047e9dc(c); return true;
    case 0x47e9e0: fn_0047e9e0(c); return true;
    case 0x47e9e7: fn_0047e9e7(c); return true;
    case 0x47e9f6: fn_0047e9f6(c); return true;
    case 0x47ea09: fn_0047ea09(c); return true;
    case 0x47ea20: fn_0047ea20(c); return true;
    case 0x47ea46: fn_0047ea46(c); return true;
    case 0x47ea4d: fn_0047ea4d(c); return true;
    case 0x47ea60: fn_0047ea60(c); return true;
    case 0x47ea67: fn_0047ea67(c); return true;
    case 0x47ea6b: fn_0047ea6b(c); return true;
    case 0x47ea6d: fn_0047ea6d(c); return true;
    case 0x47ea83: fn_0047ea83(c); return true;
    case 0x47ea88: fn_0047ea88(c); return true;
    case 0x47ea8f: fn_0047ea8f(c); return true;
    case 0x47ea96: fn_0047ea96(c); return true;
    case 0x47eaad: fn_0047eaad(c); return true;
    case 0x47eac1: fn_0047eac1(c); return true;
    case 0x47eac5: fn_0047eac5(c); return true;
    case 0x47eacd: fn_0047eacd(c); return true;
    case 0x47eae1: fn_0047eae1(c); return true;
    case 0x47eaed: fn_0047eaed(c); return true;
    case 0x47eaf1: fn_0047eaf1(c); return true;
    case 0x47eaf7: fn_0047eaf7(c); return true;
    case 0x47eafd: fn_0047eafd(c); return true;
    case 0x47eb05: fn_0047eb05(c); return true;
    case 0x47eb09: fn_0047eb09(c); return true;
    case 0x47eb10: fn_0047eb10(c); return true;
    case 0x47eb24: fn_0047eb24(c); return true;
    case 0x47eb2c: fn_0047eb2c(c); return true;
    case 0x47eb34: fn_0047eb34(c); return true;
    case 0x47eb3c: fn_0047eb3c(c); return true;
    case 0x47eb50: fn_0047eb50(c); return true;
    case 0x47eb5f: fn_0047eb5f(c); return true;
    case 0x47eb66: fn_0047eb66(c); return true;
    case 0x47eb6d: fn_0047eb6d(c); return true;
    case 0x47eb71: fn_0047eb71(c); return true;
    case 0x47eb76: fn_0047eb76(c); return true;
    case 0x47eb7e: fn_0047eb7e(c); return true;
    case 0x47eb85: fn_0047eb85(c); return true;
    case 0x47eb89: fn_0047eb89(c); return true;
    case 0x47eb98: fn_0047eb98(c); return true;
    case 0x47eba0: fn_0047eba0(c); return true;
    case 0x47eba8: fn_0047eba8(c); return true;
    case 0x47ebad: fn_0047ebad(c); return true;
    case 0x47ebb5: fn_0047ebb5(c); return true;
    case 0x47ebbb: fn_0047ebbb(c); return true;
    case 0x47ebc1: fn_0047ebc1(c); return true;
    case 0x47ebc8: fn_0047ebc8(c); return true;
    case 0x47ebcc: fn_0047ebcc(c); return true;
    case 0x47ebd4: fn_0047ebd4(c); return true;
    case 0x47ebdc: fn_0047ebdc(c); return true;
    case 0x47ebe5: fn_0047ebe5(c); return true;
    case 0x47ebee: fn_0047ebee(c); return true;
    case 0x47ebff: fn_0047ebff(c); return true;
    case 0x47ec05: fn_0047ec05(c); return true;
    case 0x47ec0b: fn_0047ec0b(c); return true;
    case 0x47ec12: fn_0047ec12(c); return true;
    case 0x47ec16: fn_0047ec16(c); return true;
    case 0x47ec1d: fn_0047ec1d(c); return true;
    case 0x47ec21: fn_0047ec21(c); return true;
    case 0x47ec2f: fn_0047ec2f(c); return true;
    case 0x47ec38: fn_0047ec38(c); return true;
    case 0x47ec3c: fn_0047ec3c(c); return true;
    case 0x47ec49: fn_0047ec49(c); return true;
    case 0x47ec51: fn_0047ec51(c); return true;
    case 0x47ec5a: fn_0047ec5a(c); return true;
    case 0x47ec67: fn_0047ec67(c); return true;
    case 0x47ec71: fn_0047ec71(c); return true;
    case 0x47ec75: fn_0047ec75(c); return true;
    case 0x47ec77: fn_0047ec77(c); return true;
    case 0x47ec84: fn_0047ec84(c); return true;
    case 0x47ec89: fn_0047ec89(c); return true;
    case 0x47ec8b: fn_0047ec8b(c); return true;
    case 0x47ec91: fn_0047ec91(c); return true;
    case 0x47ec95: fn_0047ec95(c); return true;
    case 0x47ec97: fn_0047ec97(c); return true;
    case 0x47eca0: fn_0047eca0(c); return true;
    case 0x47eca4: fn_0047eca4(c); return true;
    case 0x47eca8: fn_0047eca8(c); return true;
    case 0x47ecaf: fn_0047ecaf(c); return true;
    case 0x47ecb3: fn_0047ecb3(c); return true;
    case 0x47ecb5: fn_0047ecb5(c); return true;
    case 0x47ecc0: fn_0047ecc0(c); return true;
    case 0x47ecd1: fn_0047ecd1(c); return true;
    case 0x47ecd5: fn_0047ecd5(c); return true;
    case 0x47ecda: fn_0047ecda(c); return true;
    case 0x47ece3: fn_0047ece3(c); return true;
    case 0x47ecea: fn_0047ecea(c); return true;
    case 0x47ecef: fn_0047ecef(c); return true;
    case 0x47ecfa: fn_0047ecfa(c); return true;
    case 0x47ed03: fn_0047ed03(c); return true;
    case 0x47ed0c: fn_0047ed0c(c); return true;
    case 0x47ed1b: fn_0047ed1b(c); return true;
    case 0x47ed23: fn_0047ed23(c); return true;
    case 0x47ed3e: fn_0047ed3e(c); return true;
    case 0x47ed50: fn_0047ed50(c); return true;
    case 0x47ed59: fn_0047ed59(c); return true;
    case 0x47ed71: fn_0047ed71(c); return true;
    case 0x47ed74: fn_0047ed74(c); return true;
    case 0x47ed80: fn_0047ed80(c); return true;
    case 0x47edab: fn_0047edab(c); return true;
    case 0x47edaf: fn_0047edaf(c); return true;
    case 0x47edc9: fn_0047edc9(c); return true;
    case 0x47ede2: fn_0047ede2(c); return true;
    case 0x47edfe: fn_0047edfe(c); return true;
    case 0x47ee0f: fn_0047ee0f(c); return true;
    case 0x47ee2c: fn_0047ee2c(c); return true;
    case 0x47ee32: fn_0047ee32(c); return true;
    case 0x47ee39: fn_0047ee39(c); return true;
    case 0x47ee3e: fn_0047ee3e(c); return true;
    case 0x47ee49: fn_0047ee49(c); return true;
    case 0x47ee54: fn_0047ee54(c); return true;
    case 0x47ee63: fn_0047ee63(c); return true;
    case 0x47ee75: fn_0047ee75(c); return true;
    case 0x47ee7d: fn_0047ee7d(c); return true;
    case 0x47ee98: fn_0047ee98(c); return true;
    case 0x47eea9: fn_0047eea9(c); return true;
    case 0x47eeae: fn_0047eeae(c); return true;
    case 0x47eec5: fn_0047eec5(c); return true;
    case 0x47eec8: fn_0047eec8(c); return true;
    case 0x47eed3: fn_0047eed3(c); return true;
    case 0x47eed7: fn_0047eed7(c); return true;
    case 0x47eeee: fn_0047eeee(c); return true;
    case 0x47ef02: fn_0047ef02(c); return true;
    case 0x47ef05: fn_0047ef05(c); return true;
    case 0x47ef0a: fn_0047ef0a(c); return true;
    case 0x47ef20: fn_0047ef20(c); return true;
    case 0x47ef51: fn_0047ef51(c); return true;
    case 0x47ef59: fn_0047ef59(c); return true;
    case 0x47ef6b: fn_0047ef6b(c); return true;
    case 0x47ef75: fn_0047ef75(c); return true;
    case 0x47ef84: fn_0047ef84(c); return true;
    case 0x47ef8c: fn_0047ef8c(c); return true;
    case 0x47efa2: fn_0047efa2(c); return true;
    case 0x47efba: fn_0047efba(c); return true;
    case 0x47efbf: fn_0047efbf(c); return true;
    case 0x47efdb: fn_0047efdb(c); return true;
    case 0x47efde: fn_0047efde(c); return true;
    case 0x47eff3: fn_0047eff3(c); return true;
    case 0x47f005: fn_0047f005(c); return true;
    case 0x47f016: fn_0047f016(c); return true;
    case 0x47f02c: fn_0047f02c(c); return true;
    case 0x47f035: fn_0047f035(c); return true;
    case 0x47f04f: fn_0047f04f(c); return true;
    case 0x47f055: fn_0047f055(c); return true;
    case 0x47f05c: fn_0047f05c(c); return true;
    case 0x47f063: fn_0047f063(c); return true;
    case 0x47f06a: fn_0047f06a(c); return true;
    case 0x47f06c: fn_0047f06c(c); return true;
    case 0x47f076: fn_0047f076(c); return true;
    case 0x47f07d: fn_0047f07d(c); return true;
    case 0x47f08e: fn_0047f08e(c); return true;
    case 0x47f095: fn_0047f095(c); return true;
    case 0x47f097: fn_0047f097(c); return true;
    case 0x47f0ac: fn_0047f0ac(c); return true;
    case 0x47f0b4: fn_0047f0b4(c); return true;
    case 0x47f0bd: fn_0047f0bd(c); return true;
    case 0x47f0c8: fn_0047f0c8(c); return true;
    case 0x47f0d0: fn_0047f0d0(c); return true;
    case 0x47f0e7: fn_0047f0e7(c); return true;
    case 0x47f0ef: fn_0047f0ef(c); return true;
    case 0x47f100: fn_0047f100(c); return true;
    case 0x47f111: fn_0047f111(c); return true;
    case 0x47f133: fn_0047f133(c); return true;
    case 0x47f149: fn_0047f149(c); return true;
    case 0x47f14f: fn_0047f14f(c); return true;
    case 0x47f160: fn_0047f160(c); return true;
    case 0x47f182: fn_0047f182(c); return true;
    case 0x47f198: fn_0047f198(c); return true;
    case 0x47f1a4: fn_0047f1a4(c); return true;
    case 0x47f1c2: fn_0047f1c2(c); return true;
    case 0x47f1c4: fn_0047f1c4(c); return true;
    case 0x47f1e0: fn_0047f1e0(c); return true;
    case 0x47f1e5: fn_0047f1e5(c); return true;
    case 0x47f1e8: fn_0047f1e8(c); return true;
    case 0x47f200: fn_0047f200(c); return true;
    case 0x47f20a: fn_0047f20a(c); return true;
    case 0x47f210: fn_0047f210(c); return true;
    case 0x47f217: fn_0047f217(c); return true;
    case 0x47f21c: fn_0047f21c(c); return true;
    case 0x47f222: fn_0047f222(c); return true;
    case 0x47f231: fn_0047f231(c); return true;
    case 0x47f238: fn_0047f238(c); return true;
    case 0x47f240: fn_0047f240(c); return true;
    case 0x47f24f: fn_0047f24f(c); return true;
    case 0x47f255: fn_0047f255(c); return true;
    case 0x47f25c: fn_0047f25c(c); return true;
    case 0x47f260: fn_0047f260(c); return true;
    case 0x47f267: fn_0047f267(c); return true;
    case 0x47f26b: fn_0047f26b(c); return true;
    case 0x47f271: fn_0047f271(c); return true;
    case 0x47f277: fn_0047f277(c); return true;
    case 0x47f27e: fn_0047f27e(c); return true;
    case 0x47f282: fn_0047f282(c); return true;
    case 0x47f289: fn_0047f289(c); return true;
    case 0x47f28d: fn_0047f28d(c); return true;
    case 0x47f28f: fn_0047f28f(c); return true;
    case 0x47f29d: fn_0047f29d(c); return true;
    case 0x47f2a1: fn_0047f2a1(c); return true;
    case 0x47f2a6: fn_0047f2a6(c); return true;
    case 0x47f2bd: fn_0047f2bd(c); return true;
    case 0x47f2c4: fn_0047f2c4(c); return true;
    case 0x47f2cb: fn_0047f2cb(c); return true;
    case 0x47f2ce: fn_0047f2ce(c); return true;
    case 0x47f2d4: fn_0047f2d4(c); return true;
    case 0x47f2da: fn_0047f2da(c); return true;
    case 0x47f2e1: fn_0047f2e1(c); return true;
    case 0x47f2e5: fn_0047f2e5(c); return true;
    case 0x47f2ec: fn_0047f2ec(c); return true;
    case 0x47f2f0: fn_0047f2f0(c); return true;
    case 0x47f2f3: fn_0047f2f3(c); return true;
    case 0x47f30a: fn_0047f30a(c); return true;
    case 0x47f313: fn_0047f313(c); return true;
    case 0x47f319: fn_0047f319(c); return true;
    case 0x47f31f: fn_0047f31f(c); return true;
    case 0x47f326: fn_0047f326(c); return true;
    case 0x47f335: fn_0047f335(c); return true;
    case 0x47f33c: fn_0047f33c(c); return true;
    case 0x47f33e: fn_0047f33e(c); return true;
    case 0x47f345: fn_0047f345(c); return true;
    case 0x47f34f: fn_0047f34f(c); return true;
    case 0x47f356: fn_0047f356(c); return true;
    case 0x47f35e: fn_0047f35e(c); return true;
    case 0x47f362: fn_0047f362(c); return true;
    case 0x47f368: fn_0047f368(c); return true;
    case 0x47f379: fn_0047f379(c); return true;
    case 0x47f37c: fn_0047f37c(c); return true;
    case 0x47f390: fn_0047f390(c); return true;
    case 0x47f3b6: fn_0047f3b6(c); return true;
    case 0x47f3bd: fn_0047f3bd(c); return true;
    case 0x47f3cc: fn_0047f3cc(c); return true;
    case 0x47f3ce: fn_0047f3ce(c); return true;
    case 0x47f3d9: fn_0047f3d9(c); return true;
    case 0x47f3e0: fn_0047f3e0(c); return true;
    case 0x47f3f3: fn_0047f3f3(c); return true;
    case 0x47f3fa: fn_0047f3fa(c); return true;
    case 0x47f3fc: fn_0047f3fc(c); return true;
    case 0x47f3fe: fn_0047f3fe(c); return true;
    case 0x47f412: fn_0047f412(c); return true;
    case 0x47f440: fn_0047f440(c); return true;
    case 0x47f465: fn_0047f465(c); return true;
    case 0x47f469: fn_0047f469(c); return true;
    case 0x47f470: fn_0047f470(c); return true;
    case 0x47f483: fn_0047f483(c); return true;
    case 0x47f48b: fn_0047f48b(c); return true;
    case 0x47f48f: fn_0047f48f(c); return true;
    case 0x47f491: fn_0047f491(c); return true;
    case 0x47f4a1: fn_0047f4a1(c); return true;
    case 0x47f4a3: fn_0047f4a3(c); return true;
    case 0x47f4c0: fn_0047f4c0(c); return true;
    case 0x47f4ca: fn_0047f4ca(c); return true;
    case 0x47f4d0: fn_0047f4d0(c); return true;
    case 0x47f4d4: fn_0047f4d4(c); return true;
    case 0x47f4da: fn_0047f4da(c); return true;
    case 0x47f4df: fn_0047f4df(c); return true;
    case 0x47f4e3: fn_0047f4e3(c); return true;
    case 0x47f4e6: fn_0047f4e6(c); return true;
    case 0x47f4ea: fn_0047f4ea(c); return true;
    case 0x47f4f1: fn_0047f4f1(c); return true;
    case 0x47f4f5: fn_0047f4f5(c); return true;
    case 0x47f4fd: fn_0047f4fd(c); return true;
    case 0x47f505: fn_0047f505(c); return true;
    case 0x47f50b: fn_0047f50b(c); return true;
    case 0x47f510: fn_0047f510(c); return true;
    case 0x47f516: fn_0047f516(c); return true;
    case 0x47f51d: fn_0047f51d(c); return true;
    case 0x47f521: fn_0047f521(c); return true;
    case 0x47f528: fn_0047f528(c); return true;
    case 0x47f52d: fn_0047f52d(c); return true;
    case 0x47f534: fn_0047f534(c); return true;
    case 0x47f53d: fn_0047f53d(c); return true;
    case 0x47f550: fn_0047f550(c); return true;
    case 0x47f55a: fn_0047f55a(c); return true;
    case 0x47f560: fn_0047f560(c); return true;
    case 0x47f567: fn_0047f567(c); return true;
    case 0x47f570: fn_0047f570(c); return true;
    case 0x47f579: fn_0047f579(c); return true;
    case 0x47f584: fn_0047f584(c); return true;
    case 0x47f588: fn_0047f588(c); return true;
    case 0x47f593: fn_0047f593(c); return true;
    case 0x47f597: fn_0047f597(c); return true;
    case 0x47f59d: fn_0047f59d(c); return true;
    case 0x47f5a0: fn_0047f5a0(c); return true;
    case 0x47f5a6: fn_0047f5a6(c); return true;
    case 0x47f5aa: fn_0047f5aa(c); return true;
    case 0x47f5ae: fn_0047f5ae(c); return true;
    case 0x47f5b0: fn_0047f5b0(c); return true;
    case 0x47f5b5: fn_0047f5b5(c); return true;
    case 0x47f5b9: fn_0047f5b9(c); return true;
    case 0x47f5c0: fn_0047f5c0(c); return true;
    case 0x47f5c7: fn_0047f5c7(c); return true;
    case 0x47f5d0: fn_0047f5d0(c); return true;
    case 0x47f5e0: fn_0047f5e0(c); return true;
    case 0x47f5eb: fn_0047f5eb(c); return true;
    case 0x47f5f0: fn_0047f5f0(c); return true;
    case 0x47f5f4: fn_0047f5f4(c); return true;
    case 0x47f5fa: fn_0047f5fa(c); return true;
    case 0x47f5ff: fn_0047f5ff(c); return true;
    case 0x47f603: fn_0047f603(c); return true;
    case 0x47f606: fn_0047f606(c); return true;
    case 0x47f60a: fn_0047f60a(c); return true;
    case 0x47f612: fn_0047f612(c); return true;
    case 0x47f616: fn_0047f616(c); return true;
    case 0x47f61c: fn_0047f61c(c); return true;
    case 0x47f622: fn_0047f622(c); return true;
    case 0x47f626: fn_0047f626(c); return true;
    case 0x47f62c: fn_0047f62c(c); return true;
    case 0x47f635: fn_0047f635(c); return true;
    case 0x47f639: fn_0047f639(c); return true;
    case 0x47f640: fn_0047f640(c); return true;
    case 0x47f644: fn_0047f644(c); return true;
    case 0x47f648: fn_0047f648(c); return true;
    case 0x47f64f: fn_0047f64f(c); return true;
    case 0x47f657: fn_0047f657(c); return true;
    case 0x47f662: fn_0047f662(c); return true;
    case 0x47f670: fn_0047f670(c); return true;
    case 0x47f67b: fn_0047f67b(c); return true;
    case 0x47f680: fn_0047f680(c); return true;
    case 0x47f68a: fn_0047f68a(c); return true;
    case 0x47f695: fn_0047f695(c); return true;
    case 0x47f69b: fn_0047f69b(c); return true;
    case 0x47f6a4: fn_0047f6a4(c); return true;
    case 0x47f6a8: fn_0047f6a8(c); return true;
    case 0x47f6b0: fn_0047f6b0(c); return true;
    case 0x47f6b7: fn_0047f6b7(c); return true;
    case 0x47f6bb: fn_0047f6bb(c); return true;
    case 0x47f6c4: fn_0047f6c4(c); return true;
    case 0x47f6cd: fn_0047f6cd(c); return true;
    case 0x47f6d4: fn_0047f6d4(c); return true;
    case 0x47f6db: fn_0047f6db(c); return true;
    case 0x47f6eb: fn_0047f6eb(c); return true;
    case 0x47f6f6: fn_0047f6f6(c); return true;
    case 0x47f6f8: fn_0047f6f8(c); return true;
    case 0x47f706: fn_0047f706(c); return true;
    case 0x47f708: fn_0047f708(c); return true;
    case 0x47f70b: fn_0047f70b(c); return true;
    case 0x47f70f: fn_0047f70f(c); return true;
    case 0x47f716: fn_0047f716(c); return true;
    case 0x47f71d: fn_0047f71d(c); return true;
    case 0x47f722: fn_0047f722(c); return true;
    case 0x47f729: fn_0047f729(c); return true;
    case 0x47f730: fn_0047f730(c); return true;
    case 0x47f740: fn_0047f740(c); return true;
    case 0x47f745: fn_0047f745(c); return true;
    case 0x47f74b: fn_0047f74b(c); return true;
    case 0x47f752: fn_0047f752(c); return true;
    case 0x47f759: fn_0047f759(c); return true;
    case 0x47f75e: fn_0047f75e(c); return true;
    case 0x47f767: fn_0047f767(c); return true;
    case 0x47f774: fn_0047f774(c); return true;
    case 0x47f779: fn_0047f779(c); return true;
    case 0x47f77c: fn_0047f77c(c); return true;
    case 0x47f784: fn_0047f784(c); return true;
    case 0x47f787: fn_0047f787(c); return true;
    case 0x47f790: fn_0047f790(c); return true;
    case 0x47f7c8: fn_0047f7c8(c); return true;
    case 0x47f7d2: fn_0047f7d2(c); return true;
    case 0x47f7dd: fn_0047f7dd(c); return true;
    case 0x47f7e1: fn_0047f7e1(c); return true;
    case 0x47f7e7: fn_0047f7e7(c); return true;
    case 0x47f7f7: fn_0047f7f7(c); return true;
    case 0x47f7fb: fn_0047f7fb(c); return true;
    case 0x47f806: fn_0047f806(c); return true;
    case 0x47f80a: fn_0047f80a(c); return true;
    case 0x47f815: fn_0047f815(c); return true;
    case 0x47f819: fn_0047f819(c); return true;
    case 0x47f824: fn_0047f824(c); return true;
    case 0x47f828: fn_0047f828(c); return true;
    case 0x47f830: fn_0047f830(c); return true;
    case 0x47f835: fn_0047f835(c); return true;
    case 0x47f839: fn_0047f839(c); return true;
    case 0x47f846: fn_0047f846(c); return true;
    case 0x47f848: fn_0047f848(c); return true;
    case 0x47f855: fn_0047f855(c); return true;
    case 0x47f857: fn_0047f857(c); return true;
    case 0x47f85b: fn_0047f85b(c); return true;
    case 0x47f863: fn_0047f863(c); return true;
    case 0x47f867: fn_0047f867(c); return true;
    case 0x47f86d: fn_0047f86d(c); return true;
    case 0x47f872: fn_0047f872(c); return true;
    case 0x47f876: fn_0047f876(c); return true;
    case 0x47f879: fn_0047f879(c); return true;
    case 0x47f87d: fn_0047f87d(c); return true;
    case 0x47f87f: fn_0047f87f(c); return true;
    case 0x47f88a: fn_0047f88a(c); return true;
    case 0x47f88f: fn_0047f88f(c); return true;
    case 0x47f891: fn_0047f891(c); return true;
    case 0x47f895: fn_0047f895(c); return true;
    case 0x47f899: fn_0047f899(c); return true;
    case 0x47f89b: fn_0047f89b(c); return true;
    case 0x47f8a3: fn_0047f8a3(c); return true;
    case 0x47f8ab: fn_0047f8ab(c); return true;
    case 0x47f8ad: fn_0047f8ad(c); return true;
    case 0x47f8b1: fn_0047f8b1(c); return true;
    case 0x47f8b4: fn_0047f8b4(c); return true;
    case 0x47f8ba: fn_0047f8ba(c); return true;
    case 0x47f8bf: fn_0047f8bf(c); return true;
    case 0x47f8c6: fn_0047f8c6(c); return true;
    case 0x47f8cf: fn_0047f8cf(c); return true;
    case 0x47f8d1: fn_0047f8d1(c); return true;
    case 0x47f8db: fn_0047f8db(c); return true;
    case 0x47f8e1: fn_0047f8e1(c); return true;
    case 0x47f8e7: fn_0047f8e7(c); return true;
    case 0x47f8ee: fn_0047f8ee(c); return true;
    case 0x47f8f2: fn_0047f8f2(c); return true;
    case 0x47f8f8: fn_0047f8f8(c); return true;
    case 0x47f900: fn_0047f900(c); return true;
    case 0x47f90a: fn_0047f90a(c); return true;
    case 0x47f90e: fn_0047f90e(c); return true;
    case 0x47f912: fn_0047f912(c); return true;
    case 0x47f919: fn_0047f919(c); return true;
    case 0x47f921: fn_0047f921(c); return true;
    case 0x47f929: fn_0047f929(c); return true;
    case 0x47f930: fn_0047f930(c); return true;
    case 0x47f938: fn_0047f938(c); return true;
    case 0x47f944: fn_0047f944(c); return true;
    case 0x47f950: fn_0047f950(c); return true;
    case 0x47f95c: fn_0047f95c(c); return true;
    case 0x47f965: fn_0047f965(c); return true;
    case 0x47f96d: fn_0047f96d(c); return true;
    case 0x47f97b: fn_0047f97b(c); return true;
    case 0x47f980: fn_0047f980(c); return true;
    case 0x47f988: fn_0047f988(c); return true;
    case 0x47f992: fn_0047f992(c); return true;
    case 0x47f99a: fn_0047f99a(c); return true;
    case 0x47f9a1: fn_0047f9a1(c); return true;
    case 0x47f9ab: fn_0047f9ab(c); return true;
    case 0x47f9b9: fn_0047f9b9(c); return true;
    case 0x47f9c0: fn_0047f9c0(c); return true;
    case 0x47f9d3: fn_0047f9d3(c); return true;
    case 0x47f9da: fn_0047f9da(c); return true;
    case 0x47f9de: fn_0047f9de(c); return true;
    case 0x47f9e7: fn_0047f9e7(c); return true;
    case 0x47f9f3: fn_0047f9f3(c); return true;
    case 0x47f9fa: fn_0047f9fa(c); return true;
    case 0x47fa0d: fn_0047fa0d(c); return true;
    case 0x47fa1b: fn_0047fa1b(c); return true;
    case 0x47fa1d: fn_0047fa1d(c); return true;
    case 0x47fa1f: fn_0047fa1f(c); return true;
    case 0x47fa35: fn_0047fa35(c); return true;
    case 0x47fa3a: fn_0047fa3a(c); return true;
    case 0x47fa3c: fn_0047fa3c(c); return true;
    case 0x47fa4e: fn_0047fa4e(c); return true;
    case 0x47fa57: fn_0047fa57(c); return true;
    case 0x47fa5e: fn_0047fa5e(c); return true;
    case 0x47fa67: fn_0047fa67(c); return true;
    case 0x47fa73: fn_0047fa73(c); return true;
    case 0x47fa81: fn_0047fa81(c); return true;
    case 0x47fa8c: fn_0047fa8c(c); return true;
    case 0x47fa94: fn_0047fa94(c); return true;
    case 0x47fa98: fn_0047fa98(c); return true;
    case 0x47fa9c: fn_0047fa9c(c); return true;
    case 0x47faa2: fn_0047faa2(c); return true;
    case 0x47faa9: fn_0047faa9(c); return true;
    case 0x47fab1: fn_0047fab1(c); return true;
    case 0x47fab5: fn_0047fab5(c); return true;
    case 0x47fabc: fn_0047fabc(c); return true;
    case 0x47fac0: fn_0047fac0(c); return true;
    case 0x47face: fn_0047face(c); return true;
    case 0x47fada: fn_0047fada(c); return true;
    case 0x47fadf: fn_0047fadf(c); return true;
    case 0x47fae6: fn_0047fae6(c); return true;
    case 0x47faed: fn_0047faed(c); return true;
    case 0x47fafc: fn_0047fafc(c); return true;
    case 0x47fafe: fn_0047fafe(c); return true;
    case 0x47fb00: fn_0047fb00(c); return true;
    case 0x47fb08: fn_0047fb08(c); return true;
    case 0x47fb0c: fn_0047fb0c(c); return true;
    case 0x47fb13: fn_0047fb13(c); return true;
    case 0x47fb19: fn_0047fb19(c); return true;
    case 0x47fb20: fn_0047fb20(c); return true;
    case 0x47fb28: fn_0047fb28(c); return true;
    case 0x47fb2f: fn_0047fb2f(c); return true;
    case 0x47fb42: fn_0047fb42(c); return true;
    case 0x47fb49: fn_0047fb49(c); return true;
    case 0x47fb4d: fn_0047fb4d(c); return true;
    case 0x47fb4f: fn_0047fb4f(c); return true;
    case 0x47fb65: fn_0047fb65(c); return true;
    case 0x47fb6e: fn_0047fb6e(c); return true;
    case 0x47fb76: fn_0047fb76(c); return true;
    case 0x47fb7b: fn_0047fb7b(c); return true;
    case 0x47fb82: fn_0047fb82(c); return true;
    case 0x47fb89: fn_0047fb89(c); return true;
    case 0x47fb98: fn_0047fb98(c); return true;
    case 0x47fb9a: fn_0047fb9a(c); return true;
    case 0x47fb9c: fn_0047fb9c(c); return true;
    case 0x47fba4: fn_0047fba4(c); return true;
    case 0x47fba8: fn_0047fba8(c); return true;
    case 0x47fbaf: fn_0047fbaf(c); return true;
    case 0x47fbb5: fn_0047fbb5(c); return true;
    case 0x47fbb9: fn_0047fbb9(c); return true;
    case 0x47fbc5: fn_0047fbc5(c); return true;
    case 0x47fbd4: fn_0047fbd4(c); return true;
    case 0x47fbde: fn_0047fbde(c); return true;
    case 0x47fbf3: fn_0047fbf3(c); return true;
    case 0x47fc01: fn_0047fc01(c); return true;
    case 0x47fc0c: fn_0047fc0c(c); return true;
    case 0x47fc10: fn_0047fc10(c); return true;
    case 0x47fc1b: fn_0047fc1b(c); return true;
    case 0x47fc1f: fn_0047fc1f(c); return true;
    case 0x47fc2a: fn_0047fc2a(c); return true;
    case 0x47fc31: fn_0047fc31(c); return true;
    case 0x47fc39: fn_0047fc39(c); return true;
    case 0x47fc41: fn_0047fc41(c); return true;
    case 0x47fc49: fn_0047fc49(c); return true;
    case 0x47fc4e: fn_0047fc4e(c); return true;
    case 0x47fc58: fn_0047fc58(c); return true;
    case 0x47fc5d: fn_0047fc5d(c); return true;
    case 0x47fc68: fn_0047fc68(c); return true;
    case 0x47fc70: fn_0047fc70(c); return true;
    case 0x47fc7d: fn_0047fc7d(c); return true;
    case 0x47fc82: fn_0047fc82(c); return true;
    case 0x47fc8f: fn_0047fc8f(c); return true;
    case 0x47fc95: fn_0047fc95(c); return true;
    case 0x47fca0: fn_0047fca0(c); return true;
    case 0x47fcaa: fn_0047fcaa(c); return true;
    case 0x47fcb3: fn_0047fcb3(c); return true;
    case 0x47fcc2: fn_0047fcc2(c); return true;
    case 0x47fccb: fn_0047fccb(c); return true;
    case 0x47fcd0: fn_0047fcd0(c); return true;
    case 0x47fcd7: fn_0047fcd7(c); return true;
    case 0x47fcea: fn_0047fcea(c); return true;
    case 0x47fcf7: fn_0047fcf7(c); return true;
    case 0x47fcfb: fn_0047fcfb(c); return true;
    case 0x47fcfd: fn_0047fcfd(c); return true;
    case 0x47fd0e: fn_0047fd0e(c); return true;
    case 0x47fd21: fn_0047fd21(c); return true;
    case 0x47fd2d: fn_0047fd2d(c); return true;
    case 0x47fd31: fn_0047fd31(c); return true;
    case 0x47fd38: fn_0047fd38(c); return true;
    case 0x47fd3d: fn_0047fd3d(c); return true;
    case 0x47fd46: fn_0047fd46(c); return true;
    case 0x47fd53: fn_0047fd53(c); return true;
    case 0x47fd5a: fn_0047fd5a(c); return true;
    case 0x47fd61: fn_0047fd61(c); return true;
    case 0x47fd65: fn_0047fd65(c); return true;
    case 0x47fd74: fn_0047fd74(c); return true;
    case 0x47fd7f: fn_0047fd7f(c); return true;
    case 0x47fd87: fn_0047fd87(c); return true;
    case 0x47fd8f: fn_0047fd8f(c); return true;
    case 0x47fd9a: fn_0047fd9a(c); return true;
    case 0x47fd9f: fn_0047fd9f(c); return true;
    case 0x47fdac: fn_0047fdac(c); return true;
    case 0x47fdb2: fn_0047fdb2(c); return true;
    case 0x47fdba: fn_0047fdba(c); return true;
    case 0x47fdc3: fn_0047fdc3(c); return true;
    case 0x47fdc8: fn_0047fdc8(c); return true;
    case 0x47fdcf: fn_0047fdcf(c); return true;
    case 0x47fde2: fn_0047fde2(c); return true;
    case 0x47fdef: fn_0047fdef(c); return true;
    case 0x47fdf3: fn_0047fdf3(c); return true;
    case 0x47fdf5: fn_0047fdf5(c); return true;
    case 0x47fe06: fn_0047fe06(c); return true;
    case 0x47fe12: fn_0047fe12(c); return true;
    case 0x47fe16: fn_0047fe16(c); return true;
    case 0x47fe1d: fn_0047fe1d(c); return true;
    case 0x47fe22: fn_0047fe22(c); return true;
    case 0x47fe2b: fn_0047fe2b(c); return true;
    case 0x47fe38: fn_0047fe38(c); return true;
    case 0x47fe3d: fn_0047fe3d(c); return true;
    case 0x47fe48: fn_0047fe48(c); return true;
    case 0x47fe50: fn_0047fe50(c); return true;
    case 0x47fe58: fn_0047fe58(c); return true;
    case 0x47fe63: fn_0047fe63(c); return true;
    case 0x47fe68: fn_0047fe68(c); return true;
    case 0x47fe73: fn_0047fe73(c); return true;
    case 0x47fe82: fn_0047fe82(c); return true;
    case 0x47fe88: fn_0047fe88(c); return true;
    case 0x47fe8e: fn_0047fe8e(c); return true;
    case 0x47fe96: fn_0047fe96(c); return true;
    case 0x47fe9f: fn_0047fe9f(c); return true;
    case 0x47fea4: fn_0047fea4(c); return true;
    case 0x47feab: fn_0047feab(c); return true;
    case 0x47febe: fn_0047febe(c); return true;
    case 0x47fecb: fn_0047fecb(c); return true;
    case 0x47fecf: fn_0047fecf(c); return true;
    case 0x47fed1: fn_0047fed1(c); return true;
    case 0x47fee2: fn_0047fee2(c); return true;
    case 0x47feee: fn_0047feee(c); return true;
    case 0x47fef2: fn_0047fef2(c); return true;
    case 0x47fef9: fn_0047fef9(c); return true;
    case 0x47fefe: fn_0047fefe(c); return true;
    case 0x47ff07: fn_0047ff07(c); return true;
    case 0x47ff14: fn_0047ff14(c); return true;
    case 0x47ff17: fn_0047ff17(c); return true;
    case 0x47ff24: fn_0047ff24(c); return true;
    case 0x47ff31: fn_0047ff31(c); return true;
    case 0x47ff39: fn_0047ff39(c); return true;
    case 0x47ff41: fn_0047ff41(c); return true;
    case 0x47ff4c: fn_0047ff4c(c); return true;
    case 0x47ff51: fn_0047ff51(c); return true;
    case 0x47ff57: fn_0047ff57(c); return true;
    case 0x47ff5c: fn_0047ff5c(c); return true;
    case 0x47ff69: fn_0047ff69(c); return true;
    case 0x47ff6f: fn_0047ff6f(c); return true;
    case 0x47ff77: fn_0047ff77(c); return true;
    case 0x47ff80: fn_0047ff80(c); return true;
    case 0x47ff85: fn_0047ff85(c); return true;
    case 0x47ff8c: fn_0047ff8c(c); return true;
    case 0x47ff9f: fn_0047ff9f(c); return true;
    case 0x47ffa9: fn_0047ffa9(c); return true;
    case 0x47ffad: fn_0047ffad(c); return true;
    case 0x47ffaf: fn_0047ffaf(c); return true;
    case 0x47ffc0: fn_0047ffc0(c); return true;
    case 0x47ffcc: fn_0047ffcc(c); return true;
    case 0x47ffd0: fn_0047ffd0(c); return true;
    case 0x47ffd7: fn_0047ffd7(c); return true;
    case 0x47ffdc: fn_0047ffdc(c); return true;
    case 0x47ffe5: fn_0047ffe5(c); return true;
    case 0x47fff2: fn_0047fff2(c); return true;
    case 0x47fff7: fn_0047fff7(c); return true;
    default: return false;
    }
}
