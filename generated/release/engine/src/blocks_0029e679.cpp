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
__attribute__((noinline)) void fn_0069e679(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069e679 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069e67f PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 0069e681 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0069e685 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e686 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69e68bu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69e686u; recomp_jump(c, 0x69e68bu); return;
}
__attribute__((noinline)) void fn_0069e68b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0069e68b MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0069e68f CMP AX,0xffff */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69e693u; recomp_jump(c, 0x69e6bfu); return; }  /* 0069e693 JE 0x69e6bf */
    c->eip = 0x69e693u; recomp_jump(c, 0x69e695u); return;
}
__attribute__((noinline)) void fn_0069e695(X86 *RECOMP_CTX c) {
    {   /* 0069e695 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0069e696 MOV ECX,EBP */
    {   /* 0069e698 CALL 0x69e230 */
        c->r[4] -= 4; wr32(c->r[4], 0x69e69du);
        recomp_call(c, 0x69e230u);
    }
    c->eip = 0x69e698u; recomp_jump(c, 0x69e69du); return;
}
__attribute__((noinline)) void fn_0069e69d(X86 *RECOMP_CTX c) {
    {   /* 0069e69d CMP EBP,EBX */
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
    c->r[1] = c->r[5];  /* 0069e69f MOV ECX,EBP */
    if (c->eflags_zf) { c->eip = 0x69e6a1u; recomp_jump(c, 0x69e6c2u); return; }  /* 0069e6a1 JE 0x69e6c2 */
    c->eip = 0x69e6a1u; recomp_jump(c, 0x69e6a3u); return;
}
__attribute__((noinline)) void fn_0069e6a3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0069e6a3 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0069e6a6 CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69e6a8u; recomp_jump(c, 0x69e6aeu); return; }  /* 0069e6a8 JNE 0x69e6ae */
    c->eip = 0x69e6a8u; recomp_jump(c, 0x69e6aau); return;
}
__attribute__((noinline)) void fn_0069e6aa(X86 *RECOMP_CTX c) {
    {   /* 0069e6aa CMP dword ptr [ECX],EBX */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x69e6acu; recomp_jump(c, 0x69e6c2u); return; }  /* 0069e6ac JE 0x69e6c2 */
    c->eip = 0x69e6acu; recomp_jump(c, 0x69e6aeu); return;
}
__attribute__((noinline)) void fn_0069e6ae(X86 *RECOMP_CTX c) {
    {   /* 0069e6ae CMP EAX,dword ptr [ECX] */
        uint32_t a_ = c->r[0], b_ = rd32(c->r[1]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69e6b0u; recomp_jump(c, 0x69e6bau); return; }  /* 0069e6b0 JE 0x69e6ba */
    c->eip = 0x69e6b0u; recomp_jump(c, 0x69e6b2u); return;
}
__attribute__((noinline)) void fn_0069e6b2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[2];  /* 0069e6b2 MOV ECX,EDX */
    {   /* 0069e6b4 CMP ECX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x69e6b6u; recomp_jump(c, 0x69e6a3u); return; }  /* 0069e6b6 JNE 0x69e6a3 */
    c->eip = 0x69e6b6u; recomp_jump(c, 0x69e6b8u); return;
}
__attribute__((noinline)) void fn_0069e6b8(X86 *RECOMP_CTX c) {
    c->eip = 0x69e6b8u; recomp_jump(c, 0x69e6c2u); return;  /* 0069e6b8 JMP 0x69e6c2 */
}
__attribute__((noinline)) void fn_0069e6ba(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[1]));  /* 0069e6ba MOV dword ptr [EBP + 0x8],ECX */
    c->eip = 0x69e6bdu; recomp_jump(c, 0x69e6c2u); return;  /* 0069e6bd JMP 0x69e6c2 */
}
__attribute__((noinline)) void fn_0069e6bf(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[3]));  /* 0069e6bf MOV dword ptr [EBP + 0x8],EBX */
    c->eip = 0x69e6bfu; recomp_jump(c, 0x69e6c2u); return;
}
__attribute__((noinline)) void fn_0069e6c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069e6c2 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069e6c8 CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x69e6cdu);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x69e6c8u; recomp_jump(c, 0x69e6cdu); return;
}
__attribute__((noinline)) void fn_0069e6cd(X86 *RECOMP_CTX c) {
    {   /* 0069e6cd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69e6cfu; recomp_jump(c, 0x69e7f5u); return; }  /* 0069e6cf JE 0x69e7f5 */
    c->eip = 0x69e6cfu; recomp_jump(c, 0x69e6d5u); return;
}
__attribute__((noinline)) void fn_0069e6d5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069e6d5 MOV ECX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[1] + 0x84u));  /* 0069e6db MOV EDI,dword ptr [ECX + 0x84] */
    {   /* 0069e6e1 CMP EDI,EBX */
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
    c->r[6] = rd32((c->r[1] + 0x14u));  /* 0069e6e3 MOV ESI,dword ptr [ECX + 0x14] */
    if (c->eflags_zf) { c->eip = 0x69e6e6u; recomp_jump(c, 0x69e7a1u); return; }  /* 0069e6e6 JE 0x69e7a1 */
    c->eip = 0x69e6e6u; recomp_jump(c, 0x69e6ecu); return;
}
__attribute__((noinline)) void fn_0069e6ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0069e6ec MOV ECX,dword ptr [EDI] */
    {   /* 0069e6ee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e6ef CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x69e6f4u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x69e6efu; recomp_jump(c, 0x69e6f4u); return;
}
__attribute__((noinline)) void fn_0069e6f4(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x18u)));  /* 0069e6f4 MOVZX EDX,word ptr [ESP + 0x18] */
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0069e6f9 MOV EBX,dword ptr [ESP + 0x1c] */
    c->r[1] = c->r[0];  /* 0069e6fd MOV ECX,EAX */
    c->r[0] = (c->r[2] + c->r[3]);  /* 0069e6ff LEA EAX,dword ptr [EDX + EBX*0x1] */
    {   /* 0069e702 ADD ESP,0x4 */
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
    {   /* 0069e705 CMP ESI,EAX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x69e707u; recomp_jump(c, 0x69e752u); return; }  /* 0069e707 JBE 0x69e752 */
    c->eip = 0x69e707u; recomp_jump(c, 0x69e709u); return;
}
__attribute__((noinline)) void fn_0069e709(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x5u));  /* 0069e709 MOV EAX,dword ptr [EDI + 0x5] */
    c->r[2] = (uint32_t)(rd8((c->r[7] + 0x9u)));  /* 0069e70c MOVZX EDX,byte ptr [EDI + 0x9] */
    {   /* 0069e710 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[1]);  /* 0069e711 MOV EAX,dword ptr [ECX] */
    {   /* 0069e713 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e714 CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x69e71au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x69e714u; recomp_jump(c, 0x69e71au); return;
}
__attribute__((noinline)) void fn_0069e71a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0069e71a MOV ECX,dword ptr [EDI] */
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x1cu)));  /* 0069e71c MOVZX EDX,word ptr [ESP + 0x1c] */
    {   /* 0069e721 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e722 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e723 PUSH 0xfb */
        uint32_t v_ = 0xfbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e728 SUB ESI,EDX */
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
    {   /* 0069e72a PUSH 0xa35338 */
        uint32_t v_ = 0xa35338u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e72f SUB ESI,EBX */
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
    {   /* 0069e731 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e732 PUSH 0x9eef38 */
        uint32_t v_ = 0x9eef38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e737 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69e73cu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x69e737u; recomp_jump(c, 0x69e73cu); return;
}
__attribute__((noinline)) void fn_0069e73c(X86 *RECOMP_CTX c) {
    {   /* 0069e73c ADD ESP,0x20 */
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
    {   /* 0069e73f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069e740 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069e741 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0069e742 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0069e743 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0069e747 MOV dword ptr FS:[0x0],ECX */
    {   /* 0069e74e ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069e751 RET */
}
__attribute__((noinline)) void fn_0069e752(X86 *RECOMP_CTX c) {
    if (!c->eflags_cf) { c->eip = 0x69e752u; recomp_jump(c, 0x69e7f5u); return; }  /* 0069e752 JAE 0x69e7f5 */
    c->eip = 0x69e752u; recomp_jump(c, 0x69e758u); return;
}
__attribute__((noinline)) void fn_0069e758(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x5u));  /* 0069e758 MOV EAX,dword ptr [EDI + 0x5] */
    c->r[2] = (uint32_t)(rd8((c->r[7] + 0x9u)));  /* 0069e75b MOVZX EDX,byte ptr [EDI + 0x9] */
    {   /* 0069e75f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[1]);  /* 0069e760 MOV EAX,dword ptr [ECX] */
    {   /* 0069e762 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e763 CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x69e769u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x69e763u; recomp_jump(c, 0x69e769u); return;
}
__attribute__((noinline)) void fn_0069e769(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0069e769 MOV ECX,dword ptr [EDI] */
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x1cu)));  /* 0069e76b MOVZX EDX,word ptr [ESP + 0x1c] */
    {   /* 0069e770 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e771 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e772 PUSH 0xfb */
        uint32_t v_ = 0xfbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e777 SUB EDX,ESI */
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
    {   /* 0069e779 PUSH 0xa35338 */
        uint32_t v_ = 0xa35338u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e77e ADD EDX,EBX */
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
    {   /* 0069e780 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e781 PUSH 0x9eeeb8 */
        uint32_t v_ = 0x9eeeb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e786 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69e78bu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x69e786u; recomp_jump(c, 0x69e78bu); return;
}
__attribute__((noinline)) void fn_0069e78b(X86 *RECOMP_CTX c) {
    {   /* 0069e78b ADD ESP,0x20 */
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
    {   /* 0069e78e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069e78f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069e790 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0069e791 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0069e792 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0069e796 MOV dword ptr FS:[0x0],ECX */
    {   /* 0069e79d ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069e7a0 RET */
}
__attribute__((noinline)) void fn_0069e7a1(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x14u)));  /* 0069e7a1 MOVZX EAX,word ptr [ESP + 0x14] */
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0069e7a6 MOV EDI,dword ptr [ESP + 0x18] */
    c->r[2] = (c->r[0] + c->r[7]);  /* 0069e7aa LEA EDX,dword ptr [EAX + EDI*0x1] */
    {   /* 0069e7ad CMP ESI,EDX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x69e7afu; recomp_jump(c, 0x69e7cfu); return; }  /* 0069e7af JBE 0x69e7cf */
    c->eip = 0x69e7afu; recomp_jump(c, 0x69e7b1u); return;
}
__attribute__((noinline)) void fn_0069e7b1(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[1] + 0x80u)));  /* 0069e7b1 MOVZX ECX,byte ptr [ECX + 0x80] */
    {   /* 0069e7b8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e7b9 PUSH 0xfb */
        uint32_t v_ = 0xfbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e7be SUB ESI,EAX */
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
    {   /* 0069e7c0 PUSH 0xa35338 */
        uint32_t v_ = 0xa35338u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e7c5 SUB ESI,EDI */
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
    {   /* 0069e7c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e7c8 PUSH 0x9eee60 */
        uint32_t v_ = 0x9eee60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x69e7cdu; recomp_jump(c, 0x69e7edu); return;  /* 0069e7cd JMP 0x69e7ed */
}
__attribute__((noinline)) void fn_0069e7cf(X86 *RECOMP_CTX c) {
    if (!c->eflags_cf) { c->eip = 0x69e7cfu; recomp_jump(c, 0x69e7f5u); return; }  /* 0069e7cf JAE 0x69e7f5 */
    c->eip = 0x69e7cfu; recomp_jump(c, 0x69e7d1u); return;
}
__attribute__((noinline)) void fn_0069e7d1(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[1] + 0x80u)));  /* 0069e7d1 MOVZX EDX,byte ptr [ECX + 0x80] */
    {   /* 0069e7d8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e7d9 PUSH 0xfb */
        uint32_t v_ = 0xfbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e7de SUB EAX,ESI */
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
    {   /* 0069e7e0 PUSH 0xa35338 */
        uint32_t v_ = 0xa35338u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e7e5 ADD EAX,EDI */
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
    {   /* 0069e7e7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e7e8 PUSH 0x9eee08 */
        uint32_t v_ = 0x9eee08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x69e7e8u; recomp_jump(c, 0x69e7edu); return;
}
__attribute__((noinline)) void fn_0069e7ed(X86 *RECOMP_CTX c) {
    {   /* 0069e7ed CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69e7f2u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x69e7edu; recomp_jump(c, 0x69e7f2u); return;
}
__attribute__((noinline)) void fn_0069e7f2(X86 *RECOMP_CTX c) {
    {   /* 0069e7f2 ADD ESP,0x14 */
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
    c->eip = 0x69e7f2u; recomp_jump(c, 0x69e7f5u); return;
}
__attribute__((noinline)) void fn_0069e7f5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0069e7f5 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0069e7f9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069e7fa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069e7fb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0069e7fc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0069e7fd MOV dword ptr FS:[0x0],ECX */
    {   /* 0069e804 ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069e807 RET */
}
__attribute__((noinline)) void fn_0069e810(X86 *RECOMP_CTX c) {
    {   /* 0069e810 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0069e811 MOV ESI,ECX */
    {   /* 0069e813 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69e815u; recomp_jump(c, 0x69e831u); return; }  /* 0069e815 JE 0x69e831 */
    c->eip = 0x69e815u; recomp_jump(c, 0x69e817u); return;
}
__attribute__((noinline)) void fn_0069e817(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0069e817 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0069e81a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69e81cu; recomp_jump(c, 0x69e823u); return; }  /* 0069e81c JNE 0x69e823 */
    c->eip = 0x69e81cu; recomp_jump(c, 0x69e81eu); return;
}
__attribute__((noinline)) void fn_0069e81e(X86 *RECOMP_CTX c) {
    {   /* 0069e81e CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x69e821u; recomp_jump(c, 0x69e831u); return; }  /* 0069e821 JE 0x69e831 */
    c->eip = 0x69e821u; recomp_jump(c, 0x69e823u); return;
}
__attribute__((noinline)) void fn_0069e823(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0069e823 MOV ECX,dword ptr [ESI] */
    {   /* 0069e825 CALL 0x69e890 */
        c->r[4] -= 4; wr32(c->r[4], 0x69e82au);
        recomp_call(c, 0x69e890u);
    }
    c->eip = 0x69e825u; recomp_jump(c, 0x69e82au); return;
}
__attribute__((noinline)) void fn_0069e82a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0069e82a MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0069e82d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69e82fu; recomp_jump(c, 0x69e817u); return; }  /* 0069e82f JNE 0x69e817 */
    c->eip = 0x69e82fu; recomp_jump(c, 0x69e831u); return;
}
__attribute__((noinline)) void fn_0069e831(X86 *RECOMP_CTX c) {
    {   /* 0069e831 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069e832 RET */
}
__attribute__((noinline)) void fn_0069e840(X86 *RECOMP_CTX c) {
    c->eip = 0x69e840u; recomp_jump(c, 0x69e100u); return;  /* 0069e840 JMP 0x69e100 */
}
__attribute__((noinline)) void fn_0069e850(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[1]));  /* 0069e850 MOV dword ptr [ECX + 0x8],ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0069e853 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069e855 RET */
}
__attribute__((noinline)) void fn_0069e860(X86 *RECOMP_CTX c) {
    {   /* 0069e860 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0069e861 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0069e863 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0069e866 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69e868u; recomp_jump(c, 0x69e887u); return; }  /* 0069e868 JE 0x69e887 */
    c->eip = 0x69e868u; recomp_jump(c, 0x69e86au); return;
}
__attribute__((noinline)) void fn_0069e86a(X86 *RECOMP_CTX c) {
    {   /* 0069e86a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x25u))) & 0xffu);  /* 0069e86c MOV AL,byte ptr [ECX + 0x25] */
    c->r[0] = shr32_f(c, c->r[0], 0x3u);  /* 0069e86f SHR EAX,0x3 */
    {   /* 0069e872 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69e874u; recomp_jump(c, 0x69e887u); return; }  /* 0069e874 JNE 0x69e887 */
    c->eip = 0x69e874u; recomp_jump(c, 0x69e876u); return;
}
__attribute__((noinline)) void fn_0069e876(X86 *RECOMP_CTX c) {
    {   /* 0069e876 CALL 0x5255d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69e87bu);
        recomp_call(c, 0x5255d0u);
    }
    c->eip = 0x69e876u; recomp_jump(c, 0x69e87bu); return;
}
__attribute__((noinline)) void fn_0069e87b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 0069e87b MOV ECX,dword ptr [ESI + 0x18] */
    {   /* 0069e87e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0069e87f MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0069e882 CALL 0x526350 */
        c->r[4] -= 4; wr32(c->r[4], 0x69e887u);
        recomp_call(c, 0x526350u);
    }
    c->eip = 0x69e882u; recomp_jump(c, 0x69e887u); return;
}
__attribute__((noinline)) void fn_0069e887(X86 *RECOMP_CTX c) {
    {   /* 0069e887 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069e888 RET */
}
__attribute__((noinline)) void fn_0069e890(X86 *RECOMP_CTX c) {
    {   /* 0069e890 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0069e891 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0069e893 MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 0069e896 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69e898u; recomp_jump(c, 0x69e8bdu); return; }  /* 0069e898 JE 0x69e8bd */
    c->eip = 0x69e898u; recomp_jump(c, 0x69e89au); return;
}
__attribute__((noinline)) void fn_0069e89a(X86 *RECOMP_CTX c) {
    {   /* 0069e89a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e89c PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e8a1 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e8a6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e8a8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e8a9 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x69e8aeu);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x69e8a9u; recomp_jump(c, 0x69e8aeu); return;
}
__attribute__((noinline)) void fn_0069e8ae(X86 *RECOMP_CTX c) {
    {   /* 0069e8ae ADD ESP,0x4 */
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
    {   /* 0069e8b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e8b2 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x69e8b7u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x69e8b2u; recomp_jump(c, 0x69e8b7u); return;
}
__attribute__((noinline)) void fn_0069e8b7(X86 *RECOMP_CTX c) {
    {   /* 0069e8b7 ADD ESP,0x14 */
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
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0069e8ba MOV dword ptr [ESI + 0x18],EAX */
    c->eip = 0x69e8bau; recomp_jump(c, 0x69e8bdu); return;
}
__attribute__((noinline)) void fn_0069e8bd(X86 *RECOMP_CTX c) {
    {   /* 0069e8bd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069e8be RET */
}
__attribute__((noinline)) void fn_0069e8c0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0069e8c0 MOV EAX,ECX */
    {   /* 0069e8c2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0069e8c4 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0069e8c6 MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0069e8c9 MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 0069e8cc MOV dword ptr [EAX + 0x10],ECX */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[1]));  /* 0069e8cf MOV dword ptr [EAX + 0x14],ECX */
    wr32((c->r[0] + 0x18u), (uint32_t)(c->r[1]));  /* 0069e8d2 MOV dword ptr [EAX + 0x18],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069e8d5 RET */
}
__attribute__((noinline)) void fn_0069e8e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0069e8e0 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0069e8e3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69e8e5u; recomp_jump(c, 0x69e8edu); return; }  /* 0069e8e5 JE 0x69e8ed */
    c->eip = 0x69e8e5u; recomp_jump(c, 0x69e8e7u); return;
}
__attribute__((noinline)) void fn_0069e8e7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0069e8e7 MOV EAX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0069e8ea MOV dword ptr [ECX + 0x8],EAX */
    c->eip = 0x69e8eau; recomp_jump(c, 0x69e8edu); return;
}
__attribute__((noinline)) void fn_0069e8ed(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0069e8ed MOV EDX,dword ptr [ECX + 0x8] */
    {   /* 0069e8f0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069e8f2 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0069e8f4 SETNE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069e8f7 RET */
}
__attribute__((noinline)) void fn_0069e900(X86 *RECOMP_CTX c) {
    {   /* 0069e900 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e901 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069e903 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69e905u; recomp_jump(c, 0x69e927u); return; }  /* 0069e905 JE 0x69e927 */
    c->eip = 0x69e905u; recomp_jump(c, 0x69e907u); return;
}
__attribute__((noinline)) void fn_0069e907(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0069e907 MOV ESI,dword ptr [ESP + 0x8] */
    c->eip = 0x69e90bu; recomp_jump(c, 0x69e910u); return;  /* 0069e90b JMP 0x69e910 */
}
__attribute__((noinline)) void fn_0069e910(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0069e910 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0069e913 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69e915u; recomp_jump(c, 0x69e91cu); return; }  /* 0069e915 JNE 0x69e91c */
    c->eip = 0x69e915u; recomp_jump(c, 0x69e917u); return;
}
__attribute__((noinline)) void fn_0069e917(X86 *RECOMP_CTX c) {
    {   /* 0069e917 CMP dword ptr [ECX],0x0 */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x69e91au; recomp_jump(c, 0x69e927u); return; }  /* 0069e91a JE 0x69e927 */
    c->eip = 0x69e91au; recomp_jump(c, 0x69e91cu); return;
}
__attribute__((noinline)) void fn_0069e91c(X86 *RECOMP_CTX c) {
    {   /* 0069e91c CMP ESI,dword ptr [ECX] */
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
    if (c->eflags_zf) { c->eip = 0x69e91eu; recomp_jump(c, 0x69e937u); return; }  /* 0069e91e JE 0x69e937 */
    c->eip = 0x69e91eu; recomp_jump(c, 0x69e920u); return;
}
__attribute__((noinline)) void fn_0069e920(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[2];  /* 0069e920 MOV ECX,EDX */
    {   /* 0069e922 INC EAX */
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
    {   /* 0069e923 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69e925u; recomp_jump(c, 0x69e910u); return; }  /* 0069e925 JNE 0x69e910 */
    c->eip = 0x69e925u; recomp_jump(c, 0x69e927u); return;
}
__attribute__((noinline)) void fn_0069e927(X86 *RECOMP_CTX c) {
    {   /* 0069e927 PUSH 0xa35378 */
        uint32_t v_ = 0xa35378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e92c CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69e931u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x69e92cu; recomp_jump(c, 0x69e931u); return;
}
__attribute__((noinline)) void fn_0069e931(X86 *RECOMP_CTX c) {
    {   /* 0069e931 ADD ESP,0x4 */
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
    {   /* 0069e934 XOR AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] ^ (uint16_t)c->r[0]) & 0xffffu;
        c->r[0] = (c->r[0] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x69e934u; recomp_jump(c, 0x69e937u); return;
}
__attribute__((noinline)) void fn_0069e937(X86 *RECOMP_CTX c) {
    {   /* 0069e937 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0069e938 RET 0x4 */
}
__attribute__((noinline)) void fn_0069e940(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0069e940 MOV EAX,ECX */
    {   /* 0069e942 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e943 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069e945 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69e947u; recomp_jump(c, 0x69e968u); return; }  /* 0069e947 JE 0x69e968 */
    c->eip = 0x69e947u; recomp_jump(c, 0x69e949u); return;
}
__attribute__((noinline)) void fn_0069e949(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[6] & 0xffff0000u) | ((rd16((c->r[4] + 0x8u))) & 0xffffu);  /* 0069e949 MOV SI,word ptr [ESP + 0x8] */
    c->r[7] = c->r[7];  /* 0069e94e MOV EDI,EDI */
    c->eip = 0x69e94eu; recomp_jump(c, 0x69e950u); return;
}
__attribute__((noinline)) void fn_0069e950(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0069e950 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0069e953 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69e955u; recomp_jump(c, 0x69e95cu); return; }  /* 0069e955 JNE 0x69e95c */
    c->eip = 0x69e955u; recomp_jump(c, 0x69e957u); return;
}
__attribute__((noinline)) void fn_0069e957(X86 *RECOMP_CTX c) {
    {   /* 0069e957 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x69e95au; recomp_jump(c, 0x69e968u); return; }  /* 0069e95a JE 0x69e968 */
    c->eip = 0x69e95au; recomp_jump(c, 0x69e95cu); return;
}
__attribute__((noinline)) void fn_0069e95c(X86 *RECOMP_CTX c) {
    {   /* 0069e95c CMP DX,SI */
        uint32_t a_ = (uint16_t)c->r[2], b_ = (uint16_t)c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69e95fu; recomp_jump(c, 0x69e97bu); return; }  /* 0069e95f JE 0x69e97b */
    c->eip = 0x69e95fu; recomp_jump(c, 0x69e961u); return;
}
__attribute__((noinline)) void fn_0069e961(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0069e961 MOV EAX,ECX */
    {   /* 0069e963 INC EDX */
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
    {   /* 0069e964 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69e966u; recomp_jump(c, 0x69e950u); return; }  /* 0069e966 JNE 0x69e950 */
    c->eip = 0x69e966u; recomp_jump(c, 0x69e968u); return;
}
__attribute__((noinline)) void fn_0069e968(X86 *RECOMP_CTX c) {
    {   /* 0069e968 PUSH 0xa353e8 */
        uint32_t v_ = 0xa353e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e96d CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69e972u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x69e96du; recomp_jump(c, 0x69e972u); return;
}
__attribute__((noinline)) void fn_0069e972(X86 *RECOMP_CTX c) {
    {   /* 0069e972 ADD ESP,0x4 */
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
    {   /* 0069e975 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069e977 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0069e978 RET 0x4 */
}
__attribute__((noinline)) void fn_0069e97b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0069e97b MOV EAX,dword ptr [EAX] */
    {   /* 0069e97d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0069e97e RET 0x4 */
}
__attribute__((noinline)) void fn_0069e990(X86 *RECOMP_CTX c) {
    {   /* 0069e990 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069e992 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e993 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = 0x1u;  /* 0069e994 MOV EDI,0x1 */
    c->r[6] = c->r[1];  /* 0069e999 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x69e99bu; recomp_jump(c, 0x69e9bcu); return; }  /* 0069e99b JE 0x69e9bc */
    c->eip = 0x69e99bu; recomp_jump(c, 0x69e99du); return;
}
__attribute__((noinline)) void fn_0069e99d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0069e99d LEA ECX,dword ptr [ECX] */
    c->eip = 0x69e99du; recomp_jump(c, 0x69e9a0u); return;
}
__attribute__((noinline)) void fn_0069e9a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0069e9a0 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0069e9a3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69e9a5u; recomp_jump(c, 0x69e9acu); return; }  /* 0069e9a5 JNE 0x69e9ac */
    c->eip = 0x69e9a5u; recomp_jump(c, 0x69e9a7u); return;
}
__attribute__((noinline)) void fn_0069e9a7(X86 *RECOMP_CTX c) {
    {   /* 0069e9a7 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x69e9aau; recomp_jump(c, 0x69e9bcu); return; }  /* 0069e9aa JE 0x69e9bc */
    c->eip = 0x69e9aau; recomp_jump(c, 0x69e9acu); return;
}
__attribute__((noinline)) void fn_0069e9ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0069e9ac MOV ECX,dword ptr [ESI] */
    {   /* 0069e9ae CALL 0x69eee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69e9b3u);
        recomp_call(c, 0x69eee0u);
    }
    c->eip = 0x69e9aeu; recomp_jump(c, 0x69e9b3u); return;
}
__attribute__((noinline)) void fn_0069e9b3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0069e9b3 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0069e9b6 ADD EDI,EAX */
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
    {   /* 0069e9b8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69e9bau; recomp_jump(c, 0x69e9a0u); return; }  /* 0069e9ba JNE 0x69e9a0 */
    c->eip = 0x69e9bau; recomp_jump(c, 0x69e9bcu); return;
}
__attribute__((noinline)) void fn_0069e9bc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x11u);  /* 0069e9bc LEA EAX,dword ptr [EDI + 0x11] */
    {   /* 0069e9bf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069e9c0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069e9c1 RET */
}
__attribute__((noinline)) void fn_0069e9d0(X86 *RECOMP_CTX c) {
    {   /* 0069e9d0 SUB ESP,0x14 */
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
    {   /* 0069e9d3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e9d4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e9d5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e9d6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0069e9d7 MOV EDI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0069e9d9 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069e9df PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x16u);  /* 0069e9e1 LEA EAX,dword ptr [ESP + 0x16] */
    {   /* 0069e9e5 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x16u), (uint8_t)((uint8_t)c->r[3]));  /* 0069e9e7 MOV byte ptr [ESP + 0x16],BL */
    c->r[5] = rd32((c->r[1] + 0x14u));  /* 0069e9eb MOV EBP,dword ptr [ECX + 0x14] */
    {   /* 0069e9ee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069e9ef CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69e9f4u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x69e9efu; recomp_jump(c, 0x69e9f4u); return;
}
__attribute__((noinline)) void fn_0069e9f4(X86 *RECOMP_CTX c) {
    {   /* 0069e9f4 CMP EDI,EBX */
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
    c->r[6] = c->r[7];  /* 0069e9f6 MOV ESI,EDI */
    if (c->eflags_zf) { c->eip = 0x69e9f8u; recomp_jump(c, 0x69ea1bu); return; }  /* 0069e9f8 JE 0x69ea1b */
    c->eip = 0x69e9f8u; recomp_jump(c, 0x69e9fau); return;
}
__attribute__((noinline)) void fn_0069e9fa(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0069e9fa LEA EBX,dword ptr [EBX] */
    c->eip = 0x69e9fau; recomp_jump(c, 0x69ea00u); return;
}
__attribute__((noinline)) void fn_0069ea00(X86 *RECOMP_CTX c) {
    {   /* 0069ea00 CMP dword ptr [ESI + 0x4],EBX */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x69ea03u; recomp_jump(c, 0x69ea09u); return; }  /* 0069ea03 JNE 0x69ea09 */
    c->eip = 0x69ea03u; recomp_jump(c, 0x69ea05u); return;
}
__attribute__((noinline)) void fn_0069ea05(X86 *RECOMP_CTX c) {
    {   /* 0069ea05 CMP dword ptr [ESI],EBX */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x69ea07u; recomp_jump(c, 0x69ea1bu); return; }  /* 0069ea07 JE 0x69ea1b */
    c->eip = 0x69ea07u; recomp_jump(c, 0x69ea09u); return;
}
__attribute__((noinline)) void fn_0069ea09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0069ea09 MOV ECX,dword ptr [ESI] */
    {   /* 0069ea0b CALL 0x69ef20 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ea10u);
        recomp_call(c, 0x69ef20u);
    }
    c->eip = 0x69ea0bu; recomp_jump(c, 0x69ea10u); return;
}
__attribute__((noinline)) void fn_0069ea10(X86 *RECOMP_CTX c) {
    {   /* 0069ea10 INC byte ptr [ESP + 0x12] */
        uint32_t ad_ = (c->r[4] + 0x12u);
        uint32_t a_ = rd8(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0069ea14 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0069ea17 CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x69ea19u; recomp_jump(c, 0x69ea00u); return; }  /* 0069ea19 JNE 0x69ea00 */
    c->eip = 0x69ea19u; recomp_jump(c, 0x69ea1bu); return;
}
__attribute__((noinline)) void fn_0069ea1b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0069ea1b MOV CL,byte ptr [ESP + 0x12] */
    wr8(c->r[5], (uint8_t)((uint8_t)c->r[1]));  /* 0069ea1f MOV byte ptr [EBP],CL */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0069ea22 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0069ea25 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x13u), (uint8_t)(0xffu));  /* 0069ea27 MOV byte ptr [ESP + 0x13],0xff */
    if (c->eflags_zf) { c->eip = 0x69ea2cu; recomp_jump(c, 0x69ea3cu); return; }  /* 0069ea2c JE 0x69ea3c */
    c->eip = 0x69ea2cu; recomp_jump(c, 0x69ea2eu); return;
}
__attribute__((noinline)) void fn_0069ea2e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0069ea2e MOV EAX,dword ptr [EAX] */
    {   /* 0069ea30 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0069ea31 MOV ECX,EDI */
    {   /* 0069ea33 CALL 0x69e900 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ea38u);
        recomp_call(c, 0x69e900u);
    }
    c->eip = 0x69ea33u; recomp_jump(c, 0x69ea38u); return;
}
__attribute__((noinline)) void fn_0069ea38(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[0]));  /* 0069ea38 MOV byte ptr [ESP + 0x13],AL */
    c->eip = 0x69ea38u; recomp_jump(c, 0x69ea3cu); return;
}
__attribute__((noinline)) void fn_0069ea3c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069ea3c MOV ECX,dword ptr [0xad7800] */
    {   /* 0069ea42 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x17u);  /* 0069ea44 LEA EDX,dword ptr [ESP + 0x17] */
    {   /* 0069ea48 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ea49 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ea4eu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x69ea49u; recomp_jump(c, 0x69ea4eu); return;
}
__attribute__((noinline)) void fn_0069ea4e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 0069ea4e MOV EAX,dword ptr [EDI + 0xc] */
    {   /* 0069ea51 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0069ea53 MOV dword ptr [ESP + 0x14],EBX */
    if (c->eflags_zf) { c->eip = 0x69ea57u; recomp_jump(c, 0x69ea60u); return; }  /* 0069ea57 JE 0x69ea60 */
    c->eip = 0x69ea57u; recomp_jump(c, 0x69ea59u); return;
}
__attribute__((noinline)) void fn_0069ea59(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0069ea59 MOV EAX,dword ptr [EAX + 0xc] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0069ea5c MOV dword ptr [ESP + 0x14],EAX */
    c->eip = 0x69ea5cu; recomp_jump(c, 0x69ea60u); return;
}
__attribute__((noinline)) void fn_0069ea60(X86 *RECOMP_CTX c) {
    {   /* 0069ea60 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0069ea62 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0069ea66 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0069ea67 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069ea6d CALL 0x45a020 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ea72u);
        recomp_call(c, 0x45a020u);
    }
    c->eip = 0x69ea6du; recomp_jump(c, 0x69ea72u); return;
}
__attribute__((noinline)) void fn_0069ea72(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 0069ea72 MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 0069ea75 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0069ea77 MOV dword ptr [ESP + 0x18],EBX */
    if (c->eflags_zf) { c->eip = 0x69ea7bu; recomp_jump(c, 0x69ea84u); return; }  /* 0069ea7b JE 0x69ea84 */
    c->eip = 0x69ea7bu; recomp_jump(c, 0x69ea7du); return;
}
__attribute__((noinline)) void fn_0069ea7d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 0069ea7d MOV EDX,dword ptr [EAX + 0xc] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0069ea80 MOV dword ptr [ESP + 0x18],EDX */
    c->eip = 0x69ea80u; recomp_jump(c, 0x69ea84u); return;
}
__attribute__((noinline)) void fn_0069ea84(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069ea84 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069ea8a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0069ea8c LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0069ea90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ea91 CALL 0x45a020 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ea96u);
        recomp_call(c, 0x45a020u);
    }
    c->eip = 0x69ea91u; recomp_jump(c, 0x69ea96u); return;
}
__attribute__((noinline)) void fn_0069ea96(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x14u));  /* 0069ea96 MOV EAX,dword ptr [EDI + 0x14] */
    {   /* 0069ea99 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0069ea9b MOV dword ptr [ESP + 0x1c],EBX */
    if (c->eflags_zf) { c->eip = 0x69ea9fu; recomp_jump(c, 0x69eaa8u); return; }  /* 0069ea9f JE 0x69eaa8 */
    c->eip = 0x69ea9fu; recomp_jump(c, 0x69eaa1u); return;
}
__attribute__((noinline)) void fn_0069eaa1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0069eaa1 MOV ECX,dword ptr [EAX + 0xc] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0069eaa4 MOV dword ptr [ESP + 0x1c],ECX */
    c->eip = 0x69eaa4u; recomp_jump(c, 0x69eaa8u); return;
}
__attribute__((noinline)) void fn_0069eaa8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069eaa8 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069eaae PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0069eab0 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0069eab4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069eab5 CALL 0x45a020 */
        c->r[4] -= 4; wr32(c->r[4], 0x69eabau);
        recomp_call(c, 0x45a020u);
    }
    c->eip = 0x69eab5u; recomp_jump(c, 0x69eabau); return;
}
__attribute__((noinline)) void fn_0069eaba(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x18u));  /* 0069eaba MOV EDI,dword ptr [EDI + 0x18] */
    {   /* 0069eabd CMP EDI,EBX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0069eabf MOV dword ptr [ESP + 0x20],EBX */
    if (c->eflags_zf) { c->eip = 0x69eac3u; recomp_jump(c, 0x69eaccu); return; }  /* 0069eac3 JE 0x69eacc */
    c->eip = 0x69eac3u; recomp_jump(c, 0x69eac5u); return;
}
__attribute__((noinline)) void fn_0069eac5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 0069eac5 MOV EAX,dword ptr [EDI + 0xc] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0069eac8 MOV dword ptr [ESP + 0x20],EAX */
    c->eip = 0x69eac8u; recomp_jump(c, 0x69eaccu); return;
}
__attribute__((noinline)) void fn_0069eacc(X86 *RECOMP_CTX c) {
    {   /* 0069eacc PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0069eace LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0069ead2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0069ead3 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069ead9 CALL 0x45a020 */
        c->r[4] -= 4; wr32(c->r[4], 0x69eadeu);
        recomp_call(c, 0x45a020u);
    }
    c->eip = 0x69ead9u; recomp_jump(c, 0x69eadeu); return;
}
__attribute__((noinline)) void fn_0069eade(X86 *RECOMP_CTX c) {
    {   /* 0069eade POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069eadf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069eae0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0069eae1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0069eae2 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069eae5 RET */
}
__attribute__((noinline)) void fn_0069eaf0(X86 *RECOMP_CTX c) {
    {   /* 0069eaf0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069eaf2 PUSH 0x986a5b */
        uint32_t v_ = 0x986a5bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0069eaf7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0069eafd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0069eafe MOV dword ptr FS:[0x0],ESP */
    {   /* 0069eb05 SUB ESP,0x1c */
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
    {   /* 0069eb08 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069eb09 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069eb0a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069eb0b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x12u);  /* 0069eb0d LEA EAX,dword ptr [ESP + 0x12] */
    c->r[5] = c->r[1];  /* 0069eb11 MOV EBP,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0069eb13 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069eb19 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069eb1a CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69eb1fu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69eb1au; recomp_jump(c, 0x69eb1fu); return;
}
__attribute__((noinline)) void fn_0069eb1f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xeu))) & 0xffu);  /* 0069eb1f MOV AL,byte ptr [ESP + 0xe] */
    {   /* 0069eb23 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069eb25 CMP AL,BL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0069eb27 MOV dword ptr [ESP + 0x10],EBX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x69eb2bu; recomp_jump(c, 0x69ebbcu); return; }  /* 0069eb2b JBE 0x69ebbc */
    c->eip = 0x69eb2bu; recomp_jump(c, 0x69eb31u); return;
}
__attribute__((noinline)) void fn_0069eb31(X86 *RECOMP_CTX c) {
    {   /* 0069eb31 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x69eb31u; recomp_jump(c, 0x69eb32u); return;
}
__attribute__((noinline)) void fn_0069eb32(X86 *RECOMP_CTX c) {
    {   /* 0069eb32 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069eb34 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69eb39u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x69eb34u; recomp_jump(c, 0x69eb39u); return;
}
__attribute__((noinline)) void fn_0069eb39(X86 *RECOMP_CTX c) {
    {   /* 0069eb39 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0069eb3c MOV dword ptr [ESP + 0x28],EAX */
    {   /* 0069eb40 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0069eb42 MOV dword ptr [ESP + 0x34],EBX */
    if (c->eflags_zf) { c->eip = 0x69eb46u; recomp_jump(c, 0x69eb53u); return; }  /* 0069eb46 JE 0x69eb53 */
    c->eip = 0x69eb46u; recomp_jump(c, 0x69eb48u); return;
}
__attribute__((noinline)) void fn_0069eb48(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0069eb48 MOV ECX,EAX */
    {   /* 0069eb4a CALL 0x69f0d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69eb4fu);
        recomp_call(c, 0x69f0d0u);
    }
    c->eip = 0x69eb4au; recomp_jump(c, 0x69eb4fu); return;
}
__attribute__((noinline)) void fn_0069eb4f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0069eb4f MOV EDI,EAX */
    c->eip = 0x69eb51u; recomp_jump(c, 0x69eb55u); return;  /* 0069eb51 JMP 0x69eb55 */
}
__attribute__((noinline)) void fn_0069eb53(X86 *RECOMP_CTX c) {
    {   /* 0069eb53 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x69eb53u; recomp_jump(c, 0x69eb55u); return;
}
__attribute__((noinline)) void fn_0069eb55(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0069eb55 MOV ECX,EDI */
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 0069eb57 MOV dword ptr [ESP + 0x34],0xffffffff */
    {   /* 0069eb5f CALL 0x69efd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69eb64u);
        recomp_call(c, 0x69efd0u);
    }
    c->eip = 0x69eb5fu; recomp_jump(c, 0x69eb64u); return;
}
__attribute__((noinline)) void fn_0069eb64(X86 *RECOMP_CTX c) {
    {   /* 0069eb64 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x69eb66u; recomp_jump(c, 0x69eba5u); return; }  /* 0069eb66 JE 0x69eba5 */
    c->eip = 0x69eb66u; recomp_jump(c, 0x69eb68u); return;
}
__attribute__((noinline)) void fn_0069eb68(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 0069eb68 MOV ECX,dword ptr [EBP + 0x4] */
    {   /* 0069eb6b CMP ECX,EBX */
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
    c->r[0] = (c->r[5] + 0x4u);  /* 0069eb6d LEA EAX,dword ptr [EBP + 0x4] */
    c->r[6] = c->r[5];  /* 0069eb70 MOV ESI,EBP */
    if (c->eflags_zf) { c->eip = 0x69eb72u; recomp_jump(c, 0x69eb80u); return; }  /* 0069eb72 JE 0x69eb80 */
    c->eip = 0x69eb72u; recomp_jump(c, 0x69eb74u); return;
}
__attribute__((noinline)) void fn_0069eb74(X86 *RECOMP_CTX c) {
L_0069eb74: ;
    c->r[6] = rd32(c->r[0]);  /* 0069eb74 MOV ESI,dword ptr [EAX] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0069eb76 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0069eb79 CMP ECX,EBX */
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
    c->r[0] = (c->r[6] + 0x4u);  /* 0069eb7b LEA EAX,dword ptr [ESI + 0x4] */
    if (!c->eflags_zf) { recomp_jump(c, 0x0069eb74u); }  /* 0069eb7e JNE 0x69eb74 */
    c->eip = 0x69eb7eu; recomp_jump(c, 0x69eb80u); return;
}
__attribute__((noinline)) void fn_0069eb80(X86 *RECOMP_CTX c) {
    {   /* 0069eb80 CMP dword ptr [ESI],EBX */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x69eb82u; recomp_jump(c, 0x69eba3u); return; }  /* 0069eb82 JE 0x69eba3 */
    c->eip = 0x69eb82u; recomp_jump(c, 0x69eb84u); return;
}
__attribute__((noinline)) void fn_0069eb84(X86 *RECOMP_CTX c) {
    {   /* 0069eb84 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069eb86 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69eb8bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x69eb86u; recomp_jump(c, 0x69eb8bu); return;
}
__attribute__((noinline)) void fn_0069eb8b(X86 *RECOMP_CTX c) {
    {   /* 0069eb8b ADD ESP,0x4 */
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
    {   /* 0069eb8e CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x69eb90u; recomp_jump(c, 0x69eb9cu); return; }  /* 0069eb90 JE 0x69eb9c */
    c->eip = 0x69eb90u; recomp_jump(c, 0x69eb92u); return;
}
__attribute__((noinline)) void fn_0069eb92(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0069eb92 MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0069eb94 MOV dword ptr [EAX + 0x4],EBX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0069eb97 MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x69eb9au; recomp_jump(c, 0x69eba5u); return;  /* 0069eb9a JMP 0x69eba5 */
}
__attribute__((noinline)) void fn_0069eb9c(X86 *RECOMP_CTX c) {
    {   /* 0069eb9c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0069eb9e MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x69eba1u; recomp_jump(c, 0x69eba5u); return;  /* 0069eba1 JMP 0x69eba5 */
}
__attribute__((noinline)) void fn_0069eba3(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0069eba3 MOV dword ptr [ESI],EDI */
    c->eip = 0x69eba3u; recomp_jump(c, 0x69eba5u); return;
}
__attribute__((noinline)) void fn_0069eba5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0069eba5 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = (uint32_t)(rd8((c->r[4] + 0x12u)));  /* 0069eba9 MOVZX ECX,byte ptr [ESP + 0x12] */
    {   /* 0069ebae INC EAX */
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
    {   /* 0069ebaf CMP EAX,ECX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0069ebb1 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x69ebb5u; recomp_jump(c, 0x69eb32u); return; }  /* 0069ebb5 JB 0x69eb32 */
    c->eip = 0x69ebb5u; recomp_jump(c, 0x69ebbbu); return;
}
__attribute__((noinline)) void fn_0069ebbb(X86 *RECOMP_CTX c) {
    {   /* 0069ebbb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x69ebbbu; recomp_jump(c, 0x69ebbcu); return;
}
__attribute__((noinline)) void fn_0069ebbc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069ebbc MOV ECX,dword ptr [0xad7800] */
    {   /* 0069ebc2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x13u);  /* 0069ebc4 LEA EDX,dword ptr [ESP + 0x13] */
    {   /* 0069ebc8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ebc9 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ebceu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69ebc9u; recomp_jump(c, 0x69ebceu); return;
}
__attribute__((noinline)) void fn_0069ebce(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 0069ebce MOV AL,byte ptr [ESP + 0xf] */
    {   /* 0069ebd2 CMP AL,0xff */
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
    if (c->eflags_zf) { c->eip = 0x69ebd4u; recomp_jump(c, 0x69ec04u); return; }  /* 0069ebd4 JE 0x69ec04 */
    c->eip = 0x69ebd4u; recomp_jump(c, 0x69ebd6u); return;
}
__attribute__((noinline)) void fn_0069ebd6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0])) & 0xffffu);  /* 0069ebd6 MOVSX AX,AL */
    c->r[1] = c->r[5];  /* 0069ebda MOV ECX,EBP */
    {   /* 0069ebdc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ebdd CALL 0x69e940 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ebe2u);
        recomp_call(c, 0x69e940u);
    }
    c->eip = 0x69ebddu; recomp_jump(c, 0x69ebe2u); return;
}
__attribute__((noinline)) void fn_0069ebe2(X86 *RECOMP_CTX c) {
    {   /* 0069ebe2 CMP EBP,EBX */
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
    c->r[1] = c->r[5];  /* 0069ebe4 MOV ECX,EBP */
    if (c->eflags_zf) { c->eip = 0x69ebe6u; recomp_jump(c, 0x69ec07u); return; }  /* 0069ebe6 JE 0x69ec07 */
    c->eip = 0x69ebe6u; recomp_jump(c, 0x69ebe8u); return;
}
__attribute__((noinline)) void fn_0069ebe8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0069ebe8 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0069ebeb CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69ebedu; recomp_jump(c, 0x69ebf3u); return; }  /* 0069ebed JNE 0x69ebf3 */
    c->eip = 0x69ebedu; recomp_jump(c, 0x69ebefu); return;
}
__attribute__((noinline)) void fn_0069ebef(X86 *RECOMP_CTX c) {
    {   /* 0069ebef CMP dword ptr [ECX],EBX */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x69ebf1u; recomp_jump(c, 0x69ec07u); return; }  /* 0069ebf1 JE 0x69ec07 */
    c->eip = 0x69ebf1u; recomp_jump(c, 0x69ebf3u); return;
}
__attribute__((noinline)) void fn_0069ebf3(X86 *RECOMP_CTX c) {
    {   /* 0069ebf3 CMP EAX,dword ptr [ECX] */
        uint32_t a_ = c->r[0], b_ = rd32(c->r[1]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ebf5u; recomp_jump(c, 0x69ebffu); return; }  /* 0069ebf5 JE 0x69ebff */
    c->eip = 0x69ebf5u; recomp_jump(c, 0x69ebf7u); return;
}
__attribute__((noinline)) void fn_0069ebf7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[2];  /* 0069ebf7 MOV ECX,EDX */
    {   /* 0069ebf9 CMP ECX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x69ebfbu; recomp_jump(c, 0x69ebe8u); return; }  /* 0069ebfb JNE 0x69ebe8 */
    c->eip = 0x69ebfbu; recomp_jump(c, 0x69ebfdu); return;
}
__attribute__((noinline)) void fn_0069ebfd(X86 *RECOMP_CTX c) {
    c->eip = 0x69ebfdu; recomp_jump(c, 0x69ec07u); return;  /* 0069ebfd JMP 0x69ec07 */
}
__attribute__((noinline)) void fn_0069ebff(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[1]));  /* 0069ebff MOV dword ptr [EBP + 0x8],ECX */
    c->eip = 0x69ec02u; recomp_jump(c, 0x69ec07u); return;  /* 0069ec02 JMP 0x69ec07 */
}
__attribute__((noinline)) void fn_0069ec04(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[3]));  /* 0069ec04 MOV dword ptr [EBP + 0x8],EBX */
    c->eip = 0x69ec04u; recomp_jump(c, 0x69ec07u); return;
}
__attribute__((noinline)) void fn_0069ec07(X86 *RECOMP_CTX c) {
    {   /* 0069ec07 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0069ec09 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0069ec0d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0069ec0e MOV ECX,dword ptr [0xad7800] */
    {   /* 0069ec14 CALL 0x457560 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ec19u);
        recomp_call(c, 0x457560u);
    }
    c->eip = 0x69ec14u; recomp_jump(c, 0x69ec19u); return;
}
__attribute__((noinline)) void fn_0069ec19(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0069ec19 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0069ec1d CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x69ec1fu; recomp_jump(c, 0x69ec42u); return; }  /* 0069ec1f JE 0x69ec42 */
    c->eip = 0x69ec1fu; recomp_jump(c, 0x69ec21u); return;
}
__attribute__((noinline)) void fn_0069ec21(X86 *RECOMP_CTX c) {
    {   /* 0069ec21 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec22 PUSH 0xab1ae4 */
        uint32_t v_ = 0xab1ae4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec27 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec2c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec2e CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ec33u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x69ec2eu; recomp_jump(c, 0x69ec33u); return;
}
__attribute__((noinline)) void fn_0069ec33(X86 *RECOMP_CTX c) {
    {   /* 0069ec33 ADD ESP,0x4 */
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
    {   /* 0069ec36 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec37 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x69ec3cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x69ec37u; recomp_jump(c, 0x69ec3cu); return;
}
__attribute__((noinline)) void fn_0069ec3c(X86 *RECOMP_CTX c) {
    {   /* 0069ec3c ADD ESP,0x14 */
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
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0069ec3f MOV dword ptr [EBP + 0xc],EAX */
    c->eip = 0x69ec3fu; recomp_jump(c, 0x69ec42u); return;
}
__attribute__((noinline)) void fn_0069ec42(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069ec42 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069ec48 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0069ec4a LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0069ec4e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec4f CALL 0x457560 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ec54u);
        recomp_call(c, 0x457560u);
    }
    c->eip = 0x69ec4fu; recomp_jump(c, 0x69ec54u); return;
}
__attribute__((noinline)) void fn_0069ec54(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0069ec54 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0069ec58 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x69ec5au; recomp_jump(c, 0x69ec7du); return; }  /* 0069ec5a JE 0x69ec7d */
    c->eip = 0x69ec5au; recomp_jump(c, 0x69ec5cu); return;
}
__attribute__((noinline)) void fn_0069ec5c(X86 *RECOMP_CTX c) {
    {   /* 0069ec5c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec5d PUSH 0xab19f8 */
        uint32_t v_ = 0xab19f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec62 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec67 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec68 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec69 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ec6eu);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x69ec69u; recomp_jump(c, 0x69ec6eu); return;
}
__attribute__((noinline)) void fn_0069ec6e(X86 *RECOMP_CTX c) {
    {   /* 0069ec6e ADD ESP,0x4 */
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
    {   /* 0069ec71 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec72 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x69ec77u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x69ec72u; recomp_jump(c, 0x69ec77u); return;
}
__attribute__((noinline)) void fn_0069ec77(X86 *RECOMP_CTX c) {
    {   /* 0069ec77 ADD ESP,0x14 */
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
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[0]));  /* 0069ec7a MOV dword ptr [EBP + 0x10],EAX */
    c->eip = 0x69ec7au; recomp_jump(c, 0x69ec7du); return;
}
__attribute__((noinline)) void fn_0069ec7d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069ec7d MOV ECX,dword ptr [0xad7800] */
    {   /* 0069ec83 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 0069ec85 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0069ec89 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec8a CALL 0x457560 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ec8fu);
        recomp_call(c, 0x457560u);
    }
    c->eip = 0x69ec8au; recomp_jump(c, 0x69ec8fu); return;
}
__attribute__((noinline)) void fn_0069ec8f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0069ec8f MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0069ec93 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x69ec95u; recomp_jump(c, 0x69ecb8u); return; }  /* 0069ec95 JE 0x69ecb8 */
    c->eip = 0x69ec95u; recomp_jump(c, 0x69ec97u); return;
}
__attribute__((noinline)) void fn_0069ec97(X86 *RECOMP_CTX c) {
    {   /* 0069ec97 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec98 PUSH 0xab1b00 */
        uint32_t v_ = 0xab1b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ec9d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069eca2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069eca3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069eca4 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x69eca9u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x69eca4u; recomp_jump(c, 0x69eca9u); return;
}
__attribute__((noinline)) void fn_0069eca9(X86 *RECOMP_CTX c) {
    {   /* 0069eca9 ADD ESP,0x4 */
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
    {   /* 0069ecac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ecad CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x69ecb2u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x69ecadu; recomp_jump(c, 0x69ecb2u); return;
}
__attribute__((noinline)) void fn_0069ecb2(X86 *RECOMP_CTX c) {
    {   /* 0069ecb2 ADD ESP,0x14 */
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
    wr32((c->r[5] + 0x14u), (uint32_t)(c->r[0]));  /* 0069ecb5 MOV dword ptr [EBP + 0x14],EAX */
    c->eip = 0x69ecb5u; recomp_jump(c, 0x69ecb8u); return;
}
__attribute__((noinline)) void fn_0069ecb8(X86 *RECOMP_CTX c) {
    {   /* 0069ecb8 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0069ecba LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0069ecbe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0069ecbf MOV ECX,dword ptr [0xad7800] */
    {   /* 0069ecc5 CALL 0x457560 */
        c->r[4] -= 4; wr32(c->r[4], 0x69eccau);
        recomp_call(c, 0x457560u);
    }
    c->eip = 0x69ecc5u; recomp_jump(c, 0x69eccau); return;
}
__attribute__((noinline)) void fn_0069ecca(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0069ecca MOV EDX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0069ecce MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0069ecd2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[5] + 0x18u), (uint32_t)(c->r[2]));  /* 0069ecd3 MOV dword ptr [EBP + 0x18],EDX */
    {   /* 0069ecd6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0069ecd7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0069ecd8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0069ecdf ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069ece2 RET */
}
__attribute__((noinline)) void fn_0069ed00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0069ed00 MOV EAX,dword ptr FS:[0x0] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0069ed06 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 0069ed0a PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ed0c PUSH 0x986a83 */
        uint32_t v_ = 0x986a83u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ed11 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0069ed12 MOV dword ptr FS:[0x0],ESP */
    {   /* 0069ed19 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069ed1b SUB ESP,0x8 */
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
    {   /* 0069ed1e CMP EDX,EAX */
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
    {   /* 0069ed20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0069ed21 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0069ed23 MOV dword ptr [ESI],EAX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0069ed25 MOV dword ptr [ESI + 0x4],EAX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0069ed28 MOV dword ptr [ESI + 0x8],EAX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0069ed2b MOV dword ptr [ESI + 0xc],EAX */
    if (c->eflags_zf) { c->eip = 0x69ed2eu; recomp_jump(c, 0x69ee0au); return; }  /* 0069ed2e JE 0x69ee0a */
    c->eip = 0x69ed2eu; recomp_jump(c, 0x69ed34u); return;
}
__attribute__((noinline)) void fn_0069ed34(X86 *RECOMP_CTX c) {
    {   /* 0069ed34 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x28u));  /* 0069ed35 MOV EBX,dword ptr [ESP + 0x28] */
    {   /* 0069ed39 CMP EBX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x69ed3bu; recomp_jump(c, 0x69edf5u); return; }  /* 0069ed3b JE 0x69edf5 */
    c->eip = 0x69ed3bu; recomp_jump(c, 0x69ed41u); return;
}
__attribute__((noinline)) void fn_0069ed41(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0069ed41 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0069ed45 CMP ECX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x69ed47u; recomp_jump(c, 0x69edf5u); return; }  /* 0069ed47 JE 0x69edf5 */
    c->eip = 0x69ed47u; recomp_jump(c, 0x69ed4du); return;
}
__attribute__((noinline)) void fn_0069ed4d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[1]));  /* 0069ed4d MOV dword ptr [ESI + 0x14],ECX */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0069ed50 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0069ed54 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ed55 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 0069ed56 MOV dword ptr [ESI + 0xc],EBX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[2]));  /* 0069ed59 MOV dword ptr [ESI + 0x10],EDX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[1]));  /* 0069ed5c MOV dword ptr [ESI + 0x18],ECX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0069ed5f MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0069ed63 MOV dword ptr [ESP + 0x14],EAX */
    c->r[2] = (c->r[4] + 0x10u);  /* 0069ed67 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0069ed6b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0069ed6c MOV ECX,EBX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0069ed6e MOV dword ptr [ESP + 0x24],EAX */
    {   /* 0069ed72 CALL 0x526130 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ed77u);
        recomp_call(c, 0x526130u);
    }
    c->eip = 0x69ed72u; recomp_jump(c, 0x69ed77u); return;
}
__attribute__((noinline)) void fn_0069ed77(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + 0x10u);  /* 0069ed77 LEA EDI,dword ptr [ESP + 0x10] */
    c->eip = 0x69ed7bu; recomp_jump(c, 0x69ed80u); return;  /* 0069ed7b JMP 0x69ed80 */
}
__attribute__((noinline)) void fn_0069ed80(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[7]);  /* 0069ed80 MOV EBP,dword ptr [EDI] */
    {   /* 0069ed82 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ed84u; recomp_jump(c, 0x69edcdu); return; }  /* 0069ed84 JE 0x69edcd */
    c->eip = 0x69ed84u; recomp_jump(c, 0x69ed86u); return;
}
__attribute__((noinline)) void fn_0069ed86(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0069ed86 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0069ed89 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ed8b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ed90u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x69ed8bu; recomp_jump(c, 0x69ed90u); return;
}
__attribute__((noinline)) void fn_0069ed90(X86 *RECOMP_CTX c) {
    {   /* 0069ed90 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0069ed93 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 0069ed97 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)(0x1u));  /* 0069ed99 MOV byte ptr [ESP + 0x20],0x1 */
    if (c->eflags_zf) { c->eip = 0x69ed9eu; recomp_jump(c, 0x69edbau); return; }  /* 0069ed9e JE 0x69edba */
    c->eip = 0x69ed9eu; recomp_jump(c, 0x69eda0u); return;
}
__attribute__((noinline)) void fn_0069eda0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0069eda0 MOV ECX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0069eda4 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0069eda8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069eda9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0069edaa MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0069edae PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069edaf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069edb0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0069edb1 MOV ECX,EAX */
    {   /* 0069edb3 CALL 0x69f0f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69edb8u);
        recomp_call(c, 0x69f0f0u);
    }
    c->eip = 0x69edb3u; recomp_jump(c, 0x69edb8u); return;
}
__attribute__((noinline)) void fn_0069edb8(X86 *RECOMP_CTX c) {
    c->eip = 0x69edb8u; recomp_jump(c, 0x69edbcu); return;  /* 0069edb8 JMP 0x69edbc */
}
__attribute__((noinline)) void fn_0069edba(X86 *RECOMP_CTX c) {
    {   /* 0069edba XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x69edbau; recomp_jump(c, 0x69edbcu); return;
}
__attribute__((noinline)) void fn_0069edbc(X86 *RECOMP_CTX c) {
    {   /* 0069edbc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0069edbd MOV ECX,ESI */
    wr8((c->r[4] + 0x24u), (uint8_t)(0x0u));  /* 0069edbf MOV byte ptr [ESP + 0x24],0x0 */
    {   /* 0069edc4 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x69edc9u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x69edc4u; recomp_jump(c, 0x69edc9u); return;
}
__attribute__((noinline)) void fn_0069edc9(X86 *RECOMP_CTX c) {
    {   /* 0069edc9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69edcbu; recomp_jump(c, 0x69ed80u); return; }  /* 0069edcb JNE 0x69ed80 */
    c->eip = 0x69edcbu; recomp_jump(c, 0x69edcdu); return;
}
__attribute__((noinline)) void fn_0069edcd(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0069edcd LEA ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 0069edd1 MOV dword ptr [ESP + 0x20],0xffffffff */
    {   /* 0069edd9 CALL 0x525620 */
        c->r[4] -= 4; wr32(c->r[4], 0x69eddeu);
        recomp_call(c, 0x525620u);
    }
    c->eip = 0x69edd9u; recomp_jump(c, 0x69eddeu); return;
}
__attribute__((noinline)) void fn_0069edde(X86 *RECOMP_CTX c) {
    {   /* 0069edde POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069eddf POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0069ede0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = c->r[6];  /* 0069ede1 MOV EAX,ESI */
    {   /* 0069ede3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0069ede4 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0069ede8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0069edef ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0069edf2 RET 0x10 */
}
__attribute__((noinline)) void fn_0069edf5(X86 *RECOMP_CTX c) {
    {   /* 0069edf5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = c->r[6];  /* 0069edf6 MOV EAX,ESI */
    {   /* 0069edf8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0069edf9 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0069edfd MOV dword ptr FS:[0x0],ECX */
    {   /* 0069ee04 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0069ee07 RET 0x10 */
}
__attribute__((noinline)) void fn_0069ee0a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0069ee0a MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[6];  /* 0069ee0e MOV EAX,ESI */
    {   /* 0069ee10 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0069ee11 MOV dword ptr FS:[0x0],ECX */
    {   /* 0069ee18 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0069ee1b RET 0x10 */
}
__attribute__((noinline)) void fn_0069ee20(X86 *RECOMP_CTX c) {
    {   /* 0069ee20 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ee22 PUSH 0x986a98 */
        uint32_t v_ = 0x986a98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0069ee27 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0069ee2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0069ee2e MOV dword ptr FS:[0x0],ESP */
    {   /* 0069ee35 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ee36 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ee37 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0069ee38 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0069ee3a MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0069ee3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ee3e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ee43u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x69ee3eu; recomp_jump(c, 0x69ee43u); return;
}
__attribute__((noinline)) void fn_0069ee43(X86 *RECOMP_CTX c) {
    {   /* 0069ee43 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[7]));  /* 0069ee45 MOV dword ptr [ESI + 0x10],EDI */
    wr16((c->r[6] + 0x16u), (uint16_t)((uint16_t)c->r[7]));  /* 0069ee48 MOV word ptr [ESI + 0x16],DI */
    wr16((c->r[6] + 0x14u), (uint16_t)((uint16_t)c->r[7]));  /* 0069ee4c MOV word ptr [ESI + 0x14],DI */
    c->r[0] = rd32(c->r[6]);  /* 0069ee50 MOV EAX,dword ptr [ESI] */
    {   /* 0069ee52 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ee53 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ee58u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x69ee53u; recomp_jump(c, 0x69ee58u); return;
}
__attribute__((noinline)) void fn_0069ee58(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0069ee58 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0069ee5c ADD ESP,0x8 */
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
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0069ee5f MOV dword ptr [ESI],EDI */
    wr16((c->r[6] + 0x6u), (uint16_t)((uint16_t)c->r[7]));  /* 0069ee61 MOV word ptr [ESI + 0x6],DI */
    wr16((c->r[6] + 0x4u), (uint16_t)((uint16_t)c->r[7]));  /* 0069ee65 MOV word ptr [ESI + 0x4],DI */
    {   /* 0069ee69 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069ee6a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0069ee6b MOV dword ptr FS:[0x0],ECX */
    {   /* 0069ee72 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069ee75 RET */
}
__attribute__((noinline)) void fn_0069ee80(X86 *RECOMP_CTX c) {
    {   /* 0069ee80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0069ee81 MOV ESI,ECX */
    {   /* 0069ee83 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ee85u; recomp_jump(c, 0x69eecfu); return; }  /* 0069ee85 JE 0x69eecf */
    c->eip = 0x69ee85u; recomp_jump(c, 0x69ee87u); return;
}
__attribute__((noinline)) void fn_0069ee87(X86 *RECOMP_CTX c) {
    {   /* 0069ee87 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x69ee87u; recomp_jump(c, 0x69ee88u); return;
}
__attribute__((noinline)) void fn_0069ee88(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0069ee88 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0069ee8b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69ee8du; recomp_jump(c, 0x69ee94u); return; }  /* 0069ee8d JNE 0x69ee94 */
    c->eip = 0x69ee8du; recomp_jump(c, 0x69ee8fu); return;
}
__attribute__((noinline)) void fn_0069ee8f(X86 *RECOMP_CTX c) {
    {   /* 0069ee8f CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x69ee92u; recomp_jump(c, 0x69eeceu); return; }  /* 0069ee92 JE 0x69eece */
    c->eip = 0x69ee92u; recomp_jump(c, 0x69ee94u); return;
}
__attribute__((noinline)) void fn_0069ee94(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0069ee94 MOV EDI,dword ptr [ESI] */
    {   /* 0069ee96 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ee98u; recomp_jump(c, 0x69eeaau); return; }  /* 0069ee98 JE 0x69eeaa */
    c->eip = 0x69ee98u; recomp_jump(c, 0x69ee9au); return;
}
__attribute__((noinline)) void fn_0069ee9a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0069ee9a MOV ECX,EDI */
    {   /* 0069ee9c CALL 0x69ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x69eea1u);
        recomp_call(c, 0x69ee20u);
    }
    c->eip = 0x69ee9cu; recomp_jump(c, 0x69eea1u); return;
}
__attribute__((noinline)) void fn_0069eea1(X86 *RECOMP_CTX c) {
    {   /* 0069eea1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069eea2 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69eea7u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x69eea2u; recomp_jump(c, 0x69eea7u); return;
}
__attribute__((noinline)) void fn_0069eea7(X86 *RECOMP_CTX c) {
    {   /* 0069eea7 ADD ESP,0x4 */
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
    c->eip = 0x69eea7u; recomp_jump(c, 0x69eeaau); return;
}
__attribute__((noinline)) void fn_0069eeaa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0069eeaa MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0069eead TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69eeafu; recomp_jump(c, 0x69eec6u); return; }  /* 0069eeaf JE 0x69eec6 */
    c->eip = 0x69eeafu; recomp_jump(c, 0x69eeb1u); return;
}
__attribute__((noinline)) void fn_0069eeb1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0069eeb1 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0069eeb4 MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32(c->r[0]);  /* 0069eeb7 MOV EDX,dword ptr [EAX] */
    {   /* 0069eeb9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0069eeba MOV dword ptr [ESI],EDX */
    {   /* 0069eebc CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69eec1u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x69eebcu; recomp_jump(c, 0x69eec1u); return;
}
__attribute__((noinline)) void fn_0069eec1(X86 *RECOMP_CTX c) {
    {   /* 0069eec1 ADD ESP,0x4 */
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
    c->eip = 0x69eec4u; recomp_jump(c, 0x69ee88u); return;  /* 0069eec4 JMP 0x69ee88 */
}
__attribute__((noinline)) void fn_0069eec6(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 0069eec6 MOV dword ptr [ESI],0x0 */
    c->eip = 0x69eeccu; recomp_jump(c, 0x69ee88u); return;  /* 0069eecc JMP 0x69ee88 */
}
__attribute__((noinline)) void fn_0069eece(X86 *RECOMP_CTX c) {
    {   /* 0069eece POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x69eeceu; recomp_jump(c, 0x69eecfu); return;
}
__attribute__((noinline)) void fn_0069eecf(X86 *RECOMP_CTX c) {
    {   /* 0069eecf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069eed0 RET */
}
__attribute__((noinline)) void fn_0069eee0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x10u));  /* 0069eee0 MOV EAX,dword ptr [ECX + 0x10] */
    {   /* 0069eee3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x1u);  /* 0069eee4 LEA ESI,dword ptr [EAX + 0x1] */
    c->eip = 0x69eee4u; recomp_jump(c, 0x69eee7u); return;
}
__attribute__((noinline)) void fn_0069eee7(X86 *RECOMP_CTX c) {
L_0069eee7: ;
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0069eee7 MOV DL,byte ptr [EAX] */
    {   /* 0069eee9 INC EAX */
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
    {   /* 0069eeea TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0069eee7u); }  /* 0069eeec JNE 0x69eee7 */
    c->eip = 0x69eeecu; recomp_jump(c, 0x69eeeeu); return;
}
__attribute__((noinline)) void fn_0069eeee(X86 *RECOMP_CTX c) {
    {   /* 0069eeee SUB EAX,ESI */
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
    c->r[2] = (c->r[2] & 0xffff0000u) | (((uint32_t)((uint8_t)c->r[0])) & 0xffffu);  /* 0069eef0 MOVZX DX,AL */
    c->r[0] = rd32(c->r[1]);  /* 0069eef4 MOV EAX,dword ptr [ECX] */
    c->r[6] = (c->r[0] + 0x1u);  /* 0069eef6 LEA ESI,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 0069eef9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x69eef9u; recomp_jump(c, 0x69ef00u); return;
}
__attribute__((noinline)) void fn_0069ef00(X86 *RECOMP_CTX c) {
L_0069ef00: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0069ef00 MOV CL,byte ptr [EAX] */
    {   /* 0069ef02 INC EAX */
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
    {   /* 0069ef03 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0069ef00u); }  /* 0069ef05 JNE 0x69ef00 */
    c->eip = 0x69ef05u; recomp_jump(c, 0x69ef07u); return;
}
__attribute__((noinline)) void fn_0069ef07(X86 *RECOMP_CTX c) {
    {   /* 0069ef07 SUB EAX,ESI */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint32_t)((uint8_t)c->r[0])) & 0xffffu);  /* 0069ef09 MOVZX AX,AL */
    {   /* 0069ef0d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] + c->r[2] + 0xau);  /* 0069ef0e LEA EAX,dword ptr [EAX + EDX*0x1 + 0xa] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069ef12 RET */
}
__attribute__((noinline)) void fn_0069ef20(X86 *RECOMP_CTX c) {
    {   /* 0069ef20 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ef21 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0069ef22 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 0069ef24 MOV EAX,dword ptr [ESI] */
    c->r[2] = (c->r[0] + 0x1u);  /* 0069ef26 LEA EDX,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 0069ef29 LEA ESP,dword ptr [ESP] */
    c->eip = 0x69ef29u; recomp_jump(c, 0x69ef30u); return;
}
__attribute__((noinline)) void fn_0069ef30(X86 *RECOMP_CTX c) {
L_0069ef30: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0069ef30 MOV CL,byte ptr [EAX] */
    {   /* 0069ef32 INC EAX */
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
    {   /* 0069ef33 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0069ef30u); }  /* 0069ef35 JNE 0x69ef30 */
    c->eip = 0x69ef35u; recomp_jump(c, 0x69ef37u); return;
}
__attribute__((noinline)) void fn_0069ef37(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069ef37 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069ef3d SUB EAX,EDX */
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
    wr8((c->r[4] + 0x6u), (uint8_t)((uint8_t)c->r[0]));  /* 0069ef3f MOV byte ptr [ESP + 0x6],AL */
    {   /* 0069ef43 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xau);  /* 0069ef45 LEA EAX,dword ptr [ESP + 0xa] */
    {   /* 0069ef49 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ef4a CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ef4fu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x69ef4au; recomp_jump(c, 0x69ef4fu); return;
}
__attribute__((noinline)) void fn_0069ef4f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x6u))) & 0xffu);  /* 0069ef4f MOV AL,byte ptr [ESP + 0x6] */
    {   /* 0069ef53 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ef55u; recomp_jump(c, 0x69ef69u); return; }  /* 0069ef55 JE 0x69ef69 */
    c->eip = 0x69ef55u; recomp_jump(c, 0x69ef57u); return;
}
__attribute__((noinline)) void fn_0069ef57(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0069ef57 MOV EDX,dword ptr [ESI] */
    c->r[1] = (uint32_t)((uint8_t)c->r[0]);  /* 0069ef59 MOVZX ECX,AL */
    {   /* 0069ef5c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0069ef5d MOV ECX,dword ptr [0xad7800] */
    {   /* 0069ef63 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ef64 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ef69u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x69ef64u; recomp_jump(c, 0x69ef69u); return;
}
__attribute__((noinline)) void fn_0069ef69(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0069ef69 MOV EAX,dword ptr [ESI + 0x10] */
    c->r[2] = (c->r[0] + 0x1u);  /* 0069ef6c LEA EDX,dword ptr [EAX + 0x1] */
    ;  /* 0069ef6f NOP */
    c->eip = 0x69ef6fu; recomp_jump(c, 0x69ef70u); return;
}
__attribute__((noinline)) void fn_0069ef70(X86 *RECOMP_CTX c) {
L_0069ef70: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0069ef70 MOV CL,byte ptr [EAX] */
    {   /* 0069ef72 INC EAX */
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
    {   /* 0069ef73 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0069ef70u); }  /* 0069ef75 JNE 0x69ef70 */
    c->eip = 0x69ef75u; recomp_jump(c, 0x69ef77u); return;
}
__attribute__((noinline)) void fn_0069ef77(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069ef77 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069ef7d SUB EAX,EDX */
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
    wr8((c->r[4] + 0x7u), (uint8_t)((uint8_t)c->r[0]));  /* 0069ef7f MOV byte ptr [ESP + 0x7],AL */
    {   /* 0069ef83 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xbu);  /* 0069ef85 LEA EAX,dword ptr [ESP + 0xb] */
    {   /* 0069ef89 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ef8a CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ef8fu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x69ef8au; recomp_jump(c, 0x69ef8fu); return;
}
__attribute__((noinline)) void fn_0069ef8f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x7u))) & 0xffu);  /* 0069ef8f MOV AL,byte ptr [ESP + 0x7] */
    {   /* 0069ef93 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ef95u; recomp_jump(c, 0x69efaau); return; }  /* 0069ef95 JE 0x69efaa */
    c->eip = 0x69ef95u; recomp_jump(c, 0x69ef97u); return;
}
__attribute__((noinline)) void fn_0069ef97(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x10u));  /* 0069ef97 MOV EDX,dword ptr [ESI + 0x10] */
    c->r[1] = (uint32_t)((uint8_t)c->r[0]);  /* 0069ef9a MOVZX ECX,AL */
    {   /* 0069ef9d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0069ef9e MOV ECX,dword ptr [0xad7800] */
    {   /* 0069efa4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069efa5 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69efaau);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x69efa5u; recomp_jump(c, 0x69efaau); return;
}
__attribute__((noinline)) void fn_0069efaa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069efaa MOV ECX,dword ptr [0xad7800] */
    {   /* 0069efb0 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 0069efb2 LEA EAX,dword ptr [ESI + 0x8] */
    {   /* 0069efb5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069efb6 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69efbbu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x69efb6u; recomp_jump(c, 0x69efbbu); return;
}
__attribute__((noinline)) void fn_0069efbb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069efbb MOV ECX,dword ptr [0xad7800] */
    {   /* 0069efc1 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069efc3 ADD ESI,0xc */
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
    {   /* 0069efc6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069efc7 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69efccu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x69efc7u; recomp_jump(c, 0x69efccu); return;
}
__attribute__((noinline)) void fn_0069efcc(X86 *RECOMP_CTX c) {
    {   /* 0069efcc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069efcd POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069efce RET */
}
__attribute__((noinline)) void fn_0069efd0(X86 *RECOMP_CTX c) {
    {   /* 0069efd0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0069efd1 MOV EBP,ESP */
    {   /* 0069efd3 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069efd6 SUB ESP,0x118 */
        uint32_t a_ = c->r[4], b_ = 0x118u;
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
    c->r[0] = rd32(0xad3404u);  /* 0069efdc MOV EAX,dword ptr [0xad3404] */
    {   /* 0069efe1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069efe2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x11cu), (uint32_t)(c->r[0]));  /* 0069efe3 MOV dword ptr [ESP + 0x11c],EAX */
    {   /* 0069efea PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x13u);  /* 0069efec LEA EAX,dword ptr [ESP + 0x13] */
    c->r[6] = c->r[1];  /* 0069eff0 MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0069eff2 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069eff8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069eff9 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69effeu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69eff9u; recomp_jump(c, 0x69effeu); return;
}
__attribute__((noinline)) void fn_0069effe(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 0069effe MOV DL,byte ptr [ESP + 0xf] */
    {   /* 0069f002 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f004u; recomp_jump(c, 0x69f030u); return; }  /* 0069f004 JE 0x69f030 */
    c->eip = 0x69f004u; recomp_jump(c, 0x69f006u); return;
}
__attribute__((noinline)) void fn_0069f006(X86 *RECOMP_CTX c) {
    {   /* 0069f006 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0x41u;  /* 0069f008 MOV ECX,0x41 */
    c->r[7] = (c->r[4] + 0x10u);  /* 0069f00d LEA EDI,dword ptr [ESP + 0x10] */
    rep_stosd(c);  /* 0069f011 STOSD.REP */
    c->r[1] = (uint32_t)((uint8_t)c->r[2]);  /* 0069f013 MOVZX ECX,DL */
    {   /* 0069f016 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0069f017 MOV ECX,dword ptr [0xad7800] */
    c->r[2] = (c->r[4] + 0x14u);  /* 0069f01d LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0069f021 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f022 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f027u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69f022u; recomp_jump(c, 0x69f027u); return;
}
__attribute__((noinline)) void fn_0069f027(X86 *RECOMP_CTX c) {
    {   /* 0069f027 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0069f029 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0069f02d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x69f02eu; recomp_jump(c, 0x69f037u); return;  /* 0069f02e JMP 0x69f037 */
}
__attribute__((noinline)) void fn_0069f030(X86 *RECOMP_CTX c) {
    {   /* 0069f030 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f032 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x69f032u; recomp_jump(c, 0x69f037u); return;
}
__attribute__((noinline)) void fn_0069f037(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0069f037 MOV ECX,ESI */
    {   /* 0069f039 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f03eu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x69f039u; recomp_jump(c, 0x69f03eu); return;
}
bool unit_0069e679(X86* c, uint32_t va) {
    switch (va) {
    case 0x69e679: fn_0069e679(c); return true;
    case 0x69e68b: fn_0069e68b(c); return true;
    case 0x69e695: fn_0069e695(c); return true;
    case 0x69e69d: fn_0069e69d(c); return true;
    case 0x69e6a3: fn_0069e6a3(c); return true;
    case 0x69e6aa: fn_0069e6aa(c); return true;
    case 0x69e6ae: fn_0069e6ae(c); return true;
    case 0x69e6b2: fn_0069e6b2(c); return true;
    case 0x69e6b8: fn_0069e6b8(c); return true;
    case 0x69e6ba: fn_0069e6ba(c); return true;
    case 0x69e6bf: fn_0069e6bf(c); return true;
    case 0x69e6c2: fn_0069e6c2(c); return true;
    case 0x69e6cd: fn_0069e6cd(c); return true;
    case 0x69e6d5: fn_0069e6d5(c); return true;
    case 0x69e6ec: fn_0069e6ec(c); return true;
    case 0x69e6f4: fn_0069e6f4(c); return true;
    case 0x69e709: fn_0069e709(c); return true;
    case 0x69e71a: fn_0069e71a(c); return true;
    case 0x69e73c: fn_0069e73c(c); return true;
    case 0x69e752: fn_0069e752(c); return true;
    case 0x69e758: fn_0069e758(c); return true;
    case 0x69e769: fn_0069e769(c); return true;
    case 0x69e78b: fn_0069e78b(c); return true;
    case 0x69e7a1: fn_0069e7a1(c); return true;
    case 0x69e7b1: fn_0069e7b1(c); return true;
    case 0x69e7cf: fn_0069e7cf(c); return true;
    case 0x69e7d1: fn_0069e7d1(c); return true;
    case 0x69e7ed: fn_0069e7ed(c); return true;
    case 0x69e7f2: fn_0069e7f2(c); return true;
    case 0x69e7f5: fn_0069e7f5(c); return true;
    case 0x69e810: fn_0069e810(c); return true;
    case 0x69e817: fn_0069e817(c); return true;
    case 0x69e81e: fn_0069e81e(c); return true;
    case 0x69e823: fn_0069e823(c); return true;
    case 0x69e82a: fn_0069e82a(c); return true;
    case 0x69e831: fn_0069e831(c); return true;
    case 0x69e840: fn_0069e840(c); return true;
    case 0x69e850: fn_0069e850(c); return true;
    case 0x69e860: fn_0069e860(c); return true;
    case 0x69e86a: fn_0069e86a(c); return true;
    case 0x69e876: fn_0069e876(c); return true;
    case 0x69e87b: fn_0069e87b(c); return true;
    case 0x69e887: fn_0069e887(c); return true;
    case 0x69e890: fn_0069e890(c); return true;
    case 0x69e89a: fn_0069e89a(c); return true;
    case 0x69e8ae: fn_0069e8ae(c); return true;
    case 0x69e8b7: fn_0069e8b7(c); return true;
    case 0x69e8bd: fn_0069e8bd(c); return true;
    case 0x69e8c0: fn_0069e8c0(c); return true;
    case 0x69e8e0: fn_0069e8e0(c); return true;
    case 0x69e8e7: fn_0069e8e7(c); return true;
    case 0x69e8ed: fn_0069e8ed(c); return true;
    case 0x69e900: fn_0069e900(c); return true;
    case 0x69e907: fn_0069e907(c); return true;
    case 0x69e910: fn_0069e910(c); return true;
    case 0x69e917: fn_0069e917(c); return true;
    case 0x69e91c: fn_0069e91c(c); return true;
    case 0x69e920: fn_0069e920(c); return true;
    case 0x69e927: fn_0069e927(c); return true;
    case 0x69e931: fn_0069e931(c); return true;
    case 0x69e937: fn_0069e937(c); return true;
    case 0x69e940: fn_0069e940(c); return true;
    case 0x69e949: fn_0069e949(c); return true;
    case 0x69e950: fn_0069e950(c); return true;
    case 0x69e957: fn_0069e957(c); return true;
    case 0x69e95c: fn_0069e95c(c); return true;
    case 0x69e961: fn_0069e961(c); return true;
    case 0x69e968: fn_0069e968(c); return true;
    case 0x69e972: fn_0069e972(c); return true;
    case 0x69e97b: fn_0069e97b(c); return true;
    case 0x69e990: fn_0069e990(c); return true;
    case 0x69e99d: fn_0069e99d(c); return true;
    case 0x69e9a0: fn_0069e9a0(c); return true;
    case 0x69e9a7: fn_0069e9a7(c); return true;
    case 0x69e9ac: fn_0069e9ac(c); return true;
    case 0x69e9b3: fn_0069e9b3(c); return true;
    case 0x69e9bc: fn_0069e9bc(c); return true;
    case 0x69e9d0: fn_0069e9d0(c); return true;
    case 0x69e9f4: fn_0069e9f4(c); return true;
    case 0x69e9fa: fn_0069e9fa(c); return true;
    case 0x69ea00: fn_0069ea00(c); return true;
    case 0x69ea05: fn_0069ea05(c); return true;
    case 0x69ea09: fn_0069ea09(c); return true;
    case 0x69ea10: fn_0069ea10(c); return true;
    case 0x69ea1b: fn_0069ea1b(c); return true;
    case 0x69ea2e: fn_0069ea2e(c); return true;
    case 0x69ea38: fn_0069ea38(c); return true;
    case 0x69ea3c: fn_0069ea3c(c); return true;
    case 0x69ea4e: fn_0069ea4e(c); return true;
    case 0x69ea59: fn_0069ea59(c); return true;
    case 0x69ea60: fn_0069ea60(c); return true;
    case 0x69ea72: fn_0069ea72(c); return true;
    case 0x69ea7d: fn_0069ea7d(c); return true;
    case 0x69ea84: fn_0069ea84(c); return true;
    case 0x69ea96: fn_0069ea96(c); return true;
    case 0x69eaa1: fn_0069eaa1(c); return true;
    case 0x69eaa8: fn_0069eaa8(c); return true;
    case 0x69eaba: fn_0069eaba(c); return true;
    case 0x69eac5: fn_0069eac5(c); return true;
    case 0x69eacc: fn_0069eacc(c); return true;
    case 0x69eade: fn_0069eade(c); return true;
    case 0x69eaf0: fn_0069eaf0(c); return true;
    case 0x69eb1f: fn_0069eb1f(c); return true;
    case 0x69eb31: fn_0069eb31(c); return true;
    case 0x69eb32: fn_0069eb32(c); return true;
    case 0x69eb39: fn_0069eb39(c); return true;
    case 0x69eb48: fn_0069eb48(c); return true;
    case 0x69eb4f: fn_0069eb4f(c); return true;
    case 0x69eb53: fn_0069eb53(c); return true;
    case 0x69eb55: fn_0069eb55(c); return true;
    case 0x69eb64: fn_0069eb64(c); return true;
    case 0x69eb68: fn_0069eb68(c); return true;
    case 0x69eb74: fn_0069eb74(c); return true;
    case 0x69eb80: fn_0069eb80(c); return true;
    case 0x69eb84: fn_0069eb84(c); return true;
    case 0x69eb8b: fn_0069eb8b(c); return true;
    case 0x69eb92: fn_0069eb92(c); return true;
    case 0x69eb9c: fn_0069eb9c(c); return true;
    case 0x69eba3: fn_0069eba3(c); return true;
    case 0x69eba5: fn_0069eba5(c); return true;
    case 0x69ebbb: fn_0069ebbb(c); return true;
    case 0x69ebbc: fn_0069ebbc(c); return true;
    case 0x69ebce: fn_0069ebce(c); return true;
    case 0x69ebd6: fn_0069ebd6(c); return true;
    case 0x69ebe2: fn_0069ebe2(c); return true;
    case 0x69ebe8: fn_0069ebe8(c); return true;
    case 0x69ebef: fn_0069ebef(c); return true;
    case 0x69ebf3: fn_0069ebf3(c); return true;
    case 0x69ebf7: fn_0069ebf7(c); return true;
    case 0x69ebfd: fn_0069ebfd(c); return true;
    case 0x69ebff: fn_0069ebff(c); return true;
    case 0x69ec04: fn_0069ec04(c); return true;
    case 0x69ec07: fn_0069ec07(c); return true;
    case 0x69ec19: fn_0069ec19(c); return true;
    case 0x69ec21: fn_0069ec21(c); return true;
    case 0x69ec33: fn_0069ec33(c); return true;
    case 0x69ec3c: fn_0069ec3c(c); return true;
    case 0x69ec42: fn_0069ec42(c); return true;
    case 0x69ec54: fn_0069ec54(c); return true;
    case 0x69ec5c: fn_0069ec5c(c); return true;
    case 0x69ec6e: fn_0069ec6e(c); return true;
    case 0x69ec77: fn_0069ec77(c); return true;
    case 0x69ec7d: fn_0069ec7d(c); return true;
    case 0x69ec8f: fn_0069ec8f(c); return true;
    case 0x69ec97: fn_0069ec97(c); return true;
    case 0x69eca9: fn_0069eca9(c); return true;
    case 0x69ecb2: fn_0069ecb2(c); return true;
    case 0x69ecb8: fn_0069ecb8(c); return true;
    case 0x69ecca: fn_0069ecca(c); return true;
    case 0x69ed00: fn_0069ed00(c); return true;
    case 0x69ed34: fn_0069ed34(c); return true;
    case 0x69ed41: fn_0069ed41(c); return true;
    case 0x69ed4d: fn_0069ed4d(c); return true;
    case 0x69ed77: fn_0069ed77(c); return true;
    case 0x69ed80: fn_0069ed80(c); return true;
    case 0x69ed86: fn_0069ed86(c); return true;
    case 0x69ed90: fn_0069ed90(c); return true;
    case 0x69eda0: fn_0069eda0(c); return true;
    case 0x69edb8: fn_0069edb8(c); return true;
    case 0x69edba: fn_0069edba(c); return true;
    case 0x69edbc: fn_0069edbc(c); return true;
    case 0x69edc9: fn_0069edc9(c); return true;
    case 0x69edcd: fn_0069edcd(c); return true;
    case 0x69edde: fn_0069edde(c); return true;
    case 0x69edf5: fn_0069edf5(c); return true;
    case 0x69ee0a: fn_0069ee0a(c); return true;
    case 0x69ee20: fn_0069ee20(c); return true;
    case 0x69ee43: fn_0069ee43(c); return true;
    case 0x69ee58: fn_0069ee58(c); return true;
    case 0x69ee80: fn_0069ee80(c); return true;
    case 0x69ee87: fn_0069ee87(c); return true;
    case 0x69ee88: fn_0069ee88(c); return true;
    case 0x69ee8f: fn_0069ee8f(c); return true;
    case 0x69ee94: fn_0069ee94(c); return true;
    case 0x69ee9a: fn_0069ee9a(c); return true;
    case 0x69eea1: fn_0069eea1(c); return true;
    case 0x69eea7: fn_0069eea7(c); return true;
    case 0x69eeaa: fn_0069eeaa(c); return true;
    case 0x69eeb1: fn_0069eeb1(c); return true;
    case 0x69eec1: fn_0069eec1(c); return true;
    case 0x69eec6: fn_0069eec6(c); return true;
    case 0x69eece: fn_0069eece(c); return true;
    case 0x69eecf: fn_0069eecf(c); return true;
    case 0x69eee0: fn_0069eee0(c); return true;
    case 0x69eee7: fn_0069eee7(c); return true;
    case 0x69eeee: fn_0069eeee(c); return true;
    case 0x69ef00: fn_0069ef00(c); return true;
    case 0x69ef07: fn_0069ef07(c); return true;
    case 0x69ef20: fn_0069ef20(c); return true;
    case 0x69ef30: fn_0069ef30(c); return true;
    case 0x69ef37: fn_0069ef37(c); return true;
    case 0x69ef4f: fn_0069ef4f(c); return true;
    case 0x69ef57: fn_0069ef57(c); return true;
    case 0x69ef69: fn_0069ef69(c); return true;
    case 0x69ef70: fn_0069ef70(c); return true;
    case 0x69ef77: fn_0069ef77(c); return true;
    case 0x69ef8f: fn_0069ef8f(c); return true;
    case 0x69ef97: fn_0069ef97(c); return true;
    case 0x69efaa: fn_0069efaa(c); return true;
    case 0x69efbb: fn_0069efbb(c); return true;
    case 0x69efcc: fn_0069efcc(c); return true;
    case 0x69efd0: fn_0069efd0(c); return true;
    case 0x69effe: fn_0069effe(c); return true;
    case 0x69f006: fn_0069f006(c); return true;
    case 0x69f027: fn_0069f027(c); return true;
    case 0x69f030: fn_0069f030(c); return true;
    case 0x69f037: fn_0069f037(c); return true;
    default: return false;
    }
}
