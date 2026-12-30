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
__attribute__((noinline)) void fn_0071d4d8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0071d4d8 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0071d4dc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0071d4dd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0071d4de POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0071d4df MOV dword ptr FS:[0x0],ECX */
    {   /* 0071d4e6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0071d4e9 RET */
}
__attribute__((noinline)) void fn_0071d4f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0071d4f0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0071d4f6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d4f8 PUSH 0x988bd7 */
        uint32_t v_ = 0x988bd7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d4fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0071d4fe MOV dword ptr FS:[0x0],ESP */
    {   /* 0071d505 SUB ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    {   /* 0071d508 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d509 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0071d50a MOV EBP,ECX */
    {   /* 0071d50c CALL 0x71b080 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d511u);
        recomp_call(c, 0x71b080u);
    }
    c->eip = 0x71d50cu; recomp_jump(c, 0x71d511u); return;
}
__attribute__((noinline)) void fn_0071d511(X86 *RECOMP_CTX c) {
    {   /* 0071d511 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071d513 CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x71d515u; recomp_jump(c, 0x71d818u); return; }  /* 0071d515 JNE 0x71d818 */
    c->eip = 0x71d515u; recomp_jump(c, 0x71d51bu); return;
}
__attribute__((noinline)) void fn_0071d51b(X86 *RECOMP_CTX c) {
    {   /* 0071d51b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x44u));  /* 0071d51c MOV EDI,dword ptr [ESP + 0x44] */
    {   /* 0071d520 CMP EDI,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x71d522u; recomp_jump(c, 0x71d57au); return; }  /* 0071d522 JNE 0x71d57a */
    c->eip = 0x71d522u; recomp_jump(c, 0x71d524u); return;
}
__attribute__((noinline)) void fn_0071d524(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x364u));  /* 0071d524 MOV ECX,dword ptr [EBP + 0x364] */
    {   /* 0071d52a CMP ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71d52cu; recomp_jump(c, 0x71d817u); return; }  /* 0071d52c JE 0x71d817 */
    c->eip = 0x71d52cu; recomp_jump(c, 0x71d532u); return;
}
__attribute__((noinline)) void fn_0071d532(X86 *RECOMP_CTX c) {
    {   /* 0071d532 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d533 CALL 0x72e0e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d538u);
        recomp_call(c, 0x72e0e0u);
    }
    c->eip = 0x71d533u; recomp_jump(c, 0x71d538u); return;
}
__attribute__((noinline)) void fn_0071d538(X86 *RECOMP_CTX c) {
    {   /* 0071d538 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x71d53au; recomp_jump(c, 0x71d817u); return; }  /* 0071d53a JE 0x71d817 */
    c->eip = 0x71d53au; recomp_jump(c, 0x71d540u); return;
}
__attribute__((noinline)) void fn_0071d540(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0071d540 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0071d542 MOV ECX,EAX */
    {   /* 0071d544 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x71d547u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71d544u; recomp_jump(c, 0x71d547u); return;
}
__attribute__((noinline)) void fn_0071d547(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0071d547 MOV EDI,EAX */
    {   /* 0071d549 CMP EDI,ESI */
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
    if (c->eflags_zf) { c->eip = 0x71d54bu; recomp_jump(c, 0x71d817u); return; }  /* 0071d54b JE 0x71d817 */
    c->eip = 0x71d54bu; recomp_jump(c, 0x71d551u); return;
}
__attribute__((noinline)) void fn_0071d551(X86 *RECOMP_CTX c) {
    {   /* 0071d551 CMP word ptr [EDI + 0x20a],SI */
        uint32_t ad_ = (c->r[7] + 0x20au);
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
    if (c->eflags_zf) { c->eip = 0x71d558u; recomp_jump(c, 0x71d572u); return; }  /* 0071d558 JE 0x71d572 */
    c->eip = 0x71d558u; recomp_jump(c, 0x71d55au); return;
}
__attribute__((noinline)) void fn_0071d55a(X86 *RECOMP_CTX c) {
    {   /* 0071d55a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0071d55b MOV ECX,EDI */
    {   /* 0071d55d CALL 0x405090 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d562u);
        recomp_call(c, 0x405090u);
    }
    c->eip = 0x71d55du; recomp_jump(c, 0x71d562u); return;
}
__attribute__((noinline)) void fn_0071d562(X86 *RECOMP_CTX c) {
    {   /* 0071d562 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d563 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d568 CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d56du);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x71d568u; recomp_jump(c, 0x71d56du); return;
}
__attribute__((noinline)) void fn_0071d56d(X86 *RECOMP_CTX c) {
    {   /* 0071d56d ADD ESP,0x8 */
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
    c->r[7] = c->r[0];  /* 0071d570 MOV EDI,EAX */
    c->eip = 0x71d570u; recomp_jump(c, 0x71d572u); return;
}
__attribute__((noinline)) void fn_0071d572(X86 *RECOMP_CTX c) {
    {   /* 0071d572 CMP EDI,ESI */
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
    if (c->eflags_zf) { c->eip = 0x71d574u; recomp_jump(c, 0x71d817u); return; }  /* 0071d574 JE 0x71d817 */
    c->eip = 0x71d574u; recomp_jump(c, 0x71d57au); return;
}
__attribute__((noinline)) void fn_0071d57a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0071d57a MOV ECX,EBP */
    {   /* 0071d57c CALL 0x71aad0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d581u);
        recomp_call(c, 0x71aad0u);
    }
    c->eip = 0x71d57cu; recomp_jump(c, 0x71d581u); return;
}
__attribute__((noinline)) void fn_0071d581(X86 *RECOMP_CTX c) {
    {   /* 0071d581 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71d583u; recomp_jump(c, 0x71d817u); return; }  /* 0071d583 JE 0x71d817 */
    c->eip = 0x71d583u; recomp_jump(c, 0x71d589u); return;
}
__attribute__((noinline)) void fn_0071d589(X86 *RECOMP_CTX c) {
    {   /* 0071d589 PUSH 0x280 */
        uint32_t v_ = 0x280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d58e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d593u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x71d58eu; recomp_jump(c, 0x71d593u); return;
}
__attribute__((noinline)) void fn_0071d593(X86 *RECOMP_CTX c) {
    {   /* 0071d593 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 0071d596 MOV dword ptr [ESP + 0x44],EAX */
    {   /* 0071d59a CMP EAX,ESI */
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
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[6]));  /* 0071d59c MOV dword ptr [ESP + 0x3c],ESI */
    if (c->eflags_zf) { c->eip = 0x71d5a0u; recomp_jump(c, 0x71d5acu); return; }  /* 0071d5a0 JE 0x71d5ac */
    c->eip = 0x71d5a0u; recomp_jump(c, 0x71d5a2u); return;
}
__attribute__((noinline)) void fn_0071d5a2(X86 *RECOMP_CTX c) {
    {   /* 0071d5a2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0071d5a3 MOV ECX,EAX */
    {   /* 0071d5a5 CALL 0x702600 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d5aau);
        recomp_call(c, 0x702600u);
    }
    c->eip = 0x71d5a5u; recomp_jump(c, 0x71d5aau); return;
}
__attribute__((noinline)) void fn_0071d5aa(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0071d5aa MOV ESI,EAX */
    c->eip = 0x71d5aau; recomp_jump(c, 0x71d5acu); return;
}
__attribute__((noinline)) void fn_0071d5ac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0071d5ac MOV EAX,dword ptr [EDI] */
    {   /* 0071d5ae PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d5af PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d5b1 OR EBX,0xffffffff */
        uint32_t r_ = (c->r[3] | 0xffffffffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071d5b4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0071d5b5 MOV ECX,EDI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[3]));  /* 0071d5b7 MOV dword ptr [ESP + 0x48],EBX */
    {   /* 0071d5bb CALL dword ptr [EAX + 0x84] */
        uint32_t t_ = rd32((c->r[0] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x71d5c1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71d5bbu; recomp_jump(c, 0x71d5c1u); return;
}
__attribute__((noinline)) void fn_0071d5c1(X86 *RECOMP_CTX c) {
    {   /* 0071d5c1 PUSH 0xa3ce38 */
        uint32_t v_ = 0xa3ce38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071d5c6 MOV ECX,ESI */
    {   /* 0071d5c8 CALL 0x6f14d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d5cdu);
        recomp_call(c, 0x6f14d0u);
    }
    c->eip = 0x71d5c8u; recomp_jump(c, 0x71d5cdu); return;
}
__attribute__((noinline)) void fn_0071d5cd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x17cu)));  /* 0071d5cd FLD float ptr [EDI + 0x17c] */
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0071d5d3 FLD float ptr [0x9eb4e0] */
    c->r[1] = (c->r[5] + 0x340u);  /* 0071d5d9 LEA ECX,dword ptr [EBP + 0x340] */
    fset(c, 0, fx87(c, fdivz(c, ST(c, 0), ST(c, 1))));  /* 0071d5df FDIV ST1 */
    {   /* 0071d5e1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x30u);  /* 0071d5e2 LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 0071d5e6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d5e7 FSTP float ptr [ESP + 0x50] */
        wrf32((c->r[4] + 0x50u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0071d5eb FSTP ST0 */
    {   /* 0071d5ed CALL 0x43a3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d5f2u);
        recomp_call(c, 0x43a3b0u);
    }
    c->eip = 0x71d5edu; recomp_jump(c, 0x71d5f2u); return;
}
__attribute__((noinline)) void fn_0071d5f2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 0071d5f2 FLD float ptr [ESP + 0x50] */
    {   /* 0071d5f6 ADD ESP,0x8 */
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
    {   /* 0071d5f9 FMUL float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x48u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x48u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = (c->r[6] + 0x13cu);  /* 0071d609 LEA EAX,dword ptr [ESI + 0x13c] */
    {   /* 0071d60f FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0071d613 MOV ECX,dword ptr [ESP + 0x20] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0071d617 MOV dword ptr [EAX],ECX */
    {   /* 0071d619 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0071d61d MOV EDX,dword ptr [ESP + 0x24] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0071d621 MOV dword ptr [EAX + 0x4],EDX */
    {   /* 0071d624 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0071d628 MOV ECX,dword ptr [ESP + 0x28] */
    fpush(c, (double)rdf32(0xa60f94u));  /* 0071d62c FLD float ptr [0xa60f94] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0071d632 MOV dword ptr [EAX + 0x8],ECX */
    fpush(c, (double)rdf32((c->r[7] + 0x17cu)));  /* 0071d635 FLD float ptr [EDI + 0x17c] */
    {   /* 0071d63b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071d63d FNSTSW AX */
    {   /* 0071d63f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x71d642u; recomp_jump(c, 0x71d658u); return; }  /* 0071d642 JNP 0x71d658 */
    c->eip = 0x71d642u; recomp_jump(c, 0x71d644u); return;
}
__attribute__((noinline)) void fn_0071d644(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x17cu)));  /* 0071d644 FLD float ptr [EDI + 0x17c] */
    {   /* 0071d64a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 0071d650 FABS */
    {   /* 0071d652 FSTP float ptr [ESI + 0x148] */
        wrf32((c->r[6] + 0x148u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x71d652u; recomp_jump(c, 0x71d658u); return;
}
__attribute__((noinline)) void fn_0071d658(X86 *RECOMP_CTX c) {
    {   /* 0071d658 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d65d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d662u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x71d65du; recomp_jump(c, 0x71d662u); return;
}
__attribute__((noinline)) void fn_0071d662(X86 *RECOMP_CTX c) {
    {   /* 0071d662 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[0]));  /* 0071d665 MOV dword ptr [ESP + 0x48],EAX */
    {   /* 0071d669 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x1u));  /* 0071d66b MOV dword ptr [ESP + 0x40],0x1 */
    if (c->eflags_zf) { c->eip = 0x71d673u; recomp_jump(c, 0x71d67eu); return; }  /* 0071d673 JE 0x71d67e */
    c->eip = 0x71d673u; recomp_jump(c, 0x71d675u); return;
}
__attribute__((noinline)) void fn_0071d675(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0071d675 MOV ECX,EAX */
    {   /* 0071d677 CALL 0x405310 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d67cu);
        recomp_call(c, 0x405310u);
    }
    c->eip = 0x71d677u; recomp_jump(c, 0x71d67cu); return;
}
__attribute__((noinline)) void fn_0071d67c(X86 *RECOMP_CTX c) {
    c->eip = 0x71d67cu; recomp_jump(c, 0x71d680u); return;  /* 0071d67c JMP 0x71d680 */
}
__attribute__((noinline)) void fn_0071d67e(X86 *RECOMP_CTX c) {
    {   /* 0071d67e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71d67eu; recomp_jump(c, 0x71d680u); return;
}
__attribute__((noinline)) void fn_0071d680(X86 *RECOMP_CTX c) {
    {   /* 0071d680 AND byte ptr [EAX + 0x100],0xc7 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xc7u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071d687 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071d688 MOV ECX,ESI */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[3]));  /* 0071d68a MOV dword ptr [ESP + 0x44],EBX */
    {   /* 0071d68e CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d693u);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x71d68eu; recomp_jump(c, 0x71d693u); return;
}
__attribute__((noinline)) void fn_0071d693(X86 *RECOMP_CTX c) {
    {   /* 0071d693 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d698 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d69du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x71d698u; recomp_jump(c, 0x71d69du); return;
}
__attribute__((noinline)) void fn_0071d69d(X86 *RECOMP_CTX c) {
    {   /* 0071d69d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[0]));  /* 0071d6a0 MOV dword ptr [ESP + 0x48],EAX */
    {   /* 0071d6a4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x2u));  /* 0071d6a6 MOV dword ptr [ESP + 0x40],0x2 */
    if (c->eflags_zf) { c->eip = 0x71d6aeu; recomp_jump(c, 0x71d6b9u); return; }  /* 0071d6ae JE 0x71d6b9 */
    c->eip = 0x71d6aeu; recomp_jump(c, 0x71d6b0u); return;
}
__attribute__((noinline)) void fn_0071d6b0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0071d6b0 MOV ECX,EAX */
    {   /* 0071d6b2 CALL 0x405370 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d6b7u);
        recomp_call(c, 0x405370u);
    }
    c->eip = 0x71d6b2u; recomp_jump(c, 0x71d6b7u); return;
}
__attribute__((noinline)) void fn_0071d6b7(X86 *RECOMP_CTX c) {
    c->eip = 0x71d6b7u; recomp_jump(c, 0x71d6bbu); return;  /* 0071d6b7 JMP 0x71d6bb */
}
__attribute__((noinline)) void fn_0071d6b9(X86 *RECOMP_CTX c) {
    {   /* 0071d6b9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71d6b9u; recomp_jump(c, 0x71d6bbu); return;
}
__attribute__((noinline)) void fn_0071d6bb(X86 *RECOMP_CTX c) {
    c->r[7] = 0x3u;  /* 0071d6bb MOV EDI,0x3 */
    {   /* 0071d6c0 OR word ptr [EAX + 0x100],DI */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd16(ad_) | (uint16_t)c->r[7]) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071d6c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071d6c8 MOV ECX,ESI */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[3]));  /* 0071d6ca MOV dword ptr [ESP + 0x44],EBX */
    {   /* 0071d6ce CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d6d3u);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x71d6ceu; recomp_jump(c, 0x71d6d3u); return;
}
__attribute__((noinline)) void fn_0071d6d3(X86 *RECOMP_CTX c) {
    {   /* 0071d6d3 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d6d8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d6ddu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x71d6d8u; recomp_jump(c, 0x71d6ddu); return;
}
__attribute__((noinline)) void fn_0071d6dd(X86 *RECOMP_CTX c) {
    {   /* 0071d6dd ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[0]));  /* 0071d6e0 MOV dword ptr [ESP + 0x48],EAX */
    {   /* 0071d6e4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[7]));  /* 0071d6e6 MOV dword ptr [ESP + 0x40],EDI */
    if (c->eflags_zf) { c->eip = 0x71d6eau; recomp_jump(c, 0x71d6f5u); return; }  /* 0071d6ea JE 0x71d6f5 */
    c->eip = 0x71d6eau; recomp_jump(c, 0x71d6ecu); return;
}
__attribute__((noinline)) void fn_0071d6ec(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0071d6ec MOV ECX,EAX */
    {   /* 0071d6ee CALL 0x405340 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d6f3u);
        recomp_call(c, 0x405340u);
    }
    c->eip = 0x71d6eeu; recomp_jump(c, 0x71d6f3u); return;
}
__attribute__((noinline)) void fn_0071d6f3(X86 *RECOMP_CTX c) {
    c->eip = 0x71d6f3u; recomp_jump(c, 0x71d6f7u); return;  /* 0071d6f3 JMP 0x71d6f7 */
}
__attribute__((noinline)) void fn_0071d6f5(X86 *RECOMP_CTX c) {
    {   /* 0071d6f5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71d6f5u; recomp_jump(c, 0x71d6f7u); return;
}
__attribute__((noinline)) void fn_0071d6f7(X86 *RECOMP_CTX c) {
    {   /* 0071d6f7 OR byte ptr [EAX + 0x100],0x1 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071d6fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071d6ff MOV ECX,ESI */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[3]));  /* 0071d701 MOV dword ptr [ESP + 0x44],EBX */
    {   /* 0071d705 CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d70au);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x71d705u; recomp_jump(c, 0x71d70au); return;
}
__attribute__((noinline)) void fn_0071d70a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x48u);  /* 0071d70a LEA EDX,dword ptr [ESP + 0x48] */
    {   /* 0071d70e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0071d70f MOV ECX,EBP */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0071d711 MOV dword ptr [ESP + 0x18],0x0 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0071d719 MOV dword ptr [ESP + 0x1c],0x0 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0071d721 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 0071d729 CALL 0x571200 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d72eu);
        recomp_call(c, 0x571200u);
    }
    c->eip = 0x71d729u; recomp_jump(c, 0x71d72eu); return;
}
__attribute__((noinline)) void fn_0071d72e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0071d72e MOV EDX,dword ptr [EAX] */
    c->r[1] = (c->r[4] + 0x14u);  /* 0071d730 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0071d734 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d735 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d736 CALL 0x74a4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d73bu);
        recomp_call(c, 0x74a4a0u);
    }
    c->eip = 0x71d736u; recomp_jump(c, 0x71d73bu); return;
}
__attribute__((noinline)) void fn_0071d73b(X86 *RECOMP_CTX c) {
    {   /* 0071d73b PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d740 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d745u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x71d740u; recomp_jump(c, 0x71d745u); return;
}
__attribute__((noinline)) void fn_0071d745(X86 *RECOMP_CTX c) {
    {   /* 0071d745 ADD ESP,0xc */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0071d748 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0071d74c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x4u));  /* 0071d74e MOV dword ptr [ESP + 0x40],0x4 */
    if (c->eflags_zf) { c->eip = 0x71d756u; recomp_jump(c, 0x71d761u); return; }  /* 0071d756 JE 0x71d761 */
    c->eip = 0x71d756u; recomp_jump(c, 0x71d758u); return;
}
__attribute__((noinline)) void fn_0071d758(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0071d758 MOV ECX,EAX */
    {   /* 0071d75a CALL 0x6ffd60 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d75fu);
        recomp_call(c, 0x6ffd60u);
    }
    c->eip = 0x71d75au; recomp_jump(c, 0x71d75fu); return;
}
__attribute__((noinline)) void fn_0071d75f(X86 *RECOMP_CTX c) {
    c->eip = 0x71d75fu; recomp_jump(c, 0x71d763u); return;  /* 0071d75f JMP 0x71d763 */
}
__attribute__((noinline)) void fn_0071d761(X86 *RECOMP_CTX c) {
    {   /* 0071d761 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71d761u; recomp_jump(c, 0x71d763u); return;
}
__attribute__((noinline)) void fn_0071d763(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xacf814u);  /* 0071d763 MOV EDX,dword ptr [0xacf814] */
    c->r[1] = (c->r[0] + 0x104u);  /* 0071d769 LEA ECX,dword ptr [EAX + 0x104] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0071d76f MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xacf818u);  /* 0071d771 MOV EDX,dword ptr [0xacf818] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0071d777 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(0xacf81cu);  /* 0071d77a MOV EDX,dword ptr [0xacf81c] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0071d780 MOV dword ptr [ECX + 0x8],EDX */
    c->r[1] = rd32((c->r[0] + 0x13cu));  /* 0071d783 MOV ECX,dword ptr [EAX + 0x13c] */
    {   /* 0071d789 INC ECX */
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
    wr32((c->r[0] + 0x13cu), (uint32_t)(c->r[1]));  /* 0071d78a MOV dword ptr [EAX + 0x13c],ECX */
    c->r[7] = rd32(0xacf814u);  /* 0071d790 MOV EDI,dword ptr [0xacf814] */
    c->r[2] = (c->r[0] + 0x110u);  /* 0071d796 LEA EDX,dword ptr [EAX + 0x110] */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 0071d79c MOV dword ptr [EDX],EDI */
    c->r[7] = rd32(0xacf818u);  /* 0071d79e MOV EDI,dword ptr [0xacf818] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[7]));  /* 0071d7a4 MOV dword ptr [EDX + 0x4],EDI */
    c->r[7] = rd32(0xacf81cu);  /* 0071d7a7 MOV EDI,dword ptr [0xacf81c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[7]));  /* 0071d7ad MOV dword ptr [EDX + 0x8],EDI */
    {   /* 0071d7b0 INC ECX */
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
    wr32((c->r[0] + 0x13cu), (uint32_t)(c->r[1]));  /* 0071d7b1 MOV dword ptr [EAX + 0x13c],ECX */
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0071d7b7 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[2] = (c->r[0] + 0x128u);  /* 0071d7bb LEA EDX,dword ptr [EAX + 0x128] */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 0071d7c1 MOV dword ptr [EDX],EDI */
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0071d7c3 MOV EDI,dword ptr [ESP + 0x18] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[7]));  /* 0071d7c7 MOV dword ptr [EDX + 0x4],EDI */
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0071d7ca MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 0071d7ce INC ECX */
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
    wr32((c->r[0] + 0x13cu), (uint32_t)(c->r[1]));  /* 0071d7cf MOV dword ptr [EAX + 0x13c],ECX */
    {   /* 0071d7d5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071d7d6 MOV ECX,ESI */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[3]));  /* 0071d7d8 MOV dword ptr [ESP + 0x44],EBX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[7]));  /* 0071d7dc MOV dword ptr [EDX + 0x8],EDI */
    {   /* 0071d7df CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d7e4u);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x71d7dfu; recomp_jump(c, 0x71d7e4u); return;
}
__attribute__((noinline)) void fn_0071d7e4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0071d7e4 MOV ECX,EBP */
    {   /* 0071d7e6 CALL 0x71aad0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d7ebu);
        recomp_call(c, 0x71aad0u);
    }
    c->eip = 0x71d7e6u; recomp_jump(c, 0x71d7ebu); return;
}
__attribute__((noinline)) void fn_0071d7eb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0071d7eb MOV EDX,dword ptr [EAX] */
    {   /* 0071d7ed PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0071d7ee MOV ECX,EAX */
    {   /* 0071d7f0 CALL dword ptr [EDX + 0x90] */
        uint32_t t_ = rd32((c->r[2] + 0x90u));
        c->r[4] -= 4; wr32(c->r[4], 0x71d7f6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71d7f0u; recomp_jump(c, 0x71d7f6u); return;
}
__attribute__((noinline)) void fn_0071d7f6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0071d7f6 MOV ECX,ESI */
    {   /* 0071d7f8 CALL 0x6fd410 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d7fdu);
        recomp_call(c, 0x6fd410u);
    }
    c->eip = 0x71d7f8u; recomp_jump(c, 0x71d7fdu); return;
}
__attribute__((noinline)) void fn_0071d7fd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb48784u);  /* 0071d7fd MOV EAX,dword ptr [0xb48784] */
    {   /* 0071d802 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071d804 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x71d805u; recomp_jump(c, 0x71d80du); return; }  /* 0071d805 JE 0x71d80d */
    c->eip = 0x71d805u; recomp_jump(c, 0x71d807u); return;
}
__attribute__((noinline)) void fn_0071d807(X86 *RECOMP_CTX c) {
    {   /* 0071d807 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d808 CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x71d80au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71d808u; recomp_jump(c, 0x71d80au); return;
}
__attribute__((noinline)) void fn_0071d80a(X86 *RECOMP_CTX c) {
    {   /* 0071d80a ADD ESP,0x4 */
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
    c->eip = 0x71d80au; recomp_jump(c, 0x71d80du); return;
}
__attribute__((noinline)) void fn_0071d80d(X86 *RECOMP_CTX c) {
    {   /* 0071d80d OR dword ptr [EBP + 0x1f4],0x8000 */
        uint32_t ad_ = (c->r[5] + 0x1f4u);
        uint32_t r_ = (rd32(ad_) | 0x8000u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71d80du; recomp_jump(c, 0x71d817u); return;
}
__attribute__((noinline)) void fn_0071d817(X86 *RECOMP_CTX c) {
    {   /* 0071d817 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x71d817u; recomp_jump(c, 0x71d818u); return;
}
__attribute__((noinline)) void fn_0071d818(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0071d818 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0071d81c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0071d81d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0071d81e MOV dword ptr FS:[0x0],ECX */
    {   /* 0071d825 ADD ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0071d828 RET 0x4 */
}
__attribute__((noinline)) void fn_0071d830(X86 *RECOMP_CTX c) {
    {   /* 0071d830 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d831 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0071d832 MOV EDI,ECX */
    {   /* 0071d834 CALL 0x71b080 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d839u);
        recomp_call(c, 0x71b080u);
    }
    c->eip = 0x71d834u; recomp_jump(c, 0x71d839u); return;
}
__attribute__((noinline)) void fn_0071d839(X86 *RECOMP_CTX c) {
    {   /* 0071d839 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71d83bu; recomp_jump(c, 0x71d87bu); return; }  /* 0071d83b JE 0x71d87b */
    c->eip = 0x71d83bu; recomp_jump(c, 0x71d83du); return;
}
__attribute__((noinline)) void fn_0071d83d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x104u));  /* 0071d83d MOV ECX,dword ptr [EAX + 0x104] */
    {   /* 0071d843 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71d845u; recomp_jump(c, 0x71d87bu); return; }  /* 0071d845 JE 0x71d87b */
    c->eip = 0x71d845u; recomp_jump(c, 0x71d847u); return;
}
__attribute__((noinline)) void fn_0071d847(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0071d847 MOV EDX,dword ptr [ECX] */
    {   /* 0071d849 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x8u);  /* 0071d84a LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0071d84e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d84f CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x71d855u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71d84fu; recomp_jump(c, 0x71d855u); return;
}
__attribute__((noinline)) void fn_0071d855(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0071d855 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0071d859 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71d85bu; recomp_jump(c, 0x71d87bu); return; }  /* 0071d85b JE 0x71d87b */
    c->eip = 0x71d85bu; recomp_jump(c, 0x71d85du); return;
}
__attribute__((noinline)) void fn_0071d85d(X86 *RECOMP_CTX c) {
    {   /* 0071d85d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0071d85e MOV ESI,EAX */
    {   /* 0071d860 ADD EAX,0x4 */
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
    {   /* 0071d863 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d864 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x71d86au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71d864u; recomp_jump(c, 0x71d86au); return;
}
__attribute__((noinline)) void fn_0071d86a(X86 *RECOMP_CTX c) {
    {   /* 0071d86a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71d86cu; recomp_jump(c, 0x71d87au); return; }  /* 0071d86c JNE 0x71d87a */
    c->eip = 0x71d86cu; recomp_jump(c, 0x71d86eu); return;
}
__attribute__((noinline)) void fn_0071d86e(X86 *RECOMP_CTX c) {
    {   /* 0071d86e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71d870u; recomp_jump(c, 0x71d87au); return; }  /* 0071d870 JE 0x71d87a */
    c->eip = 0x71d870u; recomp_jump(c, 0x71d872u); return;
}
__attribute__((noinline)) void fn_0071d872(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0071d872 MOV EDX,dword ptr [ESI] */
    {   /* 0071d874 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071d876 MOV ECX,ESI */
    {   /* 0071d878 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x71d87au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71d878u; recomp_jump(c, 0x71d87au); return;
}
__attribute__((noinline)) void fn_0071d87a(X86 *RECOMP_CTX c) {
    {   /* 0071d87a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x71d87au; recomp_jump(c, 0x71d87bu); return;
}
__attribute__((noinline)) void fn_0071d87b(X86 *RECOMP_CTX c) {
    {   /* 0071d87b AND dword ptr [EDI + 0x1f4],0xffff7fff */
        uint32_t ad_ = (c->r[7] + 0x1f4u);
        uint32_t r_ = (rd32(ad_) & 0xffff7fffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071d885 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0071d886 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0071d887 RET */
}
__attribute__((noinline)) void fn_0071d890(X86 *RECOMP_CTX c) {
    {   /* 0071d890 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0071d891 MOV EBP,ESP */
    {   /* 0071d893 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071d896 SUB ESP,0x5c */
        uint32_t a_ = c->r[4], b_ = 0x5cu;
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
    {   /* 0071d899 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0071d89a MOV ESI,ECX */
    {   /* 0071d89c TEST byte ptr [ESI + 0x1f4],0x1 */
        uint32_t r_ = (rd8((c->r[6] + 0x1f4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71d8a3u; recomp_jump(c, 0x71da2eu); return; }  /* 0071d8a3 JE 0x71da2e */
    c->eip = 0x71d8a3u; recomp_jump(c, 0x71d8a9u); return;
}
__attribute__((noinline)) void fn_0071d8a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1f4u));  /* 0071d8a9 MOV EAX,dword ptr [ESI + 0x1f4] */
    c->r[0] = shr32_f(c, c->r[0], 0x12u);  /* 0071d8af SHR EAX,0x12 */
    {   /* 0071d8b2 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71d8b4u; recomp_jump(c, 0x71da2eu); return; }  /* 0071d8b4 JNE 0x71da2e */
    c->eip = 0x71d8b4u; recomp_jump(c, 0x71d8bau); return;
}
__attribute__((noinline)) void fn_0071d8ba(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x30cu)));  /* 0071d8ba FLD float ptr [ESI + 0x30c] */
    {   /* 0071d8c0 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071d8c6 FNSTSW AX */
    {   /* 0071d8c8 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71d8cbu; recomp_jump(c, 0x71da2eu); return; }  /* 0071d8cb JNE 0x71da2e */
    c->eip = 0x71d8cbu; recomp_jump(c, 0x71d8d1u); return;
}
__attribute__((noinline)) void fn_0071d8d1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 0071d8d1 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0071d8d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x364u));  /* 0071d8d6 MOV ECX,dword ptr [ESI + 0x364] */
    {   /* 0071d8dc CALL 0x66e090 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d8e1u);
        recomp_call(c, 0x66e090u);
    }
    c->eip = 0x71d8dcu; recomp_jump(c, 0x71d8e1u); return;
}
__attribute__((noinline)) void fn_0071d8e1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa3d1acu));  /* 0071d8e1 FLD float ptr [0xa3d1ac] */
    c->r[2] = rd32((c->r[6] + 0x240u));  /* 0071d8e7 MOV EDX,dword ptr [ESI + 0x240] */
    c->r[0] = rd32((c->r[6] + 0x244u));  /* 0071d8ed MOV EAX,dword ptr [ESI + 0x244] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[2]));  /* 0071d8f3 MOV dword ptr [ESP + 0x8],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0071d8f7 FLD float ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0071d8fb MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0071d8ff FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071d901 FNSTSW AX */
    {   /* 0071d903 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71d906u; recomp_jump(c, 0x71d92fu); return; }  /* 0071d906 JP 0x71d92f */
    c->eip = 0x71d906u; recomp_jump(c, 0x71d908u); return;
}
__attribute__((noinline)) void fn_0071d908(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0071d908 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0071d90c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d90d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071d90f MOV ECX,ESI */
    {   /* 0071d911 CALL 0x71b4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d916u);
        recomp_call(c, 0x71b4c0u);
    }
    c->eip = 0x71d911u; recomp_jump(c, 0x71d916u); return;
}
__attribute__((noinline)) void fn_0071d916(X86 *RECOMP_CTX c) {
    {   /* 0071d916 MOVAPS XMM0,xmmword ptr [ESP + 0x10] */
        uint32_t s0_ = rd32((c->r[4] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[2] = (c->r[4] + 0xcu);  /* 0071d91b LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0071d91f SHUFPS XMM0,XMM0,0xaa */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s2_;
    }
    wrf32(c->r[2], xmm_f32(c, 0));  /* 0071d923 MOVSS dword ptr [EDX],XMM0 */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0071d927 MOV EAX,dword ptr [ESP + 0xc] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0071d92b MOV dword ptr [ESP + 0x8],EAX */
    c->eip = 0x71d92bu; recomp_jump(c, 0x71d92fu); return;
}
__attribute__((noinline)) void fn_0071d92f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa3d1acu));  /* 0071d92f FLD float ptr [0xa3d1ac] */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0071d935 FLD float ptr [ESP + 0x4] */
    {   /* 0071d939 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071d93b FNSTSW AX */
    {   /* 0071d93d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71d940u; recomp_jump(c, 0x71d969u); return; }  /* 0071d940 JP 0x71d969 */
    c->eip = 0x71d940u; recomp_jump(c, 0x71d942u); return;
}
__attribute__((noinline)) void fn_0071d942(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0071d942 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0071d946 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071d947 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071d949 MOV ECX,ESI */
    {   /* 0071d94b CALL 0x71b4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71d950u);
        recomp_call(c, 0x71b4c0u);
    }
    c->eip = 0x71d94bu; recomp_jump(c, 0x71d950u); return;
}
__attribute__((noinline)) void fn_0071d950(X86 *RECOMP_CTX c) {
    {   /* 0071d950 MOVAPS XMM0,xmmword ptr [ESP + 0x10] */
        uint32_t s0_ = rd32((c->r[4] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[2] = (c->r[4] + 0xcu);  /* 0071d955 LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0071d959 SHUFPS XMM0,XMM0,0xaa */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s2_;
    }
    wrf32(c->r[2], xmm_f32(c, 0));  /* 0071d95d MOVSS dword ptr [EDX],XMM0 */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0071d961 MOV EAX,dword ptr [ESP + 0xc] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0071d965 MOV dword ptr [ESP + 0x4],EAX */
    c->eip = 0x71d965u; recomp_jump(c, 0x71d969u); return;
}
__attribute__((noinline)) void fn_0071d969(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0071d969 FLD float ptr [ESP + 0x4] */
    {   /* 0071d96d FSUB float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 0071d971 FLD float ptr [0xa60f94] */
    fpush_st(c, 1);  /* 0071d977 FLD ST1 */
    {   /* 0071d979 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071d97b FNSTSW AX */
    {   /* 0071d97d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x71d980u; recomp_jump(c, 0x71d9d9u); return; }  /* 0071d980 JNP 0x71d9d9 */
    c->eip = 0x71d980u; recomp_jump(c, 0x71d982u); return;
}
__attribute__((noinline)) void fn_0071d982(X86 *RECOMP_CTX c) {
    {   /* 0071d982 FDIV float ptr [ESI + 0x3a4] */
        double v_ = (double)rdf32((c->r[6] + 0x3a4u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    fpush(c, 1.0);  /* 0071d988 FLD1 */
    {   /* 0071d98a FPATAN */
        fset(c, 1, fx87_exact(c, atan2(ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0071d98c FCOM float ptr [0xa60f94] */
    fpush(c, (double)rdf32(0xad0b48u));  /* 0071d992 FLD float ptr [0xad0b48] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071d998 FNSTSW AX */
    {   /* 0071d99a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71d99du; recomp_jump(c, 0x71d9bcu); return; }  /* 0071d99d JNE 0x71d9bc */
    c->eip = 0x71d99du; recomp_jump(c, 0x71d99fu); return;
}
__attribute__((noinline)) void fn_0071d99f(X86 *RECOMP_CTX c) {
    {   /* 0071d99f FMUL float ptr [0x9fe874] */
        double v_ = (double)rdf32(0x9fe874u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0071d9a5 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x8u)));  /* 0071d9a9 FCOM float ptr [ESP + 0x8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071d9ad FNSTSW AX */
    {   /* 0071d9af TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71d9b2u; recomp_jump(c, 0x71d9e1u); return; }  /* 0071d9b2 JNE 0x71d9e1 */
    c->eip = 0x71d9b2u; recomp_jump(c, 0x71d9b4u); return;
}
__attribute__((noinline)) void fn_0071d9b4(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0071d9b4 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0071d9b6 FLD float ptr [ESP + 0x8] */
    c->eip = 0x71d9bau; recomp_jump(c, 0x71d9e1u); return;  /* 0071d9ba JMP 0x71d9e1 */
}
__attribute__((noinline)) void fn_0071d9bc(X86 *RECOMP_CTX c) {
    {   /* 0071d9bc FMUL float ptr [0xa12e14] */
        double v_ = (double)rdf32(0xa12e14u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0071d9c2 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x8u)));  /* 0071d9c6 FCOM float ptr [ESP + 0x8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071d9ca FNSTSW AX */
    {   /* 0071d9cc TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71d9cfu; recomp_jump(c, 0x71d9e1u); return; }  /* 0071d9cf JP 0x71d9e1 */
    c->eip = 0x71d9cfu; recomp_jump(c, 0x71d9d1u); return;
}
__attribute__((noinline)) void fn_0071d9d1(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0071d9d1 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0071d9d3 FLD float ptr [ESP + 0x8] */
    c->eip = 0x71d9d7u; recomp_jump(c, 0x71d9e1u); return;  /* 0071d9d7 JMP 0x71d9e1 */
}
__attribute__((noinline)) void fn_0071d9d9(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0071d9d9 FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 0071d9db FLD float ptr [0xa60f94] */
    c->eip = 0x71d9dbu; recomp_jump(c, 0x71d9e1u); return;
}
__attribute__((noinline)) void fn_0071d9e1(X86 *RECOMP_CTX c) {
    {   /* 0071d9e1 FSUB float ptr [ESI + 0x32c] */
        double v_ = (double)rdf32((c->r[6] + 0x32cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 0071d9e7 FLD float ptr [0xa60f94] */
    fpush_st(c, 1);  /* 0071d9ed FLD ST1 */
    {   /* 0071d9ef FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071d9f1 FNSTSW AX */
    {   /* 0071d9f3 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x71d9f6u; recomp_jump(c, 0x71da2cu); return; }  /* 0071d9f6 JNP 0x71da2c */
    c->eip = 0x71d9f6u; recomp_jump(c, 0x71d9f8u); return;
}
__attribute__((noinline)) void fn_0071d9f8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x330u)));  /* 0071d9f8 FLD float ptr [ESI + 0x330] */
    {   /* 0071d9fe FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071da04 FNSTSW AX */
    {   /* 0071da06 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71da09u; recomp_jump(c, 0x71da15u); return; }  /* 0071da09 JNE 0x71da15 */
    c->eip = 0x71da09u; recomp_jump(c, 0x71da0bu); return;
}
__attribute__((noinline)) void fn_0071da0b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x330u), (uint32_t)(0x3f800000u));  /* 0071da0b MOV dword ptr [ESI + 0x330],0x3f800000 */
    c->eip = 0x71da0bu; recomp_jump(c, 0x71da15u); return;
}
__attribute__((noinline)) void fn_0071da15(X86 *RECOMP_CTX c) {
    {   /* 0071da15 FMUL float ptr [ESI + 0x330] */
        double v_ = (double)rdf32((c->r[6] + 0x330u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0071da1b FADD float ptr [ESI + 0x32c] */
        double v_ = (double)rdf32((c->r[6] + 0x32cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0071da21 FSTP float ptr [ESI + 0x32c] */
        wrf32((c->r[6] + 0x32cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071da27 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 0071da28 MOV ESP,EBP */
    {   /* 0071da2a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0071da2b RET */
}
__attribute__((noinline)) void fn_0071da2c(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0071da2c FSTP ST0 */
    c->eip = 0x71da2cu; recomp_jump(c, 0x71da2eu); return;
}
__attribute__((noinline)) void fn_0071da2e(X86 *RECOMP_CTX c) {
    {   /* 0071da2e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 0071da2f MOV ESP,EBP */
    {   /* 0071da31 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0071da32 RET */
}
__attribute__((noinline)) void fn_0071da40(X86 *RECOMP_CTX c) {
    {   /* 0071da40 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0071da41 MOV EBP,ESP */
    {   /* 0071da43 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071da46 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071da48 PUSH 0x988c03 */
        uint32_t v_ = 0x988c03u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0071da4d MOV EAX,dword ptr FS:[0x0] */
    {   /* 0071da53 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0071da54 MOV dword ptr FS:[0x0],ESP */
    {   /* 0071da5b SUB ESP,0x1e8 */
        uint32_t a_ = c->r[4], b_ = 0x1e8u;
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
    {   /* 0071da61 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0071da62 MOV EBX,ECX */
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0071da64 MOV ECX,dword ptr [EBX + 0x4] */
    c->r[0] = 0x800000u;  /* 0071da67 MOV EAX,0x800000 */
    {   /* 0071da6c AND ECX,0xfffffffb */
        uint32_t r_ = (c->r[1] & 0xfffffffbu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071da6f XORPS XMM0,XMM0 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d0_ ^ s0_;
        c->xmm[0][1] = d1_ ^ s1_;
        c->xmm[0][2] = d2_ ^ s2_;
        c->xmm[0][3] = d3_ ^ s3_;
    }
    {   /* 0071da72 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071da73 MOVAPS xmmword ptr [EBX + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[3] + 0x40u) + 0u, s0_);
        wr32((c->r[3] + 0x40u) + 4u, s1_);
        wr32((c->r[3] + 0x40u) + 8u, s2_);
        wr32((c->r[3] + 0x40u) + 12u, s3_);
    }
    wr32((c->r[3] + 0x54u), (uint32_t)(c->r[0]));  /* 0071da77 MOV dword ptr [EBX + 0x54],EAX */
    wr32((c->r[3] + 0x50u), (uint32_t)(c->r[0]));  /* 0071da7a MOV dword ptr [EBX + 0x50],EAX */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[1]));  /* 0071da7d MOV dword ptr [EBX + 0x4],ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x6u))) & 0xffu);  /* 0071da80 MOV AL,byte ptr [EBX + 0x6] */
    {   /* 0071da83 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071da85 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071da87 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x9cu), (uint32_t)(c->r[3]));  /* 0071da88 MOV dword ptr [ESP + 0x9c],EBX */
    {   /* 0071da8f MOVAPS xmmword ptr [ESP + 0xe0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xe0u) + 0u, s0_);
        wr32((c->r[4] + 0xe0u) + 4u, s1_);
        wr32((c->r[4] + 0xe0u) + 8u, s2_);
        wr32((c->r[4] + 0xe0u) + 12u, s3_);
    }
    if (c->eflags_zf) { c->eip = 0x71da97u; recomp_jump(c, 0x71da9fu); return; }  /* 0071da97 JE 0x71da9f */
    c->eip = 0x71da97u; recomp_jump(c, 0x71da99u); return;
}
__attribute__((noinline)) void fn_0071da99(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x1c8u), (uint32_t)(c->r[6]));  /* 0071da99 MOV dword ptr [EBX + 0x1c8],ESI */
    c->eip = 0x71da99u; recomp_jump(c, 0x71da9fu); return;
}
__attribute__((noinline)) void fn_0071da9f(X86 *RECOMP_CTX c) {
    {   /* 0071da9f MOVAPS XMM0,xmmword ptr [EBX + 0xc0] */
        uint32_t s0_ = rd32((c->r[3] + 0xc0u) + 0u);
        uint32_t s1_ = rd32((c->r[3] + 0xc0u) + 4u);
        uint32_t s2_ = rd32((c->r[3] + 0xc0u) + 8u);
        uint32_t s3_ = rd32((c->r[3] + 0xc0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[7] = (c->r[3] + 0xfffffe10u);  /* 0071daa6 LEA EDI,dword ptr [EBX + -0x1f0] */
    {   /* 0071daac CMP EDI,ESI */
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
    wr32((c->r[3] + 0x1c4u), (uint32_t)(c->r[6]));  /* 0071daae MOV dword ptr [EBX + 0x1c4],ESI */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[6]));  /* 0071dab4 MOV dword ptr [ESP + 0x60],ESI */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[6]));  /* 0071dab8 MOV dword ptr [ESP + 0x5c],ESI */
    wr8((c->r[4] + 0x1bu), (uint8_t)(0x0u));  /* 0071dabc MOV byte ptr [ESP + 0x1b],0x0 */
    {   /* 0071dac1 MOVAPS xmmword ptr [EBX + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[3] + 0x40u) + 0u, s0_);
        wr32((c->r[3] + 0x40u) + 4u, s1_);
        wr32((c->r[3] + 0x40u) + 8u, s2_);
        wr32((c->r[3] + 0x40u) + 12u, s3_);
    }
    if (c->eflags_zf) { c->eip = 0x71dac5u; recomp_jump(c, 0x71dad3u); return; }  /* 0071dac5 JE 0x71dad3 */
    c->eip = 0x71dac5u; recomp_jump(c, 0x71dac7u); return;
}
__attribute__((noinline)) void fn_0071dac7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0071dac7 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0071daca CMP ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71daccu; recomp_jump(c, 0x71dad3u); return; }  /* 0071dacc JE 0x71dad3 */
    c->eip = 0x71daccu; recomp_jump(c, 0x71daceu); return;
}
__attribute__((noinline)) void fn_0071dace(X86 *RECOMP_CTX c) {
    {   /* 0071dace CALL 0x429d10 */
        c->r[4] -= 4; wr32(c->r[4], 0x71dad3u);
        recomp_call(c, 0x429d10u);
    }
    c->eip = 0x71daceu; recomp_jump(c, 0x71dad3u); return;
}
__attribute__((noinline)) void fn_0071dad3(X86 *RECOMP_CTX c) {
    {   /* 0071dad3 CMP dword ptr [EBX + 0x17c],0x1 */
        uint32_t ad_ = (c->r[3] + 0x17cu);
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0071dada SETE AL */
    {   /* 0071dadd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x27u), (uint8_t)((uint8_t)c->r[0]));  /* 0071dadf MOV byte ptr [ESP + 0x27],AL */
    wr8((c->r[4] + 0x19u), (uint8_t)(0x0u));  /* 0071dae3 MOV byte ptr [ESP + 0x19],0x0 */
    if (!c->eflags_zf) { c->eip = 0x71dae8u; recomp_jump(c, 0x71dc89u); return; }  /* 0071dae8 JNE 0x71dc89 */
    c->eip = 0x71dae8u; recomp_jump(c, 0x71daeeu); return;
}
__attribute__((noinline)) void fn_0071daee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0071daee MOV EAX,dword ptr [EBX + 0x4] */
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 0071daf1 SHR EAX,0x5 */
    {   /* 0071daf4 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71daf6u; recomp_jump(c, 0x71dc89u); return; }  /* 0071daf6 JNE 0x71dc89 */
    c->eip = 0x71daf6u; recomp_jump(c, 0x71dafcu); return;
}
__attribute__((noinline)) void fn_0071dafc(X86 *RECOMP_CTX c) {
    {   /* 0071dafc CMP EDI,ESI */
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
    if (c->eflags_zf) { c->eip = 0x71dafeu; recomp_jump(c, 0x71dc89u); return; }  /* 0071dafe JE 0x71dc89 */
    c->eip = 0x71dafeu; recomp_jump(c, 0x71db04u); return;
}
__attribute__((noinline)) void fn_0071db04(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0071db04 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0071db07 CMP ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71db09u; recomp_jump(c, 0x71dc89u); return; }  /* 0071db09 JE 0x71dc89 */
    c->eip = 0x71db09u; recomp_jump(c, 0x71db0fu); return;
}
__attribute__((noinline)) void fn_0071db0f(X86 *RECOMP_CTX c) {
    {   /* 0071db0f CALL 0x61bbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71db14u);
        recomp_call(c, 0x61bbc0u);
    }
    c->eip = 0x71db0fu; recomp_jump(c, 0x71db14u); return;
}
__attribute__((noinline)) void fn_0071db14(X86 *RECOMP_CTX c) {
    {   /* 0071db14 CMP EAX,ESI */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0071db16 MOV dword ptr [ESP + 0x28],EAX */
    if (c->eflags_zf) { c->eip = 0x71db1au; recomp_jump(c, 0x71dc87u); return; }  /* 0071db1a JE 0x71dc87 */
    c->eip = 0x71db1au; recomp_jump(c, 0x71db20u); return;
}
__attribute__((noinline)) void fn_0071db20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x184u));  /* 0071db20 MOV EAX,dword ptr [EBX + 0x184] */
    {   /* 0071db26 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x71db28u; recomp_jump(c, 0x71dc87u); return; }  /* 0071db28 JE 0x71dc87 */
    c->eip = 0x71db28u; recomp_jump(c, 0x71db2eu); return;
}
__attribute__((noinline)) void fn_0071db2e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 0071db2e MOV EDI,dword ptr [EAX + 0x8] */
    {   /* 0071db31 CMP EDI,ESI */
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
    if (c->eflags_zf) { c->eip = 0x71db33u; recomp_jump(c, 0x71dc87u); return; }  /* 0071db33 JE 0x71dc87 */
    c->eip = 0x71db33u; recomp_jump(c, 0x71db39u); return;
}
__attribute__((noinline)) void fn_0071db39(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0071db39 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0071db3b MOV ECX,EDI */
    {   /* 0071db3d CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x71db40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71db3du; recomp_jump(c, 0x71db40u); return;
}
__attribute__((noinline)) void fn_0071db40(X86 *RECOMP_CTX c) {
    {   /* 0071db40 CMP EAX,0xc */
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
    if (!c->eflags_zf) { c->eip = 0x71db43u; recomp_jump(c, 0x71dc87u); return; }  /* 0071db43 JNE 0x71dc87 */
    c->eip = 0x71db43u; recomp_jump(c, 0x71db49u); return;
}
__attribute__((noinline)) void fn_0071db49(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0071db49 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0071db4b MOV ECX,EDI */
    {   /* 0071db4d CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x71db50u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71db4du; recomp_jump(c, 0x71db50u); return;
}
__attribute__((noinline)) void fn_0071db50(X86 *RECOMP_CTX c) {
    {   /* 0071db50 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x71db53u; recomp_jump(c, 0x71dc87u); return; }  /* 0071db53 JNE 0x71dc87 */
    c->eip = 0x71db53u; recomp_jump(c, 0x71db59u); return;
}
__attribute__((noinline)) void fn_0071db59(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x10u));  /* 0071db59 MOV ECX,dword ptr [EDI + 0x10] */
    c->r[6] = rd32((c->r[1] + 0x8u));  /* 0071db5c MOV ESI,dword ptr [ECX + 0x8] */
    {   /* 0071db5f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71db61u; recomp_jump(c, 0x71dc87u); return; }  /* 0071db61 JE 0x71dc87 */
    c->eip = 0x71db61u; recomp_jump(c, 0x71db67u); return;
}
__attribute__((noinline)) void fn_0071db67(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0071db67 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0071db69 MOV ECX,ESI */
    {   /* 0071db6b CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x71db6eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71db6bu; recomp_jump(c, 0x71db6eu); return;
}
__attribute__((noinline)) void fn_0071db6e(X86 *RECOMP_CTX c) {
    {   /* 0071db6e CMP EAX,0x8 */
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
    if (!c->eflags_zf) { c->eip = 0x71db71u; recomp_jump(c, 0x71dc87u); return; }  /* 0071db71 JNE 0x71dc87 */
    c->eip = 0x71db71u; recomp_jump(c, 0x71db77u); return;
}
__attribute__((noinline)) void fn_0071db77(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0xcu)));  /* 0071db77 FLD float ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0071db7a MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0071db7e MOVAPS XMM1,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071db82 FSTP float ptr [ESP + 0x78] */
        wrf32((c->r[4] + 0x78u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0071db86 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0071db8a ADD EAX,0x70 */
        uint32_t a_ = c->r[0], b_ = 0x70u;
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
    {   /* 0071db8d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x74u), (uint32_t)(0x0u));  /* 0071db8e MOV dword ptr [ESP + 0x74],0x0 */
    wr32((c->r[4] + 0x78u), (uint32_t)(0x0u));  /* 0071db96 MOV dword ptr [ESP + 0x78],0x0 */
    wr32((c->r[4] + 0x80u), (uint32_t)(0x0u));  /* 0071db9e MOV dword ptr [ESP + 0x80],0x0 */
    {   /* 0071dba9 MOVAPS XMM0,xmmword ptr [ESP + 0x74] */
        uint32_t s0_ = rd32((c->r[4] + 0x74u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x74u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x74u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x74u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071dbae ADDPS XMM1,XMM0 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 0071dbb1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x178u);  /* 0071dbb2 LEA ECX,dword ptr [ESP + 0x178] */
    {   /* 0071dbb9 MOVAPS xmmword ptr [ESP + 0x38],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x38u) + 0u, s0_);
        wr32((c->r[4] + 0x38u) + 4u, s1_);
        wr32((c->r[4] + 0x38u) + 8u, s2_);
        wr32((c->r[4] + 0x38u) + 12u, s3_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0071dbbe MOV dword ptr [ESP + 0x30],EAX */
    {   /* 0071dbc2 CALL 0x718d20 */
        c->r[4] -= 4; wr32(c->r[4], 0x71dbc7u);
        recomp_call(c, 0x718d20u);
    }
    c->eip = 0x71dbc2u; recomp_jump(c, 0x71dbc7u); return;
}
__attribute__((noinline)) void fn_0071dbc7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x10u));  /* 0071dbc7 MOV EDX,dword ptr [EDI + 0x10] */
    c->r[6] = rd32((c->r[2] + 0x10u));  /* 0071dbca MOV ESI,dword ptr [EDX + 0x10] */
    {   /* 0071dbcd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71dbcfu; recomp_jump(c, 0x71dc87u); return; }  /* 0071dbcf JE 0x71dc87 */
    c->eip = 0x71dbcfu; recomp_jump(c, 0x71dbd5u); return;
}
__attribute__((noinline)) void fn_0071dbd5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0071dbd5 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0071dbd7 MOV ECX,ESI */
    {   /* 0071dbd9 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x71dbdcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71dbd9u; recomp_jump(c, 0x71dbdcu); return;
}
__attribute__((noinline)) void fn_0071dbdc(X86 *RECOMP_CTX c) {
    {   /* 0071dbdc CMP EAX,0x8 */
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
    if (!c->eflags_zf) { c->eip = 0x71dbdfu; recomp_jump(c, 0x71dc87u); return; }  /* 0071dbdf JNE 0x71dc87 */
    c->eip = 0x71dbdfu; recomp_jump(c, 0x71dbe5u); return;
}
__attribute__((noinline)) void fn_0071dbe5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0xcu)));  /* 0071dbe5 FLD float ptr [ESI + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0071dbe8 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0071dbec MOVAPS XMM1,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071dbf0 FSTP float ptr [ESP + 0x78] */
        wrf32((c->r[4] + 0x78u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = (c->r[4] + 0x100u);  /* 0071dbf4 LEA ECX,dword ptr [ESP + 0x100] */
    {   /* 0071dbfb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x74u), (uint32_t)(0x0u));  /* 0071dbfc MOV dword ptr [ESP + 0x74],0x0 */
    wr32((c->r[4] + 0x78u), (uint32_t)(0x0u));  /* 0071dc04 MOV dword ptr [ESP + 0x78],0x0 */
    wr32((c->r[4] + 0x80u), (uint32_t)(0x0u));  /* 0071dc0c MOV dword ptr [ESP + 0x80],0x0 */
    {   /* 0071dc17 MOVAPS XMM0,xmmword ptr [ESP + 0x74] */
        uint32_t s0_ = rd32((c->r[4] + 0x74u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x74u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x74u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x74u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071dc1c ADDPS XMM1,XMM0 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 0071dc1f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xf8u);  /* 0071dc20 LEA ECX,dword ptr [ESP + 0xf8] */
    {   /* 0071dc27 MOVAPS xmmword ptr [ESP + 0x108],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x108u) + 0u, s0_);
        wr32((c->r[4] + 0x108u) + 4u, s1_);
        wr32((c->r[4] + 0x108u) + 8u, s2_);
        wr32((c->r[4] + 0x108u) + 12u, s3_);
    }
    {   /* 0071dc2f CALL 0x718d20 */
        c->r[4] -= 4; wr32(c->r[4], 0x71dc34u);
        recomp_call(c, 0x718d20u);
    }
    c->eip = 0x71dc2fu; recomp_jump(c, 0x71dc34u); return;
}
__attribute__((noinline)) void fn_0071dc34(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[6] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa31730u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[1] = rd32(0xb49788u);  /* 0071dc3d MOV ECX,dword ptr [0xb49788] */
    {   /* 0071dc43 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071dc45 PUSH 0xff0000ff */
        uint32_t v_ = 0xff0000ffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071dc4a PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071dc4f FSTP float ptr [ESP + 0xb0] */
        wrf32((c->r[4] + 0xb0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = (c->r[4] + 0x17cu);  /* 0071dc56 LEA EAX,dword ptr [ESP + 0x17c] */
    {   /* 0071dc5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x29u), (uint8_t)(0x1u));  /* 0071dc5e MOV byte ptr [ESP + 0x29],0x1 */
    {   /* 0071dc63 CALL 0x74bb30 */
        c->r[4] -= 4; wr32(c->r[4], 0x71dc68u);
        recomp_call(c, 0x74bb30u);
    }
    c->eip = 0x71dc63u; recomp_jump(c, 0x71dc68u); return;
}
__attribute__((noinline)) void fn_0071dc68(X86 *RECOMP_CTX c) {
    {   /* 0071dc68 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071dc6a PUSH 0xff008000 */
        uint32_t v_ = 0xff008000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071dc6f PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xfcu);  /* 0071dc74 LEA ECX,dword ptr [ESP + 0xfc] */
    {   /* 0071dc7b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xb49788u);  /* 0071dc7c MOV ECX,dword ptr [0xb49788] */
    {   /* 0071dc82 CALL 0x74bb30 */
        c->r[4] -= 4; wr32(c->r[4], 0x71dc87u);
        recomp_call(c, 0x74bb30u);
    }
    c->eip = 0x71dc82u; recomp_jump(c, 0x71dc87u); return;
}
__attribute__((noinline)) void fn_0071dc87(X86 *RECOMP_CTX c) {
    {   /* 0071dc87 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71dc87u; recomp_jump(c, 0x71dc89u); return;
}
__attribute__((noinline)) void fn_0071dc89(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 0071dc89 MOV EDX,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[2] + 0x4cu));  /* 0071dc8c MOV EAX,dword ptr [EDX + 0x4c] */
    {   /* 0071dc8f CMP EAX,ESI */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0071dc91 MOV dword ptr [ESP + 0x20],EAX */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[6]));  /* 0071dc95 MOV dword ptr [ESP + 0x64],ESI */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x71dc99u; recomp_jump(c, 0x71e78fu); return; }  /* 0071dc99 JLE 0x71e78f */
    c->eip = 0x71dc99u; recomp_jump(c, 0x71dc9fu); return;
}
__attribute__((noinline)) void fn_0071dc9f(X86 *RECOMP_CTX c) {
    ;  /* 0071dc9f NOP */
    c->eip = 0x71dc9fu; recomp_jump(c, 0x71dca0u); return;
}
__attribute__((noinline)) void fn_0071dca0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x64u));  /* 0071dca0 MOV EAX,dword ptr [ESP + 0x64] */
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0071dca4 MOV ECX,dword ptr [EBP + 0xc] */
    c->r[2] = rd32((c->r[1] + 0x48u));  /* 0071dca7 MOV EDX,dword ptr [ECX + 0x48] */
    c->r[7] = c->r[0];  /* 0071dcaa MOV EDI,EAX */
    c->r[7] = shl32_f(c, c->r[7], 0x6u);  /* 0071dcac SHL EDI,0x6 */
    {   /* 0071dcaf ADD EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0071dcb1 MOV EDX,dword ptr [EBP + 0x8] */
    c->r[6] = rd32(c->r[2]);  /* 0071dcb4 MOV ESI,dword ptr [EDX] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0071dcb6 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0071dcb9 SHL EAX,0x4 */
    {   /* 0071dcbc ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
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
    wr32((c->r[4] + 0xb4u), (uint32_t)(c->r[0]));  /* 0071dcbe MOV dword ptr [ESP + 0xb4],EAX */
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 0071dcc5 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 0071dcc8 CMP byte ptr [EAX + 0x18],0x1 */
        uint32_t ad_ = (c->r[0] + 0x18u);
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
    wr32((c->r[4] + 0x98u), (uint32_t)(c->r[7]));  /* 0071dccc MOV dword ptr [ESP + 0x98],EDI */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[6]));  /* 0071dcd3 MOV dword ptr [ESP + 0xa8],ESI */
    if (!c->eflags_zf) { c->eip = 0x71dcdau; recomp_jump(c, 0x71dce3u); return; }  /* 0071dcda JNE 0x71dce3 */
    c->eip = 0x71dcdau; recomp_jump(c, 0x71dcdcu); return;
}
__attribute__((noinline)) void fn_0071dcdc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0071dcdc MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0071dcdf ADD ECX,EAX */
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
    c->eip = 0x71dce1u; recomp_jump(c, 0x71dce5u); return;  /* 0071dce1 JMP 0x71dce5 */
}
__attribute__((noinline)) void fn_0071dce3(X86 *RECOMP_CTX c) {
    {   /* 0071dce3 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71dce3u; recomp_jump(c, 0x71dce5u); return;
}
__attribute__((noinline)) void fn_0071dce5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0071dce5 MOV EAX,dword ptr [EAX + 0x1c] */
    {   /* 0071dce8 MOVAPS XMM0,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071dcec AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0071dcef MOV dword ptr [ESP + 0x28],EAX */
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0071dcf3 MOV EAX,dword ptr [EBX + 0x4] */
    c->r[0] = shr32_f(c, c->r[0], 0xbu);  /* 0071dcf6 SHR EAX,0xb */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((~(uint8_t)c->r[0]) & 0xffu);  /* 0071dcf9 NOT AL */
    {   /* 0071dcfb AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071dcfd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x18u), (uint8_t)((uint8_t)c->r[0]));  /* 0071dcff MOV byte ptr [ESP + 0x18],AL */
    c->r[0] = (c->r[4] + 0xa0u);  /* 0071dd03 LEA EAX,dword ptr [ESP + 0xa0] */
    {   /* 0071dd0a SHUFPS XMM0,XMM0,0xaa */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s2_;
    }
    wrf32(c->r[0], xmm_f32(c, 0));  /* 0071dd0e MOVSS dword ptr [EAX],XMM0 */
    c->r[2] = rd32((c->r[4] + 0xa0u));  /* 0071dd12 MOV EDX,dword ptr [ESP + 0xa0] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0071dd19 MOV dword ptr [ESP + 0x1c],ECX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 0071dd1d MOV dword ptr [ESP + 0x2c],EDX */
    if (c->eflags_zf) { c->eip = 0x71dd21u; recomp_jump(c, 0x71e1a3u); return; }  /* 0071dd21 JE 0x71e1a3 */
    c->eip = 0x71dd21u; recomp_jump(c, 0x71dd27u); return;
}
__attribute__((noinline)) void fn_0071dd27(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xa0u)));  /* 0071dd27 FLD float ptr [ESP + 0xa0] */
    {   /* 0071dd2e FCOMP double ptr [0xa3d1b8] */
        fcom(c, ST(c, 0), rdf64(0xa3d1b8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071dd34 FNSTSW AX */
    {   /* 0071dd36 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71dd39u; recomp_jump(c, 0x71e1a3u); return; }  /* 0071dd39 JNE 0x71e1a3 */
    c->eip = 0x71dd39u; recomp_jump(c, 0x71dd3fu); return;
}
__attribute__((noinline)) void fn_0071dd3f(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0071dd3f MOV EAX,ECX */
    c->r[1] = rd32((c->r[0] + 0x50u));  /* 0071dd41 MOV ECX,dword ptr [EAX + 0x50] */
    c->r[2] = rd32(c->r[1]);  /* 0071dd44 MOV EDX,dword ptr [ECX] */
    {   /* 0071dd46 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x71dd49u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71dd46u; recomp_jump(c, 0x71dd49u); return;
}
__attribute__((noinline)) void fn_0071dd49(X86 *RECOMP_CTX c) {
    {   /* 0071dd49 CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x71dd4cu; recomp_jump(c, 0x71e1a3u); return; }  /* 0071dd4c JNE 0x71e1a3 */
    c->eip = 0x71dd4cu; recomp_jump(c, 0x71dd52u); return;
}
__attribute__((noinline)) void fn_0071dd52(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb488a8u);  /* 0071dd52 MOV EAX,dword ptr [0xb488a8] */
    {   /* 0071dd57 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71dd59u; recomp_jump(c, 0x71e1a3u); return; }  /* 0071dd59 JNE 0x71e1a3 */
    c->eip = 0x71dd59u; recomp_jump(c, 0x71dd5fu); return;
}
__attribute__((noinline)) void fn_0071dd5f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x140u);  /* 0071dd5f LEA EAX,dword ptr [ESP + 0x140] */
    {   /* 0071dd66 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0xfffffe10u);  /* 0071dd67 LEA ECX,dword ptr [EBX + -0x1f0] */
    {   /* 0071dd6d CALL 0x71b390 */
        c->r[4] -= 4; wr32(c->r[4], 0x71dd72u);
        recomp_call(c, 0x71b390u);
    }
    c->eip = 0x71dd6du; recomp_jump(c, 0x71dd72u); return;
}
__attribute__((noinline)) void fn_0071dd72(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x148u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[3] + 0x58u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0071dd7c MOVAPS XMM0,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071dd7f SHUFPS XMM0,XMM0,0xaa */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s2_;
    }
    c->r[1] = (c->r[4] + 0xbcu);  /* 0071dd83 LEA ECX,dword ptr [ESP + 0xbc] */
    {   /* 0071dd8a FSTP float ptr [ESP + 0x148] */
        wrf32((c->r[4] + 0x148u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wrf32(c->r[1], xmm_f32(c, 0));  /* 0071dd91 MOVSS dword ptr [ECX],XMM0 */
    {   /* 0071dd95 MOVAPS XMM0,xmmword ptr [ESP + 0x140] */
        uint32_t s0_ = rd32((c->r[4] + 0x140u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x140u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x140u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x140u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fpush(c, (double)rdf32((c->r[4] + 0xbcu)));  /* 0071dd9d FLD float ptr [ESP + 0xbc] */
    c->r[2] = (c->r[4] + 0xc8u);  /* 0071dda4 LEA EDX,dword ptr [ESP + 0xc8] */
    {   /* 0071ddab SHUFPS XMM0,XMM0,0xaa */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s2_;
    }
    wrf32(c->r[2], xmm_f32(c, 0));  /* 0071ddaf MOVSS dword ptr [EDX],XMM0 */
    {   /* 0071ddb3 FCOMP float ptr [ESP + 0xc8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xc8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071ddba FNSTSW AX */
    {   /* 0071ddbc TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71ddbfu; recomp_jump(c, 0x71e1a3u); return; }  /* 0071ddbf JP 0x71e1a3 */
    c->eip = 0x71ddbfu; recomp_jump(c, 0x71ddc5u); return;
}
__attribute__((noinline)) void fn_0071ddc5(X86 *RECOMP_CTX c) {
    {   /* 0071ddc5 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1b0u), (uint32_t)(0xa123bcu));  /* 0071ddc7 MOV dword ptr [ESP + 0x1b0],0xa123bc */
    wr32((c->r[4] + 0x1e0u), (uint32_t)(c->r[2]));  /* 0071ddd2 MOV dword ptr [ESP + 0x1e0],EDX */
    wr32((c->r[4] + 0x1d4u), (uint32_t)(0x3f800000u));  /* 0071ddd9 MOV dword ptr [ESP + 0x1d4],0x3f800000 */
    wr32((c->r[4] + 0x1b4u), (uint32_t)(0x3f800000u));  /* 0071dde4 MOV dword ptr [ESP + 0x1b4],0x3f800000 */
    {   /* 0071ddef XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1fcu), (uint32_t)(c->r[2]));  /* 0071ddf1 MOV dword ptr [ESP + 0x1fc],EDX */
    wr32((c->r[4] + 0x8cu), (uint32_t)(c->r[6]));  /* 0071ddf8 MOV dword ptr [ESP + 0x8c],ESI */
    wr32((c->r[4] + 0x90u), (uint32_t)(c->r[2]));  /* 0071ddff MOV dword ptr [ESP + 0x90],EDX */
    wr32((c->r[4] + 0x94u), (uint32_t)(0x80000000u));  /* 0071de06 MOV dword ptr [ESP + 0x94],0x80000000 */
    c->r[0] = rd32((c->r[3] + 0x174u));  /* 0071de11 MOV EAX,dword ptr [EBX + 0x174] */
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 0071de17 MOV EDI,dword ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[7] + 0x124u));  /* 0071de1a MOV EAX,dword ptr [EDI + 0x124] */
    {   /* 0071de20 CMP EAX,EDX */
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
    wr8((c->r[4] + 0x1fcu), (uint8_t)(0x1u));  /* 0071de22 MOV byte ptr [ESP + 0x1fc],0x1 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x71de2au; recomp_jump(c, 0x71de73u); return; }  /* 0071de2a JLE 0x71de73 */
    c->eip = 0x71de2au; recomp_jump(c, 0x71de2cu); return;
}
__attribute__((noinline)) void fn_0071de2c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 0071de2c MOV ECX,dword ptr [0xb54440] */
    c->r[6] = rd32((c->fs_base + 0x2cu));  /* 0071de32 MOV ESI,dword ptr FS:[0x2c] */
    c->r[1] = rd32((c->r[6] + c->r[1] * 4u));  /* 0071de39 MOV ECX,dword ptr [ESI + ECX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0071de3c MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0071de42 CMP ECX,EDX */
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
    if (!c->eflags_zf) { c->eip = 0x71de44u; recomp_jump(c, 0x71de4cu); return; }  /* 0071de44 JNE 0x71de4c */
    c->eip = 0x71de44u; recomp_jump(c, 0x71de46u); return;
}
__attribute__((noinline)) void fn_0071de46(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0071de46 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x71de46u; recomp_jump(c, 0x71de4cu); return;
}
__attribute__((noinline)) void fn_0071de4c(X86 *RECOMP_CTX c) {
    {   /* 0071de4c PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[0] * 4u;  /* 0071de4e LEA EDX,dword ptr [EAX*0x4] */
    {   /* 0071de55 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071de56 CALL 0x7452a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71de5bu);
        recomp_call(c, 0x7452a0u);
    }
    c->eip = 0x71de56u; recomp_jump(c, 0x71de5bu); return;
}
__attribute__((noinline)) void fn_0071de5b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0071de5b MOV ESI,EAX */
    c->r[0] = rd32((c->r[7] + 0x124u));  /* 0071de5d MOV EAX,dword ptr [EDI + 0x124] */
    wr32((c->r[4] + 0x8cu), (uint32_t)(c->r[6]));  /* 0071de63 MOV dword ptr [ESP + 0x8c],ESI */
    wr32((c->r[4] + 0x94u), (uint32_t)(c->r[0]));  /* 0071de6a MOV dword ptr [ESP + 0x94],EAX */
    {   /* 0071de71 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71de71u; recomp_jump(c, 0x71de73u); return;
}
__attribute__((noinline)) void fn_0071de73(X86 *RECOMP_CTX c) {
    {   /* 0071de73 CMP EAX,EDX */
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
    c->r[7] = rd32((c->r[7] + 0x120u));  /* 0071de75 MOV EDI,dword ptr [EDI + 0x120] */
    wr32((c->r[4] + 0x90u), (uint32_t)(c->r[0]));  /* 0071de7b MOV dword ptr [ESP + 0x90],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x71de82u; recomp_jump(c, 0x71de9bu); return; }  /* 0071de82 JLE 0x71de9b */
    c->eip = 0x71de82u; recomp_jump(c, 0x71de84u); return;
}
__attribute__((noinline)) void fn_0071de84(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[7];  /* 0071de84 MOV EDX,EDI */
    c->r[1] = c->r[6];  /* 0071de86 MOV ECX,ESI */
    {   /* 0071de88 SUB EDX,ESI */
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
    c->r[3] = c->r[3];  /* 0071de8a LEA EBX,dword ptr [EBX] */
    c->eip = 0x71de8au; recomp_jump(c, 0x71de90u); return;
}
__attribute__((noinline)) void fn_0071de90(X86 *RECOMP_CTX c) {
L_0071de90: ;
    c->r[7] = rd32((c->r[1] + c->r[2]));  /* 0071de90 MOV EDI,dword ptr [ECX + EDX*0x1] */
    wr32(c->r[1], (uint32_t)(c->r[7]));  /* 0071de93 MOV dword ptr [ECX],EDI */
    {   /* 0071de95 ADD ECX,0x4 */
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
    {   /* 0071de98 DEC EAX */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x0071de90u); }  /* 0071de99 JNE 0x71de90 */
    c->eip = 0x71de99u; recomp_jump(c, 0x71de9bu); return;
}
__attribute__((noinline)) void fn_0071de9b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xa8u));  /* 0071de9b MOV EAX,dword ptr [ESP + 0xa8] */
    {   /* 0071dea2 MOVAPS XMM0,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[0] = rd32((c->r[4] + 0x90u));  /* 0071dea5 MOV EAX,dword ptr [ESP + 0x90] */
    wr32((c->r[4] + 0x130u), (uint32_t)(0x0u));  /* 0071deac MOV dword ptr [ESP + 0x130],0x0 */
    wr32((c->r[4] + 0x134u), (uint32_t)(0x0u));  /* 0071deb7 MOV dword ptr [ESP + 0x134],0x0 */
    wr32((c->r[4] + 0x138u), (uint32_t)(0x42100000u));  /* 0071dec2 MOV dword ptr [ESP + 0x138],0x42100000 */
    wr32((c->r[4] + 0x13cu), (uint32_t)(0x0u));  /* 0071decd MOV dword ptr [ESP + 0x13c],0x0 */
    {   /* 0071ded8 MOVAPS XMM1,xmmword ptr [ESP + 0x130] */
        uint32_t s0_ = rd32((c->r[4] + 0x130u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x130u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x130u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x130u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071dee0 ADDPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    wr32((c->r[4] + 0x110u), (uint32_t)(0x0u));  /* 0071dee3 MOV dword ptr [ESP + 0x110],0x0 */
    wr32((c->r[4] + 0x114u), (uint32_t)(0x0u));  /* 0071deee MOV dword ptr [ESP + 0x114],0x0 */
    wr32((c->r[4] + 0x118u), (uint32_t)(0x42580000u));  /* 0071def9 MOV dword ptr [ESP + 0x118],0x42580000 */
    wr32((c->r[4] + 0x11cu), (uint32_t)(0x0u));  /* 0071df04 MOV dword ptr [ESP + 0x11c],0x0 */
    {   /* 0071df0f MOVAPS XMM1,xmmword ptr [ESP + 0x110] */
        uint32_t s0_ = rd32((c->r[4] + 0x110u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x110u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x110u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x110u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071df17 MOVAPS xmmword ptr [ESP + 0x70],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x70u) + 0u, s0_);
        wr32((c->r[4] + 0x70u) + 4u, s1_);
        wr32((c->r[4] + 0x70u) + 8u, s2_);
        wr32((c->r[4] + 0x70u) + 12u, s3_);
    }
    {   /* 0071df1c XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071df1e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071df20 SUBPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 0071df23 MOVAPS xmmword ptr [ESP + 0x100],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x100u) + 0u, s0_);
        wr32((c->r[4] + 0x100u) + 4u, s1_);
        wr32((c->r[4] + 0x100u) + 8u, s2_);
        wr32((c->r[4] + 0x100u) + 12u, s3_);
    }
    wr32(0xb488a4u, (uint32_t)(0xd51184e7u));  /* 0071df2b MOV dword ptr [0xb488a4],0xd51184e7 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x71df35u; recomp_jump(c, 0x71e132u); return; }  /* 0071df35 JLE 0x71e132 */
    c->eip = 0x71df35u; recomp_jump(c, 0x71df3bu); return;
}
__attribute__((noinline)) void fn_0071df3b(X86 *RECOMP_CTX c) {
    c->eip = 0x71df3bu; recomp_jump(c, 0x71df40u); return;  /* 0071df3b JMP 0x71df40 */
}
__attribute__((noinline)) void fn_0071df40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[7] * 4u));  /* 0071df40 MOV EAX,dword ptr [ESI + EDI*0x4] */
    {   /* 0071df43 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71df45u; recomp_jump(c, 0x71e122u); return; }  /* 0071df45 JE 0x71e122 */
    c->eip = 0x71df45u; recomp_jump(c, 0x71df4bu); return;
}
__attribute__((noinline)) void fn_0071df4b(X86 *RECOMP_CTX c) {
    {   /* 0071df4b CMP byte ptr [EAX + 0x18],0x1 */
        uint32_t ad_ = (c->r[0] + 0x18u);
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
    if (!c->eflags_zf) { c->eip = 0x71df4fu; recomp_jump(c, 0x71e122u); return; }  /* 0071df4f JNE 0x71e122 */
    c->eip = 0x71df4fu; recomp_jump(c, 0x71df55u); return;
}
__attribute__((noinline)) void fn_0071df55(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0071df55 MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0071df58 ADD ECX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x71df5au; recomp_jump(c, 0x71e122u); return; }  /* 0071df5a JE 0x71e122 */
    c->eip = 0x71df5au; recomp_jump(c, 0x71df60u); return;
}
__attribute__((noinline)) void fn_0071df60(X86 *RECOMP_CTX c) {
    {   /* 0071df60 CMP byte ptr [EAX + 0x18],0x1 */
        uint32_t ad_ = (c->r[0] + 0x18u);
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
    if (!c->eflags_zf) { c->eip = 0x71df64u; recomp_jump(c, 0x71df6du); return; }  /* 0071df64 JNE 0x71df6d */
    c->eip = 0x71df64u; recomp_jump(c, 0x71df66u); return;
}
__attribute__((noinline)) void fn_0071df66(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0071df66 MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0071df69 ADD ECX,EAX */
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
    c->eip = 0x71df6bu; recomp_jump(c, 0x71df6fu); return;  /* 0071df6b JMP 0x71df6f */
}
__attribute__((noinline)) void fn_0071df6d(X86 *RECOMP_CTX c) {
    {   /* 0071df6d XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71df6du; recomp_jump(c, 0x71df6fu); return;
}
__attribute__((noinline)) void fn_0071df6f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x50u));  /* 0071df6f MOV ECX,dword ptr [ECX + 0x50] */
    c->r[2] = rd32(c->r[1]);  /* 0071df72 MOV EDX,dword ptr [ECX] */
    {   /* 0071df74 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x71df77u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71df74u; recomp_jump(c, 0x71df77u); return;
}
__attribute__((noinline)) void fn_0071df77(X86 *RECOMP_CTX c) {
    {   /* 0071df77 CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x71df7au; recomp_jump(c, 0x71e122u); return; }  /* 0071df7a JNE 0x71e122 */
    c->eip = 0x71df7au; recomp_jump(c, 0x71df80u); return;
}
__attribute__((noinline)) void fn_0071df80(X86 *RECOMP_CTX c) {
    {   /* 0071df80 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1a0u), (uint32_t)(c->r[0]));  /* 0071df82 MOV dword ptr [ESP + 0x1a0],EAX */
    wr32((c->r[4] + 0x1a4u), (uint32_t)(c->r[0]));  /* 0071df89 MOV dword ptr [ESP + 0x1a4],EAX */
    wr32((c->r[4] + 0x164u), (uint32_t)(0x3f800000u));  /* 0071df90 MOV dword ptr [ESP + 0x164],0x3f800000 */
    c->r[0] = rd32((c->r[6] + c->r[7] * 4u));  /* 0071df9b MOV EAX,dword ptr [ESI + EDI*0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0071df9e MOV EAX,dword ptr [EAX + 0x8] */
    c->r[1] = (c->r[4] + 0x70u);  /* 0071dfa1 LEA ECX,dword ptr [ESP + 0x70] */
    {   /* 0071dfa5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071dfa6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x188u);  /* 0071dfa7 LEA ECX,dword ptr [ESP + 0x188] */
    {   /* 0071dfae CALL 0x718d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x71dfb3u);
        recomp_call(c, 0x718d70u);
    }
    c->eip = 0x71dfaeu; recomp_jump(c, 0x71dfb3u); return;
}
__attribute__((noinline)) void fn_0071dfb3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + c->r[7] * 4u));  /* 0071dfb3 MOV EDX,dword ptr [ESI + EDI*0x4] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0071dfb6 MOV EAX,dword ptr [EDX + 0x8] */
    c->r[1] = (c->r[4] + 0x100u);  /* 0071dfb9 LEA ECX,dword ptr [ESP + 0x100] */
    {   /* 0071dfc0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071dfc1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x198u);  /* 0071dfc2 LEA ECX,dword ptr [ESP + 0x198] */
    {   /* 0071dfc9 CALL 0x718d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x71dfceu);
        recomp_call(c, 0x718d70u);
    }
    c->eip = 0x71dfc9u; recomp_jump(c, 0x71dfceu); return;
}
__attribute__((noinline)) void fn_0071dfce(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + c->r[7] * 4u));  /* 0071dfce MOV EDX,dword ptr [ESI + EDI*0x4] */
    c->r[1] = rd32(c->r[2]);  /* 0071dfd1 MOV ECX,dword ptr [EDX] */
    c->r[0] = rd32(c->r[1]);  /* 0071dfd3 MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[4] + 0x150u);  /* 0071dfd5 LEA EDX,dword ptr [ESP + 0x150] */
    {   /* 0071dfdc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x184u);  /* 0071dfdd LEA EDX,dword ptr [ESP + 0x184] */
    {   /* 0071dfe4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x77u);  /* 0071dfe5 LEA EDX,dword ptr [ESP + 0x77] */
    {   /* 0071dfe9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071dfea CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x71dfedu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71dfeau; recomp_jump(c, 0x71dfedu); return;
}
__attribute__((noinline)) void fn_0071dfed(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x164u)));  /* 0071dfed FLD float ptr [ESP + 0x164] */
    {   /* 0071dff4 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071dffa FNSTSW AX */
    {   /* 0071dffc TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71dfffu; recomp_jump(c, 0x71e122u); return; }  /* 0071dfff JP 0x71e122 */
    c->eip = 0x71dfffu; recomp_jump(c, 0x71e005u); return;
}
__attribute__((noinline)) void fn_0071e005(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[7] * 4u));  /* 0071e005 MOV EAX,dword ptr [ESI + EDI*0x4] */
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0071e008 MOV EAX,dword ptr [EAX + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x160u));  /* 0071e00b MOV ECX,dword ptr [ESP + 0x160] */
    {   /* 0071e012 AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071e015 CMP ECX,-0x1 */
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
    wr32((c->r[3] + 0x28u), (uint32_t)(c->r[0]));  /* 0071e018 MOV dword ptr [EBX + 0x28],EAX */
    if (!c->eflags_zf) { c->eip = 0x71e01bu; recomp_jump(c, 0x71e040u); return; }  /* 0071e01b JNE 0x71e040 */
    c->eip = 0x71e01bu; recomp_jump(c, 0x71e01du); return;
}
__attribute__((noinline)) void fn_0071e01d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + c->r[7] * 4u));  /* 0071e01d MOV ECX,dword ptr [ESI + EDI*0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0071e020 MOV EAX,dword ptr [ECX] */
    {   /* 0071e022 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71e024u; recomp_jump(c, 0x71e02bu); return; }  /* 0071e024 JE 0x71e02b */
    c->eip = 0x71e024u; recomp_jump(c, 0x71e026u); return;
}
__attribute__((noinline)) void fn_0071e026(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0071e026 MOV EAX,dword ptr [EAX + 0x8] */
    c->eip = 0x71e029u; recomp_jump(c, 0x71e02du); return;  /* 0071e029 JMP 0x71e02d */
}
__attribute__((noinline)) void fn_0071e02b(X86 *RECOMP_CTX c) {
    {   /* 0071e02b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71e02bu; recomp_jump(c, 0x71e02du); return;
}
__attribute__((noinline)) void fn_0071e02d(X86 *RECOMP_CTX c) {
    {   /* 0071e02d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71e02fu; recomp_jump(c, 0x71e08eu); return; }  /* 0071e02f JE 0x71e08e */
    c->eip = 0x71e02fu; recomp_jump(c, 0x71e031u); return;
}
__attribute__((noinline)) void fn_0071e031(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 0071e031 MOV EAX,dword ptr [EAX + 0x10] */
    {   /* 0071e034 CMP EAX,0x1e */
        uint32_t a_ = c->r[0], b_ = 0x1eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x71e037u; recomp_jump(c, 0x71e080u); return; }  /* 0071e037 JL 0x71e080 */
    c->eip = 0x71e037u; recomp_jump(c, 0x71e039u); return;
}
__attribute__((noinline)) void fn_0071e039(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1eu;  /* 0071e039 MOV EAX,0x1e */
    c->eip = 0x71e03eu; recomp_jump(c, 0x71e080u); return;  /* 0071e03e JMP 0x71e080 */
}
__attribute__((noinline)) void fn_0071e040(X86 *RECOMP_CTX c) {
    {   /* 0071e040 CMP EAX,0x11 */
        uint32_t a_ = c->r[0], b_ = 0x11u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71e043u; recomp_jump(c, 0x71e08eu); return; }  /* 0071e043 JE 0x71e08e */
    c->eip = 0x71e043u; recomp_jump(c, 0x71e045u); return;
}
__attribute__((noinline)) void fn_0071e045(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + c->r[7] * 4u));  /* 0071e045 MOV EDX,dword ptr [ESI + EDI*0x4] */
    {   /* 0071e048 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071e049 CALL 0x7574e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e04eu);
        recomp_call(c, 0x7574e0u);
    }
    c->eip = 0x71e049u; recomp_jump(c, 0x71e04eu); return;
}
__attribute__((noinline)) void fn_0071e04e(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0071e04e MOV EBX,EAX */
    {   /* 0071e050 ADD ESP,0x4 */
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
    {   /* 0071e053 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71e055u; recomp_jump(c, 0x71e08eu); return; }  /* 0071e055 JE 0x71e08e */
    c->eip = 0x71e055u; recomp_jump(c, 0x71e057u); return;
}
__attribute__((noinline)) void fn_0071e057(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x160u));  /* 0071e057 MOV ECX,dword ptr [ESP + 0x160] */
    c->r[0] = rd32(c->r[3]);  /* 0071e05e MOV EAX,dword ptr [EBX] */
    {   /* 0071e060 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0071e061 MOV ECX,EBX */
    {   /* 0071e063 CALL dword ptr [EAX + 0x9c] */
        uint32_t t_ = rd32((c->r[0] + 0x9cu));
        c->r[4] -= 4; wr32(c->r[4], 0x71e069u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71e063u; recomp_jump(c, 0x71e069u); return;
}
__attribute__((noinline)) void fn_0071e069(X86 *RECOMP_CTX c) {
    {   /* 0071e069 CMP EAX,0x1e */
        uint32_t a_ = c->r[0], b_ = 0x1eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x71e06cu; recomp_jump(c, 0x71e08eu); return; }  /* 0071e06c JGE 0x71e08e */
    c->eip = 0x71e06cu; recomp_jump(c, 0x71e06eu); return;
}
__attribute__((noinline)) void fn_0071e06e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x160u));  /* 0071e06e MOV EAX,dword ptr [ESP + 0x160] */
    c->r[2] = rd32(c->r[3]);  /* 0071e075 MOV EDX,dword ptr [EBX] */
    {   /* 0071e077 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0071e078 MOV ECX,EBX */
    {   /* 0071e07a CALL dword ptr [EDX + 0x9c] */
        uint32_t t_ = rd32((c->r[2] + 0x9cu));
        c->r[4] -= 4; wr32(c->r[4], 0x71e080u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71e07au; recomp_jump(c, 0x71e080u); return;
}
__attribute__((noinline)) void fn_0071e080(X86 *RECOMP_CTX c) {
    {   /* 0071e080 CMP EAX,0xf */
        uint32_t a_ = c->r[0], b_ = 0xfu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x71e083u; recomp_jump(c, 0x71e08eu); return; }  /* 0071e083 JL 0x71e08e */
    c->eip = 0x71e083u; recomp_jump(c, 0x71e085u); return;
}
__attribute__((noinline)) void fn_0071e085(X86 *RECOMP_CTX c) {
    {   /* 0071e085 CMP EAX,0x1d */
        uint32_t a_ = c->r[0], b_ = 0x1du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x71e088u; recomp_jump(c, 0x71e11bu); return; }  /* 0071e088 JLE 0x71e11b */
    c->eip = 0x71e088u; recomp_jump(c, 0x71e08eu); return;
}
__attribute__((noinline)) void fn_0071e08e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x108u)));  /* 0071e08e FLD float ptr [ESP + 0x108] */
    {   /* 0071e095 FSUB float ptr [ESP + 0x78] */
        double v_ = (double)rdf32((c->r[4] + 0x78u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0071e099 FMUL float ptr [ESP + 0x164] */
        double v_ = (double)rdf32((c->r[4] + 0x164u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0071e0a0 FADD float ptr [ESP + 0x78] */
        double v_ = (double)rdf32((c->r[4] + 0x78u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wrf32((c->r[4] + 0x68u), fto_float(c, ST(c, 0)));  /* 0071e0a4 FST float ptr [ESP + 0x68] */
    {   /* 0071e0a8 FCOMP float ptr [0xb488a4] */
        fcom(c, ST(c, 0), (double)rdf32(0xb488a4u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071e0ae FNSTSW AX */
    {   /* 0071e0b0 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71e0b3u; recomp_jump(c, 0x71e11bu); return; }  /* 0071e0b3 JNE 0x71e11b */
    c->eip = 0x71e0b3u; recomp_jump(c, 0x71e0b5u); return;
}
__attribute__((noinline)) void fn_0071e0b5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x68u));  /* 0071e0b5 MOV ECX,dword ptr [ESP + 0x68] */
    wr32(0xb488a4u, (uint32_t)(c->r[1]));  /* 0071e0b9 MOV dword ptr [0xb488a4],ECX */
    c->r[2] = rd32((c->r[6] + c->r[7] * 4u));  /* 0071e0bf MOV EDX,dword ptr [ESI + EDI*0x4] */
    {   /* 0071e0c2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071e0c3 CALL 0x4765a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e0c8u);
        recomp_call(c, 0x4765a0u);
    }
    c->eip = 0x71e0c3u; recomp_jump(c, 0x71e0c8u); return;
}
__attribute__((noinline)) void fn_0071e0c8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x78u));  /* 0071e0c8 MOV ECX,dword ptr [ESP + 0x78] */
    c->r[2] = rd32((c->r[4] + 0x6cu));  /* 0071e0cc MOV EDX,dword ptr [ESP + 0x6c] */
    {   /* 0071e0d0 ADD ESP,0x4 */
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
    {   /* 0071e0d3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xb488a8u, (uint32_t)(c->r[0]));  /* 0071e0d5 MOV dword ptr [0xb488a8],EAX */
    c->r[0] = rd32((c->r[4] + 0x74u));  /* 0071e0da MOV EAX,dword ptr [ESP + 0x74] */
    {   /* 0071e0de PUSH 0xffffff00 */
        uint32_t v_ = 0xffffff00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x128u), (uint32_t)(c->r[0]));  /* 0071e0e3 MOV dword ptr [ESP + 0x128],EAX */
    {   /* 0071e0ea PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x12cu);  /* 0071e0ef LEA EAX,dword ptr [ESP + 0x12c] */
    wr32((c->r[4] + 0x130u), (uint32_t)(c->r[1]));  /* 0071e0f6 MOV dword ptr [ESP + 0x130],ECX */
    c->r[1] = rd32(0xb49788u);  /* 0071e0fd MOV ECX,dword ptr [0xb49788] */
    {   /* 0071e103 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x138u), (uint32_t)(c->r[2]));  /* 0071e104 MOV dword ptr [ESP + 0x138],EDX */
    wr32((c->r[4] + 0x13cu), (uint32_t)(0x0u));  /* 0071e10b MOV dword ptr [ESP + 0x13c],0x0 */
    {   /* 0071e116 CALL 0x74bb30 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e11bu);
        recomp_call(c, 0x74bb30u);
    }
    c->eip = 0x71e116u; recomp_jump(c, 0x71e11bu); return;
}
__attribute__((noinline)) void fn_0071e11b(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x9cu));  /* 0071e11b MOV EBX,dword ptr [ESP + 0x9c] */
    c->eip = 0x71e11bu; recomp_jump(c, 0x71e122u); return;
}
__attribute__((noinline)) void fn_0071e122(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x90u));  /* 0071e122 MOV EAX,dword ptr [ESP + 0x90] */
    {   /* 0071e129 INC EDI */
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
    {   /* 0071e12a CMP EDI,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x71e12cu; recomp_jump(c, 0x71df40u); return; }  /* 0071e12c JL 0x71df40 */
    c->eip = 0x71e12cu; recomp_jump(c, 0x71e132u); return;
}
__attribute__((noinline)) void fn_0071e132(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x94u));  /* 0071e132 MOV EAX,dword ptr [ESP + 0x94] */
    {   /* 0071e139 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x1fcu), (uint8_t)(0x0u));  /* 0071e13b MOV byte ptr [ESP + 0x1fc],0x0 */
    if (c->eflags_sf) { c->eip = 0x71e143u; recomp_jump(c, 0x71e17fu); return; }  /* 0071e143 JS 0x71e17f */
    c->eip = 0x71e143u; recomp_jump(c, 0x71e145u); return;
}
__attribute__((noinline)) void fn_0071e145(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 0071e145 MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 0071e14c MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 0071e152 MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[0] = rd32((c->r[0] + 0x19cu));  /* 0071e155 MOV EAX,dword ptr [EAX + 0x19c] */
    {   /* 0071e15b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[0];  /* 0071e15d MOV ECX,EAX */
    if (!c->eflags_zf) { c->eip = 0x71e15fu; recomp_jump(c, 0x71e167u); return; }  /* 0071e15f JNE 0x71e167 */
    c->eip = 0x71e15fu; recomp_jump(c, 0x71e161u); return;
}
__attribute__((noinline)) void fn_0071e161(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0071e161 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x71e161u; recomp_jump(c, 0x71e167u); return;
}
__attribute__((noinline)) void fn_0071e167(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x94u));  /* 0071e167 MOV EAX,dword ptr [ESP + 0x94] */
    {   /* 0071e16e AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071e173 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0071e175 SHL EAX,0x2 */
    {   /* 0071e178 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071e179 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071e17a CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e17fu);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x71e17au; recomp_jump(c, 0x71e17fu); return;
}
__attribute__((noinline)) void fn_0071e17f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xa8u));  /* 0071e17f MOV ESI,dword ptr [ESP + 0xa8] */
    c->r[7] = rd32((c->r[4] + 0x98u));  /* 0071e186 MOV EDI,dword ptr [ESP + 0x98] */
    wr32((c->r[4] + 0x1fcu), (uint32_t)(0xffffffffu));  /* 0071e18d MOV dword ptr [ESP + 0x1fc],0xffffffff */
    wr32((c->r[4] + 0x1b0u), (uint32_t)(0xa04624u));  /* 0071e198 MOV dword ptr [ESP + 0x1b0],0xa04624 */
    c->eip = 0x71e198u; recomp_jump(c, 0x71e1a3u); return;
}
__attribute__((noinline)) void fn_0071e1a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0071e1a3 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0071e1a7 MOVAPS XMM0,xmmword ptr [EDI] */
        uint32_t s0_ = rd32(c->r[7] + 0u);
        uint32_t s1_ = rd32(c->r[7] + 4u);
        uint32_t s2_ = rd32(c->r[7] + 8u);
        uint32_t s3_ = rd32(c->r[7] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e1aa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0071e1ac MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0071e1b0 MOVAPS xmmword ptr [ESP + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    if (c->eflags_zf) { c->eip = 0x71e1b5u; recomp_jump(c, 0x71e4beu); return; }  /* 0071e1b5 JE 0x71e4be */
    c->eip = 0x71e1b5u; recomp_jump(c, 0x71e1bbu); return;
}
__attribute__((noinline)) void fn_0071e1bb(X86 *RECOMP_CTX c) {
    {   /* 0071e1bb ADD EAX,-0x2 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffeu;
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
    {   /* 0071e1be CMP EAX,0x8 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x71e1c1u; recomp_jump(c, 0x71e2abu); return; }  /* 0071e1c1 JA 0x71e2ab */
    c->eip = 0x71e1c1u; recomp_jump(c, 0x71e1c7u); return;
}
__attribute__((noinline)) void fn_0071e1c7(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x71e884u)));  /* 0071e1c7 MOVZX ECX,byte ptr [EAX + 0x71e884] */
    {   /* 0071e1ce JMP dword ptr [ECX*0x4 + 0x71e874] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x71e874u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0071e1d5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0071e1d5 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[2] + 0x50u));  /* 0071e1d9 MOV ECX,dword ptr [EDX + 0x50] */
    c->r[0] = rd32(c->r[1]);  /* 0071e1dc MOV EAX,dword ptr [ECX] */
    {   /* 0071e1de CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x71e1e1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71e1deu; recomp_jump(c, 0x71e1e1u); return;
}
__attribute__((noinline)) void fn_0071e1e1(X86 *RECOMP_CTX c) {
    {   /* 0071e1e1 CMP EAX,0x6 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x71e1e4u; recomp_jump(c, 0x71e1f2u); return; }  /* 0071e1e4 JL 0x71e1f2 */
    c->eip = 0x71e1e4u; recomp_jump(c, 0x71e1e6u); return;
}
__attribute__((noinline)) void fn_0071e1e6(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x28u), (uint32_t)(0x3f13b646u));  /* 0071e1e6 MOV dword ptr [EDI + 0x28],0x3f13b646 */
    c->eip = 0x71e1edu; recomp_jump(c, 0x71e379u); return;  /* 0071e1ed JMP 0x71e379 */
}
__attribute__((noinline)) void fn_0071e1f2(X86 *RECOMP_CTX c) {
    {   /* 0071e1f2 TEST byte ptr [EBX + 0x6],0x1 */
        uint32_t r_ = (rd8((c->r[3] + 0x6u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71e1f6u; recomp_jump(c, 0x71e244u); return; }  /* 0071e1f6 JNE 0x71e244 */
    c->eip = 0x71e1f6u; recomp_jump(c, 0x71e1f8u); return;
}
__attribute__((noinline)) void fn_0071e1f8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0071e1f8 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[7] + 0x2cu), (uint32_t)(0x0u));  /* 0071e1fc MOV dword ptr [EDI + 0x2c],0x0 */
    c->r[1] = rd32((c->r[1] + 0x50u));  /* 0071e203 MOV ECX,dword ptr [ECX + 0x50] */
    c->r[2] = rd32(c->r[1]);  /* 0071e206 MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0071e208 MOV dword ptr [ESP + 0x40],0x0 */
    wr32((c->r[4] + 0x44u), (uint32_t)(0x0u));  /* 0071e210 MOV dword ptr [ESP + 0x44],0x0 */
    wr32((c->r[4] + 0x48u), (uint32_t)(0x3f800000u));  /* 0071e218 MOV dword ptr [ESP + 0x48],0x3f800000 */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x0u));  /* 0071e220 MOV dword ptr [ESP + 0x4c],0x0 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3f800000u));  /* 0071e228 MOV dword ptr [ESP + 0x2c],0x3f800000 */
    {   /* 0071e230 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x71e233u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71e230u; recomp_jump(c, 0x71e233u); return;
}
__attribute__((noinline)) void fn_0071e233(X86 *RECOMP_CTX c) {
    {   /* 0071e233 CMP EAX,0x6 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x71e236u; recomp_jump(c, 0x71e244u); return; }  /* 0071e236 JGE 0x71e244 */
    c->eip = 0x71e236u; recomp_jump(c, 0x71e238u); return;
}
__attribute__((noinline)) void fn_0071e238(X86 *RECOMP_CTX c) {
    {   /* 0071e238 MOVAPS XMM0,xmmword ptr [ESP + 0xe0] */
        uint32_t s0_ = rd32((c->r[4] + 0xe0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xe0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xe0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xe0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e240 MOVAPS xmmword ptr [EDI + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[7] + 0x10u) + 0u, s0_);
        wr32((c->r[7] + 0x10u) + 4u, s1_);
        wr32((c->r[7] + 0x10u) + 8u, s2_);
        wr32((c->r[7] + 0x10u) + 12u, s3_);
    }
    c->eip = 0x71e240u; recomp_jump(c, 0x71e244u); return;
}
__attribute__((noinline)) void fn_0071e244(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x18u), (uint8_t)(0x0u));  /* 0071e244 MOV byte ptr [ESP + 0x18],0x0 */
    c->eip = 0x71e249u; recomp_jump(c, 0x71e379u); return;  /* 0071e249 JMP 0x71e379 */
}
__attribute__((noinline)) void fn_0071e24e(X86 *RECOMP_CTX c) {
    {   /* 0071e24e TEST byte ptr [EBX + 0x6],0x1 */
        uint32_t r_ = (rd8((c->r[3] + 0x6u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71e252u; recomp_jump(c, 0x71e2a1u); return; }  /* 0071e252 JNE 0x71e2a1 */
    c->eip = 0x71e252u; recomp_jump(c, 0x71e254u); return;
}
__attribute__((noinline)) void fn_0071e254(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0071e254 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[0] + 0x50u));  /* 0071e258 MOV ECX,dword ptr [EAX + 0x50] */
    {   /* 0071e25b CALL 0x72b0f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e260u);
        recomp_call(c, 0x72b0f0u);
    }
    c->eip = 0x71e25bu; recomp_jump(c, 0x71e260u); return;
}
__attribute__((noinline)) void fn_0071e260(X86 *RECOMP_CTX c) {
    {   /* 0071e260 FCOMP float ptr [0xad0b34] */
        fcom(c, ST(c, 0), (double)rdf32(0xad0b34u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071e266 FNSTSW AX */
    {   /* 0071e268 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71e26bu; recomp_jump(c, 0x71e279u); return; }  /* 0071e26b JP 0x71e279 */
    c->eip = 0x71e26bu; recomp_jump(c, 0x71e26du); return;
}
__attribute__((noinline)) void fn_0071e26d(X86 *RECOMP_CTX c) {
    {   /* 0071e26d MOVAPS XMM0,xmmword ptr [ESP + 0xe0] */
        uint32_t s0_ = rd32((c->r[4] + 0xe0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xe0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xe0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xe0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e275 MOVAPS xmmword ptr [EDI + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[7] + 0x10u) + 0u, s0_);
        wr32((c->r[7] + 0x10u) + 4u, s1_);
        wr32((c->r[7] + 0x10u) + 8u, s2_);
        wr32((c->r[7] + 0x10u) + 12u, s3_);
    }
    c->eip = 0x71e275u; recomp_jump(c, 0x71e279u); return;
}
__attribute__((noinline)) void fn_0071e279(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0071e279 MOV dword ptr [ESP + 0x40],0x0 */
    wr32((c->r[4] + 0x44u), (uint32_t)(0x0u));  /* 0071e281 MOV dword ptr [ESP + 0x44],0x0 */
    wr32((c->r[4] + 0x48u), (uint32_t)(0x3f800000u));  /* 0071e289 MOV dword ptr [ESP + 0x48],0x3f800000 */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x0u));  /* 0071e291 MOV dword ptr [ESP + 0x4c],0x0 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3f800000u));  /* 0071e299 MOV dword ptr [ESP + 0x2c],0x3f800000 */
    c->eip = 0x71e299u; recomp_jump(c, 0x71e2a1u); return;
}
__attribute__((noinline)) void fn_0071e2a1(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x18u), (uint8_t)(0x0u));  /* 0071e2a1 MOV byte ptr [ESP + 0x18],0x0 */
    c->eip = 0x71e2a6u; recomp_jump(c, 0x71e379u); return;  /* 0071e2a6 JMP 0x71e379 */
}
__attribute__((noinline)) void fn_0071e2ab(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x19u))) & 0xffu);  /* 0071e2ab MOV AL,byte ptr [ESP + 0x19] */
    {   /* 0071e2af TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71e2b1u; recomp_jump(c, 0x71e379u); return; }  /* 0071e2b1 JE 0x71e379 */
    c->eip = 0x71e2b1u; recomp_jump(c, 0x71e2b7u); return;
}
__attribute__((noinline)) void fn_0071e2b7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0071e2b7 MOV ECX,dword ptr [EBX + 0x4] */
    c->r[1] = shr32_f(c, c->r[1], 0x5u);  /* 0071e2ba SHR ECX,0x5 */
    {   /* 0071e2bd TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71e2c0u; recomp_jump(c, 0x71e379u); return; }  /* 0071e2c0 JNE 0x71e379 */
    c->eip = 0x71e2c0u; recomp_jump(c, 0x71e2c6u); return;
}
__attribute__((noinline)) void fn_0071e2c6(X86 *RECOMP_CTX c) {
    {   /* 0071e2c6 MOVAPS XMM2,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0071e2c9 MOVAPS XMM1,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071e2cc SUBPS XMM1,xmmword ptr [ESP + 0x170] */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(rd32((c->r[4] + 0x170u) + 0u));
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(rd32((c->r[4] + 0x170u) + 4u));
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(rd32((c->r[4] + 0x170u) + 8u));
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(rd32((c->r[4] + 0x170u) + 12u));
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 0071e2d4 MULPS XMM1,XMM1 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0071e2d7 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e2da SHUFPS XMM0,XMM1,0x4e */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d3_;
        c->xmm[0][2] = s0_;
        c->xmm[0][3] = s1_;
    }
    {   /* 0071e2de ADDPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 0071e2e1 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071e2e4 SHUFPS XMM1,XMM0,0xb1 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d1_;
        c->xmm[1][1] = d0_;
        c->xmm[1][2] = s3_;
        c->xmm[1][3] = s2_;
    }
    {   /* 0071e2e8 ADDPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 0071e2eb MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    xmm_set_f32(c, 0, recomp_sse_sqrtf(xmm_f32(c, 0)));  /* 0071e2f0 SQRTSS XMM0,XMM0 */
    wrf32((c->r[4] + 0x30u), xmm_f32(c, 0));  /* 0071e2f4 MOVSS dword ptr [ESP + 0x30],XMM0 */
    {   /* 0071e2fa MOVAPS XMM0,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[2] = (c->r[4] + 0xc4u);  /* 0071e2ff LEA EDX,dword ptr [ESP + 0xc4] */
    wrf32(c->r[2], xmm_f32(c, 0));  /* 0071e306 MOVSS dword ptr [EDX],XMM0 */
    fpush(c, (double)rdf32((c->r[4] + 0xc4u)));  /* 0071e30a FLD float ptr [ESP + 0xc4] */
    {   /* 0071e311 FCOMP float ptr [ESP + 0xa4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xa4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071e318 FNSTSW AX */
    {   /* 0071e31a TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x71e31du; recomp_jump(c, 0x71e375u); return; }  /* 0071e31d JNP 0x71e375 */
    c->eip = 0x71e31du; recomp_jump(c, 0x71e31fu); return;
}
__attribute__((noinline)) void fn_0071e31f(X86 *RECOMP_CTX c) {
    {   /* 0071e31f SUBPS XMM2,xmmword ptr [ESP + 0xf0] */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(rd32((c->r[4] + 0xf0u) + 0u));
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(rd32((c->r[4] + 0xf0u) + 4u));
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(rd32((c->r[4] + 0xf0u) + 8u));
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(rd32((c->r[4] + 0xf0u) + 12u));
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 0071e327 MOVAPS XMM1,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071e32a MULPS XMM1,XMM1 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0071e32d MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e330 SHUFPS XMM0,XMM1,0x4e */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d3_;
        c->xmm[0][2] = s0_;
        c->xmm[0][3] = s1_;
    }
    {   /* 0071e334 ADDPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 0071e337 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071e33a SHUFPS XMM1,XMM0,0xb1 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d1_;
        c->xmm[1][1] = d0_;
        c->xmm[1][2] = s3_;
        c->xmm[1][3] = s2_;
    }
    {   /* 0071e33e ADDPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 0071e341 MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    xmm_set_f32(c, 0, recomp_sse_sqrtf(xmm_f32(c, 0)));  /* 0071e346 SQRTSS XMM0,XMM0 */
    c->r[0] = (c->r[4] + 0xccu);  /* 0071e34a LEA EAX,dword ptr [ESP + 0xcc] */
    wrf32((c->r[4] + 0x30u), xmm_f32(c, 0));  /* 0071e351 MOVSS dword ptr [ESP + 0x30],XMM0 */
    {   /* 0071e357 MOVAPS XMM0,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wrf32(c->r[0], xmm_f32(c, 0));  /* 0071e35c MOVSS dword ptr [EAX],XMM0 */
    fpush(c, (double)rdf32((c->r[4] + 0xccu)));  /* 0071e360 FLD float ptr [ESP + 0xcc] */
    {   /* 0071e367 FCOMP float ptr [ESP + 0xa4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xa4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071e36e FNSTSW AX */
    {   /* 0071e370 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71e373u; recomp_jump(c, 0x71e379u); return; }  /* 0071e373 JP 0x71e379 */
    c->eip = 0x71e373u; recomp_jump(c, 0x71e375u); return;
}
__attribute__((noinline)) void fn_0071e375(X86 *RECOMP_CTX c) {
    {   /* 0071e375 OR dword ptr [EBX + 0x4],0x20 */
        uint32_t ad_ = (c->r[3] + 0x4u);
        uint32_t r_ = (rd32(ad_) | 0x20u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71e375u; recomp_jump(c, 0x71e379u); return;
}
__attribute__((noinline)) void fn_0071e379(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0071e379 FLD float ptr [ESP + 0x2c] */
    {   /* 0071e37d FCOMP float ptr [0xa3d1b0] */
        fcom(c, ST(c, 0), (double)rdf32(0xa3d1b0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071e383 FNSTSW AX */
    {   /* 0071e385 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71e388u; recomp_jump(c, 0x71e77au); return; }  /* 0071e388 JNE 0x71e77a */
    c->eip = 0x71e388u; recomp_jump(c, 0x71e38eu); return;
}
__attribute__((noinline)) void fn_0071e38e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0071e38e MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0071e392 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71e394u; recomp_jump(c, 0x71e77au); return; }  /* 0071e394 JE 0x71e77a */
    c->eip = 0x71e394u; recomp_jump(c, 0x71e39au); return;
}
__attribute__((noinline)) void fn_0071e39a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0071e39a FLD float ptr [ESP + 0x2c] */
    wr8((c->r[4] + 0x1au), (uint8_t)(0x1u));  /* 0071e39e MOV byte ptr [ESP + 0x1a],0x1 */
    {   /* 0071e3a3 FCOMP float ptr [EBX + 0x20] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[3] + 0x20u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071e3a6 FNSTSW AX */
    {   /* 0071e3a8 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71e3abu; recomp_jump(c, 0x71e6e4u); return; }  /* 0071e3ab JP 0x71e6e4 */
    c->eip = 0x71e3abu; recomp_jump(c, 0x71e3b1u); return;
}
__attribute__((noinline)) void fn_0071e3b1(X86 *RECOMP_CTX c) {
    {   /* 0071e3b1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0xfffffe10u);  /* 0071e3b2 LEA ECX,dword ptr [EBX + -0x1f0] */
    {   /* 0071e3b8 CALL 0x71bb00 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e3bdu);
        recomp_call(c, 0x71bb00u);
    }
    c->eip = 0x71e3b8u; recomp_jump(c, 0x71e3bdu); return;
}
__attribute__((noinline)) void fn_0071e3bd(X86 *RECOMP_CTX c) {
    {   /* 0071e3bd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71e3bfu; recomp_jump(c, 0x71e57eu); return; }  /* 0071e3bf JE 0x71e57e */
    c->eip = 0x71e3bfu; recomp_jump(c, 0x71e3c5u); return;
}
__attribute__((noinline)) void fn_0071e3c5(X86 *RECOMP_CTX c) {
    {   /* 0071e3c5 CMP dword ptr [ESP + 0x60],0x4 */
        uint32_t ad_ = (c->r[4] + 0x60u);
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x71e3cau; recomp_jump(c, 0x71e71cu); return; }  /* 0071e3ca JGE 0x71e71c */
    c->eip = 0x71e3cau; recomp_jump(c, 0x71e3d0u); return;
}
__attribute__((noinline)) void fn_0071e3d0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0071e3d0 MOV AL,byte ptr [ESP + 0x18] */
    {   /* 0071e3d4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71e3d6u; recomp_jump(c, 0x71e71cu); return; }  /* 0071e3d6 JE 0x71e71c */
    c->eip = 0x71e3d6u; recomp_jump(c, 0x71e3dcu); return;
}
__attribute__((noinline)) void fn_0071e3dc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0071e3dc FLD float ptr [ESP + 0x2c] */
    {   /* 0071e3e0 FCOMP float ptr [0x9f431c] */
        fcom(c, ST(c, 0), (double)rdf32(0x9f431cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071e3e6 FNSTSW AX */
    {   /* 0071e3e8 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71e3ebu; recomp_jump(c, 0x71e3f2u); return; }  /* 0071e3eb JP 0x71e3f2 */
    c->eip = 0x71e3ebu; recomp_jump(c, 0x71e3edu); return;
}
__attribute__((noinline)) void fn_0071e3ed(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x1au), (uint8_t)(0x0u));  /* 0071e3ed MOV byte ptr [ESP + 0x1a],0x0 */
    c->eip = 0x71e3edu; recomp_jump(c, 0x71e3f2u); return;
}
__attribute__((noinline)) void fn_0071e3f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0071e3f2 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[6] = rd32((c->r[0] + 0x4cu));  /* 0071e3f5 MOV ESI,dword ptr [EAX + 0x4c] */
    c->r[1] = rd32((c->r[0] + 0x48u));  /* 0071e3f8 MOV ECX,dword ptr [EAX + 0x48] */
    c->r[6] = shl32_f(c, c->r[6], 0x6u);  /* 0071e3fb SHL ESI,0x6 */
    {   /* 0071e3fe ADD ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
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
    {   /* 0071e400 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071e401 MOV ECX,ESI */
    {   /* 0071e403 CALL 0x71a910 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e408u);
        recomp_call(c, 0x71a910u);
    }
    c->eip = 0x71e403u; recomp_jump(c, 0x71e408u); return;
}
__attribute__((noinline)) void fn_0071e408(X86 *RECOMP_CTX c) {
    {   /* 0071e408 MOVAPS XMM0,xmmword ptr [ESP + 0xe0] */
        uint32_t s0_ = rd32((c->r[4] + 0xe0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xe0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xe0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xe0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0071e410 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0071e413 MOVAPS xmmword ptr [ESI + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x10u) + 0u, s0_);
        wr32((c->r[6] + 0x10u) + 4u, s1_);
        wr32((c->r[6] + 0x10u) + 8u, s2_);
        wr32((c->r[6] + 0x10u) + 12u, s3_);
    }
    c->r[1] = rd32((c->r[4] + 0x60u));  /* 0071e417 MOV ECX,dword ptr [ESP + 0x60] */
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 0071e41b MOV dword ptr [ESI + 0x8],0x0 */
    {   /* 0071e422 MOVAPS XMM1,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071e425 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e428 MULPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0071e42b MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0071e42e SHUFPS XMM2,XMM0,0x55 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d1_;
        c->xmm[2][1] = d1_;
        c->xmm[2][2] = s1_;
        c->xmm[2][3] = s1_;
    }
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 0));  /* 0071e432 ADDSS XMM2,XMM0 */
    {   /* 0071e436 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0071e439 SHUFPS XMM3,XMM0,0xaa */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = d2_;
        c->xmm[3][1] = d2_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s2_;
    }
    {   /* 0071e43d MOVAPS XMM0,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 2));  /* 0071e440 ADDSS XMM0,XMM2 */
    {   /* 0071e444 MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 0071e449 RSQRTSS XMM2,XMM0 */
        float b0_ = sse_float(c->xmm[0][0]);
        c->xmm[2][0] = sse_float_bits(1.0f / recomp_sse_sqrtf(b0_));
    }
    wrf32((c->r[4] + 0x30u), xmm_f32(c, 2));  /* 0071e44d MOVSS dword ptr [ESP + 0x30],XMM2 */
    {   /* 0071e453 MOVAPS XMM2,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 0071e458 MULSS XMM0,XMM2 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 0071e45c MULSS XMM0,XMM2 */
    wr32((c->r[4] + 0xdcu), (uint32_t)(0x40400000u));  /* 0071e460 MOV dword ptr [ESP + 0xdc],0x40400000 */
    {   /* 0071e46b MOVSS XMM3,dword ptr [ESP + 0xdc] */
        xmm_set_f32(c, 3, rdf32((c->r[4] + 0xdcu)));
        c->xmm[3][1] = 0u;
        c->xmm[3][2] = 0u;
        c->xmm[3][3] = 0u;
    }
    xmm_set_f32(c, 3, xmm_f32(c, 3) - xmm_f32(c, 0));  /* 0071e474 SUBSS XMM3,XMM0 */
    wr32((c->r[4] + 0xb8u), (uint32_t)(0x3f000000u));  /* 0071e478 MOV dword ptr [ESP + 0xb8],0x3f000000 */
    {   /* 0071e483 MOVSS XMM0,dword ptr [ESP + 0xb8] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xb8u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 0071e48c MULSS XMM0,XMM2 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 3));  /* 0071e490 MULSS XMM0,XMM3 */
    {   /* 0071e494 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0071e497 SHUFPS XMM2,XMM0,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 0071e49b MULPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0071e49e MOVAPS xmmword ptr [ESI],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32(c->r[6] + 0u, s0_);
        wr32(c->r[6] + 4u, s1_);
        wr32(c->r[6] + 8u, s2_);
        wr32(c->r[6] + 12u, s3_);
    }
    {   /* 0071e4a1 INC dword ptr [EAX + 0x4c] */
        uint32_t ad_ = (c->r[0] + 0x4cu);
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1au))) & 0xffu);  /* 0071e4a4 MOV AL,byte ptr [ESP + 0x1a] */
    {   /* 0071e4a8 INC ECX */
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
    {   /* 0071e4a9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[1]));  /* 0071e4ab MOV dword ptr [ESP + 0x60],ECX */
    if (c->eflags_zf) { c->eip = 0x71e4afu; recomp_jump(c, 0x71e77au); return; }  /* 0071e4af JE 0x71e77a */
    c->eip = 0x71e4afu; recomp_jump(c, 0x71e4b5u); return;
}
__attribute__((noinline)) void fn_0071e4b5(X86 *RECOMP_CTX c) {
    {   /* 0071e4b5 INC dword ptr [ESP + 0x5c] */
        uint32_t ad_ = (c->r[4] + 0x5cu);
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
    c->eip = 0x71e4b9u; recomp_jump(c, 0x71e71cu); return;  /* 0071e4b9 JMP 0x71e71c */
}
__attribute__((noinline)) void fn_0071e4be(X86 *RECOMP_CTX c) {
    {   /* 0071e4be ADD EAX,-0xc */
        uint32_t a_ = c->r[0], b_ = 0xfffffff4u;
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
    {   /* 0071e4c1 CMP EAX,0x8 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x71e4c4u; recomp_jump(c, 0x71e379u); return; }  /* 0071e4c4 JA 0x71e379 */
    c->eip = 0x71e4c4u; recomp_jump(c, 0x71e4cau); return;
}
__attribute__((noinline)) void fn_0071e4ca(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x71e8a0u)));  /* 0071e4ca MOVZX ECX,byte ptr [EAX + 0x71e8a0] */
    {   /* 0071e4d1 JMP dword ptr [ECX*0x4 + 0x71e890] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x71e890u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0071e4d8(X86 *RECOMP_CTX c) {
    {   /* 0071e4d8 TEST byte ptr [EBX + 0x6],0x1 */
        uint32_t r_ = (rd8((c->r[3] + 0x6u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71e4dcu; recomp_jump(c, 0x71e379u); return; }  /* 0071e4dc JE 0x71e379 */
    c->eip = 0x71e4dcu; recomp_jump(c, 0x71e4e2u); return;
}
__attribute__((noinline)) void fn_0071e4e2(X86 *RECOMP_CTX c) {
    {   /* 0071e4e2 MOVAPS XMM0,xmmword ptr [ESP + 0xe0] */
        uint32_t s0_ = rd32((c->r[4] + 0xe0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xe0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xe0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xe0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e4ea MOVAPS xmmword ptr [EDI + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[7] + 0x10u) + 0u, s0_);
        wr32((c->r[7] + 0x10u) + 4u, s1_);
        wr32((c->r[7] + 0x10u) + 8u, s2_);
        wr32((c->r[7] + 0x10u) + 12u, s3_);
    }
    c->eip = 0x71e4eeu; recomp_jump(c, 0x71e379u); return;  /* 0071e4ee JMP 0x71e379 */
}
__attribute__((noinline)) void fn_0071e4f3(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x8u), (uint32_t)(0x0u));  /* 0071e4f3 MOV dword ptr [EDI + 0x8],0x0 */
    {   /* 0071e4fa MOVAPS XMM1,xmmword ptr [EDI] */
        uint32_t s0_ = rd32(c->r[7] + 0u);
        uint32_t s1_ = rd32(c->r[7] + 4u);
        uint32_t s2_ = rd32(c->r[7] + 8u);
        uint32_t s3_ = rd32(c->r[7] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071e4fd MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e500 MULPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0071e503 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0071e506 SHUFPS XMM2,XMM0,0x55 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d1_;
        c->xmm[2][1] = d1_;
        c->xmm[2][2] = s1_;
        c->xmm[2][3] = s1_;
    }
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 0));  /* 0071e50a ADDSS XMM2,XMM0 */
    {   /* 0071e50e MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0071e511 SHUFPS XMM3,XMM0,0xaa */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = d2_;
        c->xmm[3][1] = d2_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s2_;
    }
    {   /* 0071e515 MOVAPS XMM0,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 2));  /* 0071e518 ADDSS XMM0,XMM2 */
    {   /* 0071e51c MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 0071e521 RSQRTSS XMM2,XMM0 */
        float b0_ = sse_float(c->xmm[0][0]);
        c->xmm[2][0] = sse_float_bits(1.0f / recomp_sse_sqrtf(b0_));
    }
    wrf32((c->r[4] + 0x30u), xmm_f32(c, 2));  /* 0071e525 MOVSS dword ptr [ESP + 0x30],XMM2 */
    {   /* 0071e52b MOVAPS XMM2,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 0071e530 MULSS XMM0,XMM2 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 0071e534 MULSS XMM0,XMM2 */
    wr32((c->r[4] + 0xd4u), (uint32_t)(0x40400000u));  /* 0071e538 MOV dword ptr [ESP + 0xd4],0x40400000 */
    {   /* 0071e543 MOVSS XMM3,dword ptr [ESP + 0xd4] */
        xmm_set_f32(c, 3, rdf32((c->r[4] + 0xd4u)));
        c->xmm[3][1] = 0u;
        c->xmm[3][2] = 0u;
        c->xmm[3][3] = 0u;
    }
    xmm_set_f32(c, 3, xmm_f32(c, 3) - xmm_f32(c, 0));  /* 0071e54c SUBSS XMM3,XMM0 */
    wr32((c->r[4] + 0xacu), (uint32_t)(0x3f000000u));  /* 0071e550 MOV dword ptr [ESP + 0xac],0x3f000000 */
    {   /* 0071e55b MOVSS XMM0,dword ptr [ESP + 0xac] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xacu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 0071e564 MULSS XMM0,XMM2 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 3));  /* 0071e568 MULSS XMM0,XMM3 */
    {   /* 0071e56c MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0071e56f SHUFPS XMM2,XMM0,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 0071e573 MULPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0071e576 MOVAPS xmmword ptr [EDI],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32(c->r[7] + 0u, s0_);
        wr32(c->r[7] + 4u, s1_);
        wr32(c->r[7] + 8u, s2_);
        wr32(c->r[7] + 12u, s3_);
    }
    c->eip = 0x71e579u; recomp_jump(c, 0x71e77au); return;  /* 0071e579 JMP 0x71e77a */
}
__attribute__((noinline)) void fn_0071e57e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0071e57e MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0071e581 TEST AH,0x18 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x18u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71e584u; recomp_jump(c, 0x71e58du); return; }  /* 0071e584 JNE 0x71e58d */
    c->eip = 0x71e584u; recomp_jump(c, 0x71e586u); return;
}
__attribute__((noinline)) void fn_0071e586(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x2cu), (uint32_t)(0x0u));  /* 0071e586 MOV dword ptr [EDI + 0x2c],0x0 */
    c->eip = 0x71e586u; recomp_jump(c, 0x71e58du); return;
}
__attribute__((noinline)) void fn_0071e58d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x4u));  /* 0071e58d MOV EDX,dword ptr [EBX + 0x4] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x27u))) & 0xffu);  /* 0071e590 MOV AL,byte ptr [ESP + 0x27] */
    {   /* 0071e594 OR EDX,0x400 */
        uint32_t r_ = (c->r[2] | 0x400u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[2];  /* 0071e59a MOV ECX,EDX */
    {   /* 0071e59c OR ECX,0x4 */
        uint32_t r_ = (c->r[1] | 0x4u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071e59f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[2]));  /* 0071e5a1 MOV dword ptr [EBX + 0x4],EDX */
    wr32((c->r[4] + 0x48u), (uint32_t)(0x3f800000u));  /* 0071e5a4 MOV dword ptr [ESP + 0x48],0x3f800000 */
    {   /* 0071e5ac MOVAPS XMM2,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[1]));  /* 0071e5b1 MOV dword ptr [EBX + 0x4],ECX */
    if (!c->eflags_zf) { c->eip = 0x71e5b4u; recomp_jump(c, 0x71e661u); return; }  /* 0071e5b4 JNE 0x71e661 */
    c->eip = 0x71e5b4u; recomp_jump(c, 0x71e5bau); return;
}
__attribute__((noinline)) void fn_0071e5ba(X86 *RECOMP_CTX c) {
    {   /* 0071e5ba MOVAPS XMM0,xmmword ptr [EDI] */
        uint32_t s0_ = rd32(c->r[7] + 0u);
        uint32_t s1_ = rd32(c->r[7] + 4u);
        uint32_t s2_ = rd32(c->r[7] + 8u);
        uint32_t s3_ = rd32(c->r[7] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e5bd SHUFPS XMM0,XMM0,0xff */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d3_;
        c->xmm[0][1] = d3_;
        c->xmm[0][2] = s3_;
        c->xmm[0][3] = s3_;
    }
    c->r[2] = (c->r[4] + 0x98u);  /* 0071e5c1 LEA EDX,dword ptr [ESP + 0x98] */
    wrf32(c->r[2], xmm_f32(c, 0));  /* 0071e5c8 MOVSS dword ptr [EDX],XMM0 */
    {   /* 0071e5cc MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e5cf MULPS XMM0,XMM2 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0071e5d2 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071e5d5 SHUFPS XMM1,XMM0,0x55 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d1_;
        c->xmm[1][1] = d1_;
        c->xmm[1][2] = s1_;
        c->xmm[1][3] = s1_;
    }
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 0071e5d9 ADDSS XMM1,XMM0 */
    {   /* 0071e5dd MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0071e5e0 SHUFPS XMM3,XMM0,0xaa */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = d2_;
        c->xmm[3][1] = d2_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s2_;
    }
    {   /* 0071e5e4 MOVAPS XMM0,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 1));  /* 0071e5e7 ADDSS XMM0,XMM1 */
    {   /* 0071e5eb MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 0071e5f0 RSQRTSS XMM1,XMM0 */
        float b0_ = sse_float(c->xmm[0][0]);
        c->xmm[1][0] = sse_float_bits(1.0f / recomp_sse_sqrtf(b0_));
    }
    wrf32((c->r[4] + 0x30u), xmm_f32(c, 1));  /* 0071e5f4 MOVSS dword ptr [ESP + 0x30],XMM1 */
    {   /* 0071e5fa MOVAPS XMM1,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 0071e5ff MULSS XMM0,XMM1 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 0071e603 MULSS XMM0,XMM1 */
    wr32((c->r[4] + 0xd8u), (uint32_t)(0x40400000u));  /* 0071e607 MOV dword ptr [ESP + 0xd8],0x40400000 */
    {   /* 0071e612 MOVSS XMM3,dword ptr [ESP + 0xd8] */
        xmm_set_f32(c, 3, rdf32((c->r[4] + 0xd8u)));
        c->xmm[3][1] = 0u;
        c->xmm[3][2] = 0u;
        c->xmm[3][3] = 0u;
    }
    xmm_set_f32(c, 3, xmm_f32(c, 3) - xmm_f32(c, 0));  /* 0071e61b SUBSS XMM3,XMM0 */
    wr32((c->r[4] + 0xc0u), (uint32_t)(0x3f000000u));  /* 0071e61f MOV dword ptr [ESP + 0xc0],0x3f000000 */
    {   /* 0071e62a MOVSS XMM0,dword ptr [ESP + 0xc0] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xc0u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 0071e633 MULSS XMM0,XMM1 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 3));  /* 0071e637 MULSS XMM0,XMM3 */
    {   /* 0071e63b MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071e63e SHUFPS XMM1,XMM0,0x0 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d0_;
        c->xmm[1][1] = d0_;
        c->xmm[1][2] = s0_;
        c->xmm[1][3] = s0_;
    }
    {   /* 0071e642 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e645 MULPS XMM0,XMM2 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0071e648 MOVAPS xmmword ptr [EDI],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[7] + 0u, s0_);
        wr32(c->r[7] + 4u, s1_);
        wr32(c->r[7] + 8u, s2_);
        wr32(c->r[7] + 12u, s3_);
    }
    { const uint32_t left_ = rd32((c->r[7] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb4e0u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0071e654 MOVAPS xmmword ptr [ESP + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    {   /* 0071e659 FSTP float ptr [EDI + 0x18] */
        wrf32((c->r[7] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x71e65cu; recomp_jump(c, 0x71e71cu); return;  /* 0071e65c JMP 0x71e71c */
}
__attribute__((noinline)) void fn_0071e661(X86 *RECOMP_CTX c) {
    {   /* 0071e661 MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e664 MULPS XMM0,XMM2 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0071e667 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071e66a SHUFPS XMM1,XMM0,0x55 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d1_;
        c->xmm[1][1] = d1_;
        c->xmm[1][2] = s1_;
        c->xmm[1][3] = s1_;
    }
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 0071e66e ADDSS XMM1,XMM0 */
    {   /* 0071e672 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0071e675 SHUFPS XMM3,XMM0,0xaa */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = d2_;
        c->xmm[3][1] = d2_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s2_;
    }
    {   /* 0071e679 MOVAPS XMM0,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 1));  /* 0071e67c ADDSS XMM0,XMM1 */
    {   /* 0071e680 MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 0071e685 RSQRTSS XMM1,XMM0 */
        float b0_ = sse_float(c->xmm[0][0]);
        c->xmm[1][0] = sse_float_bits(1.0f / recomp_sse_sqrtf(b0_));
    }
    wrf32((c->r[4] + 0x30u), xmm_f32(c, 1));  /* 0071e689 MOVSS dword ptr [ESP + 0x30],XMM1 */
    {   /* 0071e68f MOVAPS XMM1,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 0071e694 MULSS XMM0,XMM1 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 0071e698 MULSS XMM0,XMM1 */
    wr32((c->r[4] + 0xd0u), (uint32_t)(0x40400000u));  /* 0071e69c MOV dword ptr [ESP + 0xd0],0x40400000 */
    {   /* 0071e6a7 MOVSS XMM3,dword ptr [ESP + 0xd0] */
        xmm_set_f32(c, 3, rdf32((c->r[4] + 0xd0u)));
        c->xmm[3][1] = 0u;
        c->xmm[3][2] = 0u;
        c->xmm[3][3] = 0u;
    }
    xmm_set_f32(c, 3, xmm_f32(c, 3) - xmm_f32(c, 0));  /* 0071e6b0 SUBSS XMM3,XMM0 */
    wr32((c->r[4] + 0xb0u), (uint32_t)(0x3f000000u));  /* 0071e6b4 MOV dword ptr [ESP + 0xb0],0x3f000000 */
    {   /* 0071e6bf MOVSS XMM0,dword ptr [ESP + 0xb0] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xb0u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 0071e6c8 MULSS XMM0,XMM1 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 3));  /* 0071e6cc MULSS XMM0,XMM3 */
    {   /* 0071e6d0 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071e6d3 SHUFPS XMM1,XMM0,0x0 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d0_;
        c->xmm[1][1] = d0_;
        c->xmm[1][2] = s0_;
        c->xmm[1][3] = s0_;
    }
    {   /* 0071e6d7 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e6da MULPS XMM0,XMM2 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0071e6dd MOVAPS xmmword ptr [ESP + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    c->eip = 0x71e6e2u; recomp_jump(c, 0x71e71cu); return;  /* 0071e6e2 JMP 0x71e71c */
}
__attribute__((noinline)) void fn_0071e6e4(X86 *RECOMP_CTX c) {
    {   /* 0071e6e4 TEST byte ptr [EBX + 0x6],0x1 */
        uint32_t r_ = (rd8((c->r[3] + 0x6u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71e6e8u; recomp_jump(c, 0x71e6ffu); return; }  /* 0071e6e8 JNE 0x71e6ff */
    c->eip = 0x71e6e8u; recomp_jump(c, 0x71e6eau); return;
}
__attribute__((noinline)) void fn_0071e6ea(X86 *RECOMP_CTX c) {
    {   /* 0071e6ea TEST byte ptr [EBX + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[3] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71e6eeu; recomp_jump(c, 0x71e6ffu); return; }  /* 0071e6ee JE 0x71e6ff */
    c->eip = 0x71e6eeu; recomp_jump(c, 0x71e6f0u); return;
}
__attribute__((noinline)) void fn_0071e6f0(X86 *RECOMP_CTX c) {
    {   /* 0071e6f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[3] + 0x190u);  /* 0071e6f1 LEA EAX,dword ptr [EBX + 0x190] */
    {   /* 0071e6f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0071e6f8 MOV ECX,EBX */
    {   /* 0071e6fa CALL 0x719fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e6ffu);
        recomp_call(c, 0x719fe0u);
    }
    c->eip = 0x71e6fau; recomp_jump(c, 0x71e6ffu); return;
}
__attribute__((noinline)) void fn_0071e6ff(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 0071e6ff MOV ESI,dword ptr [EBX + 0x4] */
    {   /* 0071e702 OR ESI,0x400 */
        uint32_t r_ = (c->r[6] | 0x400u) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0071e708 MOV ECX,ESI */
    c->r[1] = shr32_f(c, c->r[1], 0x3u);  /* 0071e70a SHR ECX,0x3 */
    {   /* 0071e70d TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[6]));  /* 0071e710 MOV dword ptr [EBX + 0x4],ESI */
    if (!c->eflags_zf) { c->eip = 0x71e713u; recomp_jump(c, 0x71e71cu); return; }  /* 0071e713 JNE 0x71e71c */
    c->eip = 0x71e713u; recomp_jump(c, 0x71e715u); return;
}
__attribute__((noinline)) void fn_0071e715(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x28u), (uint32_t)(0x40b8a3d8u));  /* 0071e715 MOV dword ptr [EDI + 0x28],0x40b8a3d8 */
    c->eip = 0x71e715u; recomp_jump(c, 0x71e71cu); return;
}
__attribute__((noinline)) void fn_0071e71c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 0071e71c MOV EDI,dword ptr [EBX + 0x4] */
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0071e71f MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0071e722 OR EDI,0x200 */
        uint32_t r_ = (c->r[7] | 0x200u) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[7]));  /* 0071e728 MOV dword ptr [EBX + 0x4],EDI */
    {   /* 0071e72b INC dword ptr [EBX + 0x1c4] */
        uint32_t ad_ = (c->r[3] + 0x1c4u);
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
    c->r[0] = rd32(c->r[2]);  /* 0071e731 MOV EAX,dword ptr [EDX] */
    {   /* 0071e733 ADD EAX,dword ptr [ESP + 0xb4] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0xb4u));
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
    {   /* 0071e73a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0xfffffe10u);  /* 0071e73b LEA ECX,dword ptr [EBX + -0x1f0] */
    {   /* 0071e741 CALL 0x71b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e746u);
        recomp_call(c, 0x71b6d0u);
    }
    c->eip = 0x71e741u; recomp_jump(c, 0x71e746u); return;
}
__attribute__((noinline)) void fn_0071e746(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1bu))) & 0xffu);  /* 0071e746 MOV AL,byte ptr [ESP + 0x1b] */
    {   /* 0071e74a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71e74cu; recomp_jump(c, 0x71e759u); return; }  /* 0071e74c JE 0x71e759 */
    c->eip = 0x71e74cu; recomp_jump(c, 0x71e74eu); return;
}
__attribute__((noinline)) void fn_0071e74e(X86 *RECOMP_CTX c) {
    {   /* 0071e74e MOVAPS XMM0,xmmword ptr [EBX + 0x40] */
        uint32_t s0_ = rd32((c->r[3] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[3] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[3] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[3] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e752 ADDPS XMM0,xmmword ptr [ESP + 0x40] */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(rd32((c->r[4] + 0x40u) + 0u));
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(rd32((c->r[4] + 0x40u) + 4u));
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(rd32((c->r[4] + 0x40u) + 8u));
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(rd32((c->r[4] + 0x40u) + 12u));
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    c->eip = 0x71e757u; recomp_jump(c, 0x71e763u); return;  /* 0071e757 JMP 0x71e763 */
}
__attribute__((noinline)) void fn_0071e759(X86 *RECOMP_CTX c) {
    {   /* 0071e759 MOVAPS XMM0,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wr8((c->r[4] + 0x1bu), (uint8_t)(0x1u));  /* 0071e75e MOV byte ptr [ESP + 0x1b],0x1 */
    c->eip = 0x71e75eu; recomp_jump(c, 0x71e763u); return;
}
__attribute__((noinline)) void fn_0071e763(X86 *RECOMP_CTX c) {
    {   /* 0071e763 MOVAPS xmmword ptr [EBX + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[3] + 0x40u) + 0u, s0_);
        wr32((c->r[3] + 0x40u) + 4u, s1_);
        wr32((c->r[3] + 0x40u) + 8u, s2_);
        wr32((c->r[3] + 0x40u) + 12u, s3_);
    }
    {   /* 0071e767 TEST byte ptr [EBX + 0x6],0x1 */
        uint32_t r_ = (rd8((c->r[3] + 0x6u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71e76bu; recomp_jump(c, 0x71e77au); return; }  /* 0071e76b JE 0x71e77a */
    c->eip = 0x71e76bu; recomp_jump(c, 0x71e76du); return;
}
__attribute__((noinline)) void fn_0071e76d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0071e76d MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 0071e771 MOV EDX,dword ptr [ECX + 0xc] */
    wr32((c->r[3] + 0x1c8u), (uint32_t)(c->r[2]));  /* 0071e774 MOV dword ptr [EBX + 0x1c8],EDX */
    c->eip = 0x71e774u; recomp_jump(c, 0x71e77au); return;
}
__attribute__((noinline)) void fn_0071e77a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x64u));  /* 0071e77a MOV EAX,dword ptr [ESP + 0x64] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0071e77e MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0071e782 INC EAX */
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
    {   /* 0071e783 CMP EAX,ECX */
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
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[0]));  /* 0071e785 MOV dword ptr [ESP + 0x64],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x71e789u; recomp_jump(c, 0x71dca0u); return; }  /* 0071e789 JL 0x71dca0 */
    c->eip = 0x71e789u; recomp_jump(c, 0x71e78fu); return;
}
__attribute__((noinline)) void fn_0071e78f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x1c4u));  /* 0071e78f MOV EAX,dword ptr [EBX + 0x1c4] */
    {   /* 0071e795 CMP EAX,dword ptr [ESP + 0x5c] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0x5cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0071e799 SETE CL */
    {   /* 0071e79c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[3] + 0x60u), (uint8_t)((uint8_t)c->r[1]));  /* 0071e79e MOV byte ptr [EBX + 0x60],CL */
    if (c->eflags_zf) { c->eip = 0x71e7a1u; recomp_jump(c, 0x71e85bu); return; }  /* 0071e7a1 JE 0x71e85b */
    c->eip = 0x71e7a1u; recomp_jump(c, 0x71e7a7u); return;
}
__attribute__((noinline)) void fn_0071e7a7(X86 *RECOMP_CTX c) {
    {   /* 0071e7a7 MOVAPS XMM0,xmmword ptr [EBX + 0x40] */
        uint32_t s0_ = rd32((c->r[3] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[3] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[3] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[3] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e7ab MULPS XMM0,XMM0 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0071e7ae MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071e7b1 SHUFPS XMM1,XMM0,0x55 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d1_;
        c->xmm[1][1] = d1_;
        c->xmm[1][2] = s1_;
        c->xmm[1][3] = s1_;
    }
    {   /* 0071e7b5 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 0071e7b8 ADDSS XMM1,XMM0 */
    {   /* 0071e7bc SHUFPS XMM2,XMM0,0xaa */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d2_;
        c->xmm[2][1] = d2_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s2_;
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0071e7c0 LEA EDX,dword ptr [ESP + 0x20] */
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 1));  /* 0071e7c4 ADDSS XMM2,XMM1 */
    wrf32(c->r[2], xmm_f32(c, 2));  /* 0071e7c8 MOVSS dword ptr [EDX],XMM2 */
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0071e7cc FLD float ptr [ESP + 0x20] */
    {   /* 0071e7d0 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071e7d6 FNSTSW AX */
    {   /* 0071e7d8 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71e7dbu; recomp_jump(c, 0x71e85bu); return; }  /* 0071e7db JNE 0x71e85b */
    c->eip = 0x71e7dbu; recomp_jump(c, 0x71e7ddu); return;
}
__attribute__((noinline)) void fn_0071e7dd(X86 *RECOMP_CTX c) {
    {   /* 0071e7dd MOVAPS XMM1,xmmword ptr [EBX + 0x40] */
        uint32_t s0_ = rd32((c->r[3] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[3] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[3] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[3] + 0x40u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071e7e1 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071e7e4 MULPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0071e7e7 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0071e7ea SHUFPS XMM2,XMM0,0x55 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d1_;
        c->xmm[2][1] = d1_;
        c->xmm[2][2] = s1_;
        c->xmm[2][3] = s1_;
    }
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 0));  /* 0071e7ee ADDSS XMM2,XMM0 */
    {   /* 0071e7f2 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0071e7f5 SHUFPS XMM3,XMM0,0xaa */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = d2_;
        c->xmm[3][1] = d2_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s2_;
    }
    {   /* 0071e7f9 MOVAPS XMM0,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 2));  /* 0071e7fc ADDSS XMM0,XMM2 */
    {   /* 0071e800 MOVAPS xmmword ptr [ESP + 0xf0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xf0u) + 0u, s0_);
        wr32((c->r[4] + 0xf0u) + 4u, s1_);
        wr32((c->r[4] + 0xf0u) + 8u, s2_);
        wr32((c->r[4] + 0xf0u) + 12u, s3_);
    }
    {   /* 0071e808 RSQRTSS XMM2,XMM0 */
        float b0_ = sse_float(c->xmm[0][0]);
        c->xmm[2][0] = sse_float_bits(1.0f / recomp_sse_sqrtf(b0_));
    }
    wrf32((c->r[4] + 0xf0u), xmm_f32(c, 2));  /* 0071e80c MOVSS dword ptr [ESP + 0xf0],XMM2 */
    {   /* 0071e815 MOVAPS XMM2,xmmword ptr [ESP + 0xf0] */
        uint32_t s0_ = rd32((c->r[4] + 0xf0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xf0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xf0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xf0u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 0071e81d MULSS XMM0,XMM2 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 0071e821 MULSS XMM0,XMM2 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x40400000u));  /* 0071e825 MOV dword ptr [ESP + 0x20],0x40400000 */
    {   /* 0071e82d MOVSS XMM3,dword ptr [ESP + 0x20] */
        xmm_set_f32(c, 3, rdf32((c->r[4] + 0x20u)));
        c->xmm[3][1] = 0u;
        c->xmm[3][2] = 0u;
        c->xmm[3][3] = 0u;
    }
    xmm_set_f32(c, 3, xmm_f32(c, 3) - xmm_f32(c, 0));  /* 0071e833 SUBSS XMM3,XMM0 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f000000u));  /* 0071e837 MOV dword ptr [ESP + 0x20],0x3f000000 */
    {   /* 0071e83f MOVSS XMM0,dword ptr [ESP + 0x20] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x20u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 0071e845 MULSS XMM0,XMM2 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 3));  /* 0071e849 MULSS XMM0,XMM3 */
    {   /* 0071e84d MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0071e850 SHUFPS XMM2,XMM0,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 0071e854 MULPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0071e857 MOVAPS xmmword ptr [EBX + 0x40],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[3] + 0x40u) + 0u, s0_);
        wr32((c->r[3] + 0x40u) + 4u, s1_);
        wr32((c->r[3] + 0x40u) + 8u, s2_);
        wr32((c->r[3] + 0x40u) + 12u, s3_);
    }
    c->eip = 0x71e857u; recomp_jump(c, 0x71e85bu); return;
}
__attribute__((noinline)) void fn_0071e85b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1f4u));  /* 0071e85b MOV ECX,dword ptr [ESP + 0x1f4] */
    {   /* 0071e862 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0071e863 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0071e864 MOV dword ptr FS:[0x0],ECX */
    {   /* 0071e86b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0071e86c MOV ESP,EBP */
    {   /* 0071e86e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0071e86f RET 0x8 */
}
__attribute__((noinline)) void fn_0071e8b0(X86 *RECOMP_CTX c) {
    {   /* 0071e8b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0071e8b1 MOV ESI,ECX */
    {   /* 0071e8b3 CALL 0x71cfc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e8b8u);
        recomp_call(c, 0x71cfc0u);
    }
    c->eip = 0x71e8b3u; recomp_jump(c, 0x71e8b8u); return;
}
__attribute__((noinline)) void fn_0071e8b8(X86 *RECOMP_CTX c) {
    {   /* 0071e8b8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71e8bdu; recomp_jump(c, 0x71e8c8u); return; }  /* 0071e8bd JE 0x71e8c8 */
    c->eip = 0x71e8bdu; recomp_jump(c, 0x71e8bfu); return;
}
__attribute__((noinline)) void fn_0071e8bf(X86 *RECOMP_CTX c) {
    {   /* 0071e8bf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071e8c0 CALL 0x76c340 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e8c5u);
        recomp_call(c, 0x76c340u);
    }
    c->eip = 0x71e8c0u; recomp_jump(c, 0x71e8c5u); return;
}
__attribute__((noinline)) void fn_0071e8c5(X86 *RECOMP_CTX c) {
    {   /* 0071e8c5 ADD ESP,0x4 */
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
    c->eip = 0x71e8c5u; recomp_jump(c, 0x71e8c8u); return;
}
__attribute__((noinline)) void fn_0071e8c8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0071e8c8 MOV EAX,ESI */
    {   /* 0071e8ca POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0071e8cb RET 0x4 */
}
__attribute__((noinline)) void fn_0071e8d0(X86 *RECOMP_CTX c) {
    {   /* 0071e8d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0071e8d1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x36cu));  /* 0071e8d3 MOV EAX,dword ptr [ESI + 0x36c] */
    {   /* 0071e8d9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0071e8da MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0071e8de CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x71e8e0u; recomp_jump(c, 0x71e940u); return; }  /* 0071e8e0 JE 0x71e940 */
    c->eip = 0x71e8e0u; recomp_jump(c, 0x71e8e2u); return;
}
__attribute__((noinline)) void fn_0071e8e2(X86 *RECOMP_CTX c) {
    {   /* 0071e8e2 CMP EDI,0x2 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x71e8e5u; recomp_jump(c, 0x71e940u); return; }  /* 0071e8e5 JGE 0x71e940 */
    c->eip = 0x71e8e5u; recomp_jump(c, 0x71e8e7u); return;
}
__attribute__((noinline)) void fn_0071e8e7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[7] * 4u + 0x374u));  /* 0071e8e7 MOV EAX,dword ptr [ESI + EDI*0x4 + 0x374] */
    {   /* 0071e8ee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71e8f0u; recomp_jump(c, 0x71e940u); return; }  /* 0071e8f0 JE 0x71e940 */
    c->eip = 0x71e8f0u; recomp_jump(c, 0x71e8f2u); return;
}
__attribute__((noinline)) void fn_0071e8f2(X86 *RECOMP_CTX c) {
    {   /* 0071e8f2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[6] + 0x1f4u));  /* 0071e8f3 MOV EBX,dword ptr [ESI + 0x1f4] */
    c->r[3] = shr32_f(c, c->r[3], 0xfu);  /* 0071e8f9 SHR EBX,0xf */
    {   /* 0071e8fc AND BL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x1u) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71e8ffu; recomp_jump(c, 0x71e906u); return; }  /* 0071e8ff JE 0x71e906 */
    c->eip = 0x71e8ffu; recomp_jump(c, 0x71e901u); return;
}
__attribute__((noinline)) void fn_0071e901(X86 *RECOMP_CTX c) {
    {   /* 0071e901 CALL 0x71d830 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e906u);
        recomp_call(c, 0x71d830u);
    }
    c->eip = 0x71e901u; recomp_jump(c, 0x71e906u); return;
}
__attribute__((noinline)) void fn_0071e906(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0071e906 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0071e909 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x36cu), (uint32_t)(c->r[7]));  /* 0071e90b MOV dword ptr [ESI + 0x36c],EDI */
    if (c->eflags_zf) { c->eip = 0x71e911u; recomp_jump(c, 0x71e91au); return; }  /* 0071e911 JE 0x71e91a */
    c->eip = 0x71e911u; recomp_jump(c, 0x71e913u); return;
}
__attribute__((noinline)) void fn_0071e913(X86 *RECOMP_CTX c) {
    {   /* 0071e913 CALL 0x753a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e918u);
        recomp_call(c, 0x753a90u);
    }
    c->eip = 0x71e913u; recomp_jump(c, 0x71e918u); return;
}
__attribute__((noinline)) void fn_0071e918(X86 *RECOMP_CTX c) {
    c->eip = 0x71e918u; recomp_jump(c, 0x71e91fu); return;  /* 0071e918 JMP 0x71e91f */
}
__attribute__((noinline)) void fn_0071e91a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb48740u;  /* 0071e91a MOV EAX,0xb48740 */
    c->eip = 0x71e91au; recomp_jump(c, 0x71e91fu); return;
}
__attribute__((noinline)) void fn_0071e91f(X86 *RECOMP_CTX c) {
    {   /* 0071e91f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071e920 MOV ECX,ESI */
    {   /* 0071e922 CALL 0x71aad0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e927u);
        recomp_call(c, 0x71aad0u);
    }
    c->eip = 0x71e922u; recomp_jump(c, 0x71e927u); return;
}
__attribute__((noinline)) void fn_0071e927(X86 *RECOMP_CTX c) {
    {   /* 0071e927 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071e928 MOV ECX,ESI */
    {   /* 0071e92a CALL 0x71a5e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e92fu);
        recomp_call(c, 0x71a5e0u);
    }
    c->eip = 0x71e92au; recomp_jump(c, 0x71e92fu); return;
}
__attribute__((noinline)) void fn_0071e92f(X86 *RECOMP_CTX c) {
    {   /* 0071e92f TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071e931 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x71e932u; recomp_jump(c, 0x71e940u); return; }  /* 0071e932 JE 0x71e940 */
    c->eip = 0x71e932u; recomp_jump(c, 0x71e934u); return;
}
__attribute__((noinline)) void fn_0071e934(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0071e934 MOV EAX,dword ptr [ESI] */
    {   /* 0071e936 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071e938 MOV ECX,ESI */
    {   /* 0071e93a CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x71e940u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71e93au; recomp_jump(c, 0x71e940u); return;
}
__attribute__((noinline)) void fn_0071e940(X86 *RECOMP_CTX c) {
    {   /* 0071e940 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0071e941 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0071e942 RET 0x4 */
}
__attribute__((noinline)) void fn_0071e950(X86 *RECOMP_CTX c) {
    {   /* 0071e950 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0071e951 MOV EBP,ESP */
    {   /* 0071e953 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071e956 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071e958 PUSH 0x988c26 */
        uint32_t v_ = 0x988c26u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0071e95d MOV EAX,dword ptr FS:[0x0] */
    {   /* 0071e963 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0071e964 MOV dword ptr FS:[0x0],ESP */
    {   /* 0071e96b SUB ESP,0x228 */
        uint32_t a_ = c->r[4], b_ = 0x228u;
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
    {   /* 0071e971 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071e972 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071e973 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071e974 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[1];  /* 0071e976 MOV EDI,ECX */
    {   /* 0071e978 CMP EDI,EBX */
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
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[3]));  /* 0071e97a MOV byte ptr [ESP + 0xf],BL */
    if (c->eflags_zf) { c->eip = 0x71e97eu; recomp_jump(c, 0x71e990u); return; }  /* 0071e97e JE 0x71e990 */
    c->eip = 0x71e97eu; recomp_jump(c, 0x71e980u); return;
}
__attribute__((noinline)) void fn_0071e980(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0071e980 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0071e983 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x71e985u; recomp_jump(c, 0x71e990u); return; }  /* 0071e985 JE 0x71e990 */
    c->eip = 0x71e985u; recomp_jump(c, 0x71e987u); return;
}
__attribute__((noinline)) void fn_0071e987(X86 *RECOMP_CTX c) {
    {   /* 0071e987 CALL 0x61bbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71e98cu);
        recomp_call(c, 0x61bbc0u);
    }
    c->eip = 0x71e987u; recomp_jump(c, 0x71e98cu); return;
}
__attribute__((noinline)) void fn_0071e98c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0071e98c MOV ESI,EAX */
    c->eip = 0x71e98eu; recomp_jump(c, 0x71e992u); return;  /* 0071e98e JMP 0x71e992 */
}
__attribute__((noinline)) void fn_0071e990(X86 *RECOMP_CTX c) {
    {   /* 0071e990 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71e990u; recomp_jump(c, 0x71e992u); return;
}
__attribute__((noinline)) void fn_0071e992(X86 *RECOMP_CTX c) {
    {   /* 0071e992 CMP dword ptr [ESI + 0x8],EBX */
        uint32_t ad_ = (c->r[6] + 0x8u);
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
    if (c->eflags_zf) { c->eip = 0x71e995u; recomp_jump(c, 0x71eb03u); return; }  /* 0071e995 JE 0x71eb03 */
    c->eip = 0x71e995u; recomp_jump(c, 0x71e99bu); return;
}
__attribute__((noinline)) void fn_0071e99b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x50u), (uint32_t)(0xa3d0d0u));  /* 0071e99b MOV dword ptr [ESP + 0x50],0xa3d0d0 */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[3]));  /* 0071e9a3 MOV dword ptr [ESP + 0x80],EBX */
    wr32((c->r[4] + 0x7cu), (uint32_t)(0x7f7fffffu));  /* 0071e9aa MOV dword ptr [ESP + 0x7c],0x7f7fffff */
    wr32((c->r[4] + 0x54u), (uint32_t)(0x7f7fffffu));  /* 0071e9b2 MOV dword ptr [ESP + 0x54],0x7f7fffff */
    c->r[0] = (c->r[4] + 0xb0u);  /* 0071e9ba LEA EAX,dword ptr [ESP + 0xb0] */
    wr32((c->r[4] + 0x23cu), (uint32_t)(c->r[3]));  /* 0071e9c1 MOV dword ptr [ESP + 0x23c],EBX */
    wr32((c->r[4] + 0x90u), (uint32_t)(0xa11edcu));  /* 0071e9c8 MOV dword ptr [ESP + 0x90],0xa11edc */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[0]));  /* 0071e9d3 MOV dword ptr [ESP + 0xa0],EAX */
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x80000008u));  /* 0071e9da MOV dword ptr [ESP + 0xa8],0x80000008 */
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[3]));  /* 0071e9e5 MOV dword ptr [ESP + 0xa4],EBX */
    wr32((c->r[4] + 0x94u), (uint32_t)(0x7f7fffffu));  /* 0071e9ec MOV dword ptr [ESP + 0x94],0x7f7fffff */
    c->r[1] = (c->r[4] + 0x40u);  /* 0071e9f7 LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 0071e9fb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0071e9fc MOV ECX,EDI */
    wr8((c->r[4] + 0x240u), (uint8_t)(0x1u));  /* 0071e9fe MOV byte ptr [ESP + 0x240],0x1 */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x3c23d70au));  /* 0071ea06 MOV dword ptr [ESP + 0x38],0x3c23d70a */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3c23d70au));  /* 0071ea0e MOV dword ptr [ESP + 0x34],0x3c23d70a */
    {   /* 0071ea16 CALL 0x71b2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ea1bu);
        recomp_call(c, 0x71b2f0u);
    }
    c->eip = 0x71ea16u; recomp_jump(c, 0x71ea1bu); return;
}
__attribute__((noinline)) void fn_0071ea1b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0071ea1b MOV EAX,dword ptr [EBP + 0x8] */
    fpush(c, (double)rdf32(c->r[0]));  /* 0071ea1e FLD float ptr [EAX] */
    c->r[2] = (c->r[4] + 0x10u);  /* 0071ea20 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0071ea24 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0071ea2a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0071ea2b MOV ECX,EDI */
    {   /* 0071ea2d FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0071ea3a FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0071ea47 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071ea4b CALL 0x71b410 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ea50u);
        recomp_call(c, 0x71b410u);
    }
    c->eip = 0x71ea4bu; recomp_jump(c, 0x71ea50u); return;
}
__attribute__((noinline)) void fn_0071ea50(X86 *RECOMP_CTX c) {
    {   /* 0071ea50 MOVAPS XMM0,xmmword ptr [ESI + 0xa0] */
        uint32_t s0_ = rd32((c->r[6] + 0xa0u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0xa0u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0xa0u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0xa0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[0] = rd32(c->r[6]);  /* 0071ea57 MOV EAX,dword ptr [ESI] */
    c->r[1] = (c->r[4] + 0x90u);  /* 0071ea59 LEA ECX,dword ptr [ESP + 0x90] */
    {   /* 0071ea60 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x54u);  /* 0071ea61 LEA EDX,dword ptr [ESP + 0x54] */
    {   /* 0071ea65 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 0071ea66 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0071ea6a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[1];  /* 0071ea6b MOV EDX,ECX */
    {   /* 0071ea6d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071ea6e MOV ECX,ESI */
    {   /* 0071ea70 MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 0071ea75 CALL dword ptr [EAX + 0x30] */
        uint32_t t_ = rd32((c->r[0] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x71ea78u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71ea75u; recomp_jump(c, 0x71ea78u); return;
}
__attribute__((noinline)) void fn_0071ea78(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xa4u));  /* 0071ea78 MOV EAX,dword ptr [ESP + 0xa4] */
    {   /* 0071ea7f CMP EAX,EBX */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x71ea81u; recomp_jump(c, 0x71eae4u); return; }  /* 0071ea81 JLE 0x71eae4 */
    c->eip = 0x71ea81u; recomp_jump(c, 0x71ea83u); return;
}
__attribute__((noinline)) void fn_0071ea83(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xa0u));  /* 0071ea83 MOV ECX,dword ptr [ESP + 0xa0] */
    {   /* 0071ea8a ADD ECX,0x1c */
        uint32_t a_ = c->r[1], b_ = 0x1cu;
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
    c->r[6] = c->r[0];  /* 0071ea8d MOV ESI,EAX */
    ;  /* 0071ea8f NOP */
    c->eip = 0x71ea8fu; recomp_jump(c, 0x71ea90u); return;
}
__attribute__((noinline)) void fn_0071ea90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0071ea90 MOV EAX,dword ptr [ECX + 0xc] */
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0071ea93 MOV EAX,dword ptr [EAX + 0x1c] */
    {   /* 0071ea96 AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071ea99 ADD EAX,-0x4 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffcu;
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
    {   /* 0071ea9c CMP EAX,0x10 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x71ea9fu; recomp_jump(c, 0x71eac2u); return; }  /* 0071ea9f JA 0x71eac2 */
    c->eip = 0x71ea9fu; recomp_jump(c, 0x71eaa1u); return;
}
__attribute__((noinline)) void fn_0071eaa1(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x71eb3cu)));  /* 0071eaa1 MOVZX EAX,byte ptr [EAX + 0x71eb3c] */
    {   /* 0071eaa8 JMP dword ptr [EAX*0x4 + 0x71eb28] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x71eb28u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0071eaaf(X86 *RECOMP_CTX c) {
    {   /* 0071eaaf CMP byte ptr [EBP + 0xc],BL */
        uint32_t ad_ = (c->r[5] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x71eab2u; recomp_jump(c, 0x71eac2u); return; }  /* 0071eab2 JNE 0x71eac2 */
    c->eip = 0x71eab2u; recomp_jump(c, 0x71eab4u); return;
}
__attribute__((noinline)) void fn_0071eab4(X86 *RECOMP_CTX c) {
    c->eip = 0x71eab4u; recomp_jump(c, 0x71eadeu); return;  /* 0071eab4 JMP 0x71eade */
}
__attribute__((noinline)) void fn_0071eab6(X86 *RECOMP_CTX c) {
    {   /* 0071eab6 CMP byte ptr [EBP + 0x10],BL */
        uint32_t ad_ = (c->r[5] + 0x10u);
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
    if (!c->eflags_zf) { c->eip = 0x71eab9u; recomp_jump(c, 0x71eac2u); return; }  /* 0071eab9 JNE 0x71eac2 */
    c->eip = 0x71eab9u; recomp_jump(c, 0x71eabbu); return;
}
__attribute__((noinline)) void fn_0071eabb(X86 *RECOMP_CTX c) {
    c->eip = 0x71eabbu; recomp_jump(c, 0x71eadeu); return;  /* 0071eabb JMP 0x71eade */
}
__attribute__((noinline)) void fn_0071eabd(X86 *RECOMP_CTX c) {
    {   /* 0071eabd CMP byte ptr [EBP + 0x14],BL */
        uint32_t ad_ = (c->r[5] + 0x14u);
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
    if (c->eflags_zf) { c->eip = 0x71eac0u; recomp_jump(c, 0x71eadeu); return; }  /* 0071eac0 JE 0x71eade */
    c->eip = 0x71eac0u; recomp_jump(c, 0x71eac2u); return;
}
__attribute__((noinline)) void fn_0071eac2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[1]));  /* 0071eac2 FLD float ptr [ECX] */
    {   /* 0071eac4 FCOMP float ptr [0xa3d1c0] */
        fcom(c, ST(c, 0), (double)rdf32(0xa3d1c0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071eaca FNSTSW AX */
    {   /* 0071eacc TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71eacfu; recomp_jump(c, 0x71ead8u); return; }  /* 0071eacf JP 0x71ead8 */
    c->eip = 0x71eacfu; recomp_jump(c, 0x71ead1u); return;
}
__attribute__((noinline)) void fn_0071ead1(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0071ead1 MOV EAX,0x1 */
    c->eip = 0x71ead6u; recomp_jump(c, 0x71eadau); return;  /* 0071ead6 JMP 0x71eada */
}
__attribute__((noinline)) void fn_0071ead8(X86 *RECOMP_CTX c) {
    {   /* 0071ead8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71ead8u; recomp_jump(c, 0x71eadau); return;
}
__attribute__((noinline)) void fn_0071eada(X86 *RECOMP_CTX c) {
    {   /* 0071eada OR byte ptr [ESP + 0xf],AL */
        uint32_t ad_ = (c->r[4] + 0xfu);
        uint32_t r_ = (rd8(ad_) | (uint8_t)c->r[0]) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71eadau; recomp_jump(c, 0x71eadeu); return;
}
__attribute__((noinline)) void fn_0071eade(X86 *RECOMP_CTX c) {
    {   /* 0071eade ADD ECX,0x30 */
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
    {   /* 0071eae1 DEC ESI */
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
    if (!c->eflags_zf) { c->eip = 0x71eae2u; recomp_jump(c, 0x71ea90u); return; }  /* 0071eae2 JNE 0x71ea90 */
    c->eip = 0x71eae2u; recomp_jump(c, 0x71eae4u); return;
}
__attribute__((noinline)) void fn_0071eae4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x40u);  /* 0071eae4 LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 0071eae8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0071eae9 MOV ECX,EDI */
    {   /* 0071eaeb CALL 0x71b410 */
        c->r[4] -= 4; wr32(c->r[4], 0x71eaf0u);
        recomp_call(c, 0x71b410u);
    }
    c->eip = 0x71eaebu; recomp_jump(c, 0x71eaf0u); return;
}
__attribute__((noinline)) void fn_0071eaf0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x90u);  /* 0071eaf0 LEA ECX,dword ptr [ESP + 0x90] */
    wr8((c->r[4] + 0x23cu), (uint8_t)((uint8_t)c->r[3]));  /* 0071eaf7 MOV byte ptr [ESP + 0x23c],BL */
    {   /* 0071eafe CALL 0x527170 */
        c->r[4] -= 4; wr32(c->r[4], 0x71eb03u);
        recomp_call(c, 0x527170u);
    }
    c->eip = 0x71eafeu; recomp_jump(c, 0x71eb03u); return;
}
__attribute__((noinline)) void fn_0071eb03(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 0071eb03 MOV CL,byte ptr [ESP + 0xf] */
    {   /* 0071eb07 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071eb09 CMP CL,BL */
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
    c->r[1] = rd32((c->r[4] + 0x234u));  /* 0071eb0b MOV ECX,dword ptr [ESP + 0x234] */
    {   /* 0071eb12 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0071eb13 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0071eb14 SETE AL */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0071eb17 MOV dword ptr FS:[0x0],ECX */
    {   /* 0071eb1e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0071eb1f MOV ESP,EBP */
    {   /* 0071eb21 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0071eb22 RET 0x10 */
}
__attribute__((noinline)) void fn_0071eb50(X86 *RECOMP_CTX c) {
    {   /* 0071eb50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0071eb51 MOV ESI,ECX */
    {   /* 0071eb53 TEST byte ptr [ESI + 0x1f4],0x1 */
        uint32_t r_ = (rd8((c->r[6] + 0x1f4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71eb5au; recomp_jump(c, 0x71ebebu); return; }  /* 0071eb5a JNE 0x71ebeb */
    c->eip = 0x71eb5au; recomp_jump(c, 0x71eb60u); return;
}
__attribute__((noinline)) void fn_0071eb60(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[6] + 0x3a4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0071eb6c FLD float ptr [ESP + 0x8] */
    {   /* 0071eb70 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071eb72 FNSTSW AX */
    {   /* 0071eb74 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71eb77u; recomp_jump(c, 0x71eb7fu); return; }  /* 0071eb77 JNE 0x71eb7f */
    c->eip = 0x71eb77u; recomp_jump(c, 0x71eb79u); return;
}
__attribute__((noinline)) void fn_0071eb79(X86 *RECOMP_CTX c) {
    {   /* 0071eb79 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x71eb7du; recomp_jump(c, 0x71eb81u); return;  /* 0071eb7d JMP 0x71eb81 */
}
__attribute__((noinline)) void fn_0071eb7f(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0071eb7f FSTP ST0 */
    c->eip = 0x71eb7fu; recomp_jump(c, 0x71eb81u); return;
}
__attribute__((noinline)) void fn_0071eb81(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0071eb81 FLD float ptr [ESP + 0x8] */
    {   /* 0071eb85 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071eb8b FNSTSW AX */
    {   /* 0071eb8d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71eb90u; recomp_jump(c, 0x71eb9eu); return; }  /* 0071eb90 JP 0x71eb9e */
    c->eip = 0x71eb90u; recomp_jump(c, 0x71eb92u); return;
}
__attribute__((noinline)) void fn_0071eb92(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3a0u));  /* 0071eb92 MOV EAX,dword ptr [ESI + 0x3a0] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0071eb98 MOV dword ptr [ESP + 0x8],EAX */
    c->eip = 0x71eb9cu; recomp_jump(c, 0x71eba6u); return;  /* 0071eb9c JMP 0x71eba6 */
}
__attribute__((noinline)) void fn_0071eb9e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0071eb9e MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 0071eba2 MOV dword ptr [ESP + 0x8],ECX */
    c->eip = 0x71eba2u; recomp_jump(c, 0x71eba6u); return;
}
__attribute__((noinline)) void fn_0071eba6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x3a8u)));  /* 0071eba6 FLD float ptr [ESI + 0x3a8] */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0071ebac FLD float ptr [ESP + 0x8] */
    {   /* 0071ebb0 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071ebb2 FNSTSW AX */
    {   /* 0071ebb4 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x71ebb7u; recomp_jump(c, 0x71ebebu); return; }  /* 0071ebb7 JNP 0x71ebeb */
    c->eip = 0x71ebb7u; recomp_jump(c, 0x71ebb9u); return;
}
__attribute__((noinline)) void fn_0071ebb9(X86 *RECOMP_CTX c) {
    {   /* 0071ebb9 CMP dword ptr [ESI + 0x370],0x2 */
        uint32_t ad_ = (c->r[6] + 0x370u);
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
    if (!c->eflags_zf) { c->eip = 0x71ebc0u; recomp_jump(c, 0x71ebd7u); return; }  /* 0071ebc0 JNE 0x71ebd7 */
    c->eip = 0x71ebc0u; recomp_jump(c, 0x71ebc2u); return;
}
__attribute__((noinline)) void fn_0071ebc2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x36cu));  /* 0071ebc2 MOV EDX,dword ptr [ESI + 0x36c] */
    {   /* 0071ebc8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071ebca MOV ECX,ESI */
    wr32((c->r[6] + 0x370u), (uint32_t)(c->r[2]));  /* 0071ebcc MOV dword ptr [ESI + 0x370],EDX */
    {   /* 0071ebd2 CALL 0x71e8d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ebd7u);
        recomp_call(c, 0x71e8d0u);
    }
    c->eip = 0x71ebd2u; recomp_jump(c, 0x71ebd7u); return;
}
__attribute__((noinline)) void fn_0071ebd7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0071ebd7 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[6] + 0x3a8u), (uint32_t)(c->r[0]));  /* 0071ebdb MOV dword ptr [ESI + 0x3a8],EAX */
    wr32((c->r[6] + 0x3acu), (uint32_t)(0x2u));  /* 0071ebe1 MOV dword ptr [ESI + 0x3ac],0x2 */
    c->eip = 0x71ebe1u; recomp_jump(c, 0x71ebebu); return;
}
__attribute__((noinline)) void fn_0071ebeb(X86 *RECOMP_CTX c) {
    {   /* 0071ebeb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0071ebec RET 0x4 */
}
__attribute__((noinline)) void fn_0071ebf0(X86 *RECOMP_CTX c) {
    {   /* 0071ebf0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0071ebf1 MOV EBP,ESP */
    {   /* 0071ebf3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071ebf6 SUB ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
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
    {   /* 0071ebf9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0071ebfa MOV ESI,ECX */
    {   /* 0071ebfc CMP dword ptr [ESI + 0x3ac],0x2 */
        uint32_t ad_ = (c->r[6] + 0x3acu);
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
    if (!c->eflags_zf) { c->eip = 0x71ec03u; recomp_jump(c, 0x71ed9au); return; }  /* 0071ec03 JNE 0x71ed9a */
    c->eip = 0x71ec03u; recomp_jump(c, 0x71ec09u); return;
}
__attribute__((noinline)) void fn_0071ec09(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x374u));  /* 0071ec09 MOV EAX,dword ptr [ESI + 0x374] */
    {   /* 0071ec0f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071ec10 PUSH 0xb49848 */
        uint32_t v_ = 0xb49848u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071ec15 CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ec1au);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x71ec15u; recomp_jump(c, 0x71ec1au); return;
}
__attribute__((noinline)) void fn_0071ec1a(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[0];  /* 0071ec1a MOV EDX,EAX */
    {   /* 0071ec1c ADD ESP,0x8 */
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
    {   /* 0071ec1f TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71ec21u; recomp_jump(c, 0x71ed31u); return; }  /* 0071ec21 JE 0x71ed31 */
    c->eip = 0x71ec21u; recomp_jump(c, 0x71ec27u); return;
}
__attribute__((noinline)) void fn_0071ec27(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1f4u));  /* 0071ec27 MOV EAX,dword ptr [ESI + 0x1f4] */
    c->r[0] = shr32_f(c, c->r[0], 0x14u);  /* 0071ec2d SHR EAX,0x14 */
    {   /* 0071ec30 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71ec32u; recomp_jump(c, 0x71ec3cu); return; }  /* 0071ec32 JE 0x71ec3c */
    c->eip = 0x71ec32u; recomp_jump(c, 0x71ec34u); return;
}
__attribute__((noinline)) void fn_0071ec34(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9ec940u));  /* 0071ec34 FLD float ptr [0x9ec940] */
    c->eip = 0x71ec3au; recomp_jump(c, 0x71ec3fu); return;  /* 0071ec3a JMP 0x71ec3f */
}
__attribute__((noinline)) void fn_0071ec3c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[5] + 0x8u)));  /* 0071ec3c FLD float ptr [EBP + 0x8] */
    c->eip = 0x71ec3cu; recomp_jump(c, 0x71ec3fu); return;
}
__attribute__((noinline)) void fn_0071ec3f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 0071ec3f MOV ECX,dword ptr [EDX + 0x8] */
    {   /* 0071ec42 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71ec44u; recomp_jump(c, 0x71ec4bu); return; }  /* 0071ec44 JE 0x71ec4b */
    c->eip = 0x71ec44u; recomp_jump(c, 0x71ec46u); return;
}
__attribute__((noinline)) void fn_0071ec46(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 0071ec46 FLD float ptr [ECX + 0xc] */
    c->eip = 0x71ec49u; recomp_jump(c, 0x71ec51u); return;  /* 0071ec49 JMP 0x71ec51 */
}
__attribute__((noinline)) void fn_0071ec4b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad12c4u));  /* 0071ec4b FLD float ptr [0xad12c4] */
    c->eip = 0x71ec4bu; recomp_jump(c, 0x71ec51u); return;
}
__attribute__((noinline)) void fn_0071ec51(X86 *RECOMP_CTX c) {
    {   /* 0071ec51 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071ec55 FMUL float ptr [0xa01ef8] */
        double v_ = (double)rdf32(0xa01ef8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0071ec5b FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0071ec5f FLD float ptr [ESP + 0xc] */
    {   /* 0071ec63 FCOMP float ptr [ESI + 0x3a8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x3a8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071ec69 FNSTSW AX */
    {   /* 0071ec6b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71ec6eu; recomp_jump(c, 0x71ec91u); return; }  /* 0071ec6e JNE 0x71ec91 */
    c->eip = 0x71ec6eu; recomp_jump(c, 0x71ec70u); return;
}
__attribute__((noinline)) void fn_0071ec70(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0071ec70 FLD float ptr [ESP + 0xc] */
    {   /* 0071ec74 FSUB float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x3a8u)));  /* 0071ec78 FCOM float ptr [ESI + 0x3a8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071ec7e FNSTSW AX */
    {   /* 0071ec80 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x71ec83u; recomp_jump(c, 0x71eca6u); return; }  /* 0071ec83 JNP 0x71eca6 */
    c->eip = 0x71ec83u; recomp_jump(c, 0x71ec85u); return;
}
__attribute__((noinline)) void fn_0071ec85(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0071ec85 FLD float ptr [ESP + 0x8] */
    fset(c, 0, -(ST(c, 0)));  /* 0071ec89 FCHS */
    {   /* 0071ec8b FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x71ec8fu; recomp_jump(c, 0x71ecbcu); return;  /* 0071ec8f JMP 0x71ecbc */
}
__attribute__((noinline)) void fn_0071ec91(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xcu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x3a8u)));  /* 0071ec99 FCOM float ptr [ESI + 0x3a8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071ec9f FNSTSW AX */
    {   /* 0071eca1 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71eca4u; recomp_jump(c, 0x71ecbcu); return; }  /* 0071eca4 JNE 0x71ecbc */
    c->eip = 0x71eca4u; recomp_jump(c, 0x71eca6u); return;
}
__attribute__((noinline)) void fn_0071eca6(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0071eca6 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[6] + 0x3a8u)));  /* 0071eca8 FLD float ptr [ESI + 0x3a8] */
    {   /* 0071ecae FSUB float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0071ecb2 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[6] + 0x3a8u)));  /* 0071ecb6 FLD float ptr [ESI + 0x3a8] */
    c->eip = 0x71ecb6u; recomp_jump(c, 0x71ecbcu); return;
}
__attribute__((noinline)) void fn_0071ecbc(X86 *RECOMP_CTX c) {
    {   /* 0071ecbc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[1] + 0x10u);  /* 0071ecbe LEA EAX,dword ptr [ECX + 0x10] */
    if (!c->eflags_zf) { c->eip = 0x71ecc1u; recomp_jump(c, 0x71ecc8u); return; }  /* 0071ecc1 JNE 0x71ecc8 */
    c->eip = 0x71ecc1u; recomp_jump(c, 0x71ecc3u); return;
}
__attribute__((noinline)) void fn_0071ecc3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb48740u;  /* 0071ecc3 MOV EAX,0xb48740 */
    c->eip = 0x71ecc3u; recomp_jump(c, 0x71ecc8u); return;
}
__attribute__((noinline)) void fn_0071ecc8(X86 *RECOMP_CTX c) {
    {   /* 0071ecc8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071ecca MOVAPS XMM0,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071eccd MOVAPS xmmword ptr [ESP + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x10u) + 0u, s0_);
        wr32((c->r[4] + 0x10u) + 4u, s1_);
        wr32((c->r[4] + 0x10u) + 8u, s2_);
        wr32((c->r[4] + 0x10u) + 12u, s3_);
    }
    c->r[0] = (c->r[1] + 0x20u);  /* 0071ecd2 LEA EAX,dword ptr [ECX + 0x20] */
    if (!c->eflags_zf) { c->eip = 0x71ecd5u; recomp_jump(c, 0x71ecdcu); return; }  /* 0071ecd5 JNE 0x71ecdc */
    c->eip = 0x71ecd5u; recomp_jump(c, 0x71ecd7u); return;
}
__attribute__((noinline)) void fn_0071ecd7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb48740u;  /* 0071ecd7 MOV EAX,0xb48740 */
    c->eip = 0x71ecd7u; recomp_jump(c, 0x71ecdcu); return;
}
__attribute__((noinline)) void fn_0071ecdc(X86 *RECOMP_CTX c) {
    {   /* 0071ecdc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0071ecde FLD float ptr [ESP + 0x18] */
    {   /* 0071ece2 FSUB float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0071ece6 MOVAPS XMM0,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071ece9 MOVAPS xmmword ptr [ESP + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    {   /* 0071ecee FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0071ecfa FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x71ecfeu; recomp_jump(c, 0x71ed0fu); return; }  /* 0071ecfe JE 0x71ed0f */
    c->eip = 0x71ecfeu; recomp_jump(c, 0x71ed00u); return;
}
__attribute__((noinline)) void fn_0071ed00(X86 *RECOMP_CTX c) {
    {   /* 0071ed00 MOVAPS XMM0,xmmword ptr [ESP + 0x10] */
        uint32_t s0_ = rd32((c->r[4] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0071ed05 MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 0071ed08 MOVAPS xmmword ptr [ECX + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[1] + 0x10u) + 0u, s0_);
        wr32((c->r[1] + 0x10u) + 4u, s1_);
        wr32((c->r[1] + 0x10u) + 8u, s2_);
        wr32((c->r[1] + 0x10u) + 12u, s3_);
    }
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 0071ed0c MOV dword ptr [ECX + 0x1c],EAX */
    c->eip = 0x71ed0cu; recomp_jump(c, 0x71ed0fu); return;
}
__attribute__((noinline)) void fn_0071ed0f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0071ed0f MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 0071ed12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71ed14u; recomp_jump(c, 0x71ed25u); return; }  /* 0071ed14 JE 0x71ed25 */
    c->eip = 0x71ed14u; recomp_jump(c, 0x71ed16u); return;
}
__attribute__((noinline)) void fn_0071ed16(X86 *RECOMP_CTX c) {
    {   /* 0071ed16 MOVAPS XMM0,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0071ed1b MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 0071ed1e MOVAPS xmmword ptr [EAX + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x20u) + 0u, s0_);
        wr32((c->r[0] + 0x20u) + 4u, s1_);
        wr32((c->r[0] + 0x20u) + 8u, s2_);
        wr32((c->r[0] + 0x20u) + 12u, s3_);
    }
    wr32((c->r[0] + 0x2cu), (uint32_t)(c->r[1]));  /* 0071ed22 MOV dword ptr [EAX + 0x2c],ECX */
    c->eip = 0x71ed22u; recomp_jump(c, 0x71ed25u); return;
}
__attribute__((noinline)) void fn_0071ed25(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0071ed25 MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 0071ed28 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71ed2au; recomp_jump(c, 0x71ed37u); return; }  /* 0071ed2a JE 0x71ed37 */
    c->eip = 0x71ed2au; recomp_jump(c, 0x71ed2cu); return;
}
__attribute__((noinline)) void fn_0071ed2c(X86 *RECOMP_CTX c) {
    wrf32((c->r[0] + 0xcu), fto_float(c, ST(c, 0)));  /* 0071ed2c FST float ptr [EAX + 0xc] */
    c->eip = 0x71ed2fu; recomp_jump(c, 0x71ed37u); return;  /* 0071ed2f JMP 0x71ed37 */
}
__attribute__((noinline)) void fn_0071ed31(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x3a8u)));  /* 0071ed31 FLD float ptr [ESI + 0x3a8] */
    c->eip = 0x71ed31u; recomp_jump(c, 0x71ed37u); return;
}
__attribute__((noinline)) void fn_0071ed37(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x3a8u)));  /* 0071ed37 FLD float ptr [ESI + 0x3a8] */
    fpush_st(c, 1);  /* 0071ed3d FLD ST1 */
    {   /* 0071ed3f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071ed41 FNSTSW AX */
    {   /* 0071ed43 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71ed46u; recomp_jump(c, 0x71ed98u); return; }  /* 0071ed46 JP 0x71ed98 */
    c->eip = 0x71ed46u; recomp_jump(c, 0x71ed48u); return;
}
__attribute__((noinline)) void fn_0071ed48(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x3a0u)));  /* 0071ed48 FLD float ptr [ESI + 0x3a0] */
    fxch(c, 1);  /* 0071ed4e FXCH ST0,ST1 */
    {   /* 0071ed50 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071ed52 FNSTSW AX */
    {   /* 0071ed54 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71ed57u; recomp_jump(c, 0x71ed87u); return; }  /* 0071ed57 JP 0x71ed87 */
    c->eip = 0x71ed57u; recomp_jump(c, 0x71ed59u); return;
}
__attribute__((noinline)) void fn_0071ed59(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x370u));  /* 0071ed59 MOV EAX,dword ptr [ESI + 0x370] */
    {   /* 0071ed5f CMP EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x71ed62u; recomp_jump(c, 0x71ed76u); return; }  /* 0071ed62 JE 0x71ed76 */
    c->eip = 0x71ed62u; recomp_jump(c, 0x71ed64u); return;
}
__attribute__((noinline)) void fn_0071ed64(X86 *RECOMP_CTX c) {
    {   /* 0071ed64 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071ed65 MOV ECX,ESI */
    {   /* 0071ed67 CALL 0x71e8d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ed6cu);
        recomp_call(c, 0x71e8d0u);
    }
    c->eip = 0x71ed67u; recomp_jump(c, 0x71ed6cu); return;
}
__attribute__((noinline)) void fn_0071ed6c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x370u), (uint32_t)(0x2u));  /* 0071ed6c MOV dword ptr [ESI + 0x370],0x2 */
    c->eip = 0x71ed6cu; recomp_jump(c, 0x71ed76u); return;
}
__attribute__((noinline)) void fn_0071ed76(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x3acu), (uint32_t)(0x0u));  /* 0071ed76 MOV dword ptr [ESI + 0x3ac],0x0 */
    {   /* 0071ed80 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 0071ed81 MOV ESP,EBP */
    {   /* 0071ed83 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0071ed84 RET 0x4 */
}
__attribute__((noinline)) void fn_0071ed87(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x3acu), (uint32_t)(0x1u));  /* 0071ed87 MOV dword ptr [ESI + 0x3ac],0x1 */
    {   /* 0071ed91 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 0071ed92 MOV ESP,EBP */
    {   /* 0071ed94 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0071ed95 RET 0x4 */
}
__attribute__((noinline)) void fn_0071ed98(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0071ed98 FSTP ST0 */
    c->eip = 0x71ed98u; recomp_jump(c, 0x71ed9au); return;
}
__attribute__((noinline)) void fn_0071ed9a(X86 *RECOMP_CTX c) {
    {   /* 0071ed9a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 0071ed9b MOV ESP,EBP */
    {   /* 0071ed9d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0071ed9e RET 0x4 */
}
__attribute__((noinline)) void fn_0071edb0(X86 *RECOMP_CTX c) {
    {   /* 0071edb0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0071edb1 MOV EBP,ESP */
    {   /* 0071edb3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071edb6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071edb8 PUSH 0x988c3b */
        uint32_t v_ = 0x988c3bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0071edbd MOV EAX,dword ptr FS:[0x0] */
    {   /* 0071edc3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0071edc4 MOV dword ptr FS:[0x0],ESP */
    {   /* 0071edcb SUB ESP,0x1e8 */
        uint32_t a_ = c->r[4], b_ = 0x1e8u;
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
    {   /* 0071edd1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071edd2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071edd3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0071edd4 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x1f4u));  /* 0071edd6 MOV EAX,dword ptr [EDI + 0x1f4] */
    c->r[0] = shr32_f(c, c->r[0], 0x13u);  /* 0071eddc SHR EAX,0x13 */
    {   /* 0071eddf TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0071ede1 MOV dword ptr [ESP + 0x18],EDI */
    if (c->eflags_zf) { c->eip = 0x71ede5u; recomp_jump(c, 0x71ef26u); return; }  /* 0071ede5 JE 0x71ef26 */
    c->eip = 0x71ede5u; recomp_jump(c, 0x71edebu); return;
}
__attribute__((noinline)) void fn_0071edeb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x364u));  /* 0071edeb MOV EAX,dword ptr [EDI + 0x364] */
    {   /* 0071edf1 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071edf3 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x71edf5u; recomp_jump(c, 0x71ef26u); return; }  /* 0071edf5 JE 0x71ef26 */
    c->eip = 0x71edf5u; recomp_jump(c, 0x71edfbu); return;
}
__attribute__((noinline)) void fn_0071edfb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x70u);  /* 0071edfb LEA ECX,dword ptr [ESP + 0x70] */
    wr32((c->r[4] + 0x50u), (uint32_t)(0xa11edcu));  /* 0071edff MOV dword ptr [ESP + 0x50],0xa11edc */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[1]));  /* 0071ee07 MOV dword ptr [ESP + 0x60],ECX */
    wr32((c->r[4] + 0x68u), (uint32_t)(0x80000008u));  /* 0071ee0b MOV dword ptr [ESP + 0x68],0x80000008 */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[3]));  /* 0071ee13 MOV dword ptr [ESP + 0x64],EBX */
    wr32((c->r[4] + 0x54u), (uint32_t)(0x7f7fffffu));  /* 0071ee17 MOV dword ptr [ESP + 0x54],0x7f7fffff */
    c->r[2] = (c->r[4] + 0x20u);  /* 0071ee1f LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0071ee23 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0071ee24 MOV ECX,EDI */
    wr32((c->r[4] + 0x200u), (uint32_t)(c->r[3]));  /* 0071ee26 MOV dword ptr [ESP + 0x200],EBX */
    wr32((c->r[4] + 0x44u), (uint32_t)(0x34000000u));  /* 0071ee2d MOV dword ptr [ESP + 0x44],0x34000000 */
    wr32((c->r[4] + 0x48u), (uint32_t)(0x34000000u));  /* 0071ee35 MOV dword ptr [ESP + 0x48],0x34000000 */
    {   /* 0071ee3d CALL 0x71b2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ee42u);
        recomp_call(c, 0x71b2f0u);
    }
    c->eip = 0x71ee3du; recomp_jump(c, 0x71ee42u); return;
}
__attribute__((noinline)) void fn_0071ee42(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0071ee42 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0071ee45 MOVAPS XMM1,xmmword ptr [EDI + 0x2e0] */
        uint32_t s0_ = rd32((c->r[7] + 0x2e0u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0x2e0u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0x2e0u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0x2e0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[6] = rd32((c->r[7] + 0x364u));  /* 0071ee4c MOV ESI,dword ptr [EDI + 0x364] */
    {   /* 0071ee52 CMP ESI,EBX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0071ee54 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0071ee58 MOVSS XMM0,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x1cu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 0071ee5e SHUFPS XMM0,XMM0,0x0 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d0_;
        c->xmm[0][1] = d0_;
        c->xmm[0][2] = s0_;
        c->xmm[0][3] = s0_;
    }
    {   /* 0071ee62 MULPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0071ee65 MOVAPS XMM1,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0071ee6a ADDPS XMM1,XMM0 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 0071ee6d MOVAPS xmmword ptr [ESP + 0x30],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    if (c->eflags_zf) { c->eip = 0x71ee72u; recomp_jump(c, 0x71eea1u); return; }  /* 0071ee72 JE 0x71eea1 */
    c->eip = 0x71ee72u; recomp_jump(c, 0x71ee74u); return;
}
__attribute__((noinline)) void fn_0071ee74(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x8u));  /* 0071ee74 MOV EBX,dword ptr [ESI + 0x8] */
    {   /* 0071ee77 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71ee79u; recomp_jump(c, 0x71eea1u); return; }  /* 0071ee79 JE 0x71eea1 */
    c->eip = 0x71ee79u; recomp_jump(c, 0x71ee7bu); return;
}
__attribute__((noinline)) void fn_0071ee7b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0071ee7b MOV ECX,ESI */
    {   /* 0071ee7d CALL 0x76f360 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ee82u);
        recomp_call(c, 0x76f360u);
    }
    c->eip = 0x71ee7du; recomp_jump(c, 0x71ee82u); return;
}
__attribute__((noinline)) void fn_0071ee82(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0071ee82 MOV EDX,dword ptr [EBX] */
    {   /* 0071ee84 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x54u);  /* 0071ee86 LEA EAX,dword ptr [ESP + 0x54] */
    {   /* 0071ee8a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x38u);  /* 0071ee8b LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 0071ee8f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2cu);  /* 0071ee90 LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 0071ee94 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0071ee95 MOV ECX,EBX */
    {   /* 0071ee97 CALL dword ptr [EDX + 0x30] */
        uint32_t t_ = rd32((c->r[2] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x71ee9au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71ee97u; recomp_jump(c, 0x71ee9au); return;
}
__attribute__((noinline)) void fn_0071ee9a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0071ee9a MOV ECX,ESI */
    {   /* 0071ee9c CALL 0x76f360 */
        c->r[4] -= 4; wr32(c->r[4], 0x71eea1u);
        recomp_call(c, 0x76f360u);
    }
    c->eip = 0x71ee9cu; recomp_jump(c, 0x71eea1u); return;
}
__attribute__((noinline)) void fn_0071eea1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x64u));  /* 0071eea1 MOV EDX,dword ptr [ESP + 0x64] */
    {   /* 0071eea5 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((((!c->eflags_zf && c->eflags_sf == c->eflags_of)) ? 1u : 0u) & 0xffu);  /* 0071eea7 SETG AL */
    {   /* 0071eeaa TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71eeacu; recomp_jump(c, 0x71eeefu); return; }  /* 0071eeac JE 0x71eeef */
    c->eip = 0x71eeacu; recomp_jump(c, 0x71eeaeu); return;
}
__attribute__((noinline)) void fn_0071eeae(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x50u);  /* 0071eeae LEA ECX,dword ptr [ESP + 0x50] */
    {   /* 0071eeb2 CALL 0x7571e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71eeb7u);
        recomp_call(c, 0x7571e0u);
    }
    c->eip = 0x71eeb2u; recomp_jump(c, 0x71eeb7u); return;
}
__attribute__((noinline)) void fn_0071eeb7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x64u));  /* 0071eeb7 MOV EAX,dword ptr [ESP + 0x64] */
    {   /* 0071eebb XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071eebd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x71eebfu; recomp_jump(c, 0x71eeefu); return; }  /* 0071eebf JLE 0x71eeef */
    c->eip = 0x71eebfu; recomp_jump(c, 0x71eec1u); return;
}
__attribute__((noinline)) void fn_0071eec1(X86 *RECOMP_CTX c) {
    {   /* 0071eec1 ADD EDI,0x1f0 */
        uint32_t a_ = c->r[7], b_ = 0x1f0u;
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
    {   /* 0071eec7 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 0071eec9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x71eec9u; recomp_jump(c, 0x71eed0u); return;
}
__attribute__((noinline)) void fn_0071eed0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x60u));  /* 0071eed0 MOV EAX,dword ptr [ESP + 0x60] */
    c->r[2] = rd32(c->r[7]);  /* 0071eed4 MOV EDX,dword ptr [EDI] */
    c->r[1] = (c->r[6] + c->r[0]);  /* 0071eed6 LEA ECX,dword ptr [ESI + EAX*0x1] */
    {   /* 0071eed9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0071eeda MOV ECX,EDI */
    {   /* 0071eedc CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x71eedfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71eedcu; recomp_jump(c, 0x71eedfu); return;
}
__attribute__((noinline)) void fn_0071eedf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x64u));  /* 0071eedf MOV EAX,dword ptr [ESP + 0x64] */
    {   /* 0071eee3 INC EBX */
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
    {   /* 0071eee4 ADD ESI,0x30 */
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
    {   /* 0071eee7 CMP EBX,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x71eee9u; recomp_jump(c, 0x71eed0u); return; }  /* 0071eee9 JL 0x71eed0 */
    c->eip = 0x71eee9u; recomp_jump(c, 0x71eeebu); return;
}
__attribute__((noinline)) void fn_0071eeeb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0071eeeb MOV EDI,dword ptr [ESP + 0x18] */
    c->eip = 0x71eeebu; recomp_jump(c, 0x71eeefu); return;
}
__attribute__((noinline)) void fn_0071eeef(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x30u);  /* 0071eeef LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 0071eef3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0071eef4 MOV ECX,EDI */
    {   /* 0071eef6 CALL 0x71b410 */
        c->r[4] -= 4; wr32(c->r[4], 0x71eefbu);
        recomp_call(c, 0x71b410u);
    }
    c->eip = 0x71eef6u; recomp_jump(c, 0x71eefbu); return;
}
__attribute__((noinline)) void fn_0071eefb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x50u);  /* 0071eefb LEA ECX,dword ptr [ESP + 0x50] */
    wr32((c->r[4] + 0x1fcu), (uint32_t)(0xffffffffu));  /* 0071eeff MOV dword ptr [ESP + 0x1fc],0xffffffff */
    {   /* 0071ef0a CALL 0x527170 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ef0fu);
        recomp_call(c, 0x527170u);
    }
    c->eip = 0x71ef0au; recomp_jump(c, 0x71ef0fu); return;
}
__attribute__((noinline)) void fn_0071ef0f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1f4u));  /* 0071ef0f MOV ECX,dword ptr [ESP + 0x1f4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0071ef16 MOV dword ptr FS:[0x0],ECX */
    {   /* 0071ef1d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0071ef1e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0071ef1f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0071ef20 MOV ESP,EBP */
    {   /* 0071ef22 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0071ef23 RET 0x4 */
}
__attribute__((noinline)) void fn_0071ef26(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x20u);  /* 0071ef26 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0071ef2a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0071ef2b MOV ECX,EDI */
    {   /* 0071ef2d CALL 0x71b2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ef32u);
        recomp_call(c, 0x71b2f0u);
    }
    c->eip = 0x71ef2du; recomp_jump(c, 0x71ef32u); return;
}
__attribute__((noinline)) void fn_0071ef32(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0071ef32 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0071ef35 MOVAPS XMM1,xmmword ptr [EDI + 0x2e0] */
        uint32_t s0_ = rd32((c->r[7] + 0x2e0u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0x2e0u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0x2e0u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0x2e0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0071ef3c MOV dword ptr [ESP + 0x18],ECX */
    {   /* 0071ef40 MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 0071ef46 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0071ef49 SHUFPS XMM2,XMM0,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 0071ef4d MOVAPS XMM0,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0071ef52 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0071ef56 MULPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0071ef59 ADDPS XMM0,XMM2 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 0071ef5c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0071ef5d MOV ECX,EDI */
    {   /* 0071ef5f MOVAPS xmmword ptr [ESP + 0x24],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x24u) + 0u, s0_);
        wr32((c->r[4] + 0x24u) + 4u, s1_);
        wr32((c->r[4] + 0x24u) + 8u, s2_);
        wr32((c->r[4] + 0x24u) + 12u, s3_);
    }
    {   /* 0071ef64 CALL 0x71b410 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ef69u);
        recomp_call(c, 0x71b410u);
    }
    c->eip = 0x71ef64u; recomp_jump(c, 0x71ef69u); return;
}
__attribute__((noinline)) void fn_0071ef69(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1f4u));  /* 0071ef69 MOV ECX,dword ptr [ESP + 0x1f4] */
    {   /* 0071ef70 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0071ef71 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0071ef72 MOV dword ptr FS:[0x0],ECX */
    {   /* 0071ef79 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0071ef7a MOV ESP,EBP */
    {   /* 0071ef7c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0071ef7d RET 0x4 */
}
__attribute__((noinline)) void fn_0071ef80(X86 *RECOMP_CTX c) {
    {   /* 0071ef80 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071ef81 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0071ef82 MOV ESI,ECX */
    {   /* 0071ef84 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071ef86 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x71ef87u; recomp_jump(c, 0x71ef97u); return; }  /* 0071ef87 JE 0x71ef97 */
    c->eip = 0x71ef87u; recomp_jump(c, 0x71ef89u); return;
}
__attribute__((noinline)) void fn_0071ef89(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0071ef89 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0071ef8c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71ef8eu; recomp_jump(c, 0x71ef97u); return; }  /* 0071ef8e JE 0x71ef97 */
    c->eip = 0x71ef8eu; recomp_jump(c, 0x71ef90u); return;
}
__attribute__((noinline)) void fn_0071ef90(X86 *RECOMP_CTX c) {
    {   /* 0071ef90 CALL 0x61bbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ef95u);
        recomp_call(c, 0x61bbc0u);
    }
    c->eip = 0x71ef90u; recomp_jump(c, 0x71ef95u); return;
}
__attribute__((noinline)) void fn_0071ef95(X86 *RECOMP_CTX c) {
    c->eip = 0x71ef95u; recomp_jump(c, 0x71ef99u); return;  /* 0071ef95 JMP 0x71ef99 */
}
__attribute__((noinline)) void fn_0071ef97(X86 *RECOMP_CTX c) {
    {   /* 0071ef97 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71ef97u; recomp_jump(c, 0x71ef99u); return;
}
__attribute__((noinline)) void fn_0071ef99(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0071ef99 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0071ef9c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71ef9eu; recomp_jump(c, 0x71efa8u); return; }  /* 0071ef9e JE 0x71efa8 */
    c->eip = 0x71ef9eu; recomp_jump(c, 0x71efa0u); return;
}
__attribute__((noinline)) void fn_0071efa0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x2b0u));  /* 0071efa0 MOV EDI,dword ptr [EAX + 0x2b0] */
    c->eip = 0x71efa6u; recomp_jump(c, 0x71efaau); return;  /* 0071efa6 JMP 0x71efaa */
}
__attribute__((noinline)) void fn_0071efa8(X86 *RECOMP_CTX c) {
    {   /* 0071efa8 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71efa8u; recomp_jump(c, 0x71efaau); return;
}
__attribute__((noinline)) void fn_0071efaa(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0071efaa MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 0071efae CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x71efb0u; recomp_jump(c, 0x71f08eu); return; }  /* 0071efb0 JE 0x71f08e */
    c->eip = 0x71efb0u; recomp_jump(c, 0x71efb6u); return;
}
__attribute__((noinline)) void fn_0071efb6(X86 *RECOMP_CTX c) {
    {   /* 0071efb6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71efb8u; recomp_jump(c, 0x71efedu); return; }  /* 0071efb8 JE 0x71efed */
    c->eip = 0x71efb8u; recomp_jump(c, 0x71efbau); return;
}
__attribute__((noinline)) void fn_0071efba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0071efba MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0071efbc MOV ECX,EDI */
    {   /* 0071efbe CALL dword ptr [EAX + 0x58] */
        uint32_t t_ = rd32((c->r[0] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x71efc1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71efbeu; recomp_jump(c, 0x71efc1u); return;
}
__attribute__((noinline)) void fn_0071efc1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0071efc1 MOV ECX,ESI */
    {   /* 0071efc3 CALL 0x76f640 */
        c->r[4] -= 4; wr32(c->r[4], 0x71efc8u);
        recomp_call(c, 0x76f640u);
    }
    c->eip = 0x71efc3u; recomp_jump(c, 0x71efc8u); return;
}
__attribute__((noinline)) void fn_0071efc8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x364u));  /* 0071efc8 MOV ECX,dword ptr [ESI + 0x364] */
    {   /* 0071efce TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71efd0u; recomp_jump(c, 0x71efd7u); return; }  /* 0071efd0 JE 0x71efd7 */
    c->eip = 0x71efd0u; recomp_jump(c, 0x71efd2u); return;
}
__attribute__((noinline)) void fn_0071efd2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0071efd2 MOV EDX,dword ptr [ECX] */
    {   /* 0071efd4 CALL dword ptr [EDX + 0x60] */
        uint32_t t_ = rd32((c->r[2] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x71efd7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71efd4u; recomp_jump(c, 0x71efd7u); return;
}
__attribute__((noinline)) void fn_0071efd7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x368u));  /* 0071efd7 MOV ECX,dword ptr [ESI + 0x368] */
    {   /* 0071efdd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71efdfu; recomp_jump(c, 0x71efe6u); return; }  /* 0071efdf JE 0x71efe6 */
    c->eip = 0x71efdfu; recomp_jump(c, 0x71efe1u); return;
}
__attribute__((noinline)) void fn_0071efe1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0071efe1 MOV EAX,dword ptr [ECX] */
    {   /* 0071efe3 CALL dword ptr [EAX + 0x60] */
        uint32_t t_ = rd32((c->r[0] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x71efe6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71efe3u; recomp_jump(c, 0x71efe6u); return;
}
__attribute__((noinline)) void fn_0071efe6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0071efe6 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0071efe8 MOV ECX,EDI */
    {   /* 0071efea CALL dword ptr [EDX + 0x58] */
        uint32_t t_ = rd32((c->r[2] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x71efedu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71efeau; recomp_jump(c, 0x71efedu); return;
}
__attribute__((noinline)) void fn_0071efed(X86 *RECOMP_CTX c) {
    {   /* 0071efed TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71efefu; recomp_jump(c, 0x71f004u); return; }  /* 0071efef JE 0x71f004 */
    c->eip = 0x71efefu; recomp_jump(c, 0x71eff1u); return;
}
__attribute__((noinline)) void fn_0071eff1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0071eff1 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0071eff4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71eff6u; recomp_jump(c, 0x71f004u); return; }  /* 0071eff6 JE 0x71f004 */
    c->eip = 0x71eff6u; recomp_jump(c, 0x71eff8u); return;
}
__attribute__((noinline)) void fn_0071eff8(X86 *RECOMP_CTX c) {
    {   /* 0071eff8 CALL 0x7537d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71effdu);
        recomp_call(c, 0x7537d0u);
    }
    c->eip = 0x71eff8u; recomp_jump(c, 0x71effdu); return;
}
__attribute__((noinline)) void fn_0071effd(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0071effd MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x71effdu; recomp_jump(c, 0x71f004u); return;
}
__attribute__((noinline)) void fn_0071f004(X86 *RECOMP_CTX c) {
    {   /* 0071f004 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71f006u; recomp_jump(c, 0x71f08eu); return; }  /* 0071f006 JE 0x71f08e */
    c->eip = 0x71f006u; recomp_jump(c, 0x71f00cu); return;
}
__attribute__((noinline)) void fn_0071f00c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x364u));  /* 0071f00c MOV EAX,dword ptr [ESI + 0x364] */
    {   /* 0071f012 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71f014u; recomp_jump(c, 0x71f07eu); return; }  /* 0071f014 JE 0x71f07e */
    c->eip = 0x71f014u; recomp_jump(c, 0x71f016u); return;
}
__attribute__((noinline)) void fn_0071f016(X86 *RECOMP_CTX c) {
    {   /* 0071f016 TEST byte ptr [ESI + 0x1f4],0x1 */
        uint32_t r_ = (rd8((c->r[6] + 0x1f4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71f01du; recomp_jump(c, 0x71f04du); return; }  /* 0071f01d JNE 0x71f04d */
    c->eip = 0x71f01du; recomp_jump(c, 0x71f01fu); return;
}
__attribute__((noinline)) void fn_0071f01f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1f4u));  /* 0071f01f MOV EAX,dword ptr [ESI + 0x1f4] */
    c->r[0] = shr32_f(c, c->r[0], 0x14u);  /* 0071f025 SHR EAX,0x14 */
    {   /* 0071f028 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71f02au; recomp_jump(c, 0x71f04du); return; }  /* 0071f02a JNE 0x71f04d */
    c->eip = 0x71f02au; recomp_jump(c, 0x71f02cu); return;
}
__attribute__((noinline)) void fn_0071f02c(X86 *RECOMP_CTX c) {
    {   /* 0071f02c PUSH 0x3abb4579 */
        uint32_t v_ = 0x3abb4579u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071f031 MOV ECX,ESI */
    {   /* 0071f033 CALL 0x71eb50 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f038u);
        recomp_call(c, 0x71eb50u);
    }
    c->eip = 0x71f033u; recomp_jump(c, 0x71f038u); return;
}
__attribute__((noinline)) void fn_0071f038(X86 *RECOMP_CTX c) {
    {   /* 0071f038 PUSH 0x3abb4579 */
        uint32_t v_ = 0x3abb4579u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071f03d MOV ECX,ESI */
    {   /* 0071f03f CALL 0x71b1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f044u);
        recomp_call(c, 0x71b1b0u);
    }
    c->eip = 0x71f03fu; recomp_jump(c, 0x71f044u); return;
}
__attribute__((noinline)) void fn_0071f044(X86 *RECOMP_CTX c) {
    {   /* 0071f044 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071f046 MOV ECX,ESI */
    {   /* 0071f048 CALL 0x71eb50 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f04du);
        recomp_call(c, 0x71eb50u);
    }
    c->eip = 0x71f048u; recomp_jump(c, 0x71f04du); return;
}
__attribute__((noinline)) void fn_0071f04d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x364u));  /* 0071f04d MOV ECX,dword ptr [ESI + 0x364] */
    c->r[2] = rd32(c->r[1]);  /* 0071f053 MOV EDX,dword ptr [ECX] */
    {   /* 0071f055 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f056 CALL dword ptr [EDX + 0x5c] */
        uint32_t t_ = rd32((c->r[2] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x71f059u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71f056u; recomp_jump(c, 0x71f059u); return;
}
__attribute__((noinline)) void fn_0071f059(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x364u));  /* 0071f059 MOV EDI,dword ptr [ESI + 0x364] */
    {   /* 0071f05f PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f061 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f063 PUSH 0x96 */
        uint32_t v_ = 0x96u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f068 PUSH 0x96 */
        uint32_t v_ = 0x96u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f06d CALL 0x756f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f072u);
        recomp_call(c, 0x756f70u);
    }
    c->eip = 0x71f06du; recomp_jump(c, 0x71f072u); return;
}
__attribute__((noinline)) void fn_0071f072(X86 *RECOMP_CTX c) {
    {   /* 0071f072 ADD ESP,0x10 */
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
    {   /* 0071f075 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f076 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0071f077 MOV ECX,EBX */
    {   /* 0071f079 CALL 0x6f6970 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f07eu);
        recomp_call(c, 0x6f6970u);
    }
    c->eip = 0x71f079u; recomp_jump(c, 0x71f07eu); return;
}
__attribute__((noinline)) void fn_0071f07e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x368u));  /* 0071f07e MOV ECX,dword ptr [ESI + 0x368] */
    {   /* 0071f084 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71f086u; recomp_jump(c, 0x71f08eu); return; }  /* 0071f086 JE 0x71f08e */
    c->eip = 0x71f086u; recomp_jump(c, 0x71f088u); return;
}
__attribute__((noinline)) void fn_0071f088(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0071f088 MOV EAX,dword ptr [ECX] */
    {   /* 0071f08a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f08b CALL dword ptr [EAX + 0x5c] */
        uint32_t t_ = rd32((c->r[0] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x71f08eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71f08bu; recomp_jump(c, 0x71f08eu); return;
}
__attribute__((noinline)) void fn_0071f08e(X86 *RECOMP_CTX c) {
    {   /* 0071f08e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0071f08f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0071f090 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0071f091 RET 0x4 */
}
__attribute__((noinline)) void fn_0071f0a0(X86 *RECOMP_CTX c) {
    {   /* 0071f0a0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0071f0a1 MOV EBP,ESP */
    {   /* 0071f0a3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071f0a6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f0a8 PUSH 0x988ca5 */
        uint32_t v_ = 0x988ca5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0071f0ad MOV EAX,dword ptr FS:[0x0] */
    {   /* 0071f0b3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0071f0b4 MOV dword ptr FS:[0x0],ESP */
    {   /* 0071f0bb SUB ESP,0xd8 */
        uint32_t a_ = c->r[4], b_ = 0xd8u;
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
    {   /* 0071f0c1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f0c2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f0c3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0071f0c4 MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 0071f0c7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 0071f0c9 MOV EBX,ECX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 0071f0cb MOV dword ptr [ESP + 0x28],EBX */
    wr32((c->r[3] + 0x370u), (uint32_t)(0x2u));  /* 0071f0cf MOV dword ptr [EBX + 0x370],0x2 */
    if (c->eflags_zf) { c->eip = 0x71f0d9u; recomp_jump(c, 0x71fc1du); return; }  /* 0071f0d9 JE 0x71fc1d */
    c->eip = 0x71f0d9u; recomp_jump(c, 0x71f0dfu); return;
}
__attribute__((noinline)) void fn_0071f0df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8cu));  /* 0071f0df MOV EAX,dword ptr [EDI + 0x8c] */
    {   /* 0071f0e5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x74u), (uint32_t)(0x0u));  /* 0071f0e7 MOV dword ptr [ESP + 0x74],0x0 */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0071f0ef MOV dword ptr [ESP + 0x40],0x0 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 0071f0f7 MOV dword ptr [ESP + 0x2c],0x0 */
    wr32((c->r[4] + 0x80u), (uint32_t)(0x0u));  /* 0071f0ff MOV dword ptr [ESP + 0x80],0x0 */
    if (c->eflags_zf) { c->eip = 0x71f10au; recomp_jump(c, 0x71f156u); return; }  /* 0071f10a JE 0x71f156 */
    c->eip = 0x71f10au; recomp_jump(c, 0x71f10cu); return;
}
__attribute__((noinline)) void fn_0071f10c(X86 *RECOMP_CTX c) {
    {   /* 0071f10c XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071f10e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + c->r[7] * 4u + 0x374u);  /* 0071f10f LEA ECX,dword ptr [EBX + EDI*0x4 + 0x374] */
    {   /* 0071f116 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f11bu);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x71f116u; recomp_jump(c, 0x71f11bu); return;
}
__attribute__((noinline)) void fn_0071f11b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0071f11b MOV ECX,EBX */
    {   /* 0071f11d CALL 0x71aad0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f122u);
        recomp_call(c, 0x71aad0u);
    }
    c->eip = 0x71f11du; recomp_jump(c, 0x71f122u); return;
}
__attribute__((noinline)) void fn_0071f122(X86 *RECOMP_CTX c) {
    {   /* 0071f122 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71f124u; recomp_jump(c, 0x71f132u); return; }  /* 0071f124 JE 0x71f132 */
    c->eip = 0x71f124u; recomp_jump(c, 0x71f126u); return;
}
__attribute__((noinline)) void fn_0071f126(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0071f126 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0071f129 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71f12bu; recomp_jump(c, 0x71f132u); return; }  /* 0071f12b JE 0x71f132 */
    c->eip = 0x71f12bu; recomp_jump(c, 0x71f12du); return;
}
__attribute__((noinline)) void fn_0071f12d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 0071f12d FLD float ptr [EAX + 0xc] */
    c->eip = 0x71f130u; recomp_jump(c, 0x71f138u); return;  /* 0071f130 JMP 0x71f138 */
}
__attribute__((noinline)) void fn_0071f132(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad12c4u));  /* 0071f132 FLD float ptr [0xad12c4] */
    c->eip = 0x71f132u; recomp_jump(c, 0x71f138u); return;
}
__attribute__((noinline)) void fn_0071f138(X86 *RECOMP_CTX c) {
    {   /* 0071f138 FMUL float ptr [0x9f2e90] */
        double v_ = (double)rdf32(0x9f2e90u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[6] = rd32((c->r[4] + 0x28u));  /* 0071f13e MOV ESI,dword ptr [ESP + 0x28] */
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0071f142 MOV EBX,dword ptr [EBP + 0x8] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(0x0u));  /* 0071f145 MOV dword ptr [ESP + 0x7c],0x0 */
    {   /* 0071f14d FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x71f151u; recomp_jump(c, 0x71fa5eu); return;  /* 0071f151 JMP 0x71fa5e */
}
__attribute__((noinline)) void fn_0071f156(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x70u));  /* 0071f156 MOV EAX,dword ptr [EDI + 0x70] */
    {   /* 0071f159 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71f15bu; recomp_jump(c, 0x71f220u); return; }  /* 0071f15b JE 0x71f220 */
    c->eip = 0x71f15bu; recomp_jump(c, 0x71f161u); return;
}
__attribute__((noinline)) void fn_0071f161(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x85u))) & 0xffu);  /* 0071f161 MOV CL,byte ptr [EDI + 0x85] */
    {   /* 0071f167 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71f169u; recomp_jump(c, 0x71f220u); return; }  /* 0071f169 JNE 0x71f220 */
    c->eip = 0x71f169u; recomp_jump(c, 0x71f16fu); return;
}
__attribute__((noinline)) void fn_0071f16f(X86 *RECOMP_CTX c) {
    {   /* 0071f16f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f170 CALL 0x751df0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f175u);
        recomp_call(c, 0x751df0u);
    }
    c->eip = 0x71f170u; recomp_jump(c, 0x71f175u); return;
}
__attribute__((noinline)) void fn_0071f175(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0071f175 MOV ESI,EAX */
    {   /* 0071f177 ADD ESP,0x4 */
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
    {   /* 0071f17a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71f17cu; recomp_jump(c, 0x71f1dfu); return; }  /* 0071f17c JE 0x71f1df */
    c->eip = 0x71f17cu; recomp_jump(c, 0x71f17eu); return;
}
__attribute__((noinline)) void fn_0071f17e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0071f17e MOV EDI,dword ptr [EBP + 0x8] */
    c->r[0] = rd32((c->r[7] + 0x98u));  /* 0071f181 MOV EAX,dword ptr [EDI + 0x98] */
    {   /* 0071f187 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x64u);  /* 0071f188 LEA ECX,dword ptr [ESP + 0x64] */
    {   /* 0071f18c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x18u);  /* 0071f18d LEA ECX,dword ptr [ESI + 0x18] */
    {   /* 0071f190 CALL 0x469c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f195u);
        recomp_call(c, 0x469c50u);
    }
    c->eip = 0x71f190u; recomp_jump(c, 0x71f195u); return;
}
__attribute__((noinline)) void fn_0071f195(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0071f195 MOV EDX,dword ptr [EAX] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0071f197 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0071f19a MOV dword ptr [ESP + 0x1c],EDX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0071f19e MOV EDX,dword ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[7] + 0x98u));  /* 0071f1a1 MOV EAX,dword ptr [EDI + 0x98] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0071f1a7 MOV dword ptr [ESP + 0x20],ECX */
    {   /* 0071f1ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x64u);  /* 0071f1ac LEA ECX,dword ptr [ESP + 0x64] */
    {   /* 0071f1b0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0xcu);  /* 0071f1b1 LEA ECX,dword ptr [ESI + 0xc] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 0071f1b4 MOV dword ptr [ESP + 0x2c],EDX */
    {   /* 0071f1b8 CALL 0x469c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f1bdu);
        recomp_call(c, 0x469c50u);
    }
    c->eip = 0x71f1b8u; recomp_jump(c, 0x71f1bdu); return;
}
__attribute__((noinline)) void fn_0071f1bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0071f1bd MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0071f1bf MOV EDX,dword ptr [EAX + 0x4] */
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 0071f1c2 MOV ESI,dword ptr [EAX + 0x8] */
    c->r[0] = rd32(0xb482d8u);  /* 0071f1c5 MOV EAX,dword ptr [0xb482d8] */
    c->r[7] = rd32(0xb482d0u);  /* 0071f1ca MOV EDI,dword ptr [0xb482d0] */
    c->r[3] = rd32(0xb482d4u);  /* 0071f1d0 MOV EBX,dword ptr [0xb482d4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0071f1d6 MOV dword ptr [ESP + 0x18],EAX */
    c->eip = 0x71f1dau; recomp_jump(c, 0x71f274u); return;  /* 0071f1da JMP 0x71f274 */
}
__attribute__((noinline)) void fn_0071f1df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x70u));  /* 0071f1df MOV EAX,dword ptr [EDI + 0x70] */
    fpush(c, (double)rdf32((c->r[7] + 0x98u)));  /* 0071f1e2 FLD float ptr [EDI + 0x98] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[3] + 0x1f4u))) & 0xffu);  /* 0071f1e8 MOV CL,byte ptr [EBX + 0x1f4] */
    {   /* 0071f1ee FMUL float ptr [0xa0f95c] */
        double v_ = (double)rdf32(0xa0f95cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0071f1f4 ADD EAX,0x108 */
        uint32_t a_ = c->r[0], b_ = 0x108u;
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
    {   /* 0071f1f9 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71f1fcu; recomp_jump(c, 0x71f20fu); return; }  /* 0071f1fc JE 0x71f20f */
    c->eip = 0x71f1fcu; recomp_jump(c, 0x71f1feu); return;
}
__attribute__((noinline)) void fn_0071f1fe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0071f1fe MOV ECX,dword ptr [EAX + 0xc] */
    wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));  /* 0071f201 FST float ptr [ESP + 0x24] */
    {   /* 0071f205 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0071f209 MOV dword ptr [ESP + 0x20],ECX */
    c->eip = 0x71f20du; recomp_jump(c, 0x71f25au); return;  /* 0071f20d JMP 0x71f25a */
}
__attribute__((noinline)) void fn_0071f20f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 0071f20f MOV EDX,dword ptr [EAX + 0xc] */
    wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));  /* 0071f212 FST float ptr [ESP + 0x20] */
    {   /* 0071f216 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 0071f21a MOV dword ptr [ESP + 0x24],EDX */
    c->eip = 0x71f21eu; recomp_jump(c, 0x71f25au); return;  /* 0071f21e JMP 0x71f25a */
}
__attribute__((noinline)) void fn_0071f220(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x85u))) & 0xffu);  /* 0071f220 MOV AL,byte ptr [EDI + 0x85] */
    {   /* 0071f226 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71f228u; recomp_jump(c, 0x71f232u); return; }  /* 0071f228 JE 0x71f232 */
    c->eip = 0x71f228u; recomp_jump(c, 0x71f22au); return;
}
__attribute__((noinline)) void fn_0071f22a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0071f22a FLD float ptr [0x9eb4e0] */
    c->eip = 0x71f230u; recomp_jump(c, 0x71f238u); return;  /* 0071f230 JMP 0x71f238 */
}
__attribute__((noinline)) void fn_0071f232(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x98u)));  /* 0071f232 FLD float ptr [EDI + 0x98] */
    c->eip = 0x71f232u; recomp_jump(c, 0x71f238u); return;
}
__attribute__((noinline)) void fn_0071f238(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa23ab8u));  /* 0071f238 FLD float ptr [0xa23ab8] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0071f23e FMUL ST1 */
    {   /* 0071f240 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa3d1d0u));  /* 0071f244 FLD float ptr [0xa3d1d0] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0071f24a FMUL ST1 */
    {   /* 0071f24c FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071f250 FMUL float ptr [0x9f2a2c] */
        double v_ = (double)rdf32(0x9f2a2cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0071f256 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x71f256u; recomp_jump(c, 0x71f25au); return;
}
__attribute__((noinline)) void fn_0071f25a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb482d0u);  /* 0071f25a MOV ECX,dword ptr [0xb482d0] */
    c->r[2] = rd32(0xb482d4u);  /* 0071f260 MOV EDX,dword ptr [0xb482d4] */
    c->r[6] = rd32(0xb482d8u);  /* 0071f266 MOV ESI,dword ptr [0xb482d8] */
    c->r[7] = c->r[1];  /* 0071f26c MOV EDI,ECX */
    c->r[3] = c->r[2];  /* 0071f26e MOV EBX,EDX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0071f270 MOV dword ptr [ESP + 0x18],ESI */
    c->eip = 0x71f270u; recomp_jump(c, 0x71f274u); return;
}
__attribute__((noinline)) void fn_0071f274(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0071f274 FLD float ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x88u), (uint32_t)(c->r[1]));  /* 0071f278 MOV dword ptr [ESP + 0x88],ECX */
    {   /* 0071f27f FCOMP float ptr [ESP + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x24u)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x8cu), (uint32_t)(c->r[2]));  /* 0071f283 MOV dword ptr [ESP + 0x8c],EDX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0071f28a MOV dword ptr [ESP + 0x10],EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0071f28e MOV dword ptr [ESP + 0x14],EBX */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071f292 FNSTSW AX */
    {   /* 0071f294 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71f297u; recomp_jump(c, 0x71f2a8u); return; }  /* 0071f297 JE 0x71f2a8 */
    c->eip = 0x71f297u; recomp_jump(c, 0x71f299u); return;
}
__attribute__((noinline)) void fn_0071f299(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0071f299 FLD float ptr [ESP + 0x20] */
    {   /* 0071f29d FCOMP float ptr [ESP + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071f2a1 FNSTSW AX */
    {   /* 0071f2a3 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71f2a6u; recomp_jump(c, 0x71f2b5u); return; }  /* 0071f2a6 JNE 0x71f2b5 */
    c->eip = 0x71f2a6u; recomp_jump(c, 0x71f2a8u); return;
}
__attribute__((noinline)) void fn_0071f2a8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0071f2a8 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0071f2ac OR dword ptr [EAX + 0x1f4],0x1 */
        uint32_t ad_ = (c->r[0] + 0x1f4u);
        uint32_t r_ = (rd32(ad_) | 0x1u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71f2b3u; recomp_jump(c, 0x71f2b9u); return;  /* 0071f2b3 JMP 0x71f2b9 */
}
__attribute__((noinline)) void fn_0071f2b5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0071f2b5 MOV EAX,dword ptr [ESP + 0x28] */
    c->eip = 0x71f2b5u; recomp_jump(c, 0x71f2b9u); return;
}
__attribute__((noinline)) void fn_0071f2b9(X86 *RECOMP_CTX c) {
    {   /* 0071f2b9 TEST byte ptr [EAX + 0x1f4],0x1 */
        uint32_t r_ = (rd8((c->r[0] + 0x1f4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71f2c0u; recomp_jump(c, 0x71f80fu); return; }  /* 0071f2c0 JE 0x71f80f */
    c->eip = 0x71f2c0u; recomp_jump(c, 0x71f2c6u); return;
}
__attribute__((noinline)) void fn_0071f2c6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0071f2c6 FLD float ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0071f2ca MOV dword ptr [ESP + 0x18],ESI */
    {   /* 0071f2ce FCOMP float ptr [ESP + 0x20] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x20u)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0071f2d2 MOV dword ptr [ESP + 0x10],ECX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0071f2d6 MOV dword ptr [ESP + 0x14],EDX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0071f2da MOV dword ptr [ESP + 0x18],0x0 */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071f2e2 FNSTSW AX */
    {   /* 0071f2e4 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71f2e7u; recomp_jump(c, 0x71f350u); return; }  /* 0071f2e7 JNE 0x71f350 */
    c->eip = 0x71f2e7u; recomp_jump(c, 0x71f2e9u); return;
}
__attribute__((noinline)) void fn_0071f2e9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0071f2e9 FLD float ptr [ESP + 0x1c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0071f2ed FADD ST0,ST0 */
    {   /* 0071f2ef FSTP float ptr [ESP + 0x7c] */
        wrf32((c->r[4] + 0x7cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0071f2f3 FLD float ptr [ESP + 0x20] */
    {   /* 0071f2f7 FCOMP float ptr [ESP + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071f2fb FNSTSW AX */
    {   /* 0071f2fd TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71f300u; recomp_jump(c, 0x71f310u); return; }  /* 0071f300 JP 0x71f310 */
    c->eip = 0x71f300u; recomp_jump(c, 0x71f302u); return;
}
__attribute__((noinline)) void fn_0071f302(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0071f302 MOV EAX,dword ptr [ESP + 0x20] */
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 0071f306 FLD float ptr [ESP + 0x24] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0071f30a MOV dword ptr [ESP + 0xc],EAX */
    c->eip = 0x71f30eu; recomp_jump(c, 0x71f31cu); return;  /* 0071f30e JMP 0x71f31c */
}
__attribute__((noinline)) void fn_0071f310(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0071f310 MOV ECX,dword ptr [ESP + 0x24] */
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0071f314 FLD float ptr [ESP + 0x20] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0071f318 MOV dword ptr [ESP + 0xc],ECX */
    c->eip = 0x71f318u; recomp_jump(c, 0x71f31cu); return;
}
__attribute__((noinline)) void fn_0071f31c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0071f31c FLD float ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0071f320 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0071f324 FSUB float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 0071f328 MOV dword ptr [ESP + 0x34],EDX */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 0071f32c MOV dword ptr [ESP + 0x38],ECX */
    {   /* 0071f330 FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0071f334 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0071f338 MOV EAX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0071f33c MOV dword ptr [ESP + 0x30],EAX */
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f0cd8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0071f34a FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x71f34eu; recomp_jump(c, 0x71f3b5u); return;  /* 0071f34e JMP 0x71f3b5 */
}
__attribute__((noinline)) void fn_0071f350(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0071f350 FLD float ptr [ESP + 0x20] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0071f354 FADD ST0,ST0 */
    {   /* 0071f356 FSTP float ptr [ESP + 0x7c] */
        wrf32((c->r[4] + 0x7cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0071f35a FLD float ptr [ESP + 0x1c] */
    {   /* 0071f35e FCOMP float ptr [ESP + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071f362 FNSTSW AX */
    {   /* 0071f364 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71f367u; recomp_jump(c, 0x71f377u); return; }  /* 0071f367 JP 0x71f377 */
    c->eip = 0x71f367u; recomp_jump(c, 0x71f369u); return;
}
__attribute__((noinline)) void fn_0071f369(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0071f369 MOV EDX,dword ptr [ESP + 0x1c] */
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 0071f36d FLD float ptr [ESP + 0x24] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 0071f371 MOV dword ptr [ESP + 0xc],EDX */
    c->eip = 0x71f375u; recomp_jump(c, 0x71f383u); return;  /* 0071f375 JMP 0x71f383 */
}
__attribute__((noinline)) void fn_0071f377(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0071f377 MOV EAX,dword ptr [ESP + 0x24] */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0071f37b FLD float ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0071f37f MOV dword ptr [ESP + 0xc],EAX */
    c->eip = 0x71f37fu; recomp_jump(c, 0x71f383u); return;
}
__attribute__((noinline)) void fn_0071f383(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0071f383 FLD float ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0071f387 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0071f38b FSUB float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 0071f38f MOV dword ptr [ESP + 0x30],ECX */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[2]));  /* 0071f393 MOV dword ptr [ESP + 0x38],EDX */
    {   /* 0071f397 FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0071f39b FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0071f39f MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 0071f3a3 MOV dword ptr [ESP + 0x34],ECX */
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f0cd8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0071f3b1 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x71f3b1u; recomp_jump(c, 0x71f3b5u); return;
}
__attribute__((noinline)) void fn_0071f3b5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0071f3b5 FLD float ptr [ESP + 0xc] */
    c->r[6] = rd32((c->r[4] + 0x28u));  /* 0071f3b9 MOV ESI,dword ptr [ESP + 0x28] */
    fpush_st(c, 1);  /* 0071f3bd FLD ST1 */
    {   /* 0071f3bf FMUL double ptr [0xa12428] */
        double v_ = rdf64(0xa12428u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0071f3c5 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071f3c7 FNSTSW AX */
    {   /* 0071f3c9 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71f3ccu; recomp_jump(c, 0x71f885u); return; }  /* 0071f3cc JNE 0x71f885 */
    c->eip = 0x71f3ccu; recomp_jump(c, 0x71f3d2u); return;
}
__attribute__((noinline)) void fn_0071f3d2(X86 *RECOMP_CTX c) {
    {   /* 0071f3d2 FSUB float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0071f3d6 MOV ECX,dword ptr [EBP + 0x8] */
    wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));  /* 0071f3d9 FST float ptr [ESP + 0x3c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0071f3dd FADD ST0,ST0 */
    {   /* 0071f3df FADD float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));  /* 0071f3e3 FST float ptr [ESP + 0x18] */
    {   /* 0071f3e7 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[1] + 0x4cu)));  /* 0071f3eb FLD float ptr [ECX + 0x4c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0071f3ee FADD ST0,ST0 */
    fpush_st(c, 0);  /* 0071f3f0 FLD ST0 */
    {   /* 0071f3f2 FSTP float ptr [ESI + 0x314] */
        wrf32((c->r[6] + 0x314u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071f3f8 FADD float ptr [ESI + 0x348] */
        double v_ = (double)rdf32((c->r[6] + 0x348u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0071f3fe FSTP float ptr [ESI + 0x348] */
        wrf32((c->r[6] + 0x348u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 0071f404 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[1] + 0x50u)));  /* 0071f40a FLD float ptr [ECX + 0x50] */
    {   /* 0071f40d FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071f40f FNSTSW AX */
    {   /* 0071f411 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71f414u; recomp_jump(c, 0x71f423u); return; }  /* 0071f414 JP 0x71f423 */
    c->eip = 0x71f414u; recomp_jump(c, 0x71f416u); return;
}
__attribute__((noinline)) void fn_0071f416(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0071f420 FSTP float ptr [ECX + 0x50] */
        wrf32((c->r[1] + 0x50u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x71f420u; recomp_jump(c, 0x71f423u); return;
}
__attribute__((noinline)) void fn_0071f423(X86 *RECOMP_CTX c) {
    {   /* 0071f423 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x80000000u;  /* 0071f425 MOV EAX,0x80000000 */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 0071f42a MOV dword ptr [ESP + 0x44],EDI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 0071f42e MOV dword ptr [ESP + 0x48],EDI */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[7]));  /* 0071f432 MOV dword ptr [ESP + 0x4c],EDI */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 0071f436 MOV dword ptr [ESP + 0x50],EAX */
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[7]));  /* 0071f43a MOV dword ptr [ESP + 0x54],EDI */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[7]));  /* 0071f43e MOV dword ptr [ESP + 0x58],EDI */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 0071f442 MOV dword ptr [ESP + 0x5c],EAX */
    {   /* 0071f446 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xf0u), (uint32_t)(c->r[7]));  /* 0071f448 MOV dword ptr [ESP + 0xf0],EDI */
    {   /* 0071f44f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f454u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x71f44fu; recomp_jump(c, 0x71f454u); return;
}
__attribute__((noinline)) void fn_0071f454(X86 *RECOMP_CTX c) {
    {   /* 0071f454 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[0]));  /* 0071f457 MOV dword ptr [ESP + 0x84],EAX */
    {   /* 0071f45e CMP EAX,EDI */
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
    wr8((c->r[4] + 0xecu), (uint8_t)(0x1u));  /* 0071f460 MOV byte ptr [ESP + 0xec],0x1 */
    if (c->eflags_zf) { c->eip = 0x71f468u; recomp_jump(c, 0x71f486u); return; }  /* 0071f468 JE 0x71f486 */
    c->eip = 0x71f468u; recomp_jump(c, 0x71f46au); return;
}
__attribute__((noinline)) void fn_0071f46a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0071f46a MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0071f46e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x34u);  /* 0071f46f LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 0071f473 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0071f474 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0071f478 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0071f479 MOV ECX,EAX */
    {   /* 0071f47b CALL 0x75e250 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f480u);
        recomp_call(c, 0x75e250u);
    }
    c->eip = 0x71f47bu; recomp_jump(c, 0x71f480u); return;
}
__attribute__((noinline)) void fn_0071f480(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0071f480 MOV dword ptr [ESP + 0x28],EAX */
    c->eip = 0x71f484u; recomp_jump(c, 0x71f48au); return;  /* 0071f484 JMP 0x71f48a */
}
__attribute__((noinline)) void fn_0071f486(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 0071f486 MOV dword ptr [ESP + 0x28],EDI */
    c->eip = 0x71f486u; recomp_jump(c, 0x71f48au); return;
}
__attribute__((noinline)) void fn_0071f48a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0071f48a FLD float ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0071f48e MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 0071f492 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0071f498 MOV EAX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x9cu), (uint32_t)(c->r[2]));  /* 0071f49c MOV dword ptr [ESP + 0x9c],EDX */
    {   /* 0071f4a3 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f4a5 FSTP float ptr [ESP + 0x78] */
        wrf32((c->r[4] + 0x78u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0071f4a9 FLD float ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xf0u), (uint8_t)(0x0u));  /* 0071f4ad MOV byte ptr [ESP + 0xf0],0x0 */
    {   /* 0071f4b5 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x0u));  /* 0071f4bb MOV dword ptr [ESP + 0x44],0x0 */
    wr32((c->r[4] + 0x98u), (uint32_t)(c->r[0]));  /* 0071f4c3 MOV dword ptr [ESP + 0x98],EAX */
    {   /* 0071f4ca FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0071f4ce FLD float ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0071f4d2 MOV dword ptr [ESP + 0x1c],EDX */
    {   /* 0071f4d6 FSUB float ptr [ESP + 0x3c] */
        double v_ = (double)rdf32((c->r[4] + 0x3cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0071f4da FLD float ptr [ESP + 0x18] */
    {   /* 0071f4de FSUB float ptr [ESP + 0x38] */
        double v_ = (double)rdf32((c->r[4] + 0x38u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0071f4e2 FLD float ptr [ESP + 0x14] */
    {   /* 0071f4e6 FSUB float ptr [ESP + 0x34] */
        double v_ = (double)rdf32((c->r[4] + 0x34u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0071f4ea FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0071f4ec FMUL ST1 */
    fpush_st(c, 2);  /* 0071f4ee FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0071f4f0 FMUL ST3 */
    {   /* 0071f4f2 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 0071f4f4 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 0071f4f6 FMUL ST4 */
    {   /* 0071f4f8 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071f4fa FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 0071f4fc FSTP ST0 */
    fdrop(c);  /* 0071f4fe FSTP ST0 */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0071f500 FSQRT */
    {   /* 0071f502 FMUL float ptr [0xa3d1cc] */
        double v_ = (double)rdf32(0xa3d1ccu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0071f508 FLD float ptr [ESP + 0x30] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0071f50c FADD ST0,ST0 */
    {   /* 0071f50e FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071f510 FSTP float ptr [ESP + 0x84] */
        wrf32((c->r[4] + 0x84u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0071f517 FLD float ptr [ESP + 0x18] */
    {   /* 0071f51b FSUB float ptr [0xa2a018] */
        double v_ = (double)rdf32(0xa2a018u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0071f521 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0071f525 MOV ECX,dword ptr [ESP + 0x18] */
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 0071f529 FLD float ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x9cu), (uint32_t)(c->r[1]));  /* 0071f52d MOV dword ptr [ESP + 0x9c],ECX */
    {   /* 0071f534 FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wrf32((c->r[4] + 0x88u), fto_float(c, ST(c, 0)));  /* 0071f53a FST float ptr [ESP + 0x88] */
    {   /* 0071f541 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0xa0u)));  /* 0071f545 FLD float ptr [ESP + 0xa0] */
    {   /* 0071f54c FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0071f552 FSTP float ptr [ESP + 0xa0] */
        wrf32((c->r[4] + 0xa0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071f559 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f55eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x71f559u; recomp_jump(c, 0x71f55eu); return;
}
__attribute__((noinline)) void fn_0071f55e(X86 *RECOMP_CTX c) {
    {   /* 0071f55e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[0]));  /* 0071f561 MOV dword ptr [ESP + 0x78],EAX */
    {   /* 0071f565 CMP EAX,EDI */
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
    wr8((c->r[4] + 0xecu), (uint8_t)(0x2u));  /* 0071f567 MOV byte ptr [ESP + 0xec],0x2 */
    if (c->eflags_zf) { c->eip = 0x71f56fu; recomp_jump(c, 0x71f597u); return; }  /* 0071f56f JE 0x71f597 */
    c->eip = 0x71f56fu; recomp_jump(c, 0x71f571u); return;
}
__attribute__((noinline)) void fn_0071f571(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0071f571 FLD float ptr [ESP + 0x3c] */
    {   /* 0071f575 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f576 FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = (c->r[4] + 0x98u);  /* 0071f57c LEA ECX,dword ptr [ESP + 0x98] */
    c->r[2] = (c->r[4] + 0x14u);  /* 0071f583 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0071f587 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071f58a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f58b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0071f58c MOV ECX,EAX */
    {   /* 0071f58e CALL 0x75e250 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f593u);
        recomp_call(c, 0x75e250u);
    }
    c->eip = 0x71f58eu; recomp_jump(c, 0x71f593u); return;
}
__attribute__((noinline)) void fn_0071f593(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0071f593 MOV EBX,EAX */
    c->eip = 0x71f595u; recomp_jump(c, 0x71f599u); return;  /* 0071f595 JMP 0x71f599 */
}
__attribute__((noinline)) void fn_0071f597(X86 *RECOMP_CTX c) {
    {   /* 0071f597 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71f597u; recomp_jump(c, 0x71f599u); return;
}
__attribute__((noinline)) void fn_0071f599(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0071f599 FLD float ptr [ESP + 0x34] */
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0071f59d MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 0071f5a1 FADD float ptr [0xa2a018] */
        double v_ = (double)rdf32(0xa2a018u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0071f5a7 MOV ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[0]));  /* 0071f5ab MOV dword ptr [ESP + 0x68],EAX */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[1]));  /* 0071f5af MOV dword ptr [ESP + 0x60],ECX */
    c->r[1] = rd32((c->r[4] + 0x84u));  /* 0071f5b3 MOV ECX,dword ptr [ESP + 0x84] */
    {   /* 0071f5ba FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x68u)));  /* 0071f5be FLD float ptr [ESP + 0x68] */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0071f5c2 MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 0071f5c6 FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0071f5cc MOV dword ptr [ESP + 0x38],EAX */
    {   /* 0071f5d0 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0xf0u), (uint8_t)(0x0u));  /* 0071f5d2 MOV byte ptr [ESP + 0xf0],0x0 */
    {   /* 0071f5da FSTP float ptr [ESP + 0x6c] */
        wrf32((c->r[4] + 0x6cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[2]));  /* 0071f5de MOV dword ptr [ESP + 0x68],EDX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[1]));  /* 0071f5e2 MOV dword ptr [ESP + 0x3c],ECX */
    {   /* 0071f5e6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f5ebu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x71f5e6u; recomp_jump(c, 0x71f5ebu); return;
}
__attribute__((noinline)) void fn_0071f5eb(X86 *RECOMP_CTX c) {
    {   /* 0071f5eb ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[0]));  /* 0071f5ee MOV dword ptr [ESP + 0x78],EAX */
    {   /* 0071f5f2 CMP EAX,EDI */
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
    wr8((c->r[4] + 0xecu), (uint8_t)(0x3u));  /* 0071f5f4 MOV byte ptr [ESP + 0xec],0x3 */
    if (c->eflags_zf) { c->eip = 0x71f5fcu; recomp_jump(c, 0x71f623u); return; }  /* 0071f5fc JE 0x71f623 */
    c->eip = 0x71f5fcu; recomp_jump(c, 0x71f5feu); return;
}
__attribute__((noinline)) void fn_0071f5fe(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0071f5fe FLD float ptr [ESP + 0x3c] */
    {   /* 0071f602 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f603 FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = (c->r[4] + 0x64u);  /* 0071f609 LEA EDX,dword ptr [ESP + 0x64] */
    c->r[1] = (c->r[4] + 0x34u);  /* 0071f60d LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 0071f611 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071f614 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f615 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0071f616 MOV ECX,EAX */
    {   /* 0071f618 CALL 0x75e250 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f61du);
        recomp_call(c, 0x75e250u);
    }
    c->eip = 0x71f618u; recomp_jump(c, 0x71f61du); return;
}
__attribute__((noinline)) void fn_0071f61d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0071f61d MOV dword ptr [ESP + 0x3c],EAX */
    c->eip = 0x71f621u; recomp_jump(c, 0x71f627u); return;  /* 0071f621 JMP 0x71f627 */
}
__attribute__((noinline)) void fn_0071f623(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 0071f623 MOV dword ptr [ESP + 0x3c],EDI */
    c->eip = 0x71f623u; recomp_jump(c, 0x71f627u); return;
}
__attribute__((noinline)) void fn_0071f627(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0071f627 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0071f62b CMP EAX,EDI */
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
    wr8((c->r[4] + 0xecu), (uint8_t)(0x0u));  /* 0071f62d MOV byte ptr [ESP + 0xec],0x0 */
    if (c->eflags_zf) { c->eip = 0x71f635u; recomp_jump(c, 0x71f63cu); return; }  /* 0071f635 JE 0x71f63c */
    c->eip = 0x71f635u; recomp_jump(c, 0x71f637u); return;
}
__attribute__((noinline)) void fn_0071f637(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 0071f637 MOV EDI,dword ptr [EAX + 0x8] */
    c->eip = 0x71f63au; recomp_jump(c, 0x71f63eu); return;  /* 0071f63a JMP 0x71f63e */
}
__attribute__((noinline)) void fn_0071f63c(X86 *RECOMP_CTX c) {
    {   /* 0071f63c XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71f63cu; recomp_jump(c, 0x71f63eu); return;
}
__attribute__((noinline)) void fn_0071f63e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x50u));  /* 0071f63e MOV EDX,dword ptr [ESP + 0x50] */
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 0071f642 MOV EAX,dword ptr [ESP + 0x4c] */
    {   /* 0071f646 AND EDX,0x3fffffff */
        uint32_t r_ = (c->r[2] & 0x3fffffffu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071f64c CMP EAX,EDX */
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
    if (!c->eflags_zf) { c->eip = 0x71f64eu; recomp_jump(c, 0x71f65fu); return; }  /* 0071f64e JNE 0x71f65f */
    c->eip = 0x71f64eu; recomp_jump(c, 0x71f650u); return;
}
__attribute__((noinline)) void fn_0071f650(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x48u);  /* 0071f650 LEA EAX,dword ptr [ESP + 0x48] */
    {   /* 0071f654 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f656 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f657 CALL 0x749690 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f65cu);
        recomp_call(c, 0x749690u);
    }
    c->eip = 0x71f657u; recomp_jump(c, 0x71f65cu); return;
}
__attribute__((noinline)) void fn_0071f65c(X86 *RECOMP_CTX c) {
    {   /* 0071f65c ADD ESP,0x8 */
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
    c->eip = 0x71f65cu; recomp_jump(c, 0x71f65fu); return;
}
__attribute__((noinline)) void fn_0071f65f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x48u));  /* 0071f65f MOV ECX,dword ptr [ESP + 0x48] */
    c->r[2] = rd32((c->r[4] + 0x4cu));  /* 0071f663 MOV EDX,dword ptr [ESP + 0x4c] */
    wr32((c->r[1] + c->r[2] * 4u), (uint32_t)(c->r[7]));  /* 0071f667 MOV dword ptr [ECX + EDX*0x4],EDI */
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 0071f66a MOV ECX,dword ptr [ESP + 0x4c] */
    {   /* 0071f66e INC ECX */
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
    {   /* 0071f66f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[1]));  /* 0071f671 MOV dword ptr [ESP + 0x4c],ECX */
    if (c->eflags_zf) { c->eip = 0x71f675u; recomp_jump(c, 0x71f67cu); return; }  /* 0071f675 JE 0x71f67c */
    c->eip = 0x71f675u; recomp_jump(c, 0x71f677u); return;
}
__attribute__((noinline)) void fn_0071f677(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0071f677 MOV EDI,dword ptr [EBX + 0x8] */
    c->eip = 0x71f67au; recomp_jump(c, 0x71f67eu); return;  /* 0071f67a JMP 0x71f67e */
}
__attribute__((noinline)) void fn_0071f67c(X86 *RECOMP_CTX c) {
    {   /* 0071f67c XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71f67cu; recomp_jump(c, 0x71f67eu); return;
}
__attribute__((noinline)) void fn_0071f67e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x50u));  /* 0071f67e MOV EAX,dword ptr [ESP + 0x50] */
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 0071f682 MOV ECX,dword ptr [ESP + 0x4c] */
    {   /* 0071f686 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071f68b CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x71f68du; recomp_jump(c, 0x71f69eu); return; }  /* 0071f68d JNE 0x71f69e */
    c->eip = 0x71f68du; recomp_jump(c, 0x71f68fu); return;
}
__attribute__((noinline)) void fn_0071f68f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x48u);  /* 0071f68f LEA ECX,dword ptr [ESP + 0x48] */
    {   /* 0071f693 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f695 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f696 CALL 0x749690 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f69bu);
        recomp_call(c, 0x749690u);
    }
    c->eip = 0x71f696u; recomp_jump(c, 0x71f69bu); return;
}
__attribute__((noinline)) void fn_0071f69b(X86 *RECOMP_CTX c) {
    {   /* 0071f69b ADD ESP,0x8 */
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
    c->eip = 0x71f69bu; recomp_jump(c, 0x71f69eu); return;
}
__attribute__((noinline)) void fn_0071f69e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 0071f69e MOV EAX,dword ptr [ESP + 0x4c] */
    c->r[2] = rd32((c->r[4] + 0x48u));  /* 0071f6a2 MOV EDX,dword ptr [ESP + 0x48] */
    wr32((c->r[2] + c->r[0] * 4u), (uint32_t)(c->r[7]));  /* 0071f6a6 MOV dword ptr [EDX + EAX*0x4],EDI */
    c->r[2] = rd32((c->r[4] + 0x4cu));  /* 0071f6a9 MOV EDX,dword ptr [ESP + 0x4c] */
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0071f6ad MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 0071f6b1 INC EDX */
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
    {   /* 0071f6b2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[2]));  /* 0071f6b4 MOV dword ptr [ESP + 0x4c],EDX */
    if (c->eflags_zf) { c->eip = 0x71f6b8u; recomp_jump(c, 0x71f6bfu); return; }  /* 0071f6b8 JE 0x71f6bf */
    c->eip = 0x71f6b8u; recomp_jump(c, 0x71f6bau); return;
}
__attribute__((noinline)) void fn_0071f6ba(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 0071f6ba MOV EDI,dword ptr [EAX + 0x8] */
    c->eip = 0x71f6bdu; recomp_jump(c, 0x71f6c1u); return;  /* 0071f6bd JMP 0x71f6c1 */
}
__attribute__((noinline)) void fn_0071f6bf(X86 *RECOMP_CTX c) {
    {   /* 0071f6bf XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71f6bfu; recomp_jump(c, 0x71f6c1u); return;
}
__attribute__((noinline)) void fn_0071f6c1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 0071f6c1 MOV ECX,dword ptr [ESP + 0x50] */
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 0071f6c5 MOV EAX,dword ptr [ESP + 0x4c] */
    {   /* 0071f6c9 AND ECX,0x3fffffff */
        uint32_t r_ = (c->r[1] & 0x3fffffffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071f6cf CMP EAX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x71f6d1u; recomp_jump(c, 0x71f6e2u); return; }  /* 0071f6d1 JNE 0x71f6e2 */
    c->eip = 0x71f6d1u; recomp_jump(c, 0x71f6d3u); return;
}
__attribute__((noinline)) void fn_0071f6d3(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x48u);  /* 0071f6d3 LEA EDX,dword ptr [ESP + 0x48] */
    {   /* 0071f6d7 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f6d9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f6da CALL 0x749690 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f6dfu);
        recomp_call(c, 0x749690u);
    }
    c->eip = 0x71f6dau; recomp_jump(c, 0x71f6dfu); return;
}
__attribute__((noinline)) void fn_0071f6df(X86 *RECOMP_CTX c) {
    {   /* 0071f6df ADD ESP,0x8 */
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
    c->eip = 0x71f6dfu; recomp_jump(c, 0x71f6e2u); return;
}
__attribute__((noinline)) void fn_0071f6e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 0071f6e2 MOV EAX,dword ptr [ESP + 0x48] */
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 0071f6e6 MOV ECX,dword ptr [ESP + 0x4c] */
    wr32((c->r[0] + c->r[1] * 4u), (uint32_t)(c->r[7]));  /* 0071f6ea MOV dword ptr [EAX + ECX*0x4],EDI */
    c->r[2] = rd32((c->r[4] + 0x4cu));  /* 0071f6ed MOV EDX,dword ptr [ESP + 0x4c] */
    c->r[0] = rd32((c->r[4] + 0x58u));  /* 0071f6f1 MOV EAX,dword ptr [ESP + 0x58] */
    {   /* 0071f6f5 INC EDX */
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[2]));  /* 0071f6f6 MOV dword ptr [ESP + 0x4c],EDX */
    c->r[2] = rd32((c->r[4] + 0x5cu));  /* 0071f6fa MOV EDX,dword ptr [ESP + 0x5c] */
    {   /* 0071f6fe AND EDX,0x3fffffff */
        uint32_t r_ = (c->r[2] & 0x3fffffffu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071f704 CMP EAX,EDX */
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
    if (!c->eflags_zf) { c->eip = 0x71f706u; recomp_jump(c, 0x71f717u); return; }  /* 0071f706 JNE 0x71f717 */
    c->eip = 0x71f706u; recomp_jump(c, 0x71f708u); return;
}
__attribute__((noinline)) void fn_0071f708(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x54u);  /* 0071f708 LEA EAX,dword ptr [ESP + 0x54] */
    {   /* 0071f70c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f70e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f70f CALL 0x749690 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f714u);
        recomp_call(c, 0x749690u);
    }
    c->eip = 0x71f70fu; recomp_jump(c, 0x71f714u); return;
}
__attribute__((noinline)) void fn_0071f714(X86 *RECOMP_CTX c) {
    {   /* 0071f714 ADD ESP,0x8 */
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
    c->eip = 0x71f714u; recomp_jump(c, 0x71f717u); return;
}
__attribute__((noinline)) void fn_0071f717(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 0071f717 MOV ECX,dword ptr [ESP + 0x54] */
    c->r[2] = rd32((c->r[4] + 0x58u));  /* 0071f71b MOV EDX,dword ptr [ESP + 0x58] */
    wr32((c->r[1] + c->r[2] * 4u), (uint32_t)(0x0u));  /* 0071f71f MOV dword ptr [ECX + EDX*0x4],0x0 */
    c->r[0] = rd32((c->r[4] + 0x58u));  /* 0071f726 MOV EAX,dword ptr [ESP + 0x58] */
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 0071f72a MOV ECX,dword ptr [ESP + 0x5c] */
    {   /* 0071f72e INC EAX */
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
    {   /* 0071f72f AND ECX,0x3fffffff */
        uint32_t r_ = (c->r[1] & 0x3fffffffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071f735 CMP EAX,ECX */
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
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[0]));  /* 0071f737 MOV dword ptr [ESP + 0x58],EAX */
    if (!c->eflags_zf) { c->eip = 0x71f73bu; recomp_jump(c, 0x71f74cu); return; }  /* 0071f73b JNE 0x71f74c */
    c->eip = 0x71f73bu; recomp_jump(c, 0x71f73du); return;
}
__attribute__((noinline)) void fn_0071f73d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x54u);  /* 0071f73d LEA EDX,dword ptr [ESP + 0x54] */
    {   /* 0071f741 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f743 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f744 CALL 0x749690 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f749u);
        recomp_call(c, 0x749690u);
    }
    c->eip = 0x71f744u; recomp_jump(c, 0x71f749u); return;
}
__attribute__((noinline)) void fn_0071f749(X86 *RECOMP_CTX c) {
    {   /* 0071f749 ADD ESP,0x8 */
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
    c->eip = 0x71f749u; recomp_jump(c, 0x71f74cu); return;
}
__attribute__((noinline)) void fn_0071f74c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 0071f74c MOV EAX,dword ptr [ESP + 0x54] */
    c->r[1] = rd32((c->r[4] + 0x58u));  /* 0071f750 MOV ECX,dword ptr [ESP + 0x58] */
    wr32((c->r[0] + c->r[1] * 4u), (uint32_t)(0x0u));  /* 0071f754 MOV dword ptr [EAX + ECX*0x4],0x0 */
    c->r[0] = rd32((c->r[4] + 0x58u));  /* 0071f75b MOV EAX,dword ptr [ESP + 0x58] */
    c->r[2] = rd32((c->r[4] + 0x5cu));  /* 0071f75f MOV EDX,dword ptr [ESP + 0x5c] */
    {   /* 0071f763 INC EAX */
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
    {   /* 0071f764 AND EDX,0x3fffffff */
        uint32_t r_ = (c->r[2] & 0x3fffffffu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071f76a CMP EAX,EDX */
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
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[0]));  /* 0071f76c MOV dword ptr [ESP + 0x58],EAX */
    if (!c->eflags_zf) { c->eip = 0x71f770u; recomp_jump(c, 0x71f781u); return; }  /* 0071f770 JNE 0x71f781 */
    c->eip = 0x71f770u; recomp_jump(c, 0x71f772u); return;
}
__attribute__((noinline)) void fn_0071f772(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x54u);  /* 0071f772 LEA EAX,dword ptr [ESP + 0x54] */
    {   /* 0071f776 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f778 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f779 CALL 0x749690 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f77eu);
        recomp_call(c, 0x749690u);
    }
    c->eip = 0x71f779u; recomp_jump(c, 0x71f77eu); return;
}
__attribute__((noinline)) void fn_0071f77e(X86 *RECOMP_CTX c) {
    {   /* 0071f77e ADD ESP,0x8 */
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
    c->eip = 0x71f77eu; recomp_jump(c, 0x71f781u); return;
}
__attribute__((noinline)) void fn_0071f781(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x58u));  /* 0071f781 MOV EDX,dword ptr [ESP + 0x58] */
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 0071f785 MOV ECX,dword ptr [ESP + 0x54] */
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0071f789 MOV EDI,dword ptr [EBP + 0x8] */
    wr32((c->r[1] + c->r[2] * 4u), (uint32_t)(0x0u));  /* 0071f78c MOV dword ptr [ECX + EDX*0x4],0x0 */
    c->r[0] = rd32((c->r[4] + 0x58u));  /* 0071f793 MOV EAX,dword ptr [ESP + 0x58] */
    {   /* 0071f797 INC EAX */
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
    {   /* 0071f798 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 0071f79a MOV dword ptr [ESP + 0x5c],EAX */
    wr32((c->r[7] + 0x9cu), (uint32_t)(0x0u));  /* 0071f79e MOV dword ptr [EDI + 0x9c],0x0 */
    {   /* 0071f7a8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f7adu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x71f7a8u; recomp_jump(c, 0x71f7adu); return;
}
__attribute__((noinline)) void fn_0071f7ad(X86 *RECOMP_CTX c) {
    {   /* 0071f7ad ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[0]));  /* 0071f7b0 MOV dword ptr [ESP + 0x78],EAX */
    {   /* 0071f7b4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0xecu), (uint8_t)(0x4u));  /* 0071f7b6 MOV byte ptr [ESP + 0xec],0x4 */
    if (c->eflags_zf) { c->eip = 0x71f7beu; recomp_jump(c, 0x71f7ceu); return; }  /* 0071f7be JE 0x71f7ce */
    c->eip = 0x71f7beu; recomp_jump(c, 0x71f7c0u); return;
}
__attribute__((noinline)) void fn_0071f7c0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x44u);  /* 0071f7c0 LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 0071f7c4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0071f7c5 MOV ECX,EAX */
    {   /* 0071f7c7 CALL 0x71a430 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f7ccu);
        recomp_call(c, 0x71a430u);
    }
    c->eip = 0x71f7c7u; recomp_jump(c, 0x71f7ccu); return;
}
__attribute__((noinline)) void fn_0071f7cc(X86 *RECOMP_CTX c) {
    c->eip = 0x71f7ccu; recomp_jump(c, 0x71f7d0u); return;  /* 0071f7cc JMP 0x71f7d0 */
}
__attribute__((noinline)) void fn_0071f7ce(X86 *RECOMP_CTX c) {
    {   /* 0071f7ce XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71f7ceu; recomp_jump(c, 0x71f7d0u); return;
}
__attribute__((noinline)) void fn_0071f7d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8cu));  /* 0071f7d0 MOV ECX,dword ptr [EDI + 0x8c] */
    {   /* 0071f7d6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0xecu), (uint8_t)(0x0u));  /* 0071f7d8 MOV byte ptr [ESP + 0xec],0x0 */
    if (c->eflags_zf) { c->eip = 0x71f7e0u; recomp_jump(c, 0x71f7e6u); return; }  /* 0071f7e0 JE 0x71f7e6 */
    c->eip = 0x71f7e0u; recomp_jump(c, 0x71f7e2u); return;
}
__attribute__((noinline)) void fn_0071f7e2(X86 *RECOMP_CTX c) {
    {   /* 0071f7e2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71f7e4u; recomp_jump(c, 0x71f7ecu); return;  /* 0071f7e4 JMP 0x71f7ec */
}
__attribute__((noinline)) void fn_0071f7e6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x9cu));  /* 0071f7e6 MOV ECX,dword ptr [EDI + 0x9c] */
    c->eip = 0x71f7e6u; recomp_jump(c, 0x71f7ecu); return;
}
__attribute__((noinline)) void fn_0071f7ec(X86 *RECOMP_CTX c) {
    {   /* 0071f7ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + c->r[1] * 4u + 0x374u);  /* 0071f7ed LEA ECX,dword ptr [ESI + ECX*0x4 + 0x374] */
    {   /* 0071f7f4 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f7f9u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x71f7f4u; recomp_jump(c, 0x71f7f9u); return;
}
__attribute__((noinline)) void fn_0071f7f9(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x44u);  /* 0071f7f9 LEA ECX,dword ptr [ESP + 0x44] */
    wr32((c->r[4] + 0xecu), (uint32_t)(0xffffffffu));  /* 0071f7fd MOV dword ptr [ESP + 0xec],0xffffffff */
    {   /* 0071f808 CALL 0x71d440 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f80du);
        recomp_call(c, 0x71d440u);
    }
    c->eip = 0x71f808u; recomp_jump(c, 0x71f80du); return;
}
__attribute__((noinline)) void fn_0071f80d(X86 *RECOMP_CTX c) {
    c->eip = 0x71f80du; recomp_jump(c, 0x71f887u); return;  /* 0071f80d JMP 0x71f887 */
}
__attribute__((noinline)) void fn_0071f80f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 0071f80f FLD float ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0071f813 MOV ECX,dword ptr [ESP + 0x28] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0071f817 FADD ST0,ST0 */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0071f819 MOV dword ptr [ESP + 0x34],EBX */
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0071f81d MOV EBX,dword ptr [EBP + 0x8] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 0071f820 MOV dword ptr [ESP + 0x30],EDI */
    {   /* 0071f824 FSTP float ptr [ESP + 0x7c] */
        wrf32((c->r[4] + 0x7cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = c->r[1];  /* 0071f828 MOV ESI,ECX */
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x20u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0071f832 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0071f838 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 0071f83c FLD float ptr [ESP + 0x24] */
    {   /* 0071f840 FSUB float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0071f844 FADD float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0071f848 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0071f84c MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[2]));  /* 0071f850 MOV dword ptr [ESP + 0x38],EDX */
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f0cd8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0071f85e FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa3d1c8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fcom(c, ST(c, 0), (double)rdf32((c->r[1] + 0x248u)));  /* 0071f86c FCOM float ptr [ECX + 0x248] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071f872 FNSTSW AX */
    {   /* 0071f874 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71f877u; recomp_jump(c, 0x71f881u); return; }  /* 0071f877 JNE 0x71f881 */
    c->eip = 0x71f877u; recomp_jump(c, 0x71f879u); return;
}
__attribute__((noinline)) void fn_0071f879(X86 *RECOMP_CTX c) {
    {   /* 0071f879 FSTP float ptr [ECX + 0x248] */
        wrf32((c->r[1] + 0x248u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x71f87fu; recomp_jump(c, 0x71f88au); return;  /* 0071f87f JMP 0x71f88a */
}
__attribute__((noinline)) void fn_0071f881(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0071f881 FSTP ST0 */
    c->eip = 0x71f883u; recomp_jump(c, 0x71f88au); return;  /* 0071f883 JMP 0x71f88a */
}
__attribute__((noinline)) void fn_0071f885(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0071f885 FSTP ST0 */
    c->eip = 0x71f885u; recomp_jump(c, 0x71f887u); return;
}
__attribute__((noinline)) void fn_0071f887(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0071f887 MOV EBX,dword ptr [EBP + 0x8] */
    c->eip = 0x71f887u; recomp_jump(c, 0x71f88au); return;
}
__attribute__((noinline)) void fn_0071f88a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x88u)));  /* 0071f88a FLD float ptr [ESP + 0x88] */
    c->r[7] = (c->r[6] + 0x374u);  /* 0071f891 LEA EDI,dword ptr [ESI + 0x374] */
    {   /* 0071f897 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0071f89d FSTP float ptr [ESI + 0x340] */
        wrf32((c->r[6] + 0x340u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x8cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0071f8b0 FSTP float ptr [ESI + 0x344] */
        wrf32((c->r[6] + 0x344u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071f8b6 CMP dword ptr [EDI],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x71f8b9u; recomp_jump(c, 0x71fa5eu); return; }  /* 0071f8b9 JNE 0x71fa5e */
    c->eip = 0x71f8b9u; recomp_jump(c, 0x71f8bfu); return;
}
__attribute__((noinline)) void fn_0071f8bf(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush_st(c, 1);  /* 0071f8d3 FLD ST1 */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 0071f8d5 FADD ST1 */
    fpush(c, (double)rdf32((c->r[3] + 0x4cu)));  /* 0071f8d7 FLD float ptr [EBX + 0x4c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0071f8da FADD ST0,ST0 */
    {   /* 0071f8dc FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[6] + 0x314u), fto_float(c, ST(c, 0)));  /* 0071f8de FST float ptr [ESI + 0x314] */
    {   /* 0071f8e4 FADD float ptr [ESI + 0x348] */
        double v_ = (double)rdf32((c->r[6] + 0x348u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0071f8ea FSTP float ptr [ESI + 0x348] */
        wrf32((c->r[6] + 0x348u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 0071f8f0 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[3] + 0x50u)));  /* 0071f8f6 FLD float ptr [EBX + 0x50] */
    {   /* 0071f8f9 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071f8fb FNSTSW AX */
    {   /* 0071f8fd TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71f900u; recomp_jump(c, 0x71f907u); return; }  /* 0071f900 JP 0x71f907 */
    c->eip = 0x71f900u; recomp_jump(c, 0x71f902u); return;
}
__attribute__((noinline)) void fn_0071f902(X86 *RECOMP_CTX c) {
    {   /* 0071f902 FSTP float ptr [EBX + 0x50] */
        wrf32((c->r[3] + 0x50u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x71f905u; recomp_jump(c, 0x71f909u); return;  /* 0071f905 JMP 0x71f909 */
}
__attribute__((noinline)) void fn_0071f907(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0071f907 FSTP ST0 */
    c->eip = 0x71f907u; recomp_jump(c, 0x71f909u); return;
}
__attribute__((noinline)) void fn_0071f909(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x50u));  /* 0071f909 MOV EAX,dword ptr [EBX + 0x50] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0071f90c MOV dword ptr [ESP + 0x2c],EAX */
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0071f910 FLD float ptr [ESP + 0x2c] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x1f4u))) & 0xffu);  /* 0071f914 MOV AL,byte ptr [ESI + 0x1f4] */
    {   /* 0071f91a TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0071f91c FADD ST0,ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0071f928 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071f92a FSTP float ptr [ESP + 0x80] */
        wrf32((c->r[4] + 0x80u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0071f93b FSUB float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0071f93f FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x71f943u; recomp_jump(c, 0x71f9c3u); return; }  /* 0071f943 JE 0x71f9c3 */
    c->eip = 0x71f943u; recomp_jump(c, 0x71f945u); return;
}
__attribute__((noinline)) void fn_0071f945(X86 *RECOMP_CTX c) {
    {   /* 0071f945 FADD float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0071f949 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[3] + 0x9cu), (uint32_t)(0x0u));  /* 0071f94b MOV dword ptr [EBX + 0x9c],0x0 */
    {   /* 0071f955 FSTP float ptr [ESP + 0x78] */
        wrf32((c->r[4] + 0x78u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071f959 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f95eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x71f959u; recomp_jump(c, 0x71f95eu); return;
}
__attribute__((noinline)) void fn_0071f95e(X86 *RECOMP_CTX c) {
    {   /* 0071f95e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[0]));  /* 0071f961 MOV dword ptr [ESP + 0x78],EAX */
    {   /* 0071f965 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xecu), (uint32_t)(0x5u));  /* 0071f967 MOV dword ptr [ESP + 0xec],0x5 */
    if (c->eflags_zf) { c->eip = 0x71f972u; recomp_jump(c, 0x71f98cu); return; }  /* 0071f972 JE 0x71f98c */
    c->eip = 0x71f972u; recomp_jump(c, 0x71f974u); return;
}
__attribute__((noinline)) void fn_0071f974(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0071f974 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0071f978 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x34u);  /* 0071f979 LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 0071f97d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0071f97e LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0071f982 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0071f983 MOV ECX,EAX */
    {   /* 0071f985 CALL 0x75e250 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f98au);
        recomp_call(c, 0x75e250u);
    }
    c->eip = 0x71f985u; recomp_jump(c, 0x71f98au); return;
}
__attribute__((noinline)) void fn_0071f98a(X86 *RECOMP_CTX c) {
    c->eip = 0x71f98au; recomp_jump(c, 0x71f98eu); return;  /* 0071f98a JMP 0x71f98e */
}
__attribute__((noinline)) void fn_0071f98c(X86 *RECOMP_CTX c) {
    {   /* 0071f98c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71f98cu; recomp_jump(c, 0x71f98eu); return;
}
__attribute__((noinline)) void fn_0071f98e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8cu));  /* 0071f98e MOV ECX,dword ptr [EBX + 0x8c] */
    {   /* 0071f994 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xecu), (uint32_t)(0xffffffffu));  /* 0071f996 MOV dword ptr [ESP + 0xec],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x71f9a1u; recomp_jump(c, 0x71f9b1u); return; }  /* 0071f9a1 JE 0x71f9b1 */
    c->eip = 0x71f9a1u; recomp_jump(c, 0x71f9a3u); return;
}
__attribute__((noinline)) void fn_0071f9a3(X86 *RECOMP_CTX c) {
    {   /* 0071f9a3 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[6] + c->r[1] * 4u + 0x374u);  /* 0071f9a5 LEA ECX,dword ptr [ESI + ECX*0x4 + 0x374] */
    c->eip = 0x71f9acu; recomp_jump(c, 0x71fa58u); return;  /* 0071f9ac JMP 0x71fa58 */
}
__attribute__((noinline)) void fn_0071f9b1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x9cu));  /* 0071f9b1 MOV ECX,dword ptr [EBX + 0x9c] */
    c->r[1] = (c->r[6] + c->r[1] * 4u + 0x374u);  /* 0071f9b7 LEA ECX,dword ptr [ESI + ECX*0x4 + 0x374] */
    c->eip = 0x71f9beu; recomp_jump(c, 0x71fa58u); return;  /* 0071f9be JMP 0x71fa58 */
}
__attribute__((noinline)) void fn_0071f9c3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0071f9c3 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0071f9c7 FSTP float ptr [ESP + 0x74] */
        wrf32((c->r[4] + 0x74u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071f9cb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x34u);  /* 0071f9cc LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 0071f9d0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0071f9d1 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0071f9d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071f9d6 CALL 0x71a570 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f9dbu);
        recomp_call(c, 0x71a570u);
    }
    c->eip = 0x71f9d6u; recomp_jump(c, 0x71f9dbu); return;
}
__attribute__((noinline)) void fn_0071f9db(X86 *RECOMP_CTX c) {
    {   /* 0071f9db ADD ESP,0xc */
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
    {   /* 0071f9de PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0071f9df MOV ECX,EDI */
    {   /* 0071f9e1 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x71f9e6u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x71f9e1u; recomp_jump(c, 0x71f9e6u); return;
}
__attribute__((noinline)) void fn_0071f9e6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x85u))) & 0xffu);  /* 0071f9e6 MOV AL,byte ptr [EBX + 0x85] */
    {   /* 0071f9ec TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71f9eeu; recomp_jump(c, 0x71fa34u); return; }  /* 0071f9ee JE 0x71fa34 */
    c->eip = 0x71f9eeu; recomp_jump(c, 0x71f9f0u); return;
}
__attribute__((noinline)) void fn_0071f9f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb488b0u);  /* 0071f9f0 MOV EAX,dword ptr [0xb488b0] */
    {   /* 0071f9f5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71f9f7u; recomp_jump(c, 0x71fa22u); return; }  /* 0071f9f7 JNE 0x71fa22 */
    c->eip = 0x71f9f7u; recomp_jump(c, 0x71f9f9u); return;
}
__attribute__((noinline)) void fn_0071f9f9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x248u));  /* 0071f9f9 MOV EDX,dword ptr [ESI + 0x248] */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0071f9ff MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0071fa03 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071fa04 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x38u);  /* 0071fa05 LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 0071fa09 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0071fa0a LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0071fa0e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071fa0f CALL 0x71d190 */
        c->r[4] -= 4; wr32(c->r[4], 0x71fa14u);
        recomp_call(c, 0x71d190u);
    }
    c->eip = 0x71fa0fu; recomp_jump(c, 0x71fa14u); return;
}
__attribute__((noinline)) void fn_0071fa14(X86 *RECOMP_CTX c) {
    {   /* 0071fa14 ADD ESP,0x10 */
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
    {   /* 0071fa17 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb488b0u;  /* 0071fa18 MOV ECX,0xb488b0 */
    {   /* 0071fa1d CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x71fa22u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x71fa1du; recomp_jump(c, 0x71fa22u); return;
}
__attribute__((noinline)) void fn_0071fa22(X86 *RECOMP_CTX c) {
    {   /* 0071fa22 PUSH 0xb488b0 */
        uint32_t v_ = 0xb488b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x378u);  /* 0071fa27 LEA ECX,dword ptr [ESI + 0x378] */
    {   /* 0071fa2d CALL 0x6fd120 */
        c->r[4] -= 4; wr32(c->r[4], 0x71fa32u);
        recomp_call(c, 0x6fd120u);
    }
    c->eip = 0x71fa2du; recomp_jump(c, 0x71fa32u); return;
}
__attribute__((noinline)) void fn_0071fa32(X86 *RECOMP_CTX c) {
    c->eip = 0x71fa32u; recomp_jump(c, 0x71fa5eu); return;  /* 0071fa32 JMP 0x71fa5e */
}
__attribute__((noinline)) void fn_0071fa34(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x248u));  /* 0071fa34 MOV EAX,dword ptr [ESI + 0x248] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0071fa3a MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0071fa3e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071fa3f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x38u);  /* 0071fa40 LEA EDX,dword ptr [ESP + 0x38] */
    {   /* 0071fa44 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0071fa45 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0071fa49 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071fa4a CALL 0x71d190 */
        c->r[4] -= 4; wr32(c->r[4], 0x71fa4fu);
        recomp_call(c, 0x71d190u);
    }
    c->eip = 0x71fa4au; recomp_jump(c, 0x71fa4fu); return;
}
__attribute__((noinline)) void fn_0071fa4f(X86 *RECOMP_CTX c) {
    {   /* 0071fa4f ADD ESP,0x10 */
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
    c->r[1] = (c->r[6] + 0x378u);  /* 0071fa52 LEA ECX,dword ptr [ESI + 0x378] */
    c->eip = 0x71fa52u; recomp_jump(c, 0x71fa58u); return;
}
__attribute__((noinline)) void fn_0071fa58(X86 *RECOMP_CTX c) {
    {   /* 0071fa58 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071fa59 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x71fa5eu);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x71fa59u; recomp_jump(c, 0x71fa5eu); return;
}
__attribute__((noinline)) void fn_0071fa5e(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[6] + 0x3a0u), fto_float(c, ST(c, 0)));  /* 0071fa68 FST float ptr [ESI + 0x3a0] */
    {   /* 0071fa6e FSTP float ptr [ESI + 0x3a8] */
        wrf32((c->r[6] + 0x3a8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x7cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0071fa7e FSTP float ptr [ESI + 0x3a4] */
        wrf32((c->r[6] + 0x3a4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa3d1c4u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0071fa8e FSTP float ptr [ESI + 0x33c] */
        wrf32((c->r[6] + 0x33cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[3] + 0x8cu));  /* 0071fa94 MOV EAX,dword ptr [EBX + 0x8c] */
    {   /* 0071fa9a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71fa9cu; recomp_jump(c, 0x71faa2u); return; }  /* 0071fa9c JE 0x71faa2 */
    c->eip = 0x71fa9cu; recomp_jump(c, 0x71fa9eu); return;
}
__attribute__((noinline)) void fn_0071fa9e(X86 *RECOMP_CTX c) {
    {   /* 0071fa9e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71faa0u; recomp_jump(c, 0x71faa8u); return;  /* 0071faa0 JMP 0x71faa8 */
}
__attribute__((noinline)) void fn_0071faa2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x9cu));  /* 0071faa2 MOV EAX,dword ptr [EBX + 0x9c] */
    c->eip = 0x71faa2u; recomp_jump(c, 0x71faa8u); return;
}
__attribute__((noinline)) void fn_0071faa8(X86 *RECOMP_CTX c) {
    {   /* 0071faa8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071faa9 MOV ECX,ESI */
    {   /* 0071faab CALL 0x71e8d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71fab0u);
        recomp_call(c, 0x71e8d0u);
    }
    c->eip = 0x71faabu; recomp_jump(c, 0x71fab0u); return;
}
__attribute__((noinline)) void fn_0071fab0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x84u))) & 0xffu);  /* 0071fab0 MOV AL,byte ptr [EBX + 0x84] */
    {   /* 0071fab6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71fab8u; recomp_jump(c, 0x71fc1du); return; }  /* 0071fab8 JE 0x71fc1d */
    c->eip = 0x71fab8u; recomp_jump(c, 0x71fabeu); return;
}
__attribute__((noinline)) void fn_0071fabe(X86 *RECOMP_CTX c) {
    {   /* 0071fabe XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xacu), (uint32_t)(c->r[0]));  /* 0071fac0 MOV dword ptr [ESP + 0xac],EAX */
    wr32((c->r[4] + 0xb0u), (uint32_t)(c->r[0]));  /* 0071fac7 MOV dword ptr [ESP + 0xb0],EAX */
    wr32((c->r[4] + 0xb4u), (uint32_t)(0x80000000u));  /* 0071face MOV dword ptr [ESP + 0xb4],0x80000000 */
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[0]));  /* 0071fad9 MOV dword ptr [ESP + 0xa4],EAX */
    wr8((c->r[4] + 0xa8u), (uint8_t)(0x2u));  /* 0071fae0 MOV byte ptr [ESP + 0xa8],0x2 */
    { const uint32_t left_ = rd32((c->r[4] + 0x40u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x248u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0071faf2 MOV ECX,dword ptr [EBP + 0x8] */
    c->r[0] = rd32((c->r[1] + 0x74u));  /* 0071faf5 MOV EAX,dword ptr [ECX + 0x74] */
    {   /* 0071faf8 AND EAX,0xffffffc0 */
        uint32_t r_ = (c->r[0] & 0xffffffc0u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071fafb FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071faff OR EAX,0x15 */
        uint32_t r_ = (c->r[0] | 0x15u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0071fb02 FLD float ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[0]));  /* 0071fb06 MOV dword ptr [ESP + 0xa0],EAX */
    {   /* 0071fb0d FADD float ptr [ESP + 0x74] */
        double v_ = (double)rdf32((c->r[4] + 0x74u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[3] = 0x6u;  /* 0071fb11 MOV EBX,0x6 */
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 0071fb16 FLD float ptr [ESP + 0x40] */
    wr32((c->r[4] + 0xecu), (uint32_t)(c->r[3]));  /* 0071fb1a MOV dword ptr [ESP + 0xec],EBX */
    {   /* 0071fb21 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071fb23 FNSTSW AX */
    {   /* 0071fb25 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71fb28u; recomp_jump(c, 0x71fb30u); return; }  /* 0071fb28 JNE 0x71fb30 */
    c->eip = 0x71fb28u; recomp_jump(c, 0x71fb2au); return;
}
__attribute__((noinline)) void fn_0071fb2a(X86 *RECOMP_CTX c) {
    {   /* 0071fb2a FADD float ptr [ESI + 0x248] */
        double v_ = (double)rdf32((c->r[6] + 0x248u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x71fb2au; recomp_jump(c, 0x71fb30u); return;
}
__attribute__((noinline)) void fn_0071fb30(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0071fb30 FLD float ptr [ESP + 0x2c] */
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 0071fb34 MOV EDX,dword ptr [ESP + 0x40] */
    {   /* 0071fb38 FMUL float ptr [0x9fb130] */
        double v_ = (double)rdf32(0x9fb130u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[2]));  /* 0071fb3e MOV dword ptr [ESP + 0x68],EDX */
    wr32((c->r[4] + 0x6cu), (uint32_t)(0x0u));  /* 0071fb42 MOV dword ptr [ESP + 0x6c],0x0 */
    {   /* 0071fb4a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wrf32((c->r[4] + 0x64u), fto_float(c, ST(c, 0)));  /* 0071fb4c FST float ptr [ESP + 0x64] */
    {   /* 0071fb50 PUSH 0x80 */
        uint32_t v_ = 0x80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071fb55 FSTP float ptr [ESP + 0x6c] */
        wrf32((c->r[4] + 0x6cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071fb59 MOVAPS XMM0,xmmword ptr [ESP + 0x68] */
        uint32_t s0_ = rd32((c->r[4] + 0x68u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x68u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x68u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x68u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0071fb5e FLD float ptr [ESP + 0x34] */
    {   /* 0071fb62 MOVAPS xmmword ptr [ESP + 0xc8],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xc8u) + 0u, s0_);
        wr32((c->r[4] + 0xc8u) + 4u, s1_);
        wr32((c->r[4] + 0xc8u) + 8u, s2_);
        wr32((c->r[4] + 0xc8u) + 12u, s3_);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0071fb6a FADD ST0,ST0 */
    wr32((c->r[4] + 0x74u), (uint32_t)(0x0u));  /* 0071fb6c MOV dword ptr [ESP + 0x74],0x0 */
    c->r[1] = 0xaae940u;  /* 0071fb74 MOV ECX,0xaae940 */
    wrf32((c->r[4] + 0x68u), fto_float(c, ST(c, 0)));  /* 0071fb79 FST float ptr [ESP + 0x68] */
    {   /* 0071fb7d FSTP float ptr [ESP + 0x6c] */
        wrf32((c->r[4] + 0x6cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071fb81 FSTP float ptr [ESP + 0x70] */
        wrf32((c->r[4] + 0x70u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071fb85 MOVAPS XMM0,xmmword ptr [ESP + 0x68] */
        uint32_t s0_ = rd32((c->r[4] + 0x68u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x68u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x68u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x68u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0071fb8a MOVAPS xmmword ptr [ESP + 0xd8],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xd8u) + 0u, s0_);
        wr32((c->r[4] + 0xd8u) + 4u, s1_);
        wr32((c->r[4] + 0xd8u) + 8u, s2_);
        wr32((c->r[4] + 0xd8u) + 12u, s3_);
    }
    {   /* 0071fb92 CALL 0x401db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71fb97u);
        recomp_call(c, 0x401db0u);
    }
    c->eip = 0x71fb92u; recomp_jump(c, 0x71fb97u); return;
}
__attribute__((noinline)) void fn_0071fb97(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0071fb97 MOV DL,AL */
    {   /* 0071fb99 AND DL,0xf */
        uint32_t r_ = ((uint8_t)c->r[2] & 0xfu) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((0x10u) & 0xffu);  /* 0071fb9c MOV CL,0x10 */
    {   /* 0071fb9e SUB CL,DL */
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
    c->r[2] = (uint32_t)((uint8_t)c->r[1]);  /* 0071fba0 MOVZX EDX,CL */
    {   /* 0071fba3 ADD EAX,EDX */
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
    wr8((c->r[0] + 0xffffffffu), (uint8_t)((uint8_t)c->r[1]));  /* 0071fba5 MOV byte ptr [EAX + -0x1],CL */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[0]));  /* 0071fba8 MOV dword ptr [ESP + 0x78],EAX */
    c->r[1] = (c->r[4] + 0xa0u);  /* 0071fbac LEA ECX,dword ptr [ESP + 0xa0] */
    {   /* 0071fbb3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0071fbb4 MOV ECX,EAX */
    wr8((c->r[4] + 0xf0u), (uint8_t)(0x7u));  /* 0071fbb6 MOV byte ptr [ESP + 0xf0],0x7 */
    {   /* 0071fbbe CALL 0x71aa50 */
        c->r[4] -= 4; wr32(c->r[4], 0x71fbc3u);
        recomp_call(c, 0x71aa50u);
    }
    c->eip = 0x71fbbeu; recomp_jump(c, 0x71fbc3u); return;
}
__attribute__((noinline)) void fn_0071fbc3(X86 *RECOMP_CTX c) {
    {   /* 0071fbc3 ADD ESI,0x368 */
        uint32_t a_ = c->r[6], b_ = 0x368u;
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
    {   /* 0071fbc9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071fbca MOV ECX,ESI */
    wr8((c->r[4] + 0xf0u), (uint8_t)((uint8_t)c->r[3]));  /* 0071fbcc MOV byte ptr [ESP + 0xf0],BL */
    {   /* 0071fbd3 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x71fbd8u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x71fbd3u; recomp_jump(c, 0x71fbd8u); return;
}
__attribute__((noinline)) void fn_0071fbd8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x80u));  /* 0071fbd8 MOV EDX,dword ptr [ESP + 0x80] */
    c->r[6] = rd32(c->r[6]);  /* 0071fbdf MOV ESI,dword ptr [ESI] */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[2]));  /* 0071fbe1 MOV dword ptr [ESP + 0x64],EDX */
    wr32((c->r[4] + 0x60u), (uint32_t)(0x0u));  /* 0071fbe5 MOV dword ptr [ESP + 0x60],0x0 */
    wr32((c->r[4] + 0x68u), (uint32_t)(0x0u));  /* 0071fbed MOV dword ptr [ESP + 0x68],0x0 */
    wr32((c->r[4] + 0x6cu), (uint32_t)(0x0u));  /* 0071fbf5 MOV dword ptr [ESP + 0x6c],0x0 */
    {   /* 0071fbfd MOVAPS XMM0,xmmword ptr [ESP + 0x60] */
        uint32_t s0_ = rd32((c->r[4] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x60u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = (c->r[4] + 0xa0u);  /* 0071fc02 LEA ECX,dword ptr [ESP + 0xa0] */
    {   /* 0071fc09 MOVAPS xmmword ptr [ESI + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x40u) + 0u, s0_);
        wr32((c->r[6] + 0x40u) + 4u, s1_);
        wr32((c->r[6] + 0x40u) + 8u, s2_);
        wr32((c->r[6] + 0x40u) + 12u, s3_);
    }
    wr32((c->r[4] + 0xecu), (uint32_t)(0xffffffffu));  /* 0071fc0d MOV dword ptr [ESP + 0xec],0xffffffff */
    {   /* 0071fc18 CALL 0x5284e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71fc1du);
        recomp_call(c, 0x5284e0u);
    }
    c->eip = 0x71fc18u; recomp_jump(c, 0x71fc1du); return;
}
__attribute__((noinline)) void fn_0071fc1d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xe4u));  /* 0071fc1d MOV ECX,dword ptr [ESP + 0xe4] */
    {   /* 0071fc24 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0071fc25 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0071fc26 MOV dword ptr FS:[0x0],ECX */
    {   /* 0071fc2d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0071fc2e MOV ESP,EBP */
    {   /* 0071fc30 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0071fc31 RET 0x4 */
}
__attribute__((noinline)) void fn_0071fc40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0071fc40 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0071fc46 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071fc48 PUSH 0x988cbb */
        uint32_t v_ = 0x988cbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071fc4d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0071fc4e MOV dword ptr FS:[0x0],ESP */
    {   /* 0071fc55 SUB ESP,0x114 */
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
    {   /* 0071fc5b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071fc5c XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071fc5e CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x71fc60u; recomp_jump(c, 0x71fc70u); return; }  /* 0071fc60 JE 0x71fc70 */
    c->eip = 0x71fc60u; recomp_jump(c, 0x71fc62u); return;
}
__attribute__((noinline)) void fn_0071fc62(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0071fc62 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0071fc65 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x71fc67u; recomp_jump(c, 0x71fc70u); return; }  /* 0071fc67 JE 0x71fc70 */
    c->eip = 0x71fc67u; recomp_jump(c, 0x71fc69u); return;
}
__attribute__((noinline)) void fn_0071fc69(X86 *RECOMP_CTX c) {
    {   /* 0071fc69 CALL 0x61bbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71fc6eu);
        recomp_call(c, 0x61bbc0u);
    }
    c->eip = 0x71fc69u; recomp_jump(c, 0x71fc6eu); return;
}
__attribute__((noinline)) void fn_0071fc6e(X86 *RECOMP_CTX c) {
    c->eip = 0x71fc6eu; recomp_jump(c, 0x71fc72u); return;  /* 0071fc6e JMP 0x71fc72 */
}
__attribute__((noinline)) void fn_0071fc70(X86 *RECOMP_CTX c) {
    {   /* 0071fc70 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71fc70u; recomp_jump(c, 0x71fc72u); return;
}
__attribute__((noinline)) void fn_0071fc72(X86 *RECOMP_CTX c) {
    {   /* 0071fc72 CMP dword ptr [EAX + 0x8],EBX */
        uint32_t ad_ = (c->r[0] + 0x8u);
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
    if (c->eflags_zf) { c->eip = 0x71fc75u; recomp_jump(c, 0x71fcfau); return; }  /* 0071fc75 JE 0x71fcfa */
    c->eip = 0x71fc75u; recomp_jump(c, 0x71fc7bu); return;
}
__attribute__((noinline)) void fn_0071fc7b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 0071fc7b LEA ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x4u), (uint32_t)(0xa124a4u));  /* 0071fc7f MOV dword ptr [ESP + 0x4],0xa124a4 */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0071fc87 MOV dword ptr [ESP + 0xc],ECX */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x80000010u));  /* 0071fc8b MOV dword ptr [ESP + 0x14],0x80000010 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0071fc93 MOV dword ptr [ESP + 0x10],EBX */
    wr8((c->r[4] + 0x8u), (uint8_t)((uint8_t)c->r[3]));  /* 0071fc97 MOV byte ptr [ESP + 0x8],BL */
    c->r[2] = rd32(c->r[0]);  /* 0071fc9b MOV EDX,dword ptr [EAX] */
    c->r[1] = (c->r[4] + 0x4u);  /* 0071fc9d LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 0071fca1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0071fca2 MOV ECX,EAX */
    wr32((c->r[4] + 0x124u), (uint32_t)(c->r[3]));  /* 0071fca4 MOV dword ptr [ESP + 0x124],EBX */
    {   /* 0071fcab CALL dword ptr [EDX + 0x38] */
        uint32_t t_ = rd32((c->r[2] + 0x38u));
        c->r[4] -= 4; wr32(c->r[4], 0x71fcaeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71fcabu; recomp_jump(c, 0x71fcaeu); return;
}
__attribute__((noinline)) void fn_0071fcae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0071fcae MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0071fcb2 CMP EAX,EBX */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x71fcb4u; recomp_jump(c, 0x71fce6u); return; }  /* 0071fcb4 JLE 0x71fce6 */
    c->eip = 0x71fcb4u; recomp_jump(c, 0x71fcb6u); return;
}
__attribute__((noinline)) void fn_0071fcb6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0071fcb6 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0071fcba ADD ECX,0x8 */
        uint32_t a_ = c->r[1], b_ = 0x8u;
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
    c->r[2] = c->r[0];  /* 0071fcbd MOV EDX,EAX */
    ;  /* 0071fcbf NOP */
    c->eip = 0x71fcbfu; recomp_jump(c, 0x71fcc0u); return;
}
__attribute__((noinline)) void fn_0071fcc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0071fcc0 MOV EAX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0071fcc2 MOV EAX,dword ptr [EAX + 0x1c] */
    {   /* 0071fcc5 AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071fcc8 ADD EAX,-0x4 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffcu;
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
    {   /* 0071fccb CMP EAX,0xd */
        uint32_t a_ = c->r[0], b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x71fcceu; recomp_jump(c, 0x71fcdeu); return; }  /* 0071fcce JA 0x71fcde */
    c->eip = 0x71fcceu; recomp_jump(c, 0x71fcd0u); return;
}
__attribute__((noinline)) void fn_0071fcd0(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x71fd1cu)));  /* 0071fcd0 MOVZX EAX,byte ptr [EAX + 0x71fd1c] */
    {   /* 0071fcd7 JMP dword ptr [EAX*0x4 + 0x71fd14] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x71fd14u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0071fcde(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0071fcde MOV BL,0x1 */
    c->eip = 0x71fcdeu; recomp_jump(c, 0x71fce0u); return;
}
__attribute__((noinline)) void fn_0071fce0(X86 *RECOMP_CTX c) {
    {   /* 0071fce0 ADD ECX,0x10 */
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
    {   /* 0071fce3 DEC EDX */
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
    if (!c->eflags_zf) { c->eip = 0x71fce4u; recomp_jump(c, 0x71fcc0u); return; }  /* 0071fce4 JNE 0x71fcc0 */
    c->eip = 0x71fce4u; recomp_jump(c, 0x71fce6u); return;
}
__attribute__((noinline)) void fn_0071fce6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x4u);  /* 0071fce6 LEA ECX,dword ptr [ESP + 0x4] */
    wr32((c->r[4] + 0x120u), (uint32_t)(0xffffffffu));  /* 0071fcea MOV dword ptr [ESP + 0x120],0xffffffff */
    {   /* 0071fcf5 CALL 0x52c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x71fcfau);
        recomp_call(c, 0x52c080u);
    }
    c->eip = 0x71fcf5u; recomp_jump(c, 0x71fcfau); return;
}
__attribute__((noinline)) void fn_0071fcfa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x118u));  /* 0071fcfa MOV ECX,dword ptr [ESP + 0x118] */
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0071fd01 MOV AL,BL */
    {   /* 0071fd03 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0071fd04 MOV dword ptr FS:[0x0],ECX */
    {   /* 0071fd0b ADD ESP,0x120 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0071fd11 RET */
}
__attribute__((noinline)) void fn_0071fd30(X86 *RECOMP_CTX c) {
    {   /* 0071fd30 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0071fd31 MOV EBP,ESP */
    {   /* 0071fd33 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071fd36 SUB ESP,0x144 */
        uint32_t a_ = c->r[4], b_ = 0x144u;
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
    fpush(c, (double)rdf32(0xa60f94u));  /* 0071fd3c FLD float ptr [0xa60f94] */
    {   /* 0071fd42 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071fd43 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0071fd44 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x1f4u));  /* 0071fd46 MOV EAX,dword ptr [ESI + 0x1f4] */
    {   /* 0071fd4c AND EAX,0xffffff1f */
        uint32_t r_ = (c->r[0] & 0xffffff1fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071fd51 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0071fd52 MOV EDI,dword ptr [EBP + 0x8] */
    wr32((c->r[6] + 0x1f4u), (uint32_t)(c->r[0]));  /* 0071fd55 MOV dword ptr [ESI + 0x1f4],EAX */
    fpush(c, (double)rdf32(c->r[7]));  /* 0071fd5b FLD float ptr [EDI] */
    {   /* 0071fd5d FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    wr32((c->r[4] + 0x6cu), (uint32_t)(0x0u));  /* 0071fd5f MOV dword ptr [ESP + 0x6c],0x0 */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071fd67 FNSTSW AX */
    {   /* 0071fd69 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x71fd6cu; recomp_jump(c, 0x720e41u); return; }  /* 0071fd6c JNP 0x720e41 */
    c->eip = 0x71fd6cu; recomp_jump(c, 0x71fd72u); return;
}
__attribute__((noinline)) void fn_0071fd72(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0071fd72 MOV EAX,dword ptr [ESI] */
    {   /* 0071fd74 CALL dword ptr [EAX + 0x58] */
        uint32_t t_ = rd32((c->r[0] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x71fd77u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71fd74u; recomp_jump(c, 0x71fd77u); return;
}
__attribute__((noinline)) void fn_0071fd77(X86 *RECOMP_CTX c) {
    {   /* 0071fd77 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71fd79u; recomp_jump(c, 0x720e41u); return; }  /* 0071fd79 JE 0x720e41 */
    c->eip = 0x71fd79u; recomp_jump(c, 0x71fd7fu); return;
}
__attribute__((noinline)) void fn_0071fd7f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0071fd7f MOV ECX,dword ptr [EDI] */
    {   /* 0071fd81 PUSH 0x3c23d70a */
        uint32_t v_ = 0x3c23d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[7] + 0x10u);  /* 0071fd86 LEA EBX,dword ptr [EDI + 0x10] */
    {   /* 0071fd89 PUSH 0xb482d0 */
        uint32_t v_ = 0xb482d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071fd8e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[1]));  /* 0071fd8f MOV dword ptr [ESP + 0x54],ECX */
    {   /* 0071fd93 CALL 0x718eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71fd98u);
        recomp_call(c, 0x718eb0u);
    }
    c->eip = 0x71fd93u; recomp_jump(c, 0x71fd98u); return;
}
__attribute__((noinline)) void fn_0071fd98(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x27u), (uint8_t)((uint8_t)c->r[0]));  /* 0071fd98 MOV byte ptr [ESP + 0x27],AL */
    c->r[0] = rd32((c->r[6] + 0x1f4u));  /* 0071fd9c MOV EAX,dword ptr [ESI + 0x1f4] */
    c->r[1] = c->r[0];  /* 0071fda2 MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x13u);  /* 0071fda4 SHR ECX,0x13 */
    {   /* 0071fda7 AND CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x4au), (uint8_t)((uint8_t)c->r[1]));  /* 0071fdaa MOV byte ptr [ESP + 0x4a],CL */
    c->r[1] = c->r[0];  /* 0071fdae MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x14u);  /* 0071fdb0 SHR ECX,0x14 */
    {   /* 0071fdb3 ADD ESP,0xc */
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
    {   /* 0071fdb6 AND CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x1au), (uint8_t)(0x0u));  /* 0071fdb9 MOV byte ptr [ESP + 0x1a],0x0 */
    wr8((c->r[4] + 0x3fu), (uint8_t)((uint8_t)c->r[1]));  /* 0071fdbe MOV byte ptr [ESP + 0x3f],CL */
    if (!c->eflags_zf) { c->eip = 0x71fdc2u; recomp_jump(c, 0x71fde7u); return; }  /* 0071fdc2 JNE 0x71fde7 */
    c->eip = 0x71fdc2u; recomp_jump(c, 0x71fdc4u); return;
}
__attribute__((noinline)) void fn_0071fdc4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x3eu))) & 0xffu);  /* 0071fdc4 MOV CL,byte ptr [ESP + 0x3e] */
    {   /* 0071fdc8 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71fdcau; recomp_jump(c, 0x71fde7u); return; }  /* 0071fdca JNE 0x71fde7 */
    c->eip = 0x71fdcau; recomp_jump(c, 0x71fdccu); return;
}
bool unit_0071d4d8(X86* c, uint32_t va) {
    switch (va) {
    case 0x71d4d8: fn_0071d4d8(c); return true;
    case 0x71d4f0: fn_0071d4f0(c); return true;
    case 0x71d511: fn_0071d511(c); return true;
    case 0x71d51b: fn_0071d51b(c); return true;
    case 0x71d524: fn_0071d524(c); return true;
    case 0x71d532: fn_0071d532(c); return true;
    case 0x71d538: fn_0071d538(c); return true;
    case 0x71d540: fn_0071d540(c); return true;
    case 0x71d547: fn_0071d547(c); return true;
    case 0x71d551: fn_0071d551(c); return true;
    case 0x71d55a: fn_0071d55a(c); return true;
    case 0x71d562: fn_0071d562(c); return true;
    case 0x71d56d: fn_0071d56d(c); return true;
    case 0x71d572: fn_0071d572(c); return true;
    case 0x71d57a: fn_0071d57a(c); return true;
    case 0x71d581: fn_0071d581(c); return true;
    case 0x71d589: fn_0071d589(c); return true;
    case 0x71d593: fn_0071d593(c); return true;
    case 0x71d5a2: fn_0071d5a2(c); return true;
    case 0x71d5aa: fn_0071d5aa(c); return true;
    case 0x71d5ac: fn_0071d5ac(c); return true;
    case 0x71d5c1: fn_0071d5c1(c); return true;
    case 0x71d5cd: fn_0071d5cd(c); return true;
    case 0x71d5f2: fn_0071d5f2(c); return true;
    case 0x71d644: fn_0071d644(c); return true;
    case 0x71d658: fn_0071d658(c); return true;
    case 0x71d662: fn_0071d662(c); return true;
    case 0x71d675: fn_0071d675(c); return true;
    case 0x71d67c: fn_0071d67c(c); return true;
    case 0x71d67e: fn_0071d67e(c); return true;
    case 0x71d680: fn_0071d680(c); return true;
    case 0x71d693: fn_0071d693(c); return true;
    case 0x71d69d: fn_0071d69d(c); return true;
    case 0x71d6b0: fn_0071d6b0(c); return true;
    case 0x71d6b7: fn_0071d6b7(c); return true;
    case 0x71d6b9: fn_0071d6b9(c); return true;
    case 0x71d6bb: fn_0071d6bb(c); return true;
    case 0x71d6d3: fn_0071d6d3(c); return true;
    case 0x71d6dd: fn_0071d6dd(c); return true;
    case 0x71d6ec: fn_0071d6ec(c); return true;
    case 0x71d6f3: fn_0071d6f3(c); return true;
    case 0x71d6f5: fn_0071d6f5(c); return true;
    case 0x71d6f7: fn_0071d6f7(c); return true;
    case 0x71d70a: fn_0071d70a(c); return true;
    case 0x71d72e: fn_0071d72e(c); return true;
    case 0x71d73b: fn_0071d73b(c); return true;
    case 0x71d745: fn_0071d745(c); return true;
    case 0x71d758: fn_0071d758(c); return true;
    case 0x71d75f: fn_0071d75f(c); return true;
    case 0x71d761: fn_0071d761(c); return true;
    case 0x71d763: fn_0071d763(c); return true;
    case 0x71d7e4: fn_0071d7e4(c); return true;
    case 0x71d7eb: fn_0071d7eb(c); return true;
    case 0x71d7f6: fn_0071d7f6(c); return true;
    case 0x71d7fd: fn_0071d7fd(c); return true;
    case 0x71d807: fn_0071d807(c); return true;
    case 0x71d80a: fn_0071d80a(c); return true;
    case 0x71d80d: fn_0071d80d(c); return true;
    case 0x71d817: fn_0071d817(c); return true;
    case 0x71d818: fn_0071d818(c); return true;
    case 0x71d830: fn_0071d830(c); return true;
    case 0x71d839: fn_0071d839(c); return true;
    case 0x71d83d: fn_0071d83d(c); return true;
    case 0x71d847: fn_0071d847(c); return true;
    case 0x71d855: fn_0071d855(c); return true;
    case 0x71d85d: fn_0071d85d(c); return true;
    case 0x71d86a: fn_0071d86a(c); return true;
    case 0x71d86e: fn_0071d86e(c); return true;
    case 0x71d872: fn_0071d872(c); return true;
    case 0x71d87a: fn_0071d87a(c); return true;
    case 0x71d87b: fn_0071d87b(c); return true;
    case 0x71d890: fn_0071d890(c); return true;
    case 0x71d8a9: fn_0071d8a9(c); return true;
    case 0x71d8ba: fn_0071d8ba(c); return true;
    case 0x71d8d1: fn_0071d8d1(c); return true;
    case 0x71d8e1: fn_0071d8e1(c); return true;
    case 0x71d908: fn_0071d908(c); return true;
    case 0x71d916: fn_0071d916(c); return true;
    case 0x71d92f: fn_0071d92f(c); return true;
    case 0x71d942: fn_0071d942(c); return true;
    case 0x71d950: fn_0071d950(c); return true;
    case 0x71d969: fn_0071d969(c); return true;
    case 0x71d982: fn_0071d982(c); return true;
    case 0x71d99f: fn_0071d99f(c); return true;
    case 0x71d9b4: fn_0071d9b4(c); return true;
    case 0x71d9bc: fn_0071d9bc(c); return true;
    case 0x71d9d1: fn_0071d9d1(c); return true;
    case 0x71d9d9: fn_0071d9d9(c); return true;
    case 0x71d9e1: fn_0071d9e1(c); return true;
    case 0x71d9f8: fn_0071d9f8(c); return true;
    case 0x71da0b: fn_0071da0b(c); return true;
    case 0x71da15: fn_0071da15(c); return true;
    case 0x71da2c: fn_0071da2c(c); return true;
    case 0x71da2e: fn_0071da2e(c); return true;
    case 0x71da40: fn_0071da40(c); return true;
    case 0x71da99: fn_0071da99(c); return true;
    case 0x71da9f: fn_0071da9f(c); return true;
    case 0x71dac7: fn_0071dac7(c); return true;
    case 0x71dace: fn_0071dace(c); return true;
    case 0x71dad3: fn_0071dad3(c); return true;
    case 0x71daee: fn_0071daee(c); return true;
    case 0x71dafc: fn_0071dafc(c); return true;
    case 0x71db04: fn_0071db04(c); return true;
    case 0x71db0f: fn_0071db0f(c); return true;
    case 0x71db14: fn_0071db14(c); return true;
    case 0x71db20: fn_0071db20(c); return true;
    case 0x71db2e: fn_0071db2e(c); return true;
    case 0x71db39: fn_0071db39(c); return true;
    case 0x71db40: fn_0071db40(c); return true;
    case 0x71db49: fn_0071db49(c); return true;
    case 0x71db50: fn_0071db50(c); return true;
    case 0x71db59: fn_0071db59(c); return true;
    case 0x71db67: fn_0071db67(c); return true;
    case 0x71db6e: fn_0071db6e(c); return true;
    case 0x71db77: fn_0071db77(c); return true;
    case 0x71dbc7: fn_0071dbc7(c); return true;
    case 0x71dbd5: fn_0071dbd5(c); return true;
    case 0x71dbdc: fn_0071dbdc(c); return true;
    case 0x71dbe5: fn_0071dbe5(c); return true;
    case 0x71dc34: fn_0071dc34(c); return true;
    case 0x71dc68: fn_0071dc68(c); return true;
    case 0x71dc87: fn_0071dc87(c); return true;
    case 0x71dc89: fn_0071dc89(c); return true;
    case 0x71dc9f: fn_0071dc9f(c); return true;
    case 0x71dca0: fn_0071dca0(c); return true;
    case 0x71dcdc: fn_0071dcdc(c); return true;
    case 0x71dce3: fn_0071dce3(c); return true;
    case 0x71dce5: fn_0071dce5(c); return true;
    case 0x71dd27: fn_0071dd27(c); return true;
    case 0x71dd3f: fn_0071dd3f(c); return true;
    case 0x71dd49: fn_0071dd49(c); return true;
    case 0x71dd52: fn_0071dd52(c); return true;
    case 0x71dd5f: fn_0071dd5f(c); return true;
    case 0x71dd72: fn_0071dd72(c); return true;
    case 0x71ddc5: fn_0071ddc5(c); return true;
    case 0x71de2c: fn_0071de2c(c); return true;
    case 0x71de46: fn_0071de46(c); return true;
    case 0x71de4c: fn_0071de4c(c); return true;
    case 0x71de5b: fn_0071de5b(c); return true;
    case 0x71de73: fn_0071de73(c); return true;
    case 0x71de84: fn_0071de84(c); return true;
    case 0x71de90: fn_0071de90(c); return true;
    case 0x71de9b: fn_0071de9b(c); return true;
    case 0x71df3b: fn_0071df3b(c); return true;
    case 0x71df40: fn_0071df40(c); return true;
    case 0x71df4b: fn_0071df4b(c); return true;
    case 0x71df55: fn_0071df55(c); return true;
    case 0x71df60: fn_0071df60(c); return true;
    case 0x71df66: fn_0071df66(c); return true;
    case 0x71df6d: fn_0071df6d(c); return true;
    case 0x71df6f: fn_0071df6f(c); return true;
    case 0x71df77: fn_0071df77(c); return true;
    case 0x71df80: fn_0071df80(c); return true;
    case 0x71dfb3: fn_0071dfb3(c); return true;
    case 0x71dfce: fn_0071dfce(c); return true;
    case 0x71dfed: fn_0071dfed(c); return true;
    case 0x71e005: fn_0071e005(c); return true;
    case 0x71e01d: fn_0071e01d(c); return true;
    case 0x71e026: fn_0071e026(c); return true;
    case 0x71e02b: fn_0071e02b(c); return true;
    case 0x71e02d: fn_0071e02d(c); return true;
    case 0x71e031: fn_0071e031(c); return true;
    case 0x71e039: fn_0071e039(c); return true;
    case 0x71e040: fn_0071e040(c); return true;
    case 0x71e045: fn_0071e045(c); return true;
    case 0x71e04e: fn_0071e04e(c); return true;
    case 0x71e057: fn_0071e057(c); return true;
    case 0x71e069: fn_0071e069(c); return true;
    case 0x71e06e: fn_0071e06e(c); return true;
    case 0x71e080: fn_0071e080(c); return true;
    case 0x71e085: fn_0071e085(c); return true;
    case 0x71e08e: fn_0071e08e(c); return true;
    case 0x71e0b5: fn_0071e0b5(c); return true;
    case 0x71e0c8: fn_0071e0c8(c); return true;
    case 0x71e11b: fn_0071e11b(c); return true;
    case 0x71e122: fn_0071e122(c); return true;
    case 0x71e132: fn_0071e132(c); return true;
    case 0x71e145: fn_0071e145(c); return true;
    case 0x71e161: fn_0071e161(c); return true;
    case 0x71e167: fn_0071e167(c); return true;
    case 0x71e17f: fn_0071e17f(c); return true;
    case 0x71e1a3: fn_0071e1a3(c); return true;
    case 0x71e1bb: fn_0071e1bb(c); return true;
    case 0x71e1c7: fn_0071e1c7(c); return true;
    case 0x71e1d5: fn_0071e1d5(c); return true;
    case 0x71e1e1: fn_0071e1e1(c); return true;
    case 0x71e1e6: fn_0071e1e6(c); return true;
    case 0x71e1f2: fn_0071e1f2(c); return true;
    case 0x71e1f8: fn_0071e1f8(c); return true;
    case 0x71e233: fn_0071e233(c); return true;
    case 0x71e238: fn_0071e238(c); return true;
    case 0x71e244: fn_0071e244(c); return true;
    case 0x71e24e: fn_0071e24e(c); return true;
    case 0x71e254: fn_0071e254(c); return true;
    case 0x71e260: fn_0071e260(c); return true;
    case 0x71e26d: fn_0071e26d(c); return true;
    case 0x71e279: fn_0071e279(c); return true;
    case 0x71e2a1: fn_0071e2a1(c); return true;
    case 0x71e2ab: fn_0071e2ab(c); return true;
    case 0x71e2b7: fn_0071e2b7(c); return true;
    case 0x71e2c6: fn_0071e2c6(c); return true;
    case 0x71e31f: fn_0071e31f(c); return true;
    case 0x71e375: fn_0071e375(c); return true;
    case 0x71e379: fn_0071e379(c); return true;
    case 0x71e38e: fn_0071e38e(c); return true;
    case 0x71e39a: fn_0071e39a(c); return true;
    case 0x71e3b1: fn_0071e3b1(c); return true;
    case 0x71e3bd: fn_0071e3bd(c); return true;
    case 0x71e3c5: fn_0071e3c5(c); return true;
    case 0x71e3d0: fn_0071e3d0(c); return true;
    case 0x71e3dc: fn_0071e3dc(c); return true;
    case 0x71e3ed: fn_0071e3ed(c); return true;
    case 0x71e3f2: fn_0071e3f2(c); return true;
    case 0x71e408: fn_0071e408(c); return true;
    case 0x71e4b5: fn_0071e4b5(c); return true;
    case 0x71e4be: fn_0071e4be(c); return true;
    case 0x71e4ca: fn_0071e4ca(c); return true;
    case 0x71e4d8: fn_0071e4d8(c); return true;
    case 0x71e4e2: fn_0071e4e2(c); return true;
    case 0x71e4f3: fn_0071e4f3(c); return true;
    case 0x71e57e: fn_0071e57e(c); return true;
    case 0x71e586: fn_0071e586(c); return true;
    case 0x71e58d: fn_0071e58d(c); return true;
    case 0x71e5ba: fn_0071e5ba(c); return true;
    case 0x71e661: fn_0071e661(c); return true;
    case 0x71e6e4: fn_0071e6e4(c); return true;
    case 0x71e6ea: fn_0071e6ea(c); return true;
    case 0x71e6f0: fn_0071e6f0(c); return true;
    case 0x71e6ff: fn_0071e6ff(c); return true;
    case 0x71e715: fn_0071e715(c); return true;
    case 0x71e71c: fn_0071e71c(c); return true;
    case 0x71e746: fn_0071e746(c); return true;
    case 0x71e74e: fn_0071e74e(c); return true;
    case 0x71e759: fn_0071e759(c); return true;
    case 0x71e763: fn_0071e763(c); return true;
    case 0x71e76d: fn_0071e76d(c); return true;
    case 0x71e77a: fn_0071e77a(c); return true;
    case 0x71e78f: fn_0071e78f(c); return true;
    case 0x71e7a7: fn_0071e7a7(c); return true;
    case 0x71e7dd: fn_0071e7dd(c); return true;
    case 0x71e85b: fn_0071e85b(c); return true;
    case 0x71e8b0: fn_0071e8b0(c); return true;
    case 0x71e8b8: fn_0071e8b8(c); return true;
    case 0x71e8bf: fn_0071e8bf(c); return true;
    case 0x71e8c5: fn_0071e8c5(c); return true;
    case 0x71e8c8: fn_0071e8c8(c); return true;
    case 0x71e8d0: fn_0071e8d0(c); return true;
    case 0x71e8e2: fn_0071e8e2(c); return true;
    case 0x71e8e7: fn_0071e8e7(c); return true;
    case 0x71e8f2: fn_0071e8f2(c); return true;
    case 0x71e901: fn_0071e901(c); return true;
    case 0x71e906: fn_0071e906(c); return true;
    case 0x71e913: fn_0071e913(c); return true;
    case 0x71e918: fn_0071e918(c); return true;
    case 0x71e91a: fn_0071e91a(c); return true;
    case 0x71e91f: fn_0071e91f(c); return true;
    case 0x71e927: fn_0071e927(c); return true;
    case 0x71e92f: fn_0071e92f(c); return true;
    case 0x71e934: fn_0071e934(c); return true;
    case 0x71e940: fn_0071e940(c); return true;
    case 0x71e950: fn_0071e950(c); return true;
    case 0x71e980: fn_0071e980(c); return true;
    case 0x71e987: fn_0071e987(c); return true;
    case 0x71e98c: fn_0071e98c(c); return true;
    case 0x71e990: fn_0071e990(c); return true;
    case 0x71e992: fn_0071e992(c); return true;
    case 0x71e99b: fn_0071e99b(c); return true;
    case 0x71ea1b: fn_0071ea1b(c); return true;
    case 0x71ea50: fn_0071ea50(c); return true;
    case 0x71ea78: fn_0071ea78(c); return true;
    case 0x71ea83: fn_0071ea83(c); return true;
    case 0x71ea90: fn_0071ea90(c); return true;
    case 0x71eaa1: fn_0071eaa1(c); return true;
    case 0x71eaaf: fn_0071eaaf(c); return true;
    case 0x71eab4: fn_0071eab4(c); return true;
    case 0x71eab6: fn_0071eab6(c); return true;
    case 0x71eabb: fn_0071eabb(c); return true;
    case 0x71eabd: fn_0071eabd(c); return true;
    case 0x71eac2: fn_0071eac2(c); return true;
    case 0x71ead1: fn_0071ead1(c); return true;
    case 0x71ead8: fn_0071ead8(c); return true;
    case 0x71eada: fn_0071eada(c); return true;
    case 0x71eade: fn_0071eade(c); return true;
    case 0x71eae4: fn_0071eae4(c); return true;
    case 0x71eaf0: fn_0071eaf0(c); return true;
    case 0x71eb03: fn_0071eb03(c); return true;
    case 0x71eb50: fn_0071eb50(c); return true;
    case 0x71eb60: fn_0071eb60(c); return true;
    case 0x71eb79: fn_0071eb79(c); return true;
    case 0x71eb7f: fn_0071eb7f(c); return true;
    case 0x71eb81: fn_0071eb81(c); return true;
    case 0x71eb92: fn_0071eb92(c); return true;
    case 0x71eb9e: fn_0071eb9e(c); return true;
    case 0x71eba6: fn_0071eba6(c); return true;
    case 0x71ebb9: fn_0071ebb9(c); return true;
    case 0x71ebc2: fn_0071ebc2(c); return true;
    case 0x71ebd7: fn_0071ebd7(c); return true;
    case 0x71ebeb: fn_0071ebeb(c); return true;
    case 0x71ebf0: fn_0071ebf0(c); return true;
    case 0x71ec09: fn_0071ec09(c); return true;
    case 0x71ec1a: fn_0071ec1a(c); return true;
    case 0x71ec27: fn_0071ec27(c); return true;
    case 0x71ec34: fn_0071ec34(c); return true;
    case 0x71ec3c: fn_0071ec3c(c); return true;
    case 0x71ec3f: fn_0071ec3f(c); return true;
    case 0x71ec46: fn_0071ec46(c); return true;
    case 0x71ec4b: fn_0071ec4b(c); return true;
    case 0x71ec51: fn_0071ec51(c); return true;
    case 0x71ec70: fn_0071ec70(c); return true;
    case 0x71ec85: fn_0071ec85(c); return true;
    case 0x71ec91: fn_0071ec91(c); return true;
    case 0x71eca6: fn_0071eca6(c); return true;
    case 0x71ecbc: fn_0071ecbc(c); return true;
    case 0x71ecc3: fn_0071ecc3(c); return true;
    case 0x71ecc8: fn_0071ecc8(c); return true;
    case 0x71ecd7: fn_0071ecd7(c); return true;
    case 0x71ecdc: fn_0071ecdc(c); return true;
    case 0x71ed00: fn_0071ed00(c); return true;
    case 0x71ed0f: fn_0071ed0f(c); return true;
    case 0x71ed16: fn_0071ed16(c); return true;
    case 0x71ed25: fn_0071ed25(c); return true;
    case 0x71ed2c: fn_0071ed2c(c); return true;
    case 0x71ed31: fn_0071ed31(c); return true;
    case 0x71ed37: fn_0071ed37(c); return true;
    case 0x71ed48: fn_0071ed48(c); return true;
    case 0x71ed59: fn_0071ed59(c); return true;
    case 0x71ed64: fn_0071ed64(c); return true;
    case 0x71ed6c: fn_0071ed6c(c); return true;
    case 0x71ed76: fn_0071ed76(c); return true;
    case 0x71ed87: fn_0071ed87(c); return true;
    case 0x71ed98: fn_0071ed98(c); return true;
    case 0x71ed9a: fn_0071ed9a(c); return true;
    case 0x71edb0: fn_0071edb0(c); return true;
    case 0x71edeb: fn_0071edeb(c); return true;
    case 0x71edfb: fn_0071edfb(c); return true;
    case 0x71ee42: fn_0071ee42(c); return true;
    case 0x71ee74: fn_0071ee74(c); return true;
    case 0x71ee7b: fn_0071ee7b(c); return true;
    case 0x71ee82: fn_0071ee82(c); return true;
    case 0x71ee9a: fn_0071ee9a(c); return true;
    case 0x71eea1: fn_0071eea1(c); return true;
    case 0x71eeae: fn_0071eeae(c); return true;
    case 0x71eeb7: fn_0071eeb7(c); return true;
    case 0x71eec1: fn_0071eec1(c); return true;
    case 0x71eed0: fn_0071eed0(c); return true;
    case 0x71eedf: fn_0071eedf(c); return true;
    case 0x71eeeb: fn_0071eeeb(c); return true;
    case 0x71eeef: fn_0071eeef(c); return true;
    case 0x71eefb: fn_0071eefb(c); return true;
    case 0x71ef0f: fn_0071ef0f(c); return true;
    case 0x71ef26: fn_0071ef26(c); return true;
    case 0x71ef32: fn_0071ef32(c); return true;
    case 0x71ef69: fn_0071ef69(c); return true;
    case 0x71ef80: fn_0071ef80(c); return true;
    case 0x71ef89: fn_0071ef89(c); return true;
    case 0x71ef90: fn_0071ef90(c); return true;
    case 0x71ef95: fn_0071ef95(c); return true;
    case 0x71ef97: fn_0071ef97(c); return true;
    case 0x71ef99: fn_0071ef99(c); return true;
    case 0x71efa0: fn_0071efa0(c); return true;
    case 0x71efa8: fn_0071efa8(c); return true;
    case 0x71efaa: fn_0071efaa(c); return true;
    case 0x71efb6: fn_0071efb6(c); return true;
    case 0x71efba: fn_0071efba(c); return true;
    case 0x71efc1: fn_0071efc1(c); return true;
    case 0x71efc8: fn_0071efc8(c); return true;
    case 0x71efd2: fn_0071efd2(c); return true;
    case 0x71efd7: fn_0071efd7(c); return true;
    case 0x71efe1: fn_0071efe1(c); return true;
    case 0x71efe6: fn_0071efe6(c); return true;
    case 0x71efed: fn_0071efed(c); return true;
    case 0x71eff1: fn_0071eff1(c); return true;
    case 0x71eff8: fn_0071eff8(c); return true;
    case 0x71effd: fn_0071effd(c); return true;
    case 0x71f004: fn_0071f004(c); return true;
    case 0x71f00c: fn_0071f00c(c); return true;
    case 0x71f016: fn_0071f016(c); return true;
    case 0x71f01f: fn_0071f01f(c); return true;
    case 0x71f02c: fn_0071f02c(c); return true;
    case 0x71f038: fn_0071f038(c); return true;
    case 0x71f044: fn_0071f044(c); return true;
    case 0x71f04d: fn_0071f04d(c); return true;
    case 0x71f059: fn_0071f059(c); return true;
    case 0x71f072: fn_0071f072(c); return true;
    case 0x71f07e: fn_0071f07e(c); return true;
    case 0x71f088: fn_0071f088(c); return true;
    case 0x71f08e: fn_0071f08e(c); return true;
    case 0x71f0a0: fn_0071f0a0(c); return true;
    case 0x71f0df: fn_0071f0df(c); return true;
    case 0x71f10c: fn_0071f10c(c); return true;
    case 0x71f11b: fn_0071f11b(c); return true;
    case 0x71f122: fn_0071f122(c); return true;
    case 0x71f126: fn_0071f126(c); return true;
    case 0x71f12d: fn_0071f12d(c); return true;
    case 0x71f132: fn_0071f132(c); return true;
    case 0x71f138: fn_0071f138(c); return true;
    case 0x71f156: fn_0071f156(c); return true;
    case 0x71f161: fn_0071f161(c); return true;
    case 0x71f16f: fn_0071f16f(c); return true;
    case 0x71f175: fn_0071f175(c); return true;
    case 0x71f17e: fn_0071f17e(c); return true;
    case 0x71f195: fn_0071f195(c); return true;
    case 0x71f1bd: fn_0071f1bd(c); return true;
    case 0x71f1df: fn_0071f1df(c); return true;
    case 0x71f1fe: fn_0071f1fe(c); return true;
    case 0x71f20f: fn_0071f20f(c); return true;
    case 0x71f220: fn_0071f220(c); return true;
    case 0x71f22a: fn_0071f22a(c); return true;
    case 0x71f232: fn_0071f232(c); return true;
    case 0x71f238: fn_0071f238(c); return true;
    case 0x71f25a: fn_0071f25a(c); return true;
    case 0x71f274: fn_0071f274(c); return true;
    case 0x71f299: fn_0071f299(c); return true;
    case 0x71f2a8: fn_0071f2a8(c); return true;
    case 0x71f2b5: fn_0071f2b5(c); return true;
    case 0x71f2b9: fn_0071f2b9(c); return true;
    case 0x71f2c6: fn_0071f2c6(c); return true;
    case 0x71f2e9: fn_0071f2e9(c); return true;
    case 0x71f302: fn_0071f302(c); return true;
    case 0x71f310: fn_0071f310(c); return true;
    case 0x71f31c: fn_0071f31c(c); return true;
    case 0x71f350: fn_0071f350(c); return true;
    case 0x71f369: fn_0071f369(c); return true;
    case 0x71f377: fn_0071f377(c); return true;
    case 0x71f383: fn_0071f383(c); return true;
    case 0x71f3b5: fn_0071f3b5(c); return true;
    case 0x71f3d2: fn_0071f3d2(c); return true;
    case 0x71f416: fn_0071f416(c); return true;
    case 0x71f423: fn_0071f423(c); return true;
    case 0x71f454: fn_0071f454(c); return true;
    case 0x71f46a: fn_0071f46a(c); return true;
    case 0x71f480: fn_0071f480(c); return true;
    case 0x71f486: fn_0071f486(c); return true;
    case 0x71f48a: fn_0071f48a(c); return true;
    case 0x71f55e: fn_0071f55e(c); return true;
    case 0x71f571: fn_0071f571(c); return true;
    case 0x71f593: fn_0071f593(c); return true;
    case 0x71f597: fn_0071f597(c); return true;
    case 0x71f599: fn_0071f599(c); return true;
    case 0x71f5eb: fn_0071f5eb(c); return true;
    case 0x71f5fe: fn_0071f5fe(c); return true;
    case 0x71f61d: fn_0071f61d(c); return true;
    case 0x71f623: fn_0071f623(c); return true;
    case 0x71f627: fn_0071f627(c); return true;
    case 0x71f637: fn_0071f637(c); return true;
    case 0x71f63c: fn_0071f63c(c); return true;
    case 0x71f63e: fn_0071f63e(c); return true;
    case 0x71f650: fn_0071f650(c); return true;
    case 0x71f65c: fn_0071f65c(c); return true;
    case 0x71f65f: fn_0071f65f(c); return true;
    case 0x71f677: fn_0071f677(c); return true;
    case 0x71f67c: fn_0071f67c(c); return true;
    case 0x71f67e: fn_0071f67e(c); return true;
    case 0x71f68f: fn_0071f68f(c); return true;
    case 0x71f69b: fn_0071f69b(c); return true;
    case 0x71f69e: fn_0071f69e(c); return true;
    case 0x71f6ba: fn_0071f6ba(c); return true;
    case 0x71f6bf: fn_0071f6bf(c); return true;
    case 0x71f6c1: fn_0071f6c1(c); return true;
    case 0x71f6d3: fn_0071f6d3(c); return true;
    case 0x71f6df: fn_0071f6df(c); return true;
    case 0x71f6e2: fn_0071f6e2(c); return true;
    case 0x71f708: fn_0071f708(c); return true;
    case 0x71f714: fn_0071f714(c); return true;
    case 0x71f717: fn_0071f717(c); return true;
    case 0x71f73d: fn_0071f73d(c); return true;
    case 0x71f749: fn_0071f749(c); return true;
    case 0x71f74c: fn_0071f74c(c); return true;
    case 0x71f772: fn_0071f772(c); return true;
    case 0x71f77e: fn_0071f77e(c); return true;
    case 0x71f781: fn_0071f781(c); return true;
    case 0x71f7ad: fn_0071f7ad(c); return true;
    case 0x71f7c0: fn_0071f7c0(c); return true;
    case 0x71f7cc: fn_0071f7cc(c); return true;
    case 0x71f7ce: fn_0071f7ce(c); return true;
    case 0x71f7d0: fn_0071f7d0(c); return true;
    case 0x71f7e2: fn_0071f7e2(c); return true;
    case 0x71f7e6: fn_0071f7e6(c); return true;
    case 0x71f7ec: fn_0071f7ec(c); return true;
    case 0x71f7f9: fn_0071f7f9(c); return true;
    case 0x71f80d: fn_0071f80d(c); return true;
    case 0x71f80f: fn_0071f80f(c); return true;
    case 0x71f879: fn_0071f879(c); return true;
    case 0x71f881: fn_0071f881(c); return true;
    case 0x71f885: fn_0071f885(c); return true;
    case 0x71f887: fn_0071f887(c); return true;
    case 0x71f88a: fn_0071f88a(c); return true;
    case 0x71f8bf: fn_0071f8bf(c); return true;
    case 0x71f902: fn_0071f902(c); return true;
    case 0x71f907: fn_0071f907(c); return true;
    case 0x71f909: fn_0071f909(c); return true;
    case 0x71f945: fn_0071f945(c); return true;
    case 0x71f95e: fn_0071f95e(c); return true;
    case 0x71f974: fn_0071f974(c); return true;
    case 0x71f98a: fn_0071f98a(c); return true;
    case 0x71f98c: fn_0071f98c(c); return true;
    case 0x71f98e: fn_0071f98e(c); return true;
    case 0x71f9a3: fn_0071f9a3(c); return true;
    case 0x71f9b1: fn_0071f9b1(c); return true;
    case 0x71f9c3: fn_0071f9c3(c); return true;
    case 0x71f9db: fn_0071f9db(c); return true;
    case 0x71f9e6: fn_0071f9e6(c); return true;
    case 0x71f9f0: fn_0071f9f0(c); return true;
    case 0x71f9f9: fn_0071f9f9(c); return true;
    case 0x71fa14: fn_0071fa14(c); return true;
    case 0x71fa22: fn_0071fa22(c); return true;
    case 0x71fa32: fn_0071fa32(c); return true;
    case 0x71fa34: fn_0071fa34(c); return true;
    case 0x71fa4f: fn_0071fa4f(c); return true;
    case 0x71fa58: fn_0071fa58(c); return true;
    case 0x71fa5e: fn_0071fa5e(c); return true;
    case 0x71fa9e: fn_0071fa9e(c); return true;
    case 0x71faa2: fn_0071faa2(c); return true;
    case 0x71faa8: fn_0071faa8(c); return true;
    case 0x71fab0: fn_0071fab0(c); return true;
    case 0x71fabe: fn_0071fabe(c); return true;
    case 0x71fb2a: fn_0071fb2a(c); return true;
    case 0x71fb30: fn_0071fb30(c); return true;
    case 0x71fb97: fn_0071fb97(c); return true;
    case 0x71fbc3: fn_0071fbc3(c); return true;
    case 0x71fbd8: fn_0071fbd8(c); return true;
    case 0x71fc1d: fn_0071fc1d(c); return true;
    case 0x71fc40: fn_0071fc40(c); return true;
    case 0x71fc62: fn_0071fc62(c); return true;
    case 0x71fc69: fn_0071fc69(c); return true;
    case 0x71fc6e: fn_0071fc6e(c); return true;
    case 0x71fc70: fn_0071fc70(c); return true;
    case 0x71fc72: fn_0071fc72(c); return true;
    case 0x71fc7b: fn_0071fc7b(c); return true;
    case 0x71fcae: fn_0071fcae(c); return true;
    case 0x71fcb6: fn_0071fcb6(c); return true;
    case 0x71fcc0: fn_0071fcc0(c); return true;
    case 0x71fcd0: fn_0071fcd0(c); return true;
    case 0x71fcde: fn_0071fcde(c); return true;
    case 0x71fce0: fn_0071fce0(c); return true;
    case 0x71fce6: fn_0071fce6(c); return true;
    case 0x71fcfa: fn_0071fcfa(c); return true;
    case 0x71fd30: fn_0071fd30(c); return true;
    case 0x71fd72: fn_0071fd72(c); return true;
    case 0x71fd77: fn_0071fd77(c); return true;
    case 0x71fd7f: fn_0071fd7f(c); return true;
    case 0x71fd98: fn_0071fd98(c); return true;
    case 0x71fdc4: fn_0071fdc4(c); return true;
    default: return false;
    }
}
