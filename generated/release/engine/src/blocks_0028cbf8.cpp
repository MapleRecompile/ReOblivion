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
__attribute__((noinline)) void fn_0068cbf8(X86 *RECOMP_CTX c) {
    {   /* 0068cbf8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68cbfdu; recomp_jump(c, 0x68cc08u); return; }  /* 0068cbfd JE 0x68cc08 */
    c->eip = 0x68cbfdu; recomp_jump(c, 0x68cbffu); return;
}
__attribute__((noinline)) void fn_0068cbff(X86 *RECOMP_CTX c) {
    {   /* 0068cbff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cc00 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cc05u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x68cc00u; recomp_jump(c, 0x68cc05u); return;
}
__attribute__((noinline)) void fn_0068cc05(X86 *RECOMP_CTX c) {
    {   /* 0068cc05 ADD ESP,0x4 */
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
    c->eip = 0x68cc05u; recomp_jump(c, 0x68cc08u); return;
}
__attribute__((noinline)) void fn_0068cc08(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0068cc08 MOV EAX,ESI */
    {   /* 0068cc0a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068cc0b RET 0x4 */
}
__attribute__((noinline)) void fn_0068cc10(X86 *RECOMP_CTX c) {
    {   /* 0068cc10 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cc12 PUSH 0x9865ab */
        uint32_t v_ = 0x9865abu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0068cc17 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0068cc1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0068cc1e MOV dword ptr FS:[0x0],ESP */
    {   /* 0068cc25 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cc26 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cc27 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cc28 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0068cc2a MOV EBX,ECX */
    {   /* 0068cc2c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cc31u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x68cc2cu; recomp_jump(c, 0x68cc31u); return;
}
__attribute__((noinline)) void fn_0068cc31(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0068cc31 MOV ESI,EAX */
    {   /* 0068cc33 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0068cc36 MOV dword ptr [ESP + 0x8],ESI */
    {   /* 0068cc3a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0068cc3c MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x68cc44u; recomp_jump(c, 0x68cc82u); return; }  /* 0068cc44 JE 0x68cc82 */
    c->eip = 0x68cc44u; recomp_jump(c, 0x68cc46u); return;
}
__attribute__((noinline)) void fn_0068cc46(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 0068cc46 MOV EAX,dword ptr [EBX + 0x8] */
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 0068cc49 MOV ECX,dword ptr [EBX + 0x24] */
    {   /* 0068cc4c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[3] + 0xcu));  /* 0068cc4d MOV EDI,dword ptr [EBX + 0xc] */
    {   /* 0068cc50 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cc51 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cc52 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068cc53 MOV ECX,ESI */
    {   /* 0068cc55 CALL 0x68fde0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cc5au);
        recomp_call(c, 0x68fde0u);
    }
    c->eip = 0x68cc55u; recomp_jump(c, 0x68cc5au); return;
}
__attribute__((noinline)) void fn_0068cc5a(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa33754u));  /* 0068cc5a MOV dword ptr [ESI],0xa33754 */
    {   /* 0068cc60 CMP dword ptr [EDI],0x444c4853 */
        uint32_t ad_ = c->r[7];
        uint32_t a_ = rd32(ad_), b_ = 0x444c4853u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68cc66u; recomp_jump(c, 0x68cc78u); return; }  /* 0068cc66 JE 0x68cc78 */
    c->eip = 0x68cc66u; recomp_jump(c, 0x68cc68u); return;
}
__attribute__((noinline)) void fn_0068cc68(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x14u));  /* 0068cc68 MOV EDI,dword ptr [EDI + 0x14] */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[7]));  /* 0068cc6b MOV dword ptr [ESI + 0x38],EDI */
    wr32((c->r[6] + 0x3cu), (uint32_t)(0x2bu));  /* 0068cc6e MOV dword ptr [ESI + 0x3c],0x2b */
    {   /* 0068cc75 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x68cc76u; recomp_jump(c, 0x68cc84u); return;  /* 0068cc76 JMP 0x68cc84 */
}
__attribute__((noinline)) void fn_0068cc78(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x3cu), (uint32_t)(0x48u));  /* 0068cc78 MOV dword ptr [ESI + 0x3c],0x48 */
    {   /* 0068cc7f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x68cc80u; recomp_jump(c, 0x68cc84u); return;  /* 0068cc80 JMP 0x68cc84 */
}
__attribute__((noinline)) void fn_0068cc82(X86 *RECOMP_CTX c) {
    {   /* 0068cc82 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68cc82u; recomp_jump(c, 0x68cc84u); return;
}
__attribute__((noinline)) void fn_0068cc84(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0068cc84 MOV EAX,dword ptr [EBX] */
    {   /* 0068cc86 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0068cc87 MOV ECX,EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0068cc89 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0068cc91 CALL dword ptr [EAX + 0x2c] */
        uint32_t t_ = rd32((c->r[0] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x68cc94u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68cc91u; recomp_jump(c, 0x68cc94u); return;
}
__attribute__((noinline)) void fn_0068cc94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0068cc94 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[6];  /* 0068cc98 MOV EAX,ESI */
    {   /* 0068cc9a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068cc9b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0068cc9c MOV dword ptr FS:[0x0],ECX */
    {   /* 0068cca3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068cca6 RET */
}
__attribute__((noinline)) void fn_0068ccb0(X86 *RECOMP_CTX c) {
    {   /* 0068ccb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0068ccb1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0068ccb5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068ccb7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0068ccb8 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x68ccbau; recomp_jump(c, 0x68cd60u); return; }  /* 0068ccba JE 0x68cd60 */
    c->eip = 0x68ccbau; recomp_jump(c, 0x68ccc0u); return;
}
__attribute__((noinline)) void fn_0068ccc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x3cu));  /* 0068ccc0 MOV EAX,dword ptr [EDI + 0x3c] */
    {   /* 0068ccc3 CMP EAX,0x48 */
        uint32_t a_ = c->r[0], b_ = 0x48u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68ccc6u; recomp_jump(c, 0x68cd60u); return; }  /* 0068ccc6 JE 0x68cd60 */
    c->eip = 0x68ccc6u; recomp_jump(c, 0x68ccccu); return;
}
__attribute__((noinline)) void fn_0068cccc(X86 *RECOMP_CTX c) {
    {   /* 0068cccc CMP dword ptr [EDI + 0x28],0x4 */
        uint32_t ad_ = (c->r[7] + 0x28u);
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
    if (!c->eflags_zf) { c->eip = 0x68ccd0u; recomp_jump(c, 0x68cce7u); return; }  /* 0068ccd0 JNE 0x68cce7 */
    c->eip = 0x68ccd0u; recomp_jump(c, 0x68ccd2u); return;
}
__attribute__((noinline)) void fn_0068ccd2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0068ccd2 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[6]);  /* 0068ccd6 MOV EDX,dword ptr [ESI] */
    {   /* 0068ccd8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ccd9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068ccda MOV ECX,ESI */
    {   /* 0068ccdc CALL dword ptr [EDX + 0x2ac] */
        uint32_t t_ = rd32((c->r[2] + 0x2acu));
        c->r[4] -= 4; wr32(c->r[4], 0x68cce2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68ccdcu; recomp_jump(c, 0x68cce2u); return;
}
__attribute__((noinline)) void fn_0068cce2(X86 *RECOMP_CTX c) {
    {   /* 0068cce2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068cce3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0068cce4 RET 0x8 */
}
__attribute__((noinline)) void fn_0068cce7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0xcu));  /* 0068cce7 MOV EDX,dword ptr [EDI + 0xc] */
    c->r[1] = rd32((c->r[2] + 0x1cu));  /* 0068ccea MOV ECX,dword ptr [EDX + 0x1c] */
    {   /* 0068cced TEST byte ptr [ECX + 0x58],0x2 */
        uint32_t r_ = (rd8((c->r[1] + 0x58u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68ccf1u; recomp_jump(c, 0x68cd0au); return; }  /* 0068ccf1 JE 0x68cd0a */
    c->eip = 0x68ccf1u; recomp_jump(c, 0x68ccf3u); return;
}
__attribute__((noinline)) void fn_0068ccf3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0068ccf3 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[6]);  /* 0068ccf7 MOV EDX,dword ptr [ESI] */
    {   /* 0068ccf9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ccfb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ccfc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068ccfd MOV ECX,ESI */
    {   /* 0068ccff CALL dword ptr [EDX + 0x294] */
        uint32_t t_ = rd32((c->r[2] + 0x294u));
        c->r[4] -= 4; wr32(c->r[4], 0x68cd05u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68ccffu; recomp_jump(c, 0x68cd05u); return;
}
__attribute__((noinline)) void fn_0068cd05(X86 *RECOMP_CTX c) {
    {   /* 0068cd05 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068cd06 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0068cd07 RET 0x8 */
}
__attribute__((noinline)) void fn_0068cd0a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0068cd0a FLD float ptr [ESP + 0x10] */
    {   /* 0068cd0e FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0068cd14 FNSTSW AX */
    {   /* 0068cd16 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x68cd19u; recomp_jump(c, 0x68cd4bu); return; }  /* 0068cd19 JP 0x68cd4b */
    c->eip = 0x68cd19u; recomp_jump(c, 0x68cd1bu); return;
}
__attribute__((noinline)) void fn_0068cd1b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 0068cd1b MOV EAX,dword ptr [EDI + 0x38] */
    {   /* 0068cd1e CMP EAX,0xa */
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
    if (c->eflags_zf) { c->eip = 0x68cd21u; recomp_jump(c, 0x68cd4bu); return; }  /* 0068cd21 JE 0x68cd4b */
    c->eip = 0x68cd21u; recomp_jump(c, 0x68cd23u); return;
}
__attribute__((noinline)) void fn_0068cd23(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0068cd23 MOV EDX,dword ptr [ESI] */
    {   /* 0068cd25 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068cd26 MOV ECX,ESI */
    {   /* 0068cd28 CALL dword ptr [EDX + 0x288] */
        uint32_t t_ = rd32((c->r[2] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x68cd2eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68cd28u; recomp_jump(c, 0x68cd2eu); return;
}
__attribute__((noinline)) void fn_0068cd2e(X86 *RECOMP_CTX c) {
    {   /* 0068cd2e FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0068cd32 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0068cd38 FNSTSW AX */
    {   /* 0068cd3a TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x68cd3du; recomp_jump(c, 0x68cd49u); return; }  /* 0068cd3d JP 0x68cd49 */
    c->eip = 0x68cd3du; recomp_jump(c, 0x68cd3fu); return;
}
__attribute__((noinline)) void fn_0068cd3f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0068cd3f FLD float ptr [ESP + 0x10] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0068cd43 FSUB ST1 */
    {   /* 0068cd45 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x68cd45u; recomp_jump(c, 0x68cd49u); return;
}
__attribute__((noinline)) void fn_0068cd49(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0068cd49 FSTP ST0 */
    c->eip = 0x68cd49u; recomp_jump(c, 0x68cd4bu); return;
}
__attribute__((noinline)) void fn_0068cd4b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0068cd4b MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[7] + 0x3cu));  /* 0068cd4f MOV EDX,dword ptr [EDI + 0x3c] */
    c->r[0] = rd32(c->r[6]);  /* 0068cd52 MOV EAX,dword ptr [ESI] */
    {   /* 0068cd54 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cd56 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cd57 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068cd58 MOV ECX,ESI */
    {   /* 0068cd5a CALL dword ptr [EAX + 0x2a4] */
        uint32_t t_ = rd32((c->r[0] + 0x2a4u));
        c->r[4] -= 4; wr32(c->r[4], 0x68cd60u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68cd5au; recomp_jump(c, 0x68cd60u); return;
}
__attribute__((noinline)) void fn_0068cd60(X86 *RECOMP_CTX c) {
    {   /* 0068cd60 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068cd61 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0068cd62 RET 0x8 */
}
__attribute__((noinline)) void fn_0068cd70(X86 *RECOMP_CTX c) {
    {   /* 0068cd70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068cd71 MOV ESI,ECX */
    {   /* 0068cd73 CALL 0x690170 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cd78u);
        recomp_call(c, 0x690170u);
    }
    c->eip = 0x68cd73u; recomp_jump(c, 0x68cd78u); return;
}
__attribute__((noinline)) void fn_0068cd78(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0068cd78 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0068cd7b MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0068cd7e TEST byte ptr [ECX + 0x58],0x2 */
        uint32_t r_ = (rd8((c->r[1] + 0x58u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68cd82u; recomp_jump(c, 0x68cd96u); return; }  /* 0068cd82 JNE 0x68cd96 */
    c->eip = 0x68cd82u; recomp_jump(c, 0x68cd84u); return;
}
__attribute__((noinline)) void fn_0068cd84(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0068cd84 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[6] + 0x1cu)));  /* 0068cd8a FLD float ptr [ESI + 0x1c] */
    {   /* 0068cd8d FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0068cd8f FNSTSW AX */
    {   /* 0068cd91 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x68cd94u; recomp_jump(c, 0x68cdbeu); return; }  /* 0068cd94 JP 0x68cdbe */
    c->eip = 0x68cd94u; recomp_jump(c, 0x68cd96u); return;
}
__attribute__((noinline)) void fn_0068cd96(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0068cd96 MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 0068cd99 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68cd9bu; recomp_jump(c, 0x68cdb0u); return; }  /* 0068cd9b JE 0x68cdb0 */
    c->eip = 0x68cd9bu; recomp_jump(c, 0x68cd9du); return;
}
__attribute__((noinline)) void fn_0068cd9d(X86 *RECOMP_CTX c) {
    {   /* 0068cd9d CALL 0x68a4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cda2u);
        recomp_call(c, 0x68a4d0u);
    }
    c->eip = 0x68cd9du; recomp_jump(c, 0x68cda2u); return;
}
__attribute__((noinline)) void fn_0068cda2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x18u));  /* 0068cda2 MOV EDX,dword ptr [ESI + 0x18] */
    {   /* 0068cda5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cda6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068cda7 MOV ECX,ESI */
    {   /* 0068cda9 CALL 0x68ccb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cdaeu);
        recomp_call(c, 0x68ccb0u);
    }
    c->eip = 0x68cda9u; recomp_jump(c, 0x68cdaeu); return;
}
__attribute__((noinline)) void fn_0068cdae(X86 *RECOMP_CTX c) {
    {   /* 0068cdae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068cdaf RET */
}
__attribute__((noinline)) void fn_0068cdb0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x18u));  /* 0068cdb0 MOV EDX,dword ptr [ESI + 0x18] */
    {   /* 0068cdb3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068cdb5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cdb6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068cdb7 MOV ECX,ESI */
    {   /* 0068cdb9 CALL 0x68ccb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cdbeu);
        recomp_call(c, 0x68ccb0u);
    }
    c->eip = 0x68cdb9u; recomp_jump(c, 0x68cdbeu); return;
}
__attribute__((noinline)) void fn_0068cdbe(X86 *RECOMP_CTX c) {
    {   /* 0068cdbe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068cdbf RET */
}
__attribute__((noinline)) void fn_0068cdc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0068cdc0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0068cdc4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cdc5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068cdc6 MOV ESI,ECX */
    {   /* 0068cdc8 CALL 0x690270 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cdcdu);
        recomp_call(c, 0x690270u);
    }
    c->eip = 0x68cdc8u; recomp_jump(c, 0x68cdcdu); return;
}
__attribute__((noinline)) void fn_0068cdcd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0068cdcd MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32((c->r[1] + 0x1cu));  /* 0068cdd0 MOV EDX,dword ptr [ECX + 0x1c] */
    {   /* 0068cdd3 TEST byte ptr [EDX + 0x58],0x2 */
        uint32_t r_ = (rd8((c->r[2] + 0x58u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68cdd7u; recomp_jump(c, 0x68ce14u); return; }  /* 0068cdd7 JNE 0x68ce14 */
    c->eip = 0x68cdd7u; recomp_jump(c, 0x68cdd9u); return;
}
__attribute__((noinline)) void fn_0068cdd9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0068cdd9 MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 0068cddc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68cddeu; recomp_jump(c, 0x68cde9u); return; }  /* 0068cdde JE 0x68cde9 */
    c->eip = 0x68cddeu; recomp_jump(c, 0x68cde0u); return;
}
__attribute__((noinline)) void fn_0068cde0(X86 *RECOMP_CTX c) {
    {   /* 0068cde0 CALL 0x68a4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cde5u);
        recomp_call(c, 0x68a4d0u);
    }
    c->eip = 0x68cde0u; recomp_jump(c, 0x68cde5u); return;
}
__attribute__((noinline)) void fn_0068cde5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0068cde5 MOV ECX,EAX */
    c->eip = 0x68cde7u; recomp_jump(c, 0x68cdebu); return;  /* 0068cde7 JMP 0x68cdeb */
}
__attribute__((noinline)) void fn_0068cde9(X86 *RECOMP_CTX c) {
    {   /* 0068cde9 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68cde9u; recomp_jump(c, 0x68cdebu); return;
}
__attribute__((noinline)) void fn_0068cdeb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x1cu)));  /* 0068cdeb FLD float ptr [ESI + 0x1c] */
    {   /* 0068cdee FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0068cdf4 FNSTSW AX */
    {   /* 0068cdf6 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68cdf9u; recomp_jump(c, 0x68ce01u); return; }  /* 0068cdf9 JE 0x68ce01 */
    c->eip = 0x68cdf9u; recomp_jump(c, 0x68cdfbu); return;
}
__attribute__((noinline)) void fn_0068cdfb(X86 *RECOMP_CTX c) {
    {   /* 0068cdfb CMP dword ptr [ESI + 0x28],0x4 */
        uint32_t ad_ = (c->r[6] + 0x28u);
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
    if (!c->eflags_zf) { c->eip = 0x68cdffu; recomp_jump(c, 0x68ce14u); return; }  /* 0068cdff JNE 0x68ce14 */
    c->eip = 0x68cdffu; recomp_jump(c, 0x68ce01u); return;
}
__attribute__((noinline)) void fn_0068ce01(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0068ce01 FLD float ptr [ESP + 0x8] */
    {   /* 0068ce05 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ce06 FMUL float ptr [ESI + 0x18] */
        double v_ = (double)rdf32((c->r[6] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0068ce09 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068ce0c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068ce0d MOV ECX,ESI */
    {   /* 0068ce0f CALL 0x68ccb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ce14u);
        recomp_call(c, 0x68ccb0u);
    }
    c->eip = 0x68ce0fu; recomp_jump(c, 0x68ce14u); return;
}
__attribute__((noinline)) void fn_0068ce14(X86 *RECOMP_CTX c) {
    {   /* 0068ce14 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068ce15 RET 0x4 */
}
__attribute__((noinline)) void fn_0068ce20(X86 *RECOMP_CTX c) {
    {   /* 0068ce20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068ce21 MOV ESI,ECX */
    {   /* 0068ce23 CALL 0x690330 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ce28u);
        recomp_call(c, 0x690330u);
    }
    c->eip = 0x68ce23u; recomp_jump(c, 0x68ce28u); return;
}
__attribute__((noinline)) void fn_0068ce28(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0068ce28 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0068ce2b MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0068ce2e TEST byte ptr [ECX + 0x58],0x2 */
        uint32_t r_ = (rd8((c->r[1] + 0x58u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68ce32u; recomp_jump(c, 0x68ce66u); return; }  /* 0068ce32 JE 0x68ce66 */
    c->eip = 0x68ce32u; recomp_jump(c, 0x68ce34u); return;
}
__attribute__((noinline)) void fn_0068ce34(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0068ce34 MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 0068ce37 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68ce39u; recomp_jump(c, 0x68ce53u); return; }  /* 0068ce39 JE 0x68ce53 */
    c->eip = 0x68ce39u; recomp_jump(c, 0x68ce3bu); return;
}
__attribute__((noinline)) void fn_0068ce3b(X86 *RECOMP_CTX c) {
    {   /* 0068ce3b CALL 0x68a4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ce40u);
        recomp_call(c, 0x68a4d0u);
    }
    c->eip = 0x68ce3bu; recomp_jump(c, 0x68ce40u); return;
}
__attribute__((noinline)) void fn_0068ce40(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x18u)));  /* 0068ce40 FLD float ptr [ESI + 0x18] */
    {   /* 0068ce43 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fset(c, 0, -(ST(c, 0)));  /* 0068ce44 FCHS */
    {   /* 0068ce46 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068ce49 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068ce4a MOV ECX,ESI */
    {   /* 0068ce4c CALL 0x68ccb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ce51u);
        recomp_call(c, 0x68ccb0u);
    }
    c->eip = 0x68ce4cu; recomp_jump(c, 0x68ce51u); return;
}
__attribute__((noinline)) void fn_0068ce51(X86 *RECOMP_CTX c) {
    {   /* 0068ce51 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068ce52 RET */
}
__attribute__((noinline)) void fn_0068ce53(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x18u)));  /* 0068ce53 FLD float ptr [ESI + 0x18] */
    {   /* 0068ce56 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ce57 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fset(c, 0, -(ST(c, 0)));  /* 0068ce59 FCHS */
    {   /* 0068ce5b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068ce5e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068ce5f MOV ECX,ESI */
    {   /* 0068ce61 CALL 0x68ccb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ce66u);
        recomp_call(c, 0x68ccb0u);
    }
    c->eip = 0x68ce61u; recomp_jump(c, 0x68ce66u); return;
}
__attribute__((noinline)) void fn_0068ce66(X86 *RECOMP_CTX c) {
    {   /* 0068ce66 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068ce67 RET */
}
__attribute__((noinline)) void fn_0068d030(X86 *RECOMP_CTX c) {
    c->eip = 0x68d030u; recomp_jump(c, 0x677110u); return;  /* 0068d030 JMP 0x677110 */
}
__attribute__((noinline)) void fn_0068d2e0(X86 *RECOMP_CTX c) {
    {   /* 0068d2e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d2e2 PUSH 0x986608 */
        uint32_t v_ = 0x986608u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0068d2e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0068d2ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0068d2ee MOV dword ptr FS:[0x0],ESP */
    {   /* 0068d2f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d2f6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068d2f7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0068d2f9 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa33814u));  /* 0068d2fd MOV dword ptr [ESI],0xa33814 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x61u))) & 0xffu);  /* 0068d303 MOV AL,byte ptr [ESI + 0x61] */
    {   /* 0068d306 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0068d308 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x68d310u; recomp_jump(c, 0x68d320u); return; }  /* 0068d310 JE 0x68d320 */
    c->eip = 0x68d310u; recomp_jump(c, 0x68d312u); return;
}
__attribute__((noinline)) void fn_0068d312(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0068d312 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0068d315 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68d317u; recomp_jump(c, 0x68d320u); return; }  /* 0068d317 JE 0x68d320 */
    c->eip = 0x68d317u; recomp_jump(c, 0x68d319u); return;
}
__attribute__((noinline)) void fn_0068d319(X86 *RECOMP_CTX c) {
    {   /* 0068d319 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d31b CALL 0x418d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d320u);
        recomp_call(c, 0x418d00u);
    }
    c->eip = 0x68d31bu; recomp_jump(c, 0x68d320u); return;
}
__attribute__((noinline)) void fn_0068d320(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0068d320 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0068d322 MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 0068d32a CALL 0x677110 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d32fu);
        recomp_call(c, 0x677110u);
    }
    c->eip = 0x68d32au; recomp_jump(c, 0x68d32fu); return;
}
__attribute__((noinline)) void fn_0068d32f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0068d32f MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0068d333 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0068d334 MOV dword ptr FS:[0x0],ECX */
    {   /* 0068d33b ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068d33e RET */
}
__attribute__((noinline)) void fn_0068d340(X86 *RECOMP_CTX c) {
    {   /* 0068d340 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068d341 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0068d343 MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 0068d346 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068d348 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x68d349u; recomp_jump(c, 0x68d354u); return; }  /* 0068d349 JE 0x68d354 */
    c->eip = 0x68d349u; recomp_jump(c, 0x68d34bu); return;
}
__attribute__((noinline)) void fn_0068d34b(X86 *RECOMP_CTX c) {
    {   /* 0068d34b CALL 0x68a4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d350u);
        recomp_call(c, 0x68a4d0u);
    }
    c->eip = 0x68d34bu; recomp_jump(c, 0x68d350u); return;
}
__attribute__((noinline)) void fn_0068d350(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0068d350 MOV EDI,EAX */
    c->eip = 0x68d352u; recomp_jump(c, 0x68d356u); return;  /* 0068d352 JMP 0x68d356 */
}
__attribute__((noinline)) void fn_0068d354(X86 *RECOMP_CTX c) {
    {   /* 0068d354 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68d354u; recomp_jump(c, 0x68d356u); return;
}
__attribute__((noinline)) void fn_0068d356(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0068d356 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0068d359 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68d35bu; recomp_jump(c, 0x68d3e3u); return; }  /* 0068d35b JE 0x68d3e3 */
    c->eip = 0x68d35bu; recomp_jump(c, 0x68d361u); return;
}
__attribute__((noinline)) void fn_0068d361(X86 *RECOMP_CTX c) {
    {   /* 0068d361 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68d363u; recomp_jump(c, 0x68d3e3u); return; }  /* 0068d363 JE 0x68d3e3 */
    c->eip = 0x68d363u; recomp_jump(c, 0x68d365u); return;
}
__attribute__((noinline)) void fn_0068d365(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0068d365 MOV ECX,dword ptr [EAX + 0x58] */
    {   /* 0068d368 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68d36au; recomp_jump(c, 0x68d3c0u); return; }  /* 0068d36a JE 0x68d3c0 */
    c->eip = 0x68d36au; recomp_jump(c, 0x68d36cu); return;
}
__attribute__((noinline)) void fn_0068d36c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0068d36c MOV EAX,dword ptr [ECX] */
    {   /* 0068d36e CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x68d371u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68d36eu; recomp_jump(c, 0x68d371u); return;
}
__attribute__((noinline)) void fn_0068d371(X86 *RECOMP_CTX c) {
    {   /* 0068d371 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68d373u; recomp_jump(c, 0x68d3c0u); return; }  /* 0068d373 JNE 0x68d3c0 */
    c->eip = 0x68d373u; recomp_jump(c, 0x68d375u); return;
}
__attribute__((noinline)) void fn_0068d375(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068d375 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0068d378 MOV EDX,dword ptr [ECX] */
    {   /* 0068d37a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d37b CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x68d381u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68d37bu; recomp_jump(c, 0x68d381u); return;
}
__attribute__((noinline)) void fn_0068d381(X86 *RECOMP_CTX c) {
    {   /* 0068d381 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68d383u; recomp_jump(c, 0x68d3a3u); return; }  /* 0068d383 JNE 0x68d3a3 */
    c->eip = 0x68d383u; recomp_jump(c, 0x68d385u); return;
}
__attribute__((noinline)) void fn_0068d385(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068d385 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0068d388 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d38a PUSH 0x50525453 */
        uint32_t v_ = 0x50525453u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d38f ADD ECX,0x68 */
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
    {   /* 0068d392 CALL 0x68ab60 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d397u);
        recomp_call(c, 0x68ab60u);
    }
    c->eip = 0x68d392u; recomp_jump(c, 0x68d397u); return;
}
__attribute__((noinline)) void fn_0068d397(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068d397 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0068d39a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d39c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d39e CALL 0x5e9700 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d3a3u);
        recomp_call(c, 0x5e9700u);
    }
    c->eip = 0x68d39eu; recomp_jump(c, 0x68d3a3u); return;
}
__attribute__((noinline)) void fn_0068d3a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0068d3a3 MOV EAX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0068d3a6 MOV ECX,dword ptr [EAX + 0x58] */
    {   /* 0068d3a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d3aa CALL 0x61a5c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d3afu);
        recomp_call(c, 0x61a5c0u);
    }
    c->eip = 0x68d3aau; recomp_jump(c, 0x68d3afu); return;
}
__attribute__((noinline)) void fn_0068d3af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0068d3af MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0068d3b2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d3b4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d3b5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d3b6 CALL 0x67bbb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d3bbu);
        recomp_call(c, 0x67bbb0u);
    }
    c->eip = 0x68d3b6u; recomp_jump(c, 0x68d3bbu); return;
}
__attribute__((noinline)) void fn_0068d3bb(X86 *RECOMP_CTX c) {
    {   /* 0068d3bb ADD ESP,0xc */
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
    c->eip = 0x68d3beu; recomp_jump(c, 0x68d3dcu); return;  /* 0068d3be JMP 0x68d3dc */
}
__attribute__((noinline)) void fn_0068d3c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068d3c0 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0068d3c3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d3c5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d3c6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d3c7 CALL 0x67bbb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d3ccu);
        recomp_call(c, 0x67bbb0u);
    }
    c->eip = 0x68d3c7u; recomp_jump(c, 0x68d3ccu); return;
}
__attribute__((noinline)) void fn_0068d3cc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068d3cc MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0068d3cf MOV EDX,dword ptr [ECX] */
    {   /* 0068d3d1 ADD ESP,0xc */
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
    {   /* 0068d3d4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d3d6 CALL dword ptr [EDX + 0x8c] */
        uint32_t t_ = rd32((c->r[2] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x68d3dcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68d3d6u; recomp_jump(c, 0x68d3dcu); return;
}
__attribute__((noinline)) void fn_0068d3dc(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x3cu), (uint32_t)(0x0u));  /* 0068d3dc MOV dword ptr [ESI + 0x3c],0x0 */
    c->eip = 0x68d3dcu; recomp_jump(c, 0x68d3e3u); return;
}
__attribute__((noinline)) void fn_0068d3e3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x61u))) & 0xffu);  /* 0068d3e3 MOV AL,byte ptr [ESI + 0x61] */
    {   /* 0068d3e6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68d3e8u; recomp_jump(c, 0x68d3fcu); return; }  /* 0068d3e8 JE 0x68d3fc */
    c->eip = 0x68d3e8u; recomp_jump(c, 0x68d3eau); return;
}
__attribute__((noinline)) void fn_0068d3ea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0068d3ea MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0068d3ed TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68d3efu; recomp_jump(c, 0x68d3fcu); return; }  /* 0068d3ef JE 0x68d3fc */
    c->eip = 0x68d3efu; recomp_jump(c, 0x68d3f1u); return;
}
__attribute__((noinline)) void fn_0068d3f1(X86 *RECOMP_CTX c) {
    {   /* 0068d3f1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d3f3 CALL 0x418d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d3f8u);
        recomp_call(c, 0x418d00u);
    }
    c->eip = 0x68d3f3u; recomp_jump(c, 0x68d3f8u); return;
}
__attribute__((noinline)) void fn_0068d3f8(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x61u), (uint8_t)(0x0u));  /* 0068d3f8 MOV byte ptr [ESI + 0x61],0x0 */
    c->eip = 0x68d3f8u; recomp_jump(c, 0x68d3fcu); return;
}
__attribute__((noinline)) void fn_0068d3fc(X86 *RECOMP_CTX c) {
    {   /* 0068d3fc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068d3fd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068d3fe RET */
}
__attribute__((noinline)) void fn_0068d400(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0068d400 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0068d404 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d405 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068d406 MOV ESI,ECX */
    {   /* 0068d408 CALL 0x678a20 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d40du);
        recomp_call(c, 0x678a20u);
    }
    c->eip = 0x68d408u; recomp_jump(c, 0x68d40du); return;
}
__attribute__((noinline)) void fn_0068d40d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068d40d MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0068d410 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068d411 ADD EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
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
    {   /* 0068d414 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68d416u; recomp_jump(c, 0x68d41bu); return; }  /* 0068d416 JNE 0x68d41b */
    c->eip = 0x68d416u; recomp_jump(c, 0x68d418u); return;
}
__attribute__((noinline)) void fn_0068d418(X86 *RECOMP_CTX c) {
    {   /* 0068d418 ADD EAX,0x1c */
        uint32_t a_ = c->r[0], b_ = 0x1cu;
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
    c->eip = 0x68d418u; recomp_jump(c, 0x68d41bu); return;
}
__attribute__((noinline)) void fn_0068d41b(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068d41b RET 0x4 */
}
__attribute__((noinline)) void fn_0068d420(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0068d420 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0068d424 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d425 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068d426 MOV ESI,ECX */
    {   /* 0068d428 CALL 0x678a30 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d42du);
        recomp_call(c, 0x678a30u);
    }
    c->eip = 0x68d428u; recomp_jump(c, 0x68d42du); return;
}
__attribute__((noinline)) void fn_0068d42d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0068d42d MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0068d430 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0068d432 MOV dword ptr [ESP + 0x8],0x0 */
    if (c->eflags_zf) { c->eip = 0x68d43au; recomp_jump(c, 0x68d443u); return; }  /* 0068d43a JE 0x68d443 */
    c->eip = 0x68d43au; recomp_jump(c, 0x68d43cu); return;
}
__attribute__((noinline)) void fn_0068d43c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0068d43c MOV ECX,dword ptr [EAX + 0xc] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 0068d43f MOV dword ptr [ESP + 0x8],ECX */
    c->eip = 0x68d43fu; recomp_jump(c, 0x68d443u); return;
}
__attribute__((noinline)) void fn_0068d443(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0068d443 MOV ECX,dword ptr [0xad7800] */
    {   /* 0068d449 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xcu);  /* 0068d44b LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0068d44f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d450 CALL 0x45a020 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d455u);
        recomp_call(c, 0x45a020u);
    }
    c->eip = 0x68d450u; recomp_jump(c, 0x68d455u); return;
}
__attribute__((noinline)) void fn_0068d455(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0068d455 MOV ECX,dword ptr [0xad7800] */
    {   /* 0068d45b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x40u);  /* 0068d45d LEA EAX,dword ptr [ESI + 0x40] */
    {   /* 0068d460 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d461 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d466u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x68d461u; recomp_jump(c, 0x68d466u); return;
}
__attribute__((noinline)) void fn_0068d466(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0068d466 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0068d469 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68d46bu; recomp_jump(c, 0x68d4a0u); return; }  /* 0068d46b JNE 0x68d4a0 */
    c->eip = 0x68d46bu; recomp_jump(c, 0x68d46du); return;
}
__attribute__((noinline)) void fn_0068d46d(X86 *RECOMP_CTX c) {
    {   /* 0068d46d PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 0068d46f LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 0068d472 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0068d473 MOV ECX,dword ptr [0xad7800] */
    {   /* 0068d479 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d47eu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x68d479u; recomp_jump(c, 0x68d47eu); return;
}
__attribute__((noinline)) void fn_0068d47e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0068d47e MOV ECX,dword ptr [0xad7800] */
    {   /* 0068d484 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x48u);  /* 0068d486 LEA EDX,dword ptr [ESI + 0x48] */
    {   /* 0068d489 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d48a CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d48fu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x68d48au; recomp_jump(c, 0x68d48fu); return;
}
__attribute__((noinline)) void fn_0068d48f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0068d48f MOV ECX,dword ptr [0xad7800] */
    {   /* 0068d495 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d497 ADD ESI,0x54 */
        uint32_t a_ = c->r[6], b_ = 0x54u;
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
    {   /* 0068d49a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d49b CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d4a0u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x68d49bu; recomp_jump(c, 0x68d4a0u); return;
}
__attribute__((noinline)) void fn_0068d4a0(X86 *RECOMP_CTX c) {
    {   /* 0068d4a0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068d4a1 RET 0x4 */
}
__attribute__((noinline)) void fn_0068d4b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0068d4b0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0068d4b4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d4b5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d4b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068d4b7 MOV ESI,ECX */
    {   /* 0068d4b9 CALL 0x678a70 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d4beu);
        recomp_call(c, 0x678a70u);
    }
    c->eip = 0x68d4b9u; recomp_jump(c, 0x68d4beu); return;
}
__attribute__((noinline)) void fn_0068d4be(X86 *RECOMP_CTX c) {
    {   /* 0068d4be PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0068d4c0 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0068d4c4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0068d4c5 MOV ECX,dword ptr [0xad7800] */
    {   /* 0068d4cb CALL 0x457560 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d4d0u);
        recomp_call(c, 0x457560u);
    }
    c->eip = 0x68d4cbu; recomp_jump(c, 0x68d4d0u); return;
}
__attribute__((noinline)) void fn_0068d4d0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0068d4d0 MOV EDX,dword ptr [ESP + 0xc] */
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0068d4d4 MOV BL,AL */
    {   /* 0068d4d6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x40u);  /* 0068d4d8 LEA EAX,dword ptr [ESI + 0x40] */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[2]));  /* 0068d4db MOV dword ptr [ESI + 0x3c],EDX */
    c->r[1] = rd32(0xad7800u);  /* 0068d4de MOV ECX,dword ptr [0xad7800] */
    {   /* 0068d4e4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d4e5 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d4eau);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x68d4e5u; recomp_jump(c, 0x68d4eau); return;
}
__attribute__((noinline)) void fn_0068d4ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0068d4ea MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0068d4ee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68d4f0u; recomp_jump(c, 0x68d531u); return; }  /* 0068d4f0 JNE 0x68d531 */
    c->eip = 0x68d4f0u; recomp_jump(c, 0x68d4f2u); return;
}
__attribute__((noinline)) void fn_0068d4f2(X86 *RECOMP_CTX c) {
    {   /* 0068d4f2 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68d4f4u; recomp_jump(c, 0x68d531u); return; }  /* 0068d4f4 JNE 0x68d531 */
    c->eip = 0x68d4f4u; recomp_jump(c, 0x68d4f6u); return;
}
__attribute__((noinline)) void fn_0068d4f6(X86 *RECOMP_CTX c) {
    {   /* 0068d4f6 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 0068d4f8 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 0068d4fb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0068d4fc MOV ECX,dword ptr [0xad7800] */
    {   /* 0068d502 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d507u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x68d502u; recomp_jump(c, 0x68d507u); return;
}
__attribute__((noinline)) void fn_0068d507(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0068d507 MOV ECX,dword ptr [0xad7800] */
    {   /* 0068d50d PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x48u);  /* 0068d50f LEA EDX,dword ptr [ESI + 0x48] */
    {   /* 0068d512 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d513 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d518u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x68d513u; recomp_jump(c, 0x68d518u); return;
}
__attribute__((noinline)) void fn_0068d518(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0068d518 MOV ECX,dword ptr [0xad7800] */
    {   /* 0068d51e PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x54u);  /* 0068d520 LEA EAX,dword ptr [ESI + 0x54] */
    {   /* 0068d523 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d524 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d529u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x68d524u; recomp_jump(c, 0x68d529u); return;
}
__attribute__((noinline)) void fn_0068d529(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x60u), (uint8_t)((uint8_t)c->r[3]));  /* 0068d529 MOV byte ptr [ESI + 0x60],BL */
    {   /* 0068d52c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068d52d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068d52e RET 0x4 */
}
__attribute__((noinline)) void fn_0068d531(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x60u), (uint8_t)(0x1u));  /* 0068d531 MOV byte ptr [ESI + 0x60],0x1 */
    {   /* 0068d535 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068d536 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068d537 RET 0x4 */
}
__attribute__((noinline)) void fn_0068d540(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0068d540 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0068d544 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d545 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068d546 MOV ESI,ECX */
    {   /* 0068d548 CALL 0x678aa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d54du);
        recomp_call(c, 0x678aa0u);
    }
    c->eip = 0x68d548u; recomp_jump(c, 0x68d54du); return;
}
__attribute__((noinline)) void fn_0068d54d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0068d54d MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0068d550 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68d552u; recomp_jump(c, 0x68d584u); return; }  /* 0068d552 JE 0x68d584 */
    c->eip = 0x68d552u; recomp_jump(c, 0x68d554u); return;
}
__attribute__((noinline)) void fn_0068d554(X86 *RECOMP_CTX c) {
    {   /* 0068d554 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d556 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d55b PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d560 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d562 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d563 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d568u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x68d563u; recomp_jump(c, 0x68d568u); return;
}
__attribute__((noinline)) void fn_0068d568(X86 *RECOMP_CTX c) {
    {   /* 0068d568 ADD ESP,0x4 */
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
    {   /* 0068d56b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d56c CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x68d571u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x68d56cu; recomp_jump(c, 0x68d571u); return;
}
__attribute__((noinline)) void fn_0068d571(X86 *RECOMP_CTX c) {
    {   /* 0068d571 ADD ESP,0x14 */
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
    {   /* 0068d574 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 0068d576 MOV dword ptr [ESI + 0x3c],EAX */
    if (!c->eflags_zf) { c->eip = 0x68d579u; recomp_jump(c, 0x68d584u); return; }  /* 0068d579 JNE 0x68d584 */
    c->eip = 0x68d579u; recomp_jump(c, 0x68d57bu); return;
}
__attribute__((noinline)) void fn_0068d57b(X86 *RECOMP_CTX c) {
    {   /* 0068d57b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068d57d MOV ECX,ESI */
    {   /* 0068d57f CALL 0x678170 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d584u);
        recomp_call(c, 0x678170u);
    }
    c->eip = 0x68d57fu; recomp_jump(c, 0x68d584u); return;
}
__attribute__((noinline)) void fn_0068d584(X86 *RECOMP_CTX c) {
    {   /* 0068d584 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068d585 RET 0x4 */
}
__attribute__((noinline)) void fn_0068d590(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0068d590 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0068d594 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 0068d598 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068d599 MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0068d59b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0068d59f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d5a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d5a1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068d5a2 MOV ECX,ESI */
    {   /* 0068d5a4 CALL 0x678900 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d5a9u);
        recomp_call(c, 0x678900u);
    }
    c->eip = 0x68d5a4u; recomp_jump(c, 0x68d5a9u); return;
}
__attribute__((noinline)) void fn_0068d5a9(X86 *RECOMP_CTX c) {
    {   /* 0068d5a9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 0068d5ab MOV dword ptr [ESI + 0x3c],EAX */
    wr8((c->r[6] + 0x40u), (uint8_t)((uint8_t)c->r[0]));  /* 0068d5ae MOV byte ptr [ESI + 0x40],AL */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[0]));  /* 0068d5b1 MOV dword ptr [ESI + 0x44],EAX */
    wr32(c->r[6], (uint32_t)(0xa33814u));  /* 0068d5b4 MOV dword ptr [ESI],0xa33814 */
    c->r[2] = rd32(0xb482d0u);  /* 0068d5ba MOV EDX,dword ptr [0xb482d0] */
    c->r[1] = (c->r[6] + 0x48u);  /* 0068d5c0 LEA ECX,dword ptr [ESI + 0x48] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0068d5c3 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xb482d4u);  /* 0068d5c5 MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0068d5cb MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(0xb482d8u);  /* 0068d5ce MOV EDX,dword ptr [0xb482d8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0068d5d4 MOV dword ptr [ECX + 0x8],EDX */
    c->r[2] = rd32(0xb482d0u);  /* 0068d5d7 MOV EDX,dword ptr [0xb482d0] */
    c->r[1] = (c->r[6] + 0x54u);  /* 0068d5dd LEA ECX,dword ptr [ESI + 0x54] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0068d5e0 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xb482d4u);  /* 0068d5e2 MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0068d5e8 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(0xb482d8u);  /* 0068d5eb MOV EDX,dword ptr [0xb482d8] */
    wr8((c->r[6] + 0x60u), (uint8_t)((uint8_t)c->r[0]));  /* 0068d5f1 MOV byte ptr [ESI + 0x60],AL */
    wr8((c->r[6] + 0x61u), (uint8_t)((uint8_t)c->r[0]));  /* 0068d5f4 MOV byte ptr [ESI + 0x61],AL */
    c->r[0] = c->r[6];  /* 0068d5f7 MOV EAX,ESI */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0068d5f9 MOV dword ptr [ECX + 0x8],EDX */
    {   /* 0068d5fc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0068d5fd RET 0xc */
}
__attribute__((noinline)) void fn_0068d600(X86 *RECOMP_CTX c) {
    {   /* 0068d600 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068d601 MOV ESI,ECX */
    {   /* 0068d603 CALL 0x68d2e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d608u);
        recomp_call(c, 0x68d2e0u);
    }
    c->eip = 0x68d603u; recomp_jump(c, 0x68d608u); return;
}
__attribute__((noinline)) void fn_0068d608(X86 *RECOMP_CTX c) {
    {   /* 0068d608 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68d60du; recomp_jump(c, 0x68d618u); return; }  /* 0068d60d JE 0x68d618 */
    c->eip = 0x68d60du; recomp_jump(c, 0x68d60fu); return;
}
__attribute__((noinline)) void fn_0068d60f(X86 *RECOMP_CTX c) {
    {   /* 0068d60f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d610 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d615u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x68d610u; recomp_jump(c, 0x68d615u); return;
}
__attribute__((noinline)) void fn_0068d615(X86 *RECOMP_CTX c) {
    {   /* 0068d615 ADD ESP,0x4 */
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
    c->eip = 0x68d615u; recomp_jump(c, 0x68d618u); return;
}
__attribute__((noinline)) void fn_0068d618(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0068d618 MOV EAX,ESI */
    {   /* 0068d61a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068d61b RET 0x4 */
}
__attribute__((noinline)) void fn_0068d620(X86 *RECOMP_CTX c) {
    {   /* 0068d620 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d622 PUSH 0x98662b */
        uint32_t v_ = 0x98662bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0068d627 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0068d62d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0068d62e MOV dword ptr FS:[0x0],ESP */
    {   /* 0068d635 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d636 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d637 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d638 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068d63a MOV ESI,ECX */
    {   /* 0068d63c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d641u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x68d63cu; recomp_jump(c, 0x68d641u); return;
}
__attribute__((noinline)) void fn_0068d641(X86 *RECOMP_CTX c) {
    {   /* 0068d641 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0068d644 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0068d648 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0068d64a MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x68d652u; recomp_jump(c, 0x68d66bu); return; }  /* 0068d652 JE 0x68d66b */
    c->eip = 0x68d652u; recomp_jump(c, 0x68d654u); return;
}
__attribute__((noinline)) void fn_0068d654(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0068d654 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0068d657 MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0068d65a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 0068d65b MOV ECX,dword ptr [ESI + 0x24] */
    {   /* 0068d65e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d65f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0068d660 MOV ECX,EAX */
    {   /* 0068d662 CALL 0x68d590 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d667u);
        recomp_call(c, 0x68d590u);
    }
    c->eip = 0x68d662u; recomp_jump(c, 0x68d667u); return;
}
__attribute__((noinline)) void fn_0068d667(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0068d667 MOV EDI,EAX */
    c->eip = 0x68d669u; recomp_jump(c, 0x68d66du); return;  /* 0068d669 JMP 0x68d66d */
}
__attribute__((noinline)) void fn_0068d66b(X86 *RECOMP_CTX c) {
    {   /* 0068d66b XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68d66bu; recomp_jump(c, 0x68d66du); return;
}
__attribute__((noinline)) void fn_0068d66d(X86 *RECOMP_CTX c) {
    {   /* 0068d66d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068d66e MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0068d670 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0068d678 CALL 0x6789e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d67du);
        recomp_call(c, 0x6789e0u);
    }
    c->eip = 0x68d678u; recomp_jump(c, 0x68d67du); return;
}
__attribute__((noinline)) void fn_0068d67d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x3cu));  /* 0068d67d MOV EDX,dword ptr [ESI + 0x3c] */
    wr32((c->r[7] + 0x3cu), (uint32_t)(c->r[2]));  /* 0068d680 MOV dword ptr [EDI + 0x3c],EDX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x40u))) & 0xffu);  /* 0068d683 MOV AL,byte ptr [ESI + 0x40] */
    wr8((c->r[7] + 0x40u), (uint8_t)((uint8_t)c->r[0]));  /* 0068d686 MOV byte ptr [EDI + 0x40],AL */
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0068d689 MOV ECX,dword ptr [ESI + 0x44] */
    wr32((c->r[7] + 0x44u), (uint32_t)(c->r[1]));  /* 0068d68c MOV dword ptr [EDI + 0x44],ECX */
    c->r[2] = (c->r[6] + 0x48u);  /* 0068d68f LEA EDX,dword ptr [ESI + 0x48] */
    c->r[1] = rd32(c->r[2]);  /* 0068d692 MOV ECX,dword ptr [EDX] */
    c->r[0] = (c->r[7] + 0x48u);  /* 0068d694 LEA EAX,dword ptr [EDI + 0x48] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0068d697 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 0068d699 MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0068d69c MOV dword ptr [EAX + 0x4],ECX */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0068d69f MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0068d6a2 MOV dword ptr [EAX + 0x8],EDX */
    c->r[0] = (c->r[6] + 0x54u);  /* 0068d6a5 LEA EAX,dword ptr [ESI + 0x54] */
    c->r[2] = rd32(c->r[0]);  /* 0068d6a8 MOV EDX,dword ptr [EAX] */
    c->r[1] = (c->r[7] + 0x54u);  /* 0068d6aa LEA ECX,dword ptr [EDI + 0x54] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0068d6ad MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0068d6af MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0068d6b2 MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0068d6b5 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0068d6b8 MOV dword ptr [ECX + 0x8],EAX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[6] + 0x60u))) & 0xffu);  /* 0068d6bb MOV CL,byte ptr [ESI + 0x60] */
    wr8((c->r[7] + 0x60u), (uint8_t)((uint8_t)c->r[1]));  /* 0068d6be MOV byte ptr [EDI + 0x60],CL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x61u))) & 0xffu);  /* 0068d6c1 MOV AL,byte ptr [ESI + 0x61] */
    {   /* 0068d6c4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68d6c6u; recomp_jump(c, 0x68d6ddu); return; }  /* 0068d6c6 JE 0x68d6dd */
    c->eip = 0x68d6c6u; recomp_jump(c, 0x68d6c8u); return;
}
__attribute__((noinline)) void fn_0068d6c8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x61u))) & 0xffu);  /* 0068d6c8 MOV AL,byte ptr [EDI + 0x61] */
    {   /* 0068d6cb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68d6cdu; recomp_jump(c, 0x68d6ddu); return; }  /* 0068d6cd JNE 0x68d6dd */
    c->eip = 0x68d6cdu; recomp_jump(c, 0x68d6cfu); return;
}
__attribute__((noinline)) void fn_0068d6cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0068d6cf MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0068d6d2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68d6d4u; recomp_jump(c, 0x68d6ddu); return; }  /* 0068d6d4 JE 0x68d6dd */
    c->eip = 0x68d6d4u; recomp_jump(c, 0x68d6d6u); return;
}
__attribute__((noinline)) void fn_0068d6d6(X86 *RECOMP_CTX c) {
    {   /* 0068d6d6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d6d8 CALL 0x419270 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d6ddu);
        recomp_call(c, 0x419270u);
    }
    c->eip = 0x68d6d8u; recomp_jump(c, 0x68d6ddu); return;
}
__attribute__((noinline)) void fn_0068d6dd(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[6] + 0x61u))) & 0xffu);  /* 0068d6dd MOV DL,byte ptr [ESI + 0x61] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0068d6e0 MOV ECX,dword ptr [ESP + 0xc] */
    wr8((c->r[7] + 0x61u), (uint8_t)((uint8_t)c->r[2]));  /* 0068d6e4 MOV byte ptr [EDI + 0x61],DL */
    c->r[0] = c->r[7];  /* 0068d6e7 MOV EAX,EDI */
    {   /* 0068d6e9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068d6ea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0068d6eb MOV dword ptr FS:[0x0],ECX */
    {   /* 0068d6f2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068d6f5 RET */
}
__attribute__((noinline)) void fn_0068d700(X86 *RECOMP_CTX c) {
    {   /* 0068d700 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0068d702 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0068d708 PUSH 0x986656 */
        uint32_t v_ = 0x986656u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d70d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0068d70e MOV dword ptr FS:[0x0],ESP */
    {   /* 0068d715 SUB ESP,0x78 */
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
    {   /* 0068d718 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d719 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d71a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x98u));  /* 0068d71b MOV ESI,dword ptr [ESP + 0x98] */
    c->r[3] = c->r[1];  /* 0068d722 MOV EBX,ECX */
    {   /* 0068d724 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068d725 MOV ECX,ESI */
    {   /* 0068d727 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d72cu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x68d727u; recomp_jump(c, 0x68d72cu); return;
}
__attribute__((noinline)) void fn_0068d72c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0068d72c MOV ECX,EAX */
    {   /* 0068d72e CALL 0x4a75d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d733u);
        recomp_call(c, 0x4a75d0u);
    }
    c->eip = 0x68d72eu; recomp_jump(c, 0x68d733u); return;
}
__attribute__((noinline)) void fn_0068d733(X86 *RECOMP_CTX c) {
    {   /* 0068d733 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0068d735 MOV ECX,ESI */
    if (c->eflags_zf) { c->eip = 0x68d737u; recomp_jump(c, 0x68d95cu); return; }  /* 0068d737 JE 0x68d95c */
    c->eip = 0x68d737u; recomp_jump(c, 0x68d73du); return;
}
__attribute__((noinline)) void fn_0068d73d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0068d73d MOV EAX,dword ptr [ESI] */
    {   /* 0068d73f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d741 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d743 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0068d744 MOV dword ptr [ESP + 0x28],0x0 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 0068d74c MOV dword ptr [ESP + 0x2c],0x0 */
    {   /* 0068d754 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x68d75au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68d754u; recomp_jump(c, 0x68d75au); return;
}
__attribute__((noinline)) void fn_0068d75a(X86 *RECOMP_CTX c) {
    {   /* 0068d75a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d75b CALL 0x667660 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d760u);
        recomp_call(c, 0x667660u);
    }
    c->eip = 0x68d75bu; recomp_jump(c, 0x68d760u); return;
}
__attribute__((noinline)) void fn_0068d760(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0068d760 MOV ESI,EAX */
    {   /* 0068d762 ADD ESP,0x10 */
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
    {   /* 0068d765 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68d767u; recomp_jump(c, 0x68db00u); return; }  /* 0068d767 JE 0x68db00 */
    c->eip = 0x68d767u; recomp_jump(c, 0x68d76du); return;
}
__attribute__((noinline)) void fn_0068d76d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0068d76d LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0068d771 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d772 PUSH 0x43fa0000 */
        uint32_t v_ = 0x43fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068d777 MOV ECX,ESI */
    {   /* 0068d779 CALL 0x4de0e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d77eu);
        recomp_call(c, 0x4de0e0u);
    }
    c->eip = 0x68d779u; recomp_jump(c, 0x68d77eu); return;
}
__attribute__((noinline)) void fn_0068d77e(X86 *RECOMP_CTX c) {
    {   /* 0068d77e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0068d77f LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0068d783 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d788u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x68d783u; recomp_jump(c, 0x68d788u); return;
}
__attribute__((noinline)) void fn_0068d788(X86 *RECOMP_CTX c) {
    {   /* 0068d788 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0068d78a LEA EAX,dword ptr [ESP + 0x1c] */
    c->r[7] = c->r[7];  /* 0068d78e MOV EDI,EDI */
    c->eip = 0x68d78eu; recomp_jump(c, 0x68d790u); return;
}
__attribute__((noinline)) void fn_0068d790(X86 *RECOMP_CTX c) {
    {   /* 0068d790 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x68d793u; recomp_jump(c, 0x68d796u); return; }  /* 0068d793 JE 0x68d796 */
    c->eip = 0x68d793u; recomp_jump(c, 0x68d795u); return;
}
__attribute__((noinline)) void fn_0068d795(X86 *RECOMP_CTX c) {
    {   /* 0068d795 INC ECX */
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
    c->eip = 0x68d795u; recomp_jump(c, 0x68d796u); return;
}
__attribute__((noinline)) void fn_0068d796(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0068d796 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0068d799 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68d79bu; recomp_jump(c, 0x68d790u); return; }  /* 0068d79b JNE 0x68d790 */
    c->eip = 0x68d79bu; recomp_jump(c, 0x68d79du); return;
}
__attribute__((noinline)) void fn_0068d79d(X86 *RECOMP_CTX c) {
    c->r[1] = imul2_32_f(c, c->r[1], 0xdu);  /* 0068d79d IMUL ECX,ECX,0xd */
    {   /* 0068d7a0 INC ECX */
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
    c->r[6] = c->r[1];  /* 0068d7a1 MOV ESI,ECX */
    c->r[2] = (c->r[6] + c->r[6] * 2u);  /* 0068d7a3 LEA EDX,dword ptr [ESI + ESI*0x2] */
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 0068d7a6 SHL EDX,0x2 */
    {   /* 0068d7a9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 0068d7aa MOV dword ptr [ESP + 0x1c],ESI */
    {   /* 0068d7ae CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d7b3u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x68d7aeu; recomp_jump(c, 0x68d7b3u); return;
}
__attribute__((noinline)) void fn_0068d7b3(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0068d7b3 MOV EDI,EAX */
    {   /* 0068d7b5 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[7]));  /* 0068d7b8 MOV dword ptr [ESP + 0x24],EDI */
    {   /* 0068d7bc TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x0u));  /* 0068d7be MOV dword ptr [ESP + 0x90],0x0 */
    if (c->eflags_zf) { c->eip = 0x68d7c9u; recomp_jump(c, 0x68d7ddu); return; }  /* 0068d7c9 JE 0x68d7dd */
    c->eip = 0x68d7c9u; recomp_jump(c, 0x68d7cbu); return;
}
__attribute__((noinline)) void fn_0068d7cb(X86 *RECOMP_CTX c) {
    {   /* 0068d7cb PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d7d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d7d1 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d7d3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d7d4 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d7d9u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x68d7d4u; recomp_jump(c, 0x68d7d9u); return;
}
__attribute__((noinline)) void fn_0068d7d9(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0068d7d9 MOV EAX,EDI */
    c->eip = 0x68d7dbu; recomp_jump(c, 0x68d7dfu); return;  /* 0068d7db JMP 0x68d7df */
}
__attribute__((noinline)) void fn_0068d7dd(X86 *RECOMP_CTX c) {
    {   /* 0068d7dd XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68d7ddu; recomp_jump(c, 0x68d7dfu); return;
}
__attribute__((noinline)) void fn_0068d7df(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x98u));  /* 0068d7df MOV EDI,dword ptr [ESP + 0x98] */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0068d7e6 MOV dword ptr [EDI],EAX */
    {   /* 0068d7e8 ADD EBX,0x48 */
        uint32_t a_ = c->r[3], b_ = 0x48u;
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
    c->r[1] = rd32(c->r[3]);  /* 0068d7eb MOV ECX,dword ptr [EBX] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0068d7ed MOV dword ptr [EAX],ECX */
    c->r[2] = rd32((c->r[3] + 0x4u));  /* 0068d7ef MOV EDX,dword ptr [EBX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0068d7f2 MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0068d7f5 MOV ECX,dword ptr [EBX + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0068d7f8 MOV dword ptr [EAX + 0x8],ECX */
    c->r[0] = (c->r[4] + 0x1cu);  /* 0068d7fb LEA EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x90u), (uint32_t)(0xffffffffu));  /* 0068d7ff MOV dword ptr [ESP + 0x90],0xffffffff */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0068d80a MOV dword ptr [ESP + 0x10],EAX */
    c->r[6] = 0xcu;  /* 0068d80e MOV ESI,0xc */
    c->eip = 0x68d80eu; recomp_jump(c, 0x68d813u); return;
}
__attribute__((noinline)) void fn_0068d813(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0068d813 MOV ECX,dword ptr [EAX] */
    {   /* 0068d815 CALL 0x4dde10 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d81au);
        recomp_call(c, 0x4dde10u);
    }
    c->eip = 0x68d815u; recomp_jump(c, 0x68d81au); return;
}
__attribute__((noinline)) void fn_0068d81a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[7]);  /* 0068d81a MOV EBX,dword ptr [EDI] */
    c->r[1] = rd32(c->r[0]);  /* 0068d81c MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0068d81e MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0068d821 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0068d824 ADD EBX,ESI */
        uint32_t a_ = c->r[3], b_ = c->r[6];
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
    wr32(c->r[3], (uint32_t)(c->r[1]));  /* 0068d826 MOV dword ptr [EBX],ECX */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[2]));  /* 0068d828 MOV dword ptr [EBX + 0x4],EDX */
    {   /* 0068d82b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 0068d82d MOV dword ptr [ESP + 0x2c],ECX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 0068d831 MOV dword ptr [ESP + 0x30],EDX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0068d835 MOV dword ptr [ESP + 0x34],EAX */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[0]));  /* 0068d839 MOV dword ptr [EBX + 0x8],EAX */
    {   /* 0068d83c ADD ESI,0xc */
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
    {   /* 0068d83f CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d844u);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x68d83fu; recomp_jump(c, 0x68d844u); return;
}
__attribute__((noinline)) void fn_0068d844(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0068d844 MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0068d848 MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0068d84c FILD dword ptr [ESP + 0x18] */
    {   /* 0068d850 ADD ESP,0x4 */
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
    c->r[0] = c->r[6];  /* 0068d853 MOV EAX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[2]));  /* 0068d855 MOV dword ptr [ESP + 0x3c],EDX */
    {   /* 0068d859 FMUL float ptr [0xa33854] */
        double v_ = (double)rdf32(0xa33854u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = 0x4u;  /* 0068d85f MOV ECX,0x4 */
    {   /* 0068d864 ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    c->eip = 0x68d864u; recomp_jump(c, 0x68d867u); return;
}
__attribute__((noinline)) void fn_0068d867(X86 *RECOMP_CTX c) {
L_0068d867: ;
    fpush_st(c, 0);  /* 0068d867 FLD ST0 */
    c->r[3] = rd32(c->r[7]);  /* 0068d869 MOV EBX,dword ptr [EDI] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 0068d86b FCOS */
    {   /* 0068d86d ADD EBX,EAX */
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
    {   /* 0068d86f ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    {   /* 0068d872 DEC ECX */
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
    fpush_st(c, 1);  /* 0068d873 FLD ST1 */
    fset(c, 0, fx87_exact(c, sin(ST(c, 0))));  /* 0068d875 FSIN */
    fxch(c, 1);  /* 0068d877 FXCH ST0,ST1 */
    {   /* 0068d879 FMUL float ptr [0x9fb0fc] */
        double v_ = (double)rdf32(0x9fb0fcu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0068d87f FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068d883 FMUL float ptr [0x9fb0fc] */
        double v_ = (double)rdf32(0x9fb0fcu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x4cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0068d891 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x34u));  /* 0068d895 MOV EBP,dword ptr [ESP + 0x34] */
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0068d899 FLD float ptr [ESP + 0x2c] */
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0068d89d MOV dword ptr [EBX],EBP */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 0068d89f FADD ST1 */
    {   /* 0068d8a1 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x38u));  /* 0068d8a5 MOV EBP,dword ptr [ESP + 0x38] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0068d8a9 MOV dword ptr [EBX + 0x4],EBP */
    fdrop(c);  /* 0068d8ac FSTP ST0 */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[2]));  /* 0068d8ae MOV dword ptr [EBX + 0x8],EDX */
    {   /* 0068d8b1 FADD float ptr [0xa20268] */
        double v_ = (double)rdf32(0xa20268u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0068d867u); }  /* 0068d8b7 JNE 0x68d867 */
    c->eip = 0x68d8b7u; recomp_jump(c, 0x68d8b9u); return;
}
__attribute__((noinline)) void fn_0068d8b9(X86 *RECOMP_CTX c) {
    {   /* 0068d8b9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fdrop(c);  /* 0068d8bb FSTP ST0 */
    {   /* 0068d8bd CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d8c2u);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x68d8bdu; recomp_jump(c, 0x68d8c2u); return;
}
__attribute__((noinline)) void fn_0068d8c2(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0068d8c2 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0068d8c6 MOV EAX,dword ptr [ESP + 0x34] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0068d8ca FILD dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 0068d8ce MOV dword ptr [ESP + 0x4c],EAX */
    c->r[2] = rd32((c->r[4] + 0x4cu));  /* 0068d8d2 MOV EDX,dword ptr [ESP + 0x4c] */
    {   /* 0068d8d6 FMUL float ptr [0xa094e4] */
        double v_ = (double)rdf32(0xa094e4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0068d8dc ADD ESP,0x4 */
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
    c->r[0] = c->r[6];  /* 0068d8df MOV EAX,ESI */
    c->r[1] = 0x8u;  /* 0068d8e1 MOV ECX,0x8 */
    {   /* 0068d8e6 ADD ESI,0x60 */
        uint32_t a_ = c->r[6], b_ = 0x60u;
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
    c->r[4] = c->r[4];  /* 0068d8e9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x68d8e9u; recomp_jump(c, 0x68d8f0u); return;
}
__attribute__((noinline)) void fn_0068d8f0(X86 *RECOMP_CTX c) {
L_0068d8f0: ;
    fpush_st(c, 0);  /* 0068d8f0 FLD ST0 */
    c->r[3] = rd32(c->r[7]);  /* 0068d8f2 MOV EBX,dword ptr [EDI] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 0068d8f4 FCOS */
    {   /* 0068d8f6 ADD EBX,EAX */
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
    {   /* 0068d8f8 ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    {   /* 0068d8fb DEC ECX */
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
    fpush_st(c, 1);  /* 0068d8fc FLD ST1 */
    fset(c, 0, fx87_exact(c, sin(ST(c, 0))));  /* 0068d8fe FSIN */
    fxch(c, 1);  /* 0068d900 FXCH ST0,ST1 */
    {   /* 0068d902 FMUL float ptr [0x9fb160] */
        double v_ = (double)rdf32(0x9fb160u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0068d908 FSTP float ptr [ESP + 0x58] */
        wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068d90c FMUL float ptr [0x9fb160] */
        double v_ = (double)rdf32(0x9fb160u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x58u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0068d91a FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x40u));  /* 0068d91e MOV EBP,dword ptr [ESP + 0x40] */
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0068d922 MOV dword ptr [EBX],EBP */
    {   /* 0068d924 FADD float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0068d928 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x44u));  /* 0068d92c MOV EBP,dword ptr [ESP + 0x44] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0068d930 MOV dword ptr [EBX + 0x4],EBP */
    {   /* 0068d933 FADD float ptr [0xa094e0] */
        double v_ = (double)rdf32(0xa094e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[2]));  /* 0068d939 MOV dword ptr [EBX + 0x8],EDX */
    if (!c->eflags_zf) { recomp_jump(c, 0x0068d8f0u); }  /* 0068d93c JNE 0x68d8f0 */
    c->eip = 0x68d93cu; recomp_jump(c, 0x68d93eu); return;
}
__attribute__((noinline)) void fn_0068d93e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0068d93e MOV ECX,dword ptr [ESP + 0x10] */
    fdrop(c);  /* 0068d942 FSTP ST0 */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0068d944 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 0068d947 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0068d949 MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x68d94du; recomp_jump(c, 0x68d813u); return; }  /* 0068d94d JNE 0x68d813 */
    c->eip = 0x68d94du; recomp_jump(c, 0x68d953u); return;
}
__attribute__((noinline)) void fn_0068d953(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0068d953 MOV EAX,dword ptr [ESP + 0x18] */
    c->eip = 0x68d957u; recomp_jump(c, 0x68db02u); return;  /* 0068d957 JMP 0x68db02 */
}
__attribute__((noinline)) void fn_0068d95c(X86 *RECOMP_CTX c) {
    {   /* 0068d95c CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d961u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x68d95cu; recomp_jump(c, 0x68d961u); return;
}
__attribute__((noinline)) void fn_0068d961(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0068d961 MOV ECX,EAX */
    {   /* 0068d963 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d968u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x68d963u; recomp_jump(c, 0x68d968u); return;
}
__attribute__((noinline)) void fn_0068d968(X86 *RECOMP_CTX c) {
    {   /* 0068d968 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68d96au; recomp_jump(c, 0x68db00u); return; }  /* 0068d96a JNE 0x68db00 */
    c->eip = 0x68d96au; recomp_jump(c, 0x68d970u); return;
}
__attribute__((noinline)) void fn_0068d970(X86 *RECOMP_CTX c) {
    {   /* 0068d970 PUSH 0x4b0 */
        uint32_t v_ = 0x4b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x64u));  /* 0068d975 MOV dword ptr [ESP + 0x1c],0x64 */
    {   /* 0068d97d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d982u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x68d97du; recomp_jump(c, 0x68d982u); return;
}
__attribute__((noinline)) void fn_0068d982(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0068d982 MOV EDI,EAX */
    {   /* 0068d984 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[7]));  /* 0068d987 MOV dword ptr [ESP + 0x24],EDI */
    {   /* 0068d98b XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068d98d CMP EDI,EBP */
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
    wr32((c->r[4] + 0x90u), (uint32_t)(0x1u));  /* 0068d98f MOV dword ptr [ESP + 0x90],0x1 */
    if (c->eflags_zf) { c->eip = 0x68d99au; recomp_jump(c, 0x68d9adu); return; }  /* 0068d99a JE 0x68d9ad */
    c->eip = 0x68d99au; recomp_jump(c, 0x68d99cu); return;
}
__attribute__((noinline)) void fn_0068d99c(X86 *RECOMP_CTX c) {
    {   /* 0068d99c PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d9a1 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d9a3 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d9a5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068d9a6 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d9abu);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x68d9a6u; recomp_jump(c, 0x68d9abu); return;
}
__attribute__((noinline)) void fn_0068d9ab(X86 *RECOMP_CTX c) {
    c->eip = 0x68d9abu; recomp_jump(c, 0x68d9afu); return;  /* 0068d9ab JMP 0x68d9af */
}
__attribute__((noinline)) void fn_0068d9ad(X86 *RECOMP_CTX c) {
    {   /* 0068d9ad XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68d9adu; recomp_jump(c, 0x68d9afu); return;
}
__attribute__((noinline)) void fn_0068d9af(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x98u));  /* 0068d9af MOV EBX,dword ptr [ESP + 0x98] */
    wr32(c->r[3], (uint32_t)(c->r[7]));  /* 0068d9b6 MOV dword ptr [EBX],EDI */
    c->r[2] = rd32(c->r[6]);  /* 0068d9b8 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0068d9ba MOV ECX,ESI */
    wr32((c->r[4] + 0x90u), (uint32_t)(0xffffffffu));  /* 0068d9bc MOV dword ptr [ESP + 0x90],0xffffffff */
    {   /* 0068d9c7 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x68d9cdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68d9c7u; recomp_jump(c, 0x68d9cdu); return;
}
__attribute__((noinline)) void fn_0068d9cd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0068d9cd MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0068d9cf MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0068d9d2 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 0068d9d5 MOV dword ptr [ESP + 0x28],ECX */
    {   /* 0068d9d9 ADD ESI,0x20 */
        uint32_t a_ = c->r[6], b_ = 0x20u;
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
    c->r[1] = rd32(c->r[6]);  /* 0068d9dc MOV ECX,dword ptr [ESI] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 0068d9de MOV dword ptr [ESP + 0x2c],EDX */
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0068d9e2 MOV EDX,dword ptr [ESI + 0x4] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0068d9e5 MOV dword ptr [ESP + 0x30],EAX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0068d9e9 MOV EAX,dword ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[1]));  /* 0068d9ec MOV dword ptr [ESP + 0x58],ECX */
    {   /* 0068d9f0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x68u);  /* 0068d9f1 LEA ECX,dword ptr [ESP + 0x68] */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[2]));  /* 0068d9f5 MOV dword ptr [ESP + 0x60],EDX */
    {   /* 0068d9f9 CALL 0x716c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x68d9feu);
        recomp_call(c, 0x716c30u);
    }
    c->eip = 0x68d9f9u; recomp_jump(c, 0x68d9feu); return;
}
__attribute__((noinline)) void fn_0068d9fe(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x40u);  /* 0068d9fe LEA EAX,dword ptr [ESP + 0x40] */
    {   /* 0068da02 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x5cu);  /* 0068da03 LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 0068da07 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x6cu);  /* 0068da08 LEA ECX,dword ptr [ESP + 0x6c] */
    wr32((c->r[4] + 0x48u), (uint32_t)(0x0u));  /* 0068da0c MOV dword ptr [ESP + 0x48],0x0 */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x437a0000u));  /* 0068da14 MOV dword ptr [ESP + 0x4c],0x437a0000 */
    wr32((c->r[4] + 0x50u), (uint32_t)(0x0u));  /* 0068da1c MOV dword ptr [ESP + 0x50],0x0 */
    {   /* 0068da24 CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68da29u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x68da24u; recomp_jump(c, 0x68da29u); return;
}
__attribute__((noinline)) void fn_0068da29(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0068da2f MOV dword ptr [ESP + 0x10],EBP */
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0068da3a FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    fxch(c, 1);  /* 0068da45 FXCH ST0,ST1 */
    {   /* 0068da47 FSUB float ptr [0xa0e974] */
        double v_ = (double)rdf32(0xa0e974u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0068da4d FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0068da51 FLD float ptr [ESP + 0x2c] */
    {   /* 0068da55 FSUB float ptr [0xa0e974] */
        double v_ = (double)rdf32(0xa0e974u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0068da5b FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068da5f FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x68da5fu; recomp_jump(c, 0x68da63u); return;
}
__attribute__((noinline)) void fn_0068da63(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0068da63 FILD dword ptr [ESP + 0x10] */
    {   /* 0068da67 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[5];  /* 0068da69 MOV ESI,EBP */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0068da6b MOV dword ptr [ESP + 0x14],EDI */
    {   /* 0068da6f FMUL float ptr [0x9fb0fc] */
        double v_ = (double)rdf32(0x9fb0fcu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0068da75 ADD EBP,0x78 */
        uint32_t a_ = c->r[5], b_ = 0x78u;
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
    {   /* 0068da78 FADD float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0068da7c FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x68da7cu; recomp_jump(c, 0x68da80u); return;
}
__attribute__((noinline)) void fn_0068da80(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0068da80 FILD dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0068da84 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0068da88 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = (c->r[4] + 0x24u);  /* 0068da8c LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0068da90 FMUL float ptr [0x9fb0fc] */
        double v_ = (double)rdf32(0x9fb0fcu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 0068da96 MOV dword ptr [ESP + 0x34],EDX */
    {   /* 0068da9a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad51b0u);  /* 0068da9b MOV ECX,dword ptr [0xad51b0] */
    {   /* 0068daa1 FADD float ptr [ESP + 0x30] */
        double v_ = (double)rdf32((c->r[4] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[2] = (c->r[4] + 0x38u);  /* 0068daa5 LEA EDX,dword ptr [ESP + 0x38] */
    {   /* 0068daa9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 0068daaa MOV dword ptr [ESP + 0x44],EAX */
    {   /* 0068daae FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068dab2 CALL 0x43ce50 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dab7u);
        recomp_call(c, 0x43ce50u);
    }
    c->eip = 0x68dab2u; recomp_jump(c, 0x68dab7u); return;
}
__attribute__((noinline)) void fn_0068dab7(X86 *RECOMP_CTX c) {
    {   /* 0068dab7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68dab9u; recomp_jump(c, 0x68dac3u); return; }  /* 0068dab9 JE 0x68dac3 */
    c->eip = 0x68dab9u; recomp_jump(c, 0x68dabbu); return;
}
__attribute__((noinline)) void fn_0068dabb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0068dabb MOV EAX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0068dabf MOV dword ptr [ESP + 0x3c],EAX */
    c->eip = 0x68dabfu; recomp_jump(c, 0x68dac3u); return;
}
__attribute__((noinline)) void fn_0068dac3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0068dac3 MOV ECX,dword ptr [EBX] */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0068dac5 MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 0068dac9 ADD ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0068dacb MOV dword ptr [ECX],EDX */
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0068dacd MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 0068dad1 ADD ESI,0xc */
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
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0068dad4 MOV dword ptr [ECX + 0x4],EAX */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0068dad7 MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 0068dadb INC EDI */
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
    {   /* 0068dadc CMP EDI,0xa */
        uint32_t a_ = c->r[7], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0068dadf MOV dword ptr [ECX + 0x8],EDX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0068dae2 MOV dword ptr [ESP + 0x14],EDI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x68dae6u; recomp_jump(c, 0x68da80u); return; }  /* 0068dae6 JL 0x68da80 */
    c->eip = 0x68dae6u; recomp_jump(c, 0x68dae8u); return;
}
__attribute__((noinline)) void fn_0068dae8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0068dae8 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0068daec INC EAX */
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
    {   /* 0068daed CMP EAX,0xa */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0068daf0 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x68daf4u; recomp_jump(c, 0x68da63u); return; }  /* 0068daf4 JL 0x68da63 */
    c->eip = 0x68daf4u; recomp_jump(c, 0x68dafau); return;
}
__attribute__((noinline)) void fn_0068dafa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0068dafa MOV EAX,dword ptr [ESP + 0x18] */
    c->eip = 0x68dafeu; recomp_jump(c, 0x68db02u); return;  /* 0068dafe JMP 0x68db02 */
}
__attribute__((noinline)) void fn_0068db00(X86 *RECOMP_CTX c) {
    {   /* 0068db00 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68db00u; recomp_jump(c, 0x68db02u); return;
}
__attribute__((noinline)) void fn_0068db02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x88u));  /* 0068db02 MOV ECX,dword ptr [ESP + 0x88] */
    {   /* 0068db09 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068db0a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068db0b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0068db0c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0068db0d MOV dword ptr FS:[0x0],ECX */
    {   /* 0068db14 ADD ESP,0x84 */
        uint32_t a_ = c->r[4], b_ = 0x84u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0068db1a RET 0xc */
}
__attribute__((noinline)) void fn_0068db20(X86 *RECOMP_CTX c) {
    {   /* 0068db20 SUB ESP,0x6c */
        uint32_t a_ = c->r[4], b_ = 0x6cu;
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
    {   /* 0068db23 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x74u));  /* 0068db24 MOV ESI,dword ptr [ESP + 0x74] */
    c->r[0] = rd32(c->r[6]);  /* 0068db28 MOV EAX,dword ptr [ESI] */
    {   /* 0068db2a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068db2b MOV ECX,ESI */
    {   /* 0068db2d CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x68db33u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68db2du; recomp_jump(c, 0x68db33u); return;
}
__attribute__((noinline)) void fn_0068db33(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x7cu));  /* 0068db33 MOV ECX,dword ptr [ESP + 0x7c] */
    fpush(c, (double)rdf32((c->r[1] + 0x8u)));  /* 0068db37 FLD float ptr [ECX + 0x8] */
    {   /* 0068db3a FSUB float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0068db3d FLD float ptr [ECX + 0x4] */
    {   /* 0068db40 FSUB float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(c->r[1]));  /* 0068db43 FLD float ptr [ECX] */
    {   /* 0068db45 FSUB float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0068db47 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));  /* 0068db4b FST float ptr [ESP + 0xc] */
    fpush_st(c, 1);  /* 0068db4f FLD ST1 */
    {   /* 0068db51 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush_st(c, 1);  /* 0068db5d FLD ST1 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0068db5f FMUL ST2 */
    {   /* 0068db61 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 2);  /* 0068db63 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0068db65 FMUL ST3 */
    {   /* 0068db67 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0068db69 FSQRT */
    {   /* 0068db6b FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    fdrop(c);  /* 0068db6d FSTP ST0 */
    fcom(c, ST(c, 0), (double)rdf32(0xa0e974u));  /* 0068db6f FCOM float ptr [0xa0e974] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0068db75 FNSTSW AX */
    {   /* 0068db77 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x68db7au; recomp_jump(c, 0x68db88u); return; }  /* 0068db7a JP 0x68db88 */
    c->eip = 0x68db7au; recomp_jump(c, 0x68db7cu); return;
}
__attribute__((noinline)) void fn_0068db7c(X86 *RECOMP_CTX c) {
    {   /* 0068db7c FMUL float ptr [0xa33858] */
        double v_ = (double)rdf32(0xa33858u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0068db82 FSTP float ptr [ESP + 0x78] */
        wrf32((c->r[4] + 0x78u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x68db86u; recomp_jump(c, 0x68dbb3u); return;  /* 0068db86 JMP 0x68dbb3 */
}
__attribute__((noinline)) void fn_0068db88(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(0x9fb170u));  /* 0068db88 FCOM float ptr [0x9fb170] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0068db8e FNSTSW AX */
    {   /* 0068db90 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x68db93u; recomp_jump(c, 0x68dba9u); return; }  /* 0068db93 JP 0x68dba9 */
    c->eip = 0x68db93u; recomp_jump(c, 0x68db95u); return;
}
__attribute__((noinline)) void fn_0068db95(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb170u));  /* 0068db95 FLD float ptr [0x9fb170] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0068db9b FSUB ST1 */
    {   /* 0068db9d FMUL float ptr [0xa33858] */
        double v_ = (double)rdf32(0xa33858u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0068dba3 FSTP float ptr [ESP + 0x78] */
        wrf32((c->r[4] + 0x78u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x68dba7u; recomp_jump(c, 0x68dbb1u); return;  /* 0068dba7 JMP 0x68dbb1 */
}
__attribute__((noinline)) void fn_0068dba9(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x78u), (uint32_t)(0x0u));  /* 0068dba9 MOV dword ptr [ESP + 0x78],0x0 */
    c->eip = 0x68dba9u; recomp_jump(c, 0x68dbb1u); return;
}
__attribute__((noinline)) void fn_0068dbb1(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0068dbb1 FSTP ST0 */
    c->eip = 0x68dbb1u; recomp_jump(c, 0x68dbb3u); return;
}
__attribute__((noinline)) void fn_0068dbb3(X86 *RECOMP_CTX c) {
    {   /* 0068dbb3 ADD ESI,0x20 */
        uint32_t a_ = c->r[6], b_ = 0x20u;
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
    c->r[1] = rd32(c->r[6]);  /* 0068dbb6 MOV ECX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0068dbb8 MOV EDX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0068dbbb MOV EAX,dword ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0068dbbe MOV dword ptr [ESP + 0x20],ECX */
    c->r[1] = 0x9u;  /* 0068dbc2 MOV ECX,0x9 */
    c->r[6] = 0xad0b10u;  /* 0068dbc7 MOV ESI,0xad0b10 */
    c->r[7] = (c->r[4] + 0x2cu);  /* 0068dbcc LEA EDI,dword ptr [ESP + 0x2c] */
    rep_movsd(c);  /* 0068dbd0 MOVSD.REP */
    {   /* 0068dbd2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0068dbd3 LEA ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 0068dbd7 MOV dword ptr [ESP + 0x28],EDX */
    {   /* 0068dbdb CALL 0x716c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dbe0u);
        recomp_call(c, 0x716c30u);
    }
    c->eip = 0x68dbdbu; recomp_jump(c, 0x68dbe0u); return;
}
__attribute__((noinline)) void fn_0068dbe0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x50u);  /* 0068dbe0 LEA EAX,dword ptr [ESP + 0x50] */
    {   /* 0068dbe4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0068dbe5 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0068dbe9 CALL 0x717280 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dbeeu);
        recomp_call(c, 0x717280u);
    }
    c->eip = 0x68dbe9u; recomp_jump(c, 0x68dbeeu); return;
}
__attribute__((noinline)) void fn_0068dbee(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x2cu);  /* 0068dbee LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0068dbf2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xcu);  /* 0068dbf3 LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0068dbf7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0068dbf8 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0068dbfc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dbfd CALL 0x717120 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dc02u);
        recomp_call(c, 0x717120u);
    }
    c->eip = 0x68dbfdu; recomp_jump(c, 0x68dc02u); return;
}
__attribute__((noinline)) void fn_0068dc02(X86 *RECOMP_CTX c) {
    {   /* 0068dc02 ADD ESP,0xc */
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
    c->r[1] = (c->r[4] + 0x14u);  /* 0068dc05 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0068dc09 CALL 0x43a350 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dc0eu);
        recomp_call(c, 0x43a350u);
    }
    c->eip = 0x68dc09u; recomp_jump(c, 0x68dc0eu); return;
}
__attribute__((noinline)) void fn_0068dc0e(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0068dc0e FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0068dc10 FLD float ptr [ESP + 0x14] */
    {   /* 0068dc14 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 0068dc15 FABS */
    {   /* 0068dc17 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068dc18 FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb4e0u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0068dc28 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 0068dc2e FLD ST1 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0068dc30 FMUL ST2 */
    {   /* 0068dc32 FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068dc34 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0068dc38 FSTP ST1 */
        fcopy(c, 1, 0);
        fdrop(c);
    }
    {   /* 0068dc3a ADD ESP,0x6c */
        uint32_t a_ = c->r[4], b_ = 0x6cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068dc3d RET */
}
__attribute__((noinline)) void fn_0068dc40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0068dc40 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32((c->r[1] + 0x68u));  /* 0068dc46 MOV EAX,dword ptr [ECX + 0x68] */
    {   /* 0068dc49 ADD ECX,0x68 */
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
    {   /* 0068dc4c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dc4d CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x68dc50u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68dc4du; recomp_jump(c, 0x68dc50u); return;
}
__attribute__((noinline)) void fn_0068dc50(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fc208u));  /* 0068dc50 FLD float ptr [0x9fc208] */
    {   /* 0068dc56 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068dc58 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068dc5a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68dc5cu; recomp_jump(c, 0x68dcb5u); return; }  /* 0068dc5c JE 0x68dcb5 */
    c->eip = 0x68dc5cu; recomp_jump(c, 0x68dc5eu); return;
}
__attribute__((noinline)) void fn_0068dc5e(X86 *RECOMP_CTX c) {
    {   /* 0068dc5e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    ;  /* 0068dc5f NOP */
    c->eip = 0x68dc5fu; recomp_jump(c, 0x68dc60u); return;
}
__attribute__((noinline)) void fn_0068dc60(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 0068dc60 MOV ESI,dword ptr [EAX + 0x4] */
    {   /* 0068dc63 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68dc65u; recomp_jump(c, 0x68dc6cu); return; }  /* 0068dc65 JNE 0x68dc6c */
    c->eip = 0x68dc65u; recomp_jump(c, 0x68dc67u); return;
}
__attribute__((noinline)) void fn_0068dc67(X86 *RECOMP_CTX c) {
    {   /* 0068dc67 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x68dc6au; recomp_jump(c, 0x68dc9du); return; }  /* 0068dc6a JE 0x68dc9d */
    c->eip = 0x68dc6au; recomp_jump(c, 0x68dc6cu); return;
}
__attribute__((noinline)) void fn_0068dc6c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0068dc6c MOV EDX,dword ptr [EAX] */
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 0068dc6e MOV EAX,dword ptr [EDX + 0xc] */
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0068dc71 MOV EAX,dword ptr [EAX + 0x1c] */
    c->r[0] = rd32((c->r[0] + 0x58u));  /* 0068dc74 MOV EAX,dword ptr [EAX + 0x58] */
    {   /* 0068dc77 TEST EAX,0x70000 */
        uint32_t r_ = (c->r[0] & 0x70000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68dc7cu; recomp_jump(c, 0x68dc97u); return; }  /* 0068dc7c JE 0x68dc97 */
    c->eip = 0x68dc7cu; recomp_jump(c, 0x68dc7eu); return;
}
__attribute__((noinline)) void fn_0068dc7e(X86 *RECOMP_CTX c) {
    {   /* 0068dc7e TEST EAX,0x40000 */
        uint32_t r_ = (c->r[0] & 0x40000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68dc83u; recomp_jump(c, 0x68dc97u); return; }  /* 0068dc83 JE 0x68dc97 */
    c->eip = 0x68dc83u; recomp_jump(c, 0x68dc85u); return;
}
__attribute__((noinline)) void fn_0068dc85(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x4u)));  /* 0068dc85 FCOM float ptr [EDX + 0x4] */
    {   /* 0068dc88 INC EDI */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0068dc89 FNSTSW AX */
    {   /* 0068dc8b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x68dc8eu; recomp_jump(c, 0x68dc97u); return; }  /* 0068dc8e JP 0x68dc97 */
    c->eip = 0x68dc8eu; recomp_jump(c, 0x68dc90u); return;
}
__attribute__((noinline)) void fn_0068dc90(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0068dc90 FSTP ST0 */
    c->r[1] = c->r[2];  /* 0068dc92 MOV ECX,EDX */
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0068dc94 FLD float ptr [EDX + 0x4] */
    c->eip = 0x68dc94u; recomp_jump(c, 0x68dc97u); return;
}
__attribute__((noinline)) void fn_0068dc97(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0068dc97 MOV EAX,ESI */
    {   /* 0068dc99 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68dc9bu; recomp_jump(c, 0x68dc60u); return; }  /* 0068dc9b JNE 0x68dc60 */
    c->eip = 0x68dc9bu; recomp_jump(c, 0x68dc9du); return;
}
__attribute__((noinline)) void fn_0068dc9d(X86 *RECOMP_CTX c) {
    {   /* 0068dc9d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fdrop(c);  /* 0068dc9f FSTP ST0 */
    {   /* 0068dca1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x68dca2u; recomp_jump(c, 0x68dcb7u); return; }  /* 0068dca2 JE 0x68dcb7 */
    c->eip = 0x68dca2u; recomp_jump(c, 0x68dca4u); return;
}
__attribute__((noinline)) void fn_0068dca4(X86 *RECOMP_CTX c) {
    {   /* 0068dca4 CMP EDI,dword ptr [0xade388] */
        uint32_t a_ = c->r[7], b_ = rd32(0xade388u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x68dcaau; recomp_jump(c, 0x68dcb7u); return; }  /* 0068dcaa JLE 0x68dcb7 */
    c->eip = 0x68dcaau; recomp_jump(c, 0x68dcacu); return;
}
__attribute__((noinline)) void fn_0068dcac(X86 *RECOMP_CTX c) {
    {   /* 0068dcac PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dcae CALL 0x678170 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dcb3u);
        recomp_call(c, 0x678170u);
    }
    c->eip = 0x68dcaeu; recomp_jump(c, 0x68dcb3u); return;
}
__attribute__((noinline)) void fn_0068dcb3(X86 *RECOMP_CTX c) {
    {   /* 0068dcb3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068dcb4 RET */
}
__attribute__((noinline)) void fn_0068dcb5(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0068dcb5 FSTP ST0 */
    c->eip = 0x68dcb5u; recomp_jump(c, 0x68dcb7u); return;
}
__attribute__((noinline)) void fn_0068dcb7(X86 *RECOMP_CTX c) {
    {   /* 0068dcb7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068dcb8 RET */
}
__attribute__((noinline)) void fn_0068dcc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0068dcc0 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32(0xae61c4u);  /* 0068dcc4 MOV ECX,dword ptr [0xae61c4] */
    {   /* 0068dcca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dccb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dccc CALL 0x68db20 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dcd1u);
        recomp_call(c, 0x68db20u);
    }
    c->eip = 0x68dcccu; recomp_jump(c, 0x68dcd1u); return;
}
__attribute__((noinline)) void fn_0068dcd1(X86 *RECOMP_CTX c) {
    {   /* 0068dcd1 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0068dcd5 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32(0xae61c4u);  /* 0068dcd9 MOV EAX,dword ptr [0xae61c4] */
    {   /* 0068dcde PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dcdf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dce0 CALL 0x68db20 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dce5u);
        recomp_call(c, 0x68db20u);
    }
    c->eip = 0x68dce0u; recomp_jump(c, 0x68dce5u); return;
}
__attribute__((noinline)) void fn_0068dce5(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 0068dce5 FLD ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0068dce7 FLD float ptr [ESP + 0x14] */
    {   /* 0068dceb ADD ESP,0x10 */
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
    {   /* 0068dcee FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0068dcf0 FNSTSW AX */
    {   /* 0068dcf2 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x68dcf5u; recomp_jump(c, 0x68dcfcu); return; }  /* 0068dcf5 JP 0x68dcfc */
    c->eip = 0x68dcf5u; recomp_jump(c, 0x68dcf7u); return;
}
__attribute__((noinline)) void fn_0068dcf7(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0068dcf7 FSTP ST0 */
    {   /* 0068dcf9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068dcfb RET */
}
__attribute__((noinline)) void fn_0068dcfc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0068dcfc FLD float ptr [ESP + 0x4] */
    {   /* 0068dd00 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0068dd02 FNSTSW AX */
    fdrop(c);  /* 0068dd04 FSTP ST0 */
    {   /* 0068dd06 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x68dd09u; recomp_jump(c, 0x68dd11u); return; }  /* 0068dd09 JP 0x68dd11 */
    c->eip = 0x68dd09u; recomp_jump(c, 0x68dd0bu); return;
}
__attribute__((noinline)) void fn_0068dd0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0068dd0b MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068dd10 RET */
}
__attribute__((noinline)) void fn_0068dd11(X86 *RECOMP_CTX c) {
    {   /* 0068dd11 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068dd14 RET */
}
__attribute__((noinline)) void fn_0068dd20(X86 *RECOMP_CTX c) {
    {   /* 0068dd20 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0068dd22 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0068dd28 PUSH 0x986668 */
        uint32_t v_ = 0x986668u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dd2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0068dd2e MOV dword ptr FS:[0x0],ESP */
    {   /* 0068dd35 SUB ESP,0x8 */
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
    {   /* 0068dd38 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dd39 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dd3a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068dd3b MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0068dd3d MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 0068dd40 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068dd42 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x68dd43u; recomp_jump(c, 0x68de84u); return; }  /* 0068dd43 JE 0x68de84 */
    c->eip = 0x68dd43u; recomp_jump(c, 0x68dd49u); return;
}
__attribute__((noinline)) void fn_0068dd49(X86 *RECOMP_CTX c) {
    {   /* 0068dd49 CALL 0x68a4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dd4eu);
        recomp_call(c, 0x68a4d0u);
    }
    c->eip = 0x68dd49u; recomp_jump(c, 0x68dd4eu); return;
}
__attribute__((noinline)) void fn_0068dd4e(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0068dd4e MOV EBP,EAX */
    {   /* 0068dd50 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68dd52u; recomp_jump(c, 0x68de84u); return; }  /* 0068dd52 JE 0x68de84 */
    c->eip = 0x68dd52u; recomp_jump(c, 0x68dd58u); return;
}
__attribute__((noinline)) void fn_0068dd58(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 0068dd58 MOV EAX,dword ptr [ESI + 0x38] */
    {   /* 0068dd5b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dd5d PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dd62 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dd67 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dd69 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dd6a CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x68dd6fu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x68dd6au; recomp_jump(c, 0x68dd6fu); return;
}
__attribute__((noinline)) void fn_0068dd6f(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0068dd6f MOV EBX,EAX */
    {   /* 0068dd71 ADD ESP,0x14 */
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
    {   /* 0068dd74 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68dd76u; recomp_jump(c, 0x68ddbfu); return; }  /* 0068dd76 JNE 0x68ddbf */
    c->eip = 0x68dd76u; recomp_jump(c, 0x68dd78u); return;
}
__attribute__((noinline)) void fn_0068dd78(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0068dd78 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0068dd7b MOV ECX,dword ptr [EAX + 0x1c] */
    c->r[2] = (c->r[4] + 0x10u);  /* 0068dd7e LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0068dd82 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dd83 CALL 0x412fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dd88u);
        recomp_call(c, 0x412fb0u);
    }
    c->eip = 0x68dd83u; recomp_jump(c, 0x68dd88u); return;
}
__attribute__((noinline)) void fn_0068dd88(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0068dd88 MOV ECX,dword ptr [EAX + 0x4] */
    c->r[2] = rd32(c->r[0]);  /* 0068dd8b MOV EDX,dword ptr [EAX] */
    {   /* 0068dd8d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dd8e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dd8f PUSH 0xa33878 */
        uint32_t v_ = 0xa33878u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 0068dd94 MOV dword ptr [ESP + 0x2c],EBX */
    {   /* 0068dd98 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dd9du);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x68dd98u; recomp_jump(c, 0x68dd9du); return;
}
__attribute__((noinline)) void fn_0068dd9d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0068dd9d MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0068dda1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dda2 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dda7u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x68dda2u; recomp_jump(c, 0x68dda7u); return;
}
__attribute__((noinline)) void fn_0068dda7(X86 *RECOMP_CTX c) {
    {   /* 0068dda7 ADD ESP,0x10 */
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
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0068ddaa MOV ECX,dword ptr [ESP + 0x18] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0068ddae MOV dword ptr FS:[0x0],ECX */
    {   /* 0068ddb5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068ddb6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068ddb7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0068ddb8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0068ddb9 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068ddbc RET 0x4 */
}
__attribute__((noinline)) void fn_0068ddbf(X86 *RECOMP_CTX c) {
    {   /* 0068ddbf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0068ddc1 MOV ECX,EBP */
    c->r[7] = (c->r[6] + 0x48u);  /* 0068ddc3 LEA EDI,dword ptr [ESI + 0x48] */
    {   /* 0068ddc6 CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ddcbu);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x68ddc6u; recomp_jump(c, 0x68ddcbu); return;
}
__attribute__((noinline)) void fn_0068ddcb(X86 *RECOMP_CTX c) {
    {   /* 0068ddcb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0068ddcc MOV ECX,EBP */
    {   /* 0068ddce CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ddd3u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x68ddceu; recomp_jump(c, 0x68ddd3u); return;
}
__attribute__((noinline)) void fn_0068ddd3(X86 *RECOMP_CTX c) {
    {   /* 0068ddd3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x54u);  /* 0068ddd4 LEA ECX,dword ptr [ESI + 0x54] */
    {   /* 0068ddd7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad76b4u);  /* 0068ddd8 MOV ECX,dword ptr [0xad76b4] */
    {   /* 0068ddde PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dddf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dde0 CALL 0x4440b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dde5u);
        recomp_call(c, 0x4440b0u);
    }
    c->eip = 0x68dde0u; recomp_jump(c, 0x68dde5u); return;
}
__attribute__((noinline)) void fn_0068dde5(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0068dde5 MOV EBX,EAX */
    {   /* 0068dde7 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68dde9u; recomp_jump(c, 0x68de84u); return; }  /* 0068dde9 JE 0x68de84 */
    c->eip = 0x68dde9u; recomp_jump(c, 0x68ddefu); return;
}
__attribute__((noinline)) void fn_0068ddef(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0068ddef MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0068ddf1 MOV ECX,EBX */
    {   /* 0068ddf3 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x68ddf9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68ddf3u; recomp_jump(c, 0x68ddf9u); return;
}
__attribute__((noinline)) void fn_0068ddf9(X86 *RECOMP_CTX c) {
    {   /* 0068ddf9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68ddfbu; recomp_jump(c, 0x68de66u); return; }  /* 0068ddfb JE 0x68de66 */
    c->eip = 0x68ddfbu; recomp_jump(c, 0x68ddfdu); return;
}
__attribute__((noinline)) void fn_0068ddfd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0068ddfd MOV ECX,dword ptr [EDI] */
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0068ddff MOV EDX,dword ptr [EDI + 0x4] */
    {   /* 0068de02 SUB ESP,0xc */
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
    c->r[0] = c->r[4];  /* 0068de05 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0068de07 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0068de09 MOV ECX,dword ptr [EDI + 0x8] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0068de0c MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0068de0f MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = c->r[3];  /* 0068de12 MOV ECX,EBX */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[3]));  /* 0068de14 MOV dword ptr [ESI + 0x3c],EBX */
    {   /* 0068de17 CALL 0x4cee00 */
        c->r[4] -= 4; wr32(c->r[4], 0x68de1cu);
        recomp_call(c, 0x4cee00u);
    }
    c->eip = 0x68de17u; recomp_jump(c, 0x68de1cu); return;
}
__attribute__((noinline)) void fn_0068de1c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068de1c MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0068de1f MOV EDX,dword ptr [ECX] */
    {   /* 0068de21 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068de23 CALL dword ptr [EDX + 0x178] */
        uint32_t t_ = rd32((c->r[2] + 0x178u));
        c->r[4] -= 4; wr32(c->r[4], 0x68de29u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68de23u; recomp_jump(c, 0x68de29u); return;
}
__attribute__((noinline)) void fn_0068de29(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068de29 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[0] = rd32(c->r[1]);  /* 0068de2c MOV EAX,dword ptr [ECX] */
    {   /* 0068de2e CALL dword ptr [EAX + 0x1c4] */
        uint32_t t_ = rd32((c->r[0] + 0x1c4u));
        c->r[4] -= 4; wr32(c->r[4], 0x68de34u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68de2eu; recomp_jump(c, 0x68de34u); return;
}
__attribute__((noinline)) void fn_0068de34(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068de34 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0068de37 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068de38 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068de39 CALL 0x67b9b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68de3eu);
        recomp_call(c, 0x67b9b0u);
    }
    c->eip = 0x68de39u; recomp_jump(c, 0x68de3eu); return;
}
__attribute__((noinline)) void fn_0068de3e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x3cu));  /* 0068de3e MOV EDX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[2] + 0x58u));  /* 0068de41 MOV ECX,dword ptr [EDX + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0068de44 MOV EAX,dword ptr [ECX] */
    {   /* 0068de46 ADD ESP,0x8 */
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
    {   /* 0068de49 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068de4b CALL dword ptr [EAX + 0x4e4] */
        uint32_t t_ = rd32((c->r[0] + 0x4e4u));
        c->r[4] -= 4; wr32(c->r[4], 0x68de51u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68de4bu; recomp_jump(c, 0x68de51u); return;
}
__attribute__((noinline)) void fn_0068de51(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0068de51 MOV ECX,dword ptr [ESP + 0x18] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0068de55 MOV dword ptr FS:[0x0],ECX */
    {   /* 0068de5c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068de5d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068de5e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0068de5f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0068de60 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068de63 RET 0x4 */
}
__attribute__((noinline)) void fn_0068de66(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0068de66 MOV ECX,EBP */
    {   /* 0068de68 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x68de6du);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x68de68u; recomp_jump(c, 0x68de6du); return;
}
__attribute__((noinline)) void fn_0068de6d(X86 *RECOMP_CTX c) {
    {   /* 0068de6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068de6e PUSH 0xa3385c */
        uint32_t v_ = 0xa3385cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068de73 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68de78u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x68de73u; recomp_jump(c, 0x68de78u); return;
}
__attribute__((noinline)) void fn_0068de78(X86 *RECOMP_CTX c) {
    {   /* 0068de78 ADD ESP,0x8 */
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
    {   /* 0068de7b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0068de7d MOV ECX,EBX */
    {   /* 0068de7f CALL 0x4cd670 */
        c->r[4] -= 4; wr32(c->r[4], 0x68de84u);
        recomp_call(c, 0x4cd670u);
    }
    c->eip = 0x68de7fu; recomp_jump(c, 0x68de84u); return;
}
__attribute__((noinline)) void fn_0068de84(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0068de84 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0068de88 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068de89 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068de8a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0068de8b MOV dword ptr FS:[0x0],ECX */
    {   /* 0068de92 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0068de93 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068de96 RET 0x4 */
}
__attribute__((noinline)) void fn_0068dea0(X86 *RECOMP_CTX c) {
    {   /* 0068dea0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068dea1 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0068dea3 MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 0068dea6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068dea8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x68dea9u; recomp_jump(c, 0x68df28u); return; }  /* 0068dea9 JE 0x68df28 */
    c->eip = 0x68dea9u; recomp_jump(c, 0x68deabu); return;
}
__attribute__((noinline)) void fn_0068deab(X86 *RECOMP_CTX c) {
    {   /* 0068deab CALL 0x68a4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68deb0u);
        recomp_call(c, 0x68a4d0u);
    }
    c->eip = 0x68deabu; recomp_jump(c, 0x68deb0u); return;
}
__attribute__((noinline)) void fn_0068deb0(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0068deb0 MOV EDI,EAX */
    {   /* 0068deb2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68deb4u; recomp_jump(c, 0x68df28u); return; }  /* 0068deb4 JE 0x68df28 */
    c->eip = 0x68deb4u; recomp_jump(c, 0x68deb6u); return;
}
__attribute__((noinline)) void fn_0068deb6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x60u))) & 0xffu);  /* 0068deb6 MOV AL,byte ptr [ESI + 0x60] */
    {   /* 0068deb9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68debbu; recomp_jump(c, 0x68ded2u); return; }  /* 0068debb JE 0x68ded2 */
    c->eip = 0x68debbu; recomp_jump(c, 0x68debdu); return;
}
__attribute__((noinline)) void fn_0068debd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068debd MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0068dec0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68dec2u; recomp_jump(c, 0x68df28u); return; }  /* 0068dec2 JE 0x68df28 */
    c->eip = 0x68dec2u; recomp_jump(c, 0x68dec4u); return;
}
__attribute__((noinline)) void fn_0068dec4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0068dec4 MOV EAX,dword ptr [ECX] */
    {   /* 0068dec6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dec8 CALL dword ptr [EAX + 0x198] */
        uint32_t t_ = rd32((c->r[0] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x68deceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68dec8u; recomp_jump(c, 0x68deceu); return;
}
__attribute__((noinline)) void fn_0068dece(X86 *RECOMP_CTX c) {
    {   /* 0068dece TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68ded0u; recomp_jump(c, 0x68df28u); return; }  /* 0068ded0 JNE 0x68df28 */
    c->eip = 0x68ded0u; recomp_jump(c, 0x68ded2u); return;
}
__attribute__((noinline)) void fn_0068ded2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0068ded2 FLD float ptr [ESI + 0x4] */
    {   /* 0068ded5 FCOMP float ptr [ESI + 0x44] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x44u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0068ded8 FNSTSW AX */
    {   /* 0068deda TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68deddu; recomp_jump(c, 0x68df01u); return; }  /* 0068dedd JNE 0x68df01 */
    c->eip = 0x68deddu; recomp_jump(c, 0x68dedfu); return;
}
__attribute__((noinline)) void fn_0068dedf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x60u))) & 0xffu);  /* 0068dedf MOV AL,byte ptr [ESI + 0x60] */
    {   /* 0068dee2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68dee4u; recomp_jump(c, 0x68df01u); return; }  /* 0068dee4 JNE 0x68df01 */
    c->eip = 0x68dee4u; recomp_jump(c, 0x68dee6u); return;
}
__attribute__((noinline)) void fn_0068dee6(X86 *RECOMP_CTX c) {
    {   /* 0068dee6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068dee7 MOV ECX,ESI */
    {   /* 0068dee9 CALL 0x68dd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x68deeeu);
        recomp_call(c, 0x68dd20u);
    }
    c->eip = 0x68dee9u; recomp_jump(c, 0x68deeeu); return;
}
__attribute__((noinline)) void fn_0068deee(X86 *RECOMP_CTX c) {
    {   /* 0068deee CMP EDI,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[7], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68def4u; recomp_jump(c, 0x68defdu); return; }  /* 0068def4 JNE 0x68defd */
    c->eip = 0x68def4u; recomp_jump(c, 0x68def6u); return;
}
__attribute__((noinline)) void fn_0068def6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0068def6 MOV ECX,ESI */
    {   /* 0068def8 CALL 0x68dc40 */
        c->r[4] -= 4; wr32(c->r[4], 0x68defdu);
        recomp_call(c, 0x68dc40u);
    }
    c->eip = 0x68def8u; recomp_jump(c, 0x68defdu); return;
}
__attribute__((noinline)) void fn_0068defd(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x60u), (uint8_t)(0x1u));  /* 0068defd MOV byte ptr [ESI + 0x60],0x1 */
    c->eip = 0x68defdu; recomp_jump(c, 0x68df01u); return;
}
__attribute__((noinline)) void fn_0068df01(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068df01 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0068df04 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68df06u; recomp_jump(c, 0x68df31u); return; }  /* 0068df06 JE 0x68df31 */
    c->eip = 0x68df06u; recomp_jump(c, 0x68df08u); return;
}
__attribute__((noinline)) void fn_0068df08(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0068df08 MOV EDX,dword ptr [ECX] */
    {   /* 0068df0a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068df0c CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x68df12u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68df0cu; recomp_jump(c, 0x68df12u); return;
}
__attribute__((noinline)) void fn_0068df12(X86 *RECOMP_CTX c) {
    {   /* 0068df12 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68df14u; recomp_jump(c, 0x68df31u); return; }  /* 0068df14 JNE 0x68df31 */
    c->eip = 0x68df14u; recomp_jump(c, 0x68df16u); return;
}
__attribute__((noinline)) void fn_0068df16(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0068df16 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0068df19 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068df1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068df1b CALL 0x67bb20 */
        c->r[4] -= 4; wr32(c->r[4], 0x68df20u);
        recomp_call(c, 0x67bb20u);
    }
    c->eip = 0x68df1bu; recomp_jump(c, 0x68df20u); return;
}
__attribute__((noinline)) void fn_0068df20(X86 *RECOMP_CTX c) {
    {   /* 0068df20 ADD ESP,0x8 */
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
    {   /* 0068df23 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068df24 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068df25 RET 0x4 */
}
__attribute__((noinline)) void fn_0068df28(X86 *RECOMP_CTX c) {
    {   /* 0068df28 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068df2a MOV ECX,ESI */
    {   /* 0068df2c CALL 0x678170 */
        c->r[4] -= 4; wr32(c->r[4], 0x68df31u);
        recomp_call(c, 0x678170u);
    }
    c->eip = 0x68df2cu; recomp_jump(c, 0x68df31u); return;
}
__attribute__((noinline)) void fn_0068df31(X86 *RECOMP_CTX c) {
    {   /* 0068df31 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068df32 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068df33 RET 0x4 */
}
__attribute__((noinline)) void fn_0068df40(X86 *RECOMP_CTX c) {
    {   /* 0068df40 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0068df41 MOV EBP,ESP */
    {   /* 0068df43 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068df46 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068df48 PUSH 0x9866ba */
        uint32_t v_ = 0x9866bau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0068df4d MOV EAX,dword ptr FS:[0x0] */
    {   /* 0068df53 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0068df54 MOV dword ptr FS:[0x0],ESP */
    {   /* 0068df5b SUB ESP,0x4a8 */
        uint32_t a_ = c->r[4], b_ = 0x4a8u;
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
    {   /* 0068df61 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068df62 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068df63 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0068df65 MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 0068df68 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068df6a CMP ECX,EBX */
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
    {   /* 0068df6c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x68df6du; recomp_jump(c, 0x68df7au); return; }  /* 0068df6d JE 0x68df7a */
    c->eip = 0x68df6du; recomp_jump(c, 0x68df6fu); return;
}
__attribute__((noinline)) void fn_0068df6f(X86 *RECOMP_CTX c) {
    {   /* 0068df6f CALL 0x68a4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68df74u);
        recomp_call(c, 0x68a4d0u);
    }
    c->eip = 0x68df6fu; recomp_jump(c, 0x68df74u); return;
}
__attribute__((noinline)) void fn_0068df74(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0068df74 MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x68df78u; recomp_jump(c, 0x68df7eu); return;  /* 0068df78 JMP 0x68df7e */
}
__attribute__((noinline)) void fn_0068df7a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0068df7a MOV dword ptr [ESP + 0x1c],EBX */
    c->eip = 0x68df7au; recomp_jump(c, 0x68df7eu); return;
}
__attribute__((noinline)) void fn_0068df7e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 0068df7e MOV EAX,dword ptr [ESI + 0x38] */
    {   /* 0068df81 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068df82 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068df87 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068df8c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068df8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068df8e CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x68df93u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x68df8eu; recomp_jump(c, 0x68df93u); return;
}
__attribute__((noinline)) void fn_0068df93(X86 *RECOMP_CTX c) {
    {   /* 0068df93 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068df94 CALL 0x467130 */
        c->r[4] -= 4; wr32(c->r[4], 0x68df99u);
        recomp_call(c, 0x467130u);
    }
    c->eip = 0x68df94u; recomp_jump(c, 0x68df99u); return;
}
__attribute__((noinline)) void fn_0068df99(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));  /* 0068df99 FST float ptr [ESP + 0x30] */
    {   /* 0068df9d FCOMP float ptr [0x9f2a2c] */
        fcom(c, ST(c, 0), (double)rdf32(0x9f2a2cu));
        fdrop(c);
    }
    {   /* 0068dfa3 ADD ESP,0x18 */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0068dfa6 FNSTSW AX */
    {   /* 0068dfa8 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x68dfabu; recomp_jump(c, 0x68dfb5u); return; }  /* 0068dfab JP 0x68dfb5 */
    c->eip = 0x68dfabu; recomp_jump(c, 0x68dfadu); return;
}
__attribute__((noinline)) void fn_0068dfad(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(0x42800000u));  /* 0068dfad MOV dword ptr [ESP + 0x18],0x42800000 */
    c->eip = 0x68dfadu; recomp_jump(c, 0x68dfb5u); return;
}
__attribute__((noinline)) void fn_0068dfb5(X86 *RECOMP_CTX c) {
    {   /* 0068dfb5 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dfb7 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dfbcu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x68dfb7u; recomp_jump(c, 0x68dfbcu); return;
}
__attribute__((noinline)) void fn_0068dfbc(X86 *RECOMP_CTX c) {
    {   /* 0068dfbc ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0068dfbf MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0068dfc3 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x4bcu), (uint32_t)(c->r[3]));  /* 0068dfc5 MOV dword ptr [ESP + 0x4bc],EBX */
    if (c->eflags_zf) { c->eip = 0x68dfccu; recomp_jump(c, 0x68dfe9u); return; }  /* 0068dfcc JE 0x68dfe9 */
    c->eip = 0x68dfccu; recomp_jump(c, 0x68dfceu); return;
}
__attribute__((noinline)) void fn_0068dfce(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0068dfce FLD float ptr [ESP + 0x18] */
    {   /* 0068dfd2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068dfd4 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0068dfda PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0068dfdb MOV ECX,EAX */
    {   /* 0068dfdd FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068dfe0 CALL 0x526eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dfe5u);
        recomp_call(c, 0x526eb0u);
    }
    c->eip = 0x68dfe0u; recomp_jump(c, 0x68dfe5u); return;
}
__attribute__((noinline)) void fn_0068dfe5(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0068dfe5 MOV EDI,EAX */
    c->eip = 0x68dfe7u; recomp_jump(c, 0x68dfebu); return;  /* 0068dfe7 JMP 0x68dfeb */
}
__attribute__((noinline)) void fn_0068dfe9(X86 *RECOMP_CTX c) {
    {   /* 0068dfe9 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68dfe9u; recomp_jump(c, 0x68dfebu); return;
}
__attribute__((noinline)) void fn_0068dfeb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x50u);  /* 0068dfeb LEA ECX,dword ptr [ESP + 0x50] */
    {   /* 0068dfef CALL 0x5270e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68dff4u);
        recomp_call(c, 0x5270e0u);
    }
    c->eip = 0x68dfefu; recomp_jump(c, 0x68dff4u); return;
}
__attribute__((noinline)) void fn_0068dff4(X86 *RECOMP_CTX c) {
    {   /* 0068dff4 CMP EDI,EBX */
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
    wr32((c->r[4] + 0x4bcu), (uint32_t)(0x1u));  /* 0068dff6 MOV dword ptr [ESP + 0x4bc],0x1 */
    wr32((c->r[4] + 0x50u), (uint32_t)(0x1bu));  /* 0068e001 MOV dword ptr [ESP + 0x50],0x1b */
    if (c->eflags_zf) { c->eip = 0x68e009u; recomp_jump(c, 0x68e014u); return; }  /* 0068e009 JE 0x68e014 */
    c->eip = 0x68e009u; recomp_jump(c, 0x68e00bu); return;
}
__attribute__((noinline)) void fn_0068e00b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0068e00b MOV EAX,dword ptr [EDI + 0x8] */
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[0]));  /* 0068e00e MOV dword ptr [ESP + 0x54],EAX */
    c->eip = 0x68e012u; recomp_jump(c, 0x68e018u); return;  /* 0068e012 JMP 0x68e018 */
}
__attribute__((noinline)) void fn_0068e014(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[3]));  /* 0068e014 MOV dword ptr [ESP + 0x54],EBX */
    c->eip = 0x68e014u; recomp_jump(c, 0x68e018u); return;
}
__attribute__((noinline)) void fn_0068e018(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x50u);  /* 0068e018 LEA ECX,dword ptr [ESP + 0x50] */
    {   /* 0068e01c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 0068e01d LEA ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x78u), (uint32_t)(0x0u));  /* 0068e021 MOV dword ptr [ESP + 0x78],0x0 */
    wr32((c->r[4] + 0x7cu), (uint32_t)(0x0u));  /* 0068e029 MOV dword ptr [ESP + 0x7c],0x0 */
    wr32((c->r[4] + 0x80u), (uint32_t)(0x0u));  /* 0068e031 MOV dword ptr [ESP + 0x80],0x0 */
    wr32((c->r[4] + 0x84u), (uint32_t)(0x0u));  /* 0068e03c MOV dword ptr [ESP + 0x84],0x0 */
    wr32((c->r[4] + 0x8cu), (uint32_t)(0x0u));  /* 0068e047 MOV dword ptr [ESP + 0x8c],0x0 */
    wr32((c->r[4] + 0x90u), (uint32_t)(0x0u));  /* 0068e052 MOV dword ptr [ESP + 0x90],0x0 */
    wr32((c->r[4] + 0x94u), (uint32_t)(0x0u));  /* 0068e05d MOV dword ptr [ESP + 0x94],0x0 */
    wr32((c->r[4] + 0x98u), (uint32_t)(0x0u));  /* 0068e068 MOV dword ptr [ESP + 0x98],0x0 */
    wr32((c->r[4] + 0xa0u), (uint32_t)(0x0u));  /* 0068e073 MOV dword ptr [ESP + 0xa0],0x0 */
    wr32((c->r[4] + 0x74u), (uint32_t)(0x3f800000u));  /* 0068e07e MOV dword ptr [ESP + 0x74],0x3f800000 */
    wr32((c->r[4] + 0x88u), (uint32_t)(0x3f800000u));  /* 0068e086 MOV dword ptr [ESP + 0x88],0x3f800000 */
    wr32((c->r[4] + 0x9cu), (uint32_t)(0x3f800000u));  /* 0068e091 MOV dword ptr [ESP + 0x9c],0x3f800000 */
    wr32((c->r[4] + 0xa4u), (uint32_t)(0x0u));  /* 0068e09c MOV dword ptr [ESP + 0xa4],0x0 */
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x0u));  /* 0068e0a7 MOV dword ptr [ESP + 0xa8],0x0 */
    wr32((c->r[4] + 0xacu), (uint32_t)(0x0u));  /* 0068e0b2 MOV dword ptr [ESP + 0xac],0x0 */
    wr32((c->r[4] + 0xb0u), (uint32_t)(0x0u));  /* 0068e0bd MOV dword ptr [ESP + 0xb0],0x0 */
    {   /* 0068e0c8 CALL 0x526de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e0cdu);
        recomp_call(c, 0x526de0u);
    }
    c->eip = 0x68e0c8u; recomp_jump(c, 0x68e0cdu); return;
}
__attribute__((noinline)) void fn_0068e0cd(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 0068e0cd MOV ESI,dword ptr [ESP + 0x1c] */
    c->r[1] = c->r[6];  /* 0068e0d1 MOV ECX,ESI */
    wr8((c->r[4] + 0x4bcu), (uint8_t)(0x2u));  /* 0068e0d3 MOV byte ptr [ESP + 0x4bc],0x2 */
    {   /* 0068e0db CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e0e0u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x68e0dbu; recomp_jump(c, 0x68e0e0u); return;
}
__attribute__((noinline)) void fn_0068e0e0(X86 *RECOMP_CTX c) {
    {   /* 0068e0e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68e0e2u; recomp_jump(c, 0x68e111u); return; }  /* 0068e0e2 JE 0x68e111 */
    c->eip = 0x68e0e2u; recomp_jump(c, 0x68e0e4u); return;
}
__attribute__((noinline)) void fn_0068e0e4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0068e0e4 MOV ECX,ESI */
    {   /* 0068e0e6 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e0ebu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x68e0e6u; recomp_jump(c, 0x68e0ebu); return;
}
__attribute__((noinline)) void fn_0068e0eb(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0068e0eb MOV ESI,EAX */
    c->r[1] = c->r[6];  /* 0068e0ed MOV ECX,ESI */
    {   /* 0068e0ef CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e0f4u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x68e0efu; recomp_jump(c, 0x68e0f4u); return;
}
__attribute__((noinline)) void fn_0068e0f4(X86 *RECOMP_CTX c) {
    {   /* 0068e0f4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68e0f6u; recomp_jump(c, 0x68e102u); return; }  /* 0068e0f6 JE 0x68e102 */
    c->eip = 0x68e0f6u; recomp_jump(c, 0x68e0f8u); return;
}
__attribute__((noinline)) void fn_0068e0f8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x28u);  /* 0068e0f8 LEA ECX,dword ptr [ESI + 0x28] */
    {   /* 0068e0fb CALL 0x420ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e100u);
        recomp_call(c, 0x420ff0u);
    }
    c->eip = 0x68e0fbu; recomp_jump(c, 0x68e100u); return;
}
__attribute__((noinline)) void fn_0068e100(X86 *RECOMP_CTX c) {
    c->eip = 0x68e100u; recomp_jump(c, 0x68e107u); return;  /* 0068e100 JMP 0x68e107 */
}
__attribute__((noinline)) void fn_0068e102(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadb194u);  /* 0068e102 MOV EAX,dword ptr [0xadb194] */
    c->eip = 0x68e102u; recomp_jump(c, 0x68e107u); return;
}
__attribute__((noinline)) void fn_0068e107(X86 *RECOMP_CTX c) {
    {   /* 0068e107 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 0068e108 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0068e10c CALL 0x72deb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e111u);
        recomp_call(c, 0x72deb0u);
    }
    c->eip = 0x68e10cu; recomp_jump(c, 0x68e111u); return;
}
__attribute__((noinline)) void fn_0068e111(X86 *RECOMP_CTX c) {
    c->r[1] = 0xa11edcu;  /* 0068e111 MOV ECX,0xa11edc */
    c->r[2] = (c->r[4] + 0x190u);  /* 0068e116 LEA EDX,dword ptr [ESP + 0x190] */
    c->r[0] = 0x80000008u;  /* 0068e11d MOV EAX,0x80000008 */
    wr32((c->r[4] + 0x170u), (uint32_t)(c->r[1]));  /* 0068e122 MOV dword ptr [ESP + 0x170],ECX */
    wr32((c->r[4] + 0x180u), (uint32_t)(c->r[2]));  /* 0068e129 MOV dword ptr [ESP + 0x180],EDX */
    wr32((c->r[4] + 0x188u), (uint32_t)(c->r[0]));  /* 0068e130 MOV dword ptr [ESP + 0x188],EAX */
    wr32((c->r[4] + 0x184u), (uint32_t)(c->r[3]));  /* 0068e137 MOV dword ptr [ESP + 0x184],EBX */
    wr32((c->r[4] + 0x174u), (uint32_t)(0x7f7fffffu));  /* 0068e13e MOV dword ptr [ESP + 0x174],0x7f7fffff */
    wr32((c->r[4] + 0x310u), (uint32_t)(c->r[1]));  /* 0068e149 MOV dword ptr [ESP + 0x310],ECX */
    c->r[1] = (c->r[4] + 0x330u);  /* 0068e150 LEA ECX,dword ptr [ESP + 0x330] */
    wr32((c->r[4] + 0x320u), (uint32_t)(c->r[1]));  /* 0068e157 MOV dword ptr [ESP + 0x320],ECX */
    wr32((c->r[4] + 0x328u), (uint32_t)(c->r[0]));  /* 0068e15e MOV dword ptr [ESP + 0x328],EAX */
    wr32((c->r[4] + 0x324u), (uint32_t)(c->r[3]));  /* 0068e165 MOV dword ptr [ESP + 0x324],EBX */
    wr32((c->r[4] + 0x314u), (uint32_t)(0x7f7fffffu));  /* 0068e16c MOV dword ptr [ESP + 0x314],0x7f7fffff */
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 0068e181 MOV ESI,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0068e184 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0068e188 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068e18a FADD float ptr [0x9edc00] */
        double v_ = (double)rdf32(0x9edc00u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr8((c->r[4] + 0x4bcu), (uint8_t)(0x4u));  /* 0068e190 MOV byte ptr [ESP + 0x4bc],0x4 */
    wr32((c->r[4] + 0xe0u), (uint32_t)(0x34000000u));  /* 0068e198 MOV dword ptr [ESP + 0xe0],0x34000000 */
    wr32((c->r[4] + 0xe4u), (uint32_t)(0x34000000u));  /* 0068e1a3 MOV dword ptr [ESP + 0xe4],0x34000000 */
    fpush_st(c, 0);  /* 0068e1ae FLD ST0 */
    c->r[3] = c->r[0];  /* 0068e1b0 MOV EBX,EAX */
    {   /* 0068e1b2 FADD float ptr [ESI + 0x8] */
        double v_ = (double)rdf32((c->r[6] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0068e1b5 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0068e1b9 FLD float ptr [ESI + 0x4] */
    fpush_st(c, 0);  /* 0068e1bc FLD ST0 */
    fpush(c, (double)rdf32(c->r[6]));  /* 0068e1be FLD float ptr [ESI] */
    wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));  /* 0068e1c0 FST float ptr [ESP + 0x20] */
    {   /* 0068e1c4 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0068e1ca FSTP float ptr [ESP + 0xc0] */
        wrf32((c->r[4] + 0xc0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068e1d1 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0068e1d7 FSTP float ptr [ESP + 0xc4] */
        wrf32((c->r[4] + 0xc4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0068e1e8 FSTP float ptr [ESP + 0xc8] */
        wrf32((c->r[4] + 0xc8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0068e1ef FXCH ST0,ST1 */
    {   /* 0068e1f1 FADD float ptr [ESI + 0x8] */
        double v_ = (double)rdf32((c->r[6] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0068e1f4 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0068e202 FSTP float ptr [ESP + 0xd0] */
        wrf32((c->r[4] + 0xd0u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068e209 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0068e20f FSTP float ptr [ESP + 0xd4] */
        wrf32((c->r[4] + 0xd4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0068e220 FSTP float ptr [ESP + 0xd8] */
        wrf32((c->r[4] + 0xd8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x68e227u; recomp_jump(c, 0x68e262u); return; }  /* 0068e227 JE 0x68e262 */
    c->eip = 0x68e227u; recomp_jump(c, 0x68e229u); return;
}
__attribute__((noinline)) void fn_0068e229(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x24u);  /* 0068e229 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0068e22d CALL 0x76f360 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e232u);
        recomp_call(c, 0x76f360u);
    }
    c->eip = 0x68e22du; recomp_jump(c, 0x68e232u); return;
}
__attribute__((noinline)) void fn_0068e232(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0068e232 MOV EDX,dword ptr [EBX] */
    c->r[0] = (c->r[4] + 0x170u);  /* 0068e234 LEA EAX,dword ptr [ESP + 0x170] */
    {   /* 0068e23b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x314u);  /* 0068e23c LEA ECX,dword ptr [ESP + 0x314] */
    {   /* 0068e243 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xd8u);  /* 0068e244 LEA EAX,dword ptr [ESP + 0xd8] */
    {   /* 0068e24b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xccu);  /* 0068e24c LEA ECX,dword ptr [ESP + 0xcc] */
    {   /* 0068e253 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0068e254 MOV ECX,EBX */
    {   /* 0068e256 CALL dword ptr [EDX + 0x30] */
        uint32_t t_ = rd32((c->r[2] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x68e259u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68e256u; recomp_jump(c, 0x68e259u); return;
}
__attribute__((noinline)) void fn_0068e259(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x24u);  /* 0068e259 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0068e25d CALL 0x76f360 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e262u);
        recomp_call(c, 0x76f360u);
    }
    c->eip = 0x68e25du; recomp_jump(c, 0x68e262u); return;
}
__attribute__((noinline)) void fn_0068e262(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x184u));  /* 0068e262 MOV EDX,dword ptr [ESP + 0x184] */
    {   /* 0068e269 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((((!c->eflags_zf && c->eflags_sf == c->eflags_of)) ? 1u : 0u) & 0xffu);  /* 0068e26b SETG AL */
    {   /* 0068e26e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0068e270 LEA ECX,dword ptr [ESP + 0x24] */
    if (c->eflags_zf) { c->eip = 0x68e274u; recomp_jump(c, 0x68e325u); return; }  /* 0068e274 JE 0x68e325 */
    c->eip = 0x68e274u; recomp_jump(c, 0x68e27au); return;
}
__attribute__((noinline)) void fn_0068e27a(X86 *RECOMP_CTX c) {
    {   /* 0068e27a CALL 0x756580 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e27fu);
        recomp_call(c, 0x756580u);
    }
    c->eip = 0x68e27au; recomp_jump(c, 0x68e27fu); return;
}
__attribute__((noinline)) void fn_0068e27f(X86 *RECOMP_CTX c) {
    {   /* 0068e27f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68e281u; recomp_jump(c, 0x68e28bu); return; }  /* 0068e281 JE 0x68e28b */
    c->eip = 0x68e281u; recomp_jump(c, 0x68e283u); return;
}
__attribute__((noinline)) void fn_0068e283(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0068e283 MOV EDX,dword ptr [EDI] */
    {   /* 0068e285 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0068e287 MOV ECX,EDI */
    {   /* 0068e289 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x68e28bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68e289u; recomp_jump(c, 0x68e28bu); return;
}
__attribute__((noinline)) void fn_0068e28b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x310u);  /* 0068e28b LEA ECX,dword ptr [ESP + 0x310] */
    wr8((c->r[4] + 0x4bcu), (uint8_t)(0x3u));  /* 0068e292 MOV byte ptr [ESP + 0x4bc],0x3 */
    {   /* 0068e29a CALL 0x527170 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e29fu);
        recomp_call(c, 0x527170u);
    }
    c->eip = 0x68e29au; recomp_jump(c, 0x68e29fu); return;
}
__attribute__((noinline)) void fn_0068e29f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x170u);  /* 0068e29f LEA ECX,dword ptr [ESP + 0x170] */
    wr8((c->r[4] + 0x4bcu), (uint8_t)(0x2u));  /* 0068e2a6 MOV byte ptr [ESP + 0x4bc],0x2 */
    {   /* 0068e2ae CALL 0x527170 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e2b3u);
        recomp_call(c, 0x527170u);
    }
    c->eip = 0x68e2aeu; recomp_jump(c, 0x68e2b3u); return;
}
__attribute__((noinline)) void fn_0068e2b3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x24u);  /* 0068e2b3 LEA ECX,dword ptr [ESP + 0x24] */
    wr8((c->r[4] + 0x4bcu), (uint8_t)(0x1u));  /* 0068e2b7 MOV byte ptr [ESP + 0x4bc],0x1 */
    {   /* 0068e2bf CALL 0x756880 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e2c4u);
        recomp_call(c, 0x756880u);
    }
    c->eip = 0x68e2bfu; recomp_jump(c, 0x68e2c4u); return;
}
__attribute__((noinline)) void fn_0068e2c4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x64u));  /* 0068e2c4 MOV EAX,dword ptr [ESP + 0x64] */
    {   /* 0068e2c8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4bcu), (uint32_t)(0xffffffffu));  /* 0068e2ca MOV dword ptr [ESP + 0x4bc],0xffffffff */
    if (c->eflags_sf) { c->eip = 0x68e2d5u; recomp_jump(c, 0x68e30cu); return; }  /* 0068e2d5 JS 0x68e30c */
    c->eip = 0x68e2d5u; recomp_jump(c, 0x68e2d7u); return;
}
__attribute__((noinline)) void fn_0068e2d7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 0068e2d7 MOV ECX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 0068e2dd MOV EDX,dword ptr FS:[0x2c] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0068e2e4 MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0068e2e7 MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0068e2ed TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68e2efu; recomp_jump(c, 0x68e2f7u); return; }  /* 0068e2ef JNE 0x68e2f7 */
    c->eip = 0x68e2efu; recomp_jump(c, 0x68e2f1u); return;
}
__attribute__((noinline)) void fn_0068e2f1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0068e2f1 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x68e2f1u; recomp_jump(c, 0x68e2f7u); return;
}
__attribute__((noinline)) void fn_0068e2f7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x5cu));  /* 0068e2f7 MOV EDX,dword ptr [ESP + 0x5c] */
    {   /* 0068e2fb AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068e300 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x3u);  /* 0068e302 SHL EAX,0x3 */
    {   /* 0068e305 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e306 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e307 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e30cu);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x68e307u; recomp_jump(c, 0x68e30cu); return;
}
__attribute__((noinline)) void fn_0068e30c(X86 *RECOMP_CTX c) {
    {   /* 0068e30c XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x4b4u));  /* 0068e30e MOV ECX,dword ptr [ESP + 0x4b4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0068e315 MOV dword ptr FS:[0x0],ECX */
    {   /* 0068e31c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068e31d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068e31e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0068e31f MOV ESP,EBP */
    {   /* 0068e321 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0068e322 RET 0x8 */
}
__attribute__((noinline)) void fn_0068e325(X86 *RECOMP_CTX c) {
    {   /* 0068e325 CALL 0x756580 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e32au);
        recomp_call(c, 0x756580u);
    }
    c->eip = 0x68e325u; recomp_jump(c, 0x68e32au); return;
}
__attribute__((noinline)) void fn_0068e32a(X86 *RECOMP_CTX c) {
    {   /* 0068e32a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068e32c CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x68e32eu; recomp_jump(c, 0x68e338u); return; }  /* 0068e32e JE 0x68e338 */
    c->eip = 0x68e32eu; recomp_jump(c, 0x68e330u); return;
}
__attribute__((noinline)) void fn_0068e330(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0068e330 MOV EAX,dword ptr [EDI] */
    {   /* 0068e332 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0068e334 MOV ECX,EDI */
    {   /* 0068e336 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x68e338u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68e336u; recomp_jump(c, 0x68e338u); return;
}
__attribute__((noinline)) void fn_0068e338(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0068e338 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 0068e33c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0068e33d MOV ECX,EDI */
    {   /* 0068e33f CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e344u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x68e33fu; recomp_jump(c, 0x68e344u); return;
}
__attribute__((noinline)) void fn_0068e344(X86 *RECOMP_CTX c) {
    {   /* 0068e344 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e345 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0068e346 MOV ECX,EDI */
    {   /* 0068e348 CALL 0x5d2630 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e34du);
        recomp_call(c, 0x5d2630u);
    }
    c->eip = 0x68e348u; recomp_jump(c, 0x68e34du); return;
}
__attribute__((noinline)) void fn_0068e34d(X86 *RECOMP_CTX c) {
    {   /* 0068e34d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68e34fu; recomp_jump(c, 0x68e3b7u); return; }  /* 0068e34f JE 0x68e3b7 */
    c->eip = 0x68e34fu; recomp_jump(c, 0x68e351u); return;
}
__attribute__((noinline)) void fn_0068e351(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x4bcu), (uint8_t)(0x3u));  /* 0068e351 MOV byte ptr [ESP + 0x4bc],0x3 */
    c->r[1] = (c->r[4] + 0x310u);  /* 0068e359 LEA ECX,dword ptr [ESP + 0x310] */
    c->eip = 0x68e359u; recomp_jump(c, 0x68e360u); return;
}
__attribute__((noinline)) void fn_0068e360(X86 *RECOMP_CTX c) {
    {   /* 0068e360 CALL 0x527170 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e365u);
        recomp_call(c, 0x527170u);
    }
    c->eip = 0x68e360u; recomp_jump(c, 0x68e365u); return;
}
__attribute__((noinline)) void fn_0068e365(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x170u);  /* 0068e365 LEA ECX,dword ptr [ESP + 0x170] */
    wr8((c->r[4] + 0x4bcu), (uint8_t)(0x2u));  /* 0068e36c MOV byte ptr [ESP + 0x4bc],0x2 */
    {   /* 0068e374 CALL 0x527170 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e379u);
        recomp_call(c, 0x527170u);
    }
    c->eip = 0x68e374u; recomp_jump(c, 0x68e379u); return;
}
__attribute__((noinline)) void fn_0068e379(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x24u);  /* 0068e379 LEA ECX,dword ptr [ESP + 0x24] */
    wr8((c->r[4] + 0x4bcu), (uint8_t)(0x1u));  /* 0068e37d MOV byte ptr [ESP + 0x4bc],0x1 */
    {   /* 0068e385 CALL 0x756880 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e38au);
        recomp_call(c, 0x756880u);
    }
    c->eip = 0x68e385u; recomp_jump(c, 0x68e38au); return;
}
__attribute__((noinline)) void fn_0068e38a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x50u);  /* 0068e38a LEA ECX,dword ptr [ESP + 0x50] */
    wr32((c->r[4] + 0x4bcu), (uint32_t)(0xffffffffu));  /* 0068e38e MOV dword ptr [ESP + 0x4bc],0xffffffff */
    {   /* 0068e399 CALL 0x5284e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e39eu);
        recomp_call(c, 0x5284e0u);
    }
    c->eip = 0x68e399u; recomp_jump(c, 0x68e39eu); return;
}
__attribute__((noinline)) void fn_0068e39e(X86 *RECOMP_CTX c) {
    {   /* 0068e39e XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x4b4u));  /* 0068e3a0 MOV ECX,dword ptr [ESP + 0x4b4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0068e3a7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0068e3ae POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068e3af POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068e3b0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0068e3b1 MOV ESP,EBP */
    {   /* 0068e3b3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0068e3b4 RET 0x8 */
}
__attribute__((noinline)) void fn_0068e3b7(X86 *RECOMP_CTX c) {
    {   /* 0068e3b7 MOVAPS XMM0,xmmword ptr [0xb48740] */
        uint32_t s0_ = rd32(0xb48740u + 0u);
        uint32_t s1_ = rd32(0xb48740u + 4u);
        uint32_t s2_ = rd32(0xb48740u + 8u);
        uint32_t s3_ = rd32(0xb48740u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wr8((c->r[4] + 0x110u), (uint8_t)(0x0u));  /* 0068e3be MOV byte ptr [ESP + 0x110],0x0 */
    wr32((c->r[4] + 0x134u), (uint32_t)(0x3f800000u));  /* 0068e3c6 MOV dword ptr [ESP + 0x134],0x3f800000 */
    wr32((c->r[4] + 0x140u), (uint32_t)(c->r[3]));  /* 0068e3d1 MOV dword ptr [ESP + 0x140],EBX */
    wr32((c->r[4] + 0x160u), (uint32_t)(c->r[3]));  /* 0068e3d8 MOV dword ptr [ESP + 0x160],EBX */
    wr32((c->r[4] + 0x164u), (uint32_t)(c->r[3]));  /* 0068e3df MOV dword ptr [ESP + 0x164],EBX */
    wr32((c->r[4] + 0x168u), (uint32_t)(c->r[3]));  /* 0068e3e6 MOV dword ptr [ESP + 0x168],EBX */
    {   /* 0068e3ed MOVAPS xmmword ptr [ESP + 0x150],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x150u) + 0u, s0_);
        wr32((c->r[4] + 0x150u) + 4u, s1_);
        wr32((c->r[4] + 0x150u) + 8u, s2_);
        wr32((c->r[4] + 0x150u) + 12u, s3_);
    }
    wr32((c->r[4] + 0x114u), (uint32_t)(0x1bu));  /* 0068e3f5 MOV dword ptr [ESP + 0x114],0x1b */
    c->r[2] = rd32(c->r[7]);  /* 0068e400 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0068e402 MOV ECX,EDI */
    {   /* 0068e404 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x68e40au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68e404u; recomp_jump(c, 0x68e40au); return;
}
__attribute__((noinline)) void fn_0068e40a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0068e40a MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0068e40c MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0068e40f MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 0068e412 MOV dword ptr [ESP + 0x40],EAX */
    { const uint32_t left_ = rd32((c->r[4] + 0x40u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f2a2cu);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0068e420 MOV EAX,dword ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 0068e423 MOV dword ptr [ESP + 0x4c],EAX */
    { const uint32_t left_ = rd32((c->r[4] + 0x4cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f2a2cu);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 0068e431 MOV dword ptr [ESP + 0x38],ECX */
    c->r[1] = rd32(c->r[6]);  /* 0068e435 MOV ECX,dword ptr [ESI] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[2]));  /* 0068e437 MOV dword ptr [ESP + 0x3c],EDX */
    {   /* 0068e43b FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0068e43f MOV EDX,dword ptr [ESI + 0x4] */
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 0068e442 FLD float ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[1]));  /* 0068e446 MOV dword ptr [ESP + 0x44],ECX */
    {   /* 0068e44a FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 0068e450 LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 0068e454 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xf4u);  /* 0068e455 LEA ECX,dword ptr [ESP + 0xf4] */
    {   /* 0068e45c FSTP float ptr [ESP + 0xb4] */
        wrf32((c->r[4] + 0xb4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 0068e463 FLD float ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[2]));  /* 0068e467 MOV dword ptr [ESP + 0x4c],EDX */
    {   /* 0068e46b FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0068e471 FSTP float ptr [ESP + 0xb8] */
        wrf32((c->r[4] + 0xb8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068e478 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0068e47e FSTP float ptr [ESP + 0xbc] */
        wrf32((c->r[4] + 0xbcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068e485 MOVAPS XMM0,xmmword ptr [ESP + 0xb4] */
        uint32_t s0_ = rd32((c->r[4] + 0xb4u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xb4u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xb4u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xb4u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0068e48d MOVAPS xmmword ptr [ESP + 0xf4],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xf4u) + 0u, s0_);
        wr32((c->r[4] + 0xf4u) + 4u, s1_);
        wr32((c->r[4] + 0xf4u) + 8u, s2_);
        wr32((c->r[4] + 0xf4u) + 12u, s3_);
    }
    {   /* 0068e495 CALL 0x4ef210 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e49au);
        recomp_call(c, 0x4ef210u);
    }
    c->eip = 0x68e495u; recomp_jump(c, 0x68e49au); return;
}
__attribute__((noinline)) void fn_0068e49a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51b0u);  /* 0068e49a MOV ECX,dword ptr [0xad51b0] */
    c->r[2] = (c->r[4] + 0xf0u);  /* 0068e4a0 LEA EDX,dword ptr [ESP + 0xf0] */
    {   /* 0068e4a7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e4a8 CALL 0x441970 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e4adu);
        recomp_call(c, 0x441970u);
    }
    c->eip = 0x68e4a8u; recomp_jump(c, 0x68e4adu); return;
}
__attribute__((noinline)) void fn_0068e4ad(X86 *RECOMP_CTX c) {
    {   /* 0068e4ad CMP dword ptr [ESP + 0x140],EBX */
        uint32_t ad_ = (c->r[4] + 0x140u);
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
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0068e4b4 SETNE AL */
    {   /* 0068e4b7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x310u);  /* 0068e4b9 LEA ECX,dword ptr [ESP + 0x310] */
    wr8((c->r[4] + 0x4bcu), (uint8_t)(0x3u));  /* 0068e4c0 MOV byte ptr [ESP + 0x4bc],0x3 */
    if (!c->eflags_zf) { c->eip = 0x68e4c8u; recomp_jump(c, 0x68e360u); return; }  /* 0068e4c8 JNE 0x68e360 */
    c->eip = 0x68e4c8u; recomp_jump(c, 0x68e4ceu); return;
}
__attribute__((noinline)) void fn_0068e4ce(X86 *RECOMP_CTX c) {
    {   /* 0068e4ce CALL 0x527170 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e4d3u);
        recomp_call(c, 0x527170u);
    }
    c->eip = 0x68e4ceu; recomp_jump(c, 0x68e4d3u); return;
}
__attribute__((noinline)) void fn_0068e4d3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x170u);  /* 0068e4d3 LEA ECX,dword ptr [ESP + 0x170] */
    wr8((c->r[4] + 0x4bcu), (uint8_t)(0x2u));  /* 0068e4da MOV byte ptr [ESP + 0x4bc],0x2 */
    {   /* 0068e4e2 CALL 0x527170 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e4e7u);
        recomp_call(c, 0x527170u);
    }
    c->eip = 0x68e4e2u; recomp_jump(c, 0x68e4e7u); return;
}
__attribute__((noinline)) void fn_0068e4e7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x24u);  /* 0068e4e7 LEA ECX,dword ptr [ESP + 0x24] */
    wr8((c->r[4] + 0x4bcu), (uint8_t)(0x1u));  /* 0068e4eb MOV byte ptr [ESP + 0x4bc],0x1 */
    {   /* 0068e4f3 CALL 0x756880 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e4f8u);
        recomp_call(c, 0x756880u);
    }
    c->eip = 0x68e4f3u; recomp_jump(c, 0x68e4f8u); return;
}
__attribute__((noinline)) void fn_0068e4f8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x50u);  /* 0068e4f8 LEA ECX,dword ptr [ESP + 0x50] */
    wr32((c->r[4] + 0x4bcu), (uint32_t)(0xffffffffu));  /* 0068e4fc MOV dword ptr [ESP + 0x4bc],0xffffffff */
    {   /* 0068e507 CALL 0x5284e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e50cu);
        recomp_call(c, 0x5284e0u);
    }
    c->eip = 0x68e507u; recomp_jump(c, 0x68e50cu); return;
}
__attribute__((noinline)) void fn_0068e50c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4b4u));  /* 0068e50c MOV ECX,dword ptr [ESP + 0x4b4] */
    {   /* 0068e513 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068e514 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0068e515 MOV AL,0x1 */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0068e517 MOV dword ptr FS:[0x0],ECX */
    {   /* 0068e51e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0068e51f MOV ESP,EBP */
    {   /* 0068e521 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0068e522 RET 0x8 */
}
__attribute__((noinline)) void fn_0068e530(X86 *RECOMP_CTX c) {
    {   /* 0068e530 SUB ESP,0x8 */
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
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0068e533 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0068e537 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e538 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e539 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0068e53a MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0068e53e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e53f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0068e540 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0068e544 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0068e545 MOV dword ptr [ESP + 0x1c],ECX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0068e549 MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 0068e551 CALL 0x68d700 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e556u);
        recomp_call(c, 0x68d700u);
    }
    c->eip = 0x68e551u; recomp_jump(c, 0x68e556u); return;
}
__attribute__((noinline)) void fn_0068e556(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0068e556 MOV ESI,EAX */
    {   /* 0068e558 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x68e55au; recomp_jump(c, 0x68e5f4u); return; }  /* 0068e55a JLE 0x68e5f4 */
    c->eip = 0x68e55au; recomp_jump(c, 0x68e560u); return;
}
__attribute__((noinline)) void fn_0068e560(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 0068e560 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 0068e564 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68e566u; recomp_jump(c, 0x68e5f4u); return; }  /* 0068e566 JE 0x68e5f4 */
    c->eip = 0x68e566u; recomp_jump(c, 0x68e56cu); return;
}
__attribute__((noinline)) void fn_0068e56c(X86 *RECOMP_CTX c) {
    {   /* 0068e56c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e56d PUSH 0x68dcc0 */
        uint32_t v_ = 0x68dcc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e572 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e574 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e575 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xae61c4u, (uint32_t)(c->r[7]));  /* 0068e576 MOV dword ptr [0xae61c4],EDI */
    {   /* 0068e57c CALL 0x963ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e581u);
        recomp_call(c, 0x963ef0u);
    }
    c->eip = 0x68e57cu; recomp_jump(c, 0x68e581u); return;
}
__attribute__((noinline)) void fn_0068e581(X86 *RECOMP_CTX c) {
    {   /* 0068e581 ADD ESP,0x10 */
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
    {   /* 0068e584 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068e586 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x68e588u; recomp_jump(c, 0x68e5abu); return; }  /* 0068e588 JLE 0x68e5ab */
    c->eip = 0x68e588u; recomp_jump(c, 0x68e58au); return;
}
__attribute__((noinline)) void fn_0068e58a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[5];  /* 0068e58a MOV EBX,EBP */
    c->r[4] = c->r[4];  /* 0068e58c LEA ESP,dword ptr [ESP] */
    c->eip = 0x68e58cu; recomp_jump(c, 0x68e590u); return;
}
__attribute__((noinline)) void fn_0068e590(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0068e590 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0068e594 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0068e598 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e599 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e59a CALL 0x68df40 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e59fu);
        recomp_call(c, 0x68df40u);
    }
    c->eip = 0x68e59au; recomp_jump(c, 0x68e59fu); return;
}
__attribute__((noinline)) void fn_0068e59f(X86 *RECOMP_CTX c) {
    {   /* 0068e59f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68e5a1u; recomp_jump(c, 0x68e5c0u); return; }  /* 0068e5a1 JNE 0x68e5c0 */
    c->eip = 0x68e5a1u; recomp_jump(c, 0x68e5a3u); return;
}
__attribute__((noinline)) void fn_0068e5a3(X86 *RECOMP_CTX c) {
    {   /* 0068e5a3 INC EDI */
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
    {   /* 0068e5a4 ADD EBX,0xc */
        uint32_t a_ = c->r[3], b_ = 0xcu;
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
    {   /* 0068e5a7 CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x68e5a9u; recomp_jump(c, 0x68e590u); return; }  /* 0068e5a9 JL 0x68e590 */
    c->eip = 0x68e5a9u; recomp_jump(c, 0x68e5abu); return;
}
__attribute__((noinline)) void fn_0068e5ab(X86 *RECOMP_CTX c) {
    {   /* 0068e5ab PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e5ac CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e5b1u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x68e5acu; recomp_jump(c, 0x68e5b1u); return;
}
__attribute__((noinline)) void fn_0068e5b1(X86 *RECOMP_CTX c) {
    {   /* 0068e5b1 ADD ESP,0x4 */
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
    {   /* 0068e5b4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0068e5b5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068e5b6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068e5b7 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068e5b9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0068e5ba ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0068e5bd RET 0xc */
}
__attribute__((noinline)) void fn_0068e5c0(X86 *RECOMP_CTX c) {
    {   /* 0068e5c0 CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x68e5c2u; recomp_jump(c, 0x68e5abu); return; }  /* 0068e5c2 JGE 0x68e5ab */
    c->eip = 0x68e5c2u; recomp_jump(c, 0x68e5c4u); return;
}
__attribute__((noinline)) void fn_0068e5c4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0068e5c4 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = (c->r[7] + c->r[7] * 2u);  /* 0068e5c8 LEA ECX,dword ptr [EDI + EDI*0x2] */
    c->r[2] = (c->r[5] + c->r[1] * 4u);  /* 0068e5cb LEA EDX,dword ptr [EBP + ECX*0x4] */
    c->r[1] = rd32(c->r[2]);  /* 0068e5cf MOV ECX,dword ptr [EDX] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0068e5d1 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 0068e5d3 MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0068e5d6 MOV dword ptr [EAX + 0x4],ECX */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0068e5d9 MOV EDX,dword ptr [EDX + 0x8] */
    {   /* 0068e5dc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0068e5dd MOV dword ptr [EAX + 0x8],EDX */
    {   /* 0068e5e0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e5e5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x68e5e0u; recomp_jump(c, 0x68e5e5u); return;
}
__attribute__((noinline)) void fn_0068e5e5(X86 *RECOMP_CTX c) {
    {   /* 0068e5e5 ADD ESP,0x4 */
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
    {   /* 0068e5e8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0068e5e9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068e5ea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0068e5eb MOV AL,0x1 */
    {   /* 0068e5ed POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0068e5ee ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0068e5f1 RET 0xc */
}
__attribute__((noinline)) void fn_0068e5f4(X86 *RECOMP_CTX c) {
    {   /* 0068e5f4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068e5f5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068e5f6 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068e5f8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0068e5f9 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0068e5fc RET 0xc */
}
__attribute__((noinline)) void fn_0068e600(X86 *RECOMP_CTX c) {
    {   /* 0068e600 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0068e602 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0068e608 PUSH 0x9866db */
        uint32_t v_ = 0x9866dbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e60d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0068e60e MOV dword ptr FS:[0x0],ESP */
    {   /* 0068e615 SUB ESP,0x14 */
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
    {   /* 0068e618 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e619 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e61a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068e61b MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0068e61d MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 0068e620 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068e622 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x68e623u; recomp_jump(c, 0x68e7c8u); return; }  /* 0068e623 JE 0x68e7c8 */
    c->eip = 0x68e623u; recomp_jump(c, 0x68e629u); return;
}
__attribute__((noinline)) void fn_0068e629(X86 *RECOMP_CTX c) {
    {   /* 0068e629 CALL 0x68a4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e62eu);
        recomp_call(c, 0x68a4d0u);
    }
    c->eip = 0x68e629u; recomp_jump(c, 0x68e62eu); return;
}
__attribute__((noinline)) void fn_0068e62e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0068e62e MOV EDI,EAX */
    {   /* 0068e630 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68e632u; recomp_jump(c, 0x68e7c8u); return; }  /* 0068e632 JE 0x68e7c8 */
    c->eip = 0x68e632u; recomp_jump(c, 0x68e638u); return;
}
__attribute__((noinline)) void fn_0068e638(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x20u);  /* 0068e638 LEA EAX,dword ptr [EDI + 0x20] */
    c->r[2] = rd32(c->r[0]);  /* 0068e63b MOV EDX,dword ptr [EAX] */
    c->r[1] = (c->r[6] + 0x54u);  /* 0068e63d LEA ECX,dword ptr [ESI + 0x54] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0068e640 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0068e642 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0068e645 MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0068e648 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0068e64b MOV dword ptr [ECX + 0x8],EAX */
    c->r[2] = rd32(c->r[7]);  /* 0068e64e MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0068e650 MOV ECX,EDI */
    {   /* 0068e652 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x68e658u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68e652u; recomp_jump(c, 0x68e658u); return;
}
__attribute__((noinline)) void fn_0068e658(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0068e658 MOV EDX,dword ptr [EAX] */
    c->r[3] = (c->r[6] + 0x48u);  /* 0068e65a LEA EBX,dword ptr [ESI + 0x48] */
    c->r[1] = c->r[3];  /* 0068e65d MOV ECX,EBX */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0068e65f MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0068e661 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0068e664 MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0068e667 MOV EAX,dword ptr [EAX + 0x8] */
    c->r[2] = rd32((c->r[6] + 0x3cu));  /* 0068e66a MOV EDX,dword ptr [ESI + 0x3c] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0068e66d MOV dword ptr [ECX + 0x8],EAX */
    c->r[1] = (c->r[4] + 0x18u);  /* 0068e670 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0068e674 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e675 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e676 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068e677 MOV ECX,ESI */
    {   /* 0068e679 CALL 0x68e530 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e67eu);
        recomp_call(c, 0x68e530u);
    }
    c->eip = 0x68e679u; recomp_jump(c, 0x68e67eu); return;
}
__attribute__((noinline)) void fn_0068e67e(X86 *RECOMP_CTX c) {
    {   /* 0068e67e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68e680u; recomp_jump(c, 0x68e698u); return; }  /* 0068e680 JE 0x68e698 */
    c->eip = 0x68e680u; recomp_jump(c, 0x68e682u); return;
}
__attribute__((noinline)) void fn_0068e682(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0068e682 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0068e686 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[0] = c->r[3];  /* 0068e68a MOV EAX,EBX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0068e68c MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0068e68e MOV ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0068e692 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0068e695 MOV dword ptr [EAX + 0x8],ECX */
    c->eip = 0x68e695u; recomp_jump(c, 0x68e698u); return;
}
__attribute__((noinline)) void fn_0068e698(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x5cu)));  /* 0068e698 FLD float ptr [ESI + 0x5c] */
    c->r[1] = c->r[7];  /* 0068e69b MOV ECX,EDI */
    fset(c, 0, -(ST(c, 0)));  /* 0068e69d FCHS */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0068e69f MOV dword ptr [ESP + 0x20],0x0 */
    fpush_st(c, 0);  /* 0068e6a7 FLD ST0 */
    fxch(c, 1);  /* 0068e6a9 FXCH ST0,ST1 */
    fset(c, 0, fx87_exact(c, sin(ST(c, 0))));  /* 0068e6ab FSIN */
    {   /* 0068e6ad FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 0068e6b1 FCOS */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0068e6b3 FLD float ptr [ESP + 0x10] */
    fset(c, 0, -(ST(c, 0)));  /* 0068e6b7 FCHS */
    {   /* 0068e6b9 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068e6bd FMUL float ptr [0x9f2a2c] */
        double v_ = (double)rdf32(0x9f2a2cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f2a2cu);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0068e6cd FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068e6d1 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0068e6d5 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e6dau);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x68e6d5u; recomp_jump(c, 0x68e6dau); return;
}
__attribute__((noinline)) void fn_0068e6da(X86 *RECOMP_CTX c) {
    {   /* 0068e6da PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e6db CALL 0x4c1060 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e6e0u);
        recomp_call(c, 0x4c1060u);
    }
    c->eip = 0x68e6dbu; recomp_jump(c, 0x68e6e0u); return;
}
__attribute__((noinline)) void fn_0068e6e0(X86 *RECOMP_CTX c) {
    {   /* 0068e6e0 ADD ESP,0x4 */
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
    {   /* 0068e6e3 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e6e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0068e6e6 MOV ECX,EDI */
    {   /* 0068e6e8 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e6edu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x68e6e8u; recomp_jump(c, 0x68e6edu); return;
}
__attribute__((noinline)) void fn_0068e6ed(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0068e6ed MOV ECX,EAX */
    {   /* 0068e6ef CALL 0x43b8f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e6f4u);
        recomp_call(c, 0x43b8f0u);
    }
    c->eip = 0x68e6efu; recomp_jump(c, 0x68e6f4u); return;
}
__attribute__((noinline)) void fn_0068e6f4(X86 *RECOMP_CTX c) {
    {   /* 0068e6f4 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0068e6f6 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0068e6fa CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e6ffu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x68e6fau; recomp_jump(c, 0x68e6ffu); return;
}
__attribute__((noinline)) void fn_0068e6ff(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0068e6ff MOV EBP,EAX */
    {   /* 0068e701 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0068e704 MOV dword ptr [ESP + 0x14],EBP */
    {   /* 0068e708 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 0068e70a MOV dword ptr [ESP + 0x2c],0x0 */
    if (c->eflags_zf) { c->eip = 0x68e712u; recomp_jump(c, 0x68e775u); return; }  /* 0068e712 JE 0x68e775 */
    c->eip = 0x68e712u; recomp_jump(c, 0x68e714u); return;
}
__attribute__((noinline)) void fn_0068e714(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0068e714 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0068e717 MOV EAX,dword ptr [EAX + 0x1c] */
    {   /* 0068e71a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x18u);  /* 0068e71c LEA ECX,dword ptr [EAX + 0x18] */
    c->r[0] = rd32(c->r[3]);  /* 0068e71f MOV EAX,dword ptr [EBX] */
    {   /* 0068e721 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e726 SUB ESP,0xc */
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
    c->r[2] = c->r[4];  /* 0068e729 MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0068e72b MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0068e72d MOV EAX,dword ptr [EBX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 0068e730 MOV dword ptr [EDX + 0x4],EAX */
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 0068e733 MOV EAX,dword ptr [EBX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0068e736 MOV dword ptr [EDX + 0x8],EAX */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0068e739 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0068e73d SUB ESP,0xc */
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
    c->r[2] = c->r[4];  /* 0068e740 MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0068e742 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0068e744 MOV EAX,dword ptr [ESP + 0x3c] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 0068e748 MOV dword ptr [EDX + 0x4],EAX */
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0068e74b MOV EAX,dword ptr [ESP + 0x40] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0068e74f MOV dword ptr [EDX + 0x8],EAX */
    c->r[2] = rd32(c->r[1]);  /* 0068e752 MOV EDX,dword ptr [ECX] */
    {   /* 0068e754 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x68e757u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68e754u; recomp_jump(c, 0x68e757u); return;
}
__attribute__((noinline)) void fn_0068e757(X86 *RECOMP_CTX c) {
    {   /* 0068e757 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0068e758 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 0068e75c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e75d PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0068e762 MOV ECX,EDI */
    {   /* 0068e764 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e769u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x68e764u; recomp_jump(c, 0x68e769u); return;
}
__attribute__((noinline)) void fn_0068e769(X86 *RECOMP_CTX c) {
    {   /* 0068e769 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0068e76a MOV ECX,EBP */
    {   /* 0068e76c CALL 0x564910 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e771u);
        recomp_call(c, 0x564910u);
    }
    c->eip = 0x68e76cu; recomp_jump(c, 0x68e771u); return;
}
__attribute__((noinline)) void fn_0068e771(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0068e771 MOV EDI,EAX */
    c->eip = 0x68e773u; recomp_jump(c, 0x68e777u); return;  /* 0068e773 JMP 0x68e777 */
}
__attribute__((noinline)) void fn_0068e775(X86 *RECOMP_CTX c) {
    {   /* 0068e775 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68e775u; recomp_jump(c, 0x68e777u); return;
}
__attribute__((noinline)) void fn_0068e777(X86 *RECOMP_CTX c) {
    {   /* 0068e777 PUSH 0xa338a0 */
        uint32_t v_ = 0xa338a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0068e77c MOV ECX,EDI */
    wr32((c->r[4] + 0x30u), (uint32_t)(0xffffffffu));  /* 0068e77e MOV dword ptr [ESP + 0x30],0xffffffff */
    {   /* 0068e786 CALL 0x5640d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e78bu);
        recomp_call(c, 0x5640d0u);
    }
    c->eip = 0x68e786u; recomp_jump(c, 0x68e78bu); return;
}
__attribute__((noinline)) void fn_0068e78b(X86 *RECOMP_CTX c) {
    {   /* 0068e78b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 0068e78c MOV ECX,0xae4c60 */
    {   /* 0068e791 CALL 0x6637a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e796u);
        recomp_call(c, 0x6637a0u);
    }
    c->eip = 0x68e791u; recomp_jump(c, 0x68e796u); return;
}
__attribute__((noinline)) void fn_0068e796(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x18u));  /* 0068e796 MOV EDI,dword ptr [EDI + 0x18] */
    {   /* 0068e799 PUSH 0xa0e558 */
        uint32_t v_ = 0xa0e558u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e79e PUSH 0xa338a0 */
        uint32_t v_ = 0xa338a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e7a3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e7a4 CALL 0x479840 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e7a9u);
        recomp_call(c, 0x479840u);
    }
    c->eip = 0x68e7a4u; recomp_jump(c, 0x68e7a9u); return;
}
__attribute__((noinline)) void fn_0068e7a9(X86 *RECOMP_CTX c) {
    {   /* 0068e7a9 FSTP float ptr [ESI + 0x44] */
        wrf32((c->r[6] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x61u))) & 0xffu);  /* 0068e7ac MOV AL,byte ptr [ESI + 0x61] */
    {   /* 0068e7af ADD ESP,0xc */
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
    {   /* 0068e7b2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68e7b4u; recomp_jump(c, 0x68e7c8u); return; }  /* 0068e7b4 JNE 0x68e7c8 */
    c->eip = 0x68e7b4u; recomp_jump(c, 0x68e7b6u); return;
}
__attribute__((noinline)) void fn_0068e7b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0068e7b6 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0068e7b9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68e7bbu; recomp_jump(c, 0x68e7c8u); return; }  /* 0068e7bb JE 0x68e7c8 */
    c->eip = 0x68e7bbu; recomp_jump(c, 0x68e7bdu); return;
}
__attribute__((noinline)) void fn_0068e7bd(X86 *RECOMP_CTX c) {
    {   /* 0068e7bd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068e7bf CALL 0x419270 */
        c->r[4] -= 4; wr32(c->r[4], 0x68e7c4u);
        recomp_call(c, 0x419270u);
    }
    c->eip = 0x68e7bfu; recomp_jump(c, 0x68e7c4u); return;
}
__attribute__((noinline)) void fn_0068e7c4(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x61u), (uint8_t)(0x1u));  /* 0068e7c4 MOV byte ptr [ESI + 0x61],0x1 */
    c->eip = 0x68e7c4u; recomp_jump(c, 0x68e7c8u); return;
}
__attribute__((noinline)) void fn_0068e7c8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0068e7c8 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0068e7cc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068e7cd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068e7ce POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0068e7cf MOV dword ptr FS:[0x0],ECX */
    {   /* 0068e7d6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0068e7d7 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068e7da RET */
}
__attribute__((noinline)) void fn_0068f0d0(X86 *RECOMP_CTX c) {
    c->eip = 0x68f0d0u; recomp_jump(c, 0x465800u); return;  /* 0068f0d0 JMP 0x465800 */
}
__attribute__((noinline)) void fn_0068fcb0(X86 *RECOMP_CTX c) {
    {   /* 0068fcb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068fcb1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0068fcb2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0068fcb6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068fcb7 MOV ESI,ECX */
    {   /* 0068fcb9 CALL 0x676fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68fcbeu);
        recomp_call(c, 0x676fe0u);
    }
    c->eip = 0x68fcb9u; recomp_jump(c, 0x68fcbeu); return;
}
__attribute__((noinline)) void fn_0068fcbe(X86 *RECOMP_CTX c) {
    {   /* 0068fcbe PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068fcc0 PUSH 0xac00fc */
        uint32_t v_ = 0xac00fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068fcc5 PUSH 0xabfc64 */
        uint32_t v_ = 0xabfc64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068fcca PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068fccc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068fccd CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x68fcd2u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x68fccdu; recomp_jump(c, 0x68fcd2u); return;
}
__attribute__((noinline)) void fn_0068fcd2(X86 *RECOMP_CTX c) {
    {   /* 0068fcd2 ADD ESP,0x14 */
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
    {   /* 0068fcd5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68fcd7u; recomp_jump(c, 0x68fcdfu); return; }  /* 0068fcd7 JE 0x68fcdf */
    c->eip = 0x68fcd7u; recomp_jump(c, 0x68fcd9u); return;
}
__attribute__((noinline)) void fn_0068fcd9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0068fcd9 MOV ECX,dword ptr [ESI + 0x38] */
    wr32((c->r[0] + 0x38u), (uint32_t)(c->r[1]));  /* 0068fcdc MOV dword ptr [EAX + 0x38],ECX */
    c->eip = 0x68fcdcu; recomp_jump(c, 0x68fcdfu); return;
}
__attribute__((noinline)) void fn_0068fcdf(X86 *RECOMP_CTX c) {
    {   /* 0068fcdf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068fce0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068fce1 RET 0x4 */
}
__attribute__((noinline)) void fn_0068fcf0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0068fcf0 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0068fcf4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68fcf6u; recomp_jump(c, 0x68fd19u); return; }  /* 0068fcf6 JE 0x68fd19 */
    c->eip = 0x68fcf6u; recomp_jump(c, 0x68fcf8u); return;
}
__attribute__((noinline)) void fn_0068fcf8(X86 *RECOMP_CTX c) {
    {   /* 0068fcf8 CALL 0x68a4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68fcfdu);
        recomp_call(c, 0x68a4d0u);
    }
    c->eip = 0x68fcf8u; recomp_jump(c, 0x68fcfdu); return;
}
__attribute__((noinline)) void fn_0068fcfd(X86 *RECOMP_CTX c) {
    {   /* 0068fcfd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68fcffu; recomp_jump(c, 0x68fd19u); return; }  /* 0068fcff JE 0x68fd19 */
    c->eip = 0x68fcffu; recomp_jump(c, 0x68fd01u); return;
}
__attribute__((noinline)) void fn_0068fd01(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0068fd01 MOV EDX,dword ptr [EAX] */
    {   /* 0068fd03 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0068fd05 MOV ECX,EAX */
    {   /* 0068fd07 CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x68fd0du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68fd07u; recomp_jump(c, 0x68fd0du); return;
}
__attribute__((noinline)) void fn_0068fd0d(X86 *RECOMP_CTX c) {
    {   /* 0068fd0d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68fd0fu; recomp_jump(c, 0x68fd19u); return; }  /* 0068fd0f JNE 0x68fd19 */
    c->eip = 0x68fd0fu; recomp_jump(c, 0x68fd11u); return;
}
__attribute__((noinline)) void fn_0068fd11(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0068fd11 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068fd16 RET 0x4 */
}
__attribute__((noinline)) void fn_0068fd19(X86 *RECOMP_CTX c) {
    {   /* 0068fd19 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068fd1b RET 0x4 */
}
__attribute__((noinline)) void fn_0068fd20(X86 *RECOMP_CTX c) {
    {   /* 0068fd20 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0068fd21 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0068fd25 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068fd26 MOV ESI,ECX */
    c->r[2] = rd32(c->r[6]);  /* 0068fd28 MOV EDX,dword ptr [ESI] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0068fd2a MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0068fd2e CALL dword ptr [EDX + 0x44] */
        uint32_t t_ = rd32((c->r[2] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x68fd31u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68fd2eu; recomp_jump(c, 0x68fd31u); return;
}
__attribute__((noinline)) void fn_0068fd31(X86 *RECOMP_CTX c) {
    {   /* 0068fd31 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x68fd33u; recomp_jump(c, 0x68fd3au); return; }  /* 0068fd33 JL 0x68fd3a */
    c->eip = 0x68fd33u; recomp_jump(c, 0x68fd35u); return;
}
__attribute__((noinline)) void fn_0068fd35(X86 *RECOMP_CTX c) {
    {   /* 0068fd35 CMP EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x68fd38u; recomp_jump(c, 0x68fd5cu); return; }  /* 0068fd38 JL 0x68fd5c */
    c->eip = 0x68fd38u; recomp_jump(c, 0x68fd3au); return;
}
__attribute__((noinline)) void fn_0068fd3a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0068fd3a MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0068fd3c MOV ECX,ESI */
    {   /* 0068fd3e CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x68fd41u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68fd3eu; recomp_jump(c, 0x68fd41u); return;
}
__attribute__((noinline)) void fn_0068fd41(X86 *RECOMP_CTX c) {
    {   /* 0068fd41 CMP EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x68fd44u; recomp_jump(c, 0x68fd4bu); return; }  /* 0068fd44 JL 0x68fd4b */
    c->eip = 0x68fd44u; recomp_jump(c, 0x68fd46u); return;
}
__attribute__((noinline)) void fn_0068fd46(X86 *RECOMP_CTX c) {
    {   /* 0068fd46 CMP EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x68fd49u; recomp_jump(c, 0x68fd5cu); return; }  /* 0068fd49 JL 0x68fd5c */
    c->eip = 0x68fd49u; recomp_jump(c, 0x68fd4bu); return;
}
__attribute__((noinline)) void fn_0068fd4b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0068fd4b MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0068fd4d MOV ECX,ESI */
    {   /* 0068fd4f CALL dword ptr [EDX + 0x44] */
        uint32_t t_ = rd32((c->r[2] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x68fd52u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68fd4fu; recomp_jump(c, 0x68fd52u); return;
}
__attribute__((noinline)) void fn_0068fd52(X86 *RECOMP_CTX c) {
    {   /* 0068fd52 CMP EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x68fd55u; recomp_jump(c, 0x68fdcfu); return; }  /* 0068fd55 JL 0x68fdcf */
    c->eip = 0x68fd55u; recomp_jump(c, 0x68fd57u); return;
}
__attribute__((noinline)) void fn_0068fd57(X86 *RECOMP_CTX c) {
    {   /* 0068fd57 CMP EAX,0x21 */
        uint32_t a_ = c->r[0], b_ = 0x21u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x68fd5au; recomp_jump(c, 0x68fdcfu); return; }  /* 0068fd5a JGE 0x68fdcf */
    c->eip = 0x68fd5au; recomp_jump(c, 0x68fd5cu); return;
}
__attribute__((noinline)) void fn_0068fd5c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0068fd5c MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0068fd5e MOV ECX,ESI */
    {   /* 0068fd60 CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x68fd63u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68fd60u; recomp_jump(c, 0x68fd63u); return;
}
__attribute__((noinline)) void fn_0068fd63(X86 *RECOMP_CTX c) {
    {   /* 0068fd63 CMP EAX,0xa */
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
    if (c->eflags_zf) { c->eip = 0x68fd66u; recomp_jump(c, 0x68fdcfu); return; }  /* 0068fd66 JE 0x68fdcf */
    c->eip = 0x68fd66u; recomp_jump(c, 0x68fd68u); return;
}
__attribute__((noinline)) void fn_0068fd68(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0068fd68 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32((c->r[1] + 0x1cu));  /* 0068fd6b MOV EDX,dword ptr [ECX + 0x1c] */
    {   /* 0068fd6e CMP dword ptr [EDX + 0x98],0x45484241 */
        uint32_t ad_ = (c->r[2] + 0x98u);
        uint32_t a_ = rd32(ad_), b_ = 0x45484241u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68fd78u; recomp_jump(c, 0x68fdcfu); return; }  /* 0068fd78 JE 0x68fdcf */
    c->eip = 0x68fd78u; recomp_jump(c, 0x68fd7au); return;
}
__attribute__((noinline)) void fn_0068fd7a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0068fd7a FLD float ptr [ESP + 0xc] */
    {   /* 0068fd7e FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0068fd84 FNSTSW AX */
    {   /* 0068fd86 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x68fd89u; recomp_jump(c, 0x68fdcfu); return; }  /* 0068fd89 JP 0x68fdcf */
    c->eip = 0x68fd89u; recomp_jump(c, 0x68fd8bu); return;
}
__attribute__((noinline)) void fn_0068fd8b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0068fd8b MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 0068fd8e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068fd90 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068fd91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x68fd92u; recomp_jump(c, 0x68fd9du); return; }  /* 0068fd92 JE 0x68fd9d */
    c->eip = 0x68fd92u; recomp_jump(c, 0x68fd94u); return;
}
__attribute__((noinline)) void fn_0068fd94(X86 *RECOMP_CTX c) {
    {   /* 0068fd94 CALL 0x68a4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68fd99u);
        recomp_call(c, 0x68a4d0u);
    }
    c->eip = 0x68fd94u; recomp_jump(c, 0x68fd99u); return;
}
__attribute__((noinline)) void fn_0068fd99(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0068fd99 MOV EDI,EAX */
    c->eip = 0x68fd9bu; recomp_jump(c, 0x68fd9fu); return;  /* 0068fd9b JMP 0x68fd9f */
}
__attribute__((noinline)) void fn_0068fd9d(X86 *RECOMP_CTX c) {
    {   /* 0068fd9d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68fd9du; recomp_jump(c, 0x68fd9fu); return;
}
__attribute__((noinline)) void fn_0068fd9f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0068fd9f MOV EAX,dword ptr [ESI] */
    c->r[3] = rd32(c->r[7]);  /* 0068fda1 MOV EBX,dword ptr [EDI] */
    c->r[1] = c->r[6];  /* 0068fda3 MOV ECX,ESI */
    {   /* 0068fda5 CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x68fda8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68fda5u; recomp_jump(c, 0x68fda8u); return;
}
__attribute__((noinline)) void fn_0068fda8(X86 *RECOMP_CTX c) {
    {   /* 0068fda8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0068fda9 MOV ECX,EDI */
    {   /* 0068fdab CALL dword ptr [EBX + 0x288] */
        uint32_t t_ = rd32((c->r[3] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x68fdb1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68fdabu; recomp_jump(c, 0x68fdb1u); return;
}
__attribute__((noinline)) void fn_0068fdb1(X86 *RECOMP_CTX c) {
    {   /* 0068fdb1 FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0068fdb5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068fdb6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0068fdb7 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0068fdbd FNSTSW AX */
    {   /* 0068fdbf TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x68fdc2u; recomp_jump(c, 0x68fdcdu); return; }  /* 0068fdc2 JP 0x68fdcd */
    c->eip = 0x68fdc2u; recomp_jump(c, 0x68fdc4u); return;
}
__attribute__((noinline)) void fn_0068fdc4(X86 *RECOMP_CTX c) {
    {   /* 0068fdc4 FSUBR float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 0068fdc8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068fdc9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068fdca RET 0x4 */
}
__attribute__((noinline)) void fn_0068fdcd(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0068fdcd FSTP ST0 */
    c->eip = 0x68fdcdu; recomp_jump(c, 0x68fdcfu); return;
}
__attribute__((noinline)) void fn_0068fdcf(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0068fdcf FLD float ptr [ESP + 0x4] */
    {   /* 0068fdd3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068fdd4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068fdd5 RET 0x4 */
}
__attribute__((noinline)) void fn_0068fde0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0068fde0 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0068fde4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068fde5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0068fde6 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0068fdea PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068fdeb MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0068fded MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0068fdf1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068fdf2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068fdf3 MOV ECX,ESI */
    {   /* 0068fdf5 CALL 0x676ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68fdfau);
        recomp_call(c, 0x676ef0u);
    }
    c->eip = 0x68fdf5u; recomp_jump(c, 0x68fdfau); return;
}
__attribute__((noinline)) void fn_0068fdfa(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa339c4u));  /* 0068fdfa MOV dword ptr [ESI],0xa339c4 */
    c->r[0] = rd32((c->r[7] + 0x1cu));  /* 0068fe00 MOV EAX,dword ptr [EDI + 0x1c] */
    {   /* 0068fe03 TEST dword ptr [EAX + 0x58],0x1000000 */
        uint32_t r_ = (rd32((c->r[0] + 0x58u)) & 0x1000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68fe0au; recomp_jump(c, 0x68fe14u); return; }  /* 0068fe0a JE 0x68fe14 */
    c->eip = 0x68fe0au; recomp_jump(c, 0x68fe0cu); return;
}
__attribute__((noinline)) void fn_0068fe0c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x60u));  /* 0068fe0c MOV EDX,dword ptr [EAX + 0x60] */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[2]));  /* 0068fe0f MOV dword ptr [ESI + 0x38],EDX */
    c->eip = 0x68fe12u; recomp_jump(c, 0x68fe1au); return;  /* 0068fe12 JMP 0x68fe1a */
}
__attribute__((noinline)) void fn_0068fe14(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x14u));  /* 0068fe14 MOV EAX,dword ptr [EDI + 0x14] */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0068fe17 MOV dword ptr [ESI + 0x38],EAX */
    c->eip = 0x68fe17u; recomp_jump(c, 0x68fe1au); return;
}
__attribute__((noinline)) void fn_0068fe1a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 0068fe1a MOV ECX,dword ptr [EDI + 0x1c] */
    c->r[0] = rd32((c->r[1] + 0x58u));  /* 0068fe1d MOV EAX,dword ptr [ECX + 0x58] */
    {   /* 0068fe20 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 0068fe23 MOV EAX,ESI */
    if (c->eflags_zf) { c->eip = 0x68fe25u; recomp_jump(c, 0x68fe2eu); return; }  /* 0068fe25 JE 0x68fe2e */
    c->eip = 0x68fe25u; recomp_jump(c, 0x68fe27u); return;
}
__attribute__((noinline)) void fn_0068fe27(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x18u), (uint32_t)(0x3f800000u));  /* 0068fe27 MOV dword ptr [ESI + 0x18],0x3f800000 */
    c->eip = 0x68fe27u; recomp_jump(c, 0x68fe2eu); return;
}
__attribute__((noinline)) void fn_0068fe2e(X86 *RECOMP_CTX c) {
    {   /* 0068fe2e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068fe2f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0068fe30 RET 0xc */
}
__attribute__((noinline)) void fn_0068fe40(X86 *RECOMP_CTX c) {
    {   /* 0068fe40 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068fe42 PUSH 0x9867db */
        uint32_t v_ = 0x9867dbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0068fe47 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0068fe4d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0068fe4e MOV dword ptr FS:[0x0],ESP */
    {   /* 0068fe55 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068fe56 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068fe57 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068fe58 PUSH 0x3c */
        uint32_t v_ = 0x3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068fe5a MOV ESI,ECX */
    {   /* 0068fe5c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68fe61u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x68fe5cu; recomp_jump(c, 0x68fe61u); return;
}
__attribute__((noinline)) void fn_0068fe61(X86 *RECOMP_CTX c) {
    {   /* 0068fe61 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0068fe64 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0068fe68 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068fe6a CMP EAX,EDI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0068fe6c MOV dword ptr [ESP + 0x14],EDI */
    if (c->eflags_zf) { c->eip = 0x68fe70u; recomp_jump(c, 0x68fe87u); return; }  /* 0068fe70 JE 0x68fe87 */
    c->eip = 0x68fe70u; recomp_jump(c, 0x68fe72u); return;
}
__attribute__((noinline)) void fn_0068fe72(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0068fe72 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0068fe75 MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0068fe78 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 0068fe79 MOV ECX,dword ptr [ESI + 0x24] */
    {   /* 0068fe7c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068fe7d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0068fe7e MOV ECX,EAX */
    {   /* 0068fe80 CALL 0x68fde0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68fe85u);
        recomp_call(c, 0x68fde0u);
    }
    c->eip = 0x68fe80u; recomp_jump(c, 0x68fe85u); return;
}
__attribute__((noinline)) void fn_0068fe85(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0068fe85 MOV EDI,EAX */
    c->eip = 0x68fe85u; recomp_jump(c, 0x68fe87u); return;
}
__attribute__((noinline)) void fn_0068fe87(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0068fe87 MOV EDX,dword ptr [ESI] */
    {   /* 0068fe89 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068fe8a MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0068fe8c MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0068fe94 CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x68fe97u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68fe94u; recomp_jump(c, 0x68fe97u); return;
}
__attribute__((noinline)) void fn_0068fe97(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0068fe97 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[7];  /* 0068fe9b MOV EAX,EDI */
    {   /* 0068fe9d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068fe9e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0068fe9f MOV dword ptr FS:[0x0],ECX */
    {   /* 0068fea6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068fea9 RET */
}
__attribute__((noinline)) void fn_0068feb0(X86 *RECOMP_CTX c) {
    {   /* 0068feb0 SUB ESP,0xcc */
        uint32_t a_ = c->r[4], b_ = 0xccu;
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
    c->r[0] = rd32(0xad3404u);  /* 0068feb6 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0xc8u), (uint32_t)(c->r[0]));  /* 0068febb MOV dword ptr [ESP + 0xc8],EAX */
    c->r[0] = rd32(0xad51d4u);  /* 0068fec2 MOV EAX,dword ptr [0xad51d4] */
    {   /* 0068fec7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068fec9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068feca MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x68feccu; recomp_jump(c, 0x68fed3u); return; }  /* 0068fecc JE 0x68fed3 */
    c->eip = 0x68feccu; recomp_jump(c, 0x68feceu); return;
}
__attribute__((noinline)) void fn_0068fece(X86 *RECOMP_CTX c) {
    {   /* 0068fece ADD EAX,0x68 */
        uint32_t a_ = c->r[0], b_ = 0x68u;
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
    c->eip = 0x68fed1u; recomp_jump(c, 0x68fed5u); return;  /* 0068fed1 JMP 0x68fed5 */
}
__attribute__((noinline)) void fn_0068fed3(X86 *RECOMP_CTX c) {
    {   /* 0068fed3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68fed3u; recomp_jump(c, 0x68fed5u); return;
}
__attribute__((noinline)) void fn_0068fed5(X86 *RECOMP_CTX c) {
    {   /* 0068fed5 CMP dword ptr [ESI + 0x20],EAX */
        uint32_t ad_ = (c->r[6] + 0x20u);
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
    if (!c->eflags_zf) { c->eip = 0x68fed8u; recomp_jump(c, 0x68ff7fu); return; }  /* 0068fed8 JNE 0x68ff7f */
    c->eip = 0x68fed8u; recomp_jump(c, 0x68fedeu); return;
}
__attribute__((noinline)) void fn_0068fede(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0068fede MOV ECX,dword ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[1] + 0x14u));  /* 0068fee1 MOV EAX,dword ptr [ECX + 0x14] */
    {   /* 0068fee4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x68fee6u; recomp_jump(c, 0x68feedu); return; }  /* 0068fee6 JL 0x68feed */
    c->eip = 0x68fee6u; recomp_jump(c, 0x68fee8u); return;
}
__attribute__((noinline)) void fn_0068fee8(X86 *RECOMP_CTX c) {
    {   /* 0068fee8 CMP EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x68feebu; recomp_jump(c, 0x68feffu); return; }  /* 0068feeb JL 0x68feff */
    c->eip = 0x68feebu; recomp_jump(c, 0x68feedu); return;
}
__attribute__((noinline)) void fn_0068feed(X86 *RECOMP_CTX c) {
    {   /* 0068feed CMP EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x68fef0u; recomp_jump(c, 0x68ff7fu); return; }  /* 0068fef0 JL 0x68ff7f */
    c->eip = 0x68fef0u; recomp_jump(c, 0x68fef6u); return;
}
__attribute__((noinline)) void fn_0068fef6(X86 *RECOMP_CTX c) {
    {   /* 0068fef6 CMP EAX,0x21 */
        uint32_t a_ = c->r[0], b_ = 0x21u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x68fef9u; recomp_jump(c, 0x68ff7fu); return; }  /* 0068fef9 JGE 0x68ff7f */
    c->eip = 0x68fef9u; recomp_jump(c, 0x68feffu); return;
}
__attribute__((noinline)) void fn_0068feff(X86 *RECOMP_CTX c) {
    {   /* 0068feff CALL 0x412a60 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ff04u);
        recomp_call(c, 0x412a60u);
    }
    c->eip = 0x68feffu; recomp_jump(c, 0x68ff04u); return;
}
__attribute__((noinline)) void fn_0068ff04(X86 *RECOMP_CTX c) {
    {   /* 0068ff04 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68ff06u; recomp_jump(c, 0x68ff7fu); return; }  /* 0068ff06 JE 0x68ff7f */
    c->eip = 0x68ff06u; recomp_jump(c, 0x68ff08u); return;
}
__attribute__((noinline)) void fn_0068ff08(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0068ff08 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 0068ff0b MOV EAX,dword ptr [ECX] */
    {   /* 0068ff0d CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x68ff10u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68ff0du; recomp_jump(c, 0x68ff10u); return;
}
__attribute__((noinline)) void fn_0068ff10(X86 *RECOMP_CTX c) {
    {   /* 0068ff10 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x68ff13u; recomp_jump(c, 0x68ff7fu); return; }  /* 0068ff13 JE 0x68ff7f */
    c->eip = 0x68ff13u; recomp_jump(c, 0x68ff15u); return;
}
__attribute__((noinline)) void fn_0068ff15(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0068ff15 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0068ff18 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0068ff1b TEST byte ptr [ECX + 0x58],0x4 */
        uint32_t r_ = (rd8((c->r[1] + 0x58u)) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68ff1fu; recomp_jump(c, 0x68ff7fu); return; }  /* 0068ff1f JE 0x68ff7f */
    c->eip = 0x68ff1fu; recomp_jump(c, 0x68ff21u); return;
}
__attribute__((noinline)) void fn_0068ff21(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[1];  /* 0068ff21 MOV EDX,ECX */
    {   /* 0068ff23 TEST byte ptr [EDX + 0x58],0x2 */
        uint32_t r_ = (rd8((c->r[2] + 0x58u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68ff27u; recomp_jump(c, 0x68ff34u); return; }  /* 0068ff27 JNE 0x68ff34 */
    c->eip = 0x68ff27u; recomp_jump(c, 0x68ff29u); return;
}
__attribute__((noinline)) void fn_0068ff29(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0068ff29 MOV ECX,ESI */
    {   /* 0068ff2b CALL 0x677040 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ff30u);
        recomp_call(c, 0x677040u);
    }
    c->eip = 0x68ff2bu; recomp_jump(c, 0x68ff30u); return;
}
__attribute__((noinline)) void fn_0068ff30(X86 *RECOMP_CTX c) {
    {   /* 0068ff30 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68ff32u; recomp_jump(c, 0x68ff3cu); return; }  /* 0068ff32 JE 0x68ff3c */
    c->eip = 0x68ff32u; recomp_jump(c, 0x68ff34u); return;
}
__attribute__((noinline)) void fn_0068ff34(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xade7e0u);  /* 0068ff34 MOV ECX,dword ptr [0xade7e0] */
    c->eip = 0x68ff3au; recomp_jump(c, 0x68ff42u); return;  /* 0068ff3a JMP 0x68ff42 */
}
__attribute__((noinline)) void fn_0068ff3c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf730u);  /* 0068ff3c MOV ECX,dword ptr [0xadf730] */
    c->eip = 0x68ff3cu; recomp_jump(c, 0x68ff42u); return;
}
__attribute__((noinline)) void fn_0068ff42(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0068ff42 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 0068ff45 MOV EAX,dword ptr [EAX + 0x14] */
    c->r[6] = rd32(0xadebc0u);  /* 0068ff48 MOV ESI,dword ptr [0xadebc0] */
    {   /* 0068ff4e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ff4f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ff50 CALL 0x559bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ff55u);
        recomp_call(c, 0x559bb0u);
    }
    c->eip = 0x68ff50u; recomp_jump(c, 0x68ff55u); return;
}
__attribute__((noinline)) void fn_0068ff55(X86 *RECOMP_CTX c) {
    {   /* 0068ff55 ADD ESP,0x4 */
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
    {   /* 0068ff58 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ff59 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0068ff5a LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0068ff5e PUSH 0xa27d04 */
        uint32_t v_ = 0xa27d04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ff63 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ff64 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ff69u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x68ff64u; recomp_jump(c, 0x68ff69u); return;
}
__attribute__((noinline)) void fn_0068ff69(X86 *RECOMP_CTX c) {
    {   /* 0068ff69 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ff6e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0068ff70 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0068ff74 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ff76 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ff77 CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ff7cu);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x68ff77u; recomp_jump(c, 0x68ff7cu); return;
}
__attribute__((noinline)) void fn_0068ff7c(X86 *RECOMP_CTX c) {
    {   /* 0068ff7c ADD ESP,0x24 */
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
    c->eip = 0x68ff7cu; recomp_jump(c, 0x68ff7fu); return;
}
__attribute__((noinline)) void fn_0068ff7f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xccu));  /* 0068ff7f MOV ECX,dword ptr [ESP + 0xcc] */
    {   /* 0068ff86 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0068ff87 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x68ff8cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x68ff87u; recomp_jump(c, 0x68ff8cu); return;
}
__attribute__((noinline)) void fn_0068ff8c(X86 *RECOMP_CTX c) {
    {   /* 0068ff8c ADD ESP,0xcc */
        uint32_t a_ = c->r[4], b_ = 0xccu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068ff92 RET */
}
__attribute__((noinline)) void fn_0068ffa0(X86 *RECOMP_CTX c) {
    {   /* 0068ffa0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ffa1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0068ffa2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0068ffa6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0068ffa8 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x68ffaau; recomp_jump(c, 0x690089u); return; }  /* 0068ffaa JE 0x690089 */
    c->eip = 0x68ffaau; recomp_jump(c, 0x68ffb0u); return;
}
__attribute__((noinline)) void fn_0068ffb0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0068ffb0 MOV ECX,EDI */
    {   /* 0068ffb2 CALL 0x5d2400 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ffb7u);
        recomp_call(c, 0x5d2400u);
    }
    c->eip = 0x68ffb2u; recomp_jump(c, 0x68ffb7u); return;
}
__attribute__((noinline)) void fn_0068ffb7(X86 *RECOMP_CTX c) {
    {   /* 0068ffb7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68ffb9u; recomp_jump(c, 0x68ffe5u); return; }  /* 0068ffb9 JE 0x68ffe5 */
    c->eip = 0x68ffb9u; recomp_jump(c, 0x68ffbbu); return;
}
__attribute__((noinline)) void fn_0068ffbb(X86 *RECOMP_CTX c) {
    {   /* 0068ffbb CMP dword ptr [ESI + 0x28],0x4 */
        uint32_t ad_ = (c->r[6] + 0x28u);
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
    if (!c->eflags_zf) { c->eip = 0x68ffbfu; recomp_jump(c, 0x68ffe5u); return; }  /* 0068ffbf JNE 0x68ffe5 */
    c->eip = 0x68ffbfu; recomp_jump(c, 0x68ffc1u); return;
}
__attribute__((noinline)) void fn_0068ffc1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0068ffc1 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0068ffc4 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0068ffc7 TEST byte ptr [ECX + 0x58],0x2 */
        uint32_t r_ = (rd8((c->r[1] + 0x58u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68ffcbu; recomp_jump(c, 0x68ffe5u); return; }  /* 0068ffcb JE 0x68ffe5 */
    c->eip = 0x68ffcbu; recomp_jump(c, 0x68ffcdu); return;
}
__attribute__((noinline)) void fn_0068ffcd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0068ffcd MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0068ffd1 MOV ECX,dword ptr [ESI + 0x38] */
    c->r[2] = rd32(c->r[7]);  /* 0068ffd4 MOV EDX,dword ptr [EDI] */
    {   /* 0068ffd6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ffd7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0068ffd8 MOV ECX,EDI */
    {   /* 0068ffda CALL dword ptr [EDX + 0x2ac] */
        uint32_t t_ = rd32((c->r[2] + 0x2acu));
        c->r[4] -= 4; wr32(c->r[4], 0x68ffe0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x68ffdau; recomp_jump(c, 0x68ffe0u); return;
}
__attribute__((noinline)) void fn_0068ffe0(X86 *RECOMP_CTX c) {
    {   /* 0068ffe0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068ffe1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0068ffe2 RET 0x8 */
}
__attribute__((noinline)) void fn_0068ffe5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 0068ffe5 MOV ECX,dword ptr [ESI + 0x24] */
    {   /* 0068ffe8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068ffea PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x68ffebu; recomp_jump(c, 0x68fff6u); return; }  /* 0068ffeb JE 0x68fff6 */
    c->eip = 0x68ffebu; recomp_jump(c, 0x68ffedu); return;
}
__attribute__((noinline)) void fn_0068ffed(X86 *RECOMP_CTX c) {
    {   /* 0068ffed CALL 0x681e60 */
        c->r[4] -= 4; wr32(c->r[4], 0x68fff2u);
        recomp_call(c, 0x681e60u);
    }
    c->eip = 0x68ffedu; recomp_jump(c, 0x68fff2u); return;
}
__attribute__((noinline)) void fn_0068fff2(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0068fff2 MOV EBP,EAX */
    c->eip = 0x68fff4u; recomp_jump(c, 0x68fff8u); return;  /* 0068fff4 JMP 0x68fff8 */
}
__attribute__((noinline)) void fn_0068fff6(X86 *RECOMP_CTX c) {
    {   /* 0068fff6 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68fff6u; recomp_jump(c, 0x68fff8u); return;
}
__attribute__((noinline)) void fn_0068fff8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0068fff8 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[1] + 0x10u));  /* 0068fffb MOV EAX,dword ptr [ECX + 0x10] */
    {   /* 0068fffe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x690000u; recomp_jump(c, 0x69000bu); return; }  /* 00690000 JE 0x69000b */
    c->eip = 0x690000u; recomp_jump(c, 0x690002u); return;
}
bool unit_0068cbf8(X86* c, uint32_t va) {
    switch (va) {
    case 0x68cbf8: fn_0068cbf8(c); return true;
    case 0x68cbff: fn_0068cbff(c); return true;
    case 0x68cc05: fn_0068cc05(c); return true;
    case 0x68cc08: fn_0068cc08(c); return true;
    case 0x68cc10: fn_0068cc10(c); return true;
    case 0x68cc31: fn_0068cc31(c); return true;
    case 0x68cc46: fn_0068cc46(c); return true;
    case 0x68cc5a: fn_0068cc5a(c); return true;
    case 0x68cc68: fn_0068cc68(c); return true;
    case 0x68cc78: fn_0068cc78(c); return true;
    case 0x68cc82: fn_0068cc82(c); return true;
    case 0x68cc84: fn_0068cc84(c); return true;
    case 0x68cc94: fn_0068cc94(c); return true;
    case 0x68ccb0: fn_0068ccb0(c); return true;
    case 0x68ccc0: fn_0068ccc0(c); return true;
    case 0x68cccc: fn_0068cccc(c); return true;
    case 0x68ccd2: fn_0068ccd2(c); return true;
    case 0x68cce2: fn_0068cce2(c); return true;
    case 0x68cce7: fn_0068cce7(c); return true;
    case 0x68ccf3: fn_0068ccf3(c); return true;
    case 0x68cd05: fn_0068cd05(c); return true;
    case 0x68cd0a: fn_0068cd0a(c); return true;
    case 0x68cd1b: fn_0068cd1b(c); return true;
    case 0x68cd23: fn_0068cd23(c); return true;
    case 0x68cd2e: fn_0068cd2e(c); return true;
    case 0x68cd3f: fn_0068cd3f(c); return true;
    case 0x68cd49: fn_0068cd49(c); return true;
    case 0x68cd4b: fn_0068cd4b(c); return true;
    case 0x68cd60: fn_0068cd60(c); return true;
    case 0x68cd70: fn_0068cd70(c); return true;
    case 0x68cd78: fn_0068cd78(c); return true;
    case 0x68cd84: fn_0068cd84(c); return true;
    case 0x68cd96: fn_0068cd96(c); return true;
    case 0x68cd9d: fn_0068cd9d(c); return true;
    case 0x68cda2: fn_0068cda2(c); return true;
    case 0x68cdae: fn_0068cdae(c); return true;
    case 0x68cdb0: fn_0068cdb0(c); return true;
    case 0x68cdbe: fn_0068cdbe(c); return true;
    case 0x68cdc0: fn_0068cdc0(c); return true;
    case 0x68cdcd: fn_0068cdcd(c); return true;
    case 0x68cdd9: fn_0068cdd9(c); return true;
    case 0x68cde0: fn_0068cde0(c); return true;
    case 0x68cde5: fn_0068cde5(c); return true;
    case 0x68cde9: fn_0068cde9(c); return true;
    case 0x68cdeb: fn_0068cdeb(c); return true;
    case 0x68cdfb: fn_0068cdfb(c); return true;
    case 0x68ce01: fn_0068ce01(c); return true;
    case 0x68ce14: fn_0068ce14(c); return true;
    case 0x68ce20: fn_0068ce20(c); return true;
    case 0x68ce28: fn_0068ce28(c); return true;
    case 0x68ce34: fn_0068ce34(c); return true;
    case 0x68ce3b: fn_0068ce3b(c); return true;
    case 0x68ce40: fn_0068ce40(c); return true;
    case 0x68ce51: fn_0068ce51(c); return true;
    case 0x68ce53: fn_0068ce53(c); return true;
    case 0x68ce66: fn_0068ce66(c); return true;
    case 0x68d030: fn_0068d030(c); return true;
    case 0x68d2e0: fn_0068d2e0(c); return true;
    case 0x68d312: fn_0068d312(c); return true;
    case 0x68d319: fn_0068d319(c); return true;
    case 0x68d320: fn_0068d320(c); return true;
    case 0x68d32f: fn_0068d32f(c); return true;
    case 0x68d340: fn_0068d340(c); return true;
    case 0x68d34b: fn_0068d34b(c); return true;
    case 0x68d350: fn_0068d350(c); return true;
    case 0x68d354: fn_0068d354(c); return true;
    case 0x68d356: fn_0068d356(c); return true;
    case 0x68d361: fn_0068d361(c); return true;
    case 0x68d365: fn_0068d365(c); return true;
    case 0x68d36c: fn_0068d36c(c); return true;
    case 0x68d371: fn_0068d371(c); return true;
    case 0x68d375: fn_0068d375(c); return true;
    case 0x68d381: fn_0068d381(c); return true;
    case 0x68d385: fn_0068d385(c); return true;
    case 0x68d397: fn_0068d397(c); return true;
    case 0x68d3a3: fn_0068d3a3(c); return true;
    case 0x68d3af: fn_0068d3af(c); return true;
    case 0x68d3bb: fn_0068d3bb(c); return true;
    case 0x68d3c0: fn_0068d3c0(c); return true;
    case 0x68d3cc: fn_0068d3cc(c); return true;
    case 0x68d3dc: fn_0068d3dc(c); return true;
    case 0x68d3e3: fn_0068d3e3(c); return true;
    case 0x68d3ea: fn_0068d3ea(c); return true;
    case 0x68d3f1: fn_0068d3f1(c); return true;
    case 0x68d3f8: fn_0068d3f8(c); return true;
    case 0x68d3fc: fn_0068d3fc(c); return true;
    case 0x68d400: fn_0068d400(c); return true;
    case 0x68d40d: fn_0068d40d(c); return true;
    case 0x68d418: fn_0068d418(c); return true;
    case 0x68d41b: fn_0068d41b(c); return true;
    case 0x68d420: fn_0068d420(c); return true;
    case 0x68d42d: fn_0068d42d(c); return true;
    case 0x68d43c: fn_0068d43c(c); return true;
    case 0x68d443: fn_0068d443(c); return true;
    case 0x68d455: fn_0068d455(c); return true;
    case 0x68d466: fn_0068d466(c); return true;
    case 0x68d46d: fn_0068d46d(c); return true;
    case 0x68d47e: fn_0068d47e(c); return true;
    case 0x68d48f: fn_0068d48f(c); return true;
    case 0x68d4a0: fn_0068d4a0(c); return true;
    case 0x68d4b0: fn_0068d4b0(c); return true;
    case 0x68d4be: fn_0068d4be(c); return true;
    case 0x68d4d0: fn_0068d4d0(c); return true;
    case 0x68d4ea: fn_0068d4ea(c); return true;
    case 0x68d4f2: fn_0068d4f2(c); return true;
    case 0x68d4f6: fn_0068d4f6(c); return true;
    case 0x68d507: fn_0068d507(c); return true;
    case 0x68d518: fn_0068d518(c); return true;
    case 0x68d529: fn_0068d529(c); return true;
    case 0x68d531: fn_0068d531(c); return true;
    case 0x68d540: fn_0068d540(c); return true;
    case 0x68d54d: fn_0068d54d(c); return true;
    case 0x68d554: fn_0068d554(c); return true;
    case 0x68d568: fn_0068d568(c); return true;
    case 0x68d571: fn_0068d571(c); return true;
    case 0x68d57b: fn_0068d57b(c); return true;
    case 0x68d584: fn_0068d584(c); return true;
    case 0x68d590: fn_0068d590(c); return true;
    case 0x68d5a9: fn_0068d5a9(c); return true;
    case 0x68d600: fn_0068d600(c); return true;
    case 0x68d608: fn_0068d608(c); return true;
    case 0x68d60f: fn_0068d60f(c); return true;
    case 0x68d615: fn_0068d615(c); return true;
    case 0x68d618: fn_0068d618(c); return true;
    case 0x68d620: fn_0068d620(c); return true;
    case 0x68d641: fn_0068d641(c); return true;
    case 0x68d654: fn_0068d654(c); return true;
    case 0x68d667: fn_0068d667(c); return true;
    case 0x68d66b: fn_0068d66b(c); return true;
    case 0x68d66d: fn_0068d66d(c); return true;
    case 0x68d67d: fn_0068d67d(c); return true;
    case 0x68d6c8: fn_0068d6c8(c); return true;
    case 0x68d6cf: fn_0068d6cf(c); return true;
    case 0x68d6d6: fn_0068d6d6(c); return true;
    case 0x68d6dd: fn_0068d6dd(c); return true;
    case 0x68d700: fn_0068d700(c); return true;
    case 0x68d72c: fn_0068d72c(c); return true;
    case 0x68d733: fn_0068d733(c); return true;
    case 0x68d73d: fn_0068d73d(c); return true;
    case 0x68d75a: fn_0068d75a(c); return true;
    case 0x68d760: fn_0068d760(c); return true;
    case 0x68d76d: fn_0068d76d(c); return true;
    case 0x68d77e: fn_0068d77e(c); return true;
    case 0x68d788: fn_0068d788(c); return true;
    case 0x68d790: fn_0068d790(c); return true;
    case 0x68d795: fn_0068d795(c); return true;
    case 0x68d796: fn_0068d796(c); return true;
    case 0x68d79d: fn_0068d79d(c); return true;
    case 0x68d7b3: fn_0068d7b3(c); return true;
    case 0x68d7cb: fn_0068d7cb(c); return true;
    case 0x68d7d9: fn_0068d7d9(c); return true;
    case 0x68d7dd: fn_0068d7dd(c); return true;
    case 0x68d7df: fn_0068d7df(c); return true;
    case 0x68d813: fn_0068d813(c); return true;
    case 0x68d81a: fn_0068d81a(c); return true;
    case 0x68d844: fn_0068d844(c); return true;
    case 0x68d867: fn_0068d867(c); return true;
    case 0x68d8b9: fn_0068d8b9(c); return true;
    case 0x68d8c2: fn_0068d8c2(c); return true;
    case 0x68d8f0: fn_0068d8f0(c); return true;
    case 0x68d93e: fn_0068d93e(c); return true;
    case 0x68d953: fn_0068d953(c); return true;
    case 0x68d95c: fn_0068d95c(c); return true;
    case 0x68d961: fn_0068d961(c); return true;
    case 0x68d968: fn_0068d968(c); return true;
    case 0x68d970: fn_0068d970(c); return true;
    case 0x68d982: fn_0068d982(c); return true;
    case 0x68d99c: fn_0068d99c(c); return true;
    case 0x68d9ab: fn_0068d9ab(c); return true;
    case 0x68d9ad: fn_0068d9ad(c); return true;
    case 0x68d9af: fn_0068d9af(c); return true;
    case 0x68d9cd: fn_0068d9cd(c); return true;
    case 0x68d9fe: fn_0068d9fe(c); return true;
    case 0x68da29: fn_0068da29(c); return true;
    case 0x68da63: fn_0068da63(c); return true;
    case 0x68da80: fn_0068da80(c); return true;
    case 0x68dab7: fn_0068dab7(c); return true;
    case 0x68dabb: fn_0068dabb(c); return true;
    case 0x68dac3: fn_0068dac3(c); return true;
    case 0x68dae8: fn_0068dae8(c); return true;
    case 0x68dafa: fn_0068dafa(c); return true;
    case 0x68db00: fn_0068db00(c); return true;
    case 0x68db02: fn_0068db02(c); return true;
    case 0x68db20: fn_0068db20(c); return true;
    case 0x68db33: fn_0068db33(c); return true;
    case 0x68db7c: fn_0068db7c(c); return true;
    case 0x68db88: fn_0068db88(c); return true;
    case 0x68db95: fn_0068db95(c); return true;
    case 0x68dba9: fn_0068dba9(c); return true;
    case 0x68dbb1: fn_0068dbb1(c); return true;
    case 0x68dbb3: fn_0068dbb3(c); return true;
    case 0x68dbe0: fn_0068dbe0(c); return true;
    case 0x68dbee: fn_0068dbee(c); return true;
    case 0x68dc02: fn_0068dc02(c); return true;
    case 0x68dc0e: fn_0068dc0e(c); return true;
    case 0x68dc40: fn_0068dc40(c); return true;
    case 0x68dc50: fn_0068dc50(c); return true;
    case 0x68dc5e: fn_0068dc5e(c); return true;
    case 0x68dc60: fn_0068dc60(c); return true;
    case 0x68dc67: fn_0068dc67(c); return true;
    case 0x68dc6c: fn_0068dc6c(c); return true;
    case 0x68dc7e: fn_0068dc7e(c); return true;
    case 0x68dc85: fn_0068dc85(c); return true;
    case 0x68dc90: fn_0068dc90(c); return true;
    case 0x68dc97: fn_0068dc97(c); return true;
    case 0x68dc9d: fn_0068dc9d(c); return true;
    case 0x68dca4: fn_0068dca4(c); return true;
    case 0x68dcac: fn_0068dcac(c); return true;
    case 0x68dcb3: fn_0068dcb3(c); return true;
    case 0x68dcb5: fn_0068dcb5(c); return true;
    case 0x68dcb7: fn_0068dcb7(c); return true;
    case 0x68dcc0: fn_0068dcc0(c); return true;
    case 0x68dcd1: fn_0068dcd1(c); return true;
    case 0x68dce5: fn_0068dce5(c); return true;
    case 0x68dcf7: fn_0068dcf7(c); return true;
    case 0x68dcfc: fn_0068dcfc(c); return true;
    case 0x68dd0b: fn_0068dd0b(c); return true;
    case 0x68dd11: fn_0068dd11(c); return true;
    case 0x68dd20: fn_0068dd20(c); return true;
    case 0x68dd49: fn_0068dd49(c); return true;
    case 0x68dd4e: fn_0068dd4e(c); return true;
    case 0x68dd58: fn_0068dd58(c); return true;
    case 0x68dd6f: fn_0068dd6f(c); return true;
    case 0x68dd78: fn_0068dd78(c); return true;
    case 0x68dd88: fn_0068dd88(c); return true;
    case 0x68dd9d: fn_0068dd9d(c); return true;
    case 0x68dda7: fn_0068dda7(c); return true;
    case 0x68ddbf: fn_0068ddbf(c); return true;
    case 0x68ddcb: fn_0068ddcb(c); return true;
    case 0x68ddd3: fn_0068ddd3(c); return true;
    case 0x68dde5: fn_0068dde5(c); return true;
    case 0x68ddef: fn_0068ddef(c); return true;
    case 0x68ddf9: fn_0068ddf9(c); return true;
    case 0x68ddfd: fn_0068ddfd(c); return true;
    case 0x68de1c: fn_0068de1c(c); return true;
    case 0x68de29: fn_0068de29(c); return true;
    case 0x68de34: fn_0068de34(c); return true;
    case 0x68de3e: fn_0068de3e(c); return true;
    case 0x68de51: fn_0068de51(c); return true;
    case 0x68de66: fn_0068de66(c); return true;
    case 0x68de6d: fn_0068de6d(c); return true;
    case 0x68de78: fn_0068de78(c); return true;
    case 0x68de84: fn_0068de84(c); return true;
    case 0x68dea0: fn_0068dea0(c); return true;
    case 0x68deab: fn_0068deab(c); return true;
    case 0x68deb0: fn_0068deb0(c); return true;
    case 0x68deb6: fn_0068deb6(c); return true;
    case 0x68debd: fn_0068debd(c); return true;
    case 0x68dec4: fn_0068dec4(c); return true;
    case 0x68dece: fn_0068dece(c); return true;
    case 0x68ded2: fn_0068ded2(c); return true;
    case 0x68dedf: fn_0068dedf(c); return true;
    case 0x68dee6: fn_0068dee6(c); return true;
    case 0x68deee: fn_0068deee(c); return true;
    case 0x68def6: fn_0068def6(c); return true;
    case 0x68defd: fn_0068defd(c); return true;
    case 0x68df01: fn_0068df01(c); return true;
    case 0x68df08: fn_0068df08(c); return true;
    case 0x68df12: fn_0068df12(c); return true;
    case 0x68df16: fn_0068df16(c); return true;
    case 0x68df20: fn_0068df20(c); return true;
    case 0x68df28: fn_0068df28(c); return true;
    case 0x68df31: fn_0068df31(c); return true;
    case 0x68df40: fn_0068df40(c); return true;
    case 0x68df6f: fn_0068df6f(c); return true;
    case 0x68df74: fn_0068df74(c); return true;
    case 0x68df7a: fn_0068df7a(c); return true;
    case 0x68df7e: fn_0068df7e(c); return true;
    case 0x68df93: fn_0068df93(c); return true;
    case 0x68df99: fn_0068df99(c); return true;
    case 0x68dfad: fn_0068dfad(c); return true;
    case 0x68dfb5: fn_0068dfb5(c); return true;
    case 0x68dfbc: fn_0068dfbc(c); return true;
    case 0x68dfce: fn_0068dfce(c); return true;
    case 0x68dfe5: fn_0068dfe5(c); return true;
    case 0x68dfe9: fn_0068dfe9(c); return true;
    case 0x68dfeb: fn_0068dfeb(c); return true;
    case 0x68dff4: fn_0068dff4(c); return true;
    case 0x68e00b: fn_0068e00b(c); return true;
    case 0x68e014: fn_0068e014(c); return true;
    case 0x68e018: fn_0068e018(c); return true;
    case 0x68e0cd: fn_0068e0cd(c); return true;
    case 0x68e0e0: fn_0068e0e0(c); return true;
    case 0x68e0e4: fn_0068e0e4(c); return true;
    case 0x68e0eb: fn_0068e0eb(c); return true;
    case 0x68e0f4: fn_0068e0f4(c); return true;
    case 0x68e0f8: fn_0068e0f8(c); return true;
    case 0x68e100: fn_0068e100(c); return true;
    case 0x68e102: fn_0068e102(c); return true;
    case 0x68e107: fn_0068e107(c); return true;
    case 0x68e111: fn_0068e111(c); return true;
    case 0x68e229: fn_0068e229(c); return true;
    case 0x68e232: fn_0068e232(c); return true;
    case 0x68e259: fn_0068e259(c); return true;
    case 0x68e262: fn_0068e262(c); return true;
    case 0x68e27a: fn_0068e27a(c); return true;
    case 0x68e27f: fn_0068e27f(c); return true;
    case 0x68e283: fn_0068e283(c); return true;
    case 0x68e28b: fn_0068e28b(c); return true;
    case 0x68e29f: fn_0068e29f(c); return true;
    case 0x68e2b3: fn_0068e2b3(c); return true;
    case 0x68e2c4: fn_0068e2c4(c); return true;
    case 0x68e2d7: fn_0068e2d7(c); return true;
    case 0x68e2f1: fn_0068e2f1(c); return true;
    case 0x68e2f7: fn_0068e2f7(c); return true;
    case 0x68e30c: fn_0068e30c(c); return true;
    case 0x68e325: fn_0068e325(c); return true;
    case 0x68e32a: fn_0068e32a(c); return true;
    case 0x68e330: fn_0068e330(c); return true;
    case 0x68e338: fn_0068e338(c); return true;
    case 0x68e344: fn_0068e344(c); return true;
    case 0x68e34d: fn_0068e34d(c); return true;
    case 0x68e351: fn_0068e351(c); return true;
    case 0x68e360: fn_0068e360(c); return true;
    case 0x68e365: fn_0068e365(c); return true;
    case 0x68e379: fn_0068e379(c); return true;
    case 0x68e38a: fn_0068e38a(c); return true;
    case 0x68e39e: fn_0068e39e(c); return true;
    case 0x68e3b7: fn_0068e3b7(c); return true;
    case 0x68e40a: fn_0068e40a(c); return true;
    case 0x68e49a: fn_0068e49a(c); return true;
    case 0x68e4ad: fn_0068e4ad(c); return true;
    case 0x68e4ce: fn_0068e4ce(c); return true;
    case 0x68e4d3: fn_0068e4d3(c); return true;
    case 0x68e4e7: fn_0068e4e7(c); return true;
    case 0x68e4f8: fn_0068e4f8(c); return true;
    case 0x68e50c: fn_0068e50c(c); return true;
    case 0x68e530: fn_0068e530(c); return true;
    case 0x68e556: fn_0068e556(c); return true;
    case 0x68e560: fn_0068e560(c); return true;
    case 0x68e56c: fn_0068e56c(c); return true;
    case 0x68e581: fn_0068e581(c); return true;
    case 0x68e58a: fn_0068e58a(c); return true;
    case 0x68e590: fn_0068e590(c); return true;
    case 0x68e59f: fn_0068e59f(c); return true;
    case 0x68e5a3: fn_0068e5a3(c); return true;
    case 0x68e5ab: fn_0068e5ab(c); return true;
    case 0x68e5b1: fn_0068e5b1(c); return true;
    case 0x68e5c0: fn_0068e5c0(c); return true;
    case 0x68e5c4: fn_0068e5c4(c); return true;
    case 0x68e5e5: fn_0068e5e5(c); return true;
    case 0x68e5f4: fn_0068e5f4(c); return true;
    case 0x68e600: fn_0068e600(c); return true;
    case 0x68e629: fn_0068e629(c); return true;
    case 0x68e62e: fn_0068e62e(c); return true;
    case 0x68e638: fn_0068e638(c); return true;
    case 0x68e658: fn_0068e658(c); return true;
    case 0x68e67e: fn_0068e67e(c); return true;
    case 0x68e682: fn_0068e682(c); return true;
    case 0x68e698: fn_0068e698(c); return true;
    case 0x68e6da: fn_0068e6da(c); return true;
    case 0x68e6e0: fn_0068e6e0(c); return true;
    case 0x68e6ed: fn_0068e6ed(c); return true;
    case 0x68e6f4: fn_0068e6f4(c); return true;
    case 0x68e6ff: fn_0068e6ff(c); return true;
    case 0x68e714: fn_0068e714(c); return true;
    case 0x68e757: fn_0068e757(c); return true;
    case 0x68e769: fn_0068e769(c); return true;
    case 0x68e771: fn_0068e771(c); return true;
    case 0x68e775: fn_0068e775(c); return true;
    case 0x68e777: fn_0068e777(c); return true;
    case 0x68e78b: fn_0068e78b(c); return true;
    case 0x68e796: fn_0068e796(c); return true;
    case 0x68e7a9: fn_0068e7a9(c); return true;
    case 0x68e7b6: fn_0068e7b6(c); return true;
    case 0x68e7bd: fn_0068e7bd(c); return true;
    case 0x68e7c4: fn_0068e7c4(c); return true;
    case 0x68e7c8: fn_0068e7c8(c); return true;
    case 0x68f0d0: fn_0068f0d0(c); return true;
    case 0x68fcb0: fn_0068fcb0(c); return true;
    case 0x68fcbe: fn_0068fcbe(c); return true;
    case 0x68fcd2: fn_0068fcd2(c); return true;
    case 0x68fcd9: fn_0068fcd9(c); return true;
    case 0x68fcdf: fn_0068fcdf(c); return true;
    case 0x68fcf0: fn_0068fcf0(c); return true;
    case 0x68fcf8: fn_0068fcf8(c); return true;
    case 0x68fcfd: fn_0068fcfd(c); return true;
    case 0x68fd01: fn_0068fd01(c); return true;
    case 0x68fd0d: fn_0068fd0d(c); return true;
    case 0x68fd11: fn_0068fd11(c); return true;
    case 0x68fd19: fn_0068fd19(c); return true;
    case 0x68fd20: fn_0068fd20(c); return true;
    case 0x68fd31: fn_0068fd31(c); return true;
    case 0x68fd35: fn_0068fd35(c); return true;
    case 0x68fd3a: fn_0068fd3a(c); return true;
    case 0x68fd41: fn_0068fd41(c); return true;
    case 0x68fd46: fn_0068fd46(c); return true;
    case 0x68fd4b: fn_0068fd4b(c); return true;
    case 0x68fd52: fn_0068fd52(c); return true;
    case 0x68fd57: fn_0068fd57(c); return true;
    case 0x68fd5c: fn_0068fd5c(c); return true;
    case 0x68fd63: fn_0068fd63(c); return true;
    case 0x68fd68: fn_0068fd68(c); return true;
    case 0x68fd7a: fn_0068fd7a(c); return true;
    case 0x68fd8b: fn_0068fd8b(c); return true;
    case 0x68fd94: fn_0068fd94(c); return true;
    case 0x68fd99: fn_0068fd99(c); return true;
    case 0x68fd9d: fn_0068fd9d(c); return true;
    case 0x68fd9f: fn_0068fd9f(c); return true;
    case 0x68fda8: fn_0068fda8(c); return true;
    case 0x68fdb1: fn_0068fdb1(c); return true;
    case 0x68fdc4: fn_0068fdc4(c); return true;
    case 0x68fdcd: fn_0068fdcd(c); return true;
    case 0x68fdcf: fn_0068fdcf(c); return true;
    case 0x68fde0: fn_0068fde0(c); return true;
    case 0x68fdfa: fn_0068fdfa(c); return true;
    case 0x68fe0c: fn_0068fe0c(c); return true;
    case 0x68fe14: fn_0068fe14(c); return true;
    case 0x68fe1a: fn_0068fe1a(c); return true;
    case 0x68fe27: fn_0068fe27(c); return true;
    case 0x68fe2e: fn_0068fe2e(c); return true;
    case 0x68fe40: fn_0068fe40(c); return true;
    case 0x68fe61: fn_0068fe61(c); return true;
    case 0x68fe72: fn_0068fe72(c); return true;
    case 0x68fe85: fn_0068fe85(c); return true;
    case 0x68fe87: fn_0068fe87(c); return true;
    case 0x68fe97: fn_0068fe97(c); return true;
    case 0x68feb0: fn_0068feb0(c); return true;
    case 0x68fece: fn_0068fece(c); return true;
    case 0x68fed3: fn_0068fed3(c); return true;
    case 0x68fed5: fn_0068fed5(c); return true;
    case 0x68fede: fn_0068fede(c); return true;
    case 0x68fee8: fn_0068fee8(c); return true;
    case 0x68feed: fn_0068feed(c); return true;
    case 0x68fef6: fn_0068fef6(c); return true;
    case 0x68feff: fn_0068feff(c); return true;
    case 0x68ff04: fn_0068ff04(c); return true;
    case 0x68ff08: fn_0068ff08(c); return true;
    case 0x68ff10: fn_0068ff10(c); return true;
    case 0x68ff15: fn_0068ff15(c); return true;
    case 0x68ff21: fn_0068ff21(c); return true;
    case 0x68ff29: fn_0068ff29(c); return true;
    case 0x68ff30: fn_0068ff30(c); return true;
    case 0x68ff34: fn_0068ff34(c); return true;
    case 0x68ff3c: fn_0068ff3c(c); return true;
    case 0x68ff42: fn_0068ff42(c); return true;
    case 0x68ff55: fn_0068ff55(c); return true;
    case 0x68ff69: fn_0068ff69(c); return true;
    case 0x68ff7c: fn_0068ff7c(c); return true;
    case 0x68ff7f: fn_0068ff7f(c); return true;
    case 0x68ff8c: fn_0068ff8c(c); return true;
    case 0x68ffa0: fn_0068ffa0(c); return true;
    case 0x68ffb0: fn_0068ffb0(c); return true;
    case 0x68ffb7: fn_0068ffb7(c); return true;
    case 0x68ffbb: fn_0068ffbb(c); return true;
    case 0x68ffc1: fn_0068ffc1(c); return true;
    case 0x68ffcd: fn_0068ffcd(c); return true;
    case 0x68ffe0: fn_0068ffe0(c); return true;
    case 0x68ffe5: fn_0068ffe5(c); return true;
    case 0x68ffed: fn_0068ffed(c); return true;
    case 0x68fff2: fn_0068fff2(c); return true;
    case 0x68fff6: fn_0068fff6(c); return true;
    case 0x68fff8: fn_0068fff8(c); return true;
    default: return false;
    }
}
