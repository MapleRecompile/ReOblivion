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
__attribute__((noinline)) void fn_005fb43e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005fb43e MOV ESI,EAX */
    {   /* 005fb440 ADD ESP,0x4 */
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
    {   /* 005fb443 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb445u; recomp_jump(c, 0x5fb4f7u); return; }  /* 005fb445 JE 0x5fb4f7 */
    c->eip = 0x5fb445u; recomp_jump(c, 0x5fb44bu); return;
}
__attribute__((noinline)) void fn_005fb44b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005fb44b MOV ECX,EBX */
    {   /* 005fb44d CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb452u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x5fb44du; recomp_jump(c, 0x5fb452u); return;
}
__attribute__((noinline)) void fn_005fb452(X86 *RECOMP_CTX c) {
    {   /* 005fb452 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb453 CALL 0x4c1060 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb458u);
        recomp_call(c, 0x4c1060u);
    }
    c->eip = 0x5fb453u; recomp_jump(c, 0x5fb458u); return;
}
__attribute__((noinline)) void fn_005fb458(X86 *RECOMP_CTX c) {
    {   /* 005fb458 ADD ESP,0x4 */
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
    {   /* 005fb45b PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb45d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005fb45e MOV ECX,EBX */
    {   /* 005fb460 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb465u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x5fb460u; recomp_jump(c, 0x5fb465u); return;
}
__attribute__((noinline)) void fn_005fb465(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fb465 MOV ECX,EAX */
    {   /* 005fb467 CALL 0x43b8f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb46cu);
        recomp_call(c, 0x43b8f0u);
    }
    c->eip = 0x5fb467u; recomp_jump(c, 0x5fb46cu); return;
}
__attribute__((noinline)) void fn_005fb46c(X86 *RECOMP_CTX c) {
    {   /* 005fb46c PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005fb46e MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005fb472 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb477u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5fb472u; recomp_jump(c, 0x5fb477u); return;
}
__attribute__((noinline)) void fn_005fb477(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005fb477 MOV EDI,EAX */
    {   /* 005fb479 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 005fb47c MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 005fb480 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fb482 CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20cu), (uint32_t)(c->r[0]));  /* 005fb484 MOV dword ptr [ESP + 0x20c],EAX */
    if (c->eflags_zf) { c->eip = 0x5fb48bu; recomp_jump(c, 0x5fb4deu); return; }  /* 005fb48b JE 0x5fb4de */
    c->eip = 0x5fb48bu; recomp_jump(c, 0x5fb48du); return;
}
__attribute__((noinline)) void fn_005fb48d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 005fb48d MOV EDX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32(c->r[2]);  /* 005fb490 MOV ECX,dword ptr [EDX] */
    {   /* 005fb492 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb493 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb498 SUB ESP,0xc */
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
    c->r[0] = c->r[4];  /* 005fb49b MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 005fb49d MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 005fb49f MOV ECX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 005fb4a2 MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 005fb4a5 MOV dword ptr [EAX + 0x4],ECX */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 005fb4a8 MOV ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 005fb4ac MOV dword ptr [EAX + 0x8],EDX */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 005fb4af MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 005fb4b3 SUB ESP,0xc */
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
    c->r[0] = c->r[4];  /* 005fb4b6 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 005fb4b8 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 005fb4ba MOV ECX,dword ptr [ESP + 0x40] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 005fb4be MOV dword ptr [EAX + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 005fb4c1 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 005fb4c5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb4c6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 005fb4c7 MOV dword ptr [EAX + 0x8],ECX */
    {   /* 005fb4ca PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005fb4cf MOV ECX,EBX */
    {   /* 005fb4d1 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb4d6u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x5fb4d1u; recomp_jump(c, 0x5fb4d6u); return;
}
__attribute__((noinline)) void fn_005fb4d6(X86 *RECOMP_CTX c) {
    {   /* 005fb4d6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fb4d7 MOV ECX,EDI */
    {   /* 005fb4d9 CALL 0x564910 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb4deu);
        recomp_call(c, 0x564910u);
    }
    c->eip = 0x5fb4d9u; recomp_jump(c, 0x5fb4deu); return;
}
__attribute__((noinline)) void fn_005fb4de(X86 *RECOMP_CTX c) {
    {   /* 005fb4de PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 005fb4df MOV ECX,0xae4c60 */
    wr32((c->r[4] + 0x210u), (uint32_t)(0xffffffffu));  /* 005fb4e4 MOV dword ptr [ESP + 0x210],0xffffffff */
    {   /* 005fb4ef CALL 0x6637a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb4f4u);
        recomp_call(c, 0x6637a0u);
    }
    c->eip = 0x5fb4efu; recomp_jump(c, 0x5fb4f4u); return;
}
__attribute__((noinline)) void fn_005fb4f4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 005fb4f4 MOV EDI,dword ptr [EBP + 0x10] */
    c->eip = 0x5fb4f4u; recomp_jump(c, 0x5fb4f7u); return;
}
__attribute__((noinline)) void fn_005fb4f7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fb4f7 MOV ECX,dword ptr [EBX + 0x78] */
    {   /* 005fb4fa TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb4fcu; recomp_jump(c, 0x5fb61cu); return; }  /* 005fb4fc JE 0x5fb61c */
    c->eip = 0x5fb4fcu; recomp_jump(c, 0x5fb502u); return;
}
__attribute__((noinline)) void fn_005fb502(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x5cu));  /* 005fb502 MOV EAX,dword ptr [ECX + 0x5c] */
    {   /* 005fb505 ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fb508 CALL dword ptr [EAX + 0x30] */
        uint32_t t_ = rd32((c->r[0] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb50bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb508u; recomp_jump(c, 0x5fb50bu); return;
}
__attribute__((noinline)) void fn_005fb50b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005fb50b MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = rd32((c->r[3] + 0x78u));  /* 005fb50f MOV EAX,dword ptr [EBX + 0x78] */
    c->r[2] = rd32((c->r[0] + 0x5cu));  /* 005fb512 MOV EDX,dword ptr [EAX + 0x5c] */
    c->r[1] = (c->r[0] + 0x5cu);  /* 005fb515 LEA ECX,dword ptr [EAX + 0x5c] */
    {   /* 005fb518 CALL dword ptr [EDX + 0x38] */
        uint32_t t_ = rd32((c->r[2] + 0x38u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb51bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb518u; recomp_jump(c, 0x5fb51bu); return;
}
__attribute__((noinline)) void fn_005fb51b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 005fb51b MOV dword ptr [ESP + 0x2c],EAX */
    c->r[0] = rd32((c->r[3] + 0x7cu));  /* 005fb51f MOV EAX,dword ptr [EBX + 0x7c] */
    {   /* 005fb522 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb524u; recomp_jump(c, 0x5fb566u); return; }  /* 005fb524 JE 0x5fb566 */
    c->eip = 0x5fb524u; recomp_jump(c, 0x5fb526u); return;
}
__attribute__((noinline)) void fn_005fb526(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fb526 MOV ECX,dword ptr [EBX + 0x78] */
    c->r[2] = rd32((c->r[1] + 0x5cu));  /* 005fb529 MOV EDX,dword ptr [ECX + 0x5c] */
    {   /* 005fb52c ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fb52f ADD EAX,0x18 */
        uint32_t a_ = c->r[0], b_ = 0x18u;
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
    {   /* 005fb532 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb533 CALL dword ptr [EDX + 0x34] */
        uint32_t t_ = rd32((c->r[2] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb536u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb533u; recomp_jump(c, 0x5fb536u); return;
}
__attribute__((noinline)) void fn_005fb536(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x78u));  /* 005fb536 MOV EAX,dword ptr [EBX + 0x78] */
    c->r[2] = rd32(c->r[7]);  /* 005fb539 MOV EDX,dword ptr [EDI] */
    c->r[6] = rd32((c->r[0] + 0x5cu));  /* 005fb53b MOV ESI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[7];  /* 005fb53e MOV ECX,EDI */
    {   /* 005fb540 CALL dword ptr [EDX + 0x124] */
        uint32_t t_ = rd32((c->r[2] + 0x124u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb546u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb540u; recomp_jump(c, 0x5fb546u); return;
}
__attribute__((noinline)) void fn_005fb546(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fb546 MOV ECX,dword ptr [EBX + 0x78] */
    {   /* 005fb549 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb54a ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fb54d CALL dword ptr [ESI + 0x3c] */
        uint32_t t_ = rd32((c->r[6] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb550u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb54du; recomp_jump(c, 0x5fb550u); return;
}
__attribute__((noinline)) void fn_005fb550(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 005fb550 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005fb552 MOV ECX,EBX */
    {   /* 005fb554 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb55au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb554u; recomp_jump(c, 0x5fb55au); return;
}
__attribute__((noinline)) void fn_005fb55a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fb55a MOV ECX,dword ptr [EBX + 0x78] */
    {   /* 005fb55d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb55e ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fb561 CALL 0x6847b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb566u);
        recomp_call(c, 0x6847b0u);
    }
    c->eip = 0x5fb561u; recomp_jump(c, 0x5fb566u); return;
}
__attribute__((noinline)) void fn_005fb566(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x84u));  /* 005fb566 MOV EAX,dword ptr [EBX + 0x84] */
    {   /* 005fb56c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb56eu; recomp_jump(c, 0x5fb5b0u); return; }  /* 005fb56e JE 0x5fb5b0 */
    c->eip = 0x5fb56eu; recomp_jump(c, 0x5fb570u); return;
}
__attribute__((noinline)) void fn_005fb570(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fb570 MOV ECX,dword ptr [EBX + 0x78] */
    c->r[2] = rd32((c->r[1] + 0x5cu));  /* 005fb573 MOV EDX,dword ptr [ECX + 0x5c] */
    {   /* 005fb576 ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fb579 ADD EAX,0x24 */
        uint32_t a_ = c->r[0], b_ = 0x24u;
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
    {   /* 005fb57c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb57d CALL dword ptr [EDX + 0x34] */
        uint32_t t_ = rd32((c->r[2] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb580u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb57du; recomp_jump(c, 0x5fb580u); return;
}
__attribute__((noinline)) void fn_005fb580(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x78u));  /* 005fb580 MOV EAX,dword ptr [EBX + 0x78] */
    c->r[2] = rd32(c->r[7]);  /* 005fb583 MOV EDX,dword ptr [EDI] */
    c->r[6] = rd32((c->r[0] + 0x5cu));  /* 005fb585 MOV ESI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[7];  /* 005fb588 MOV ECX,EDI */
    {   /* 005fb58a CALL dword ptr [EDX + 0x124] */
        uint32_t t_ = rd32((c->r[2] + 0x124u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb590u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb58au; recomp_jump(c, 0x5fb590u); return;
}
__attribute__((noinline)) void fn_005fb590(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fb590 MOV ECX,dword ptr [EBX + 0x78] */
    {   /* 005fb593 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb594 ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fb597 CALL dword ptr [ESI + 0x3c] */
        uint32_t t_ = rd32((c->r[6] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb59au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb597u; recomp_jump(c, 0x5fb59au); return;
}
__attribute__((noinline)) void fn_005fb59a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 005fb59a MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005fb59c MOV ECX,EBX */
    {   /* 005fb59e CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb5a4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb59eu; recomp_jump(c, 0x5fb5a4u); return;
}
__attribute__((noinline)) void fn_005fb5a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fb5a4 MOV ECX,dword ptr [EBX + 0x78] */
    {   /* 005fb5a7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb5a8 ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fb5ab CALL 0x6847b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb5b0u);
        recomp_call(c, 0x6847b0u);
    }
    c->eip = 0x5fb5abu; recomp_jump(c, 0x5fb5b0u); return;
}
__attribute__((noinline)) void fn_005fb5b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x80u));  /* 005fb5b0 MOV EAX,dword ptr [EBX + 0x80] */
    {   /* 005fb5b6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb5b8u; recomp_jump(c, 0x5fb5fau); return; }  /* 005fb5b8 JE 0x5fb5fa */
    c->eip = 0x5fb5b8u; recomp_jump(c, 0x5fb5bau); return;
}
__attribute__((noinline)) void fn_005fb5ba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fb5ba MOV ECX,dword ptr [EBX + 0x78] */
    c->r[2] = rd32((c->r[1] + 0x5cu));  /* 005fb5bd MOV EDX,dword ptr [ECX + 0x5c] */
    {   /* 005fb5c0 ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fb5c3 ADD EAX,0x18 */
        uint32_t a_ = c->r[0], b_ = 0x18u;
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
    {   /* 005fb5c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb5c7 CALL dword ptr [EDX + 0x34] */
        uint32_t t_ = rd32((c->r[2] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb5cau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb5c7u; recomp_jump(c, 0x5fb5cau); return;
}
__attribute__((noinline)) void fn_005fb5ca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x78u));  /* 005fb5ca MOV EAX,dword ptr [EBX + 0x78] */
    c->r[2] = rd32(c->r[7]);  /* 005fb5cd MOV EDX,dword ptr [EDI] */
    c->r[6] = rd32((c->r[0] + 0x5cu));  /* 005fb5cf MOV ESI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[7];  /* 005fb5d2 MOV ECX,EDI */
    {   /* 005fb5d4 CALL dword ptr [EDX + 0x124] */
        uint32_t t_ = rd32((c->r[2] + 0x124u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb5dau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb5d4u; recomp_jump(c, 0x5fb5dau); return;
}
__attribute__((noinline)) void fn_005fb5da(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fb5da MOV ECX,dword ptr [EBX + 0x78] */
    {   /* 005fb5dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb5de ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fb5e1 CALL dword ptr [ESI + 0x3c] */
        uint32_t t_ = rd32((c->r[6] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb5e4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb5e1u; recomp_jump(c, 0x5fb5e4u); return;
}
__attribute__((noinline)) void fn_005fb5e4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 005fb5e4 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005fb5e6 MOV ECX,EBX */
    {   /* 005fb5e8 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb5eeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb5e8u; recomp_jump(c, 0x5fb5eeu); return;
}
__attribute__((noinline)) void fn_005fb5ee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fb5ee MOV ECX,dword ptr [EBX + 0x78] */
    {   /* 005fb5f1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb5f2 ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fb5f5 CALL 0x6847b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb5fau);
        recomp_call(c, 0x6847b0u);
    }
    c->eip = 0x5fb5f5u; recomp_jump(c, 0x5fb5fau); return;
}
__attribute__((noinline)) void fn_005fb5fa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fb5fa MOV ECX,dword ptr [EBX + 0x78] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005fb5fd MOV EAX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[1] + 0x5cu));  /* 005fb601 MOV EDX,dword ptr [ECX + 0x5c] */
    {   /* 005fb604 ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fb607 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb608 CALL dword ptr [EDX + 0x34] */
        uint32_t t_ = rd32((c->r[2] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb60bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb608u; recomp_jump(c, 0x5fb60bu); return;
}
__attribute__((noinline)) void fn_005fb60b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fb60b MOV ECX,dword ptr [EBX + 0x78] */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 005fb60e MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32((c->r[1] + 0x5cu));  /* 005fb612 MOV EDX,dword ptr [ECX + 0x5c] */
    {   /* 005fb615 ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fb618 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb619 CALL dword ptr [EDX + 0x3c] */
        uint32_t t_ = rd32((c->r[2] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb61cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb619u; recomp_jump(c, 0x5fb61cu); return;
}
__attribute__((noinline)) void fn_005fb61c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005fb61c MOV ECX,EDI */
    {   /* 005fb61e CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb623u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x5fb61eu; recomp_jump(c, 0x5fb623u); return;
}
__attribute__((noinline)) void fn_005fb623(X86 *RECOMP_CTX c) {
    {   /* 005fb623 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb625u; recomp_jump(c, 0x5fb637u); return; }  /* 005fb625 JE 0x5fb637 */
    c->eip = 0x5fb625u; recomp_jump(c, 0x5fb627u); return;
}
__attribute__((noinline)) void fn_005fb627(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fb627 MOV ECX,EAX */
    {   /* 005fb629 CALL 0x43e4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb62eu);
        recomp_call(c, 0x43e4f0u);
    }
    c->eip = 0x5fb629u; recomp_jump(c, 0x5fb62eu); return;
}
__attribute__((noinline)) void fn_005fb62e(X86 *RECOMP_CTX c) {
    {   /* 005fb62e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb630u; recomp_jump(c, 0x5fb637u); return; }  /* 005fb630 JE 0x5fb637 */
    c->eip = 0x5fb630u; recomp_jump(c, 0x5fb632u); return;
}
__attribute__((noinline)) void fn_005fb632(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 005fb632 MOV ECX,dword ptr [EAX + 0x24] */
    c->eip = 0x5fb635u; recomp_jump(c, 0x5fb639u); return;  /* 005fb635 JMP 0x5fb639 */
}
__attribute__((noinline)) void fn_005fb637(X86 *RECOMP_CTX c) {
    {   /* 005fb637 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fb637u; recomp_jump(c, 0x5fb639u); return;
}
__attribute__((noinline)) void fn_005fb639(X86 *RECOMP_CTX c) {
    {   /* 005fb639 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb63bu; recomp_jump(c, 0x5fb65du); return; }  /* 005fb63b JE 0x5fb65d */
    c->eip = 0x5fb63bu; recomp_jump(c, 0x5fb63du); return;
}
__attribute__((noinline)) void fn_005fb63d(X86 *RECOMP_CTX c) {
    {   /* 005fb63d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb63e CALL 0x52ba40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb643u);
        recomp_call(c, 0x52ba40u);
    }
    c->eip = 0x5fb63eu; recomp_jump(c, 0x5fb643u); return;
}
__attribute__((noinline)) void fn_005fb643(X86 *RECOMP_CTX c) {
    {   /* 005fb643 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb645u; recomp_jump(c, 0x5fb65du); return; }  /* 005fb645 JE 0x5fb65d */
    c->eip = 0x5fb645u; recomp_jump(c, 0x5fb647u); return;
}
__attribute__((noinline)) void fn_005fb647(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x44u);  /* 005fb647 LEA EAX,dword ptr [EDI + 0x44] */
    {   /* 005fb64a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb64cu; recomp_jump(c, 0x5fb65du); return; }  /* 005fb64c JE 0x5fb65d */
    c->eip = 0x5fb64cu; recomp_jump(c, 0x5fb64eu); return;
}
__attribute__((noinline)) void fn_005fb64e(X86 *RECOMP_CTX c) {
    {   /* 005fb64e PUSH 0x10000000 */
        uint32_t v_ = 0x10000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb653 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb654 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb655 CALL 0x4f1f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb65au);
        recomp_call(c, 0x4f1f80u);
    }
    c->eip = 0x5fb655u; recomp_jump(c, 0x5fb65au); return;
}
__attribute__((noinline)) void fn_005fb65a(X86 *RECOMP_CTX c) {
    {   /* 005fb65a ADD ESP,0xc */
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
    c->eip = 0x5fb65au; recomp_jump(c, 0x5fb65du); return;
}
__attribute__((noinline)) void fn_005fb65d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x7cu));  /* 005fb65d MOV EAX,dword ptr [EBX + 0x7c] */
    {   /* 005fb660 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb662u; recomp_jump(c, 0x5fb66bu); return; }  /* 005fb662 JE 0x5fb66b */
    c->eip = 0x5fb662u; recomp_jump(c, 0x5fb664u); return;
}
__attribute__((noinline)) void fn_005fb664(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x60u), (uint32_t)(0x3u));  /* 005fb664 MOV dword ptr [EBX + 0x60],0x3 */
    c->eip = 0x5fb664u; recomp_jump(c, 0x5fb66bu); return;
}
__attribute__((noinline)) void fn_005fb66b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 005fb66b MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 005fb66f PUSH 0xacf7ec */
        uint32_t v_ = 0xacf7ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x88u);  /* 005fb674 LEA ECX,dword ptr [ESP + 0x88] */
    {   /* 005fb67b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb67c ADD ESI,0x14c */
        uint32_t a_ = c->r[6], b_ = 0x14cu;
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
    c->r[1] = c->r[6];  /* 005fb682 MOV ECX,ESI */
    {   /* 005fb684 CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb689u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x5fb684u; recomp_jump(c, 0x5fb689u); return;
}
__attribute__((noinline)) void fn_005fb689(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 005fb689 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[1] = rd32(c->r[0]);  /* 005fb68d MOV ECX,dword ptr [EAX] */
    {   /* 005fb68f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb690 SUB ESP,0xc */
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
    c->r[2] = c->r[4];  /* 005fb693 MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 005fb695 MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 005fb697 MOV ECX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005fb69a MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 005fb69d MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 005fb6a0 MOV ECX,dword ptr [EBP + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 005fb6a3 MOV dword ptr [EDX + 0x8],EAX */
    c->r[0] = rd32(c->r[1]);  /* 005fb6a6 MOV EAX,dword ptr [ECX] */
    {   /* 005fb6a8 SUB ESP,0xc */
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
    c->r[2] = c->r[4];  /* 005fb6ab MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 005fb6ad MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 005fb6af MOV EAX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 005fb6b2 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 005fb6b5 MOV dword ptr [EDX + 0x4],EAX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 005fb6b8 MOV dword ptr [EDX + 0x8],ECX */
    c->r[1] = c->r[3];  /* 005fb6bb MOV ECX,EBX */
    {   /* 005fb6bd CALL 0x5f84b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb6c2u);
        recomp_call(c, 0x5f84b0u);
    }
    c->eip = 0x5fb6bdu; recomp_jump(c, 0x5fb6c2u); return;
}
__attribute__((noinline)) void fn_005fb6c2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 005fb6c2 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 005fb6c6 CMP EAX,0x1e */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5fb6c9u; recomp_jump(c, 0x5fb6e6u); return; }  /* 005fb6c9 JA 0x5fb6e6 */
    c->eip = 0x5fb6c9u; recomp_jump(c, 0x5fb6cbu); return;
}
__attribute__((noinline)) void fn_005fb6cb(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[0] + 0x5fb828u)));  /* 005fb6cb MOVZX EDX,byte ptr [EAX + 0x5fb828] */
    {   /* 005fb6d2 JMP dword ptr [EDX*0x4 + 0x5fb820] */
        uint32_t t_ = rd32((c->r[2] * 4u + 0x5fb820u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005fb6d9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 005fb6d9 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 005fb6dc MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 005fb6df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb6e0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5fb6e1u; recomp_jump(c, 0x5fb800u); return;  /* 005fb6e1 JMP 0x5fb800 */
}
__attribute__((noinline)) void fn_005fb6e6(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x2cu);  /* 005fb6e6 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 005fb6ea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fb6eb MOV ECX,EDI */
    {   /* 005fb6ed CALL 0x48fd40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb6f2u);
        recomp_call(c, 0x48fd40u);
    }
    c->eip = 0x5fb6edu; recomp_jump(c, 0x5fb6f2u); return;
}
__attribute__((noinline)) void fn_005fb6f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 005fb6f2 MOV EAX,dword ptr [EAX] */
    {   /* 005fb6f4 AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb6f7u; recomp_jump(c, 0x5fb7f8u); return; }  /* 005fb6f7 JE 0x5fb7f8 */
    c->eip = 0x5fb6f7u; recomp_jump(c, 0x5fb6fdu); return;
}
__attribute__((noinline)) void fn_005fb6fd(X86 *RECOMP_CTX c) {
    {   /* 005fb6fd CMP EAX,0x3 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5fb700u; recomp_jump(c, 0x5fb70bu); return; }  /* 005fb700 JLE 0x5fb70b */
    c->eip = 0x5fb700u; recomp_jump(c, 0x5fb702u); return;
}
__attribute__((noinline)) void fn_005fb702(X86 *RECOMP_CTX c) {
    {   /* 005fb702 CMP EAX,0x6 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5fb705u; recomp_jump(c, 0x5fb7f8u); return; }  /* 005fb705 JLE 0x5fb7f8 */
    c->eip = 0x5fb705u; recomp_jump(c, 0x5fb70bu); return;
}
__attribute__((noinline)) void fn_005fb70b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x74u)));  /* 005fb70b FLD float ptr [ESP + 0x74] */
    c->r[0] = (c->r[4] + 0x44u);  /* 005fb70f LEA EAX,dword ptr [ESP + 0x44] */
    {   /* 005fb713 FMUL float ptr [0xa24d10] */
        double v_ = (double)rdf32(0xa24d10u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005fb719 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 005fb71a LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 005fb71e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb71f FSUB float ptr [0x9fb178] */
        double v_ = (double)rdf32(0x9fb178u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = c->r[6];  /* 005fb725 MOV ECX,ESI */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x0u));  /* 005fb727 MOV dword ptr [ESP + 0x4c],0x0 */
    {   /* 005fb72f FADD float ptr [0x9eb4dc] */
        double v_ = (double)rdf32(0x9eb4dcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(0x0u));  /* 005fb735 MOV dword ptr [ESP + 0x54],0x0 */
    {   /* 005fb73d FSTP float ptr [ESP + 0x50] */
        wrf32((c->r[4] + 0x50u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fb741 CALL 0x5323b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb746u);
        recomp_call(c, 0x5323b0u);
    }
    c->eip = 0x5fb741u; recomp_jump(c, 0x5fb746u); return;
}
__attribute__((noinline)) void fn_005fb746(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 005fb746 MOV EDI,dword ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005fb74a MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 005fb74e MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 005fb752 SUB ESP,0xc */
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
    c->r[2] = c->r[4];  /* 005fb755 MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 005fb757 MOV dword ptr [EDX],EDI */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 005fb759 MOV dword ptr [EDX + 0x4],EAX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 005fb75c MOV dword ptr [EDX + 0x8],ECX */
    c->r[1] = c->r[3];  /* 005fb75f MOV ECX,EBX */
    {   /* 005fb761 CALL 0x4cee00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb766u);
        recomp_call(c, 0x4cee00u);
    }
    c->eip = 0x5fb761u; recomp_jump(c, 0x5fb766u); return;
}
__attribute__((noinline)) void fn_005fb766(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 005fb766 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005fb76a MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = (c->r[1] + 0x13cu);  /* 005fb76e LEA EDX,dword ptr [ECX + 0x13c] */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 005fb774 MOV dword ptr [EDX],EDI */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 005fb776 MOV dword ptr [EDX + 0x4],EAX */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 005fb779 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 005fb77d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb77f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 005fb781 MOV dword ptr [EDX + 0x8],EAX */
    {   /* 005fb784 CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb789u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x5fb784u; recomp_jump(c, 0x5fb789u); return;
}
__attribute__((noinline)) void fn_005fb789(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1c0u);  /* 005fb789 LEA ECX,dword ptr [ESP + 0x1c0] */
    {   /* 005fb790 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb791 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb792 CALL 0x52e810 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb797u);
        recomp_call(c, 0x52e810u);
    }
    c->eip = 0x5fb792u; recomp_jump(c, 0x5fb797u); return;
}
__attribute__((noinline)) void fn_005fb797(X86 *RECOMP_CTX c) {
    {   /* 005fb797 ADD ESP,0x8 */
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
    c->r[2] = (c->r[4] + 0x1c0u);  /* 005fb79a LEA EDX,dword ptr [ESP + 0x1c0] */
    {   /* 005fb7a1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xc4u);  /* 005fb7a2 LEA EAX,dword ptr [ESP + 0xc4] */
    {   /* 005fb7a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x108u);  /* 005fb7aa LEA ECX,dword ptr [ESP + 0x108] */
    {   /* 005fb7b1 CALL 0x7597e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb7b6u);
        recomp_call(c, 0x7597e0u);
    }
    c->eip = 0x5fb7b1u; recomp_jump(c, 0x5fb7b6u); return;
}
__attribute__((noinline)) void fn_005fb7b6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x5cu));  /* 005fb7b6 MOV EDX,dword ptr [EBX + 0x5c] */
    c->r[1] = (c->r[4] + 0x130u);  /* 005fb7b9 LEA ECX,dword ptr [ESP + 0x130] */
    {   /* 005fb7c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb7c1 ADD EDX,0x4 */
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
    {   /* 005fb7c4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb7c5 CALL 0x43a3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb7cau);
        recomp_call(c, 0x43a3b0u);
    }
    c->eip = 0x5fb7c5u; recomp_jump(c, 0x5fb7cau); return;
}
__attribute__((noinline)) void fn_005fb7ca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x5cu));  /* 005fb7ca MOV ECX,dword ptr [EBX + 0x5c] */
    c->r[0] = (c->r[4] + 0x108u);  /* 005fb7cd LEA EAX,dword ptr [ESP + 0x108] */
    {   /* 005fb7d4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb7d5 ADD ECX,0x30 */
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
    {   /* 005fb7d8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb7d9 CALL 0x5f7650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb7deu);
        recomp_call(c, 0x5f7650u);
    }
    c->eip = 0x5fb7d9u; recomp_jump(c, 0x5fb7deu); return;
}
__attribute__((noinline)) void fn_005fb7de(X86 *RECOMP_CTX c) {
    {   /* 005fb7de ADD ESP,0x10 */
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
    c->r[1] = rd32((c->r[4] + 0x204u));  /* 005fb7e1 MOV ECX,dword ptr [ESP + 0x204] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005fb7e8 MOV dword ptr FS:[0x0],ECX */
    {   /* 005fb7ef POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fb7f0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fb7f1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 005fb7f2 MOV ESP,EBP */
    {   /* 005fb7f4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 005fb7f5 RET 0x10 */
}
__attribute__((noinline)) void fn_005fb7f8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 005fb7f8 MOV EDX,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 005fb7fb MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 005fb7fe PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb7ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5fb7ffu; recomp_jump(c, 0x5fb800u); return;
}
__attribute__((noinline)) void fn_005fb800(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005fb800 MOV ECX,EBX */
    {   /* 005fb802 CALL 0x5f8910 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb807u);
        recomp_call(c, 0x5f8910u);
    }
    c->eip = 0x5fb802u; recomp_jump(c, 0x5fb807u); return;
}
__attribute__((noinline)) void fn_005fb807(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x204u));  /* 005fb807 MOV ECX,dword ptr [ESP + 0x204] */
    {   /* 005fb80e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fb80f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005fb810 MOV dword ptr FS:[0x0],ECX */
    {   /* 005fb817 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 005fb818 MOV ESP,EBP */
    {   /* 005fb81a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 005fb81b RET 0x10 */
}
__attribute__((noinline)) void fn_005fb850(X86 *RECOMP_CTX c) {
    {   /* 005fb850 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 005fb851 MOV EBP,ESP */
    {   /* 005fb853 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fb856 SUB ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    {   /* 005fb859 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb85a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb85b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fb85c PUSH 0x54 */
        uint32_t v_ = 0x54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 005fb85e MOV EBX,ECX */
    {   /* 005fb860 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb865u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5fb860u; recomp_jump(c, 0x5fb865u); return;
}
__attribute__((noinline)) void fn_005fb865(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x5cu), (uint32_t)(c->r[0]));  /* 005fb865 MOV dword ptr [EBX + 0x5c],EAX */
    c->r[0] = (c->r[3] + 0x88u);  /* 005fb868 LEA EAX,dword ptr [EBX + 0x88] */
    c->r[1] = rd32(c->r[0]);  /* 005fb86e MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 005fb870 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005fb873 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 005fb876 MOV dword ptr [ESP + 0x18],ECX */
    c->r[1] = (c->r[4] + 0x18u);  /* 005fb87a LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 005fb87e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 005fb87f MOV dword ptr [ESP + 0x20],EDX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005fb883 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 005fb887 CALL 0x4b5ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb88cu);
        recomp_call(c, 0x4b5ec0u);
    }
    c->eip = 0x5fb887u; recomp_jump(c, 0x5fb88cu); return;
}
__attribute__((noinline)) void fn_005fb88c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 005fb88c FLD float ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[3] + 0x5cu));  /* 005fb890 MOV EDX,dword ptr [EBX + 0x5c] */
    {   /* 005fb893 FMUL float ptr [0x9eb4e4] */
        double v_ = (double)rdf32(0x9eb4e4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32(c->r[2], (uint32_t)(0x2u));  /* 005fb899 MOV dword ptr [EDX],0x2 */
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 005fb89f FLD float ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[3] + 0x5cu));  /* 005fb8a3 MOV ECX,dword ptr [EBX + 0x5c] */
    {   /* 005fb8a6 FMUL float ptr [0x9eb4e4] */
        double v_ = (double)rdf32(0x9eb4e4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 005fb8ac FLD float ptr [ESP + 0x24] */
    {   /* 005fb8b0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[0]));  /* 005fb8b2 MOV dword ptr [ECX + 0x2c],EAX */
    {   /* 005fb8b5 FMUL float ptr [0x9eb4e4] */
        double v_ = (double)rdf32(0x9eb4e4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[2] = rd32((c->r[3] + 0x5cu));  /* 005fb8bb MOV EDX,dword ptr [EBX + 0x5c] */
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 005fb8be MOV ECX,dword ptr [EBP + 0xc] */
    wr32((c->r[2] + 0x28u), (uint32_t)(c->r[0]));  /* 005fb8c1 MOV dword ptr [EDX + 0x28],EAX */
    {   /* 005fb8c4 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[1]);  /* 005fb8c8 MOV EDX,dword ptr [ECX] */
    fxch(c, 1);  /* 005fb8ca FXCH ST0,ST1 */
    c->r[0] = rd32((c->r[3] + 0x5cu));  /* 005fb8cc MOV EAX,dword ptr [EBX + 0x5c] */
    {   /* 005fb8cf ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 005fb8d2 MOV dword ptr [EAX],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 005fb8d4 MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 005fb8d7 MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 005fb8da MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 005fb8dd MOV dword ptr [EAX + 0x8],ECX */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 005fb8e0 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 005fb8e3 FADD float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[2] = rd32((c->r[3] + 0x5cu));  /* 005fb8e5 MOV EDX,dword ptr [EBX + 0x5c] */
    {   /* 005fb8e8 ADD EDX,0x4 */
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
    c->r[6] = 0xad0b10u;  /* 005fb8eb MOV ESI,0xad0b10 */
    {   /* 005fb8f0 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fb8f4 ADD ESP,0x8 */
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
    {   /* 005fb8f7 FADD float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005fb8fa FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 005fb8fe MOV ECX,dword ptr [ESP + 0x24] */
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 005fb909 MOV EAX,dword ptr [ESP + 0x20] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 005fb90d MOV dword ptr [EDX],EAX */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 005fb90f MOV dword ptr [EDX + 0x4],ECX */
    {   /* 005fb912 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 005fb916 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 005fb91a MOV dword ptr [EDX + 0x8],EAX */
    c->r[7] = rd32((c->r[3] + 0x5cu));  /* 005fb91d MOV EDI,dword ptr [EBX + 0x5c] */
    {   /* 005fb920 ADD EDI,0x30 */
        uint32_t a_ = c->r[7], b_ = 0x30u;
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
    c->r[1] = 0x9u;  /* 005fb923 MOV ECX,0x9 */
    rep_movsd(c);  /* 005fb928 MOVSD.REP */
    c->r[1] = rd32((c->r[3] + 0x5cu));  /* 005fb92a MOV ECX,dword ptr [EBX + 0x5c] */
    c->r[2] = rd32(0xb482d0u);  /* 005fb92d MOV EDX,dword ptr [0xb482d0] */
    {   /* 005fb933 ADD ECX,0x1c */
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
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 005fb936 MOV dword ptr [ECX],EDX */
    c->r[0] = rd32(0xb482d4u);  /* 005fb938 MOV EAX,dword ptr [0xb482d4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 005fb93d MOV dword ptr [ECX + 0x4],EAX */
    c->r[2] = rd32(0xb482d8u);  /* 005fb940 MOV EDX,dword ptr [0xb482d8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 005fb946 MOV dword ptr [ECX + 0x8],EDX */
    c->r[1] = c->r[3];  /* 005fb949 MOV ECX,EBX */
    {   /* 005fb94b CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb950u);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x5fb94bu; recomp_jump(c, 0x5fb950u); return;
}
__attribute__((noinline)) void fn_005fb950(X86 *RECOMP_CTX c) {
    {   /* 005fb950 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb952u; recomp_jump(c, 0x5fba1fu); return; }  /* 005fb952 JE 0x5fba1f */
    c->eip = 0x5fb952u; recomp_jump(c, 0x5fb958u); return;
}
__attribute__((noinline)) void fn_005fb958(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005fb958 MOV ECX,EBX */
    {   /* 005fb95a CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb95fu);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x5fb95au; recomp_jump(c, 0x5fb95fu); return;
}
__attribute__((noinline)) void fn_005fb95f(X86 *RECOMP_CTX c) {
    {   /* 005fb95f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb961u; recomp_jump(c, 0x5fb973u); return; }  /* 005fb961 JE 0x5fb973 */
    c->eip = 0x5fb961u; recomp_jump(c, 0x5fb963u); return;
}
__attribute__((noinline)) void fn_005fb963(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005fb963 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 005fb966 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb968u; recomp_jump(c, 0x5fb973u); return; }  /* 005fb968 JE 0x5fb973 */
    c->eip = 0x5fb968u; recomp_jump(c, 0x5fb96au); return;
}
__attribute__((noinline)) void fn_005fb96a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fb96a MOV ECX,EAX */
    {   /* 005fb96c CALL 0x429d10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb971u);
        recomp_call(c, 0x429d10u);
    }
    c->eip = 0x5fb96cu; recomp_jump(c, 0x5fb971u); return;
}
__attribute__((noinline)) void fn_005fb971(X86 *RECOMP_CTX c) {
    c->eip = 0x5fb971u; recomp_jump(c, 0x5fb978u); return;  /* 005fb971 JMP 0x5fb978 */
}
__attribute__((noinline)) void fn_005fb973(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb48740u;  /* 005fb973 MOV EAX,0xb48740 */
    c->eip = 0x5fb973u; recomp_jump(c, 0x5fb978u); return;
}
__attribute__((noinline)) void fn_005fb978(X86 *RECOMP_CTX c) {
    {   /* 005fb978 MOVAPS XMM0,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 005fb97b FLD float ptr [0xa3a9dc] */
    c->r[0] = (c->r[4] + 0x10u);  /* 005fb981 LEA EAX,dword ptr [ESP + 0x10] */
    fset(c, 0, -(ST(c, 0)));  /* 005fb985 FCHS */
    wrf32(c->r[0], xmm_f32(c, 0));  /* 005fb987 MOVSS dword ptr [EAX],XMM0 */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 005fb98b FLD float ptr [ESP + 0x10] */
    {   /* 005fb98f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    {   /* 005fb991 MOVAPS xmmword ptr [ESP + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fb996 FNSTSW AX */
    {   /* 005fb998 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5fb99bu; recomp_jump(c, 0x5fba0bu); return; }  /* 005fb99b JP 0x5fba0b */
    c->eip = 0x5fb99bu; recomp_jump(c, 0x5fb99du); return;
}
__attribute__((noinline)) void fn_005fb99d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 005fb99d MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005fb99f MOV ECX,EBX */
    {   /* 005fb9a1 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb9a7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb9a1u; recomp_jump(c, 0x5fb9a7u); return;
}
__attribute__((noinline)) void fn_005fb9a7(X86 *RECOMP_CTX c) {
    {   /* 005fb9a7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fb9a9u; recomp_jump(c, 0x5fba1fu); return; }  /* 005fb9a9 JE 0x5fba1f */
    c->eip = 0x5fb9a9u; recomp_jump(c, 0x5fb9abu); return;
}
__attribute__((noinline)) void fn_005fb9ab(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[3] + 0x6cu)));  /* 005fb9ab FLD float ptr [EBX + 0x6c] */
    c->r[0] = rd32(c->r[3]);  /* 005fb9ae MOV EAX,dword ptr [EBX] */
    fpush(c, (double)rdf32(0xacf7ecu));  /* 005fb9b0 FLD float ptr [0xacf7ec] */
    c->r[1] = c->r[3];  /* 005fb9b6 MOV ECX,EBX */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 005fb9b8 FMUL ST1 */
    {   /* 005fb9ba FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xacf7f0u));  /* 005fb9be FLD float ptr [0xacf7f0] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 005fb9c4 FMUL ST1 */
    {   /* 005fb9c6 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xacf7f4u));  /* 005fb9ca FLD float ptr [0xacf7f4] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 005fb9d0 FMUL ST1 */
    {   /* 005fb9d2 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 005fb9d6 FSTP ST0 */
    {   /* 005fb9d8 CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fb9deu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fb9d8u; recomp_jump(c, 0x5fb9deu); return;
}
__attribute__((noinline)) void fn_005fb9de(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 005fb9de LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 005fb9e2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 005fb9e3 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 005fb9e7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x14cu);  /* 005fb9e8 LEA ECX,dword ptr [EAX + 0x14c] */
    {   /* 005fb9ee CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fb9f3u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x5fb9eeu; recomp_jump(c, 0x5fb9f3u); return;
}
__attribute__((noinline)) void fn_005fb9f3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x5cu));  /* 005fb9f3 MOV ECX,dword ptr [EBX + 0x5c] */
    c->r[2] = rd32(c->r[0]);  /* 005fb9f6 MOV EDX,dword ptr [EAX] */
    {   /* 005fb9f8 ADD ECX,0x1c */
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
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 005fb9fb MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 005fb9fd MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 005fba00 MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005fba03 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 005fba06 MOV dword ptr [ECX + 0x8],EAX */
    c->eip = 0x5fba09u; recomp_jump(c, 0x5fba1fu); return;  /* 005fba09 JMP 0x5fba1f */
}
__attribute__((noinline)) void fn_005fba0b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x5cu));  /* 005fba0b MOV EDX,dword ptr [EBX + 0x5c] */
    c->r[1] = (c->r[4] + 0x20u);  /* 005fba0e LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 005fba12 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fba13 ADD EDX,0x1c */
        uint32_t a_ = c->r[2], b_ = 0x1cu;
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
    {   /* 005fba16 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fba17 CALL 0x43a3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fba1cu);
        recomp_call(c, 0x43a3b0u);
    }
    c->eip = 0x5fba17u; recomp_jump(c, 0x5fba1cu); return;
}
__attribute__((noinline)) void fn_005fba1c(X86 *RECOMP_CTX c) {
    {   /* 005fba1c ADD ESP,0x8 */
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
    c->eip = 0x5fba1cu; recomp_jump(c, 0x5fba1fu); return;
}
__attribute__((noinline)) void fn_005fba1f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 005fba1f MOV ESI,dword ptr [EBP + 0x8] */
    c->r[1] = rd32(0xad51b0u);  /* 005fba22 MOV ECX,dword ptr [0xad51b0] */
    {   /* 005fba28 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fba29 CALL 0x43d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fba2eu);
        recomp_call(c, 0x43d370u);
    }
    c->eip = 0x5fba29u; recomp_jump(c, 0x5fba2eu); return;
}
__attribute__((noinline)) void fn_005fba2e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005fba2e MOV EDI,EAX */
    {   /* 005fba30 CMP EDI,0x1e */
        uint32_t a_ = c->r[7], b_ = 0x1eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5fba33u; recomp_jump(c, 0x5fba4fu); return; }  /* 005fba33 JA 0x5fba4f */
    c->eip = 0x5fba33u; recomp_jump(c, 0x5fba35u); return;
}
__attribute__((noinline)) void fn_005fba35(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[7] + 0x5fbba4u)));  /* 005fba35 MOVZX EAX,byte ptr [EDI + 0x5fbba4] */
    {   /* 005fba3c JMP dword ptr [EAX*0x4 + 0x5fbb9c] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x5fbb9cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005fba43(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 005fba43 MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 005fba46 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fba47 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005fba48 MOV ECX,EBX */
    {   /* 005fba4a CALL 0x5f8910 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fba4fu);
        recomp_call(c, 0x5f8910u);
    }
    c->eip = 0x5fba4au; recomp_jump(c, 0x5fba4fu); return;
}
__attribute__((noinline)) void fn_005fba4f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x5cu));  /* 005fba4f MOV EAX,dword ptr [EBX + 0x5c] */
    {   /* 005fba52 ADD EAX,0x1c */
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
    wr32((c->r[3] + 0x60u), (uint32_t)(0x1u));  /* 005fba55 MOV dword ptr [EBX + 0x60],0x1 */
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 005fba5c FLD float ptr [EAX + 0x8] */
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 005fba5f FLD float ptr [EAX + 0x4] */
    {   /* 005fba62 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32(c->r[0]));  /* 005fba63 FLD float ptr [EAX] */
    {   /* 005fba65 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush_st(c, 0);  /* 005fba67 FLD ST0 */
    {   /* 005fba69 SUB ESP,0xc */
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
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 005fba6c FMUL ST1 */
    c->r[2] = c->r[6];  /* 005fba6e MOV EDX,ESI */
    fpush_st(c, 2);  /* 005fba70 FLD ST2 */
    c->r[1] = rd32(c->r[2]);  /* 005fba72 MOV ECX,dword ptr [EDX] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 005fba74 FMUL ST3 */
    c->r[0] = c->r[4];  /* 005fba76 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 005fba78 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 005fba7a MOV ECX,dword ptr [EDX + 0x4] */
    {   /* 005fba7d FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 005fba7f MOV EDX,dword ptr [EDX + 0x8] */
    fpush_st(c, 3);  /* 005fba82 FLD ST3 */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 005fba84 MOV dword ptr [EAX + 0x4],ECX */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 005fba87 FMUL ST4 */
    {   /* 005fba89 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 005fba8a MOV dword ptr [EAX + 0x8],EDX */
    c->r[1] = c->r[3];  /* 005fba8d MOV ECX,EBX */
    {   /* 005fba8f FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 005fba91 FSQRT */
    {   /* 005fba93 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 005fba95 FSTP ST0 */
    fdrop(c);  /* 005fba97 FSTP ST0 */
    {   /* 005fba99 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fba9c CALL 0x5f9d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbaa1u);
        recomp_call(c, 0x5f9d90u);
    }
    c->eip = 0x5fba9cu; recomp_jump(c, 0x5fbaa1u); return;
}
__attribute__((noinline)) void fn_005fbaa1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fbaa1 MOV ECX,dword ptr [EBX + 0x78] */
    {   /* 005fbaa4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbaa6u; recomp_jump(c, 0x5fbac9u); return; }  /* 005fbaa6 JE 0x5fbac9 */
    c->eip = 0x5fbaa6u; recomp_jump(c, 0x5fbaa8u); return;
}
__attribute__((noinline)) void fn_005fbaa8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005fbaa8 MOV EAX,dword ptr [ECX] */
    {   /* 005fbaaa CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbab0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbaaau; recomp_jump(c, 0x5fbab0u); return;
}
__attribute__((noinline)) void fn_005fbab0(X86 *RECOMP_CTX c) {
    {   /* 005fbab0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbab2u; recomp_jump(c, 0x5fbac9u); return; }  /* 005fbab2 JE 0x5fbac9 */
    c->eip = 0x5fbab2u; recomp_jump(c, 0x5fbab4u); return;
}
__attribute__((noinline)) void fn_005fbab4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fbab4 MOV ECX,dword ptr [EBX + 0x78] */
    c->r[2] = rd32(c->r[1]);  /* 005fbab7 MOV EDX,dword ptr [ECX] */
    {   /* 005fbab9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbabb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbabc CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbac2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbabcu; recomp_jump(c, 0x5fbac2u); return;
}
__attribute__((noinline)) void fn_005fbac2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fbac2 MOV ECX,EAX */
    {   /* 005fbac4 CALL 0x609100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbac9u);
        recomp_call(c, 0x609100u);
    }
    c->eip = 0x5fbac4u; recomp_jump(c, 0x5fbac9u); return;
}
__attribute__((noinline)) void fn_005fbac9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fbac9 MOV ECX,dword ptr [EBX + 0x78] */
    {   /* 005fbacc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbaceu; recomp_jump(c, 0x5fbb85u); return; }  /* 005fbace JE 0x5fbb85 */
    c->eip = 0x5fbaceu; recomp_jump(c, 0x5fbad4u); return;
}
__attribute__((noinline)) void fn_005fbad4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x7cu));  /* 005fbad4 MOV EAX,dword ptr [EBX + 0x7c] */
    {   /* 005fbad7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbad9u; recomp_jump(c, 0x5fbb0bu); return; }  /* 005fbad9 JE 0x5fbb0b */
    c->eip = 0x5fbad9u; recomp_jump(c, 0x5fbadbu); return;
}
__attribute__((noinline)) void fn_005fbadb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x5cu));  /* 005fbadb MOV EDX,dword ptr [ECX + 0x5c] */
    {   /* 005fbade ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fbae1 ADD EAX,0x18 */
        uint32_t a_ = c->r[0], b_ = 0x18u;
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
    {   /* 005fbae4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbae5 CALL dword ptr [EDX + 0x34] */
        uint32_t t_ = rd32((c->r[2] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbae8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbae5u; recomp_jump(c, 0x5fbae8u); return;
}
__attribute__((noinline)) void fn_005fbae8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x78u));  /* 005fbae8 MOV EAX,dword ptr [EBX + 0x78] */
    c->r[1] = (c->r[0] + 0x5cu);  /* 005fbaeb LEA ECX,dword ptr [EAX + 0x5c] */
    c->r[0] = rd32(c->r[1]);  /* 005fbaee MOV EAX,dword ptr [ECX] */
    {   /* 005fbaf0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbaf2 CALL dword ptr [EAX + 0x3c] */
        uint32_t t_ = rd32((c->r[0] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbaf5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbaf2u; recomp_jump(c, 0x5fbaf5u); return;
}
__attribute__((noinline)) void fn_005fbaf5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 005fbaf5 MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005fbaf7 MOV ECX,EBX */
    {   /* 005fbaf9 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbaffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbaf9u; recomp_jump(c, 0x5fbaffu); return;
}
__attribute__((noinline)) void fn_005fbaff(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fbaff MOV ECX,dword ptr [EBX + 0x78] */
    {   /* 005fbb02 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbb03 ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fbb06 CALL 0x6847b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbb0bu);
        recomp_call(c, 0x6847b0u);
    }
    c->eip = 0x5fbb06u; recomp_jump(c, 0x5fbb0bu); return;
}
__attribute__((noinline)) void fn_005fbb0b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x84u));  /* 005fbb0b MOV EDX,dword ptr [EBX + 0x84] */
    {   /* 005fbb11 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbb13u; recomp_jump(c, 0x5fbb48u); return; }  /* 005fbb13 JE 0x5fbb48 */
    c->eip = 0x5fbb13u; recomp_jump(c, 0x5fbb15u); return;
}
__attribute__((noinline)) void fn_005fbb15(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x78u));  /* 005fbb15 MOV EAX,dword ptr [EBX + 0x78] */
    c->r[1] = (c->r[0] + 0x5cu);  /* 005fbb18 LEA ECX,dword ptr [EAX + 0x5c] */
    c->r[0] = rd32(c->r[1]);  /* 005fbb1b MOV EAX,dword ptr [ECX] */
    {   /* 005fbb1d ADD EDX,0x24 */
        uint32_t a_ = c->r[2], b_ = 0x24u;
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
    {   /* 005fbb20 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbb21 CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbb24u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbb21u; recomp_jump(c, 0x5fbb24u); return;
}
__attribute__((noinline)) void fn_005fbb24(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x78u));  /* 005fbb24 MOV EAX,dword ptr [EBX + 0x78] */
    c->r[2] = rd32((c->r[0] + 0x5cu));  /* 005fbb27 MOV EDX,dword ptr [EAX + 0x5c] */
    c->r[1] = (c->r[0] + 0x5cu);  /* 005fbb2a LEA ECX,dword ptr [EAX + 0x5c] */
    {   /* 005fbb2d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbb2f CALL dword ptr [EDX + 0x3c] */
        uint32_t t_ = rd32((c->r[2] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbb32u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbb2fu; recomp_jump(c, 0x5fbb32u); return;
}
__attribute__((noinline)) void fn_005fbb32(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 005fbb32 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005fbb34 MOV ECX,EBX */
    {   /* 005fbb36 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbb3cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbb36u; recomp_jump(c, 0x5fbb3cu); return;
}
__attribute__((noinline)) void fn_005fbb3c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fbb3c MOV ECX,dword ptr [EBX + 0x78] */
    {   /* 005fbb3f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbb40 ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fbb43 CALL 0x6847b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbb48u);
        recomp_call(c, 0x6847b0u);
    }
    c->eip = 0x5fbb43u; recomp_jump(c, 0x5fbb48u); return;
}
__attribute__((noinline)) void fn_005fbb48(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x80u));  /* 005fbb48 MOV EDX,dword ptr [EBX + 0x80] */
    {   /* 005fbb4e TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbb50u; recomp_jump(c, 0x5fbb85u); return; }  /* 005fbb50 JE 0x5fbb85 */
    c->eip = 0x5fbb50u; recomp_jump(c, 0x5fbb52u); return;
}
__attribute__((noinline)) void fn_005fbb52(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x78u));  /* 005fbb52 MOV EAX,dword ptr [EBX + 0x78] */
    c->r[1] = (c->r[0] + 0x5cu);  /* 005fbb55 LEA ECX,dword ptr [EAX + 0x5c] */
    c->r[0] = rd32(c->r[1]);  /* 005fbb58 MOV EAX,dword ptr [ECX] */
    {   /* 005fbb5a ADD EDX,0x18 */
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
    {   /* 005fbb5d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbb5e CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbb61u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbb5eu; recomp_jump(c, 0x5fbb61u); return;
}
__attribute__((noinline)) void fn_005fbb61(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x78u));  /* 005fbb61 MOV EAX,dword ptr [EBX + 0x78] */
    c->r[2] = rd32((c->r[0] + 0x5cu));  /* 005fbb64 MOV EDX,dword ptr [EAX + 0x5c] */
    c->r[1] = (c->r[0] + 0x5cu);  /* 005fbb67 LEA ECX,dword ptr [EAX + 0x5c] */
    {   /* 005fbb6a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbb6c CALL dword ptr [EDX + 0x3c] */
        uint32_t t_ = rd32((c->r[2] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbb6fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbb6cu; recomp_jump(c, 0x5fbb6fu); return;
}
__attribute__((noinline)) void fn_005fbb6f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 005fbb6f MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005fbb71 MOV ECX,EBX */
    {   /* 005fbb73 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbb79u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbb73u; recomp_jump(c, 0x5fbb79u); return;
}
__attribute__((noinline)) void fn_005fbb79(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 005fbb79 MOV ECX,dword ptr [EBX + 0x78] */
    {   /* 005fbb7c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbb7d ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 005fbb80 CALL 0x6847b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbb85u);
        recomp_call(c, 0x6847b0u);
    }
    c->eip = 0x5fbb80u; recomp_jump(c, 0x5fbb85u); return;
}
__attribute__((noinline)) void fn_005fbb85(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x7cu));  /* 005fbb85 MOV EAX,dword ptr [EBX + 0x7c] */
    {   /* 005fbb88 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbb8au; recomp_jump(c, 0x5fbb93u); return; }  /* 005fbb8a JE 0x5fbb93 */
    c->eip = 0x5fbb8au; recomp_jump(c, 0x5fbb8cu); return;
}
__attribute__((noinline)) void fn_005fbb8c(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x60u), (uint32_t)(0x3u));  /* 005fbb8c MOV dword ptr [EBX + 0x60],0x3 */
    c->eip = 0x5fbb8cu; recomp_jump(c, 0x5fbb93u); return;
}
__attribute__((noinline)) void fn_005fbb93(X86 *RECOMP_CTX c) {
    {   /* 005fbb93 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fbb94 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fbb95 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 005fbb96 MOV ESP,EBP */
    {   /* 005fbb98 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005fbb99 RET 0x8 */
}
__attribute__((noinline)) void fn_005fbbd0(X86 *RECOMP_CTX c) {
    {   /* 005fbbd0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 005fbbd1 MOV EBP,ESP */
    {   /* 005fbbd3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fbbd6 SUB ESP,0x14 */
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
    {   /* 005fbbd9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbbda PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 005fbbdb MOV EBX,ECX */
    c->r[0] = rd32(c->r[3]);  /* 005fbbdd MOV EAX,dword ptr [EBX] */
    {   /* 005fbbdf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbbe0 CALL dword ptr [EAX + 0x1c8] */
        uint32_t t_ = rd32((c->r[0] + 0x1c8u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbbe6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbbe0u; recomp_jump(c, 0x5fbbe6u); return;
}
__attribute__((noinline)) void fn_005fbbe6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x5cu));  /* 005fbbe6 MOV EAX,dword ptr [EBX + 0x5c] */
    c->r[1] = rd32((c->r[0] + 0x28u));  /* 005fbbe9 MOV ECX,dword ptr [EAX + 0x28] */
    {   /* 005fbbec TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbbeeu; recomp_jump(c, 0x5fbcd5u); return; }  /* 005fbbee JE 0x5fbcd5 */
    c->eip = 0x5fbbeeu; recomp_jump(c, 0x5fbbf4u); return;
}
__attribute__((noinline)) void fn_005fbbf4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x2cu));  /* 005fbbf4 MOV ECX,dword ptr [EAX + 0x2c] */
    {   /* 005fbbf7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbbf8 CALL 0x479090 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbbfdu);
        recomp_call(c, 0x479090u);
    }
    c->eip = 0x5fbbf8u; recomp_jump(c, 0x5fbbfdu); return;
}
__attribute__((noinline)) void fn_005fbbfd(X86 *RECOMP_CTX c) {
    {   /* 005fbbfd ADD ESP,0x4 */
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
    {   /* 005fbc00 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbc02u; recomp_jump(c, 0x5fbce2u); return; }  /* 005fbc02 JE 0x5fbce2 */
    c->eip = 0x5fbc02u; recomp_jump(c, 0x5fbc08u); return;
}
__attribute__((noinline)) void fn_005fbc08(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 005fbc08 MOV EDX,dword ptr [EBX] */
    c->r[6] = rd32((c->r[0] + 0x10u));  /* 005fbc0a MOV ESI,dword ptr [EAX + 0x10] */
    {   /* 005fbc0d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbc0f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbc11 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005fbc13 MOV ECX,EBX */
    {   /* 005fbc15 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbc1bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbc15u; recomp_jump(c, 0x5fbc1bu); return;
}
__attribute__((noinline)) void fn_005fbc1b(X86 *RECOMP_CTX c) {
    {   /* 005fbc1b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbc1c CALL 0x6f7db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbc21u);
        recomp_call(c, 0x6f7db0u);
    }
    c->eip = 0x5fbc1cu; recomp_jump(c, 0x5fbc21u); return;
}
__attribute__((noinline)) void fn_005fbc21(X86 *RECOMP_CTX c) {
    {   /* 005fbc21 ADD ESP,0x10 */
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
    {   /* 005fbc24 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbc26u; recomp_jump(c, 0x5fbc39u); return; }  /* 005fbc26 JE 0x5fbc39 */
    c->eip = 0x5fbc26u; recomp_jump(c, 0x5fbc28u); return;
}
__attribute__((noinline)) void fn_005fbc28(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 005fbc28 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 005fbc2b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbc2du; recomp_jump(c, 0x5fbc39u); return; }  /* 005fbc2d JE 0x5fbc39 */
    c->eip = 0x5fbc2du; recomp_jump(c, 0x5fbc2fu); return;
}
__attribute__((noinline)) void fn_005fbc2f(X86 *RECOMP_CTX c) {
    {   /* 005fbc2f ADD EAX,0x14 */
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
    if (c->eflags_zf) { c->eip = 0x5fbc32u; recomp_jump(c, 0x5fbc39u); return; }  /* 005fbc32 JE 0x5fbc39 */
    c->eip = 0x5fbc32u; recomp_jump(c, 0x5fbc34u); return;
}
__attribute__((noinline)) void fn_005fbc34(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 005fbc34 MOV EAX,dword ptr [EAX + 0x1c] */
    c->eip = 0x5fbc37u; recomp_jump(c, 0x5fbc3bu); return;  /* 005fbc37 JMP 0x5fbc3b */
}
__attribute__((noinline)) void fn_005fbc39(X86 *RECOMP_CTX c) {
    {   /* 005fbc39 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fbc39u; recomp_jump(c, 0x5fbc3bu); return;
}
__attribute__((noinline)) void fn_005fbc3b(X86 *RECOMP_CTX c) {
    {   /* 005fbc3b AND EAX,0xffff0006 */
        uint32_t r_ = (c->r[0] & 0xffff0006u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fbc40 OR EAX,0x6 */
        uint32_t r_ = (c->r[0] | 0x6u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fbc43 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbc45u; recomp_jump(c, 0x5fbc58u); return; }  /* 005fbc45 JE 0x5fbc58 */
    c->eip = 0x5fbc45u; recomp_jump(c, 0x5fbc47u); return;
}
__attribute__((noinline)) void fn_005fbc47(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 005fbc47 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 005fbc4a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbc4cu; recomp_jump(c, 0x5fbc58u); return; }  /* 005fbc4c JE 0x5fbc58 */
    c->eip = 0x5fbc4cu; recomp_jump(c, 0x5fbc4eu); return;
}
__attribute__((noinline)) void fn_005fbc4e(X86 *RECOMP_CTX c) {
    {   /* 005fbc4e ADD ECX,0x14 */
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
    if (c->eflags_zf) { c->eip = 0x5fbc51u; recomp_jump(c, 0x5fbc58u); return; }  /* 005fbc51 JE 0x5fbc58 */
    c->eip = 0x5fbc51u; recomp_jump(c, 0x5fbc53u); return;
}
__attribute__((noinline)) void fn_005fbc53(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x1cu));  /* 005fbc53 MOV ECX,dword ptr [ECX + 0x1c] */
    c->eip = 0x5fbc56u; recomp_jump(c, 0x5fbc5au); return;  /* 005fbc56 JMP 0x5fbc5a */
}
__attribute__((noinline)) void fn_005fbc58(X86 *RECOMP_CTX c) {
    {   /* 005fbc58 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fbc58u; recomp_jump(c, 0x5fbc5au); return;
}
__attribute__((noinline)) void fn_005fbc5a(X86 *RECOMP_CTX c) {
    {   /* 005fbc5a AND CL,0x3f */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x3fu) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fbc5d CMP CL,0x4 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbc60u; recomp_jump(c, 0x5fbc68u); return; }  /* 005fbc60 JE 0x5fbc68 */
    c->eip = 0x5fbc60u; recomp_jump(c, 0x5fbc62u); return;
}
__attribute__((noinline)) void fn_005fbc62(X86 *RECOMP_CTX c) {
    {   /* 005fbc62 AND EAX,0xffffffcf */
        uint32_t r_ = (c->r[0] & 0xffffffcfu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fbc65 OR EAX,0xf */
        uint32_t r_ = (c->r[0] | 0xfu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fbc65u; recomp_jump(c, 0x5fbc68u); return;
}
__attribute__((noinline)) void fn_005fbc68(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 005fbc68 MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 005fbc6b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbc6du; recomp_jump(c, 0x5fbc7eu); return; }  /* 005fbc6d JE 0x5fbc7e */
    c->eip = 0x5fbc6du; recomp_jump(c, 0x5fbc6fu); return;
}
__attribute__((noinline)) void fn_005fbc6f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 005fbc6f MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 005fbc72 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbc74u; recomp_jump(c, 0x5fbc7eu); return; }  /* 005fbc74 JE 0x5fbc7e */
    c->eip = 0x5fbc74u; recomp_jump(c, 0x5fbc76u); return;
}
__attribute__((noinline)) void fn_005fbc76(X86 *RECOMP_CTX c) {
    {   /* 005fbc76 ADD ECX,0x14 */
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
    if (c->eflags_zf) { c->eip = 0x5fbc79u; recomp_jump(c, 0x5fbc7eu); return; }  /* 005fbc79 JE 0x5fbc7e */
    c->eip = 0x5fbc79u; recomp_jump(c, 0x5fbc7bu); return;
}
__attribute__((noinline)) void fn_005fbc7b(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 005fbc7b MOV dword ptr [ECX + 0x1c],EAX */
    c->eip = 0x5fbc7bu; recomp_jump(c, 0x5fbc7eu); return;
}
__attribute__((noinline)) void fn_005fbc7e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005fbc7e MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 005fbc80 MOV ECX,EDI */
    {   /* 005fbc82 CALL dword ptr [EAX + 0x80] */
        uint32_t t_ = rd32((c->r[0] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbc88u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbc82u; recomp_jump(c, 0x5fbc88u); return;
}
__attribute__((noinline)) void fn_005fbc88(X86 *RECOMP_CTX c) {
    {   /* 005fbc88 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4cb0u;  /* 005fbc89 MOV ECX,0xae4cb0 */
    {   /* 005fbc8e CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbc93u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x5fbc8eu; recomp_jump(c, 0x5fbc93u); return;
}
__attribute__((noinline)) void fn_005fbc93(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fbc93 MOV ECX,ESI */
    {   /* 005fbc95 CALL 0x52aa00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbc9au);
        recomp_call(c, 0x52aa00u);
    }
    c->eip = 0x5fbc95u; recomp_jump(c, 0x5fbc9au); return;
}
__attribute__((noinline)) void fn_005fbc9a(X86 *RECOMP_CTX c) {
    {   /* 005fbc9a FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fbca0 FNSTSW AX */
    {   /* 005fbca2 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fbca5u; recomp_jump(c, 0x5fbccau); return; }  /* 005fbca5 JNE 0x5fbcca */
    c->eip = 0x5fbca5u; recomp_jump(c, 0x5fbca7u); return;
}
__attribute__((noinline)) void fn_005fbca7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005fbca7 MOV EDX,dword ptr [EDI] */
    c->r[0] = (c->r[4] + 0x10u);  /* 005fbca9 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 005fbcad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fbcae MOV ECX,EDI */
    {   /* 005fbcb0 CALL dword ptr [EDX + 0xa8] */
        uint32_t t_ = rd32((c->r[2] + 0xa8u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbcb6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbcb0u; recomp_jump(c, 0x5fbcb6u); return;
}
__attribute__((noinline)) void fn_005fbcb6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x5cu));  /* 005fbcb6 MOV ECX,dword ptr [EBX + 0x5c] */
    c->r[2] = rd32((c->r[1] + 0x2cu));  /* 005fbcb9 MOV EDX,dword ptr [ECX + 0x2c] */
    {   /* 005fbcbc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 005fbcbd LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 005fbcc1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbcc2 CALL 0x52ab10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbcc7u);
        recomp_call(c, 0x52ab10u);
    }
    c->eip = 0x5fbcc2u; recomp_jump(c, 0x5fbcc7u); return;
}
__attribute__((noinline)) void fn_005fbcc7(X86 *RECOMP_CTX c) {
    {   /* 005fbcc7 ADD ESP,0x8 */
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
    c->eip = 0x5fbcc7u; recomp_jump(c, 0x5fbccau); return;
}
__attribute__((noinline)) void fn_005fbcca(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005fbcca MOV AL,0x1 */
    {   /* 005fbccc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fbccd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fbcce POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 005fbccf MOV ESP,EBP */
    {   /* 005fbcd1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fbcd2 RET 0x4 */
}
__attribute__((noinline)) void fn_005fbcd5(X86 *RECOMP_CTX c) {
    {   /* 005fbcd5 PUSH 0xa2bbb0 */
        uint32_t v_ = 0xa2bbb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbcda CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbcdfu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5fbcdau; recomp_jump(c, 0x5fbcdfu); return;
}
__attribute__((noinline)) void fn_005fbcdf(X86 *RECOMP_CTX c) {
    {   /* 005fbcdf ADD ESP,0x4 */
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
    c->eip = 0x5fbcdfu; recomp_jump(c, 0x5fbce2u); return;
}
__attribute__((noinline)) void fn_005fbce2(X86 *RECOMP_CTX c) {
    {   /* 005fbce2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fbce3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fbce4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fbce6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 005fbce7 MOV ESP,EBP */
    {   /* 005fbce9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fbcea RET 0x4 */
}
__attribute__((noinline)) void fn_005fbcf0(X86 *RECOMP_CTX c) {
    {   /* 005fbcf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fbcf1 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 005fbcf3 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 005fbcf6 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 005fbcf9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbcfa AND ECX,0xffdfffff */
        uint32_t r_ = (c->r[1] & 0xffdfffffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fbd00 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fbd02 CMP EAX,EDI */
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 005fbd04 MOV dword ptr [ESI + 0x8],ECX */
    if (!c->eflags_zf) { c->eip = 0x5fbd07u; recomp_jump(c, 0x5fbd58u); return; }  /* 005fbd07 JNE 0x5fbd58 */
    c->eip = 0x5fbd07u; recomp_jump(c, 0x5fbd09u); return;
}
__attribute__((noinline)) void fn_005fbd09(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 005fbd09 MOV EAX,dword ptr [ESI + 0x5c] */
    {   /* 005fbd0c CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x5fbd0eu; recomp_jump(c, 0x5fbd42u); return; }  /* 005fbd0e JE 0x5fbd42 */
    c->eip = 0x5fbd0eu; recomp_jump(c, 0x5fbd10u); return;
}
__attribute__((noinline)) void fn_005fbd10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x28u));  /* 005fbd10 MOV EAX,dword ptr [EAX + 0x28] */
    {   /* 005fbd13 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x5fbd15u; recomp_jump(c, 0x5fbd42u); return; }  /* 005fbd15 JE 0x5fbd42 */
    c->eip = 0x5fbd15u; recomp_jump(c, 0x5fbd17u); return;
}
__attribute__((noinline)) void fn_005fbd17(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005fbd17 MOV EAX,dword ptr [EAX + 0x8] */
    c->r[1] = c->r[0];  /* 005fbd1a MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0xbu);  /* 005fbd1c SHR ECX,0xb */
    {   /* 005fbd1f TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbd22u; recomp_jump(c, 0x5fbd42u); return; }  /* 005fbd22 JE 0x5fbd42 */
    c->eip = 0x5fbd22u; recomp_jump(c, 0x5fbd24u); return;
}
__attribute__((noinline)) void fn_005fbd24(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 005fbd24 SHR EAX,0x5 */
    {   /* 005fbd27 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbd29u; recomp_jump(c, 0x5fbd42u); return; }  /* 005fbd29 JE 0x5fbd42 */
    c->eip = 0x5fbd29u; recomp_jump(c, 0x5fbd2bu); return;
}
__attribute__((noinline)) void fn_005fbd2b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fbd2b MOV EDX,dword ptr [ESI] */
    {   /* 005fbd2d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fbd2f MOV ECX,ESI */
    {   /* 005fbd31 CALL dword ptr [EDX + 0x8c] */
        uint32_t t_ = rd32((c->r[2] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbd37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbd31u; recomp_jump(c, 0x5fbd37u); return;
}
__attribute__((noinline)) void fn_005fbd37(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 005fbd37 MOV EAX,dword ptr [ESI + 0x5c] */
    wr32((c->r[0] + 0x2cu), (uint32_t)(c->r[7]));  /* 005fbd3a MOV dword ptr [EAX + 0x2c],EDI */
    {   /* 005fbd3d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fbd3e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005fbd3f RET 0x8 */
}
__attribute__((noinline)) void fn_005fbd42(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005fbd42 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005fbd46 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[6] + 0x94u), (uint8_t)(0x1u));  /* 005fbd47 MOV byte ptr [ESI + 0x94],0x1 */
    wr32((c->r[6] + 0x98u), (uint32_t)(c->r[1]));  /* 005fbd4e MOV dword ptr [ESI + 0x98],ECX */
    {   /* 005fbd54 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005fbd55 RET 0x8 */
}
__attribute__((noinline)) void fn_005fbd58(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x78u));  /* 005fbd58 MOV EDX,dword ptr [ESI + 0x78] */
    {   /* 005fbd5b PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbd60 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fbd61 MOV ECX,ESI */
    {   /* 005fbd63 CALL 0x5fa230 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbd68u);
        recomp_call(c, 0x5fa230u);
    }
    c->eip = 0x5fbd63u; recomp_jump(c, 0x5fbd68u); return;
}
__attribute__((noinline)) void fn_005fbd68(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005fbd68 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005fbd6c MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005fbd70 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbd71 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fbd72 MOV ECX,ESI */
    {   /* 005fbd74 CALL 0x647340 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbd79u);
        recomp_call(c, 0x647340u);
    }
    c->eip = 0x5fbd74u; recomp_jump(c, 0x5fbd79u); return;
}
__attribute__((noinline)) void fn_005fbd79(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 005fbd79 MOV EAX,dword ptr [ESI + 0x5c] */
    {   /* 005fbd7c CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x5fbd7eu; recomp_jump(c, 0x5fbe87u); return; }  /* 005fbd7e JE 0x5fbe87 */
    c->eip = 0x5fbd7eu; recomp_jump(c, 0x5fbd84u); return;
}
__attribute__((noinline)) void fn_005fbd84(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 005fbd84 MOV ECX,dword ptr [EAX] */
    {   /* 005fbd86 CMP ECX,0x1 */
        uint32_t a_ = c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbd89u; recomp_jump(c, 0x5fbd93u); return; }  /* 005fbd89 JE 0x5fbd93 */
    c->eip = 0x5fbd89u; recomp_jump(c, 0x5fbd8bu); return;
}
__attribute__((noinline)) void fn_005fbd8b(X86 *RECOMP_CTX c) {
    {   /* 005fbd8b CMP ECX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x5fbd8du; recomp_jump(c, 0x5fbe87u); return; }  /* 005fbd8d JNE 0x5fbe87 */
    c->eip = 0x5fbd8du; recomp_jump(c, 0x5fbd93u); return;
}
__attribute__((noinline)) void fn_005fbd93(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad7800u);  /* 005fbd93 MOV EDX,dword ptr [0xad7800] */
    {   /* 005fbd99 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbd9a CMP byte ptr [EDX + 0x80],0x20 */
        uint32_t ad_ = (c->r[2] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x5fbda1u; recomp_jump(c, 0x5fbe33u); return; }  /* 005fbda1 JB 0x5fbe33 */
    c->eip = 0x5fbda1u; recomp_jump(c, 0x5fbda7u); return;
}
__attribute__((noinline)) void fn_005fbda7(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffff0000u) | ((rd16((c->r[0] + 0x2eu))) & 0xffffu);  /* 005fbda7 MOV BX,word ptr [EAX + 0x2e] */
    {   /* 005fbdab PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[5] & 0xffff0000u) | ((rd16((c->r[0] + 0x2cu))) & 0xffffu);  /* 005fbdac MOV BP,word ptr [EAX + 0x2c] */
    wr32((c->r[0] + 0x2cu), (uint32_t)(c->r[7]));  /* 005fbdb0 MOV dword ptr [EAX + 0x2c],EDI */
    c->r[2] = rd32((c->r[6] + 0x5cu));  /* 005fbdb3 MOV EDX,dword ptr [ESI + 0x5c] */
    c->r[0] = rd32((c->r[2] + 0x28u));  /* 005fbdb6 MOV EAX,dword ptr [EDX + 0x28] */
    {   /* 005fbdb9 CMP ECX,EDI */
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
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005fbdbb SETE CL */
    {   /* 005fbdbe CMP EAX,EDI */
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
    wr8((c->r[4] + 0x14u), (uint8_t)((uint8_t)c->r[1]));  /* 005fbdc0 MOV byte ptr [ESP + 0x14],CL */
    if (c->eflags_zf) { c->eip = 0x5fbdc4u; recomp_jump(c, 0x5fbe32u); return; }  /* 005fbdc4 JE 0x5fbe32 */
    c->eip = 0x5fbdc4u; recomp_jump(c, 0x5fbdc6u); return;
}
__attribute__((noinline)) void fn_005fbdc6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 005fbdc6 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[0] + 0x3cu));  /* 005fbdca MOV EAX,dword ptr [EAX + 0x3c] */
    {   /* 005fbdcd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbdcf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbdd0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbdd1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbdd2 CALL 0x479980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbdd7u);
        recomp_call(c, 0x479980u);
    }
    c->eip = 0x5fbdd2u; recomp_jump(c, 0x5fbdd7u); return;
}
bool unit_005fb43e(X86* c, uint32_t va) {
    switch (va) {
    case 0x5fb43e: fn_005fb43e(c); return true;
    case 0x5fb44b: fn_005fb44b(c); return true;
    case 0x5fb452: fn_005fb452(c); return true;
    case 0x5fb458: fn_005fb458(c); return true;
    case 0x5fb465: fn_005fb465(c); return true;
    case 0x5fb46c: fn_005fb46c(c); return true;
    case 0x5fb477: fn_005fb477(c); return true;
    case 0x5fb48d: fn_005fb48d(c); return true;
    case 0x5fb4d6: fn_005fb4d6(c); return true;
    case 0x5fb4de: fn_005fb4de(c); return true;
    case 0x5fb4f4: fn_005fb4f4(c); return true;
    case 0x5fb4f7: fn_005fb4f7(c); return true;
    case 0x5fb502: fn_005fb502(c); return true;
    case 0x5fb50b: fn_005fb50b(c); return true;
    case 0x5fb51b: fn_005fb51b(c); return true;
    case 0x5fb526: fn_005fb526(c); return true;
    case 0x5fb536: fn_005fb536(c); return true;
    case 0x5fb546: fn_005fb546(c); return true;
    case 0x5fb550: fn_005fb550(c); return true;
    case 0x5fb55a: fn_005fb55a(c); return true;
    case 0x5fb566: fn_005fb566(c); return true;
    case 0x5fb570: fn_005fb570(c); return true;
    case 0x5fb580: fn_005fb580(c); return true;
    case 0x5fb590: fn_005fb590(c); return true;
    case 0x5fb59a: fn_005fb59a(c); return true;
    case 0x5fb5a4: fn_005fb5a4(c); return true;
    case 0x5fb5b0: fn_005fb5b0(c); return true;
    case 0x5fb5ba: fn_005fb5ba(c); return true;
    case 0x5fb5ca: fn_005fb5ca(c); return true;
    case 0x5fb5da: fn_005fb5da(c); return true;
    case 0x5fb5e4: fn_005fb5e4(c); return true;
    case 0x5fb5ee: fn_005fb5ee(c); return true;
    case 0x5fb5fa: fn_005fb5fa(c); return true;
    case 0x5fb60b: fn_005fb60b(c); return true;
    case 0x5fb61c: fn_005fb61c(c); return true;
    case 0x5fb623: fn_005fb623(c); return true;
    case 0x5fb627: fn_005fb627(c); return true;
    case 0x5fb62e: fn_005fb62e(c); return true;
    case 0x5fb632: fn_005fb632(c); return true;
    case 0x5fb637: fn_005fb637(c); return true;
    case 0x5fb639: fn_005fb639(c); return true;
    case 0x5fb63d: fn_005fb63d(c); return true;
    case 0x5fb643: fn_005fb643(c); return true;
    case 0x5fb647: fn_005fb647(c); return true;
    case 0x5fb64e: fn_005fb64e(c); return true;
    case 0x5fb65a: fn_005fb65a(c); return true;
    case 0x5fb65d: fn_005fb65d(c); return true;
    case 0x5fb664: fn_005fb664(c); return true;
    case 0x5fb66b: fn_005fb66b(c); return true;
    case 0x5fb689: fn_005fb689(c); return true;
    case 0x5fb6c2: fn_005fb6c2(c); return true;
    case 0x5fb6cb: fn_005fb6cb(c); return true;
    case 0x5fb6d9: fn_005fb6d9(c); return true;
    case 0x5fb6e6: fn_005fb6e6(c); return true;
    case 0x5fb6f2: fn_005fb6f2(c); return true;
    case 0x5fb6fd: fn_005fb6fd(c); return true;
    case 0x5fb702: fn_005fb702(c); return true;
    case 0x5fb70b: fn_005fb70b(c); return true;
    case 0x5fb746: fn_005fb746(c); return true;
    case 0x5fb766: fn_005fb766(c); return true;
    case 0x5fb789: fn_005fb789(c); return true;
    case 0x5fb797: fn_005fb797(c); return true;
    case 0x5fb7b6: fn_005fb7b6(c); return true;
    case 0x5fb7ca: fn_005fb7ca(c); return true;
    case 0x5fb7de: fn_005fb7de(c); return true;
    case 0x5fb7f8: fn_005fb7f8(c); return true;
    case 0x5fb800: fn_005fb800(c); return true;
    case 0x5fb807: fn_005fb807(c); return true;
    case 0x5fb850: fn_005fb850(c); return true;
    case 0x5fb865: fn_005fb865(c); return true;
    case 0x5fb88c: fn_005fb88c(c); return true;
    case 0x5fb950: fn_005fb950(c); return true;
    case 0x5fb958: fn_005fb958(c); return true;
    case 0x5fb95f: fn_005fb95f(c); return true;
    case 0x5fb963: fn_005fb963(c); return true;
    case 0x5fb96a: fn_005fb96a(c); return true;
    case 0x5fb971: fn_005fb971(c); return true;
    case 0x5fb973: fn_005fb973(c); return true;
    case 0x5fb978: fn_005fb978(c); return true;
    case 0x5fb99d: fn_005fb99d(c); return true;
    case 0x5fb9a7: fn_005fb9a7(c); return true;
    case 0x5fb9ab: fn_005fb9ab(c); return true;
    case 0x5fb9de: fn_005fb9de(c); return true;
    case 0x5fb9f3: fn_005fb9f3(c); return true;
    case 0x5fba0b: fn_005fba0b(c); return true;
    case 0x5fba1c: fn_005fba1c(c); return true;
    case 0x5fba1f: fn_005fba1f(c); return true;
    case 0x5fba2e: fn_005fba2e(c); return true;
    case 0x5fba35: fn_005fba35(c); return true;
    case 0x5fba43: fn_005fba43(c); return true;
    case 0x5fba4f: fn_005fba4f(c); return true;
    case 0x5fbaa1: fn_005fbaa1(c); return true;
    case 0x5fbaa8: fn_005fbaa8(c); return true;
    case 0x5fbab0: fn_005fbab0(c); return true;
    case 0x5fbab4: fn_005fbab4(c); return true;
    case 0x5fbac2: fn_005fbac2(c); return true;
    case 0x5fbac9: fn_005fbac9(c); return true;
    case 0x5fbad4: fn_005fbad4(c); return true;
    case 0x5fbadb: fn_005fbadb(c); return true;
    case 0x5fbae8: fn_005fbae8(c); return true;
    case 0x5fbaf5: fn_005fbaf5(c); return true;
    case 0x5fbaff: fn_005fbaff(c); return true;
    case 0x5fbb0b: fn_005fbb0b(c); return true;
    case 0x5fbb15: fn_005fbb15(c); return true;
    case 0x5fbb24: fn_005fbb24(c); return true;
    case 0x5fbb32: fn_005fbb32(c); return true;
    case 0x5fbb3c: fn_005fbb3c(c); return true;
    case 0x5fbb48: fn_005fbb48(c); return true;
    case 0x5fbb52: fn_005fbb52(c); return true;
    case 0x5fbb61: fn_005fbb61(c); return true;
    case 0x5fbb6f: fn_005fbb6f(c); return true;
    case 0x5fbb79: fn_005fbb79(c); return true;
    case 0x5fbb85: fn_005fbb85(c); return true;
    case 0x5fbb8c: fn_005fbb8c(c); return true;
    case 0x5fbb93: fn_005fbb93(c); return true;
    case 0x5fbbd0: fn_005fbbd0(c); return true;
    case 0x5fbbe6: fn_005fbbe6(c); return true;
    case 0x5fbbf4: fn_005fbbf4(c); return true;
    case 0x5fbbfd: fn_005fbbfd(c); return true;
    case 0x5fbc08: fn_005fbc08(c); return true;
    case 0x5fbc1b: fn_005fbc1b(c); return true;
    case 0x5fbc21: fn_005fbc21(c); return true;
    case 0x5fbc28: fn_005fbc28(c); return true;
    case 0x5fbc2f: fn_005fbc2f(c); return true;
    case 0x5fbc34: fn_005fbc34(c); return true;
    case 0x5fbc39: fn_005fbc39(c); return true;
    case 0x5fbc3b: fn_005fbc3b(c); return true;
    case 0x5fbc47: fn_005fbc47(c); return true;
    case 0x5fbc4e: fn_005fbc4e(c); return true;
    case 0x5fbc53: fn_005fbc53(c); return true;
    case 0x5fbc58: fn_005fbc58(c); return true;
    case 0x5fbc5a: fn_005fbc5a(c); return true;
    case 0x5fbc62: fn_005fbc62(c); return true;
    case 0x5fbc68: fn_005fbc68(c); return true;
    case 0x5fbc6f: fn_005fbc6f(c); return true;
    case 0x5fbc76: fn_005fbc76(c); return true;
    case 0x5fbc7b: fn_005fbc7b(c); return true;
    case 0x5fbc7e: fn_005fbc7e(c); return true;
    case 0x5fbc88: fn_005fbc88(c); return true;
    case 0x5fbc93: fn_005fbc93(c); return true;
    case 0x5fbc9a: fn_005fbc9a(c); return true;
    case 0x5fbca7: fn_005fbca7(c); return true;
    case 0x5fbcb6: fn_005fbcb6(c); return true;
    case 0x5fbcc7: fn_005fbcc7(c); return true;
    case 0x5fbcca: fn_005fbcca(c); return true;
    case 0x5fbcd5: fn_005fbcd5(c); return true;
    case 0x5fbcdf: fn_005fbcdf(c); return true;
    case 0x5fbce2: fn_005fbce2(c); return true;
    case 0x5fbcf0: fn_005fbcf0(c); return true;
    case 0x5fbd09: fn_005fbd09(c); return true;
    case 0x5fbd10: fn_005fbd10(c); return true;
    case 0x5fbd17: fn_005fbd17(c); return true;
    case 0x5fbd24: fn_005fbd24(c); return true;
    case 0x5fbd2b: fn_005fbd2b(c); return true;
    case 0x5fbd37: fn_005fbd37(c); return true;
    case 0x5fbd42: fn_005fbd42(c); return true;
    case 0x5fbd58: fn_005fbd58(c); return true;
    case 0x5fbd68: fn_005fbd68(c); return true;
    case 0x5fbd79: fn_005fbd79(c); return true;
    case 0x5fbd84: fn_005fbd84(c); return true;
    case 0x5fbd8b: fn_005fbd8b(c); return true;
    case 0x5fbd93: fn_005fbd93(c); return true;
    case 0x5fbda7: fn_005fbda7(c); return true;
    case 0x5fbdc6: fn_005fbdc6(c); return true;
    default: return false;
    }
}
