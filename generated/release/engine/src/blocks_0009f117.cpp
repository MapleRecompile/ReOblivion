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
__attribute__((noinline)) void fn_0049f117(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0049f117 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0049f119 MOV ECX,ESI */
    {   /* 0049f11b CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x49f11eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49f11bu; recomp_jump(c, 0x49f11eu); return;
}
__attribute__((noinline)) void fn_0049f11e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0049f11e MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x49f11eu; recomp_jump(c, 0x49f122u); return;
}
__attribute__((noinline)) void fn_0049f122(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0049f122 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0049f125 CMP EDI,EBX */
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
    c->r[6] = rd32((c->r[4] + 0x3cu));  /* 0049f127 MOV ESI,dword ptr [ESP + 0x3c] */
    if (!c->eflags_zf) { c->eip = 0x49f12bu; recomp_jump(c, 0x49f093u); return; }  /* 0049f12b JNE 0x49f093 */
    c->eip = 0x49f12bu; recomp_jump(c, 0x49f131u); return;
}
__attribute__((noinline)) void fn_0049f131(X86 *RECOMP_CTX c) {
    {   /* 0049f131 CMP byte ptr [ESP + 0x17],BL */
        uint32_t ad_ = (c->r[4] + 0x17u);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f135u; recomp_jump(c, 0x49f148u); return; }  /* 0049f135 JE 0x49f148 */
    c->eip = 0x49f135u; recomp_jump(c, 0x49f137u); return;
}
__attribute__((noinline)) void fn_0049f137(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0049f137 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32(c->r[1]);  /* 0049f13b MOV EAX,dword ptr [ECX] */
    {   /* 0049f13d CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x49f140u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49f13du; recomp_jump(c, 0x49f140u); return;
}
__attribute__((noinline)) void fn_0049f140(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0049f140 MOV EDI,EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 0049f142 MOV dword ptr [ESP + 0x1c],EDI */
    c->eip = 0x49f146u; recomp_jump(c, 0x49f14cu); return;  /* 0049f146 JMP 0x49f14c */
}
__attribute__((noinline)) void fn_0049f148(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0049f148 MOV EDI,dword ptr [ESP + 0x1c] */
    c->eip = 0x49f148u; recomp_jump(c, 0x49f14cu); return;
}
__attribute__((noinline)) void fn_0049f14c(X86 *RECOMP_CTX c) {
    {   /* 0049f14c CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49f14eu; recomp_jump(c, 0x49f186u); return; }  /* 0049f14e JE 0x49f186 */
    c->eip = 0x49f14eu; recomp_jump(c, 0x49f150u); return;
}
__attribute__((noinline)) void fn_0049f150(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x40u));  /* 0049f150 MOV EBP,dword ptr [ESP + 0x40] */
    c->r[1] = rd32(c->r[5]);  /* 0049f154 MOV ECX,dword ptr [EBP] */
    {   /* 0049f157 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49f159u; recomp_jump(c, 0x49f161u); return; }  /* 0049f159 JE 0x49f161 */
    c->eip = 0x49f159u; recomp_jump(c, 0x49f15bu); return;
}
__attribute__((noinline)) void fn_0049f15b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0049f15b MOV EDX,dword ptr [ECX] */
    {   /* 0049f15d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f15f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x49f161u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49f15fu; recomp_jump(c, 0x49f161u); return;
}
__attribute__((noinline)) void fn_0049f161(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0049f161 MOV EAX,dword ptr [ESI] */
    {   /* 0049f163 CMP EAX,EBX */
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
    wr32(c->r[5], (uint32_t)(c->r[7]));  /* 0049f165 MOV dword ptr [EBP],EDI */
    if (c->eflags_zf) { c->eip = 0x49f168u; recomp_jump(c, 0x49f17eu); return; }  /* 0049f168 JE 0x49f17e */
    c->eip = 0x49f168u; recomp_jump(c, 0x49f16au); return;
}
__attribute__((noinline)) void fn_0049f16a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0x4u);  /* 0049f16a LEA ECX,dword ptr [EAX + 0x4] */
    {   /* 0049f16d CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f172u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x49f16du; recomp_jump(c, 0x49f172u); return;
}
__attribute__((noinline)) void fn_0049f172(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0049f172 MOV ECX,dword ptr [ESI] */
    {   /* 0049f174 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49f176u; recomp_jump(c, 0x49f17eu); return; }  /* 0049f176 JE 0x49f17e */
    c->eip = 0x49f176u; recomp_jump(c, 0x49f178u); return;
}
__attribute__((noinline)) void fn_0049f178(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0049f178 MOV EAX,dword ptr [ECX] */
    {   /* 0049f17a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f17c CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x49f17eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49f17cu; recomp_jump(c, 0x49f17eu); return;
}
__attribute__((noinline)) void fn_0049f17e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0049f17e MOV ECX,dword ptr [ESP + 0x18] */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 0049f182 MOV dword ptr [ESI],ECX */
    c->eip = 0x49f184u; recomp_jump(c, 0x49f197u); return;  /* 0049f184 JMP 0x49f197 */
}
__attribute__((noinline)) void fn_0049f186(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0049f186 MOV ECX,EBP */
    {   /* 0049f188 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f18du);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x49f188u; recomp_jump(c, 0x49f18du); return;
}
__attribute__((noinline)) void fn_0049f18d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0049f18d MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32(c->r[1]);  /* 0049f191 MOV EDX,dword ptr [ECX] */
    {   /* 0049f193 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f195 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x49f197u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49f195u; recomp_jump(c, 0x49f197u); return;
}
__attribute__((noinline)) void fn_0049f197(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0049f197 MOV ECX,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0049f19b MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0049f19f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049f1a0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049f1a1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0049f1a2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049f1a3 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049f1aa ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0049f1ad RET 0xc */
}
__attribute__((noinline)) void fn_0049f1b0(X86 *RECOMP_CTX c) {
    {   /* 0049f1b0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f1b1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049f1b2 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0x9fc1a4u));  /* 0049f1b4 MOV dword ptr [ESI],0x9fc1a4 */
    {   /* 0049f1ba CALL 0x49ee00 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f1bfu);
        recomp_call(c, 0x49ee00u);
    }
    c->eip = 0x49f1bau; recomp_jump(c, 0x49f1bfu); return;
}
__attribute__((noinline)) void fn_0049f1bf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0xcu))) & 0xffu);  /* 0049f1bf MOV AL,byte ptr [ESI + 0xc] */
    {   /* 0049f1c2 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049f1c4 CMP AL,BL */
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
    if (c->eflags_zf) { c->eip = 0x49f1c6u; recomp_jump(c, 0x49f206u); return; }  /* 0049f1c6 JE 0x49f206 */
    c->eip = 0x49f1c6u; recomp_jump(c, 0x49f1c8u); return;
}
__attribute__((noinline)) void fn_0049f1c8(X86 *RECOMP_CTX c) {
    {   /* 0049f1c8 DEC dword ptr [0xad9c98] */
        uint32_t ad_ = 0xad9c98u;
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
    if (!c->eflags_zf) { c->eip = 0x49f1ceu; recomp_jump(c, 0x49f206u); return; }  /* 0049f1ce JNE 0x49f206 */
    c->eip = 0x49f1ceu; recomp_jump(c, 0x49f1d0u); return;
}
__attribute__((noinline)) void fn_0049f1d0(X86 *RECOMP_CTX c) {
    {   /* 0049f1d0 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49f1d0u; recomp_jump(c, 0x49f1d2u); return;
}
__attribute__((noinline)) void fn_0049f1d2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xad9c58u));  /* 0049f1d2 MOV ECX,dword ptr [ESI + 0xad9c58] */
    {   /* 0049f1d8 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49f1dau; recomp_jump(c, 0x49f1e8u); return; }  /* 0049f1da JE 0x49f1e8 */
    c->eip = 0x49f1dau; recomp_jump(c, 0x49f1dcu); return;
}
__attribute__((noinline)) void fn_0049f1dc(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xad9c58u), (uint32_t)(c->r[3]));  /* 0049f1dc MOV dword ptr [ESI + 0xad9c58],EBX */
    c->r[0] = rd32(c->r[1]);  /* 0049f1e2 MOV EAX,dword ptr [ECX] */
    {   /* 0049f1e4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f1e6 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x49f1e8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49f1e6u; recomp_jump(c, 0x49f1e8u); return;
}
__attribute__((noinline)) void fn_0049f1e8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xad9c5cu));  /* 0049f1e8 MOV ECX,dword ptr [ESI + 0xad9c5c] */
    {   /* 0049f1ee CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49f1f0u; recomp_jump(c, 0x49f1feu); return; }  /* 0049f1f0 JE 0x49f1fe */
    c->eip = 0x49f1f0u; recomp_jump(c, 0x49f1f2u); return;
}
__attribute__((noinline)) void fn_0049f1f2(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xad9c5cu), (uint32_t)(c->r[3]));  /* 0049f1f2 MOV dword ptr [ESI + 0xad9c5c],EBX */
    c->r[2] = rd32(c->r[1]);  /* 0049f1f8 MOV EDX,dword ptr [ECX] */
    {   /* 0049f1fa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f1fc CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x49f1feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49f1fcu; recomp_jump(c, 0x49f1feu); return;
}
__attribute__((noinline)) void fn_0049f1fe(X86 *RECOMP_CTX c) {
    {   /* 0049f1fe ADD ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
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
    {   /* 0049f201 CMP ESI,0x40 */
        uint32_t a_ = c->r[6], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x49f204u; recomp_jump(c, 0x49f1d2u); return; }  /* 0049f204 JB 0x49f1d2 */
    c->eip = 0x49f204u; recomp_jump(c, 0x49f206u); return;
}
__attribute__((noinline)) void fn_0049f206(X86 *RECOMP_CTX c) {
    {   /* 0049f206 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049f207 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049f208 RET */
}
__attribute__((noinline)) void fn_0049f210(X86 *RECOMP_CTX c) {
    {   /* 0049f210 SUB ESP,0x8 */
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
    {   /* 0049f213 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049f214 MOV ESI,ECX */
    c->r[1] = (c->r[4] + 0x4u);  /* 0049f216 LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 0049f21a CALL 0x55cd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f21fu);
        recomp_call(c, 0x55cd30u);
    }
    c->eip = 0x49f21au; recomp_jump(c, 0x49f21fu); return;
}
__attribute__((noinline)) void fn_0049f21f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0049f21f MOV EAX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0049f223 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0049f227 MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0049f22b MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0049f22f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0049f230 MOV dword ptr [ESP + 0xc],ECX */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0049f234 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x8u);  /* 0049f238 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0049f23c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f23d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049f23e MOV ECX,ESI */
    {   /* 0049f240 CALL 0x49eee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f245u);
        recomp_call(c, 0x49eee0u);
    }
    c->eip = 0x49f240u; recomp_jump(c, 0x49f245u); return;
}
__attribute__((noinline)) void fn_0049f245(X86 *RECOMP_CTX c) {
    {   /* 0049f245 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049f246 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0049f249 RET 0x14 */
}
__attribute__((noinline)) void fn_0049f250(X86 *RECOMP_CTX c) {
    {   /* 0049f250 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049f251 MOV ESI,ECX */
    {   /* 0049f253 CALL 0x49f1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f258u);
        recomp_call(c, 0x49f1b0u);
    }
    c->eip = 0x49f253u; recomp_jump(c, 0x49f258u); return;
}
__attribute__((noinline)) void fn_0049f258(X86 *RECOMP_CTX c) {
    {   /* 0049f258 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f25du; recomp_jump(c, 0x49f268u); return; }  /* 0049f25d JE 0x49f268 */
    c->eip = 0x49f25du; recomp_jump(c, 0x49f25fu); return;
}
__attribute__((noinline)) void fn_0049f25f(X86 *RECOMP_CTX c) {
    {   /* 0049f25f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f260 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f265u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49f260u; recomp_jump(c, 0x49f265u); return;
}
__attribute__((noinline)) void fn_0049f265(X86 *RECOMP_CTX c) {
    {   /* 0049f265 ADD ESP,0x4 */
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
    c->eip = 0x49f265u; recomp_jump(c, 0x49f268u); return;
}
__attribute__((noinline)) void fn_0049f268(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0049f268 MOV EAX,ESI */
    {   /* 0049f26a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049f26b RET 0x4 */
}
__attribute__((noinline)) void fn_0049f270(X86 *RECOMP_CTX c) {
    {   /* 0049f270 SUB ESP,0xc */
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
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0049f273 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0049f277 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0049f27b MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 0049f27f MOV dword ptr [ESP + 0x4],ECX */
    c->r[1] = c->r[4];  /* 0049f283 LEA ECX,dword ptr [ESP] */
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 0049f286 MOV dword ptr [ESP],EAX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[2]));  /* 0049f289 MOV dword ptr [ESP + 0x8],EDX */
    {   /* 0049f28d CALL 0x43a350 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f292u);
        recomp_call(c, 0x43a350u);
    }
    c->eip = 0x49f28du; recomp_jump(c, 0x49f292u); return;
}
__attribute__((noinline)) void fn_0049f292(X86 *RECOMP_CTX c) {
    {   /* 0049f292 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0049f296 FLD float ptr [ESP + 0x8] */
    {   /* 0049f29a FDIV float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 0049f29e CALL 0x9637e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f2a3u);
        recomp_call(c, 0x9637e0u);
    }
    c->eip = 0x49f29eu; recomp_jump(c, 0x49f2a3u); return;
}
__attribute__((noinline)) void fn_0049f2a3(X86 *RECOMP_CTX c) {
    {   /* 0049f2a3 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049f2a6 RET */
}
__attribute__((noinline)) void fn_0049f2b0(X86 *RECOMP_CTX c) {
    {   /* 0049f2b0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x8u));  /* 0049f2b1 MOV EDI,dword ptr [ESP + 0x8] */
    {   /* 0049f2b5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f2b7u; recomp_jump(c, 0x49f2bfu); return; }  /* 0049f2b7 JNE 0x49f2bf */
    c->eip = 0x49f2b7u; recomp_jump(c, 0x49f2b9u); return;
}
__attribute__((noinline)) void fn_0049f2b9(X86 *RECOMP_CTX c) {
    {   /* 0049f2b9 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049f2bb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0049f2bc RET 0xc */
}
__attribute__((noinline)) void fn_0049f2bf(X86 *RECOMP_CTX c) {
    {   /* 0049f2bf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[1] + 0x4u);  /* 0049f2c0 LEA ESI,dword ptr [ECX + 0x4] */
    c->r[0] = c->r[6];  /* 0049f2c3 MOV EAX,ESI */
    {   /* 0049f2c5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f2c7u; recomp_jump(c, 0x49f2dfu); return; }  /* 0049f2c7 JE 0x49f2df */
    c->eip = 0x49f2c7u; recomp_jump(c, 0x49f2c9u); return;
}
__attribute__((noinline)) void fn_0049f2c9(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0049f2c9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x49f2c9u; recomp_jump(c, 0x49f2d0u); return;
}
__attribute__((noinline)) void fn_0049f2d0(X86 *RECOMP_CTX c) {
    {   /* 0049f2d0 CMP dword ptr [EAX],EDI */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x49f2d2u; recomp_jump(c, 0x49f360u); return; }  /* 0049f2d2 JE 0x49f360 */
    c->eip = 0x49f2d2u; recomp_jump(c, 0x49f2d8u); return;
}
__attribute__((noinline)) void fn_0049f2d8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0049f2d8 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0049f2db TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f2ddu; recomp_jump(c, 0x49f2d0u); return; }  /* 0049f2dd JNE 0x49f2d0 */
    c->eip = 0x49f2ddu; recomp_jump(c, 0x49f2dfu); return;
}
__attribute__((noinline)) void fn_0049f2df(X86 *RECOMP_CTX c) {
    {   /* 0049f2df PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0049f2e0 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0049f2e4 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f2e6u; recomp_jump(c, 0x49f2f0u); return; }  /* 0049f2e6 JNE 0x49f2f0 */
    c->eip = 0x49f2e6u; recomp_jump(c, 0x49f2e8u); return;
}
__attribute__((noinline)) void fn_0049f2e8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0049f2e8 MOV AL,byte ptr [ESP + 0x18] */
    {   /* 0049f2ec TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f2eeu; recomp_jump(c, 0x49f358u); return; }  /* 0049f2ee JE 0x49f358 */
    c->eip = 0x49f2eeu; recomp_jump(c, 0x49f2f0u); return;
}
__attribute__((noinline)) void fn_0049f2f0(X86 *RECOMP_CTX c) {
    {   /* 0049f2f0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f2f2u; recomp_jump(c, 0x49f358u); return; }  /* 0049f2f2 JE 0x49f358 */
    c->eip = 0x49f2f2u; recomp_jump(c, 0x49f2f4u); return;
}
__attribute__((noinline)) void fn_0049f2f4(X86 *RECOMP_CTX c) {
    {   /* 0049f2f4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f2f6u; recomp_jump(c, 0x49f358u); return; }  /* 0049f2f6 JE 0x49f358 */
    c->eip = 0x49f2f6u; recomp_jump(c, 0x49f2f8u); return;
}
__attribute__((noinline)) void fn_0049f2f8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0049f2f8 MOV ECX,dword ptr [ESI] */
    {   /* 0049f2fa TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f2fcu; recomp_jump(c, 0x49f358u); return; }  /* 0049f2fc JE 0x49f358 */
    c->eip = 0x49f2fcu; recomp_jump(c, 0x49f2feu); return;
}
__attribute__((noinline)) void fn_0049f2fe(X86 *RECOMP_CTX c) {
    {   /* 0049f2fe TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f300u; recomp_jump(c, 0x49f33cu); return; }  /* 0049f300 JNE 0x49f33c */
    c->eip = 0x49f300u; recomp_jump(c, 0x49f302u); return;
}
__attribute__((noinline)) void fn_0049f302(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0049f302 MOV AL,byte ptr [ESP + 0x18] */
    {   /* 0049f306 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f308u; recomp_jump(c, 0x49f351u); return; }  /* 0049f308 JE 0x49f351 */
    c->eip = 0x49f308u; recomp_jump(c, 0x49f30au); return;
}
__attribute__((noinline)) void fn_0049f30a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0049f30a MOV EAX,dword ptr [ECX] */
    {   /* 0049f30c CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x49f30fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49f30cu; recomp_jump(c, 0x49f30fu); return;
}
__attribute__((noinline)) void fn_0049f30f(X86 *RECOMP_CTX c) {
    {   /* 0049f30f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f311u; recomp_jump(c, 0x49f351u); return; }  /* 0049f311 JE 0x49f351 */
    c->eip = 0x49f311u; recomp_jump(c, 0x49f313u); return;
}
__attribute__((noinline)) void fn_0049f313(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0049f313 MOV EAX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0049f315 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0049f318 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f31au; recomp_jump(c, 0x49f351u); return; }  /* 0049f31a JE 0x49f351 */
    c->eip = 0x49f31au; recomp_jump(c, 0x49f31cu); return;
}
__attribute__((noinline)) void fn_0049f31c(X86 *RECOMP_CTX c) {
    {   /* 0049f31c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f31e PUSH 0xab1974 */
        uint32_t v_ = 0xab1974u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f323 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f328 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f32a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f32b CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x49f330u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x49f32bu; recomp_jump(c, 0x49f330u); return;
}
__attribute__((noinline)) void fn_0049f330(X86 *RECOMP_CTX c) {
    {   /* 0049f330 ADD ESP,0x14 */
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
    {   /* 0049f333 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0049f335 SETNE AL */
    {   /* 0049f338 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f33au; recomp_jump(c, 0x49f351u); return; }  /* 0049f33a JE 0x49f351 */
    c->eip = 0x49f33au; recomp_jump(c, 0x49f33cu); return;
}
__attribute__((noinline)) void fn_0049f33c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0049f33c MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32(c->r[6]);  /* 0049f340 MOV ECX,dword ptr [ESI] */
    c->r[1] = rd32((c->r[1] + 0x34u));  /* 0049f342 MOV ECX,dword ptr [ECX + 0x34] */
    {   /* 0049f345 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f346 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f347 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f348 CALL 0x49f2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f34du);
        recomp_call(c, 0x49f2b0u);
    }
    c->eip = 0x49f348u; recomp_jump(c, 0x49f34du); return;
}
__attribute__((noinline)) void fn_0049f34d(X86 *RECOMP_CTX c) {
    {   /* 0049f34d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f34fu; recomp_jump(c, 0x49f367u); return; }  /* 0049f34f JNE 0x49f367 */
    c->eip = 0x49f34fu; recomp_jump(c, 0x49f351u); return;
}
__attribute__((noinline)) void fn_0049f351(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0049f351 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0049f354 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f356u; recomp_jump(c, 0x49f2f8u); return; }  /* 0049f356 JNE 0x49f2f8 */
    c->eip = 0x49f356u; recomp_jump(c, 0x49f358u); return;
}
__attribute__((noinline)) void fn_0049f358(X86 *RECOMP_CTX c) {
    {   /* 0049f358 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049f359 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049f35a XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049f35c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0049f35d RET 0xc */
}
__attribute__((noinline)) void fn_0049f360(X86 *RECOMP_CTX c) {
    {   /* 0049f360 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049f361 MOV AL,0x1 */
    {   /* 0049f363 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0049f364 RET 0xc */
}
__attribute__((noinline)) void fn_0049f367(X86 *RECOMP_CTX c) {
    {   /* 0049f367 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049f368 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049f369 MOV AL,0x1 */
    {   /* 0049f36b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0049f36c RET 0xc */
}
__attribute__((noinline)) void fn_0049f370(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0049f370 MOV EAX,ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0049f372 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32(c->r[1]);  /* 0049f376 MOV EDX,dword ptr [ECX] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0049f378 MOV dword ptr [EAX],EDX */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0049f37a MOV ECX,dword ptr [ECX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0049f37d MOV dword ptr [EAX + 0x4],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049f380 RET 0x4 */
}
__attribute__((noinline)) void fn_0049f390(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0049f390 MOV EDX,dword ptr [ESP + 0x4] */
    fpush(c, (double)rdf32(c->r[2]));  /* 0049f394 FLD float ptr [EDX] */
    fpush(c, (double)rdf32(c->r[1]));  /* 0049f396 FLD float ptr [ECX] */
    fcom(c, ST(c, 0), ST(c, 1));  /* 0049f398 FCOM ST1 */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f39a FNSTSW AX */
    {   /* 0049f39c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f39fu; recomp_jump(c, 0x49f3b7u); return; }  /* 0049f39f JNE 0x49f3b7 */
    c->eip = 0x49f39fu; recomp_jump(c, 0x49f3a1u); return;
}
__attribute__((noinline)) void fn_0049f3a1(X86 *RECOMP_CTX c) {
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0049f3a1 FSUB ST1 */
    {   /* 0049f3a3 FCOMP float ptr [0x9ebf1c] */
        fcom(c, ST(c, 0), (double)rdf32(0x9ebf1cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f3a9 FNSTSW AX */
    fdrop(c);  /* 0049f3ab FSTP ST0 */
    {   /* 0049f3ad TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49f3b0u; recomp_jump(c, 0x49f3cau); return; }  /* 0049f3b0 JNP 0x49f3ca */
    c->eip = 0x49f3b0u; recomp_jump(c, 0x49f3b2u); return;
}
__attribute__((noinline)) void fn_0049f3b2(X86 *RECOMP_CTX c) {
    {   /* 0049f3b2 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049f3b4 RET 0x4 */
}
__attribute__((noinline)) void fn_0049f3b7(X86 *RECOMP_CTX c) {
    fxch(c, 1);  /* 0049f3b7 FXCH ST0,ST1 */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0049f3b9 FSUB ST1 */
    {   /* 0049f3bb FCOMP float ptr [0x9ebf1c] */
        fcom(c, ST(c, 0), (double)rdf32(0x9ebf1cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f3c1 FNSTSW AX */
    fdrop(c);  /* 0049f3c3 FSTP ST0 */
    {   /* 0049f3c5 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49f3c8u; recomp_jump(c, 0x49f3b2u); return; }  /* 0049f3c8 JP 0x49f3b2 */
    c->eip = 0x49f3c8u; recomp_jump(c, 0x49f3cau); return;
}
__attribute__((noinline)) void fn_0049f3ca(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0049f3ca FLD float ptr [EDX + 0x4] */
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0049f3cd FLD float ptr [ECX + 0x4] */
    fcom(c, ST(c, 0), ST(c, 1));  /* 0049f3d0 FCOM ST1 */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f3d2 FNSTSW AX */
    {   /* 0049f3d4 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f3d7u; recomp_jump(c, 0x49f3efu); return; }  /* 0049f3d7 JNE 0x49f3ef */
    c->eip = 0x49f3d7u; recomp_jump(c, 0x49f3d9u); return;
}
__attribute__((noinline)) void fn_0049f3d9(X86 *RECOMP_CTX c) {
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0049f3d9 FSUB ST1 */
    {   /* 0049f3db FCOMP float ptr [0x9ebf1c] */
        fcom(c, ST(c, 0), (double)rdf32(0x9ebf1cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f3e1 FNSTSW AX */
    fdrop(c);  /* 0049f3e3 FSTP ST0 */
    {   /* 0049f3e5 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49f3e8u; recomp_jump(c, 0x49f402u); return; }  /* 0049f3e8 JNP 0x49f402 */
    c->eip = 0x49f3e8u; recomp_jump(c, 0x49f3eau); return;
}
__attribute__((noinline)) void fn_0049f3ea(X86 *RECOMP_CTX c) {
    {   /* 0049f3ea XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049f3ec RET 0x4 */
}
__attribute__((noinline)) void fn_0049f3ef(X86 *RECOMP_CTX c) {
    fxch(c, 1);  /* 0049f3ef FXCH ST0,ST1 */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0049f3f1 FSUB ST1 */
    {   /* 0049f3f3 FCOMP float ptr [0x9ebf1c] */
        fcom(c, ST(c, 0), (double)rdf32(0x9ebf1cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f3f9 FNSTSW AX */
    fdrop(c);  /* 0049f3fb FSTP ST0 */
    {   /* 0049f3fd TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49f400u; recomp_jump(c, 0x49f3b2u); return; }  /* 0049f400 JP 0x49f3b2 */
    c->eip = 0x49f400u; recomp_jump(c, 0x49f402u); return;
}
__attribute__((noinline)) void fn_0049f402(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049f402 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049f404 RET 0x4 */
}
__attribute__((noinline)) void fn_0049f410(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0049f410 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0049f414 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049f416 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049f417 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x49f419u; recomp_jump(c, 0x49f446u); return; }  /* 0049f419 JNE 0x49f446 */
    c->eip = 0x49f419u; recomp_jump(c, 0x49f41bu); return;
}
__attribute__((noinline)) void fn_0049f41b(X86 *RECOMP_CTX c) {
    {   /* 0049f41b PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f41d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f422u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49f41du; recomp_jump(c, 0x49f422u); return;
}
__attribute__((noinline)) void fn_0049f422(X86 *RECOMP_CTX c) {
    {   /* 0049f422 ADD ESP,0x4 */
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
    {   /* 0049f425 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f427u; recomp_jump(c, 0x49f444u); return; }  /* 0049f427 JE 0x49f444 */
    c->eip = 0x49f427u; recomp_jump(c, 0x49f429u); return;
}
__attribute__((noinline)) void fn_0049f429(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0049f429 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0049f42f MOV dword ptr [EAX + 0x4],0x0 */
    c->r[1] = rd32(c->r[6]);  /* 0049f436 MOV ECX,dword ptr [ESI] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0049f438 MOV dword ptr [EAX],ECX */
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0049f43a MOV EDX,dword ptr [ESI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0049f43d MOV dword ptr [EAX + 0x4],EDX */
    {   /* 0049f440 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049f441 RET 0x4 */
}
__attribute__((noinline)) void fn_0049f444(X86 *RECOMP_CTX c) {
    {   /* 0049f444 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49f444u; recomp_jump(c, 0x49f446u); return;
}
__attribute__((noinline)) void fn_0049f446(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0049f446 MOV ECX,dword ptr [ESI] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0049f448 MOV dword ptr [EAX],ECX */
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0049f44a MOV EDX,dword ptr [ESI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0049f44d MOV dword ptr [EAX + 0x4],EDX */
    {   /* 0049f450 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049f451 RET 0x4 */
}
__attribute__((noinline)) void fn_0049f460(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0049f460 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0049f464 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f466u; recomp_jump(c, 0x49f471u); return; }  /* 0049f466 JNE 0x49f471 */
    c->eip = 0x49f466u; recomp_jump(c, 0x49f468u); return;
}
__attribute__((noinline)) void fn_0049f468(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0049f468 FLD float ptr [0x9f0cd8] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049f46e RET 0x4 */
}
__attribute__((noinline)) void fn_0049f471(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[1]));  /* 0049f471 FLD float ptr [ECX] */
    {   /* 0049f473 FSUB float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0049f475 FLD float ptr [ECX + 0x4] */
    {   /* 0049f478 FSUB float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0049f47b FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0049f47d FMUL ST1 */
    fpush_st(c, 2);  /* 0049f47f FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0049f481 FMUL ST3 */
    {   /* 0049f483 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0049f485 FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    fdrop(c);  /* 0049f487 FSTP ST0 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049f489 RET 0x4 */
}
__attribute__((noinline)) void fn_0049f490(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0049f490 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0049f494 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f496u; recomp_jump(c, 0x49f4bbu); return; }  /* 0049f496 JE 0x49f4bb */
    c->eip = 0x49f496u; recomp_jump(c, 0x49f498u); return;
}
__attribute__((noinline)) void fn_0049f498(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0049f498 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0049f49c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f49eu; recomp_jump(c, 0x49f4bbu); return; }  /* 0049f49e JE 0x49f4bb */
    c->eip = 0x49f49eu; recomp_jump(c, 0x49f4a0u); return;
}
__attribute__((noinline)) void fn_0049f4a0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[0]));  /* 0049f4a0 FLD float ptr [EAX] */
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 0049f4a2 FLD float ptr [EAX + 0x4] */
    fpush(c, (double)rdf32(c->r[1]));  /* 0049f4a5 FLD float ptr [ECX] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 2)));  /* 0049f4a7 FSUB ST2 */
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0049f4a9 FLD float ptr [ECX + 0x4] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 2)));  /* 0049f4ac FSUB ST2 */
    {   /* 0049f4ae FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    fxch(c, 1);  /* 0049f4b0 FXCH ST0,ST1 */
    {   /* 0049f4b2 FSUB float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0049f4b6 FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 0049f4b8 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049f4ba RET */
}
__attribute__((noinline)) void fn_0049f4bb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0049f4bb FLD float ptr [0xa60f94] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049f4c1 RET */
}
__attribute__((noinline)) void fn_0049f4d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0049f4d0 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0049f4d4 SUB ESP,0x10 */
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
    {   /* 0049f4d7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049f4d9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f4da PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x49f4dbu; recomp_jump(c, 0x49f6fdu); return; }  /* 0049f4db JE 0x49f6fd */
    c->eip = 0x49f4dbu; recomp_jump(c, 0x49f4e1u); return;
}
__attribute__((noinline)) void fn_0049f4e1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0049f4e1 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 0049f4e5 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f4e7u; recomp_jump(c, 0x49f6fdu); return; }  /* 0049f4e7 JE 0x49f6fd */
    c->eip = 0x49f4e7u; recomp_jump(c, 0x49f4edu); return;
}
__attribute__((noinline)) void fn_0049f4ed(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 0049f4ed MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 0049f4f1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f4f3u; recomp_jump(c, 0x49f6fdu); return; }  /* 0049f4f3 JE 0x49f6fd */
    c->eip = 0x49f4f3u; recomp_jump(c, 0x49f4f9u); return;
}
__attribute__((noinline)) void fn_0049f4f9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0049f4f9 MOV EDI,dword ptr [ESP + 0x28] */
    {   /* 0049f4fd TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f4ffu; recomp_jump(c, 0x49f6fdu); return; }  /* 0049f4ff JE 0x49f6fd */
    c->eip = 0x49f4ffu; recomp_jump(c, 0x49f505u); return;
}
__attribute__((noinline)) void fn_0049f505(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[2]));  /* 0049f505 FLD float ptr [EDX] */
    {   /* 0049f507 FSUB float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0049f509 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(c->r[6]));  /* 0049f50d FLD float ptr [ESI] */
    {   /* 0049f50f FSUB float ptr [EDI] */
        double v_ = (double)rdf32(c->r[7]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0049f511 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0049f515 FLD float ptr [ESP + 0x8] */
    {   /* 0049f519 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f51f FNSTSW AX */
    {   /* 0049f521 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49f524u; recomp_jump(c, 0x49f52cu); return; }  /* 0049f524 JP 0x49f52c */
    c->eip = 0x49f524u; recomp_jump(c, 0x49f526u); return;
}
__attribute__((noinline)) void fn_0049f526(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[1]));  /* 0049f526 FLD float ptr [ECX] */
    c->r[0] = rd32(c->r[2]);  /* 0049f528 MOV EAX,dword ptr [EDX] */
    c->eip = 0x49f52au; recomp_jump(c, 0x49f530u); return;  /* 0049f52a JMP 0x49f530 */
}
__attribute__((noinline)) void fn_0049f52c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[2]));  /* 0049f52c FLD float ptr [EDX] */
    c->r[0] = rd32(c->r[1]);  /* 0049f52e MOV EAX,dword ptr [ECX] */
    c->eip = 0x49f52eu; recomp_jump(c, 0x49f530u); return;
}
__attribute__((noinline)) void fn_0049f530(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0049f530 FLD float ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0049f534 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0049f538 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f53e FNSTSW AX */
    {   /* 0049f540 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f543u; recomp_jump(c, 0x49f567u); return; }  /* 0049f543 JNE 0x49f567 */
    c->eip = 0x49f543u; recomp_jump(c, 0x49f545u); return;
}
__attribute__((noinline)) void fn_0049f545(X86 *RECOMP_CTX c) {
    {   /* 0049f545 FCOMP float ptr [EDI] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[7]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f547 FNSTSW AX */
    {   /* 0049f549 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49f54cu; recomp_jump(c, 0x49f6fdu); return; }  /* 0049f54c JNP 0x49f6fd */
    c->eip = 0x49f54cu; recomp_jump(c, 0x49f552u); return;
}
__attribute__((noinline)) void fn_0049f552(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[6]));  /* 0049f552 FLD float ptr [ESI] */
    {   /* 0049f554 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f558 FNSTSW AX */
    {   /* 0049f55a TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49f55du; recomp_jump(c, 0x49f585u); return; }  /* 0049f55d JP 0x49f585 */
    c->eip = 0x49f55du; recomp_jump(c, 0x49f55fu); return;
}
__attribute__((noinline)) void fn_0049f55f(X86 *RECOMP_CTX c) {
    {   /* 0049f55f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049f560 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049f562 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049f563 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049f566 RET */
}
__attribute__((noinline)) void fn_0049f567(X86 *RECOMP_CTX c) {
    {   /* 0049f567 FCOMP float ptr [ESI] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[6]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f569 FNSTSW AX */
    {   /* 0049f56b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49f56eu; recomp_jump(c, 0x49f6fdu); return; }  /* 0049f56e JNP 0x49f6fd */
    c->eip = 0x49f56eu; recomp_jump(c, 0x49f574u); return;
}
__attribute__((noinline)) void fn_0049f574(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[7]));  /* 0049f574 FLD float ptr [EDI] */
    {   /* 0049f576 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f57a FNSTSW AX */
    {   /* 0049f57c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49f57fu; recomp_jump(c, 0x49f6fdu); return; }  /* 0049f57f JNP 0x49f6fd */
    c->eip = 0x49f57fu; recomp_jump(c, 0x49f585u); return;
}
__attribute__((noinline)) void fn_0049f585(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0049f585 FLD float ptr [EDX + 0x4] */
    {   /* 0049f588 FSUB float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0049f58b FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0049f58f FLD float ptr [ESI + 0x4] */
    {   /* 0049f592 FSUB float ptr [EDI + 0x4] */
        double v_ = (double)rdf32((c->r[7] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0049f595 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0049f599 FLD float ptr [ESP + 0xc] */
    {   /* 0049f59d FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f5a3 FNSTSW AX */
    {   /* 0049f5a5 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49f5a8u; recomp_jump(c, 0x49f5b6u); return; }  /* 0049f5a8 JP 0x49f5b6 */
    c->eip = 0x49f5a8u; recomp_jump(c, 0x49f5aau); return;
}
__attribute__((noinline)) void fn_0049f5aa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[2] + 0x4u));  /* 0049f5aa MOV EDX,dword ptr [EDX + 0x4] */
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0049f5ad FLD float ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0049f5b0 MOV dword ptr [ESP + 0x1c],EDX */
    c->eip = 0x49f5b4u; recomp_jump(c, 0x49f5c0u); return;  /* 0049f5b4 JMP 0x49f5c0 */
}
__attribute__((noinline)) void fn_0049f5b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0049f5b6 MOV EAX,dword ptr [ECX + 0x4] */
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0049f5b9 FLD float ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0049f5bc MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x49f5bcu; recomp_jump(c, 0x49f5c0u); return;
}
__attribute__((noinline)) void fn_0049f5c0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0049f5c0 FLD float ptr [ESP + 0x10] */
    {   /* 0049f5c4 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f5ca FNSTSW AX */
    {   /* 0049f5cc TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f5cfu; recomp_jump(c, 0x49f5f5u); return; }  /* 0049f5cf JNE 0x49f5f5 */
    c->eip = 0x49f5cfu; recomp_jump(c, 0x49f5d1u); return;
}
__attribute__((noinline)) void fn_0049f5d1(X86 *RECOMP_CTX c) {
    {   /* 0049f5d1 FCOMP float ptr [EDI + 0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[7] + 0x4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f5d4 FNSTSW AX */
    {   /* 0049f5d6 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49f5d9u; recomp_jump(c, 0x49f6fdu); return; }  /* 0049f5d9 JNP 0x49f6fd */
    c->eip = 0x49f5d9u; recomp_jump(c, 0x49f5dfu); return;
}
__attribute__((noinline)) void fn_0049f5df(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0049f5df FLD float ptr [ESI + 0x4] */
    {   /* 0049f5e2 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f5e6 FNSTSW AX */
    {   /* 0049f5e8 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49f5ebu; recomp_jump(c, 0x49f615u); return; }  /* 0049f5eb JP 0x49f615 */
    c->eip = 0x49f5ebu; recomp_jump(c, 0x49f5edu); return;
}
__attribute__((noinline)) void fn_0049f5ed(X86 *RECOMP_CTX c) {
    {   /* 0049f5ed POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049f5ee XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049f5f0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049f5f1 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049f5f4 RET */
}
__attribute__((noinline)) void fn_0049f5f5(X86 *RECOMP_CTX c) {
    {   /* 0049f5f5 FCOMP float ptr [ESI + 0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f5f8 FNSTSW AX */
    {   /* 0049f5fa TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49f5fdu; recomp_jump(c, 0x49f6fdu); return; }  /* 0049f5fd JNP 0x49f6fd */
    c->eip = 0x49f5fdu; recomp_jump(c, 0x49f603u); return;
}
__attribute__((noinline)) void fn_0049f603(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x4u)));  /* 0049f603 FLD float ptr [EDI + 0x4] */
    {   /* 0049f606 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f60a FNSTSW AX */
    {   /* 0049f60c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49f60fu; recomp_jump(c, 0x49f6fdu); return; }  /* 0049f60f JNP 0x49f6fd */
    c->eip = 0x49f60fu; recomp_jump(c, 0x49f615u); return;
}
__attribute__((noinline)) void fn_0049f615(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[1]));  /* 0049f615 FLD float ptr [ECX] */
    {   /* 0049f617 FSUB float ptr [ESI] */
        double v_ = (double)rdf32(c->r[6]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0049f619 FLD float ptr [ECX + 0x4] */
    {   /* 0049f61c FSUB float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0049f62f FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 0049f631 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0049f635 FLD float ptr [ESP + 0x8] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0049f639 FMUL ST1 */
    fpush_st(c, 2);  /* 0049f63b FLD ST2 */
    {   /* 0049f63d FMUL float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0049f641 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 0049f643 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0049f647 FXCH ST0,ST1 */
    {   /* 0049f649 FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fxch(c, 1);  /* 0049f64d FXCH ST0,ST1 */
    {   /* 0049f64f FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0049f653 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 0049f655 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0049f65b FLD float ptr [ESP + 0x1c] */
    {   /* 0049f65f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f661 FNSTSW AX */
    {   /* 0049f663 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49f666u; recomp_jump(c, 0x49f672u); return; }  /* 0049f666 JP 0x49f672 */
    c->eip = 0x49f666u; recomp_jump(c, 0x49f668u); return;
}
__attribute__((noinline)) void fn_0049f668(X86 *RECOMP_CTX c) {
    {   /* 0049f668 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    fdrop(c);  /* 0049f669 FSTP ST0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049f66b MOV AL,0x1 */
    {   /* 0049f66d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049f66e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049f671 RET */
}
__attribute__((noinline)) void fn_0049f672(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0049f672 FLD float ptr [ESP + 0x1c] */
    {   /* 0049f676 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f67c FNSTSW AX */
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0049f67e FCOM float ptr [0xa60f94] */
    {   /* 0049f684 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f687 FNSTSW AX */
    if (!c->eflags_zf) { c->eip = 0x49f689u; recomp_jump(c, 0x49f6c3u); return; }  /* 0049f689 JNE 0x49f6c3 */
    c->eip = 0x49f689u; recomp_jump(c, 0x49f68bu); return;
}
__attribute__((noinline)) void fn_0049f68b(X86 *RECOMP_CTX c) {
    {   /* 0049f68b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49f68eu; recomp_jump(c, 0x49f6fbu); return; }  /* 0049f68e JNP 0x49f6fb */
    c->eip = 0x49f68eu; recomp_jump(c, 0x49f690u); return;
}
__attribute__((noinline)) void fn_0049f690(X86 *RECOMP_CTX c) {
    {   /* 0049f690 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f694 FNSTSW AX */
    {   /* 0049f696 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f699u; recomp_jump(c, 0x49f6fdu); return; }  /* 0049f699 JE 0x49f6fd */
    c->eip = 0x49f699u; recomp_jump(c, 0x49f69bu); return;
}
__attribute__((noinline)) void fn_0049f69b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0049f69b FLD float ptr [ESP + 0x8] */
    {   /* 0049f69f FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f6a5 FNSTSW AX */
    {   /* 0049f6a7 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49f6aau; recomp_jump(c, 0x49f6fdu); return; }  /* 0049f6aa JNP 0x49f6fd */
    c->eip = 0x49f6aau; recomp_jump(c, 0x49f6acu); return;
}
__attribute__((noinline)) void fn_0049f6ac(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0049f6ac FLD float ptr [ESP + 0x8] */
    {   /* 0049f6b0 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f6b4 FNSTSW AX */
    {   /* 0049f6b6 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f6b9u; recomp_jump(c, 0x49f6f3u); return; }  /* 0049f6b9 JNE 0x49f6f3 */
    c->eip = 0x49f6b9u; recomp_jump(c, 0x49f6bbu); return;
}
__attribute__((noinline)) void fn_0049f6bb(X86 *RECOMP_CTX c) {
    {   /* 0049f6bb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049f6bc XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049f6be POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049f6bf ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049f6c2 RET */
}
__attribute__((noinline)) void fn_0049f6c3(X86 *RECOMP_CTX c) {
    {   /* 0049f6c3 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f6c6u; recomp_jump(c, 0x49f6fbu); return; }  /* 0049f6c6 JE 0x49f6fb */
    c->eip = 0x49f6c6u; recomp_jump(c, 0x49f6c8u); return;
}
__attribute__((noinline)) void fn_0049f6c8(X86 *RECOMP_CTX c) {
    {   /* 0049f6c8 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f6cc FNSTSW AX */
    {   /* 0049f6ce TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49f6d1u; recomp_jump(c, 0x49f6fdu); return; }  /* 0049f6d1 JNP 0x49f6fd */
    c->eip = 0x49f6d1u; recomp_jump(c, 0x49f6d3u); return;
}
__attribute__((noinline)) void fn_0049f6d3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0049f6d3 FLD float ptr [ESP + 0x8] */
    {   /* 0049f6d7 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f6dd FNSTSW AX */
    {   /* 0049f6df TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f6e2u; recomp_jump(c, 0x49f6fdu); return; }  /* 0049f6e2 JE 0x49f6fd */
    c->eip = 0x49f6e2u; recomp_jump(c, 0x49f6e4u); return;
}
__attribute__((noinline)) void fn_0049f6e4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0049f6e4 FLD float ptr [ESP + 0x8] */
    {   /* 0049f6e8 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f6ec FNSTSW AX */
    {   /* 0049f6ee TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49f6f1u; recomp_jump(c, 0x49f6fdu); return; }  /* 0049f6f1 JNP 0x49f6fd */
    c->eip = 0x49f6f1u; recomp_jump(c, 0x49f6f3u); return;
}
__attribute__((noinline)) void fn_0049f6f3(X86 *RECOMP_CTX c) {
    {   /* 0049f6f3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049f6f4 MOV AL,0x1 */
    {   /* 0049f6f6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049f6f7 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049f6fa RET */
}
__attribute__((noinline)) void fn_0049f6fb(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0049f6fb FSTP ST0 */
    c->eip = 0x49f6fbu; recomp_jump(c, 0x49f6fdu); return;
}
__attribute__((noinline)) void fn_0049f6fd(X86 *RECOMP_CTX c) {
    {   /* 0049f6fd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049f6fe XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049f700 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049f701 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049f704 RET */
}
__attribute__((noinline)) void fn_0049f710(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0049f710 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0049f714 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f716u; recomp_jump(c, 0x49f721u); return; }  /* 0049f716 JNE 0x49f721 */
    c->eip = 0x49f716u; recomp_jump(c, 0x49f718u); return;
}
__attribute__((noinline)) void fn_0049f718(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0049f718 FLD float ptr [0x9f0cd8] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049f71e RET 0x4 */
}
__attribute__((noinline)) void fn_0049f721(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[1]));  /* 0049f721 FLD float ptr [ECX] */
    {   /* 0049f723 FSUB float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0049f725 FLD float ptr [ECX + 0x4] */
    {   /* 0049f728 FSUB float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0049f72b FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0049f72d FMUL ST1 */
    fpush_st(c, 2);  /* 0049f72f FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0049f731 FMUL ST3 */
    {   /* 0049f733 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0049f735 FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    fdrop(c);  /* 0049f737 FSTP ST0 */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0049f739 FSQRT */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049f73b RET 0x4 */
}
__attribute__((noinline)) void fn_0049f740(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0049f740 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 0049f744 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f746u; recomp_jump(c, 0x49f76du); return; }  /* 0049f746 JE 0x49f76d */
    c->eip = 0x49f746u; recomp_jump(c, 0x49f748u); return;
}
__attribute__((noinline)) void fn_0049f748(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x8u)));  /* 0049f748 FLD float ptr [ECX + 0x8] */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0049f74b FLD float ptr [ESP + 0x8] */
    {   /* 0049f74f FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0049f751 FLD float ptr [ESP + 0x8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f755 FNSTSW AX */
    {   /* 0049f757 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f75au; recomp_jump(c, 0x49f772u); return; }  /* 0049f75a JNE 0x49f772 */
    c->eip = 0x49f75au; recomp_jump(c, 0x49f75cu); return;
}
__attribute__((noinline)) void fn_0049f75c(X86 *RECOMP_CTX c) {
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0049f75c FSUB ST1 */
    {   /* 0049f75e FCOMP float ptr [0x9ebf1c] */
        fcom(c, ST(c, 0), (double)rdf32(0x9ebf1cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f764 FNSTSW AX */
    fdrop(c);  /* 0049f766 FSTP ST0 */
    {   /* 0049f768 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49f76bu; recomp_jump(c, 0x49f783u); return; }  /* 0049f76b JNP 0x49f783 */
    c->eip = 0x49f76bu; recomp_jump(c, 0x49f76du); return;
}
__attribute__((noinline)) void fn_0049f76d(X86 *RECOMP_CTX c) {
    {   /* 0049f76d XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049f76f RET 0x8 */
}
__attribute__((noinline)) void fn_0049f772(X86 *RECOMP_CTX c) {
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 0049f772 FSUBR ST1 */
    {   /* 0049f774 FCOMP float ptr [0x9ebf1c] */
        fcom(c, ST(c, 0), (double)rdf32(0x9ebf1cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049f77a FNSTSW AX */
    fdrop(c);  /* 0049f77c FSTP ST0 */
    {   /* 0049f77e TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49f781u; recomp_jump(c, 0x49f76du); return; }  /* 0049f781 JP 0x49f76d */
    c->eip = 0x49f781u; recomp_jump(c, 0x49f783u); return;
}
__attribute__((noinline)) void fn_0049f783(X86 *RECOMP_CTX c) {
    {   /* 0049f783 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[2];  /* 0049f784 MOV ECX,EDX */
    {   /* 0049f786 CALL 0x49f390 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f78bu);
        recomp_call(c, 0x49f390u);
    }
    c->eip = 0x49f786u; recomp_jump(c, 0x49f78bu); return;
}
__attribute__((noinline)) void fn_0049f78b(X86 *RECOMP_CTX c) {
    {   /* 0049f78b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f78du; recomp_jump(c, 0x49f76du); return; }  /* 0049f78d JE 0x49f76d */
    c->eip = 0x49f78du; recomp_jump(c, 0x49f78fu); return;
}
__attribute__((noinline)) void fn_0049f78f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049f78f MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049f791 RET 0x8 */
}
__attribute__((noinline)) void fn_0049f7a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x20u));  /* 0049f7a0 MOV EAX,dword ptr [ECX + 0x20] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049f7a3 RET */
}
__attribute__((noinline)) void fn_0049f7b0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0049f7b0 MOV DL,byte ptr [ESP + 0x4] */
    c->r[0] = c->r[1];  /* 0049f7b4 MOV EAX,ECX */
    wr8((c->r[0] + 0xcu), (uint8_t)((uint8_t)c->r[2]));  /* 0049f7b6 MOV byte ptr [EAX + 0xc],DL */
    c->r[2] = 0x7f7fffffu;  /* 0049f7b9 MOV EDX,0x7f7fffff */
    {   /* 0049f7be XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[2]));  /* 0049f7c0 MOV dword ptr [EAX + 0x14],EDX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[2]));  /* 0049f7c3 MOV dword ptr [EAX + 0x10],EDX */
    c->r[2] = 0xff7fffffu;  /* 0049f7c6 MOV EDX,0xff7fffff */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0049f7cb MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0049f7cd MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0x20u), (uint32_t)(0x400u));  /* 0049f7d0 MOV dword ptr [EAX + 0x20],0x400 */
    wr32((c->r[0] + 0x24u), (uint32_t)(c->r[1]));  /* 0049f7d7 MOV dword ptr [EAX + 0x24],ECX */
    wr32((c->r[0] + 0x1cu), (uint32_t)(c->r[2]));  /* 0049f7da MOV dword ptr [EAX + 0x1c],EDX */
    wr32((c->r[0] + 0x18u), (uint32_t)(c->r[2]));  /* 0049f7dd MOV dword ptr [EAX + 0x18],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0049f7e0 MOV dword ptr [EAX + 0x8],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049f7e3 RET 0x4 */
}
__attribute__((noinline)) void fn_0049f7f0(X86 *RECOMP_CTX c) {
    {   /* 0049f7f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f7f2 PUSH 0x978f3b */
        uint32_t v_ = 0x978f3bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0049f7f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049f7fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049f7fe MOV dword ptr FS:[0x0],ESP */
    {   /* 0049f805 SUB ESP,0x14 */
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
    {   /* 0049f808 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f809 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049f80a MOV ESI,ECX */
    {   /* 0049f80c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x20u);  /* 0049f80e LEA EAX,dword ptr [ESI + 0x20] */
    {   /* 0049f811 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f812 PUSH 0x494c5052 */
        uint32_t v_ = 0x494c5052u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f817 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f81cu);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x49f817u; recomp_jump(c, 0x49f81cu); return;
}
__attribute__((noinline)) void fn_0049f81c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0049f81c MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0049f81f XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049f821 ADD ESP,0xc */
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
    {   /* 0049f824 CMP EAX,EBP */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0049f826 MOV dword ptr [ESP + 0x8],ESI */
    if (!c->eflags_zf) { c->eip = 0x49f82au; recomp_jump(c, 0x49f834u); return; }  /* 0049f82a JNE 0x49f834 */
    c->eip = 0x49f82au; recomp_jump(c, 0x49f82cu); return;
}
__attribute__((noinline)) void fn_0049f82c(X86 *RECOMP_CTX c) {
    {   /* 0049f82c CMP dword ptr [ESI],EBP */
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
    if (c->eflags_zf) { c->eip = 0x49f82eu; recomp_jump(c, 0x49f929u); return; }  /* 0049f82e JE 0x49f929 */
    c->eip = 0x49f82eu; recomp_jump(c, 0x49f834u); return;
}
__attribute__((noinline)) void fn_0049f834(X86 *RECOMP_CTX c) {
    {   /* 0049f834 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f835 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f836 PUSH 0x10000 */
        uint32_t v_ = 0x10000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x400u));  /* 0049f83b MOV dword ptr [ESP + 0x18],0x400 */
    {   /* 0049f843 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f848u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49f843u; recomp_jump(c, 0x49f848u); return;
}
__attribute__((noinline)) void fn_0049f848(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0049f848 MOV EDI,EAX */
    {   /* 0049f84a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 0049f84d MOV dword ptr [ESP + 0x20],EDI */
    {   /* 0049f851 CMP EDI,EBP */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 0049f853 MOV dword ptr [ESP + 0x2c],EBP */
    if (c->eflags_zf) { c->eip = 0x49f857u; recomp_jump(c, 0x49f86du); return; }  /* 0049f857 JE 0x49f86d */
    c->eip = 0x49f857u; recomp_jump(c, 0x49f859u); return;
}
__attribute__((noinline)) void fn_0049f859(X86 *RECOMP_CTX c) {
    {   /* 0049f859 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f85e PUSH 0x2000 */
        uint32_t v_ = 0x2000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f863 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f865 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f866 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f86bu);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x49f866u; recomp_jump(c, 0x49f86bu); return;
}
__attribute__((noinline)) void fn_0049f86b(X86 *RECOMP_CTX c) {
    c->eip = 0x49f86bu; recomp_jump(c, 0x49f86fu); return;  /* 0049f86b JMP 0x49f86f */
}
__attribute__((noinline)) void fn_0049f86d(X86 *RECOMP_CTX c) {
    {   /* 0049f86d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49f86du; recomp_jump(c, 0x49f86fu); return;
}
__attribute__((noinline)) void fn_0049f86f(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x2cu), (uint32_t)(0xffffffffu));  /* 0049f86f MOV dword ptr [ESP + 0x2c],0xffffffff */
    c->r[3] = c->r[7];  /* 0049f877 MOV EBX,EDI */
    c->r[1] = 0x400u;  /* 0049f879 MOV ECX,0x400 */
    c->r[0] = 0x10000u;  /* 0049f87e MOV EAX,0x10000 */
    c->eip = 0x49f883u; recomp_jump(c, 0x49f890u); return;  /* 0049f883 JMP 0x49f890 */
}
__attribute__((noinline)) void fn_0049f885(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0049f885 MOV ESI,dword ptr [ESP + 0x10] */
    c->r[4] = c->r[4];  /* 0049f889 LEA ESP,dword ptr [ESP] */
    c->eip = 0x49f889u; recomp_jump(c, 0x49f890u); return;
}
__attribute__((noinline)) void fn_0049f890(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0049f890 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 0049f893 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f895u; recomp_jump(c, 0x49f89cu); return; }  /* 0049f895 JNE 0x49f89c */
    c->eip = 0x49f895u; recomp_jump(c, 0x49f897u); return;
}
__attribute__((noinline)) void fn_0049f897(X86 *RECOMP_CTX c) {
    {   /* 0049f897 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x49f89au; recomp_jump(c, 0x49f904u); return; }  /* 0049f89a JE 0x49f904 */
    c->eip = 0x49f89au; recomp_jump(c, 0x49f89cu); return;
}
__attribute__((noinline)) void fn_0049f89c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0049f89c MOV EDX,dword ptr [ESI] */
    c->r[7] = rd32(c->r[2]);  /* 0049f89e MOV EDI,dword ptr [EDX] */
    wr32((c->r[3] + c->r[5] * 8u), (uint32_t)(c->r[7]));  /* 0049f8a0 MOV dword ptr [EBX + EBP*0x8],EDI */
    c->r[2] = rd32((c->r[2] + 0x4u));  /* 0049f8a3 MOV EDX,dword ptr [EDX + 0x4] */
    wr32((c->r[3] + c->r[5] * 8u + 0x4u), (uint32_t)(c->r[2]));  /* 0049f8a6 MOV dword ptr [EBX + EBP*0x8 + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0049f8aa MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0049f8ae INC EBP */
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
    {   /* 0049f8af CMP EBP,EDX */
        uint32_t a_ = c->r[5], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x49f8b1u; recomp_jump(c, 0x49f8f9u); return; }  /* 0049f8b1 JB 0x49f8f9 */
    c->eip = 0x49f8b1u; recomp_jump(c, 0x49f8b3u); return;
}
__attribute__((noinline)) void fn_0049f8b3(X86 *RECOMP_CTX c) {
    {   /* 0049f8b3 ADD EAX,0x10000 */
        uint32_t a_ = c->r[0], b_ = 0x10000u;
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
    {   /* 0049f8b8 ADD ECX,0x400 */
        uint32_t a_ = c->r[1], b_ = 0x400u;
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
    c->r[6] = c->r[3];  /* 0049f8be MOV ESI,EBX */
    {   /* 0049f8c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0049f8c1 MOV dword ptr [ESP + 0x24],EAX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0049f8c5 MOV dword ptr [ESP + 0x20],ECX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0049f8c9 MOV dword ptr [ESP + 0x18],ECX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 0049f8cd MOV dword ptr [ESP + 0x1c],ESI */
    {   /* 0049f8d1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f8d6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49f8d1u; recomp_jump(c, 0x49f8d6u); return;
}
__attribute__((noinline)) void fn_0049f8d6(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0049f8d6 MOV EBX,EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0049f8d8 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = (c->r[5] + c->r[5]);  /* 0049f8dc LEA ECX,dword ptr [EBP + EBP*0x1] */
    c->r[7] = c->r[3];  /* 0049f8e0 MOV EDI,EBX */
    {   /* 0049f8e2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    rep_movsd(c);  /* 0049f8e3 MOVSD.REP */
    {   /* 0049f8e5 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f8eau);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49f8e5u; recomp_jump(c, 0x49f8eau); return;
}
__attribute__((noinline)) void fn_0049f8ea(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0049f8ea MOV ESI,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0049f8ee MOV ECX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0049f8f2 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0049f8f6 ADD ESP,0x8 */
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
    c->eip = 0x49f8f6u; recomp_jump(c, 0x49f8f9u); return;
}
__attribute__((noinline)) void fn_0049f8f9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0049f8f9 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0049f8fc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0049f8fe MOV dword ptr [ESP + 0x10],ESI */
    if (!c->eflags_zf) { c->eip = 0x49f902u; recomp_jump(c, 0x49f885u); return; }  /* 0049f902 JNE 0x49f885 */
    c->eip = 0x49f902u; recomp_jump(c, 0x49f904u); return;
}
__attribute__((noinline)) void fn_0049f904(X86 *RECOMP_CTX c) {
    {   /* 0049f904 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f906u; recomp_jump(c, 0x49f91eu); return; }  /* 0049f906 JE 0x49f91e */
    c->eip = 0x49f906u; recomp_jump(c, 0x49f908u); return;
}
__attribute__((noinline)) void fn_0049f908(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5] * 8u;  /* 0049f908 LEA ECX,dword ptr [EBP*0x8] */
    {   /* 0049f90f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f910 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f911 PUSH 0x444c5052 */
        uint32_t v_ = 0x444c5052u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f916 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f91bu);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x49f916u; recomp_jump(c, 0x49f91bu); return;
}
__attribute__((noinline)) void fn_0049f91b(X86 *RECOMP_CTX c) {
    {   /* 0049f91b ADD ESP,0xc */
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
    c->eip = 0x49f91bu; recomp_jump(c, 0x49f91eu); return;
}
__attribute__((noinline)) void fn_0049f91e(X86 *RECOMP_CTX c) {
    {   /* 0049f91e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f91f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f924u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49f91fu; recomp_jump(c, 0x49f924u); return;
}
__attribute__((noinline)) void fn_0049f924(X86 *RECOMP_CTX c) {
    {   /* 0049f924 ADD ESP,0x4 */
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
    {   /* 0049f927 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049f928 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x49f928u; recomp_jump(c, 0x49f929u); return;
}
__attribute__((noinline)) void fn_0049f929(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0049f929 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0049f92d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049f92e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049f92f MOV dword ptr FS:[0x0],ECX */
    {   /* 0049f936 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049f939 RET */
}
__attribute__((noinline)) void fn_0049f940(X86 *RECOMP_CTX c) {
    {   /* 0049f940 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f942 PUSH 0x978f26 */
        uint32_t v_ = 0x978f26u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0049f947 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049f94d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049f94e MOV dword ptr FS:[0x0],ESP */
    {   /* 0049f955 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f956 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0049f957 MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 0049f95b TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049f95d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049f95e MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x49f960u; recomp_jump(c, 0x49fac3u); return; }  /* 0049f960 JE 0x49fac3 */
    c->eip = 0x49f960u; recomp_jump(c, 0x49f966u); return;
}
__attribute__((noinline)) void fn_0049f966(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0049f966 MOV ECX,EBP */
    {   /* 0049f968 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f96du);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x49f968u; recomp_jump(c, 0x49f96du); return;
}
__attribute__((noinline)) void fn_0049f96d(X86 *RECOMP_CTX c) {
    {   /* 0049f96d CMP EAX,0x444c5052 */
        uint32_t a_ = c->r[0], b_ = 0x444c5052u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49f972u; recomp_jump(c, 0x49fac3u); return; }  /* 0049f972 JNE 0x49fac3 */
    c->eip = 0x49f972u; recomp_jump(c, 0x49f978u); return;
}
__attribute__((noinline)) void fn_0049f978(X86 *RECOMP_CTX c) {
    {   /* 0049f978 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x254u));  /* 0049f979 MOV EBX,dword ptr [EBP + 0x254] */
    {   /* 0049f97f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[3];  /* 0049f980 MOV EDI,EBX */
    c->r[7] = shr32_f(c, c->r[7], 0x3u);  /* 0049f982 SHR EDI,0x3 */
    {   /* 0049f985 TEST BL,0x7 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x7u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f988u; recomp_jump(c, 0x49f9b2u); return; }  /* 0049f988 JE 0x49f9b2 */
    c->eip = 0x49f988u; recomp_jump(c, 0x49f98au); return;
}
__attribute__((noinline)) void fn_0049f98a(X86 *RECOMP_CTX c) {
    {   /* 0049f98a ADD EBP,0x1c */
        uint32_t a_ = c->r[5], b_ = 0x1cu;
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
    {   /* 0049f98d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f98e PUSH 0x9fc1d8 */
        uint32_t v_ = 0x9fc1d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f993 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f998u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x49f993u; recomp_jump(c, 0x49f998u); return;
}
__attribute__((noinline)) void fn_0049f998(X86 *RECOMP_CTX c) {
    {   /* 0049f998 ADD ESP,0x8 */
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
    c->eip = 0x49f998u; recomp_jump(c, 0x49f99bu); return;
}
__attribute__((noinline)) void fn_0049f99b(X86 *RECOMP_CTX c) {
    {   /* 0049f99b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049f99c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049f99d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049f99e XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049f9a0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0049f9a1 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049f9a5 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049f9ac ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049f9af RET 0x4 */
}
__attribute__((noinline)) void fn_0049f9b2(X86 *RECOMP_CTX c) {
    {   /* 0049f9b2 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f9b4u; recomp_jump(c, 0x49f99bu); return; }  /* 0049f9b4 JE 0x49f99b */
    c->eip = 0x49f9b4u; recomp_jump(c, 0x49f9b6u); return;
}
__attribute__((noinline)) void fn_0049f9b6(X86 *RECOMP_CTX c) {
    {   /* 0049f9b6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f9b8u; recomp_jump(c, 0x49f99bu); return; }  /* 0049f9b8 JE 0x49f99b */
    c->eip = 0x49f9b8u; recomp_jump(c, 0x49f9bau); return;
}
__attribute__((noinline)) void fn_0049f9ba(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7] * 8u;  /* 0049f9ba LEA EAX,dword ptr [EDI*0x8] */
    {   /* 0049f9c1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f9c2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f9c7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49f9c2u; recomp_jump(c, 0x49f9c7u); return;
}
__attribute__((noinline)) void fn_0049f9c7(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0049f9c7 MOV EBP,EAX */
    {   /* 0049f9c9 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0049f9cc MOV dword ptr [ESP + 0x10],EBP */
    {   /* 0049f9d0 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0049f9d2 MOV dword ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x49f9dau; recomp_jump(c, 0x49f9ecu); return; }  /* 0049f9da JE 0x49f9ec */
    c->eip = 0x49f9dau; recomp_jump(c, 0x49f9dcu); return;
}
__attribute__((noinline)) void fn_0049f9dc(X86 *RECOMP_CTX c) {
    {   /* 0049f9dc PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f9e1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f9e2 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f9e4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f9e5 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f9eau);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x49f9e5u; recomp_jump(c, 0x49f9eau); return;
}
__attribute__((noinline)) void fn_0049f9ea(X86 *RECOMP_CTX c) {
    c->eip = 0x49f9eau; recomp_jump(c, 0x49f9eeu); return;  /* 0049f9ea JMP 0x49f9ee */
}
__attribute__((noinline)) void fn_0049f9ec(X86 *RECOMP_CTX c) {
    {   /* 0049f9ec XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49f9ecu; recomp_jump(c, 0x49f9eeu); return;
}
__attribute__((noinline)) void fn_0049f9ee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0049f9ee MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0049f9f2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f9f3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 0049f9f4 MOV dword ptr [ESP + 0x24],0xffffffff */
    {   /* 0049f9fc CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49fa01u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x49f9fcu; recomp_jump(c, 0x49fa01u); return;
}
__attribute__((noinline)) void fn_0049fa01(X86 *RECOMP_CTX c) {
    {   /* 0049fa01 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x24u), (uint32_t)(0x0u));  /* 0049fa03 MOV dword ptr [ESI + 0x24],0x0 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x49fa0au; recomp_jump(c, 0x49faa3u); return; }  /* 0049fa0a JBE 0x49faa3 */
    c->eip = 0x49fa0au; recomp_jump(c, 0x49fa10u); return;
}
__attribute__((noinline)) void fn_0049fa10(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[5];  /* 0049fa10 MOV EBX,EBP */
    c->eip = 0x49fa10u; recomp_jump(c, 0x49fa12u); return;
}
__attribute__((noinline)) void fn_0049fa12(X86 *RECOMP_CTX c) {
    {   /* 0049fa12 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fa14 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49fa19u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49fa14u; recomp_jump(c, 0x49fa19u); return;
}
__attribute__((noinline)) void fn_0049fa19(X86 *RECOMP_CTX c) {
    {   /* 0049fa19 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0049fa1c MOV dword ptr [ESP + 0x24],EAX */
    {   /* 0049fa20 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x1u));  /* 0049fa22 MOV dword ptr [ESP + 0x1c],0x1 */
    if (c->eflags_zf) { c->eip = 0x49fa2au; recomp_jump(c, 0x49fa38u); return; }  /* 0049fa2a JE 0x49fa38 */
    c->eip = 0x49fa2au; recomp_jump(c, 0x49fa2cu); return;
}
__attribute__((noinline)) void fn_0049fa2c(X86 *RECOMP_CTX c) {
    {   /* 0049fa2c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0049fa2d MOV ECX,EAX */
    {   /* 0049fa2f CALL 0x49f370 */
        c->r[4] -= 4; wr32(c->r[4], 0x49fa34u);
        recomp_call(c, 0x49f370u);
    }
    c->eip = 0x49fa2fu; recomp_jump(c, 0x49fa34u); return;
}
__attribute__((noinline)) void fn_0049fa34(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0049fa34 MOV ECX,EAX */
    c->eip = 0x49fa36u; recomp_jump(c, 0x49fa3au); return;  /* 0049fa36 JMP 0x49fa3a */
}
__attribute__((noinline)) void fn_0049fa38(X86 *RECOMP_CTX c) {
    {   /* 0049fa38 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49fa38u; recomp_jump(c, 0x49fa3au); return;
}
__attribute__((noinline)) void fn_0049fa3a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[1]));  /* 0049fa3a FLD float ptr [ECX] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0049fa3c MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 0049fa44 FCOMP float ptr [ESI + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fa47 FNSTSW AX */
    {   /* 0049fa49 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49fa4cu; recomp_jump(c, 0x49fa53u); return; }  /* 0049fa4c JP 0x49fa53 */
    c->eip = 0x49fa4cu; recomp_jump(c, 0x49fa4eu); return;
}
__attribute__((noinline)) void fn_0049fa4e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0049fa4e MOV EDX,dword ptr [ECX] */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[2]));  /* 0049fa50 MOV dword ptr [ESI + 0x10],EDX */
    c->eip = 0x49fa50u; recomp_jump(c, 0x49fa53u); return;
}
__attribute__((noinline)) void fn_0049fa53(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0049fa53 FLD float ptr [ECX + 0x4] */
    {   /* 0049fa56 FCOMP float ptr [ESI + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fa59 FNSTSW AX */
    {   /* 0049fa5b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49fa5eu; recomp_jump(c, 0x49fa66u); return; }  /* 0049fa5e JP 0x49fa66 */
    c->eip = 0x49fa5eu; recomp_jump(c, 0x49fa60u); return;
}
__attribute__((noinline)) void fn_0049fa60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0049fa60 MOV EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0049fa63 MOV dword ptr [ESI + 0x14],EAX */
    c->eip = 0x49fa63u; recomp_jump(c, 0x49fa66u); return;
}
__attribute__((noinline)) void fn_0049fa66(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[1]));  /* 0049fa66 FLD float ptr [ECX] */
    {   /* 0049fa68 FCOMP float ptr [ESI + 0x18] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x18u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fa6b FNSTSW AX */
    {   /* 0049fa6d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fa70u; recomp_jump(c, 0x49fa77u); return; }  /* 0049fa70 JNE 0x49fa77 */
    c->eip = 0x49fa70u; recomp_jump(c, 0x49fa72u); return;
}
__attribute__((noinline)) void fn_0049fa72(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0049fa72 MOV EDX,dword ptr [ECX] */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[2]));  /* 0049fa74 MOV dword ptr [ESI + 0x18],EDX */
    c->eip = 0x49fa74u; recomp_jump(c, 0x49fa77u); return;
}
__attribute__((noinline)) void fn_0049fa77(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0049fa77 FLD float ptr [ECX + 0x4] */
    {   /* 0049fa7a FCOMP float ptr [ESI + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fa7d FNSTSW AX */
    {   /* 0049fa7f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fa82u; recomp_jump(c, 0x49fa8au); return; }  /* 0049fa82 JNE 0x49fa8a */
    c->eip = 0x49fa82u; recomp_jump(c, 0x49fa84u); return;
}
__attribute__((noinline)) void fn_0049fa84(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0049fa84 MOV EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 0049fa87 MOV dword ptr [ESI + 0x1c],EAX */
    c->eip = 0x49fa87u; recomp_jump(c, 0x49fa8au); return;
}
__attribute__((noinline)) void fn_0049fa8a(X86 *RECOMP_CTX c) {
    {   /* 0049fa8a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049fa8b MOV ECX,ESI */
    {   /* 0049fa8d CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x49fa92u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x49fa8du; recomp_jump(c, 0x49fa92u); return;
}
__attribute__((noinline)) void fn_0049fa92(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 0049fa92 MOV EDX,dword ptr [ESI + 0x24] */
    {   /* 0049fa95 INC EDX */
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
    {   /* 0049fa96 ADD EBX,0x8 */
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
    {   /* 0049fa99 DEC EDI */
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
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[2]));  /* 0049fa9a MOV dword ptr [ESI + 0x24],EDX */
    if (!c->eflags_zf) { c->eip = 0x49fa9du; recomp_jump(c, 0x49fa12u); return; }  /* 0049fa9d JNE 0x49fa12 */
    c->eip = 0x49fa9du; recomp_jump(c, 0x49faa3u); return;
}
__attribute__((noinline)) void fn_0049faa3(X86 *RECOMP_CTX c) {
    {   /* 0049faa3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049faa4 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49faa9u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49faa4u; recomp_jump(c, 0x49faa9u); return;
}
__attribute__((noinline)) void fn_0049faa9(X86 *RECOMP_CTX c) {
    {   /* 0049faa9 ADD ESP,0x4 */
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
    {   /* 0049faac POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049faad POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049faae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049faaf MOV AL,0x1 */
    {   /* 0049fab1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0049fab2 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049fab6 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049fabd ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049fac0 RET 0x4 */
}
__attribute__((noinline)) void fn_0049fac3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0049fac3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0049fac7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049fac8 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049faca POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049facb MOV dword ptr FS:[0x0],ECX */
    {   /* 0049fad2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049fad5 RET 0x4 */
}
__attribute__((noinline)) void fn_0049fae0(X86 *RECOMP_CTX c) {
    {   /* 0049fae0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049fae1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0049fae3 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 0049fae6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x49fae8u; recomp_jump(c, 0x49fb37u); return; }  /* 0049fae8 JBE 0x49fb37 */
    c->eip = 0x49fae8u; recomp_jump(c, 0x49faeau); return;
}
__attribute__((noinline)) void fn_0049faea(X86 *RECOMP_CTX c) {
    {   /* 0049faea PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x49faebu; recomp_jump(c, 0x49faf0u); return;  /* 0049faeb JMP 0x49faf0 */
}
__attribute__((noinline)) void fn_0049faf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0049faf0 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0049faf3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32(c->r[6]);  /* 0049faf5 MOV EDI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x49faf7u; recomp_jump(c, 0x49fb0eu); return; }  /* 0049faf7 JE 0x49fb0e */
    c->eip = 0x49faf7u; recomp_jump(c, 0x49faf9u); return;
}
__attribute__((noinline)) void fn_0049faf9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0049faf9 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0049fafc MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32(c->r[0]);  /* 0049faff MOV EDX,dword ptr [EAX] */
    {   /* 0049fb01 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0049fb02 MOV dword ptr [ESI],EDX */
    {   /* 0049fb04 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49fb09u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49fb04u; recomp_jump(c, 0x49fb09u); return;
}
__attribute__((noinline)) void fn_0049fb09(X86 *RECOMP_CTX c) {
    {   /* 0049fb09 ADD ESP,0x4 */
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
    c->eip = 0x49fb0cu; recomp_jump(c, 0x49fb14u); return;  /* 0049fb0c JMP 0x49fb14 */
}
__attribute__((noinline)) void fn_0049fb0e(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 0049fb0e MOV dword ptr [ESI],0x0 */
    c->eip = 0x49fb0eu; recomp_jump(c, 0x49fb14u); return;
}
__attribute__((noinline)) void fn_0049fb14(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 0049fb14 MOV ECX,dword ptr [ESI + 0x24] */
    {   /* 0049fb17 DEC ECX */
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
    {   /* 0049fb18 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[1]));  /* 0049fb1a MOV dword ptr [ESI + 0x24],ECX */
    if (c->eflags_zf) { c->eip = 0x49fb1du; recomp_jump(c, 0x49fb2fu); return; }  /* 0049fb1d JE 0x49fb2f */
    c->eip = 0x49fb1du; recomp_jump(c, 0x49fb1fu); return;
}
__attribute__((noinline)) void fn_0049fb1f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0xcu))) & 0xffu);  /* 0049fb1f MOV AL,byte ptr [ESI + 0xc] */
    {   /* 0049fb22 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fb24u; recomp_jump(c, 0x49fb2fu); return; }  /* 0049fb24 JE 0x49fb2f */
    c->eip = 0x49fb24u; recomp_jump(c, 0x49fb26u); return;
}
__attribute__((noinline)) void fn_0049fb26(X86 *RECOMP_CTX c) {
    {   /* 0049fb26 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fb27 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49fb2cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49fb27u; recomp_jump(c, 0x49fb2cu); return;
}
__attribute__((noinline)) void fn_0049fb2c(X86 *RECOMP_CTX c) {
    {   /* 0049fb2c ADD ESP,0x4 */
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
    c->eip = 0x49fb2cu; recomp_jump(c, 0x49fb2fu); return;
}
__attribute__((noinline)) void fn_0049fb2f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0049fb2f MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 0049fb32 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x49fb34u; recomp_jump(c, 0x49faf0u); return; }  /* 0049fb34 JA 0x49faf0 */
    c->eip = 0x49fb34u; recomp_jump(c, 0x49fb36u); return;
}
__attribute__((noinline)) void fn_0049fb36(X86 *RECOMP_CTX c) {
    {   /* 0049fb36 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x49fb36u; recomp_jump(c, 0x49fb37u); return;
}
__attribute__((noinline)) void fn_0049fb37(X86 *RECOMP_CTX c) {
    c->r[0] = 0x7f7fffffu;  /* 0049fb37 MOV EAX,0x7f7fffff */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0049fb3c MOV dword ptr [ESI + 0x14],EAX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0049fb3f MOV dword ptr [ESI + 0x10],EAX */
    c->r[0] = 0xff7fffffu;  /* 0049fb42 MOV EAX,0xff7fffff */
    wr32((c->r[6] + 0x24u), (uint32_t)(0x0u));  /* 0049fb47 MOV dword ptr [ESI + 0x24],0x0 */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 0049fb4e MOV dword ptr [ESI + 0x1c],EAX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0049fb51 MOV dword ptr [ESI + 0x18],EAX */
    {   /* 0049fb54 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049fb55 RET */
}
__attribute__((noinline)) void fn_0049fb60(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb12cu));  /* 0049fb60 FLD float ptr [0x9fb12c] */
    fpush(c, (double)rdf32((c->r[1] + 0x10u)));  /* 0049fb66 FLD float ptr [ECX + 0x10] */
    {   /* 0049fb69 FCOMP float ptr [0x9fb12c] */
        fcom(c, ST(c, 0), (double)rdf32(0x9fb12cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fb6f FNSTSW AX */
    {   /* 0049fb71 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49fb74u; recomp_jump(c, 0x49fb80u); return; }  /* 0049fb74 JP 0x49fb80 */
    c->eip = 0x49fb74u; recomp_jump(c, 0x49fb76u); return;
}
__attribute__((noinline)) void fn_0049fb76(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0049fb76 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[1] + 0x10u)));  /* 0049fb78 FLD float ptr [ECX + 0x10] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049fb7b RET */
}
__attribute__((noinline)) void fn_0049fb80(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0049fb80 MOV EDX,dword ptr [ECX] */
    {   /* 0049fb82 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fb84u; recomp_jump(c, 0x49fb9au); return; }  /* 0049fb84 JE 0x49fb9a */
    c->eip = 0x49fb84u; recomp_jump(c, 0x49fb86u); return;
}
__attribute__((noinline)) void fn_0049fb86(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(c->r[2]));  /* 0049fb86 FCOM float ptr [EDX] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fb88 FNSTSW AX */
    {   /* 0049fb8a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fb8du; recomp_jump(c, 0x49fb93u); return; }  /* 0049fb8d JNE 0x49fb93 */
    c->eip = 0x49fb8du; recomp_jump(c, 0x49fb8fu); return;
}
__attribute__((noinline)) void fn_0049fb8f(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0049fb8f FSTP ST0 */
    fpush(c, (double)rdf32(c->r[2]));  /* 0049fb91 FLD float ptr [EDX] */
    c->eip = 0x49fb91u; recomp_jump(c, 0x49fb93u); return;
}
__attribute__((noinline)) void fn_0049fb93(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0049fb93 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0049fb96 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fb98u; recomp_jump(c, 0x49fb80u); return; }  /* 0049fb98 JNE 0x49fb80 */
    c->eip = 0x49fb98u; recomp_jump(c, 0x49fb9au); return;
}
__attribute__((noinline)) void fn_0049fb9a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049fb9a RET */
}
__attribute__((noinline)) void fn_0049fba0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fc208u));  /* 0049fba0 FLD float ptr [0x9fc208] */
    fpush(c, (double)rdf32((c->r[1] + 0x18u)));  /* 0049fba6 FLD float ptr [ECX + 0x18] */
    {   /* 0049fba9 FCOMP float ptr [0x9fc208] */
        fcom(c, ST(c, 0), (double)rdf32(0x9fc208u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fbaf FNSTSW AX */
    {   /* 0049fbb1 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fbb4u; recomp_jump(c, 0x49fbc0u); return; }  /* 0049fbb4 JNE 0x49fbc0 */
    c->eip = 0x49fbb4u; recomp_jump(c, 0x49fbb6u); return;
}
__attribute__((noinline)) void fn_0049fbb6(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0049fbb6 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[1] + 0x18u)));  /* 0049fbb8 FLD float ptr [ECX + 0x18] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049fbbb RET */
}
__attribute__((noinline)) void fn_0049fbc0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0049fbc0 MOV EDX,dword ptr [ECX] */
    {   /* 0049fbc2 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fbc4u; recomp_jump(c, 0x49fbdau); return; }  /* 0049fbc4 JE 0x49fbda */
    c->eip = 0x49fbc4u; recomp_jump(c, 0x49fbc6u); return;
}
__attribute__((noinline)) void fn_0049fbc6(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(c->r[2]));  /* 0049fbc6 FCOM float ptr [EDX] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fbc8 FNSTSW AX */
    {   /* 0049fbca TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49fbcdu; recomp_jump(c, 0x49fbd3u); return; }  /* 0049fbcd JP 0x49fbd3 */
    c->eip = 0x49fbcdu; recomp_jump(c, 0x49fbcfu); return;
}
__attribute__((noinline)) void fn_0049fbcf(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0049fbcf FSTP ST0 */
    fpush(c, (double)rdf32(c->r[2]));  /* 0049fbd1 FLD float ptr [EDX] */
    c->eip = 0x49fbd1u; recomp_jump(c, 0x49fbd3u); return;
}
__attribute__((noinline)) void fn_0049fbd3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0049fbd3 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0049fbd6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fbd8u; recomp_jump(c, 0x49fbc0u); return; }  /* 0049fbd8 JNE 0x49fbc0 */
    c->eip = 0x49fbd8u; recomp_jump(c, 0x49fbdau); return;
}
__attribute__((noinline)) void fn_0049fbda(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049fbda RET */
}
__attribute__((noinline)) void fn_0049fbe0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb12cu));  /* 0049fbe0 FLD float ptr [0x9fb12c] */
    fpush(c, (double)rdf32((c->r[1] + 0x14u)));  /* 0049fbe6 FLD float ptr [ECX + 0x14] */
    {   /* 0049fbe9 FCOMP float ptr [0x9fb12c] */
        fcom(c, ST(c, 0), (double)rdf32(0x9fb12cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fbef FNSTSW AX */
    {   /* 0049fbf1 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49fbf4u; recomp_jump(c, 0x49fc00u); return; }  /* 0049fbf4 JP 0x49fc00 */
    c->eip = 0x49fbf4u; recomp_jump(c, 0x49fbf6u); return;
}
__attribute__((noinline)) void fn_0049fbf6(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0049fbf6 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[1] + 0x14u)));  /* 0049fbf8 FLD float ptr [ECX + 0x14] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049fbfb RET */
}
__attribute__((noinline)) void fn_0049fc00(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0049fc00 MOV EDX,dword ptr [ECX] */
    {   /* 0049fc02 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fc04u; recomp_jump(c, 0x49fc1cu); return; }  /* 0049fc04 JE 0x49fc1c */
    c->eip = 0x49fc04u; recomp_jump(c, 0x49fc06u); return;
}
__attribute__((noinline)) void fn_0049fc06(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x4u)));  /* 0049fc06 FCOM float ptr [EDX + 0x4] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fc09 FNSTSW AX */
    {   /* 0049fc0b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fc0eu; recomp_jump(c, 0x49fc15u); return; }  /* 0049fc0e JNE 0x49fc15 */
    c->eip = 0x49fc0eu; recomp_jump(c, 0x49fc10u); return;
}
__attribute__((noinline)) void fn_0049fc10(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0049fc10 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0049fc12 FLD float ptr [EDX + 0x4] */
    c->eip = 0x49fc12u; recomp_jump(c, 0x49fc15u); return;
}
__attribute__((noinline)) void fn_0049fc15(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0049fc15 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0049fc18 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fc1au; recomp_jump(c, 0x49fc00u); return; }  /* 0049fc1a JNE 0x49fc00 */
    c->eip = 0x49fc1au; recomp_jump(c, 0x49fc1cu); return;
}
__attribute__((noinline)) void fn_0049fc1c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049fc1c RET */
}
__attribute__((noinline)) void fn_0049fc20(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fc208u));  /* 0049fc20 FLD float ptr [0x9fc208] */
    fpush(c, (double)rdf32((c->r[1] + 0x1cu)));  /* 0049fc26 FLD float ptr [ECX + 0x1c] */
    {   /* 0049fc29 FCOMP float ptr [0x9fc208] */
        fcom(c, ST(c, 0), (double)rdf32(0x9fc208u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fc2f FNSTSW AX */
    {   /* 0049fc31 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fc34u; recomp_jump(c, 0x49fc40u); return; }  /* 0049fc34 JNE 0x49fc40 */
    c->eip = 0x49fc34u; recomp_jump(c, 0x49fc36u); return;
}
__attribute__((noinline)) void fn_0049fc36(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0049fc36 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[1] + 0x1cu)));  /* 0049fc38 FLD float ptr [ECX + 0x1c] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049fc3b RET */
}
__attribute__((noinline)) void fn_0049fc40(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0049fc40 MOV EDX,dword ptr [ECX] */
    {   /* 0049fc42 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fc44u; recomp_jump(c, 0x49fc5cu); return; }  /* 0049fc44 JE 0x49fc5c */
    c->eip = 0x49fc44u; recomp_jump(c, 0x49fc46u); return;
}
__attribute__((noinline)) void fn_0049fc46(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x4u)));  /* 0049fc46 FCOM float ptr [EDX + 0x4] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fc49 FNSTSW AX */
    {   /* 0049fc4b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49fc4eu; recomp_jump(c, 0x49fc55u); return; }  /* 0049fc4e JP 0x49fc55 */
    c->eip = 0x49fc4eu; recomp_jump(c, 0x49fc50u); return;
}
__attribute__((noinline)) void fn_0049fc50(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0049fc50 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0049fc52 FLD float ptr [EDX + 0x4] */
    c->eip = 0x49fc52u; recomp_jump(c, 0x49fc55u); return;
}
__attribute__((noinline)) void fn_0049fc55(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0049fc55 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0049fc58 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fc5au; recomp_jump(c, 0x49fc40u); return; }  /* 0049fc5a JNE 0x49fc40 */
    c->eip = 0x49fc5au; recomp_jump(c, 0x49fc5cu); return;
}
__attribute__((noinline)) void fn_0049fc5c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049fc5c RET */
}
__attribute__((noinline)) void fn_0049fc60(X86 *RECOMP_CTX c) {
    {   /* 0049fc60 SUB ESP,0x8 */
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
    {   /* 0049fc63 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0049fc64 MOV EDI,ECX */
    {   /* 0049fc66 CMP dword ptr [EDI + 0x24],0x4 */
        uint32_t ad_ = (c->r[7] + 0x24u);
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 0049fc6a MOV dword ptr [ESP + 0x8],EDI */
    if (!c->eflags_cf) { c->eip = 0x49fc6eu; recomp_jump(c, 0x49fc79u); return; }  /* 0049fc6e JAE 0x49fc79 */
    c->eip = 0x49fc6eu; recomp_jump(c, 0x49fc70u); return;
}
__attribute__((noinline)) void fn_0049fc70(X86 *RECOMP_CTX c) {
    {   /* 0049fc70 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049fc72 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049fc73 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049fc76 RET 0x4 */
}
__attribute__((noinline)) void fn_0049fc79(X86 *RECOMP_CTX c) {
    {   /* 0049fc79 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fc7a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 0049fc7b MOV EBP,dword ptr [EDI + 0x4] */
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 0049fc7e MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 0049fc81 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049fc83 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[7];  /* 0049fc84 MOV EBX,EDI */
    if (c->eflags_zf) { c->eip = 0x49fc86u; recomp_jump(c, 0x49fcfdu); return; }  /* 0049fc86 JE 0x49fcfd */
    c->eip = 0x49fc86u; recomp_jump(c, 0x49fc88u); return;
}
__attribute__((noinline)) void fn_0049fc88(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0049fc88 MOV ECX,EAX */
    {   /* 0049fc8a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fc8cu; recomp_jump(c, 0x49fc93u); return; }  /* 0049fc8c JE 0x49fc93 */
    c->eip = 0x49fc8cu; recomp_jump(c, 0x49fc8eu); return;
}
__attribute__((noinline)) void fn_0049fc8e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 0049fc8e MOV ESI,dword ptr [ECX + 0x4] */
    c->eip = 0x49fc91u; recomp_jump(c, 0x49fc95u); return;  /* 0049fc91 JMP 0x49fc95 */
}
__attribute__((noinline)) void fn_0049fc93(X86 *RECOMP_CTX c) {
    {   /* 0049fc93 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49fc93u; recomp_jump(c, 0x49fc95u); return;
}
__attribute__((noinline)) void fn_0049fc95(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 0049fc95 MOV byte ptr [ESP + 0x13],0x0 */
    c->r[3] = c->r[3];  /* 0049fc9a LEA EBX,dword ptr [EBX] */
    c->eip = 0x49fc9au; recomp_jump(c, 0x49fca0u); return;
}
__attribute__((noinline)) void fn_0049fca0(X86 *RECOMP_CTX c) {
    {   /* 0049fca0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fca2u; recomp_jump(c, 0x49fcb7u); return; }  /* 0049fca2 JNE 0x49fcb7 */
    c->eip = 0x49fca2u; recomp_jump(c, 0x49fca4u); return;
}
__attribute__((noinline)) void fn_0049fca4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 0049fca4 MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 0049fca8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fcaau; recomp_jump(c, 0x49fcb2u); return; }  /* 0049fcaa JE 0x49fcb2 */
    c->eip = 0x49fcaau; recomp_jump(c, 0x49fcacu); return;
}
__attribute__((noinline)) void fn_0049fcac(X86 *RECOMP_CTX c) {
    {   /* 0049fcac CMP EBX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x49fcaeu; recomp_jump(c, 0x49fcb2u); return; }  /* 0049fcae JE 0x49fcb2 */
    c->eip = 0x49fcaeu; recomp_jump(c, 0x49fcb0u); return;
}
__attribute__((noinline)) void fn_0049fcb0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[7];  /* 0049fcb0 MOV ESI,EDI */
    c->eip = 0x49fcb0u; recomp_jump(c, 0x49fcb2u); return;
}
__attribute__((noinline)) void fn_0049fcb2(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 0049fcb2 MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x49fcb2u; recomp_jump(c, 0x49fcb7u); return;
}
__attribute__((noinline)) void fn_0049fcb7(X86 *RECOMP_CTX c) {
    {   /* 0049fcb7 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fcb9u; recomp_jump(c, 0x49fce0u); return; }  /* 0049fcb9 JE 0x49fce0 */
    c->eip = 0x49fcb9u; recomp_jump(c, 0x49fcbbu); return;
}
__attribute__((noinline)) void fn_0049fcbb(X86 *RECOMP_CTX c) {
    {   /* 0049fcbb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fcbdu; recomp_jump(c, 0x49fce0u); return; }  /* 0049fcbd JE 0x49fce0 */
    c->eip = 0x49fcbdu; recomp_jump(c, 0x49fcbfu); return;
}
__attribute__((noinline)) void fn_0049fcbf(X86 *RECOMP_CTX c) {
    {   /* 0049fcbf TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fcc1u; recomp_jump(c, 0x49fce0u); return; }  /* 0049fcc1 JE 0x49fce0 */
    c->eip = 0x49fcc1u; recomp_jump(c, 0x49fcc3u); return;
}
__attribute__((noinline)) void fn_0049fcc3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0049fcc3 MOV EAX,dword ptr [ESI] */
    c->r[1] = rd32(c->r[1]);  /* 0049fcc5 MOV ECX,dword ptr [ECX] */
    c->r[2] = rd32(c->r[5]);  /* 0049fcc7 MOV EDX,dword ptr [EBP] */
    c->r[7] = rd32(c->r[3]);  /* 0049fcca MOV EDI,dword ptr [EBX] */
    {   /* 0049fccc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fccd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fcce PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fccf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fcd0 CALL 0x49f4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49fcd5u);
        recomp_call(c, 0x49f4d0u);
    }
    c->eip = 0x49fcd0u; recomp_jump(c, 0x49fcd5u); return;
}
__attribute__((noinline)) void fn_0049fcd5(X86 *RECOMP_CTX c) {
    {   /* 0049fcd5 ADD ESP,0x10 */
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
    {   /* 0049fcd8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fcdau; recomp_jump(c, 0x49fd09u); return; }  /* 0049fcda JNE 0x49fd09 */
    c->eip = 0x49fcdau; recomp_jump(c, 0x49fcdcu); return;
}
__attribute__((noinline)) void fn_0049fcdc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0049fcdc MOV EDI,dword ptr [ESP + 0x14] */
    c->eip = 0x49fcdcu; recomp_jump(c, 0x49fce0u); return;
}
__attribute__((noinline)) void fn_0049fce0(X86 *RECOMP_CTX c) {
    {   /* 0049fce0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0049fce2 MOV ECX,ESI */
    if (c->eflags_zf) { c->eip = 0x49fce4u; recomp_jump(c, 0x49fce9u); return; }  /* 0049fce4 JE 0x49fce9 */
    c->eip = 0x49fce4u; recomp_jump(c, 0x49fce6u); return;
}
__attribute__((noinline)) void fn_0049fce6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0049fce6 MOV ESI,dword ptr [ESI + 0x4] */
    c->eip = 0x49fce6u; recomp_jump(c, 0x49fce9u); return;
}
__attribute__((noinline)) void fn_0049fce9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0049fce9 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0049fced TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fcefu; recomp_jump(c, 0x49fca0u); return; }  /* 0049fcef JE 0x49fca0 */
    c->eip = 0x49fcefu; recomp_jump(c, 0x49fcf1u); return;
}
__attribute__((noinline)) void fn_0049fcf1(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[5];  /* 0049fcf1 MOV EBX,EBP */
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 0049fcf3 MOV EBP,dword ptr [EBP + 0x4] */
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 0049fcf6 MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 0049fcf9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fcfbu; recomp_jump(c, 0x49fc88u); return; }  /* 0049fcfb JNE 0x49fc88 */
    c->eip = 0x49fcfbu; recomp_jump(c, 0x49fcfdu); return;
}
__attribute__((noinline)) void fn_0049fcfd(X86 *RECOMP_CTX c) {
    {   /* 0049fcfd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049fcfe POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0049fcff POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049fd00 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049fd02 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049fd03 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049fd06 RET 0x4 */
}
__attribute__((noinline)) void fn_0049fd09(X86 *RECOMP_CTX c) {
    {   /* 0049fd09 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049fd0a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0049fd0b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049fd0c MOV AL,0x1 */
    {   /* 0049fd0e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049fd0f ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049fd12 RET 0x4 */
}
__attribute__((noinline)) void fn_0049fd20(X86 *RECOMP_CTX c) {
    {   /* 0049fd20 SUB ESP,0x10 */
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
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0049fd23 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0049fd27 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049fd29 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0049fd2a MOV EBP,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0049fd2c MOV dword ptr [ESP + 0x8],0x0 */
    if (c->eflags_zf) { c->eip = 0x49fd34u; recomp_jump(c, 0x49feb4u); return; }  /* 0049fd34 JE 0x49feb4 */
    c->eip = 0x49fd34u; recomp_jump(c, 0x49fd3au); return;
}
__attribute__((noinline)) void fn_0049fd3a(X86 *RECOMP_CTX c) {
    {   /* 0049fd3a CMP dword ptr [EBP + 0x24],0x3 */
        uint32_t ad_ = (c->r[5] + 0x24u);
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
    if (c->eflags_cf) { c->eip = 0x49fd3eu; recomp_jump(c, 0x49feb4u); return; }  /* 0049fd3e JB 0x49feb4 */
    c->eip = 0x49fd3eu; recomp_jump(c, 0x49fd44u); return;
}
__attribute__((noinline)) void fn_0049fd44(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0049fd44 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0049fd46 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0049fd49 MOV dword ptr [ESP + 0x18],ECX */
    c->r[1] = c->r[5];  /* 0049fd4d MOV ECX,EBP */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 0049fd4f MOV dword ptr [ESP + 0x4],EDX */
    {   /* 0049fd53 CALL 0x49fb60 */
        c->r[4] -= 4; wr32(c->r[4], 0x49fd58u);
        recomp_call(c, 0x49fb60u);
    }
    c->eip = 0x49fd53u; recomp_jump(c, 0x49fd58u); return;
}
__attribute__((noinline)) void fn_0049fd58(X86 *RECOMP_CTX c) {
    {   /* 0049fd58 FCOMP float ptr [ESP + 0x18] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x18u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fd5c FNSTSW AX */
    {   /* 0049fd5e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fd61u; recomp_jump(c, 0x49feb4u); return; }  /* 0049fd61 JE 0x49feb4 */
    c->eip = 0x49fd61u; recomp_jump(c, 0x49fd67u); return;
}
__attribute__((noinline)) void fn_0049fd67(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0049fd67 MOV ECX,EBP */
    {   /* 0049fd69 CALL 0x49fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49fd6eu);
        recomp_call(c, 0x49fba0u);
    }
    c->eip = 0x49fd69u; recomp_jump(c, 0x49fd6eu); return;
}
__attribute__((noinline)) void fn_0049fd6e(X86 *RECOMP_CTX c) {
    {   /* 0049fd6e FCOMP float ptr [ESP + 0x18] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x18u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fd72 FNSTSW AX */
    {   /* 0049fd74 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49fd77u; recomp_jump(c, 0x49feb4u); return; }  /* 0049fd77 JNP 0x49feb4 */
    c->eip = 0x49fd77u; recomp_jump(c, 0x49fd7du); return;
}
__attribute__((noinline)) void fn_0049fd7d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0049fd7d MOV ECX,EBP */
    {   /* 0049fd7f CALL 0x49fbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49fd84u);
        recomp_call(c, 0x49fbe0u);
    }
    c->eip = 0x49fd7fu; recomp_jump(c, 0x49fd84u); return;
}
__attribute__((noinline)) void fn_0049fd84(X86 *RECOMP_CTX c) {
    {   /* 0049fd84 FCOMP float ptr [ESP + 0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fd88 FNSTSW AX */
    {   /* 0049fd8a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fd8du; recomp_jump(c, 0x49feb4u); return; }  /* 0049fd8d JE 0x49feb4 */
    c->eip = 0x49fd8du; recomp_jump(c, 0x49fd93u); return;
}
__attribute__((noinline)) void fn_0049fd93(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0049fd93 MOV ECX,EBP */
    {   /* 0049fd95 CALL 0x49fc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x49fd9au);
        recomp_call(c, 0x49fc20u);
    }
    c->eip = 0x49fd95u; recomp_jump(c, 0x49fd9au); return;
}
__attribute__((noinline)) void fn_0049fd9a(X86 *RECOMP_CTX c) {
    {   /* 0049fd9a FCOMP float ptr [ESP + 0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fd9e FNSTSW AX */
    {   /* 0049fda0 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49fda3u; recomp_jump(c, 0x49feb4u); return; }  /* 0049fda3 JNP 0x49feb4 */
    c->eip = 0x49fda3u; recomp_jump(c, 0x49fda9u); return;
}
__attribute__((noinline)) void fn_0049fda9(X86 *RECOMP_CTX c) {
    {   /* 0049fda9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fdaa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fdab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[5];  /* 0049fdac MOV ESI,EBP */
    c->r[7] = c->r[7];  /* 0049fdae MOV EDI,EDI */
    c->eip = 0x49fdaeu; recomp_jump(c, 0x49fdb0u); return;
}
__attribute__((noinline)) void fn_0049fdb0(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 0049fdb0 MOV EBX,dword ptr [ESI + 0x4] */
    {   /* 0049fdb3 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fdb5u; recomp_jump(c, 0x49fdb9u); return; }  /* 0049fdb5 JNE 0x49fdb9 */
    c->eip = 0x49fdb5u; recomp_jump(c, 0x49fdb7u); return;
}
__attribute__((noinline)) void fn_0049fdb7(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[5];  /* 0049fdb7 MOV EBX,EBP */
    c->eip = 0x49fdb7u; recomp_jump(c, 0x49fdb9u); return;
}
__attribute__((noinline)) void fn_0049fdb9(X86 *RECOMP_CTX c) {
    {   /* 0049fdb9 CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x49fdbbu; recomp_jump(c, 0x49fdd1u); return; }  /* 0049fdbb JNE 0x49fdd1 */
    c->eip = 0x49fdbbu; recomp_jump(c, 0x49fdbdu); return;
}
__attribute__((noinline)) void fn_0049fdbd(X86 *RECOMP_CTX c) {
    {   /* 0049fdbd PUSH 0x321 */
        uint32_t v_ = 0x321u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fdc2 PUSH 0x9fc210 */
        uint32_t v_ = 0x9fc210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fdc7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fdc9 CALL 0x818730 */
        c->r[4] -= 4; wr32(c->r[4], 0x49fdceu);
        recomp_call(c, 0x818730u);
    }
    c->eip = 0x49fdc9u; recomp_jump(c, 0x49fdceu); return;
}
__attribute__((noinline)) void fn_0049fdce(X86 *RECOMP_CTX c) {
    {   /* 0049fdce ADD ESP,0xc */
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
    c->eip = 0x49fdceu; recomp_jump(c, 0x49fdd1u); return;
}
__attribute__((noinline)) void fn_0049fdd1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[6]);  /* 0049fdd1 MOV ESI,dword ptr [ESI] */
    c->r[7] = rd32(c->r[3]);  /* 0049fdd3 MOV EDI,dword ptr [EBX] */
    {   /* 0049fdd5 CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x49fdd7u; recomp_jump(c, 0x49fdedu); return; }  /* 0049fdd7 JNE 0x49fded */
    c->eip = 0x49fdd7u; recomp_jump(c, 0x49fdd9u); return;
}
__attribute__((noinline)) void fn_0049fdd9(X86 *RECOMP_CTX c) {
    {   /* 0049fdd9 PUSH 0x323 */
        uint32_t v_ = 0x323u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fdde PUSH 0x9fc210 */
        uint32_t v_ = 0x9fc210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fde3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fde5 CALL 0x818730 */
        c->r[4] -= 4; wr32(c->r[4], 0x49fdeau);
        recomp_call(c, 0x818730u);
    }
    c->eip = 0x49fde5u; recomp_jump(c, 0x49fdeau); return;
}
__attribute__((noinline)) void fn_0049fdea(X86 *RECOMP_CTX c) {
    {   /* 0049fdea ADD ESP,0xc */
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
    c->eip = 0x49fdeau; recomp_jump(c, 0x49fdedu); return;
}
__attribute__((noinline)) void fn_0049fded(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[6]));  /* 0049fded FLD float ptr [ESI] */
    c->r[0] = rd32(c->r[7]);  /* 0049fdef MOV EAX,dword ptr [EDI] */
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x24u)));  /* 0049fdf1 FCOM float ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0049fdf5 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fdf9 FNSTSW AX */
    {   /* 0049fdfb TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fdfeu; recomp_jump(c, 0x49fe0fu); return; }  /* 0049fdfe JNE 0x49fe0f */
    c->eip = 0x49fdfeu; recomp_jump(c, 0x49fe00u); return;
}
__attribute__((noinline)) void fn_0049fe00(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0049fe00 FLD float ptr [ESP + 0x18] */
    {   /* 0049fe04 FCOMP float ptr [ESP + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fe08 FNSTSW AX */
    {   /* 0049fe0a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fe0du; recomp_jump(c, 0x49fe45u); return; }  /* 0049fe0d JE 0x49fe45 */
    c->eip = 0x49fe0du; recomp_jump(c, 0x49fe0fu); return;
}
__attribute__((noinline)) void fn_0049fe0f(X86 *RECOMP_CTX c) {
    {   /* 0049fe0f FCOMP float ptr [ESP + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fe13 FNSTSW AX */
    {   /* 0049fe15 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fe18u; recomp_jump(c, 0x49fe29u); return; }  /* 0049fe18 JE 0x49fe29 */
    c->eip = 0x49fe18u; recomp_jump(c, 0x49fe1au); return;
}
__attribute__((noinline)) void fn_0049fe1a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0049fe1a FLD float ptr [ESP + 0x18] */
    {   /* 0049fe1e FCOMP float ptr [ESP + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fe22 FNSTSW AX */
    {   /* 0049fe24 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fe27u; recomp_jump(c, 0x49fe8du); return; }  /* 0049fe27 JNE 0x49fe8d */
    c->eip = 0x49fe27u; recomp_jump(c, 0x49fe29u); return;
}
__attribute__((noinline)) void fn_0049fe29(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0049fe29 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0049fe2d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fe2e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fe2f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fe30 CALL 0x49f490 */
        c->r[4] -= 4; wr32(c->r[4], 0x49fe35u);
        recomp_call(c, 0x49f490u);
    }
    c->eip = 0x49fe30u; recomp_jump(c, 0x49fe35u); return;
}
__attribute__((noinline)) void fn_0049fe35(X86 *RECOMP_CTX c) {
    {   /* 0049fe35 FCOMP float ptr [ESP + 0x30] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x30u)));
        fdrop(c);
    }
    {   /* 0049fe39 ADD ESP,0xc */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fe3c FNSTSW AX */
    {   /* 0049fe3e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fe41u; recomp_jump(c, 0x49fe8du); return; }  /* 0049fe41 JNE 0x49fe8d */
    c->eip = 0x49fe41u; recomp_jump(c, 0x49fe43u); return;
}
__attribute__((noinline)) void fn_0049fe43(X86 *RECOMP_CTX c) {
    c->eip = 0x49fe43u; recomp_jump(c, 0x49fe47u); return;  /* 0049fe43 JMP 0x49fe47 */
}
__attribute__((noinline)) void fn_0049fe45(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0049fe45 FSTP ST0 */
    c->eip = 0x49fe45u; recomp_jump(c, 0x49fe47u); return;
}
__attribute__((noinline)) void fn_0049fe47(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 0049fe47 FLD float ptr [ESI + 0x4] */
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0049fe4a MOV EDX,dword ptr [EDI + 0x4] */
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));  /* 0049fe4d FCOM float ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0049fe51 MOV dword ptr [ESP + 0x1c],EDX */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fe55 FNSTSW AX */
    {   /* 0049fe57 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49fe5au; recomp_jump(c, 0x49fe6bu); return; }  /* 0049fe5a JNE 0x49fe6b */
    c->eip = 0x49fe5au; recomp_jump(c, 0x49fe5cu); return;
}
__attribute__((noinline)) void fn_0049fe5c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0049fe5c FLD float ptr [ESP + 0x10] */
    {   /* 0049fe60 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fe64 FNSTSW AX */
    {   /* 0049fe66 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fe69u; recomp_jump(c, 0x49fe87u); return; }  /* 0049fe69 JE 0x49fe87 */
    c->eip = 0x49fe69u; recomp_jump(c, 0x49fe6bu); return;
}
__attribute__((noinline)) void fn_0049fe6b(X86 *RECOMP_CTX c) {
    {   /* 0049fe6b FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fe6f FNSTSW AX */
    {   /* 0049fe71 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49fe74u; recomp_jump(c, 0x49fe8du); return; }  /* 0049fe74 JP 0x49fe8d */
    c->eip = 0x49fe74u; recomp_jump(c, 0x49fe76u); return;
}
__attribute__((noinline)) void fn_0049fe76(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0049fe76 FLD float ptr [ESP + 0x10] */
    {   /* 0049fe7a FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fe7e FNSTSW AX */
    {   /* 0049fe80 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49fe83u; recomp_jump(c, 0x49fe8du); return; }  /* 0049fe83 JP 0x49fe8d */
    c->eip = 0x49fe83u; recomp_jump(c, 0x49fe85u); return;
}
__attribute__((noinline)) void fn_0049fe85(X86 *RECOMP_CTX c) {
    c->eip = 0x49fe85u; recomp_jump(c, 0x49fe89u); return;  /* 0049fe85 JMP 0x49fe89 */
}
__attribute__((noinline)) void fn_0049fe87(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0049fe87 FSTP ST0 */
    c->eip = 0x49fe87u; recomp_jump(c, 0x49fe89u); return;
}
__attribute__((noinline)) void fn_0049fe89(X86 *RECOMP_CTX c) {
    {   /* 0049fe89 INC dword ptr [ESP + 0x14] */
        uint32_t ad_ = (c->r[4] + 0x14u);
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
    c->eip = 0x49fe89u; recomp_jump(c, 0x49fe8du); return;
}
__attribute__((noinline)) void fn_0049fe8d(X86 *RECOMP_CTX c) {
    {   /* 0049fe8d CMP EBX,EBP */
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
    c->r[6] = c->r[3];  /* 0049fe8f MOV ESI,EBX */
    if (!c->eflags_zf) { c->eip = 0x49fe91u; recomp_jump(c, 0x49fdb0u); return; }  /* 0049fe91 JNE 0x49fdb0 */
    c->eip = 0x49fe91u; recomp_jump(c, 0x49fe97u); return;
}
__attribute__((noinline)) void fn_0049fe97(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0049fe97 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0049fe9b AND EAX,0x80000001 */
        uint32_t r_ = (c->r[0] & 0x80000001u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x49fea0u; recomp_jump(c, 0x49fea7u); return; }  /* 0049fea0 JNS 0x49fea7 */
    c->eip = 0x49fea0u; recomp_jump(c, 0x49fea2u); return;
}
__attribute__((noinline)) void fn_0049fea2(X86 *RECOMP_CTX c) {
    {   /* 0049fea2 DEC EAX */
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
    {   /* 0049fea3 OR EAX,0xfffffffe */
        uint32_t r_ = (c->r[0] | 0xfffffffeu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049fea6 INC EAX */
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
    c->eip = 0x49fea6u; recomp_jump(c, 0x49fea7u); return;
}
__attribute__((noinline)) void fn_0049fea7(X86 *RECOMP_CTX c) {
    {   /* 0049fea7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049fea8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049fea9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0049feaa SETNE AL */
    {   /* 0049fead POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0049feae ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049feb1 RET 0x4 */
}
__attribute__((noinline)) void fn_0049feb4(X86 *RECOMP_CTX c) {
    {   /* 0049feb4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049feb6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0049feb7 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049feba RET 0x4 */
}
__attribute__((noinline)) void fn_0049fec0(X86 *RECOMP_CTX c) {
    {   /* 0049fec0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fec2 PUSH 0x978f3b */
        uint32_t v_ = 0x978f3bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0049fec7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049fecd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049fece MOV dword ptr FS:[0x0],ESP */
    {   /* 0049fed5 SUB ESP,0x14 */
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
    {   /* 0049fed8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0049fed9 MOV EBX,ECX */
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0049fedb MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0049fede TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049fee0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 0049fee1 MOV EBP,dword ptr [ESP + 0x2c] */
    wr8((c->r[4] + 0xbu), (uint8_t)(0x0u));  /* 0049fee5 MOV byte ptr [ESP + 0xb],0x0 */
    if (c->eflags_zf) { c->eip = 0x49feeau; recomp_jump(c, 0x49ff14u); return; }  /* 0049feea JE 0x49ff14 */
    c->eip = 0x49feeau; recomp_jump(c, 0x49feecu); return;
}
__attribute__((noinline)) void fn_0049feec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0049feec MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0049fef0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fef1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049fef2 CALL 0x49f740 */
        c->r[4] -= 4; wr32(c->r[4], 0x49fef7u);
        recomp_call(c, 0x49f740u);
    }
    c->eip = 0x49fef2u; recomp_jump(c, 0x49fef7u); return;
}
__attribute__((noinline)) void fn_0049fef7(X86 *RECOMP_CTX c) {
    {   /* 0049fef7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49fef9u; recomp_jump(c, 0x49ff14u); return; }  /* 0049fef9 JE 0x49ff14 */
    c->eip = 0x49fef9u; recomp_jump(c, 0x49fefbu); return;
}
__attribute__((noinline)) void fn_0049fefb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0049fefb MOV ECX,dword ptr [EBX + 0x8] */
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 0049fefe FLD float ptr [ECX + 0xc] */
    {   /* 0049ff01 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0049ff02 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0049ff03 MOV ECX,dword ptr [ESP + 0x14] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049ff07 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049ff0e ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049ff11 RET 0x8 */
}
__attribute__((noinline)) void fn_0049ff14(X86 *RECOMP_CTX c) {
    {   /* 0049ff14 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0049ff15 MOV ECX,EBX */
    {   /* 0049ff17 CALL 0x49fd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x49ff1cu);
        recomp_call(c, 0x49fd20u);
    }
    c->eip = 0x49ff17u; recomp_jump(c, 0x49ff1cu); return;
}
__attribute__((noinline)) void fn_0049ff1c(X86 *RECOMP_CTX c) {
    {   /* 0049ff1c TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ff1eu; recomp_jump(c, 0x4a00abu); return; }  /* 0049ff1e JE 0x4a00ab */
    c->eip = 0x49ff1eu; recomp_jump(c, 0x49ff24u); return;
}
__attribute__((noinline)) void fn_0049ff24(X86 *RECOMP_CTX c) {
    {   /* 0049ff24 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ff26u; recomp_jump(c, 0x4a00abu); return; }  /* 0049ff26 JE 0x4a00ab */
    c->eip = 0x49ff26u; recomp_jump(c, 0x49ff2cu); return;
}
__attribute__((noinline)) void fn_0049ff2c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0049ff2c FLD float ptr [ESP + 0x30] */
    {   /* 0049ff30 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049ff36 FNSTSW AX */
    {   /* 0049ff38 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49ff3bu; recomp_jump(c, 0x49ff56u); return; }  /* 0049ff3b JP 0x49ff56 */
    c->eip = 0x49ff3bu; recomp_jump(c, 0x49ff3du); return;
}
__attribute__((noinline)) void fn_0049ff3d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0049ff3d FLD float ptr [0x9eb4e0] */
    {   /* 0049ff43 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0049ff44 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0049ff45 MOV ECX,dword ptr [ESP + 0x14] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049ff49 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049ff50 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049ff53 RET 0x8 */
}
__attribute__((noinline)) void fn_0049ff56(X86 *RECOMP_CTX c) {
    {   /* 0049ff56 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049ff57 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x7f7fffffu));  /* 0049ff58 MOV dword ptr [ESP + 0x18],0x7f7fffff */
    c->r[7] = c->r[3];  /* 0049ff60 MOV EDI,EBX */
    c->eip = 0x49ff60u; recomp_jump(c, 0x49ff62u); return;
}
__attribute__((noinline)) void fn_0049ff62(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 0049ff62 MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 0049ff65 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49ff67u; recomp_jump(c, 0x49ff70u); return; }  /* 0049ff67 JNE 0x49ff70 */
    c->eip = 0x49ff67u; recomp_jump(c, 0x49ff69u); return;
}
__attribute__((noinline)) void fn_0049ff69(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[3];  /* 0049ff69 MOV ESI,EBX */
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 0049ff6b MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x49ff6bu; recomp_jump(c, 0x49ff70u); return;
}
__attribute__((noinline)) void fn_0049ff70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0049ff70 MOV EAX,dword ptr [EDI] */
    {   /* 0049ff72 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0049ff73 MOV ECX,EBP */
    {   /* 0049ff75 CALL 0x49f460 */
        c->r[4] -= 4; wr32(c->r[4], 0x49ff7au);
        recomp_call(c, 0x49f460u);
    }
    c->eip = 0x49ff75u; recomp_jump(c, 0x49ff7au); return;
}
__attribute__((noinline)) void fn_0049ff7a(X86 *RECOMP_CTX c) {
    {   /* 0049ff7a FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[6]);  /* 0049ff7e MOV EAX,dword ptr [ESI] */
    {   /* 0049ff80 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0049ff81 MOV ECX,EBP */
    {   /* 0049ff83 CALL 0x49f460 */
        c->r[4] -= 4; wr32(c->r[4], 0x49ff88u);
        recomp_call(c, 0x49f460u);
    }
    c->eip = 0x49ff83u; recomp_jump(c, 0x49ff88u); return;
}
__attribute__((noinline)) void fn_0049ff88(X86 *RECOMP_CTX c) {
    {   /* 0049ff88 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[6]);  /* 0049ff8c MOV EAX,dword ptr [ESI] */
    c->r[1] = rd32(c->r[7]);  /* 0049ff8e MOV ECX,dword ptr [EDI] */
    {   /* 0049ff90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049ff91 CALL 0x49f710 */
        c->r[4] -= 4; wr32(c->r[4], 0x49ff96u);
        recomp_call(c, 0x49f710u);
    }
    c->eip = 0x49ff91u; recomp_jump(c, 0x49ff96u); return;
}
__attribute__((noinline)) void fn_0049ff96(X86 *RECOMP_CTX c) {
    {   /* 0049ff96 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[6]);  /* 0049ff9a MOV EAX,dword ptr [ESI] */
    c->r[1] = rd32(c->r[7]);  /* 0049ff9c MOV ECX,dword ptr [EDI] */
    {   /* 0049ff9e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049ff9f CALL 0x49f460 */
        c->r[4] -= 4; wr32(c->r[4], 0x49ffa4u);
        recomp_call(c, 0x49f460u);
    }
    c->eip = 0x49ff9fu; recomp_jump(c, 0x49ffa4u); return;
}
__attribute__((noinline)) void fn_0049ffa4(X86 *RECOMP_CTX c) {
    {   /* 0049ffa4 FSUB float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0049ffa8 FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0049ffac FLD float ptr [ESP + 0x1c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0049ffb0 FADD ST0,ST0 */
    {   /* 0049ffb2 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));  /* 0049ffb4 FST float ptr [ESP + 0x34] */
    {   /* 0049ffb8 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049ffbc FNSTSW AX */
    {   /* 0049ffbe TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49ffc1u; recomp_jump(c, 0x49ffc9u); return; }  /* 0049ffc1 JNE 0x49ffc9 */
    c->eip = 0x49ffc1u; recomp_jump(c, 0x49ffc3u); return;
}
__attribute__((noinline)) void fn_0049ffc3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0049ffc3 FLD float ptr [ESP + 0x20] */
    c->eip = 0x49ffc7u; recomp_jump(c, 0x49ffecu); return;  /* 0049ffc7 JMP 0x49ffec */
}
__attribute__((noinline)) void fn_0049ffc9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0049ffc9 FLD float ptr [ESP + 0x34] */
    {   /* 0049ffcd FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049ffd3 FNSTSW AX */
    {   /* 0049ffd5 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49ffd8u; recomp_jump(c, 0x49ffe0u); return; }  /* 0049ffd8 JP 0x49ffe0 */
    c->eip = 0x49ffd8u; recomp_jump(c, 0x49ffdau); return;
}
__attribute__((noinline)) void fn_0049ffda(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0049ffda FLD float ptr [ESP + 0x14] */
    c->eip = 0x49ffdeu; recomp_jump(c, 0x49ffecu); return;  /* 0049ffde JMP 0x49ffec */
}
__attribute__((noinline)) void fn_0049ffe0(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0049ffe8 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->eip = 0x49ffe8u; recomp_jump(c, 0x49ffecu); return;
}
__attribute__((noinline)) void fn_0049ffec(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x18u)));  /* 0049ffec FCOM float ptr [ESP + 0x18] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049fff0 FNSTSW AX */
    {   /* 0049fff2 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49fff5u; recomp_jump(c, 0x49fffdu); return; }  /* 0049fff5 JP 0x49fffd */
    c->eip = 0x49fff5u; recomp_jump(c, 0x49fff7u); return;
}
__attribute__((noinline)) void fn_0049fff7(X86 *RECOMP_CTX c) {
    {   /* 0049fff7 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x49fffbu; recomp_jump(c, 0x49ffffu); return;  /* 0049fffb JMP 0x49ffff */
}
__attribute__((noinline)) void fn_0049fffd(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0049fffd FSTP ST0 */
    c->eip = 0x49fffdu; recomp_jump(c, 0x49ffffu); return;
}
__attribute__((noinline)) void fn_0049ffff(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0049ffff MOV AL,byte ptr [ESP + 0x13] */
    {   /* 004a0003 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[6];  /* 004a0005 MOV EDI,ESI */
    if (c->eflags_zf) { c->eip = 0x4a0007u; recomp_jump(c, 0x49ff62u); return; }  /* 004a0007 JE 0x49ff62 */
    c->eip = 0x4a0007u; recomp_jump(c, 0x4a000du); return;
}
bool unit_0049f117(X86* c, uint32_t va) {
    switch (va) {
    case 0x49f117: fn_0049f117(c); return true;
    case 0x49f11e: fn_0049f11e(c); return true;
    case 0x49f122: fn_0049f122(c); return true;
    case 0x49f131: fn_0049f131(c); return true;
    case 0x49f137: fn_0049f137(c); return true;
    case 0x49f140: fn_0049f140(c); return true;
    case 0x49f148: fn_0049f148(c); return true;
    case 0x49f14c: fn_0049f14c(c); return true;
    case 0x49f150: fn_0049f150(c); return true;
    case 0x49f15b: fn_0049f15b(c); return true;
    case 0x49f161: fn_0049f161(c); return true;
    case 0x49f16a: fn_0049f16a(c); return true;
    case 0x49f172: fn_0049f172(c); return true;
    case 0x49f178: fn_0049f178(c); return true;
    case 0x49f17e: fn_0049f17e(c); return true;
    case 0x49f186: fn_0049f186(c); return true;
    case 0x49f18d: fn_0049f18d(c); return true;
    case 0x49f197: fn_0049f197(c); return true;
    case 0x49f1b0: fn_0049f1b0(c); return true;
    case 0x49f1bf: fn_0049f1bf(c); return true;
    case 0x49f1c8: fn_0049f1c8(c); return true;
    case 0x49f1d0: fn_0049f1d0(c); return true;
    case 0x49f1d2: fn_0049f1d2(c); return true;
    case 0x49f1dc: fn_0049f1dc(c); return true;
    case 0x49f1e8: fn_0049f1e8(c); return true;
    case 0x49f1f2: fn_0049f1f2(c); return true;
    case 0x49f1fe: fn_0049f1fe(c); return true;
    case 0x49f206: fn_0049f206(c); return true;
    case 0x49f210: fn_0049f210(c); return true;
    case 0x49f21f: fn_0049f21f(c); return true;
    case 0x49f245: fn_0049f245(c); return true;
    case 0x49f250: fn_0049f250(c); return true;
    case 0x49f258: fn_0049f258(c); return true;
    case 0x49f25f: fn_0049f25f(c); return true;
    case 0x49f265: fn_0049f265(c); return true;
    case 0x49f268: fn_0049f268(c); return true;
    case 0x49f270: fn_0049f270(c); return true;
    case 0x49f292: fn_0049f292(c); return true;
    case 0x49f2a3: fn_0049f2a3(c); return true;
    case 0x49f2b0: fn_0049f2b0(c); return true;
    case 0x49f2b9: fn_0049f2b9(c); return true;
    case 0x49f2bf: fn_0049f2bf(c); return true;
    case 0x49f2c9: fn_0049f2c9(c); return true;
    case 0x49f2d0: fn_0049f2d0(c); return true;
    case 0x49f2d8: fn_0049f2d8(c); return true;
    case 0x49f2df: fn_0049f2df(c); return true;
    case 0x49f2e8: fn_0049f2e8(c); return true;
    case 0x49f2f0: fn_0049f2f0(c); return true;
    case 0x49f2f4: fn_0049f2f4(c); return true;
    case 0x49f2f8: fn_0049f2f8(c); return true;
    case 0x49f2fe: fn_0049f2fe(c); return true;
    case 0x49f302: fn_0049f302(c); return true;
    case 0x49f30a: fn_0049f30a(c); return true;
    case 0x49f30f: fn_0049f30f(c); return true;
    case 0x49f313: fn_0049f313(c); return true;
    case 0x49f31c: fn_0049f31c(c); return true;
    case 0x49f330: fn_0049f330(c); return true;
    case 0x49f33c: fn_0049f33c(c); return true;
    case 0x49f34d: fn_0049f34d(c); return true;
    case 0x49f351: fn_0049f351(c); return true;
    case 0x49f358: fn_0049f358(c); return true;
    case 0x49f360: fn_0049f360(c); return true;
    case 0x49f367: fn_0049f367(c); return true;
    case 0x49f370: fn_0049f370(c); return true;
    case 0x49f390: fn_0049f390(c); return true;
    case 0x49f3a1: fn_0049f3a1(c); return true;
    case 0x49f3b2: fn_0049f3b2(c); return true;
    case 0x49f3b7: fn_0049f3b7(c); return true;
    case 0x49f3ca: fn_0049f3ca(c); return true;
    case 0x49f3d9: fn_0049f3d9(c); return true;
    case 0x49f3ea: fn_0049f3ea(c); return true;
    case 0x49f3ef: fn_0049f3ef(c); return true;
    case 0x49f402: fn_0049f402(c); return true;
    case 0x49f410: fn_0049f410(c); return true;
    case 0x49f41b: fn_0049f41b(c); return true;
    case 0x49f422: fn_0049f422(c); return true;
    case 0x49f429: fn_0049f429(c); return true;
    case 0x49f444: fn_0049f444(c); return true;
    case 0x49f446: fn_0049f446(c); return true;
    case 0x49f460: fn_0049f460(c); return true;
    case 0x49f468: fn_0049f468(c); return true;
    case 0x49f471: fn_0049f471(c); return true;
    case 0x49f490: fn_0049f490(c); return true;
    case 0x49f498: fn_0049f498(c); return true;
    case 0x49f4a0: fn_0049f4a0(c); return true;
    case 0x49f4bb: fn_0049f4bb(c); return true;
    case 0x49f4d0: fn_0049f4d0(c); return true;
    case 0x49f4e1: fn_0049f4e1(c); return true;
    case 0x49f4ed: fn_0049f4ed(c); return true;
    case 0x49f4f9: fn_0049f4f9(c); return true;
    case 0x49f505: fn_0049f505(c); return true;
    case 0x49f526: fn_0049f526(c); return true;
    case 0x49f52c: fn_0049f52c(c); return true;
    case 0x49f530: fn_0049f530(c); return true;
    case 0x49f545: fn_0049f545(c); return true;
    case 0x49f552: fn_0049f552(c); return true;
    case 0x49f55f: fn_0049f55f(c); return true;
    case 0x49f567: fn_0049f567(c); return true;
    case 0x49f574: fn_0049f574(c); return true;
    case 0x49f585: fn_0049f585(c); return true;
    case 0x49f5aa: fn_0049f5aa(c); return true;
    case 0x49f5b6: fn_0049f5b6(c); return true;
    case 0x49f5c0: fn_0049f5c0(c); return true;
    case 0x49f5d1: fn_0049f5d1(c); return true;
    case 0x49f5df: fn_0049f5df(c); return true;
    case 0x49f5ed: fn_0049f5ed(c); return true;
    case 0x49f5f5: fn_0049f5f5(c); return true;
    case 0x49f603: fn_0049f603(c); return true;
    case 0x49f615: fn_0049f615(c); return true;
    case 0x49f668: fn_0049f668(c); return true;
    case 0x49f672: fn_0049f672(c); return true;
    case 0x49f68b: fn_0049f68b(c); return true;
    case 0x49f690: fn_0049f690(c); return true;
    case 0x49f69b: fn_0049f69b(c); return true;
    case 0x49f6ac: fn_0049f6ac(c); return true;
    case 0x49f6bb: fn_0049f6bb(c); return true;
    case 0x49f6c3: fn_0049f6c3(c); return true;
    case 0x49f6c8: fn_0049f6c8(c); return true;
    case 0x49f6d3: fn_0049f6d3(c); return true;
    case 0x49f6e4: fn_0049f6e4(c); return true;
    case 0x49f6f3: fn_0049f6f3(c); return true;
    case 0x49f6fb: fn_0049f6fb(c); return true;
    case 0x49f6fd: fn_0049f6fd(c); return true;
    case 0x49f710: fn_0049f710(c); return true;
    case 0x49f718: fn_0049f718(c); return true;
    case 0x49f721: fn_0049f721(c); return true;
    case 0x49f740: fn_0049f740(c); return true;
    case 0x49f748: fn_0049f748(c); return true;
    case 0x49f75c: fn_0049f75c(c); return true;
    case 0x49f76d: fn_0049f76d(c); return true;
    case 0x49f772: fn_0049f772(c); return true;
    case 0x49f783: fn_0049f783(c); return true;
    case 0x49f78b: fn_0049f78b(c); return true;
    case 0x49f78f: fn_0049f78f(c); return true;
    case 0x49f7a0: fn_0049f7a0(c); return true;
    case 0x49f7b0: fn_0049f7b0(c); return true;
    case 0x49f7f0: fn_0049f7f0(c); return true;
    case 0x49f81c: fn_0049f81c(c); return true;
    case 0x49f82c: fn_0049f82c(c); return true;
    case 0x49f834: fn_0049f834(c); return true;
    case 0x49f848: fn_0049f848(c); return true;
    case 0x49f859: fn_0049f859(c); return true;
    case 0x49f86b: fn_0049f86b(c); return true;
    case 0x49f86d: fn_0049f86d(c); return true;
    case 0x49f86f: fn_0049f86f(c); return true;
    case 0x49f885: fn_0049f885(c); return true;
    case 0x49f890: fn_0049f890(c); return true;
    case 0x49f897: fn_0049f897(c); return true;
    case 0x49f89c: fn_0049f89c(c); return true;
    case 0x49f8b3: fn_0049f8b3(c); return true;
    case 0x49f8d6: fn_0049f8d6(c); return true;
    case 0x49f8ea: fn_0049f8ea(c); return true;
    case 0x49f8f9: fn_0049f8f9(c); return true;
    case 0x49f904: fn_0049f904(c); return true;
    case 0x49f908: fn_0049f908(c); return true;
    case 0x49f91b: fn_0049f91b(c); return true;
    case 0x49f91e: fn_0049f91e(c); return true;
    case 0x49f924: fn_0049f924(c); return true;
    case 0x49f929: fn_0049f929(c); return true;
    case 0x49f940: fn_0049f940(c); return true;
    case 0x49f966: fn_0049f966(c); return true;
    case 0x49f96d: fn_0049f96d(c); return true;
    case 0x49f978: fn_0049f978(c); return true;
    case 0x49f98a: fn_0049f98a(c); return true;
    case 0x49f998: fn_0049f998(c); return true;
    case 0x49f99b: fn_0049f99b(c); return true;
    case 0x49f9b2: fn_0049f9b2(c); return true;
    case 0x49f9b6: fn_0049f9b6(c); return true;
    case 0x49f9ba: fn_0049f9ba(c); return true;
    case 0x49f9c7: fn_0049f9c7(c); return true;
    case 0x49f9dc: fn_0049f9dc(c); return true;
    case 0x49f9ea: fn_0049f9ea(c); return true;
    case 0x49f9ec: fn_0049f9ec(c); return true;
    case 0x49f9ee: fn_0049f9ee(c); return true;
    case 0x49fa01: fn_0049fa01(c); return true;
    case 0x49fa10: fn_0049fa10(c); return true;
    case 0x49fa12: fn_0049fa12(c); return true;
    case 0x49fa19: fn_0049fa19(c); return true;
    case 0x49fa2c: fn_0049fa2c(c); return true;
    case 0x49fa34: fn_0049fa34(c); return true;
    case 0x49fa38: fn_0049fa38(c); return true;
    case 0x49fa3a: fn_0049fa3a(c); return true;
    case 0x49fa4e: fn_0049fa4e(c); return true;
    case 0x49fa53: fn_0049fa53(c); return true;
    case 0x49fa60: fn_0049fa60(c); return true;
    case 0x49fa66: fn_0049fa66(c); return true;
    case 0x49fa72: fn_0049fa72(c); return true;
    case 0x49fa77: fn_0049fa77(c); return true;
    case 0x49fa84: fn_0049fa84(c); return true;
    case 0x49fa8a: fn_0049fa8a(c); return true;
    case 0x49fa92: fn_0049fa92(c); return true;
    case 0x49faa3: fn_0049faa3(c); return true;
    case 0x49faa9: fn_0049faa9(c); return true;
    case 0x49fac3: fn_0049fac3(c); return true;
    case 0x49fae0: fn_0049fae0(c); return true;
    case 0x49faea: fn_0049faea(c); return true;
    case 0x49faf0: fn_0049faf0(c); return true;
    case 0x49faf9: fn_0049faf9(c); return true;
    case 0x49fb09: fn_0049fb09(c); return true;
    case 0x49fb0e: fn_0049fb0e(c); return true;
    case 0x49fb14: fn_0049fb14(c); return true;
    case 0x49fb1f: fn_0049fb1f(c); return true;
    case 0x49fb26: fn_0049fb26(c); return true;
    case 0x49fb2c: fn_0049fb2c(c); return true;
    case 0x49fb2f: fn_0049fb2f(c); return true;
    case 0x49fb36: fn_0049fb36(c); return true;
    case 0x49fb37: fn_0049fb37(c); return true;
    case 0x49fb60: fn_0049fb60(c); return true;
    case 0x49fb76: fn_0049fb76(c); return true;
    case 0x49fb80: fn_0049fb80(c); return true;
    case 0x49fb86: fn_0049fb86(c); return true;
    case 0x49fb8f: fn_0049fb8f(c); return true;
    case 0x49fb93: fn_0049fb93(c); return true;
    case 0x49fb9a: fn_0049fb9a(c); return true;
    case 0x49fba0: fn_0049fba0(c); return true;
    case 0x49fbb6: fn_0049fbb6(c); return true;
    case 0x49fbc0: fn_0049fbc0(c); return true;
    case 0x49fbc6: fn_0049fbc6(c); return true;
    case 0x49fbcf: fn_0049fbcf(c); return true;
    case 0x49fbd3: fn_0049fbd3(c); return true;
    case 0x49fbda: fn_0049fbda(c); return true;
    case 0x49fbe0: fn_0049fbe0(c); return true;
    case 0x49fbf6: fn_0049fbf6(c); return true;
    case 0x49fc00: fn_0049fc00(c); return true;
    case 0x49fc06: fn_0049fc06(c); return true;
    case 0x49fc10: fn_0049fc10(c); return true;
    case 0x49fc15: fn_0049fc15(c); return true;
    case 0x49fc1c: fn_0049fc1c(c); return true;
    case 0x49fc20: fn_0049fc20(c); return true;
    case 0x49fc36: fn_0049fc36(c); return true;
    case 0x49fc40: fn_0049fc40(c); return true;
    case 0x49fc46: fn_0049fc46(c); return true;
    case 0x49fc50: fn_0049fc50(c); return true;
    case 0x49fc55: fn_0049fc55(c); return true;
    case 0x49fc5c: fn_0049fc5c(c); return true;
    case 0x49fc60: fn_0049fc60(c); return true;
    case 0x49fc70: fn_0049fc70(c); return true;
    case 0x49fc79: fn_0049fc79(c); return true;
    case 0x49fc88: fn_0049fc88(c); return true;
    case 0x49fc8e: fn_0049fc8e(c); return true;
    case 0x49fc93: fn_0049fc93(c); return true;
    case 0x49fc95: fn_0049fc95(c); return true;
    case 0x49fca0: fn_0049fca0(c); return true;
    case 0x49fca4: fn_0049fca4(c); return true;
    case 0x49fcac: fn_0049fcac(c); return true;
    case 0x49fcb0: fn_0049fcb0(c); return true;
    case 0x49fcb2: fn_0049fcb2(c); return true;
    case 0x49fcb7: fn_0049fcb7(c); return true;
    case 0x49fcbb: fn_0049fcbb(c); return true;
    case 0x49fcbf: fn_0049fcbf(c); return true;
    case 0x49fcc3: fn_0049fcc3(c); return true;
    case 0x49fcd5: fn_0049fcd5(c); return true;
    case 0x49fcdc: fn_0049fcdc(c); return true;
    case 0x49fce0: fn_0049fce0(c); return true;
    case 0x49fce6: fn_0049fce6(c); return true;
    case 0x49fce9: fn_0049fce9(c); return true;
    case 0x49fcf1: fn_0049fcf1(c); return true;
    case 0x49fcfd: fn_0049fcfd(c); return true;
    case 0x49fd09: fn_0049fd09(c); return true;
    case 0x49fd20: fn_0049fd20(c); return true;
    case 0x49fd3a: fn_0049fd3a(c); return true;
    case 0x49fd44: fn_0049fd44(c); return true;
    case 0x49fd58: fn_0049fd58(c); return true;
    case 0x49fd67: fn_0049fd67(c); return true;
    case 0x49fd6e: fn_0049fd6e(c); return true;
    case 0x49fd7d: fn_0049fd7d(c); return true;
    case 0x49fd84: fn_0049fd84(c); return true;
    case 0x49fd93: fn_0049fd93(c); return true;
    case 0x49fd9a: fn_0049fd9a(c); return true;
    case 0x49fda9: fn_0049fda9(c); return true;
    case 0x49fdb0: fn_0049fdb0(c); return true;
    case 0x49fdb7: fn_0049fdb7(c); return true;
    case 0x49fdb9: fn_0049fdb9(c); return true;
    case 0x49fdbd: fn_0049fdbd(c); return true;
    case 0x49fdce: fn_0049fdce(c); return true;
    case 0x49fdd1: fn_0049fdd1(c); return true;
    case 0x49fdd9: fn_0049fdd9(c); return true;
    case 0x49fdea: fn_0049fdea(c); return true;
    case 0x49fded: fn_0049fded(c); return true;
    case 0x49fe00: fn_0049fe00(c); return true;
    case 0x49fe0f: fn_0049fe0f(c); return true;
    case 0x49fe1a: fn_0049fe1a(c); return true;
    case 0x49fe29: fn_0049fe29(c); return true;
    case 0x49fe35: fn_0049fe35(c); return true;
    case 0x49fe43: fn_0049fe43(c); return true;
    case 0x49fe45: fn_0049fe45(c); return true;
    case 0x49fe47: fn_0049fe47(c); return true;
    case 0x49fe5c: fn_0049fe5c(c); return true;
    case 0x49fe6b: fn_0049fe6b(c); return true;
    case 0x49fe76: fn_0049fe76(c); return true;
    case 0x49fe85: fn_0049fe85(c); return true;
    case 0x49fe87: fn_0049fe87(c); return true;
    case 0x49fe89: fn_0049fe89(c); return true;
    case 0x49fe8d: fn_0049fe8d(c); return true;
    case 0x49fe97: fn_0049fe97(c); return true;
    case 0x49fea2: fn_0049fea2(c); return true;
    case 0x49fea7: fn_0049fea7(c); return true;
    case 0x49feb4: fn_0049feb4(c); return true;
    case 0x49fec0: fn_0049fec0(c); return true;
    case 0x49feec: fn_0049feec(c); return true;
    case 0x49fef7: fn_0049fef7(c); return true;
    case 0x49fefb: fn_0049fefb(c); return true;
    case 0x49ff14: fn_0049ff14(c); return true;
    case 0x49ff1c: fn_0049ff1c(c); return true;
    case 0x49ff24: fn_0049ff24(c); return true;
    case 0x49ff2c: fn_0049ff2c(c); return true;
    case 0x49ff3d: fn_0049ff3d(c); return true;
    case 0x49ff56: fn_0049ff56(c); return true;
    case 0x49ff62: fn_0049ff62(c); return true;
    case 0x49ff69: fn_0049ff69(c); return true;
    case 0x49ff70: fn_0049ff70(c); return true;
    case 0x49ff7a: fn_0049ff7a(c); return true;
    case 0x49ff88: fn_0049ff88(c); return true;
    case 0x49ff96: fn_0049ff96(c); return true;
    case 0x49ffa4: fn_0049ffa4(c); return true;
    case 0x49ffc3: fn_0049ffc3(c); return true;
    case 0x49ffc9: fn_0049ffc9(c); return true;
    case 0x49ffda: fn_0049ffda(c); return true;
    case 0x49ffe0: fn_0049ffe0(c); return true;
    case 0x49ffec: fn_0049ffec(c); return true;
    case 0x49fff7: fn_0049fff7(c); return true;
    case 0x49fffd: fn_0049fffd(c); return true;
    case 0x49ffff: fn_0049ffff(c); return true;
    default: return false;
    }
}
