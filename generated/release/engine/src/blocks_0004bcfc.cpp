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
__attribute__((noinline)) void fn_0044bcfc(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0044bcfc RET 0x4 */
}
__attribute__((noinline)) void fn_0044bd00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0044bd00 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0044bd04 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bd06 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bd07 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44bd0cu);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x44bd07u; recomp_jump(c, 0x44bd0cu); return;
}
__attribute__((noinline)) void fn_0044bd0c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0044bd0c RET 0x4 */
}
__attribute__((noinline)) void fn_0044bd10(X86 *RECOMP_CTX c) {
    {   /* 0044bd10 SUB ESP,0xc */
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
    {   /* 0044bd13 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0044bd14 MOV EDI,ECX */
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0044bd16 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0044bd19 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x44bd1bu; recomp_jump(c, 0x44bda3u); return; }  /* 0044bd1b JE 0x44bda3 */
    c->eip = 0x44bd1bu; recomp_jump(c, 0x44bd21u); return;
}
__attribute__((noinline)) void fn_0044bd21(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0044bd21 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0044bd24 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0044bd26 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0044bd28 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x44bd29u; recomp_jump(c, 0x44bd3du); return; }  /* 0044bd29 JBE 0x44bd3d */
    c->eip = 0x44bd29u; recomp_jump(c, 0x44bd2bu); return;
}
__attribute__((noinline)) void fn_0044bd2b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[1] + 0x8u));  /* 0044bd2b MOV ESI,dword ptr [ECX + 0x8] */
    c->r[1] = c->r[6];  /* 0044bd2e MOV ECX,ESI */
    c->eip = 0x44bd2eu; recomp_jump(c, 0x44bd30u); return;
}
__attribute__((noinline)) void fn_0044bd30(X86 *RECOMP_CTX c) {
    {   /* 0044bd30 CMP dword ptr [ECX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x44bd33u; recomp_jump(c, 0x44bda8u); return; }  /* 0044bd33 JNE 0x44bda8 */
    c->eip = 0x44bd33u; recomp_jump(c, 0x44bd35u); return;
}
__attribute__((noinline)) void fn_0044bd35(X86 *RECOMP_CTX c) {
    {   /* 0044bd35 INC EAX */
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
    {   /* 0044bd36 ADD ECX,0x4 */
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
    {   /* 0044bd39 CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x44bd3bu; recomp_jump(c, 0x44bd30u); return; }  /* 0044bd3b JB 0x44bd30 */
    c->eip = 0x44bd3bu; recomp_jump(c, 0x44bd3du); return;
}
__attribute__((noinline)) void fn_0044bd3d(X86 *RECOMP_CTX c) {
    {   /* 0044bd3d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x44bd3du; recomp_jump(c, 0x44bd3fu); return;
}
__attribute__((noinline)) void fn_0044bd3f(X86 *RECOMP_CTX c) {
    {   /* 0044bd3f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0044bd41 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_zf) { c->eip = 0x44bd45u; recomp_jump(c, 0x44bd86u); return; }  /* 0044bd45 JE 0x44bd86 */
    c->eip = 0x44bd45u; recomp_jump(c, 0x44bd47u); return;
}
__attribute__((noinline)) void fn_0044bd47(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x8u);  /* 0044bd47 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0044bd4b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0044bd4c LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0044bd50 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0044bd51 MOV ECX,dword ptr [EDI + 0x8] */
    c->r[2] = (c->r[4] + 0x14u);  /* 0044bd54 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0044bd58 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0044bd59 MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 0044bd61 CALL 0x6e0fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44bd66u);
        recomp_call(c, 0x6e0fb0u);
    }
    c->eip = 0x44bd61u; recomp_jump(c, 0x44bd66u); return;
}
__attribute__((noinline)) void fn_0044bd66(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0044bd66 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0044bd6a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x44bd6cu; recomp_jump(c, 0x44bd7eu); return; }  /* 0044bd6c JE 0x44bd7e */
    c->eip = 0x44bd6cu; recomp_jump(c, 0x44bd6eu); return;
}
__attribute__((noinline)) void fn_0044bd6e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0044bd6e MOV ECX,ESI */
    {   /* 0044bd70 CALL 0x44bbb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44bd75u);
        recomp_call(c, 0x44bbb0u);
    }
    c->eip = 0x44bd70u; recomp_jump(c, 0x44bd75u); return;
}
__attribute__((noinline)) void fn_0044bd75(X86 *RECOMP_CTX c) {
    {   /* 0044bd75 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bd76 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44bd7bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x44bd76u; recomp_jump(c, 0x44bd7bu); return;
}
__attribute__((noinline)) void fn_0044bd7b(X86 *RECOMP_CTX c) {
    {   /* 0044bd7b ADD ESP,0x4 */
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
    c->eip = 0x44bd7bu; recomp_jump(c, 0x44bd7eu); return;
}
__attribute__((noinline)) void fn_0044bd7e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0044bd7e MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0044bd82 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x44bd84u; recomp_jump(c, 0x44bd47u); return; }  /* 0044bd84 JNE 0x44bd47 */
    c->eip = 0x44bd84u; recomp_jump(c, 0x44bd86u); return;
}
__attribute__((noinline)) void fn_0044bd86(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0044bd86 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0044bd89 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44bd8eu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x44bd89u; recomp_jump(c, 0x44bd8eu); return;
}
__attribute__((noinline)) void fn_0044bd8e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0044bd8e MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0044bd91 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0044bd93 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x44bd94u; recomp_jump(c, 0x44bd9cu); return; }  /* 0044bd94 JE 0x44bd9c */
    c->eip = 0x44bd94u; recomp_jump(c, 0x44bd96u); return;
}
__attribute__((noinline)) void fn_0044bd96(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0044bd96 MOV EAX,dword ptr [ECX] */
    {   /* 0044bd98 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bd9a CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x44bd9cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44bd9au; recomp_jump(c, 0x44bd9cu); return;
}
__attribute__((noinline)) void fn_0044bd9c(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x8u), (uint32_t)(0x0u));  /* 0044bd9c MOV dword ptr [EDI + 0x8],0x0 */
    c->eip = 0x44bd9cu; recomp_jump(c, 0x44bda3u); return;
}
__attribute__((noinline)) void fn_0044bda3(X86 *RECOMP_CTX c) {
    {   /* 0044bda3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0044bda4 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0044bda7 RET */
}
__attribute__((noinline)) void fn_0044bda8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[0] * 4u));  /* 0044bda8 MOV EAX,dword ptr [ESI + EAX*0x4] */
    c->eip = 0x44bdabu; recomp_jump(c, 0x44bd3fu); return;  /* 0044bdab JMP 0x44bd3f */
}
__attribute__((noinline)) void fn_0044bdb0(X86 *RECOMP_CTX c) {
    {   /* 0044bdb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0044bdb1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x25cu));  /* 0044bdb3 MOV EAX,dword ptr [ESI + 0x25c] */
    c->r[1] = rd32((c->r[6] + 0x23cu));  /* 0044bdb9 MOV ECX,dword ptr [ESI + 0x23c] */
    {   /* 0044bdbf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bdc0 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x260u), (uint32_t)(c->r[7]));  /* 0044bdc2 MOV dword ptr [ESI + 0x260],EDI */
    wr32((c->r[6] + 0x264u), (uint32_t)(c->r[7]));  /* 0044bdc8 MOV dword ptr [ESI + 0x264],EDI */
    c->r[2] = rd32(0xab2408u);  /* 0044bdce MOV EDX,dword ptr [0xab2408] */
    {   /* 0044bdd4 ADD EAX,0x14 */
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
    {   /* 0044bdd7 CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x44bdd9u; recomp_jump(c, 0x44bde7u); return; }  /* 0044bdd9 JE 0x44bde7 */
    c->eip = 0x44bdd9u; recomp_jump(c, 0x44bddbu); return;
}
__attribute__((noinline)) void fn_0044bddb(X86 *RECOMP_CTX c) {
    {   /* 0044bddb TEST dword ptr [ESI + 0x244],0x40000 */
        uint32_t r_ = (rd32((c->r[6] + 0x244u)) & 0x40000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x44bde5u; recomp_jump(c, 0x44bdf9u); return; }  /* 0044bde5 JNE 0x44bdf9 */
    c->eip = 0x44bde5u; recomp_jump(c, 0x44bde7u); return;
}
__attribute__((noinline)) void fn_0044bde7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0044bde7 MOV ECX,dword ptr [ESI + 0x10] */
    c->r[2] = rd32(c->r[1]);  /* 0044bdea MOV EDX,dword ptr [ECX] */
    {   /* 0044bdec PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xa3b72cu);  /* 0044bded MOV EBX,dword ptr [0xa3b72c] */
    {   /* 0044bdf3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bdf4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bdf5 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x44bdf8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44bdf5u; recomp_jump(c, 0x44bdf8u); return;
}
__attribute__((noinline)) void fn_0044bdf8(X86 *RECOMP_CTX c) {
    {   /* 0044bdf8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x44bdf8u; recomp_jump(c, 0x44bdf9u); return;
}
__attribute__((noinline)) void fn_0044bdf9(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x250u), (uint32_t)(c->r[7]));  /* 0044bdf9 MOV dword ptr [ESI + 0x250],EDI */
    wr32((c->r[6] + 0x254u), (uint32_t)(c->r[7]));  /* 0044bdff MOV dword ptr [ESI + 0x254],EDI */
    {   /* 0044be05 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = c->r[6];  /* 0044be06 MOV ECX,ESI */
    {   /* 0044be08 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x44be09u; recomp_jump(c, 0x44b9d0u); return;  /* 0044be09 JMP 0x44b9d0 */
}
__attribute__((noinline)) void fn_0044be10(X86 *RECOMP_CTX c) {
    {   /* 0044be10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0044be11 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x23cu));  /* 0044be13 MOV EAX,dword ptr [ESI + 0x23c] */
    {   /* 0044be19 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x44be1bu; recomp_jump(c, 0x44be45u); return; }  /* 0044be1b JNE 0x44be45 */
    c->eip = 0x44be1bu; recomp_jump(c, 0x44be1du); return;
}
__attribute__((noinline)) void fn_0044be1d(X86 *RECOMP_CTX c) {
    {   /* 0044be1d CALL 0x44acc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44be22u);
        recomp_call(c, 0x44acc0u);
    }
    c->eip = 0x44be1du; recomp_jump(c, 0x44be22u); return;
}
__attribute__((noinline)) void fn_0044be22(X86 *RECOMP_CTX c) {
    {   /* 0044be22 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x44be24u; recomp_jump(c, 0x44be2au); return; }  /* 0044be24 JNE 0x44be2a */
    c->eip = 0x44be24u; recomp_jump(c, 0x44be26u); return;
}
__attribute__((noinline)) void fn_0044be26(X86 *RECOMP_CTX c) {
    {   /* 0044be26 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0044be28 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0044be29 RET */
}
__attribute__((noinline)) void fn_0044be2a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0044be2a MOV ECX,ESI */
    wr32((c->r[6] + 0x250u), (uint32_t)(0x0u));  /* 0044be2c MOV dword ptr [ESI + 0x250],0x0 */
    wr32((c->r[6] + 0x254u), (uint32_t)(0x0u));  /* 0044be36 MOV dword ptr [ESI + 0x254],0x0 */
    {   /* 0044be40 CALL 0x44b9d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44be45u);
        recomp_call(c, 0x44b9d0u);
    }
    c->eip = 0x44be40u; recomp_jump(c, 0x44be45u); return;
}
__attribute__((noinline)) void fn_0044be45(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x23cu));  /* 0044be45 MOV EAX,dword ptr [ESI + 0x23c] */
    {   /* 0044be4b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044be4c CALL 0x4657c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44be51u);
        recomp_call(c, 0x4657c0u);
    }
    c->eip = 0x44be4cu; recomp_jump(c, 0x44be51u); return;
}
__attribute__((noinline)) void fn_0044be51(X86 *RECOMP_CTX c) {
    {   /* 0044be51 ADD ESP,0x4 */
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
    {   /* 0044be54 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0044be55 RET */
}
__attribute__((noinline)) void fn_0044be60(X86 *RECOMP_CTX c) {
    {   /* 0044be60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0044be61 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x23cu));  /* 0044be63 MOV EAX,dword ptr [ESI + 0x23c] */
    {   /* 0044be69 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044be6a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0044be6c CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x44be6eu; recomp_jump(c, 0x44be90u); return; }  /* 0044be6e JNE 0x44be90 */
    c->eip = 0x44be6eu; recomp_jump(c, 0x44be70u); return;
}
__attribute__((noinline)) void fn_0044be70(X86 *RECOMP_CTX c) {
    {   /* 0044be70 CALL 0x44acc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44be75u);
        recomp_call(c, 0x44acc0u);
    }
    c->eip = 0x44be70u; recomp_jump(c, 0x44be75u); return;
}
__attribute__((noinline)) void fn_0044be75(X86 *RECOMP_CTX c) {
    {   /* 0044be75 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x44be77u; recomp_jump(c, 0x44be7du); return; }  /* 0044be77 JNE 0x44be7d */
    c->eip = 0x44be77u; recomp_jump(c, 0x44be79u); return;
}
__attribute__((noinline)) void fn_0044be79(X86 *RECOMP_CTX c) {
    {   /* 0044be79 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x44be7bu; recomp_jump(c, 0x44be9fu); return;  /* 0044be7b JMP 0x44be9f */
}
__attribute__((noinline)) void fn_0044be7d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0044be7d MOV ECX,ESI */
    wr32((c->r[6] + 0x250u), (uint32_t)(c->r[7]));  /* 0044be7f MOV dword ptr [ESI + 0x250],EDI */
    wr32((c->r[6] + 0x254u), (uint32_t)(c->r[7]));  /* 0044be85 MOV dword ptr [ESI + 0x254],EDI */
    {   /* 0044be8b CALL 0x44b9d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44be90u);
        recomp_call(c, 0x44b9d0u);
    }
    c->eip = 0x44be8bu; recomp_jump(c, 0x44be90u); return;
}
__attribute__((noinline)) void fn_0044be90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x23cu));  /* 0044be90 MOV EAX,dword ptr [ESI + 0x23c] */
    {   /* 0044be96 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044be97 CALL 0x4657c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44be9cu);
        recomp_call(c, 0x4657c0u);
    }
    c->eip = 0x44be97u; recomp_jump(c, 0x44be9cu); return;
}
__attribute__((noinline)) void fn_0044be9c(X86 *RECOMP_CTX c) {
    {   /* 0044be9c ADD ESP,0x4 */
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
    c->eip = 0x44be9cu; recomp_jump(c, 0x44be9fu); return;
}
__attribute__((noinline)) void fn_0044be9f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0044be9f MOV EDI,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0044bea3 MOV ECX,dword ptr [EDI + 0x8] */
    c->r[1] = shr32_f(c, c->r[1], 0xeu);  /* 0044bea6 SHR ECX,0xe */
    {   /* 0044bea9 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[7] + 0x4u), (uint8_t)((uint8_t)c->r[0]));  /* 0044beac MOV byte ptr [EDI + 0x4],AL */
    if (c->eflags_zf) { c->eip = 0x44beafu; recomp_jump(c, 0x44bec2u); return; }  /* 0044beaf JE 0x44bec2 */
    c->eip = 0x44beafu; recomp_jump(c, 0x44beb1u); return;
}
__attribute__((noinline)) void fn_0044beb1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x244u));  /* 0044beb1 MOV EDX,dword ptr [ESI + 0x244] */
    {   /* 0044beb7 OR EDX,0x4000 */
        uint32_t r_ = (c->r[2] | 0x4000u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[2]));  /* 0044bebd MOV dword ptr [EDI + 0x8],EDX */
    c->eip = 0x44bec0u; recomp_jump(c, 0x44becbu); return;  /* 0044bec0 JMP 0x44becb */
}
__attribute__((noinline)) void fn_0044bec2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x244u));  /* 0044bec2 MOV EAX,dword ptr [ESI + 0x244] */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[0]));  /* 0044bec8 MOV dword ptr [EDI + 0x8],EAX */
    c->eip = 0x44bec8u; recomp_jump(c, 0x44becbu); return;
}
__attribute__((noinline)) void fn_0044becb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x248u));  /* 0044becb MOV ECX,dword ptr [ESI + 0x248] */
    {   /* 0044bed1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bed3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0044bed4 MOV ECX,EDI */
    {   /* 0044bed6 CALL 0x465fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44bedbu);
        recomp_call(c, 0x465fd0u);
    }
    c->eip = 0x44bed6u; recomp_jump(c, 0x44bedbu); return;
}
__attribute__((noinline)) void fn_0044bedb(X86 *RECOMP_CTX c) {
    {   /* 0044bedb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0044bedc MOV ECX,EDI */
    {   /* 0044bede CALL 0x465ac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44bee3u);
        recomp_call(c, 0x465ac0u);
    }
    c->eip = 0x44bedeu; recomp_jump(c, 0x44bee3u); return;
}
__attribute__((noinline)) void fn_0044bee3(X86 *RECOMP_CTX c) {
    {   /* 0044bee3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0044bee4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0044bee5 RET 0x4 */
}
__attribute__((noinline)) void fn_0044bef0(X86 *RECOMP_CTX c) {
    {   /* 0044bef0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0044bef1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0044bef5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x44bef5u; recomp_jump(c, 0x44bef6u); return;
}
__attribute__((noinline)) void fn_0044bef6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0044bef6 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0044bef9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x44befbu; recomp_jump(c, 0x44bf02u); return; }  /* 0044befb JNE 0x44bf02 */
    c->eip = 0x44befbu; recomp_jump(c, 0x44befdu); return;
}
__attribute__((noinline)) void fn_0044befd(X86 *RECOMP_CTX c) {
    {   /* 0044befd CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x44bf00u; recomp_jump(c, 0x44bf3cu); return; }  /* 0044bf00 JE 0x44bf3c */
    c->eip = 0x44bf00u; recomp_jump(c, 0x44bf02u); return;
}
__attribute__((noinline)) void fn_0044bf02(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0044bf02 MOV EDI,dword ptr [ESI] */
    {   /* 0044bf04 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x44bf06u; recomp_jump(c, 0x44bf18u); return; }  /* 0044bf06 JE 0x44bf18 */
    c->eip = 0x44bf06u; recomp_jump(c, 0x44bf08u); return;
}
__attribute__((noinline)) void fn_0044bf08(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0044bf08 MOV ECX,EDI */
    {   /* 0044bf0a CALL 0x44bbb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44bf0fu);
        recomp_call(c, 0x44bbb0u);
    }
    c->eip = 0x44bf0au; recomp_jump(c, 0x44bf0fu); return;
}
__attribute__((noinline)) void fn_0044bf0f(X86 *RECOMP_CTX c) {
    {   /* 0044bf0f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bf10 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44bf15u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x44bf10u; recomp_jump(c, 0x44bf15u); return;
}
__attribute__((noinline)) void fn_0044bf15(X86 *RECOMP_CTX c) {
    {   /* 0044bf15 ADD ESP,0x4 */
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
    c->eip = 0x44bf15u; recomp_jump(c, 0x44bf18u); return;
}
__attribute__((noinline)) void fn_0044bf18(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0044bf18 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0044bf1b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x44bf1du; recomp_jump(c, 0x44bf34u); return; }  /* 0044bf1d JE 0x44bf34 */
    c->eip = 0x44bf1du; recomp_jump(c, 0x44bf1fu); return;
}
__attribute__((noinline)) void fn_0044bf1f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0044bf1f MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0044bf22 MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32(c->r[0]);  /* 0044bf25 MOV EDX,dword ptr [EAX] */
    {   /* 0044bf27 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0044bf28 MOV dword ptr [ESI],EDX */
    {   /* 0044bf2a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44bf2fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x44bf2au; recomp_jump(c, 0x44bf2fu); return;
}
__attribute__((noinline)) void fn_0044bf2f(X86 *RECOMP_CTX c) {
    {   /* 0044bf2f ADD ESP,0x4 */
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
    c->eip = 0x44bf32u; recomp_jump(c, 0x44bef6u); return;  /* 0044bf32 JMP 0x44bef6 */
}
__attribute__((noinline)) void fn_0044bf34(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 0044bf34 MOV dword ptr [ESI],0x0 */
    c->eip = 0x44bf3au; recomp_jump(c, 0x44bef6u); return;  /* 0044bf3a JMP 0x44bef6 */
}
__attribute__((noinline)) void fn_0044bf3c(X86 *RECOMP_CTX c) {
    {   /* 0044bf3c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0044bf3d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0044bf3e RET */
}
__attribute__((noinline)) void fn_0044bf40(X86 *RECOMP_CTX c) {
    {   /* 0044bf40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0044bf41 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0044bf43 MOV ECX,dword ptr [ESI + 0x10] */
    {   /* 0044bf46 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x44bf48u; recomp_jump(c, 0x44bf58u); return; }  /* 0044bf48 JE 0x44bf58 */
    c->eip = 0x44bf48u; recomp_jump(c, 0x44bf4au); return;
}
__attribute__((noinline)) void fn_0044bf4a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xa3b72cu);  /* 0044bf4a MOV EDX,dword ptr [0xa3b72c] */
    c->r[0] = rd32(c->r[1]);  /* 0044bf50 MOV EAX,dword ptr [ECX] */
    {   /* 0044bf52 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bf53 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bf55 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x44bf58u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44bf55u; recomp_jump(c, 0x44bf58u); return;
}
__attribute__((noinline)) void fn_0044bf58(X86 *RECOMP_CTX c) {
    {   /* 0044bf58 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x25cu), (uint32_t)(0x0u));  /* 0044bf5a MOV dword ptr [ESI + 0x25c],0x0 */
    wr32((c->r[6] + 0x260u), (uint32_t)(0x0u));  /* 0044bf64 MOV dword ptr [ESI + 0x260],0x0 */
    wr32((c->r[6] + 0x264u), (uint32_t)(0x0u));  /* 0044bf6e MOV dword ptr [ESI + 0x264],0x0 */
    c->r[1] = (c->r[6] + 0x23cu);  /* 0044bf78 LEA ECX,dword ptr [ESI + 0x23c] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0044bf7e MOV dword ptr [ECX],EAX */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0044bf80 MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0044bf83 MOV dword ptr [ECX + 0x8],EAX */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 0044bf86 MOV dword ptr [ECX + 0xc],EAX */
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[0]));  /* 0044bf89 MOV dword ptr [ECX + 0x10],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x8u))) & 0xffu);  /* 0044bf8c MOV AL,byte ptr [ESP + 0x8] */
    {   /* 0044bf90 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x44bf92u; recomp_jump(c, 0x44bf9bu); return; }  /* 0044bf92 JE 0x44bf9b */
    c->eip = 0x44bf92u; recomp_jump(c, 0x44bf94u); return;
}
__attribute__((noinline)) void fn_0044bf94(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0044bf94 MOV ECX,ESI */
    {   /* 0044bf96 CALL 0x44be10 */
        c->r[4] -= 4; wr32(c->r[4], 0x44bf9bu);
        recomp_call(c, 0x44be10u);
    }
    c->eip = 0x44bf96u; recomp_jump(c, 0x44bf9bu); return;
}
__attribute__((noinline)) void fn_0044bf9b(X86 *RECOMP_CTX c) {
    {   /* 0044bf9b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0044bf9c RET 0x4 */
}
__attribute__((noinline)) void fn_0044bfa0(X86 *RECOMP_CTX c) {
    {   /* 0044bfa0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bfa1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bfa2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0044bfa3 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x23cu));  /* 0044bfa5 MOV EAX,dword ptr [ESI + 0x23c] */
    {   /* 0044bfab CMP EAX,dword ptr [0xab2408] */
        uint32_t a_ = c->r[0], b_ = rd32(0xab2408u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[6] + 0x23cu);  /* 0044bfb1 LEA EBX,dword ptr [ESI + 0x23c] */
    {   /* 0044bfb7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x25cu));  /* 0044bfb8 MOV EDI,dword ptr [ESI + 0x25c] */
    if (c->eflags_zf) { c->eip = 0x44bfbeu; recomp_jump(c, 0x44bfdau); return; }  /* 0044bfbe JE 0x44bfda */
    c->eip = 0x44bfbeu; recomp_jump(c, 0x44bfc0u); return;
}
__attribute__((noinline)) void fn_0044bfc0(X86 *RECOMP_CTX c) {
    {   /* 0044bfc0 CMP EAX,dword ptr [0xab2720] */
        uint32_t a_ = c->r[0], b_ = rd32(0xab2720u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x44bfc6u; recomp_jump(c, 0x44bfdau); return; }  /* 0044bfc6 JE 0x44bfda */
    c->eip = 0x44bfc6u; recomp_jump(c, 0x44bfc8u); return;
}
__attribute__((noinline)) void fn_0044bfc8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x240u));  /* 0044bfc8 MOV EAX,dword ptr [ESI + 0x240] */
    c->r[1] = (c->r[0] + c->r[7] + 0x14u);  /* 0044bfce LEA ECX,dword ptr [EAX + EDI*0x1 + 0x14] */
    wr32((c->r[6] + 0x25cu), (uint32_t)(c->r[1]));  /* 0044bfd2 MOV dword ptr [ESI + 0x25c],ECX */
    c->eip = 0x44bfd8u; recomp_jump(c, 0x44bfe3u); return;  /* 0044bfd8 JMP 0x44bfe3 */
}
__attribute__((noinline)) void fn_0044bfda(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x14u);  /* 0044bfda LEA EDX,dword ptr [EDI + 0x14] */
    wr32((c->r[6] + 0x25cu), (uint32_t)(c->r[2]));  /* 0044bfdd MOV dword ptr [ESI + 0x25c],EDX */
    c->eip = 0x44bfddu; recomp_jump(c, 0x44bfe3u); return;
}
__attribute__((noinline)) void fn_0044bfe3(X86 *RECOMP_CTX c) {
    {   /* 0044bfe3 CMP dword ptr [ESI + 0x25c],EDI */
        uint32_t ad_ = (c->r[6] + 0x25cu);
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x44bfe9u; recomp_jump(c, 0x44c01du); return; }  /* 0044bfe9 JA 0x44c01d */
    c->eip = 0x44bfe9u; recomp_jump(c, 0x44bfebu); return;
}
__attribute__((noinline)) void fn_0044bfeb(X86 *RECOMP_CTX c) {
    {   /* 0044bfeb PUSH 0x611 */
        uint32_t v_ = 0x611u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bff0 PUSH 0x9f4788 */
        uint32_t v_ = 0x9f4788u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bff5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044bff7 CALL 0x818730 */
        c->r[4] -= 4; wr32(c->r[4], 0x44bffcu);
        recomp_call(c, 0x818730u);
    }
    c->eip = 0x44bff7u; recomp_jump(c, 0x44bffcu); return;
}
__attribute__((noinline)) void fn_0044bffc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x25cu));  /* 0044bffc MOV EAX,dword ptr [ESI + 0x25c] */
    {   /* 0044c002 ADD ESP,0xc */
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
    {   /* 0044c005 CMP EAX,EDI */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x44c007u; recomp_jump(c, 0x44c01du); return; }  /* 0044c007 JA 0x44c01d */
    c->eip = 0x44c007u; recomp_jump(c, 0x44c009u); return;
}
__attribute__((noinline)) void fn_0044c009(X86 *RECOMP_CTX c) {
    {   /* 0044c009 PUSH 0x613 */
        uint32_t v_ = 0x613u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c00e PUSH 0x9f4788 */
        uint32_t v_ = 0x9f4788u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c013 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c015 CALL 0x818730 */
        c->r[4] -= 4; wr32(c->r[4], 0x44c01au);
        recomp_call(c, 0x818730u);
    }
    c->eip = 0x44c015u; recomp_jump(c, 0x44c01au); return;
}
__attribute__((noinline)) void fn_0044c01a(X86 *RECOMP_CTX c) {
    {   /* 0044c01a ADD ESP,0xc */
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
    c->eip = 0x44c01au; recomp_jump(c, 0x44c01du); return;
}
__attribute__((noinline)) void fn_0044c01d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x25cu));  /* 0044c01d MOV EAX,dword ptr [ESI + 0x25c] */
    {   /* 0044c023 CMP EAX,dword ptr [ESI + 0x258] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[6] + 0x258u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x44c029u; recomp_jump(c, 0x44c042u); return; }  /* 0044c029 JB 0x44c042 */
    c->eip = 0x44c029u; recomp_jump(c, 0x44c02bu); return;
}
__attribute__((noinline)) void fn_0044c02b(X86 *RECOMP_CTX c) {
    {   /* 0044c02b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[3], (uint32_t)(c->r[0]));  /* 0044c02d MOV dword ptr [EBX],EAX */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[0]));  /* 0044c02f MOV dword ptr [EBX + 0x4],EAX */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[0]));  /* 0044c032 MOV dword ptr [EBX + 0x8],EAX */
    wr32((c->r[3] + 0xcu), (uint32_t)(c->r[0]));  /* 0044c035 MOV dword ptr [EBX + 0xc],EAX */
    {   /* 0044c038 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[3] + 0x10u), (uint32_t)(c->r[0]));  /* 0044c039 MOV dword ptr [EBX + 0x10],EAX */
    {   /* 0044c03c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0044c03d XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0044c03f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0044c040 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0044c041 RET */
}
__attribute__((noinline)) void fn_0044c042(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xa3b72cu);  /* 0044c042 MOV EDI,dword ptr [0xa3b72c] */
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0044c048 MOV ECX,dword ptr [ESI + 0x10] */
    c->r[2] = rd32(c->r[1]);  /* 0044c04b MOV EDX,dword ptr [ECX] */
    {   /* 0044c04d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c04e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c04f CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x44c052u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c04fu; recomp_jump(c, 0x44c052u); return;
}
__attribute__((noinline)) void fn_0044c052(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0044c052 MOV EAX,dword ptr [ESI + 0x10] */
    c->r[1] = rd32((c->r[0] + 0x30u));  /* 0044c055 MOV ECX,dword ptr [EAX + 0x30] */
    {   /* 0044c058 CMP ECX,-0x1 */
        uint32_t a_ = c->r[1], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x44c05bu; recomp_jump(c, 0x44c061u); return; }  /* 0044c05b JE 0x44c061 */
    c->eip = 0x44c05bu; recomp_jump(c, 0x44c05du); return;
}
__attribute__((noinline)) void fn_0044c05d(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0044c05d MOV EAX,ECX */
    c->eip = 0x44c05fu; recomp_jump(c, 0x44c067u); return;  /* 0044c05f JMP 0x44c067 */
}
__attribute__((noinline)) void fn_0044c061(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x148u));  /* 0044c061 MOV EAX,dword ptr [EAX + 0x148] */
    c->eip = 0x44c061u; recomp_jump(c, 0x44c067u); return;
}
__attribute__((noinline)) void fn_0044c067(X86 *RECOMP_CTX c) {
    {   /* 0044c067 CMP EAX,-0x1 */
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
    wr32((c->r[6] + 0x25cu), (uint32_t)(c->r[0]));  /* 0044c06a MOV dword ptr [ESI + 0x25c],EAX */
    if (!c->eflags_zf) { c->eip = 0x44c070u; recomp_jump(c, 0x44c0b8u); return; }  /* 0044c070 JNE 0x44c0b8 */
    c->eip = 0x44c070u; recomp_jump(c, 0x44c072u); return;
}
__attribute__((noinline)) void fn_0044c072(X86 *RECOMP_CTX c) {
    {   /* 0044c072 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c074 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0044c076 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0044c07a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c07b PUSH 0x400 */
        uint32_t v_ = 0x400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c080 CALL dword ptr [0x9eb110] */
        uint32_t t_ = rd32(0x9eb110u);
        c->r[4] -= 4; wr32(c->r[4], 0x44c086u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c080u; recomp_jump(c, 0x44c086u); return;
}
__attribute__((noinline)) void fn_0044c086(X86 *RECOMP_CTX c) {
    {   /* 0044c086 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c087 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c089 PUSH 0x1300 */
        uint32_t v_ = 0x1300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c08e CALL dword ptr [0x9eb14c] */
        uint32_t t_ = rd32(0x9eb14cu);
        c->r[4] -= 4; wr32(c->r[4], 0x44c094u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c08eu; recomp_jump(c, 0x44c094u); return;
}
__attribute__((noinline)) void fn_0044c094(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0044c094 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0044c098 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c099 PUSH 0x9f4b28 */
        uint32_t v_ = 0x9f4b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c09e CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44c0a3u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x44c09eu; recomp_jump(c, 0x44c0a3u); return;
}
__attribute__((noinline)) void fn_0044c0a3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0044c0a3 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0044c0a7 ADD ESP,0x8 */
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
    {   /* 0044c0aa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c0ab CALL dword ptr [0x9eb148] */
        uint32_t t_ = rd32(0x9eb148u);
        c->r[4] -= 4; wr32(c->r[4], 0x44c0b1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c0abu; recomp_jump(c, 0x44c0b1u); return;
}
__attribute__((noinline)) void fn_0044c0b1(X86 *RECOMP_CTX c) {
    {   /* 0044c0b1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0044c0b2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0044c0b3 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0044c0b5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0044c0b6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0044c0b7 RET */
}
__attribute__((noinline)) void fn_0044c0b8(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x260u), (uint32_t)(0x0u));  /* 0044c0b8 MOV dword ptr [ESI + 0x260],0x0 */
    wr32((c->r[6] + 0x264u), (uint32_t)(0x0u));  /* 0044c0c2 MOV dword ptr [ESI + 0x264],0x0 */
    {   /* 0044c0cc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[3];  /* 0044c0ce MOV ECX,EBX */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0044c0d0 MOV dword ptr [ECX],EAX */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0044c0d2 MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0044c0d5 MOV dword ptr [ECX + 0x8],EAX */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 0044c0d8 MOV dword ptr [ECX + 0xc],EAX */
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[0]));  /* 0044c0db MOV dword ptr [ECX + 0x10],EAX */
    c->r[1] = c->r[6];  /* 0044c0de MOV ECX,ESI */
    {   /* 0044c0e0 CALL 0x44be10 */
        c->r[4] -= 4; wr32(c->r[4], 0x44c0e5u);
        recomp_call(c, 0x44be10u);
    }
    c->eip = 0x44c0e0u; recomp_jump(c, 0x44c0e5u); return;
}
__attribute__((noinline)) void fn_0044c0e5(X86 *RECOMP_CTX c) {
    {   /* 0044c0e5 CMP dword ptr [EBX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x44c0e8u; recomp_jump(c, 0x44c109u); return; }  /* 0044c0e8 JNE 0x44c109 */
    c->eip = 0x44c0e8u; recomp_jump(c, 0x44c0eau); return;
}
__attribute__((noinline)) void fn_0044c0ea(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x25cu));  /* 0044c0ea MOV EDX,dword ptr [ESI + 0x25c] */
    {   /* 0044c0f0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c0f1 ADD ESI,0x1c */
        uint32_t a_ = c->r[6], b_ = 0x1cu;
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
    {   /* 0044c0f4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c0f5 PUSH 0x9f4ae0 */
        uint32_t v_ = 0x9f4ae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c0fa CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44c0ffu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x44c0fau; recomp_jump(c, 0x44c0ffu); return;
}
__attribute__((noinline)) void fn_0044c0ff(X86 *RECOMP_CTX c) {
    {   /* 0044c0ff ADD ESP,0xc */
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
    {   /* 0044c102 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0044c103 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0044c104 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0044c106 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0044c107 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0044c108 RET */
}
__attribute__((noinline)) void fn_0044c109(X86 *RECOMP_CTX c) {
    {   /* 0044c109 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0044c10a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0044c10b MOV AL,0x1 */
    {   /* 0044c10d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0044c10e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0044c10f RET */
}
__attribute__((noinline)) void fn_0044c110(X86 *RECOMP_CTX c) {
    {   /* 0044c110 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0044c111 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x414u));  /* 0044c113 MOV EAX,dword ptr [ESI + 0x414] */
    {   /* 0044c119 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c11a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0044c11c CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x44c11eu; recomp_jump(c, 0x44c137u); return; }  /* 0044c11e JE 0x44c137 */
    c->eip = 0x44c11eu; recomp_jump(c, 0x44c120u); return;
}
__attribute__((noinline)) void fn_0044c120(X86 *RECOMP_CTX c) {
    {   /* 0044c120 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 0044c121 MOV ECX,0xaae940 */
    {   /* 0044c126 CALL 0x401dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44c12bu);
        recomp_call(c, 0x401dd0u);
    }
    c->eip = 0x44c126u; recomp_jump(c, 0x44c12bu); return;
}
__attribute__((noinline)) void fn_0044c12b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x414u), (uint32_t)(c->r[7]));  /* 0044c12b MOV dword ptr [ESI + 0x414],EDI */
    wr32((c->r[6] + 0x418u), (uint32_t)(c->r[7]));  /* 0044c131 MOV dword ptr [ESI + 0x418],EDI */
    c->eip = 0x44c131u; recomp_jump(c, 0x44c137u); return;
}
__attribute__((noinline)) void fn_0044c137(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0044c137 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0044c13b CMP EAX,dword ptr [ESI + 0x258] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[6] + 0x258u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x25cu), (uint32_t)(c->r[0]));  /* 0044c141 MOV dword ptr [ESI + 0x25c],EAX */
    if (c->eflags_cf) { c->eip = 0x44c147u; recomp_jump(c, 0x44c166u); return; }  /* 0044c147 JB 0x44c166 */
    c->eip = 0x44c147u; recomp_jump(c, 0x44c149u); return;
}
__attribute__((noinline)) void fn_0044c149(X86 *RECOMP_CTX c) {
    {   /* 0044c149 ADD ESI,0x23c */
        uint32_t a_ = c->r[6], b_ = 0x23cu;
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
    {   /* 0044c14f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0044c151 MOV dword ptr [ESI],EAX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0044c153 MOV dword ptr [ESI + 0x4],EAX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0044c156 MOV dword ptr [ESI + 0x8],EAX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0044c159 MOV dword ptr [ESI + 0xc],EAX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0044c15c MOV dword ptr [ESI + 0x10],EAX */
    {   /* 0044c15f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0044c160 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0044c162 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0044c163 RET 0x4 */
}
__attribute__((noinline)) void fn_0044c166(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0044c166 MOV ECX,dword ptr [ESI + 0x10] */
    c->r[2] = rd32(c->r[1]);  /* 0044c169 MOV EDX,dword ptr [ECX] */
    {   /* 0044c16b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xa3b72cu);  /* 0044c16c MOV EBX,dword ptr [0xa3b72c] */
    {   /* 0044c172 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c173 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c174 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x44c177u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c174u; recomp_jump(c, 0x44c177u); return;
}
__attribute__((noinline)) void fn_0044c177(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0044c177 MOV EAX,dword ptr [ESI + 0x10] */
    c->r[1] = rd32((c->r[0] + 0x30u));  /* 0044c17a MOV ECX,dword ptr [EAX + 0x30] */
    {   /* 0044c17d CMP ECX,-0x1 */
        uint32_t a_ = c->r[1], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0044c180 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x44c181u; recomp_jump(c, 0x44c187u); return; }  /* 0044c181 JE 0x44c187 */
    c->eip = 0x44c181u; recomp_jump(c, 0x44c183u); return;
}
__attribute__((noinline)) void fn_0044c183(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0044c183 MOV EAX,ECX */
    c->eip = 0x44c185u; recomp_jump(c, 0x44c18du); return;  /* 0044c185 JMP 0x44c18d */
}
__attribute__((noinline)) void fn_0044c187(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x148u));  /* 0044c187 MOV EAX,dword ptr [EAX + 0x148] */
    c->eip = 0x44c187u; recomp_jump(c, 0x44c18du); return;
}
__attribute__((noinline)) void fn_0044c18d(X86 *RECOMP_CTX c) {
    {   /* 0044c18d CMP EAX,-0x1 */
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
    wr32((c->r[6] + 0x25cu), (uint32_t)(c->r[0]));  /* 0044c190 MOV dword ptr [ESI + 0x25c],EAX */
    if (!c->eflags_zf) { c->eip = 0x44c196u; recomp_jump(c, 0x44c1dbu); return; }  /* 0044c196 JNE 0x44c1db */
    c->eip = 0x44c196u; recomp_jump(c, 0x44c198u); return;
}
__attribute__((noinline)) void fn_0044c198(X86 *RECOMP_CTX c) {
    {   /* 0044c198 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c199 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0044c19a LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0044c19e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c19f PUSH 0x400 */
        uint32_t v_ = 0x400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c1a4 CALL dword ptr [0x9eb110] */
        uint32_t t_ = rd32(0x9eb110u);
        c->r[4] -= 4; wr32(c->r[4], 0x44c1aau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c1a4u; recomp_jump(c, 0x44c1aau); return;
}
__attribute__((noinline)) void fn_0044c1aa(X86 *RECOMP_CTX c) {
    {   /* 0044c1aa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c1ab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c1ac PUSH 0x1300 */
        uint32_t v_ = 0x1300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c1b1 CALL dword ptr [0x9eb14c] */
        uint32_t t_ = rd32(0x9eb14cu);
        c->r[4] -= 4; wr32(c->r[4], 0x44c1b7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c1b1u; recomp_jump(c, 0x44c1b7u); return;
}
__attribute__((noinline)) void fn_0044c1b7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0044c1b7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0044c1bb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c1bc PUSH 0x9f4b5c */
        uint32_t v_ = 0x9f4b5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c1c1 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44c1c6u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x44c1c1u; recomp_jump(c, 0x44c1c6u); return;
}
__attribute__((noinline)) void fn_0044c1c6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0044c1c6 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0044c1ca ADD ESP,0x8 */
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
    {   /* 0044c1cd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c1ce CALL dword ptr [0x9eb148] */
        uint32_t t_ = rd32(0x9eb148u);
        c->r[4] -= 4; wr32(c->r[4], 0x44c1d4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c1ceu; recomp_jump(c, 0x44c1d4u); return;
}
__attribute__((noinline)) void fn_0044c1d4(X86 *RECOMP_CTX c) {
    {   /* 0044c1d4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0044c1d5 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0044c1d7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0044c1d8 RET 0x4 */
}
__attribute__((noinline)) void fn_0044c1db(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x260u), (uint32_t)(c->r[7]));  /* 0044c1db MOV dword ptr [ESI + 0x260],EDI */
    wr32((c->r[6] + 0x264u), (uint32_t)(c->r[7]));  /* 0044c1e1 MOV dword ptr [ESI + 0x264],EDI */
    {   /* 0044c1e7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[6] + 0x23cu);  /* 0044c1e9 LEA ECX,dword ptr [ESI + 0x23c] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0044c1ef MOV dword ptr [ECX],EAX */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0044c1f1 MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0044c1f4 MOV dword ptr [ECX + 0x8],EAX */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 0044c1f7 MOV dword ptr [ECX + 0xc],EAX */
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[0]));  /* 0044c1fa MOV dword ptr [ECX + 0x10],EAX */
    c->r[1] = c->r[6];  /* 0044c1fd MOV ECX,ESI */
    {   /* 0044c1ff CALL 0x44be10 */
        c->r[4] -= 4; wr32(c->r[4], 0x44c204u);
        recomp_call(c, 0x44be10u);
    }
    c->eip = 0x44c1ffu; recomp_jump(c, 0x44c204u); return;
}
__attribute__((noinline)) void fn_0044c204(X86 *RECOMP_CTX c) {
    {   /* 0044c204 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0044c205 MOV AL,0x1 */
    {   /* 0044c207 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0044c208 RET 0x4 */
}
__attribute__((noinline)) void fn_0044c210(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x23cu));  /* 0044c210 MOV EDX,dword ptr [ECX + 0x23c] */
    {   /* 0044c216 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xab2408u);  /* 0044c217 MOV ESI,dword ptr [0xab2408] */
    {   /* 0044c21d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0044c21f CMP EDX,ESI */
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
    {   /* 0044c221 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x44c222u; recomp_jump(c, 0x44c236u); return; }  /* 0044c222 JNE 0x44c236 */
    c->eip = 0x44c222u; recomp_jump(c, 0x44c224u); return;
}
__attribute__((noinline)) void fn_0044c224(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x23cu), (uint32_t)(c->r[0]));  /* 0044c224 MOV dword ptr [ECX + 0x23c],EAX */
    {   /* 0044c22a ADD dword ptr [ECX + 0x240],-0x14 */
        uint32_t ad_ = (c->r[1] + 0x240u);
        uint32_t a_ = rd32(ad_), b_ = 0xffffffecu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x44c231u; recomp_jump(c, 0x44bfa0u); return;  /* 0044c231 JMP 0x44bfa0 */
}
__attribute__((noinline)) void fn_0044c236(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0044c236 RET */
}
__attribute__((noinline)) void fn_0044c240(X86 *RECOMP_CTX c) {
    {   /* 0044c240 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c242 PUSH 0x976e5e */
        uint32_t v_ = 0x976e5eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0044c247 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0044c24d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0044c24e MOV dword ptr FS:[0x0],ESP */
    {   /* 0044c255 SUB ESP,0x38c */
        uint32_t a_ = c->r[4], b_ = 0x38cu;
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
    c->r[0] = rd32(0xad3404u);  /* 0044c25b MOV EAX,dword ptr [0xad3404] */
    {   /* 0044c260 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c261 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x3a4u));  /* 0044c262 MOV EDI,dword ptr [ESP + 0x3a4] */
    {   /* 0044c269 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x390u), (uint32_t)(c->r[0]));  /* 0044c26b MOV dword ptr [ESP + 0x390],EAX */
    c->r[3] = c->r[1];  /* 0044c272 MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x44c274u; recomp_jump(c, 0x44c499u); return; }  /* 0044c274 JE 0x44c499 */
    c->eip = 0x44c274u; recomp_jump(c, 0x44c27au); return;
}
__attribute__((noinline)) void fn_0044c27a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3a8u));  /* 0044c27a MOV EAX,dword ptr [ESP + 0x3a8] */
    {   /* 0044c281 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x44c283u; recomp_jump(c, 0x44c499u); return; }  /* 0044c283 JE 0x44c499 */
    c->eip = 0x44c283u; recomp_jump(c, 0x44c289u); return;
}
__attribute__((noinline)) void fn_0044c289(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x3b0u))) & 0xffu);  /* 0044c289 MOV AL,byte ptr [ESP + 0x3b0] */
    {   /* 0044c290 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x44c292u; recomp_jump(c, 0x44c29fu); return; }  /* 0044c292 JE 0x44c29f */
    c->eip = 0x44c292u; recomp_jump(c, 0x44c294u); return;
}
__attribute__((noinline)) void fn_0044c294(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x3acu), (uint32_t)(0x1u));  /* 0044c294 MOV dword ptr [ESP + 0x3ac],0x1 */
    c->eip = 0x44c294u; recomp_jump(c, 0x44c29fu); return;
}
__attribute__((noinline)) void fn_0044c29f(X86 *RECOMP_CTX c) {
    {   /* 0044c29f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c2a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0x9eb140u);  /* 0044c2a1 MOV ESI,dword ptr [0x9eb140] */
    {   /* 0044c2a7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0044c2a8 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0044c2ac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c2ad CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x44c2afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c2adu; recomp_jump(c, 0x44c2afu); return;
}
__attribute__((noinline)) void fn_0044c2af(X86 *RECOMP_CTX c) {
    {   /* 0044c2af PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[3] + 0x120u);  /* 0044c2b0 LEA EBP,dword ptr [EBX + 0x120] */
    {   /* 0044c2b6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c2b7 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x44c2b9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c2b7u; recomp_jump(c, 0x44c2b9u); return;
}
__attribute__((noinline)) void fn_0044c2b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3b0u));  /* 0044c2b9 MOV ECX,dword ptr [ESP + 0x3b0] */
    {   /* 0044c2c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0044c2c1 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0044c2c5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c2c6 CALL dword ptr [0x9eb13c] */
        uint32_t t_ = rd32(0x9eb13cu);
        c->r[4] -= 4; wr32(c->r[4], 0x44c2ccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c2c6u; recomp_jump(c, 0x44c2ccu); return;
}
__attribute__((noinline)) void fn_0044c2cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3b0u));  /* 0044c2cc MOV EAX,dword ptr [ESP + 0x3b0] */
    {   /* 0044c2d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[3] + 0x1cu);  /* 0044c2d4 LEA EDI,dword ptr [EBX + 0x1c] */
    {   /* 0044c2d7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c2d8 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x44c2dau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c2d8u; recomp_jump(c, 0x44c2dau); return;
}
__attribute__((noinline)) void fn_0044c2da(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x10u));  /* 0044c2da MOV ECX,dword ptr [EBX + 0x10] */
    {   /* 0044c2dd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x44c2dfu; recomp_jump(c, 0x44c473u); return; }  /* 0044c2df JNE 0x44c473 */
    c->eip = 0x44c2dfu; recomp_jump(c, 0x44c2e5u); return;
}
__attribute__((noinline)) void fn_0044c2e5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x118u);  /* 0044c2e5 LEA ECX,dword ptr [ESP + 0x118] */
    {   /* 0044c2ec PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0044c2ed LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0044c2f1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c2f2 CALL dword ptr [0x9eb12c] */
        uint32_t t_ = rd32(0x9eb12cu);
        c->r[4] -= 4; wr32(c->r[4], 0x44c2f8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c2f2u; recomp_jump(c, 0x44c2f8u); return;
}
__attribute__((noinline)) void fn_0044c2f8(X86 *RECOMP_CTX c) {
    {   /* 0044c2f8 CMP EAX,-0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x44c2fbu; recomp_jump(c, 0x44c3abu); return; }  /* 0044c2fb JNE 0x44c3ab */
    c->eip = 0x44c2fbu; recomp_jump(c, 0x44c301u); return;
}
__attribute__((noinline)) void fn_0044c301(X86 *RECOMP_CTX c) {
    {   /* 0044c301 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0044c302 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0044c306 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c307 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x44c309u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c307u; recomp_jump(c, 0x44c309u); return;
}
__attribute__((noinline)) void fn_0044c309(X86 *RECOMP_CTX c) {
    {   /* 0044c309 PUSH 0x2e */
        uint32_t v_ = 0x2eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c30b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c30c CALL 0x961460 */
        c->r[4] -= 4; wr32(c->r[4], 0x44c311u);
        recomp_call(c, 0x961460u);
    }
    c->eip = 0x44c30cu; recomp_jump(c, 0x44c311u); return;
}
__attribute__((noinline)) void fn_0044c311(X86 *RECOMP_CTX c) {
    {   /* 0044c311 ADD ESP,0x8 */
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
    c->r[6] = c->r[0];  /* 0044c314 MOV ESI,EAX */
    {   /* 0044c316 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0044c318 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x44c319u; recomp_jump(c, 0x44c33cu); return; }  /* 0044c319 JE 0x44c33c */
    c->eip = 0x44c319u; recomp_jump(c, 0x44c31bu); return;
}
__attribute__((noinline)) void fn_0044c31b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0x9eb13cu);  /* 0044c31b MOV EDI,dword ptr [0x9eb13c] */
    c->r[1] = (c->r[4] + 0x18u);  /* 0044c321 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0044c325 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(c->r[6], (uint8_t)(0x0u));  /* 0044c326 MOV byte ptr [ESI],0x0 */
    {   /* 0044c329 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x44c32bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c329u; recomp_jump(c, 0x44c32bu); return;
}
__attribute__((noinline)) void fn_0044c32b(X86 *RECOMP_CTX c) {
    {   /* 0044c32b PUSH 0x9f4a08 */
        uint32_t v_ = 0x9f4a08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0044c330 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0044c334 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c335 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x44c337u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c335u; recomp_jump(c, 0x44c337u); return;
}
__attribute__((noinline)) void fn_0044c337(X86 *RECOMP_CTX c) {
    wr8(c->r[6], (uint8_t)(0x2eu));  /* 0044c337 MOV byte ptr [ESI],0x2e */
    c->eip = 0x44c33au; recomp_jump(c, 0x44c355u); return;  /* 0044c33a JMP 0x44c355 */
}
__attribute__((noinline)) void fn_0044c33c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0x9eb13cu);  /* 0044c33c MOV ESI,dword ptr [0x9eb13c] */
    c->r[0] = (c->r[4] + 0x18u);  /* 0044c342 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0044c346 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c347 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x44c349u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c347u; recomp_jump(c, 0x44c349u); return;
}
__attribute__((noinline)) void fn_0044c349(X86 *RECOMP_CTX c) {
    {   /* 0044c349 PUSH 0x9f4a08 */
        uint32_t v_ = 0x9f4a08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0044c34e LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0044c352 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c353 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x44c355u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c353u; recomp_jump(c, 0x44c355u); return;
}
__attribute__((noinline)) void fn_0044c355(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x258u);  /* 0044c355 LEA EDX,dword ptr [ESP + 0x258] */
    {   /* 0044c35c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0044c35d LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0044c361 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c362 CALL dword ptr [0x9eb12c] */
        uint32_t t_ = rd32(0x9eb12cu);
        c->r[4] -= 4; wr32(c->r[4], 0x44c368u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c362u; recomp_jump(c, 0x44c368u); return;
}
__attribute__((noinline)) void fn_0044c368(X86 *RECOMP_CTX c) {
    {   /* 0044c368 CMP EAX,-0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x44c36bu; recomp_jump(c, 0x44c39cu); return; }  /* 0044c36b JNE 0x44c39c */
    c->eip = 0x44c36bu; recomp_jump(c, 0x44c36du); return;
}
__attribute__((noinline)) void fn_0044c36d(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(0x2u));  /* 0044c36d MOV dword ptr [EBX],0x2 */
    c->eip = 0x44c36du; recomp_jump(c, 0x44c373u); return;
}
__attribute__((noinline)) void fn_0044c373(X86 *RECOMP_CTX c) {
    {   /* 0044c373 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x44c373u; recomp_jump(c, 0x44c375u); return;
}
__attribute__((noinline)) void fn_0044c375(X86 *RECOMP_CTX c) {
    {   /* 0044c375 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0044c376 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x44c376u; recomp_jump(c, 0x44c377u); return;
}
__attribute__((noinline)) void fn_0044c377(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x394u));  /* 0044c377 MOV ECX,dword ptr [ESP + 0x394] */
    {   /* 0044c37e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0044c37f MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x38cu));  /* 0044c386 MOV ECX,dword ptr [ESP + 0x38c] */
    {   /* 0044c38d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0044c38e CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x44c393u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x44c38eu; recomp_jump(c, 0x44c393u); return;
}
__attribute__((noinline)) void fn_0044c393(X86 *RECOMP_CTX c) {
    {   /* 0044c393 ADD ESP,0x398 */
        uint32_t a_ = c->r[4], b_ = 0x398u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0044c399 RET 0x10 */
}
__attribute__((noinline)) void fn_0044c39c(X86 *RECOMP_CTX c) {
    {   /* 0044c39c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[3], (uint32_t)(0xcu));  /* 0044c39d MOV dword ptr [EBX],0xc */
    {   /* 0044c3a3 CALL dword ptr [0x9eb120] */
        uint32_t t_ = rd32(0x9eb120u);
        c->r[4] -= 4; wr32(c->r[4], 0x44c3a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c3a3u; recomp_jump(c, 0x44c3a9u); return;
}
__attribute__((noinline)) void fn_0044c3a9(X86 *RECOMP_CTX c) {
    c->eip = 0x44c3a9u; recomp_jump(c, 0x44c373u); return;  /* 0044c3a9 JMP 0x44c373 */
}
__attribute__((noinline)) void fn_0044c3ab(X86 *RECOMP_CTX c) {
    {   /* 0044c3ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c3ac CALL dword ptr [0x9eb120] */
        uint32_t t_ = rd32(0x9eb120u);
        c->r[4] -= 4; wr32(c->r[4], 0x44c3b2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c3acu; recomp_jump(c, 0x44c3b2u); return;
}
__attribute__((noinline)) void fn_0044c3b2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x290u);  /* 0044c3b2 LEA EAX,dword ptr [EBX + 0x290] */
    c->r[1] = 0x50u;  /* 0044c3b8 MOV ECX,0x50 */
    c->r[7] = (c->r[4] + 0x118u);  /* 0044c3bd LEA EDI,dword ptr [ESP + 0x118] */
    c->r[6] = c->r[0];  /* 0044c3c4 MOV ESI,EAX */
    {   /* 0044c3c6 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    repe_cmpsd(c);  /* 0044c3c8 CMPSD.REPE */
    if (c->eflags_zf) { c->eip = 0x44c3cau; recomp_jump(c, 0x44c3e3u); return; }  /* 0044c3ca JE 0x44c3e3 */
    c->eip = 0x44c3cau; recomp_jump(c, 0x44c3ccu); return;
}
__attribute__((noinline)) void fn_0044c3cc(X86 *RECOMP_CTX c) {
    {   /* 0044c3cc OR dword ptr [EBX + 0x3dc],0x2 */
        uint32_t ad_ = (c->r[3] + 0x3dcu);
        uint32_t r_ = (rd32(ad_) | 0x2u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0x50u;  /* 0044c3d3 MOV ECX,0x50 */
    c->r[6] = (c->r[4] + 0x118u);  /* 0044c3d8 LEA ESI,dword ptr [ESP + 0x118] */
    c->r[7] = c->r[0];  /* 0044c3df MOV EDI,EAX */
    rep_movsd(c);  /* 0044c3e1 MOVSD.REP */
    c->eip = 0x44c3e1u; recomp_jump(c, 0x44c3e3u); return;
}
__attribute__((noinline)) void fn_0044c3e3(X86 *RECOMP_CTX c) {
    {   /* 0044c3e3 PUSH 0x154 */
        uint32_t v_ = 0x154u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c3e8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x44c3edu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x44c3e8u; recomp_jump(c, 0x44c3edu); return;
}
__attribute__((noinline)) void fn_0044c3ed(X86 *RECOMP_CTX c) {
    {   /* 0044c3ed ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0044c3f0 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0044c3f4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x3a4u), (uint32_t)(0x0u));  /* 0044c3f6 MOV dword ptr [ESP + 0x3a4],0x0 */
    if (c->eflags_zf) { c->eip = 0x44c401u; recomp_jump(c, 0x44c422u); return; }  /* 0044c401 JE 0x44c422 */
    c->eip = 0x44c401u; recomp_jump(c, 0x44c403u); return;
}
__attribute__((noinline)) void fn_0044c403(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x228u));  /* 0044c403 MOV ECX,dword ptr [EBX + 0x228] */
    c->r[2] = rd32((c->r[4] + 0x3b4u));  /* 0044c409 MOV EDX,dword ptr [ESP + 0x3b4] */
    {   /* 0044c410 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c412 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c413 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0044c414 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0044c418 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0044c419 MOV ECX,EAX */
    {   /* 0044c41b CALL 0x42f170 */
        c->r[4] -= 4; wr32(c->r[4], 0x44c420u);
        recomp_call(c, 0x42f170u);
    }
    c->eip = 0x44c41bu; recomp_jump(c, 0x44c420u); return;
}
__attribute__((noinline)) void fn_0044c420(X86 *RECOMP_CTX c) {
    c->eip = 0x44c420u; recomp_jump(c, 0x44c424u); return;  /* 0044c420 JMP 0x44c424 */
}
__attribute__((noinline)) void fn_0044c422(X86 *RECOMP_CTX c) {
    {   /* 0044c422 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x44c422u; recomp_jump(c, 0x44c424u); return;
}
__attribute__((noinline)) void fn_0044c424(X86 *RECOMP_CTX c) {
    {   /* 0044c424 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x3a4u), (uint32_t)(0xffffffffu));  /* 0044c426 MOV dword ptr [ESP + 0x3a4],0xffffffff */
    wr32((c->r[3] + 0x10u), (uint32_t)(c->r[0]));  /* 0044c431 MOV dword ptr [EBX + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x44c434u; recomp_jump(c, 0x44c373u); return; }  /* 0044c434 JE 0x44c373 */
    c->eip = 0x44c434u; recomp_jump(c, 0x44c43au); return;
}
__attribute__((noinline)) void fn_0044c43a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0044c43a MOV EDX,dword ptr [EAX] */
    {   /* 0044c43c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044c43e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0044c440 MOV ECX,EAX */
    {   /* 0044c442 CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x44c445u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c442u; recomp_jump(c, 0x44c445u); return;
}
__attribute__((noinline)) void fn_0044c445(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x10u));  /* 0044c445 MOV ECX,dword ptr [EBX + 0x10] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x24u))) & 0xffu);  /* 0044c448 MOV AL,byte ptr [ECX + 0x24] */
    {   /* 0044c44b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x44c44du; recomp_jump(c, 0x44c473u); return; }  /* 0044c44d JNE 0x44c473 */
    c->eip = 0x44c44du; recomp_jump(c, 0x44c44fu); return;
}
__attribute__((noinline)) void fn_0044c44f(X86 *RECOMP_CTX c) {
    {   /* 0044c44f CALL 0x96315b */
        c->r[4] -= 4; wr32(c->r[4], 0x44c454u);
        recomp_call(c, 0x96315bu);
    }
    c->eip = 0x44c44fu; recomp_jump(c, 0x44c454u); return;
}
__attribute__((noinline)) void fn_0044c454(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0044c454 MOV EAX,dword ptr [EAX] */
    {   /* 0044c456 SUB EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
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
    if (c->eflags_zf) { c->eip = 0x44c459u; recomp_jump(c, 0x44c36du); return; }  /* 0044c459 JE 0x44c36d */
    c->eip = 0x44c459u; recomp_jump(c, 0x44c45fu); return;
}
__attribute__((noinline)) void fn_0044c45f(X86 *RECOMP_CTX c) {
    {   /* 0044c45f SUB EAX,0xb */
        uint32_t a_ = c->r[0], b_ = 0xbu;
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
    if (!c->eflags_zf) { c->eip = 0x44c462u; recomp_jump(c, 0x44c373u); return; }  /* 0044c462 JNE 0x44c373 */
    c->eip = 0x44c462u; recomp_jump(c, 0x44c468u); return;
}
__attribute__((noinline)) void fn_0044c468(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(0x9u));  /* 0044c468 MOV dword ptr [EBX],0x9 */
    c->eip = 0x44c46eu; recomp_jump(c, 0x44c373u); return;  /* 0044c46e JMP 0x44c373 */
}
__attribute__((noinline)) void fn_0044c473(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0044c473 MOV EAX,dword ptr [ECX] */
    {   /* 0044c475 CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x44c478u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x44c475u; recomp_jump(c, 0x44c478u); return;
}
__attribute__((noinline)) void fn_0044c478(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3b4u));  /* 0044c478 MOV ECX,dword ptr [ESP + 0x3b4] */
    {   /* 0044c47f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0044c481 SETE CL */
    wr32((c->r[3] + 0x258u), (uint32_t)(c->r[0]));  /* 0044c484 MOV dword ptr [EBX + 0x258],EAX */
    {   /* 0044c48a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0044c48b MOV ECX,EBX */
    {   /* 0044c48d CALL 0x44bf40 */
        c->r[4] -= 4; wr32(c->r[4], 0x44c492u);
        recomp_call(c, 0x44bf40u);
    }
    c->eip = 0x44c48du; recomp_jump(c, 0x44c492u); return;
}
__attribute__((noinline)) void fn_0044c492(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0044c492 MOV AL,0x1 */
    c->eip = 0x44c494u; recomp_jump(c, 0x44c375u); return;  /* 0044c494 JMP 0x44c375 */
}
__attribute__((noinline)) void fn_0044c499(X86 *RECOMP_CTX c) {
    {   /* 0044c499 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x44c49bu; recomp_jump(c, 0x44c377u); return;  /* 0044c49b JMP 0x44c377 */
}
bool unit_0044bcfc(X86* c, uint32_t va) {
    switch (va) {
    case 0x44bcfc: fn_0044bcfc(c); return true;
    case 0x44bd00: fn_0044bd00(c); return true;
    case 0x44bd0c: fn_0044bd0c(c); return true;
    case 0x44bd10: fn_0044bd10(c); return true;
    case 0x44bd21: fn_0044bd21(c); return true;
    case 0x44bd2b: fn_0044bd2b(c); return true;
    case 0x44bd30: fn_0044bd30(c); return true;
    case 0x44bd35: fn_0044bd35(c); return true;
    case 0x44bd3d: fn_0044bd3d(c); return true;
    case 0x44bd3f: fn_0044bd3f(c); return true;
    case 0x44bd47: fn_0044bd47(c); return true;
    case 0x44bd66: fn_0044bd66(c); return true;
    case 0x44bd6e: fn_0044bd6e(c); return true;
    case 0x44bd75: fn_0044bd75(c); return true;
    case 0x44bd7b: fn_0044bd7b(c); return true;
    case 0x44bd7e: fn_0044bd7e(c); return true;
    case 0x44bd86: fn_0044bd86(c); return true;
    case 0x44bd8e: fn_0044bd8e(c); return true;
    case 0x44bd96: fn_0044bd96(c); return true;
    case 0x44bd9c: fn_0044bd9c(c); return true;
    case 0x44bda3: fn_0044bda3(c); return true;
    case 0x44bda8: fn_0044bda8(c); return true;
    case 0x44bdb0: fn_0044bdb0(c); return true;
    case 0x44bddb: fn_0044bddb(c); return true;
    case 0x44bde7: fn_0044bde7(c); return true;
    case 0x44bdf8: fn_0044bdf8(c); return true;
    case 0x44bdf9: fn_0044bdf9(c); return true;
    case 0x44be10: fn_0044be10(c); return true;
    case 0x44be1d: fn_0044be1d(c); return true;
    case 0x44be22: fn_0044be22(c); return true;
    case 0x44be26: fn_0044be26(c); return true;
    case 0x44be2a: fn_0044be2a(c); return true;
    case 0x44be45: fn_0044be45(c); return true;
    case 0x44be51: fn_0044be51(c); return true;
    case 0x44be60: fn_0044be60(c); return true;
    case 0x44be70: fn_0044be70(c); return true;
    case 0x44be75: fn_0044be75(c); return true;
    case 0x44be79: fn_0044be79(c); return true;
    case 0x44be7d: fn_0044be7d(c); return true;
    case 0x44be90: fn_0044be90(c); return true;
    case 0x44be9c: fn_0044be9c(c); return true;
    case 0x44be9f: fn_0044be9f(c); return true;
    case 0x44beb1: fn_0044beb1(c); return true;
    case 0x44bec2: fn_0044bec2(c); return true;
    case 0x44becb: fn_0044becb(c); return true;
    case 0x44bedb: fn_0044bedb(c); return true;
    case 0x44bee3: fn_0044bee3(c); return true;
    case 0x44bef0: fn_0044bef0(c); return true;
    case 0x44bef6: fn_0044bef6(c); return true;
    case 0x44befd: fn_0044befd(c); return true;
    case 0x44bf02: fn_0044bf02(c); return true;
    case 0x44bf08: fn_0044bf08(c); return true;
    case 0x44bf0f: fn_0044bf0f(c); return true;
    case 0x44bf15: fn_0044bf15(c); return true;
    case 0x44bf18: fn_0044bf18(c); return true;
    case 0x44bf1f: fn_0044bf1f(c); return true;
    case 0x44bf2f: fn_0044bf2f(c); return true;
    case 0x44bf34: fn_0044bf34(c); return true;
    case 0x44bf3c: fn_0044bf3c(c); return true;
    case 0x44bf40: fn_0044bf40(c); return true;
    case 0x44bf4a: fn_0044bf4a(c); return true;
    case 0x44bf58: fn_0044bf58(c); return true;
    case 0x44bf94: fn_0044bf94(c); return true;
    case 0x44bf9b: fn_0044bf9b(c); return true;
    case 0x44bfa0: fn_0044bfa0(c); return true;
    case 0x44bfc0: fn_0044bfc0(c); return true;
    case 0x44bfc8: fn_0044bfc8(c); return true;
    case 0x44bfda: fn_0044bfda(c); return true;
    case 0x44bfe3: fn_0044bfe3(c); return true;
    case 0x44bfeb: fn_0044bfeb(c); return true;
    case 0x44bffc: fn_0044bffc(c); return true;
    case 0x44c009: fn_0044c009(c); return true;
    case 0x44c01a: fn_0044c01a(c); return true;
    case 0x44c01d: fn_0044c01d(c); return true;
    case 0x44c02b: fn_0044c02b(c); return true;
    case 0x44c042: fn_0044c042(c); return true;
    case 0x44c052: fn_0044c052(c); return true;
    case 0x44c05d: fn_0044c05d(c); return true;
    case 0x44c061: fn_0044c061(c); return true;
    case 0x44c067: fn_0044c067(c); return true;
    case 0x44c072: fn_0044c072(c); return true;
    case 0x44c086: fn_0044c086(c); return true;
    case 0x44c094: fn_0044c094(c); return true;
    case 0x44c0a3: fn_0044c0a3(c); return true;
    case 0x44c0b1: fn_0044c0b1(c); return true;
    case 0x44c0b8: fn_0044c0b8(c); return true;
    case 0x44c0e5: fn_0044c0e5(c); return true;
    case 0x44c0ea: fn_0044c0ea(c); return true;
    case 0x44c0ff: fn_0044c0ff(c); return true;
    case 0x44c109: fn_0044c109(c); return true;
    case 0x44c110: fn_0044c110(c); return true;
    case 0x44c120: fn_0044c120(c); return true;
    case 0x44c12b: fn_0044c12b(c); return true;
    case 0x44c137: fn_0044c137(c); return true;
    case 0x44c149: fn_0044c149(c); return true;
    case 0x44c166: fn_0044c166(c); return true;
    case 0x44c177: fn_0044c177(c); return true;
    case 0x44c183: fn_0044c183(c); return true;
    case 0x44c187: fn_0044c187(c); return true;
    case 0x44c18d: fn_0044c18d(c); return true;
    case 0x44c198: fn_0044c198(c); return true;
    case 0x44c1aa: fn_0044c1aa(c); return true;
    case 0x44c1b7: fn_0044c1b7(c); return true;
    case 0x44c1c6: fn_0044c1c6(c); return true;
    case 0x44c1d4: fn_0044c1d4(c); return true;
    case 0x44c1db: fn_0044c1db(c); return true;
    case 0x44c204: fn_0044c204(c); return true;
    case 0x44c210: fn_0044c210(c); return true;
    case 0x44c224: fn_0044c224(c); return true;
    case 0x44c236: fn_0044c236(c); return true;
    case 0x44c240: fn_0044c240(c); return true;
    case 0x44c27a: fn_0044c27a(c); return true;
    case 0x44c289: fn_0044c289(c); return true;
    case 0x44c294: fn_0044c294(c); return true;
    case 0x44c29f: fn_0044c29f(c); return true;
    case 0x44c2af: fn_0044c2af(c); return true;
    case 0x44c2b9: fn_0044c2b9(c); return true;
    case 0x44c2cc: fn_0044c2cc(c); return true;
    case 0x44c2da: fn_0044c2da(c); return true;
    case 0x44c2e5: fn_0044c2e5(c); return true;
    case 0x44c2f8: fn_0044c2f8(c); return true;
    case 0x44c301: fn_0044c301(c); return true;
    case 0x44c309: fn_0044c309(c); return true;
    case 0x44c311: fn_0044c311(c); return true;
    case 0x44c31b: fn_0044c31b(c); return true;
    case 0x44c32b: fn_0044c32b(c); return true;
    case 0x44c337: fn_0044c337(c); return true;
    case 0x44c33c: fn_0044c33c(c); return true;
    case 0x44c349: fn_0044c349(c); return true;
    case 0x44c355: fn_0044c355(c); return true;
    case 0x44c368: fn_0044c368(c); return true;
    case 0x44c36d: fn_0044c36d(c); return true;
    case 0x44c373: fn_0044c373(c); return true;
    case 0x44c375: fn_0044c375(c); return true;
    case 0x44c377: fn_0044c377(c); return true;
    case 0x44c393: fn_0044c393(c); return true;
    case 0x44c39c: fn_0044c39c(c); return true;
    case 0x44c3a9: fn_0044c3a9(c); return true;
    case 0x44c3ab: fn_0044c3ab(c); return true;
    case 0x44c3b2: fn_0044c3b2(c); return true;
    case 0x44c3cc: fn_0044c3cc(c); return true;
    case 0x44c3e3: fn_0044c3e3(c); return true;
    case 0x44c3ed: fn_0044c3ed(c); return true;
    case 0x44c403: fn_0044c403(c); return true;
    case 0x44c420: fn_0044c420(c); return true;
    case 0x44c422: fn_0044c422(c); return true;
    case 0x44c424: fn_0044c424(c); return true;
    case 0x44c43a: fn_0044c43a(c); return true;
    case 0x44c445: fn_0044c445(c); return true;
    case 0x44c44f: fn_0044c44f(c); return true;
    case 0x44c454: fn_0044c454(c); return true;
    case 0x44c45f: fn_0044c45f(c); return true;
    case 0x44c468: fn_0044c468(c); return true;
    case 0x44c473: fn_0044c473(c); return true;
    case 0x44c478: fn_0044c478(c); return true;
    case 0x44c492: fn_0044c492(c); return true;
    case 0x44c499: fn_0044c499(c); return true;
    default: return false;
    }
}
