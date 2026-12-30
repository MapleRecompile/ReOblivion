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
__attribute__((noinline)) void fn_007b0910(X86 *RECOMP_CTX c) {
    {   /* 007b0910 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007b0911 MOV ESI,ECX */
    {   /* 007b0913 CALL 0x7b4a70 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0918u);
        recomp_call(c, 0x7b4a70u);
    }
    c->eip = 0x7b0913u; recomp_jump(c, 0x7b0918u); return;
}
__attribute__((noinline)) void fn_007b0918(X86 *RECOMP_CTX c) {
    {   /* 007b0918 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b091du; recomp_jump(c, 0x7b0928u); return; }  /* 007b091d JE 0x7b0928 */
    c->eip = 0x7b091du; recomp_jump(c, 0x7b091fu); return;
}
__attribute__((noinline)) void fn_007b091f(X86 *RECOMP_CTX c) {
    {   /* 007b091f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0920 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0925u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7b0920u; recomp_jump(c, 0x7b0925u); return;
}
__attribute__((noinline)) void fn_007b0925(X86 *RECOMP_CTX c) {
    {   /* 007b0925 ADD ESP,0x4 */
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
    c->eip = 0x7b0925u; recomp_jump(c, 0x7b0928u); return;
}
__attribute__((noinline)) void fn_007b0928(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007b0928 MOV EAX,ESI */
    {   /* 007b092a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b092b RET 0x4 */
}
__attribute__((noinline)) void fn_007b0a70(X86 *RECOMP_CTX c) {
    c->eip = 0x7b0a70u; recomp_jump(c, 0x8121d0u); return;  /* 007b0a70 JMP 0x8121d0 */
}
__attribute__((noinline)) void fn_007b0a80(X86 *RECOMP_CTX c) {
    c->eip = 0x7b0a80u; recomp_jump(c, 0x8122d0u); return;  /* 007b0a80 JMP 0x8122d0 */
}
__attribute__((noinline)) void fn_007b0a90(X86 *RECOMP_CTX c) {
    c->eip = 0x7b0a90u; recomp_jump(c, 0x774960u); return;  /* 007b0a90 JMP 0x774960 */
}
__attribute__((noinline)) void fn_007b0aa0(X86 *RECOMP_CTX c) {
    c->eip = 0x7b0aa0u; recomp_jump(c, 0x7831a0u); return;  /* 007b0aa0 JMP 0x7831a0 */
}
__attribute__((noinline)) void fn_007b0b90(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb4cd14u;  /* 007b0b90 MOV EAX,0xb4cd14 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007b0b95 RET */
}
__attribute__((noinline)) void fn_007b0ba0(X86 *RECOMP_CTX c) {
    {   /* 007b0ba0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007b0ba1 MOV ESI,ECX */
    {   /* 007b0ba3 CMP word ptr [ESI + 0x7e],0x0 */
        uint32_t ad_ = (c->r[6] + 0x7eu);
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
    {   /* 007b0ba8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0xa49e18u));  /* 007b0ba9 MOV dword ptr [ESI],0xa49e18 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7b0bafu; recomp_jump(c, 0x7b0beeu); return; }  /* 007b0baf JBE 0x7b0bee */
    c->eip = 0x7b0bafu; recomp_jump(c, 0x7b0bb1u); return;
}
__attribute__((noinline)) void fn_007b0bb1(X86 *RECOMP_CTX c) {
    {   /* 007b0bb1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x7eu))) & 0xffffu);  /* 007b0bb3 MOV AX,word ptr [ESI + 0x7e] */
    {   /* 007b0bb7 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0bbau; recomp_jump(c, 0x7b0be7u); return; }  /* 007b0bba JE 0x7b0be7 */
    c->eip = 0x7b0bbau; recomp_jump(c, 0x7b0bbcu); return;
}
__attribute__((noinline)) void fn_007b0bbc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x78u));  /* 007b0bbc MOV ECX,dword ptr [ESI + 0x78] */
    {   /* 007b0bbf DEC EAX */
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
    wr16((c->r[6] + 0x7eu), (uint16_t)((uint16_t)c->r[0]));  /* 007b0bc0 MOV word ptr [ESI + 0x7e],AX */
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 007b0bc4 MOVZX EAX,AX */
    c->r[0] = (c->r[1] + c->r[0] * 4u);  /* 007b0bc7 LEA EAX,dword ptr [ECX + EAX*0x4] */
    c->r[1] = rd32(c->r[0]);  /* 007b0bca MOV ECX,dword ptr [EAX] */
    {   /* 007b0bcc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(0x0u));  /* 007b0bce MOV dword ptr [EAX],0x0 */
    if (c->eflags_zf) { c->eip = 0x7b0bd4u; recomp_jump(c, 0x7b0be7u); return; }  /* 007b0bd4 JE 0x7b0be7 */
    c->eip = 0x7b0bd4u; recomp_jump(c, 0x7b0bd6u); return;
}
__attribute__((noinline)) void fn_007b0bd6(X86 *RECOMP_CTX c) {
    {   /* 007b0bd6 DEC word ptr [ESI + 0x80] */
        uint32_t ad_ = (c->r[6] + 0x80u);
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
    {   /* 007b0bdd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0bdfu; recomp_jump(c, 0x7b0be7u); return; }  /* 007b0bdf JE 0x7b0be7 */
    c->eip = 0x7b0bdfu; recomp_jump(c, 0x7b0be1u); return;
}
__attribute__((noinline)) void fn_007b0be1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 007b0be1 MOV EDX,dword ptr [ECX] */
    {   /* 007b0be3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0be5 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0be7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0be5u; recomp_jump(c, 0x7b0be7u); return;
}
__attribute__((noinline)) void fn_007b0be7(X86 *RECOMP_CTX c) {
    {   /* 007b0be7 CMP word ptr [ESI + 0x7e],0x0 */
        uint32_t ad_ = (c->r[6] + 0x7eu);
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x7b0becu; recomp_jump(c, 0x7b0bb1u); return; }  /* 007b0bec JA 0x7b0bb1 */
    c->eip = 0x7b0becu; recomp_jump(c, 0x7b0beeu); return;
}
__attribute__((noinline)) void fn_007b0bee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 007b0bee MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 007b0bf1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x74u), (uint32_t)(0xa49e14u));  /* 007b0bf2 MOV dword ptr [ESI + 0x74],0xa49e14 */
    {   /* 007b0bf9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0bfeu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7b0bf9u; recomp_jump(c, 0x7b0bfeu); return;
}
__attribute__((noinline)) void fn_007b0bfe(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x68u));  /* 007b0bfe MOV EDI,dword ptr [ESI + 0x68] */
    {   /* 007b0c01 ADD ESP,0x4 */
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
    {   /* 007b0c04 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0c06u; recomp_jump(c, 0x7b0c22u); return; }  /* 007b0c06 JE 0x7b0c22 */
    c->eip = 0x7b0c06u; recomp_jump(c, 0x7b0c08u); return;
}
__attribute__((noinline)) void fn_007b0c08(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 007b0c08 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 007b0c0b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0c0c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0c12u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0c0cu; recomp_jump(c, 0x7b0c12u); return;
}
__attribute__((noinline)) void fn_007b0c12(X86 *RECOMP_CTX c) {
    {   /* 007b0c12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7b0c14u; recomp_jump(c, 0x7b0c22u); return; }  /* 007b0c14 JNE 0x7b0c22 */
    c->eip = 0x7b0c14u; recomp_jump(c, 0x7b0c16u); return;
}
__attribute__((noinline)) void fn_007b0c16(X86 *RECOMP_CTX c) {
    {   /* 007b0c16 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0c18u; recomp_jump(c, 0x7b0c22u); return; }  /* 007b0c18 JE 0x7b0c22 */
    c->eip = 0x7b0c18u; recomp_jump(c, 0x7b0c1au); return;
}
__attribute__((noinline)) void fn_007b0c1a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 007b0c1a MOV EDX,dword ptr [EDI] */
    {   /* 007b0c1c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007b0c1e MOV ECX,EDI */
    {   /* 007b0c20 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0c22u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0c20u; recomp_jump(c, 0x7b0c22u); return;
}
__attribute__((noinline)) void fn_007b0c22(X86 *RECOMP_CTX c) {
    {   /* 007b0c22 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = c->r[6];  /* 007b0c23 MOV ECX,ESI */
    {   /* 007b0c25 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x7b0c26u; recomp_jump(c, 0x7acff0u); return;  /* 007b0c26 JMP 0x7acff0 */
}
__attribute__((noinline)) void fn_007b0c30(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0x64u)));  /* 007b0c30 MOVZX EDX,word ptr [ECX + 0x64] */
    {   /* 007b0c34 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[6] & 0xffff0000u) | ((rd16((c->r[1] + 0x66u))) & 0xffffu);  /* 007b0c35 MOV SI,word ptr [ECX + 0x66] */
    c->r[0] = (uint32_t)((uint16_t)c->r[6]);  /* 007b0c39 MOVZX EAX,SI */
    {   /* 007b0c3c ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    {   /* 007b0c3e CMP EAX,EDX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x7b0c40u; recomp_jump(c, 0x7b0c78u); return; }  /* 007b0c40 JGE 0x7b0c78 */
    c->eip = 0x7b0c40u; recomp_jump(c, 0x7b0c42u); return;
}
__attribute__((noinline)) void fn_007b0c42(X86 *RECOMP_CTX c) {
    {   /* 007b0c42 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x7b0c42u; recomp_jump(c, 0x7b0c43u); return;
}
__attribute__((noinline)) void fn_007b0c43(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x68u));  /* 007b0c43 MOV EDX,dword ptr [ECX + 0x68] */
    c->r[3] = (uint32_t)(rd16((c->r[2] + 0x20au)));  /* 007b0c46 MOVZX EBX,word ptr [EDX + 0x20a] */
    {   /* 007b0c4d CMP EBX,EAX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7b0c4fu; recomp_jump(c, 0x7b0c65u); return; }  /* 007b0c4f JBE 0x7b0c65 */
    c->eip = 0x7b0c4fu; recomp_jump(c, 0x7b0c51u); return;
}
__attribute__((noinline)) void fn_007b0c51(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[2] + 0x204u));  /* 007b0c51 MOV EDX,dword ptr [EDX + 0x204] */
    c->r[0] = rd32((c->r[2] + c->r[0] * 4u));  /* 007b0c57 MOV EAX,dword ptr [EDX + EAX*0x4] */
    {   /* 007b0c5a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0c5cu; recomp_jump(c, 0x7b0c65u); return; }  /* 007b0c5c JE 0x7b0c65 */
    c->eip = 0x7b0c5cu; recomp_jump(c, 0x7b0c5eu); return;
}
__attribute__((noinline)) void fn_007b0c5e(X86 *RECOMP_CTX c) {
    {   /* 007b0c5e AND byte ptr [EAX + 0x100],0xfe */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xfeu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7b0c5eu; recomp_jump(c, 0x7b0c65u); return;
}
__attribute__((noinline)) void fn_007b0c65(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0x66u)));  /* 007b0c65 MOVZX EDX,word ptr [ECX + 0x66] */
    c->r[3] = (uint32_t)(rd16((c->r[1] + 0x64u)));  /* 007b0c69 MOVZX EBX,word ptr [ECX + 0x64] */
    {   /* 007b0c6d INC ESI */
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
    c->r[0] = (uint32_t)((uint16_t)c->r[6]);  /* 007b0c6e MOVZX EAX,SI */
    {   /* 007b0c71 ADD EDX,EBX */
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
    {   /* 007b0c73 CMP EAX,EDX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7b0c75u; recomp_jump(c, 0x7b0c43u); return; }  /* 007b0c75 JL 0x7b0c43 */
    c->eip = 0x7b0c75u; recomp_jump(c, 0x7b0c77u); return;
}
__attribute__((noinline)) void fn_007b0c77(X86 *RECOMP_CTX c) {
    {   /* 007b0c77 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x7b0c77u; recomp_jump(c, 0x7b0c78u); return;
}
__attribute__((noinline)) void fn_007b0c78(X86 *RECOMP_CTX c) {
    {   /* 007b0c78 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x7b0c79u; recomp_jump(c, 0x7ad070u); return;  /* 007b0c79 JMP 0x7ad070 */
}
__attribute__((noinline)) void fn_007b0c80(X86 *RECOMP_CTX c) {
    {   /* 007b0c80 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0c81 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 007b0c82 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 007b0c86 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007b0c87 MOV ESI,ECX */
    {   /* 007b0c89 CMP BP,word ptr [ESI + 0x48] */
        uint32_t a_ = (uint16_t)c->r[5], b_ = rd16((c->r[6] + 0x48u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[5];  /* 007b0c8d MOV EBX,EBP */
    if (!c->eflags_cf) { c->eip = 0x7b0c8fu; recomp_jump(c, 0x7b0cd2u); return; }  /* 007b0c8f JAE 0x7b0cd2 */
    c->eip = 0x7b0c8fu; recomp_jump(c, 0x7b0c91u); return;
}
__attribute__((noinline)) void fn_007b0c91(X86 *RECOMP_CTX c) {
    {   /* 007b0c91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x7b0c91u; recomp_jump(c, 0x7b0c92u); return;
}
__attribute__((noinline)) void fn_007b0c92(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 007b0c92 MOV ECX,dword ptr [ESI + 0x68] */
    c->r[0] = rd32(c->r[1]);  /* 007b0c95 MOV EAX,dword ptr [ECX] */
    c->r[2] = (uint32_t)((uint16_t)c->r[3]);  /* 007b0c97 MOVZX EDX,BX */
    {   /* 007b0c9a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 007b0c9b LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 007b0c9f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0ca0 CALL dword ptr [EAX + 0x8c] */
        uint32_t t_ = rd32((c->r[0] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7b0ca6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0ca0u; recomp_jump(c, 0x7b0ca6u); return;
}
__attribute__((noinline)) void fn_007b0ca6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007b0ca6 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 007b0caa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0cacu; recomp_jump(c, 0x7b0ccau); return; }  /* 007b0cac JE 0x7b0cca */
    c->eip = 0x7b0cacu; recomp_jump(c, 0x7b0caeu); return;
}
__attribute__((noinline)) void fn_007b0cae(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 007b0cae MOV EDI,EAX */
    {   /* 007b0cb0 ADD EAX,0x4 */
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
    {   /* 007b0cb3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0cb4 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0cbau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0cb4u; recomp_jump(c, 0x7b0cbau); return;
}
__attribute__((noinline)) void fn_007b0cba(X86 *RECOMP_CTX c) {
    {   /* 007b0cba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7b0cbcu; recomp_jump(c, 0x7b0ccau); return; }  /* 007b0cbc JNE 0x7b0cca */
    c->eip = 0x7b0cbcu; recomp_jump(c, 0x7b0cbeu); return;
}
__attribute__((noinline)) void fn_007b0cbe(X86 *RECOMP_CTX c) {
    {   /* 007b0cbe TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0cc0u; recomp_jump(c, 0x7b0ccau); return; }  /* 007b0cc0 JE 0x7b0cca */
    c->eip = 0x7b0cc0u; recomp_jump(c, 0x7b0cc2u); return;
}
__attribute__((noinline)) void fn_007b0cc2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 007b0cc2 MOV EAX,dword ptr [EDI] */
    {   /* 007b0cc4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007b0cc6 MOV ECX,EDI */
    {   /* 007b0cc8 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0ccau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0cc8u; recomp_jump(c, 0x7b0ccau); return;
}
__attribute__((noinline)) void fn_007b0cca(X86 *RECOMP_CTX c) {
    {   /* 007b0cca INC EBX */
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
    {   /* 007b0ccb CMP BX,word ptr [ESI + 0x48] */
        uint32_t a_ = (uint16_t)c->r[3], b_ = rd16((c->r[6] + 0x48u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x7b0ccfu; recomp_jump(c, 0x7b0c92u); return; }  /* 007b0ccf JB 0x7b0c92 */
    c->eip = 0x7b0ccfu; recomp_jump(c, 0x7b0cd1u); return;
}
__attribute__((noinline)) void fn_007b0cd1(X86 *RECOMP_CTX c) {
    {   /* 007b0cd1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x7b0cd1u; recomp_jump(c, 0x7b0cd2u); return;
}
__attribute__((noinline)) void fn_007b0cd2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x8u))) & 0xffffu);  /* 007b0cd2 MOV AX,word ptr [ESI + 0x8] */
    {   /* 007b0cd6 CMP BP,AX */
        uint32_t a_ = (uint16_t)c->r[5], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x7b0cd9u; recomp_jump(c, 0x7b0ce5u); return; }  /* 007b0cd9 JA 0x7b0ce5 */
    c->eip = 0x7b0cd9u; recomp_jump(c, 0x7b0cdbu); return;
}
__attribute__((noinline)) void fn_007b0cdb(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0x48u), (uint16_t)((uint16_t)c->r[5]));  /* 007b0cdb MOV word ptr [ESI + 0x48],BP */
    {   /* 007b0cdf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007b0ce0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007b0ce1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b0ce2 RET 0x4 */
}
__attribute__((noinline)) void fn_007b0ce5(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0x48u), (uint16_t)((uint16_t)c->r[0]));  /* 007b0ce5 MOV word ptr [ESI + 0x48],AX */
    {   /* 007b0ce9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007b0cea POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007b0ceb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b0cec RET 0x4 */
}
__attribute__((noinline)) void fn_007b0cf0(X86 *RECOMP_CTX c) {
    {   /* 007b0cf0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 007b0cf1 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 007b0cf5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0cf6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0cf7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 007b0cf8 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 007b0cfc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0cfd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007b0cfe MOV ESI,ECX */
    {   /* 007b0d00 CALL 0x7ad0e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0d05u);
        recomp_call(c, 0x7ad0e0u);
    }
    c->eip = 0x7b0d00u; recomp_jump(c, 0x7b0d05u); return;
}
__attribute__((noinline)) void fn_007b0d05(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 007b0d05 MOV ECX,dword ptr [ESI + 0x68] */
    c->r[0] = rd32(c->r[1]);  /* 007b0d08 MOV EAX,dword ptr [ECX] */
    {   /* 007b0d0a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0d0b CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x7b0d0eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0d0bu; recomp_jump(c, 0x7b0d0eu); return;
}
__attribute__((noinline)) void fn_007b0d0e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0x68u));  /* 007b0d0e MOV EBX,dword ptr [EDI + 0x68] */
    c->r[5] = c->r[0];  /* 007b0d11 MOV EBP,EAX */
    {   /* 007b0d13 CMP EBX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x7b0d15u; recomp_jump(c, 0x7b0d60u); return; }  /* 007b0d15 JE 0x7b0d60 */
    c->eip = 0x7b0d15u; recomp_jump(c, 0x7b0d17u); return;
}
__attribute__((noinline)) void fn_007b0d17(X86 *RECOMP_CTX c) {
    {   /* 007b0d17 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0d19u; recomp_jump(c, 0x7b0d35u); return; }  /* 007b0d19 JE 0x7b0d35 */
    c->eip = 0x7b0d19u; recomp_jump(c, 0x7b0d1bu); return;
}
__attribute__((noinline)) void fn_007b0d1b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x4u);  /* 007b0d1b LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 007b0d1e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0d1f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0d25u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0d1fu; recomp_jump(c, 0x7b0d25u); return;
}
__attribute__((noinline)) void fn_007b0d25(X86 *RECOMP_CTX c) {
    {   /* 007b0d25 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7b0d27u; recomp_jump(c, 0x7b0d35u); return; }  /* 007b0d27 JNE 0x7b0d35 */
    c->eip = 0x7b0d27u; recomp_jump(c, 0x7b0d29u); return;
}
__attribute__((noinline)) void fn_007b0d29(X86 *RECOMP_CTX c) {
    {   /* 007b0d29 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0d2bu; recomp_jump(c, 0x7b0d35u); return; }  /* 007b0d2b JE 0x7b0d35 */
    c->eip = 0x7b0d2bu; recomp_jump(c, 0x7b0d2du); return;
}
__attribute__((noinline)) void fn_007b0d2d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 007b0d2d MOV EDX,dword ptr [EBX] */
    {   /* 007b0d2f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 007b0d31 MOV ECX,EBX */
    {   /* 007b0d33 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0d35u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0d33u; recomp_jump(c, 0x7b0d35u); return;
}
__attribute__((noinline)) void fn_007b0d35(X86 *RECOMP_CTX c) {
    {   /* 007b0d35 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x68u), (uint32_t)(c->r[5]));  /* 007b0d37 MOV dword ptr [EDI + 0x68],EBP */
    if (c->eflags_zf) { c->eip = 0x7b0d3au; recomp_jump(c, 0x7b0d53u); return; }  /* 007b0d3a JE 0x7b0d53 */
    c->eip = 0x7b0d3au; recomp_jump(c, 0x7b0d3cu); return;
}
__attribute__((noinline)) void fn_007b0d3c(X86 *RECOMP_CTX c) {
    {   /* 007b0d3c ADD EBP,0x4 */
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
    {   /* 007b0d3f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0d40 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0d46u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0d40u; recomp_jump(c, 0x7b0d46u); return;
}
__attribute__((noinline)) void fn_007b0d46(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x6cu))) & 0xffu);  /* 007b0d46 MOV AL,byte ptr [ESI + 0x6c] */
    wr8((c->r[7] + 0x6cu), (uint8_t)((uint8_t)c->r[0]));  /* 007b0d49 MOV byte ptr [EDI + 0x6c],AL */
    {   /* 007b0d4c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007b0d4d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007b0d4e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007b0d4f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007b0d50 RET 0x8 */
}
__attribute__((noinline)) void fn_007b0d53(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[6] + 0x6cu))) & 0xffu);  /* 007b0d53 MOV CL,byte ptr [ESI + 0x6c] */
    wr8((c->r[7] + 0x6cu), (uint8_t)((uint8_t)c->r[1]));  /* 007b0d56 MOV byte ptr [EDI + 0x6c],CL */
    {   /* 007b0d59 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007b0d5a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007b0d5b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007b0d5c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007b0d5d RET 0x8 */
}
__attribute__((noinline)) void fn_007b0d60(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[6] + 0x6cu))) & 0xffu);  /* 007b0d60 MOV DL,byte ptr [ESI + 0x6c] */
    wr8((c->r[7] + 0x6cu), (uint8_t)((uint8_t)c->r[2]));  /* 007b0d63 MOV byte ptr [EDI + 0x6c],DL */
    {   /* 007b0d66 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007b0d67 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007b0d68 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007b0d69 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007b0d6a RET 0x8 */
}
__attribute__((noinline)) void fn_007b0d70(X86 *RECOMP_CTX c) {
    {   /* 007b0d70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0d71 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 007b0d72 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 007b0d76 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007b0d77 MOV ESI,ECX */
    {   /* 007b0d79 CALL 0x6f11f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0d7eu);
        recomp_call(c, 0x6f11f0u);
    }
    c->eip = 0x7b0d79u; recomp_jump(c, 0x7b0d7eu); return;
}
__attribute__((noinline)) void fn_007b0d7e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 007b0d7e MOV ECX,dword ptr [ESI + 0x68] */
    c->r[0] = rd32(c->r[1]);  /* 007b0d81 MOV EAX,dword ptr [ECX] */
    {   /* 007b0d83 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0d84 CALL dword ptr [EAX + 0x38] */
        uint32_t t_ = rd32((c->r[0] + 0x38u));
        c->r[4] -= 4; wr32(c->r[4], 0x7b0d87u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0d84u; recomp_jump(c, 0x7b0d87u); return;
}
__attribute__((noinline)) void fn_007b0d87(X86 *RECOMP_CTX c) {
    {   /* 007b0d87 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007b0d88 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b0d89 RET 0x4 */
}
__attribute__((noinline)) void fn_007b0d90(X86 *RECOMP_CTX c) {
    {   /* 007b0d90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0d91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0d92 PUSH 0x84 */
        uint32_t v_ = 0x84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0d97 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0d9cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7b0d97u; recomp_jump(c, 0x7b0d9cu); return;
}
__attribute__((noinline)) void fn_007b0d9c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007b0d9c MOV ESI,EAX */
    {   /* 007b0d9e XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007b0da0 ADD ESP,0x4 */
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
    {   /* 007b0da3 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x7b0da5u; recomp_jump(c, 0x7b0ddeu); return; }  /* 007b0da5 JE 0x7b0dde */
    c->eip = 0x7b0da5u; recomp_jump(c, 0x7b0da7u); return;
}
__attribute__((noinline)) void fn_007b0da7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 007b0da7 MOV ECX,ESI */
    {   /* 007b0da9 CALL 0x7acf80 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0daeu);
        recomp_call(c, 0x7acf80u);
    }
    c->eip = 0x7b0da9u; recomp_jump(c, 0x7b0daeu); return;
}
__attribute__((noinline)) void fn_007b0dae(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa49e18u));  /* 007b0dae MOV dword ptr [ESI],0xa49e18 */
    wr32((c->r[6] + 0x68u), (uint32_t)(c->r[7]));  /* 007b0db4 MOV dword ptr [ESI + 0x68],EDI */
    wr16((c->r[6] + 0x7cu), (uint16_t)((uint16_t)c->r[7]));  /* 007b0db7 MOV word ptr [ESI + 0x7c],DI */
    wr16((c->r[6] + 0x7eu), (uint16_t)((uint16_t)c->r[7]));  /* 007b0dbb MOV word ptr [ESI + 0x7e],DI */
    wr16((c->r[6] + 0x80u), (uint16_t)((uint16_t)c->r[7]));  /* 007b0dbf MOV word ptr [ESI + 0x80],DI */
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[7]));  /* 007b0dc6 MOV dword ptr [ESI + 0x78],EDI */
    {   /* 007b0dc9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x74u), (uint32_t)(0xa49e14u));  /* 007b0dca MOV dword ptr [ESI + 0x74],0xa49e14 */
    wr16((c->r[6] + 0x82u), (uint16_t)(0x1u));  /* 007b0dd1 MOV word ptr [ESI + 0x82],0x1 */
    c->r[0] = c->r[6];  /* 007b0dda MOV EAX,ESI */
    {   /* 007b0ddc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007b0ddd RET */
}
__attribute__((noinline)) void fn_007b0dde(X86 *RECOMP_CTX c) {
    {   /* 007b0dde POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007b0ddf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007b0de1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007b0de2 RET */
}
__attribute__((noinline)) void fn_007b0df0(X86 *RECOMP_CTX c) {
    {   /* 007b0df0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0df1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 007b0df2 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 007b0df6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0df7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007b0df8 MOV EDI,ECX */
    {   /* 007b0dfa CALL 0x7ad480 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0dffu);
        recomp_call(c, 0x7ad480u);
    }
    c->eip = 0x7b0dfau; recomp_jump(c, 0x7b0dffu); return;
}
__attribute__((noinline)) void fn_007b0dff(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 007b0dff MOV ECX,ESI */
    {   /* 007b0e01 CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0e06u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x7b0e01u; recomp_jump(c, 0x7b0e06u); return;
}
__attribute__((noinline)) void fn_007b0e06(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x68u));  /* 007b0e06 MOV ESI,dword ptr [EDI + 0x68] */
    c->r[3] = c->r[0];  /* 007b0e09 MOV EBX,EAX */
    {   /* 007b0e0b CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x7b0e0du; recomp_jump(c, 0x7b0e3eu); return; }  /* 007b0e0d JE 0x7b0e3e */
    c->eip = 0x7b0e0du; recomp_jump(c, 0x7b0e0fu); return;
}
__attribute__((noinline)) void fn_007b0e0f(X86 *RECOMP_CTX c) {
    {   /* 007b0e0f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0e11u; recomp_jump(c, 0x7b0e2du); return; }  /* 007b0e11 JE 0x7b0e2d */
    c->eip = 0x7b0e11u; recomp_jump(c, 0x7b0e13u); return;
}
__attribute__((noinline)) void fn_007b0e13(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 007b0e13 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 007b0e16 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0e17 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0e1du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0e17u; recomp_jump(c, 0x7b0e1du); return;
}
__attribute__((noinline)) void fn_007b0e1d(X86 *RECOMP_CTX c) {
    {   /* 007b0e1d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7b0e1fu; recomp_jump(c, 0x7b0e2du); return; }  /* 007b0e1f JNE 0x7b0e2d */
    c->eip = 0x7b0e1fu; recomp_jump(c, 0x7b0e21u); return;
}
__attribute__((noinline)) void fn_007b0e21(X86 *RECOMP_CTX c) {
    {   /* 007b0e21 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0e23u; recomp_jump(c, 0x7b0e2du); return; }  /* 007b0e23 JE 0x7b0e2d */
    c->eip = 0x7b0e23u; recomp_jump(c, 0x7b0e25u); return;
}
__attribute__((noinline)) void fn_007b0e25(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007b0e25 MOV EDX,dword ptr [ESI] */
    {   /* 007b0e27 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007b0e29 MOV ECX,ESI */
    {   /* 007b0e2b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0e2du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0e2bu; recomp_jump(c, 0x7b0e2du); return;
}
__attribute__((noinline)) void fn_007b0e2d(X86 *RECOMP_CTX c) {
    {   /* 007b0e2d TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x68u), (uint32_t)(c->r[3]));  /* 007b0e2f MOV dword ptr [EDI + 0x68],EBX */
    if (c->eflags_zf) { c->eip = 0x7b0e32u; recomp_jump(c, 0x7b0e3eu); return; }  /* 007b0e32 JE 0x7b0e3e */
    c->eip = 0x7b0e32u; recomp_jump(c, 0x7b0e34u); return;
}
__attribute__((noinline)) void fn_007b0e34(X86 *RECOMP_CTX c) {
    {   /* 007b0e34 ADD EBX,0x4 */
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
    {   /* 007b0e37 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0e38 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0e3eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0e38u; recomp_jump(c, 0x7b0e3eu); return;
}
__attribute__((noinline)) void fn_007b0e3e(X86 *RECOMP_CTX c) {
    {   /* 007b0e3e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007b0e3f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007b0e40 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b0e41 RET 0x4 */
}
__attribute__((noinline)) void fn_007b0e50(X86 *RECOMP_CTX c) {
    {   /* 007b0e50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0e51 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 007b0e52 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 007b0e56 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007b0e57 MOV ESI,ECX */
    {   /* 007b0e59 CALL 0x7ad490 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0e5eu);
        recomp_call(c, 0x7ad490u);
    }
    c->eip = 0x7b0e59u; recomp_jump(c, 0x7b0e5eu); return;
}
__attribute__((noinline)) void fn_007b0e5e(X86 *RECOMP_CTX c) {
    {   /* 007b0e5e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7b0e60u; recomp_jump(c, 0x7b0e67u); return; }  /* 007b0e60 JNE 0x7b0e67 */
    c->eip = 0x7b0e60u; recomp_jump(c, 0x7b0e62u); return;
}
__attribute__((noinline)) void fn_007b0e62(X86 *RECOMP_CTX c) {
    {   /* 007b0e62 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007b0e63 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b0e64 RET 0x4 */
}
__attribute__((noinline)) void fn_007b0e67(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 007b0e67 MOV ECX,dword ptr [ESI + 0x68] */
    c->r[0] = rd32(c->r[1]);  /* 007b0e6a MOV EAX,dword ptr [ECX] */
    {   /* 007b0e6c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0e6d CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x7b0e70u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0e6du; recomp_jump(c, 0x7b0e70u); return;
}
__attribute__((noinline)) void fn_007b0e70(X86 *RECOMP_CTX c) {
    {   /* 007b0e70 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 007b0e71 MOV AL,0x1 */
    {   /* 007b0e73 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b0e74 RET 0x4 */
}
__attribute__((noinline)) void fn_007b0e80(X86 *RECOMP_CTX c) {
    {   /* 007b0e80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0e81 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 007b0e82 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 007b0e86 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007b0e87 MOV ESI,ECX */
    {   /* 007b0e89 CALL 0x7ad4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0e8eu);
        recomp_call(c, 0x7ad4a0u);
    }
    c->eip = 0x7b0e89u; recomp_jump(c, 0x7b0e8eu); return;
}
__attribute__((noinline)) void fn_007b0e8e(X86 *RECOMP_CTX c) {
    {   /* 007b0e8e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7b0e90u; recomp_jump(c, 0x7b0e97u); return; }  /* 007b0e90 JNE 0x7b0e97 */
    c->eip = 0x7b0e90u; recomp_jump(c, 0x7b0e92u); return;
}
__attribute__((noinline)) void fn_007b0e92(X86 *RECOMP_CTX c) {
    {   /* 007b0e92 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007b0e93 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b0e94 RET 0x4 */
}
__attribute__((noinline)) void fn_007b0e97(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 007b0e97 MOV ECX,dword ptr [ESI + 0x68] */
    c->r[0] = rd32((c->r[7] + 0x68u));  /* 007b0e9a MOV EAX,dword ptr [EDI + 0x68] */
    c->r[2] = rd32(c->r[1]);  /* 007b0e9d MOV EDX,dword ptr [ECX] */
    {   /* 007b0e9f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0ea0 CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7b0ea3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0ea0u; recomp_jump(c, 0x7b0ea3u); return;
}
__attribute__((noinline)) void fn_007b0ea3(X86 *RECOMP_CTX c) {
    {   /* 007b0ea3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007b0ea5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 007b0ea6 SETNE AL */
    {   /* 007b0ea9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b0eaa RET 0x4 */
}
__attribute__((noinline)) void fn_007b0eb0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 007b0eb0 MOV EDX,dword ptr [ESP + 0x4] */
    c->r[0] = c->r[1];  /* 007b0eb4 MOV EAX,ECX */
    c->r[1] = (uint32_t)(rd16((c->r[0] + 0x7eu)));  /* 007b0eb6 MOVZX ECX,word ptr [EAX + 0x7e] */
    {   /* 007b0eba CMP EDX,ECX */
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
    {   /* 007b0ebc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_cf) { c->eip = 0x7b0ebdu; recomp_jump(c, 0x7b0ee1u); return; }  /* 007b0ebd JB 0x7b0ee1 */
    c->eip = 0x7b0ebdu; recomp_jump(c, 0x7b0ebfu); return;
}
__attribute__((noinline)) void fn_007b0ebf(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 007b0ebf MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 007b0ec3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0ec5u; recomp_jump(c, 0x7b0f23u); return; }  /* 007b0ec5 JE 0x7b0f23 */
    c->eip = 0x7b0ec5u; recomp_jump(c, 0x7b0ec7u); return;
}
__attribute__((noinline)) void fn_007b0ec7(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 007b0ec7 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 007b0eca PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0ecb CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0ed1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0ecbu; recomp_jump(c, 0x7b0ed1u); return;
}
__attribute__((noinline)) void fn_007b0ed1(X86 *RECOMP_CTX c) {
    {   /* 007b0ed1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7b0ed3u; recomp_jump(c, 0x7b0f23u); return; }  /* 007b0ed3 JNE 0x7b0f23 */
    c->eip = 0x7b0ed3u; recomp_jump(c, 0x7b0ed5u); return;
}
__attribute__((noinline)) void fn_007b0ed5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007b0ed5 MOV EAX,dword ptr [ESI] */
    {   /* 007b0ed7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007b0ed9 MOV ECX,ESI */
    {   /* 007b0edb CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0eddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0edbu; recomp_jump(c, 0x7b0eddu); return;
}
__attribute__((noinline)) void fn_007b0edd(X86 *RECOMP_CTX c) {
    {   /* 007b0edd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007b0ede RET 0x8 */
}
__attribute__((noinline)) void fn_007b0ee1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x78u));  /* 007b0ee1 MOV ECX,dword ptr [EAX + 0x78] */
    c->r[1] = rd32((c->r[1] + c->r[2] * 4u));  /* 007b0ee4 MOV ECX,dword ptr [ECX + EDX*0x4] */
    {   /* 007b0ee7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0ee9u; recomp_jump(c, 0x7b0ebfu); return; }  /* 007b0ee9 JE 0x7b0ebf */
    c->eip = 0x7b0ee9u; recomp_jump(c, 0x7b0eebu); return;
}
__attribute__((noinline)) void fn_007b0eeb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x78u));  /* 007b0eeb MOV EAX,dword ptr [EAX + 0x78] */
    c->r[0] = rd32((c->r[0] + c->r[2] * 4u));  /* 007b0eee MOV EAX,dword ptr [EAX + EDX*0x4] */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[0] + 0xau))) & 0xffffu);  /* 007b0ef1 MOV DX,word ptr [EAX + 0xa] */
    {   /* 007b0ef5 CMP DX,word ptr [EAX + 0x8] */
        uint32_t a_ = (uint16_t)c->r[2], b_ = rd16((c->r[0] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7b0ef9u; recomp_jump(c, 0x7b0f05u); return; }  /* 007b0ef9 JAE 0x7b0f05 */
    c->eip = 0x7b0ef9u; recomp_jump(c, 0x7b0efbu); return;
}
__attribute__((noinline)) void fn_007b0efb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xcu);  /* 007b0efb LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 007b0eff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0f00 CALL 0x701a60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0f05u);
        recomp_call(c, 0x701a60u);
    }
    c->eip = 0x7b0f00u; recomp_jump(c, 0x7b0f05u); return;
}
__attribute__((noinline)) void fn_007b0f05(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 007b0f05 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 007b0f09 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0f0bu; recomp_jump(c, 0x7b0f23u); return; }  /* 007b0f0b JE 0x7b0f23 */
    c->eip = 0x7b0f0bu; recomp_jump(c, 0x7b0f0du); return;
}
__attribute__((noinline)) void fn_007b0f0d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 007b0f0d LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 007b0f10 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0f11 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0f17u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0f11u; recomp_jump(c, 0x7b0f17u); return;
}
__attribute__((noinline)) void fn_007b0f17(X86 *RECOMP_CTX c) {
    {   /* 007b0f17 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7b0f19u; recomp_jump(c, 0x7b0f23u); return; }  /* 007b0f19 JNE 0x7b0f23 */
    c->eip = 0x7b0f19u; recomp_jump(c, 0x7b0f1bu); return;
}
__attribute__((noinline)) void fn_007b0f1b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007b0f1b MOV EDX,dword ptr [ESI] */
    {   /* 007b0f1d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007b0f1f MOV ECX,ESI */
    {   /* 007b0f21 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0f23u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0f21u; recomp_jump(c, 0x7b0f23u); return;
}
__attribute__((noinline)) void fn_007b0f23(X86 *RECOMP_CTX c) {
    {   /* 007b0f23 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007b0f24 RET 0x8 */
}
__attribute__((noinline)) void fn_007b0f30(X86 *RECOMP_CTX c) {
    {   /* 007b0f30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007b0f31 MOV ESI,ECX */
    {   /* 007b0f33 CALL 0x7b0ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0f38u);
        recomp_call(c, 0x7b0ba0u);
    }
    c->eip = 0x7b0f33u; recomp_jump(c, 0x7b0f38u); return;
}
__attribute__((noinline)) void fn_007b0f38(X86 *RECOMP_CTX c) {
    {   /* 007b0f38 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0f3du; recomp_jump(c, 0x7b0f48u); return; }  /* 007b0f3d JE 0x7b0f48 */
    c->eip = 0x7b0f3du; recomp_jump(c, 0x7b0f3fu); return;
}
__attribute__((noinline)) void fn_007b0f3f(X86 *RECOMP_CTX c) {
    {   /* 007b0f3f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0f40 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0f45u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7b0f40u; recomp_jump(c, 0x7b0f45u); return;
}
__attribute__((noinline)) void fn_007b0f45(X86 *RECOMP_CTX c) {
    {   /* 007b0f45 ADD ESP,0x4 */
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
    c->eip = 0x7b0f45u; recomp_jump(c, 0x7b0f48u); return;
}
__attribute__((noinline)) void fn_007b0f48(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007b0f48 MOV EAX,ESI */
    {   /* 007b0f4a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b0f4b RET 0x4 */
}
__attribute__((noinline)) void fn_007b0f50(X86 *RECOMP_CTX c) {
    {   /* 007b0f50 SUB ESP,0xc */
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
    {   /* 007b0f53 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0f54 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 007b0f55 MOV EBP,dword ptr [ESP + 0x18] */
    c->r[3] = (uint32_t)((uint16_t)c->r[5]);  /* 007b0f59 MOVZX EBX,BP */
    c->r[0] = c->r[3];  /* 007b0f5c MOV EAX,EBX */
    c->r[0] = imul2_32_f(c, c->r[0], 0x1cu);  /* 007b0f5e IMUL EAX,EAX,0x1c */
    {   /* 007b0f61 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0f62 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007b0f63 MOV EDI,ECX */
    c->r[1] = rd32((c->r[7] + 0x5cu));  /* 007b0f65 MOV ECX,dword ptr [EDI + 0x5c] */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[0] + c->r[1] + 0x18u))) & 0xffffu);  /* 007b0f68 MOV DX,word ptr [EAX + ECX*0x1 + 0x18] */
    c->r[6] = (c->r[6] & 0xffff0000u) | ((rd16((c->r[7] + 0x48u))) & 0xffffu);  /* 007b0f6d MOV SI,word ptr [EDI + 0x48] */
    {   /* 007b0f71 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007b0f72 MOV ECX,EDI */
    {   /* 007b0f74 DEC SI */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[6] = (c->r[6] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[2]));  /* 007b0f76 MOV word ptr [ESP + 0x1c],DX */
    {   /* 007b0f7b CALL 0x7ad020 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0f80u);
        recomp_call(c, 0x7ad020u);
    }
    c->eip = 0x7b0f7bu; recomp_jump(c, 0x7b0f80u); return;
}
__attribute__((noinline)) void fn_007b0f80(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x68u));  /* 007b0f80 MOV ECX,dword ptr [EDI + 0x68] */
    {   /* 007b0f83 CMP BP,SI */
        uint32_t a_ = (uint16_t)c->r[5], b_ = (uint16_t)c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32(0x9eb07cu);  /* 007b0f86 MOV EBP,dword ptr [0x9eb07c] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 007b0f8c MOV dword ptr [ESP + 0x20],0x0 */
    if (!c->eflags_zf) { c->eip = 0x7b0f94u; recomp_jump(c, 0x7b0fe2u); return; }  /* 007b0f94 JNE 0x7b0fe2 */
    c->eip = 0x7b0f94u; recomp_jump(c, 0x7b0f96u); return;
}
__attribute__((noinline)) void fn_007b0f96(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 007b0f96 MOV EAX,dword ptr [ECX] */
    c->r[2] = (uint32_t)((uint16_t)c->r[6]);  /* 007b0f98 MOVZX EDX,SI */
    {   /* 007b0f9b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 007b0f9c LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 007b0fa0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0fa1 CALL dword ptr [EAX + 0x8c] */
        uint32_t t_ = rd32((c->r[0] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7b0fa7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0fa1u; recomp_jump(c, 0x7b0fa7u); return;
}
__attribute__((noinline)) void fn_007b0fa7(X86 *RECOMP_CTX c) {
    {   /* 007b0fa7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 007b0fa8 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 007b0fac CALL 0x6fd120 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b0fb1u);
        recomp_call(c, 0x6fd120u);
    }
    c->eip = 0x7b0facu; recomp_jump(c, 0x7b0fb1u); return;
}
__attribute__((noinline)) void fn_007b0fb1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007b0fb1 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 007b0fb5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0fb7u; recomp_jump(c, 0x7b1082u); return; }  /* 007b0fb7 JE 0x7b1082 */
    c->eip = 0x7b0fb7u; recomp_jump(c, 0x7b0fbdu); return;
}
__attribute__((noinline)) void fn_007b0fbd(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007b0fbd MOV ESI,EAX */
    {   /* 007b0fbf ADD EAX,0x4 */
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
    {   /* 007b0fc2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0fc3 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x7b0fc5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0fc3u; recomp_jump(c, 0x7b0fc5u); return;
}
__attribute__((noinline)) void fn_007b0fc5(X86 *RECOMP_CTX c) {
    {   /* 007b0fc5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7b0fc7u; recomp_jump(c, 0x7b1082u); return; }  /* 007b0fc7 JNE 0x7b1082 */
    c->eip = 0x7b0fc7u; recomp_jump(c, 0x7b0fcdu); return;
}
__attribute__((noinline)) void fn_007b0fcd(X86 *RECOMP_CTX c) {
    {   /* 007b0fcd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b0fcfu; recomp_jump(c, 0x7b1082u); return; }  /* 007b0fcf JE 0x7b1082 */
    c->eip = 0x7b0fcfu; recomp_jump(c, 0x7b0fd5u); return;
}
__attribute__((noinline)) void fn_007b0fd5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007b0fd5 MOV EAX,dword ptr [ESI] */
    {   /* 007b0fd7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007b0fd9 MOV ECX,ESI */
    {   /* 007b0fdb CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x7b0fddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0fdbu; recomp_jump(c, 0x7b0fddu); return;
}
__attribute__((noinline)) void fn_007b0fdd(X86 *RECOMP_CTX c) {
    c->eip = 0x7b0fddu; recomp_jump(c, 0x7b1082u); return;  /* 007b0fdd JMP 0x7b1082 */
}
__attribute__((noinline)) void fn_007b0fe2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 007b0fe2 MOV EDX,dword ptr [ECX] */
    c->r[0] = (uint32_t)((uint16_t)c->r[6]);  /* 007b0fe4 MOVZX EAX,SI */
    {   /* 007b0fe7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 007b0fe8 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 007b0fec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0fed CALL dword ptr [EDX + 0x8c] */
        uint32_t t_ = rd32((c->r[2] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7b0ff3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0fedu; recomp_jump(c, 0x7b0ff3u); return;
}
__attribute__((noinline)) void fn_007b0ff3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x68u));  /* 007b0ff3 MOV ECX,dword ptr [EDI + 0x68] */
    c->r[2] = rd32(c->r[1]);  /* 007b0ff6 MOV EDX,dword ptr [ECX] */
    {   /* 007b0ff8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 007b0ff9 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 007b0ffd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b0ffe CALL dword ptr [EDX + 0x8c] */
        uint32_t t_ = rd32((c->r[2] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7b1004u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b0ffeu; recomp_jump(c, 0x7b1004u); return;
}
__attribute__((noinline)) void fn_007b1004(X86 *RECOMP_CTX c) {
    {   /* 007b1004 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 007b1005 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 007b1009 CALL 0x6fd120 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b100eu);
        recomp_call(c, 0x6fd120u);
    }
    c->eip = 0x7b1009u; recomp_jump(c, 0x7b100eu); return;
}
__attribute__((noinline)) void fn_007b100e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007b100e MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 007b1012 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b1014u; recomp_jump(c, 0x7b102eu); return; }  /* 007b1014 JE 0x7b102e */
    c->eip = 0x7b1014u; recomp_jump(c, 0x7b1016u); return;
}
__attribute__((noinline)) void fn_007b1016(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007b1016 MOV ESI,EAX */
    {   /* 007b1018 ADD EAX,0x4 */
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
    {   /* 007b101b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b101c CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x7b101eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b101cu; recomp_jump(c, 0x7b101eu); return;
}
__attribute__((noinline)) void fn_007b101e(X86 *RECOMP_CTX c) {
    {   /* 007b101e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7b1020u; recomp_jump(c, 0x7b102eu); return; }  /* 007b1020 JNE 0x7b102e */
    c->eip = 0x7b1020u; recomp_jump(c, 0x7b1022u); return;
}
__attribute__((noinline)) void fn_007b1022(X86 *RECOMP_CTX c) {
    {   /* 007b1022 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b1024u; recomp_jump(c, 0x7b102eu); return; }  /* 007b1024 JE 0x7b102e */
    c->eip = 0x7b1024u; recomp_jump(c, 0x7b1026u); return;
}
__attribute__((noinline)) void fn_007b1026(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007b1026 MOV EDX,dword ptr [ESI] */
    {   /* 007b1028 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007b102a MOV ECX,ESI */
    {   /* 007b102c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7b102eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b102cu; recomp_jump(c, 0x7b102eu); return;
}
__attribute__((noinline)) void fn_007b102e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 007b102e MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[7] + 0x68u));  /* 007b1032 MOV ECX,dword ptr [EDI + 0x68] */
    c->r[0] = rd32(c->r[1]);  /* 007b1035 MOV EAX,dword ptr [ECX] */
    {   /* 007b1037 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1038 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 007b1039 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 007b103d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b103e CALL dword ptr [EAX + 0x90] */
        uint32_t t_ = rd32((c->r[0] + 0x90u));
        c->r[4] -= 4; wr32(c->r[4], 0x7b1044u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b103eu; recomp_jump(c, 0x7b1044u); return;
}
__attribute__((noinline)) void fn_007b1044(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007b1044 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 007b1048 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b104au; recomp_jump(c, 0x7b1064u); return; }  /* 007b104a JE 0x7b1064 */
    c->eip = 0x7b104au; recomp_jump(c, 0x7b104cu); return;
}
__attribute__((noinline)) void fn_007b104c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007b104c MOV ESI,EAX */
    {   /* 007b104e ADD EAX,0x4 */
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
    {   /* 007b1051 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1052 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x7b1054u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b1052u; recomp_jump(c, 0x7b1054u); return;
}
__attribute__((noinline)) void fn_007b1054(X86 *RECOMP_CTX c) {
    {   /* 007b1054 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7b1056u; recomp_jump(c, 0x7b1064u); return; }  /* 007b1056 JNE 0x7b1064 */
    c->eip = 0x7b1056u; recomp_jump(c, 0x7b1058u); return;
}
__attribute__((noinline)) void fn_007b1058(X86 *RECOMP_CTX c) {
    {   /* 007b1058 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b105au; recomp_jump(c, 0x7b1064u); return; }  /* 007b105a JE 0x7b1064 */
    c->eip = 0x7b105au; recomp_jump(c, 0x7b105cu); return;
}
__attribute__((noinline)) void fn_007b105c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007b105c MOV EAX,dword ptr [ESI] */
    {   /* 007b105e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007b1060 MOV ECX,ESI */
    {   /* 007b1062 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x7b1064u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b1062u; recomp_jump(c, 0x7b1064u); return;
}
__attribute__((noinline)) void fn_007b1064(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 007b1064 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 007b1068 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b106au; recomp_jump(c, 0x7b1082u); return; }  /* 007b106a JE 0x7b1082 */
    c->eip = 0x7b106au; recomp_jump(c, 0x7b106cu); return;
}
__attribute__((noinline)) void fn_007b106c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 007b106c LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 007b106f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1070 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x7b1072u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b1070u; recomp_jump(c, 0x7b1072u); return;
}
__attribute__((noinline)) void fn_007b1072(X86 *RECOMP_CTX c) {
    {   /* 007b1072 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7b1074u; recomp_jump(c, 0x7b1082u); return; }  /* 007b1074 JNE 0x7b1082 */
    c->eip = 0x7b1074u; recomp_jump(c, 0x7b1076u); return;
}
__attribute__((noinline)) void fn_007b1076(X86 *RECOMP_CTX c) {
    {   /* 007b1076 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b1078u; recomp_jump(c, 0x7b1082u); return; }  /* 007b1078 JE 0x7b1082 */
    c->eip = 0x7b1078u; recomp_jump(c, 0x7b107au); return;
}
__attribute__((noinline)) void fn_007b107a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007b107a MOV EDX,dword ptr [ESI] */
    {   /* 007b107c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007b107e MOV ECX,ESI */
    {   /* 007b1080 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7b1082u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b1080u; recomp_jump(c, 0x7b1082u); return;
}
__attribute__((noinline)) void fn_007b1082(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 007b1082 MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 007b1086 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007b1088 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[4];  /* 007b1089 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 007b108b MOV dword ptr [EAX],ESI */
    if (c->eflags_zf) { c->eip = 0x7b108du; recomp_jump(c, 0x7b1099u); return; }  /* 007b108d JE 0x7b1099 */
    c->eip = 0x7b108du; recomp_jump(c, 0x7b108fu); return;
}
__attribute__((noinline)) void fn_007b108f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 007b108f LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 007b1092 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1093 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x7b1099u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b1093u; recomp_jump(c, 0x7b1099u); return;
}
__attribute__((noinline)) void fn_007b1099(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0x1cu)));  /* 007b1099 MOVZX ECX,word ptr [ESP + 0x1c] */
    {   /* 007b109e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007b109f MOV ECX,EDI */
    {   /* 007b10a1 CALL 0x7b0eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b10a6u);
        recomp_call(c, 0x7b0eb0u);
    }
    c->eip = 0x7b10a1u; recomp_jump(c, 0x7b10a6u); return;
}
__attribute__((noinline)) void fn_007b10a6(X86 *RECOMP_CTX c) {
    {   /* 007b10a6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b10a8u; recomp_jump(c, 0x7b10bcu); return; }  /* 007b10a8 JE 0x7b10bc */
    c->eip = 0x7b10a8u; recomp_jump(c, 0x7b10aau); return;
}
__attribute__((noinline)) void fn_007b10aa(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 007b10aa LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 007b10ad PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b10ae CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x7b10b0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b10aeu; recomp_jump(c, 0x7b10b0u); return;
}
__attribute__((noinline)) void fn_007b10b0(X86 *RECOMP_CTX c) {
    {   /* 007b10b0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7b10b2u; recomp_jump(c, 0x7b10bcu); return; }  /* 007b10b2 JNE 0x7b10bc */
    c->eip = 0x7b10b2u; recomp_jump(c, 0x7b10b4u); return;
}
__attribute__((noinline)) void fn_007b10b4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007b10b4 MOV EAX,dword ptr [ESI] */
    {   /* 007b10b6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007b10b8 MOV ECX,ESI */
    {   /* 007b10ba CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x7b10bcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b10bau; recomp_jump(c, 0x7b10bcu); return;
}
__attribute__((noinline)) void fn_007b10bc(X86 *RECOMP_CTX c) {
    {   /* 007b10bc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007b10bd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007b10be POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007b10bf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007b10c0 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b10c3 RET 0x4 */
}
__attribute__((noinline)) void fn_007b10d0(X86 *RECOMP_CTX c) {
    {   /* 007b10d0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b10d1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 007b10d2 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 007b10d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007b10d7 MOV ESI,ECX */
    {   /* 007b10d9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0x7eu)));  /* 007b10da MOVZX EDI,word ptr [ESI + 0x7e] */
    {   /* 007b10de CMP EBX,EDI */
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
    if (!c->eflags_cf) { c->eip = 0x7b10e0u; recomp_jump(c, 0x7b1133u); return; }  /* 007b10e0 JAE 0x7b1133 */
    c->eip = 0x7b10e0u; recomp_jump(c, 0x7b10e2u); return;
}
__attribute__((noinline)) void fn_007b10e2(X86 *RECOMP_CTX c) {
    {   /* 007b10e2 CMP EDI,EBX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7b10e4u; recomp_jump(c, 0x7b119au); return; }  /* 007b10e4 JBE 0x7b119a */
    c->eip = 0x7b10e4u; recomp_jump(c, 0x7b10eau); return;
}
__attribute__((noinline)) void fn_007b10ea(X86 *RECOMP_CTX c) {
    {   /* 007b10ea XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 007b10ec LEA ESP,dword ptr [ESP] */
    c->eip = 0x7b10ecu; recomp_jump(c, 0x7b10f0u); return;
}
__attribute__((noinline)) void fn_007b10f0(X86 *RECOMP_CTX c) {
    {   /* 007b10f0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x7eu))) & 0xffffu);  /* 007b10f2 MOV AX,word ptr [ESI + 0x7e] */
    {   /* 007b10f6 CMP AX,BX */
        uint32_t a_ = (uint16_t)c->r[0], b_ = (uint16_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b10f9u; recomp_jump(c, 0x7b1122u); return; }  /* 007b10f9 JE 0x7b1122 */
    c->eip = 0x7b10f9u; recomp_jump(c, 0x7b10fbu); return;
}
__attribute__((noinline)) void fn_007b10fb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x78u));  /* 007b10fb MOV ECX,dword ptr [ESI + 0x78] */
    {   /* 007b10fe DEC EAX */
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
    wr16((c->r[6] + 0x7eu), (uint16_t)((uint16_t)c->r[0]));  /* 007b10ff MOV word ptr [ESI + 0x7e],AX */
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 007b1103 MOVZX EAX,AX */
    c->r[0] = (c->r[1] + c->r[0] * 4u);  /* 007b1106 LEA EAX,dword ptr [ECX + EAX*0x4] */
    c->r[1] = rd32(c->r[0]);  /* 007b1109 MOV ECX,dword ptr [EAX] */
    {   /* 007b110b CMP ECX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 007b110d MOV dword ptr [EAX],EBX */
    if (c->eflags_zf) { c->eip = 0x7b110fu; recomp_jump(c, 0x7b1122u); return; }  /* 007b110f JE 0x7b1122 */
    c->eip = 0x7b110fu; recomp_jump(c, 0x7b1111u); return;
}
__attribute__((noinline)) void fn_007b1111(X86 *RECOMP_CTX c) {
    {   /* 007b1111 DEC word ptr [ESI + 0x80] */
        uint32_t ad_ = (c->r[6] + 0x80u);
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
    {   /* 007b1118 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x7b111au; recomp_jump(c, 0x7b1122u); return; }  /* 007b111a JE 0x7b1122 */
    c->eip = 0x7b111au; recomp_jump(c, 0x7b111cu); return;
}
__attribute__((noinline)) void fn_007b111c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 007b111c MOV EDX,dword ptr [ECX] */
    {   /* 007b111e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1120 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7b1122u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b1120u; recomp_jump(c, 0x7b1122u); return;
}
__attribute__((noinline)) void fn_007b1122(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x7eu)));  /* 007b1122 MOVZX EAX,word ptr [ESI + 0x7e] */
    {   /* 007b1126 CMP EAX,dword ptr [ESP + 0x14] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0x14u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x7b112au; recomp_jump(c, 0x7b10f0u); return; }  /* 007b112a JA 0x7b10f0 */
    c->eip = 0x7b112au; recomp_jump(c, 0x7b112cu); return;
}
__attribute__((noinline)) void fn_007b112c(X86 *RECOMP_CTX c) {
    {   /* 007b112c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007b112d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007b112e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007b112f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b1130 RET 0x4 */
}
__attribute__((noinline)) void fn_007b1133(X86 *RECOMP_CTX c) {
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7b1133u; recomp_jump(c, 0x7b119au); return; }  /* 007b1133 JBE 0x7b119a */
    c->eip = 0x7b1133u; recomp_jump(c, 0x7b1135u); return;
}
__attribute__((noinline)) void fn_007b1135(X86 *RECOMP_CTX c) {
    {   /* 007b1135 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[6] + 0x74u);  /* 007b1136 LEA EBP,dword ptr [ESI + 0x74] */
    {   /* 007b1139 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 007b113a MOV ECX,EBP */
    {   /* 007b113c CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b1141u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7b113cu; recomp_jump(c, 0x7b1141u); return;
}
__attribute__((noinline)) void fn_007b1141(X86 *RECOMP_CTX c) {
    {   /* 007b1141 CMP EDI,EBX */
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
    if (!c->eflags_cf) { c->eip = 0x7b1143u; recomp_jump(c, 0x7b1199u); return; }  /* 007b1143 JAE 0x7b1199 */
    c->eip = 0x7b1143u; recomp_jump(c, 0x7b1145u); return;
}
__attribute__((noinline)) void fn_007b1145(X86 *RECOMP_CTX c) {
    {   /* 007b1145 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7b1145u; recomp_jump(c, 0x7b1147u); return;
}
__attribute__((noinline)) void fn_007b1147(X86 *RECOMP_CTX c) {
    {   /* 007b1147 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1149 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b114eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7b1149u; recomp_jump(c, 0x7b114eu); return;
}
__attribute__((noinline)) void fn_007b114e(X86 *RECOMP_CTX c) {
    {   /* 007b114e ADD ESP,0x4 */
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
    {   /* 007b1151 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x7b1153u; recomp_jump(c, 0x7b1172u); return; }  /* 007b1153 JE 0x7b1172 */
    c->eip = 0x7b1153u; recomp_jump(c, 0x7b1155u); return;
}
__attribute__((noinline)) void fn_007b1155(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0xa3af8cu));  /* 007b1155 MOV dword ptr [EAX],0xa3af8c */
    wr16((c->r[0] + 0x8u), (uint16_t)((uint16_t)c->r[3]));  /* 007b115b MOV word ptr [EAX + 0x8],BX */
    wr16((c->r[0] + 0xeu), (uint16_t)(0x1u));  /* 007b115f MOV word ptr [EAX + 0xe],0x1 */
    wr16((c->r[0] + 0xau), (uint16_t)((uint16_t)c->r[3]));  /* 007b1165 MOV word ptr [EAX + 0xa],BX */
    wr16((c->r[0] + 0xcu), (uint16_t)((uint16_t)c->r[3]));  /* 007b1169 MOV word ptr [EAX + 0xc],BX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 007b116d MOV dword ptr [EAX + 0x4],EBX */
    c->eip = 0x7b1170u; recomp_jump(c, 0x7b1174u); return;  /* 007b1170 JMP 0x7b1174 */
}
__attribute__((noinline)) void fn_007b1172(X86 *RECOMP_CTX c) {
    {   /* 007b1172 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7b1172u; recomp_jump(c, 0x7b1174u); return;
}
__attribute__((noinline)) void fn_007b1174(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 007b1174 MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 007b1177 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 007b1178 MOV ECX,EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 007b117a MOV dword ptr [ESP + 0x14],EAX */
    {   /* 007b117e CALL 0x701780 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b1183u);
        recomp_call(c, 0x701780u);
    }
    c->eip = 0x7b117eu; recomp_jump(c, 0x7b1183u); return;
}
__attribute__((noinline)) void fn_007b1183(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 007b1183 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 007b1187 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1188 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 007b1189 MOV ECX,EBP */
    {   /* 007b118b CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b1190u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7b118bu; recomp_jump(c, 0x7b1190u); return;
}
__attribute__((noinline)) void fn_007b1190(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007b1190 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 007b1194 INC EDI */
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
    {   /* 007b1195 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x7b1197u; recomp_jump(c, 0x7b1147u); return; }  /* 007b1197 JB 0x7b1147 */
    c->eip = 0x7b1197u; recomp_jump(c, 0x7b1199u); return;
}
__attribute__((noinline)) void fn_007b1199(X86 *RECOMP_CTX c) {
    {   /* 007b1199 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x7b1199u; recomp_jump(c, 0x7b119au); return;
}
__attribute__((noinline)) void fn_007b119a(X86 *RECOMP_CTX c) {
    {   /* 007b119a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007b119b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007b119c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007b119d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b119e RET 0x4 */
}
__attribute__((noinline)) void fn_007b11b0(X86 *RECOMP_CTX c) {
    {   /* 007b11b0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b11b1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b11b2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b11b3 PUSH 0x84 */
        uint32_t v_ = 0x84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 007b11b8 MOV EBX,ECX */
    {   /* 007b11ba CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b11bfu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7b11bau; recomp_jump(c, 0x7b11bfu); return;
}
__attribute__((noinline)) void fn_007b11bf(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007b11bf MOV ESI,EAX */
    {   /* 007b11c1 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007b11c3 ADD ESP,0x4 */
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
    {   /* 007b11c6 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x7b11c8u; recomp_jump(c, 0x7b1211u); return; }  /* 007b11c8 JE 0x7b1211 */
    c->eip = 0x7b11c8u; recomp_jump(c, 0x7b11cau); return;
}
__attribute__((noinline)) void fn_007b11ca(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 007b11ca MOV ECX,ESI */
    {   /* 007b11cc CALL 0x7acf80 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b11d1u);
        recomp_call(c, 0x7acf80u);
    }
    c->eip = 0x7b11ccu; recomp_jump(c, 0x7b11d1u); return;
}
__attribute__((noinline)) void fn_007b11d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007b11d1 MOV EAX,dword ptr [ESP + 0x10] */
    wr32(c->r[6], (uint32_t)(0xa49e18u));  /* 007b11d5 MOV dword ptr [ESI],0xa49e18 */
    wr32((c->r[6] + 0x68u), (uint32_t)(c->r[7]));  /* 007b11db MOV dword ptr [ESI + 0x68],EDI */
    {   /* 007b11de PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b11df PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 007b11e0 MOV ECX,EBX */
    wr32((c->r[6] + 0x74u), (uint32_t)(0xa49e14u));  /* 007b11e2 MOV dword ptr [ESI + 0x74],0xa49e14 */
    wr16((c->r[6] + 0x7cu), (uint16_t)((uint16_t)c->r[7]));  /* 007b11e9 MOV word ptr [ESI + 0x7c],DI */
    wr16((c->r[6] + 0x82u), (uint16_t)(0x1u));  /* 007b11ed MOV word ptr [ESI + 0x82],0x1 */
    wr16((c->r[6] + 0x7eu), (uint16_t)((uint16_t)c->r[7]));  /* 007b11f6 MOV word ptr [ESI + 0x7e],DI */
    wr16((c->r[6] + 0x80u), (uint16_t)((uint16_t)c->r[7]));  /* 007b11fa MOV word ptr [ESI + 0x80],DI */
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[7]));  /* 007b1201 MOV dword ptr [ESI + 0x78],EDI */
    {   /* 007b1204 CALL 0x7b0cf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b1209u);
        recomp_call(c, 0x7b0cf0u);
    }
    c->eip = 0x7b1204u; recomp_jump(c, 0x7b1209u); return;
}
__attribute__((noinline)) void fn_007b1209(X86 *RECOMP_CTX c) {
    {   /* 007b1209 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 007b120a MOV EAX,ESI */
    {   /* 007b120c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007b120d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b120e RET 0x4 */
}
__attribute__((noinline)) void fn_007b1211(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007b1211 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 007b1215 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1216 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007b1218 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 007b1219 MOV ECX,EBX */
    {   /* 007b121b CALL 0x7b0cf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b1220u);
        recomp_call(c, 0x7b0cf0u);
    }
    c->eip = 0x7b121bu; recomp_jump(c, 0x7b1220u); return;
}
__attribute__((noinline)) void fn_007b1220(X86 *RECOMP_CTX c) {
    {   /* 007b1220 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 007b1221 MOV EAX,ESI */
    {   /* 007b1223 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007b1224 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b1225 RET 0x4 */
}
__attribute__((noinline)) void fn_007b1230(X86 *RECOMP_CTX c) {
    {   /* 007b1230 SUB ESP,0xc */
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
    {   /* 007b1233 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1234 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 007b1235 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 007b1239 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007b123a MOV ESI,ECX */
    {   /* 007b123c CALL 0x7ad5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b1241u);
        recomp_call(c, 0x7ad5f0u);
    }
    c->eip = 0x7b123cu; recomp_jump(c, 0x7b1241u); return;
}
__attribute__((noinline)) void fn_007b1241(X86 *RECOMP_CTX c) {
    {   /* 007b1241 CMP dword ptr [EDI + 0xd8],0xa010000 */
        uint32_t ad_ = (c->r[7] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0xa010000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x7b124bu; recomp_jump(c, 0x7b126cu); return; }  /* 007b124b JA 0x7b126c */
    c->eip = 0x7b124bu; recomp_jump(c, 0x7b124du); return;
}
__attribute__((noinline)) void fn_007b124d(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007b124d MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 007b1251 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007b1253 MOV ECX,ESI */
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[0]));  /* 007b1255 MOV dword ptr [ESI + 0x70],EAX */
    {   /* 007b1258 CALL 0x7b10d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b125du);
        recomp_call(c, 0x7b10d0u);
    }
    c->eip = 0x7b1258u; recomp_jump(c, 0x7b125du); return;
}
__attribute__((noinline)) void fn_007b125d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 007b125d MOV ECX,EDI */
    {   /* 007b125f CALL 0x70e430 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b1264u);
        recomp_call(c, 0x70e430u);
    }
    c->eip = 0x7b125fu; recomp_jump(c, 0x7b1264u); return;
}
__attribute__((noinline)) void fn_007b1264(X86 *RECOMP_CTX c) {
    {   /* 007b1264 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007b1265 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007b1266 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b1269 RET 0x4 */
}
__attribute__((noinline)) void fn_007b126c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 007b126c MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 007b1272 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1273 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1274 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 007b1276 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 007b127a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = 0x4u;  /* 007b127b MOV EBP,0x4 */
    {   /* 007b1280 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x70u);  /* 007b1281 LEA EDX,dword ptr [ESI + 0x70] */
    {   /* 007b1284 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1285 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 007b1286 MOV dword ptr [ESP + 0x2c],EBP */
    {   /* 007b128a CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7b128du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b128au; recomp_jump(c, 0x7b128du); return;
}
__attribute__((noinline)) void fn_007b128d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 007b128d MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 007b1293 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 007b1295 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 007b1299 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b129a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x40u);  /* 007b129c LEA EDX,dword ptr [ESP + 0x40] */
    {   /* 007b12a0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b12a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x1u));  /* 007b12a2 MOV dword ptr [ESP + 0x40],0x1 */
    {   /* 007b12aa CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7b12adu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b12aau; recomp_jump(c, 0x7b12adu); return;
}
__attribute__((noinline)) void fn_007b12ad(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x48u))) & 0xffu);  /* 007b12ad MOV DL,byte ptr [ESP + 0x48] */
    {   /* 007b12b1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b12b3 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007b12b5 CMP DL,BL */
        uint32_t a_ = (uint8_t)c->r[2], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 007b12b7 LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 007b12bb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 007b12bc SETNE AL */
    {   /* 007b12bf PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x44u);  /* 007b12c0 LEA EDX,dword ptr [ESP + 0x44] */
    wr8((c->r[6] + 0x6cu), (uint8_t)((uint8_t)c->r[0]));  /* 007b12c4 MOV byte ptr [ESI + 0x6c],AL */
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 007b12c7 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 007b12cd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b12ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[5]));  /* 007b12cf MOV dword ptr [ESP + 0x54],EBP */
    {   /* 007b12d3 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7b12d6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b12d3u; recomp_jump(c, 0x7b12d6u); return;
}
__attribute__((noinline)) void fn_007b12d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 007b12d6 MOV EAX,dword ptr [ESP + 0x4c] */
    {   /* 007b12da ADD ESP,0x3c */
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
    {   /* 007b12dd ADD ESI,0x74 */
        uint32_t a_ = c->r[6], b_ = 0x74u;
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
    {   /* 007b12e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007b12e1 MOV ECX,ESI */
    {   /* 007b12e3 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b12e8u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7b12e3u; recomp_jump(c, 0x7b12e8u); return;
}
__attribute__((noinline)) void fn_007b12e8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007b12e8 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 007b12ec XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007b12ee CMP EAX,EBX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7b12f0u; recomp_jump(c, 0x7b1370u); return; }  /* 007b12f0 JBE 0x7b1370 */
    c->eip = 0x7b12f0u; recomp_jump(c, 0x7b12f2u); return;
}
__attribute__((noinline)) void fn_007b12f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 007b12f2 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 007b12f8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 007b12fa LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 007b12fe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b12ff PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 007b1301 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 007b1305 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1306 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x4u));  /* 007b1307 MOV dword ptr [ESP + 0x2c],0x4 */
    {   /* 007b130f CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7b1312u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b130fu; recomp_jump(c, 0x7b1312u); return;
}
__attribute__((noinline)) void fn_007b1312(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 007b1312 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 007b1316 ADD ESP,0x14 */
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
    {   /* 007b1319 CMP EAX,EBX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7b131bu; recomp_jump(c, 0x7b1367u); return; }  /* 007b131b JBE 0x7b1367 */
    c->eip = 0x7b131bu; recomp_jump(c, 0x7b131du); return;
}
__attribute__((noinline)) void fn_007b131d(X86 *RECOMP_CTX c) {
    {   /* 007b131d PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b131f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b1324u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7b131fu; recomp_jump(c, 0x7b1324u); return;
}
__attribute__((noinline)) void fn_007b1324(X86 *RECOMP_CTX c) {
    {   /* 007b1324 ADD ESP,0x4 */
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
    {   /* 007b1327 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x7b1329u; recomp_jump(c, 0x7b1348u); return; }  /* 007b1329 JE 0x7b1348 */
    c->eip = 0x7b1329u; recomp_jump(c, 0x7b132bu); return;
}
__attribute__((noinline)) void fn_007b132b(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0xa3af8cu));  /* 007b132b MOV dword ptr [EAX],0xa3af8c */
    wr16((c->r[0] + 0x8u), (uint16_t)((uint16_t)c->r[3]));  /* 007b1331 MOV word ptr [EAX + 0x8],BX */
    wr16((c->r[0] + 0xeu), (uint16_t)(0x1u));  /* 007b1335 MOV word ptr [EAX + 0xe],0x1 */
    wr16((c->r[0] + 0xau), (uint16_t)((uint16_t)c->r[3]));  /* 007b133b MOV word ptr [EAX + 0xa],BX */
    wr16((c->r[0] + 0xcu), (uint16_t)((uint16_t)c->r[3]));  /* 007b133f MOV word ptr [EAX + 0xc],BX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 007b1343 MOV dword ptr [EAX + 0x4],EBX */
    c->eip = 0x7b1346u; recomp_jump(c, 0x7b134au); return;  /* 007b1346 JMP 0x7b134a */
}
__attribute__((noinline)) void fn_007b1348(X86 *RECOMP_CTX c) {
    {   /* 007b1348 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7b1348u; recomp_jump(c, 0x7b134au); return;
}
__attribute__((noinline)) void fn_007b134a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 007b134a MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 007b134e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 007b134f MOV ECX,EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007b1351 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 007b1355 CALL 0x701780 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b135au);
        recomp_call(c, 0x701780u);
    }
    c->eip = 0x7b1355u; recomp_jump(c, 0x7b135au); return;
}
__attribute__((noinline)) void fn_007b135a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 007b135a LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 007b135e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b135f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007b1360 MOV ECX,ESI */
    {   /* 007b1362 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b1367u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7b1362u; recomp_jump(c, 0x7b1367u); return;
}
__attribute__((noinline)) void fn_007b1367(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007b1367 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 007b136b INC EBP */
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
    {   /* 007b136c CMP EBP,EAX */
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
    if (c->eflags_cf) { c->eip = 0x7b136eu; recomp_jump(c, 0x7b12f2u); return; }  /* 007b136e JB 0x7b12f2 */
    c->eip = 0x7b136eu; recomp_jump(c, 0x7b1370u); return;
}
__attribute__((noinline)) void fn_007b1370(X86 *RECOMP_CTX c) {
    {   /* 007b1370 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007b1371 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = c->r[7];  /* 007b1372 MOV ECX,EDI */
    {   /* 007b1374 CALL 0x70e430 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b1379u);
        recomp_call(c, 0x70e430u);
    }
    c->eip = 0x7b1374u; recomp_jump(c, 0x7b1379u); return;
}
__attribute__((noinline)) void fn_007b1379(X86 *RECOMP_CTX c) {
    {   /* 007b1379 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007b137a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007b137b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b137e RET 0x4 */
}
__attribute__((noinline)) void fn_007b1390(X86 *RECOMP_CTX c) {
    {   /* 007b1390 SUB ESP,0x8 */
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
    {   /* 007b1393 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1394 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1395 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1396 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 007b1397 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 007b139b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007b139c MOV ESI,ECX */
    {   /* 007b139e CALL 0x7ad7e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b13a3u);
        recomp_call(c, 0x7ad7e0u);
    }
    c->eip = 0x7b139eu; recomp_jump(c, 0x7b13a3u); return;
}
__attribute__((noinline)) void fn_007b13a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 007b13a3 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 007b13a9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 007b13ab LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 007b13af PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = 0x4u;  /* 007b13b0 MOV EBP,0x4 */
    {   /* 007b13b5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x70u);  /* 007b13b6 LEA EDX,dword ptr [ESI + 0x70] */
    {   /* 007b13b9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b13ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[5]));  /* 007b13bb MOV dword ptr [ESP + 0x30],EBP */
    {   /* 007b13bf CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7b13c2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b13bfu; recomp_jump(c, 0x7b13c2u); return;
}
__attribute__((noinline)) void fn_007b13c2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x6cu))) & 0xffu);  /* 007b13c2 MOV AL,byte ptr [ESI + 0x6c] */
    {   /* 007b13c5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 007b13c7 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 007b13cb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b13cc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x3cu);  /* 007b13ce LEA EDX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0x3cu), (uint8_t)((uint8_t)c->r[0]));  /* 007b13d2 MOV byte ptr [ESP + 0x3c],AL */
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 007b13d6 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 007b13dc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b13dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(0x1u));  /* 007b13de MOV dword ptr [ESP + 0x38],0x1 */
    {   /* 007b13e6 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7b13e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b13e6u; recomp_jump(c, 0x7b13e9u); return;
}
__attribute__((noinline)) void fn_007b13e9(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x7eu)));  /* 007b13e9 MOVZX EAX,word ptr [ESI + 0x7e] */
    {   /* 007b13ed PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x48u);  /* 007b13ef LEA ECX,dword ptr [ESP + 0x48] */
    {   /* 007b13f3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b13f4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x44u);  /* 007b13f5 LEA EDX,dword ptr [ESP + 0x44] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 007b13f9 MOV dword ptr [ESP + 0x44],EAX */
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 007b13fd MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 007b1403 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1404 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[5]));  /* 007b1405 MOV dword ptr [ESP + 0x58],EBP */
    {   /* 007b1409 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7b140cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b1409u; recomp_jump(c, 0x7b140cu); return;
}
__attribute__((noinline)) void fn_007b140c(X86 *RECOMP_CTX c) {
    {   /* 007b140c XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007b140e ADD ESP,0x3c */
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
    {   /* 007b1411 CMP word ptr [ESI + 0x7e],BX */
        uint32_t ad_ = (c->r[6] + 0x7eu);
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7b1415u; recomp_jump(c, 0x7b1461u); return; }  /* 007b1415 JBE 0x7b1461 */
    c->eip = 0x7b1415u; recomp_jump(c, 0x7b1417u); return;
}
__attribute__((noinline)) void fn_007b1417(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 007b1417 MOV EAX,dword ptr [ESI + 0x78] */
    c->r[1] = rd32((c->r[0] + c->r[3] * 4u));  /* 007b141a MOV ECX,dword ptr [EAX + EBX*0x4] */
    {   /* 007b141d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] + c->r[3] * 4u);  /* 007b141f LEA EAX,dword ptr [EAX + EBX*0x4] */
    {   /* 007b1422 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[5]));  /* 007b1424 MOV dword ptr [ESP + 0x20],EBP */
    if (c->eflags_zf) { c->eip = 0x7b1428u; recomp_jump(c, 0x7b1438u); return; }  /* 007b1428 JE 0x7b1438 */
    c->eip = 0x7b1428u; recomp_jump(c, 0x7b142au); return;
}
__attribute__((noinline)) void fn_007b142a(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0x8u)));  /* 007b142a MOVZX EDX,word ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 007b142e MOV dword ptr [ESP + 0x14],EDX */
    c->r[2] = (c->r[4] + 0x14u);  /* 007b1432 LEA EDX,dword ptr [ESP + 0x14] */
    c->eip = 0x7b1436u; recomp_jump(c, 0x7b1444u); return;  /* 007b1436 JMP 0x7b1444 */
}
__attribute__((noinline)) void fn_007b1438(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 007b1438 MOV dword ptr [ESP + 0x18],0x0 */
    c->r[2] = (c->r[4] + 0x18u);  /* 007b1440 LEA EDX,dword ptr [ESP + 0x18] */
    c->eip = 0x7b1440u; recomp_jump(c, 0x7b1444u); return;
}
__attribute__((noinline)) void fn_007b1444(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 007b1444 MOV EAX,dword ptr [EDI + 0x220] */
    c->r[1] = (c->r[4] + 0x20u);  /* 007b144a LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 007b144e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b144f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1450 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1451 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1452 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7b1455u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b1452u; recomp_jump(c, 0x7b1455u); return;
}
__attribute__((noinline)) void fn_007b1455(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x7eu)));  /* 007b1455 MOVZX EAX,word ptr [ESI + 0x7e] */
    {   /* 007b1459 ADD ESP,0x14 */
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
    {   /* 007b145c INC EBX */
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
    {   /* 007b145d CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x7b145fu; recomp_jump(c, 0x7b1417u); return; }  /* 007b145f JB 0x7b1417 */
    c->eip = 0x7b145fu; recomp_jump(c, 0x7b1461u); return;
}
__attribute__((noinline)) void fn_007b1461(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x68u));  /* 007b1461 MOV EAX,dword ptr [ESI + 0x68] */
    c->r[2] = rd32(c->r[7]);  /* 007b1464 MOV EDX,dword ptr [EDI] */
    {   /* 007b1466 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007b1467 MOV ECX,EDI */
    {   /* 007b1469 CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7b146cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7b1469u; recomp_jump(c, 0x7b146cu); return;
}
__attribute__((noinline)) void fn_007b146c(X86 *RECOMP_CTX c) {
    {   /* 007b146c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007b146d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007b146e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007b146f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007b1470 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b1473 RET 0x4 */
}
__attribute__((noinline)) void fn_007b1480(X86 *RECOMP_CTX c) {
    {   /* 007b1480 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 007b1481 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 007b1485 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1486 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1487 CALL 0x7ad8c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b148cu);
        recomp_call(c, 0x7ad8c0u);
    }
    c->eip = 0x7b1487u; recomp_jump(c, 0x7b148cu); return;
}
__attribute__((noinline)) void fn_007b148c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4cd14u);  /* 007b148c MOV EAX,dword ptr [0xb4cd14] */
    {   /* 007b1491 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b1492 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b1497u);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x7b1492u; recomp_jump(c, 0x7b1497u); return;
}
__attribute__((noinline)) void fn_007b1497(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007b1497 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007b149b MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 007b149f ADD ESP,0x4 */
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
    {   /* 007b14a2 CMP EDI,ECX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007b14a4 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_cf) { c->eip = 0x7b14a8u; recomp_jump(c, 0x7b14b8u); return; }  /* 007b14a8 JB 0x7b14b8 */
    c->eip = 0x7b14a8u; recomp_jump(c, 0x7b14aau); return;
}
__attribute__((noinline)) void fn_007b14aa(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007b14aa MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007b14ae ADD EDX,EDI */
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
    {   /* 007b14b0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007b14b1 MOV ECX,ESI */
    {   /* 007b14b3 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b14b8u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7b14b3u; recomp_jump(c, 0x7b14b8u); return;
}
__attribute__((noinline)) void fn_007b14b8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xcu);  /* 007b14b8 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 007b14bc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007b14bd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007b14be MOV ECX,ESI */
    {   /* 007b14c0 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7b14c5u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7b14c0u; recomp_jump(c, 0x7b14c5u); return;
}
__attribute__((noinline)) void fn_007b14c5(X86 *RECOMP_CTX c) {
    {   /* 007b14c5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007b14c6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b14c7 RET 0x4 */
}
bool unit_007b0910(X86* c, uint32_t va) {
    switch (va) {
    case 0x7b0910: fn_007b0910(c); return true;
    case 0x7b0918: fn_007b0918(c); return true;
    case 0x7b091f: fn_007b091f(c); return true;
    case 0x7b0925: fn_007b0925(c); return true;
    case 0x7b0928: fn_007b0928(c); return true;
    case 0x7b0a70: fn_007b0a70(c); return true;
    case 0x7b0a80: fn_007b0a80(c); return true;
    case 0x7b0a90: fn_007b0a90(c); return true;
    case 0x7b0aa0: fn_007b0aa0(c); return true;
    case 0x7b0b90: fn_007b0b90(c); return true;
    case 0x7b0ba0: fn_007b0ba0(c); return true;
    case 0x7b0bb1: fn_007b0bb1(c); return true;
    case 0x7b0bbc: fn_007b0bbc(c); return true;
    case 0x7b0bd6: fn_007b0bd6(c); return true;
    case 0x7b0be1: fn_007b0be1(c); return true;
    case 0x7b0be7: fn_007b0be7(c); return true;
    case 0x7b0bee: fn_007b0bee(c); return true;
    case 0x7b0bfe: fn_007b0bfe(c); return true;
    case 0x7b0c08: fn_007b0c08(c); return true;
    case 0x7b0c12: fn_007b0c12(c); return true;
    case 0x7b0c16: fn_007b0c16(c); return true;
    case 0x7b0c1a: fn_007b0c1a(c); return true;
    case 0x7b0c22: fn_007b0c22(c); return true;
    case 0x7b0c30: fn_007b0c30(c); return true;
    case 0x7b0c42: fn_007b0c42(c); return true;
    case 0x7b0c43: fn_007b0c43(c); return true;
    case 0x7b0c51: fn_007b0c51(c); return true;
    case 0x7b0c5e: fn_007b0c5e(c); return true;
    case 0x7b0c65: fn_007b0c65(c); return true;
    case 0x7b0c77: fn_007b0c77(c); return true;
    case 0x7b0c78: fn_007b0c78(c); return true;
    case 0x7b0c80: fn_007b0c80(c); return true;
    case 0x7b0c91: fn_007b0c91(c); return true;
    case 0x7b0c92: fn_007b0c92(c); return true;
    case 0x7b0ca6: fn_007b0ca6(c); return true;
    case 0x7b0cae: fn_007b0cae(c); return true;
    case 0x7b0cba: fn_007b0cba(c); return true;
    case 0x7b0cbe: fn_007b0cbe(c); return true;
    case 0x7b0cc2: fn_007b0cc2(c); return true;
    case 0x7b0cca: fn_007b0cca(c); return true;
    case 0x7b0cd1: fn_007b0cd1(c); return true;
    case 0x7b0cd2: fn_007b0cd2(c); return true;
    case 0x7b0cdb: fn_007b0cdb(c); return true;
    case 0x7b0ce5: fn_007b0ce5(c); return true;
    case 0x7b0cf0: fn_007b0cf0(c); return true;
    case 0x7b0d05: fn_007b0d05(c); return true;
    case 0x7b0d0e: fn_007b0d0e(c); return true;
    case 0x7b0d17: fn_007b0d17(c); return true;
    case 0x7b0d1b: fn_007b0d1b(c); return true;
    case 0x7b0d25: fn_007b0d25(c); return true;
    case 0x7b0d29: fn_007b0d29(c); return true;
    case 0x7b0d2d: fn_007b0d2d(c); return true;
    case 0x7b0d35: fn_007b0d35(c); return true;
    case 0x7b0d3c: fn_007b0d3c(c); return true;
    case 0x7b0d46: fn_007b0d46(c); return true;
    case 0x7b0d53: fn_007b0d53(c); return true;
    case 0x7b0d60: fn_007b0d60(c); return true;
    case 0x7b0d70: fn_007b0d70(c); return true;
    case 0x7b0d7e: fn_007b0d7e(c); return true;
    case 0x7b0d87: fn_007b0d87(c); return true;
    case 0x7b0d90: fn_007b0d90(c); return true;
    case 0x7b0d9c: fn_007b0d9c(c); return true;
    case 0x7b0da7: fn_007b0da7(c); return true;
    case 0x7b0dae: fn_007b0dae(c); return true;
    case 0x7b0dde: fn_007b0dde(c); return true;
    case 0x7b0df0: fn_007b0df0(c); return true;
    case 0x7b0dff: fn_007b0dff(c); return true;
    case 0x7b0e06: fn_007b0e06(c); return true;
    case 0x7b0e0f: fn_007b0e0f(c); return true;
    case 0x7b0e13: fn_007b0e13(c); return true;
    case 0x7b0e1d: fn_007b0e1d(c); return true;
    case 0x7b0e21: fn_007b0e21(c); return true;
    case 0x7b0e25: fn_007b0e25(c); return true;
    case 0x7b0e2d: fn_007b0e2d(c); return true;
    case 0x7b0e34: fn_007b0e34(c); return true;
    case 0x7b0e3e: fn_007b0e3e(c); return true;
    case 0x7b0e50: fn_007b0e50(c); return true;
    case 0x7b0e5e: fn_007b0e5e(c); return true;
    case 0x7b0e62: fn_007b0e62(c); return true;
    case 0x7b0e67: fn_007b0e67(c); return true;
    case 0x7b0e70: fn_007b0e70(c); return true;
    case 0x7b0e80: fn_007b0e80(c); return true;
    case 0x7b0e8e: fn_007b0e8e(c); return true;
    case 0x7b0e92: fn_007b0e92(c); return true;
    case 0x7b0e97: fn_007b0e97(c); return true;
    case 0x7b0ea3: fn_007b0ea3(c); return true;
    case 0x7b0eb0: fn_007b0eb0(c); return true;
    case 0x7b0ebf: fn_007b0ebf(c); return true;
    case 0x7b0ec7: fn_007b0ec7(c); return true;
    case 0x7b0ed1: fn_007b0ed1(c); return true;
    case 0x7b0ed5: fn_007b0ed5(c); return true;
    case 0x7b0edd: fn_007b0edd(c); return true;
    case 0x7b0ee1: fn_007b0ee1(c); return true;
    case 0x7b0eeb: fn_007b0eeb(c); return true;
    case 0x7b0efb: fn_007b0efb(c); return true;
    case 0x7b0f05: fn_007b0f05(c); return true;
    case 0x7b0f0d: fn_007b0f0d(c); return true;
    case 0x7b0f17: fn_007b0f17(c); return true;
    case 0x7b0f1b: fn_007b0f1b(c); return true;
    case 0x7b0f23: fn_007b0f23(c); return true;
    case 0x7b0f30: fn_007b0f30(c); return true;
    case 0x7b0f38: fn_007b0f38(c); return true;
    case 0x7b0f3f: fn_007b0f3f(c); return true;
    case 0x7b0f45: fn_007b0f45(c); return true;
    case 0x7b0f48: fn_007b0f48(c); return true;
    case 0x7b0f50: fn_007b0f50(c); return true;
    case 0x7b0f80: fn_007b0f80(c); return true;
    case 0x7b0f96: fn_007b0f96(c); return true;
    case 0x7b0fa7: fn_007b0fa7(c); return true;
    case 0x7b0fb1: fn_007b0fb1(c); return true;
    case 0x7b0fbd: fn_007b0fbd(c); return true;
    case 0x7b0fc5: fn_007b0fc5(c); return true;
    case 0x7b0fcd: fn_007b0fcd(c); return true;
    case 0x7b0fd5: fn_007b0fd5(c); return true;
    case 0x7b0fdd: fn_007b0fdd(c); return true;
    case 0x7b0fe2: fn_007b0fe2(c); return true;
    case 0x7b0ff3: fn_007b0ff3(c); return true;
    case 0x7b1004: fn_007b1004(c); return true;
    case 0x7b100e: fn_007b100e(c); return true;
    case 0x7b1016: fn_007b1016(c); return true;
    case 0x7b101e: fn_007b101e(c); return true;
    case 0x7b1022: fn_007b1022(c); return true;
    case 0x7b1026: fn_007b1026(c); return true;
    case 0x7b102e: fn_007b102e(c); return true;
    case 0x7b1044: fn_007b1044(c); return true;
    case 0x7b104c: fn_007b104c(c); return true;
    case 0x7b1054: fn_007b1054(c); return true;
    case 0x7b1058: fn_007b1058(c); return true;
    case 0x7b105c: fn_007b105c(c); return true;
    case 0x7b1064: fn_007b1064(c); return true;
    case 0x7b106c: fn_007b106c(c); return true;
    case 0x7b1072: fn_007b1072(c); return true;
    case 0x7b1076: fn_007b1076(c); return true;
    case 0x7b107a: fn_007b107a(c); return true;
    case 0x7b1082: fn_007b1082(c); return true;
    case 0x7b108f: fn_007b108f(c); return true;
    case 0x7b1099: fn_007b1099(c); return true;
    case 0x7b10a6: fn_007b10a6(c); return true;
    case 0x7b10aa: fn_007b10aa(c); return true;
    case 0x7b10b0: fn_007b10b0(c); return true;
    case 0x7b10b4: fn_007b10b4(c); return true;
    case 0x7b10bc: fn_007b10bc(c); return true;
    case 0x7b10d0: fn_007b10d0(c); return true;
    case 0x7b10e2: fn_007b10e2(c); return true;
    case 0x7b10ea: fn_007b10ea(c); return true;
    case 0x7b10f0: fn_007b10f0(c); return true;
    case 0x7b10fb: fn_007b10fb(c); return true;
    case 0x7b1111: fn_007b1111(c); return true;
    case 0x7b111c: fn_007b111c(c); return true;
    case 0x7b1122: fn_007b1122(c); return true;
    case 0x7b112c: fn_007b112c(c); return true;
    case 0x7b1133: fn_007b1133(c); return true;
    case 0x7b1135: fn_007b1135(c); return true;
    case 0x7b1141: fn_007b1141(c); return true;
    case 0x7b1145: fn_007b1145(c); return true;
    case 0x7b1147: fn_007b1147(c); return true;
    case 0x7b114e: fn_007b114e(c); return true;
    case 0x7b1155: fn_007b1155(c); return true;
    case 0x7b1172: fn_007b1172(c); return true;
    case 0x7b1174: fn_007b1174(c); return true;
    case 0x7b1183: fn_007b1183(c); return true;
    case 0x7b1190: fn_007b1190(c); return true;
    case 0x7b1199: fn_007b1199(c); return true;
    case 0x7b119a: fn_007b119a(c); return true;
    case 0x7b11b0: fn_007b11b0(c); return true;
    case 0x7b11bf: fn_007b11bf(c); return true;
    case 0x7b11ca: fn_007b11ca(c); return true;
    case 0x7b11d1: fn_007b11d1(c); return true;
    case 0x7b1209: fn_007b1209(c); return true;
    case 0x7b1211: fn_007b1211(c); return true;
    case 0x7b1220: fn_007b1220(c); return true;
    case 0x7b1230: fn_007b1230(c); return true;
    case 0x7b1241: fn_007b1241(c); return true;
    case 0x7b124d: fn_007b124d(c); return true;
    case 0x7b125d: fn_007b125d(c); return true;
    case 0x7b1264: fn_007b1264(c); return true;
    case 0x7b126c: fn_007b126c(c); return true;
    case 0x7b128d: fn_007b128d(c); return true;
    case 0x7b12ad: fn_007b12ad(c); return true;
    case 0x7b12d6: fn_007b12d6(c); return true;
    case 0x7b12e8: fn_007b12e8(c); return true;
    case 0x7b12f2: fn_007b12f2(c); return true;
    case 0x7b1312: fn_007b1312(c); return true;
    case 0x7b131d: fn_007b131d(c); return true;
    case 0x7b1324: fn_007b1324(c); return true;
    case 0x7b132b: fn_007b132b(c); return true;
    case 0x7b1348: fn_007b1348(c); return true;
    case 0x7b134a: fn_007b134a(c); return true;
    case 0x7b135a: fn_007b135a(c); return true;
    case 0x7b1367: fn_007b1367(c); return true;
    case 0x7b1370: fn_007b1370(c); return true;
    case 0x7b1379: fn_007b1379(c); return true;
    case 0x7b1390: fn_007b1390(c); return true;
    case 0x7b13a3: fn_007b13a3(c); return true;
    case 0x7b13c2: fn_007b13c2(c); return true;
    case 0x7b13e9: fn_007b13e9(c); return true;
    case 0x7b140c: fn_007b140c(c); return true;
    case 0x7b1417: fn_007b1417(c); return true;
    case 0x7b142a: fn_007b142a(c); return true;
    case 0x7b1438: fn_007b1438(c); return true;
    case 0x7b1444: fn_007b1444(c); return true;
    case 0x7b1455: fn_007b1455(c); return true;
    case 0x7b1461: fn_007b1461(c); return true;
    case 0x7b146c: fn_007b146c(c); return true;
    case 0x7b1480: fn_007b1480(c); return true;
    case 0x7b148c: fn_007b148c(c); return true;
    case 0x7b1497: fn_007b1497(c); return true;
    case 0x7b14aa: fn_007b14aa(c); return true;
    case 0x7b14b8: fn_007b14b8(c); return true;
    case 0x7b14c5: fn_007b14c5(c); return true;
    default: return false;
    }
}
