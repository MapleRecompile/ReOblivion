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
__attribute__((noinline)) void fn_0040f1b5(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xad9a80u);  /* 0040f1b5 MOV ESI,dword ptr [0xad9a80] */
    {   /* 0040f1bb CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x40f1bdu; recomp_jump(c, 0x40f1dfu); return; }  /* 0040f1bd JE 0x40f1df */
    c->eip = 0x40f1bdu; recomp_jump(c, 0x40f1bfu); return;
}
__attribute__((noinline)) void fn_0040f1bf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0040f1bf LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0040f1c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f1c3 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x40f1c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f1c3u; recomp_jump(c, 0x40f1c9u); return;
}
__attribute__((noinline)) void fn_0040f1c9(X86 *RECOMP_CTX c) {
    {   /* 0040f1c9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f1cbu; recomp_jump(c, 0x40f1d9u); return; }  /* 0040f1cb JNE 0x40f1d9 */
    c->eip = 0x40f1cbu; recomp_jump(c, 0x40f1cdu); return;
}
__attribute__((noinline)) void fn_0040f1cd(X86 *RECOMP_CTX c) {
    {   /* 0040f1cd CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x40f1cfu; recomp_jump(c, 0x40f1d9u); return; }  /* 0040f1cf JE 0x40f1d9 */
    c->eip = 0x40f1cfu; recomp_jump(c, 0x40f1d1u); return;
}
__attribute__((noinline)) void fn_0040f1d1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0040f1d1 MOV EDX,dword ptr [ESI] */
    {   /* 0040f1d3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0040f1d5 MOV ECX,ESI */
    {   /* 0040f1d7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x40f1d9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f1d7u; recomp_jump(c, 0x40f1d9u); return;
}
__attribute__((noinline)) void fn_0040f1d9(X86 *RECOMP_CTX c) {
    wr32(0xad9a80u, (uint32_t)(c->r[5]));  /* 0040f1d9 MOV dword ptr [0xad9a80],EBP */
    c->eip = 0x40f1d9u; recomp_jump(c, 0x40f1dfu); return;
}
__attribute__((noinline)) void fn_0040f1df(X86 *RECOMP_CTX c) {
    {   /* 0040f1df CALL 0x705f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f1e4u);
        recomp_call(c, 0x705f80u);
    }
    c->eip = 0x40f1dfu; recomp_jump(c, 0x40f1e4u); return;
}
__attribute__((noinline)) void fn_0040f1e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x6b4u));  /* 0040f1e4 MOV ECX,dword ptr [ESP + 0x6b4] */
    {   /* 0040f1eb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f1ec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f1ed POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0040f1ee XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f1f0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040f1f1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x40f1f6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x40f1f1u; recomp_jump(c, 0x40f1f6u); return;
}
__attribute__((noinline)) void fn_0040f1f6(X86 *RECOMP_CTX c) {
    {   /* 0040f1f6 ADD ESP,0x6a8 */
        uint32_t a_ = c->r[4], b_ = 0x6a8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0040f1fc RET 0x10 */
}
__attribute__((noinline)) void fn_0040f200(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0040f200 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0040f204 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f206 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 0040f207 MOV ECX,0xaae940 */
    {   /* 0040f20c CALL 0x401db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f211u);
        recomp_call(c, 0x401db0u);
    }
    c->eip = 0x40f20cu; recomp_jump(c, 0x40f211u); return;
}
__attribute__((noinline)) void fn_0040f211(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f211 RET */
}
__attribute__((noinline)) void fn_0040f220(X86 *RECOMP_CTX c) {
    {   /* 0040f220 CMP EAX,0x10 */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f223u; recomp_jump(c, 0x40f260u); return; }  /* 0040f223 JBE 0x40f260 */
    c->eip = 0x40f223u; recomp_jump(c, 0x40f225u); return;
}
__attribute__((noinline)) void fn_0040f225(X86 *RECOMP_CTX c) {
    {   /* 0040f225 CMP EAX,0x40 */
        uint32_t a_ = c->r[0], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f228u; recomp_jump(c, 0x40f252u); return; }  /* 0040f228 JBE 0x40f252 */
    c->eip = 0x40f228u; recomp_jump(c, 0x40f22au); return;
}
__attribute__((noinline)) void fn_0040f22a(X86 *RECOMP_CTX c) {
    {   /* 0040f22a CMP EAX,0x80 */
        uint32_t a_ = c->r[0], b_ = 0x80u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f22fu; recomp_jump(c, 0x40f24cu); return; }  /* 0040f22f JBE 0x40f24c */
    c->eip = 0x40f22fu; recomp_jump(c, 0x40f231u); return;
}
__attribute__((noinline)) void fn_0040f231(X86 *RECOMP_CTX c) {
    {   /* 0040f231 CMP EAX,0x100 */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f236u; recomp_jump(c, 0x40f246u); return; }  /* 0040f236 JBE 0x40f246 */
    c->eip = 0x40f236u; recomp_jump(c, 0x40f238u); return;
}
__attribute__((noinline)) void fn_0040f238(X86 *RECOMP_CTX c) {
    c->r[1] = 0x200u;  /* 0040f238 MOV ECX,0x200 */
    {   /* 0040f23d CMP ECX,EAX */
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
    {   /* 0040f23f SBB EAX,EAX */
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
    {   /* 0040f241 AND EAX,ECX */
        uint32_t r_ = (c->r[0] & c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f243 ADD EAX,ECX */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f245 RET */
}
__attribute__((noinline)) void fn_0040f246(X86 *RECOMP_CTX c) {
    c->r[0] = 0x100u;  /* 0040f246 MOV EAX,0x100 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f24b RET */
}
__attribute__((noinline)) void fn_0040f24c(X86 *RECOMP_CTX c) {
    c->r[0] = 0x80u;  /* 0040f24c MOV EAX,0x80 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f251 RET */
}
__attribute__((noinline)) void fn_0040f252(X86 *RECOMP_CTX c) {
    c->r[2] = 0x20u;  /* 0040f252 MOV EDX,0x20 */
    {   /* 0040f257 CMP EDX,EAX */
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
    {   /* 0040f259 SBB EAX,EAX */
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
    {   /* 0040f25b AND EAX,EDX */
        uint32_t r_ = (c->r[0] & c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f25d ADD EAX,EDX */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f25f RET */
}
__attribute__((noinline)) void fn_0040f260(X86 *RECOMP_CTX c) {
    {   /* 0040f260 CMP EAX,0x4 */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f263u; recomp_jump(c, 0x40f273u); return; }  /* 0040f263 JBE 0x40f273 */
    c->eip = 0x40f263u; recomp_jump(c, 0x40f265u); return;
}
__attribute__((noinline)) void fn_0040f265(X86 *RECOMP_CTX c) {
    c->r[1] = 0x8u;  /* 0040f265 MOV ECX,0x8 */
    {   /* 0040f26a CMP ECX,EAX */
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
    {   /* 0040f26c SBB EAX,EAX */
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
    {   /* 0040f26e AND EAX,ECX */
        uint32_t r_ = (c->r[0] & c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f270 ADD EAX,ECX */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f272 RET */
}
__attribute__((noinline)) void fn_0040f273(X86 *RECOMP_CTX c) {
    {   /* 0040f273 CMP EAX,0x2 */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f276u; recomp_jump(c, 0x40f27du); return; }  /* 0040f276 JBE 0x40f27d */
    c->eip = 0x40f276u; recomp_jump(c, 0x40f278u); return;
}
__attribute__((noinline)) void fn_0040f278(X86 *RECOMP_CTX c) {
    c->r[0] = 0x4u;  /* 0040f278 MOV EAX,0x4 */
    c->eip = 0x40f278u; recomp_jump(c, 0x40f27du); return;
}
__attribute__((noinline)) void fn_0040f27d(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f27d RET */
}
__attribute__((noinline)) void fn_0040f280(X86 *RECOMP_CTX c) {
    {   /* 0040f280 SUB ESP,0xc */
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
    {   /* 0040f283 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x24u));  /* 0040f284 MOV EBX,dword ptr [ESP + 0x24] */
    {   /* 0040f288 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 0040f289 MOV EBP,dword ptr [ESP + 0x1c] */
    {   /* 0040f28d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 0040f28e MOV ESI,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32(c->r[6]);  /* 0040f292 MOV EAX,dword ptr [ESI] */
    {   /* 0040f294 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 0040f295 MOV EDI,dword ptr [ESP + 0x34] */
    {   /* 0040f299 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0040f29b LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0040f29f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2a2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2a3 PUSH 0x200 */
        uint32_t v_ = 0x200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2a8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2aa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2ab PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2ac PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x0u));  /* 0040f2ad MOV dword ptr [ESP + 0x34],0x0 */
    {   /* 0040f2b5 CALL dword ptr [EAX + 0x5c] */
        uint32_t t_ = rd32((c->r[0] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x40f2b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f2b5u; recomp_jump(c, 0x40f2b8u); return;
}
__attribute__((noinline)) void fn_0040f2b8(X86 *RECOMP_CTX c) {
    {   /* 0040f2b8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40f2bau; recomp_jump(c, 0x40f2d6u); return; }  /* 0040f2ba JGE 0x40f2d6 */
    c->eip = 0x40f2bau; recomp_jump(c, 0x40f2bcu); return;
}
__attribute__((noinline)) void fn_0040f2bc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0040f2bc MOV EDX,dword ptr [ESI] */
    {   /* 0040f2be PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0040f2c0 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0040f2c4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2c5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2c7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2c8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2ca PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2cc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2cd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2ce PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2cf CALL dword ptr [EDX + 0x5c] */
        uint32_t t_ = rd32((c->r[2] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x40f2d2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f2cfu; recomp_jump(c, 0x40f2d2u); return;
}
__attribute__((noinline)) void fn_0040f2d2(X86 *RECOMP_CTX c) {
    {   /* 0040f2d2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40f2d4u; recomp_jump(c, 0x40f327u); return; }  /* 0040f2d4 JL 0x40f327 */
    c->eip = 0x40f2d4u; recomp_jump(c, 0x40f2d6u); return;
}
__attribute__((noinline)) void fn_0040f2d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0040f2d6 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32(c->r[0]);  /* 0040f2da MOV ECX,dword ptr [EAX] */
    {   /* 0040f2dc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2de PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0040f2e0 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0040f2e4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2e5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2e7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2e8 CALL dword ptr [ECX + 0x4c] */
        uint32_t t_ = rd32((c->r[1] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x40f2ebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f2e8u; recomp_jump(c, 0x40f2ebu); return;
}
__attribute__((noinline)) void fn_0040f2eb(X86 *RECOMP_CTX c) {
    {   /* 0040f2eb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40f2edu; recomp_jump(c, 0x40f327u); return; }  /* 0040f2ed JL 0x40f327 */
    c->eip = 0x40f2edu; recomp_jump(c, 0x40f2efu); return;
}
__attribute__((noinline)) void fn_0040f2ef(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 0040f2ef MOV ESI,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0040f2f3 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[6] = imul2_32_f(c, c->r[6], c->r[3]);  /* 0040f2f7 IMUL ESI,EBX */
    {   /* 0040f2fa TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f2fcu; recomp_jump(c, 0x40f31bu); return; }  /* 0040f2fc JBE 0x40f31b */
    c->eip = 0x40f2fcu; recomp_jump(c, 0x40f2feu); return;
}
__attribute__((noinline)) void fn_0040f2fe(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 0040f2fe MOV EBX,EDI */
    c->eip = 0x40f2feu; recomp_jump(c, 0x40f300u); return;
}
__attribute__((noinline)) void fn_0040f300(X86 *RECOMP_CTX c) {
L_0040f300: ;
    c->r[1] = c->r[6];  /* 0040f300 MOV ECX,ESI */
    c->r[5] = c->r[1];  /* 0040f302 MOV EBP,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0040f304 SHR ECX,0x2 */
    {   /* 0040f307 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[2];  /* 0040f309 MOV EDI,EDX */
    rep_stosd(c);  /* 0040f30b STOSD.REP */
    c->r[1] = c->r[5];  /* 0040f30d MOV ECX,EBP */
    {   /* 0040f30f AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 0040f312 STOSB.REP */
    {   /* 0040f314 ADD EDX,dword ptr [ESP + 0x14] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[4] + 0x14u));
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
    {   /* 0040f318 DEC EBX */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x0040f300u); }  /* 0040f319 JNE 0x40f300 */
    c->eip = 0x40f319u; recomp_jump(c, 0x40f31bu); return;
}
__attribute__((noinline)) void fn_0040f31b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0040f31b MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32(c->r[0]);  /* 0040f31f MOV ECX,dword ptr [EAX] */
    {   /* 0040f321 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f323 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f324 CALL dword ptr [ECX + 0x50] */
        uint32_t t_ = rd32((c->r[1] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f327u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f324u; recomp_jump(c, 0x40f327u); return;
}
__attribute__((noinline)) void fn_0040f327(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0040f327 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0040f32b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f32c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f32d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0040f32e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040f32f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f332 RET */
}
__attribute__((noinline)) void fn_0040f340(X86 *RECOMP_CTX c) {
    {   /* 0040f340 SUB ESP,0x60 */
        uint32_t a_ = c->r[4], b_ = 0x60u;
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
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x78u)));  /* 0040f343 FILD dword ptr [ESP + 0x78] */
    c->r[1] = rd32((c->r[4] + 0x68u));  /* 0040f347 MOV ECX,dword ptr [ESP + 0x68] */
    c->r[0] = rd32((c->r[4] + 0x64u));  /* 0040f34b MOV EAX,dword ptr [ESP + 0x64] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0040f34f MOV dword ptr [ESP + 0x1c],ECX */
    {   /* 0040f353 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0040f357 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f358 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f359 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f35a FADD float ptr [ESP + 0x74] */
        double v_ = (double)rdf32((c->r[4] + 0x74u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0040f35e MOV dword ptr [ESP + 0x1c],0x0 */
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0040f366 MOV EBX,dword ptr [ESP + 0x1c] */
    wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));  /* 0040f36a FST float ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0040f36e MOV dword ptr [ESP + 0x14],0x0 */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x80u)));  /* 0040f376 FILD dword ptr [ESP + 0x80] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0040f37d MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0040f381 MOV dword ptr [ESP + 0x3c],EAX */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0040f385 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 0040f38d FMUL float ptr [ESP + 0x78] */
        double v_ = (double)rdf32((c->r[4] + 0x78u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[5] = rd32((c->r[4] + 0x20u));  /* 0040f391 MOV EBP,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[3]));  /* 0040f395 MOV dword ptr [ESP + 0x4c],EBX */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[1]));  /* 0040f399 MOV dword ptr [ESP + 0x58],ECX */
    {   /* 0040f39d FADD float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0040f3a1 MOV dword ptr [ESP + 0xc],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0040f3a5 MOV dword ptr [ESP + 0x10],ECX */
    {   /* 0040f3a9 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x3f800000u));  /* 0040f3ad MOV dword ptr [ESP + 0x18],0x3f800000 */
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0040f3b5 MOV EDI,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0040f3b9 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 0040f3bd FSTP float ptr [ESP + 0x58] */
        wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0040f3c1 MOV EAX,dword ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[1]));  /* 0040f3c5 MOV dword ptr [ESP + 0x40],ECX */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x3f800000u));  /* 0040f3c9 MOV dword ptr [ESP + 0x4c],0x3f800000 */
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 0040f3d1 MOV ECX,dword ptr [ESP + 0x4c] */
    {   /* 0040f3d5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 0040f3d7 MOV dword ptr [ESP + 0x30],EDX */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[2]));  /* 0040f3db MOV dword ptr [ESP + 0x48],EDX */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[2]));  /* 0040f3df MOV dword ptr [ESP + 0x60],EDX */
    c->r[2] = rd32(c->r[6]);  /* 0040f3e3 MOV EDX,dword ptr [ESI] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[5]));  /* 0040f3e5 MOV dword ptr [ESP + 0x3c],EBP */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[5]));  /* 0040f3e9 MOV dword ptr [ESP + 0x6c],EBP */
    {   /* 0040f3ed PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0040f3ee MOV dword ptr [ESP + 0x38],EDI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[3]));  /* 0040f3f2 MOV dword ptr [ESP + 0x3c],EBX */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x3f800000u));  /* 0040f3f6 MOV dword ptr [ESP + 0x40],0x3f800000 */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[7]));  /* 0040f3fe MOV dword ptr [ESP + 0x50],EDI */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[5]));  /* 0040f402 MOV dword ptr [ESP + 0x58],EBP */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 0040f406 MOV dword ptr [ESP + 0x5c],EAX */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[7]));  /* 0040f40a MOV dword ptr [ESP + 0x68],EDI */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[1]));  /* 0040f40e MOV dword ptr [ESP + 0x6c],ECX */
    wr32((c->r[4] + 0x70u), (uint32_t)(0x3f800000u));  /* 0040f412 MOV dword ptr [ESP + 0x70],0x3f800000 */
    {   /* 0040f41a CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f420u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f41au; recomp_jump(c, 0x40f420u); return;
}
__attribute__((noinline)) void fn_0040f420(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0040f420 MOV EAX,dword ptr [ESI] */
    {   /* 0040f422 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f424 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f425 CALL dword ptr [EAX + 0x1ac] */
        uint32_t t_ = rd32((c->r[0] + 0x1acu));
        c->r[4] -= 4; wr32(c->r[4], 0x40f42bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f425u; recomp_jump(c, 0x40f42bu); return;
}
__attribute__((noinline)) void fn_0040f42b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0040f42b MOV ECX,dword ptr [ESI] */
    {   /* 0040f42d PUSH 0x104 */
        uint32_t v_ = 0x104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f432 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f433 CALL dword ptr [ECX + 0x164] */
        uint32_t t_ = rd32((c->r[1] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f439u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f433u; recomp_jump(c, 0x40f439u); return;
}
__attribute__((noinline)) void fn_0040f439(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0040f439 MOV EDX,dword ptr [ESI] */
    {   /* 0040f43b PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x10u);  /* 0040f43d LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0040f441 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f442 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f444 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f446 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f447 CALL dword ptr [EDX + 0x14c] */
        uint32_t t_ = rd32((c->r[2] + 0x14cu));
        c->r[4] -= 4; wr32(c->r[4], 0x40f44du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f447u; recomp_jump(c, 0x40f44du); return;
}
__attribute__((noinline)) void fn_0040f44d(X86 *RECOMP_CTX c) {
    {   /* 0040f44d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f44e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0040f44f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040f450 ADD ESP,0x60 */
        uint32_t a_ = c->r[4], b_ = 0x60u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f453 RET */
}
__attribute__((noinline)) void fn_0040f460(X86 *RECOMP_CTX c) {
    {   /* 0040f460 SUB ESP,0x18 */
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
    {   /* 0040f463 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f464 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x34u));  /* 0040f465 MOV EBP,dword ptr [ESP + 0x34] */
    {   /* 0040f469 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 0040f46a MOV ESI,dword ptr [ESP + 0x2c] */
    {   /* 0040f46e XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 0040f470 MOV EAX,ESI */
    {   /* 0040f472 DIV EBP */
        div32(c, (uint32_t)(c->r[5]), 0x40f472u);
        if (reob_fault) return;
    }
    c->r[3] = c->r[6];  /* 0040f474 MOV EBX,ESI */
    c->r[3] = imul2_32_f(c, c->r[3], rd32((c->r[4] + 0x34u)));  /* 0040f476 IMUL EBX,dword ptr [ESP + 0x34] */
    {   /* 0040f47b ADD EBX,0xf */
        uint32_t a_ = c->r[3], b_ = 0xfu;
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
    {   /* 0040f47e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f47f AND EBX,0xfffffff0 */
        uint32_t r_ = (c->r[3] & 0xfffffff0u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0040f482 MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = c->r[2];  /* 0040f486 MOV EAX,EDX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 0040f488 MOV dword ptr [ESP + 0x20],EDX */
    {   /* 0040f48c CALL 0x40f220 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f491u);
        recomp_call(c, 0x40f220u);
    }
    c->eip = 0x40f48cu; recomp_jump(c, 0x40f491u); return;
}
__attribute__((noinline)) void fn_0040f491(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 0040f491 MOV EDI,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0040f495 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0040f499 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 0040f49b MOV EAX,EDI */
    {   /* 0040f49d DIV EBP */
        div32(c, (uint32_t)(c->r[5]), 0x40f49du);
        if (reob_fault) return;
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0040f49f MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = c->r[2];  /* 0040f4a3 MOV EAX,EDX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 0040f4a5 MOV dword ptr [ESP + 0x24],EDX */
    {   /* 0040f4a9 CALL 0x40f220 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f4aeu);
        recomp_call(c, 0x40f220u);
    }
    c->eip = 0x40f4a9u; recomp_jump(c, 0x40f4aeu); return;
}
__attribute__((noinline)) void fn_0040f4ae(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0040f4ae MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0040f4b2 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + c->r[5] + 0xffffffffu);  /* 0040f4b4 LEA EAX,dword ptr [ESI + EBP*0x1 + -0x1] */
    {   /* 0040f4b8 DIV EBP */
        div32(c, (uint32_t)(c->r[5]), 0x40f4b8u);
        if (reob_fault) return;
    }
    {   /* 0040f4ba XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f4bc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0040f4be MOV ECX,EAX */
    c->r[0] = (c->r[7] + c->r[5] + 0xffffffffu);  /* 0040f4c0 LEA EAX,dword ptr [EDI + EBP*0x1 + -0x1] */
    {   /* 0040f4c4 DIV EBP */
        div32(c, (uint32_t)(c->r[5]), 0x40f4c4u);
        if (reob_fault) return;
    }
    c->r[1] = imul2_32_f(c, c->r[1], c->r[0]);  /* 0040f4c6 IMUL ECX,EAX */
    c->r[0] = (c->r[1] * 4u + 0x48u);  /* 0040f4c9 LEA EAX,dword ptr [ECX*0x4 + 0x48] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[1]));  /* 0040f4d0 MOV dword ptr [ESP + 0x40],ECX */
    {   /* 0040f4d4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 0040f4d5 MOV ECX,0xaae940 */
    {   /* 0040f4da CALL 0x401db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f4dfu);
        recomp_call(c, 0x401db0u);
    }
    c->eip = 0x40f4dau; recomp_jump(c, 0x40f4dfu); return;
}
__attribute__((noinline)) void fn_0040f4df(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0040f4df MOV ESI,EAX */
    {   /* 0040f4e1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f4e3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f4e5u; recomp_jump(c, 0x40f654u); return; }  /* 0040f4e5 JE 0x40f654 */
    c->eip = 0x40f4e5u; recomp_jump(c, 0x40f4ebu); return;
}
__attribute__((noinline)) void fn_0040f4eb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0040f4eb MOV EDX,dword ptr [ESP + 0x30] */
    c->r[1] = 0x12u;  /* 0040f4ef MOV ECX,0x12 */
    c->r[7] = c->r[6];  /* 0040f4f4 MOV EDI,ESI */
    rep_stosd(c);  /* 0040f4f6 STOSD.REP */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0040f4f8 MOV ECX,dword ptr [ESP + 0x3c] */
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 0040f4fc MOV EDI,dword ptr [ESP + 0x2c] */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[2]));  /* 0040f500 MOV dword ptr [ESI + 0xc],EDX */
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 0040f503 MOV EDX,dword ptr [ESP + 0x38] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 0040f507 MOV dword ptr [ESI + 0x8],EDX */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0040f50a MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[2]));  /* 0040f50e MOV dword ptr [ESI + 0x2c],EDX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0040f511 MOV EDX,dword ptr [ESP + 0x1c] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[1]));  /* 0040f515 MOV dword ptr [ESI + 0x20],ECX */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0040f518 MOV ECX,dword ptr [ESP + 0x34] */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[2]));  /* 0040f51c MOV dword ptr [ESI + 0x30],EDX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0040f51f MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[1]));  /* 0040f523 MOV dword ptr [ESI + 0x10],ECX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0040f526 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[2]));  /* 0040f52a MOV dword ptr [ESI + 0x34],EDX */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0040f52d MOV EDX,dword ptr [ESP + 0x24] */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[1]));  /* 0040f531 MOV dword ptr [ESI + 0x24],ECX */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0040f534 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0040f538 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x48u);  /* 0040f53a LEA EAX,dword ptr [ESI + 0x48] */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[2]));  /* 0040f53d MOV dword ptr [ESI + 0x38],EDX */
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 0040f540 MOV EDX,dword ptr [ESP + 0x40] */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[3]));  /* 0040f544 MOV dword ptr [ESI + 0x1c],EBX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 0040f547 MOV dword ptr [ESI + 0x40],EAX */
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0040f54a MOV dword ptr [ESI],EDI */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[1]));  /* 0040f54c MOV dword ptr [ESI + 0x28],ECX */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[5]));  /* 0040f54f MOV dword ptr [ESI + 0x3c],EBP */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0040f552 MOV dword ptr [ESI + 0x4],EDX */
    c->r[3] = c->r[0];  /* 0040f555 MOV EBX,EAX */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 0040f557 MOV dword ptr [ESP + 0x30],0x0 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f55fu; recomp_jump(c, 0x40f5cdu); return; }  /* 0040f55f JBE 0x40f5cd */
    c->eip = 0x40f55fu; recomp_jump(c, 0x40f561u); return;
}
__attribute__((noinline)) void fn_0040f561(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0040f561 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 0040f564 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f566 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f568u; recomp_jump(c, 0x40f597u); return; }  /* 0040f568 JBE 0x40f597 */
    c->eip = 0x40f568u; recomp_jump(c, 0x40f56au); return;
}
__attribute__((noinline)) void fn_0040f56a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0040f56a LEA EBX,dword ptr [EBX] */
    c->eip = 0x40f56au; recomp_jump(c, 0x40f570u); return;
}
__attribute__((noinline)) void fn_0040f570(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0040f570 MOV EAX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[6] + 0x1cu));  /* 0040f573 MOV ECX,dword ptr [ESI + 0x1c] */
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0040f576 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 0040f579 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f57a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0040f57b MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0040f57e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f57f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f580 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f581 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f582 CALL 0x40f280 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f587u);
        recomp_call(c, 0x40f280u);
    }
    c->eip = 0x40f582u; recomp_jump(c, 0x40f587u); return;
}
__attribute__((noinline)) void fn_0040f587(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(c->r[0]));  /* 0040f587 MOV dword ptr [EBX],EAX */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0040f589 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 0040f58c ADD ESP,0x18 */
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
    {   /* 0040f58f ADD EBX,0x4 */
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
    {   /* 0040f592 INC EBP */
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
    {   /* 0040f593 CMP EBP,EAX */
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
    if (c->eflags_cf) { c->eip = 0x40f595u; recomp_jump(c, 0x40f570u); return; }  /* 0040f595 JB 0x40f570 */
    c->eip = 0x40f595u; recomp_jump(c, 0x40f597u); return;
}
__attribute__((noinline)) void fn_0040f597(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 0040f597 MOV EAX,dword ptr [ESI + 0x2c] */
    {   /* 0040f59a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f59cu; recomp_jump(c, 0x40f5bdu); return; }  /* 0040f59c JE 0x40f5bd */
    c->eip = 0x40f59cu; recomp_jump(c, 0x40f59eu); return;
}
__attribute__((noinline)) void fn_0040f59e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0040f59e MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0040f5a1 MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0040f5a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0040f5a5 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0040f5a8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0040f5a9 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0040f5ac PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f5ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f5ae PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f5af PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f5b0 CALL 0x40f280 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f5b5u);
        recomp_call(c, 0x40f280u);
    }
    c->eip = 0x40f5b0u; recomp_jump(c, 0x40f5b5u); return;
}
__attribute__((noinline)) void fn_0040f5b5(X86 *RECOMP_CTX c) {
    {   /* 0040f5b5 ADD ESP,0x18 */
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
    wr32(c->r[3], (uint32_t)(c->r[0]));  /* 0040f5b8 MOV dword ptr [EBX],EAX */
    {   /* 0040f5ba ADD EBX,0x4 */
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
    c->eip = 0x40f5bau; recomp_jump(c, 0x40f5bdu); return;
}
__attribute__((noinline)) void fn_0040f5bd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0040f5bd MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 0040f5c1 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 0040f5c4 INC EAX */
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
    {   /* 0040f5c5 CMP EAX,ECX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0040f5c7 MOV dword ptr [ESP + 0x30],EAX */
    if (c->eflags_cf) { c->eip = 0x40f5cbu; recomp_jump(c, 0x40f561u); return; }  /* 0040f5cb JB 0x40f561 */
    c->eip = 0x40f5cbu; recomp_jump(c, 0x40f5cdu); return;
}
__attribute__((noinline)) void fn_0040f5cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0040f5cd MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0040f5d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f5d2u; recomp_jump(c, 0x40f62du); return; }  /* 0040f5d2 JE 0x40f62d */
    c->eip = 0x40f5d2u; recomp_jump(c, 0x40f5d4u); return;
}
__attribute__((noinline)) void fn_0040f5d4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0040f5d4 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 0040f5d7 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f5d9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f5dbu; recomp_jump(c, 0x40f60au); return; }  /* 0040f5db JBE 0x40f60a */
    c->eip = 0x40f5dbu; recomp_jump(c, 0x40f5ddu); return;
}
__attribute__((noinline)) void fn_0040f5dd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0040f5dd LEA ECX,dword ptr [ECX] */
    c->eip = 0x40f5ddu; recomp_jump(c, 0x40f5e0u); return;
}
__attribute__((noinline)) void fn_0040f5e0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 0040f5e0 MOV EDX,dword ptr [ESI + 0x30] */
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0040f5e3 MOV EAX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0040f5e6 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0040f5e9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[6] + 0x1cu));  /* 0040f5ea MOV EDX,dword ptr [ESI + 0x1c] */
    {   /* 0040f5ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0040f5ee MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0040f5f1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f5f2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f5f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f5f4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f5f5 CALL 0x40f280 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f5fau);
        recomp_call(c, 0x40f280u);
    }
    c->eip = 0x40f5f5u; recomp_jump(c, 0x40f5fau); return;
}
__attribute__((noinline)) void fn_0040f5fa(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(c->r[0]));  /* 0040f5fa MOV dword ptr [EBX],EAX */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0040f5fc MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 0040f5ff ADD ESP,0x18 */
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
    {   /* 0040f602 ADD EBX,0x4 */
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
    {   /* 0040f605 INC EBP */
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
    {   /* 0040f606 CMP EBP,EAX */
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
    if (c->eflags_cf) { c->eip = 0x40f608u; recomp_jump(c, 0x40f5e0u); return; }  /* 0040f608 JB 0x40f5e0 */
    c->eip = 0x40f608u; recomp_jump(c, 0x40f60au); return;
}
__attribute__((noinline)) void fn_0040f60a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 0040f60a MOV EAX,dword ptr [ESI + 0x2c] */
    {   /* 0040f60d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f60fu; recomp_jump(c, 0x40f62du); return; }  /* 0040f60f JE 0x40f62d */
    c->eip = 0x40f60fu; recomp_jump(c, 0x40f611u); return;
}
__attribute__((noinline)) void fn_0040f611(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0040f611 MOV ECX,dword ptr [ESI + 0x30] */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0040f614 MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0040f617 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0040f618 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0040f61b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0040f61c MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0040f61f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f620 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f621 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f622 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f623 CALL 0x40f280 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f628u);
        recomp_call(c, 0x40f280u);
    }
    c->eip = 0x40f623u; recomp_jump(c, 0x40f628u); return;
}
__attribute__((noinline)) void fn_0040f628(X86 *RECOMP_CTX c) {
    {   /* 0040f628 ADD ESP,0x18 */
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
    wr32(c->r[3], (uint32_t)(c->r[0]));  /* 0040f62b MOV dword ptr [EBX],EAX */
    c->eip = 0x40f62bu; recomp_jump(c, 0x40f62du); return;
}
__attribute__((noinline)) void fn_0040f62d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0040f62d MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 0040f630 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f632 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f634 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f636u; recomp_jump(c, 0x40f64fu); return; }  /* 0040f636 JBE 0x40f64f */
    c->eip = 0x40f636u; recomp_jump(c, 0x40f638u); return;
}
__attribute__((noinline)) void fn_0040f638(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 0040f638 MOV ECX,dword ptr [ESI + 0x40] */
    c->eip = 0x40f63bu; recomp_jump(c, 0x40f640u); return;  /* 0040f63b JMP 0x40f640 */
}
__attribute__((noinline)) void fn_0040f640(X86 *RECOMP_CTX c) {
    {   /* 0040f640 CMP dword ptr [ECX],EDI */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x40f642u; recomp_jump(c, 0x40f660u); return; }  /* 0040f642 JE 0x40f660 */
    c->eip = 0x40f642u; recomp_jump(c, 0x40f644u); return;
}
__attribute__((noinline)) void fn_0040f644(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x20u));  /* 0040f644 MOV EDX,dword ptr [ESI + 0x20] */
    {   /* 0040f647 INC EAX */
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
    {   /* 0040f648 ADD ECX,0x4 */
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
    {   /* 0040f64b CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x40f64du; recomp_jump(c, 0x40f640u); return; }  /* 0040f64d JB 0x40f640 */
    c->eip = 0x40f64du; recomp_jump(c, 0x40f64fu); return;
}
__attribute__((noinline)) void fn_0040f64f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[7]));  /* 0040f64f MOV dword ptr [ESI + 0x18],EDI */
    c->r[0] = c->r[6];  /* 0040f652 MOV EAX,ESI */
    c->eip = 0x40f652u; recomp_jump(c, 0x40f654u); return;
}
__attribute__((noinline)) void fn_0040f654(X86 *RECOMP_CTX c) {
    {   /* 0040f654 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f655 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f656 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0040f657 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040f658 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f65b RET */
}
__attribute__((noinline)) void fn_0040f660(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x40u));  /* 0040f660 MOV EDX,dword ptr [ESI + 0x40] */
    c->r[1] = rd32((c->r[2] + c->r[7] * 4u));  /* 0040f663 MOV ECX,dword ptr [EDX + EDI*0x4] */
    {   /* 0040f666 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[2] + c->r[7] * 4u);  /* 0040f668 LEA EAX,dword ptr [EDX + EDI*0x4] */
    if (c->eflags_zf) { c->eip = 0x40f66bu; recomp_jump(c, 0x40f67fu); return; }  /* 0040f66b JE 0x40f67f */
    c->eip = 0x40f66bu; recomp_jump(c, 0x40f66du); return;
}
__attribute__((noinline)) void fn_0040f66d(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0040f66d MOV EAX,ECX */
    c->r[1] = rd32(c->r[0]);  /* 0040f66f MOV ECX,dword ptr [EAX] */
    {   /* 0040f671 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f672 CALL dword ptr [ECX + 0x8] */
        uint32_t t_ = rd32((c->r[1] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f675u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f672u; recomp_jump(c, 0x40f675u); return;
}
__attribute__((noinline)) void fn_0040f675(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x40u));  /* 0040f675 MOV EDX,dword ptr [ESI + 0x40] */
    wr32((c->r[2] + c->r[7] * 4u), (uint32_t)(0x0u));  /* 0040f678 MOV dword ptr [EDX + EDI*0x4],0x0 */
    c->eip = 0x40f678u; recomp_jump(c, 0x40f67fu); return;
}
__attribute__((noinline)) void fn_0040f67f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x20u));  /* 0040f67f MOV EAX,dword ptr [ESI + 0x20] */
    {   /* 0040f682 INC EDI */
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
    {   /* 0040f683 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x40f685u; recomp_jump(c, 0x40f660u); return; }  /* 0040f685 JB 0x40f660 */
    c->eip = 0x40f685u; recomp_jump(c, 0x40f687u); return;
}
__attribute__((noinline)) void fn_0040f687(X86 *RECOMP_CTX c) {
    {   /* 0040f687 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 0040f688 MOV ECX,0xaae940 */
    {   /* 0040f68d CALL 0x401dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f692u);
        recomp_call(c, 0x401dd0u);
    }
    c->eip = 0x40f68du; recomp_jump(c, 0x40f692u); return;
}
__attribute__((noinline)) void fn_0040f692(X86 *RECOMP_CTX c) {
    {   /* 0040f692 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f693 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f694 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0040f695 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f697 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040f698 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f69b RET */
}
__attribute__((noinline)) void fn_0040f6a0(X86 *RECOMP_CTX c) {
    {   /* 0040f6a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0040f6a1 MOV ESI,dword ptr [ESP + 0x8] */
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 0040f6a5 MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 0040f6a8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f6aau; recomp_jump(c, 0x40f6e6u); return; }  /* 0040f6aa JE 0x40f6e6 */
    c->eip = 0x40f6aau; recomp_jump(c, 0x40f6acu); return;
}
__attribute__((noinline)) void fn_0040f6ac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x20u));  /* 0040f6ac MOV EAX,dword ptr [ESI + 0x20] */
    {   /* 0040f6af PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f6b0 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f6b2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f6b4u; recomp_jump(c, 0x40f6d3u); return; }  /* 0040f6b4 JBE 0x40f6d3 */
    c->eip = 0x40f6b4u; recomp_jump(c, 0x40f6b6u); return;
}
__attribute__((noinline)) void fn_0040f6b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 0040f6b6 MOV EAX,dword ptr [ESI + 0x40] */
    c->r[1] = rd32((c->r[0] + c->r[7] * 4u));  /* 0040f6b9 MOV ECX,dword ptr [EAX + EDI*0x4] */
    {   /* 0040f6bc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] + c->r[7] * 4u);  /* 0040f6be LEA EAX,dword ptr [EAX + EDI*0x4] */
    if (c->eflags_zf) { c->eip = 0x40f6c1u; recomp_jump(c, 0x40f6cbu); return; }  /* 0040f6c1 JE 0x40f6cb */
    c->eip = 0x40f6c1u; recomp_jump(c, 0x40f6c3u); return;
}
__attribute__((noinline)) void fn_0040f6c3(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0040f6c3 MOV EAX,ECX */
    c->r[1] = rd32(c->r[0]);  /* 0040f6c5 MOV ECX,dword ptr [EAX] */
    {   /* 0040f6c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f6c8 CALL dword ptr [ECX + 0x8] */
        uint32_t t_ = rd32((c->r[1] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f6cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f6c8u; recomp_jump(c, 0x40f6cbu); return;
}
__attribute__((noinline)) void fn_0040f6cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x20u));  /* 0040f6cb MOV EAX,dword ptr [ESI + 0x20] */
    {   /* 0040f6ce INC EDI */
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
    {   /* 0040f6cf CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x40f6d1u; recomp_jump(c, 0x40f6b6u); return; }  /* 0040f6d1 JB 0x40f6b6 */
    c->eip = 0x40f6d1u; recomp_jump(c, 0x40f6d3u); return;
}
__attribute__((noinline)) void fn_0040f6d3(X86 *RECOMP_CTX c) {
    {   /* 0040f6d3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 0040f6d4 MOV ECX,0xaae940 */
    wr32((c->r[6] + 0x40u), (uint32_t)(0x0u));  /* 0040f6d9 MOV dword ptr [ESI + 0x40],0x0 */
    {   /* 0040f6e0 CALL 0x401dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f6e5u);
        recomp_call(c, 0x401dd0u);
    }
    c->eip = 0x40f6e0u; recomp_jump(c, 0x40f6e5u); return;
}
__attribute__((noinline)) void fn_0040f6e5(X86 *RECOMP_CTX c) {
    {   /* 0040f6e5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x40f6e5u; recomp_jump(c, 0x40f6e6u); return;
}
__attribute__((noinline)) void fn_0040f6e6(X86 *RECOMP_CTX c) {
    {   /* 0040f6e6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f6e7 RET */
}
__attribute__((noinline)) void fn_0040f6f0(X86 *RECOMP_CTX c) {
    {   /* 0040f6f0 SUB ESP,0x8 */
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
    {   /* 0040f6f3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0040f6f4 MOV ESI,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0040f6f8 MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0040f6fb CMP EAX,dword ptr [ESI + 0x20] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[6] + 0x20u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x40f6feu; recomp_jump(c, 0x40f7cau); return; }  /* 0040f6fe JAE 0x40f7ca */
    c->eip = 0x40f6feu; recomp_jump(c, 0x40f704u); return;
}
__attribute__((noinline)) void fn_0040f704(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 0040f704 MOV ECX,dword ptr [ESI + 0x40] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 0040f707 MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->r[2] = rd32(c->r[0]);  /* 0040f70a MOV EDX,dword ptr [EAX] */
    {   /* 0040f70c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f70e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0040f710 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0040f714 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f715 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f717 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f718 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x40f71bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f718u; recomp_jump(c, 0x40f71bu); return;
}
__attribute__((noinline)) void fn_0040f71b(X86 *RECOMP_CTX c) {
    {   /* 0040f71b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40f71du; recomp_jump(c, 0x40f7cau); return; }  /* 0040f71d JL 0x40f7ca */
    c->eip = 0x40f71du; recomp_jump(c, 0x40f723u); return;
}
__attribute__((noinline)) void fn_0040f723(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0040f723 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0040f727 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f729u; recomp_jump(c, 0x40f731u); return; }  /* 0040f729 JE 0x40f731 */
    c->eip = 0x40f729u; recomp_jump(c, 0x40f72bu); return;
}
__attribute__((noinline)) void fn_0040f72b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0040f72b MOV EDX,dword ptr [ESP + 0x8] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0040f72f MOV dword ptr [EAX],EDX */
    c->eip = 0x40f72fu; recomp_jump(c, 0x40f731u); return;
}
__attribute__((noinline)) void fn_0040f731(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0040f731 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0040f735 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f737u; recomp_jump(c, 0x40f73fu); return; }  /* 0040f737 JE 0x40f73f */
    c->eip = 0x40f737u; recomp_jump(c, 0x40f739u); return;
}
__attribute__((noinline)) void fn_0040f739(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0040f739 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0040f73d MOV dword ptr [EAX],ECX */
    c->eip = 0x40f73du; recomp_jump(c, 0x40f73fu); return;
}
__attribute__((noinline)) void fn_0040f73f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0040f73f MOV ECX,dword ptr [ESI + 0x2c] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0040f742 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 0040f745 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f747 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0040f749 MOV ECX,dword ptr [ESI + 0x14] */
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0040f74c SETNE DL */
    {   /* 0040f74f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f750 ADD EDX,EAX */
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
    c->r[7] = c->r[2];  /* 0040f752 MOV EDI,EDX */
    {   /* 0040f754 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[1];  /* 0040f756 MOV EAX,ECX */
    {   /* 0040f758 DIV EDI */
        div32(c, (uint32_t)(c->r[7]), 0x40f758u);
        if (reob_fault) return;
    }
    c->r[2] = c->r[0];  /* 0040f75a MOV EDX,EAX */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[7]);  /* 0040f75c IMUL EDX,EDI */
    {   /* 0040f75f SUB ECX,EDX */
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
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0040f761 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 0040f765 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f767u; recomp_jump(c, 0x40f771u); return; }  /* 0040f767 JE 0x40f771 */
    c->eip = 0x40f767u; recomp_jump(c, 0x40f769u); return;
}
__attribute__((noinline)) void fn_0040f769(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0040f769 MOV EDI,dword ptr [ESI + 0x3c] */
    c->r[7] = imul2_32_f(c, c->r[7], c->r[1]);  /* 0040f76c IMUL EDI,ECX */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 0040f76f MOV dword ptr [EDX],EDI */
    c->eip = 0x40f76fu; recomp_jump(c, 0x40f771u); return;
}
__attribute__((noinline)) void fn_0040f771(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0040f771 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0040f775 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f777u; recomp_jump(c, 0x40f781u); return; }  /* 0040f777 JE 0x40f781 */
    c->eip = 0x40f777u; recomp_jump(c, 0x40f779u); return;
}
__attribute__((noinline)) void fn_0040f779(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0040f779 MOV EDI,dword ptr [ESI + 0x3c] */
    c->r[7] = imul2_32_f(c, c->r[7], c->r[0]);  /* 0040f77c IMUL EDI,EAX */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 0040f77f MOV dword ptr [EDX],EDI */
    c->eip = 0x40f77fu; recomp_jump(c, 0x40f781u); return;
}
__attribute__((noinline)) void fn_0040f781(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0040f781 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0040f785 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f787u; recomp_jump(c, 0x40f798u); return; }  /* 0040f787 JE 0x40f798 */
    c->eip = 0x40f787u; recomp_jump(c, 0x40f789u); return;
}
__attribute__((noinline)) void fn_0040f789(X86 *RECOMP_CTX c) {
    {   /* 0040f789 CMP ECX,dword ptr [ESI + 0x24] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[6] + 0x24u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x40f78cu; recomp_jump(c, 0x40f793u); return; }  /* 0040f78c JB 0x40f793 */
    c->eip = 0x40f78cu; recomp_jump(c, 0x40f78eu); return;
}
__attribute__((noinline)) void fn_0040f78e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0040f78e MOV ECX,dword ptr [ESI + 0x2c] */
    c->eip = 0x40f791u; recomp_jump(c, 0x40f796u); return;  /* 0040f791 JMP 0x40f796 */
}
__attribute__((noinline)) void fn_0040f793(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0040f793 MOV ECX,dword ptr [ESI + 0x3c] */
    c->eip = 0x40f793u; recomp_jump(c, 0x40f796u); return;
}
__attribute__((noinline)) void fn_0040f796(X86 *RECOMP_CTX c) {
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 0040f796 MOV dword ptr [EDX],ECX */
    c->eip = 0x40f796u; recomp_jump(c, 0x40f798u); return;
}
__attribute__((noinline)) void fn_0040f798(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0040f798 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0040f79c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f79e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x40f79fu; recomp_jump(c, 0x40f7bdu); return; }  /* 0040f79f JE 0x40f7bd */
    c->eip = 0x40f79fu; recomp_jump(c, 0x40f7a1u); return;
}
__attribute__((noinline)) void fn_0040f7a1(X86 *RECOMP_CTX c) {
    {   /* 0040f7a1 CMP EAX,dword ptr [ESI + 0x28] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[6] + 0x28u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x40f7a4u; recomp_jump(c, 0x40f7b8u); return; }  /* 0040f7a4 JB 0x40f7b8 */
    c->eip = 0x40f7a4u; recomp_jump(c, 0x40f7a6u); return;
}
__attribute__((noinline)) void fn_0040f7a6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0040f7a6 MOV EAX,dword ptr [ESI + 0x30] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0040f7a9 MOV dword ptr [ECX],EAX */
    {   /* 0040f7ab INC dword ptr [ESI + 0x14] */
        uint32_t ad_ = (c->r[6] + 0x14u);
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
    c->r[0] = 0x1u;  /* 0040f7ae MOV EAX,0x1 */
    {   /* 0040f7b3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f7b4 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f7b7 RET */
}
__attribute__((noinline)) void fn_0040f7b8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0040f7b8 MOV EAX,dword ptr [ESI + 0x3c] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0040f7bb MOV dword ptr [ECX],EAX */
    c->eip = 0x40f7bbu; recomp_jump(c, 0x40f7bdu); return;
}
__attribute__((noinline)) void fn_0040f7bd(X86 *RECOMP_CTX c) {
    {   /* 0040f7bd INC dword ptr [ESI + 0x14] */
        uint32_t ad_ = (c->r[6] + 0x14u);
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
    c->r[0] = 0x1u;  /* 0040f7c0 MOV EAX,0x1 */
    {   /* 0040f7c5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f7c6 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f7c9 RET */
}
__attribute__((noinline)) void fn_0040f7ca(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x14u), (uint32_t)(0x0u));  /* 0040f7ca MOV dword ptr [ESI + 0x14],0x0 */
    {   /* 0040f7d1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f7d3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f7d4 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f7d7 RET */
}
__attribute__((noinline)) void fn_0040f7e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0040f7e0 MOV EAX,dword ptr [ESI] */
    {   /* 0040f7e2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7e4 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7e6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7e7 CALL dword ptr [EAX + 0xe4] */
        uint32_t t_ = rd32((c->r[0] + 0xe4u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f7edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f7e7u; recomp_jump(c, 0x40f7edu); return;
}
__attribute__((noinline)) void fn_0040f7ed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0040f7ed MOV ECX,dword ptr [ESI] */
    {   /* 0040f7ef PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7f1 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7f3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7f5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7f6 CALL dword ptr [ECX + 0x10c] */
        uint32_t t_ = rd32((c->r[1] + 0x10cu));
        c->r[4] -= 4; wr32(c->r[4], 0x40f7fcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f7f6u; recomp_jump(c, 0x40f7fcu); return;
}
__attribute__((noinline)) void fn_0040f7fc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0040f7fc MOV EDX,dword ptr [ESI] */
    {   /* 0040f7fe PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f800 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f802 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f804 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f805 CALL dword ptr [EDX + 0x10c] */
        uint32_t t_ = rd32((c->r[2] + 0x10cu));
        c->r[4] -= 4; wr32(c->r[4], 0x40f80bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f805u; recomp_jump(c, 0x40f80bu); return;
}
__attribute__((noinline)) void fn_0040f80b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0040f80b MOV EAX,dword ptr [ESI] */
    {   /* 0040f80d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f80f PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f811 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f813 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f814 CALL dword ptr [EAX + 0x10c] */
        uint32_t t_ = rd32((c->r[0] + 0x10cu));
        c->r[4] -= 4; wr32(c->r[4], 0x40f81au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f814u; recomp_jump(c, 0x40f81au); return;
}
__attribute__((noinline)) void fn_0040f81a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0040f81a MOV ECX,dword ptr [ESI] */
    {   /* 0040f81c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f81e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f820 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f822 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f823 CALL dword ptr [ECX + 0x10c] */
        uint32_t t_ = rd32((c->r[1] + 0x10cu));
        c->r[4] -= 4; wr32(c->r[4], 0x40f829u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f823u; recomp_jump(c, 0x40f829u); return;
}
__attribute__((noinline)) void fn_0040f829(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0040f829 MOV EDX,dword ptr [ESI] */
    {   /* 0040f82b PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f82d PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f82f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f831 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f832 CALL dword ptr [EDX + 0x114] */
        uint32_t t_ = rd32((c->r[2] + 0x114u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f838u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f832u; recomp_jump(c, 0x40f838u); return;
}
__attribute__((noinline)) void fn_0040f838(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0040f838 MOV EAX,dword ptr [ESI] */
    {   /* 0040f83a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f83c PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f83e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f840 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f841 CALL dword ptr [EAX + 0x114] */
        uint32_t t_ = rd32((c->r[0] + 0x114u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f847u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f841u; recomp_jump(c, 0x40f847u); return;
}
__attribute__((noinline)) void fn_0040f847(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0040f847 MOV ECX,dword ptr [ESI] */
    {   /* 0040f849 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f84b PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f84d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f84f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f850 CALL dword ptr [ECX + 0x114] */
        uint32_t t_ = rd32((c->r[1] + 0x114u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f856u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f850u; recomp_jump(c, 0x40f856u); return;
}
__attribute__((noinline)) void fn_0040f856(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0040f856 MOV EDX,dword ptr [ESI] */
    {   /* 0040f858 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f85a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f85c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f85e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f85f CALL dword ptr [EDX + 0x114] */
        uint32_t t_ = rd32((c->r[2] + 0x114u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f865u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f85fu; recomp_jump(c, 0x40f865u); return;
}
__attribute__((noinline)) void fn_0040f865(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0040f865 MOV EAX,dword ptr [ESI] */
    {   /* 0040f867 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f869 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f86b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f86d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f86e CALL dword ptr [EAX + 0x114] */
        uint32_t t_ = rd32((c->r[0] + 0x114u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f874u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f86eu; recomp_jump(c, 0x40f874u); return;
}
__attribute__((noinline)) void fn_0040f874(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f874 RET */
}
__attribute__((noinline)) void fn_0040f880(X86 *RECOMP_CTX c) {
    {   /* 0040f880 SUB ESP,0xc */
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
    {   /* 0040f883 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f884 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f885 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f886 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0040f887 MOV EDI,dword ptr [ESP + 0x20] */
    c->r[6] = rd32(c->r[7]);  /* 0040f88b MOV ESI,dword ptr [EDI] */
    {   /* 0040f88d CALL 0x40f7e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f892u);
        recomp_call(c, 0x40f7e0u);
    }
    c->eip = 0x40f88du; recomp_jump(c, 0x40f892u); return;
}
__attribute__((noinline)) void fn_0040f892(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0040f892 MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32(c->r[0]);  /* 0040f894 MOV ECX,dword ptr [EAX] */
    {   /* 0040f896 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f898 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f89a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f89b CALL dword ptr [ECX + 0xe4] */
        uint32_t t_ = rd32((c->r[1] + 0xe4u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f8a1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f89bu; recomp_jump(c, 0x40f8a1u); return;
}
__attribute__((noinline)) void fn_0040f8a1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0040f8a1 MOV EAX,dword ptr [EDI] */
    c->r[2] = rd32(c->r[0]);  /* 0040f8a3 MOV EDX,dword ptr [EAX] */
    {   /* 0040f8a5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f8a7 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f8a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f8aa CALL dword ptr [EDX + 0xe4] */
        uint32_t t_ = rd32((c->r[2] + 0xe4u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f8b0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f8aau; recomp_jump(c, 0x40f8b0u); return;
}
__attribute__((noinline)) void fn_0040f8b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0040f8b0 MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32(c->r[0]);  /* 0040f8b2 MOV ECX,dword ptr [EAX] */
    {   /* 0040f8b4 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f8b6 PUSH 0xa8 */
        uint32_t v_ = 0xa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f8bb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f8bc CALL dword ptr [ECX + 0xe4] */
        uint32_t t_ = rd32((c->r[1] + 0xe4u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f8c2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f8bcu; recomp_jump(c, 0x40f8c2u); return;
}
__attribute__((noinline)) void fn_0040f8c2(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[7] + 0x3cu)));  /* 0040f8c2 FILD dword ptr [EDI + 0x3c] */
    c->r[2] = rd32((c->r[7] + 0x3cu));  /* 0040f8c5 MOV EDX,dword ptr [EDI + 0x3c] */
    {   /* 0040f8c8 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32((c->r[7] + 0x40u));  /* 0040f8ca MOV EBX,dword ptr [EDI + 0x40] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40f8cdu; recomp_jump(c, 0x40f8d5u); return; }  /* 0040f8cd JGE 0x40f8d5 */
    c->eip = 0x40f8cdu; recomp_jump(c, 0x40f8cfu); return;
}
__attribute__((noinline)) void fn_0040f8cf(X86 *RECOMP_CTX c) {
    {   /* 0040f8cf FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x40f8cfu; recomp_jump(c, 0x40f8d5u); return;
}
__attribute__((noinline)) void fn_0040f8d5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0040f8d5 FLD float ptr [ESP + 0x2c] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0040f8d9 MOV EAX,dword ptr [ESP + 0x28] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0040f8dd FMUL ST1 */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0040f8df MOV dword ptr [ESP + 0x28],EAX */
    c->r[0] = rd32((c->r[7] + 0x28u));  /* 0040f8e3 MOV EAX,dword ptr [EDI + 0x28] */
    {   /* 0040f8e6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f8e8 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0040f8ec MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0040f8f4 FMUL float ptr [ESP + 0x30] */
        double v_ = (double)rdf32((c->r[4] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0040f8f8 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f8fcu; recomp_jump(c, 0x40f9bdu); return; }  /* 0040f8fc JBE 0x40f9bd */
    c->eip = 0x40f8fcu; recomp_jump(c, 0x40f902u); return;
}
__attribute__((noinline)) void fn_0040f902(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x24u));  /* 0040f902 MOV EAX,dword ptr [EDI + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0040f905 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0040f909 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f90b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0040f90d MOV dword ptr [ESP + 0x20],ECX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f911u; recomp_jump(c, 0x40f95du); return; }  /* 0040f911 JBE 0x40f95d */
    c->eip = 0x40f911u; recomp_jump(c, 0x40f913u); return;
}
__attribute__((noinline)) void fn_0040f913(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0040f913 MOV ECX,dword ptr [EBX] */
    c->r[0] = rd32(c->r[7]);  /* 0040f915 MOV EAX,dword ptr [EDI] */
    c->r[2] = rd32(c->r[0]);  /* 0040f917 MOV EDX,dword ptr [EAX] */
    {   /* 0040f919 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f91a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f91c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f91d CALL dword ptr [EDX + 0x104] */
        uint32_t t_ = rd32((c->r[2] + 0x104u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f923u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f91du; recomp_jump(c, 0x40f923u); return;
}
__attribute__((noinline)) void fn_0040f923(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x3cu));  /* 0040f923 MOV EAX,dword ptr [EDI + 0x3c] */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0040f926 MOV EDX,dword ptr [ESP + 0x30] */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0040f92a MOV ECX,dword ptr [ESP + 0x28] */
    c->r[6] = rd32(c->r[7]);  /* 0040f92e MOV ESI,dword ptr [EDI] */
    {   /* 0040f930 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f931 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0040f932 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 0040f936 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0040f937 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0040f93b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f93c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f93d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f93e ADD EBX,0x4 */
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
    {   /* 0040f941 CALL 0x40f340 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f946u);
        recomp_call(c, 0x40f340u);
    }
    c->eip = 0x40f941u; recomp_jump(c, 0x40f946u); return;
}
__attribute__((noinline)) void fn_0040f946(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x2cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[7] + 0x24u));  /* 0040f94e MOV EAX,dword ptr [EDI + 0x24] */
    {   /* 0040f951 ADD ESP,0x18 */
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
    {   /* 0040f954 INC EBP */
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
    {   /* 0040f955 CMP EBP,EAX */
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
    {   /* 0040f957 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_cf) { c->eip = 0x40f95bu; recomp_jump(c, 0x40f913u); return; }  /* 0040f95b JB 0x40f913 */
    c->eip = 0x40f95bu; recomp_jump(c, 0x40f95du); return;
}
__attribute__((noinline)) void fn_0040f95d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x2cu));  /* 0040f95d MOV EAX,dword ptr [EDI + 0x2c] */
    {   /* 0040f960 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f962u; recomp_jump(c, 0x40f99du); return; }  /* 0040f962 JE 0x40f99d */
    c->eip = 0x40f962u; recomp_jump(c, 0x40f964u); return;
}
__attribute__((noinline)) void fn_0040f964(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0040f964 MOV EDX,dword ptr [EBX] */
    c->r[0] = rd32(c->r[7]);  /* 0040f966 MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32(c->r[0]);  /* 0040f968 MOV ECX,dword ptr [EAX] */
    {   /* 0040f96a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f96b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f96d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f96e CALL dword ptr [ECX + 0x104] */
        uint32_t t_ = rd32((c->r[1] + 0x104u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f974u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f96eu; recomp_jump(c, 0x40f974u); return;
}
__attribute__((noinline)) void fn_0040f974(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x3cu));  /* 0040f974 MOV EAX,dword ptr [EDI + 0x3c] */
    c->r[1] = rd32((c->r[7] + 0x2cu));  /* 0040f977 MOV ECX,dword ptr [EDI + 0x2c] */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0040f97a MOV EDX,dword ptr [ESP + 0x30] */
    c->r[6] = rd32(c->r[7]);  /* 0040f97e MOV ESI,dword ptr [EDI] */
    {   /* 0040f980 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0040f981 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0040f985 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0040f986 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0040f98a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0040f98b MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0040f98f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f990 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f991 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f992 ADD EBX,0x4 */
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
    {   /* 0040f995 CALL 0x40f340 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f99au);
        recomp_call(c, 0x40f340u);
    }
    c->eip = 0x40f995u; recomp_jump(c, 0x40f99au); return;
}
__attribute__((noinline)) void fn_0040f99a(X86 *RECOMP_CTX c) {
    {   /* 0040f99a ADD ESP,0x18 */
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
    c->eip = 0x40f99au; recomp_jump(c, 0x40f99du); return;
}
__attribute__((noinline)) void fn_0040f99d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0040f99d FLD float ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0040f9a1 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0040f9a5 FADD float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 0040f9a9 MOV ECX,dword ptr [EDI + 0x28] */
    {   /* 0040f9ac INC EAX */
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
    {   /* 0040f9ad CMP EAX,ECX */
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
    {   /* 0040f9af FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0040f9b3 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x40f9b7u; recomp_jump(c, 0x40f902u); return; }  /* 0040f9b7 JB 0x40f902 */
    c->eip = 0x40f9b7u; recomp_jump(c, 0x40f9bdu); return;
}
__attribute__((noinline)) void fn_0040f9bd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0040f9bd MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0040f9c0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f9c2u; recomp_jump(c, 0x40fa6au); return; }  /* 0040f9c2 JE 0x40fa6a */
    c->eip = 0x40f9c2u; recomp_jump(c, 0x40f9c8u); return;
}
__attribute__((noinline)) void fn_0040f9c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0040f9c8 MOV EAX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0040f9cc MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = rd32((c->r[7] + 0x24u));  /* 0040f9d0 MOV EAX,dword ptr [EDI + 0x24] */
    {   /* 0040f9d3 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f9d5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f9d7u; recomp_jump(c, 0x40fa2du); return; }  /* 0040f9d7 JBE 0x40fa2d */
    c->eip = 0x40f9d7u; recomp_jump(c, 0x40f9d9u); return;
}
__attribute__((noinline)) void fn_0040f9d9(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0040f9d9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x40f9d9u; recomp_jump(c, 0x40f9e0u); return;
}
__attribute__((noinline)) void fn_0040f9e0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0040f9e0 MOV EDX,dword ptr [EBX] */
    c->r[0] = rd32(c->r[7]);  /* 0040f9e2 MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32(c->r[0]);  /* 0040f9e4 MOV ECX,dword ptr [EAX] */
    {   /* 0040f9e6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f9e7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f9e9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f9ea CALL dword ptr [ECX + 0x104] */
        uint32_t t_ = rd32((c->r[1] + 0x104u));
        c->r[4] -= 4; wr32(c->r[4], 0x40f9f0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40f9eau; recomp_jump(c, 0x40f9f0u); return;
}
__attribute__((noinline)) void fn_0040f9f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0040f9f0 MOV EAX,dword ptr [EDI + 0x30] */
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0040f9f3 MOV ECX,dword ptr [EDI + 0x3c] */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0040f9f6 MOV EDX,dword ptr [ESP + 0x30] */
    c->r[6] = rd32(c->r[7]);  /* 0040f9fa MOV ESI,dword ptr [EDI] */
    {   /* 0040f9fc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0040f9fd MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0040fa01 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0040fa02 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0040fa06 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0040fa07 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0040fa0b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa0c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa0d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa0e ADD EBX,0x4 */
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
    {   /* 0040fa11 CALL 0x40f340 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fa16u);
        recomp_call(c, 0x40f340u);
    }
    c->eip = 0x40fa11u; recomp_jump(c, 0x40fa16u); return;
}
__attribute__((noinline)) void fn_0040fa16(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x2cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[7] + 0x24u));  /* 0040fa1e MOV EAX,dword ptr [EDI + 0x24] */
    {   /* 0040fa21 ADD ESP,0x18 */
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
    {   /* 0040fa24 INC EBP */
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
    {   /* 0040fa25 CMP EBP,EAX */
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
    {   /* 0040fa27 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_cf) { c->eip = 0x40fa2bu; recomp_jump(c, 0x40f9e0u); return; }  /* 0040fa2b JB 0x40f9e0 */
    c->eip = 0x40fa2bu; recomp_jump(c, 0x40fa2du); return;
}
__attribute__((noinline)) void fn_0040fa2d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x2cu));  /* 0040fa2d MOV EAX,dword ptr [EDI + 0x2c] */
    {   /* 0040fa30 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fa32u; recomp_jump(c, 0x40fa6au); return; }  /* 0040fa32 JE 0x40fa6a */
    c->eip = 0x40fa32u; recomp_jump(c, 0x40fa34u); return;
}
__attribute__((noinline)) void fn_0040fa34(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0040fa34 MOV EDX,dword ptr [EBX] */
    c->r[0] = rd32(c->r[7]);  /* 0040fa36 MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32(c->r[0]);  /* 0040fa38 MOV ECX,dword ptr [EAX] */
    {   /* 0040fa3a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa3b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa3e CALL dword ptr [ECX + 0x104] */
        uint32_t t_ = rd32((c->r[1] + 0x104u));
        c->r[4] -= 4; wr32(c->r[4], 0x40fa44u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fa3eu; recomp_jump(c, 0x40fa44u); return;
}
__attribute__((noinline)) void fn_0040fa44(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0040fa44 MOV EAX,dword ptr [EDI + 0x30] */
    c->r[1] = rd32((c->r[7] + 0x2cu));  /* 0040fa47 MOV ECX,dword ptr [EDI + 0x2c] */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0040fa4a MOV EDX,dword ptr [ESP + 0x30] */
    c->r[6] = rd32(c->r[7]);  /* 0040fa4e MOV ESI,dword ptr [EDI] */
    {   /* 0040fa50 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0040fa51 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0040fa55 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0040fa56 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0040fa5a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0040fa5b MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0040fa5f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa60 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa61 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa62 CALL 0x40f340 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fa67u);
        recomp_call(c, 0x40f340u);
    }
    c->eip = 0x40fa62u; recomp_jump(c, 0x40fa67u); return;
}
__attribute__((noinline)) void fn_0040fa67(X86 *RECOMP_CTX c) {
    {   /* 0040fa67 ADD ESP,0x18 */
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
    c->eip = 0x40fa67u; recomp_jump(c, 0x40fa6au); return;
}
__attribute__((noinline)) void fn_0040fa6a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0040fa6a MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32(c->r[0]);  /* 0040fa6c MOV ECX,dword ptr [EAX] */
    {   /* 0040fa6e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa70 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa72 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa73 CALL dword ptr [ECX + 0xe4] */
        uint32_t t_ = rd32((c->r[1] + 0xe4u));
        c->r[4] -= 4; wr32(c->r[4], 0x40fa79u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fa73u; recomp_jump(c, 0x40fa79u); return;
}
__attribute__((noinline)) void fn_0040fa79(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0040fa79 MOV EAX,dword ptr [EDI] */
    c->r[2] = rd32(c->r[0]);  /* 0040fa7b MOV EDX,dword ptr [EAX] */
    {   /* 0040fa7d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa7f PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa81 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa82 CALL dword ptr [EDX + 0xe4] */
        uint32_t t_ = rd32((c->r[2] + 0xe4u));
        c->r[4] -= 4; wr32(c->r[4], 0x40fa88u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fa82u; recomp_jump(c, 0x40fa88u); return;
}
__attribute__((noinline)) void fn_0040fa88(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0040fa88 MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32(c->r[0]);  /* 0040fa8a MOV ECX,dword ptr [EAX] */
    {   /* 0040fa8c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa8e PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa91 CALL dword ptr [ECX + 0xe4] */
        uint32_t t_ = rd32((c->r[1] + 0xe4u));
        c->r[4] -= 4; wr32(c->r[4], 0x40fa97u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fa91u; recomp_jump(c, 0x40fa97u); return;
}
__attribute__((noinline)) void fn_0040fa97(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 0040fa97 MOV EDI,dword ptr [EDI] */
    c->r[2] = rd32(c->r[7]);  /* 0040fa99 MOV EDX,dword ptr [EDI] */
    {   /* 0040fa9b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa9d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa9f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040faa0 CALL dword ptr [EDX + 0x104] */
        uint32_t t_ = rd32((c->r[2] + 0x104u));
        c->r[4] -= 4; wr32(c->r[4], 0x40faa6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40faa0u; recomp_jump(c, 0x40faa6u); return;
}
__attribute__((noinline)) void fn_0040faa6(X86 *RECOMP_CTX c) {
    {   /* 0040faa6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040faa7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040faa8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0040faa9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040faaa ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040faad RET */
}
__attribute__((noinline)) void fn_0040fab0(X86 *RECOMP_CTX c) {
    {   /* 0040fab0 SUB ESP,0x18 */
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
    {   /* 0040fab3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fab4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x24u));  /* 0040fab5 MOV EBP,dword ptr [ESP + 0x24] */
    {   /* 0040fab9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = 0x1u;  /* 0040faba MOV EBX,0x1 */
    {   /* 0040fabf CALL dword ptr [0x9eb340] */
        uint32_t t_ = rd32(0x9eb340u);
        c->r[4] -= 4; wr32(c->r[4], 0x40fac5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fabfu; recomp_jump(c, 0x40fac5u); return;
}
__attribute__((noinline)) void fn_0040fac5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x8u);  /* 0040fac5 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0040fac9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0040faca LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0040face PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0040facf LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0040fad3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 0040fad4 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0040fad8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 0040fad9 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0040fadd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x30u);  /* 0040fade LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 0040fae2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fae3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fae4 CALL 0x40f6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fae9u);
        recomp_call(c, 0x40f6f0u);
    }
    c->eip = 0x40fae4u; recomp_jump(c, 0x40fae9u); return;
}
__attribute__((noinline)) void fn_0040fae9(X86 *RECOMP_CTX c) {
    {   /* 0040fae9 ADD ESP,0x1c */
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
    {   /* 0040faec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40faeeu; recomp_jump(c, 0x40fb6du); return; }  /* 0040faee JE 0x40fb6d */
    c->eip = 0x40faeeu; recomp_jump(c, 0x40faf0u); return;
}
__attribute__((noinline)) void fn_0040faf0(X86 *RECOMP_CTX c) {
    {   /* 0040faf0 NEG EBP */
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
    {   /* 0040faf2 SBB EBP,EBP */
        uint32_t a_ = c->r[5], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040faf4 AND EBP,0x80000000 */
        uint32_t r_ = (c->r[5] & 0x80000000u) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fafa OR EBP,0x3 */
        uint32_t r_ = (c->r[5] | 0x3u) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[1];  /* 0040fafd LEA ECX,dword ptr [ECX] */
    c->eip = 0x40fafdu; recomp_jump(c, 0x40fb00u); return;
}
__attribute__((noinline)) void fn_0040fb00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0040fb00 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0040fb04 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0040fb08 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0040fb0c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0040fb0e MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0040fb12 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0040fb13 MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 0040fb16 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0040fb17 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0040fb1b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0040fb1c MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0040fb20 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb22 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb24 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb25 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb26 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb27 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb28 CALL dword ptr [0x9eb344] */
        uint32_t t_ = rd32(0x9eb344u);
        c->r[4] -= 4; wr32(c->r[4], 0x40fb2eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fb28u; recomp_jump(c, 0x40fb2eu); return;
}
__attribute__((noinline)) void fn_0040fb2e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0040fb2e MOV ECX,dword ptr [ESI + 0x14] */
    c->r[2] = rd32((c->r[6] + 0x40u));  /* 0040fb31 MOV EDX,dword ptr [ESI + 0x40] */
    c->r[3] = c->r[0];  /* 0040fb34 MOV EBX,EAX */
    c->r[0] = rd32((c->r[2] + c->r[1] * 4u + 0xfffffffcu));  /* 0040fb36 MOV EAX,dword ptr [EDX + ECX*0x4 + -0x4] */
    c->r[1] = rd32(c->r[0]);  /* 0040fb3a MOV ECX,dword ptr [EAX] */
    {   /* 0040fb3c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb3e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb3f CALL dword ptr [ECX + 0x50] */
        uint32_t t_ = rd32((c->r[1] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x40fb42u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fb3fu; recomp_jump(c, 0x40fb42u); return;
}
__attribute__((noinline)) void fn_0040fb42(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x8u);  /* 0040fb42 LEA EDX,dword ptr [ESP + 0x8] */
    {   /* 0040fb46 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x10u);  /* 0040fb47 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0040fb4b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0040fb4c LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0040fb50 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0040fb51 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0040fb55 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 0040fb56 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0040fb5a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0040fb5b LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0040fb5f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb61 CALL 0x40f6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fb66u);
        recomp_call(c, 0x40f6f0u);
    }
    c->eip = 0x40fb61u; recomp_jump(c, 0x40fb66u); return;
}
__attribute__((noinline)) void fn_0040fb66(X86 *RECOMP_CTX c) {
    {   /* 0040fb66 ADD ESP,0x1c */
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
    {   /* 0040fb69 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fb6bu; recomp_jump(c, 0x40fb00u); return; }  /* 0040fb6b JNE 0x40fb00 */
    c->eip = 0x40fb6bu; recomp_jump(c, 0x40fb6du); return;
}
__attribute__((noinline)) void fn_0040fb6d(X86 *RECOMP_CTX c) {
    {   /* 0040fb6d TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fb6f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0040fb70 SETNE AL */
    {   /* 0040fb73 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040fb74 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fb77 RET */
}
__attribute__((noinline)) void fn_0040fb80(X86 *RECOMP_CTX c) {
    {   /* 0040fb80 SUB ESP,0x130 */
        uint32_t a_ = c->r[4], b_ = 0x130u;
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
    c->r[0] = rd32(0xad3404u);  /* 0040fb86 MOV EAX,dword ptr [0xad3404] */
    {   /* 0040fb8b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb8c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0040fb8d MOV EBP,ECX */
    wr32((c->r[4] + 0x134u), (uint32_t)(c->r[0]));  /* 0040fb8f MOV dword ptr [ESP + 0x134],EAX */
    {   /* 0040fb96 CMP dword ptr [EBP],0x0 */
        uint32_t ad_ = c->r[5];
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
    {   /* 0040fb9a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb9b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x40fb9cu; recomp_jump(c, 0x40fbb2u); return; }  /* 0040fb9c JE 0x40fbb2 */
    c->eip = 0x40fb9cu; recomp_jump(c, 0x40fb9eu); return;
}
__attribute__((noinline)) void fn_0040fb9e(X86 *RECOMP_CTX c) {
    {   /* 0040fb9e PUSH 0x715 */
        uint32_t v_ = 0x715u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fba3 PUSH 0x9ed874 */
        uint32_t v_ = 0x9ed874u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fba8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fbaa CALL 0x818730 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fbafu);
        recomp_call(c, 0x818730u);
    }
    c->eip = 0x40fbaau; recomp_jump(c, 0x40fbafu); return;
}
__attribute__((noinline)) void fn_0040fbaf(X86 *RECOMP_CTX c) {
    {   /* 0040fbaf ADD ESP,0xc */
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
    c->eip = 0x40fbafu; recomp_jump(c, 0x40fbb2u); return;
}
__attribute__((noinline)) void fn_0040fbb2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0040fbb2 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0040fbb5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fbb7u; recomp_jump(c, 0x40fbcdu); return; }  /* 0040fbb7 JE 0x40fbcd */
    c->eip = 0x40fbb7u; recomp_jump(c, 0x40fbb9u); return;
}
__attribute__((noinline)) void fn_0040fbb9(X86 *RECOMP_CTX c) {
    {   /* 0040fbb9 PUSH 0x717 */
        uint32_t v_ = 0x717u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fbbe PUSH 0x9ed874 */
        uint32_t v_ = 0x9ed874u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fbc3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fbc5 CALL 0x818730 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fbcau);
        recomp_call(c, 0x818730u);
    }
    c->eip = 0x40fbc5u; recomp_jump(c, 0x40fbcau); return;
}
__attribute__((noinline)) void fn_0040fbca(X86 *RECOMP_CTX c) {
    {   /* 0040fbca ADD ESP,0xc */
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
    c->eip = 0x40fbcau; recomp_jump(c, 0x40fbcdu); return;
}
__attribute__((noinline)) void fn_0040fbcd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x9ed868u);  /* 0040fbcd MOV EAX,dword ptr [0x9ed868] */
    c->r[2] = rd32(0x9ed870u);  /* 0040fbd2 MOV EDX,dword ptr [0x9ed870] */
    c->r[1] = rd32(0x9ed86cu);  /* 0040fbd8 MOV ECX,dword ptr [0x9ed86c] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0040fbde MOV dword ptr [ESP + 0x38],EAX */
    c->r[0] = rd32((c->r[4] + 0x144u));  /* 0040fbe2 MOV EAX,dword ptr [ESP + 0x144] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[2]));  /* 0040fbe9 MOV dword ptr [ESP + 0x40],EDX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[1]));  /* 0040fbed MOV dword ptr [ESP + 0x3c],ECX */
    c->r[2] = c->r[0];  /* 0040fbf1 MOV EDX,EAX */
    c->eip = 0x40fbf1u; recomp_jump(c, 0x40fbf3u); return;
}
__attribute__((noinline)) void fn_0040fbf3(X86 *RECOMP_CTX c) {
L_0040fbf3: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0040fbf3 MOV CL,byte ptr [EAX] */
    {   /* 0040fbf5 INC EAX */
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
    {   /* 0040fbf6 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0040fbf3u); }  /* 0040fbf8 JNE 0x40fbf3 */
    c->eip = 0x40fbf8u; recomp_jump(c, 0x40fbfau); return;
}
__attribute__((noinline)) void fn_0040fbfa(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + 0x38u);  /* 0040fbfa LEA EDI,dword ptr [ESP + 0x38] */
    {   /* 0040fbfe SUB EAX,EDX */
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
    {   /* 0040fc00 DEC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40fc00u; recomp_jump(c, 0x40fc01u); return;
}
__attribute__((noinline)) void fn_0040fc01(X86 *RECOMP_CTX c) {
L_0040fc01: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x1u))) & 0xffu);  /* 0040fc01 MOV CL,byte ptr [EDI + 0x1] */
    {   /* 0040fc04 INC EDI */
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
    {   /* 0040fc05 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0040fc01u); }  /* 0040fc07 JNE 0x40fc01 */
    c->eip = 0x40fc07u; recomp_jump(c, 0x40fc09u); return;
}
__attribute__((noinline)) void fn_0040fc09(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x150u))) & 0xffu);  /* 0040fc09 MOV BL,byte ptr [ESP + 0x150] */
    c->r[1] = c->r[0];  /* 0040fc10 MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0040fc12 SHR ECX,0x2 */
    c->r[6] = c->r[2];  /* 0040fc15 MOV ESI,EDX */
    rep_movsd(c);  /* 0040fc17 MOVSD.REP */
    c->r[1] = c->r[0];  /* 0040fc19 MOV ECX,EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14cu))) & 0xffu);  /* 0040fc1b MOV AL,byte ptr [ESP + 0x14c] */
    {   /* 0040fc22 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0040fc25 MOVSB.REP */
    {   /* 0040fc27 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fc29 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fc2bu; recomp_jump(c, 0x40fc31u); return; }  /* 0040fc2b JNE 0x40fc31 */
    c->eip = 0x40fc2bu; recomp_jump(c, 0x40fc2du); return;
}
__attribute__((noinline)) void fn_0040fc2d(X86 *RECOMP_CTX c) {
    {   /* 0040fc2d TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fc2fu; recomp_jump(c, 0x40fc5du); return; }  /* 0040fc2f JE 0x40fc5d */
    c->eip = 0x40fc2fu; recomp_jump(c, 0x40fc31u); return;
}
__attribute__((noinline)) void fn_0040fc31(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 0040fc31 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0040fc35 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x3cu);  /* 0040fc36 LEA ECX,dword ptr [ESP + 0x3c] */
    {   /* 0040fc3a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fc3b CALL 0x961d22 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fc40u);
        recomp_call(c, 0x961d22u);
    }
    c->eip = 0x40fc3bu; recomp_jump(c, 0x40fc40u); return;
}
__attribute__((noinline)) void fn_0040fc40(X86 *RECOMP_CTX c) {
    {   /* 0040fc40 ADD ESP,0x8 */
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
    {   /* 0040fc43 CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x40fc46u; recomp_jump(c, 0x40fc5du); return; }  /* 0040fc46 JE 0x40fc5d */
    c->eip = 0x40fc46u; recomp_jump(c, 0x40fc48u); return;
}
__attribute__((noinline)) void fn_0040fc48(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0040fc48 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0040fc4c CMP EDX,dword ptr [0xad54b4] */
        uint32_t a_ = c->r[2], b_ = rd32(0xad54b4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40fc52u; recomp_jump(c, 0x40fc58u); return; }  /* 0040fc52 JLE 0x40fc58 */
    c->eip = 0x40fc52u; recomp_jump(c, 0x40fc54u); return;
}
__attribute__((noinline)) void fn_0040fc54(X86 *RECOMP_CTX c) {
    {   /* 0040fc54 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fc56u; recomp_jump(c, 0x40fc5du); return; }  /* 0040fc56 JE 0x40fc5d */
    c->eip = 0x40fc56u; recomp_jump(c, 0x40fc58u); return;
}
__attribute__((noinline)) void fn_0040fc58(X86 *RECOMP_CTX c) {
    c->r[6] = 0x2000u;  /* 0040fc58 MOV ESI,0x2000 */
    c->eip = 0x40fc58u; recomp_jump(c, 0x40fc5du); return;
}
__attribute__((noinline)) void fn_0040fc5d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 0040fc5d MOV EAX,dword ptr [0xad51a8] */
    {   /* 0040fc62 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 0040fc64 MOV byte ptr [ESP + 0x13],0x0 */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0040fc69 MOV BL,0x1 */
    if (c->eflags_zf) { c->eip = 0x40fc6bu; recomp_jump(c, 0x40fc93u); return; }  /* 0040fc6b JE 0x40fc93 */
    c->eip = 0x40fc6bu; recomp_jump(c, 0x40fc6du); return;
}
__attribute__((noinline)) void fn_0040fc6d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x10u));  /* 0040fc6d MOV EDI,dword ptr [EAX + 0x10] */
    {   /* 0040fc70 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x40fc76u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fc70u; recomp_jump(c, 0x40fc76u); return;
}
__attribute__((noinline)) void fn_0040fc76(X86 *RECOMP_CTX c) {
    {   /* 0040fc76 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x40fc78u; recomp_jump(c, 0x40fc93u); return; }  /* 0040fc78 JE 0x40fc93 */
    c->eip = 0x40fc78u; recomp_jump(c, 0x40fc7au); return;
}
__attribute__((noinline)) void fn_0040fc7a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 0040fc7a MOV EAX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[0] + 0x14u));  /* 0040fc7f MOV ECX,dword ptr [EAX + 0x14] */
    {   /* 0040fc82 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x17u), (uint8_t)((uint8_t)c->r[3]));  /* 0040fc83 MOV byte ptr [ESP + 0x17],BL */
    {   /* 0040fc87 CALL dword ptr [0x9eb0ec] */
        uint32_t t_ = rd32(0x9eb0ecu);
        c->r[4] -= 4; wr32(c->r[4], 0x40fc8du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fc87u; recomp_jump(c, 0x40fc8du); return;
}
__attribute__((noinline)) void fn_0040fc8d(X86 *RECOMP_CTX c) {
    {   /* 0040fc8d OR ESI,0x8000000 */
        uint32_t r_ = (c->r[6] | 0x8000000u) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40fc8du; recomp_jump(c, 0x40fc93u); return;
}
__attribute__((noinline)) void fn_0040fc93(X86 *RECOMP_CTX c) {
    {   /* 0040fc93 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x3cu);  /* 0040fc94 LEA EDX,dword ptr [ESP + 0x3c] */
    {   /* 0040fc98 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fc99 CALL dword ptr [0x9eb33c] */
        uint32_t t_ = rd32(0x9eb33cu);
        c->r[4] -= 4; wr32(c->r[4], 0x40fc9fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fc99u; recomp_jump(c, 0x40fc9fu); return;
}
__attribute__((noinline)) void fn_0040fc9f(X86 *RECOMP_CTX c) {
    {   /* 0040fc9f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[5], (uint32_t)(c->r[0]));  /* 0040fca1 MOV dword ptr [EBP],EAX */
    if (!c->eflags_zf) { c->eip = 0x40fca4u; recomp_jump(c, 0x40fccfu); return; }  /* 0040fca4 JNE 0x40fccf */
    c->eip = 0x40fca4u; recomp_jump(c, 0x40fca6u); return;
}
__attribute__((noinline)) void fn_0040fca6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x148u))) & 0xffu);  /* 0040fca6 MOV AL,byte ptr [ESP + 0x148] */
    {   /* 0040fcad TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fcafu; recomp_jump(c, 0x40fcc6u); return; }  /* 0040fcaf JNE 0x40fcc6 */
    c->eip = 0x40fcafu; recomp_jump(c, 0x40fcb1u); return;
}
__attribute__((noinline)) void fn_0040fcb1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x144u));  /* 0040fcb1 MOV EAX,dword ptr [ESP + 0x144] */
    {   /* 0040fcb8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fcb9 PUSH 0x9ed848 */
        uint32_t v_ = 0x9ed848u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fcbe CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fcc3u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x40fcbeu; recomp_jump(c, 0x40fcc3u); return;
}
__attribute__((noinline)) void fn_0040fcc3(X86 *RECOMP_CTX c) {
    {   /* 0040fcc3 ADD ESP,0x8 */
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
    c->eip = 0x40fcc3u; recomp_jump(c, 0x40fcc6u); return;
}
__attribute__((noinline)) void fn_0040fcc6(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x20u), (uint32_t)(0x0u));  /* 0040fcc6 MOV dword ptr [EBP + 0x20],0x0 */
    {   /* 0040fccd XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40fccdu; recomp_jump(c, 0x40fccfu); return;
}
__attribute__((noinline)) void fn_0040fccf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0040fccf MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0040fcd3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fcd5u; recomp_jump(c, 0x40fce7u); return; }  /* 0040fcd5 JE 0x40fce7 */
    c->eip = 0x40fcd5u; recomp_jump(c, 0x40fcd7u); return;
}
__attribute__((noinline)) void fn_0040fcd7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51a8u);  /* 0040fcd7 MOV ECX,dword ptr [0xad51a8] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 0040fcdd MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 0040fce0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fce1 CALL dword ptr [0x9eb0e8] */
        uint32_t t_ = rd32(0x9eb0e8u);
        c->r[4] -= 4; wr32(c->r[4], 0x40fce7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fce1u; recomp_jump(c, 0x40fce7u); return;
}
__attribute__((noinline)) void fn_0040fce7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x13cu));  /* 0040fce7 MOV ECX,dword ptr [ESP + 0x13c] */
    {   /* 0040fcee POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040fcef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040fcf0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0040fcf1 MOV AL,BL */
    {   /* 0040fcf3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040fcf4 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x40fcf9u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x40fcf4u; recomp_jump(c, 0x40fcf9u); return;
}
__attribute__((noinline)) void fn_0040fcf9(X86 *RECOMP_CTX c) {
    {   /* 0040fcf9 ADD ESP,0x130 */
        uint32_t a_ = c->r[4], b_ = 0x130u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0040fcff RET 0x10 */
}
__attribute__((noinline)) void fn_0040fd10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 0040fd10 MOV EAX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0040fd15 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0040fd18 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fd1au; recomp_jump(c, 0x40fd34u); return; }  /* 0040fd1a JE 0x40fd34 */
    c->eip = 0x40fd1au; recomp_jump(c, 0x40fd1cu); return;
}
__attribute__((noinline)) void fn_0040fd1c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae6484u)) & 0xffu);  /* 0040fd1c MOV AL,byte ptr [0xae6484] */
    {   /* 0040fd21 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fd23u; recomp_jump(c, 0x40fd34u); return; }  /* 0040fd23 JE 0x40fd34 */
    c->eip = 0x40fd23u; recomp_jump(c, 0x40fd25u); return;
}
__attribute__((noinline)) void fn_0040fd25(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0x9eb330u);  /* 0040fd25 MOV ECX,dword ptr [0x9eb330] */
    {   /* 0040fd2b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fd2d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fd2e CALL dword ptr [0x9eb334] */
        uint32_t t_ = rd32(0x9eb334u);
        c->r[4] -= 4; wr32(c->r[4], 0x40fd34u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fd2eu; recomp_jump(c, 0x40fd34u); return;
}
__attribute__((noinline)) void fn_0040fd34(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fd34 RET */
}
__attribute__((noinline)) void fn_0040fd50(X86 *RECOMP_CTX c) {
    {   /* 0040fd50 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xad5448u);  /* 0040fd51 MOV EAX,dword ptr [0xad5448] */
    {   /* 0040fd56 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fd58u; recomp_jump(c, 0x40fd5eu); return; }  /* 0040fd58 JNE 0x40fd5e */
    c->eip = 0x40fd58u; recomp_jump(c, 0x40fd5au); return;
}
__attribute__((noinline)) void fn_0040fd5a(X86 *RECOMP_CTX c) {
    {   /* 0040fd5a XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fd5c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fd5d RET */
}
__attribute__((noinline)) void fn_0040fd5e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[4];  /* 0040fd5e LEA ECX,dword ptr [ESP] */
    {   /* 0040fd61 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fd62 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fd63 CALL dword ptr [0x9eb0f0] */
        uint32_t t_ = rd32(0x9eb0f0u);
        c->r[4] -= 4; wr32(c->r[4], 0x40fd69u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fd63u; recomp_jump(c, 0x40fd69u); return;
}
__attribute__((noinline)) void fn_0040fd69(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[4]);  /* 0040fd69 MOV ECX,dword ptr [ESP] */
    {   /* 0040fd6c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fd6e CMP ECX,0x103 */
        uint32_t a_ = c->r[1], b_ = 0x103u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0040fd74 SETE AL */
    {   /* 0040fd77 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fd78 RET */
}
__attribute__((noinline)) void fn_0040fd80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad5448u);  /* 0040fd80 MOV EAX,dword ptr [0xad5448] */
    {   /* 0040fd85 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fd87u; recomp_jump(c, 0x40fdaau); return; }  /* 0040fd87 JE 0x40fdaa */
    c->eip = 0x40fd87u; recomp_jump(c, 0x40fd89u); return;
}
__attribute__((noinline)) void fn_0040fd89(X86 *RECOMP_CTX c) {
    {   /* 0040fd89 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fd8b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(0xad5444u, (uint8_t)(0x1u));  /* 0040fd8c MOV byte ptr [0xad5444],0x1 */
    {   /* 0040fd93 CALL dword ptr [0x9eb0b8] */
        uint32_t t_ = rd32(0x9eb0b8u);
        c->r[4] -= 4; wr32(c->r[4], 0x40fd99u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fd93u; recomp_jump(c, 0x40fd99u); return;
}
__attribute__((noinline)) void fn_0040fd99(X86 *RECOMP_CTX c) {
    wr32(0xad5448u, (uint32_t)(0x0u));  /* 0040fd99 MOV dword ptr [0xad5448],0x0 */
    wr8(0xad5444u, (uint8_t)(0x0u));  /* 0040fda3 MOV byte ptr [0xad5444],0x0 */
    c->eip = 0x40fda3u; recomp_jump(c, 0x40fdaau); return;
}
__attribute__((noinline)) void fn_0040fdaa(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fdaa RET */
}
__attribute__((noinline)) void fn_0040fdb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad543cu);  /* 0040fdb0 MOV EAX,dword ptr [0xad543c] */
    {   /* 0040fdb5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fdb7u; recomp_jump(c, 0x40fdf5u); return; }  /* 0040fdb7 JE 0x40fdf5 */
    c->eip = 0x40fdb7u; recomp_jump(c, 0x40fdb9u); return;
}
__attribute__((noinline)) void fn_0040fdb9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad5440u);  /* 0040fdb9 MOV EAX,dword ptr [0xad5440] */
    {   /* 0040fdbe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fdc0u; recomp_jump(c, 0x40fdcfu); return; }  /* 0040fdc0 JE 0x40fdcf */
    c->eip = 0x40fdc0u; recomp_jump(c, 0x40fdc2u); return;
}
__attribute__((noinline)) void fn_0040fdc2(X86 *RECOMP_CTX c) {
    {   /* 0040fdc2 PUSH 0x9ed8a8 */
        uint32_t v_ = 0x9ed8a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fdc7 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fdccu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x40fdc7u; recomp_jump(c, 0x40fdccu); return;
}
__attribute__((noinline)) void fn_0040fdcc(X86 *RECOMP_CTX c) {
    {   /* 0040fdcc ADD ESP,0x4 */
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
    c->eip = 0x40fdccu; recomp_jump(c, 0x40fdcfu); return;
}
__attribute__((noinline)) void fn_0040fdcf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad543cu);  /* 0040fdcf MOV EAX,dword ptr [0xad543c] */
    c->r[1] = rd32(c->r[0]);  /* 0040fdd4 MOV ECX,dword ptr [EAX] */
    {   /* 0040fdd6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fdd8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fdd9 CALL dword ptr [0x9eb338] */
        uint32_t t_ = rd32(0x9eb338u);
        c->r[4] -= 4; wr32(c->r[4], 0x40fddfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fdd9u; recomp_jump(c, 0x40fddfu); return;
}
__attribute__((noinline)) void fn_0040fddf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad543cu);  /* 0040fddf MOV EDX,dword ptr [0xad543c] */
    wr32(0xad5440u, (uint32_t)(c->r[2]));  /* 0040fde5 MOV dword ptr [0xad5440],EDX */
    wr32(0xad543cu, (uint32_t)(0x0u));  /* 0040fdeb MOV dword ptr [0xad543c],0x0 */
    c->eip = 0x40fdebu; recomp_jump(c, 0x40fdf5u); return;
}
__attribute__((noinline)) void fn_0040fdf5(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fdf5 RET */
}
__attribute__((noinline)) void fn_0040fe00(X86 *RECOMP_CTX c) {
    {   /* 0040fe00 SUB ESP,0x1c */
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
    {   /* 0040fe03 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0x9eb264u);  /* 0040fe04 MOV ESI,dword ptr [0x9eb264] */
    {   /* 0040fe0a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fe0c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fe0e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fe10 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0040fe12 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0040fe16 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fe17 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x40fe19u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fe17u; recomp_jump(c, 0x40fe19u); return;
}
__attribute__((noinline)) void fn_0040fe19(X86 *RECOMP_CTX c) {
    {   /* 0040fe19 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fe1bu; recomp_jump(c, 0x40fe53u); return; }  /* 0040fe1b JE 0x40fe53 */
    c->eip = 0x40fe1bu; recomp_jump(c, 0x40fe1du); return;
}
__attribute__((noinline)) void fn_0040fe1d(X86 *RECOMP_CTX c) {
    {   /* 0040fe1d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0x9eb25cu);  /* 0040fe1e MOV EBX,dword ptr [0x9eb25c] */
    {   /* 0040fe24 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0x9eb260u);  /* 0040fe25 MOV EDI,dword ptr [0x9eb260] */
    c->eip = 0x40fe2bu; recomp_jump(c, 0x40fe30u); return;  /* 0040fe2b JMP 0x40fe30 */
}
__attribute__((noinline)) void fn_0040fe30(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 0040fe30 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0040fe34 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fe35 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x40fe37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fe35u; recomp_jump(c, 0x40fe37u); return;
}
__attribute__((noinline)) void fn_0040fe37(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xcu);  /* 0040fe37 LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0040fe3b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fe3c CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x40fe3eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fe3cu; recomp_jump(c, 0x40fe3eu); return;
}
__attribute__((noinline)) void fn_0040fe3e(X86 *RECOMP_CTX c) {
    {   /* 0040fe3e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fe40 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fe42 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fe44 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0040fe46 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0040fe4a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fe4b CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x40fe4du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fe4bu; recomp_jump(c, 0x40fe4du); return;
}
__attribute__((noinline)) void fn_0040fe4d(X86 *RECOMP_CTX c) {
    {   /* 0040fe4d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fe4fu; recomp_jump(c, 0x40fe30u); return; }  /* 0040fe4f JNE 0x40fe30 */
    c->eip = 0x40fe4fu; recomp_jump(c, 0x40fe51u); return;
}
__attribute__((noinline)) void fn_0040fe51(X86 *RECOMP_CTX c) {
    {   /* 0040fe51 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040fe52 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x40fe52u; recomp_jump(c, 0x40fe53u); return;
}
__attribute__((noinline)) void fn_0040fe53(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0040fe53 MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32((c->r[1] + 0x280u));  /* 0040fe59 MOV EAX,dword ptr [ECX + 0x280] */
    c->r[2] = rd32(c->r[0]);  /* 0040fe5f MOV EDX,dword ptr [EAX] */
    {   /* 0040fe61 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fe62 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x40fe65u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40fe62u; recomp_jump(c, 0x40fe65u); return;
}
__attribute__((noinline)) void fn_0040fe65(X86 *RECOMP_CTX c) {
    {   /* 0040fe65 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40fe67u; recomp_jump(c, 0x40ff06u); return; }  /* 0040fe67 JL 0x40ff06 */
    c->eip = 0x40fe67u; recomp_jump(c, 0x40fe6du); return;
}
__attribute__((noinline)) void fn_0040fe6d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad5445u)) & 0xffu);  /* 0040fe6d MOV AL,byte ptr [0xad5445] */
    {   /* 0040fe72 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fe74u; recomp_jump(c, 0x40ff06u); return; }  /* 0040fe74 JNE 0x40ff06 */
    c->eip = 0x40fe74u; recomp_jump(c, 0x40fe7au); return;
}
__attribute__((noinline)) void fn_0040fe7a(X86 *RECOMP_CTX c) {
    {   /* 0040fe7a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fe7c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fe7e CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fe83u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x40fe7eu; recomp_jump(c, 0x40fe83u); return;
}
__attribute__((noinline)) void fn_0040fe83(X86 *RECOMP_CTX c) {
    {   /* 0040fe83 ADD ESP,0x8 */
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
    {   /* 0040fe86 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fe88u; recomp_jump(c, 0x40feaau); return; }  /* 0040fe88 JE 0x40feaa */
    c->eip = 0x40fe88u; recomp_jump(c, 0x40fe8au); return;
}
__attribute__((noinline)) void fn_0040fe8a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad543cu);  /* 0040fe8a MOV EAX,dword ptr [0xad543c] */
    {   /* 0040fe8f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fe91u; recomp_jump(c, 0x40feaau); return; }  /* 0040fe91 JE 0x40feaa */
    c->eip = 0x40fe91u; recomp_jump(c, 0x40fe93u); return;
}
__attribute__((noinline)) void fn_0040fe93(X86 *RECOMP_CTX c) {
    {   /* 0040fe93 CMP dword ptr [EAX + 0x20],0x2 */
        uint32_t ad_ = (c->r[0] + 0x20u);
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
    if (c->eflags_zf) { c->eip = 0x40fe97u; recomp_jump(c, 0x40feaau); return; }  /* 0040fe97 JE 0x40feaa */
    c->eip = 0x40fe97u; recomp_jump(c, 0x40fe99u); return;
}
__attribute__((noinline)) void fn_0040fe99(X86 *RECOMP_CTX c) {
    {   /* 0040fe99 PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fe9e CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fea3u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x40fe9eu; recomp_jump(c, 0x40fea3u); return;
}
__attribute__((noinline)) void fn_0040fea3(X86 *RECOMP_CTX c) {
    {   /* 0040fea3 ADD ESP,0x4 */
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
    {   /* 0040fea6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fea8u; recomp_jump(c, 0x40ff06u); return; }  /* 0040fea8 JNE 0x40ff06 */
    c->eip = 0x40fea8u; recomp_jump(c, 0x40feaau); return;
}
__attribute__((noinline)) void fn_0040feaa(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x24u))) & 0xffu);  /* 0040feaa MOV AL,byte ptr [ESP + 0x24] */
    {   /* 0040feae TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40feb0u; recomp_jump(c, 0x40febbu); return; }  /* 0040feb0 JNE 0x40febb */
    c->eip = 0x40feb0u; recomp_jump(c, 0x40feb2u); return;
}
__attribute__((noinline)) void fn_0040feb2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad5444u)) & 0xffu);  /* 0040feb2 MOV AL,byte ptr [0xad5444] */
    {   /* 0040feb7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40feb9u; recomp_jump(c, 0x40fee8u); return; }  /* 0040feb9 JE 0x40fee8 */
    c->eip = 0x40feb9u; recomp_jump(c, 0x40febbu); return;
}
__attribute__((noinline)) void fn_0040febb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 0040febb MOV EAX,dword ptr [0xad51a8] */
    c->r[6] = rd32((c->r[0] + 0x1cu));  /* 0040fec0 MOV ESI,dword ptr [EAX + 0x1c] */
    c->r[1] = c->r[6];  /* 0040fec3 MOV ECX,ESI */
    {   /* 0040fec5 CALL 0x403950 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fecau);
        recomp_call(c, 0x403950u);
    }
    c->eip = 0x40fec5u; recomp_jump(c, 0x40fecau); return;
}
__attribute__((noinline)) void fn_0040feca(X86 *RECOMP_CTX c) {
    {   /* 0040feca PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fecc PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0040fece MOV ECX,ESI */
    {   /* 0040fed0 CALL 0x4034d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fed5u);
        recomp_call(c, 0x4034d0u);
    }
    c->eip = 0x40fed0u; recomp_jump(c, 0x40fed5u); return;
}
__attribute__((noinline)) void fn_0040fed5(X86 *RECOMP_CTX c) {
    {   /* 0040fed5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fed7u; recomp_jump(c, 0x40feefu); return; }  /* 0040fed7 JNE 0x40feef */
    c->eip = 0x40fed7u; recomp_jump(c, 0x40fed9u); return;
}
__attribute__((noinline)) void fn_0040fed9(X86 *RECOMP_CTX c) {
    {   /* 0040fed9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fedb PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0040fedd MOV ECX,ESI */
    {   /* 0040fedf CALL 0x4034d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fee4u);
        recomp_call(c, 0x4034d0u);
    }
    c->eip = 0x40fedfu; recomp_jump(c, 0x40fee4u); return;
}
__attribute__((noinline)) void fn_0040fee4(X86 *RECOMP_CTX c) {
    {   /* 0040fee4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fee6u; recomp_jump(c, 0x40feefu); return; }  /* 0040fee6 JNE 0x40feef */
    c->eip = 0x40fee6u; recomp_jump(c, 0x40fee8u); return;
}
__attribute__((noinline)) void fn_0040fee8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0040fee8 MOV AL,0x1 */
    {   /* 0040feea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040feeb ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040feee RET */
}
__attribute__((noinline)) void fn_0040feef(X86 *RECOMP_CTX c) {
    {   /* 0040feef CALL 0x40fd50 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fef4u);
        recomp_call(c, 0x40fd50u);
    }
    c->eip = 0x40feefu; recomp_jump(c, 0x40fef4u); return;
}
__attribute__((noinline)) void fn_0040fef4(X86 *RECOMP_CTX c) {
    {   /* 0040fef4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fef6u; recomp_jump(c, 0x40feffu); return; }  /* 0040fef6 JE 0x40feff */
    c->eip = 0x40fef6u; recomp_jump(c, 0x40fef8u); return;
}
__attribute__((noinline)) void fn_0040fef8(X86 *RECOMP_CTX c) {
    wr8(0xad5445u, (uint8_t)(0x1u));  /* 0040fef8 MOV byte ptr [0xad5445],0x1 */
    c->eip = 0x40fef8u; recomp_jump(c, 0x40feffu); return;
}
__attribute__((noinline)) void fn_0040feff(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0040feff MOV ECX,ESI */
    {   /* 0040ff01 CALL 0x403950 */
        c->r[4] -= 4; wr32(c->r[4], 0x40ff06u);
        recomp_call(c, 0x403950u);
    }
    c->eip = 0x40ff01u; recomp_jump(c, 0x40ff06u); return;
}
__attribute__((noinline)) void fn_0040ff06(X86 *RECOMP_CTX c) {
    {   /* 0040ff06 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ff08 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040ff09 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040ff0c RET */
}
__attribute__((noinline)) void fn_0040ff10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0040ff10 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0040ff14 CMP ECX,0x5 */
        uint32_t a_ = c->r[1], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x40ff17u; recomp_jump(c, 0x40ff9fu); return; }  /* 0040ff17 JA 0x40ff9f */
    c->eip = 0x40ff17u; recomp_jump(c, 0x40ff1du); return;
}
__attribute__((noinline)) void fn_0040ff1d(X86 *RECOMP_CTX c) {
    {   /* 0040ff1d JMP dword ptr [ECX*0x4 + 0x40ffb8] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x40ffb8u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0040ff24(X86 *RECOMP_CTX c) {
    c->r[0] = 0xfffffffeu;  /* 0040ff24 MOV EAX,0xfffffffe */
    {   /* 0040ff29 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xad5448u);  /* 0040ff2a MOV EAX,dword ptr [0xad5448] */
    {   /* 0040ff2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad544cu, (uint32_t)(c->r[1]));  /* 0040ff30 MOV dword ptr [0xad544c],ECX */
    {   /* 0040ff36 CALL dword ptr [0x9eb0f4] */
        uint32_t t_ = rd32(0x9eb0f4u);
        c->r[4] -= 4; wr32(c->r[4], 0x40ff3cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40ff36u; recomp_jump(c, 0x40ff3cu); return;
}
__attribute__((noinline)) void fn_0040ff3c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040ff3c RET */
}
__attribute__((noinline)) void fn_0040ff3d(X86 *RECOMP_CTX c) {
    {   /* 0040ff3d OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ff40 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xad5448u);  /* 0040ff41 MOV EAX,dword ptr [0xad5448] */
    {   /* 0040ff46 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad544cu, (uint32_t)(c->r[1]));  /* 0040ff47 MOV dword ptr [0xad544c],ECX */
    {   /* 0040ff4d CALL dword ptr [0x9eb0f4] */
        uint32_t t_ = rd32(0x9eb0f4u);
        c->r[4] -= 4; wr32(c->r[4], 0x40ff53u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40ff4du; recomp_jump(c, 0x40ff53u); return;
}
__attribute__((noinline)) void fn_0040ff53(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040ff53 RET */
}
__attribute__((noinline)) void fn_0040ff54(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0040ff54 MOV EAX,0x1 */
    {   /* 0040ff59 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xad5448u);  /* 0040ff5a MOV EAX,dword ptr [0xad5448] */
    {   /* 0040ff5f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad544cu, (uint32_t)(c->r[1]));  /* 0040ff60 MOV dword ptr [0xad544c],ECX */
    {   /* 0040ff66 CALL dword ptr [0x9eb0f4] */
        uint32_t t_ = rd32(0x9eb0f4u);
        c->r[4] -= 4; wr32(c->r[4], 0x40ff6cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40ff66u; recomp_jump(c, 0x40ff6cu); return;
}
__attribute__((noinline)) void fn_0040ff6c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040ff6c RET */
}
__attribute__((noinline)) void fn_0040ff6d(X86 *RECOMP_CTX c) {
    c->r[0] = 0x2u;  /* 0040ff6d MOV EAX,0x2 */
    {   /* 0040ff72 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xad5448u);  /* 0040ff73 MOV EAX,dword ptr [0xad5448] */
    {   /* 0040ff78 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad544cu, (uint32_t)(c->r[1]));  /* 0040ff79 MOV dword ptr [0xad544c],ECX */
    {   /* 0040ff7f CALL dword ptr [0x9eb0f4] */
        uint32_t t_ = rd32(0x9eb0f4u);
        c->r[4] -= 4; wr32(c->r[4], 0x40ff85u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40ff7fu; recomp_jump(c, 0x40ff85u); return;
}
__attribute__((noinline)) void fn_0040ff85(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040ff85 RET */
}
__attribute__((noinline)) void fn_0040ff86(X86 *RECOMP_CTX c) {
    c->r[0] = 0xfu;  /* 0040ff86 MOV EAX,0xf */
    {   /* 0040ff8b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xad5448u);  /* 0040ff8c MOV EAX,dword ptr [0xad5448] */
    {   /* 0040ff91 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad544cu, (uint32_t)(c->r[1]));  /* 0040ff92 MOV dword ptr [0xad544c],ECX */
    {   /* 0040ff98 CALL dword ptr [0x9eb0f4] */
        uint32_t t_ = rd32(0x9eb0f4u);
        c->r[4] -= 4; wr32(c->r[4], 0x40ff9eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40ff98u; recomp_jump(c, 0x40ff9eu); return;
}
__attribute__((noinline)) void fn_0040ff9e(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040ff9e RET */
}
__attribute__((noinline)) void fn_0040ff9f(X86 *RECOMP_CTX c) {
    {   /* 0040ff9f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ffa1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xad5448u);  /* 0040ffa2 MOV EAX,dword ptr [0xad5448] */
    {   /* 0040ffa7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad544cu, (uint32_t)(c->r[1]));  /* 0040ffa8 MOV dword ptr [0xad544c],ECX */
    {   /* 0040ffae CALL dword ptr [0x9eb0f4] */
        uint32_t t_ = rd32(0x9eb0f4u);
        c->r[4] -= 4; wr32(c->r[4], 0x40ffb4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x40ffaeu; recomp_jump(c, 0x40ffb4u); return;
}
__attribute__((noinline)) void fn_0040ffb4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040ffb4 RET */
}
__attribute__((noinline)) void fn_0040ffd0(X86 *RECOMP_CTX c) {
    {   /* 0040ffd0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0040ffd1 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0040ffd5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0040ffd6 MOV ESI,ECX */
    {   /* 0040ffd8 CMP dword ptr [ESI],0x0 */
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
    {   /* 0040ffdb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0040ffdc MOV EDI,dword ptr [ESP + 0x10] */
    if (!c->eflags_zf) { c->eip = 0x40ffe0u; recomp_jump(c, 0x40fff8u); return; }  /* 0040ffe0 JNE 0x40fff8 */
    c->eip = 0x40ffe0u; recomp_jump(c, 0x40ffe2u); return;
}
__attribute__((noinline)) void fn_0040ffe2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0040ffe2 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0040ffe6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ffe8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ffe9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ffea PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ffeb CALL 0x40fb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fff0u);
        recomp_call(c, 0x40fb80u);
    }
    c->eip = 0x40ffebu; recomp_jump(c, 0x40fff0u); return;
}
__attribute__((noinline)) void fn_0040fff0(X86 *RECOMP_CTX c) {
    {   /* 0040fff0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fff2u; recomp_jump(c, 0x4100d4u); return; }  /* 0040fff2 JE 0x4100d4 */
    c->eip = 0x40fff2u; recomp_jump(c, 0x40fff8u); return;
}
__attribute__((noinline)) void fn_0040fff8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad951cu);  /* 0040fff8 MOV ECX,dword ptr [0xad951c] */
    c->r[2] = rd32((c->r[1] + 0x280u));  /* 0040fffe MOV EDX,dword ptr [ECX + 0x280] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 00410004 MOV CL,byte ptr [ESP + 0x1c] */
    {   /* 00410008 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[6]);  /* 0041000a MOV EAX,dword ptr [ESI] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0041000c MOV dword ptr [ESI + 0x4],EDX */
    if (c->eflags_zf) { c->eip = 0x41000fu; recomp_jump(c, 0x41001du); return; }  /* 0041000f JE 0x41001d */
    c->eip = 0x41000fu; recomp_jump(c, 0x410011u); return;
}
bool unit_0040f1b5(X86* c, uint32_t va) {
    switch (va) {
    case 0x40f1b5: fn_0040f1b5(c); return true;
    case 0x40f1bf: fn_0040f1bf(c); return true;
    case 0x40f1c9: fn_0040f1c9(c); return true;
    case 0x40f1cd: fn_0040f1cd(c); return true;
    case 0x40f1d1: fn_0040f1d1(c); return true;
    case 0x40f1d9: fn_0040f1d9(c); return true;
    case 0x40f1df: fn_0040f1df(c); return true;
    case 0x40f1e4: fn_0040f1e4(c); return true;
    case 0x40f1f6: fn_0040f1f6(c); return true;
    case 0x40f200: fn_0040f200(c); return true;
    case 0x40f211: fn_0040f211(c); return true;
    case 0x40f220: fn_0040f220(c); return true;
    case 0x40f225: fn_0040f225(c); return true;
    case 0x40f22a: fn_0040f22a(c); return true;
    case 0x40f231: fn_0040f231(c); return true;
    case 0x40f238: fn_0040f238(c); return true;
    case 0x40f246: fn_0040f246(c); return true;
    case 0x40f24c: fn_0040f24c(c); return true;
    case 0x40f252: fn_0040f252(c); return true;
    case 0x40f260: fn_0040f260(c); return true;
    case 0x40f265: fn_0040f265(c); return true;
    case 0x40f273: fn_0040f273(c); return true;
    case 0x40f278: fn_0040f278(c); return true;
    case 0x40f27d: fn_0040f27d(c); return true;
    case 0x40f280: fn_0040f280(c); return true;
    case 0x40f2b8: fn_0040f2b8(c); return true;
    case 0x40f2bc: fn_0040f2bc(c); return true;
    case 0x40f2d2: fn_0040f2d2(c); return true;
    case 0x40f2d6: fn_0040f2d6(c); return true;
    case 0x40f2eb: fn_0040f2eb(c); return true;
    case 0x40f2ef: fn_0040f2ef(c); return true;
    case 0x40f2fe: fn_0040f2fe(c); return true;
    case 0x40f300: fn_0040f300(c); return true;
    case 0x40f31b: fn_0040f31b(c); return true;
    case 0x40f327: fn_0040f327(c); return true;
    case 0x40f340: fn_0040f340(c); return true;
    case 0x40f420: fn_0040f420(c); return true;
    case 0x40f42b: fn_0040f42b(c); return true;
    case 0x40f439: fn_0040f439(c); return true;
    case 0x40f44d: fn_0040f44d(c); return true;
    case 0x40f460: fn_0040f460(c); return true;
    case 0x40f491: fn_0040f491(c); return true;
    case 0x40f4ae: fn_0040f4ae(c); return true;
    case 0x40f4df: fn_0040f4df(c); return true;
    case 0x40f4eb: fn_0040f4eb(c); return true;
    case 0x40f561: fn_0040f561(c); return true;
    case 0x40f56a: fn_0040f56a(c); return true;
    case 0x40f570: fn_0040f570(c); return true;
    case 0x40f587: fn_0040f587(c); return true;
    case 0x40f597: fn_0040f597(c); return true;
    case 0x40f59e: fn_0040f59e(c); return true;
    case 0x40f5b5: fn_0040f5b5(c); return true;
    case 0x40f5bd: fn_0040f5bd(c); return true;
    case 0x40f5cd: fn_0040f5cd(c); return true;
    case 0x40f5d4: fn_0040f5d4(c); return true;
    case 0x40f5dd: fn_0040f5dd(c); return true;
    case 0x40f5e0: fn_0040f5e0(c); return true;
    case 0x40f5fa: fn_0040f5fa(c); return true;
    case 0x40f60a: fn_0040f60a(c); return true;
    case 0x40f611: fn_0040f611(c); return true;
    case 0x40f628: fn_0040f628(c); return true;
    case 0x40f62d: fn_0040f62d(c); return true;
    case 0x40f638: fn_0040f638(c); return true;
    case 0x40f640: fn_0040f640(c); return true;
    case 0x40f644: fn_0040f644(c); return true;
    case 0x40f64f: fn_0040f64f(c); return true;
    case 0x40f654: fn_0040f654(c); return true;
    case 0x40f660: fn_0040f660(c); return true;
    case 0x40f66d: fn_0040f66d(c); return true;
    case 0x40f675: fn_0040f675(c); return true;
    case 0x40f67f: fn_0040f67f(c); return true;
    case 0x40f687: fn_0040f687(c); return true;
    case 0x40f692: fn_0040f692(c); return true;
    case 0x40f6a0: fn_0040f6a0(c); return true;
    case 0x40f6ac: fn_0040f6ac(c); return true;
    case 0x40f6b6: fn_0040f6b6(c); return true;
    case 0x40f6c3: fn_0040f6c3(c); return true;
    case 0x40f6cb: fn_0040f6cb(c); return true;
    case 0x40f6d3: fn_0040f6d3(c); return true;
    case 0x40f6e5: fn_0040f6e5(c); return true;
    case 0x40f6e6: fn_0040f6e6(c); return true;
    case 0x40f6f0: fn_0040f6f0(c); return true;
    case 0x40f704: fn_0040f704(c); return true;
    case 0x40f71b: fn_0040f71b(c); return true;
    case 0x40f723: fn_0040f723(c); return true;
    case 0x40f72b: fn_0040f72b(c); return true;
    case 0x40f731: fn_0040f731(c); return true;
    case 0x40f739: fn_0040f739(c); return true;
    case 0x40f73f: fn_0040f73f(c); return true;
    case 0x40f769: fn_0040f769(c); return true;
    case 0x40f771: fn_0040f771(c); return true;
    case 0x40f779: fn_0040f779(c); return true;
    case 0x40f781: fn_0040f781(c); return true;
    case 0x40f789: fn_0040f789(c); return true;
    case 0x40f78e: fn_0040f78e(c); return true;
    case 0x40f793: fn_0040f793(c); return true;
    case 0x40f796: fn_0040f796(c); return true;
    case 0x40f798: fn_0040f798(c); return true;
    case 0x40f7a1: fn_0040f7a1(c); return true;
    case 0x40f7a6: fn_0040f7a6(c); return true;
    case 0x40f7b8: fn_0040f7b8(c); return true;
    case 0x40f7bd: fn_0040f7bd(c); return true;
    case 0x40f7ca: fn_0040f7ca(c); return true;
    case 0x40f7e0: fn_0040f7e0(c); return true;
    case 0x40f7ed: fn_0040f7ed(c); return true;
    case 0x40f7fc: fn_0040f7fc(c); return true;
    case 0x40f80b: fn_0040f80b(c); return true;
    case 0x40f81a: fn_0040f81a(c); return true;
    case 0x40f829: fn_0040f829(c); return true;
    case 0x40f838: fn_0040f838(c); return true;
    case 0x40f847: fn_0040f847(c); return true;
    case 0x40f856: fn_0040f856(c); return true;
    case 0x40f865: fn_0040f865(c); return true;
    case 0x40f874: fn_0040f874(c); return true;
    case 0x40f880: fn_0040f880(c); return true;
    case 0x40f892: fn_0040f892(c); return true;
    case 0x40f8a1: fn_0040f8a1(c); return true;
    case 0x40f8b0: fn_0040f8b0(c); return true;
    case 0x40f8c2: fn_0040f8c2(c); return true;
    case 0x40f8cf: fn_0040f8cf(c); return true;
    case 0x40f8d5: fn_0040f8d5(c); return true;
    case 0x40f902: fn_0040f902(c); return true;
    case 0x40f913: fn_0040f913(c); return true;
    case 0x40f923: fn_0040f923(c); return true;
    case 0x40f946: fn_0040f946(c); return true;
    case 0x40f95d: fn_0040f95d(c); return true;
    case 0x40f964: fn_0040f964(c); return true;
    case 0x40f974: fn_0040f974(c); return true;
    case 0x40f99a: fn_0040f99a(c); return true;
    case 0x40f99d: fn_0040f99d(c); return true;
    case 0x40f9bd: fn_0040f9bd(c); return true;
    case 0x40f9c8: fn_0040f9c8(c); return true;
    case 0x40f9d9: fn_0040f9d9(c); return true;
    case 0x40f9e0: fn_0040f9e0(c); return true;
    case 0x40f9f0: fn_0040f9f0(c); return true;
    case 0x40fa16: fn_0040fa16(c); return true;
    case 0x40fa2d: fn_0040fa2d(c); return true;
    case 0x40fa34: fn_0040fa34(c); return true;
    case 0x40fa44: fn_0040fa44(c); return true;
    case 0x40fa67: fn_0040fa67(c); return true;
    case 0x40fa6a: fn_0040fa6a(c); return true;
    case 0x40fa79: fn_0040fa79(c); return true;
    case 0x40fa88: fn_0040fa88(c); return true;
    case 0x40fa97: fn_0040fa97(c); return true;
    case 0x40faa6: fn_0040faa6(c); return true;
    case 0x40fab0: fn_0040fab0(c); return true;
    case 0x40fac5: fn_0040fac5(c); return true;
    case 0x40fae9: fn_0040fae9(c); return true;
    case 0x40faf0: fn_0040faf0(c); return true;
    case 0x40fb00: fn_0040fb00(c); return true;
    case 0x40fb2e: fn_0040fb2e(c); return true;
    case 0x40fb42: fn_0040fb42(c); return true;
    case 0x40fb66: fn_0040fb66(c); return true;
    case 0x40fb6d: fn_0040fb6d(c); return true;
    case 0x40fb80: fn_0040fb80(c); return true;
    case 0x40fb9e: fn_0040fb9e(c); return true;
    case 0x40fbaf: fn_0040fbaf(c); return true;
    case 0x40fbb2: fn_0040fbb2(c); return true;
    case 0x40fbb9: fn_0040fbb9(c); return true;
    case 0x40fbca: fn_0040fbca(c); return true;
    case 0x40fbcd: fn_0040fbcd(c); return true;
    case 0x40fbf3: fn_0040fbf3(c); return true;
    case 0x40fbfa: fn_0040fbfa(c); return true;
    case 0x40fc01: fn_0040fc01(c); return true;
    case 0x40fc09: fn_0040fc09(c); return true;
    case 0x40fc2d: fn_0040fc2d(c); return true;
    case 0x40fc31: fn_0040fc31(c); return true;
    case 0x40fc40: fn_0040fc40(c); return true;
    case 0x40fc48: fn_0040fc48(c); return true;
    case 0x40fc54: fn_0040fc54(c); return true;
    case 0x40fc58: fn_0040fc58(c); return true;
    case 0x40fc5d: fn_0040fc5d(c); return true;
    case 0x40fc6d: fn_0040fc6d(c); return true;
    case 0x40fc76: fn_0040fc76(c); return true;
    case 0x40fc7a: fn_0040fc7a(c); return true;
    case 0x40fc8d: fn_0040fc8d(c); return true;
    case 0x40fc93: fn_0040fc93(c); return true;
    case 0x40fc9f: fn_0040fc9f(c); return true;
    case 0x40fca6: fn_0040fca6(c); return true;
    case 0x40fcb1: fn_0040fcb1(c); return true;
    case 0x40fcc3: fn_0040fcc3(c); return true;
    case 0x40fcc6: fn_0040fcc6(c); return true;
    case 0x40fccf: fn_0040fccf(c); return true;
    case 0x40fcd7: fn_0040fcd7(c); return true;
    case 0x40fce7: fn_0040fce7(c); return true;
    case 0x40fcf9: fn_0040fcf9(c); return true;
    case 0x40fd10: fn_0040fd10(c); return true;
    case 0x40fd1c: fn_0040fd1c(c); return true;
    case 0x40fd25: fn_0040fd25(c); return true;
    case 0x40fd34: fn_0040fd34(c); return true;
    case 0x40fd50: fn_0040fd50(c); return true;
    case 0x40fd5a: fn_0040fd5a(c); return true;
    case 0x40fd5e: fn_0040fd5e(c); return true;
    case 0x40fd69: fn_0040fd69(c); return true;
    case 0x40fd80: fn_0040fd80(c); return true;
    case 0x40fd89: fn_0040fd89(c); return true;
    case 0x40fd99: fn_0040fd99(c); return true;
    case 0x40fdaa: fn_0040fdaa(c); return true;
    case 0x40fdb0: fn_0040fdb0(c); return true;
    case 0x40fdb9: fn_0040fdb9(c); return true;
    case 0x40fdc2: fn_0040fdc2(c); return true;
    case 0x40fdcc: fn_0040fdcc(c); return true;
    case 0x40fdcf: fn_0040fdcf(c); return true;
    case 0x40fddf: fn_0040fddf(c); return true;
    case 0x40fdf5: fn_0040fdf5(c); return true;
    case 0x40fe00: fn_0040fe00(c); return true;
    case 0x40fe19: fn_0040fe19(c); return true;
    case 0x40fe1d: fn_0040fe1d(c); return true;
    case 0x40fe30: fn_0040fe30(c); return true;
    case 0x40fe37: fn_0040fe37(c); return true;
    case 0x40fe3e: fn_0040fe3e(c); return true;
    case 0x40fe4d: fn_0040fe4d(c); return true;
    case 0x40fe51: fn_0040fe51(c); return true;
    case 0x40fe53: fn_0040fe53(c); return true;
    case 0x40fe65: fn_0040fe65(c); return true;
    case 0x40fe6d: fn_0040fe6d(c); return true;
    case 0x40fe7a: fn_0040fe7a(c); return true;
    case 0x40fe83: fn_0040fe83(c); return true;
    case 0x40fe8a: fn_0040fe8a(c); return true;
    case 0x40fe93: fn_0040fe93(c); return true;
    case 0x40fe99: fn_0040fe99(c); return true;
    case 0x40fea3: fn_0040fea3(c); return true;
    case 0x40feaa: fn_0040feaa(c); return true;
    case 0x40feb2: fn_0040feb2(c); return true;
    case 0x40febb: fn_0040febb(c); return true;
    case 0x40feca: fn_0040feca(c); return true;
    case 0x40fed5: fn_0040fed5(c); return true;
    case 0x40fed9: fn_0040fed9(c); return true;
    case 0x40fee4: fn_0040fee4(c); return true;
    case 0x40fee8: fn_0040fee8(c); return true;
    case 0x40feef: fn_0040feef(c); return true;
    case 0x40fef4: fn_0040fef4(c); return true;
    case 0x40fef8: fn_0040fef8(c); return true;
    case 0x40feff: fn_0040feff(c); return true;
    case 0x40ff06: fn_0040ff06(c); return true;
    case 0x40ff10: fn_0040ff10(c); return true;
    case 0x40ff1d: fn_0040ff1d(c); return true;
    case 0x40ff24: fn_0040ff24(c); return true;
    case 0x40ff3c: fn_0040ff3c(c); return true;
    case 0x40ff3d: fn_0040ff3d(c); return true;
    case 0x40ff53: fn_0040ff53(c); return true;
    case 0x40ff54: fn_0040ff54(c); return true;
    case 0x40ff6c: fn_0040ff6c(c); return true;
    case 0x40ff6d: fn_0040ff6d(c); return true;
    case 0x40ff85: fn_0040ff85(c); return true;
    case 0x40ff86: fn_0040ff86(c); return true;
    case 0x40ff9e: fn_0040ff9e(c); return true;
    case 0x40ff9f: fn_0040ff9f(c); return true;
    case 0x40ffb4: fn_0040ffb4(c); return true;
    case 0x40ffd0: fn_0040ffd0(c); return true;
    case 0x40ffe2: fn_0040ffe2(c); return true;
    case 0x40fff0: fn_0040fff0(c); return true;
    case 0x40fff8: fn_0040fff8(c); return true;
    default: return false;
    }
}
