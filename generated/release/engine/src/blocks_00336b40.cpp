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
__attribute__((noinline)) void fn_00736b40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00736b40 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00736b43 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736b45u; recomp_jump(c, 0x736b51u); return; }  /* 00736b45 JE 0x736b51 */
    c->eip = 0x736b45u; recomp_jump(c, 0x736b47u); return;
}
__attribute__((noinline)) void fn_00736b47(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x50u));  /* 00736b47 MOV EAX,dword ptr [EAX + 0x50] */
    {   /* 00736b4a ADD EAX,0xe0 */
        uint32_t a_ = c->r[0], b_ = 0xe0u;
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
    c->eip = 0x736b4fu; recomp_jump(c, 0x736b56u); return;  /* 00736b4f JMP 0x736b56 */
}
__attribute__((noinline)) void fn_00736b51(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb48740u;  /* 00736b51 MOV EAX,0xb48740 */
    c->eip = 0x736b51u; recomp_jump(c, 0x736b56u); return;
}
__attribute__((noinline)) void fn_00736b56(X86 *RECOMP_CTX c) {
    {   /* 00736b56 MOVAPS XMM3,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 00736b59 SUBPS XMM3,XMM2 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 00736b5c ANDPS XMM3,XMM1 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = d0_ & s0_;
        c->xmm[3][1] = d1_ & s1_;
        c->xmm[3][2] = d2_ & s2_;
        c->xmm[3][3] = d3_ & s3_;
    }
    {   /* 00736b5f CMPLTPS XMM0,XMM3 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        uint32_t mask0_ = sse_compare(a0_, b0_, 1u);
        c->xmm[0][0] = mask0_;
        uint32_t mask1_ = sse_compare(a1_, b1_, 1u);
        c->xmm[0][1] = mask1_;
        uint32_t mask2_ = sse_compare(a2_, b2_, 1u);
        c->xmm[0][2] = mask2_;
        uint32_t mask3_ = sse_compare(a3_, b3_, 1u);
        c->xmm[0][3] = mask3_;
    }
    c->r[1] = ((c->xmm[0][0] >> 31) << 0) | ((c->xmm[0][1] >> 31) << 1) | ((c->xmm[0][2] >> 31) << 2) | ((c->xmm[0][3] >> 31) << 3);  /* 00736b63 MOVMSKPS ECX,XMM0 */
    {   /* 00736b66 TEST CL,0x7 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x7u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x736b69u; recomp_jump(c, 0x736b8bu); return; }  /* 00736b69 JNE 0x736b8b */
    c->eip = 0x736b69u; recomp_jump(c, 0x736b6bu); return;
}
__attribute__((noinline)) void fn_00736b6b(X86 *RECOMP_CTX c) {
    {   /* 00736b6b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736b6du; recomp_jump(c, 0x736b8bu); return; }  /* 00736b6d JE 0x736b8b */
    c->eip = 0x736b6du; recomp_jump(c, 0x736b6fu); return;
}
__attribute__((noinline)) void fn_00736b6f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 00736b6f MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 00736b72 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736b74u; recomp_jump(c, 0x736b8bu); return; }  /* 00736b74 JE 0x736b8b */
    c->eip = 0x736b74u; recomp_jump(c, 0x736b76u); return;
}
__attribute__((noinline)) void fn_00736b76(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00736b76 MOV ECX,ESI */
    {   /* 00736b78 CALL 0x76f360 */
        c->r[4] -= 4; wr32(c->r[4], 0x736b7du);
        recomp_call(c, 0x76f360u);
    }
    c->eip = 0x736b78u; recomp_jump(c, 0x736b7du); return;
}
__attribute__((noinline)) void fn_00736b7d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00736b7d MOV ECX,EDI */
    {   /* 00736b7f CALL 0x73fd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x736b84u);
        recomp_call(c, 0x73fd20u);
    }
    c->eip = 0x736b7fu; recomp_jump(c, 0x736b84u); return;
}
__attribute__((noinline)) void fn_00736b84(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00736b84 MOV ECX,ESI */
    {   /* 00736b86 CALL 0x76f360 */
        c->r[4] -= 4; wr32(c->r[4], 0x736b8bu);
        recomp_call(c, 0x76f360u);
    }
    c->eip = 0x736b86u; recomp_jump(c, 0x736b8bu); return;
}
__attribute__((noinline)) void fn_00736b8b(X86 *RECOMP_CTX c) {
    {   /* 00736b8b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00736b8c MOV ECX,ESI */
    {   /* 00736b8e CALL 0x7367f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x736b93u);
        recomp_call(c, 0x7367f0u);
    }
    c->eip = 0x736b8eu; recomp_jump(c, 0x736b93u); return;
}
__attribute__((noinline)) void fn_00736b93(X86 *RECOMP_CTX c) {
    {   /* 00736b93 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736b95u; recomp_jump(c, 0x736bb1u); return; }  /* 00736b95 JE 0x736bb1 */
    c->eip = 0x736b95u; recomp_jump(c, 0x736b97u); return;
}
__attribute__((noinline)) void fn_00736b97(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 00736b97 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 00736b9a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736b9cu; recomp_jump(c, 0x736bb1u); return; }  /* 00736b9c JE 0x736bb1 */
    c->eip = 0x736b9cu; recomp_jump(c, 0x736b9eu); return;
}
__attribute__((noinline)) void fn_00736b9e(X86 *RECOMP_CTX c) {
    {   /* 00736b9e PUSH 0xb48880 */
        uint32_t v_ = 0xb48880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 00736ba3 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 00736ba7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736ba8 CALL 0x4785f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x736badu);
        recomp_call(c, 0x4785f0u);
    }
    c->eip = 0x736ba8u; recomp_jump(c, 0x736badu); return;
}
__attribute__((noinline)) void fn_00736bad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 00736bad MOV EAX,dword ptr [EAX] */
    c->eip = 0x736bafu; recomp_jump(c, 0x736bb3u); return;  /* 00736baf JMP 0x736bb3 */
}
__attribute__((noinline)) void fn_00736bb1(X86 *RECOMP_CTX c) {
    {   /* 00736bb1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x736bb1u; recomp_jump(c, 0x736bb3u); return;
}
__attribute__((noinline)) void fn_00736bb3(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 00736bb3 CDQ */
    c->r[6] = c->r[0];  /* 00736bb4 MOV ESI,EAX */
    {   /* 00736bb6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 00736bb8 MOV dword ptr [ESP + 0x1c],EDX */
    if (c->eflags_zf) { c->eip = 0x736bbcu; recomp_jump(c, 0x736bebu); return; }  /* 00736bbc JE 0x736beb */
    c->eip = 0x736bbcu; recomp_jump(c, 0x736bbeu); return;
}
__attribute__((noinline)) void fn_00736bbe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00736bbe MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00736bc0 MOV ECX,ESI */
    {   /* 00736bc2 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x736bc5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736bc2u; recomp_jump(c, 0x736bc5u); return;
}
__attribute__((noinline)) void fn_00736bc5(X86 *RECOMP_CTX c) {
    {   /* 00736bc5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736bc7u; recomp_jump(c, 0x736bdeu); return; }  /* 00736bc7 JE 0x736bde */
    c->eip = 0x736bc7u; recomp_jump(c, 0x736bc9u); return;
}
__attribute__((noinline)) void fn_00736bc9(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 00736bc9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x736bc9u; recomp_jump(c, 0x736bd0u); return;
}
__attribute__((noinline)) void fn_00736bd0(X86 *RECOMP_CTX c) {
    {   /* 00736bd0 CMP EAX,0xb48690 */
        uint32_t a_ = c->r[0], b_ = 0xb48690u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736bd5u; recomp_jump(c, 0x736bf8u); return; }  /* 00736bd5 JE 0x736bf8 */
    c->eip = 0x736bd5u; recomp_jump(c, 0x736bd7u); return;
}
__attribute__((noinline)) void fn_00736bd7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00736bd7 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 00736bda TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x736bdcu; recomp_jump(c, 0x736bd0u); return; }  /* 00736bdc JNE 0x736bd0 */
    c->eip = 0x736bdcu; recomp_jump(c, 0x736bdeu); return;
}
__attribute__((noinline)) void fn_00736bde(X86 *RECOMP_CTX c) {
    {   /* 00736bde XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x736bdeu; recomp_jump(c, 0x736be0u); return;
}
__attribute__((noinline)) void fn_00736be0(X86 *RECOMP_CTX c) {
    {   /* 00736be0 NEG AL */
        uint32_t b_ = (uint8_t)c->r[0], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00736be2 SBB EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00736be4 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736be6u; recomp_jump(c, 0x736bebu); return; }  /* 00736be6 JE 0x736beb */
    c->eip = 0x736be6u; recomp_jump(c, 0x736be8u); return;
}
__attribute__((noinline)) void fn_00736be8(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x20u), (uint32_t)(c->r[3]));  /* 00736be8 MOV dword ptr [EAX + 0x20],EBX */
    c->eip = 0x736be8u; recomp_jump(c, 0x736bebu); return;
}
__attribute__((noinline)) void fn_00736beb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 00736beb MOV AL,byte ptr [ESP + 0xf] */
    {   /* 00736bef POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00736bf0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00736bf1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 00736bf2 MOV ESP,EBP */
    {   /* 00736bf4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00736bf5 RET 0x4 */
}
__attribute__((noinline)) void fn_00736bf8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00736bf8 MOV AL,0x1 */
    c->eip = 0x736bfau; recomp_jump(c, 0x736be0u); return;  /* 00736bfa JMP 0x736be0 */
}
__attribute__((noinline)) void fn_00736c00(X86 *RECOMP_CTX c) {
    {   /* 00736c00 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736c02 PUSH 0x9894f8 */
        uint32_t v_ = 0x9894f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00736c07 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00736c0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00736c0e MOV dword ptr FS:[0x0],ESP */
    {   /* 00736c15 SUB ESP,0x1c */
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
    {   /* 00736c18 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736c19 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00736c1a MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x18u));  /* 00736c1c MOV EAX,dword ptr [EDI + 0x18] */
    {   /* 00736c1f XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = shr32_f(c, c->r[0], 0x2u);  /* 00736c21 SHR EAX,0x2 */
    {   /* 00736c24 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 00736c26 MOV dword ptr [ESP + 0x14],EDI */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[5]));  /* 00736c2a MOV dword ptr [ESP + 0x8],EBP */
    if (!c->eflags_zf) { c->eip = 0x736c2eu; recomp_jump(c, 0x736de1u); return; }  /* 00736c2e JNE 0x736de1 */
    c->eip = 0x736c2eu; recomp_jump(c, 0x736c34u); return;
}
__attribute__((noinline)) void fn_00736c34(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00736c34 MOV EDX,dword ptr [EDI] */
    {   /* 00736c36 CALL dword ptr [EDX + 0x58] */
        uint32_t t_ = rd32((c->r[2] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x736c39u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736c36u; recomp_jump(c, 0x736c39u); return;
}
__attribute__((noinline)) void fn_00736c39(X86 *RECOMP_CTX c) {
    {   /* 00736c39 CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x736c3bu; recomp_jump(c, 0x736c49u); return; }  /* 00736c3b JE 0x736c49 */
    c->eip = 0x736c3bu; recomp_jump(c, 0x736c3du); return;
}
__attribute__((noinline)) void fn_00736c3d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x2b0u));  /* 00736c3d MOV EAX,dword ptr [EAX + 0x2b0] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00736c43 MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x736c47u; recomp_jump(c, 0x736c4du); return;  /* 00736c47 JMP 0x736c4d */
}
__attribute__((noinline)) void fn_00736c49(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 00736c49 MOV dword ptr [ESP + 0x10],EBP */
    c->eip = 0x736c49u; recomp_jump(c, 0x736c4du); return;
}
__attribute__((noinline)) void fn_00736c4d(X86 *RECOMP_CTX c) {
    {   /* 00736c4d CMP dword ptr [ESP + 0x10],EBP */
        uint32_t ad_ = (c->r[4] + 0x10u);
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
    if (c->eflags_zf) { c->eip = 0x736c51u; recomp_jump(c, 0x736de1u); return; }  /* 00736c51 JE 0x736de1 */
    c->eip = 0x736c51u; recomp_jump(c, 0x736c57u); return;
}
__attribute__((noinline)) void fn_00736c57(X86 *RECOMP_CTX c) {
    {   /* 00736c57 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736c58 ADD EDI,0x10 */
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
    {   /* 00736c5b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 00736c5c MOV dword ptr [ESP + 0x14],EDI */
    c->eip = 0x736c60u; recomp_jump(c, 0x736c66u); return;  /* 00736c60 JMP 0x736c66 */
}
__attribute__((noinline)) void fn_00736c62(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 00736c62 MOV EDI,dword ptr [ESP + 0x14] */
    c->eip = 0x736c62u; recomp_jump(c, 0x736c66u); return;
}
__attribute__((noinline)) void fn_00736c66(X86 *RECOMP_CTX c) {
    {   /* 00736c66 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x736c68u; recomp_jump(c, 0x736c8bu); return; }  /* 00736c68 JE 0x736c8b */
    c->eip = 0x736c68u; recomp_jump(c, 0x736c6au); return;
}
__attribute__((noinline)) void fn_00736c6a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x24u);  /* 00736c6a LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 00736c6e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00736c6f MOV ECX,EDI */
    {   /* 00736c71 CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x736c76u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x736c71u; recomp_jump(c, 0x736c76u); return;
}
__attribute__((noinline)) void fn_00736c76(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00736c76 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32(c->r[0]);  /* 00736c7a MOV ECX,dword ptr [EAX] */
    {   /* 00736c7c OR EDX,0x1 */
        uint32_t r_ = (c->r[2] | 0x1u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00736c7f CMP ECX,EBP */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 00736c81 MOV dword ptr [ESP + 0x10],EDX */
    if (c->eflags_zf) { c->eip = 0x736c85u; recomp_jump(c, 0x736c8bu); return; }  /* 00736c85 JE 0x736c8b */
    c->eip = 0x736c85u; recomp_jump(c, 0x736c87u); return;
}
__attribute__((noinline)) void fn_00736c87(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00736c87 MOV BL,0x1 */
    c->eip = 0x736c89u; recomp_jump(c, 0x736c8du); return;  /* 00736c89 JMP 0x736c8d */
}
__attribute__((noinline)) void fn_00736c8b(X86 *RECOMP_CTX c) {
    {   /* 00736c8b XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x736c8bu; recomp_jump(c, 0x736c8du); return;
}
__attribute__((noinline)) void fn_00736c8d(X86 *RECOMP_CTX c) {
    {   /* 00736c8d TEST byte ptr [ESP + 0x10],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x10u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736c92u; recomp_jump(c, 0x736cc1u); return; }  /* 00736c92 JE 0x736cc1 */
    c->eip = 0x736c92u; recomp_jump(c, 0x736c94u); return;
}
__attribute__((noinline)) void fn_00736c94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00736c94 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 00736c98 MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 00736c9c AND ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] & 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00736c9f CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00736ca1 MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x736ca5u; recomp_jump(c, 0x736cc1u); return; }  /* 00736ca5 JE 0x736cc1 */
    c->eip = 0x736ca5u; recomp_jump(c, 0x736ca7u); return;
}
__attribute__((noinline)) void fn_00736ca7(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 00736ca7 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 00736caa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736cab CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x736cb1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736cabu; recomp_jump(c, 0x736cb1u); return;
}
__attribute__((noinline)) void fn_00736cb1(X86 *RECOMP_CTX c) {
    {   /* 00736cb1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x736cb3u; recomp_jump(c, 0x736cc1u); return; }  /* 00736cb3 JNE 0x736cc1 */
    c->eip = 0x736cb3u; recomp_jump(c, 0x736cb5u); return;
}
__attribute__((noinline)) void fn_00736cb5(X86 *RECOMP_CTX c) {
    {   /* 00736cb5 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736cb7u; recomp_jump(c, 0x736cc1u); return; }  /* 00736cb7 JE 0x736cc1 */
    c->eip = 0x736cb7u; recomp_jump(c, 0x736cb9u); return;
}
__attribute__((noinline)) void fn_00736cb9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00736cb9 MOV EAX,dword ptr [ESI] */
    {   /* 00736cbb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00736cbd MOV ECX,ESI */
    {   /* 00736cbf CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x736cc1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736cbfu; recomp_jump(c, 0x736cc1u); return;
}
__attribute__((noinline)) void fn_00736cc1(X86 *RECOMP_CTX c) {
    {   /* 00736cc1 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736cc3u; recomp_jump(c, 0x736dd2u); return; }  /* 00736cc3 JE 0x736dd2 */
    c->eip = 0x736cc3u; recomp_jump(c, 0x736cc9u); return;
}
__attribute__((noinline)) void fn_00736cc9(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x28u);  /* 00736cc9 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 00736ccd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00736cce MOV ECX,EDI */
    {   /* 00736cd0 CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x736cd5u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x736cd0u; recomp_jump(c, 0x736cd5u); return;
}
__attribute__((noinline)) void fn_00736cd5(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 00736cd5 MOV ESI,dword ptr [EAX] */
    {   /* 00736cd7 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[5]));  /* 00736cd9 MOV dword ptr [ESP + 0x34],EBP */
    if (!c->eflags_zf) { c->eip = 0x736cddu; recomp_jump(c, 0x736ce3u); return; }  /* 00736cdd JNE 0x736ce3 */
    c->eip = 0x736cddu; recomp_jump(c, 0x736cdfu); return;
}
__attribute__((noinline)) void fn_00736cdf(X86 *RECOMP_CTX c) {
    {   /* 00736cdf XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x736ce1u; recomp_jump(c, 0x736d08u); return;  /* 00736ce1 JMP 0x736d08 */
}
__attribute__((noinline)) void fn_00736ce3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00736ce3 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00736ce5 MOV ECX,ESI */
    {   /* 00736ce7 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x736ceau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736ce7u; recomp_jump(c, 0x736ceau); return;
}
__attribute__((noinline)) void fn_00736cea(X86 *RECOMP_CTX c) {
    {   /* 00736cea CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x736cecu; recomp_jump(c, 0x736cfeu); return; }  /* 00736cec JE 0x736cfe */
    c->eip = 0x736cecu; recomp_jump(c, 0x736ceeu); return;
}
__attribute__((noinline)) void fn_00736cee(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 00736cee MOV EDI,EDI */
    c->eip = 0x736ceeu; recomp_jump(c, 0x736cf0u); return;
}
__attribute__((noinline)) void fn_00736cf0(X86 *RECOMP_CTX c) {
    {   /* 00736cf0 CMP EAX,0xb492c8 */
        uint32_t a_ = c->r[0], b_ = 0xb492c8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736cf5u; recomp_jump(c, 0x736d64u); return; }  /* 00736cf5 JE 0x736d64 */
    c->eip = 0x736cf5u; recomp_jump(c, 0x736cf7u); return;
}
__attribute__((noinline)) void fn_00736cf7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00736cf7 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 00736cfa CMP EAX,EBP */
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
    if (!c->eflags_zf) { c->eip = 0x736cfcu; recomp_jump(c, 0x736cf0u); return; }  /* 00736cfc JNE 0x736cf0 */
    c->eip = 0x736cfcu; recomp_jump(c, 0x736cfeu); return;
}
__attribute__((noinline)) void fn_00736cfe(X86 *RECOMP_CTX c) {
    {   /* 00736cfe XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x736cfeu; recomp_jump(c, 0x736d00u); return;
}
__attribute__((noinline)) void fn_00736d00(X86 *RECOMP_CTX c) {
    {   /* 00736d00 NEG AL */
        uint32_t b_ = (uint8_t)c->r[0], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00736d02 SBB EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00736d04 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 00736d06 MOV EDI,EAX */
    c->eip = 0x736d06u; recomp_jump(c, 0x736d08u); return;
}
__attribute__((noinline)) void fn_00736d08(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x28u));  /* 00736d08 MOV ESI,dword ptr [ESP + 0x28] */
    {   /* 00736d0c CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 00736d0e MOV dword ptr [ESP + 0x34],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x736d16u; recomp_jump(c, 0x736d32u); return; }  /* 00736d16 JE 0x736d32 */
    c->eip = 0x736d16u; recomp_jump(c, 0x736d18u); return;
}
__attribute__((noinline)) void fn_00736d18(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00736d18 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00736d1b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736d1c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x736d22u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736d1cu; recomp_jump(c, 0x736d22u); return;
}
__attribute__((noinline)) void fn_00736d22(X86 *RECOMP_CTX c) {
    {   /* 00736d22 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x736d24u; recomp_jump(c, 0x736d32u); return; }  /* 00736d24 JNE 0x736d32 */
    c->eip = 0x736d24u; recomp_jump(c, 0x736d26u); return;
}
__attribute__((noinline)) void fn_00736d26(X86 *RECOMP_CTX c) {
    {   /* 00736d26 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736d28u; recomp_jump(c, 0x736d32u); return; }  /* 00736d28 JE 0x736d32 */
    c->eip = 0x736d28u; recomp_jump(c, 0x736d2au); return;
}
__attribute__((noinline)) void fn_00736d2a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00736d2a MOV EDX,dword ptr [ESI] */
    {   /* 00736d2c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00736d2e MOV ECX,ESI */
    {   /* 00736d30 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x736d32u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736d30u; recomp_jump(c, 0x736d32u); return;
}
__attribute__((noinline)) void fn_00736d32(X86 *RECOMP_CTX c) {
    {   /* 00736d32 CMP EDI,EBP */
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
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00736d34 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00736d38 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 00736d3b MOV dword ptr [ESP + 0x14],ECX */
    if (c->eflags_zf) { c->eip = 0x736d3fu; recomp_jump(c, 0x736c62u); return; }  /* 00736d3f JE 0x736c62 */
    c->eip = 0x736d3fu; recomp_jump(c, 0x736d45u); return;
}
__attribute__((noinline)) void fn_00736d45(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00736d45 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 00736d49 MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 00736d4c CMP EAX,EBP */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 00736d4e MOV dword ptr [ESP + 0x20],0x3f800000 */
    if (c->eflags_zf) { c->eip = 0x736d56u; recomp_jump(c, 0x736d68u); return; }  /* 00736d56 JE 0x736d68 */
    c->eip = 0x736d56u; recomp_jump(c, 0x736d58u); return;
}
__attribute__((noinline)) void fn_00736d58(X86 *RECOMP_CTX c) {
    {   /* 00736d58 ADD EAX,0x14 */
        uint32_t a_ = c->r[0], b_ = 0x14u;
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
    {   /* 00736d5b CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x736d5du; recomp_jump(c, 0x736d68u); return; }  /* 00736d5d JE 0x736d68 */
    c->eip = 0x736d5du; recomp_jump(c, 0x736d5fu); return;
}
__attribute__((noinline)) void fn_00736d5f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 00736d5f MOV EAX,dword ptr [EAX + 0x1c] */
    c->eip = 0x736d62u; recomp_jump(c, 0x736d6au); return;  /* 00736d62 JMP 0x736d6a */
}
__attribute__((noinline)) void fn_00736d64(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00736d64 MOV AL,0x1 */
    c->eip = 0x736d66u; recomp_jump(c, 0x736d00u); return;  /* 00736d66 JMP 0x736d00 */
}
__attribute__((noinline)) void fn_00736d68(X86 *RECOMP_CTX c) {
    {   /* 00736d68 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x736d68u; recomp_jump(c, 0x736d6au); return;
}
__attribute__((noinline)) void fn_00736d6a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00736d6a MOV ECX,EAX */
    {   /* 00736d6c AND CL,0x3f */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x3fu) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00736d6f CMP CL,0x8 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x736d72u; recomp_jump(c, 0x736d98u); return; }  /* 00736d72 JNE 0x736d98 */
    c->eip = 0x736d72u; recomp_jump(c, 0x736d74u); return;
}
__attribute__((noinline)) void fn_00736d74(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0x8u);  /* 00736d74 SHR EAX,0x8 */
    {   /* 00736d77 AND EAX,0x1f */
        uint32_t r_ = (c->r[0] & 0x1fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00736d7a ADD EAX,-0x11 */
        uint32_t a_ = c->r[0], b_ = 0xffffffefu;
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
    {   /* 00736d7d CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x736d80u; recomp_jump(c, 0x736d98u); return; }  /* 00736d80 JA 0x736d98 */
    c->eip = 0x736d80u; recomp_jump(c, 0x736d82u); return;
}
__attribute__((noinline)) void fn_00736d82(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[0] + 0x736dfcu)));  /* 00736d82 MOVZX EDX,byte ptr [EAX + 0x736dfc] */
    {   /* 00736d89 JMP dword ptr [EDX*0x4 + 0x736df4] */
        uint32_t t_ = rd32((c->r[2] * 4u + 0x736df4u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_00736d90(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3e99999au));  /* 00736d90 MOV dword ptr [ESP + 0x20],0x3e99999a */
    c->eip = 0x736d90u; recomp_jump(c, 0x736d98u); return;
}
__attribute__((noinline)) void fn_00736d98(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00736d98 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00736d9c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736d9d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736d9e CALL 0x793760 */
        c->r[4] -= 4; wr32(c->r[4], 0x736da3u);
        recomp_call(c, 0x793760u);
    }
    c->eip = 0x736d9eu; recomp_jump(c, 0x736da3u); return;
}
__attribute__((noinline)) void fn_00736da3(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00736da3 MOV ESI,EAX */
    {   /* 00736da5 ADD ESP,0x8 */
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
    {   /* 00736da8 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736daau; recomp_jump(c, 0x736c62u); return; }  /* 00736daa JE 0x736c62 */
    c->eip = 0x736daau; recomp_jump(c, 0x736db0u); return;
}
__attribute__((noinline)) void fn_00736db0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00736db0 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 00736db4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736db5 CALL 0x736700 */
        c->r[4] -= 4; wr32(c->r[4], 0x736dbau);
        recomp_call(c, 0x736700u);
    }
    c->eip = 0x736db5u; recomp_jump(c, 0x736dbau); return;
}
__attribute__((noinline)) void fn_00736dba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00736dba MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 00736dbc MOV ECX,EDI */
    {   /* 00736dbe CALL dword ptr [EDX + 0x60] */
        uint32_t t_ = rd32((c->r[2] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x736dc1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736dbeu; recomp_jump(c, 0x736dc1u); return;
}
__attribute__((noinline)) void fn_00736dc1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00736dc1 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[6]);  /* 00736dc5 MOV EAX,dword ptr [ESI] */
    {   /* 00736dc7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00736dc8 MOV ECX,ESI */
    {   /* 00736dca CALL dword ptr [EAX + 0x5c] */
        uint32_t t_ = rd32((c->r[0] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x736dcdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736dcau; recomp_jump(c, 0x736dcdu); return;
}
__attribute__((noinline)) void fn_00736dcd(X86 *RECOMP_CTX c) {
    c->eip = 0x736dcdu; recomp_jump(c, 0x736c62u); return;  /* 00736dcd JMP 0x736c62 */
}
__attribute__((noinline)) void fn_00736dd2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00736dd2 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[0] + 0x18u));  /* 00736dd6 MOV ECX,dword ptr [EAX + 0x18] */
    {   /* 00736dd9 OR ECX,0x4 */
        uint32_t r_ = (c->r[1] | 0x4u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00736ddc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[0] + 0x18u), (uint32_t)(c->r[1]));  /* 00736ddd MOV dword ptr [EAX + 0x18],ECX */
    {   /* 00736de0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x736de0u; recomp_jump(c, 0x736de1u); return;
}
__attribute__((noinline)) void fn_00736de1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00736de1 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 00736de5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00736de6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00736de7 MOV dword ptr FS:[0x0],ECX */
    {   /* 00736dee ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00736df1 RET */
}
__attribute__((noinline)) void fn_00736e10(X86 *RECOMP_CTX c) {
    {   /* 00736e10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736e11 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00736e12 MOV EDI,ECX */
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 00736e14 MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 00736e17 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736e19u; recomp_jump(c, 0x736e3au); return; }  /* 00736e19 JE 0x736e3a */
    c->eip = 0x736e19u; recomp_jump(c, 0x736e1bu); return;
}
__attribute__((noinline)) void fn_00736e1b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00736e1b MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 00736e1e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 00736e1f MOV dword ptr [EDI + 0x4],EAX */
    {   /* 00736e22 CALL 0x6fd120 */
        c->r[4] -= 4; wr32(c->r[4], 0x736e27u);
        recomp_call(c, 0x6fd120u);
    }
    c->eip = 0x736e22u; recomp_jump(c, 0x736e27u); return;
}
__attribute__((noinline)) void fn_00736e27(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00736e27 MOV ECX,ESI */
    {   /* 00736e29 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x736e2eu);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x736e29u; recomp_jump(c, 0x736e2eu); return;
}
__attribute__((noinline)) void fn_00736e2e(X86 *RECOMP_CTX c) {
    {   /* 00736e2e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736e2f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x736e34u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x736e2fu; recomp_jump(c, 0x736e34u); return;
}
__attribute__((noinline)) void fn_00736e34(X86 *RECOMP_CTX c) {
    {   /* 00736e34 ADD ESP,0x4 */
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
    {   /* 00736e37 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00736e38 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00736e39 RET */
}
__attribute__((noinline)) void fn_00736e3a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 00736e3a MOV ESI,dword ptr [EDI] */
    {   /* 00736e3c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736e3eu; recomp_jump(c, 0x736e60u); return; }  /* 00736e3e JE 0x736e60 */
    c->eip = 0x736e3eu; recomp_jump(c, 0x736e40u); return;
}
__attribute__((noinline)) void fn_00736e40(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 00736e40 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 00736e43 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736e44 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x736e4au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736e44u; recomp_jump(c, 0x736e4au); return;
}
__attribute__((noinline)) void fn_00736e4a(X86 *RECOMP_CTX c) {
    {   /* 00736e4a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x736e4cu; recomp_jump(c, 0x736e5au); return; }  /* 00736e4c JNE 0x736e5a */
    c->eip = 0x736e4cu; recomp_jump(c, 0x736e4eu); return;
}
__attribute__((noinline)) void fn_00736e4e(X86 *RECOMP_CTX c) {
    {   /* 00736e4e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736e50u; recomp_jump(c, 0x736e5au); return; }  /* 00736e50 JE 0x736e5a */
    c->eip = 0x736e50u; recomp_jump(c, 0x736e52u); return;
}
__attribute__((noinline)) void fn_00736e52(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00736e52 MOV EDX,dword ptr [ESI] */
    {   /* 00736e54 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00736e56 MOV ECX,ESI */
    {   /* 00736e58 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x736e5au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736e58u; recomp_jump(c, 0x736e5au); return;
}
__attribute__((noinline)) void fn_00736e5a(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x0u));  /* 00736e5a MOV dword ptr [EDI],0x0 */
    c->eip = 0x736e5au; recomp_jump(c, 0x736e60u); return;
}
__attribute__((noinline)) void fn_00736e60(X86 *RECOMP_CTX c) {
    {   /* 00736e60 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00736e61 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00736e62 RET */
}
__attribute__((noinline)) void fn_00736e70(X86 *RECOMP_CTX c) {
    {   /* 00736e70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736e71 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00736e72 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 00736e74 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 00736e77 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736e79u; recomp_jump(c, 0x736ea4u); return; }  /* 00736e79 JE 0x736ea4 */
    c->eip = 0x736e79u; recomp_jump(c, 0x736e7bu); return;
}
__attribute__((noinline)) void fn_00736e7b(X86 *RECOMP_CTX c) {
    {   /* 00736e7b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[4] = c->r[4];  /* 00736e7c LEA ESP,dword ptr [ESP] */
    c->eip = 0x736e7cu; recomp_jump(c, 0x736e80u); return;
}
__attribute__((noinline)) void fn_00736e80(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 00736e80 MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 00736e83 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 00736e85 MOV EBX,dword ptr [ESI + 0x4] */
    if (c->eflags_zf) { c->eip = 0x736e88u; recomp_jump(c, 0x736e9au); return; }  /* 00736e88 JE 0x736e9a */
    c->eip = 0x736e88u; recomp_jump(c, 0x736e8au); return;
}
__attribute__((noinline)) void fn_00736e8a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00736e8a MOV ECX,ESI */
    {   /* 00736e8c CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x736e91u);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x736e8cu; recomp_jump(c, 0x736e91u); return;
}
__attribute__((noinline)) void fn_00736e91(X86 *RECOMP_CTX c) {
    {   /* 00736e91 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736e92 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x736e97u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x736e92u; recomp_jump(c, 0x736e97u); return;
}
__attribute__((noinline)) void fn_00736e97(X86 *RECOMP_CTX c) {
    {   /* 00736e97 ADD ESP,0x4 */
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
    c->eip = 0x736e97u; recomp_jump(c, 0x736e9au); return;
}
__attribute__((noinline)) void fn_00736e9a(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 00736e9a MOV EAX,EBX */
    {   /* 00736e9c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[3]));  /* 00736e9e MOV dword ptr [EDI + 0x4],EBX */
    if (!c->eflags_zf) { c->eip = 0x736ea1u; recomp_jump(c, 0x736e80u); return; }  /* 00736ea1 JNE 0x736e80 */
    c->eip = 0x736ea1u; recomp_jump(c, 0x736ea3u); return;
}
__attribute__((noinline)) void fn_00736ea3(X86 *RECOMP_CTX c) {
    {   /* 00736ea3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x736ea3u; recomp_jump(c, 0x736ea4u); return;
}
__attribute__((noinline)) void fn_00736ea4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 00736ea4 MOV ESI,dword ptr [EDI] */
    {   /* 00736ea6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736ea8u; recomp_jump(c, 0x736ecau); return; }  /* 00736ea8 JE 0x736eca */
    c->eip = 0x736ea8u; recomp_jump(c, 0x736eaau); return;
}
__attribute__((noinline)) void fn_00736eaa(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00736eaa LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00736ead PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736eae CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x736eb4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736eaeu; recomp_jump(c, 0x736eb4u); return;
}
__attribute__((noinline)) void fn_00736eb4(X86 *RECOMP_CTX c) {
    {   /* 00736eb4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x736eb6u; recomp_jump(c, 0x736ec4u); return; }  /* 00736eb6 JNE 0x736ec4 */
    c->eip = 0x736eb6u; recomp_jump(c, 0x736eb8u); return;
}
__attribute__((noinline)) void fn_00736eb8(X86 *RECOMP_CTX c) {
    {   /* 00736eb8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736ebau; recomp_jump(c, 0x736ec4u); return; }  /* 00736eba JE 0x736ec4 */
    c->eip = 0x736ebau; recomp_jump(c, 0x736ebcu); return;
}
__attribute__((noinline)) void fn_00736ebc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00736ebc MOV EDX,dword ptr [ESI] */
    {   /* 00736ebe PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00736ec0 MOV ECX,ESI */
    {   /* 00736ec2 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x736ec4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736ec2u; recomp_jump(c, 0x736ec4u); return;
}
__attribute__((noinline)) void fn_00736ec4(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x0u));  /* 00736ec4 MOV dword ptr [EDI],0x0 */
    c->eip = 0x736ec4u; recomp_jump(c, 0x736ecau); return;
}
__attribute__((noinline)) void fn_00736eca(X86 *RECOMP_CTX c) {
    {   /* 00736eca POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00736ecb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00736ecc RET */
}
__attribute__((noinline)) void fn_00736ed0(X86 *RECOMP_CTX c) {
    {   /* 00736ed0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736ed2 PUSH 0x9894f8 */
        uint32_t v_ = 0x9894f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00736ed7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00736edd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00736ede MOV dword ptr FS:[0x0],ESP */
    {   /* 00736ee5 SUB ESP,0x10 */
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
    {   /* 00736ee8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736ee9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736eea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00736eeb MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 00736eed MOV EAX,dword ptr [ESI] */
    {   /* 00736eef PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x13u);  /* 00736ef0 LEA ECX,dword ptr [ESP + 0x13] */
    {   /* 00736ef4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00736ef5 MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 00736ef7 MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 00736eff CALL dword ptr [EAX + 0x74] */
        uint32_t t_ = rd32((c->r[0] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x736f02u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736effu; recomp_jump(c, 0x736f02u); return;
}
__attribute__((noinline)) void fn_00736f02(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 00736f02 MOV EDI,dword ptr [ESP + 0x34] */
    c->r[1] = c->r[0];  /* 00736f06 MOV ECX,EAX */
    {   /* 00736f08 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736f0au; recomp_jump(c, 0x736f2eu); return; }  /* 00736f0a JE 0x736f2e */
    c->eip = 0x736f0au; recomp_jump(c, 0x736f0cu); return;
}
__attribute__((noinline)) void fn_00736f0c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x10u));  /* 00736f0c MOV EDX,dword ptr [EDI + 0x10] */
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 00736f0f FLD float ptr [0x9eb4e0] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 00736f15 MOV dword ptr [ESP + 0x18],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00736f19 FLD float ptr [ESP + 0x18] */
    {   /* 00736f1d FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00736f1f FNSTSW AX */
    {   /* 00736f21 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x736f24u; recomp_jump(c, 0x736f2eu); return; }  /* 00736f24 JNP 0x736f2e */
    c->eip = 0x736f24u; recomp_jump(c, 0x736f26u); return;
}
__attribute__((noinline)) void fn_00736f26(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 00736f26 MOV EAX,EDX */
    {   /* 00736f28 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736f29 CALL 0x734e90 */
        c->r[4] -= 4; wr32(c->r[4], 0x736f2eu);
        recomp_call(c, 0x734e90u);
    }
    c->eip = 0x736f29u; recomp_jump(c, 0x736f2eu); return;
}
__attribute__((noinline)) void fn_00736f2e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x30u));  /* 00736f2e MOV EBX,dword ptr [ESP + 0x30] */
    {   /* 00736f32 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736f33 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00736f34 MOV ECX,ESI */
    {   /* 00736f36 CALL 0x72e000 */
        c->r[4] -= 4; wr32(c->r[4], 0x736f3bu);
        recomp_call(c, 0x72e000u);
    }
    c->eip = 0x736f36u; recomp_jump(c, 0x736f3bu); return;
}
__attribute__((noinline)) void fn_00736f3b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 00736f3b MOV EAX,dword ptr [ESI + 0x18] */
    c->r[1] = rd32((c->r[3] + 0x18u));  /* 00736f3e MOV ECX,dword ptr [EBX + 0x18] */
    {   /* 00736f41 OR ECX,EAX */
        uint32_t r_ = (c->r[1] | c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00736f43 AND ECX,0xffffffc7 */
        uint32_t r_ = (c->r[1] & 0xffffffc7u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = (c->r[6] + 0x10u);  /* 00736f46 LEA EBP,dword ptr [ESI + 0x10] */
    wr32((c->r[3] + 0x18u), (uint32_t)(c->r[1]));  /* 00736f49 MOV dword ptr [EBX + 0x18],ECX */
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 00736f4c MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 00736f4f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736f51u; recomp_jump(c, 0x736f5fu); return; }  /* 00736f51 JE 0x736f5f */
    c->eip = 0x736f51u; recomp_jump(c, 0x736f53u); return;
}
__attribute__((noinline)) void fn_00736f53(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x14u);  /* 00736f53 LEA EAX,dword ptr [ESI + 0x14] */
    {   /* 00736f56 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736f58u; recomp_jump(c, 0x736f5fu); return; }  /* 00736f58 JE 0x736f5f */
    c->eip = 0x736f58u; recomp_jump(c, 0x736f5au); return;
}
__attribute__((noinline)) void fn_00736f5a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 00736f5a MOV EAX,dword ptr [EAX + 0x1c] */
    c->eip = 0x736f5du; recomp_jump(c, 0x736f61u); return;  /* 00736f5d JMP 0x736f61 */
}
__attribute__((noinline)) void fn_00736f5f(X86 *RECOMP_CTX c) {
    {   /* 00736f5f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x736f5fu; recomp_jump(c, 0x736f61u); return;
}
__attribute__((noinline)) void fn_00736f61(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0xdu);  /* 00736f61 SHR EAX,0xd */
    {   /* 00736f64 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x736f66u; recomp_jump(c, 0x736f71u); return; }  /* 00736f66 JNE 0x736f71 */
    c->eip = 0x736f66u; recomp_jump(c, 0x736f68u); return;
}
__attribute__((noinline)) void fn_00736f68(X86 *RECOMP_CTX c) {
    {   /* 00736f68 CMP dword ptr [EDI + 0x10],0x3f800000 */
        uint32_t ad_ = (c->r[7] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = 0x3f800000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736f6fu; recomp_jump(c, 0x736fa1u); return; }  /* 00736f6f JE 0x736fa1 */
    c->eip = 0x736f6fu; recomp_jump(c, 0x736f71u); return;
}
__attribute__((noinline)) void fn_00736f71(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 00736f71 MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 00736f74 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736f76u; recomp_jump(c, 0x736f84u); return; }  /* 00736f76 JE 0x736f84 */
    c->eip = 0x736f76u; recomp_jump(c, 0x736f78u); return;
}
__attribute__((noinline)) void fn_00736f78(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0x14u);  /* 00736f78 LEA EAX,dword ptr [ECX + 0x14] */
    {   /* 00736f7b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736f7du; recomp_jump(c, 0x736f84u); return; }  /* 00736f7d JE 0x736f84 */
    c->eip = 0x736f7du; recomp_jump(c, 0x736f7fu); return;
}
__attribute__((noinline)) void fn_00736f7f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 00736f7f MOV EAX,dword ptr [EAX + 0x1c] */
    c->eip = 0x736f82u; recomp_jump(c, 0x736f86u); return;  /* 00736f82 JMP 0x736f86 */
}
__attribute__((noinline)) void fn_00736f84(X86 *RECOMP_CTX c) {
    {   /* 00736f84 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x736f84u; recomp_jump(c, 0x736f86u); return;
}
__attribute__((noinline)) void fn_00736f86(X86 *RECOMP_CTX c) {
    {   /* 00736f86 OR EAX,0x2000 */
        uint32_t r_ = (c->r[0] | 0x2000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00736f8b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736f8du; recomp_jump(c, 0x736f97u); return; }  /* 00736f8d JE 0x736f97 */
    c->eip = 0x736f8du; recomp_jump(c, 0x736f8fu); return;
}
__attribute__((noinline)) void fn_00736f8f(X86 *RECOMP_CTX c) {
    {   /* 00736f8f ADD ECX,0x14 */
        uint32_t a_ = c->r[1], b_ = 0x14u;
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
    if (c->eflags_zf) { c->eip = 0x736f92u; recomp_jump(c, 0x736f97u); return; }  /* 00736f92 JE 0x736f97 */
    c->eip = 0x736f92u; recomp_jump(c, 0x736f94u); return;
}
__attribute__((noinline)) void fn_00736f94(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 00736f94 MOV dword ptr [ECX + 0x1c],EAX */
    c->eip = 0x736f94u; recomp_jump(c, 0x736f97u); return;
}
__attribute__((noinline)) void fn_00736f97(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 00736f97 MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 00736f99 MOV ECX,EBX */
    {   /* 00736f9b CALL dword ptr [EDX + 0x80] */
        uint32_t t_ = rd32((c->r[2] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x736fa1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736f9bu; recomp_jump(c, 0x736fa1u); return;
}
__attribute__((noinline)) void fn_00736fa1(X86 *RECOMP_CTX c) {
    {   /* 00736fa1 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736fa3u; recomp_jump(c, 0x736fc6u); return; }  /* 00736fa3 JE 0x736fc6 */
    c->eip = 0x736fa3u; recomp_jump(c, 0x736fa5u); return;
}
__attribute__((noinline)) void fn_00736fa5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 00736fa5 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 00736fa9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00736faa MOV ECX,EBP */
    {   /* 00736fac CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x736fb1u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x736facu; recomp_jump(c, 0x736fb1u); return;
}
__attribute__((noinline)) void fn_00736fb1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 00736fb1 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32(c->r[0]);  /* 00736fb5 MOV ECX,dword ptr [EAX] */
    {   /* 00736fb7 OR EDX,0x1 */
        uint32_t r_ = (c->r[2] | 0x1u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00736fba TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 00736fbc MOV dword ptr [ESP + 0x14],EDX */
    if (c->eflags_zf) { c->eip = 0x736fc0u; recomp_jump(c, 0x736fc6u); return; }  /* 00736fc0 JE 0x736fc6 */
    c->eip = 0x736fc0u; recomp_jump(c, 0x736fc2u); return;
}
__attribute__((noinline)) void fn_00736fc2(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00736fc2 MOV BL,0x1 */
    c->eip = 0x736fc4u; recomp_jump(c, 0x736fc8u); return;  /* 00736fc4 JMP 0x736fc8 */
}
__attribute__((noinline)) void fn_00736fc6(X86 *RECOMP_CTX c) {
    {   /* 00736fc6 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x736fc6u; recomp_jump(c, 0x736fc8u); return;
}
__attribute__((noinline)) void fn_00736fc8(X86 *RECOMP_CTX c) {
    {   /* 00736fc8 TEST byte ptr [ESP + 0x14],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x14u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736fcdu; recomp_jump(c, 0x736ffcu); return; }  /* 00736fcd JE 0x736ffc */
    c->eip = 0x736fcdu; recomp_jump(c, 0x736fcfu); return;
}
__attribute__((noinline)) void fn_00736fcf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00736fcf MOV ECX,dword ptr [ESP + 0x14] */
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 00736fd3 MOV ESI,dword ptr [ESP + 0x18] */
    {   /* 00736fd7 AND ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] & 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00736fda TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 00736fdc MOV dword ptr [ESP + 0x14],ECX */
    if (c->eflags_zf) { c->eip = 0x736fe0u; recomp_jump(c, 0x736ffcu); return; }  /* 00736fe0 JE 0x736ffc */
    c->eip = 0x736fe0u; recomp_jump(c, 0x736fe2u); return;
}
__attribute__((noinline)) void fn_00736fe2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 00736fe2 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 00736fe5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00736fe6 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x736fecu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736fe6u; recomp_jump(c, 0x736fecu); return;
}
__attribute__((noinline)) void fn_00736fec(X86 *RECOMP_CTX c) {
    {   /* 00736fec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x736feeu; recomp_jump(c, 0x736ffcu); return; }  /* 00736fee JNE 0x736ffc */
    c->eip = 0x736feeu; recomp_jump(c, 0x736ff0u); return;
}
__attribute__((noinline)) void fn_00736ff0(X86 *RECOMP_CTX c) {
    {   /* 00736ff0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736ff2u; recomp_jump(c, 0x736ffcu); return; }  /* 00736ff2 JE 0x736ffc */
    c->eip = 0x736ff2u; recomp_jump(c, 0x736ff4u); return;
}
__attribute__((noinline)) void fn_00736ff4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00736ff4 MOV EDX,dword ptr [ESI] */
    {   /* 00736ff6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00736ff8 MOV ECX,ESI */
    {   /* 00736ffa CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x736ffcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x736ffau; recomp_jump(c, 0x736ffcu); return;
}
__attribute__((noinline)) void fn_00736ffc(X86 *RECOMP_CTX c) {
    {   /* 00736ffc TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x736ffeu; recomp_jump(c, 0x737060u); return; }  /* 00736ffe JE 0x737060 */
    c->eip = 0x736ffeu; recomp_jump(c, 0x737000u); return;
}
__attribute__((noinline)) void fn_00737000(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 00737000 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 00737004 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00737005 MOV ECX,EBP */
    {   /* 00737007 CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73700cu);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x737007u; recomp_jump(c, 0x73700cu); return;
}
__attribute__((noinline)) void fn_0073700c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0073700c MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32(c->r[1]);  /* 0073700e MOV EDX,dword ptr [ECX] */
    {   /* 00737010 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 00737011 MOV dword ptr [ESP + 0x2c],0x0 */
    {   /* 00737019 CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x73701cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737019u; recomp_jump(c, 0x73701cu); return;
}
__attribute__((noinline)) void fn_0073701c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0073701c MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0073701e MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00737022 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 00737024 MOV dword ptr [ESP + 0x28],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x73702cu; recomp_jump(c, 0x73704au); return; }  /* 0073702c JE 0x73704a */
    c->eip = 0x73702cu; recomp_jump(c, 0x73702eu); return;
}
__attribute__((noinline)) void fn_0073702e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0073702e MOV ESI,EAX */
    {   /* 00737030 ADD EAX,0x4 */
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
    {   /* 00737033 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737034 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x73703au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737034u; recomp_jump(c, 0x73703au); return;
}
__attribute__((noinline)) void fn_0073703a(X86 *RECOMP_CTX c) {
    {   /* 0073703a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73703cu; recomp_jump(c, 0x73704au); return; }  /* 0073703c JNE 0x73704a */
    c->eip = 0x73703cu; recomp_jump(c, 0x73703eu); return;
}
__attribute__((noinline)) void fn_0073703e(X86 *RECOMP_CTX c) {
    {   /* 0073703e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737040u; recomp_jump(c, 0x73704au); return; }  /* 00737040 JE 0x73704a */
    c->eip = 0x737040u; recomp_jump(c, 0x737042u); return;
}
__attribute__((noinline)) void fn_00737042(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00737042 MOV EAX,dword ptr [ESI] */
    {   /* 00737044 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737046 MOV ECX,ESI */
    {   /* 00737048 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x73704au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737048u; recomp_jump(c, 0x73704au); return;
}
__attribute__((noinline)) void fn_0073704a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0073704a MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0073704e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073704f CALL 0x736700 */
        c->r[4] -= 4; wr32(c->r[4], 0x737054u);
        recomp_call(c, 0x736700u);
    }
    c->eip = 0x73704fu; recomp_jump(c, 0x737054u); return;
}
__attribute__((noinline)) void fn_00737054(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 00737054 MOV EBP,dword ptr [EBP + 0x4] */
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 00737057 MOV EDI,dword ptr [ESP + 0x34] */
    c->eip = 0x73705bu; recomp_jump(c, 0x736fa1u); return;  /* 0073705b JMP 0x736fa1 */
}
__attribute__((noinline)) void fn_00737060(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00737060 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 00737064 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00737065 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00737066 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00737067 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00737068 MOV dword ptr FS:[0x0],ECX */
    {   /* 0073706f ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00737072 RET 0x8 */
}
__attribute__((noinline)) void fn_00737080(X86 *RECOMP_CTX c) {
    {   /* 00737080 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 00737081 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 00737085 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737086 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00737087 MOV EDI,ECX */
    {   /* 00737089 CALL 0x72dd90 */
        c->r[4] -= 4; wr32(c->r[4], 0x73708eu);
        recomp_call(c, 0x72dd90u);
    }
    c->eip = 0x737089u; recomp_jump(c, 0x73708eu); return;
}
__attribute__((noinline)) void fn_0073708e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0073708e MOV ECX,ESI */
    {   /* 00737090 CALL 0x70d9a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737095u);
        recomp_call(c, 0x70d9a0u);
    }
    c->eip = 0x737090u; recomp_jump(c, 0x737095u); return;
}
__attribute__((noinline)) void fn_00737095(X86 *RECOMP_CTX c) {
    {   /* 00737095 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x737097u; recomp_jump(c, 0x7370b7u); return; }  /* 00737097 JBE 0x7370b7 */
    c->eip = 0x737097u; recomp_jump(c, 0x737099u); return;
}
__attribute__((noinline)) void fn_00737099(X86 *RECOMP_CTX c) {
    {   /* 00737099 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 0073709a MOV EBX,EAX */
    c->r[4] = c->r[4];  /* 0073709c LEA ESP,dword ptr [ESP] */
    c->eip = 0x73709cu; recomp_jump(c, 0x7370a0u); return;
}
__attribute__((noinline)) void fn_007370a0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 007370a0 MOV ECX,ESI */
    {   /* 007370a2 CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x7370a7u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x7370a2u; recomp_jump(c, 0x7370a7u); return;
}
__attribute__((noinline)) void fn_007370a7(X86 *RECOMP_CTX c) {
    {   /* 007370a7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7370a9u; recomp_jump(c, 0x7370b3u); return; }  /* 007370a9 JE 0x7370b3 */
    c->eip = 0x7370a9u; recomp_jump(c, 0x7370abu); return;
}
__attribute__((noinline)) void fn_007370ab(X86 *RECOMP_CTX c) {
    {   /* 007370ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007370ac MOV ECX,EDI */
    {   /* 007370ae CALL 0x736700 */
        c->r[4] -= 4; wr32(c->r[4], 0x7370b3u);
        recomp_call(c, 0x736700u);
    }
    c->eip = 0x7370aeu; recomp_jump(c, 0x7370b3u); return;
}
__attribute__((noinline)) void fn_007370b3(X86 *RECOMP_CTX c) {
    {   /* 007370b3 DEC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7370b4u; recomp_jump(c, 0x7370a0u); return; }  /* 007370b4 JNE 0x7370a0 */
    c->eip = 0x7370b4u; recomp_jump(c, 0x7370b6u); return;
}
__attribute__((noinline)) void fn_007370b6(X86 *RECOMP_CTX c) {
    {   /* 007370b6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x7370b6u; recomp_jump(c, 0x7370b7u); return;
}
__attribute__((noinline)) void fn_007370b7(X86 *RECOMP_CTX c) {
    {   /* 007370b7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007370b8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007370b9 RET 0x4 */
}
__attribute__((noinline)) void fn_007370c0(X86 *RECOMP_CTX c) {
    {   /* 007370c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007370c2 PUSH 0x9894d8 */
        uint32_t v_ = 0x9894d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007370c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007370cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007370ce MOV dword ptr FS:[0x0],ESP */
    {   /* 007370d5 SUB ESP,0x14 */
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
    {   /* 007370d8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007370d9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 007370da MOV EBP,dword ptr [ESP + 0x2c] */
    {   /* 007370de PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007370df PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007370e0 MOV EDI,ECX */
    {   /* 007370e2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[7]));  /* 007370e3 MOV dword ptr [ESP + 0x24],EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 007370e7 MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 007370ef CALL 0x72e3e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7370f4u);
        recomp_call(c, 0x72e3e0u);
    }
    c->eip = 0x7370efu; recomp_jump(c, 0x7370f4u); return;
}
__attribute__((noinline)) void fn_007370f4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 007370f4 MOV ECX,EDI */
    {   /* 007370f6 CALL 0x736770 */
        c->r[4] -= 4; wr32(c->r[4], 0x7370fbu);
        recomp_call(c, 0x736770u);
    }
    c->eip = 0x7370f6u; recomp_jump(c, 0x7370fbu); return;
}
__attribute__((noinline)) void fn_007370fb(X86 *RECOMP_CTX c) {
    {   /* 007370fb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x38u);  /* 007370fd LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 00737101 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737102 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 00737104 LEA EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00737108 MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = rd32((c->r[5] + 0x220u));  /* 0073710c MOV EAX,dword ptr [EBP + 0x220] */
    {   /* 00737112 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737113 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x4u));  /* 00737114 MOV dword ptr [ESP + 0x48],0x4 */
    {   /* 0073711c CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x73711fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73711cu; recomp_jump(c, 0x73711fu); return;
}
__attribute__((noinline)) void fn_0073711f(X86 *RECOMP_CTX c) {
    {   /* 0073711f ADD ESP,0x14 */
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
    {   /* 00737122 ADD EDI,0x10 */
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
    c->eip = 0x737122u; recomp_jump(c, 0x737125u); return;
}
__attribute__((noinline)) void fn_00737125(X86 *RECOMP_CTX c) {
    {   /* 00737125 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737127u; recomp_jump(c, 0x73714au); return; }  /* 00737127 JE 0x73714a */
    c->eip = 0x737127u; recomp_jump(c, 0x737129u); return;
}
__attribute__((noinline)) void fn_00737129(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x34u);  /* 00737129 LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 0073712d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073712e MOV ECX,EDI */
    {   /* 00737130 CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737135u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x737130u; recomp_jump(c, 0x737135u); return;
}
__attribute__((noinline)) void fn_00737135(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00737135 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32(c->r[0]);  /* 00737139 MOV ECX,dword ptr [EAX] */
    {   /* 0073713b OR EDX,0x1 */
        uint32_t r_ = (c->r[2] | 0x1u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073713e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 00737140 MOV dword ptr [ESP + 0x10],EDX */
    if (c->eflags_zf) { c->eip = 0x737144u; recomp_jump(c, 0x73714au); return; }  /* 00737144 JE 0x73714a */
    c->eip = 0x737144u; recomp_jump(c, 0x737146u); return;
}
__attribute__((noinline)) void fn_00737146(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00737146 MOV BL,0x1 */
    c->eip = 0x737148u; recomp_jump(c, 0x73714cu); return;  /* 00737148 JMP 0x73714c */
}
__attribute__((noinline)) void fn_0073714a(X86 *RECOMP_CTX c) {
    {   /* 0073714a XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x73714au; recomp_jump(c, 0x73714cu); return;
}
__attribute__((noinline)) void fn_0073714c(X86 *RECOMP_CTX c) {
    {   /* 0073714c TEST byte ptr [ESP + 0x10],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x10u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737151u; recomp_jump(c, 0x737180u); return; }  /* 00737151 JE 0x737180 */
    c->eip = 0x737151u; recomp_jump(c, 0x737153u); return;
}
__attribute__((noinline)) void fn_00737153(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00737153 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[4] + 0x34u));  /* 00737157 MOV ESI,dword ptr [ESP + 0x34] */
    {   /* 0073715b AND ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] & 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073715e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00737160 MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x737164u; recomp_jump(c, 0x737180u); return; }  /* 00737164 JE 0x737180 */
    c->eip = 0x737164u; recomp_jump(c, 0x737166u); return;
}
__attribute__((noinline)) void fn_00737166(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 00737166 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 00737169 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073716a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x737170u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73716au; recomp_jump(c, 0x737170u); return;
}
__attribute__((noinline)) void fn_00737170(X86 *RECOMP_CTX c) {
    {   /* 00737170 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x737172u; recomp_jump(c, 0x737180u); return; }  /* 00737172 JNE 0x737180 */
    c->eip = 0x737172u; recomp_jump(c, 0x737174u); return;
}
__attribute__((noinline)) void fn_00737174(X86 *RECOMP_CTX c) {
    {   /* 00737174 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737176u; recomp_jump(c, 0x737180u); return; }  /* 00737176 JE 0x737180 */
    c->eip = 0x737176u; recomp_jump(c, 0x737178u); return;
}
__attribute__((noinline)) void fn_00737178(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00737178 MOV EDX,dword ptr [ESI] */
    {   /* 0073717a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073717c MOV ECX,ESI */
    {   /* 0073717e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x737180u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73717eu; recomp_jump(c, 0x737180u); return;
}
__attribute__((noinline)) void fn_00737180(X86 *RECOMP_CTX c) {
    {   /* 00737180 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737182u; recomp_jump(c, 0x7371d7u); return; }  /* 00737182 JE 0x7371d7 */
    c->eip = 0x737182u; recomp_jump(c, 0x737184u); return;
}
__attribute__((noinline)) void fn_00737184(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 00737184 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 00737188 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00737189 MOV ECX,EDI */
    {   /* 0073718b CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737190u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x73718bu; recomp_jump(c, 0x737190u); return;
}
__attribute__((noinline)) void fn_00737190(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 00737190 MOV EAX,dword ptr [EAX] */
    c->r[2] = rd32(c->r[5]);  /* 00737192 MOV EDX,dword ptr [EBP] */
    {   /* 00737195 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00737196 MOV ECX,EBP */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 00737198 MOV dword ptr [ESP + 0x30],0x0 */
    {   /* 007371a0 CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7371a3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7371a0u; recomp_jump(c, 0x7371a3u); return;
}
__attribute__((noinline)) void fn_007371a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007371a3 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 007371a7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0xffffffffu));  /* 007371a9 MOV dword ptr [ESP + 0x2c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x7371b1u; recomp_jump(c, 0x7371cfu); return; }  /* 007371b1 JE 0x7371cf */
    c->eip = 0x7371b1u; recomp_jump(c, 0x7371b3u); return;
}
__attribute__((noinline)) void fn_007371b3(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007371b3 MOV ESI,EAX */
    {   /* 007371b5 ADD EAX,0x4 */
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
    {   /* 007371b8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007371b9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7371bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7371b9u; recomp_jump(c, 0x7371bfu); return;
}
__attribute__((noinline)) void fn_007371bf(X86 *RECOMP_CTX c) {
    {   /* 007371bf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7371c1u; recomp_jump(c, 0x7371cfu); return; }  /* 007371c1 JNE 0x7371cf */
    c->eip = 0x7371c1u; recomp_jump(c, 0x7371c3u); return;
}
__attribute__((noinline)) void fn_007371c3(X86 *RECOMP_CTX c) {
    {   /* 007371c3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7371c5u; recomp_jump(c, 0x7371cfu); return; }  /* 007371c5 JE 0x7371cf */
    c->eip = 0x7371c5u; recomp_jump(c, 0x7371c7u); return;
}
__attribute__((noinline)) void fn_007371c7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007371c7 MOV EAX,dword ptr [ESI] */
    {   /* 007371c9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007371cb MOV ECX,ESI */
    {   /* 007371cd CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x7371cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7371cdu; recomp_jump(c, 0x7371cfu); return;
}
__attribute__((noinline)) void fn_007371cf(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 007371cf MOV EDI,dword ptr [EDI + 0x4] */
    c->eip = 0x7371d2u; recomp_jump(c, 0x737125u); return;  /* 007371d2 JMP 0x737125 */
}
__attribute__((noinline)) void fn_007371d7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 007371d7 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[5] + 0x220u));  /* 007371db MOV EAX,dword ptr [EBP + 0x220] */
    {   /* 007371e1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 007371e3 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 007371e7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007371e8 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007371ea ADD EDX,0x18 */
        uint32_t a_ = c->r[2], b_ = 0x18u;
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
    {   /* 007371ed PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007371ee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(0x4u));  /* 007371ef MOV dword ptr [ESP + 0x30],0x4 */
    {   /* 007371f7 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7371fau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7371f7u; recomp_jump(c, 0x7371fau); return;
}
__attribute__((noinline)) void fn_007371fa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 007371fa MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 007371fe ADD ESP,0x14 */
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
    {   /* 00737201 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00737202 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00737203 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00737204 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00737205 MOV dword ptr FS:[0x0],ECX */
    {   /* 0073720c ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073720f RET 0x4 */
}
__attribute__((noinline)) void fn_00737220(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00737220 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 00737224 DEC EAX */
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
    {   /* 00737225 CMP EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x737228u; recomp_jump(c, 0x7372eeu); return; }  /* 00737228 JA 0x7372ee */
    c->eip = 0x737228u; recomp_jump(c, 0x73722eu); return;
}
__attribute__((noinline)) void fn_0073722e(X86 *RECOMP_CTX c) {
    {   /* 0073722e JMP dword ptr [EAX*0x4 + 0x737334] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x737334u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_00737235(X86 *RECOMP_CTX c) {
    {   /* 00737235 PUSH 0xa3edc0 */
        uint32_t v_ = 0xa3edc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073723a PUSH 0xa3edb8 */
        uint32_t v_ = 0xa3edb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073723f CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x737244u);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x73723fu; recomp_jump(c, 0x737244u); return;
}
__attribute__((noinline)) void fn_00737244(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00737244 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00737248 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0073724c ADD ESP,0x8 */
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
    c->r[0] = (c->r[4] + 0x8u);  /* 0073724f LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 00737253 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737254 CALL 0x42c960 */
        c->r[4] -= 4; wr32(c->r[4], 0x737259u);
        recomp_call(c, 0x42c960u);
    }
    c->eip = 0x737254u; recomp_jump(c, 0x737259u); return;
}
__attribute__((noinline)) void fn_00737259(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00737259 RET */
}
__attribute__((noinline)) void fn_0073725a(X86 *RECOMP_CTX c) {
    {   /* 0073725a PUSH 0xa3edb0 */
        uint32_t v_ = 0xa3edb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073725f PUSH 0xa3edb8 */
        uint32_t v_ = 0xa3edb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737264 CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x737269u);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x737264u; recomp_jump(c, 0x737269u); return;
}
__attribute__((noinline)) void fn_00737269(X86 *RECOMP_CTX c) {
    {   /* 00737269 ADD ESP,0x8 */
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
    c->r[1] = (c->r[4] + 0x8u);  /* 0073726c LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 00737270 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00737271 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00737275 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 00737279 CALL 0x42c960 */
        c->r[4] -= 4; wr32(c->r[4], 0x73727eu);
        recomp_call(c, 0x42c960u);
    }
    c->eip = 0x737279u; recomp_jump(c, 0x73727eu); return;
}
__attribute__((noinline)) void fn_0073727e(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073727e RET */
}
__attribute__((noinline)) void fn_0073727f(X86 *RECOMP_CTX c) {
    {   /* 0073727f PUSH 0xa3edac */
        uint32_t v_ = 0xa3edacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737284 PUSH 0xa3edb8 */
        uint32_t v_ = 0xa3edb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737289 CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x73728eu);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x737289u; recomp_jump(c, 0x73728eu); return;
}
__attribute__((noinline)) void fn_0073728e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0073728e MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00737292 ADD ESP,0x8 */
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
    c->r[2] = (c->r[4] + 0x8u);  /* 00737295 LEA EDX,dword ptr [ESP + 0x8] */
    {   /* 00737299 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0073729a MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0073729e CALL 0x42c960 */
        c->r[4] -= 4; wr32(c->r[4], 0x7372a3u);
        recomp_call(c, 0x42c960u);
    }
    c->eip = 0x73729eu; recomp_jump(c, 0x7372a3u); return;
}
__attribute__((noinline)) void fn_007372a3(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007372a3 RET */
}
__attribute__((noinline)) void fn_007372a4(X86 *RECOMP_CTX c) {
    {   /* 007372a4 PUSH 0xa3eda0 */
        uint32_t v_ = 0xa3eda0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007372a9 PUSH 0xa3edb8 */
        uint32_t v_ = 0xa3edb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007372ae CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x7372b3u);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x7372aeu; recomp_jump(c, 0x7372b3u); return;
}
__attribute__((noinline)) void fn_007372b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 007372b3 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007372b7 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 007372bb ADD ESP,0x8 */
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
    c->r[0] = (c->r[4] + 0x8u);  /* 007372be LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 007372c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007372c3 CALL 0x42c960 */
        c->r[4] -= 4; wr32(c->r[4], 0x7372c8u);
        recomp_call(c, 0x42c960u);
    }
    c->eip = 0x7372c3u; recomp_jump(c, 0x7372c8u); return;
}
__attribute__((noinline)) void fn_007372c8(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007372c8 RET */
}
__attribute__((noinline)) void fn_007372c9(X86 *RECOMP_CTX c) {
    {   /* 007372c9 PUSH 0xa3ed98 */
        uint32_t v_ = 0xa3ed98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007372ce PUSH 0xa3edb8 */
        uint32_t v_ = 0xa3edb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007372d3 CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x7372d8u);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x7372d3u; recomp_jump(c, 0x7372d8u); return;
}
__attribute__((noinline)) void fn_007372d8(X86 *RECOMP_CTX c) {
    {   /* 007372d8 ADD ESP,0x8 */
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
    c->r[1] = (c->r[4] + 0x8u);  /* 007372db LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 007372df PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 007372e0 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007372e4 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 007372e8 CALL 0x42c960 */
        c->r[4] -= 4; wr32(c->r[4], 0x7372edu);
        recomp_call(c, 0x42c960u);
    }
    c->eip = 0x7372e8u; recomp_jump(c, 0x7372edu); return;
}
__attribute__((noinline)) void fn_007372ed(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007372ed RET */
}
__attribute__((noinline)) void fn_007372ee(X86 *RECOMP_CTX c) {
    {   /* 007372ee PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007372ef PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007372f0 PUSH 0xa3ed90 */
        uint32_t v_ = 0xa3ed90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007372f5 PUSH 0xa3edb8 */
        uint32_t v_ = 0xa3edb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007372fa CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x7372ffu);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x7372fau; recomp_jump(c, 0x7372ffu); return;
}
__attribute__((noinline)) void fn_007372ff(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 007372ff MOV ESI,dword ptr [ESP + 0x14] */
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737303 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737307 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 0073730b ADD ESP,0x8 */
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
    {   /* 0073730e CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00737310 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x737314u; recomp_jump(c, 0x737324u); return; }  /* 00737314 JB 0x737324 */
    c->eip = 0x737314u; recomp_jump(c, 0x737316u); return;
}
__attribute__((noinline)) void fn_00737316(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737316 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 0073731a ADD EAX,EDI */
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
    {   /* 0073731c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073731d MOV ECX,ESI */
    {   /* 0073731f CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737324u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x73731fu; recomp_jump(c, 0x737324u); return;
}
__attribute__((noinline)) void fn_00737324(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00737324 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00737328 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737329 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073732a MOV ECX,ESI */
    {   /* 0073732c CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737331u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x73732cu; recomp_jump(c, 0x737331u); return;
}
__attribute__((noinline)) void fn_00737331(X86 *RECOMP_CTX c) {
    {   /* 00737331 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00737332 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00737333 RET */
}
__attribute__((noinline)) void fn_00737350(X86 *RECOMP_CTX c) {
    {   /* 00737350 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00737351 MOV ESI,ECX */
    c->r[1] = (c->r[6] + 0x10u);  /* 00737353 LEA ECX,dword ptr [ESI + 0x10] */
    {   /* 00737356 CALL 0x736e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x73735bu);
        recomp_call(c, 0x736e70u);
    }
    c->eip = 0x737356u; recomp_jump(c, 0x73735bu); return;
}
__attribute__((noinline)) void fn_0073735b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0073735b MOV ECX,ESI */
    {   /* 0073735d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x73735eu; recomp_jump(c, 0x72ab60u); return;  /* 0073735e JMP 0x72ab60 */
}
__attribute__((noinline)) void fn_00737370(X86 *RECOMP_CTX c) {
    {   /* 00737370 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737372 PUSH 0x9894f8 */
        uint32_t v_ = 0x9894f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00737377 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073737d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073737e MOV dword ptr FS:[0x0],ESP */
    {   /* 00737385 SUB ESP,0x14 */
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
    {   /* 00737388 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 00737389 MOV EBP,ECX */
    c->r[0] = rd32((c->r[5] + 0x18u));  /* 0073738b MOV EAX,dword ptr [EBP + 0x18] */
    {   /* 0073738e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073738f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = shr32_f(c, c->r[0], 0x2u);  /* 00737391 SHR EAX,0x2 */
    {   /* 00737394 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 00737396 MOV dword ptr [ESP + 0x10],EBP */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0073739a MOV dword ptr [ESP + 0x8],ESI */
    if (c->eflags_zf) { c->eip = 0x73739eu; recomp_jump(c, 0x7374ecu); return; }  /* 0073739e JE 0x7374ec */
    c->eip = 0x73739eu; recomp_jump(c, 0x7373a4u); return;
}
__attribute__((noinline)) void fn_007373a4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 007373a4 MOV EDX,dword ptr [EBP] */
    {   /* 007373a7 CALL dword ptr [EDX + 0x58] */
        uint32_t t_ = rd32((c->r[2] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x7373aau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7373a7u; recomp_jump(c, 0x7373aau); return;
}
__attribute__((noinline)) void fn_007373aa(X86 *RECOMP_CTX c) {
    {   /* 007373aa CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x7373acu; recomp_jump(c, 0x7373bau); return; }  /* 007373ac JE 0x7373ba */
    c->eip = 0x7373acu; recomp_jump(c, 0x7373aeu); return;
}
__attribute__((noinline)) void fn_007373ae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x2b0u));  /* 007373ae MOV EAX,dword ptr [EAX + 0x2b0] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007373b4 MOV dword ptr [ESP + 0xc],EAX */
    c->eip = 0x7373b8u; recomp_jump(c, 0x7373beu); return;  /* 007373b8 JMP 0x7373be */
}
__attribute__((noinline)) void fn_007373ba(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 007373ba MOV dword ptr [ESP + 0xc],ESI */
    c->eip = 0x7373bau; recomp_jump(c, 0x7373beu); return;
}
__attribute__((noinline)) void fn_007373be(X86 *RECOMP_CTX c) {
    {   /* 007373be CMP dword ptr [ESP + 0xc],ESI */
        uint32_t ad_ = (c->r[4] + 0xcu);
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
    if (c->eflags_zf) { c->eip = 0x7373c2u; recomp_jump(c, 0x7374ecu); return; }  /* 007373c2 JE 0x7374ec */
    c->eip = 0x7373c2u; recomp_jump(c, 0x7373c8u); return;
}
__attribute__((noinline)) void fn_007373c8(X86 *RECOMP_CTX c) {
    {   /* 007373c8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007373c9 ADD EBP,0x10 */
        uint32_t a_ = c->r[5], b_ = 0x10u;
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
    {   /* 007373cc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[1];  /* 007373cd LEA ECX,dword ptr [ECX] */
    c->eip = 0x7373cdu; recomp_jump(c, 0x7373d0u); return;
}
__attribute__((noinline)) void fn_007373d0(X86 *RECOMP_CTX c) {
    {   /* 007373d0 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7373d2u; recomp_jump(c, 0x7373f5u); return; }  /* 007373d2 JE 0x7373f5 */
    c->eip = 0x7373d2u; recomp_jump(c, 0x7373d4u); return;
}
__attribute__((noinline)) void fn_007373d4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 007373d4 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 007373d8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 007373d9 MOV ECX,EBP */
    {   /* 007373db CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7373e0u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x7373dbu; recomp_jump(c, 0x7373e0u); return;
}
__attribute__((noinline)) void fn_007373e0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 007373e0 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32(c->r[0]);  /* 007373e4 MOV ECX,dword ptr [EAX] */
    {   /* 007373e6 OR EDX,0x1 */
        uint32_t r_ = (c->r[2] | 0x1u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007373e9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 007373eb MOV dword ptr [ESP + 0x10],EDX */
    if (c->eflags_zf) { c->eip = 0x7373efu; recomp_jump(c, 0x7373f5u); return; }  /* 007373ef JE 0x7373f5 */
    c->eip = 0x7373efu; recomp_jump(c, 0x7373f1u); return;
}
__attribute__((noinline)) void fn_007373f1(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 007373f1 MOV BL,0x1 */
    c->eip = 0x7373f3u; recomp_jump(c, 0x7373f7u); return;  /* 007373f3 JMP 0x7373f7 */
}
__attribute__((noinline)) void fn_007373f5(X86 *RECOMP_CTX c) {
    {   /* 007373f5 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7373f5u; recomp_jump(c, 0x7373f7u); return;
}
__attribute__((noinline)) void fn_007373f7(X86 *RECOMP_CTX c) {
    {   /* 007373f7 TEST byte ptr [ESP + 0x10],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x10u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7373fcu; recomp_jump(c, 0x73742bu); return; }  /* 007373fc JE 0x73742b */
    c->eip = 0x7373fcu; recomp_jump(c, 0x7373feu); return;
}
__attribute__((noinline)) void fn_007373fe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 007373fe MOV ECX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 00737402 MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 00737406 AND ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] & 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00737409 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0073740b MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x73740fu; recomp_jump(c, 0x73742bu); return; }  /* 0073740f JE 0x73742b */
    c->eip = 0x73740fu; recomp_jump(c, 0x737411u); return;
}
__attribute__((noinline)) void fn_00737411(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 00737411 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 00737414 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737415 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x73741bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737415u; recomp_jump(c, 0x73741bu); return;
}
__attribute__((noinline)) void fn_0073741b(X86 *RECOMP_CTX c) {
    {   /* 0073741b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73741du; recomp_jump(c, 0x73742bu); return; }  /* 0073741d JNE 0x73742b */
    c->eip = 0x73741du; recomp_jump(c, 0x73741fu); return;
}
__attribute__((noinline)) void fn_0073741f(X86 *RECOMP_CTX c) {
    {   /* 0073741f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737421u; recomp_jump(c, 0x73742bu); return; }  /* 00737421 JE 0x73742b */
    c->eip = 0x737421u; recomp_jump(c, 0x737423u); return;
}
__attribute__((noinline)) void fn_00737423(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00737423 MOV EAX,dword ptr [ESI] */
    {   /* 00737425 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737427 MOV ECX,ESI */
    {   /* 00737429 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x73742bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737429u; recomp_jump(c, 0x73742bu); return;
}
__attribute__((noinline)) void fn_0073742b(X86 *RECOMP_CTX c) {
    {   /* 0073742b TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73742du; recomp_jump(c, 0x7374ddu); return; }  /* 0073742d JE 0x7374dd */
    c->eip = 0x73742du; recomp_jump(c, 0x737433u); return;
}
__attribute__((noinline)) void fn_00737433(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 00737433 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 00737437 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00737438 MOV ECX,EBP */
    {   /* 0073743a CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73743fu);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x73743au; recomp_jump(c, 0x73743fu); return;
}
__attribute__((noinline)) void fn_0073743f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0073743f MOV ESI,dword ptr [EAX] */
    {   /* 00737441 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 00737443 MOV dword ptr [ESP + 0x2c],0x0 */
    if (c->eflags_zf) { c->eip = 0x73744bu; recomp_jump(c, 0x737470u); return; }  /* 0073744b JE 0x737470 */
    c->eip = 0x73744bu; recomp_jump(c, 0x73744du); return;
}
__attribute__((noinline)) void fn_0073744d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0073744d MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0073744f MOV ECX,ESI */
    {   /* 00737451 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x737454u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737451u; recomp_jump(c, 0x737454u); return;
}
__attribute__((noinline)) void fn_00737454(X86 *RECOMP_CTX c) {
    {   /* 00737454 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737456u; recomp_jump(c, 0x737466u); return; }  /* 00737456 JE 0x737466 */
    c->eip = 0x737456u; recomp_jump(c, 0x737458u); return;
}
__attribute__((noinline)) void fn_00737458(X86 *RECOMP_CTX c) {
    {   /* 00737458 CMP EAX,0xb492c8 */
        uint32_t a_ = c->r[0], b_ = 0xb492c8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73745du; recomp_jump(c, 0x7374c5u); return; }  /* 0073745d JE 0x7374c5 */
    c->eip = 0x73745du; recomp_jump(c, 0x73745fu); return;
}
__attribute__((noinline)) void fn_0073745f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0073745f MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 00737462 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x737464u; recomp_jump(c, 0x737458u); return; }  /* 00737464 JNE 0x737458 */
    c->eip = 0x737464u; recomp_jump(c, 0x737466u); return;
}
__attribute__((noinline)) void fn_00737466(X86 *RECOMP_CTX c) {
    {   /* 00737466 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x737466u; recomp_jump(c, 0x737468u); return;
}
__attribute__((noinline)) void fn_00737468(X86 *RECOMP_CTX c) {
    {   /* 00737468 NEG AL */
        uint32_t b_ = (uint8_t)c->r[0], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073746a SBB EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073746c AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 0073746e MOV ESI,EAX */
    c->eip = 0x73746eu; recomp_jump(c, 0x737470u); return;
}
__attribute__((noinline)) void fn_00737470(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 00737470 MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 00737474 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0xffffffffu));  /* 00737476 MOV dword ptr [ESP + 0x2c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x73747eu; recomp_jump(c, 0x73749au); return; }  /* 0073747e JE 0x73749a */
    c->eip = 0x73747eu; recomp_jump(c, 0x737480u); return;
}
__attribute__((noinline)) void fn_00737480(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00737480 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00737483 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737484 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x73748au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737484u; recomp_jump(c, 0x73748au); return;
}
__attribute__((noinline)) void fn_0073748a(X86 *RECOMP_CTX c) {
    {   /* 0073748a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73748cu; recomp_jump(c, 0x73749au); return; }  /* 0073748c JNE 0x73749a */
    c->eip = 0x73748cu; recomp_jump(c, 0x73748eu); return;
}
__attribute__((noinline)) void fn_0073748e(X86 *RECOMP_CTX c) {
    {   /* 0073748e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737490u; recomp_jump(c, 0x73749au); return; }  /* 00737490 JE 0x73749a */
    c->eip = 0x737490u; recomp_jump(c, 0x737492u); return;
}
__attribute__((noinline)) void fn_00737492(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00737492 MOV EDX,dword ptr [EDI] */
    {   /* 00737494 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00737496 MOV ECX,EDI */
    {   /* 00737498 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x73749au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737498u; recomp_jump(c, 0x73749au); return;
}
__attribute__((noinline)) void fn_0073749a(X86 *RECOMP_CTX c) {
    {   /* 0073749a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73749cu; recomp_jump(c, 0x7373d0u); return; }  /* 0073749c JE 0x7373d0 */
    c->eip = 0x73749cu; recomp_jump(c, 0x7374a2u); return;
}
__attribute__((noinline)) void fn_007374a2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007374a2 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 007374a4 MOV ECX,ESI */
    {   /* 007374a6 CALL dword ptr [EAX + 0x58] */
        uint32_t t_ = rd32((c->r[0] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x7374a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7374a6u; recomp_jump(c, 0x7374a9u); return;
}
__attribute__((noinline)) void fn_007374a9(X86 *RECOMP_CTX c) {
    {   /* 007374a9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7374abu; recomp_jump(c, 0x7374c9u); return; }  /* 007374ab JE 0x7374c9 */
    c->eip = 0x7374abu; recomp_jump(c, 0x7374adu); return;
}
__attribute__((noinline)) void fn_007374ad(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007374ad MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 007374af MOV ECX,ESI */
    {   /* 007374b1 CALL dword ptr [EDX + 0x60] */
        uint32_t t_ = rd32((c->r[2] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x7374b4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7374b1u; recomp_jump(c, 0x7374b4u); return;
}
__attribute__((noinline)) void fn_007374b4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007374b4 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 007374b8 ADD ECX,0x10 */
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
    {   /* 007374bb CALL 0x736e10 */
        c->r[4] -= 4; wr32(c->r[4], 0x7374c0u);
        recomp_call(c, 0x736e10u);
    }
    c->eip = 0x7374bbu; recomp_jump(c, 0x7374c0u); return;
}
__attribute__((noinline)) void fn_007374c0(X86 *RECOMP_CTX c) {
    c->eip = 0x7374c0u; recomp_jump(c, 0x7373d0u); return;  /* 007374c0 JMP 0x7373d0 */
}
__attribute__((noinline)) void fn_007374c5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 007374c5 MOV AL,0x1 */
    c->eip = 0x7374c7u; recomp_jump(c, 0x737468u); return;  /* 007374c7 JMP 0x737468 */
}
__attribute__((noinline)) void fn_007374c9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 007374c9 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[6]);  /* 007374cd MOV EAX,dword ptr [ESI] */
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 007374cf MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 007374d2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007374d3 MOV ECX,ESI */
    {   /* 007374d5 CALL dword ptr [EAX + 0x5c] */
        uint32_t t_ = rd32((c->r[0] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7374d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7374d5u; recomp_jump(c, 0x7374d8u); return;
}
__attribute__((noinline)) void fn_007374d8(X86 *RECOMP_CTX c) {
    c->eip = 0x7374d8u; recomp_jump(c, 0x7373d0u); return;  /* 007374d8 JMP 0x7373d0 */
}
__attribute__((noinline)) void fn_007374dd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007374dd MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[0] + 0x18u));  /* 007374e1 MOV ECX,dword ptr [EAX + 0x18] */
    {   /* 007374e4 AND ECX,0xfffffffb */
        uint32_t r_ = (c->r[1] & 0xfffffffbu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007374e7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[0] + 0x18u), (uint32_t)(c->r[1]));  /* 007374e8 MOV dword ptr [EAX + 0x18],ECX */
    {   /* 007374eb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x7374ebu; recomp_jump(c, 0x7374ecu); return;
}
__attribute__((noinline)) void fn_007374ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 007374ec MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 007374f0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007374f1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007374f2 MOV dword ptr FS:[0x0],ECX */
    {   /* 007374f9 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007374fc RET */
}
__attribute__((noinline)) void fn_00737500(X86 *RECOMP_CTX c) {
    {   /* 00737500 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 00737501 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 00737505 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737507u; recomp_jump(c, 0x737576u); return; }  /* 00737507 JE 0x737576 */
    c->eip = 0x737507u; recomp_jump(c, 0x737509u); return;
}
__attribute__((noinline)) void fn_00737509(X86 *RECOMP_CTX c) {
    {   /* 00737509 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073750a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073750b CALL 0x4786b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737510u);
        recomp_call(c, 0x4786b0u);
    }
    c->eip = 0x73750bu; recomp_jump(c, 0x737510u); return;
}
__attribute__((noinline)) void fn_00737510(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 00737510 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 00737514 ADD ESP,0x4 */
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
    {   /* 00737517 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737519u; recomp_jump(c, 0x737532u); return; }  /* 00737519 JE 0x737532 */
    c->eip = 0x737519u; recomp_jump(c, 0x73751bu); return;
}
__attribute__((noinline)) void fn_0073751b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0073751b MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0073751e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737520u; recomp_jump(c, 0x737532u); return; }  /* 00737520 JE 0x737532 */
    c->eip = 0x737520u; recomp_jump(c, 0x737522u); return;
}
__attribute__((noinline)) void fn_00737522(X86 *RECOMP_CTX c) {
    {   /* 00737522 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737524u; recomp_jump(c, 0x73752du); return; }  /* 00737524 JE 0x73752d */
    c->eip = 0x737524u; recomp_jump(c, 0x737526u); return;
}
__attribute__((noinline)) void fn_00737526(X86 *RECOMP_CTX c) {
    {   /* 00737526 CALL 0x736c00 */
        c->r[4] -= 4; wr32(c->r[4], 0x73752bu);
        recomp_call(c, 0x736c00u);
    }
    c->eip = 0x737526u; recomp_jump(c, 0x73752bu); return;
}
__attribute__((noinline)) void fn_0073752b(X86 *RECOMP_CTX c) {
    c->eip = 0x73752bu; recomp_jump(c, 0x737532u); return;  /* 0073752b JMP 0x737532 */
}
__attribute__((noinline)) void fn_0073752d(X86 *RECOMP_CTX c) {
    {   /* 0073752d CALL 0x737370 */
        c->r[4] -= 4; wr32(c->r[4], 0x737532u);
        recomp_call(c, 0x737370u);
    }
    c->eip = 0x73752du; recomp_jump(c, 0x737532u); return;
}
__attribute__((noinline)) void fn_00737532(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00737532 MOV EAX,dword ptr [ESI] */
    {   /* 00737534 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737535 MOV ECX,ESI */
    {   /* 00737537 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x73753au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737537u; recomp_jump(c, 0x73753au); return;
}
__attribute__((noinline)) void fn_0073753a(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0073753a MOV EDI,EAX */
    {   /* 0073753c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73753eu; recomp_jump(c, 0x737574u); return; }  /* 0073753e JE 0x737574 */
    c->eip = 0x73753eu; recomp_jump(c, 0x737540u); return;
}
__attribute__((noinline)) void fn_00737540(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x20au)));  /* 00737540 MOVZX EAX,word ptr [EDI + 0x20a] */
    {   /* 00737547 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00737549 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x73754bu; recomp_jump(c, 0x737574u); return; }  /* 0073754b JBE 0x737574 */
    c->eip = 0x73754bu; recomp_jump(c, 0x73754du); return;
}
__attribute__((noinline)) void fn_0073754d(X86 *RECOMP_CTX c) {
    {   /* 0073754d CMP EAX,ESI */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x73754fu; recomp_jump(c, 0x737555u); return; }  /* 0073754f JA 0x737555 */
    c->eip = 0x73754fu; recomp_jump(c, 0x737551u); return;
}
__attribute__((noinline)) void fn_00737551(X86 *RECOMP_CTX c) {
    {   /* 00737551 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x737553u; recomp_jump(c, 0x73755eu); return;  /* 00737553 JMP 0x73755e */
}
__attribute__((noinline)) void fn_00737555(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x204u));  /* 00737555 MOV ECX,dword ptr [EDI + 0x204] */
    c->r[0] = rd32((c->r[1] + c->r[6] * 4u));  /* 0073755b MOV EAX,dword ptr [ECX + ESI*0x4] */
    c->eip = 0x73755bu; recomp_jump(c, 0x73755eu); return;
}
__attribute__((noinline)) void fn_0073755e(X86 *RECOMP_CTX c) {
    {   /* 0073755e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073755f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737560 CALL 0x737500 */
        c->r[4] -= 4; wr32(c->r[4], 0x737565u);
        recomp_call(c, 0x737500u);
    }
    c->eip = 0x737560u; recomp_jump(c, 0x737565u); return;
}
__attribute__((noinline)) void fn_00737565(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x20au)));  /* 00737565 MOVZX EAX,word ptr [EDI + 0x20a] */
    {   /* 0073756c ADD ESP,0x8 */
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
    {   /* 0073756f INC ESI */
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
    {   /* 00737570 CMP EAX,ESI */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x737572u; recomp_jump(c, 0x737555u); return; }  /* 00737572 JA 0x737555 */
    c->eip = 0x737572u; recomp_jump(c, 0x737574u); return;
}
__attribute__((noinline)) void fn_00737574(X86 *RECOMP_CTX c) {
    {   /* 00737574 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00737575 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x737575u; recomp_jump(c, 0x737576u); return;
}
__attribute__((noinline)) void fn_00737576(X86 *RECOMP_CTX c) {
    {   /* 00737576 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00737577 RET */
}
__attribute__((noinline)) void fn_00737580(X86 *RECOMP_CTX c) {
    {   /* 00737580 SUB ESP,0xc */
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
    {   /* 00737583 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737584 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737585 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737586 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00737587 MOV dword ptr [ESP + 0x10],0x0 */
    c->r[5] = (c->r[1] + 0x10u);  /* 0073758f LEA EBP,dword ptr [ECX + 0x10] */
    c->eip = 0x73758fu; recomp_jump(c, 0x737592u); return;
}
__attribute__((noinline)) void fn_00737592(X86 *RECOMP_CTX c) {
    {   /* 00737592 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737594u; recomp_jump(c, 0x7375b7u); return; }  /* 00737594 JE 0x7375b7 */
    c->eip = 0x737594u; recomp_jump(c, 0x737596u); return;
}
__attribute__((noinline)) void fn_00737596(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 00737596 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0073759a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0073759b MOV ECX,EBP */
    {   /* 0073759d CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7375a2u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x73759du; recomp_jump(c, 0x7375a2u); return;
}
__attribute__((noinline)) void fn_007375a2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 007375a2 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32(c->r[0]);  /* 007375a6 MOV ECX,dword ptr [EAX] */
    {   /* 007375a8 OR EDX,0x1 */
        uint32_t r_ = (c->r[2] | 0x1u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007375ab TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 007375ad MOV dword ptr [ESP + 0x10],EDX */
    if (c->eflags_zf) { c->eip = 0x7375b1u; recomp_jump(c, 0x7375b7u); return; }  /* 007375b1 JE 0x7375b7 */
    c->eip = 0x7375b1u; recomp_jump(c, 0x7375b3u); return;
}
__attribute__((noinline)) void fn_007375b3(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 007375b3 MOV BL,0x1 */
    c->eip = 0x7375b5u; recomp_jump(c, 0x7375b9u); return;  /* 007375b5 JMP 0x7375b9 */
}
__attribute__((noinline)) void fn_007375b7(X86 *RECOMP_CTX c) {
    {   /* 007375b7 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7375b7u; recomp_jump(c, 0x7375b9u); return;
}
__attribute__((noinline)) void fn_007375b9(X86 *RECOMP_CTX c) {
    {   /* 007375b9 TEST byte ptr [ESP + 0x10],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x10u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7375beu; recomp_jump(c, 0x7375edu); return; }  /* 007375be JE 0x7375ed */
    c->eip = 0x7375beu; recomp_jump(c, 0x7375c0u); return;
}
__attribute__((noinline)) void fn_007375c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 007375c0 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 007375c4 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 007375c8 AND ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] & 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007375cb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 007375cd MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x7375d1u; recomp_jump(c, 0x7375edu); return; }  /* 007375d1 JE 0x7375ed */
    c->eip = 0x7375d1u; recomp_jump(c, 0x7375d3u); return;
}
__attribute__((noinline)) void fn_007375d3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 007375d3 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 007375d6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007375d7 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7375ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7375d7u; recomp_jump(c, 0x7375ddu); return;
}
__attribute__((noinline)) void fn_007375dd(X86 *RECOMP_CTX c) {
    {   /* 007375dd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7375dfu; recomp_jump(c, 0x7375edu); return; }  /* 007375df JNE 0x7375ed */
    c->eip = 0x7375dfu; recomp_jump(c, 0x7375e1u); return;
}
__attribute__((noinline)) void fn_007375e1(X86 *RECOMP_CTX c) {
    {   /* 007375e1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7375e3u; recomp_jump(c, 0x7375edu); return; }  /* 007375e3 JE 0x7375ed */
    c->eip = 0x7375e3u; recomp_jump(c, 0x7375e5u); return;
}
__attribute__((noinline)) void fn_007375e5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007375e5 MOV EDX,dword ptr [ESI] */
    {   /* 007375e7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007375e9 MOV ECX,ESI */
    {   /* 007375eb CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7375edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7375ebu; recomp_jump(c, 0x7375edu); return;
}
__attribute__((noinline)) void fn_007375ed(X86 *RECOMP_CTX c) {
    {   /* 007375ed TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7375efu; recomp_jump(c, 0x737727u); return; }  /* 007375ef JE 0x737727 */
    c->eip = 0x7375efu; recomp_jump(c, 0x7375f5u); return;
}
__attribute__((noinline)) void fn_007375f5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 007375f5 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 007375f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 007375fa MOV ECX,EBP */
    {   /* 007375fc CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737601u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x7375fcu; recomp_jump(c, 0x737601u); return;
}
__attribute__((noinline)) void fn_00737601(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 00737601 MOV ESI,dword ptr [EAX] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00737603 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00737607 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737609u; recomp_jump(c, 0x737627u); return; }  /* 00737609 JE 0x737627 */
    c->eip = 0x737609u; recomp_jump(c, 0x73760bu); return;
}
__attribute__((noinline)) void fn_0073760b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0073760b MOV EDI,EAX */
    {   /* 0073760d ADD EAX,0x4 */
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
    {   /* 00737610 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737611 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x737617u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737611u; recomp_jump(c, 0x737617u); return;
}
__attribute__((noinline)) void fn_00737617(X86 *RECOMP_CTX c) {
    {   /* 00737617 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x737619u; recomp_jump(c, 0x737627u); return; }  /* 00737619 JNE 0x737627 */
    c->eip = 0x737619u; recomp_jump(c, 0x73761bu); return;
}
__attribute__((noinline)) void fn_0073761b(X86 *RECOMP_CTX c) {
    {   /* 0073761b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73761du; recomp_jump(c, 0x737627u); return; }  /* 0073761d JE 0x737627 */
    c->eip = 0x73761du; recomp_jump(c, 0x73761fu); return;
}
__attribute__((noinline)) void fn_0073761f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0073761f MOV EDX,dword ptr [EDI] */
    {   /* 00737621 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00737623 MOV ECX,EDI */
    {   /* 00737625 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x737627u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737625u; recomp_jump(c, 0x737627u); return;
}
__attribute__((noinline)) void fn_00737627(X86 *RECOMP_CTX c) {
    {   /* 00737627 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737629u; recomp_jump(c, 0x737686u); return; }  /* 00737629 JE 0x737686 */
    c->eip = 0x737629u; recomp_jump(c, 0x73762bu); return;
}
__attribute__((noinline)) void fn_0073762b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0073762b MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0073762d MOV ECX,ESI */
    {   /* 0073762f CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x737632u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73762fu; recomp_jump(c, 0x737632u); return;
}
__attribute__((noinline)) void fn_00737632(X86 *RECOMP_CTX c) {
    {   /* 00737632 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737634u; recomp_jump(c, 0x737644u); return; }  /* 00737634 JE 0x737644 */
    c->eip = 0x737634u; recomp_jump(c, 0x737636u); return;
}
__attribute__((noinline)) void fn_00737636(X86 *RECOMP_CTX c) {
    {   /* 00737636 CMP EAX,0xb492c8 */
        uint32_t a_ = c->r[0], b_ = 0xb492c8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73763bu; recomp_jump(c, 0x737660u); return; }  /* 0073763b JE 0x737660 */
    c->eip = 0x73763bu; recomp_jump(c, 0x73763du); return;
}
__attribute__((noinline)) void fn_0073763d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0073763d MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 00737640 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x737642u; recomp_jump(c, 0x737636u); return; }  /* 00737642 JNE 0x737636 */
    c->eip = 0x737642u; recomp_jump(c, 0x737644u); return;
}
__attribute__((noinline)) void fn_00737644(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00737644 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00737646 MOV ECX,ESI */
    {   /* 00737648 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x73764bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737648u; recomp_jump(c, 0x73764bu); return;
}
__attribute__((noinline)) void fn_0073764b(X86 *RECOMP_CTX c) {
    {   /* 0073764b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73764du; recomp_jump(c, 0x737686u); return; }  /* 0073764d JE 0x737686 */
    c->eip = 0x73764du; recomp_jump(c, 0x73764fu); return;
}
__attribute__((noinline)) void fn_0073764f(X86 *RECOMP_CTX c) {
    ;  /* 0073764f NOP */
    c->eip = 0x73764fu; recomp_jump(c, 0x737650u); return;
}
__attribute__((noinline)) void fn_00737650(X86 *RECOMP_CTX c) {
    {   /* 00737650 CMP EAX,0xb48d8c */
        uint32_t a_ = c->r[0], b_ = 0xb48d8cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737655u; recomp_jump(c, 0x737674u); return; }  /* 00737655 JE 0x737674 */
    c->eip = 0x737655u; recomp_jump(c, 0x737657u); return;
}
__attribute__((noinline)) void fn_00737657(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00737657 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0073765a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73765cu; recomp_jump(c, 0x737650u); return; }  /* 0073765c JNE 0x737650 */
    c->eip = 0x73765cu; recomp_jump(c, 0x73765eu); return;
}
__attribute__((noinline)) void fn_0073765e(X86 *RECOMP_CTX c) {
    c->eip = 0x73765eu; recomp_jump(c, 0x737686u); return;  /* 0073765e JMP 0x737686 */
}
__attribute__((noinline)) void fn_00737660(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00737660 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00737662 MOV ECX,ESI */
    {   /* 00737664 CALL dword ptr [EDX + 0x58] */
        uint32_t t_ = rd32((c->r[2] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x737667u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737664u; recomp_jump(c, 0x737667u); return;
}
__attribute__((noinline)) void fn_00737667(X86 *RECOMP_CTX c) {
    {   /* 00737667 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737669u; recomp_jump(c, 0x737686u); return; }  /* 00737669 JE 0x737686 */
    c->eip = 0x737669u; recomp_jump(c, 0x73766bu); return;
}
__attribute__((noinline)) void fn_0073766b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0073766b MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0073766d MOV ECX,ESI */
    {   /* 0073766f CALL dword ptr [EAX + 0x60] */
        uint32_t t_ = rd32((c->r[0] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x737672u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73766fu; recomp_jump(c, 0x737672u); return;
}
__attribute__((noinline)) void fn_00737672(X86 *RECOMP_CTX c) {
    c->eip = 0x737672u; recomp_jump(c, 0x737686u); return;  /* 00737672 JMP 0x737686 */
}
__attribute__((noinline)) void fn_00737674(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00737674 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00737676 MOV ECX,ESI */
    {   /* 00737678 CALL dword ptr [EAX + 0x58] */
        uint32_t t_ = rd32((c->r[0] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x73767bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737678u; recomp_jump(c, 0x73767bu); return;
}
__attribute__((noinline)) void fn_0073767b(X86 *RECOMP_CTX c) {
    {   /* 0073767b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73767du; recomp_jump(c, 0x737686u); return; }  /* 0073767d JE 0x737686 */
    c->eip = 0x73767du; recomp_jump(c, 0x73767fu); return;
}
__attribute__((noinline)) void fn_0073767f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0073767f MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00737681 MOV ECX,ESI */
    {   /* 00737683 CALL dword ptr [EDX + 0x60] */
        uint32_t t_ = rd32((c->r[2] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x737686u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737683u; recomp_jump(c, 0x737686u); return;
}
__attribute__((noinline)) void fn_00737686(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 00737686 MOV EDI,dword ptr [EBP + 0x4] */
    {   /* 00737689 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32(c->r[5]);  /* 0073768b MOV ESI,dword ptr [EBP] */
    if (c->eflags_zf) { c->eip = 0x73768eu; recomp_jump(c, 0x7376f9u); return; }  /* 0073768e JE 0x7376f9 */
    c->eip = 0x73768eu; recomp_jump(c, 0x737690u); return;
}
__attribute__((noinline)) void fn_00737690(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 00737690 MOV EAX,dword ptr [EDI + 0x4] */
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 00737693 MOV dword ptr [EBP + 0x4],EAX */
    {   /* 00737696 CMP ESI,dword ptr [EDI] */
        uint32_t a_ = c->r[6], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737698u; recomp_jump(c, 0x7376cbu); return; }  /* 00737698 JE 0x7376cb */
    c->eip = 0x737698u; recomp_jump(c, 0x73769au); return;
}
__attribute__((noinline)) void fn_0073769a(X86 *RECOMP_CTX c) {
    {   /* 0073769a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73769cu; recomp_jump(c, 0x7376b8u); return; }  /* 0073769c JE 0x7376b8 */
    c->eip = 0x73769cu; recomp_jump(c, 0x73769eu); return;
}
__attribute__((noinline)) void fn_0073769e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0073769e LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 007376a1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007376a2 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7376a8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7376a2u; recomp_jump(c, 0x7376a8u); return;
}
__attribute__((noinline)) void fn_007376a8(X86 *RECOMP_CTX c) {
    {   /* 007376a8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7376aau; recomp_jump(c, 0x7376b8u); return; }  /* 007376aa JNE 0x7376b8 */
    c->eip = 0x7376aau; recomp_jump(c, 0x7376acu); return;
}
__attribute__((noinline)) void fn_007376ac(X86 *RECOMP_CTX c) {
    {   /* 007376ac TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7376aeu; recomp_jump(c, 0x7376b8u); return; }  /* 007376ae JE 0x7376b8 */
    c->eip = 0x7376aeu; recomp_jump(c, 0x7376b0u); return;
}
__attribute__((noinline)) void fn_007376b0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007376b0 MOV EDX,dword ptr [ESI] */
    {   /* 007376b2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007376b4 MOV ECX,ESI */
    {   /* 007376b6 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7376b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7376b6u; recomp_jump(c, 0x7376b8u); return;
}
__attribute__((noinline)) void fn_007376b8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 007376b8 MOV EAX,dword ptr [EDI] */
    {   /* 007376ba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[5], (uint32_t)(c->r[0]));  /* 007376bc MOV dword ptr [EBP],EAX */
    if (c->eflags_zf) { c->eip = 0x7376bfu; recomp_jump(c, 0x7376ebu); return; }  /* 007376bf JE 0x7376eb */
    c->eip = 0x7376bfu; recomp_jump(c, 0x7376c1u); return;
}
__attribute__((noinline)) void fn_007376c1(X86 *RECOMP_CTX c) {
    {   /* 007376c1 ADD EAX,0x4 */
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
    {   /* 007376c4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007376c5 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x7376cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7376c5u; recomp_jump(c, 0x7376cbu); return;
}
__attribute__((noinline)) void fn_007376cb(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 007376cb MOV ESI,dword ptr [EDI] */
    {   /* 007376cd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7376cfu; recomp_jump(c, 0x7376ebu); return; }  /* 007376cf JE 0x7376eb */
    c->eip = 0x7376cfu; recomp_jump(c, 0x7376d1u); return;
}
__attribute__((noinline)) void fn_007376d1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 007376d1 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 007376d4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007376d5 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7376dbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7376d5u; recomp_jump(c, 0x7376dbu); return;
}
__attribute__((noinline)) void fn_007376db(X86 *RECOMP_CTX c) {
    {   /* 007376db TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7376ddu; recomp_jump(c, 0x7376ebu); return; }  /* 007376dd JNE 0x7376eb */
    c->eip = 0x7376ddu; recomp_jump(c, 0x7376dfu); return;
}
__attribute__((noinline)) void fn_007376df(X86 *RECOMP_CTX c) {
    {   /* 007376df TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7376e1u; recomp_jump(c, 0x7376ebu); return; }  /* 007376e1 JE 0x7376eb */
    c->eip = 0x7376e1u; recomp_jump(c, 0x7376e3u); return;
}
__attribute__((noinline)) void fn_007376e3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007376e3 MOV EDX,dword ptr [ESI] */
    {   /* 007376e5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007376e7 MOV ECX,ESI */
    {   /* 007376e9 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7376ebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7376e9u; recomp_jump(c, 0x7376ebu); return;
}
__attribute__((noinline)) void fn_007376eb(X86 *RECOMP_CTX c) {
    {   /* 007376eb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007376ec CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7376f1u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7376ecu; recomp_jump(c, 0x7376f1u); return;
}
__attribute__((noinline)) void fn_007376f1(X86 *RECOMP_CTX c) {
    {   /* 007376f1 ADD ESP,0x4 */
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
    c->eip = 0x7376f4u; recomp_jump(c, 0x737592u); return;  /* 007376f4 JMP 0x737592 */
}
__attribute__((noinline)) void fn_007376f9(X86 *RECOMP_CTX c) {
    {   /* 007376f9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7376fbu; recomp_jump(c, 0x737592u); return; }  /* 007376fb JE 0x737592 */
    c->eip = 0x7376fbu; recomp_jump(c, 0x737701u); return;
}
__attribute__((noinline)) void fn_00737701(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00737701 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00737704 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737705 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x73770bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737705u; recomp_jump(c, 0x73770bu); return;
}
__attribute__((noinline)) void fn_0073770b(X86 *RECOMP_CTX c) {
    {   /* 0073770b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73770du; recomp_jump(c, 0x73771bu); return; }  /* 0073770d JNE 0x73771b */
    c->eip = 0x73770du; recomp_jump(c, 0x73770fu); return;
}
__attribute__((noinline)) void fn_0073770f(X86 *RECOMP_CTX c) {
    {   /* 0073770f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737711u; recomp_jump(c, 0x73771bu); return; }  /* 00737711 JE 0x73771b */
    c->eip = 0x737711u; recomp_jump(c, 0x737713u); return;
}
__attribute__((noinline)) void fn_00737713(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00737713 MOV EDX,dword ptr [ESI] */
    {   /* 00737715 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737717 MOV ECX,ESI */
    {   /* 00737719 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x73771bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737719u; recomp_jump(c, 0x73771bu); return;
}
__attribute__((noinline)) void fn_0073771b(X86 *RECOMP_CTX c) {
    wr32(c->r[5], (uint32_t)(0x0u));  /* 0073771b MOV dword ptr [EBP],0x0 */
    c->eip = 0x737722u; recomp_jump(c, 0x737592u); return;  /* 00737722 JMP 0x737592 */
}
__attribute__((noinline)) void fn_00737727(X86 *RECOMP_CTX c) {
    {   /* 00737727 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00737728 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00737729 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0073772a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0073772b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073772e RET */
}
__attribute__((noinline)) void fn_00737730(X86 *RECOMP_CTX c) {
    {   /* 00737730 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 00737731 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 00737735 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737737u; recomp_jump(c, 0x737796u); return; }  /* 00737737 JE 0x737796 */
    c->eip = 0x737737u; recomp_jump(c, 0x737739u); return;
}
__attribute__((noinline)) void fn_00737739(X86 *RECOMP_CTX c) {
    {   /* 00737739 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073773a CALL 0x4786b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73773fu);
        recomp_call(c, 0x4786b0u);
    }
    c->eip = 0x73773au; recomp_jump(c, 0x73773fu); return;
}
__attribute__((noinline)) void fn_0073773f(X86 *RECOMP_CTX c) {
    {   /* 0073773f ADD ESP,0x4 */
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
    {   /* 00737742 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737744u; recomp_jump(c, 0x737754u); return; }  /* 00737744 JE 0x737754 */
    c->eip = 0x737744u; recomp_jump(c, 0x737746u); return;
}
__attribute__((noinline)) void fn_00737746(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 00737746 MOV EAX,dword ptr [EAX + 0x10] */
    {   /* 00737749 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73774bu; recomp_jump(c, 0x737754u); return; }  /* 0073774b JE 0x737754 */
    c->eip = 0x73774bu; recomp_jump(c, 0x73774du); return;
}
__attribute__((noinline)) void fn_0073774d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0073774d MOV ECX,EAX */
    {   /* 0073774f CALL 0x737580 */
        c->r[4] -= 4; wr32(c->r[4], 0x737754u);
        recomp_call(c, 0x737580u);
    }
    c->eip = 0x73774fu; recomp_jump(c, 0x737754u); return;
}
__attribute__((noinline)) void fn_00737754(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00737754 MOV EAX,dword ptr [ESI] */
    {   /* 00737756 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737757 MOV ECX,ESI */
    {   /* 00737759 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x73775cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737759u; recomp_jump(c, 0x73775cu); return;
}
__attribute__((noinline)) void fn_0073775c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0073775c MOV EDI,EAX */
    {   /* 0073775e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737760u; recomp_jump(c, 0x737795u); return; }  /* 00737760 JE 0x737795 */
    c->eip = 0x737760u; recomp_jump(c, 0x737762u); return;
}
__attribute__((noinline)) void fn_00737762(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x20au)));  /* 00737762 MOVZX EAX,word ptr [EDI + 0x20a] */
    {   /* 00737769 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073776b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x73776du; recomp_jump(c, 0x737795u); return; }  /* 0073776d JBE 0x737795 */
    c->eip = 0x73776du; recomp_jump(c, 0x73776fu); return;
}
__attribute__((noinline)) void fn_0073776f(X86 *RECOMP_CTX c) {
    {   /* 0073776f CMP EAX,ESI */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x737771u; recomp_jump(c, 0x737777u); return; }  /* 00737771 JA 0x737777 */
    c->eip = 0x737771u; recomp_jump(c, 0x737773u); return;
}
__attribute__((noinline)) void fn_00737773(X86 *RECOMP_CTX c) {
    {   /* 00737773 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x737775u; recomp_jump(c, 0x737780u); return;  /* 00737775 JMP 0x737780 */
}
__attribute__((noinline)) void fn_00737777(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x204u));  /* 00737777 MOV ECX,dword ptr [EDI + 0x204] */
    c->r[0] = rd32((c->r[1] + c->r[6] * 4u));  /* 0073777d MOV EAX,dword ptr [ECX + ESI*0x4] */
    c->eip = 0x73777du; recomp_jump(c, 0x737780u); return;
}
__attribute__((noinline)) void fn_00737780(X86 *RECOMP_CTX c) {
    {   /* 00737780 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737781 CALL 0x737730 */
        c->r[4] -= 4; wr32(c->r[4], 0x737786u);
        recomp_call(c, 0x737730u);
    }
    c->eip = 0x737781u; recomp_jump(c, 0x737786u); return;
}
__attribute__((noinline)) void fn_00737786(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x20au)));  /* 00737786 MOVZX EAX,word ptr [EDI + 0x20a] */
    {   /* 0073778d ADD ESP,0x4 */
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
    {   /* 00737790 INC ESI */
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
    {   /* 00737791 CMP EAX,ESI */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x737793u; recomp_jump(c, 0x737777u); return; }  /* 00737793 JA 0x737777 */
    c->eip = 0x737793u; recomp_jump(c, 0x737795u); return;
}
__attribute__((noinline)) void fn_00737795(X86 *RECOMP_CTX c) {
    {   /* 00737795 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x737795u; recomp_jump(c, 0x737796u); return;
}
__attribute__((noinline)) void fn_00737796(X86 *RECOMP_CTX c) {
    {   /* 00737796 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00737797 RET */
}
__attribute__((noinline)) void fn_007377a0(X86 *RECOMP_CTX c) {
    {   /* 007377a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007377a2 PUSH 0x989518 */
        uint32_t v_ = 0x989518u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007377a7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007377ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007377ae MOV dword ptr FS:[0x0],ESP */
    {   /* 007377b5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007377b6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007377b7 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007377b9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007377ba MOV ESI,ECX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 007377bc MOV dword ptr [ESI + 0xc],EBX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[3]));  /* 007377bf MOV dword ptr [ESI + 0x10],EBX */
    wr32((c->r[6] + 0x14u), (uint32_t)(0x80000000u));  /* 007377c2 MOV dword ptr [ESI + 0x14],0x80000000 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 007377c9 MOV AL,0x1 */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 007377cb MOV dword ptr [ESP + 0x8],ESI */
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 007377cf MOV dword ptr [ESI],EBX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 007377d1 MOV dword ptr [ESI + 0x4],EBX */
    wr8((c->r[6] + 0x8u), (uint8_t)((uint8_t)c->r[0]));  /* 007377d4 MOV byte ptr [ESI + 0x8],AL */
    wr8((c->r[6] + 0x18u), (uint8_t)((uint8_t)c->r[0]));  /* 007377d7 MOV byte ptr [ESI + 0x18],AL */
    wr16((c->r[6] + 0x1au), (uint16_t)(0xffffu));  /* 007377da MOV word ptr [ESI + 0x1a],0xffff */
    c->r[1] = (c->r[6] + 0x20u);  /* 007377e0 LEA ECX,dword ptr [ESI + 0x20] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 007377e3 MOV dword ptr [ESP + 0x14],EBX */
    {   /* 007377e7 CALL 0x7b6990 */
        c->r[4] -= 4; wr32(c->r[4], 0x7377ecu);
        recomp_call(c, 0x7b6990u);
    }
    c->eip = 0x7377e7u; recomp_jump(c, 0x7377ecu); return;
}
__attribute__((noinline)) void fn_007377ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 007377ec MOV ECX,dword ptr [ESP + 0xc] */
    wr8((c->r[6] + 0xd3u), (uint8_t)((uint8_t)c->r[3]));  /* 007377f0 MOV byte ptr [ESI + 0xd3],BL */
    wr32((c->r[6] + 0xc4u), (uint32_t)(0x461c4000u));  /* 007377f6 MOV dword ptr [ESI + 0xc4],0x461c4000 */
    wr32((c->r[6] + 0xc8u), (uint32_t)(0x41fb53c4u));  /* 00737800 MOV dword ptr [ESI + 0xc8],0x41fb53c4 */
    c->r[0] = c->r[6];  /* 0073780a MOV EAX,ESI */
    {   /* 0073780c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0073780d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073780e MOV dword ptr FS:[0x0],ECX */
    {   /* 00737815 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00737818 RET */
}
__attribute__((noinline)) void fn_00737820(X86 *RECOMP_CTX c) {
    {   /* 00737820 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737822 PUSH 0x989543 */
        uint32_t v_ = 0x989543u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00737827 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073782d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073782e MOV dword ptr FS:[0x0],ESP */
    {   /* 00737835 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737836 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00737837 MOV ESI,ECX */
    {   /* 00737839 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0073783a MOV dword ptr [ESP + 0x8],ESI */
    wr32(c->r[6], (uint32_t)(0xa12154u));  /* 0073783e MOV dword ptr [ESI],0xa12154 */
    c->r[7] = (c->r[6] + 0x10u);  /* 00737844 LEA EDI,dword ptr [ESI + 0x10] */
    c->r[1] = c->r[7];  /* 00737847 MOV ECX,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x1u));  /* 00737849 MOV dword ptr [ESP + 0x14],0x1 */
    {   /* 00737851 CALL 0x736e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x737856u);
        recomp_call(c, 0x736e70u);
    }
    c->eip = 0x737851u; recomp_jump(c, 0x737856u); return;
}
__attribute__((noinline)) void fn_00737856(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00737856 MOV ECX,ESI */
    {   /* 00737858 CALL 0x72ab60 */
        c->r[4] -= 4; wr32(c->r[4], 0x73785du);
        recomp_call(c, 0x72ab60u);
    }
    c->eip = 0x737858u; recomp_jump(c, 0x73785du); return;
}
__attribute__((noinline)) void fn_0073785d(X86 *RECOMP_CTX c) {
    {   /* 0073785d DEC dword ptr [0xb492f8] */
        uint32_t ad_ = 0xb492f8u;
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
    c->r[7] = rd32(c->r[7]);  /* 00737863 MOV EDI,dword ptr [EDI] */
    {   /* 00737865 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)(0x0u));  /* 00737867 MOV byte ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x73786cu; recomp_jump(c, 0x737888u); return; }  /* 0073786c JE 0x737888 */
    c->eip = 0x73786cu; recomp_jump(c, 0x73786eu); return;
}
__attribute__((noinline)) void fn_0073786e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0073786e LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00737871 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737872 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x737878u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737872u; recomp_jump(c, 0x737878u); return;
}
__attribute__((noinline)) void fn_00737878(X86 *RECOMP_CTX c) {
    {   /* 00737878 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73787au; recomp_jump(c, 0x737888u); return; }  /* 0073787a JNE 0x737888 */
    c->eip = 0x73787au; recomp_jump(c, 0x73787cu); return;
}
__attribute__((noinline)) void fn_0073787c(X86 *RECOMP_CTX c) {
    {   /* 0073787c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73787eu; recomp_jump(c, 0x737888u); return; }  /* 0073787e JE 0x737888 */
    c->eip = 0x73787eu; recomp_jump(c, 0x737880u); return;
}
__attribute__((noinline)) void fn_00737880(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00737880 MOV EDX,dword ptr [EDI] */
    {   /* 00737882 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00737884 MOV ECX,EDI */
    {   /* 00737886 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x737888u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737886u; recomp_jump(c, 0x737888u); return;
}
__attribute__((noinline)) void fn_00737888(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00737888 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0073788a MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 00737892 CALL 0x757870 */
        c->r[4] -= 4; wr32(c->r[4], 0x737897u);
        recomp_call(c, 0x757870u);
    }
    c->eip = 0x737892u; recomp_jump(c, 0x737897u); return;
}
__attribute__((noinline)) void fn_00737897(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00737897 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0073789b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073789c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073789d MOV dword ptr FS:[0x0],ECX */
    {   /* 007378a4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007378a7 RET */
}
__attribute__((noinline)) void fn_007378b0(X86 *RECOMP_CTX c) {
    {   /* 007378b0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007378b2 PUSH 0x98949b */
        uint32_t v_ = 0x98949bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007378b7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007378bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007378be MOV dword ptr FS:[0x0],ESP */
    {   /* 007378c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007378c6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007378c7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007378c8 PUSH 0xb48d00 */
        uint32_t v_ = 0xb48d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007378cd MOV EDI,ECX */
    {   /* 007378cf CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7378d5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7378cfu; recomp_jump(c, 0x7378d5u); return;
}
__attribute__((noinline)) void fn_007378d5(X86 *RECOMP_CTX c) {
    {   /* 007378d5 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x7378dbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7378d5u; recomp_jump(c, 0x7378dbu); return;
}
__attribute__((noinline)) void fn_007378db(X86 *RECOMP_CTX c) {
    wr32(0xb48d78u, (uint32_t)(c->r[0]));  /* 007378db MOV dword ptr [0xb48d78],EAX */
    c->r[0] = rd32(0xb48d7cu);  /* 007378e0 MOV EAX,dword ptr [0xb48d7c] */
    {   /* 007378e5 INC EAX */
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
    {   /* 007378e6 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xb48d7cu, (uint32_t)(c->r[0]));  /* 007378e8 MOV dword ptr [0xb48d7c],EAX */
    {   /* 007378ed CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7378f2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7378edu; recomp_jump(c, 0x7378f2u); return;
}
__attribute__((noinline)) void fn_007378f2(X86 *RECOMP_CTX c) {
    {   /* 007378f2 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 007378f5 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 007378f9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 007378fb MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x737903u; recomp_jump(c, 0x737910u); return; }  /* 00737903 JE 0x737910 */
    c->eip = 0x737903u; recomp_jump(c, 0x737905u); return;
}
__attribute__((noinline)) void fn_00737905(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00737905 MOV ECX,EAX */
    {   /* 00737907 CALL 0x7361f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73790cu);
        recomp_call(c, 0x7361f0u);
    }
    c->eip = 0x737907u; recomp_jump(c, 0x73790cu); return;
}
__attribute__((noinline)) void fn_0073790c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0073790c MOV ESI,EAX */
    c->eip = 0x73790eu; recomp_jump(c, 0x737912u); return;  /* 0073790e JMP 0x737912 */
}
__attribute__((noinline)) void fn_00737910(X86 *RECOMP_CTX c) {
    {   /* 00737910 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x737910u; recomp_jump(c, 0x737912u); return;
}
__attribute__((noinline)) void fn_00737912(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00737912 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00737916 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737917 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00737918 MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0073791a MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 00737922 CALL 0x736ed0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737927u);
        recomp_call(c, 0x736ed0u);
    }
    c->eip = 0x737922u; recomp_jump(c, 0x737927u); return;
}
__attribute__((noinline)) void fn_00737927(X86 *RECOMP_CTX c) {
    {   /* 00737927 DEC dword ptr [0xb48d7c] */
        uint32_t ad_ = 0xb48d7cu;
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
    if (!c->eflags_zf) { c->eip = 0x73792du; recomp_jump(c, 0x737939u); return; }  /* 0073792d JNE 0x737939 */
    c->eip = 0x73792du; recomp_jump(c, 0x73792fu); return;
}
__attribute__((noinline)) void fn_0073792f(X86 *RECOMP_CTX c) {
    wr32(0xb48d78u, (uint32_t)(0x0u));  /* 0073792f MOV dword ptr [0xb48d78],0x0 */
    c->eip = 0x73792fu; recomp_jump(c, 0x737939u); return;
}
__attribute__((noinline)) void fn_00737939(X86 *RECOMP_CTX c) {
    {   /* 00737939 PUSH 0xb48d00 */
        uint32_t v_ = 0xb48d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073793e CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x737944u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73793eu; recomp_jump(c, 0x737944u); return;
}
__attribute__((noinline)) void fn_00737944(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00737944 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00737948 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 00737949 MOV EAX,ESI */
    {   /* 0073794b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073794c MOV dword ptr FS:[0x0],ECX */
    {   /* 00737953 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00737956 RET 0x4 */
}
__attribute__((noinline)) void fn_00737960(X86 *RECOMP_CTX c) {
    {   /* 00737960 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737962 PUSH 0x98955b */
        uint32_t v_ = 0x98955bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00737967 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073796d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073796e MOV dword ptr FS:[0x0],ESP */
    {   /* 00737975 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737976 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00737977 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00737979 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0073797c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73797eu; recomp_jump(c, 0x7379ebu); return; }  /* 0073797e JNE 0x7379eb */
    c->eip = 0x73797eu; recomp_jump(c, 0x737980u); return;
}
__attribute__((noinline)) void fn_00737980(X86 *RECOMP_CTX c) {
    {   /* 00737980 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737982 PUSH 0xf0 */
        uint32_t v_ = 0xf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 00737987 MOV ECX,0xaae940 */
    {   /* 0073798c CALL 0x401db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737991u);
        recomp_call(c, 0x401db0u);
    }
    c->eip = 0x73798cu; recomp_jump(c, 0x737991u); return;
}
__attribute__((noinline)) void fn_00737991(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 00737991 MOV DL,AL */
    {   /* 00737993 AND DL,0xf */
        uint32_t r_ = ((uint8_t)c->r[2] & 0xfu) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((0x10u) & 0xffu);  /* 00737996 MOV CL,0x10 */
    {   /* 00737998 SUB CL,DL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[2];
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
    c->r[2] = (uint32_t)((uint8_t)c->r[1]);  /* 0073799a MOVZX EDX,CL */
    {   /* 0073799d ADD EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    wr8((c->r[0] + 0xffffffffu), (uint8_t)((uint8_t)c->r[1]));  /* 0073799f MOV byte ptr [EAX + -0x1],CL */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 007379a2 MOV dword ptr [ESP + 0x4],EAX */
    c->r[1] = c->r[0];  /* 007379a6 MOV ECX,EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 007379a8 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 007379b0 CALL 0x7377a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7379b5u);
        recomp_call(c, 0x7377a0u);
    }
    c->eip = 0x7379b0u; recomp_jump(c, 0x7379b5u); return;
}
__attribute__((noinline)) void fn_007379b5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007379b5 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 007379b8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 007379ba MOV dword ptr [ESP + 0x10],0xffffffff */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 007379c2 MOV dword ptr [ESI + 0xc],EAX */
    if (c->eflags_zf) { c->eip = 0x7379c5u; recomp_jump(c, 0x7379cfu); return; }  /* 007379c5 JE 0x7379cf */
    c->eip = 0x7379c5u; recomp_jump(c, 0x7379c7u); return;
}
__attribute__((noinline)) void fn_007379c7(X86 *RECOMP_CTX c) {
    {   /* 007379c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007379c8 MOV ECX,ESI */
    {   /* 007379ca CALL 0x734f10 */
        c->r[4] -= 4; wr32(c->r[4], 0x7379cfu);
        recomp_call(c, 0x734f10u);
    }
    c->eip = 0x7379cau; recomp_jump(c, 0x7379cfu); return;
}
__attribute__((noinline)) void fn_007379cf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007379cf MOV EAX,dword ptr [ESP + 0x18] */
    wr8(c->r[0], (uint8_t)(0x1u));  /* 007379d3 MOV byte ptr [EAX],0x1 */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 007379d6 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 007379d9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 007379da MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007379de MOV dword ptr FS:[0x0],ECX */
    {   /* 007379e5 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007379e8 RET 0x4 */
}
__attribute__((noinline)) void fn_007379eb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007379eb MOV ECX,dword ptr [ESP + 0x18] */
    wr8(c->r[1], (uint8_t)(0x0u));  /* 007379ef MOV byte ptr [ECX],0x0 */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 007379f2 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 007379f5 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 007379f9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007379fa MOV dword ptr FS:[0x0],ECX */
    {   /* 00737a01 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00737a04 RET 0x4 */
}
__attribute__((noinline)) void fn_00737a10(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 00737a10 MOV EAX,ECX */
    {   /* 00737a12 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 00737a14 MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 00737a17 MOV dword ptr [EAX + 0x10],ECX */
    wr32((c->r[0] + 0x14u), (uint32_t)(0x80000000u));  /* 00737a1a MOV dword ptr [EAX + 0x14],0x80000000 */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00737a21 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 00737a23 MOV dword ptr [EAX + 0x4],ECX */
    wr16((c->r[0] + 0x1au), (uint16_t)(0xffffu));  /* 00737a26 MOV word ptr [EAX + 0x1a],0xffff */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00737a2c MOV DL,0x1 */
    wr8((c->r[0] + 0x8u), (uint8_t)((uint8_t)c->r[2]));  /* 00737a2e MOV byte ptr [EAX + 0x8],DL */
    wr8((c->r[0] + 0x18u), (uint8_t)((uint8_t)c->r[2]));  /* 00737a31 MOV byte ptr [EAX + 0x18],DL */
    wr32((c->r[0] + 0x20u), (uint32_t)(c->r[1]));  /* 00737a34 MOV dword ptr [EAX + 0x20],ECX */
    wr32((c->r[0] + 0x24u), (uint32_t)(c->r[1]));  /* 00737a37 MOV dword ptr [EAX + 0x24],ECX */
    wr32((c->r[0] + 0x28u), (uint32_t)(c->r[1]));  /* 00737a3a MOV dword ptr [EAX + 0x28],ECX */
    wr32((c->r[0] + 0x2cu), (uint32_t)(c->r[1]));  /* 00737a3d MOV dword ptr [EAX + 0x2c],ECX */
    wr32((c->r[0] + 0x30u), (uint32_t)(c->r[1]));  /* 00737a40 MOV dword ptr [EAX + 0x30],ECX */
    wr32((c->r[0] + 0x34u), (uint32_t)(c->r[1]));  /* 00737a43 MOV dword ptr [EAX + 0x34],ECX */
    wr32((c->r[0] + 0x38u), (uint32_t)(c->r[1]));  /* 00737a46 MOV dword ptr [EAX + 0x38],ECX */
    wr32((c->r[0] + 0x3cu), (uint32_t)(c->r[1]));  /* 00737a49 MOV dword ptr [EAX + 0x3c],ECX */
    wr32((c->r[0] + 0x40u), (uint32_t)(c->r[1]));  /* 00737a4c MOV dword ptr [EAX + 0x40],ECX */
    wr32((c->r[0] + 0x44u), (uint32_t)(c->r[1]));  /* 00737a4f MOV dword ptr [EAX + 0x44],ECX */
    wr32((c->r[0] + 0x48u), (uint32_t)(c->r[1]));  /* 00737a52 MOV dword ptr [EAX + 0x48],ECX */
    wr32((c->r[0] + 0x4cu), (uint32_t)(c->r[1]));  /* 00737a55 MOV dword ptr [EAX + 0x4c],ECX */
    wr32((c->r[0] + 0x50u), (uint32_t)(c->r[1]));  /* 00737a58 MOV dword ptr [EAX + 0x50],ECX */
    wr32((c->r[0] + 0x54u), (uint32_t)(c->r[1]));  /* 00737a5b MOV dword ptr [EAX + 0x54],ECX */
    wr32((c->r[0] + 0x58u), (uint32_t)(c->r[1]));  /* 00737a5e MOV dword ptr [EAX + 0x58],ECX */
    wr32((c->r[0] + 0x5cu), (uint32_t)(c->r[1]));  /* 00737a61 MOV dword ptr [EAX + 0x5c],ECX */
    wr32((c->r[0] + 0x60u), (uint32_t)(c->r[1]));  /* 00737a64 MOV dword ptr [EAX + 0x60],ECX */
    wr32((c->r[0] + 0x64u), (uint32_t)(c->r[1]));  /* 00737a67 MOV dword ptr [EAX + 0x64],ECX */
    wr32((c->r[0] + 0x68u), (uint32_t)(c->r[1]));  /* 00737a6a MOV dword ptr [EAX + 0x68],ECX */
    wr32((c->r[0] + 0x6cu), (uint32_t)(c->r[1]));  /* 00737a6d MOV dword ptr [EAX + 0x6c],ECX */
    wr32((c->r[0] + 0x70u), (uint32_t)(c->r[1]));  /* 00737a70 MOV dword ptr [EAX + 0x70],ECX */
    wr32((c->r[0] + 0x74u), (uint32_t)(c->r[1]));  /* 00737a73 MOV dword ptr [EAX + 0x74],ECX */
    wr32((c->r[0] + 0x78u), (uint32_t)(c->r[1]));  /* 00737a76 MOV dword ptr [EAX + 0x78],ECX */
    wr32((c->r[0] + 0x7cu), (uint32_t)(c->r[1]));  /* 00737a79 MOV dword ptr [EAX + 0x7c],ECX */
    wr32((c->r[0] + 0x80u), (uint32_t)(c->r[1]));  /* 00737a7c MOV dword ptr [EAX + 0x80],ECX */
    wr32((c->r[0] + 0x84u), (uint32_t)(c->r[1]));  /* 00737a82 MOV dword ptr [EAX + 0x84],ECX */
    wr32((c->r[0] + 0x88u), (uint32_t)(c->r[1]));  /* 00737a88 MOV dword ptr [EAX + 0x88],ECX */
    wr32((c->r[0] + 0x8cu), (uint32_t)(c->r[1]));  /* 00737a8e MOV dword ptr [EAX + 0x8c],ECX */
    wr32((c->r[0] + 0x90u), (uint32_t)(c->r[1]));  /* 00737a94 MOV dword ptr [EAX + 0x90],ECX */
    wr32((c->r[0] + 0x94u), (uint32_t)(c->r[1]));  /* 00737a9a MOV dword ptr [EAX + 0x94],ECX */
    wr32((c->r[0] + 0x98u), (uint32_t)(c->r[1]));  /* 00737aa0 MOV dword ptr [EAX + 0x98],ECX */
    wr32((c->r[0] + 0x9cu), (uint32_t)(c->r[1]));  /* 00737aa6 MOV dword ptr [EAX + 0x9c],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00737aac RET */
}
__attribute__((noinline)) void fn_00737ab0(X86 *RECOMP_CTX c) {
    {   /* 00737ab0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00737ab1 MOV EBP,ESP */
    {   /* 00737ab3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00737ab6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737ab8 PUSH 0x98957b */
        uint32_t v_ = 0x98957bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00737abd MOV EAX,dword ptr FS:[0x0] */
    {   /* 00737ac3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00737ac4 MOV dword ptr FS:[0x0],ESP */
    {   /* 00737acb SUB ESP,0x1a8 */
        uint32_t a_ = c->r[4], b_ = 0x1a8u;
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
    c->r[0] = rd32(0xad3404u);  /* 00737ad1 MOV EAX,dword ptr [0xad3404] */
    {   /* 00737ad6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737ad7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 00737ad8 MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 00737adb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737adc XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00737ade PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1b0u), (uint32_t)(c->r[0]));  /* 00737adf MOV dword ptr [ESP + 0x1b0],EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 00737ae6 MOV dword ptr [ESP + 0x14],ECX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 00737aea MOV dword ptr [ESP + 0x20],EBX */
    {   /* 00737aee CALL 0x757930 */
        c->r[4] -= 4; wr32(c->r[4], 0x737af3u);
        recomp_call(c, 0x757930u);
    }
    c->eip = 0x737aeeu; recomp_jump(c, 0x737af3u); return;
}
__attribute__((noinline)) void fn_00737af3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb492fcu);  /* 00737af3 MOV EAX,dword ptr [0xb492fc] */
    {   /* 00737af8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737af9 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x737afeu);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x737af9u; recomp_jump(c, 0x737afeu); return;
}
__attribute__((noinline)) void fn_00737afe(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737afe MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737b02 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00737b06 ADD ESP,0x4 */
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
    {   /* 00737b09 CMP EDI,ECX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00737b0b MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_cf) { c->eip = 0x737b0fu; recomp_jump(c, 0x737b1fu); return; }  /* 00737b0f JB 0x737b1f */
    c->eip = 0x737b0fu; recomp_jump(c, 0x737b11u); return;
}
__attribute__((noinline)) void fn_00737b11(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737b11 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00737b15 ADD EDX,EDI */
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
    {   /* 00737b17 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737b18 MOV ECX,ESI */
    {   /* 00737b1a CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737b1fu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737b1au; recomp_jump(c, 0x737b1fu); return;
}
__attribute__((noinline)) void fn_00737b1f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 00737b1f LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 00737b23 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737b24 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737b25 MOV ECX,ESI */
    {   /* 00737b27 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737b2cu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737b27u; recomp_jump(c, 0x737b2cu); return;
}
__attribute__((noinline)) void fn_00737b2c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x40u);  /* 00737b2c LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 00737b30 CALL 0x7377a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737b35u);
        recomp_call(c, 0x7377a0u);
    }
    c->eip = 0x737b30u; recomp_jump(c, 0x737b35u); return;
}
__attribute__((noinline)) void fn_00737b35(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1bcu), (uint32_t)(c->r[3]));  /* 00737b35 MOV dword ptr [ESP + 0x1bc],EBX */
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 00737b3c MOV EBX,dword ptr [ESP + 0x10] */
    c->r[1] = (c->r[4] + 0x40u);  /* 00737b40 LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 00737b44 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00737b45 MOV ECX,EBX */
    {   /* 00737b47 CALL 0x734f10 */
        c->r[4] -= 4; wr32(c->r[4], 0x737b4cu);
        recomp_call(c, 0x734f10u);
    }
    c->eip = 0x737b47u; recomp_jump(c, 0x737b4cu); return;
}
__attribute__((noinline)) void fn_00737b4c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x70u);  /* 00737b4c LEA EDX,dword ptr [ESP + 0x70] */
    {   /* 00737b50 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 00737b51 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 00737b55 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737b56 CALL 0x43a3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737b5bu);
        recomp_call(c, 0x43a3b0u);
    }
    c->eip = 0x737b56u; recomp_jump(c, 0x737b5bu); return;
}
__attribute__((noinline)) void fn_00737b5b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x88u));  /* 00737b5b MOV ECX,dword ptr [ESP + 0x88] */
    c->r[2] = rd32((c->r[4] + 0x8cu));  /* 00737b62 MOV EDX,dword ptr [ESP + 0x8c] */
    c->r[0] = rd32((c->r[4] + 0x90u));  /* 00737b69 MOV EAX,dword ptr [ESP + 0x90] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[1]));  /* 00737b70 MOV dword ptr [ESP + 0x3c],ECX */
    c->r[1] = rd32((c->r[4] + 0x94u));  /* 00737b74 MOV ECX,dword ptr [ESP + 0x94] */
    {   /* 00737b7b ADD ESP,0x8 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 00737b7e MOV dword ptr [ESP + 0x30],ECX */
    {   /* 00737b82 PUSH 0x9f21d8 */
        uint32_t v_ = 0x9f21d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 00737b87 LEA ECX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[2]));  /* 00737b8b MOV dword ptr [ESP + 0x3c],EDX */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 00737b8f MOV dword ptr [ESP + 0x40],EAX */
    {   /* 00737b93 CALL 0x6fcee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737b98u);
        recomp_call(c, 0x6fcee0u);
    }
    c->eip = 0x737b93u; recomp_jump(c, 0x737b98u); return;
}
__attribute__((noinline)) void fn_00737b98(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737b98 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737b9c MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00737ba0 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00737ba2 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x737ba6u; recomp_jump(c, 0x737bb6u); return; }  /* 00737ba6 JB 0x737bb6 */
    c->eip = 0x737ba6u; recomp_jump(c, 0x737ba8u); return;
}
__attribute__((noinline)) void fn_00737ba8(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737ba8 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00737bac ADD EAX,EDI */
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
    {   /* 00737bae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737baf MOV ECX,ESI */
    {   /* 00737bb1 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737bb6u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737bb1u; recomp_jump(c, 0x737bb6u); return;
}
__attribute__((noinline)) void fn_00737bb6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00737bb6 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00737bba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737bbb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737bbc MOV ECX,ESI */
    {   /* 00737bbe CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737bc3u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737bbeu; recomp_jump(c, 0x737bc3u); return;
}
__attribute__((noinline)) void fn_00737bc3(X86 *RECOMP_CTX c) {
    {   /* 00737bc3 PUSH 0xa0d924 */
        uint32_t v_ = 0xa0d924u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 00737bc8 LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 00737bcc CALL 0x724b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x737bd1u);
        recomp_call(c, 0x724b10u);
    }
    c->eip = 0x737bccu; recomp_jump(c, 0x737bd1u); return;
}
__attribute__((noinline)) void fn_00737bd1(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737bd1 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737bd5 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00737bd9 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00737bdb MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x737bdfu; recomp_jump(c, 0x737befu); return; }  /* 00737bdf JB 0x737bef */
    c->eip = 0x737bdfu; recomp_jump(c, 0x737be1u); return;
}
__attribute__((noinline)) void fn_00737be1(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737be1 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00737be5 ADD EAX,EDI */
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
    {   /* 00737be7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737be8 MOV ECX,ESI */
    {   /* 00737bea CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737befu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737beau; recomp_jump(c, 0x737befu); return;
}
__attribute__((noinline)) void fn_00737bef(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00737bef LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00737bf3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737bf4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737bf5 MOV ECX,ESI */
    {   /* 00737bf7 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737bfcu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737bf7u; recomp_jump(c, 0x737bfcu); return;
}
__attribute__((noinline)) void fn_00737bfc(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xe0u);  /* 00737bfc LEA EDX,dword ptr [ESP + 0xe0] */
    {   /* 00737c03 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 00737c04 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 00737c08 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737c09 CALL 0x43a3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737c0eu);
        recomp_call(c, 0x43a3b0u);
    }
    c->eip = 0x737c09u; recomp_jump(c, 0x737c0eu); return;
}
__attribute__((noinline)) void fn_00737c0e(X86 *RECOMP_CTX c) {
    {   /* 00737c0e ADD ESP,0x8 */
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
    {   /* 00737c11 PUSH 0xa3ee48 */
        uint32_t v_ = 0xa3ee48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 00737c16 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 00737c1a CALL 0x6fcee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737c1fu);
        recomp_call(c, 0x6fcee0u);
    }
    c->eip = 0x737c1au; recomp_jump(c, 0x737c1fu); return;
}
__attribute__((noinline)) void fn_00737c1f(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737c1f MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737c23 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00737c27 CMP EDI,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00737c29 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x737c2du; recomp_jump(c, 0x737c3du); return; }  /* 00737c2d JB 0x737c3d */
    c->eip = 0x737c2du; recomp_jump(c, 0x737c2fu); return;
}
__attribute__((noinline)) void fn_00737c2f(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737c2f MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00737c33 ADD EDX,EDI */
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
    {   /* 00737c35 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737c36 MOV ECX,ESI */
    {   /* 00737c38 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737c3du);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737c38u; recomp_jump(c, 0x737c3du); return;
}
__attribute__((noinline)) void fn_00737c3d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00737c3d LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00737c41 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737c42 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737c43 MOV ECX,ESI */
    {   /* 00737c45 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737c4au);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737c45u; recomp_jump(c, 0x737c4au); return;
}
__attribute__((noinline)) void fn_00737c4a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xf0u));  /* 00737c4a MOV ECX,dword ptr [ESP + 0xf0] */
    {   /* 00737c51 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737c52 PUSH 0xa3ee40 */
        uint32_t v_ = 0xa3ee40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737c57 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737c5cu);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x737c57u; recomp_jump(c, 0x737c5cu); return;
}
__attribute__((noinline)) void fn_00737c5c(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737c5c MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737c60 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00737c64 ADD ESP,0x8 */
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
    {   /* 00737c67 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00737c69 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x737c6du; recomp_jump(c, 0x737c7du); return; }  /* 00737c6d JB 0x737c7d */
    c->eip = 0x737c6du; recomp_jump(c, 0x737c6fu); return;
}
__attribute__((noinline)) void fn_00737c6f(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737c6f MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00737c73 ADD EAX,EDI */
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
    {   /* 00737c75 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737c76 MOV ECX,ESI */
    {   /* 00737c78 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737c7du);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737c78u; recomp_jump(c, 0x737c7du); return;
}
__attribute__((noinline)) void fn_00737c7d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00737c7d LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00737c81 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737c82 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737c83 MOV ECX,ESI */
    {   /* 00737c85 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737c8au);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737c85u; recomp_jump(c, 0x737c8au); return;
}
__attribute__((noinline)) void fn_00737c8a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xf4u));  /* 00737c8a MOV EDX,dword ptr [ESP + 0xf4] */
    {   /* 00737c91 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737c92 PUSH 0xa3ee38 */
        uint32_t v_ = 0xa3ee38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737c97 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737c9cu);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x737c97u; recomp_jump(c, 0x737c9cu); return;
}
__attribute__((noinline)) void fn_00737c9c(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737c9c MOVZX EDI,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00737ca0 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737ca4 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 00737ca8 ADD ESP,0x8 */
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
    {   /* 00737cab CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x737cadu; recomp_jump(c, 0x737cbdu); return; }  /* 00737cad JB 0x737cbd */
    c->eip = 0x737cadu; recomp_jump(c, 0x737cafu); return;
}
__attribute__((noinline)) void fn_00737caf(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737caf MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 00737cb3 ADD ECX,EDI */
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
    {   /* 00737cb5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737cb6 MOV ECX,ESI */
    {   /* 00737cb8 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737cbdu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737cb8u; recomp_jump(c, 0x737cbdu); return;
}
__attribute__((noinline)) void fn_00737cbd(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 00737cbd LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00737cc1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737cc2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737cc3 MOV ECX,ESI */
    {   /* 00737cc5 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737ccau);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737cc5u; recomp_jump(c, 0x737ccau); return;
}
__attribute__((noinline)) void fn_00737cca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xf8u));  /* 00737cca MOV EAX,dword ptr [ESP + 0xf8] */
    {   /* 00737cd1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737cd2 PUSH 0xa3ee30 */
        uint32_t v_ = 0xa3ee30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737cd7 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737cdcu);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x737cd7u; recomp_jump(c, 0x737cdcu); return;
}
__attribute__((noinline)) void fn_00737cdc(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737cdc MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737ce0 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00737ce4 ADD ESP,0x8 */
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
    {   /* 00737ce7 CMP EDI,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00737ce9 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x737cedu; recomp_jump(c, 0x737cfdu); return; }  /* 00737ced JB 0x737cfd */
    c->eip = 0x737cedu; recomp_jump(c, 0x737cefu); return;
}
__attribute__((noinline)) void fn_00737cef(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737cef MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00737cf3 ADD EDX,EDI */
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
    {   /* 00737cf5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737cf6 MOV ECX,ESI */
    {   /* 00737cf8 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737cfdu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737cf8u; recomp_jump(c, 0x737cfdu); return;
}
__attribute__((noinline)) void fn_00737cfd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00737cfd LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00737d01 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737d02 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737d03 MOV ECX,ESI */
    {   /* 00737d05 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737d0au);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737d05u; recomp_jump(c, 0x737d0au); return;
}
__attribute__((noinline)) void fn_00737d0a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xfcu));  /* 00737d0a MOV ECX,dword ptr [ESP + 0xfc] */
    {   /* 00737d11 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737d12 PUSH 0xa3ee24 */
        uint32_t v_ = 0xa3ee24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737d17 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737d1cu);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x737d17u; recomp_jump(c, 0x737d1cu); return;
}
__attribute__((noinline)) void fn_00737d1c(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737d1c MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737d20 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00737d24 ADD ESP,0x8 */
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
    {   /* 00737d27 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00737d29 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x737d2du; recomp_jump(c, 0x737d3du); return; }  /* 00737d2d JB 0x737d3d */
    c->eip = 0x737d2du; recomp_jump(c, 0x737d2fu); return;
}
__attribute__((noinline)) void fn_00737d2f(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737d2f MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00737d33 ADD EAX,EDI */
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
    {   /* 00737d35 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737d36 MOV ECX,ESI */
    {   /* 00737d38 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737d3du);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737d38u; recomp_jump(c, 0x737d3du); return;
}
__attribute__((noinline)) void fn_00737d3d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00737d3d LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00737d41 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737d42 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737d43 MOV ECX,ESI */
    {   /* 00737d45 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737d4au);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737d45u; recomp_jump(c, 0x737d4au); return;
}
__attribute__((noinline)) void fn_00737d4a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x100u));  /* 00737d4a MOV EDX,dword ptr [ESP + 0x100] */
    {   /* 00737d51 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737d52 PUSH 0xa3ee1c */
        uint32_t v_ = 0xa3ee1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737d57 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737d5cu);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x737d57u; recomp_jump(c, 0x737d5cu); return;
}
__attribute__((noinline)) void fn_00737d5c(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737d5c MOVZX EDI,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00737d60 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737d64 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 00737d68 ADD ESP,0x8 */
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
    {   /* 00737d6b CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x737d6du; recomp_jump(c, 0x737d7du); return; }  /* 00737d6d JB 0x737d7d */
    c->eip = 0x737d6du; recomp_jump(c, 0x737d6fu); return;
}
__attribute__((noinline)) void fn_00737d6f(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737d6f MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 00737d73 ADD ECX,EDI */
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
    {   /* 00737d75 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737d76 MOV ECX,ESI */
    {   /* 00737d78 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737d7du);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737d78u; recomp_jump(c, 0x737d7du); return;
}
__attribute__((noinline)) void fn_00737d7d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 00737d7d LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00737d81 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737d82 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737d83 MOV ECX,ESI */
    {   /* 00737d85 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737d8au);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737d85u; recomp_jump(c, 0x737d8au); return;
}
__attribute__((noinline)) void fn_00737d8a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[4] + 0x110u)));  /* 00737d8a MOVSX EAX,byte ptr [ESP + 0x110] */
    {   /* 00737d92 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737d93 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737d94 CALL 0x737220 */
        c->r[4] -= 4; wr32(c->r[4], 0x737d99u);
        recomp_call(c, 0x737220u);
    }
    c->eip = 0x737d94u; recomp_jump(c, 0x737d99u); return;
}
__attribute__((noinline)) void fn_00737d99(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10cu));  /* 00737d99 MOV ECX,dword ptr [ESP + 0x10c] */
    {   /* 00737da0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737da1 PUSH 0xa3ee10 */
        uint32_t v_ = 0xa3ee10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737da6 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737dabu);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x737da6u; recomp_jump(c, 0x737dabu); return;
}
__attribute__((noinline)) void fn_00737dab(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737dab MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737daf MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00737db3 ADD ESP,0x10 */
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
    {   /* 00737db6 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00737db8 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x737dbcu; recomp_jump(c, 0x737dccu); return; }  /* 00737dbc JB 0x737dcc */
    c->eip = 0x737dbcu; recomp_jump(c, 0x737dbeu); return;
}
__attribute__((noinline)) void fn_00737dbe(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737dbe MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00737dc2 ADD EAX,EDI */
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
    {   /* 00737dc4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737dc5 MOV ECX,ESI */
    {   /* 00737dc7 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737dccu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737dc7u; recomp_jump(c, 0x737dccu); return;
}
__attribute__((noinline)) void fn_00737dcc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00737dcc LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00737dd0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737dd1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737dd2 MOV ECX,ESI */
    {   /* 00737dd4 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737dd9u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737dd4u; recomp_jump(c, 0x737dd9u); return;
}
__attribute__((noinline)) void fn_00737dd9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x108u));  /* 00737dd9 MOV EDX,dword ptr [ESP + 0x108] */
    {   /* 00737de0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737de1 PUSH 0xa3ee04 */
        uint32_t v_ = 0xa3ee04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737de6 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737debu);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x737de6u; recomp_jump(c, 0x737debu); return;
}
__attribute__((noinline)) void fn_00737deb(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737deb MOVZX EDI,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00737def MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737df3 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 00737df7 ADD ESP,0x8 */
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
    {   /* 00737dfa CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x737dfcu; recomp_jump(c, 0x737e0cu); return; }  /* 00737dfc JB 0x737e0c */
    c->eip = 0x737dfcu; recomp_jump(c, 0x737dfeu); return;
}
__attribute__((noinline)) void fn_00737dfe(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737dfe MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 00737e02 ADD ECX,EDI */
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
    {   /* 00737e04 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737e05 MOV ECX,ESI */
    {   /* 00737e07 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737e0cu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737e07u; recomp_jump(c, 0x737e0cu); return;
}
__attribute__((noinline)) void fn_00737e0c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 00737e0c LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00737e10 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737e11 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737e12 MOV ECX,ESI */
    {   /* 00737e14 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737e19u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737e14u; recomp_jump(c, 0x737e19u); return;
}
__attribute__((noinline)) void fn_00737e19(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x90u);  /* 00737e19 LEA EAX,dword ptr [ESP + 0x90] */
    {   /* 00737e20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 00737e21 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 00737e25 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737e26 CALL 0x43a3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737e2bu);
        recomp_call(c, 0x43a3b0u);
    }
    c->eip = 0x737e26u; recomp_jump(c, 0x737e2bu); return;
}
__attribute__((noinline)) void fn_00737e2b(X86 *RECOMP_CTX c) {
    {   /* 00737e2b ADD ESP,0x8 */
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
    {   /* 00737e2e PUSH 0xa3edfc */
        uint32_t v_ = 0xa3edfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 00737e33 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 00737e37 CALL 0x6fcee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737e3cu);
        recomp_call(c, 0x6fcee0u);
    }
    c->eip = 0x737e37u; recomp_jump(c, 0x737e3cu); return;
}
__attribute__((noinline)) void fn_00737e3c(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737e3c MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737e40 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00737e44 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00737e46 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x737e4au; recomp_jump(c, 0x737e5au); return; }  /* 00737e4a JB 0x737e5a */
    c->eip = 0x737e4au; recomp_jump(c, 0x737e4cu); return;
}
__attribute__((noinline)) void fn_00737e4c(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737e4c MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00737e50 ADD EAX,EDI */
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
    {   /* 00737e52 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737e53 MOV ECX,ESI */
    {   /* 00737e55 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737e5au);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737e55u; recomp_jump(c, 0x737e5au); return;
}
__attribute__((noinline)) void fn_00737e5a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00737e5a LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00737e5e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737e5f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737e60 MOV ECX,ESI */
    {   /* 00737e62 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737e67u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737e62u; recomp_jump(c, 0x737e67u); return;
}
__attribute__((noinline)) void fn_00737e67(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xa0u);  /* 00737e67 LEA EDX,dword ptr [ESP + 0xa0] */
    {   /* 00737e6e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 00737e6f LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 00737e73 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737e74 CALL 0x43a3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737e79u);
        recomp_call(c, 0x43a3b0u);
    }
    c->eip = 0x737e74u; recomp_jump(c, 0x737e79u); return;
}
__attribute__((noinline)) void fn_00737e79(X86 *RECOMP_CTX c) {
    {   /* 00737e79 ADD ESP,0x8 */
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
    {   /* 00737e7c PUSH 0xa3edf4 */
        uint32_t v_ = 0xa3edf4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 00737e81 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 00737e85 CALL 0x6fcee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737e8au);
        recomp_call(c, 0x6fcee0u);
    }
    c->eip = 0x737e85u; recomp_jump(c, 0x737e8au); return;
}
__attribute__((noinline)) void fn_00737e8a(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737e8a MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737e8e MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00737e92 CMP EDI,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00737e94 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x737e98u; recomp_jump(c, 0x737ea8u); return; }  /* 00737e98 JB 0x737ea8 */
    c->eip = 0x737e98u; recomp_jump(c, 0x737e9au); return;
}
__attribute__((noinline)) void fn_00737e9a(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737e9a MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00737e9e ADD EDX,EDI */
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
    {   /* 00737ea0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737ea1 MOV ECX,ESI */
    {   /* 00737ea3 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737ea8u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737ea3u; recomp_jump(c, 0x737ea8u); return;
}
__attribute__((noinline)) void fn_00737ea8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00737ea8 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00737eac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737ead PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737eae MOV ECX,ESI */
    {   /* 00737eb0 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737eb5u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737eb0u; recomp_jump(c, 0x737eb5u); return;
}
__attribute__((noinline)) void fn_00737eb5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10cu));  /* 00737eb5 MOV ECX,dword ptr [ESP + 0x10c] */
    {   /* 00737ebc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737ebd PUSH 0xa3ede8 */
        uint32_t v_ = 0xa3ede8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737ec2 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737ec7u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x737ec2u; recomp_jump(c, 0x737ec7u); return;
}
__attribute__((noinline)) void fn_00737ec7(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737ec7 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737ecb MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00737ecf ADD ESP,0x8 */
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
    {   /* 00737ed2 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00737ed4 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x737ed8u; recomp_jump(c, 0x737ee8u); return; }  /* 00737ed8 JB 0x737ee8 */
    c->eip = 0x737ed8u; recomp_jump(c, 0x737edau); return;
}
__attribute__((noinline)) void fn_00737eda(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737eda MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00737ede ADD EAX,EDI */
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
    {   /* 00737ee0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737ee1 MOV ECX,ESI */
    {   /* 00737ee3 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737ee8u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737ee3u; recomp_jump(c, 0x737ee8u); return;
}
__attribute__((noinline)) void fn_00737ee8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00737ee8 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00737eec PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737eed PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737eee MOV ECX,ESI */
    {   /* 00737ef0 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737ef5u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737ef0u; recomp_jump(c, 0x737ef5u); return;
}
__attribute__((noinline)) void fn_00737ef5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x40u);  /* 00737ef5 LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 00737ef9 CALL 0x7352d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737efeu);
        recomp_call(c, 0x7352d0u);
    }
    c->eip = 0x737ef9u; recomp_jump(c, 0x737efeu); return;
}
__attribute__((noinline)) void fn_00737efe(X86 *RECOMP_CTX c) {
    {   /* 00737efe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737eff PUSH 0xa3eddc */
        uint32_t v_ = 0xa3eddcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737f04 CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x737f09u);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x737f04u; recomp_jump(c, 0x737f09u); return;
}
__attribute__((noinline)) void fn_00737f09(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737f09 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737f0d MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00737f11 ADD ESP,0x8 */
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
    {   /* 00737f14 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00737f16 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x737f1au; recomp_jump(c, 0x737f2au); return; }  /* 00737f1a JB 0x737f2a */
    c->eip = 0x737f1au; recomp_jump(c, 0x737f1cu); return;
}
__attribute__((noinline)) void fn_00737f1c(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737f1c MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00737f20 ADD EAX,EDI */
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
    {   /* 00737f22 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737f23 MOV ECX,ESI */
    {   /* 00737f25 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737f2au);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737f25u; recomp_jump(c, 0x737f2au); return;
}
__attribute__((noinline)) void fn_00737f2a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00737f2a LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00737f2e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737f2f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737f30 MOV ECX,ESI */
    {   /* 00737f32 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737f37u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737f32u; recomp_jump(c, 0x737f37u); return;
}
__attribute__((noinline)) void fn_00737f37(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00737f37 MOV ECX,EBX */
    {   /* 00737f39 CALL 0x736770 */
        c->r[4] -= 4; wr32(c->r[4], 0x737f3eu);
        recomp_call(c, 0x736770u);
    }
    c->eip = 0x737f39u; recomp_jump(c, 0x737f3eu); return;
}
__attribute__((noinline)) void fn_00737f3e(X86 *RECOMP_CTX c) {
    {   /* 00737f3e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737f3f PUSH 0xa3edd0 */
        uint32_t v_ = 0xa3edd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737f44 CALL 0x70c260 */
        c->r[4] -= 4; wr32(c->r[4], 0x737f49u);
        recomp_call(c, 0x70c260u);
    }
    c->eip = 0x737f44u; recomp_jump(c, 0x737f49u); return;
}
__attribute__((noinline)) void fn_00737f49(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00737f49 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00737f4d MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00737f51 ADD ESP,0x8 */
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
    {   /* 00737f54 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00737f56 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x737f5au; recomp_jump(c, 0x737f6au); return; }  /* 00737f5a JB 0x737f6a */
    c->eip = 0x737f5au; recomp_jump(c, 0x737f5cu); return;
}
__attribute__((noinline)) void fn_00737f5c(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00737f5c MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00737f60 ADD EAX,EDI */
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
    {   /* 00737f62 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737f63 MOV ECX,ESI */
    {   /* 00737f65 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x737f6au);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x737f65u; recomp_jump(c, 0x737f6au); return;
}
__attribute__((noinline)) void fn_00737f6a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00737f6a LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00737f6e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737f6f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00737f70 MOV ECX,ESI */
    {   /* 00737f72 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737f77u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x737f72u; recomp_jump(c, 0x737f77u); return;
}
__attribute__((noinline)) void fn_00737f77(X86 *RECOMP_CTX c) {
    {   /* 00737f77 ADD EBX,0x10 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 00737f7a MOV dword ptr [ESP + 0x18],EBX */
    c->r[7] = c->r[7];  /* 00737f7e MOV EDI,EDI */
    c->eip = 0x737f7eu; recomp_jump(c, 0x737f80u); return;
}
__attribute__((noinline)) void fn_00737f80(X86 *RECOMP_CTX c) {
    {   /* 00737f80 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737f82u; recomp_jump(c, 0x737fa6u); return; }  /* 00737f82 JE 0x737fa6 */
    c->eip = 0x737f82u; recomp_jump(c, 0x737f84u); return;
}
__attribute__((noinline)) void fn_00737f84(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 00737f84 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00737f88 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00737f89 MOV ECX,EBX */
    {   /* 00737f8b CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737f90u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x737f8bu; recomp_jump(c, 0x737f90u); return;
}
__attribute__((noinline)) void fn_00737f90(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00737f90 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32(c->r[0]);  /* 00737f94 MOV ECX,dword ptr [EAX] */
    {   /* 00737f96 OR EDX,0x1 */
        uint32_t r_ = (c->r[2] | 0x1u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00737f99 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 00737f9b MOV dword ptr [ESP + 0x1c],EDX */
    wr8((c->r[4] + 0x17u), (uint8_t)(0x1u));  /* 00737f9f MOV byte ptr [ESP + 0x17],0x1 */
    if (!c->eflags_zf) { c->eip = 0x737fa4u; recomp_jump(c, 0x737fabu); return; }  /* 00737fa4 JNE 0x737fab */
    c->eip = 0x737fa4u; recomp_jump(c, 0x737fa6u); return;
}
__attribute__((noinline)) void fn_00737fa6(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x17u), (uint8_t)(0x0u));  /* 00737fa6 MOV byte ptr [ESP + 0x17],0x0 */
    c->eip = 0x737fa6u; recomp_jump(c, 0x737fabu); return;
}
__attribute__((noinline)) void fn_00737fab(X86 *RECOMP_CTX c) {
    {   /* 00737fab TEST byte ptr [ESP + 0x1c],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x1cu)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737fb0u; recomp_jump(c, 0x737fdfu); return; }  /* 00737fb0 JE 0x737fdf */
    c->eip = 0x737fb0u; recomp_jump(c, 0x737fb2u); return;
}
__attribute__((noinline)) void fn_00737fb2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00737fb2 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00737fb6 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 00737fba AND ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] & 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00737fbd TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 00737fbf MOV dword ptr [ESP + 0x1c],ECX */
    if (c->eflags_zf) { c->eip = 0x737fc3u; recomp_jump(c, 0x737fdfu); return; }  /* 00737fc3 JE 0x737fdf */
    c->eip = 0x737fc3u; recomp_jump(c, 0x737fc5u); return;
}
__attribute__((noinline)) void fn_00737fc5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00737fc5 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00737fc8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00737fc9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x737fcfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737fc9u; recomp_jump(c, 0x737fcfu); return;
}
__attribute__((noinline)) void fn_00737fcf(X86 *RECOMP_CTX c) {
    {   /* 00737fcf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x737fd1u; recomp_jump(c, 0x737fdfu); return; }  /* 00737fd1 JNE 0x737fdf */
    c->eip = 0x737fd1u; recomp_jump(c, 0x737fd3u); return;
}
__attribute__((noinline)) void fn_00737fd3(X86 *RECOMP_CTX c) {
    {   /* 00737fd3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737fd5u; recomp_jump(c, 0x737fdfu); return; }  /* 00737fd5 JE 0x737fdf */
    c->eip = 0x737fd5u; recomp_jump(c, 0x737fd7u); return;
}
__attribute__((noinline)) void fn_00737fd7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00737fd7 MOV EDX,dword ptr [EDI] */
    {   /* 00737fd9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00737fdb MOV ECX,EDI */
    {   /* 00737fdd CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x737fdfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x737fddu; recomp_jump(c, 0x737fdfu); return;
}
__attribute__((noinline)) void fn_00737fdf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x17u))) & 0xffu);  /* 00737fdf MOV AL,byte ptr [ESP + 0x17] */
    {   /* 00737fe3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737fe5u; recomp_jump(c, 0x7380bcu); return; }  /* 00737fe5 JE 0x7380bc */
    c->eip = 0x737fe5u; recomp_jump(c, 0x737febu); return;
}
__attribute__((noinline)) void fn_00737feb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x2cu);  /* 00737feb LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 00737fef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00737ff0 MOV ECX,EBX */
    {   /* 00737ff2 CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x737ff7u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x737ff2u; recomp_jump(c, 0x737ff7u); return;
}
__attribute__((noinline)) void fn_00737ff7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 00737ff7 MOV EDI,dword ptr [EAX] */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00737ff9 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 00737ffd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x737fffu; recomp_jump(c, 0x73801du); return; }  /* 00737fff JE 0x73801d */
    c->eip = 0x737fffu; recomp_jump(c, 0x738001u); return;
}
__attribute__((noinline)) void fn_00738001(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00738001 MOV EBX,EAX */
    {   /* 00738003 ADD EAX,0x4 */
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
    {   /* 00738006 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00738007 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x73800du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x738007u; recomp_jump(c, 0x73800du); return;
}
__attribute__((noinline)) void fn_0073800d(X86 *RECOMP_CTX c) {
    {   /* 0073800d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73800fu; recomp_jump(c, 0x73801du); return; }  /* 0073800f JNE 0x73801d */
    c->eip = 0x73800fu; recomp_jump(c, 0x738011u); return;
}
__attribute__((noinline)) void fn_00738011(X86 *RECOMP_CTX c) {
    {   /* 00738011 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x738013u; recomp_jump(c, 0x73801du); return; }  /* 00738013 JE 0x73801d */
    c->eip = 0x738013u; recomp_jump(c, 0x738015u); return;
}
__attribute__((noinline)) void fn_00738015(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 00738015 MOV EDX,dword ptr [EBX] */
    {   /* 00738017 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00738019 MOV ECX,EBX */
    {   /* 0073801b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x73801du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73801bu; recomp_jump(c, 0x73801du); return;
}
__attribute__((noinline)) void fn_0073801d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0073801d MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0073801f MOV ECX,EDI */
    {   /* 00738021 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x738024u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x738021u; recomp_jump(c, 0x738024u); return;
}
__attribute__((noinline)) void fn_00738024(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 00738024 MOV ECX,dword ptr [EAX] */
    {   /* 00738026 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00738027 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x130u);  /* 00738028 LEA EDX,dword ptr [ESP + 0x130] */
    {   /* 0073802f PUSH 0xa3e468 */
        uint32_t v_ = 0xa3e468u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00738034 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00738035 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x73803au);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x738035u; recomp_jump(c, 0x73803au); return;
}
__attribute__((noinline)) void fn_0073803a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x138u);  /* 0073803a LEA EAX,dword ptr [ESP + 0x138] */
    {   /* 00738041 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00738042 PUSH 0xa3edc8 */
        uint32_t v_ = 0xa3edc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00738047 CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x73804cu);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x738047u; recomp_jump(c, 0x73804cu); return;
}
__attribute__((noinline)) void fn_0073804c(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0073804c MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00738050 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00738054 ADD ESP,0x18 */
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
    {   /* 00738057 CMP EDI,ECX */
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
    c->r[3] = c->r[0];  /* 00738059 MOV EBX,EAX */
    if (c->eflags_cf) { c->eip = 0x73805bu; recomp_jump(c, 0x73806bu); return; }  /* 0073805b JB 0x73806b */
    c->eip = 0x73805bu; recomp_jump(c, 0x73805du); return;
}
__attribute__((noinline)) void fn_0073805d(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0073805d MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00738061 ADD EDX,EDI */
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
    {   /* 00738063 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00738064 MOV ECX,ESI */
    {   /* 00738066 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x73806bu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x738066u; recomp_jump(c, 0x73806bu); return;
}
__attribute__((noinline)) void fn_0073806b(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0073806b MOVZX EAX,word ptr [ESI + 0xa] */
    {   /* 0073806f CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x738071u; recomp_jump(c, 0x738084u); return; }  /* 00738071 JB 0x738084 */
    c->eip = 0x738071u; recomp_jump(c, 0x738073u); return;
}
__attribute__((noinline)) void fn_00738073(X86 *RECOMP_CTX c) {
    {   /* 00738073 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[7] + 0x1u);  /* 00738075 LEA ECX,dword ptr [EDI + 0x1] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[1]));  /* 00738078 MOV word ptr [ESI + 0xa],CX */
    if (c->eflags_zf) { c->eip = 0x73807cu; recomp_jump(c, 0x7380a4u); return; }  /* 0073807c JE 0x7380a4 */
    c->eip = 0x73807cu; recomp_jump(c, 0x73807eu); return;
}
__attribute__((noinline)) void fn_0073807e(X86 *RECOMP_CTX c) {
    {   /* 0073807e INC word ptr [ESI + 0xc] */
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
    c->eip = 0x738082u; recomp_jump(c, 0x7380a4u); return;  /* 00738082 JMP 0x7380a4 */
}
__attribute__((noinline)) void fn_00738084(X86 *RECOMP_CTX c) {
    {   /* 00738084 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x738086u; recomp_jump(c, 0x738097u); return; }  /* 00738086 JE 0x738097 */
    c->eip = 0x738086u; recomp_jump(c, 0x738088u); return;
}
__attribute__((noinline)) void fn_00738088(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 00738088 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 0073808b CMP dword ptr [EDX + EDI*0x4],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x73808fu; recomp_jump(c, 0x7380a4u); return; }  /* 0073808f JNE 0x7380a4 */
    c->eip = 0x73808fu; recomp_jump(c, 0x738091u); return;
}
__attribute__((noinline)) void fn_00738091(X86 *RECOMP_CTX c) {
    {   /* 00738091 INC word ptr [ESI + 0xc] */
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
    c->eip = 0x738095u; recomp_jump(c, 0x7380a4u); return;  /* 00738095 JMP 0x7380a4 */
}
__attribute__((noinline)) void fn_00738097(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00738097 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0073809a CMP dword ptr [EAX + EDI*0x4],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x73809eu; recomp_jump(c, 0x7380a4u); return; }  /* 0073809e JE 0x7380a4 */
    c->eip = 0x73809eu; recomp_jump(c, 0x7380a0u); return;
}
__attribute__((noinline)) void fn_007380a0(X86 *RECOMP_CTX c) {
    {   /* 007380a0 DEC word ptr [ESI + 0xc] */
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
    c->eip = 0x7380a0u; recomp_jump(c, 0x7380a4u); return;
}
__attribute__((noinline)) void fn_007380a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 007380a4 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007380a7 MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + c->r[7] * 4u), (uint32_t)(c->r[3]));  /* 007380ab MOV dword ptr [ECX + EDI*0x4],EBX */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 007380ae MOV EAX,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007380b1 MOV dword ptr [ESP + 0x18],EAX */
    c->r[3] = c->r[0];  /* 007380b5 MOV EBX,EAX */
    c->eip = 0x7380b7u; recomp_jump(c, 0x737f80u); return;  /* 007380b7 JMP 0x737f80 */
}
__attribute__((noinline)) void fn_007380bc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 007380bc MOV EAX,dword ptr [ESP + 0x54] */
    {   /* 007380c0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1bcu), (uint32_t)(0xffffffffu));  /* 007380c2 MOV dword ptr [ESP + 0x1bc],0xffffffff */
    if (c->eflags_sf) { c->eip = 0x7380cdu; recomp_jump(c, 0x738104u); return; }  /* 007380cd JS 0x738104 */
    c->eip = 0x7380cdu; recomp_jump(c, 0x7380cfu); return;
}
__attribute__((noinline)) void fn_007380cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 007380cf MOV ECX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 007380d5 MOV EDX,dword ptr FS:[0x2c] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 007380dc MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 007380df MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 007380e5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7380e7u; recomp_jump(c, 0x7380efu); return; }  /* 007380e7 JNE 0x7380ef */
    c->eip = 0x7380e7u; recomp_jump(c, 0x7380e9u); return;
}
__attribute__((noinline)) void fn_007380e9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 007380e9 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x7380e9u; recomp_jump(c, 0x7380efu); return;
}
__attribute__((noinline)) void fn_007380ef(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4cu));  /* 007380ef MOV EDX,dword ptr [ESP + 0x4c] */
    {   /* 007380f3 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007380f8 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x3u);  /* 007380fa SHL EAX,0x3 */
    {   /* 007380fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007380fe PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007380ff CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x738104u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x7380ffu; recomp_jump(c, 0x738104u); return;
}
__attribute__((noinline)) void fn_00738104(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1b4u));  /* 00738104 MOV ECX,dword ptr [ESP + 0x1b4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073810b MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x1acu));  /* 00738112 MOV ECX,dword ptr [ESP + 0x1ac] */
    {   /* 00738119 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x73811eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x738119u; recomp_jump(c, 0x73811eu); return;
}
__attribute__((noinline)) void fn_0073811e(X86 *RECOMP_CTX c) {
    {   /* 0073811e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073811f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00738120 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 00738121 MOV ESP,EBP */
    {   /* 00738123 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00738124 RET 0x4 */
}
__attribute__((noinline)) void fn_00738130(X86 *RECOMP_CTX c) {
    {   /* 00738130 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00738131 MOV EBP,ESP */
    {   /* 00738133 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00738136 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00738138 PUSH 0x9895a6 */
        uint32_t v_ = 0x9895a6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0073813d MOV EAX,dword ptr FS:[0x0] */
    {   /* 00738143 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00738144 MOV dword ptr FS:[0x0],ESP */
    {   /* 0073814b SUB ESP,0x2f8 */
        uint32_t a_ = c->r[4], b_ = 0x2f8u;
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
    c->r[0] = rd32(0xad3404u);  /* 00738151 MOV EAX,dword ptr [0xad3404] */
    {   /* 00738156 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00738157 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00738158 MOV ESI,ECX */
    wr32((c->r[4] + 0x2f8u), (uint32_t)(c->r[0]));  /* 0073815a MOV dword ptr [ESP + 0x2f8],EAX */
    c->r[0] = rd32(c->r[6]);  /* 00738161 MOV EAX,dword ptr [ESI] */
    {   /* 00738163 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00738164 CALL dword ptr [EAX + 0x68] */
        uint32_t t_ = rd32((c->r[0] + 0x68u));
        c->r[4] -= 4; wr32(c->r[4], 0x738167u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x738164u; recomp_jump(c, 0x738167u); return;
}
__attribute__((noinline)) void fn_00738167(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00738167 MOV EDX,dword ptr [ESI] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00738169 MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = (c->r[4] + 0x1bu);  /* 0073816d LEA EAX,dword ptr [ESP + 0x1b] */
    {   /* 00738171 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00738172 MOV ECX,ESI */
    {   /* 00738174 CALL dword ptr [EDX + 0x74] */
        uint32_t t_ = rd32((c->r[2] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x738177u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x738174u; recomp_jump(c, 0x738177u); return;
}
__attribute__((noinline)) void fn_00738177(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 00738177 MOV EBX,dword ptr [EBP + 0x8] */
    c->r[7] = c->r[0];  /* 0073817a MOV EDI,EAX */
    {   /* 0073817c CMP dword ptr [EBX + 0x4],0x6 */
        uint32_t ad_ = (c->r[3] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x738180u; recomp_jump(c, 0x7382c6u); return; }  /* 00738180 JAE 0x7382c6 */
    c->eip = 0x738180u; recomp_jump(c, 0x738186u); return;
}
__attribute__((noinline)) void fn_00738186(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x30u);  /* 00738186 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0073818a CALL 0x737a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x73818fu);
        recomp_call(c, 0x737a10u);
    }
    c->eip = 0x73818au; recomp_jump(c, 0x73818fu); return;
}
__attribute__((noinline)) void fn_0073818f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x21cu));  /* 0073818f MOV EAX,dword ptr [EBX + 0x21c] */
    {   /* 00738195 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00738197 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00738199 PUSH 0xc0 */
        uint32_t v_ = 0xc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x3cu);  /* 0073819e LEA ECX,dword ptr [ESP + 0x3c] */
    {   /* 007381a2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007381a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x320u), (uint32_t)(0x0u));  /* 007381a4 MOV dword ptr [ESP + 0x320],0x0 */
    {   /* 007381af CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7381b2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7381afu; recomp_jump(c, 0x7381b2u); return;
}
__attribute__((noinline)) void fn_007381b2(X86 *RECOMP_CTX c) {
    {   /* 007381b2 ADD ESP,0x14 */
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
    {   /* 007381b5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7381b7u; recomp_jump(c, 0x7381d4u); return; }  /* 007381b7 JE 0x7381d4 */
    c->eip = 0x7381b7u; recomp_jump(c, 0x7381b9u); return;
}
__attribute__((noinline)) void fn_007381b9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x30u);  /* 007381b9 LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 007381bd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007381be MOV ECX,EDI */
    {   /* 007381c0 CALL 0x735340 */
        c->r[4] -= 4; wr32(c->r[4], 0x7381c5u);
        recomp_call(c, 0x735340u);
    }
    c->eip = 0x7381c0u; recomp_jump(c, 0x7381c5u); return;
}
__attribute__((noinline)) void fn_007381c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x20u));  /* 007381c5 MOV EAX,dword ptr [EDI + 0x20] */
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 007381c8 MOV ECX,dword ptr [EDI + 0x24] */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 007381cb MOV dword ptr [EDI],EAX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[1]));  /* 007381cd MOV dword ptr [EDI + 0x4],ECX */
    wr8((c->r[7] + 0x8u), (uint8_t)(0x1u));  /* 007381d0 MOV byte ptr [EDI + 0x8],0x1 */
    c->eip = 0x7381d0u; recomp_jump(c, 0x7381d4u); return;
}
bool unit_00736b40(X86* c, uint32_t va) {
    switch (va) {
    case 0x736b40: fn_00736b40(c); return true;
    case 0x736b47: fn_00736b47(c); return true;
    case 0x736b51: fn_00736b51(c); return true;
    case 0x736b56: fn_00736b56(c); return true;
    case 0x736b6b: fn_00736b6b(c); return true;
    case 0x736b6f: fn_00736b6f(c); return true;
    case 0x736b76: fn_00736b76(c); return true;
    case 0x736b7d: fn_00736b7d(c); return true;
    case 0x736b84: fn_00736b84(c); return true;
    case 0x736b8b: fn_00736b8b(c); return true;
    case 0x736b93: fn_00736b93(c); return true;
    case 0x736b97: fn_00736b97(c); return true;
    case 0x736b9e: fn_00736b9e(c); return true;
    case 0x736bad: fn_00736bad(c); return true;
    case 0x736bb1: fn_00736bb1(c); return true;
    case 0x736bb3: fn_00736bb3(c); return true;
    case 0x736bbe: fn_00736bbe(c); return true;
    case 0x736bc5: fn_00736bc5(c); return true;
    case 0x736bc9: fn_00736bc9(c); return true;
    case 0x736bd0: fn_00736bd0(c); return true;
    case 0x736bd7: fn_00736bd7(c); return true;
    case 0x736bde: fn_00736bde(c); return true;
    case 0x736be0: fn_00736be0(c); return true;
    case 0x736be8: fn_00736be8(c); return true;
    case 0x736beb: fn_00736beb(c); return true;
    case 0x736bf8: fn_00736bf8(c); return true;
    case 0x736c00: fn_00736c00(c); return true;
    case 0x736c34: fn_00736c34(c); return true;
    case 0x736c39: fn_00736c39(c); return true;
    case 0x736c3d: fn_00736c3d(c); return true;
    case 0x736c49: fn_00736c49(c); return true;
    case 0x736c4d: fn_00736c4d(c); return true;
    case 0x736c57: fn_00736c57(c); return true;
    case 0x736c62: fn_00736c62(c); return true;
    case 0x736c66: fn_00736c66(c); return true;
    case 0x736c6a: fn_00736c6a(c); return true;
    case 0x736c76: fn_00736c76(c); return true;
    case 0x736c87: fn_00736c87(c); return true;
    case 0x736c8b: fn_00736c8b(c); return true;
    case 0x736c8d: fn_00736c8d(c); return true;
    case 0x736c94: fn_00736c94(c); return true;
    case 0x736ca7: fn_00736ca7(c); return true;
    case 0x736cb1: fn_00736cb1(c); return true;
    case 0x736cb5: fn_00736cb5(c); return true;
    case 0x736cb9: fn_00736cb9(c); return true;
    case 0x736cc1: fn_00736cc1(c); return true;
    case 0x736cc9: fn_00736cc9(c); return true;
    case 0x736cd5: fn_00736cd5(c); return true;
    case 0x736cdf: fn_00736cdf(c); return true;
    case 0x736ce3: fn_00736ce3(c); return true;
    case 0x736cea: fn_00736cea(c); return true;
    case 0x736cee: fn_00736cee(c); return true;
    case 0x736cf0: fn_00736cf0(c); return true;
    case 0x736cf7: fn_00736cf7(c); return true;
    case 0x736cfe: fn_00736cfe(c); return true;
    case 0x736d00: fn_00736d00(c); return true;
    case 0x736d08: fn_00736d08(c); return true;
    case 0x736d18: fn_00736d18(c); return true;
    case 0x736d22: fn_00736d22(c); return true;
    case 0x736d26: fn_00736d26(c); return true;
    case 0x736d2a: fn_00736d2a(c); return true;
    case 0x736d32: fn_00736d32(c); return true;
    case 0x736d45: fn_00736d45(c); return true;
    case 0x736d58: fn_00736d58(c); return true;
    case 0x736d5f: fn_00736d5f(c); return true;
    case 0x736d64: fn_00736d64(c); return true;
    case 0x736d68: fn_00736d68(c); return true;
    case 0x736d6a: fn_00736d6a(c); return true;
    case 0x736d74: fn_00736d74(c); return true;
    case 0x736d82: fn_00736d82(c); return true;
    case 0x736d90: fn_00736d90(c); return true;
    case 0x736d98: fn_00736d98(c); return true;
    case 0x736da3: fn_00736da3(c); return true;
    case 0x736db0: fn_00736db0(c); return true;
    case 0x736dba: fn_00736dba(c); return true;
    case 0x736dc1: fn_00736dc1(c); return true;
    case 0x736dcd: fn_00736dcd(c); return true;
    case 0x736dd2: fn_00736dd2(c); return true;
    case 0x736de1: fn_00736de1(c); return true;
    case 0x736e10: fn_00736e10(c); return true;
    case 0x736e1b: fn_00736e1b(c); return true;
    case 0x736e27: fn_00736e27(c); return true;
    case 0x736e2e: fn_00736e2e(c); return true;
    case 0x736e34: fn_00736e34(c); return true;
    case 0x736e3a: fn_00736e3a(c); return true;
    case 0x736e40: fn_00736e40(c); return true;
    case 0x736e4a: fn_00736e4a(c); return true;
    case 0x736e4e: fn_00736e4e(c); return true;
    case 0x736e52: fn_00736e52(c); return true;
    case 0x736e5a: fn_00736e5a(c); return true;
    case 0x736e60: fn_00736e60(c); return true;
    case 0x736e70: fn_00736e70(c); return true;
    case 0x736e7b: fn_00736e7b(c); return true;
    case 0x736e80: fn_00736e80(c); return true;
    case 0x736e8a: fn_00736e8a(c); return true;
    case 0x736e91: fn_00736e91(c); return true;
    case 0x736e97: fn_00736e97(c); return true;
    case 0x736e9a: fn_00736e9a(c); return true;
    case 0x736ea3: fn_00736ea3(c); return true;
    case 0x736ea4: fn_00736ea4(c); return true;
    case 0x736eaa: fn_00736eaa(c); return true;
    case 0x736eb4: fn_00736eb4(c); return true;
    case 0x736eb8: fn_00736eb8(c); return true;
    case 0x736ebc: fn_00736ebc(c); return true;
    case 0x736ec4: fn_00736ec4(c); return true;
    case 0x736eca: fn_00736eca(c); return true;
    case 0x736ed0: fn_00736ed0(c); return true;
    case 0x736f02: fn_00736f02(c); return true;
    case 0x736f0c: fn_00736f0c(c); return true;
    case 0x736f26: fn_00736f26(c); return true;
    case 0x736f2e: fn_00736f2e(c); return true;
    case 0x736f3b: fn_00736f3b(c); return true;
    case 0x736f53: fn_00736f53(c); return true;
    case 0x736f5a: fn_00736f5a(c); return true;
    case 0x736f5f: fn_00736f5f(c); return true;
    case 0x736f61: fn_00736f61(c); return true;
    case 0x736f68: fn_00736f68(c); return true;
    case 0x736f71: fn_00736f71(c); return true;
    case 0x736f78: fn_00736f78(c); return true;
    case 0x736f7f: fn_00736f7f(c); return true;
    case 0x736f84: fn_00736f84(c); return true;
    case 0x736f86: fn_00736f86(c); return true;
    case 0x736f8f: fn_00736f8f(c); return true;
    case 0x736f94: fn_00736f94(c); return true;
    case 0x736f97: fn_00736f97(c); return true;
    case 0x736fa1: fn_00736fa1(c); return true;
    case 0x736fa5: fn_00736fa5(c); return true;
    case 0x736fb1: fn_00736fb1(c); return true;
    case 0x736fc2: fn_00736fc2(c); return true;
    case 0x736fc6: fn_00736fc6(c); return true;
    case 0x736fc8: fn_00736fc8(c); return true;
    case 0x736fcf: fn_00736fcf(c); return true;
    case 0x736fe2: fn_00736fe2(c); return true;
    case 0x736fec: fn_00736fec(c); return true;
    case 0x736ff0: fn_00736ff0(c); return true;
    case 0x736ff4: fn_00736ff4(c); return true;
    case 0x736ffc: fn_00736ffc(c); return true;
    case 0x737000: fn_00737000(c); return true;
    case 0x73700c: fn_0073700c(c); return true;
    case 0x73701c: fn_0073701c(c); return true;
    case 0x73702e: fn_0073702e(c); return true;
    case 0x73703a: fn_0073703a(c); return true;
    case 0x73703e: fn_0073703e(c); return true;
    case 0x737042: fn_00737042(c); return true;
    case 0x73704a: fn_0073704a(c); return true;
    case 0x737054: fn_00737054(c); return true;
    case 0x737060: fn_00737060(c); return true;
    case 0x737080: fn_00737080(c); return true;
    case 0x73708e: fn_0073708e(c); return true;
    case 0x737095: fn_00737095(c); return true;
    case 0x737099: fn_00737099(c); return true;
    case 0x7370a0: fn_007370a0(c); return true;
    case 0x7370a7: fn_007370a7(c); return true;
    case 0x7370ab: fn_007370ab(c); return true;
    case 0x7370b3: fn_007370b3(c); return true;
    case 0x7370b6: fn_007370b6(c); return true;
    case 0x7370b7: fn_007370b7(c); return true;
    case 0x7370c0: fn_007370c0(c); return true;
    case 0x7370f4: fn_007370f4(c); return true;
    case 0x7370fb: fn_007370fb(c); return true;
    case 0x73711f: fn_0073711f(c); return true;
    case 0x737125: fn_00737125(c); return true;
    case 0x737129: fn_00737129(c); return true;
    case 0x737135: fn_00737135(c); return true;
    case 0x737146: fn_00737146(c); return true;
    case 0x73714a: fn_0073714a(c); return true;
    case 0x73714c: fn_0073714c(c); return true;
    case 0x737153: fn_00737153(c); return true;
    case 0x737166: fn_00737166(c); return true;
    case 0x737170: fn_00737170(c); return true;
    case 0x737174: fn_00737174(c); return true;
    case 0x737178: fn_00737178(c); return true;
    case 0x737180: fn_00737180(c); return true;
    case 0x737184: fn_00737184(c); return true;
    case 0x737190: fn_00737190(c); return true;
    case 0x7371a3: fn_007371a3(c); return true;
    case 0x7371b3: fn_007371b3(c); return true;
    case 0x7371bf: fn_007371bf(c); return true;
    case 0x7371c3: fn_007371c3(c); return true;
    case 0x7371c7: fn_007371c7(c); return true;
    case 0x7371cf: fn_007371cf(c); return true;
    case 0x7371d7: fn_007371d7(c); return true;
    case 0x7371fa: fn_007371fa(c); return true;
    case 0x737220: fn_00737220(c); return true;
    case 0x73722e: fn_0073722e(c); return true;
    case 0x737235: fn_00737235(c); return true;
    case 0x737244: fn_00737244(c); return true;
    case 0x737259: fn_00737259(c); return true;
    case 0x73725a: fn_0073725a(c); return true;
    case 0x737269: fn_00737269(c); return true;
    case 0x73727e: fn_0073727e(c); return true;
    case 0x73727f: fn_0073727f(c); return true;
    case 0x73728e: fn_0073728e(c); return true;
    case 0x7372a3: fn_007372a3(c); return true;
    case 0x7372a4: fn_007372a4(c); return true;
    case 0x7372b3: fn_007372b3(c); return true;
    case 0x7372c8: fn_007372c8(c); return true;
    case 0x7372c9: fn_007372c9(c); return true;
    case 0x7372d8: fn_007372d8(c); return true;
    case 0x7372ed: fn_007372ed(c); return true;
    case 0x7372ee: fn_007372ee(c); return true;
    case 0x7372ff: fn_007372ff(c); return true;
    case 0x737316: fn_00737316(c); return true;
    case 0x737324: fn_00737324(c); return true;
    case 0x737331: fn_00737331(c); return true;
    case 0x737350: fn_00737350(c); return true;
    case 0x73735b: fn_0073735b(c); return true;
    case 0x737370: fn_00737370(c); return true;
    case 0x7373a4: fn_007373a4(c); return true;
    case 0x7373aa: fn_007373aa(c); return true;
    case 0x7373ae: fn_007373ae(c); return true;
    case 0x7373ba: fn_007373ba(c); return true;
    case 0x7373be: fn_007373be(c); return true;
    case 0x7373c8: fn_007373c8(c); return true;
    case 0x7373d0: fn_007373d0(c); return true;
    case 0x7373d4: fn_007373d4(c); return true;
    case 0x7373e0: fn_007373e0(c); return true;
    case 0x7373f1: fn_007373f1(c); return true;
    case 0x7373f5: fn_007373f5(c); return true;
    case 0x7373f7: fn_007373f7(c); return true;
    case 0x7373fe: fn_007373fe(c); return true;
    case 0x737411: fn_00737411(c); return true;
    case 0x73741b: fn_0073741b(c); return true;
    case 0x73741f: fn_0073741f(c); return true;
    case 0x737423: fn_00737423(c); return true;
    case 0x73742b: fn_0073742b(c); return true;
    case 0x737433: fn_00737433(c); return true;
    case 0x73743f: fn_0073743f(c); return true;
    case 0x73744d: fn_0073744d(c); return true;
    case 0x737454: fn_00737454(c); return true;
    case 0x737458: fn_00737458(c); return true;
    case 0x73745f: fn_0073745f(c); return true;
    case 0x737466: fn_00737466(c); return true;
    case 0x737468: fn_00737468(c); return true;
    case 0x737470: fn_00737470(c); return true;
    case 0x737480: fn_00737480(c); return true;
    case 0x73748a: fn_0073748a(c); return true;
    case 0x73748e: fn_0073748e(c); return true;
    case 0x737492: fn_00737492(c); return true;
    case 0x73749a: fn_0073749a(c); return true;
    case 0x7374a2: fn_007374a2(c); return true;
    case 0x7374a9: fn_007374a9(c); return true;
    case 0x7374ad: fn_007374ad(c); return true;
    case 0x7374b4: fn_007374b4(c); return true;
    case 0x7374c0: fn_007374c0(c); return true;
    case 0x7374c5: fn_007374c5(c); return true;
    case 0x7374c9: fn_007374c9(c); return true;
    case 0x7374d8: fn_007374d8(c); return true;
    case 0x7374dd: fn_007374dd(c); return true;
    case 0x7374ec: fn_007374ec(c); return true;
    case 0x737500: fn_00737500(c); return true;
    case 0x737509: fn_00737509(c); return true;
    case 0x737510: fn_00737510(c); return true;
    case 0x73751b: fn_0073751b(c); return true;
    case 0x737522: fn_00737522(c); return true;
    case 0x737526: fn_00737526(c); return true;
    case 0x73752b: fn_0073752b(c); return true;
    case 0x73752d: fn_0073752d(c); return true;
    case 0x737532: fn_00737532(c); return true;
    case 0x73753a: fn_0073753a(c); return true;
    case 0x737540: fn_00737540(c); return true;
    case 0x73754d: fn_0073754d(c); return true;
    case 0x737551: fn_00737551(c); return true;
    case 0x737555: fn_00737555(c); return true;
    case 0x73755e: fn_0073755e(c); return true;
    case 0x737565: fn_00737565(c); return true;
    case 0x737574: fn_00737574(c); return true;
    case 0x737576: fn_00737576(c); return true;
    case 0x737580: fn_00737580(c); return true;
    case 0x737592: fn_00737592(c); return true;
    case 0x737596: fn_00737596(c); return true;
    case 0x7375a2: fn_007375a2(c); return true;
    case 0x7375b3: fn_007375b3(c); return true;
    case 0x7375b7: fn_007375b7(c); return true;
    case 0x7375b9: fn_007375b9(c); return true;
    case 0x7375c0: fn_007375c0(c); return true;
    case 0x7375d3: fn_007375d3(c); return true;
    case 0x7375dd: fn_007375dd(c); return true;
    case 0x7375e1: fn_007375e1(c); return true;
    case 0x7375e5: fn_007375e5(c); return true;
    case 0x7375ed: fn_007375ed(c); return true;
    case 0x7375f5: fn_007375f5(c); return true;
    case 0x737601: fn_00737601(c); return true;
    case 0x73760b: fn_0073760b(c); return true;
    case 0x737617: fn_00737617(c); return true;
    case 0x73761b: fn_0073761b(c); return true;
    case 0x73761f: fn_0073761f(c); return true;
    case 0x737627: fn_00737627(c); return true;
    case 0x73762b: fn_0073762b(c); return true;
    case 0x737632: fn_00737632(c); return true;
    case 0x737636: fn_00737636(c); return true;
    case 0x73763d: fn_0073763d(c); return true;
    case 0x737644: fn_00737644(c); return true;
    case 0x73764b: fn_0073764b(c); return true;
    case 0x73764f: fn_0073764f(c); return true;
    case 0x737650: fn_00737650(c); return true;
    case 0x737657: fn_00737657(c); return true;
    case 0x73765e: fn_0073765e(c); return true;
    case 0x737660: fn_00737660(c); return true;
    case 0x737667: fn_00737667(c); return true;
    case 0x73766b: fn_0073766b(c); return true;
    case 0x737672: fn_00737672(c); return true;
    case 0x737674: fn_00737674(c); return true;
    case 0x73767b: fn_0073767b(c); return true;
    case 0x73767f: fn_0073767f(c); return true;
    case 0x737686: fn_00737686(c); return true;
    case 0x737690: fn_00737690(c); return true;
    case 0x73769a: fn_0073769a(c); return true;
    case 0x73769e: fn_0073769e(c); return true;
    case 0x7376a8: fn_007376a8(c); return true;
    case 0x7376ac: fn_007376ac(c); return true;
    case 0x7376b0: fn_007376b0(c); return true;
    case 0x7376b8: fn_007376b8(c); return true;
    case 0x7376c1: fn_007376c1(c); return true;
    case 0x7376cb: fn_007376cb(c); return true;
    case 0x7376d1: fn_007376d1(c); return true;
    case 0x7376db: fn_007376db(c); return true;
    case 0x7376df: fn_007376df(c); return true;
    case 0x7376e3: fn_007376e3(c); return true;
    case 0x7376eb: fn_007376eb(c); return true;
    case 0x7376f1: fn_007376f1(c); return true;
    case 0x7376f9: fn_007376f9(c); return true;
    case 0x737701: fn_00737701(c); return true;
    case 0x73770b: fn_0073770b(c); return true;
    case 0x73770f: fn_0073770f(c); return true;
    case 0x737713: fn_00737713(c); return true;
    case 0x73771b: fn_0073771b(c); return true;
    case 0x737727: fn_00737727(c); return true;
    case 0x737730: fn_00737730(c); return true;
    case 0x737739: fn_00737739(c); return true;
    case 0x73773f: fn_0073773f(c); return true;
    case 0x737746: fn_00737746(c); return true;
    case 0x73774d: fn_0073774d(c); return true;
    case 0x737754: fn_00737754(c); return true;
    case 0x73775c: fn_0073775c(c); return true;
    case 0x737762: fn_00737762(c); return true;
    case 0x73776f: fn_0073776f(c); return true;
    case 0x737773: fn_00737773(c); return true;
    case 0x737777: fn_00737777(c); return true;
    case 0x737780: fn_00737780(c); return true;
    case 0x737786: fn_00737786(c); return true;
    case 0x737795: fn_00737795(c); return true;
    case 0x737796: fn_00737796(c); return true;
    case 0x7377a0: fn_007377a0(c); return true;
    case 0x7377ec: fn_007377ec(c); return true;
    case 0x737820: fn_00737820(c); return true;
    case 0x737856: fn_00737856(c); return true;
    case 0x73785d: fn_0073785d(c); return true;
    case 0x73786e: fn_0073786e(c); return true;
    case 0x737878: fn_00737878(c); return true;
    case 0x73787c: fn_0073787c(c); return true;
    case 0x737880: fn_00737880(c); return true;
    case 0x737888: fn_00737888(c); return true;
    case 0x737897: fn_00737897(c); return true;
    case 0x7378b0: fn_007378b0(c); return true;
    case 0x7378d5: fn_007378d5(c); return true;
    case 0x7378db: fn_007378db(c); return true;
    case 0x7378f2: fn_007378f2(c); return true;
    case 0x737905: fn_00737905(c); return true;
    case 0x73790c: fn_0073790c(c); return true;
    case 0x737910: fn_00737910(c); return true;
    case 0x737912: fn_00737912(c); return true;
    case 0x737927: fn_00737927(c); return true;
    case 0x73792f: fn_0073792f(c); return true;
    case 0x737939: fn_00737939(c); return true;
    case 0x737944: fn_00737944(c); return true;
    case 0x737960: fn_00737960(c); return true;
    case 0x737980: fn_00737980(c); return true;
    case 0x737991: fn_00737991(c); return true;
    case 0x7379b5: fn_007379b5(c); return true;
    case 0x7379c7: fn_007379c7(c); return true;
    case 0x7379cf: fn_007379cf(c); return true;
    case 0x7379eb: fn_007379eb(c); return true;
    case 0x737a10: fn_00737a10(c); return true;
    case 0x737ab0: fn_00737ab0(c); return true;
    case 0x737af3: fn_00737af3(c); return true;
    case 0x737afe: fn_00737afe(c); return true;
    case 0x737b11: fn_00737b11(c); return true;
    case 0x737b1f: fn_00737b1f(c); return true;
    case 0x737b2c: fn_00737b2c(c); return true;
    case 0x737b35: fn_00737b35(c); return true;
    case 0x737b4c: fn_00737b4c(c); return true;
    case 0x737b5b: fn_00737b5b(c); return true;
    case 0x737b98: fn_00737b98(c); return true;
    case 0x737ba8: fn_00737ba8(c); return true;
    case 0x737bb6: fn_00737bb6(c); return true;
    case 0x737bc3: fn_00737bc3(c); return true;
    case 0x737bd1: fn_00737bd1(c); return true;
    case 0x737be1: fn_00737be1(c); return true;
    case 0x737bef: fn_00737bef(c); return true;
    case 0x737bfc: fn_00737bfc(c); return true;
    case 0x737c0e: fn_00737c0e(c); return true;
    case 0x737c1f: fn_00737c1f(c); return true;
    case 0x737c2f: fn_00737c2f(c); return true;
    case 0x737c3d: fn_00737c3d(c); return true;
    case 0x737c4a: fn_00737c4a(c); return true;
    case 0x737c5c: fn_00737c5c(c); return true;
    case 0x737c6f: fn_00737c6f(c); return true;
    case 0x737c7d: fn_00737c7d(c); return true;
    case 0x737c8a: fn_00737c8a(c); return true;
    case 0x737c9c: fn_00737c9c(c); return true;
    case 0x737caf: fn_00737caf(c); return true;
    case 0x737cbd: fn_00737cbd(c); return true;
    case 0x737cca: fn_00737cca(c); return true;
    case 0x737cdc: fn_00737cdc(c); return true;
    case 0x737cef: fn_00737cef(c); return true;
    case 0x737cfd: fn_00737cfd(c); return true;
    case 0x737d0a: fn_00737d0a(c); return true;
    case 0x737d1c: fn_00737d1c(c); return true;
    case 0x737d2f: fn_00737d2f(c); return true;
    case 0x737d3d: fn_00737d3d(c); return true;
    case 0x737d4a: fn_00737d4a(c); return true;
    case 0x737d5c: fn_00737d5c(c); return true;
    case 0x737d6f: fn_00737d6f(c); return true;
    case 0x737d7d: fn_00737d7d(c); return true;
    case 0x737d8a: fn_00737d8a(c); return true;
    case 0x737d99: fn_00737d99(c); return true;
    case 0x737dab: fn_00737dab(c); return true;
    case 0x737dbe: fn_00737dbe(c); return true;
    case 0x737dcc: fn_00737dcc(c); return true;
    case 0x737dd9: fn_00737dd9(c); return true;
    case 0x737deb: fn_00737deb(c); return true;
    case 0x737dfe: fn_00737dfe(c); return true;
    case 0x737e0c: fn_00737e0c(c); return true;
    case 0x737e19: fn_00737e19(c); return true;
    case 0x737e2b: fn_00737e2b(c); return true;
    case 0x737e3c: fn_00737e3c(c); return true;
    case 0x737e4c: fn_00737e4c(c); return true;
    case 0x737e5a: fn_00737e5a(c); return true;
    case 0x737e67: fn_00737e67(c); return true;
    case 0x737e79: fn_00737e79(c); return true;
    case 0x737e8a: fn_00737e8a(c); return true;
    case 0x737e9a: fn_00737e9a(c); return true;
    case 0x737ea8: fn_00737ea8(c); return true;
    case 0x737eb5: fn_00737eb5(c); return true;
    case 0x737ec7: fn_00737ec7(c); return true;
    case 0x737eda: fn_00737eda(c); return true;
    case 0x737ee8: fn_00737ee8(c); return true;
    case 0x737ef5: fn_00737ef5(c); return true;
    case 0x737efe: fn_00737efe(c); return true;
    case 0x737f09: fn_00737f09(c); return true;
    case 0x737f1c: fn_00737f1c(c); return true;
    case 0x737f2a: fn_00737f2a(c); return true;
    case 0x737f37: fn_00737f37(c); return true;
    case 0x737f3e: fn_00737f3e(c); return true;
    case 0x737f49: fn_00737f49(c); return true;
    case 0x737f5c: fn_00737f5c(c); return true;
    case 0x737f6a: fn_00737f6a(c); return true;
    case 0x737f77: fn_00737f77(c); return true;
    case 0x737f80: fn_00737f80(c); return true;
    case 0x737f84: fn_00737f84(c); return true;
    case 0x737f90: fn_00737f90(c); return true;
    case 0x737fa6: fn_00737fa6(c); return true;
    case 0x737fab: fn_00737fab(c); return true;
    case 0x737fb2: fn_00737fb2(c); return true;
    case 0x737fc5: fn_00737fc5(c); return true;
    case 0x737fcf: fn_00737fcf(c); return true;
    case 0x737fd3: fn_00737fd3(c); return true;
    case 0x737fd7: fn_00737fd7(c); return true;
    case 0x737fdf: fn_00737fdf(c); return true;
    case 0x737feb: fn_00737feb(c); return true;
    case 0x737ff7: fn_00737ff7(c); return true;
    case 0x738001: fn_00738001(c); return true;
    case 0x73800d: fn_0073800d(c); return true;
    case 0x738011: fn_00738011(c); return true;
    case 0x738015: fn_00738015(c); return true;
    case 0x73801d: fn_0073801d(c); return true;
    case 0x738024: fn_00738024(c); return true;
    case 0x73803a: fn_0073803a(c); return true;
    case 0x73804c: fn_0073804c(c); return true;
    case 0x73805d: fn_0073805d(c); return true;
    case 0x73806b: fn_0073806b(c); return true;
    case 0x738073: fn_00738073(c); return true;
    case 0x73807e: fn_0073807e(c); return true;
    case 0x738084: fn_00738084(c); return true;
    case 0x738088: fn_00738088(c); return true;
    case 0x738091: fn_00738091(c); return true;
    case 0x738097: fn_00738097(c); return true;
    case 0x7380a0: fn_007380a0(c); return true;
    case 0x7380a4: fn_007380a4(c); return true;
    case 0x7380bc: fn_007380bc(c); return true;
    case 0x7380cf: fn_007380cf(c); return true;
    case 0x7380e9: fn_007380e9(c); return true;
    case 0x7380ef: fn_007380ef(c); return true;
    case 0x738104: fn_00738104(c); return true;
    case 0x73811e: fn_0073811e(c); return true;
    case 0x738130: fn_00738130(c); return true;
    case 0x738167: fn_00738167(c); return true;
    case 0x738177: fn_00738177(c); return true;
    case 0x738186: fn_00738186(c); return true;
    case 0x73818f: fn_0073818f(c); return true;
    case 0x7381b2: fn_007381b2(c); return true;
    case 0x7381b9: fn_007381b9(c); return true;
    case 0x7381c5: fn_007381c5(c); return true;
    default: return false;
    }
}
