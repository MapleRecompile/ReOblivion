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
__attribute__((noinline)) void fn_0048f4d4(X86 *RECOMP_CTX c) {
    {   /* 0048f4d4 NEG AL */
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
    {   /* 0048f4d6 SBB EAX,EAX */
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
    {   /* 0048f4d8 AND EAX,EBP */
        uint32_t r_ = (c->r[0] & c->r[5]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0048f4da MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_zf) { c->eip = 0x48f4deu; recomp_jump(c, 0x48f567u); return; }  /* 0048f4de JE 0x48f567 */
    c->eip = 0x48f4deu; recomp_jump(c, 0x48f4e4u); return;
}
__attribute__((noinline)) void fn_0048f4e4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb48a2cu);  /* 0048f4e4 MOV EAX,dword ptr [0xb48a2c] */
    {   /* 0048f4e9 CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x48f4ebu; recomp_jump(c, 0x48f548u); return; }  /* 0048f4eb JNE 0x48f548 */
    c->eip = 0x48f4ebu; recomp_jump(c, 0x48f4edu); return;
}
__attribute__((noinline)) void fn_0048f4ed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2f0u));  /* 0048f4ed MOV ECX,dword ptr [ESP + 0x2f0] */
    {   /* 0048f4f4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f4f5 CALL 0x4d1b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f4fau);
        recomp_call(c, 0x4d1b60u);
    }
    c->eip = 0x48f4f5u; recomp_jump(c, 0x48f4fau); return;
}
__attribute__((noinline)) void fn_0048f4fa(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0048f4fa MOV EDI,EAX */
    {   /* 0048f4fc ADD ESP,0x4 */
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
    {   /* 0048f4ff TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f501u; recomp_jump(c, 0x48f543u); return; }  /* 0048f501 JE 0x48f543 */
    c->eip = 0x48f501u; recomp_jump(c, 0x48f503u); return;
}
__attribute__((noinline)) void fn_0048f503(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0048f503 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0048f505 MOV ECX,EDI */
    {   /* 0048f507 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f50du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f507u; recomp_jump(c, 0x48f50du); return;
}
__attribute__((noinline)) void fn_0048f50d(X86 *RECOMP_CTX c) {
    {   /* 0048f50d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f50fu; recomp_jump(c, 0x48f543u); return; }  /* 0048f50f JE 0x48f543 */
    c->eip = 0x48f50fu; recomp_jump(c, 0x48f511u); return;
}
__attribute__((noinline)) void fn_0048f511(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0048f511 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0048f513 MOV ECX,EDI */
    {   /* 0048f515 CALL dword ptr [EAX + 0x380] */
        uint32_t t_ = rd32((c->r[0] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f51bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f515u; recomp_jump(c, 0x48f51bu); return;
}
__attribute__((noinline)) void fn_0048f51b(X86 *RECOMP_CTX c) {
    {   /* 0048f51b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f51du; recomp_jump(c, 0x48f543u); return; }  /* 0048f51d JE 0x48f543 */
    c->eip = 0x48f51du; recomp_jump(c, 0x48f51fu); return;
}
__attribute__((noinline)) void fn_0048f51f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0048f51f MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0048f521 MOV ECX,EDI */
    {   /* 0048f523 CALL dword ptr [EDX + 0x380] */
        uint32_t t_ = rd32((c->r[2] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f529u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f523u; recomp_jump(c, 0x48f529u); return;
}
__attribute__((noinline)) void fn_0048f529(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0048f529 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0048f52b MOV ECX,EAX */
    {   /* 0048f52d CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f533u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f52du; recomp_jump(c, 0x48f533u); return;
}
__attribute__((noinline)) void fn_0048f533(X86 *RECOMP_CTX c) {
    {   /* 0048f533 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f535u; recomp_jump(c, 0x48f543u); return; }  /* 0048f535 JE 0x48f543 */
    c->eip = 0x48f535u; recomp_jump(c, 0x48f537u); return;
}
__attribute__((noinline)) void fn_0048f537(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x98u));  /* 0048f537 MOV EAX,dword ptr [EAX + 0x98] */
    c->eip = 0x48f53du; recomp_jump(c, 0x48f548u); return;  /* 0048f53d JMP 0x48f548 */
}
__attribute__((noinline)) void fn_0048f53f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0048f53f MOV AL,0x1 */
    c->eip = 0x48f541u; recomp_jump(c, 0x48f4d4u); return;  /* 0048f541 JMP 0x48f4d4 */
}
__attribute__((noinline)) void fn_0048f543(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb48a2cu);  /* 0048f543 MOV EAX,dword ptr [0xb48a2c] */
    c->eip = 0x48f543u; recomp_jump(c, 0x48f548u); return;
}
__attribute__((noinline)) void fn_0048f548(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0048f548 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(0xb48a30u, (uint32_t)(c->r[0]));  /* 0048f54c MOV dword ptr [0xb48a30],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0048f551 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0048f555 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xb48a2cu, (uint32_t)(c->r[0]));  /* 0048f556 MOV dword ptr [0xb48a2c],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0048f55b MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0048f55f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f560 CALL 0x48ec70 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f565u);
        recomp_call(c, 0x48ec70u);
    }
    c->eip = 0x48f560u; recomp_jump(c, 0x48f565u); return;
}
__attribute__((noinline)) void fn_0048f565(X86 *RECOMP_CTX c) {
    c->eip = 0x48f565u; recomp_jump(c, 0x48f59eu); return;  /* 0048f565 JMP 0x48f59e */
}
__attribute__((noinline)) void fn_0048f567(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0048f567 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0048f56a MOV ECX,EBP */
    {   /* 0048f56c CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f56fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f56cu; recomp_jump(c, 0x48f56fu); return;
}
__attribute__((noinline)) void fn_0048f56f(X86 *RECOMP_CTX c) {
    {   /* 0048f56f CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x48f571u; recomp_jump(c, 0x48f585u); return; }  /* 0048f571 JE 0x48f585 */
    c->eip = 0x48f571u; recomp_jump(c, 0x48f573u); return;
}
__attribute__((noinline)) void fn_0048f573(X86 *RECOMP_CTX c) {
    {   /* 0048f573 CMP EAX,0xb48b94 */
        uint32_t a_ = c->r[0], b_ = 0xb48b94u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f578u; recomp_jump(c, 0x48f783u); return; }  /* 0048f578 JE 0x48f783 */
    c->eip = 0x48f578u; recomp_jump(c, 0x48f57eu); return;
}
__attribute__((noinline)) void fn_0048f57e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0048f57e MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0048f581 CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x48f583u; recomp_jump(c, 0x48f573u); return; }  /* 0048f583 JNE 0x48f573 */
    c->eip = 0x48f583u; recomp_jump(c, 0x48f585u); return;
}
__attribute__((noinline)) void fn_0048f585(X86 *RECOMP_CTX c) {
    {   /* 0048f585 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x48f585u; recomp_jump(c, 0x48f587u); return;
}
__attribute__((noinline)) void fn_0048f587(X86 *RECOMP_CTX c) {
    {   /* 0048f587 NEG AL */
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
    {   /* 0048f589 SBB EAX,EAX */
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
    {   /* 0048f58b AND EAX,EBP */
        uint32_t r_ = (c->r[0] & c->r[5]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f58du; recomp_jump(c, 0x48f59eu); return; }  /* 0048f58d JE 0x48f59e */
    c->eip = 0x48f58du; recomp_jump(c, 0x48f58fu); return;
}
__attribute__((noinline)) void fn_0048f58f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0048f58f MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0048f593 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0048f594 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0048f598 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f599 CALL 0x48ed90 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f59eu);
        recomp_call(c, 0x48ed90u);
    }
    c->eip = 0x48f599u; recomp_jump(c, 0x48f59eu); return;
}
__attribute__((noinline)) void fn_0048f59e(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x34u));  /* 0048f59e MOV EBP,dword ptr [EBP + 0x34] */
    {   /* 0048f5a1 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48f5a3u; recomp_jump(c, 0x48f3f0u); return; }  /* 0048f5a3 JNE 0x48f3f0 */
    c->eip = 0x48f5a3u; recomp_jump(c, 0x48f5a9u); return;
}
__attribute__((noinline)) void fn_0048f5a9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x2f0u));  /* 0048f5a9 MOV EDI,dword ptr [ESP + 0x2f0] */
    c->r[1] = rd32((c->r[4] + 0x2ecu));  /* 0048f5b0 MOV ECX,dword ptr [ESP + 0x2ec] */
    {   /* 0048f5b7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f5b8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0048f5b9 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0048f5bd CALL 0x48e110 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f5c2u);
        recomp_call(c, 0x48e110u);
    }
    c->eip = 0x48f5bdu; recomp_jump(c, 0x48f5c2u); return;
}
__attribute__((noinline)) void fn_0048f5c2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x18cu));  /* 0048f5c2 MOV EAX,dword ptr [EDI + 0x18c] */
    {   /* 0048f5c8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f5cau; recomp_jump(c, 0x48f6f1u); return; }  /* 0048f5ca JE 0x48f6f1 */
    c->eip = 0x48f5cau; recomp_jump(c, 0x48f5d0u); return;
}
__attribute__((noinline)) void fn_0048f5d0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2ecu));  /* 0048f5d0 MOV EDX,dword ptr [ESP + 0x2ec] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0048f5d7 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = 0x5u;  /* 0048f5db MOV EAX,0x5 */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0048f5e0 MOV dword ptr [ESP + 0x38],EAX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0048f5e4 MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = (c->r[4] + 0x18u);  /* 0048f5e8 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0048f5ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f5ed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 0048f5ef MOV dword ptr [ESP + 0x20],EDX */
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 0048f5f3 MOV EDX,dword ptr [ECX + 0xc] */
    {   /* 0048f5f6 PUSH 0x1100 */
        uint32_t v_ = 0x1100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f5fb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x9f99ecu));  /* 0048f5fc MOV dword ptr [ESP + 0x40],0x9f99ec */
    {   /* 0048f604 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x48f606u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f604u; recomp_jump(c, 0x48f606u); return;
}
__attribute__((noinline)) void fn_0048f606(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0048f606 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = c->r[7];  /* 0048f60a MOV EAX,EDI */
    c->r[5] = rd32((c->r[0] + 0x184u));  /* 0048f60c MOV EBP,dword ptr [EAX + 0x184] */
    {   /* 0048f612 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f614u; recomp_jump(c, 0x48f6f1u); return; }  /* 0048f614 JE 0x48f6f1 */
    c->eip = 0x48f614u; recomp_jump(c, 0x48f61au); return;
}
__attribute__((noinline)) void fn_0048f61a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0048f61a LEA EBX,dword ptr [EBX] */
    c->eip = 0x48f61au; recomp_jump(c, 0x48f620u); return;
}
__attribute__((noinline)) void fn_0048f620(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0048f620 MOV EDI,dword ptr [EBP + 0x8] */
    c->r[2] = rd32(c->r[7]);  /* 0048f623 MOV EDX,dword ptr [EDI] */
    c->r[0] = (c->r[5] + 0x8u);  /* 0048f625 LEA EAX,dword ptr [EBP + 0x8] */
    c->r[5] = rd32(c->r[5]);  /* 0048f628 MOV EBP,dword ptr [EBP] */
    c->r[1] = c->r[7];  /* 0048f62b MOV ECX,EDI */
    {   /* 0048f62d CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f630u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f62du; recomp_jump(c, 0x48f630u); return;
}
__attribute__((noinline)) void fn_0048f630(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0048f630 MOV EAX,dword ptr [EAX] */
    {   /* 0048f632 PUSH 0x3f */
        uint32_t v_ = 0x3fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f634 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x58u);  /* 0048f635 LEA ECX,dword ptr [ESP + 0x58] */
    {   /* 0048f639 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f63a CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f63fu);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x48f63au; recomp_jump(c, 0x48f63fu); return;
}
__attribute__((noinline)) void fn_0048f63f(X86 *RECOMP_CTX c) {
    {   /* 0048f63f ADD ESP,0xc */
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
    c->r[0] = 0x6u;  /* 0048f642 MOV EAX,0x6 */
    c->r[1] = (c->r[4] + 0x18u);  /* 0048f647 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0048f64b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x54u);  /* 0048f64c LEA EDX,dword ptr [ESP + 0x54] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0048f650 MOV dword ptr [ESP + 0x3c],EAX */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 0048f654 MOV dword ptr [ESP + 0x40],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0048f658 MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 0048f65c MOV dword ptr [ESP + 0x34],EDX */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0048f660 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0048f664 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0048f666 MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 0048f66a MOV EAX,dword ptr [EDX + 0xc] */
    {   /* 0048f66d PUSH 0x1100 */
        uint32_t v_ = 0x1100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f672 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x9fu), (uint8_t)(0x0u));  /* 0048f673 MOV byte ptr [ESP + 0x9f],0x0 */
    {   /* 0048f67b CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x48f67du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f67bu; recomp_jump(c, 0x48f67du); return;
}
__attribute__((noinline)) void fn_0048f67d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0048f67d MOV dword ptr [ESP + 0x18],EAX */
    c->r[2] = rd32(c->r[7]);  /* 0048f681 MOV EDX,dword ptr [EDI] */
    {   /* 0048f683 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0048f684 MOV ECX,EDI */
    {   /* 0048f686 CALL dword ptr [EDX + 0x30] */
        uint32_t t_ = rd32((c->r[2] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f689u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f686u; recomp_jump(c, 0x48f689u); return;
}
__attribute__((noinline)) void fn_0048f689(X86 *RECOMP_CTX c) {
    {   /* 0048f689 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048f68b CMP word ptr [ESI + 0xa],DI */
        uint32_t ad_ = (c->r[6] + 0xau);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x48f68fu; recomp_jump(c, 0x48f6c7u); return; }  /* 0048f68f JBE 0x48f6c7 */
    c->eip = 0x48f68fu; recomp_jump(c, 0x48f691u); return;
}
__attribute__((noinline)) void fn_0048f691(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0048f691 MOV EAX,dword ptr [ESI + 0x4] */
    c->r[1] = rd32((c->r[0] + c->r[7] * 4u));  /* 0048f694 MOV ECX,dword ptr [EAX + EDI*0x4] */
    c->r[0] = 0x6u;  /* 0048f697 MOV EAX,0x6 */
    c->r[2] = (c->r[4] + 0x18u);  /* 0048f69c LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0048f6a0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0048f6a1 MOV dword ptr [ESP + 0x3c],EAX */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 0048f6a5 MOV dword ptr [ESP + 0x40],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0048f6a9 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0048f6ad PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 0048f6af MOV dword ptr [ESP + 0x38],ECX */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0048f6b3 MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 0048f6b6 PUSH 0x1100 */
        uint32_t v_ = 0x1100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f6bb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f6bc CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x48f6beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f6bcu; recomp_jump(c, 0x48f6beu); return;
}
__attribute__((noinline)) void fn_0048f6be(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0048f6be MOVZX EDX,word ptr [ESI + 0xa] */
    {   /* 0048f6c2 INC EDI */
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
    {   /* 0048f6c3 CMP EDI,EDX */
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
    if (c->eflags_cf) { c->eip = 0x48f6c5u; recomp_jump(c, 0x48f691u); return; }  /* 0048f6c5 JB 0x48f691 */
    c->eip = 0x48f6c5u; recomp_jump(c, 0x48f6c7u); return;
}
__attribute__((noinline)) void fn_0048f6c7(X86 *RECOMP_CTX c) {
    {   /* 0048f6c7 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048f6c9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048f6cb CMP word ptr [ESI + 0xa],CX */
        uint32_t ad_ = (c->r[6] + 0xau);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x48f6cfu; recomp_jump(c, 0x48f6e1u); return; }  /* 0048f6cf JBE 0x48f6e1 */
    c->eip = 0x48f6cfu; recomp_jump(c, 0x48f6d1u); return;
}
__attribute__((noinline)) void fn_0048f6d1(X86 *RECOMP_CTX c) {
L_0048f6d1: ;
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0048f6d1 MOV EDI,dword ptr [ESI + 0x4] */
    c->r[2] = (uint32_t)((uint16_t)c->r[0]);  /* 0048f6d4 MOVZX EDX,AX */
    {   /* 0048f6d7 INC EAX */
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
    wr32((c->r[7] + c->r[2] * 4u), (uint32_t)(c->r[1]));  /* 0048f6d8 MOV dword ptr [EDI + EDX*0x4],ECX */
    {   /* 0048f6db CMP AX,word ptr [ESI + 0xa] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[6] + 0xau));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { recomp_jump(c, 0x0048f6d1u); }  /* 0048f6df JB 0x48f6d1 */
    c->eip = 0x48f6dfu; recomp_jump(c, 0x48f6e1u); return;
}
__attribute__((noinline)) void fn_0048f6e1(X86 *RECOMP_CTX c) {
    {   /* 0048f6e1 CMP EBP,ECX */
        uint32_t a_ = c->r[5], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[1]));  /* 0048f6e3 MOV word ptr [ESI + 0xa],CX */
    wr16((c->r[6] + 0xcu), (uint16_t)((uint16_t)c->r[1]));  /* 0048f6e7 MOV word ptr [ESI + 0xc],CX */
    if (!c->eflags_zf) { c->eip = 0x48f6ebu; recomp_jump(c, 0x48f620u); return; }  /* 0048f6eb JNE 0x48f620 */
    c->eip = 0x48f6ebu; recomp_jump(c, 0x48f6f1u); return;
}
__attribute__((noinline)) void fn_0048f6f1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x2f0u));  /* 0048f6f1 MOV EDI,dword ptr [ESP + 0x2f0] */
    c->r[0] = rd32((c->r[7] + 0x190u));  /* 0048f6f8 MOV EAX,dword ptr [EDI + 0x190] */
    {   /* 0048f6fe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0048f700 MOV EBP,dword ptr [ESP + 0x10] */
    c->r[3] = rd32((c->r[4] + 0x2ecu));  /* 0048f704 MOV EBX,dword ptr [ESP + 0x2ec] */
    if (c->eflags_zf) { c->eip = 0x48f70bu; recomp_jump(c, 0x48f716u); return; }  /* 0048f70b JE 0x48f716 */
    c->eip = 0x48f70bu; recomp_jump(c, 0x48f70du); return;
}
__attribute__((noinline)) void fn_0048f70d(X86 *RECOMP_CTX c) {
    {   /* 0048f70d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f70e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0048f70f MOV ECX,EBP */
    {   /* 0048f711 CALL 0x48eea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f716u);
        recomp_call(c, 0x48eea0u);
    }
    c->eip = 0x48f711u; recomp_jump(c, 0x48f716u); return;
}
__attribute__((noinline)) void fn_0048f716(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0048f716 MOV EAX,dword ptr [ESI] */
    {   /* 0048f718 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0048f71a MOV ECX,ESI */
    {   /* 0048f71c CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x48f71eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f71cu; recomp_jump(c, 0x48f71eu); return;
}
__attribute__((noinline)) void fn_0048f71e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0048f71e MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0048f720 MOV ECX,EDI */
    {   /* 0048f722 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f725u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f722u; recomp_jump(c, 0x48f725u); return;
}
__attribute__((noinline)) void fn_0048f725(X86 *RECOMP_CTX c) {
    {   /* 0048f725 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f727u; recomp_jump(c, 0x48f75cu); return; }  /* 0048f727 JE 0x48f75c */
    c->eip = 0x48f727u; recomp_jump(c, 0x48f729u); return;
}
__attribute__((noinline)) void fn_0048f729(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x20au)));  /* 0048f729 MOVZX EAX,word ptr [EDI + 0x20a] */
    {   /* 0048f730 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048f732 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x48f734u; recomp_jump(c, 0x48f75cu); return; }  /* 0048f734 JBE 0x48f75c */
    c->eip = 0x48f734u; recomp_jump(c, 0x48f736u); return;
}
__attribute__((noinline)) void fn_0048f736(X86 *RECOMP_CTX c) {
    {   /* 0048f736 CMP EAX,ESI */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x48f738u; recomp_jump(c, 0x48f750u); return; }  /* 0048f738 JBE 0x48f750 */
    c->eip = 0x48f738u; recomp_jump(c, 0x48f73au); return;
}
__attribute__((noinline)) void fn_0048f73a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x204u));  /* 0048f73a MOV EAX,dword ptr [EDI + 0x204] */
    c->r[0] = rd32((c->r[0] + c->r[6] * 4u));  /* 0048f740 MOV EAX,dword ptr [EAX + ESI*0x4] */
    {   /* 0048f743 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f745u; recomp_jump(c, 0x48f750u); return; }  /* 0048f745 JE 0x48f750 */
    c->eip = 0x48f745u; recomp_jump(c, 0x48f747u); return;
}
__attribute__((noinline)) void fn_0048f747(X86 *RECOMP_CTX c) {
    {   /* 0048f747 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f748 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0048f749 MOV ECX,EBP */
    {   /* 0048f74b CALL 0x48f0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f750u);
        recomp_call(c, 0x48f0c0u);
    }
    c->eip = 0x48f74bu; recomp_jump(c, 0x48f750u); return;
}
__attribute__((noinline)) void fn_0048f750(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x20au)));  /* 0048f750 MOVZX EAX,word ptr [EDI + 0x20a] */
    {   /* 0048f757 INC ESI */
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
    {   /* 0048f758 CMP EAX,ESI */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x48f75au; recomp_jump(c, 0x48f73au); return; }  /* 0048f75a JA 0x48f73a */
    c->eip = 0x48f75au; recomp_jump(c, 0x48f75cu); return;
}
__attribute__((noinline)) void fn_0048f75c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2dcu));  /* 0048f75c MOV ECX,dword ptr [ESP + 0x2dc] */
    {   /* 0048f763 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048f764 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0048f765 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0048f766 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x2ccu));  /* 0048f76d MOV ECX,dword ptr [ESP + 0x2cc] */
    {   /* 0048f774 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0048f775 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x48f77au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x48f775u; recomp_jump(c, 0x48f77au); return;
}
__attribute__((noinline)) void fn_0048f77a(X86 *RECOMP_CTX c) {
    {   /* 0048f77a ADD ESP,0x2d8 */
        uint32_t a_ = c->r[4], b_ = 0x2d8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0048f780 RET 0x8 */
}
__attribute__((noinline)) void fn_0048f783(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0048f783 MOV AL,0x1 */
    c->eip = 0x48f785u; recomp_jump(c, 0x48f587u); return;  /* 0048f785 JMP 0x48f587 */
}
__attribute__((noinline)) void fn_0048f790(X86 *RECOMP_CTX c) {
    {   /* 0048f790 SUB ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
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
    {   /* 0048f793 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0x9eb244u);  /* 0048f794 MOV EBX,dword ptr [0x9eb244] */
    {   /* 0048f79a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f79b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0048f79c MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0048f79e MOV EAX,dword ptr [ESI + 0x14] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0048f7a1 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0048f7a4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f7a5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f7a7 PUSH 0x1109 */
        uint32_t v_ = 0x1109u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f7ac PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f7ad CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x48f7afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f7adu; recomp_jump(c, 0x48f7afu); return;
}
__attribute__((noinline)) void fn_0048f7af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 0048f7af MOV EAX,dword ptr [ESP + 0x48] */
    {   /* 0048f7b3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffff0002u));  /* 0048f7b5 MOV dword ptr [ESP + 0x10],0xffff0002 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x27u));  /* 0048f7bd MOV dword ptr [ESP + 0x14],0x27 */
    wr32((c->r[4] + 0xcu), (uint32_t)(0xffff0000u));  /* 0048f7c5 MOV dword ptr [ESP + 0xc],0xffff0000 */
    if (c->eflags_zf) { c->eip = 0x48f7cdu; recomp_jump(c, 0x48f7d5u); return; }  /* 0048f7cd JE 0x48f7d5 */
    c->eip = 0x48f7cdu; recomp_jump(c, 0x48f7cfu); return;
}
__attribute__((noinline)) void fn_0048f7cf(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0048f7cf MOV dword ptr [ESP + 0x24],EAX */
    c->eip = 0x48f7d3u; recomp_jump(c, 0x48f7dcu); return;  /* 0048f7d3 JMP 0x48f7dc */
}
__attribute__((noinline)) void fn_0048f7d5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x1cu));  /* 0048f7d5 MOV EDX,dword ptr [ESI + 0x1c] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 0048f7d8 MOV dword ptr [ESP + 0x24],EDX */
    c->eip = 0x48f7d8u; recomp_jump(c, 0x48f7dcu); return;
}
__attribute__((noinline)) void fn_0048f7dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0048f7dc MOV ECX,dword ptr [ESI + 0xc] */
    c->r[7] = rd32((c->r[4] + 0x44u));  /* 0048f7df MOV EDI,dword ptr [ESP + 0x44] */
    c->r[0] = (c->r[4] + 0xcu);  /* 0048f7e3 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0048f7e7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f7e8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f7ea PUSH 0x1100 */
        uint32_t v_ = 0x1100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f7ef PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x0u));  /* 0048f7f0 MOV dword ptr [ESP + 0x3c],0x0 */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0048f7f8 MOV dword ptr [ESP + 0x40],0x0 */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 0048f800 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 0048f804 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x48f806u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f804u; recomp_jump(c, 0x48f806u); return;
}
__attribute__((noinline)) void fn_0048f806(X86 *RECOMP_CTX c) {
    {   /* 0048f806 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f807 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0048f808 MOV ECX,ESI */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0048f80a MOV dword ptr [ESI + 0x10],EAX */
    {   /* 0048f80d CALL 0x48f0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f812u);
        recomp_call(c, 0x48f0c0u);
    }
    c->eip = 0x48f80du; recomp_jump(c, 0x48f812u); return;
}
__attribute__((noinline)) void fn_0048f812(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0048f812 MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0048f815 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f817 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f818 CALL dword ptr [0x9eb280] */
        uint32_t t_ = rd32(0x9eb280u);
        c->r[4] -= 4; wr32(c->r[4], 0x48f81eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f818u; recomp_jump(c, 0x48f81eu); return;
}
__attribute__((noinline)) void fn_0048f81e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0048f81e MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0048f821 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f822 CALL dword ptr [0x9eb270] */
        uint32_t t_ = rd32(0x9eb270u);
        c->r[4] -= 4; wr32(c->r[4], 0x48f828u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f822u; recomp_jump(c, 0x48f828u); return;
}
__attribute__((noinline)) void fn_0048f828(X86 *RECOMP_CTX c) {
    {   /* 0048f828 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048f829 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0048f82a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0048f82b ADD ESP,0x34 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0048f82e RET 0x8 */
}
__attribute__((noinline)) void fn_0048f840(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0048f840 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0048f844 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0048f845 MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 0048f849 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0048f84a MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0048f84c MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0048f850 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0048f851 MOV EDI,dword ptr [ESP + 0x1c] */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0048f855 MOV dword ptr [ESI],EAX */
    c->r[0] = c->r[7];  /* 0048f857 MOV EAX,EDI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0048f859 MOV dword ptr [ESI + 0x4],ECX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[3]));  /* 0048f85c MOV dword ptr [ESI + 0x18],EBX */
    c->r[2] = (c->r[0] + 0x1u);  /* 0048f85f LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x48f85fu; recomp_jump(c, 0x48f862u); return;
}
__attribute__((noinline)) void fn_0048f862(X86 *RECOMP_CTX c) {
L_0048f862: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0048f862 MOV CL,byte ptr [EAX] */
    {   /* 0048f864 INC EAX */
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
    {   /* 0048f865 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0048f862u); }  /* 0048f867 JNE 0x48f862 */
    c->eip = 0x48f867u; recomp_jump(c, 0x48f869u); return;
}
__attribute__((noinline)) void fn_0048f869(X86 *RECOMP_CTX c) {
    {   /* 0048f869 SUB EAX,EDX */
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
    {   /* 0048f86b INC EAX */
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
    {   /* 0048f86c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f86d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f872u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x48f86du; recomp_jump(c, 0x48f872u); return;
}
__attribute__((noinline)) void fn_0048f872(X86 *RECOMP_CTX c) {
    {   /* 0048f872 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 0048f875 MOV dword ptr [ESI + 0x1c],EAX */
    c->r[1] = c->r[7];  /* 0048f878 MOV ECX,EDI */
    c->r[2] = c->r[0];  /* 0048f87a MOV EDX,EAX */
    c->r[4] = c->r[4];  /* 0048f87c LEA ESP,dword ptr [ESP] */
    c->eip = 0x48f87cu; recomp_jump(c, 0x48f880u); return;
}
__attribute__((noinline)) void fn_0048f880(X86 *RECOMP_CTX c) {
L_0048f880: ;
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0048f880 MOV AL,byte ptr [ECX] */
    {   /* 0048f882 INC ECX */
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
    wr8(c->r[2], (uint8_t)((uint8_t)c->r[0]));  /* 0048f883 MOV byte ptr [EDX],AL */
    {   /* 0048f885 INC EDX */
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
    {   /* 0048f886 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0048f880u); }  /* 0048f888 JNE 0x48f880 */
    c->eip = 0x48f888u; recomp_jump(c, 0x48f88au); return;
}
__attribute__((noinline)) void fn_0048f88a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0048f88a MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0048f88e MOV EAX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0048f892 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0048f896 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0048f897 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0048f89b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f89c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f89d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0048f89e MOV ECX,ESI */
    {   /* 0048f8a0 CALL 0x48e6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f8a5u);
        recomp_call(c, 0x48e6f0u);
    }
    c->eip = 0x48f8a0u; recomp_jump(c, 0x48f8a5u); return;
}
__attribute__((noinline)) void fn_0048f8a5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0048f8a5 MOV EAX,dword ptr [ESI] */
    {   /* 0048f8a7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f8a9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f8ab PUSH 0xff000000 */
        uint32_t v_ = 0xff000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f8b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f8b2 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f8b4 PUSH 0xb4 */
        uint32_t v_ = 0xb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f8b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f8ba CALL dword ptr [0x9eb024] */
        uint32_t t_ = rd32(0x9eb024u);
        c->r[4] -= 4; wr32(c->r[4], 0x48f8c0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f8bau; recomp_jump(c, 0x48f8c0u); return;
}
__attribute__((noinline)) void fn_0048f8c0(X86 *RECOMP_CTX c) {
    {   /* 0048f8c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f8c2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0048f8c3 MOV ECX,ESI */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0048f8c5 MOV dword ptr [ESI + 0x14],EAX */
    {   /* 0048f8c8 CALL 0x48f790 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f8cdu);
        recomp_call(c, 0x48f790u);
    }
    c->eip = 0x48f8c8u; recomp_jump(c, 0x48f8cdu); return;
}
__attribute__((noinline)) void fn_0048f8cd(X86 *RECOMP_CTX c) {
    {   /* 0048f8cd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0048f8ce MOV EAX,ESI */
    {   /* 0048f8d0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0048f8d1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 0048f8d2 RET 0x20 */
}
__attribute__((noinline)) void fn_0048f8e0(X86 *RECOMP_CTX c) {
    {   /* 0048f8e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0048f8e1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0048f8e5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f8e6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f8e7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0048f8e8 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 0048f8ea MOV EAX,dword ptr [ESI] */
    {   /* 0048f8ec PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f8ed CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f8f0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f8edu; recomp_jump(c, 0x48f8f0u); return;
}
__attribute__((noinline)) void fn_0048f8f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0048f8f0 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[5] = c->r[0];  /* 0048f8f3 MOV EBP,EAX */
    c->r[7] = rd32((c->r[1] + c->r[5] * 4u));  /* 0048f8f5 MOV EDI,dword ptr [ECX + EBP*0x4] */
    {   /* 0048f8f8 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f8fau; recomp_jump(c, 0x48f916u); return; }  /* 0048f8fa JE 0x48f916 */
    c->eip = 0x48f8fau; recomp_jump(c, 0x48f8fcu); return;
}
__attribute__((noinline)) void fn_0048f8fc(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0048f8fc LEA ESP,dword ptr [ESP] */
    c->eip = 0x48f8fcu; recomp_jump(c, 0x48f900u); return;
}
__attribute__((noinline)) void fn_0048f900(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0048f900 MOV EAX,dword ptr [EDI + 0x4] */
    c->r[2] = rd32(c->r[6]);  /* 0048f903 MOV EDX,dword ptr [ESI] */
    {   /* 0048f905 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f906 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0048f907 MOV ECX,ESI */
    {   /* 0048f909 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f90cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f909u; recomp_jump(c, 0x48f90cu); return;
}
__attribute__((noinline)) void fn_0048f90c(X86 *RECOMP_CTX c) {
    {   /* 0048f90c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48f90eu; recomp_jump(c, 0x48f94eu); return; }  /* 0048f90e JNE 0x48f94e */
    c->eip = 0x48f90eu; recomp_jump(c, 0x48f910u); return;
}
__attribute__((noinline)) void fn_0048f910(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 0048f910 MOV EDI,dword ptr [EDI] */
    {   /* 0048f912 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48f914u; recomp_jump(c, 0x48f900u); return; }  /* 0048f914 JNE 0x48f900 */
    c->eip = 0x48f914u; recomp_jump(c, 0x48f916u); return;
}
__attribute__((noinline)) void fn_0048f916(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0048f916 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0048f918 MOV ECX,ESI */
    {   /* 0048f91a CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f91du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f91au; recomp_jump(c, 0x48f91du); return;
}
__attribute__((noinline)) void fn_0048f91d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0048f91d MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32(c->r[6]);  /* 0048f921 MOV EDX,dword ptr [ESI] */
    c->r[7] = c->r[0];  /* 0048f923 MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0048f925 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0048f929 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f92a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f92b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f92c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0048f92d MOV ECX,ESI */
    {   /* 0048f92f CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x48f932u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f92fu; recomp_jump(c, 0x48f932u); return;
}
__attribute__((noinline)) void fn_0048f932(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0048f932 MOV EDX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[2] + c->r[5] * 4u));  /* 0048f935 MOV EAX,dword ptr [EDX + EBP*0x4] */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0048f938 MOV dword ptr [EDI],EAX */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0048f93a MOV ECX,dword ptr [ESI + 0x8] */
    wr32((c->r[1] + c->r[5] * 4u), (uint32_t)(c->r[7]));  /* 0048f93d MOV dword ptr [ECX + EBP*0x4],EDI */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0048f940 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0048f943 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048f944 INC EAX */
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
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0048f945 MOV dword ptr [ESI + 0xc],EAX */
    {   /* 0048f948 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0048f949 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0048f94a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0048f94b RET 0xc */
}
__attribute__((noinline)) void fn_0048f94e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0048f94e MOV EDX,dword ptr [ESI] */
    {   /* 0048f950 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0048f951 MOV ECX,ESI */
    {   /* 0048f953 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f956u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f953u; recomp_jump(c, 0x48f956u); return;
}
__attribute__((noinline)) void fn_0048f956(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0048f956 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0048f95a MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[6]);  /* 0048f95e MOV EAX,dword ptr [ESI] */
    {   /* 0048f960 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f961 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f962 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f963 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0048f964 MOV ECX,ESI */
    {   /* 0048f966 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x48f969u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f966u; recomp_jump(c, 0x48f969u); return;
}
__attribute__((noinline)) void fn_0048f969(X86 *RECOMP_CTX c) {
    {   /* 0048f969 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048f96a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0048f96b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0048f96c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0048f96d RET 0xc */
}
__attribute__((noinline)) void fn_0048f970(X86 *RECOMP_CTX c) {
    {   /* 0048f970 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0048f971 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0048f975 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f976 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0048f977 MOV EDI,ECX */
    c->r[0] = rd32(c->r[7]);  /* 0048f979 MOV EAX,dword ptr [EDI] */
    {   /* 0048f97b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f97c CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f97fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f97cu; recomp_jump(c, 0x48f97fu); return;
}
__attribute__((noinline)) void fn_0048f97f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0048f97f MOV ECX,dword ptr [EDI + 0x8] */
    c->r[6] = rd32((c->r[1] + c->r[0] * 4u));  /* 0048f982 MOV ESI,dword ptr [ECX + EAX*0x4] */
    {   /* 0048f985 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f987u; recomp_jump(c, 0x48f9a6u); return; }  /* 0048f987 JE 0x48f9a6 */
    c->eip = 0x48f987u; recomp_jump(c, 0x48f989u); return;
}
__attribute__((noinline)) void fn_0048f989(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0048f989 LEA ESP,dword ptr [ESP] */
    c->eip = 0x48f989u; recomp_jump(c, 0x48f990u); return;
}
__attribute__((noinline)) void fn_0048f990(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0048f990 MOV EAX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32(c->r[7]);  /* 0048f993 MOV EDX,dword ptr [EDI] */
    {   /* 0048f995 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f996 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0048f997 MOV ECX,EDI */
    {   /* 0048f999 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f99cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f999u; recomp_jump(c, 0x48f99cu); return;
}
__attribute__((noinline)) void fn_0048f99c(X86 *RECOMP_CTX c) {
    {   /* 0048f99c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48f99eu; recomp_jump(c, 0x48f9aeu); return; }  /* 0048f99e JNE 0x48f9ae */
    c->eip = 0x48f99eu; recomp_jump(c, 0x48f9a0u); return;
}
__attribute__((noinline)) void fn_0048f9a0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[6]);  /* 0048f9a0 MOV ESI,dword ptr [ESI] */
    {   /* 0048f9a2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48f9a4u; recomp_jump(c, 0x48f990u); return; }  /* 0048f9a4 JNE 0x48f990 */
    c->eip = 0x48f9a4u; recomp_jump(c, 0x48f9a6u); return;
}
__attribute__((noinline)) void fn_0048f9a6(X86 *RECOMP_CTX c) {
    {   /* 0048f9a6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048f9a7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0048f9a8 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048f9aa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0048f9ab RET 0x8 */
}
__attribute__((noinline)) void fn_0048f9ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0048f9ae MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0048f9b1 MOV EAX,dword ptr [ESP + 0x14] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0048f9b5 MOV dword ptr [EAX],ECX */
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0048f9b7 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 0048f9ba POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048f9bb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0048f9bc MOV dword ptr [EAX + 0x4],EDX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0048f9bf MOV AL,0x1 */
    {   /* 0048f9c1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0048f9c2 RET 0x8 */
}
__attribute__((noinline)) void fn_0048f9d0(X86 *RECOMP_CTX c) {
    {   /* 0048f9d0 SUB ESP,0x8 */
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
    {   /* 0048f9d3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f9d4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 0048f9d5 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 0048f9d9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0048f9da MOV ESI,ECX */
    {   /* 0048f9dc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0048f9dd MOV BL,0x1 */
    c->r[7] = (c->r[6] + 0x80u);  /* 0048f9df LEA EDI,dword ptr [ESI + 0x80] */
    c->eip = 0x48f9e5u; recomp_jump(c, 0x48f9f0u); return;  /* 0048f9e5 JMP 0x48f9f0 */
}
__attribute__((noinline)) void fn_0048f9f0(X86 *RECOMP_CTX c) {
    {   /* 0048f9f0 PUSH 0x9eb3f8 */
        uint32_t v_ = 0x9eb3f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0048f9f5 MOV ECX,EDI */
    {   /* 0048f9f7 CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f9fcu);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x48f9f7u; recomp_jump(c, 0x48f9fcu); return;
}
__attribute__((noinline)) void fn_0048f9fc(X86 *RECOMP_CTX c) {
    {   /* 0048f9fc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0048f9fe MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0048fa02 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = (c->r[4] + 0x10u);  /* 0048fa06 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0048fa0a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fa0b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0048fa0c MOV ECX,ESI */
    {   /* 0048fa0e CALL 0x48f970 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fa13u);
        recomp_call(c, 0x48f970u);
    }
    c->eip = 0x48fa0eu; recomp_jump(c, 0x48fa13u); return;
}
__attribute__((noinline)) void fn_0048fa13(X86 *RECOMP_CTX c) {
    {   /* 0048fa13 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48fa15u; recomp_jump(c, 0x48fa26u); return; }  /* 0048fa15 JNE 0x48fa26 */
    c->eip = 0x48fa15u; recomp_jump(c, 0x48fa17u); return;
}
__attribute__((noinline)) void fn_0048fa17(X86 *RECOMP_CTX c) {
    c->r[7] = 0x1u;  /* 0048fa17 MOV EDI,0x1 */
    {   /* 0048fa1c CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x48fa22u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48fa1cu; recomp_jump(c, 0x48fa22u); return;
}
__attribute__((noinline)) void fn_0048fa22(X86 *RECOMP_CTX c) {
    {   /* 0048fa22 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fa23 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x48fa24u; recomp_jump(c, 0x48fa3bu); return;  /* 0048fa24 JMP 0x48fa3b */
}
__attribute__((noinline)) void fn_0048fa26(X86 *RECOMP_CTX c) {
    {   /* 0048fa26 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x48fa2cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48fa26u; recomp_jump(c, 0x48fa2cu); return;
}
__attribute__((noinline)) void fn_0048fa2c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0048fa2c MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0048fa30 CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x48fa32u; recomp_jump(c, 0x48fa45u); return; }  /* 0048fa32 JNE 0x48fa45 */
    c->eip = 0x48fa32u; recomp_jump(c, 0x48fa34u); return;
}
__attribute__((noinline)) void fn_0048fa34(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0048fa34 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0048fa38 INC EAX */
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
    {   /* 0048fa39 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fa3a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x48fa3au; recomp_jump(c, 0x48fa3bu); return;
}
__attribute__((noinline)) void fn_0048fa3b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0048fa3b MOV ECX,ESI */
    {   /* 0048fa3d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fa3e CALL 0x48f8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fa43u);
        recomp_call(c, 0x48f8e0u);
    }
    c->eip = 0x48fa3eu; recomp_jump(c, 0x48fa43u); return;
}
__attribute__((noinline)) void fn_0048fa43(X86 *RECOMP_CTX c) {
    {   /* 0048fa43 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x48fa43u; recomp_jump(c, 0x48fa45u); return;
}
__attribute__((noinline)) void fn_0048fa45(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x80u);  /* 0048fa45 LEA EDI,dword ptr [ESI + 0x80] */
    c->r[1] = c->r[7];  /* 0048fa4b MOV ECX,EDI */
    {   /* 0048fa4d CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fa52u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x48fa4du; recomp_jump(c, 0x48fa52u); return;
}
__attribute__((noinline)) void fn_0048fa52(X86 *RECOMP_CTX c) {
    {   /* 0048fa52 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48fa54u; recomp_jump(c, 0x48fa69u); return; }  /* 0048fa54 JE 0x48fa69 */
    c->eip = 0x48fa54u; recomp_jump(c, 0x48fa56u); return;
}
__attribute__((noinline)) void fn_0048fa56(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x100u));  /* 0048fa56 MOV ECX,dword ptr [ESI + 0x100] */
    {   /* 0048fa5c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fa5e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fa5f CALL 0x4919f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fa64u);
        recomp_call(c, 0x4919f0u);
    }
    c->eip = 0x48fa5fu; recomp_jump(c, 0x48fa64u); return;
}
__attribute__((noinline)) void fn_0048fa64(X86 *RECOMP_CTX c) {
    {   /* 0048fa64 ADD ESP,0x8 */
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
    c->eip = 0x48fa67u; recomp_jump(c, 0x48f9f0u); return;  /* 0048fa67 JMP 0x48f9f0 */
}
__attribute__((noinline)) void fn_0048fa69(X86 *RECOMP_CTX c) {
    {   /* 0048fa69 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048fa6a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0048fa6b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0048fa6c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0048fa6d ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0048fa70 RET 0x4 */
}
__attribute__((noinline)) void fn_0048fa80(X86 *RECOMP_CTX c) {
    {   /* 0048fa80 SUB ESP,0x8 */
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
    {   /* 0048fa83 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fa84 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0048fa85 MOV ESI,ECX */
    {   /* 0048fa87 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[6] + 0x80u);  /* 0048fa88 LEA EBX,dword ptr [ESI + 0x80] */
    {   /* 0048fa8e PUSH 0x9eb3f8 */
        uint32_t v_ = 0x9eb3f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0048fa93 MOV ECX,EBX */
    {   /* 0048fa95 CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fa9au);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x48fa95u; recomp_jump(c, 0x48fa9au); return;
}
__attribute__((noinline)) void fn_0048fa9a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0048fa9a MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0048fa9e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0048faa0 MOV dword ptr [ESP + 0xc],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0048faa4 MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = (c->r[4] + 0xcu);  /* 0048faa8 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0048faac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048faad PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0048faae MOV ECX,ESI */
    {   /* 0048fab0 CALL 0x48f970 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fab5u);
        recomp_call(c, 0x48f970u);
    }
    c->eip = 0x48fab0u; recomp_jump(c, 0x48fab5u); return;
}
__attribute__((noinline)) void fn_0048fab5(X86 *RECOMP_CTX c) {
    {   /* 0048fab5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48fab7u; recomp_jump(c, 0x48fae6u); return; }  /* 0048fab7 JE 0x48fae6 */
    c->eip = 0x48fab7u; recomp_jump(c, 0x48fab9u); return;
}
__attribute__((noinline)) void fn_0048fab9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0048fab9 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0048fabd DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x48fabeu; recomp_jump(c, 0x48fad8u); return; }  /* 0048fabe JNE 0x48fad8 */
    c->eip = 0x48fabeu; recomp_jump(c, 0x48fac0u); return;
}
__attribute__((noinline)) void fn_0048fac0(X86 *RECOMP_CTX c) {
    {   /* 0048fac0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0048fac1 MOV ECX,ESI */
    {   /* 0048fac3 CALL 0x6e2f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fac8u);
        recomp_call(c, 0x6e2f60u);
    }
    c->eip = 0x48fac3u; recomp_jump(c, 0x48fac8u); return;
}
__attribute__((noinline)) void fn_0048fac8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0048fac8 MOV ECX,EBX */
    {   /* 0048faca CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x48facfu);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x48facau; recomp_jump(c, 0x48facfu); return;
}
__attribute__((noinline)) void fn_0048facf(X86 *RECOMP_CTX c) {
    {   /* 0048facf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048fad0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0048fad1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0048fad2 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0048fad5 RET 0x4 */
}
__attribute__((noinline)) void fn_0048fad8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0048fad8 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0048fadc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fadd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fade PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0048fadf MOV ECX,ESI */
    {   /* 0048fae1 CALL 0x48f8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fae6u);
        recomp_call(c, 0x48f8e0u);
    }
    c->eip = 0x48fae1u; recomp_jump(c, 0x48fae6u); return;
}
__attribute__((noinline)) void fn_0048fae6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0048fae6 MOV ECX,EBX */
    {   /* 0048fae8 CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x48faedu);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x48fae8u; recomp_jump(c, 0x48faedu); return;
}
__attribute__((noinline)) void fn_0048faed(X86 *RECOMP_CTX c) {
    {   /* 0048faed POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048faee POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0048faef POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0048faf0 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0048faf3 RET 0x4 */
}
__attribute__((noinline)) void fn_0048fb00(X86 *RECOMP_CTX c) {
    {   /* 0048fb00 SUB ESP,0x8 */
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
    {   /* 0048fb03 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fb04 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0048fb05 MOV ESI,ECX */
    {   /* 0048fb07 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x80u);  /* 0048fb08 LEA EDI,dword ptr [ESI + 0x80] */
    {   /* 0048fb0e PUSH 0x9eb3f8 */
        uint32_t v_ = 0x9eb3f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0048fb13 MOV ECX,EDI */
    {   /* 0048fb15 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048fb17 CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fb1cu);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x48fb17u; recomp_jump(c, 0x48fb1cu); return;
}
__attribute__((noinline)) void fn_0048fb1c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0048fb1c MOV ECX,dword ptr [ESP + 0x18] */
    c->r[0] = (c->r[4] + 0xcu);  /* 0048fb20 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0048fb24 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fb25 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0048fb26 MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0048fb28 MOV dword ptr [ESP + 0x18],EBX */
    {   /* 0048fb2c CALL 0x48f970 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fb31u);
        recomp_call(c, 0x48f970u);
    }
    c->eip = 0x48fb2cu; recomp_jump(c, 0x48fb31u); return;
}
__attribute__((noinline)) void fn_0048fb31(X86 *RECOMP_CTX c) {
    {   /* 0048fb31 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48fb33u; recomp_jump(c, 0x48fb39u); return; }  /* 0048fb33 JE 0x48fb39 */
    c->eip = 0x48fb33u; recomp_jump(c, 0x48fb35u); return;
}
__attribute__((noinline)) void fn_0048fb35(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0048fb35 MOV EBX,dword ptr [ESP + 0x10] */
    c->eip = 0x48fb35u; recomp_jump(c, 0x48fb39u); return;
}
__attribute__((noinline)) void fn_0048fb39(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0048fb39 MOV ECX,EDI */
    {   /* 0048fb3b CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fb40u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x48fb3bu; recomp_jump(c, 0x48fb40u); return;
}
__attribute__((noinline)) void fn_0048fb40(X86 *RECOMP_CTX c) {
    {   /* 0048fb40 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048fb41 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0048fb42 MOV EAX,EBX */
    {   /* 0048fb44 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0048fb45 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0048fb48 RET 0x4 */
}
__attribute__((noinline)) void fn_0048fb70(X86 *RECOMP_CTX c) {
    {   /* 0048fb70 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fb72 PUSH 0x978338 */
        uint32_t v_ = 0x978338u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0048fb77 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0048fb7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0048fb7e MOV dword ptr FS:[0x0],ESP */
    {   /* 0048fb85 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fb86 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0048fb87 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0048fb89 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0x9f9a64u));  /* 0048fb8d MOV dword ptr [ESI],0x9f9a64 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0048fb93 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0048fb9b CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fba0u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x48fb9bu; recomp_jump(c, 0x48fba0u); return;
}
__attribute__((noinline)) void fn_0048fba0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0048fba0 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0048fba2 MOV dword ptr [ESP + 0x10],0xffffffff */
    wr32(c->r[6], (uint32_t)(0x9f9a44u));  /* 0048fbaa MOV dword ptr [ESI],0x9f9a44 */
    {   /* 0048fbb0 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fbb5u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x48fbb0u; recomp_jump(c, 0x48fbb5u); return;
}
__attribute__((noinline)) void fn_0048fbb5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0048fbb5 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0048fbb8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fbb9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fbbeu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x48fbb9u; recomp_jump(c, 0x48fbbeu); return;
}
__attribute__((noinline)) void fn_0048fbbe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0048fbbe MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0048fbc2 ADD ESP,0x4 */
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
    {   /* 0048fbc5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0048fbc6 MOV dword ptr FS:[0x0],ECX */
    {   /* 0048fbcd ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0048fbd0 RET */
}
__attribute__((noinline)) void fn_0048fbe0(X86 *RECOMP_CTX c) {
    {   /* 0048fbe0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0048fbe1 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0x9f9a44u));  /* 0048fbe3 MOV dword ptr [ESI],0x9f9a44 */
    {   /* 0048fbe9 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fbeeu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x48fbe9u; recomp_jump(c, 0x48fbeeu); return;
}
__attribute__((noinline)) void fn_0048fbee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0048fbee MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0048fbf1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fbf2 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fbf7u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x48fbf2u; recomp_jump(c, 0x48fbf7u); return;
}
__attribute__((noinline)) void fn_0048fbf7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 0048fbf7 MOV AL,byte ptr [ESP + 0xc] */
    {   /* 0048fbfb ADD ESP,0x4 */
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
    {   /* 0048fbfe TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48fc00u; recomp_jump(c, 0x48fc0bu); return; }  /* 0048fc00 JE 0x48fc0b */
    c->eip = 0x48fc00u; recomp_jump(c, 0x48fc02u); return;
}
__attribute__((noinline)) void fn_0048fc02(X86 *RECOMP_CTX c) {
    {   /* 0048fc02 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fc03 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fc08u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x48fc03u; recomp_jump(c, 0x48fc08u); return;
}
__attribute__((noinline)) void fn_0048fc08(X86 *RECOMP_CTX c) {
    {   /* 0048fc08 ADD ESP,0x4 */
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
    c->eip = 0x48fc08u; recomp_jump(c, 0x48fc0bu); return;
}
__attribute__((noinline)) void fn_0048fc0b(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0048fc0b MOV EAX,ESI */
    {   /* 0048fc0d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0048fc0e RET 0x4 */
}
__attribute__((noinline)) void fn_0048fc80(X86 *RECOMP_CTX c) {
    {   /* 0048fc80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0048fc81 MOV ESI,ECX */
    {   /* 0048fc83 CALL 0x48fb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fc88u);
        recomp_call(c, 0x48fb70u);
    }
    c->eip = 0x48fc83u; recomp_jump(c, 0x48fc88u); return;
}
__attribute__((noinline)) void fn_0048fc88(X86 *RECOMP_CTX c) {
    {   /* 0048fc88 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48fc8du; recomp_jump(c, 0x48fc98u); return; }  /* 0048fc8d JE 0x48fc98 */
    c->eip = 0x48fc8du; recomp_jump(c, 0x48fc8fu); return;
}
__attribute__((noinline)) void fn_0048fc8f(X86 *RECOMP_CTX c) {
    {   /* 0048fc8f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fc90 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fc95u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x48fc90u; recomp_jump(c, 0x48fc95u); return;
}
__attribute__((noinline)) void fn_0048fc95(X86 *RECOMP_CTX c) {
    {   /* 0048fc95 ADD ESP,0x4 */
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
    c->eip = 0x48fc95u; recomp_jump(c, 0x48fc98u); return;
}
__attribute__((noinline)) void fn_0048fc98(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0048fc98 MOV EAX,ESI */
    {   /* 0048fc9a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0048fc9b RET 0x4 */
}
__attribute__((noinline)) void fn_0048fca0(X86 *RECOMP_CTX c) {
    {   /* 0048fca0 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    c->eip = 0x48fca3u; recomp_jump(c, 0x637370u); return;  /* 0048fca3 JMP 0x637370 */
}
__attribute__((noinline)) void fn_0048fcb0(X86 *RECOMP_CTX c) {
    {   /* 0048fcb0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fcb2 PUSH 0x978378 */
        uint32_t v_ = 0x978378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0048fcb7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0048fcbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0048fcbe MOV dword ptr FS:[0x0],ESP */
    {   /* 0048fcc5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fcc6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0048fcc7 MOV ESI,ECX */
    {   /* 0048fcc9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fcca PUSH 0x94 */
        uint32_t v_ = 0x94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0048fccf MOV dword ptr [ESP + 0xc],ESI */
    wr32(c->r[6], (uint32_t)(0x9f9a44u));  /* 0048fcd3 MOV dword ptr [ESI],0x9f9a44 */
    wr32((c->r[6] + 0x4u), (uint32_t)(0x25u));  /* 0048fcd9 MOV dword ptr [ESI + 0x4],0x25 */
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 0048fce0 MOV dword ptr [ESI + 0xc],0x0 */
    {   /* 0048fce7 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fcecu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x48fce7u; recomp_jump(c, 0x48fcecu); return;
}
__attribute__((noinline)) void fn_0048fcec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0048fcec MOV ECX,dword ptr [ESI + 0x4] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 0048fcef SHL ECX,0x2 */
    c->r[2] = c->r[1];  /* 0048fcf2 MOV EDX,ECX */
    c->r[7] = c->r[0];  /* 0048fcf4 MOV EDI,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0048fcf6 SHR ECX,0x2 */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0048fcf9 MOV dword ptr [ESI + 0x8],EDI */
    {   /* 0048fcfc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosd(c);  /* 0048fcfe STOSD.REP */
    c->r[1] = c->r[2];  /* 0048fd00 MOV ECX,EDX */
    {   /* 0048fd02 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 0048fd05 STOSB.REP */
    {   /* 0048fd07 ADD ESP,0x4 */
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
    wr32(c->r[6], (uint32_t)(0x9f9a64u));  /* 0048fd0a MOV dword ptr [ESI],0x9f9a64 */
    c->r[1] = (c->r[6] + 0x80u);  /* 0048fd10 LEA ECX,dword ptr [ESI + 0x80] */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0048fd16 MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 0048fd1e CALL 0x401000 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fd23u);
        recomp_call(c, 0x401000u);
    }
    c->eip = 0x48fd1eu; recomp_jump(c, 0x48fd23u); return;
}
__attribute__((noinline)) void fn_0048fd23(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0048fd23 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x100u), (uint32_t)(0xau));  /* 0048fd27 MOV dword ptr [ESI + 0x100],0xa */
    {   /* 0048fd31 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0048fd32 MOV EAX,ESI */
    {   /* 0048fd34 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0048fd35 MOV dword ptr FS:[0x0],ECX */
    {   /* 0048fd3c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0048fd3f RET */
}
__attribute__((noinline)) void fn_0048fd40(X86 *RECOMP_CTX c) {
    {   /* 0048fd40 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48fd42u; recomp_jump(c, 0x48fd5eu); return; }  /* 0048fd42 JE 0x48fd5e */
    c->eip = 0x48fd42u; recomp_jump(c, 0x48fd44u); return;
}
__attribute__((noinline)) void fn_0048fd44(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0048fd44 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0048fd47 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48fd49u; recomp_jump(c, 0x48fd5eu); return; }  /* 0048fd49 JE 0x48fd5e */
    c->eip = 0x48fd49u; recomp_jump(c, 0x48fd4bu); return;
}
__attribute__((noinline)) void fn_0048fd4b(X86 *RECOMP_CTX c) {
    {   /* 0048fd4b ADD EAX,0x14 */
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
    if (c->eflags_zf) { c->eip = 0x48fd4eu; recomp_jump(c, 0x48fd5eu); return; }  /* 0048fd4e JE 0x48fd5e */
    c->eip = 0x48fd4eu; recomp_jump(c, 0x48fd50u); return;
}
__attribute__((noinline)) void fn_0048fd50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0048fd50 MOV EAX,dword ptr [EAX + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0048fd53 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0048fd57 MOV dword ptr [ECX],EAX */
    c->r[0] = c->r[1];  /* 0048fd59 MOV EAX,ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0048fd5b RET 0x4 */
}
__attribute__((noinline)) void fn_0048fd5e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0048fd5e MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0048fd62 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0048fd64 MOV dword ptr [EAX],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0048fd66 RET 0x4 */
}
__attribute__((noinline)) void fn_0048fd70(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0048fd70 MOV EAX,ECX */
    wr8(c->r[0], (uint8_t)(0x0u));  /* 0048fd72 MOV byte ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0048fd75 MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0048fd7c RET */
}
__attribute__((noinline)) void fn_0048fd80(X86 *RECOMP_CTX c) {
    {   /* 0048fd80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0048fd81 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0048fd83 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0048fd86 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fd87 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fd8cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x48fd87u; recomp_jump(c, 0x48fd8cu); return;
}
__attribute__((noinline)) void fn_0048fd8c(X86 *RECOMP_CTX c) {
    {   /* 0048fd8c ADD ESP,0x4 */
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
    wr8(c->r[6], (uint8_t)(0x0u));  /* 0048fd8f MOV byte ptr [ESI],0x0 */
    wr32((c->r[6] + 0x4u), (uint32_t)(0x0u));  /* 0048fd92 MOV dword ptr [ESI + 0x4],0x0 */
    {   /* 0048fd99 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0048fd9a RET */
}
__attribute__((noinline)) void fn_0048fda0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0048fda0 MOV AL,byte ptr [ECX] */
    {   /* 0048fda2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48fda4u; recomp_jump(c, 0x48fdbeu); return; }  /* 0048fda4 JE 0x48fdbe */
    c->eip = 0x48fda4u; recomp_jump(c, 0x48fda6u); return;
}
__attribute__((noinline)) void fn_0048fda6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0048fda6 MOV ECX,dword ptr [ECX + 0x4] */
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0048fda9 MOVZX EAX,AL */
    c->r[0] = imul2_32_f(c, c->r[0], 0x1cu);  /* 0048fdac IMUL EAX,EAX,0x1c */
    {   /* 0048fdaf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fdb0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fdb1 PUSH 0x44475258 */
        uint32_t v_ = 0x44475258u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fdb6 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fdbbu);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x48fdb6u; recomp_jump(c, 0x48fdbbu); return;
}
__attribute__((noinline)) void fn_0048fdbb(X86 *RECOMP_CTX c) {
    {   /* 0048fdbb ADD ESP,0xc */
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
    c->eip = 0x48fdbbu; recomp_jump(c, 0x48fdbeu); return;
}
__attribute__((noinline)) void fn_0048fdbe(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0048fdbe RET */
}
__attribute__((noinline)) void fn_0048fdc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0048fdc0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0048fdc6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fdc8 PUSH 0x97839b */
        uint32_t v_ = 0x97839bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fdcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0048fdce MOV dword ptr FS:[0x0],ESP */
    {   /* 0048fdd5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fdd6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0048fdd7 MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 0048fddb TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048fddd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fdde PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0048fddf MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x48fde1u; recomp_jump(c, 0x48fe40u); return; }  /* 0048fde1 JE 0x48fe40 */
    c->eip = 0x48fde1u; recomp_jump(c, 0x48fde3u); return;
}
__attribute__((noinline)) void fn_0048fde3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0048fde3 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0048fde6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fde7 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fdecu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x48fde7u; recomp_jump(c, 0x48fdecu); return;
}
__attribute__((noinline)) void fn_0048fdec(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[5])) & 0xffu);  /* 0048fdec MOV AL,byte ptr [EBP] */
    c->r[3] = (uint32_t)((uint8_t)c->r[0]);  /* 0048fdef MOVZX EBX,AL */
    wr8(c->r[6], (uint8_t)((uint8_t)c->r[0]));  /* 0048fdf2 MOV byte ptr [ESI],AL */
    c->r[0] = c->r[3];  /* 0048fdf4 MOV EAX,EBX */
    c->r[0] = imul2_32_f(c, c->r[0], 0x1cu);  /* 0048fdf6 IMUL EAX,EAX,0x1c */
    {   /* 0048fdf9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fdfa CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fdffu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x48fdfau; recomp_jump(c, 0x48fdffu); return;
}
__attribute__((noinline)) void fn_0048fdff(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0048fdff MOV EDI,EAX */
    {   /* 0048fe01 ADD ESP,0x8 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 0048fe04 MOV dword ptr [ESP + 0x20],EDI */
    {   /* 0048fe08 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0048fe0a MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x48fe12u; recomp_jump(c, 0x48fe24u); return; }  /* 0048fe12 JE 0x48fe24 */
    c->eip = 0x48fe12u; recomp_jump(c, 0x48fe14u); return;
}
__attribute__((noinline)) void fn_0048fe14(X86 *RECOMP_CTX c) {
    {   /* 0048fe14 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fe19 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fe1a PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fe1c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fe1d CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fe22u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x48fe1du; recomp_jump(c, 0x48fe22u); return;
}
__attribute__((noinline)) void fn_0048fe22(X86 *RECOMP_CTX c) {
    c->eip = 0x48fe22u; recomp_jump(c, 0x48fe26u); return;  /* 0048fe22 JMP 0x48fe26 */
}
__attribute__((noinline)) void fn_0048fe24(X86 *RECOMP_CTX c) {
    {   /* 0048fe24 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x48fe24u; recomp_jump(c, 0x48fe26u); return;
}
__attribute__((noinline)) void fn_0048fe26(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8(c->r[6]));  /* 0048fe26 MOVZX ECX,byte ptr [ESI] */
    c->r[1] = imul2_32_f(c, c->r[1], 0x1cu);  /* 0048fe29 IMUL ECX,ECX,0x1c */
    c->r[2] = c->r[1];  /* 0048fe2c MOV EDX,ECX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 0048fe2e MOV dword ptr [ESI + 0x4],EDI */
    c->r[6] = rd32((c->r[5] + 0x4u));  /* 0048fe31 MOV ESI,dword ptr [EBP + 0x4] */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0048fe34 SHR ECX,0x2 */
    rep_movsd(c);  /* 0048fe37 MOVSD.REP */
    c->r[1] = c->r[2];  /* 0048fe39 MOV ECX,EDX */
    {   /* 0048fe3b AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0048fe3e MOVSB.REP */
    c->eip = 0x48fe3eu; recomp_jump(c, 0x48fe40u); return;
}
__attribute__((noinline)) void fn_0048fe40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0048fe40 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0048fe44 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048fe45 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0048fe46 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0048fe47 MOV dword ptr FS:[0x0],ECX */
    {   /* 0048fe4e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0048fe4f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0048fe52 RET 0x4 */
}
__attribute__((noinline)) void fn_0048fe60(X86 *RECOMP_CTX c) {
    {   /* 0048fe60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0048fe61 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0048fe65 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[1];  /* 0048fe67 MOV EDX,ECX */
    if (c->eflags_zf) { c->eip = 0x48fe69u; recomp_jump(c, 0x48fe89u); return; }  /* 0048fe69 JE 0x48fe89 */
    c->eip = 0x48fe69u; recomp_jump(c, 0x48fe6bu); return;
}
__attribute__((noinline)) void fn_0048fe6b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[2])) & 0xffu);  /* 0048fe6b MOV AL,byte ptr [EDX] */
    {   /* 0048fe6d CMP AL,byte ptr [ESI] */
        uint32_t a_ = (uint8_t)c->r[0], b_ = rd8(c->r[6]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48fe6fu; recomp_jump(c, 0x48fe89u); return; }  /* 0048fe6f JNE 0x48fe89 */
    c->eip = 0x48fe6fu; recomp_jump(c, 0x48fe71u); return;
}
__attribute__((noinline)) void fn_0048fe71(X86 *RECOMP_CTX c) {
    {   /* 0048fe71 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48fe73u; recomp_jump(c, 0x48fe8fu); return; }  /* 0048fe73 JE 0x48fe8f */
    c->eip = 0x48fe73u; recomp_jump(c, 0x48fe75u); return;
}
__attribute__((noinline)) void fn_0048fe75(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint8_t)c->r[0]);  /* 0048fe75 MOVZX ECX,AL */
    c->r[1] = imul2_32_f(c, c->r[1], 0x1cu);  /* 0048fe78 IMUL ECX,ECX,0x1c */
    {   /* 0048fe7b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0048fe7c MOV EDI,dword ptr [ESI + 0x4] */
    c->r[6] = rd32((c->r[2] + 0x4u));  /* 0048fe7f MOV ESI,dword ptr [EDX + 0x4] */
    {   /* 0048fe82 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    repe_cmpsb(c);  /* 0048fe84 CMPSB.REPE */
    {   /* 0048fe86 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x48fe87u; recomp_jump(c, 0x48fe8fu); return; }  /* 0048fe87 JE 0x48fe8f */
    c->eip = 0x48fe87u; recomp_jump(c, 0x48fe89u); return;
}
__attribute__((noinline)) void fn_0048fe89(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0048fe89 MOV AL,0x1 */
    {   /* 0048fe8b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0048fe8c RET 0x4 */
}
__attribute__((noinline)) void fn_0048fe8f(X86 *RECOMP_CTX c) {
    {   /* 0048fe8f XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048fe91 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0048fe92 RET 0x4 */
}
__attribute__((noinline)) void fn_0048fea0(X86 *RECOMP_CTX c) {
    {   /* 0048fea0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0048fea1 MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0048fea3 MOV ECX,dword ptr [0xad7800] */
    {   /* 0048fea9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048feab PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048feac CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x48feb1u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x48feacu; recomp_jump(c, 0x48feb1u); return;
}
__attribute__((noinline)) void fn_0048feb1(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8(c->r[6]));  /* 0048feb1 MOVZX EAX,byte ptr [ESI] */
    c->r[0] = imul2_32_f(c, c->r[0], 0x1cu);  /* 0048feb4 IMUL EAX,EAX,0x1c */
    {   /* 0048feb7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048feb8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48febdu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x48feb8u; recomp_jump(c, 0x48febdu); return;
}
__attribute__((noinline)) void fn_0048febd(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8(c->r[6]));  /* 0048febd MOVZX ECX,byte ptr [ESI] */
    c->r[1] = imul2_32_f(c, c->r[1], 0x1cu);  /* 0048fec0 IMUL ECX,ECX,0x1c */
    {   /* 0048fec3 ADD ESP,0x4 */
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
    {   /* 0048fec6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0048fec7 MOV dword ptr [ESI + 0x4],EAX */
    c->r[1] = rd32(0xad7800u);  /* 0048feca MOV ECX,dword ptr [0xad7800] */
    {   /* 0048fed0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fed1 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x48fed6u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x48fed1u; recomp_jump(c, 0x48fed6u); return;
}
__attribute__((noinline)) void fn_0048fed6(X86 *RECOMP_CTX c) {
    {   /* 0048fed6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0048fed7 RET */
}
__attribute__((noinline)) void fn_0048fee0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0048fee0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0048fee4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fee5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048fee6 CALL 0x4786b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48feebu);
        recomp_call(c, 0x4786b0u);
    }
    c->eip = 0x48fee6u; recomp_jump(c, 0x48feebu); return;
}
__attribute__((noinline)) void fn_0048feeb(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0048feeb MOV ESI,EAX */
    {   /* 0048feed ADD ESP,0x4 */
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
    {   /* 0048fef0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48fef2u; recomp_jump(c, 0x48fef6u); return; }  /* 0048fef2 JNE 0x48fef6 */
    c->eip = 0x48fef2u; recomp_jump(c, 0x48fef4u); return;
}
__attribute__((noinline)) void fn_0048fef4(X86 *RECOMP_CTX c) {
    {   /* 0048fef4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0048fef5 RET */
}
__attribute__((noinline)) void fn_0048fef6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0048fef6 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0048fef8 MOV ECX,ESI */
    {   /* 0048fefa CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x48fefdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48fefau; recomp_jump(c, 0x48fefdu); return;
}
__attribute__((noinline)) void fn_0048fefd(X86 *RECOMP_CTX c) {
    {   /* 0048fefd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48feffu; recomp_jump(c, 0x48ff0fu); return; }  /* 0048feff JE 0x48ff0f */
    c->eip = 0x48feffu; recomp_jump(c, 0x48ff01u); return;
}
__attribute__((noinline)) void fn_0048ff01(X86 *RECOMP_CTX c) {
    {   /* 0048ff01 CMP EAX,0xb48690 */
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
    if (c->eflags_zf) { c->eip = 0x48ff06u; recomp_jump(c, 0x48ff19u); return; }  /* 0048ff06 JE 0x48ff19 */
    c->eip = 0x48ff06u; recomp_jump(c, 0x48ff08u); return;
}
__attribute__((noinline)) void fn_0048ff08(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0048ff08 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0048ff0b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48ff0du; recomp_jump(c, 0x48ff01u); return; }  /* 0048ff0d JNE 0x48ff01 */
    c->eip = 0x48ff0du; recomp_jump(c, 0x48ff0fu); return;
}
__attribute__((noinline)) void fn_0048ff0f(X86 *RECOMP_CTX c) {
    {   /* 0048ff0f XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048ff11 NEG AL */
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
    {   /* 0048ff13 SBB EAX,EAX */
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
    {   /* 0048ff15 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048ff17 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0048ff18 RET */
}
__attribute__((noinline)) void fn_0048ff19(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0048ff19 MOV AL,0x1 */
    {   /* 0048ff1b NEG AL */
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
    {   /* 0048ff1d SBB EAX,EAX */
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
    {   /* 0048ff1f AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048ff21 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0048ff22 RET */
}
__attribute__((noinline)) void fn_0048ff30(X86 *RECOMP_CTX c) {
    {   /* 0048ff30 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048ff32 PUSH 0x9783bb */
        uint32_t v_ = 0x9783bbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0048ff37 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0048ff3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0048ff3e MOV dword ptr FS:[0x0],ESP */
    {   /* 0048ff45 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048ff46 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048ff47 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048ff48 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 0048ff49 MOV ESI,dword ptr [ESP + 0x20] */
    c->r[5] = c->r[1];  /* 0048ff4d MOV EBP,ECX */
    c->r[1] = c->r[6];  /* 0048ff4f MOV ECX,ESI */
    {   /* 0048ff51 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048ff53 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48ff58u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x48ff53u; recomp_jump(c, 0x48ff58u); return;
}
__attribute__((noinline)) void fn_0048ff58(X86 *RECOMP_CTX c) {
    {   /* 0048ff58 CMP EAX,0x44475258 */
        uint32_t a_ = c->r[0], b_ = 0x44475258u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48ff5du; recomp_jump(c, 0x490002u); return; }  /* 0048ff5d JNE 0x490002 */
    c->eip = 0x48ff5du; recomp_jump(c, 0x48ff63u); return;
}
__attribute__((noinline)) void fn_0048ff63(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x254u));  /* 0048ff63 MOV ESI,dword ptr [ESI + 0x254] */
    c->r[0] = 0x24924925u;  /* 0048ff69 MOV EAX,0x24924925 */
    mul32(c, (uint32_t)(c->r[6]));  /* 0048ff6e MUL ESI */
    c->r[0] = c->r[6];  /* 0048ff70 MOV EAX,ESI */
    {   /* 0048ff72 SUB EAX,EDX */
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
    c->r[0] = shr32_f(c, c->r[0], 0x1u);  /* 0048ff74 SHR EAX,0x1 */
    {   /* 0048ff76 ADD EAX,EDX */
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
    c->r[0] = shr32_f(c, c->r[0], 0x4u);  /* 0048ff78 SHR EAX,0x4 */
    {   /* 0048ff7b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (uint32_t)((uint8_t)c->r[0]);  /* 0048ff7c MOVZX EDI,AL */
    wr8(c->r[5], (uint8_t)((uint8_t)c->r[0]));  /* 0048ff7f MOV byte ptr [EBP],AL */
    {   /* 0048ff82 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 0048ff84 MOV EAX,ESI */
    {   /* 0048ff86 DIV EDI */
        div32(c, (uint32_t)(c->r[7]), 0x48ff86u);
        if (reob_fault) return;
    }
    {   /* 0048ff88 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48ff8au; recomp_jump(c, 0x48ffe7u); return; }  /* 0048ff8a JNE 0x48ffe7 */
    c->eip = 0x48ff8au; recomp_jump(c, 0x48ff8cu); return;
}
__attribute__((noinline)) void fn_0048ff8c(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0048ff8c MOV EAX,EDI */
    c->r[0] = imul2_32_f(c, c->r[0], 0x1cu);  /* 0048ff8e IMUL EAX,EAX,0x1c */
    {   /* 0048ff91 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048ff92 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48ff97u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x48ff92u; recomp_jump(c, 0x48ff97u); return;
}
__attribute__((noinline)) void fn_0048ff97(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0048ff97 MOV EBX,EAX */
    {   /* 0048ff99 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0048ff9c MOV dword ptr [ESP + 0x10],EBX */
    {   /* 0048ffa0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048ffa2 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0048ffa4 MOV dword ptr [ESP + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x48ffa8u; recomp_jump(c, 0x48ffbau); return; }  /* 0048ffa8 JE 0x48ffba */
    c->eip = 0x48ffa8u; recomp_jump(c, 0x48ffaau); return;
}
__attribute__((noinline)) void fn_0048ffaa(X86 *RECOMP_CTX c) {
    {   /* 0048ffaa PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048ffaf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048ffb0 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048ffb2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048ffb3 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x48ffb8u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x48ffb3u; recomp_jump(c, 0x48ffb8u); return;
}
__attribute__((noinline)) void fn_0048ffb8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0048ffb8 MOV EAX,EBX */
    c->eip = 0x48ffb8u; recomp_jump(c, 0x48ffbau); return;
}
__attribute__((noinline)) void fn_0048ffba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0048ffba MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0048ffbe PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048ffbf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 0048ffc0 MOV dword ptr [ESP + 0x24],0xffffffff */
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 0048ffc8 MOV dword ptr [EBP + 0x4],EAX */
    {   /* 0048ffcb CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48ffd0u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x48ffcbu; recomp_jump(c, 0x48ffd0u); return;
}
__attribute__((noinline)) void fn_0048ffd0(X86 *RECOMP_CTX c) {
    {   /* 0048ffd0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048ffd1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0048ffd2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0048ffd3 MOV AL,0x1 */
    {   /* 0048ffd5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0048ffd6 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0048ffda MOV dword ptr FS:[0x0],ECX */
    {   /* 0048ffe1 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0048ffe4 RET 0x4 */
}
__attribute__((noinline)) void fn_0048ffe7(X86 *RECOMP_CTX c) {
    {   /* 0048ffe7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048ffe8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr8(c->r[5], (uint8_t)(0x0u));  /* 0048ffe9 MOV byte ptr [EBP],0x0 */
    {   /* 0048ffed POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0048ffee MOV AL,BL */
    {   /* 0048fff0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0048fff1 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0048fff5 MOV dword ptr FS:[0x0],ECX */
    {   /* 0048fffc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0048ffff RET 0x4 */
}
bool unit_0048f4d4(X86* c, uint32_t va) {
    switch (va) {
    case 0x48f4d4: fn_0048f4d4(c); return true;
    case 0x48f4e4: fn_0048f4e4(c); return true;
    case 0x48f4ed: fn_0048f4ed(c); return true;
    case 0x48f4fa: fn_0048f4fa(c); return true;
    case 0x48f503: fn_0048f503(c); return true;
    case 0x48f50d: fn_0048f50d(c); return true;
    case 0x48f511: fn_0048f511(c); return true;
    case 0x48f51b: fn_0048f51b(c); return true;
    case 0x48f51f: fn_0048f51f(c); return true;
    case 0x48f529: fn_0048f529(c); return true;
    case 0x48f533: fn_0048f533(c); return true;
    case 0x48f537: fn_0048f537(c); return true;
    case 0x48f53f: fn_0048f53f(c); return true;
    case 0x48f543: fn_0048f543(c); return true;
    case 0x48f548: fn_0048f548(c); return true;
    case 0x48f565: fn_0048f565(c); return true;
    case 0x48f567: fn_0048f567(c); return true;
    case 0x48f56f: fn_0048f56f(c); return true;
    case 0x48f573: fn_0048f573(c); return true;
    case 0x48f57e: fn_0048f57e(c); return true;
    case 0x48f585: fn_0048f585(c); return true;
    case 0x48f587: fn_0048f587(c); return true;
    case 0x48f58f: fn_0048f58f(c); return true;
    case 0x48f59e: fn_0048f59e(c); return true;
    case 0x48f5a9: fn_0048f5a9(c); return true;
    case 0x48f5c2: fn_0048f5c2(c); return true;
    case 0x48f5d0: fn_0048f5d0(c); return true;
    case 0x48f606: fn_0048f606(c); return true;
    case 0x48f61a: fn_0048f61a(c); return true;
    case 0x48f620: fn_0048f620(c); return true;
    case 0x48f630: fn_0048f630(c); return true;
    case 0x48f63f: fn_0048f63f(c); return true;
    case 0x48f67d: fn_0048f67d(c); return true;
    case 0x48f689: fn_0048f689(c); return true;
    case 0x48f691: fn_0048f691(c); return true;
    case 0x48f6be: fn_0048f6be(c); return true;
    case 0x48f6c7: fn_0048f6c7(c); return true;
    case 0x48f6d1: fn_0048f6d1(c); return true;
    case 0x48f6e1: fn_0048f6e1(c); return true;
    case 0x48f6f1: fn_0048f6f1(c); return true;
    case 0x48f70d: fn_0048f70d(c); return true;
    case 0x48f716: fn_0048f716(c); return true;
    case 0x48f71e: fn_0048f71e(c); return true;
    case 0x48f725: fn_0048f725(c); return true;
    case 0x48f729: fn_0048f729(c); return true;
    case 0x48f736: fn_0048f736(c); return true;
    case 0x48f73a: fn_0048f73a(c); return true;
    case 0x48f747: fn_0048f747(c); return true;
    case 0x48f750: fn_0048f750(c); return true;
    case 0x48f75c: fn_0048f75c(c); return true;
    case 0x48f77a: fn_0048f77a(c); return true;
    case 0x48f783: fn_0048f783(c); return true;
    case 0x48f790: fn_0048f790(c); return true;
    case 0x48f7af: fn_0048f7af(c); return true;
    case 0x48f7cf: fn_0048f7cf(c); return true;
    case 0x48f7d5: fn_0048f7d5(c); return true;
    case 0x48f7dc: fn_0048f7dc(c); return true;
    case 0x48f806: fn_0048f806(c); return true;
    case 0x48f812: fn_0048f812(c); return true;
    case 0x48f81e: fn_0048f81e(c); return true;
    case 0x48f828: fn_0048f828(c); return true;
    case 0x48f840: fn_0048f840(c); return true;
    case 0x48f862: fn_0048f862(c); return true;
    case 0x48f869: fn_0048f869(c); return true;
    case 0x48f872: fn_0048f872(c); return true;
    case 0x48f880: fn_0048f880(c); return true;
    case 0x48f88a: fn_0048f88a(c); return true;
    case 0x48f8a5: fn_0048f8a5(c); return true;
    case 0x48f8c0: fn_0048f8c0(c); return true;
    case 0x48f8cd: fn_0048f8cd(c); return true;
    case 0x48f8e0: fn_0048f8e0(c); return true;
    case 0x48f8f0: fn_0048f8f0(c); return true;
    case 0x48f8fc: fn_0048f8fc(c); return true;
    case 0x48f900: fn_0048f900(c); return true;
    case 0x48f90c: fn_0048f90c(c); return true;
    case 0x48f910: fn_0048f910(c); return true;
    case 0x48f916: fn_0048f916(c); return true;
    case 0x48f91d: fn_0048f91d(c); return true;
    case 0x48f932: fn_0048f932(c); return true;
    case 0x48f94e: fn_0048f94e(c); return true;
    case 0x48f956: fn_0048f956(c); return true;
    case 0x48f969: fn_0048f969(c); return true;
    case 0x48f970: fn_0048f970(c); return true;
    case 0x48f97f: fn_0048f97f(c); return true;
    case 0x48f989: fn_0048f989(c); return true;
    case 0x48f990: fn_0048f990(c); return true;
    case 0x48f99c: fn_0048f99c(c); return true;
    case 0x48f9a0: fn_0048f9a0(c); return true;
    case 0x48f9a6: fn_0048f9a6(c); return true;
    case 0x48f9ae: fn_0048f9ae(c); return true;
    case 0x48f9d0: fn_0048f9d0(c); return true;
    case 0x48f9f0: fn_0048f9f0(c); return true;
    case 0x48f9fc: fn_0048f9fc(c); return true;
    case 0x48fa13: fn_0048fa13(c); return true;
    case 0x48fa17: fn_0048fa17(c); return true;
    case 0x48fa22: fn_0048fa22(c); return true;
    case 0x48fa26: fn_0048fa26(c); return true;
    case 0x48fa2c: fn_0048fa2c(c); return true;
    case 0x48fa34: fn_0048fa34(c); return true;
    case 0x48fa3b: fn_0048fa3b(c); return true;
    case 0x48fa43: fn_0048fa43(c); return true;
    case 0x48fa45: fn_0048fa45(c); return true;
    case 0x48fa52: fn_0048fa52(c); return true;
    case 0x48fa56: fn_0048fa56(c); return true;
    case 0x48fa64: fn_0048fa64(c); return true;
    case 0x48fa69: fn_0048fa69(c); return true;
    case 0x48fa80: fn_0048fa80(c); return true;
    case 0x48fa9a: fn_0048fa9a(c); return true;
    case 0x48fab5: fn_0048fab5(c); return true;
    case 0x48fab9: fn_0048fab9(c); return true;
    case 0x48fac0: fn_0048fac0(c); return true;
    case 0x48fac8: fn_0048fac8(c); return true;
    case 0x48facf: fn_0048facf(c); return true;
    case 0x48fad8: fn_0048fad8(c); return true;
    case 0x48fae6: fn_0048fae6(c); return true;
    case 0x48faed: fn_0048faed(c); return true;
    case 0x48fb00: fn_0048fb00(c); return true;
    case 0x48fb1c: fn_0048fb1c(c); return true;
    case 0x48fb31: fn_0048fb31(c); return true;
    case 0x48fb35: fn_0048fb35(c); return true;
    case 0x48fb39: fn_0048fb39(c); return true;
    case 0x48fb40: fn_0048fb40(c); return true;
    case 0x48fb70: fn_0048fb70(c); return true;
    case 0x48fba0: fn_0048fba0(c); return true;
    case 0x48fbb5: fn_0048fbb5(c); return true;
    case 0x48fbbe: fn_0048fbbe(c); return true;
    case 0x48fbe0: fn_0048fbe0(c); return true;
    case 0x48fbee: fn_0048fbee(c); return true;
    case 0x48fbf7: fn_0048fbf7(c); return true;
    case 0x48fc02: fn_0048fc02(c); return true;
    case 0x48fc08: fn_0048fc08(c); return true;
    case 0x48fc0b: fn_0048fc0b(c); return true;
    case 0x48fc80: fn_0048fc80(c); return true;
    case 0x48fc88: fn_0048fc88(c); return true;
    case 0x48fc8f: fn_0048fc8f(c); return true;
    case 0x48fc95: fn_0048fc95(c); return true;
    case 0x48fc98: fn_0048fc98(c); return true;
    case 0x48fca0: fn_0048fca0(c); return true;
    case 0x48fcb0: fn_0048fcb0(c); return true;
    case 0x48fcec: fn_0048fcec(c); return true;
    case 0x48fd23: fn_0048fd23(c); return true;
    case 0x48fd40: fn_0048fd40(c); return true;
    case 0x48fd44: fn_0048fd44(c); return true;
    case 0x48fd4b: fn_0048fd4b(c); return true;
    case 0x48fd50: fn_0048fd50(c); return true;
    case 0x48fd5e: fn_0048fd5e(c); return true;
    case 0x48fd70: fn_0048fd70(c); return true;
    case 0x48fd80: fn_0048fd80(c); return true;
    case 0x48fd8c: fn_0048fd8c(c); return true;
    case 0x48fda0: fn_0048fda0(c); return true;
    case 0x48fda6: fn_0048fda6(c); return true;
    case 0x48fdbb: fn_0048fdbb(c); return true;
    case 0x48fdbe: fn_0048fdbe(c); return true;
    case 0x48fdc0: fn_0048fdc0(c); return true;
    case 0x48fde3: fn_0048fde3(c); return true;
    case 0x48fdec: fn_0048fdec(c); return true;
    case 0x48fdff: fn_0048fdff(c); return true;
    case 0x48fe14: fn_0048fe14(c); return true;
    case 0x48fe22: fn_0048fe22(c); return true;
    case 0x48fe24: fn_0048fe24(c); return true;
    case 0x48fe26: fn_0048fe26(c); return true;
    case 0x48fe40: fn_0048fe40(c); return true;
    case 0x48fe60: fn_0048fe60(c); return true;
    case 0x48fe6b: fn_0048fe6b(c); return true;
    case 0x48fe71: fn_0048fe71(c); return true;
    case 0x48fe75: fn_0048fe75(c); return true;
    case 0x48fe89: fn_0048fe89(c); return true;
    case 0x48fe8f: fn_0048fe8f(c); return true;
    case 0x48fea0: fn_0048fea0(c); return true;
    case 0x48feb1: fn_0048feb1(c); return true;
    case 0x48febd: fn_0048febd(c); return true;
    case 0x48fed6: fn_0048fed6(c); return true;
    case 0x48fee0: fn_0048fee0(c); return true;
    case 0x48feeb: fn_0048feeb(c); return true;
    case 0x48fef4: fn_0048fef4(c); return true;
    case 0x48fef6: fn_0048fef6(c); return true;
    case 0x48fefd: fn_0048fefd(c); return true;
    case 0x48ff01: fn_0048ff01(c); return true;
    case 0x48ff08: fn_0048ff08(c); return true;
    case 0x48ff0f: fn_0048ff0f(c); return true;
    case 0x48ff19: fn_0048ff19(c); return true;
    case 0x48ff30: fn_0048ff30(c); return true;
    case 0x48ff58: fn_0048ff58(c); return true;
    case 0x48ff63: fn_0048ff63(c); return true;
    case 0x48ff8c: fn_0048ff8c(c); return true;
    case 0x48ff97: fn_0048ff97(c); return true;
    case 0x48ffaa: fn_0048ffaa(c); return true;
    case 0x48ffb8: fn_0048ffb8(c); return true;
    case 0x48ffba: fn_0048ffba(c); return true;
    case 0x48ffd0: fn_0048ffd0(c); return true;
    case 0x48ffe7: fn_0048ffe7(c); return true;
    default: return false;
    }
}
