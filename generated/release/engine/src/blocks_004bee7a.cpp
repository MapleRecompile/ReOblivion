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
__attribute__((noinline)) void fn_008bee7a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 008bee7a MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 008bee7d ADD ESP,0x10 */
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
    {   /* 008bee80 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bee81 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008bee82 MOV ECX,ESI */
    {   /* 008bee84 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bee89u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8bee84u; recomp_jump(c, 0x8bee89u); return;
}
__attribute__((noinline)) void fn_008bee89(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 008bee89 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 008bee8d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bee8e CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bee93u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8bee8eu; recomp_jump(c, 0x8bee93u); return;
}
__attribute__((noinline)) void fn_008bee93(X86 *RECOMP_CTX c) {
    {   /* 008bee93 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 008bee96 MOV EDI,EAX */
    {   /* 008bee98 CMP EBX,dword ptr [EDI] */
        uint32_t a_ = c->r[3], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x8u));  /* 008bee9a MOV byte ptr [ESP + 0x24],0x8 */
    if (c->eflags_zf) { c->eip = 0x8bee9fu; recomp_jump(c, 0x8beebeu); return; }  /* 008bee9f JE 0x8beebe */
    c->eip = 0x8bee9fu; recomp_jump(c, 0x8beea1u); return;
}
__attribute__((noinline)) void fn_008beea1(X86 *RECOMP_CTX c) {
    {   /* 008beea1 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8beea3u; recomp_jump(c, 0x8beeb1u); return; }  /* 008beea3 JE 0x8beeb1 */
    c->eip = 0x8beea3u; recomp_jump(c, 0x8beea5u); return;
}
__attribute__((noinline)) void fn_008beea5(X86 *RECOMP_CTX c) {
    {   /* 008beea5 DEC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8beea8u; recomp_jump(c, 0x8beeb1u); return; }  /* 008beea8 JNE 0x8beeb1 */
    c->eip = 0x8beea8u; recomp_jump(c, 0x8beeaau); return;
}
__attribute__((noinline)) void fn_008beeaa(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 008beeaa MOV ECX,EBX */
    {   /* 008beeac CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8beeb1u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8beeacu; recomp_jump(c, 0x8beeb1u); return;
}
__attribute__((noinline)) void fn_008beeb1(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[7]);  /* 008beeb1 MOV EBX,dword ptr [EDI] */
    {   /* 008beeb3 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 008beeb5 MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x8beeb9u; recomp_jump(c, 0x8beebeu); return; }  /* 008beeb9 JE 0x8beebe */
    c->eip = 0x8beeb9u; recomp_jump(c, 0x8beebbu); return;
}
__attribute__((noinline)) void fn_008beebb(X86 *RECOMP_CTX c) {
    {   /* 008beebb INC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    c->eip = 0x8beebbu; recomp_jump(c, 0x8beebeu); return;
}
__attribute__((noinline)) void fn_008beebe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008beebe MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008beec2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008beec4 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8beec9u; recomp_jump(c, 0x8beee1u); return; }  /* 008beec9 JE 0x8beee1 */
    c->eip = 0x8beec9u; recomp_jump(c, 0x8beecbu); return;
}
__attribute__((noinline)) void fn_008beecb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008beecb MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008beece MOV ECX,EAX */
    {   /* 008beed0 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008beed3 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008beed4 MOV EDX,EDI */
    {   /* 008beed6 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008beed8 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8beedau; recomp_jump(c, 0x8beee1u); return; }  /* 008beeda JNE 0x8beee1 */
    c->eip = 0x8beedau; recomp_jump(c, 0x8beedcu); return;
}
__attribute__((noinline)) void fn_008beedc(X86 *RECOMP_CTX c) {
    {   /* 008beedc CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8beee1u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8beedcu; recomp_jump(c, 0x8beee1u); return;
}
__attribute__((noinline)) void fn_008beee1(X86 *RECOMP_CTX c) {
    {   /* 008beee1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008beee2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008beee4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008beee6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008beee7 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8beeecu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8beee7u; recomp_jump(c, 0x8beeecu); return;
}
__attribute__((noinline)) void fn_008beeec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 008beeec MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 008beeef ADD ESP,0x10 */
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
    {   /* 008beef2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008beef3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008beef4 MOV ECX,ESI */
    {   /* 008beef6 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8beefbu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8beef6u; recomp_jump(c, 0x8beefbu); return;
}
__attribute__((noinline)) void fn_008beefb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51590u);  /* 008beefb MOV EAX,dword ptr [0xb51590] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008bef00 MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008bef03 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bef05 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bef07u; recomp_jump(c, 0x8bef38u); return; }  /* 008bef07 JE 0x8bef38 */
    c->eip = 0x8bef07u; recomp_jump(c, 0x8bef09u); return;
}
__attribute__((noinline)) void fn_008bef09(X86 *RECOMP_CTX c) {
    {   /* 008bef09 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bef0bu; recomp_jump(c, 0x8bef27u); return; }  /* 008bef0b JE 0x8bef27 */
    c->eip = 0x8bef0bu; recomp_jump(c, 0x8bef0du); return;
}
__attribute__((noinline)) void fn_008bef0d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008bef0d LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008bef10 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bef11 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bef17u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bef11u; recomp_jump(c, 0x8bef17u); return;
}
__attribute__((noinline)) void fn_008bef17(X86 *RECOMP_CTX c) {
    {   /* 008bef17 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bef19u; recomp_jump(c, 0x8bef27u); return; }  /* 008bef19 JNE 0x8bef27 */
    c->eip = 0x8bef19u; recomp_jump(c, 0x8bef1bu); return;
}
__attribute__((noinline)) void fn_008bef1b(X86 *RECOMP_CTX c) {
    {   /* 008bef1b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bef1du; recomp_jump(c, 0x8bef27u); return; }  /* 008bef1d JE 0x8bef27 */
    c->eip = 0x8bef1du; recomp_jump(c, 0x8bef1fu); return;
}
__attribute__((noinline)) void fn_008bef1f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008bef1f MOV EDX,dword ptr [EDI] */
    {   /* 008bef21 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bef23 MOV ECX,EDI */
    {   /* 008bef25 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bef27u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bef25u; recomp_jump(c, 0x8bef27u); return;
}
__attribute__((noinline)) void fn_008bef27(X86 *RECOMP_CTX c) {
    {   /* 008bef27 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 008bef29 MOV dword ptr [ESI + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x8bef2cu; recomp_jump(c, 0x8bef38u); return; }  /* 008bef2c JE 0x8bef38 */
    c->eip = 0x8bef2cu; recomp_jump(c, 0x8bef2eu); return;
}
__attribute__((noinline)) void fn_008bef2e(X86 *RECOMP_CTX c) {
    {   /* 008bef2e ADD EBP,0x4 */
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
    {   /* 008bef31 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bef32 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bef38u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bef32u; recomp_jump(c, 0x8bef38u); return;
}
__attribute__((noinline)) void fn_008bef38(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51848u);  /* 008bef38 MOV EAX,dword ptr [0xb51848] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008bef3d MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008bef40 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bef42 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bef44u; recomp_jump(c, 0x8bef75u); return; }  /* 008bef44 JE 0x8bef75 */
    c->eip = 0x8bef44u; recomp_jump(c, 0x8bef46u); return;
}
__attribute__((noinline)) void fn_008bef46(X86 *RECOMP_CTX c) {
    {   /* 008bef46 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bef48u; recomp_jump(c, 0x8bef64u); return; }  /* 008bef48 JE 0x8bef64 */
    c->eip = 0x8bef48u; recomp_jump(c, 0x8bef4au); return;
}
__attribute__((noinline)) void fn_008bef4a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008bef4a LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008bef4d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bef4e CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bef54u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bef4eu; recomp_jump(c, 0x8bef54u); return;
}
__attribute__((noinline)) void fn_008bef54(X86 *RECOMP_CTX c) {
    {   /* 008bef54 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bef56u; recomp_jump(c, 0x8bef64u); return; }  /* 008bef56 JNE 0x8bef64 */
    c->eip = 0x8bef56u; recomp_jump(c, 0x8bef58u); return;
}
__attribute__((noinline)) void fn_008bef58(X86 *RECOMP_CTX c) {
    {   /* 008bef58 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bef5au; recomp_jump(c, 0x8bef64u); return; }  /* 008bef5a JE 0x8bef64 */
    c->eip = 0x8bef5au; recomp_jump(c, 0x8bef5cu); return;
}
__attribute__((noinline)) void fn_008bef5c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008bef5c MOV EDX,dword ptr [EDI] */
    {   /* 008bef5e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bef60 MOV ECX,EDI */
    {   /* 008bef62 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bef64u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bef62u; recomp_jump(c, 0x8bef64u); return;
}
__attribute__((noinline)) void fn_008bef64(X86 *RECOMP_CTX c) {
    {   /* 008bef64 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[5]));  /* 008bef66 MOV dword ptr [ESI + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8bef69u; recomp_jump(c, 0x8bef75u); return; }  /* 008bef69 JE 0x8bef75 */
    c->eip = 0x8bef69u; recomp_jump(c, 0x8bef6bu); return;
}
__attribute__((noinline)) void fn_008bef6b(X86 *RECOMP_CTX c) {
    {   /* 008bef6b ADD EBP,0x4 */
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
    {   /* 008bef6e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bef6f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bef75u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bef6fu; recomp_jump(c, 0x8bef75u); return;
}
__attribute__((noinline)) void fn_008bef75(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bef75 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bef78 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bef7au; recomp_jump(c, 0x8bef84u); return; }  /* 008bef7a JNE 0x8bef84 */
    c->eip = 0x8bef7au; recomp_jump(c, 0x8bef7cu); return;
}
__attribute__((noinline)) void fn_008bef7c(X86 *RECOMP_CTX c) {
    {   /* 008bef7c CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bef81u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bef7cu; recomp_jump(c, 0x8bef81u); return;
}
__attribute__((noinline)) void fn_008bef81(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bef81 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bef81u; recomp_jump(c, 0x8bef84u); return;
}
__attribute__((noinline)) void fn_008bef84(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bef84 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bef87 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bef89 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bef8b PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bef8d CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bef92u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bef8du; recomp_jump(c, 0x8bef92u); return;
}
__attribute__((noinline)) void fn_008bef92(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bef92 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bef95 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bef97u; recomp_jump(c, 0x8befa1u); return; }  /* 008bef97 JNE 0x8befa1 */
    c->eip = 0x8bef97u; recomp_jump(c, 0x8bef99u); return;
}
__attribute__((noinline)) void fn_008bef99(X86 *RECOMP_CTX c) {
    {   /* 008bef99 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bef9eu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bef99u; recomp_jump(c, 0x8bef9eu); return;
}
__attribute__((noinline)) void fn_008bef9e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bef9e MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bef9eu; recomp_jump(c, 0x8befa1u); return;
}
__attribute__((noinline)) void fn_008befa1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008befa1 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008befa4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008befa6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008befa8 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008befaa CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8befafu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8befaau; recomp_jump(c, 0x8befafu); return;
}
__attribute__((noinline)) void fn_008befaf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008befaf MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008befb2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8befb4u; recomp_jump(c, 0x8befbeu); return; }  /* 008befb4 JNE 0x8befbe */
    c->eip = 0x8befb4u; recomp_jump(c, 0x8befb6u); return;
}
__attribute__((noinline)) void fn_008befb6(X86 *RECOMP_CTX c) {
    {   /* 008befb6 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8befbbu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8befb6u; recomp_jump(c, 0x8befbbu); return;
}
__attribute__((noinline)) void fn_008befbb(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008befbb MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8befbbu; recomp_jump(c, 0x8befbeu); return;
}
__attribute__((noinline)) void fn_008befbe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008befbe MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008befc1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008befc3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008befc5 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008befc7 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8befccu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8befc7u; recomp_jump(c, 0x8befccu); return;
}
__attribute__((noinline)) void fn_008befcc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008befcc MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008befcf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8befd1u; recomp_jump(c, 0x8befdbu); return; }  /* 008befd1 JNE 0x8befdb */
    c->eip = 0x8befd1u; recomp_jump(c, 0x8befd3u); return;
}
__attribute__((noinline)) void fn_008befd3(X86 *RECOMP_CTX c) {
    {   /* 008befd3 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8befd8u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8befd3u; recomp_jump(c, 0x8befd8u); return;
}
__attribute__((noinline)) void fn_008befd8(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008befd8 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8befd8u; recomp_jump(c, 0x8befdbu); return;
}
__attribute__((noinline)) void fn_008befdb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008befdb MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008befde PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008befe0 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008befe2 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008befe4 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8befe9u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8befe4u; recomp_jump(c, 0x8befe9u); return;
}
__attribute__((noinline)) void fn_008befe9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008befe9 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008befec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8befeeu; recomp_jump(c, 0x8beff8u); return; }  /* 008befee JNE 0x8beff8 */
    c->eip = 0x8befeeu; recomp_jump(c, 0x8beff0u); return;
}
__attribute__((noinline)) void fn_008beff0(X86 *RECOMP_CTX c) {
    {   /* 008beff0 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8beff5u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8beff0u; recomp_jump(c, 0x8beff5u); return;
}
__attribute__((noinline)) void fn_008beff5(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008beff5 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8beff5u; recomp_jump(c, 0x8beff8u); return;
}
__attribute__((noinline)) void fn_008beff8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008beff8 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008beffb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008beffd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008befff PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf001 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf006u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf001u; recomp_jump(c, 0x8bf006u); return;
}
__attribute__((noinline)) void fn_008bf006(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf006 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf009 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf00bu; recomp_jump(c, 0x8bf015u); return; }  /* 008bf00b JNE 0x8bf015 */
    c->eip = 0x8bf00bu; recomp_jump(c, 0x8bf00du); return;
}
__attribute__((noinline)) void fn_008bf00d(X86 *RECOMP_CTX c) {
    {   /* 008bf00d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf012u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf00du; recomp_jump(c, 0x8bf012u); return;
}
__attribute__((noinline)) void fn_008bf012(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf012 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf012u; recomp_jump(c, 0x8bf015u); return;
}
__attribute__((noinline)) void fn_008bf015(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf015 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf018 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf01a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf01c PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf01e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf023u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf01eu; recomp_jump(c, 0x8bf023u); return;
}
__attribute__((noinline)) void fn_008bf023(X86 *RECOMP_CTX c) {
    {   /* 008bf023 CMP ESI,dword ptr [0xb51ac8] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb51ac8u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb50064u, (uint32_t)(0x2u));  /* 008bf029 MOV dword ptr [0xb50064],0x2 */
    wr32(0xb506ecu, (uint32_t)(0x84u));  /* 008bf033 MOV dword ptr [0xb506ec],0x84 */
    wr32(0xb50d74u, (uint32_t)(0x4u));  /* 008bf03d MOV dword ptr [0xb50d74],0x4 */
    if (c->eflags_zf) { c->eip = 0x8bf047u; recomp_jump(c, 0x8bf066u); return; }  /* 008bf047 JE 0x8bf066 */
    c->eip = 0x8bf047u; recomp_jump(c, 0x8bf049u); return;
}
__attribute__((noinline)) void fn_008bf049(X86 *RECOMP_CTX c) {
    {   /* 008bf049 DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8bf04cu; recomp_jump(c, 0x8bf055u); return; }  /* 008bf04c JNE 0x8bf055 */
    c->eip = 0x8bf04cu; recomp_jump(c, 0x8bf04eu); return;
}
__attribute__((noinline)) void fn_008bf04e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008bf04e MOV ECX,ESI */
    {   /* 008bf050 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf055u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8bf050u; recomp_jump(c, 0x8bf055u); return;
}
__attribute__((noinline)) void fn_008bf055(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb51ac8u);  /* 008bf055 MOV ESI,dword ptr [0xb51ac8] */
    {   /* 008bf05b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008bf05d MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8bf061u; recomp_jump(c, 0x8bf066u); return; }  /* 008bf061 JE 0x8bf066 */
    c->eip = 0x8bf061u; recomp_jump(c, 0x8bf063u); return;
}
__attribute__((noinline)) void fn_008bf063(X86 *RECOMP_CTX c) {
    {   /* 008bf063 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    c->eip = 0x8bf063u; recomp_jump(c, 0x8bf066u); return;
}
__attribute__((noinline)) void fn_008bf066(X86 *RECOMP_CTX c) {
    {   /* 008bf066 CMP dword ptr [ESI + 0x18],0x1 */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    if (!c->eflags_cf) { c->eip = 0x8bf06au; recomp_jump(c, 0x8bf0dfu); return; }  /* 008bf06a JAE 0x8bf0df */
    c->eip = 0x8bf06au; recomp_jump(c, 0x8bf06cu); return;
}
__attribute__((noinline)) void fn_008bf06c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008bf06c LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008bf070 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf071 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf076u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8bf071u; recomp_jump(c, 0x8bf076u); return;
}
__attribute__((noinline)) void fn_008bf076(X86 *RECOMP_CTX c) {
    {   /* 008bf076 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 008bf079 MOV EDI,EAX */
    {   /* 008bf07b CMP EBX,dword ptr [EDI] */
        uint32_t a_ = c->r[3], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x9u));  /* 008bf07d MOV byte ptr [ESP + 0x24],0x9 */
    if (c->eflags_zf) { c->eip = 0x8bf082u; recomp_jump(c, 0x8bf0a1u); return; }  /* 008bf082 JE 0x8bf0a1 */
    c->eip = 0x8bf082u; recomp_jump(c, 0x8bf084u); return;
}
__attribute__((noinline)) void fn_008bf084(X86 *RECOMP_CTX c) {
    {   /* 008bf084 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf086u; recomp_jump(c, 0x8bf094u); return; }  /* 008bf086 JE 0x8bf094 */
    c->eip = 0x8bf086u; recomp_jump(c, 0x8bf088u); return;
}
__attribute__((noinline)) void fn_008bf088(X86 *RECOMP_CTX c) {
    {   /* 008bf088 DEC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8bf08bu; recomp_jump(c, 0x8bf094u); return; }  /* 008bf08b JNE 0x8bf094 */
    c->eip = 0x8bf08bu; recomp_jump(c, 0x8bf08du); return;
}
__attribute__((noinline)) void fn_008bf08d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 008bf08d MOV ECX,EBX */
    {   /* 008bf08f CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf094u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bf08fu; recomp_jump(c, 0x8bf094u); return;
}
__attribute__((noinline)) void fn_008bf094(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[7]);  /* 008bf094 MOV EBX,dword ptr [EDI] */
    {   /* 008bf096 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 008bf098 MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x8bf09cu; recomp_jump(c, 0x8bf0a1u); return; }  /* 008bf09c JE 0x8bf0a1 */
    c->eip = 0x8bf09cu; recomp_jump(c, 0x8bf09eu); return;
}
__attribute__((noinline)) void fn_008bf09e(X86 *RECOMP_CTX c) {
    {   /* 008bf09e INC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    c->eip = 0x8bf09eu; recomp_jump(c, 0x8bf0a1u); return;
}
__attribute__((noinline)) void fn_008bf0a1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008bf0a1 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008bf0a5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008bf0a7 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8bf0acu; recomp_jump(c, 0x8bf0c4u); return; }  /* 008bf0ac JE 0x8bf0c4 */
    c->eip = 0x8bf0acu; recomp_jump(c, 0x8bf0aeu); return;
}
__attribute__((noinline)) void fn_008bf0ae(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008bf0ae MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008bf0b1 MOV ECX,EAX */
    {   /* 008bf0b3 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008bf0b6 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008bf0b7 MOV EDX,EDI */
    {   /* 008bf0b9 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008bf0bb MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8bf0bdu; recomp_jump(c, 0x8bf0c4u); return; }  /* 008bf0bd JNE 0x8bf0c4 */
    c->eip = 0x8bf0bdu; recomp_jump(c, 0x8bf0bfu); return;
}
__attribute__((noinline)) void fn_008bf0bf(X86 *RECOMP_CTX c) {
    {   /* 008bf0bf CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf0c4u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bf0bfu; recomp_jump(c, 0x8bf0c4u); return;
}
__attribute__((noinline)) void fn_008bf0c4(X86 *RECOMP_CTX c) {
    {   /* 008bf0c4 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf0c6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf0c8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf0ca PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf0cb CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf0d0u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8bf0cbu; recomp_jump(c, 0x8bf0d0u); return;
}
__attribute__((noinline)) void fn_008bf0d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 008bf0d0 MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 008bf0d3 ADD ESP,0x10 */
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
    {   /* 008bf0d6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf0d7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008bf0d8 MOV ECX,ESI */
    {   /* 008bf0da CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf0dfu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8bf0dau; recomp_jump(c, 0x8bf0dfu); return;
}
__attribute__((noinline)) void fn_008bf0df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb515acu);  /* 008bf0df MOV EAX,dword ptr [0xb515ac] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008bf0e4 MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008bf0e7 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bf0e9 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bf0ebu; recomp_jump(c, 0x8bf11cu); return; }  /* 008bf0eb JE 0x8bf11c */
    c->eip = 0x8bf0ebu; recomp_jump(c, 0x8bf0edu); return;
}
__attribute__((noinline)) void fn_008bf0ed(X86 *RECOMP_CTX c) {
    {   /* 008bf0ed TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf0efu; recomp_jump(c, 0x8bf10bu); return; }  /* 008bf0ef JE 0x8bf10b */
    c->eip = 0x8bf0efu; recomp_jump(c, 0x8bf0f1u); return;
}
__attribute__((noinline)) void fn_008bf0f1(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 008bf0f1 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 008bf0f4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf0f5 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf0fbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf0f5u; recomp_jump(c, 0x8bf0fbu); return;
}
__attribute__((noinline)) void fn_008bf0fb(X86 *RECOMP_CTX c) {
    {   /* 008bf0fb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf0fdu; recomp_jump(c, 0x8bf10bu); return; }  /* 008bf0fd JNE 0x8bf10b */
    c->eip = 0x8bf0fdu; recomp_jump(c, 0x8bf0ffu); return;
}
__attribute__((noinline)) void fn_008bf0ff(X86 *RECOMP_CTX c) {
    {   /* 008bf0ff TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf101u; recomp_jump(c, 0x8bf10bu); return; }  /* 008bf101 JE 0x8bf10b */
    c->eip = 0x8bf101u; recomp_jump(c, 0x8bf103u); return;
}
__attribute__((noinline)) void fn_008bf103(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008bf103 MOV EAX,dword ptr [EDI] */
    {   /* 008bf105 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bf107 MOV ECX,EDI */
    {   /* 008bf109 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf10bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf109u; recomp_jump(c, 0x8bf10bu); return;
}
__attribute__((noinline)) void fn_008bf10b(X86 *RECOMP_CTX c) {
    {   /* 008bf10b TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 008bf10d MOV dword ptr [ESI + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x8bf110u; recomp_jump(c, 0x8bf11cu); return; }  /* 008bf110 JE 0x8bf11c */
    c->eip = 0x8bf110u; recomp_jump(c, 0x8bf112u); return;
}
__attribute__((noinline)) void fn_008bf112(X86 *RECOMP_CTX c) {
    {   /* 008bf112 ADD EBP,0x4 */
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
    {   /* 008bf115 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf116 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf11cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf116u; recomp_jump(c, 0x8bf11cu); return;
}
__attribute__((noinline)) void fn_008bf11c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb517b8u);  /* 008bf11c MOV EAX,dword ptr [0xb517b8] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008bf121 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008bf124 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bf126 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bf128u; recomp_jump(c, 0x8bf159u); return; }  /* 008bf128 JE 0x8bf159 */
    c->eip = 0x8bf128u; recomp_jump(c, 0x8bf12au); return;
}
__attribute__((noinline)) void fn_008bf12a(X86 *RECOMP_CTX c) {
    {   /* 008bf12a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf12cu; recomp_jump(c, 0x8bf148u); return; }  /* 008bf12c JE 0x8bf148 */
    c->eip = 0x8bf12cu; recomp_jump(c, 0x8bf12eu); return;
}
__attribute__((noinline)) void fn_008bf12e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008bf12e LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008bf131 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf132 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf138u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf132u; recomp_jump(c, 0x8bf138u); return;
}
__attribute__((noinline)) void fn_008bf138(X86 *RECOMP_CTX c) {
    {   /* 008bf138 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf13au; recomp_jump(c, 0x8bf148u); return; }  /* 008bf13a JNE 0x8bf148 */
    c->eip = 0x8bf13au; recomp_jump(c, 0x8bf13cu); return;
}
__attribute__((noinline)) void fn_008bf13c(X86 *RECOMP_CTX c) {
    {   /* 008bf13c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf13eu; recomp_jump(c, 0x8bf148u); return; }  /* 008bf13e JE 0x8bf148 */
    c->eip = 0x8bf13eu; recomp_jump(c, 0x8bf140u); return;
}
__attribute__((noinline)) void fn_008bf140(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008bf140 MOV EDX,dword ptr [EDI] */
    {   /* 008bf142 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bf144 MOV ECX,EDI */
    {   /* 008bf146 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf148u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf146u; recomp_jump(c, 0x8bf148u); return;
}
__attribute__((noinline)) void fn_008bf148(X86 *RECOMP_CTX c) {
    {   /* 008bf148 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[5]));  /* 008bf14a MOV dword ptr [ESI + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8bf14du; recomp_jump(c, 0x8bf159u); return; }  /* 008bf14d JE 0x8bf159 */
    c->eip = 0x8bf14du; recomp_jump(c, 0x8bf14fu); return;
}
__attribute__((noinline)) void fn_008bf14f(X86 *RECOMP_CTX c) {
    {   /* 008bf14f ADD EBP,0x4 */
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
    {   /* 008bf152 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf153 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf159u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf153u; recomp_jump(c, 0x8bf159u); return;
}
__attribute__((noinline)) void fn_008bf159(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf159 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf15c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf15eu; recomp_jump(c, 0x8bf168u); return; }  /* 008bf15e JNE 0x8bf168 */
    c->eip = 0x8bf15eu; recomp_jump(c, 0x8bf160u); return;
}
__attribute__((noinline)) void fn_008bf160(X86 *RECOMP_CTX c) {
    {   /* 008bf160 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf165u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf160u; recomp_jump(c, 0x8bf165u); return;
}
__attribute__((noinline)) void fn_008bf165(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf165 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf165u; recomp_jump(c, 0x8bf168u); return;
}
__attribute__((noinline)) void fn_008bf168(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf168 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf16b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf16d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf16f PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf171 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf176u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf171u; recomp_jump(c, 0x8bf176u); return;
}
__attribute__((noinline)) void fn_008bf176(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf176 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf179 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf17bu; recomp_jump(c, 0x8bf185u); return; }  /* 008bf17b JNE 0x8bf185 */
    c->eip = 0x8bf17bu; recomp_jump(c, 0x8bf17du); return;
}
__attribute__((noinline)) void fn_008bf17d(X86 *RECOMP_CTX c) {
    {   /* 008bf17d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf182u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf17du; recomp_jump(c, 0x8bf182u); return;
}
__attribute__((noinline)) void fn_008bf182(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf182 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf182u; recomp_jump(c, 0x8bf185u); return;
}
__attribute__((noinline)) void fn_008bf185(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf185 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf188 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf18a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf18c PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf18e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf193u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf18eu; recomp_jump(c, 0x8bf193u); return;
}
__attribute__((noinline)) void fn_008bf193(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf193 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf196 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf198u; recomp_jump(c, 0x8bf1a2u); return; }  /* 008bf198 JNE 0x8bf1a2 */
    c->eip = 0x8bf198u; recomp_jump(c, 0x8bf19au); return;
}
__attribute__((noinline)) void fn_008bf19a(X86 *RECOMP_CTX c) {
    {   /* 008bf19a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf19fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf19au; recomp_jump(c, 0x8bf19fu); return;
}
__attribute__((noinline)) void fn_008bf19f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf19f MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf19fu; recomp_jump(c, 0x8bf1a2u); return;
}
__attribute__((noinline)) void fn_008bf1a2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf1a2 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf1a5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf1a7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf1a9 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf1ab CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf1b0u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf1abu; recomp_jump(c, 0x8bf1b0u); return;
}
__attribute__((noinline)) void fn_008bf1b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf1b0 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf1b3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf1b5u; recomp_jump(c, 0x8bf1bfu); return; }  /* 008bf1b5 JNE 0x8bf1bf */
    c->eip = 0x8bf1b5u; recomp_jump(c, 0x8bf1b7u); return;
}
__attribute__((noinline)) void fn_008bf1b7(X86 *RECOMP_CTX c) {
    {   /* 008bf1b7 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf1bcu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf1b7u; recomp_jump(c, 0x8bf1bcu); return;
}
__attribute__((noinline)) void fn_008bf1bc(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf1bc MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf1bcu; recomp_jump(c, 0x8bf1bfu); return;
}
__attribute__((noinline)) void fn_008bf1bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf1bf MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf1c2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf1c4 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf1c6 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf1c8 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf1cdu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf1c8u; recomp_jump(c, 0x8bf1cdu); return;
}
__attribute__((noinline)) void fn_008bf1cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf1cd MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf1d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf1d2u; recomp_jump(c, 0x8bf1dcu); return; }  /* 008bf1d2 JNE 0x8bf1dc */
    c->eip = 0x8bf1d2u; recomp_jump(c, 0x8bf1d4u); return;
}
__attribute__((noinline)) void fn_008bf1d4(X86 *RECOMP_CTX c) {
    {   /* 008bf1d4 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf1d9u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf1d4u; recomp_jump(c, 0x8bf1d9u); return;
}
__attribute__((noinline)) void fn_008bf1d9(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf1d9 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf1d9u; recomp_jump(c, 0x8bf1dcu); return;
}
__attribute__((noinline)) void fn_008bf1dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf1dc MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf1df PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf1e1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf1e3 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf1e5 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf1eau);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf1e5u; recomp_jump(c, 0x8bf1eau); return;
}
__attribute__((noinline)) void fn_008bf1ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf1ea MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf1ed TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf1efu; recomp_jump(c, 0x8bf1f9u); return; }  /* 008bf1ef JNE 0x8bf1f9 */
    c->eip = 0x8bf1efu; recomp_jump(c, 0x8bf1f1u); return;
}
__attribute__((noinline)) void fn_008bf1f1(X86 *RECOMP_CTX c) {
    {   /* 008bf1f1 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf1f6u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf1f1u; recomp_jump(c, 0x8bf1f6u); return;
}
__attribute__((noinline)) void fn_008bf1f6(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf1f6 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf1f6u; recomp_jump(c, 0x8bf1f9u); return;
}
__attribute__((noinline)) void fn_008bf1f9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf1f9 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf1fc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf1fe PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf200 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf202 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf207u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf202u; recomp_jump(c, 0x8bf207u); return;
}
__attribute__((noinline)) void fn_008bf207(X86 *RECOMP_CTX c) {
    {   /* 008bf207 CMP ESI,dword ptr [0xb51acc] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb51accu);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb50068u, (uint32_t)(0x40008u));  /* 008bf20d MOV dword ptr [0xb50068],0x40008 */
    wr32(0xb506f0u, (uint32_t)(0x4u));  /* 008bf217 MOV dword ptr [0xb506f0],0x4 */
    if (c->eflags_zf) { c->eip = 0x8bf221u; recomp_jump(c, 0x8bf240u); return; }  /* 008bf221 JE 0x8bf240 */
    c->eip = 0x8bf221u; recomp_jump(c, 0x8bf223u); return;
}
__attribute__((noinline)) void fn_008bf223(X86 *RECOMP_CTX c) {
    {   /* 008bf223 DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8bf226u; recomp_jump(c, 0x8bf22fu); return; }  /* 008bf226 JNE 0x8bf22f */
    c->eip = 0x8bf226u; recomp_jump(c, 0x8bf228u); return;
}
__attribute__((noinline)) void fn_008bf228(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008bf228 MOV ECX,ESI */
    {   /* 008bf22a CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf22fu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8bf22au; recomp_jump(c, 0x8bf22fu); return;
}
__attribute__((noinline)) void fn_008bf22f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb51accu);  /* 008bf22f MOV ESI,dword ptr [0xb51acc] */
    {   /* 008bf235 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008bf237 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8bf23bu; recomp_jump(c, 0x8bf240u); return; }  /* 008bf23b JE 0x8bf240 */
    c->eip = 0x8bf23bu; recomp_jump(c, 0x8bf23du); return;
}
__attribute__((noinline)) void fn_008bf23d(X86 *RECOMP_CTX c) {
    {   /* 008bf23d INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    c->eip = 0x8bf23du; recomp_jump(c, 0x8bf240u); return;
}
__attribute__((noinline)) void fn_008bf240(X86 *RECOMP_CTX c) {
    {   /* 008bf240 CMP dword ptr [ESI + 0x18],0x1 */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    if (!c->eflags_cf) { c->eip = 0x8bf244u; recomp_jump(c, 0x8bf330u); return; }  /* 008bf244 JAE 0x8bf330 */
    c->eip = 0x8bf244u; recomp_jump(c, 0x8bf24au); return;
}
__attribute__((noinline)) void fn_008bf24a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008bf24a LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008bf24e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf24f CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf254u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8bf24fu; recomp_jump(c, 0x8bf254u); return;
}
__attribute__((noinline)) void fn_008bf254(X86 *RECOMP_CTX c) {
    {   /* 008bf254 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 008bf257 MOV EDI,EAX */
    {   /* 008bf259 CMP EBX,dword ptr [EDI] */
        uint32_t a_ = c->r[3], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0xau));  /* 008bf25b MOV byte ptr [ESP + 0x24],0xa */
    if (c->eflags_zf) { c->eip = 0x8bf260u; recomp_jump(c, 0x8bf27fu); return; }  /* 008bf260 JE 0x8bf27f */
    c->eip = 0x8bf260u; recomp_jump(c, 0x8bf262u); return;
}
__attribute__((noinline)) void fn_008bf262(X86 *RECOMP_CTX c) {
    {   /* 008bf262 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf264u; recomp_jump(c, 0x8bf272u); return; }  /* 008bf264 JE 0x8bf272 */
    c->eip = 0x8bf264u; recomp_jump(c, 0x8bf266u); return;
}
__attribute__((noinline)) void fn_008bf266(X86 *RECOMP_CTX c) {
    {   /* 008bf266 DEC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8bf269u; recomp_jump(c, 0x8bf272u); return; }  /* 008bf269 JNE 0x8bf272 */
    c->eip = 0x8bf269u; recomp_jump(c, 0x8bf26bu); return;
}
__attribute__((noinline)) void fn_008bf26b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 008bf26b MOV ECX,EBX */
    {   /* 008bf26d CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf272u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bf26du; recomp_jump(c, 0x8bf272u); return;
}
__attribute__((noinline)) void fn_008bf272(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[7]);  /* 008bf272 MOV EBX,dword ptr [EDI] */
    {   /* 008bf274 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 008bf276 MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x8bf27au; recomp_jump(c, 0x8bf27fu); return; }  /* 008bf27a JE 0x8bf27f */
    c->eip = 0x8bf27au; recomp_jump(c, 0x8bf27cu); return;
}
__attribute__((noinline)) void fn_008bf27c(X86 *RECOMP_CTX c) {
    {   /* 008bf27c INC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    c->eip = 0x8bf27cu; recomp_jump(c, 0x8bf27fu); return;
}
__attribute__((noinline)) void fn_008bf27f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008bf27f MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008bf283 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008bf285 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8bf28au; recomp_jump(c, 0x8bf2a2u); return; }  /* 008bf28a JE 0x8bf2a2 */
    c->eip = 0x8bf28au; recomp_jump(c, 0x8bf28cu); return;
}
__attribute__((noinline)) void fn_008bf28c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008bf28c MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008bf28f MOV ECX,EAX */
    {   /* 008bf291 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008bf294 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008bf295 MOV EDX,EDI */
    {   /* 008bf297 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008bf299 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8bf29bu; recomp_jump(c, 0x8bf2a2u); return; }  /* 008bf29b JNE 0x8bf2a2 */
    c->eip = 0x8bf29bu; recomp_jump(c, 0x8bf29du); return;
}
__attribute__((noinline)) void fn_008bf29d(X86 *RECOMP_CTX c) {
    {   /* 008bf29d CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf2a2u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bf29du; recomp_jump(c, 0x8bf2a2u); return;
}
__attribute__((noinline)) void fn_008bf2a2(X86 *RECOMP_CTX c) {
    {   /* 008bf2a2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf2a4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf2a6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf2a8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf2a9 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf2aeu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8bf2a9u; recomp_jump(c, 0x8bf2aeu); return;
}
__attribute__((noinline)) void fn_008bf2ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 008bf2ae MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 008bf2b1 ADD ESP,0x10 */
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
    {   /* 008bf2b4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf2b5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008bf2b6 MOV ECX,ESI */
    {   /* 008bf2b8 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf2bdu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8bf2b8u; recomp_jump(c, 0x8bf2bdu); return;
}
__attribute__((noinline)) void fn_008bf2bd(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 008bf2bd LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 008bf2c1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf2c2 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf2c7u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8bf2c2u; recomp_jump(c, 0x8bf2c7u); return;
}
__attribute__((noinline)) void fn_008bf2c7(X86 *RECOMP_CTX c) {
    {   /* 008bf2c7 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 008bf2ca MOV EDI,EAX */
    {   /* 008bf2cc CMP EBX,dword ptr [EDI] */
        uint32_t a_ = c->r[3], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0xbu));  /* 008bf2ce MOV byte ptr [ESP + 0x24],0xb */
    if (c->eflags_zf) { c->eip = 0x8bf2d3u; recomp_jump(c, 0x8bf2f2u); return; }  /* 008bf2d3 JE 0x8bf2f2 */
    c->eip = 0x8bf2d3u; recomp_jump(c, 0x8bf2d5u); return;
}
__attribute__((noinline)) void fn_008bf2d5(X86 *RECOMP_CTX c) {
    {   /* 008bf2d5 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf2d7u; recomp_jump(c, 0x8bf2e5u); return; }  /* 008bf2d7 JE 0x8bf2e5 */
    c->eip = 0x8bf2d7u; recomp_jump(c, 0x8bf2d9u); return;
}
__attribute__((noinline)) void fn_008bf2d9(X86 *RECOMP_CTX c) {
    {   /* 008bf2d9 DEC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8bf2dcu; recomp_jump(c, 0x8bf2e5u); return; }  /* 008bf2dc JNE 0x8bf2e5 */
    c->eip = 0x8bf2dcu; recomp_jump(c, 0x8bf2deu); return;
}
__attribute__((noinline)) void fn_008bf2de(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 008bf2de MOV ECX,EBX */
    {   /* 008bf2e0 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf2e5u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bf2e0u; recomp_jump(c, 0x8bf2e5u); return;
}
__attribute__((noinline)) void fn_008bf2e5(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[7]);  /* 008bf2e5 MOV EBX,dword ptr [EDI] */
    {   /* 008bf2e7 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 008bf2e9 MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x8bf2edu; recomp_jump(c, 0x8bf2f2u); return; }  /* 008bf2ed JE 0x8bf2f2 */
    c->eip = 0x8bf2edu; recomp_jump(c, 0x8bf2efu); return;
}
__attribute__((noinline)) void fn_008bf2ef(X86 *RECOMP_CTX c) {
    {   /* 008bf2ef INC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    c->eip = 0x8bf2efu; recomp_jump(c, 0x8bf2f2u); return;
}
__attribute__((noinline)) void fn_008bf2f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008bf2f2 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008bf2f6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008bf2f8 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8bf2fdu; recomp_jump(c, 0x8bf315u); return; }  /* 008bf2fd JE 0x8bf315 */
    c->eip = 0x8bf2fdu; recomp_jump(c, 0x8bf2ffu); return;
}
__attribute__((noinline)) void fn_008bf2ff(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008bf2ff MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008bf302 MOV ECX,EAX */
    {   /* 008bf304 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008bf307 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008bf308 MOV EDX,EDI */
    {   /* 008bf30a TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008bf30c MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8bf30eu; recomp_jump(c, 0x8bf315u); return; }  /* 008bf30e JNE 0x8bf315 */
    c->eip = 0x8bf30eu; recomp_jump(c, 0x8bf310u); return;
}
__attribute__((noinline)) void fn_008bf310(X86 *RECOMP_CTX c) {
    {   /* 008bf310 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf315u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bf310u; recomp_jump(c, 0x8bf315u); return;
}
__attribute__((noinline)) void fn_008bf315(X86 *RECOMP_CTX c) {
    {   /* 008bf315 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf317 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf319 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf31b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf31c CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf321u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8bf31cu; recomp_jump(c, 0x8bf321u); return;
}
__attribute__((noinline)) void fn_008bf321(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 008bf321 MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 008bf324 ADD ESP,0x10 */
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
    {   /* 008bf327 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf328 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008bf329 MOV ECX,ESI */
    {   /* 008bf32b CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf330u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8bf32bu; recomp_jump(c, 0x8bf330u); return;
}
__attribute__((noinline)) void fn_008bf330(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb515fcu);  /* 008bf330 MOV EAX,dword ptr [0xb515fc] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008bf335 MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008bf338 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bf33a MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bf33cu; recomp_jump(c, 0x8bf36du); return; }  /* 008bf33c JE 0x8bf36d */
    c->eip = 0x8bf33cu; recomp_jump(c, 0x8bf33eu); return;
}
__attribute__((noinline)) void fn_008bf33e(X86 *RECOMP_CTX c) {
    {   /* 008bf33e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf340u; recomp_jump(c, 0x8bf35cu); return; }  /* 008bf340 JE 0x8bf35c */
    c->eip = 0x8bf340u; recomp_jump(c, 0x8bf342u); return;
}
__attribute__((noinline)) void fn_008bf342(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008bf342 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008bf345 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf346 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf34cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf346u; recomp_jump(c, 0x8bf34cu); return;
}
__attribute__((noinline)) void fn_008bf34c(X86 *RECOMP_CTX c) {
    {   /* 008bf34c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf34eu; recomp_jump(c, 0x8bf35cu); return; }  /* 008bf34e JNE 0x8bf35c */
    c->eip = 0x8bf34eu; recomp_jump(c, 0x8bf350u); return;
}
__attribute__((noinline)) void fn_008bf350(X86 *RECOMP_CTX c) {
    {   /* 008bf350 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf352u; recomp_jump(c, 0x8bf35cu); return; }  /* 008bf352 JE 0x8bf35c */
    c->eip = 0x8bf352u; recomp_jump(c, 0x8bf354u); return;
}
__attribute__((noinline)) void fn_008bf354(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008bf354 MOV EDX,dword ptr [EDI] */
    {   /* 008bf356 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bf358 MOV ECX,EDI */
    {   /* 008bf35a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf35cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf35au; recomp_jump(c, 0x8bf35cu); return;
}
__attribute__((noinline)) void fn_008bf35c(X86 *RECOMP_CTX c) {
    {   /* 008bf35c TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 008bf35e MOV dword ptr [ESI + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x8bf361u; recomp_jump(c, 0x8bf36du); return; }  /* 008bf361 JE 0x8bf36d */
    c->eip = 0x8bf361u; recomp_jump(c, 0x8bf363u); return;
}
__attribute__((noinline)) void fn_008bf363(X86 *RECOMP_CTX c) {
    {   /* 008bf363 ADD EBP,0x4 */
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
    {   /* 008bf366 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf367 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf36du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf367u; recomp_jump(c, 0x8bf36du); return;
}
__attribute__((noinline)) void fn_008bf36d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51848u);  /* 008bf36d MOV EAX,dword ptr [0xb51848] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008bf372 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008bf375 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bf377 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bf379u; recomp_jump(c, 0x8bf3aau); return; }  /* 008bf379 JE 0x8bf3aa */
    c->eip = 0x8bf379u; recomp_jump(c, 0x8bf37bu); return;
}
__attribute__((noinline)) void fn_008bf37b(X86 *RECOMP_CTX c) {
    {   /* 008bf37b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf37du; recomp_jump(c, 0x8bf399u); return; }  /* 008bf37d JE 0x8bf399 */
    c->eip = 0x8bf37du; recomp_jump(c, 0x8bf37fu); return;
}
__attribute__((noinline)) void fn_008bf37f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008bf37f LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008bf382 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf383 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf389u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf383u; recomp_jump(c, 0x8bf389u); return;
}
__attribute__((noinline)) void fn_008bf389(X86 *RECOMP_CTX c) {
    {   /* 008bf389 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf38bu; recomp_jump(c, 0x8bf399u); return; }  /* 008bf38b JNE 0x8bf399 */
    c->eip = 0x8bf38bu; recomp_jump(c, 0x8bf38du); return;
}
__attribute__((noinline)) void fn_008bf38d(X86 *RECOMP_CTX c) {
    {   /* 008bf38d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf38fu; recomp_jump(c, 0x8bf399u); return; }  /* 008bf38f JE 0x8bf399 */
    c->eip = 0x8bf38fu; recomp_jump(c, 0x8bf391u); return;
}
__attribute__((noinline)) void fn_008bf391(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008bf391 MOV EDX,dword ptr [EDI] */
    {   /* 008bf393 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bf395 MOV ECX,EDI */
    {   /* 008bf397 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf399u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf397u; recomp_jump(c, 0x8bf399u); return;
}
__attribute__((noinline)) void fn_008bf399(X86 *RECOMP_CTX c) {
    {   /* 008bf399 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[5]));  /* 008bf39b MOV dword ptr [ESI + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8bf39eu; recomp_jump(c, 0x8bf3aau); return; }  /* 008bf39e JE 0x8bf3aa */
    c->eip = 0x8bf39eu; recomp_jump(c, 0x8bf3a0u); return;
}
__attribute__((noinline)) void fn_008bf3a0(X86 *RECOMP_CTX c) {
    {   /* 008bf3a0 ADD EBP,0x4 */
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
    {   /* 008bf3a3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf3a4 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf3aau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf3a4u; recomp_jump(c, 0x8bf3aau); return;
}
__attribute__((noinline)) void fn_008bf3aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf3aa MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf3ad TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf3afu; recomp_jump(c, 0x8bf3b9u); return; }  /* 008bf3af JNE 0x8bf3b9 */
    c->eip = 0x8bf3afu; recomp_jump(c, 0x8bf3b1u); return;
}
__attribute__((noinline)) void fn_008bf3b1(X86 *RECOMP_CTX c) {
    {   /* 008bf3b1 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf3b6u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf3b1u; recomp_jump(c, 0x8bf3b6u); return;
}
__attribute__((noinline)) void fn_008bf3b6(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf3b6 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf3b6u; recomp_jump(c, 0x8bf3b9u); return;
}
__attribute__((noinline)) void fn_008bf3b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf3b9 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf3bc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf3be PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf3c0 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf3c2 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf3c7u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf3c2u; recomp_jump(c, 0x8bf3c7u); return;
}
__attribute__((noinline)) void fn_008bf3c7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf3c7 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf3ca TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf3ccu; recomp_jump(c, 0x8bf3d6u); return; }  /* 008bf3cc JNE 0x8bf3d6 */
    c->eip = 0x8bf3ccu; recomp_jump(c, 0x8bf3ceu); return;
}
__attribute__((noinline)) void fn_008bf3ce(X86 *RECOMP_CTX c) {
    {   /* 008bf3ce CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf3d3u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf3ceu; recomp_jump(c, 0x8bf3d3u); return;
}
__attribute__((noinline)) void fn_008bf3d3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf3d3 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf3d3u; recomp_jump(c, 0x8bf3d6u); return;
}
__attribute__((noinline)) void fn_008bf3d6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf3d6 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf3d9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf3db PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf3dd PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf3df CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf3e4u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf3dfu; recomp_jump(c, 0x8bf3e4u); return;
}
__attribute__((noinline)) void fn_008bf3e4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf3e4 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf3e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf3e9u; recomp_jump(c, 0x8bf3f3u); return; }  /* 008bf3e9 JNE 0x8bf3f3 */
    c->eip = 0x8bf3e9u; recomp_jump(c, 0x8bf3ebu); return;
}
__attribute__((noinline)) void fn_008bf3eb(X86 *RECOMP_CTX c) {
    {   /* 008bf3eb CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf3f0u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf3ebu; recomp_jump(c, 0x8bf3f0u); return;
}
__attribute__((noinline)) void fn_008bf3f0(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf3f0 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf3f0u; recomp_jump(c, 0x8bf3f3u); return;
}
__attribute__((noinline)) void fn_008bf3f3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf3f3 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf3f6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf3f8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf3fa PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf3fc CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf401u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf3fcu; recomp_jump(c, 0x8bf401u); return;
}
__attribute__((noinline)) void fn_008bf401(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf401 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf404 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf406u; recomp_jump(c, 0x8bf410u); return; }  /* 008bf406 JNE 0x8bf410 */
    c->eip = 0x8bf406u; recomp_jump(c, 0x8bf408u); return;
}
__attribute__((noinline)) void fn_008bf408(X86 *RECOMP_CTX c) {
    {   /* 008bf408 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf40du);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf408u; recomp_jump(c, 0x8bf40du); return;
}
__attribute__((noinline)) void fn_008bf40d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf40d MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf40du; recomp_jump(c, 0x8bf410u); return;
}
__attribute__((noinline)) void fn_008bf410(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf410 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf413 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf415 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf417 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf419 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf41eu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf419u; recomp_jump(c, 0x8bf41eu); return;
}
__attribute__((noinline)) void fn_008bf41e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf41e MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf421 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf423u; recomp_jump(c, 0x8bf42du); return; }  /* 008bf423 JNE 0x8bf42d */
    c->eip = 0x8bf423u; recomp_jump(c, 0x8bf425u); return;
}
__attribute__((noinline)) void fn_008bf425(X86 *RECOMP_CTX c) {
    {   /* 008bf425 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf42au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf425u; recomp_jump(c, 0x8bf42au); return;
}
__attribute__((noinline)) void fn_008bf42a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf42a MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf42au; recomp_jump(c, 0x8bf42du); return;
}
__attribute__((noinline)) void fn_008bf42d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf42d MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf430 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf432 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf434 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf436 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf43bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf436u; recomp_jump(c, 0x8bf43bu); return;
}
__attribute__((noinline)) void fn_008bf43b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf43b MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf43e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf440u; recomp_jump(c, 0x8bf44au); return; }  /* 008bf440 JNE 0x8bf44a */
    c->eip = 0x8bf440u; recomp_jump(c, 0x8bf442u); return;
}
__attribute__((noinline)) void fn_008bf442(X86 *RECOMP_CTX c) {
    {   /* 008bf442 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf447u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf442u; recomp_jump(c, 0x8bf447u); return;
}
__attribute__((noinline)) void fn_008bf447(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf447 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf447u; recomp_jump(c, 0x8bf44au); return;
}
__attribute__((noinline)) void fn_008bf44a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf44a MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf44d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf44f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf451 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf453 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf458u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf453u; recomp_jump(c, 0x8bf458u); return;
}
__attribute__((noinline)) void fn_008bf458(X86 *RECOMP_CTX c) {
    {   /* 008bf458 CMP ESI,dword ptr [0xb51ad0] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb51ad0u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb5006cu, (uint32_t)(0x40008u));  /* 008bf45e MOV dword ptr [0xb5006c],0x40008 */
    wr32(0xb506f4u, (uint32_t)(0x84u));  /* 008bf468 MOV dword ptr [0xb506f4],0x84 */
    wr32(0xb50d7cu, (uint32_t)(0x4u));  /* 008bf472 MOV dword ptr [0xb50d7c],0x4 */
    if (c->eflags_zf) { c->eip = 0x8bf47cu; recomp_jump(c, 0x8bf49bu); return; }  /* 008bf47c JE 0x8bf49b */
    c->eip = 0x8bf47cu; recomp_jump(c, 0x8bf47eu); return;
}
__attribute__((noinline)) void fn_008bf47e(X86 *RECOMP_CTX c) {
    {   /* 008bf47e DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8bf481u; recomp_jump(c, 0x8bf48au); return; }  /* 008bf481 JNE 0x8bf48a */
    c->eip = 0x8bf481u; recomp_jump(c, 0x8bf483u); return;
}
__attribute__((noinline)) void fn_008bf483(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008bf483 MOV ECX,ESI */
    {   /* 008bf485 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf48au);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8bf485u; recomp_jump(c, 0x8bf48au); return;
}
__attribute__((noinline)) void fn_008bf48a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb51ad0u);  /* 008bf48a MOV ESI,dword ptr [0xb51ad0] */
    {   /* 008bf490 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008bf492 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8bf496u; recomp_jump(c, 0x8bf49bu); return; }  /* 008bf496 JE 0x8bf49b */
    c->eip = 0x8bf496u; recomp_jump(c, 0x8bf498u); return;
}
__attribute__((noinline)) void fn_008bf498(X86 *RECOMP_CTX c) {
    {   /* 008bf498 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    c->eip = 0x8bf498u; recomp_jump(c, 0x8bf49bu); return;
}
__attribute__((noinline)) void fn_008bf49b(X86 *RECOMP_CTX c) {
    {   /* 008bf49b CMP dword ptr [ESI + 0x18],0x1 */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    if (!c->eflags_cf) { c->eip = 0x8bf49fu; recomp_jump(c, 0x8bf514u); return; }  /* 008bf49f JAE 0x8bf514 */
    c->eip = 0x8bf49fu; recomp_jump(c, 0x8bf4a1u); return;
}
__attribute__((noinline)) void fn_008bf4a1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008bf4a1 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008bf4a5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf4a6 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf4abu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8bf4a6u; recomp_jump(c, 0x8bf4abu); return;
}
__attribute__((noinline)) void fn_008bf4ab(X86 *RECOMP_CTX c) {
    {   /* 008bf4ab ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 008bf4ae MOV EDI,EAX */
    {   /* 008bf4b0 CMP EBX,dword ptr [EDI] */
        uint32_t a_ = c->r[3], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0xcu));  /* 008bf4b2 MOV byte ptr [ESP + 0x24],0xc */
    if (c->eflags_zf) { c->eip = 0x8bf4b7u; recomp_jump(c, 0x8bf4d6u); return; }  /* 008bf4b7 JE 0x8bf4d6 */
    c->eip = 0x8bf4b7u; recomp_jump(c, 0x8bf4b9u); return;
}
__attribute__((noinline)) void fn_008bf4b9(X86 *RECOMP_CTX c) {
    {   /* 008bf4b9 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf4bbu; recomp_jump(c, 0x8bf4c9u); return; }  /* 008bf4bb JE 0x8bf4c9 */
    c->eip = 0x8bf4bbu; recomp_jump(c, 0x8bf4bdu); return;
}
__attribute__((noinline)) void fn_008bf4bd(X86 *RECOMP_CTX c) {
    {   /* 008bf4bd DEC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8bf4c0u; recomp_jump(c, 0x8bf4c9u); return; }  /* 008bf4c0 JNE 0x8bf4c9 */
    c->eip = 0x8bf4c0u; recomp_jump(c, 0x8bf4c2u); return;
}
__attribute__((noinline)) void fn_008bf4c2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 008bf4c2 MOV ECX,EBX */
    {   /* 008bf4c4 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf4c9u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bf4c4u; recomp_jump(c, 0x8bf4c9u); return;
}
__attribute__((noinline)) void fn_008bf4c9(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[7]);  /* 008bf4c9 MOV EBX,dword ptr [EDI] */
    {   /* 008bf4cb TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 008bf4cd MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x8bf4d1u; recomp_jump(c, 0x8bf4d6u); return; }  /* 008bf4d1 JE 0x8bf4d6 */
    c->eip = 0x8bf4d1u; recomp_jump(c, 0x8bf4d3u); return;
}
__attribute__((noinline)) void fn_008bf4d3(X86 *RECOMP_CTX c) {
    {   /* 008bf4d3 INC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    c->eip = 0x8bf4d3u; recomp_jump(c, 0x8bf4d6u); return;
}
__attribute__((noinline)) void fn_008bf4d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008bf4d6 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008bf4da TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008bf4dc MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8bf4e1u; recomp_jump(c, 0x8bf4f9u); return; }  /* 008bf4e1 JE 0x8bf4f9 */
    c->eip = 0x8bf4e1u; recomp_jump(c, 0x8bf4e3u); return;
}
__attribute__((noinline)) void fn_008bf4e3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008bf4e3 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008bf4e6 MOV ECX,EAX */
    {   /* 008bf4e8 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008bf4eb DEC EDI */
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
    c->r[2] = c->r[7];  /* 008bf4ec MOV EDX,EDI */
    {   /* 008bf4ee TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008bf4f0 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8bf4f2u; recomp_jump(c, 0x8bf4f9u); return; }  /* 008bf4f2 JNE 0x8bf4f9 */
    c->eip = 0x8bf4f2u; recomp_jump(c, 0x8bf4f4u); return;
}
__attribute__((noinline)) void fn_008bf4f4(X86 *RECOMP_CTX c) {
    {   /* 008bf4f4 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf4f9u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bf4f4u; recomp_jump(c, 0x8bf4f9u); return;
}
__attribute__((noinline)) void fn_008bf4f9(X86 *RECOMP_CTX c) {
    {   /* 008bf4f9 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf4fb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf4fd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf4ff PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf500 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf505u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8bf500u; recomp_jump(c, 0x8bf505u); return;
}
__attribute__((noinline)) void fn_008bf505(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 008bf505 MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 008bf508 ADD ESP,0x10 */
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
    {   /* 008bf50b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf50c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008bf50d MOV ECX,ESI */
    {   /* 008bf50f CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf514u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8bf50fu; recomp_jump(c, 0x8bf514u); return;
}
__attribute__((noinline)) void fn_008bf514(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb515acu);  /* 008bf514 MOV EAX,dword ptr [0xb515ac] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008bf519 MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008bf51c CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bf51e MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bf520u; recomp_jump(c, 0x8bf551u); return; }  /* 008bf520 JE 0x8bf551 */
    c->eip = 0x8bf520u; recomp_jump(c, 0x8bf522u); return;
}
__attribute__((noinline)) void fn_008bf522(X86 *RECOMP_CTX c) {
    {   /* 008bf522 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf524u; recomp_jump(c, 0x8bf540u); return; }  /* 008bf524 JE 0x8bf540 */
    c->eip = 0x8bf524u; recomp_jump(c, 0x8bf526u); return;
}
__attribute__((noinline)) void fn_008bf526(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 008bf526 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 008bf529 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf52a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf530u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf52au; recomp_jump(c, 0x8bf530u); return;
}
__attribute__((noinline)) void fn_008bf530(X86 *RECOMP_CTX c) {
    {   /* 008bf530 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf532u; recomp_jump(c, 0x8bf540u); return; }  /* 008bf532 JNE 0x8bf540 */
    c->eip = 0x8bf532u; recomp_jump(c, 0x8bf534u); return;
}
__attribute__((noinline)) void fn_008bf534(X86 *RECOMP_CTX c) {
    {   /* 008bf534 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf536u; recomp_jump(c, 0x8bf540u); return; }  /* 008bf536 JE 0x8bf540 */
    c->eip = 0x8bf536u; recomp_jump(c, 0x8bf538u); return;
}
__attribute__((noinline)) void fn_008bf538(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008bf538 MOV EAX,dword ptr [EDI] */
    {   /* 008bf53a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bf53c MOV ECX,EDI */
    {   /* 008bf53e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf540u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf53eu; recomp_jump(c, 0x8bf540u); return;
}
__attribute__((noinline)) void fn_008bf540(X86 *RECOMP_CTX c) {
    {   /* 008bf540 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 008bf542 MOV dword ptr [ESI + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x8bf545u; recomp_jump(c, 0x8bf551u); return; }  /* 008bf545 JE 0x8bf551 */
    c->eip = 0x8bf545u; recomp_jump(c, 0x8bf547u); return;
}
__attribute__((noinline)) void fn_008bf547(X86 *RECOMP_CTX c) {
    {   /* 008bf547 ADD EBP,0x4 */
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
    {   /* 008bf54a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf54b CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf551u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf54bu; recomp_jump(c, 0x8bf551u); return;
}
__attribute__((noinline)) void fn_008bf551(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb517b8u);  /* 008bf551 MOV EAX,dword ptr [0xb517b8] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008bf556 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008bf559 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bf55b MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bf55du; recomp_jump(c, 0x8bf58eu); return; }  /* 008bf55d JE 0x8bf58e */
    c->eip = 0x8bf55du; recomp_jump(c, 0x8bf55fu); return;
}
__attribute__((noinline)) void fn_008bf55f(X86 *RECOMP_CTX c) {
    {   /* 008bf55f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf561u; recomp_jump(c, 0x8bf57du); return; }  /* 008bf561 JE 0x8bf57d */
    c->eip = 0x8bf561u; recomp_jump(c, 0x8bf563u); return;
}
__attribute__((noinline)) void fn_008bf563(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008bf563 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008bf566 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf567 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf56du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf567u; recomp_jump(c, 0x8bf56du); return;
}
__attribute__((noinline)) void fn_008bf56d(X86 *RECOMP_CTX c) {
    {   /* 008bf56d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf56fu; recomp_jump(c, 0x8bf57du); return; }  /* 008bf56f JNE 0x8bf57d */
    c->eip = 0x8bf56fu; recomp_jump(c, 0x8bf571u); return;
}
__attribute__((noinline)) void fn_008bf571(X86 *RECOMP_CTX c) {
    {   /* 008bf571 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf573u; recomp_jump(c, 0x8bf57du); return; }  /* 008bf573 JE 0x8bf57d */
    c->eip = 0x8bf573u; recomp_jump(c, 0x8bf575u); return;
}
__attribute__((noinline)) void fn_008bf575(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008bf575 MOV EDX,dword ptr [EDI] */
    {   /* 008bf577 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bf579 MOV ECX,EDI */
    {   /* 008bf57b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf57du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf57bu; recomp_jump(c, 0x8bf57du); return;
}
__attribute__((noinline)) void fn_008bf57d(X86 *RECOMP_CTX c) {
    {   /* 008bf57d TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[5]));  /* 008bf57f MOV dword ptr [ESI + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8bf582u; recomp_jump(c, 0x8bf58eu); return; }  /* 008bf582 JE 0x8bf58e */
    c->eip = 0x8bf582u; recomp_jump(c, 0x8bf584u); return;
}
__attribute__((noinline)) void fn_008bf584(X86 *RECOMP_CTX c) {
    {   /* 008bf584 ADD EBP,0x4 */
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
    {   /* 008bf587 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf588 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf58eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf588u; recomp_jump(c, 0x8bf58eu); return;
}
__attribute__((noinline)) void fn_008bf58e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf58e MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf591 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf593u; recomp_jump(c, 0x8bf59du); return; }  /* 008bf593 JNE 0x8bf59d */
    c->eip = 0x8bf593u; recomp_jump(c, 0x8bf595u); return;
}
__attribute__((noinline)) void fn_008bf595(X86 *RECOMP_CTX c) {
    {   /* 008bf595 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf59au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf595u; recomp_jump(c, 0x8bf59au); return;
}
__attribute__((noinline)) void fn_008bf59a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf59a MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf59au; recomp_jump(c, 0x8bf59du); return;
}
__attribute__((noinline)) void fn_008bf59d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf59d MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf5a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf5a2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf5a4 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf5a6 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf5abu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf5a6u; recomp_jump(c, 0x8bf5abu); return;
}
__attribute__((noinline)) void fn_008bf5ab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf5ab MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf5ae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf5b0u; recomp_jump(c, 0x8bf5bau); return; }  /* 008bf5b0 JNE 0x8bf5ba */
    c->eip = 0x8bf5b0u; recomp_jump(c, 0x8bf5b2u); return;
}
__attribute__((noinline)) void fn_008bf5b2(X86 *RECOMP_CTX c) {
    {   /* 008bf5b2 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf5b7u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf5b2u; recomp_jump(c, 0x8bf5b7u); return;
}
__attribute__((noinline)) void fn_008bf5b7(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf5b7 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf5b7u; recomp_jump(c, 0x8bf5bau); return;
}
__attribute__((noinline)) void fn_008bf5ba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf5ba MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf5bd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf5bf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf5c1 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf5c3 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf5c8u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf5c3u; recomp_jump(c, 0x8bf5c8u); return;
}
__attribute__((noinline)) void fn_008bf5c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf5c8 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf5cb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf5cdu; recomp_jump(c, 0x8bf5d7u); return; }  /* 008bf5cd JNE 0x8bf5d7 */
    c->eip = 0x8bf5cdu; recomp_jump(c, 0x8bf5cfu); return;
}
__attribute__((noinline)) void fn_008bf5cf(X86 *RECOMP_CTX c) {
    {   /* 008bf5cf CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf5d4u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf5cfu; recomp_jump(c, 0x8bf5d4u); return;
}
__attribute__((noinline)) void fn_008bf5d4(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf5d4 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf5d4u; recomp_jump(c, 0x8bf5d7u); return;
}
__attribute__((noinline)) void fn_008bf5d7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf5d7 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf5da PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf5dc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf5de PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf5e0 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf5e5u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf5e0u; recomp_jump(c, 0x8bf5e5u); return;
}
__attribute__((noinline)) void fn_008bf5e5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf5e5 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf5e8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf5eau; recomp_jump(c, 0x8bf5f4u); return; }  /* 008bf5ea JNE 0x8bf5f4 */
    c->eip = 0x8bf5eau; recomp_jump(c, 0x8bf5ecu); return;
}
__attribute__((noinline)) void fn_008bf5ec(X86 *RECOMP_CTX c) {
    {   /* 008bf5ec CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf5f1u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf5ecu; recomp_jump(c, 0x8bf5f1u); return;
}
__attribute__((noinline)) void fn_008bf5f1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf5f1 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf5f1u; recomp_jump(c, 0x8bf5f4u); return;
}
__attribute__((noinline)) void fn_008bf5f4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf5f4 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf5f7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf5f9 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf5fb PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf5fd CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf602u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf5fdu; recomp_jump(c, 0x8bf602u); return;
}
__attribute__((noinline)) void fn_008bf602(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf602 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf605 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf607u; recomp_jump(c, 0x8bf611u); return; }  /* 008bf607 JNE 0x8bf611 */
    c->eip = 0x8bf607u; recomp_jump(c, 0x8bf609u); return;
}
__attribute__((noinline)) void fn_008bf609(X86 *RECOMP_CTX c) {
    {   /* 008bf609 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf60eu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf609u; recomp_jump(c, 0x8bf60eu); return;
}
__attribute__((noinline)) void fn_008bf60e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf60e MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf60eu; recomp_jump(c, 0x8bf611u); return;
}
__attribute__((noinline)) void fn_008bf611(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf611 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf614 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf616 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf618 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf61a CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf61fu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf61au; recomp_jump(c, 0x8bf61fu); return;
}
__attribute__((noinline)) void fn_008bf61f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf61f MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf622 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf624u; recomp_jump(c, 0x8bf62eu); return; }  /* 008bf624 JNE 0x8bf62e */
    c->eip = 0x8bf624u; recomp_jump(c, 0x8bf626u); return;
}
__attribute__((noinline)) void fn_008bf626(X86 *RECOMP_CTX c) {
    {   /* 008bf626 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf62bu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf626u; recomp_jump(c, 0x8bf62bu); return;
}
__attribute__((noinline)) void fn_008bf62b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf62b MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf62bu; recomp_jump(c, 0x8bf62eu); return;
}
__attribute__((noinline)) void fn_008bf62e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf62e MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf631 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf633 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf635 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf637 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf63cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf637u; recomp_jump(c, 0x8bf63cu); return;
}
__attribute__((noinline)) void fn_008bf63c(X86 *RECOMP_CTX c) {
    {   /* 008bf63c CMP ESI,dword ptr [0xb51ad4] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb51ad4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb50070u, (uint32_t)(0x40008u));  /* 008bf642 MOV dword ptr [0xb50070],0x40008 */
    wr32(0xb506f8u, (uint32_t)(0x4u));  /* 008bf64c MOV dword ptr [0xb506f8],0x4 */
    if (c->eflags_zf) { c->eip = 0x8bf656u; recomp_jump(c, 0x8bf675u); return; }  /* 008bf656 JE 0x8bf675 */
    c->eip = 0x8bf656u; recomp_jump(c, 0x8bf658u); return;
}
__attribute__((noinline)) void fn_008bf658(X86 *RECOMP_CTX c) {
    {   /* 008bf658 DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8bf65bu; recomp_jump(c, 0x8bf664u); return; }  /* 008bf65b JNE 0x8bf664 */
    c->eip = 0x8bf65bu; recomp_jump(c, 0x8bf65du); return;
}
__attribute__((noinline)) void fn_008bf65d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008bf65d MOV ECX,ESI */
    {   /* 008bf65f CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf664u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8bf65fu; recomp_jump(c, 0x8bf664u); return;
}
__attribute__((noinline)) void fn_008bf664(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb51ad4u);  /* 008bf664 MOV ESI,dword ptr [0xb51ad4] */
    {   /* 008bf66a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008bf66c MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8bf670u; recomp_jump(c, 0x8bf675u); return; }  /* 008bf670 JE 0x8bf675 */
    c->eip = 0x8bf670u; recomp_jump(c, 0x8bf672u); return;
}
__attribute__((noinline)) void fn_008bf672(X86 *RECOMP_CTX c) {
    {   /* 008bf672 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    c->eip = 0x8bf672u; recomp_jump(c, 0x8bf675u); return;
}
__attribute__((noinline)) void fn_008bf675(X86 *RECOMP_CTX c) {
    {   /* 008bf675 CMP dword ptr [ESI + 0x18],0x2 */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    if (!c->eflags_cf) { c->eip = 0x8bf679u; recomp_jump(c, 0x8bf765u); return; }  /* 008bf679 JAE 0x8bf765 */
    c->eip = 0x8bf679u; recomp_jump(c, 0x8bf67fu); return;
}
__attribute__((noinline)) void fn_008bf67f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008bf67f LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008bf683 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf684 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf689u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8bf684u; recomp_jump(c, 0x8bf689u); return;
}
__attribute__((noinline)) void fn_008bf689(X86 *RECOMP_CTX c) {
    {   /* 008bf689 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 008bf68c MOV EDI,EAX */
    {   /* 008bf68e CMP EBX,dword ptr [EDI] */
        uint32_t a_ = c->r[3], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0xdu));  /* 008bf690 MOV byte ptr [ESP + 0x24],0xd */
    if (c->eflags_zf) { c->eip = 0x8bf695u; recomp_jump(c, 0x8bf6b4u); return; }  /* 008bf695 JE 0x8bf6b4 */
    c->eip = 0x8bf695u; recomp_jump(c, 0x8bf697u); return;
}
__attribute__((noinline)) void fn_008bf697(X86 *RECOMP_CTX c) {
    {   /* 008bf697 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf699u; recomp_jump(c, 0x8bf6a7u); return; }  /* 008bf699 JE 0x8bf6a7 */
    c->eip = 0x8bf699u; recomp_jump(c, 0x8bf69bu); return;
}
__attribute__((noinline)) void fn_008bf69b(X86 *RECOMP_CTX c) {
    {   /* 008bf69b DEC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8bf69eu; recomp_jump(c, 0x8bf6a7u); return; }  /* 008bf69e JNE 0x8bf6a7 */
    c->eip = 0x8bf69eu; recomp_jump(c, 0x8bf6a0u); return;
}
__attribute__((noinline)) void fn_008bf6a0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 008bf6a0 MOV ECX,EBX */
    {   /* 008bf6a2 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf6a7u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bf6a2u; recomp_jump(c, 0x8bf6a7u); return;
}
__attribute__((noinline)) void fn_008bf6a7(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[7]);  /* 008bf6a7 MOV EBX,dword ptr [EDI] */
    {   /* 008bf6a9 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 008bf6ab MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x8bf6afu; recomp_jump(c, 0x8bf6b4u); return; }  /* 008bf6af JE 0x8bf6b4 */
    c->eip = 0x8bf6afu; recomp_jump(c, 0x8bf6b1u); return;
}
__attribute__((noinline)) void fn_008bf6b1(X86 *RECOMP_CTX c) {
    {   /* 008bf6b1 INC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    c->eip = 0x8bf6b1u; recomp_jump(c, 0x8bf6b4u); return;
}
__attribute__((noinline)) void fn_008bf6b4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008bf6b4 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008bf6b8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008bf6ba MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8bf6bfu; recomp_jump(c, 0x8bf6d7u); return; }  /* 008bf6bf JE 0x8bf6d7 */
    c->eip = 0x8bf6bfu; recomp_jump(c, 0x8bf6c1u); return;
}
__attribute__((noinline)) void fn_008bf6c1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008bf6c1 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008bf6c4 MOV ECX,EAX */
    {   /* 008bf6c6 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008bf6c9 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008bf6ca MOV EDX,EDI */
    {   /* 008bf6cc TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008bf6ce MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8bf6d0u; recomp_jump(c, 0x8bf6d7u); return; }  /* 008bf6d0 JNE 0x8bf6d7 */
    c->eip = 0x8bf6d0u; recomp_jump(c, 0x8bf6d2u); return;
}
__attribute__((noinline)) void fn_008bf6d2(X86 *RECOMP_CTX c) {
    {   /* 008bf6d2 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf6d7u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bf6d2u; recomp_jump(c, 0x8bf6d7u); return;
}
__attribute__((noinline)) void fn_008bf6d7(X86 *RECOMP_CTX c) {
    {   /* 008bf6d7 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf6d9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf6db PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf6dd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf6de CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf6e3u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8bf6deu; recomp_jump(c, 0x8bf6e3u); return;
}
__attribute__((noinline)) void fn_008bf6e3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 008bf6e3 MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 008bf6e6 ADD ESP,0x10 */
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
    {   /* 008bf6e9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf6ea PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008bf6eb MOV ECX,ESI */
    {   /* 008bf6ed CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf6f2u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8bf6edu; recomp_jump(c, 0x8bf6f2u); return;
}
__attribute__((noinline)) void fn_008bf6f2(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 008bf6f2 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 008bf6f6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf6f7 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf6fcu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8bf6f7u; recomp_jump(c, 0x8bf6fcu); return;
}
__attribute__((noinline)) void fn_008bf6fc(X86 *RECOMP_CTX c) {
    {   /* 008bf6fc ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 008bf6ff MOV EDI,EAX */
    {   /* 008bf701 CMP EBX,dword ptr [EDI] */
        uint32_t a_ = c->r[3], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0xeu));  /* 008bf703 MOV byte ptr [ESP + 0x24],0xe */
    if (c->eflags_zf) { c->eip = 0x8bf708u; recomp_jump(c, 0x8bf727u); return; }  /* 008bf708 JE 0x8bf727 */
    c->eip = 0x8bf708u; recomp_jump(c, 0x8bf70au); return;
}
__attribute__((noinline)) void fn_008bf70a(X86 *RECOMP_CTX c) {
    {   /* 008bf70a TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf70cu; recomp_jump(c, 0x8bf71au); return; }  /* 008bf70c JE 0x8bf71a */
    c->eip = 0x8bf70cu; recomp_jump(c, 0x8bf70eu); return;
}
__attribute__((noinline)) void fn_008bf70e(X86 *RECOMP_CTX c) {
    {   /* 008bf70e DEC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8bf711u; recomp_jump(c, 0x8bf71au); return; }  /* 008bf711 JNE 0x8bf71a */
    c->eip = 0x8bf711u; recomp_jump(c, 0x8bf713u); return;
}
__attribute__((noinline)) void fn_008bf713(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 008bf713 MOV ECX,EBX */
    {   /* 008bf715 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf71au);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bf715u; recomp_jump(c, 0x8bf71au); return;
}
__attribute__((noinline)) void fn_008bf71a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[7]);  /* 008bf71a MOV EBX,dword ptr [EDI] */
    {   /* 008bf71c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 008bf71e MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x8bf722u; recomp_jump(c, 0x8bf727u); return; }  /* 008bf722 JE 0x8bf727 */
    c->eip = 0x8bf722u; recomp_jump(c, 0x8bf724u); return;
}
__attribute__((noinline)) void fn_008bf724(X86 *RECOMP_CTX c) {
    {   /* 008bf724 INC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    c->eip = 0x8bf724u; recomp_jump(c, 0x8bf727u); return;
}
__attribute__((noinline)) void fn_008bf727(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008bf727 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008bf72b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008bf72d MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8bf732u; recomp_jump(c, 0x8bf74au); return; }  /* 008bf732 JE 0x8bf74a */
    c->eip = 0x8bf732u; recomp_jump(c, 0x8bf734u); return;
}
__attribute__((noinline)) void fn_008bf734(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008bf734 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008bf737 MOV ECX,EAX */
    {   /* 008bf739 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008bf73c DEC EDI */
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
    c->r[2] = c->r[7];  /* 008bf73d MOV EDX,EDI */
    {   /* 008bf73f TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008bf741 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8bf743u; recomp_jump(c, 0x8bf74au); return; }  /* 008bf743 JNE 0x8bf74a */
    c->eip = 0x8bf743u; recomp_jump(c, 0x8bf745u); return;
}
__attribute__((noinline)) void fn_008bf745(X86 *RECOMP_CTX c) {
    {   /* 008bf745 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf74au);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bf745u; recomp_jump(c, 0x8bf74au); return;
}
__attribute__((noinline)) void fn_008bf74a(X86 *RECOMP_CTX c) {
    {   /* 008bf74a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf74c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf74e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf750 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf751 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf756u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8bf751u; recomp_jump(c, 0x8bf756u); return;
}
__attribute__((noinline)) void fn_008bf756(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 008bf756 MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 008bf759 ADD ESP,0x10 */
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
    {   /* 008bf75c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf75d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008bf75e MOV ECX,ESI */
    {   /* 008bf760 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf765u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8bf760u; recomp_jump(c, 0x8bf765u); return;
}
__attribute__((noinline)) void fn_008bf765(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb515fcu);  /* 008bf765 MOV EAX,dword ptr [0xb515fc] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008bf76a MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008bf76d CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bf76f MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bf771u; recomp_jump(c, 0x8bf7a2u); return; }  /* 008bf771 JE 0x8bf7a2 */
    c->eip = 0x8bf771u; recomp_jump(c, 0x8bf773u); return;
}
__attribute__((noinline)) void fn_008bf773(X86 *RECOMP_CTX c) {
    {   /* 008bf773 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf775u; recomp_jump(c, 0x8bf791u); return; }  /* 008bf775 JE 0x8bf791 */
    c->eip = 0x8bf775u; recomp_jump(c, 0x8bf777u); return;
}
__attribute__((noinline)) void fn_008bf777(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008bf777 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008bf77a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf77b CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf781u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf77bu; recomp_jump(c, 0x8bf781u); return;
}
__attribute__((noinline)) void fn_008bf781(X86 *RECOMP_CTX c) {
    {   /* 008bf781 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf783u; recomp_jump(c, 0x8bf791u); return; }  /* 008bf783 JNE 0x8bf791 */
    c->eip = 0x8bf783u; recomp_jump(c, 0x8bf785u); return;
}
__attribute__((noinline)) void fn_008bf785(X86 *RECOMP_CTX c) {
    {   /* 008bf785 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf787u; recomp_jump(c, 0x8bf791u); return; }  /* 008bf787 JE 0x8bf791 */
    c->eip = 0x8bf787u; recomp_jump(c, 0x8bf789u); return;
}
__attribute__((noinline)) void fn_008bf789(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008bf789 MOV EDX,dword ptr [EDI] */
    {   /* 008bf78b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bf78d MOV ECX,EDI */
    {   /* 008bf78f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf791u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf78fu; recomp_jump(c, 0x8bf791u); return;
}
__attribute__((noinline)) void fn_008bf791(X86 *RECOMP_CTX c) {
    {   /* 008bf791 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 008bf793 MOV dword ptr [ESI + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x8bf796u; recomp_jump(c, 0x8bf7a2u); return; }  /* 008bf796 JE 0x8bf7a2 */
    c->eip = 0x8bf796u; recomp_jump(c, 0x8bf798u); return;
}
__attribute__((noinline)) void fn_008bf798(X86 *RECOMP_CTX c) {
    {   /* 008bf798 ADD EBP,0x4 */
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
    {   /* 008bf79b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf79c CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf7a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf79cu; recomp_jump(c, 0x8bf7a2u); return;
}
__attribute__((noinline)) void fn_008bf7a2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51848u);  /* 008bf7a2 MOV EAX,dword ptr [0xb51848] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008bf7a7 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008bf7aa CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bf7ac MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bf7aeu; recomp_jump(c, 0x8bf7dfu); return; }  /* 008bf7ae JE 0x8bf7df */
    c->eip = 0x8bf7aeu; recomp_jump(c, 0x8bf7b0u); return;
}
__attribute__((noinline)) void fn_008bf7b0(X86 *RECOMP_CTX c) {
    {   /* 008bf7b0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf7b2u; recomp_jump(c, 0x8bf7ceu); return; }  /* 008bf7b2 JE 0x8bf7ce */
    c->eip = 0x8bf7b2u; recomp_jump(c, 0x8bf7b4u); return;
}
__attribute__((noinline)) void fn_008bf7b4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008bf7b4 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008bf7b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf7b8 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf7beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf7b8u; recomp_jump(c, 0x8bf7beu); return;
}
__attribute__((noinline)) void fn_008bf7be(X86 *RECOMP_CTX c) {
    {   /* 008bf7be TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf7c0u; recomp_jump(c, 0x8bf7ceu); return; }  /* 008bf7c0 JNE 0x8bf7ce */
    c->eip = 0x8bf7c0u; recomp_jump(c, 0x8bf7c2u); return;
}
__attribute__((noinline)) void fn_008bf7c2(X86 *RECOMP_CTX c) {
    {   /* 008bf7c2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf7c4u; recomp_jump(c, 0x8bf7ceu); return; }  /* 008bf7c4 JE 0x8bf7ce */
    c->eip = 0x8bf7c4u; recomp_jump(c, 0x8bf7c6u); return;
}
__attribute__((noinline)) void fn_008bf7c6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008bf7c6 MOV EDX,dword ptr [EDI] */
    {   /* 008bf7c8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bf7ca MOV ECX,EDI */
    {   /* 008bf7cc CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf7ceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf7ccu; recomp_jump(c, 0x8bf7ceu); return;
}
__attribute__((noinline)) void fn_008bf7ce(X86 *RECOMP_CTX c) {
    {   /* 008bf7ce TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[5]));  /* 008bf7d0 MOV dword ptr [ESI + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8bf7d3u; recomp_jump(c, 0x8bf7dfu); return; }  /* 008bf7d3 JE 0x8bf7df */
    c->eip = 0x8bf7d3u; recomp_jump(c, 0x8bf7d5u); return;
}
__attribute__((noinline)) void fn_008bf7d5(X86 *RECOMP_CTX c) {
    {   /* 008bf7d5 ADD EBP,0x4 */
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
    {   /* 008bf7d8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf7d9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf7dfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf7d9u; recomp_jump(c, 0x8bf7dfu); return;
}
__attribute__((noinline)) void fn_008bf7df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf7df MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf7e2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf7e4u; recomp_jump(c, 0x8bf7eeu); return; }  /* 008bf7e4 JNE 0x8bf7ee */
    c->eip = 0x8bf7e4u; recomp_jump(c, 0x8bf7e6u); return;
}
__attribute__((noinline)) void fn_008bf7e6(X86 *RECOMP_CTX c) {
    {   /* 008bf7e6 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf7ebu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf7e6u; recomp_jump(c, 0x8bf7ebu); return;
}
__attribute__((noinline)) void fn_008bf7eb(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf7eb MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf7ebu; recomp_jump(c, 0x8bf7eeu); return;
}
__attribute__((noinline)) void fn_008bf7ee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf7ee MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf7f1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf7f3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf7f5 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf7f7 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf7fcu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf7f7u; recomp_jump(c, 0x8bf7fcu); return;
}
__attribute__((noinline)) void fn_008bf7fc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf7fc MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf7ff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf801u; recomp_jump(c, 0x8bf80bu); return; }  /* 008bf801 JNE 0x8bf80b */
    c->eip = 0x8bf801u; recomp_jump(c, 0x8bf803u); return;
}
__attribute__((noinline)) void fn_008bf803(X86 *RECOMP_CTX c) {
    {   /* 008bf803 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf808u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf803u; recomp_jump(c, 0x8bf808u); return;
}
__attribute__((noinline)) void fn_008bf808(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf808 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf808u; recomp_jump(c, 0x8bf80bu); return;
}
__attribute__((noinline)) void fn_008bf80b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf80b MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf80e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf810 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf812 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf814 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf819u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf814u; recomp_jump(c, 0x8bf819u); return;
}
__attribute__((noinline)) void fn_008bf819(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf819 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf81c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf81eu; recomp_jump(c, 0x8bf828u); return; }  /* 008bf81e JNE 0x8bf828 */
    c->eip = 0x8bf81eu; recomp_jump(c, 0x8bf820u); return;
}
__attribute__((noinline)) void fn_008bf820(X86 *RECOMP_CTX c) {
    {   /* 008bf820 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf825u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf820u; recomp_jump(c, 0x8bf825u); return;
}
__attribute__((noinline)) void fn_008bf825(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf825 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf825u; recomp_jump(c, 0x8bf828u); return;
}
__attribute__((noinline)) void fn_008bf828(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf828 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf82b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf82d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf82f PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf831 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf836u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf831u; recomp_jump(c, 0x8bf836u); return;
}
__attribute__((noinline)) void fn_008bf836(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf836 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf839 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf83bu; recomp_jump(c, 0x8bf845u); return; }  /* 008bf83b JNE 0x8bf845 */
    c->eip = 0x8bf83bu; recomp_jump(c, 0x8bf83du); return;
}
__attribute__((noinline)) void fn_008bf83d(X86 *RECOMP_CTX c) {
    {   /* 008bf83d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf842u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf83du; recomp_jump(c, 0x8bf842u); return;
}
__attribute__((noinline)) void fn_008bf842(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf842 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf842u; recomp_jump(c, 0x8bf845u); return;
}
__attribute__((noinline)) void fn_008bf845(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf845 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf848 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf84a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf84c PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf84e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf853u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf84eu; recomp_jump(c, 0x8bf853u); return;
}
__attribute__((noinline)) void fn_008bf853(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf853 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf856 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf858u; recomp_jump(c, 0x8bf862u); return; }  /* 008bf858 JNE 0x8bf862 */
    c->eip = 0x8bf858u; recomp_jump(c, 0x8bf85au); return;
}
__attribute__((noinline)) void fn_008bf85a(X86 *RECOMP_CTX c) {
    {   /* 008bf85a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf85fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf85au; recomp_jump(c, 0x8bf85fu); return;
}
__attribute__((noinline)) void fn_008bf85f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf85f MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf85fu; recomp_jump(c, 0x8bf862u); return;
}
__attribute__((noinline)) void fn_008bf862(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf862 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf865 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf867 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf869 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf86b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf870u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf86bu; recomp_jump(c, 0x8bf870u); return;
}
__attribute__((noinline)) void fn_008bf870(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf870 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf873 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf875u; recomp_jump(c, 0x8bf87fu); return; }  /* 008bf875 JNE 0x8bf87f */
    c->eip = 0x8bf875u; recomp_jump(c, 0x8bf877u); return;
}
__attribute__((noinline)) void fn_008bf877(X86 *RECOMP_CTX c) {
    {   /* 008bf877 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf87cu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf877u; recomp_jump(c, 0x8bf87cu); return;
}
__attribute__((noinline)) void fn_008bf87c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf87c MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf87cu; recomp_jump(c, 0x8bf87fu); return;
}
__attribute__((noinline)) void fn_008bf87f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf87f MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf882 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf884 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf886 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf888 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf88du);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf888u; recomp_jump(c, 0x8bf88du); return;
}
__attribute__((noinline)) void fn_008bf88d(X86 *RECOMP_CTX c) {
    {   /* 008bf88d CMP ESI,dword ptr [0xb520ec] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb520ecu);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb50074u, (uint32_t)(0x40008u));  /* 008bf893 MOV dword ptr [0xb50074],0x40008 */
    wr32(0xb506fcu, (uint32_t)(0x84u));  /* 008bf89d MOV dword ptr [0xb506fc],0x84 */
    wr32(0xb50d84u, (uint32_t)(0x4u));  /* 008bf8a7 MOV dword ptr [0xb50d84],0x4 */
    if (c->eflags_zf) { c->eip = 0x8bf8b1u; recomp_jump(c, 0x8bf8d0u); return; }  /* 008bf8b1 JE 0x8bf8d0 */
    c->eip = 0x8bf8b1u; recomp_jump(c, 0x8bf8b3u); return;
}
__attribute__((noinline)) void fn_008bf8b3(X86 *RECOMP_CTX c) {
    {   /* 008bf8b3 DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8bf8b6u; recomp_jump(c, 0x8bf8bfu); return; }  /* 008bf8b6 JNE 0x8bf8bf */
    c->eip = 0x8bf8b6u; recomp_jump(c, 0x8bf8b8u); return;
}
__attribute__((noinline)) void fn_008bf8b8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008bf8b8 MOV ECX,ESI */
    {   /* 008bf8ba CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf8bfu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8bf8bau; recomp_jump(c, 0x8bf8bfu); return;
}
__attribute__((noinline)) void fn_008bf8bf(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb520ecu);  /* 008bf8bf MOV ESI,dword ptr [0xb520ec] */
    {   /* 008bf8c5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008bf8c7 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8bf8cbu; recomp_jump(c, 0x8bf8d0u); return; }  /* 008bf8cb JE 0x8bf8d0 */
    c->eip = 0x8bf8cbu; recomp_jump(c, 0x8bf8cdu); return;
}
__attribute__((noinline)) void fn_008bf8cd(X86 *RECOMP_CTX c) {
    {   /* 008bf8cd INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    c->eip = 0x8bf8cdu; recomp_jump(c, 0x8bf8d0u); return;
}
__attribute__((noinline)) void fn_008bf8d0(X86 *RECOMP_CTX c) {
    {   /* 008bf8d0 CMP dword ptr [ESI + 0x18],0x1 */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    if (!c->eflags_cf) { c->eip = 0x8bf8d4u; recomp_jump(c, 0x8bf949u); return; }  /* 008bf8d4 JAE 0x8bf949 */
    c->eip = 0x8bf8d4u; recomp_jump(c, 0x8bf8d6u); return;
}
__attribute__((noinline)) void fn_008bf8d6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008bf8d6 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008bf8da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf8db CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf8e0u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8bf8dbu; recomp_jump(c, 0x8bf8e0u); return;
}
__attribute__((noinline)) void fn_008bf8e0(X86 *RECOMP_CTX c) {
    {   /* 008bf8e0 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 008bf8e3 MOV EDI,EAX */
    {   /* 008bf8e5 CMP EBX,dword ptr [EDI] */
        uint32_t a_ = c->r[3], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0xfu));  /* 008bf8e7 MOV byte ptr [ESP + 0x24],0xf */
    if (c->eflags_zf) { c->eip = 0x8bf8ecu; recomp_jump(c, 0x8bf90bu); return; }  /* 008bf8ec JE 0x8bf90b */
    c->eip = 0x8bf8ecu; recomp_jump(c, 0x8bf8eeu); return;
}
__attribute__((noinline)) void fn_008bf8ee(X86 *RECOMP_CTX c) {
    {   /* 008bf8ee TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf8f0u; recomp_jump(c, 0x8bf8feu); return; }  /* 008bf8f0 JE 0x8bf8fe */
    c->eip = 0x8bf8f0u; recomp_jump(c, 0x8bf8f2u); return;
}
__attribute__((noinline)) void fn_008bf8f2(X86 *RECOMP_CTX c) {
    {   /* 008bf8f2 DEC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8bf8f5u; recomp_jump(c, 0x8bf8feu); return; }  /* 008bf8f5 JNE 0x8bf8fe */
    c->eip = 0x8bf8f5u; recomp_jump(c, 0x8bf8f7u); return;
}
__attribute__((noinline)) void fn_008bf8f7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 008bf8f7 MOV ECX,EBX */
    {   /* 008bf8f9 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf8feu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bf8f9u; recomp_jump(c, 0x8bf8feu); return;
}
__attribute__((noinline)) void fn_008bf8fe(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[7]);  /* 008bf8fe MOV EBX,dword ptr [EDI] */
    {   /* 008bf900 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 008bf902 MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x8bf906u; recomp_jump(c, 0x8bf90bu); return; }  /* 008bf906 JE 0x8bf90b */
    c->eip = 0x8bf906u; recomp_jump(c, 0x8bf908u); return;
}
__attribute__((noinline)) void fn_008bf908(X86 *RECOMP_CTX c) {
    {   /* 008bf908 INC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    c->eip = 0x8bf908u; recomp_jump(c, 0x8bf90bu); return;
}
__attribute__((noinline)) void fn_008bf90b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008bf90b MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008bf90f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008bf911 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8bf916u; recomp_jump(c, 0x8bf92eu); return; }  /* 008bf916 JE 0x8bf92e */
    c->eip = 0x8bf916u; recomp_jump(c, 0x8bf918u); return;
}
__attribute__((noinline)) void fn_008bf918(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008bf918 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008bf91b MOV ECX,EAX */
    {   /* 008bf91d ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008bf920 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008bf921 MOV EDX,EDI */
    {   /* 008bf923 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008bf925 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8bf927u; recomp_jump(c, 0x8bf92eu); return; }  /* 008bf927 JNE 0x8bf92e */
    c->eip = 0x8bf927u; recomp_jump(c, 0x8bf929u); return;
}
__attribute__((noinline)) void fn_008bf929(X86 *RECOMP_CTX c) {
    {   /* 008bf929 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf92eu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bf929u; recomp_jump(c, 0x8bf92eu); return;
}
__attribute__((noinline)) void fn_008bf92e(X86 *RECOMP_CTX c) {
    {   /* 008bf92e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf930 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf932 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf934 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf935 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf93au);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8bf935u; recomp_jump(c, 0x8bf93au); return;
}
__attribute__((noinline)) void fn_008bf93a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 008bf93a MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 008bf93d ADD ESP,0x10 */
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
    {   /* 008bf940 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf941 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008bf942 MOV ECX,ESI */
    {   /* 008bf944 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf949u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8bf944u; recomp_jump(c, 0x8bf949u); return;
}
__attribute__((noinline)) void fn_008bf949(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51590u);  /* 008bf949 MOV EAX,dword ptr [0xb51590] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008bf94e MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008bf951 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bf953 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bf955u; recomp_jump(c, 0x8bf986u); return; }  /* 008bf955 JE 0x8bf986 */
    c->eip = 0x8bf955u; recomp_jump(c, 0x8bf957u); return;
}
__attribute__((noinline)) void fn_008bf957(X86 *RECOMP_CTX c) {
    {   /* 008bf957 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf959u; recomp_jump(c, 0x8bf975u); return; }  /* 008bf959 JE 0x8bf975 */
    c->eip = 0x8bf959u; recomp_jump(c, 0x8bf95bu); return;
}
__attribute__((noinline)) void fn_008bf95b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 008bf95b LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 008bf95e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf95f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf965u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf95fu; recomp_jump(c, 0x8bf965u); return;
}
__attribute__((noinline)) void fn_008bf965(X86 *RECOMP_CTX c) {
    {   /* 008bf965 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf967u; recomp_jump(c, 0x8bf975u); return; }  /* 008bf967 JNE 0x8bf975 */
    c->eip = 0x8bf967u; recomp_jump(c, 0x8bf969u); return;
}
__attribute__((noinline)) void fn_008bf969(X86 *RECOMP_CTX c) {
    {   /* 008bf969 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf96bu; recomp_jump(c, 0x8bf975u); return; }  /* 008bf96b JE 0x8bf975 */
    c->eip = 0x8bf96bu; recomp_jump(c, 0x8bf96du); return;
}
__attribute__((noinline)) void fn_008bf96d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008bf96d MOV EAX,dword ptr [EDI] */
    {   /* 008bf96f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bf971 MOV ECX,EDI */
    {   /* 008bf973 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf975u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf973u; recomp_jump(c, 0x8bf975u); return;
}
__attribute__((noinline)) void fn_008bf975(X86 *RECOMP_CTX c) {
    {   /* 008bf975 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 008bf977 MOV dword ptr [ESI + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x8bf97au; recomp_jump(c, 0x8bf986u); return; }  /* 008bf97a JE 0x8bf986 */
    c->eip = 0x8bf97au; recomp_jump(c, 0x8bf97cu); return;
}
__attribute__((noinline)) void fn_008bf97c(X86 *RECOMP_CTX c) {
    {   /* 008bf97c ADD EBP,0x4 */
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
    {   /* 008bf97f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf980 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf986u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf980u; recomp_jump(c, 0x8bf986u); return;
}
__attribute__((noinline)) void fn_008bf986(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb5184cu);  /* 008bf986 MOV EAX,dword ptr [0xb5184c] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008bf98b MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008bf98e CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bf990 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bf992u; recomp_jump(c, 0x8bf9c3u); return; }  /* 008bf992 JE 0x8bf9c3 */
    c->eip = 0x8bf992u; recomp_jump(c, 0x8bf994u); return;
}
__attribute__((noinline)) void fn_008bf994(X86 *RECOMP_CTX c) {
    {   /* 008bf994 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf996u; recomp_jump(c, 0x8bf9b2u); return; }  /* 008bf996 JE 0x8bf9b2 */
    c->eip = 0x8bf996u; recomp_jump(c, 0x8bf998u); return;
}
__attribute__((noinline)) void fn_008bf998(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008bf998 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008bf99b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf99c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf9a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf99cu; recomp_jump(c, 0x8bf9a2u); return;
}
__attribute__((noinline)) void fn_008bf9a2(X86 *RECOMP_CTX c) {
    {   /* 008bf9a2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf9a4u; recomp_jump(c, 0x8bf9b2u); return; }  /* 008bf9a4 JNE 0x8bf9b2 */
    c->eip = 0x8bf9a4u; recomp_jump(c, 0x8bf9a6u); return;
}
__attribute__((noinline)) void fn_008bf9a6(X86 *RECOMP_CTX c) {
    {   /* 008bf9a6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bf9a8u; recomp_jump(c, 0x8bf9b2u); return; }  /* 008bf9a8 JE 0x8bf9b2 */
    c->eip = 0x8bf9a8u; recomp_jump(c, 0x8bf9aau); return;
}
__attribute__((noinline)) void fn_008bf9aa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008bf9aa MOV EDX,dword ptr [EDI] */
    {   /* 008bf9ac PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bf9ae MOV ECX,EDI */
    {   /* 008bf9b0 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf9b2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf9b0u; recomp_jump(c, 0x8bf9b2u); return;
}
__attribute__((noinline)) void fn_008bf9b2(X86 *RECOMP_CTX c) {
    {   /* 008bf9b2 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[5]));  /* 008bf9b4 MOV dword ptr [ESI + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8bf9b7u; recomp_jump(c, 0x8bf9c3u); return; }  /* 008bf9b7 JE 0x8bf9c3 */
    c->eip = 0x8bf9b7u; recomp_jump(c, 0x8bf9b9u); return;
}
__attribute__((noinline)) void fn_008bf9b9(X86 *RECOMP_CTX c) {
    {   /* 008bf9b9 ADD EBP,0x4 */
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
    {   /* 008bf9bc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf9bd CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bf9c3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bf9bdu; recomp_jump(c, 0x8bf9c3u); return;
}
__attribute__((noinline)) void fn_008bf9c3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf9c3 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf9c6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf9c8u; recomp_jump(c, 0x8bf9d2u); return; }  /* 008bf9c8 JNE 0x8bf9d2 */
    c->eip = 0x8bf9c8u; recomp_jump(c, 0x8bf9cau); return;
}
__attribute__((noinline)) void fn_008bf9ca(X86 *RECOMP_CTX c) {
    {   /* 008bf9ca CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf9cfu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf9cau; recomp_jump(c, 0x8bf9cfu); return;
}
__attribute__((noinline)) void fn_008bf9cf(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf9cf MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf9cfu; recomp_jump(c, 0x8bf9d2u); return;
}
__attribute__((noinline)) void fn_008bf9d2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf9d2 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf9d5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf9d7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf9d9 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf9db CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf9e0u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf9dbu; recomp_jump(c, 0x8bf9e0u); return;
}
__attribute__((noinline)) void fn_008bf9e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf9e0 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bf9e3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bf9e5u; recomp_jump(c, 0x8bf9efu); return; }  /* 008bf9e5 JNE 0x8bf9ef */
    c->eip = 0x8bf9e5u; recomp_jump(c, 0x8bf9e7u); return;
}
__attribute__((noinline)) void fn_008bf9e7(X86 *RECOMP_CTX c) {
    {   /* 008bf9e7 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf9ecu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bf9e7u; recomp_jump(c, 0x8bf9ecu); return;
}
__attribute__((noinline)) void fn_008bf9ec(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bf9ec MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bf9ecu; recomp_jump(c, 0x8bf9efu); return;
}
__attribute__((noinline)) void fn_008bf9ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bf9ef MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bf9f2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf9f4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf9f6 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bf9f8 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bf9fdu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bf9f8u; recomp_jump(c, 0x8bf9fdu); return;
}
__attribute__((noinline)) void fn_008bf9fd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bf9fd MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfa00 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfa02u; recomp_jump(c, 0x8bfa0cu); return; }  /* 008bfa02 JNE 0x8bfa0c */
    c->eip = 0x8bfa02u; recomp_jump(c, 0x8bfa04u); return;
}
__attribute__((noinline)) void fn_008bfa04(X86 *RECOMP_CTX c) {
    {   /* 008bfa04 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfa09u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfa04u; recomp_jump(c, 0x8bfa09u); return;
}
__attribute__((noinline)) void fn_008bfa09(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfa09 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfa09u; recomp_jump(c, 0x8bfa0cu); return;
}
__attribute__((noinline)) void fn_008bfa0c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfa0c MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfa0f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfa11 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfa13 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfa15 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfa1au);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfa15u; recomp_jump(c, 0x8bfa1au); return;
}
__attribute__((noinline)) void fn_008bfa1a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfa1a MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfa1d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfa1fu; recomp_jump(c, 0x8bfa29u); return; }  /* 008bfa1f JNE 0x8bfa29 */
    c->eip = 0x8bfa1fu; recomp_jump(c, 0x8bfa21u); return;
}
__attribute__((noinline)) void fn_008bfa21(X86 *RECOMP_CTX c) {
    {   /* 008bfa21 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfa26u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfa21u; recomp_jump(c, 0x8bfa26u); return;
}
__attribute__((noinline)) void fn_008bfa26(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfa26 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfa26u; recomp_jump(c, 0x8bfa29u); return;
}
__attribute__((noinline)) void fn_008bfa29(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfa29 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfa2c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfa2e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfa30 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfa32 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfa37u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfa32u; recomp_jump(c, 0x8bfa37u); return;
}
__attribute__((noinline)) void fn_008bfa37(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfa37 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfa3a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfa3cu; recomp_jump(c, 0x8bfa46u); return; }  /* 008bfa3c JNE 0x8bfa46 */
    c->eip = 0x8bfa3cu; recomp_jump(c, 0x8bfa3eu); return;
}
__attribute__((noinline)) void fn_008bfa3e(X86 *RECOMP_CTX c) {
    {   /* 008bfa3e CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfa43u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfa3eu; recomp_jump(c, 0x8bfa43u); return;
}
__attribute__((noinline)) void fn_008bfa43(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfa43 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfa43u; recomp_jump(c, 0x8bfa46u); return;
}
__attribute__((noinline)) void fn_008bfa46(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfa46 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfa49 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfa4b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfa4d PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfa4f CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfa54u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfa4fu; recomp_jump(c, 0x8bfa54u); return;
}
__attribute__((noinline)) void fn_008bfa54(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfa54 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfa57 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfa59u; recomp_jump(c, 0x8bfa63u); return; }  /* 008bfa59 JNE 0x8bfa63 */
    c->eip = 0x8bfa59u; recomp_jump(c, 0x8bfa5bu); return;
}
__attribute__((noinline)) void fn_008bfa5b(X86 *RECOMP_CTX c) {
    {   /* 008bfa5b CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfa60u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfa5bu; recomp_jump(c, 0x8bfa60u); return;
}
__attribute__((noinline)) void fn_008bfa60(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfa60 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfa60u; recomp_jump(c, 0x8bfa63u); return;
}
__attribute__((noinline)) void fn_008bfa63(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfa63 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfa66 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfa68 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfa6a PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfa6c CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfa71u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfa6cu; recomp_jump(c, 0x8bfa71u); return;
}
__attribute__((noinline)) void fn_008bfa71(X86 *RECOMP_CTX c) {
    {   /* 008bfa71 CMP ESI,dword ptr [0xb520f0] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb520f0u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb5068cu, (uint32_t)(0x2u));  /* 008bfa77 MOV dword ptr [0xb5068c],0x2 */
    wr32(0xb50d14u, (uint32_t)(0x84u));  /* 008bfa81 MOV dword ptr [0xb50d14],0x84 */
    wr32(0xb5139cu, (uint32_t)(0x4u));  /* 008bfa8b MOV dword ptr [0xb5139c],0x4 */
    if (c->eflags_zf) { c->eip = 0x8bfa95u; recomp_jump(c, 0x8bfab4u); return; }  /* 008bfa95 JE 0x8bfab4 */
    c->eip = 0x8bfa95u; recomp_jump(c, 0x8bfa97u); return;
}
__attribute__((noinline)) void fn_008bfa97(X86 *RECOMP_CTX c) {
    {   /* 008bfa97 DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8bfa9au; recomp_jump(c, 0x8bfaa3u); return; }  /* 008bfa9a JNE 0x8bfaa3 */
    c->eip = 0x8bfa9au; recomp_jump(c, 0x8bfa9cu); return;
}
__attribute__((noinline)) void fn_008bfa9c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008bfa9c MOV ECX,ESI */
    {   /* 008bfa9e CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfaa3u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8bfa9eu; recomp_jump(c, 0x8bfaa3u); return;
}
__attribute__((noinline)) void fn_008bfaa3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb520f0u);  /* 008bfaa3 MOV ESI,dword ptr [0xb520f0] */
    {   /* 008bfaa9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008bfaab MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8bfaafu; recomp_jump(c, 0x8bfab4u); return; }  /* 008bfaaf JE 0x8bfab4 */
    c->eip = 0x8bfaafu; recomp_jump(c, 0x8bfab1u); return;
}
__attribute__((noinline)) void fn_008bfab1(X86 *RECOMP_CTX c) {
    {   /* 008bfab1 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    c->eip = 0x8bfab1u; recomp_jump(c, 0x8bfab4u); return;
}
__attribute__((noinline)) void fn_008bfab4(X86 *RECOMP_CTX c) {
    {   /* 008bfab4 CMP dword ptr [ESI + 0x18],0x1 */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    if (!c->eflags_cf) { c->eip = 0x8bfab8u; recomp_jump(c, 0x8bfb2du); return; }  /* 008bfab8 JAE 0x8bfb2d */
    c->eip = 0x8bfab8u; recomp_jump(c, 0x8bfabau); return;
}
__attribute__((noinline)) void fn_008bfaba(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008bfaba LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008bfabe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfabf CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfac4u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8bfabfu; recomp_jump(c, 0x8bfac4u); return;
}
__attribute__((noinline)) void fn_008bfac4(X86 *RECOMP_CTX c) {
    {   /* 008bfac4 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 008bfac7 MOV EDI,EAX */
    {   /* 008bfac9 CMP EBX,dword ptr [EDI] */
        uint32_t a_ = c->r[3], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x10u));  /* 008bfacb MOV byte ptr [ESP + 0x24],0x10 */
    if (c->eflags_zf) { c->eip = 0x8bfad0u; recomp_jump(c, 0x8bfaefu); return; }  /* 008bfad0 JE 0x8bfaef */
    c->eip = 0x8bfad0u; recomp_jump(c, 0x8bfad2u); return;
}
__attribute__((noinline)) void fn_008bfad2(X86 *RECOMP_CTX c) {
    {   /* 008bfad2 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bfad4u; recomp_jump(c, 0x8bfae2u); return; }  /* 008bfad4 JE 0x8bfae2 */
    c->eip = 0x8bfad4u; recomp_jump(c, 0x8bfad6u); return;
}
__attribute__((noinline)) void fn_008bfad6(X86 *RECOMP_CTX c) {
    {   /* 008bfad6 DEC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8bfad9u; recomp_jump(c, 0x8bfae2u); return; }  /* 008bfad9 JNE 0x8bfae2 */
    c->eip = 0x8bfad9u; recomp_jump(c, 0x8bfadbu); return;
}
__attribute__((noinline)) void fn_008bfadb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 008bfadb MOV ECX,EBX */
    {   /* 008bfadd CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfae2u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bfaddu; recomp_jump(c, 0x8bfae2u); return;
}
__attribute__((noinline)) void fn_008bfae2(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[7]);  /* 008bfae2 MOV EBX,dword ptr [EDI] */
    {   /* 008bfae4 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 008bfae6 MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x8bfaeau; recomp_jump(c, 0x8bfaefu); return; }  /* 008bfaea JE 0x8bfaef */
    c->eip = 0x8bfaeau; recomp_jump(c, 0x8bfaecu); return;
}
__attribute__((noinline)) void fn_008bfaec(X86 *RECOMP_CTX c) {
    {   /* 008bfaec INC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    c->eip = 0x8bfaecu; recomp_jump(c, 0x8bfaefu); return;
}
__attribute__((noinline)) void fn_008bfaef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008bfaef MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008bfaf3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008bfaf5 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8bfafau; recomp_jump(c, 0x8bfb12u); return; }  /* 008bfafa JE 0x8bfb12 */
    c->eip = 0x8bfafau; recomp_jump(c, 0x8bfafcu); return;
}
__attribute__((noinline)) void fn_008bfafc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008bfafc MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008bfaff MOV ECX,EAX */
    {   /* 008bfb01 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008bfb04 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008bfb05 MOV EDX,EDI */
    {   /* 008bfb07 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008bfb09 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8bfb0bu; recomp_jump(c, 0x8bfb12u); return; }  /* 008bfb0b JNE 0x8bfb12 */
    c->eip = 0x8bfb0bu; recomp_jump(c, 0x8bfb0du); return;
}
__attribute__((noinline)) void fn_008bfb0d(X86 *RECOMP_CTX c) {
    {   /* 008bfb0d CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfb12u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bfb0du; recomp_jump(c, 0x8bfb12u); return;
}
__attribute__((noinline)) void fn_008bfb12(X86 *RECOMP_CTX c) {
    {   /* 008bfb12 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfb14 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfb16 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfb18 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfb19 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfb1eu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8bfb19u; recomp_jump(c, 0x8bfb1eu); return;
}
__attribute__((noinline)) void fn_008bfb1e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 008bfb1e MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 008bfb21 ADD ESP,0x10 */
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
    {   /* 008bfb24 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfb25 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008bfb26 MOV ECX,ESI */
    {   /* 008bfb28 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfb2du);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8bfb28u; recomp_jump(c, 0x8bfb2du); return;
}
__attribute__((noinline)) void fn_008bfb2d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb515fcu);  /* 008bfb2d MOV EAX,dword ptr [0xb515fc] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008bfb32 MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008bfb35 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bfb37 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bfb39u; recomp_jump(c, 0x8bfb6au); return; }  /* 008bfb39 JE 0x8bfb6a */
    c->eip = 0x8bfb39u; recomp_jump(c, 0x8bfb3bu); return;
}
__attribute__((noinline)) void fn_008bfb3b(X86 *RECOMP_CTX c) {
    {   /* 008bfb3b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bfb3du; recomp_jump(c, 0x8bfb59u); return; }  /* 008bfb3d JE 0x8bfb59 */
    c->eip = 0x8bfb3du; recomp_jump(c, 0x8bfb3fu); return;
}
__attribute__((noinline)) void fn_008bfb3f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 008bfb3f LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 008bfb42 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfb43 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfb49u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfb43u; recomp_jump(c, 0x8bfb49u); return;
}
__attribute__((noinline)) void fn_008bfb49(X86 *RECOMP_CTX c) {
    {   /* 008bfb49 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfb4bu; recomp_jump(c, 0x8bfb59u); return; }  /* 008bfb4b JNE 0x8bfb59 */
    c->eip = 0x8bfb4bu; recomp_jump(c, 0x8bfb4du); return;
}
__attribute__((noinline)) void fn_008bfb4d(X86 *RECOMP_CTX c) {
    {   /* 008bfb4d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bfb4fu; recomp_jump(c, 0x8bfb59u); return; }  /* 008bfb4f JE 0x8bfb59 */
    c->eip = 0x8bfb4fu; recomp_jump(c, 0x8bfb51u); return;
}
__attribute__((noinline)) void fn_008bfb51(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008bfb51 MOV EAX,dword ptr [EDI] */
    {   /* 008bfb53 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bfb55 MOV ECX,EDI */
    {   /* 008bfb57 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfb59u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfb57u; recomp_jump(c, 0x8bfb59u); return;
}
__attribute__((noinline)) void fn_008bfb59(X86 *RECOMP_CTX c) {
    {   /* 008bfb59 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 008bfb5b MOV dword ptr [ESI + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x8bfb5eu; recomp_jump(c, 0x8bfb6au); return; }  /* 008bfb5e JE 0x8bfb6a */
    c->eip = 0x8bfb5eu; recomp_jump(c, 0x8bfb60u); return;
}
__attribute__((noinline)) void fn_008bfb60(X86 *RECOMP_CTX c) {
    {   /* 008bfb60 ADD EBP,0x4 */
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
    {   /* 008bfb63 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfb64 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfb6au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfb64u; recomp_jump(c, 0x8bfb6au); return;
}
__attribute__((noinline)) void fn_008bfb6a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb5184cu);  /* 008bfb6a MOV EAX,dword ptr [0xb5184c] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008bfb6f MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008bfb72 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bfb74 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bfb76u; recomp_jump(c, 0x8bfba7u); return; }  /* 008bfb76 JE 0x8bfba7 */
    c->eip = 0x8bfb76u; recomp_jump(c, 0x8bfb78u); return;
}
__attribute__((noinline)) void fn_008bfb78(X86 *RECOMP_CTX c) {
    {   /* 008bfb78 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bfb7au; recomp_jump(c, 0x8bfb96u); return; }  /* 008bfb7a JE 0x8bfb96 */
    c->eip = 0x8bfb7au; recomp_jump(c, 0x8bfb7cu); return;
}
__attribute__((noinline)) void fn_008bfb7c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008bfb7c LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008bfb7f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfb80 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfb86u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfb80u; recomp_jump(c, 0x8bfb86u); return;
}
__attribute__((noinline)) void fn_008bfb86(X86 *RECOMP_CTX c) {
    {   /* 008bfb86 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfb88u; recomp_jump(c, 0x8bfb96u); return; }  /* 008bfb88 JNE 0x8bfb96 */
    c->eip = 0x8bfb88u; recomp_jump(c, 0x8bfb8au); return;
}
__attribute__((noinline)) void fn_008bfb8a(X86 *RECOMP_CTX c) {
    {   /* 008bfb8a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bfb8cu; recomp_jump(c, 0x8bfb96u); return; }  /* 008bfb8c JE 0x8bfb96 */
    c->eip = 0x8bfb8cu; recomp_jump(c, 0x8bfb8eu); return;
}
__attribute__((noinline)) void fn_008bfb8e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008bfb8e MOV EDX,dword ptr [EDI] */
    {   /* 008bfb90 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bfb92 MOV ECX,EDI */
    {   /* 008bfb94 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfb96u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfb94u; recomp_jump(c, 0x8bfb96u); return;
}
__attribute__((noinline)) void fn_008bfb96(X86 *RECOMP_CTX c) {
    {   /* 008bfb96 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[5]));  /* 008bfb98 MOV dword ptr [ESI + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8bfb9bu; recomp_jump(c, 0x8bfba7u); return; }  /* 008bfb9b JE 0x8bfba7 */
    c->eip = 0x8bfb9bu; recomp_jump(c, 0x8bfb9du); return;
}
__attribute__((noinline)) void fn_008bfb9d(X86 *RECOMP_CTX c) {
    {   /* 008bfb9d ADD EBP,0x4 */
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
    {   /* 008bfba0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfba1 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfba7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfba1u; recomp_jump(c, 0x8bfba7u); return;
}
__attribute__((noinline)) void fn_008bfba7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfba7 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfbaa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfbacu; recomp_jump(c, 0x8bfbb6u); return; }  /* 008bfbac JNE 0x8bfbb6 */
    c->eip = 0x8bfbacu; recomp_jump(c, 0x8bfbaeu); return;
}
__attribute__((noinline)) void fn_008bfbae(X86 *RECOMP_CTX c) {
    {   /* 008bfbae CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfbb3u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfbaeu; recomp_jump(c, 0x8bfbb3u); return;
}
__attribute__((noinline)) void fn_008bfbb3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfbb3 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfbb3u; recomp_jump(c, 0x8bfbb6u); return;
}
__attribute__((noinline)) void fn_008bfbb6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfbb6 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfbb9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfbbb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfbbd PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfbbf CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfbc4u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfbbfu; recomp_jump(c, 0x8bfbc4u); return;
}
__attribute__((noinline)) void fn_008bfbc4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfbc4 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfbc7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfbc9u; recomp_jump(c, 0x8bfbd3u); return; }  /* 008bfbc9 JNE 0x8bfbd3 */
    c->eip = 0x8bfbc9u; recomp_jump(c, 0x8bfbcbu); return;
}
__attribute__((noinline)) void fn_008bfbcb(X86 *RECOMP_CTX c) {
    {   /* 008bfbcb CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfbd0u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfbcbu; recomp_jump(c, 0x8bfbd0u); return;
}
__attribute__((noinline)) void fn_008bfbd0(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfbd0 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfbd0u; recomp_jump(c, 0x8bfbd3u); return;
}
__attribute__((noinline)) void fn_008bfbd3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfbd3 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfbd6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfbd8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfbda PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfbdc CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfbe1u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfbdcu; recomp_jump(c, 0x8bfbe1u); return;
}
__attribute__((noinline)) void fn_008bfbe1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfbe1 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfbe4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfbe6u; recomp_jump(c, 0x8bfbf0u); return; }  /* 008bfbe6 JNE 0x8bfbf0 */
    c->eip = 0x8bfbe6u; recomp_jump(c, 0x8bfbe8u); return;
}
__attribute__((noinline)) void fn_008bfbe8(X86 *RECOMP_CTX c) {
    {   /* 008bfbe8 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfbedu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfbe8u; recomp_jump(c, 0x8bfbedu); return;
}
__attribute__((noinline)) void fn_008bfbed(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfbed MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfbedu; recomp_jump(c, 0x8bfbf0u); return;
}
__attribute__((noinline)) void fn_008bfbf0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfbf0 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfbf3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfbf5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfbf7 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfbf9 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfbfeu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfbf9u; recomp_jump(c, 0x8bfbfeu); return;
}
__attribute__((noinline)) void fn_008bfbfe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfbfe MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfc01 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfc03u; recomp_jump(c, 0x8bfc0du); return; }  /* 008bfc03 JNE 0x8bfc0d */
    c->eip = 0x8bfc03u; recomp_jump(c, 0x8bfc05u); return;
}
__attribute__((noinline)) void fn_008bfc05(X86 *RECOMP_CTX c) {
    {   /* 008bfc05 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfc0au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfc05u; recomp_jump(c, 0x8bfc0au); return;
}
__attribute__((noinline)) void fn_008bfc0a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfc0a MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfc0au; recomp_jump(c, 0x8bfc0du); return;
}
__attribute__((noinline)) void fn_008bfc0d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfc0d MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfc10 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfc12 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfc14 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfc16 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfc1bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfc16u; recomp_jump(c, 0x8bfc1bu); return;
}
__attribute__((noinline)) void fn_008bfc1b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfc1b MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfc1e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfc20u; recomp_jump(c, 0x8bfc2au); return; }  /* 008bfc20 JNE 0x8bfc2a */
    c->eip = 0x8bfc20u; recomp_jump(c, 0x8bfc22u); return;
}
__attribute__((noinline)) void fn_008bfc22(X86 *RECOMP_CTX c) {
    {   /* 008bfc22 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfc27u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfc22u; recomp_jump(c, 0x8bfc27u); return;
}
__attribute__((noinline)) void fn_008bfc27(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfc27 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfc27u; recomp_jump(c, 0x8bfc2au); return;
}
__attribute__((noinline)) void fn_008bfc2a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfc2a MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfc2d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfc2f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfc31 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfc33 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfc38u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfc33u; recomp_jump(c, 0x8bfc38u); return;
}
__attribute__((noinline)) void fn_008bfc38(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfc38 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfc3b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfc3du; recomp_jump(c, 0x8bfc47u); return; }  /* 008bfc3d JNE 0x8bfc47 */
    c->eip = 0x8bfc3du; recomp_jump(c, 0x8bfc3fu); return;
}
__attribute__((noinline)) void fn_008bfc3f(X86 *RECOMP_CTX c) {
    {   /* 008bfc3f CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfc44u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfc3fu; recomp_jump(c, 0x8bfc44u); return;
}
__attribute__((noinline)) void fn_008bfc44(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfc44 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfc44u; recomp_jump(c, 0x8bfc47u); return;
}
__attribute__((noinline)) void fn_008bfc47(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfc47 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfc4a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfc4c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfc4e PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfc50 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfc55u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfc50u; recomp_jump(c, 0x8bfc55u); return;
}
__attribute__((noinline)) void fn_008bfc55(X86 *RECOMP_CTX c) {
    {   /* 008bfc55 CMP ESI,dword ptr [0xb51aa0] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb51aa0u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb50690u, (uint32_t)(0x40008u));  /* 008bfc5b MOV dword ptr [0xb50690],0x40008 */
    wr32(0xb50d18u, (uint32_t)(0x84u));  /* 008bfc65 MOV dword ptr [0xb50d18],0x84 */
    wr32(0xb513a0u, (uint32_t)(0x4u));  /* 008bfc6f MOV dword ptr [0xb513a0],0x4 */
    if (c->eflags_zf) { c->eip = 0x8bfc79u; recomp_jump(c, 0x8bfc98u); return; }  /* 008bfc79 JE 0x8bfc98 */
    c->eip = 0x8bfc79u; recomp_jump(c, 0x8bfc7bu); return;
}
__attribute__((noinline)) void fn_008bfc7b(X86 *RECOMP_CTX c) {
    {   /* 008bfc7b DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8bfc7eu; recomp_jump(c, 0x8bfc87u); return; }  /* 008bfc7e JNE 0x8bfc87 */
    c->eip = 0x8bfc7eu; recomp_jump(c, 0x8bfc80u); return;
}
__attribute__((noinline)) void fn_008bfc80(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008bfc80 MOV ECX,ESI */
    {   /* 008bfc82 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfc87u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8bfc82u; recomp_jump(c, 0x8bfc87u); return;
}
__attribute__((noinline)) void fn_008bfc87(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb51aa0u);  /* 008bfc87 MOV ESI,dword ptr [0xb51aa0] */
    {   /* 008bfc8d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008bfc8f MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8bfc93u; recomp_jump(c, 0x8bfc98u); return; }  /* 008bfc93 JE 0x8bfc98 */
    c->eip = 0x8bfc93u; recomp_jump(c, 0x8bfc95u); return;
}
__attribute__((noinline)) void fn_008bfc95(X86 *RECOMP_CTX c) {
    {   /* 008bfc95 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    c->eip = 0x8bfc95u; recomp_jump(c, 0x8bfc98u); return;
}
__attribute__((noinline)) void fn_008bfc98(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51590u);  /* 008bfc98 MOV EAX,dword ptr [0xb51590] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008bfc9d MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008bfca0 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bfca2 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bfca4u; recomp_jump(c, 0x8bfcd5u); return; }  /* 008bfca4 JE 0x8bfcd5 */
    c->eip = 0x8bfca4u; recomp_jump(c, 0x8bfca6u); return;
}
__attribute__((noinline)) void fn_008bfca6(X86 *RECOMP_CTX c) {
    {   /* 008bfca6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bfca8u; recomp_jump(c, 0x8bfcc4u); return; }  /* 008bfca8 JE 0x8bfcc4 */
    c->eip = 0x8bfca8u; recomp_jump(c, 0x8bfcaau); return;
}
__attribute__((noinline)) void fn_008bfcaa(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008bfcaa LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008bfcad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfcae CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfcb4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfcaeu; recomp_jump(c, 0x8bfcb4u); return;
}
__attribute__((noinline)) void fn_008bfcb4(X86 *RECOMP_CTX c) {
    {   /* 008bfcb4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfcb6u; recomp_jump(c, 0x8bfcc4u); return; }  /* 008bfcb6 JNE 0x8bfcc4 */
    c->eip = 0x8bfcb6u; recomp_jump(c, 0x8bfcb8u); return;
}
__attribute__((noinline)) void fn_008bfcb8(X86 *RECOMP_CTX c) {
    {   /* 008bfcb8 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bfcbau; recomp_jump(c, 0x8bfcc4u); return; }  /* 008bfcba JE 0x8bfcc4 */
    c->eip = 0x8bfcbau; recomp_jump(c, 0x8bfcbcu); return;
}
__attribute__((noinline)) void fn_008bfcbc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008bfcbc MOV EDX,dword ptr [EDI] */
    {   /* 008bfcbe PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bfcc0 MOV ECX,EDI */
    {   /* 008bfcc2 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfcc4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfcc2u; recomp_jump(c, 0x8bfcc4u); return;
}
__attribute__((noinline)) void fn_008bfcc4(X86 *RECOMP_CTX c) {
    {   /* 008bfcc4 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 008bfcc6 MOV dword ptr [ESI + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x8bfcc9u; recomp_jump(c, 0x8bfcd5u); return; }  /* 008bfcc9 JE 0x8bfcd5 */
    c->eip = 0x8bfcc9u; recomp_jump(c, 0x8bfccbu); return;
}
__attribute__((noinline)) void fn_008bfccb(X86 *RECOMP_CTX c) {
    {   /* 008bfccb ADD EBP,0x4 */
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
    {   /* 008bfcce PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfccf CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfcd5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfccfu; recomp_jump(c, 0x8bfcd5u); return;
}
__attribute__((noinline)) void fn_008bfcd5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51850u);  /* 008bfcd5 MOV EAX,dword ptr [0xb51850] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008bfcda MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008bfcdd CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bfcdf MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bfce1u; recomp_jump(c, 0x8bfd12u); return; }  /* 008bfce1 JE 0x8bfd12 */
    c->eip = 0x8bfce1u; recomp_jump(c, 0x8bfce3u); return;
}
__attribute__((noinline)) void fn_008bfce3(X86 *RECOMP_CTX c) {
    {   /* 008bfce3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bfce5u; recomp_jump(c, 0x8bfd01u); return; }  /* 008bfce5 JE 0x8bfd01 */
    c->eip = 0x8bfce5u; recomp_jump(c, 0x8bfce7u); return;
}
__attribute__((noinline)) void fn_008bfce7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008bfce7 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008bfcea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfceb CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfcf1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfcebu; recomp_jump(c, 0x8bfcf1u); return;
}
__attribute__((noinline)) void fn_008bfcf1(X86 *RECOMP_CTX c) {
    {   /* 008bfcf1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfcf3u; recomp_jump(c, 0x8bfd01u); return; }  /* 008bfcf3 JNE 0x8bfd01 */
    c->eip = 0x8bfcf3u; recomp_jump(c, 0x8bfcf5u); return;
}
__attribute__((noinline)) void fn_008bfcf5(X86 *RECOMP_CTX c) {
    {   /* 008bfcf5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bfcf7u; recomp_jump(c, 0x8bfd01u); return; }  /* 008bfcf7 JE 0x8bfd01 */
    c->eip = 0x8bfcf7u; recomp_jump(c, 0x8bfcf9u); return;
}
__attribute__((noinline)) void fn_008bfcf9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008bfcf9 MOV EDX,dword ptr [EDI] */
    {   /* 008bfcfb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bfcfd MOV ECX,EDI */
    {   /* 008bfcff CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfd01u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfcffu; recomp_jump(c, 0x8bfd01u); return;
}
__attribute__((noinline)) void fn_008bfd01(X86 *RECOMP_CTX c) {
    {   /* 008bfd01 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[5]));  /* 008bfd03 MOV dword ptr [ESI + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8bfd06u; recomp_jump(c, 0x8bfd12u); return; }  /* 008bfd06 JE 0x8bfd12 */
    c->eip = 0x8bfd06u; recomp_jump(c, 0x8bfd08u); return;
}
__attribute__((noinline)) void fn_008bfd08(X86 *RECOMP_CTX c) {
    {   /* 008bfd08 ADD EBP,0x4 */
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
    {   /* 008bfd0b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd0c CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfd12u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfd0cu; recomp_jump(c, 0x8bfd12u); return;
}
__attribute__((noinline)) void fn_008bfd12(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfd12 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfd15 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfd17u; recomp_jump(c, 0x8bfd21u); return; }  /* 008bfd17 JNE 0x8bfd21 */
    c->eip = 0x8bfd17u; recomp_jump(c, 0x8bfd19u); return;
}
__attribute__((noinline)) void fn_008bfd19(X86 *RECOMP_CTX c) {
    {   /* 008bfd19 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfd1eu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfd19u; recomp_jump(c, 0x8bfd1eu); return;
}
__attribute__((noinline)) void fn_008bfd1e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfd1e MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfd1eu; recomp_jump(c, 0x8bfd21u); return;
}
__attribute__((noinline)) void fn_008bfd21(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfd21 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfd24 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd26 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd28 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd2a CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfd2fu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfd2au; recomp_jump(c, 0x8bfd2fu); return;
}
__attribute__((noinline)) void fn_008bfd2f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfd2f MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfd32 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfd34u; recomp_jump(c, 0x8bfd3eu); return; }  /* 008bfd34 JNE 0x8bfd3e */
    c->eip = 0x8bfd34u; recomp_jump(c, 0x8bfd36u); return;
}
__attribute__((noinline)) void fn_008bfd36(X86 *RECOMP_CTX c) {
    {   /* 008bfd36 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfd3bu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfd36u; recomp_jump(c, 0x8bfd3bu); return;
}
__attribute__((noinline)) void fn_008bfd3b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfd3b MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfd3bu; recomp_jump(c, 0x8bfd3eu); return;
}
__attribute__((noinline)) void fn_008bfd3e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfd3e MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfd41 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd43 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd45 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd47 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfd4cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfd47u; recomp_jump(c, 0x8bfd4cu); return;
}
__attribute__((noinline)) void fn_008bfd4c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfd4c MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfd4f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfd51u; recomp_jump(c, 0x8bfd5bu); return; }  /* 008bfd51 JNE 0x8bfd5b */
    c->eip = 0x8bfd51u; recomp_jump(c, 0x8bfd53u); return;
}
__attribute__((noinline)) void fn_008bfd53(X86 *RECOMP_CTX c) {
    {   /* 008bfd53 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfd58u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfd53u; recomp_jump(c, 0x8bfd58u); return;
}
__attribute__((noinline)) void fn_008bfd58(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfd58 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfd58u; recomp_jump(c, 0x8bfd5bu); return;
}
__attribute__((noinline)) void fn_008bfd5b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfd5b MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfd5e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd60 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd62 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd64 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfd69u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfd64u; recomp_jump(c, 0x8bfd69u); return;
}
__attribute__((noinline)) void fn_008bfd69(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfd69 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfd6c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfd6eu; recomp_jump(c, 0x8bfd78u); return; }  /* 008bfd6e JNE 0x8bfd78 */
    c->eip = 0x8bfd6eu; recomp_jump(c, 0x8bfd70u); return;
}
__attribute__((noinline)) void fn_008bfd70(X86 *RECOMP_CTX c) {
    {   /* 008bfd70 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfd75u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfd70u; recomp_jump(c, 0x8bfd75u); return;
}
__attribute__((noinline)) void fn_008bfd75(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfd75 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfd75u; recomp_jump(c, 0x8bfd78u); return;
}
__attribute__((noinline)) void fn_008bfd78(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfd78 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfd7b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd7d PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd7f PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd81 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfd86u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfd81u; recomp_jump(c, 0x8bfd86u); return;
}
__attribute__((noinline)) void fn_008bfd86(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfd86 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfd89 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfd8bu; recomp_jump(c, 0x8bfd95u); return; }  /* 008bfd8b JNE 0x8bfd95 */
    c->eip = 0x8bfd8bu; recomp_jump(c, 0x8bfd8du); return;
}
__attribute__((noinline)) void fn_008bfd8d(X86 *RECOMP_CTX c) {
    {   /* 008bfd8d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfd92u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfd8du; recomp_jump(c, 0x8bfd92u); return;
}
__attribute__((noinline)) void fn_008bfd92(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfd92 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfd92u; recomp_jump(c, 0x8bfd95u); return;
}
__attribute__((noinline)) void fn_008bfd95(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfd95 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfd98 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd9a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd9c PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfd9e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfda3u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfd9eu; recomp_jump(c, 0x8bfda3u); return;
}
__attribute__((noinline)) void fn_008bfda3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfda3 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfda6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfda8u; recomp_jump(c, 0x8bfdb2u); return; }  /* 008bfda8 JNE 0x8bfdb2 */
    c->eip = 0x8bfda8u; recomp_jump(c, 0x8bfdaau); return;
}
__attribute__((noinline)) void fn_008bfdaa(X86 *RECOMP_CTX c) {
    {   /* 008bfdaa CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfdafu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfdaau; recomp_jump(c, 0x8bfdafu); return;
}
__attribute__((noinline)) void fn_008bfdaf(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfdaf MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfdafu; recomp_jump(c, 0x8bfdb2u); return;
}
__attribute__((noinline)) void fn_008bfdb2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfdb2 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfdb5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfdb7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfdb9 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfdbb CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfdc0u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfdbbu; recomp_jump(c, 0x8bfdc0u); return;
}
__attribute__((noinline)) void fn_008bfdc0(X86 *RECOMP_CTX c) {
    {   /* 008bfdc0 CMP ESI,dword ptr [0xb51aa4] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb51aa4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb50040u, (uint32_t)(0x2u));  /* 008bfdc6 MOV dword ptr [0xb50040],0x2 */
    wr32(0xb506c8u, (uint32_t)(0x84u));  /* 008bfdd0 MOV dword ptr [0xb506c8],0x84 */
    wr32(0xb50d50u, (uint32_t)(0x4u));  /* 008bfdda MOV dword ptr [0xb50d50],0x4 */
    if (c->eflags_zf) { c->eip = 0x8bfde4u; recomp_jump(c, 0x8bfe03u); return; }  /* 008bfde4 JE 0x8bfe03 */
    c->eip = 0x8bfde4u; recomp_jump(c, 0x8bfde6u); return;
}
__attribute__((noinline)) void fn_008bfde6(X86 *RECOMP_CTX c) {
    {   /* 008bfde6 DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8bfde9u; recomp_jump(c, 0x8bfdf2u); return; }  /* 008bfde9 JNE 0x8bfdf2 */
    c->eip = 0x8bfde9u; recomp_jump(c, 0x8bfdebu); return;
}
__attribute__((noinline)) void fn_008bfdeb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008bfdeb MOV ECX,ESI */
    {   /* 008bfded CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfdf2u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8bfdedu; recomp_jump(c, 0x8bfdf2u); return;
}
__attribute__((noinline)) void fn_008bfdf2(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb51aa4u);  /* 008bfdf2 MOV ESI,dword ptr [0xb51aa4] */
    {   /* 008bfdf8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008bfdfa MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8bfdfeu; recomp_jump(c, 0x8bfe03u); return; }  /* 008bfdfe JE 0x8bfe03 */
    c->eip = 0x8bfdfeu; recomp_jump(c, 0x8bfe00u); return;
}
__attribute__((noinline)) void fn_008bfe00(X86 *RECOMP_CTX c) {
    {   /* 008bfe00 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    c->eip = 0x8bfe00u; recomp_jump(c, 0x8bfe03u); return;
}
__attribute__((noinline)) void fn_008bfe03(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb515fcu);  /* 008bfe03 MOV EAX,dword ptr [0xb515fc] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008bfe08 MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008bfe0b CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bfe0d MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bfe0fu; recomp_jump(c, 0x8bfe40u); return; }  /* 008bfe0f JE 0x8bfe40 */
    c->eip = 0x8bfe0fu; recomp_jump(c, 0x8bfe11u); return;
}
__attribute__((noinline)) void fn_008bfe11(X86 *RECOMP_CTX c) {
    {   /* 008bfe11 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bfe13u; recomp_jump(c, 0x8bfe2fu); return; }  /* 008bfe13 JE 0x8bfe2f */
    c->eip = 0x8bfe13u; recomp_jump(c, 0x8bfe15u); return;
}
__attribute__((noinline)) void fn_008bfe15(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008bfe15 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008bfe18 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfe19 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfe1fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfe19u; recomp_jump(c, 0x8bfe1fu); return;
}
__attribute__((noinline)) void fn_008bfe1f(X86 *RECOMP_CTX c) {
    {   /* 008bfe1f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfe21u; recomp_jump(c, 0x8bfe2fu); return; }  /* 008bfe21 JNE 0x8bfe2f */
    c->eip = 0x8bfe21u; recomp_jump(c, 0x8bfe23u); return;
}
__attribute__((noinline)) void fn_008bfe23(X86 *RECOMP_CTX c) {
    {   /* 008bfe23 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bfe25u; recomp_jump(c, 0x8bfe2fu); return; }  /* 008bfe25 JE 0x8bfe2f */
    c->eip = 0x8bfe25u; recomp_jump(c, 0x8bfe27u); return;
}
__attribute__((noinline)) void fn_008bfe27(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008bfe27 MOV EDX,dword ptr [EDI] */
    {   /* 008bfe29 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bfe2b MOV ECX,EDI */
    {   /* 008bfe2d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfe2fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfe2du; recomp_jump(c, 0x8bfe2fu); return;
}
__attribute__((noinline)) void fn_008bfe2f(X86 *RECOMP_CTX c) {
    {   /* 008bfe2f TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 008bfe31 MOV dword ptr [ESI + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x8bfe34u; recomp_jump(c, 0x8bfe40u); return; }  /* 008bfe34 JE 0x8bfe40 */
    c->eip = 0x8bfe34u; recomp_jump(c, 0x8bfe36u); return;
}
__attribute__((noinline)) void fn_008bfe36(X86 *RECOMP_CTX c) {
    {   /* 008bfe36 ADD EBP,0x4 */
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
    {   /* 008bfe39 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfe3a CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfe40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfe3au; recomp_jump(c, 0x8bfe40u); return;
}
__attribute__((noinline)) void fn_008bfe40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51850u);  /* 008bfe40 MOV EAX,dword ptr [0xb51850] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008bfe45 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008bfe48 CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 008bfe4a MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x8bfe4cu; recomp_jump(c, 0x8bfe7du); return; }  /* 008bfe4c JE 0x8bfe7d */
    c->eip = 0x8bfe4cu; recomp_jump(c, 0x8bfe4eu); return;
}
__attribute__((noinline)) void fn_008bfe4e(X86 *RECOMP_CTX c) {
    {   /* 008bfe4e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bfe50u; recomp_jump(c, 0x8bfe6cu); return; }  /* 008bfe50 JE 0x8bfe6c */
    c->eip = 0x8bfe50u; recomp_jump(c, 0x8bfe52u); return;
}
__attribute__((noinline)) void fn_008bfe52(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008bfe52 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008bfe55 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfe56 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfe5cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfe56u; recomp_jump(c, 0x8bfe5cu); return;
}
__attribute__((noinline)) void fn_008bfe5c(X86 *RECOMP_CTX c) {
    {   /* 008bfe5c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfe5eu; recomp_jump(c, 0x8bfe6cu); return; }  /* 008bfe5e JNE 0x8bfe6c */
    c->eip = 0x8bfe5eu; recomp_jump(c, 0x8bfe60u); return;
}
__attribute__((noinline)) void fn_008bfe60(X86 *RECOMP_CTX c) {
    {   /* 008bfe60 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bfe62u; recomp_jump(c, 0x8bfe6cu); return; }  /* 008bfe62 JE 0x8bfe6c */
    c->eip = 0x8bfe62u; recomp_jump(c, 0x8bfe64u); return;
}
__attribute__((noinline)) void fn_008bfe64(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008bfe64 MOV EDX,dword ptr [EDI] */
    {   /* 008bfe66 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008bfe68 MOV ECX,EDI */
    {   /* 008bfe6a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfe6cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfe6au; recomp_jump(c, 0x8bfe6cu); return;
}
__attribute__((noinline)) void fn_008bfe6c(X86 *RECOMP_CTX c) {
    {   /* 008bfe6c TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[5]));  /* 008bfe6e MOV dword ptr [ESI + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8bfe71u; recomp_jump(c, 0x8bfe7du); return; }  /* 008bfe71 JE 0x8bfe7d */
    c->eip = 0x8bfe71u; recomp_jump(c, 0x8bfe73u); return;
}
__attribute__((noinline)) void fn_008bfe73(X86 *RECOMP_CTX c) {
    {   /* 008bfe73 ADD EBP,0x4 */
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
    {   /* 008bfe76 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfe77 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8bfe7du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8bfe77u; recomp_jump(c, 0x8bfe7du); return;
}
__attribute__((noinline)) void fn_008bfe7d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfe7d MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfe80 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008bfe82 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008bfe83 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x8bfe84u; recomp_jump(c, 0x8bfe8eu); return; }  /* 008bfe84 JNE 0x8bfe8e */
    c->eip = 0x8bfe84u; recomp_jump(c, 0x8bfe86u); return;
}
__attribute__((noinline)) void fn_008bfe86(X86 *RECOMP_CTX c) {
    {   /* 008bfe86 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfe8bu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfe86u; recomp_jump(c, 0x8bfe8bu); return;
}
__attribute__((noinline)) void fn_008bfe8b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfe8b MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfe8bu; recomp_jump(c, 0x8bfe8eu); return;
}
__attribute__((noinline)) void fn_008bfe8e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfe8e MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfe91 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfe93 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfe95 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfe97 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfe9cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfe97u; recomp_jump(c, 0x8bfe9cu); return;
}
__attribute__((noinline)) void fn_008bfe9c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfe9c MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfe9f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfea1u; recomp_jump(c, 0x8bfeabu); return; }  /* 008bfea1 JNE 0x8bfeab */
    c->eip = 0x8bfea1u; recomp_jump(c, 0x8bfea3u); return;
}
__attribute__((noinline)) void fn_008bfea3(X86 *RECOMP_CTX c) {
    {   /* 008bfea3 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfea8u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfea3u; recomp_jump(c, 0x8bfea8u); return;
}
__attribute__((noinline)) void fn_008bfea8(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfea8 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfea8u; recomp_jump(c, 0x8bfeabu); return;
}
__attribute__((noinline)) void fn_008bfeab(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfeab MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfeae PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfeb0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfeb2 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfeb4 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfeb9u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfeb4u; recomp_jump(c, 0x8bfeb9u); return;
}
__attribute__((noinline)) void fn_008bfeb9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfeb9 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfebc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfebeu; recomp_jump(c, 0x8bfec8u); return; }  /* 008bfebe JNE 0x8bfec8 */
    c->eip = 0x8bfebeu; recomp_jump(c, 0x8bfec0u); return;
}
__attribute__((noinline)) void fn_008bfec0(X86 *RECOMP_CTX c) {
    {   /* 008bfec0 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfec5u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfec0u; recomp_jump(c, 0x8bfec5u); return;
}
__attribute__((noinline)) void fn_008bfec5(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfec5 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfec5u; recomp_jump(c, 0x8bfec8u); return;
}
__attribute__((noinline)) void fn_008bfec8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfec8 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfecb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfecd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfecf PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfed1 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfed6u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfed1u; recomp_jump(c, 0x8bfed6u); return;
}
__attribute__((noinline)) void fn_008bfed6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfed6 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfed9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfedbu; recomp_jump(c, 0x8bfee5u); return; }  /* 008bfedb JNE 0x8bfee5 */
    c->eip = 0x8bfedbu; recomp_jump(c, 0x8bfeddu); return;
}
__attribute__((noinline)) void fn_008bfedd(X86 *RECOMP_CTX c) {
    {   /* 008bfedd CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfee2u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfeddu; recomp_jump(c, 0x8bfee2u); return;
}
__attribute__((noinline)) void fn_008bfee2(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfee2 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfee2u; recomp_jump(c, 0x8bfee5u); return;
}
__attribute__((noinline)) void fn_008bfee5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bfee5 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bfee8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfeea PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfeec PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bfeee CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfef3u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bfeeeu; recomp_jump(c, 0x8bfef3u); return;
}
__attribute__((noinline)) void fn_008bfef3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bfef3 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bfef6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bfef8u; recomp_jump(c, 0x8bff02u); return; }  /* 008bfef8 JNE 0x8bff02 */
    c->eip = 0x8bfef8u; recomp_jump(c, 0x8bfefau); return;
}
__attribute__((noinline)) void fn_008bfefa(X86 *RECOMP_CTX c) {
    {   /* 008bfefa CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bfeffu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bfefau; recomp_jump(c, 0x8bfeffu); return;
}
__attribute__((noinline)) void fn_008bfeff(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bfeff MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bfeffu; recomp_jump(c, 0x8bff02u); return;
}
__attribute__((noinline)) void fn_008bff02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bff02 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bff05 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bff07 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bff09 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bff0b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bff10u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bff0bu; recomp_jump(c, 0x8bff10u); return;
}
__attribute__((noinline)) void fn_008bff10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008bff10 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008bff13 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8bff15u; recomp_jump(c, 0x8bff1fu); return; }  /* 008bff15 JNE 0x8bff1f */
    c->eip = 0x8bff15u; recomp_jump(c, 0x8bff17u); return;
}
__attribute__((noinline)) void fn_008bff17(X86 *RECOMP_CTX c) {
    {   /* 008bff17 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bff1cu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8bff17u; recomp_jump(c, 0x8bff1cu); return;
}
__attribute__((noinline)) void fn_008bff1c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008bff1c MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8bff1cu; recomp_jump(c, 0x8bff1fu); return;
}
__attribute__((noinline)) void fn_008bff1f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008bff1f MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008bff22 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bff24 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bff26 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bff28 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bff2du);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8bff28u; recomp_jump(c, 0x8bff2du); return;
}
__attribute__((noinline)) void fn_008bff2d(X86 *RECOMP_CTX c) {
    {   /* 008bff2d TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb50044u, (uint32_t)(0x40008u));  /* 008bff2f MOV dword ptr [0xb50044],0x40008 */
    wr32(0xb506ccu, (uint32_t)(0x84u));  /* 008bff39 MOV dword ptr [0xb506cc],0x84 */
    wr32(0xb50d54u, (uint32_t)(0x4u));  /* 008bff43 MOV dword ptr [0xb50d54],0x4 */
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x0u));  /* 008bff4d MOV byte ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x8bff52u; recomp_jump(c, 0x8bff60u); return; }  /* 008bff52 JE 0x8bff60 */
    c->eip = 0x8bff52u; recomp_jump(c, 0x8bff54u); return;
}
__attribute__((noinline)) void fn_008bff54(X86 *RECOMP_CTX c) {
    {   /* 008bff54 DEC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8bff57u; recomp_jump(c, 0x8bff60u); return; }  /* 008bff57 JNE 0x8bff60 */
    c->eip = 0x8bff57u; recomp_jump(c, 0x8bff59u); return;
}
__attribute__((noinline)) void fn_008bff59(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 008bff59 MOV ECX,EBX */
    {   /* 008bff5b CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bff60u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8bff5bu; recomp_jump(c, 0x8bff60u); return;
}
__attribute__((noinline)) void fn_008bff60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008bff60 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008bff63 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 008bff64 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008bff6c MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8bff6fu; recomp_jump(c, 0x8bff78u); return; }  /* 008bff6f JNE 0x8bff78 */
    c->eip = 0x8bff6fu; recomp_jump(c, 0x8bff71u); return;
}
__attribute__((noinline)) void fn_008bff71(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008bff71 MOV ECX,ESI */
    {   /* 008bff73 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bff78u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8bff73u; recomp_jump(c, 0x8bff78u); return;
}
__attribute__((noinline)) void fn_008bff78(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008bff78 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008bff7c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008bff7d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008bff7e MOV dword ptr FS:[0x0],ECX */
    {   /* 008bff85 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008bff88 RET */
}
__attribute__((noinline)) void fn_008bff90(X86 *RECOMP_CTX c) {
    {   /* 008bff90 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bff92 PUSH 0x991b88 */
        uint32_t v_ = 0x991b88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008bff97 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008bff9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008bff9e MOV dword ptr FS:[0x0],ESP */
    {   /* 008bffa5 SUB ESP,0xc */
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
    {   /* 008bffa8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bffa9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bffaa XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 008bffac MOV dword ptr [ESP + 0xc],ESI */
    {   /* 008bffb0 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 008bffb2 MOV dword ptr [ESP + 0x1c],ESI */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[3]));  /* 008bffb6 MOV dword ptr [ESP + 0x8],EBX */
    c->r[0] = rd32(0xb51adcu);  /* 008bffba MOV EAX,dword ptr [0xb51adc] */
    {   /* 008bffbf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x1u));  /* 008bffc1 MOV byte ptr [ESP + 0x1c],0x1 */
    if (c->eflags_zf) { c->eip = 0x8bffc6u; recomp_jump(c, 0x8bffd5u); return; }  /* 008bffc6 JE 0x8bffd5 */
    c->eip = 0x8bffc6u; recomp_jump(c, 0x8bffc8u); return;
}
__attribute__((noinline)) void fn_008bffc8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 008bffc8 MOV ESI,EAX */
    {   /* 008bffca TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 008bffcc MOV dword ptr [ESP + 0xc],ESI */
    if (c->eflags_zf) { c->eip = 0x8bffd0u; recomp_jump(c, 0x8bffd5u); return; }  /* 008bffd0 JE 0x8bffd5 */
    c->eip = 0x8bffd0u; recomp_jump(c, 0x8bffd2u); return;
}
__attribute__((noinline)) void fn_008bffd2(X86 *RECOMP_CTX c) {
    {   /* 008bffd2 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    c->eip = 0x8bffd2u; recomp_jump(c, 0x8bffd5u); return;
}
__attribute__((noinline)) void fn_008bffd5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 008bffd5 MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 008bffd8 CMP EAX,0x2 */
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
    {   /* 008bffdb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bffdc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x8bffddu; recomp_jump(c, 0x8c00b4u); return; }  /* 008bffdd JAE 0x8c00b4 */
    c->eip = 0x8bffddu; recomp_jump(c, 0x8bffe3u); return;
}
__attribute__((noinline)) void fn_008bffe3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008bffe3 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008bffe7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008bffe8 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8bffedu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8bffe8u; recomp_jump(c, 0x8bffedu); return;
}
__attribute__((noinline)) void fn_008bffed(X86 *RECOMP_CTX c) {
    {   /* 008bffed ADD ESP,0x4 */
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
    c->r[0] = rd32(c->r[0]);  /* 008bfff0 MOV EAX,dword ptr [EAX] */
    {   /* 008bfff2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8bfff4u; recomp_jump(c, 0x8c0003u); return; }  /* 008bfff4 JE 0x8c0003 */
    c->eip = 0x8bfff4u; recomp_jump(c, 0x8bfff6u); return;
}
__attribute__((noinline)) void fn_008bfff6(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 008bfff6 MOV EBX,EAX */
    c->r[0] = rd32((c->r[3] + 0x5cu));  /* 008bfff8 MOV EAX,dword ptr [EBX + 0x5c] */
    {   /* 008bfffb INC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 008bfffc MOV dword ptr [ESP + 0x10],EBX */
    wr32((c->r[3] + 0x5cu), (uint32_t)(c->r[0]));  /* 008c0000 MOV dword ptr [EBX + 0x5c],EAX */
    c->eip = 0x8c0000u; recomp_jump(c, 0x8c0003u); return;
}
bool unit_008bee7a(X86* c, uint32_t va) {
    switch (va) {
    case 0x8bee7a: fn_008bee7a(c); return true;
    case 0x8bee89: fn_008bee89(c); return true;
    case 0x8bee93: fn_008bee93(c); return true;
    case 0x8beea1: fn_008beea1(c); return true;
    case 0x8beea5: fn_008beea5(c); return true;
    case 0x8beeaa: fn_008beeaa(c); return true;
    case 0x8beeb1: fn_008beeb1(c); return true;
    case 0x8beebb: fn_008beebb(c); return true;
    case 0x8beebe: fn_008beebe(c); return true;
    case 0x8beecb: fn_008beecb(c); return true;
    case 0x8beedc: fn_008beedc(c); return true;
    case 0x8beee1: fn_008beee1(c); return true;
    case 0x8beeec: fn_008beeec(c); return true;
    case 0x8beefb: fn_008beefb(c); return true;
    case 0x8bef09: fn_008bef09(c); return true;
    case 0x8bef0d: fn_008bef0d(c); return true;
    case 0x8bef17: fn_008bef17(c); return true;
    case 0x8bef1b: fn_008bef1b(c); return true;
    case 0x8bef1f: fn_008bef1f(c); return true;
    case 0x8bef27: fn_008bef27(c); return true;
    case 0x8bef2e: fn_008bef2e(c); return true;
    case 0x8bef38: fn_008bef38(c); return true;
    case 0x8bef46: fn_008bef46(c); return true;
    case 0x8bef4a: fn_008bef4a(c); return true;
    case 0x8bef54: fn_008bef54(c); return true;
    case 0x8bef58: fn_008bef58(c); return true;
    case 0x8bef5c: fn_008bef5c(c); return true;
    case 0x8bef64: fn_008bef64(c); return true;
    case 0x8bef6b: fn_008bef6b(c); return true;
    case 0x8bef75: fn_008bef75(c); return true;
    case 0x8bef7c: fn_008bef7c(c); return true;
    case 0x8bef81: fn_008bef81(c); return true;
    case 0x8bef84: fn_008bef84(c); return true;
    case 0x8bef92: fn_008bef92(c); return true;
    case 0x8bef99: fn_008bef99(c); return true;
    case 0x8bef9e: fn_008bef9e(c); return true;
    case 0x8befa1: fn_008befa1(c); return true;
    case 0x8befaf: fn_008befaf(c); return true;
    case 0x8befb6: fn_008befb6(c); return true;
    case 0x8befbb: fn_008befbb(c); return true;
    case 0x8befbe: fn_008befbe(c); return true;
    case 0x8befcc: fn_008befcc(c); return true;
    case 0x8befd3: fn_008befd3(c); return true;
    case 0x8befd8: fn_008befd8(c); return true;
    case 0x8befdb: fn_008befdb(c); return true;
    case 0x8befe9: fn_008befe9(c); return true;
    case 0x8beff0: fn_008beff0(c); return true;
    case 0x8beff5: fn_008beff5(c); return true;
    case 0x8beff8: fn_008beff8(c); return true;
    case 0x8bf006: fn_008bf006(c); return true;
    case 0x8bf00d: fn_008bf00d(c); return true;
    case 0x8bf012: fn_008bf012(c); return true;
    case 0x8bf015: fn_008bf015(c); return true;
    case 0x8bf023: fn_008bf023(c); return true;
    case 0x8bf049: fn_008bf049(c); return true;
    case 0x8bf04e: fn_008bf04e(c); return true;
    case 0x8bf055: fn_008bf055(c); return true;
    case 0x8bf063: fn_008bf063(c); return true;
    case 0x8bf066: fn_008bf066(c); return true;
    case 0x8bf06c: fn_008bf06c(c); return true;
    case 0x8bf076: fn_008bf076(c); return true;
    case 0x8bf084: fn_008bf084(c); return true;
    case 0x8bf088: fn_008bf088(c); return true;
    case 0x8bf08d: fn_008bf08d(c); return true;
    case 0x8bf094: fn_008bf094(c); return true;
    case 0x8bf09e: fn_008bf09e(c); return true;
    case 0x8bf0a1: fn_008bf0a1(c); return true;
    case 0x8bf0ae: fn_008bf0ae(c); return true;
    case 0x8bf0bf: fn_008bf0bf(c); return true;
    case 0x8bf0c4: fn_008bf0c4(c); return true;
    case 0x8bf0d0: fn_008bf0d0(c); return true;
    case 0x8bf0df: fn_008bf0df(c); return true;
    case 0x8bf0ed: fn_008bf0ed(c); return true;
    case 0x8bf0f1: fn_008bf0f1(c); return true;
    case 0x8bf0fb: fn_008bf0fb(c); return true;
    case 0x8bf0ff: fn_008bf0ff(c); return true;
    case 0x8bf103: fn_008bf103(c); return true;
    case 0x8bf10b: fn_008bf10b(c); return true;
    case 0x8bf112: fn_008bf112(c); return true;
    case 0x8bf11c: fn_008bf11c(c); return true;
    case 0x8bf12a: fn_008bf12a(c); return true;
    case 0x8bf12e: fn_008bf12e(c); return true;
    case 0x8bf138: fn_008bf138(c); return true;
    case 0x8bf13c: fn_008bf13c(c); return true;
    case 0x8bf140: fn_008bf140(c); return true;
    case 0x8bf148: fn_008bf148(c); return true;
    case 0x8bf14f: fn_008bf14f(c); return true;
    case 0x8bf159: fn_008bf159(c); return true;
    case 0x8bf160: fn_008bf160(c); return true;
    case 0x8bf165: fn_008bf165(c); return true;
    case 0x8bf168: fn_008bf168(c); return true;
    case 0x8bf176: fn_008bf176(c); return true;
    case 0x8bf17d: fn_008bf17d(c); return true;
    case 0x8bf182: fn_008bf182(c); return true;
    case 0x8bf185: fn_008bf185(c); return true;
    case 0x8bf193: fn_008bf193(c); return true;
    case 0x8bf19a: fn_008bf19a(c); return true;
    case 0x8bf19f: fn_008bf19f(c); return true;
    case 0x8bf1a2: fn_008bf1a2(c); return true;
    case 0x8bf1b0: fn_008bf1b0(c); return true;
    case 0x8bf1b7: fn_008bf1b7(c); return true;
    case 0x8bf1bc: fn_008bf1bc(c); return true;
    case 0x8bf1bf: fn_008bf1bf(c); return true;
    case 0x8bf1cd: fn_008bf1cd(c); return true;
    case 0x8bf1d4: fn_008bf1d4(c); return true;
    case 0x8bf1d9: fn_008bf1d9(c); return true;
    case 0x8bf1dc: fn_008bf1dc(c); return true;
    case 0x8bf1ea: fn_008bf1ea(c); return true;
    case 0x8bf1f1: fn_008bf1f1(c); return true;
    case 0x8bf1f6: fn_008bf1f6(c); return true;
    case 0x8bf1f9: fn_008bf1f9(c); return true;
    case 0x8bf207: fn_008bf207(c); return true;
    case 0x8bf223: fn_008bf223(c); return true;
    case 0x8bf228: fn_008bf228(c); return true;
    case 0x8bf22f: fn_008bf22f(c); return true;
    case 0x8bf23d: fn_008bf23d(c); return true;
    case 0x8bf240: fn_008bf240(c); return true;
    case 0x8bf24a: fn_008bf24a(c); return true;
    case 0x8bf254: fn_008bf254(c); return true;
    case 0x8bf262: fn_008bf262(c); return true;
    case 0x8bf266: fn_008bf266(c); return true;
    case 0x8bf26b: fn_008bf26b(c); return true;
    case 0x8bf272: fn_008bf272(c); return true;
    case 0x8bf27c: fn_008bf27c(c); return true;
    case 0x8bf27f: fn_008bf27f(c); return true;
    case 0x8bf28c: fn_008bf28c(c); return true;
    case 0x8bf29d: fn_008bf29d(c); return true;
    case 0x8bf2a2: fn_008bf2a2(c); return true;
    case 0x8bf2ae: fn_008bf2ae(c); return true;
    case 0x8bf2bd: fn_008bf2bd(c); return true;
    case 0x8bf2c7: fn_008bf2c7(c); return true;
    case 0x8bf2d5: fn_008bf2d5(c); return true;
    case 0x8bf2d9: fn_008bf2d9(c); return true;
    case 0x8bf2de: fn_008bf2de(c); return true;
    case 0x8bf2e5: fn_008bf2e5(c); return true;
    case 0x8bf2ef: fn_008bf2ef(c); return true;
    case 0x8bf2f2: fn_008bf2f2(c); return true;
    case 0x8bf2ff: fn_008bf2ff(c); return true;
    case 0x8bf310: fn_008bf310(c); return true;
    case 0x8bf315: fn_008bf315(c); return true;
    case 0x8bf321: fn_008bf321(c); return true;
    case 0x8bf330: fn_008bf330(c); return true;
    case 0x8bf33e: fn_008bf33e(c); return true;
    case 0x8bf342: fn_008bf342(c); return true;
    case 0x8bf34c: fn_008bf34c(c); return true;
    case 0x8bf350: fn_008bf350(c); return true;
    case 0x8bf354: fn_008bf354(c); return true;
    case 0x8bf35c: fn_008bf35c(c); return true;
    case 0x8bf363: fn_008bf363(c); return true;
    case 0x8bf36d: fn_008bf36d(c); return true;
    case 0x8bf37b: fn_008bf37b(c); return true;
    case 0x8bf37f: fn_008bf37f(c); return true;
    case 0x8bf389: fn_008bf389(c); return true;
    case 0x8bf38d: fn_008bf38d(c); return true;
    case 0x8bf391: fn_008bf391(c); return true;
    case 0x8bf399: fn_008bf399(c); return true;
    case 0x8bf3a0: fn_008bf3a0(c); return true;
    case 0x8bf3aa: fn_008bf3aa(c); return true;
    case 0x8bf3b1: fn_008bf3b1(c); return true;
    case 0x8bf3b6: fn_008bf3b6(c); return true;
    case 0x8bf3b9: fn_008bf3b9(c); return true;
    case 0x8bf3c7: fn_008bf3c7(c); return true;
    case 0x8bf3ce: fn_008bf3ce(c); return true;
    case 0x8bf3d3: fn_008bf3d3(c); return true;
    case 0x8bf3d6: fn_008bf3d6(c); return true;
    case 0x8bf3e4: fn_008bf3e4(c); return true;
    case 0x8bf3eb: fn_008bf3eb(c); return true;
    case 0x8bf3f0: fn_008bf3f0(c); return true;
    case 0x8bf3f3: fn_008bf3f3(c); return true;
    case 0x8bf401: fn_008bf401(c); return true;
    case 0x8bf408: fn_008bf408(c); return true;
    case 0x8bf40d: fn_008bf40d(c); return true;
    case 0x8bf410: fn_008bf410(c); return true;
    case 0x8bf41e: fn_008bf41e(c); return true;
    case 0x8bf425: fn_008bf425(c); return true;
    case 0x8bf42a: fn_008bf42a(c); return true;
    case 0x8bf42d: fn_008bf42d(c); return true;
    case 0x8bf43b: fn_008bf43b(c); return true;
    case 0x8bf442: fn_008bf442(c); return true;
    case 0x8bf447: fn_008bf447(c); return true;
    case 0x8bf44a: fn_008bf44a(c); return true;
    case 0x8bf458: fn_008bf458(c); return true;
    case 0x8bf47e: fn_008bf47e(c); return true;
    case 0x8bf483: fn_008bf483(c); return true;
    case 0x8bf48a: fn_008bf48a(c); return true;
    case 0x8bf498: fn_008bf498(c); return true;
    case 0x8bf49b: fn_008bf49b(c); return true;
    case 0x8bf4a1: fn_008bf4a1(c); return true;
    case 0x8bf4ab: fn_008bf4ab(c); return true;
    case 0x8bf4b9: fn_008bf4b9(c); return true;
    case 0x8bf4bd: fn_008bf4bd(c); return true;
    case 0x8bf4c2: fn_008bf4c2(c); return true;
    case 0x8bf4c9: fn_008bf4c9(c); return true;
    case 0x8bf4d3: fn_008bf4d3(c); return true;
    case 0x8bf4d6: fn_008bf4d6(c); return true;
    case 0x8bf4e3: fn_008bf4e3(c); return true;
    case 0x8bf4f4: fn_008bf4f4(c); return true;
    case 0x8bf4f9: fn_008bf4f9(c); return true;
    case 0x8bf505: fn_008bf505(c); return true;
    case 0x8bf514: fn_008bf514(c); return true;
    case 0x8bf522: fn_008bf522(c); return true;
    case 0x8bf526: fn_008bf526(c); return true;
    case 0x8bf530: fn_008bf530(c); return true;
    case 0x8bf534: fn_008bf534(c); return true;
    case 0x8bf538: fn_008bf538(c); return true;
    case 0x8bf540: fn_008bf540(c); return true;
    case 0x8bf547: fn_008bf547(c); return true;
    case 0x8bf551: fn_008bf551(c); return true;
    case 0x8bf55f: fn_008bf55f(c); return true;
    case 0x8bf563: fn_008bf563(c); return true;
    case 0x8bf56d: fn_008bf56d(c); return true;
    case 0x8bf571: fn_008bf571(c); return true;
    case 0x8bf575: fn_008bf575(c); return true;
    case 0x8bf57d: fn_008bf57d(c); return true;
    case 0x8bf584: fn_008bf584(c); return true;
    case 0x8bf58e: fn_008bf58e(c); return true;
    case 0x8bf595: fn_008bf595(c); return true;
    case 0x8bf59a: fn_008bf59a(c); return true;
    case 0x8bf59d: fn_008bf59d(c); return true;
    case 0x8bf5ab: fn_008bf5ab(c); return true;
    case 0x8bf5b2: fn_008bf5b2(c); return true;
    case 0x8bf5b7: fn_008bf5b7(c); return true;
    case 0x8bf5ba: fn_008bf5ba(c); return true;
    case 0x8bf5c8: fn_008bf5c8(c); return true;
    case 0x8bf5cf: fn_008bf5cf(c); return true;
    case 0x8bf5d4: fn_008bf5d4(c); return true;
    case 0x8bf5d7: fn_008bf5d7(c); return true;
    case 0x8bf5e5: fn_008bf5e5(c); return true;
    case 0x8bf5ec: fn_008bf5ec(c); return true;
    case 0x8bf5f1: fn_008bf5f1(c); return true;
    case 0x8bf5f4: fn_008bf5f4(c); return true;
    case 0x8bf602: fn_008bf602(c); return true;
    case 0x8bf609: fn_008bf609(c); return true;
    case 0x8bf60e: fn_008bf60e(c); return true;
    case 0x8bf611: fn_008bf611(c); return true;
    case 0x8bf61f: fn_008bf61f(c); return true;
    case 0x8bf626: fn_008bf626(c); return true;
    case 0x8bf62b: fn_008bf62b(c); return true;
    case 0x8bf62e: fn_008bf62e(c); return true;
    case 0x8bf63c: fn_008bf63c(c); return true;
    case 0x8bf658: fn_008bf658(c); return true;
    case 0x8bf65d: fn_008bf65d(c); return true;
    case 0x8bf664: fn_008bf664(c); return true;
    case 0x8bf672: fn_008bf672(c); return true;
    case 0x8bf675: fn_008bf675(c); return true;
    case 0x8bf67f: fn_008bf67f(c); return true;
    case 0x8bf689: fn_008bf689(c); return true;
    case 0x8bf697: fn_008bf697(c); return true;
    case 0x8bf69b: fn_008bf69b(c); return true;
    case 0x8bf6a0: fn_008bf6a0(c); return true;
    case 0x8bf6a7: fn_008bf6a7(c); return true;
    case 0x8bf6b1: fn_008bf6b1(c); return true;
    case 0x8bf6b4: fn_008bf6b4(c); return true;
    case 0x8bf6c1: fn_008bf6c1(c); return true;
    case 0x8bf6d2: fn_008bf6d2(c); return true;
    case 0x8bf6d7: fn_008bf6d7(c); return true;
    case 0x8bf6e3: fn_008bf6e3(c); return true;
    case 0x8bf6f2: fn_008bf6f2(c); return true;
    case 0x8bf6fc: fn_008bf6fc(c); return true;
    case 0x8bf70a: fn_008bf70a(c); return true;
    case 0x8bf70e: fn_008bf70e(c); return true;
    case 0x8bf713: fn_008bf713(c); return true;
    case 0x8bf71a: fn_008bf71a(c); return true;
    case 0x8bf724: fn_008bf724(c); return true;
    case 0x8bf727: fn_008bf727(c); return true;
    case 0x8bf734: fn_008bf734(c); return true;
    case 0x8bf745: fn_008bf745(c); return true;
    case 0x8bf74a: fn_008bf74a(c); return true;
    case 0x8bf756: fn_008bf756(c); return true;
    case 0x8bf765: fn_008bf765(c); return true;
    case 0x8bf773: fn_008bf773(c); return true;
    case 0x8bf777: fn_008bf777(c); return true;
    case 0x8bf781: fn_008bf781(c); return true;
    case 0x8bf785: fn_008bf785(c); return true;
    case 0x8bf789: fn_008bf789(c); return true;
    case 0x8bf791: fn_008bf791(c); return true;
    case 0x8bf798: fn_008bf798(c); return true;
    case 0x8bf7a2: fn_008bf7a2(c); return true;
    case 0x8bf7b0: fn_008bf7b0(c); return true;
    case 0x8bf7b4: fn_008bf7b4(c); return true;
    case 0x8bf7be: fn_008bf7be(c); return true;
    case 0x8bf7c2: fn_008bf7c2(c); return true;
    case 0x8bf7c6: fn_008bf7c6(c); return true;
    case 0x8bf7ce: fn_008bf7ce(c); return true;
    case 0x8bf7d5: fn_008bf7d5(c); return true;
    case 0x8bf7df: fn_008bf7df(c); return true;
    case 0x8bf7e6: fn_008bf7e6(c); return true;
    case 0x8bf7eb: fn_008bf7eb(c); return true;
    case 0x8bf7ee: fn_008bf7ee(c); return true;
    case 0x8bf7fc: fn_008bf7fc(c); return true;
    case 0x8bf803: fn_008bf803(c); return true;
    case 0x8bf808: fn_008bf808(c); return true;
    case 0x8bf80b: fn_008bf80b(c); return true;
    case 0x8bf819: fn_008bf819(c); return true;
    case 0x8bf820: fn_008bf820(c); return true;
    case 0x8bf825: fn_008bf825(c); return true;
    case 0x8bf828: fn_008bf828(c); return true;
    case 0x8bf836: fn_008bf836(c); return true;
    case 0x8bf83d: fn_008bf83d(c); return true;
    case 0x8bf842: fn_008bf842(c); return true;
    case 0x8bf845: fn_008bf845(c); return true;
    case 0x8bf853: fn_008bf853(c); return true;
    case 0x8bf85a: fn_008bf85a(c); return true;
    case 0x8bf85f: fn_008bf85f(c); return true;
    case 0x8bf862: fn_008bf862(c); return true;
    case 0x8bf870: fn_008bf870(c); return true;
    case 0x8bf877: fn_008bf877(c); return true;
    case 0x8bf87c: fn_008bf87c(c); return true;
    case 0x8bf87f: fn_008bf87f(c); return true;
    case 0x8bf88d: fn_008bf88d(c); return true;
    case 0x8bf8b3: fn_008bf8b3(c); return true;
    case 0x8bf8b8: fn_008bf8b8(c); return true;
    case 0x8bf8bf: fn_008bf8bf(c); return true;
    case 0x8bf8cd: fn_008bf8cd(c); return true;
    case 0x8bf8d0: fn_008bf8d0(c); return true;
    case 0x8bf8d6: fn_008bf8d6(c); return true;
    case 0x8bf8e0: fn_008bf8e0(c); return true;
    case 0x8bf8ee: fn_008bf8ee(c); return true;
    case 0x8bf8f2: fn_008bf8f2(c); return true;
    case 0x8bf8f7: fn_008bf8f7(c); return true;
    case 0x8bf8fe: fn_008bf8fe(c); return true;
    case 0x8bf908: fn_008bf908(c); return true;
    case 0x8bf90b: fn_008bf90b(c); return true;
    case 0x8bf918: fn_008bf918(c); return true;
    case 0x8bf929: fn_008bf929(c); return true;
    case 0x8bf92e: fn_008bf92e(c); return true;
    case 0x8bf93a: fn_008bf93a(c); return true;
    case 0x8bf949: fn_008bf949(c); return true;
    case 0x8bf957: fn_008bf957(c); return true;
    case 0x8bf95b: fn_008bf95b(c); return true;
    case 0x8bf965: fn_008bf965(c); return true;
    case 0x8bf969: fn_008bf969(c); return true;
    case 0x8bf96d: fn_008bf96d(c); return true;
    case 0x8bf975: fn_008bf975(c); return true;
    case 0x8bf97c: fn_008bf97c(c); return true;
    case 0x8bf986: fn_008bf986(c); return true;
    case 0x8bf994: fn_008bf994(c); return true;
    case 0x8bf998: fn_008bf998(c); return true;
    case 0x8bf9a2: fn_008bf9a2(c); return true;
    case 0x8bf9a6: fn_008bf9a6(c); return true;
    case 0x8bf9aa: fn_008bf9aa(c); return true;
    case 0x8bf9b2: fn_008bf9b2(c); return true;
    case 0x8bf9b9: fn_008bf9b9(c); return true;
    case 0x8bf9c3: fn_008bf9c3(c); return true;
    case 0x8bf9ca: fn_008bf9ca(c); return true;
    case 0x8bf9cf: fn_008bf9cf(c); return true;
    case 0x8bf9d2: fn_008bf9d2(c); return true;
    case 0x8bf9e0: fn_008bf9e0(c); return true;
    case 0x8bf9e7: fn_008bf9e7(c); return true;
    case 0x8bf9ec: fn_008bf9ec(c); return true;
    case 0x8bf9ef: fn_008bf9ef(c); return true;
    case 0x8bf9fd: fn_008bf9fd(c); return true;
    case 0x8bfa04: fn_008bfa04(c); return true;
    case 0x8bfa09: fn_008bfa09(c); return true;
    case 0x8bfa0c: fn_008bfa0c(c); return true;
    case 0x8bfa1a: fn_008bfa1a(c); return true;
    case 0x8bfa21: fn_008bfa21(c); return true;
    case 0x8bfa26: fn_008bfa26(c); return true;
    case 0x8bfa29: fn_008bfa29(c); return true;
    case 0x8bfa37: fn_008bfa37(c); return true;
    case 0x8bfa3e: fn_008bfa3e(c); return true;
    case 0x8bfa43: fn_008bfa43(c); return true;
    case 0x8bfa46: fn_008bfa46(c); return true;
    case 0x8bfa54: fn_008bfa54(c); return true;
    case 0x8bfa5b: fn_008bfa5b(c); return true;
    case 0x8bfa60: fn_008bfa60(c); return true;
    case 0x8bfa63: fn_008bfa63(c); return true;
    case 0x8bfa71: fn_008bfa71(c); return true;
    case 0x8bfa97: fn_008bfa97(c); return true;
    case 0x8bfa9c: fn_008bfa9c(c); return true;
    case 0x8bfaa3: fn_008bfaa3(c); return true;
    case 0x8bfab1: fn_008bfab1(c); return true;
    case 0x8bfab4: fn_008bfab4(c); return true;
    case 0x8bfaba: fn_008bfaba(c); return true;
    case 0x8bfac4: fn_008bfac4(c); return true;
    case 0x8bfad2: fn_008bfad2(c); return true;
    case 0x8bfad6: fn_008bfad6(c); return true;
    case 0x8bfadb: fn_008bfadb(c); return true;
    case 0x8bfae2: fn_008bfae2(c); return true;
    case 0x8bfaec: fn_008bfaec(c); return true;
    case 0x8bfaef: fn_008bfaef(c); return true;
    case 0x8bfafc: fn_008bfafc(c); return true;
    case 0x8bfb0d: fn_008bfb0d(c); return true;
    case 0x8bfb12: fn_008bfb12(c); return true;
    case 0x8bfb1e: fn_008bfb1e(c); return true;
    case 0x8bfb2d: fn_008bfb2d(c); return true;
    case 0x8bfb3b: fn_008bfb3b(c); return true;
    case 0x8bfb3f: fn_008bfb3f(c); return true;
    case 0x8bfb49: fn_008bfb49(c); return true;
    case 0x8bfb4d: fn_008bfb4d(c); return true;
    case 0x8bfb51: fn_008bfb51(c); return true;
    case 0x8bfb59: fn_008bfb59(c); return true;
    case 0x8bfb60: fn_008bfb60(c); return true;
    case 0x8bfb6a: fn_008bfb6a(c); return true;
    case 0x8bfb78: fn_008bfb78(c); return true;
    case 0x8bfb7c: fn_008bfb7c(c); return true;
    case 0x8bfb86: fn_008bfb86(c); return true;
    case 0x8bfb8a: fn_008bfb8a(c); return true;
    case 0x8bfb8e: fn_008bfb8e(c); return true;
    case 0x8bfb96: fn_008bfb96(c); return true;
    case 0x8bfb9d: fn_008bfb9d(c); return true;
    case 0x8bfba7: fn_008bfba7(c); return true;
    case 0x8bfbae: fn_008bfbae(c); return true;
    case 0x8bfbb3: fn_008bfbb3(c); return true;
    case 0x8bfbb6: fn_008bfbb6(c); return true;
    case 0x8bfbc4: fn_008bfbc4(c); return true;
    case 0x8bfbcb: fn_008bfbcb(c); return true;
    case 0x8bfbd0: fn_008bfbd0(c); return true;
    case 0x8bfbd3: fn_008bfbd3(c); return true;
    case 0x8bfbe1: fn_008bfbe1(c); return true;
    case 0x8bfbe8: fn_008bfbe8(c); return true;
    case 0x8bfbed: fn_008bfbed(c); return true;
    case 0x8bfbf0: fn_008bfbf0(c); return true;
    case 0x8bfbfe: fn_008bfbfe(c); return true;
    case 0x8bfc05: fn_008bfc05(c); return true;
    case 0x8bfc0a: fn_008bfc0a(c); return true;
    case 0x8bfc0d: fn_008bfc0d(c); return true;
    case 0x8bfc1b: fn_008bfc1b(c); return true;
    case 0x8bfc22: fn_008bfc22(c); return true;
    case 0x8bfc27: fn_008bfc27(c); return true;
    case 0x8bfc2a: fn_008bfc2a(c); return true;
    case 0x8bfc38: fn_008bfc38(c); return true;
    case 0x8bfc3f: fn_008bfc3f(c); return true;
    case 0x8bfc44: fn_008bfc44(c); return true;
    case 0x8bfc47: fn_008bfc47(c); return true;
    case 0x8bfc55: fn_008bfc55(c); return true;
    case 0x8bfc7b: fn_008bfc7b(c); return true;
    case 0x8bfc80: fn_008bfc80(c); return true;
    case 0x8bfc87: fn_008bfc87(c); return true;
    case 0x8bfc95: fn_008bfc95(c); return true;
    case 0x8bfc98: fn_008bfc98(c); return true;
    case 0x8bfca6: fn_008bfca6(c); return true;
    case 0x8bfcaa: fn_008bfcaa(c); return true;
    case 0x8bfcb4: fn_008bfcb4(c); return true;
    case 0x8bfcb8: fn_008bfcb8(c); return true;
    case 0x8bfcbc: fn_008bfcbc(c); return true;
    case 0x8bfcc4: fn_008bfcc4(c); return true;
    case 0x8bfccb: fn_008bfccb(c); return true;
    case 0x8bfcd5: fn_008bfcd5(c); return true;
    case 0x8bfce3: fn_008bfce3(c); return true;
    case 0x8bfce7: fn_008bfce7(c); return true;
    case 0x8bfcf1: fn_008bfcf1(c); return true;
    case 0x8bfcf5: fn_008bfcf5(c); return true;
    case 0x8bfcf9: fn_008bfcf9(c); return true;
    case 0x8bfd01: fn_008bfd01(c); return true;
    case 0x8bfd08: fn_008bfd08(c); return true;
    case 0x8bfd12: fn_008bfd12(c); return true;
    case 0x8bfd19: fn_008bfd19(c); return true;
    case 0x8bfd1e: fn_008bfd1e(c); return true;
    case 0x8bfd21: fn_008bfd21(c); return true;
    case 0x8bfd2f: fn_008bfd2f(c); return true;
    case 0x8bfd36: fn_008bfd36(c); return true;
    case 0x8bfd3b: fn_008bfd3b(c); return true;
    case 0x8bfd3e: fn_008bfd3e(c); return true;
    case 0x8bfd4c: fn_008bfd4c(c); return true;
    case 0x8bfd53: fn_008bfd53(c); return true;
    case 0x8bfd58: fn_008bfd58(c); return true;
    case 0x8bfd5b: fn_008bfd5b(c); return true;
    case 0x8bfd69: fn_008bfd69(c); return true;
    case 0x8bfd70: fn_008bfd70(c); return true;
    case 0x8bfd75: fn_008bfd75(c); return true;
    case 0x8bfd78: fn_008bfd78(c); return true;
    case 0x8bfd86: fn_008bfd86(c); return true;
    case 0x8bfd8d: fn_008bfd8d(c); return true;
    case 0x8bfd92: fn_008bfd92(c); return true;
    case 0x8bfd95: fn_008bfd95(c); return true;
    case 0x8bfda3: fn_008bfda3(c); return true;
    case 0x8bfdaa: fn_008bfdaa(c); return true;
    case 0x8bfdaf: fn_008bfdaf(c); return true;
    case 0x8bfdb2: fn_008bfdb2(c); return true;
    case 0x8bfdc0: fn_008bfdc0(c); return true;
    case 0x8bfde6: fn_008bfde6(c); return true;
    case 0x8bfdeb: fn_008bfdeb(c); return true;
    case 0x8bfdf2: fn_008bfdf2(c); return true;
    case 0x8bfe00: fn_008bfe00(c); return true;
    case 0x8bfe03: fn_008bfe03(c); return true;
    case 0x8bfe11: fn_008bfe11(c); return true;
    case 0x8bfe15: fn_008bfe15(c); return true;
    case 0x8bfe1f: fn_008bfe1f(c); return true;
    case 0x8bfe23: fn_008bfe23(c); return true;
    case 0x8bfe27: fn_008bfe27(c); return true;
    case 0x8bfe2f: fn_008bfe2f(c); return true;
    case 0x8bfe36: fn_008bfe36(c); return true;
    case 0x8bfe40: fn_008bfe40(c); return true;
    case 0x8bfe4e: fn_008bfe4e(c); return true;
    case 0x8bfe52: fn_008bfe52(c); return true;
    case 0x8bfe5c: fn_008bfe5c(c); return true;
    case 0x8bfe60: fn_008bfe60(c); return true;
    case 0x8bfe64: fn_008bfe64(c); return true;
    case 0x8bfe6c: fn_008bfe6c(c); return true;
    case 0x8bfe73: fn_008bfe73(c); return true;
    case 0x8bfe7d: fn_008bfe7d(c); return true;
    case 0x8bfe86: fn_008bfe86(c); return true;
    case 0x8bfe8b: fn_008bfe8b(c); return true;
    case 0x8bfe8e: fn_008bfe8e(c); return true;
    case 0x8bfe9c: fn_008bfe9c(c); return true;
    case 0x8bfea3: fn_008bfea3(c); return true;
    case 0x8bfea8: fn_008bfea8(c); return true;
    case 0x8bfeab: fn_008bfeab(c); return true;
    case 0x8bfeb9: fn_008bfeb9(c); return true;
    case 0x8bfec0: fn_008bfec0(c); return true;
    case 0x8bfec5: fn_008bfec5(c); return true;
    case 0x8bfec8: fn_008bfec8(c); return true;
    case 0x8bfed6: fn_008bfed6(c); return true;
    case 0x8bfedd: fn_008bfedd(c); return true;
    case 0x8bfee2: fn_008bfee2(c); return true;
    case 0x8bfee5: fn_008bfee5(c); return true;
    case 0x8bfef3: fn_008bfef3(c); return true;
    case 0x8bfefa: fn_008bfefa(c); return true;
    case 0x8bfeff: fn_008bfeff(c); return true;
    case 0x8bff02: fn_008bff02(c); return true;
    case 0x8bff10: fn_008bff10(c); return true;
    case 0x8bff17: fn_008bff17(c); return true;
    case 0x8bff1c: fn_008bff1c(c); return true;
    case 0x8bff1f: fn_008bff1f(c); return true;
    case 0x8bff2d: fn_008bff2d(c); return true;
    case 0x8bff54: fn_008bff54(c); return true;
    case 0x8bff59: fn_008bff59(c); return true;
    case 0x8bff60: fn_008bff60(c); return true;
    case 0x8bff71: fn_008bff71(c); return true;
    case 0x8bff78: fn_008bff78(c); return true;
    case 0x8bff90: fn_008bff90(c); return true;
    case 0x8bffc8: fn_008bffc8(c); return true;
    case 0x8bffd2: fn_008bffd2(c); return true;
    case 0x8bffd5: fn_008bffd5(c); return true;
    case 0x8bffe3: fn_008bffe3(c); return true;
    case 0x8bffed: fn_008bffed(c); return true;
    case 0x8bfff6: fn_008bfff6(c); return true;
    default: return false;
    }
}
