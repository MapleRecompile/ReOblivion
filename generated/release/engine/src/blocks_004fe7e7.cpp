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
__attribute__((noinline)) void fn_008fe7e7(X86 *RECOMP_CTX c) {
    {   /* 008fe7e7 ADD ESP,0x1c */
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
    c->eip = 0x8fe7eau; recomp_jump(c, 0x8fecb6u); return;  /* 008fe7ea JMP 0x8fecb6 */
}
__attribute__((noinline)) void fn_008fe7ef(X86 *RECOMP_CTX c) {
    {   /* 008fe7ef CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fe7f1u; recomp_jump(c, 0x8fecd4u); return; }  /* 008fe7f1 JNE 0x8fecd4 */
    c->eip = 0x8fe7f1u; recomp_jump(c, 0x8fe7f7u); return;
}
__attribute__((noinline)) void fn_008fe7f7(X86 *RECOMP_CTX c) {
    {   /* 008fe7f7 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe7f9 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fe7feu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8fe7f9u; recomp_jump(c, 0x8fe7feu); return;
}
__attribute__((noinline)) void fn_008fe7fe(X86 *RECOMP_CTX c) {
    {   /* 008fe7fe ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008fe801 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 008fe805 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x8u));  /* 008fe807 MOV dword ptr [ESP + 0xc],0x8 */
    if (c->eflags_zf) { c->eip = 0x8fe80fu; recomp_jump(c, 0x8fecb4u); return; }  /* 008fe80f JE 0x8fecb4 */
    c->eip = 0x8fe80fu; recomp_jump(c, 0x8fe815u); return;
}
__attribute__((noinline)) void fn_008fe815(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008fe815 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008fe819 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008fe81d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008fe81e MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008fe822 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe823 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe825 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe827 PUSH 0xd5 */
        uint32_t v_ = 0xd5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe82c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe82d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe82e CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fe833u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fe82eu; recomp_jump(c, 0x8fe833u); return;
}
__attribute__((noinline)) void fn_008fe833(X86 *RECOMP_CTX c) {
    {   /* 008fe833 ADD ESP,0x1c */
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
    c->eip = 0x8fe836u; recomp_jump(c, 0x8fecb6u); return;  /* 008fe836 JMP 0x8fecb6 */
}
__attribute__((noinline)) void fn_008fe83b(X86 *RECOMP_CTX c) {
    {   /* 008fe83b CMP byte ptr [ESP + 0x24],0x1 */
        uint32_t ad_ = (c->r[4] + 0x24u);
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
    if (!c->eflags_zf) { c->eip = 0x8fe840u; recomp_jump(c, 0x8fecd4u); return; }  /* 008fe840 JNE 0x8fecd4 */
    c->eip = 0x8fe840u; recomp_jump(c, 0x8fe846u); return;
}
__attribute__((noinline)) void fn_008fe846(X86 *RECOMP_CTX c) {
    {   /* 008fe846 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe848 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fe84du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8fe848u; recomp_jump(c, 0x8fe84du); return;
}
__attribute__((noinline)) void fn_008fe84d(X86 *RECOMP_CTX c) {
    {   /* 008fe84d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008fe850 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 008fe854 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x9u));  /* 008fe856 MOV dword ptr [ESP + 0xc],0x9 */
    if (c->eflags_zf) { c->eip = 0x8fe85eu; recomp_jump(c, 0x8fecb4u); return; }  /* 008fe85e JE 0x8fecb4 */
    c->eip = 0x8fe85eu; recomp_jump(c, 0x8fe864u); return;
}
__attribute__((noinline)) void fn_008fe864(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008fe864 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008fe868 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008fe86c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008fe86d MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008fe871 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe872 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe874 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe876 PUSH 0xdf */
        uint32_t v_ = 0xdfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe87b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe87c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe87d CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fe882u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fe87du; recomp_jump(c, 0x8fe882u); return;
}
__attribute__((noinline)) void fn_008fe882(X86 *RECOMP_CTX c) {
    {   /* 008fe882 ADD ESP,0x1c */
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
    c->eip = 0x8fe885u; recomp_jump(c, 0x8fecb6u); return;  /* 008fe885 JMP 0x8fecb6 */
}
__attribute__((noinline)) void fn_008fe88a(X86 *RECOMP_CTX c) {
    {   /* 008fe88a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x24u))) & 0xffu);  /* 008fe88c MOV AL,byte ptr [ESP + 0x24] */
    if (!c->eflags_zf) { c->eip = 0x8fe890u; recomp_jump(c, 0x8fe8deu); return; }  /* 008fe890 JNE 0x8fe8de */
    c->eip = 0x8fe890u; recomp_jump(c, 0x8fe892u); return;
}
__attribute__((noinline)) void fn_008fe892(X86 *RECOMP_CTX c) {
    {   /* 008fe892 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fe894u; recomp_jump(c, 0x8fecd4u); return; }  /* 008fe894 JNE 0x8fecd4 */
    c->eip = 0x8fe894u; recomp_jump(c, 0x8fe89au); return;
}
__attribute__((noinline)) void fn_008fe89a(X86 *RECOMP_CTX c) {
    {   /* 008fe89a PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe89c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fe8a1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8fe89cu; recomp_jump(c, 0x8fe8a1u); return;
}
__attribute__((noinline)) void fn_008fe8a1(X86 *RECOMP_CTX c) {
    {   /* 008fe8a1 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008fe8a4 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 008fe8a8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0xau));  /* 008fe8aa MOV dword ptr [ESP + 0xc],0xa */
    if (c->eflags_zf) { c->eip = 0x8fe8b2u; recomp_jump(c, 0x8fecb4u); return; }  /* 008fe8b2 JE 0x8fecb4 */
    c->eip = 0x8fe8b2u; recomp_jump(c, 0x8fe8b8u); return;
}
__attribute__((noinline)) void fn_008fe8b8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008fe8b8 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008fe8bc MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008fe8c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008fe8c1 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008fe8c5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe8c6 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe8c8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe8ca PUSH 0xca */
        uint32_t v_ = 0xcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe8cf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe8d0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe8d1 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fe8d6u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fe8d1u; recomp_jump(c, 0x8fe8d6u); return;
}
__attribute__((noinline)) void fn_008fe8d6(X86 *RECOMP_CTX c) {
    {   /* 008fe8d6 ADD ESP,0x1c */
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
    c->eip = 0x8fe8d9u; recomp_jump(c, 0x8fecb6u); return;  /* 008fe8d9 JMP 0x8fecb6 */
}
__attribute__((noinline)) void fn_008fe8de(X86 *RECOMP_CTX c) {
    {   /* 008fe8de CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fe8e0u; recomp_jump(c, 0x8fecd4u); return; }  /* 008fe8e0 JNE 0x8fecd4 */
    c->eip = 0x8fe8e0u; recomp_jump(c, 0x8fe8e6u); return;
}
__attribute__((noinline)) void fn_008fe8e6(X86 *RECOMP_CTX c) {
    {   /* 008fe8e6 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe8e8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fe8edu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8fe8e8u; recomp_jump(c, 0x8fe8edu); return;
}
__attribute__((noinline)) void fn_008fe8ed(X86 *RECOMP_CTX c) {
    {   /* 008fe8ed ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008fe8f0 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 008fe8f4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0xbu));  /* 008fe8f6 MOV dword ptr [ESP + 0xc],0xb */
    if (c->eflags_zf) { c->eip = 0x8fe8feu; recomp_jump(c, 0x8fecb4u); return; }  /* 008fe8fe JE 0x8fecb4 */
    c->eip = 0x8fe8feu; recomp_jump(c, 0x8fe904u); return;
}
__attribute__((noinline)) void fn_008fe904(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008fe904 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008fe908 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008fe90c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008fe90d MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008fe911 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe912 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe914 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe916 PUSH 0xd7 */
        uint32_t v_ = 0xd7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe91b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe91c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe91d CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fe922u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fe91du; recomp_jump(c, 0x8fe922u); return;
}
__attribute__((noinline)) void fn_008fe922(X86 *RECOMP_CTX c) {
    {   /* 008fe922 ADD ESP,0x1c */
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
    c->eip = 0x8fe925u; recomp_jump(c, 0x8fecb6u); return;  /* 008fe925 JMP 0x8fecb6 */
}
__attribute__((noinline)) void fn_008fe92a(X86 *RECOMP_CTX c) {
    {   /* 008fe92a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x34u))) & 0xffu);  /* 008fe92c MOV AL,byte ptr [ESP + 0x34] */
    if (c->eflags_zf) { c->eip = 0x8fe930u; recomp_jump(c, 0x8feaa8u); return; }  /* 008fe930 JE 0x8feaa8 */
    c->eip = 0x8fe930u; recomp_jump(c, 0x8fe936u); return;
}
__attribute__((noinline)) void fn_008fe936(X86 *RECOMP_CTX c) {
    {   /* 008fe936 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8fe938u; recomp_jump(c, 0x8fe958u); return; }  /* 008fe938 JE 0x8fe958 */
    c->eip = 0x8fe938u; recomp_jump(c, 0x8fe93au); return;
}
__attribute__((noinline)) void fn_008fe93a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f170u);  /* 008fe93a MOV EAX,dword ptr [0xb4f170] */
    {   /* 008fe93f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8fe941u; recomp_jump(c, 0x8fecdbu); return; }  /* 008fe941 JE 0x8fecdb */
    c->eip = 0x8fe941u; recomp_jump(c, 0x8fe947u); return;
}
__attribute__((noinline)) void fn_008fe947(X86 *RECOMP_CTX c) {
    {   /* 008fe947 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe949 PUSH 0xa5e718 */
        uint32_t v_ = 0xa5e718u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe94e CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x8fe950u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8fe94eu; recomp_jump(c, 0x8fe950u); return;
}
__attribute__((noinline)) void fn_008fe950(X86 *RECOMP_CTX c) {
    {   /* 008fe950 ADD ESP,0x8 */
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
    c->eip = 0x8fe953u; recomp_jump(c, 0x8fecdbu); return;  /* 008fe953 JMP 0x8fecdb */
}
__attribute__((noinline)) void fn_008fe958(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x40u))) & 0xffu);  /* 008fe958 MOV AL,byte ptr [ESP + 0x40] */
    {   /* 008fe95c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x3cu))) & 0xffu);  /* 008fe95e MOV AL,byte ptr [ESP + 0x3c] */
    if (!c->eflags_zf) { c->eip = 0x8fe962u; recomp_jump(c, 0x8fea08u); return; }  /* 008fe962 JNE 0x8fea08 */
    c->eip = 0x8fe962u; recomp_jump(c, 0x8fe968u); return;
}
__attribute__((noinline)) void fn_008fe968(X86 *RECOMP_CTX c) {
    {   /* 008fe968 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x24u))) & 0xffu);  /* 008fe96a MOV AL,byte ptr [ESP + 0x24] */
    if (!c->eflags_zf) { c->eip = 0x8fe96eu; recomp_jump(c, 0x8fe9bcu); return; }  /* 008fe96e JNE 0x8fe9bc */
    c->eip = 0x8fe96eu; recomp_jump(c, 0x8fe970u); return;
}
__attribute__((noinline)) void fn_008fe970(X86 *RECOMP_CTX c) {
    {   /* 008fe970 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fe972u; recomp_jump(c, 0x8fecd4u); return; }  /* 008fe972 JNE 0x8fecd4 */
    c->eip = 0x8fe972u; recomp_jump(c, 0x8fe978u); return;
}
__attribute__((noinline)) void fn_008fe978(X86 *RECOMP_CTX c) {
    {   /* 008fe978 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe97a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fe97fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8fe97au; recomp_jump(c, 0x8fe97fu); return;
}
__attribute__((noinline)) void fn_008fe97f(X86 *RECOMP_CTX c) {
    {   /* 008fe97f ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008fe982 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 008fe986 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0xcu));  /* 008fe988 MOV dword ptr [ESP + 0xc],0xc */
    if (c->eflags_zf) { c->eip = 0x8fe990u; recomp_jump(c, 0x8fecb4u); return; }  /* 008fe990 JE 0x8fecb4 */
    c->eip = 0x8fe990u; recomp_jump(c, 0x8fe996u); return;
}
__attribute__((noinline)) void fn_008fe996(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008fe996 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008fe99a MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008fe99e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008fe99f MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008fe9a3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe9a4 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe9a6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe9a8 PUSH 0xcd */
        uint32_t v_ = 0xcdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe9ad PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe9ae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe9af CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fe9b4u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fe9afu; recomp_jump(c, 0x8fe9b4u); return;
}
__attribute__((noinline)) void fn_008fe9b4(X86 *RECOMP_CTX c) {
    {   /* 008fe9b4 ADD ESP,0x1c */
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
    c->eip = 0x8fe9b7u; recomp_jump(c, 0x8fecb6u); return;  /* 008fe9b7 JMP 0x8fecb6 */
}
__attribute__((noinline)) void fn_008fe9bc(X86 *RECOMP_CTX c) {
    {   /* 008fe9bc CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fe9beu; recomp_jump(c, 0x8fecd4u); return; }  /* 008fe9be JNE 0x8fecd4 */
    c->eip = 0x8fe9beu; recomp_jump(c, 0x8fe9c4u); return;
}
__attribute__((noinline)) void fn_008fe9c4(X86 *RECOMP_CTX c) {
    {   /* 008fe9c4 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe9c6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fe9cbu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8fe9c6u; recomp_jump(c, 0x8fe9cbu); return;
}
__attribute__((noinline)) void fn_008fe9cb(X86 *RECOMP_CTX c) {
    {   /* 008fe9cb ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008fe9ce MOV dword ptr [ESP + 0x24],EAX */
    {   /* 008fe9d2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0xdu));  /* 008fe9d4 MOV dword ptr [ESP + 0xc],0xd */
    if (c->eflags_zf) { c->eip = 0x8fe9dcu; recomp_jump(c, 0x8fecb4u); return; }  /* 008fe9dc JE 0x8fecb4 */
    c->eip = 0x8fe9dcu; recomp_jump(c, 0x8fe9e2u); return;
}
__attribute__((noinline)) void fn_008fe9e2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008fe9e2 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008fe9e6 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008fe9ea PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008fe9eb MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008fe9ef PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe9f0 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe9f2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe9f4 PUSH 0xda */
        uint32_t v_ = 0xdau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe9f9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe9fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fe9fb CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fea00u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fe9fbu; recomp_jump(c, 0x8fea00u); return;
}
__attribute__((noinline)) void fn_008fea00(X86 *RECOMP_CTX c) {
    {   /* 008fea00 ADD ESP,0x1c */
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
    c->eip = 0x8fea03u; recomp_jump(c, 0x8fecb6u); return;  /* 008fea03 JMP 0x8fecb6 */
}
__attribute__((noinline)) void fn_008fea08(X86 *RECOMP_CTX c) {
    {   /* 008fea08 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x24u))) & 0xffu);  /* 008fea0a MOV AL,byte ptr [ESP + 0x24] */
    if (!c->eflags_zf) { c->eip = 0x8fea0eu; recomp_jump(c, 0x8fea5cu); return; }  /* 008fea0e JNE 0x8fea5c */
    c->eip = 0x8fea0eu; recomp_jump(c, 0x8fea10u); return;
}
__attribute__((noinline)) void fn_008fea10(X86 *RECOMP_CTX c) {
    {   /* 008fea10 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fea12u; recomp_jump(c, 0x8fecd4u); return; }  /* 008fea12 JNE 0x8fecd4 */
    c->eip = 0x8fea12u; recomp_jump(c, 0x8fea18u); return;
}
__attribute__((noinline)) void fn_008fea18(X86 *RECOMP_CTX c) {
    {   /* 008fea18 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fea1a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fea1fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8fea1au; recomp_jump(c, 0x8fea1fu); return;
}
__attribute__((noinline)) void fn_008fea1f(X86 *RECOMP_CTX c) {
    {   /* 008fea1f ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008fea22 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 008fea26 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0xeu));  /* 008fea28 MOV dword ptr [ESP + 0xc],0xe */
    if (c->eflags_zf) { c->eip = 0x8fea30u; recomp_jump(c, 0x8fecb4u); return; }  /* 008fea30 JE 0x8fecb4 */
    c->eip = 0x8fea30u; recomp_jump(c, 0x8fea36u); return;
}
__attribute__((noinline)) void fn_008fea36(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008fea36 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008fea3a MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008fea3e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008fea3f MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008fea43 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fea44 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fea46 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fea48 PUSH 0xd1 */
        uint32_t v_ = 0xd1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fea4d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fea4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fea4f CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fea54u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fea4fu; recomp_jump(c, 0x8fea54u); return;
}
__attribute__((noinline)) void fn_008fea54(X86 *RECOMP_CTX c) {
    {   /* 008fea54 ADD ESP,0x1c */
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
    c->eip = 0x8fea57u; recomp_jump(c, 0x8fecb6u); return;  /* 008fea57 JMP 0x8fecb6 */
}
__attribute__((noinline)) void fn_008fea5c(X86 *RECOMP_CTX c) {
    {   /* 008fea5c CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fea5eu; recomp_jump(c, 0x8fecd4u); return; }  /* 008fea5e JNE 0x8fecd4 */
    c->eip = 0x8fea5eu; recomp_jump(c, 0x8fea64u); return;
}
__attribute__((noinline)) void fn_008fea64(X86 *RECOMP_CTX c) {
    {   /* 008fea64 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fea66 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fea6bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8fea66u; recomp_jump(c, 0x8fea6bu); return;
}
__attribute__((noinline)) void fn_008fea6b(X86 *RECOMP_CTX c) {
    {   /* 008fea6b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008fea6e MOV dword ptr [ESP + 0x24],EAX */
    {   /* 008fea72 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0xfu));  /* 008fea74 MOV dword ptr [ESP + 0xc],0xf */
    if (c->eflags_zf) { c->eip = 0x8fea7cu; recomp_jump(c, 0x8fecb4u); return; }  /* 008fea7c JE 0x8fecb4 */
    c->eip = 0x8fea7cu; recomp_jump(c, 0x8fea82u); return;
}
__attribute__((noinline)) void fn_008fea82(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008fea82 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008fea86 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008fea8a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008fea8b MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008fea8f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fea90 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fea92 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fea94 PUSH 0xde */
        uint32_t v_ = 0xdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fea99 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fea9a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fea9b CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8feaa0u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fea9bu; recomp_jump(c, 0x8feaa0u); return;
}
__attribute__((noinline)) void fn_008feaa0(X86 *RECOMP_CTX c) {
    {   /* 008feaa0 ADD ESP,0x1c */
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
    c->eip = 0x8feaa3u; recomp_jump(c, 0x8fecb6u); return;  /* 008feaa3 JMP 0x8fecb6 */
}
__attribute__((noinline)) void fn_008feaa8(X86 *RECOMP_CTX c) {
    {   /* 008feaa8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8feaaau; recomp_jump(c, 0x8feacau); return; }  /* 008feaaa JE 0x8feaca */
    c->eip = 0x8feaaau; recomp_jump(c, 0x8feaacu); return;
}
__attribute__((noinline)) void fn_008feaac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f170u);  /* 008feaac MOV EAX,dword ptr [0xb4f170] */
    {   /* 008feab1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8feab3u; recomp_jump(c, 0x8fecdbu); return; }  /* 008feab3 JE 0x8fecdb */
    c->eip = 0x8feab3u; recomp_jump(c, 0x8feab9u); return;
}
__attribute__((noinline)) void fn_008feab9(X86 *RECOMP_CTX c) {
    {   /* 008feab9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feabb PUSH 0xa5e6d0 */
        uint32_t v_ = 0xa5e6d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feac0 CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x8feac2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8feac0u; recomp_jump(c, 0x8feac2u); return;
}
__attribute__((noinline)) void fn_008feac2(X86 *RECOMP_CTX c) {
    {   /* 008feac2 ADD ESP,0x8 */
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
    c->eip = 0x8feac5u; recomp_jump(c, 0x8fecdbu); return;  /* 008feac5 JMP 0x8fecdb */
}
__attribute__((noinline)) void fn_008feaca(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x40u))) & 0xffu);  /* 008feaca MOV AL,byte ptr [ESP + 0x40] */
    {   /* 008feace TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x3cu))) & 0xffu);  /* 008fead0 MOV AL,byte ptr [ESP + 0x3c] */
    if (!c->eflags_zf) { c->eip = 0x8fead4u; recomp_jump(c, 0x8fec26u); return; }  /* 008fead4 JNE 0x8fec26 */
    c->eip = 0x8fead4u; recomp_jump(c, 0x8feadau); return;
}
__attribute__((noinline)) void fn_008feada(X86 *RECOMP_CTX c) {
    {   /* 008feada TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x48u))) & 0xffu);  /* 008feadc MOV AL,byte ptr [ESP + 0x48] */
    if (!c->eflags_zf) { c->eip = 0x8feae0u; recomp_jump(c, 0x8feb86u); return; }  /* 008feae0 JNE 0x8feb86 */
    c->eip = 0x8feae0u; recomp_jump(c, 0x8feae6u); return;
}
__attribute__((noinline)) void fn_008feae6(X86 *RECOMP_CTX c) {
    {   /* 008feae6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x24u))) & 0xffu);  /* 008feae8 MOV AL,byte ptr [ESP + 0x24] */
    if (!c->eflags_zf) { c->eip = 0x8feaecu; recomp_jump(c, 0x8feb3au); return; }  /* 008feaec JNE 0x8feb3a */
    c->eip = 0x8feaecu; recomp_jump(c, 0x8feaeeu); return;
}
__attribute__((noinline)) void fn_008feaee(X86 *RECOMP_CTX c) {
    {   /* 008feaee CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8feaf0u; recomp_jump(c, 0x8fecd4u); return; }  /* 008feaf0 JNE 0x8fecd4 */
    c->eip = 0x8feaf0u; recomp_jump(c, 0x8feaf6u); return;
}
__attribute__((noinline)) void fn_008feaf6(X86 *RECOMP_CTX c) {
    {   /* 008feaf6 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feaf8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8feafdu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8feaf8u; recomp_jump(c, 0x8feafdu); return;
}
__attribute__((noinline)) void fn_008feafd(X86 *RECOMP_CTX c) {
    {   /* 008feafd ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008feb00 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 008feb04 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x10u));  /* 008feb06 MOV dword ptr [ESP + 0xc],0x10 */
    if (c->eflags_zf) { c->eip = 0x8feb0eu; recomp_jump(c, 0x8fecb4u); return; }  /* 008feb0e JE 0x8fecb4 */
    c->eip = 0x8feb0eu; recomp_jump(c, 0x8feb14u); return;
}
__attribute__((noinline)) void fn_008feb14(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008feb14 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008feb18 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008feb1c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008feb1d MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008feb21 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feb22 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feb24 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feb26 PUSH 0xcc */
        uint32_t v_ = 0xccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feb2b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feb2c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feb2d CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8feb32u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8feb2du; recomp_jump(c, 0x8feb32u); return;
}
__attribute__((noinline)) void fn_008feb32(X86 *RECOMP_CTX c) {
    {   /* 008feb32 ADD ESP,0x1c */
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
    c->eip = 0x8feb35u; recomp_jump(c, 0x8fecb6u); return;  /* 008feb35 JMP 0x8fecb6 */
}
__attribute__((noinline)) void fn_008feb3a(X86 *RECOMP_CTX c) {
    {   /* 008feb3a CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8feb3cu; recomp_jump(c, 0x8fecd4u); return; }  /* 008feb3c JNE 0x8fecd4 */
    c->eip = 0x8feb3cu; recomp_jump(c, 0x8feb42u); return;
}
__attribute__((noinline)) void fn_008feb42(X86 *RECOMP_CTX c) {
    {   /* 008feb42 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feb44 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8feb49u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8feb44u; recomp_jump(c, 0x8feb49u); return;
}
__attribute__((noinline)) void fn_008feb49(X86 *RECOMP_CTX c) {
    {   /* 008feb49 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008feb4c MOV dword ptr [ESP + 0x24],EAX */
    {   /* 008feb50 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x11u));  /* 008feb52 MOV dword ptr [ESP + 0xc],0x11 */
    if (c->eflags_zf) { c->eip = 0x8feb5au; recomp_jump(c, 0x8fecb4u); return; }  /* 008feb5a JE 0x8fecb4 */
    c->eip = 0x8feb5au; recomp_jump(c, 0x8feb60u); return;
}
__attribute__((noinline)) void fn_008feb60(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008feb60 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008feb64 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008feb68 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008feb69 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008feb6d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feb6e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feb70 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feb72 PUSH 0xce */
        uint32_t v_ = 0xceu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feb77 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feb78 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feb79 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8feb7eu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8feb79u; recomp_jump(c, 0x8feb7eu); return;
}
__attribute__((noinline)) void fn_008feb7e(X86 *RECOMP_CTX c) {
    {   /* 008feb7e ADD ESP,0x1c */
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
    c->eip = 0x8feb81u; recomp_jump(c, 0x8fecb6u); return;  /* 008feb81 JMP 0x8fecb6 */
}
__attribute__((noinline)) void fn_008feb86(X86 *RECOMP_CTX c) {
    {   /* 008feb86 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x24u))) & 0xffu);  /* 008feb88 MOV AL,byte ptr [ESP + 0x24] */
    if (!c->eflags_zf) { c->eip = 0x8feb8cu; recomp_jump(c, 0x8febdau); return; }  /* 008feb8c JNE 0x8febda */
    c->eip = 0x8feb8cu; recomp_jump(c, 0x8feb8eu); return;
}
__attribute__((noinline)) void fn_008feb8e(X86 *RECOMP_CTX c) {
    {   /* 008feb8e CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8feb90u; recomp_jump(c, 0x8fecd4u); return; }  /* 008feb90 JNE 0x8fecd4 */
    c->eip = 0x8feb90u; recomp_jump(c, 0x8feb96u); return;
}
__attribute__((noinline)) void fn_008feb96(X86 *RECOMP_CTX c) {
    {   /* 008feb96 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feb98 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8feb9du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8feb98u; recomp_jump(c, 0x8feb9du); return;
}
__attribute__((noinline)) void fn_008feb9d(X86 *RECOMP_CTX c) {
    {   /* 008feb9d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008feba0 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 008feba4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x12u));  /* 008feba6 MOV dword ptr [ESP + 0xc],0x12 */
    if (c->eflags_zf) { c->eip = 0x8febaeu; recomp_jump(c, 0x8fecb4u); return; }  /* 008febae JE 0x8fecb4 */
    c->eip = 0x8febaeu; recomp_jump(c, 0x8febb4u); return;
}
__attribute__((noinline)) void fn_008febb4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008febb4 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008febb8 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008febbc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008febbd MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008febc1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008febc2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008febc4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008febc6 PUSH 0xd9 */
        uint32_t v_ = 0xd9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008febcb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008febcc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008febcd CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8febd2u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8febcdu; recomp_jump(c, 0x8febd2u); return;
}
__attribute__((noinline)) void fn_008febd2(X86 *RECOMP_CTX c) {
    {   /* 008febd2 ADD ESP,0x1c */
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
    c->eip = 0x8febd5u; recomp_jump(c, 0x8fecb6u); return;  /* 008febd5 JMP 0x8fecb6 */
}
__attribute__((noinline)) void fn_008febda(X86 *RECOMP_CTX c) {
    {   /* 008febda CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8febdcu; recomp_jump(c, 0x8fecd4u); return; }  /* 008febdc JNE 0x8fecd4 */
    c->eip = 0x8febdcu; recomp_jump(c, 0x8febe2u); return;
}
__attribute__((noinline)) void fn_008febe2(X86 *RECOMP_CTX c) {
    {   /* 008febe2 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008febe4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8febe9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8febe4u; recomp_jump(c, 0x8febe9u); return;
}
__attribute__((noinline)) void fn_008febe9(X86 *RECOMP_CTX c) {
    {   /* 008febe9 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008febec MOV dword ptr [ESP + 0x24],EAX */
    {   /* 008febf0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x13u));  /* 008febf2 MOV dword ptr [ESP + 0xc],0x13 */
    if (c->eflags_zf) { c->eip = 0x8febfau; recomp_jump(c, 0x8fecb4u); return; }  /* 008febfa JE 0x8fecb4 */
    c->eip = 0x8febfau; recomp_jump(c, 0x8fec00u); return;
}
__attribute__((noinline)) void fn_008fec00(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008fec00 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008fec04 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008fec08 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008fec09 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008fec0d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fec0e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fec10 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fec12 PUSH 0xdb */
        uint32_t v_ = 0xdbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fec17 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fec18 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fec19 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fec1eu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fec19u; recomp_jump(c, 0x8fec1eu); return;
}
__attribute__((noinline)) void fn_008fec1e(X86 *RECOMP_CTX c) {
    {   /* 008fec1e ADD ESP,0x1c */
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
    c->eip = 0x8fec21u; recomp_jump(c, 0x8fecb6u); return;  /* 008fec21 JMP 0x8fecb6 */
}
__attribute__((noinline)) void fn_008fec26(X86 *RECOMP_CTX c) {
    {   /* 008fec26 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x24u))) & 0xffu);  /* 008fec28 MOV AL,byte ptr [ESP + 0x24] */
    if (!c->eflags_zf) { c->eip = 0x8fec2cu; recomp_jump(c, 0x8fec73u); return; }  /* 008fec2c JNE 0x8fec73 */
    c->eip = 0x8fec2cu; recomp_jump(c, 0x8fec2eu); return;
}
__attribute__((noinline)) void fn_008fec2e(X86 *RECOMP_CTX c) {
    {   /* 008fec2e CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fec30u; recomp_jump(c, 0x8fecd4u); return; }  /* 008fec30 JNE 0x8fecd4 */
    c->eip = 0x8fec30u; recomp_jump(c, 0x8fec36u); return;
}
__attribute__((noinline)) void fn_008fec36(X86 *RECOMP_CTX c) {
    {   /* 008fec36 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fec38 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fec3du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8fec38u; recomp_jump(c, 0x8fec3du); return;
}
__attribute__((noinline)) void fn_008fec3d(X86 *RECOMP_CTX c) {
    {   /* 008fec3d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008fec40 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 008fec44 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x14u));  /* 008fec46 MOV dword ptr [ESP + 0xc],0x14 */
    if (c->eflags_zf) { c->eip = 0x8fec4eu; recomp_jump(c, 0x8fecb4u); return; }  /* 008fec4e JE 0x8fecb4 */
    c->eip = 0x8fec4eu; recomp_jump(c, 0x8fec50u); return;
}
__attribute__((noinline)) void fn_008fec50(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008fec50 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008fec54 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008fec58 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008fec59 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008fec5d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fec5e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fec60 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fec62 PUSH 0xd0 */
        uint32_t v_ = 0xd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fec67 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fec68 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fec69 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fec6eu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fec69u; recomp_jump(c, 0x8fec6eu); return;
}
__attribute__((noinline)) void fn_008fec6e(X86 *RECOMP_CTX c) {
    {   /* 008fec6e ADD ESP,0x1c */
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
    c->eip = 0x8fec71u; recomp_jump(c, 0x8fecb6u); return;  /* 008fec71 JMP 0x8fecb6 */
}
__attribute__((noinline)) void fn_008fec73(X86 *RECOMP_CTX c) {
    {   /* 008fec73 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fec75u; recomp_jump(c, 0x8fecd4u); return; }  /* 008fec75 JNE 0x8fecd4 */
    c->eip = 0x8fec75u; recomp_jump(c, 0x8fec77u); return;
}
__attribute__((noinline)) void fn_008fec77(X86 *RECOMP_CTX c) {
    {   /* 008fec77 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fec79 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fec7eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8fec79u; recomp_jump(c, 0x8fec7eu); return;
}
__attribute__((noinline)) void fn_008fec7e(X86 *RECOMP_CTX c) {
    {   /* 008fec7e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008fec81 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 008fec85 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x15u));  /* 008fec87 MOV dword ptr [ESP + 0xc],0x15 */
    if (c->eflags_zf) { c->eip = 0x8fec8fu; recomp_jump(c, 0x8fecb4u); return; }  /* 008fec8f JE 0x8fecb4 */
    c->eip = 0x8fec8fu; recomp_jump(c, 0x8fec91u); return;
}
__attribute__((noinline)) void fn_008fec91(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008fec91 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008fec95 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008fec99 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008fec9a MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008fec9e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fec9f PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feca1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feca3 PUSH 0xdd */
        uint32_t v_ = 0xddu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feca8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feca9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fecaa CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fecafu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fecaau; recomp_jump(c, 0x8fecafu); return;
}
__attribute__((noinline)) void fn_008fecaf(X86 *RECOMP_CTX c) {
    {   /* 008fecaf ADD ESP,0x1c */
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
    c->eip = 0x8fecb2u; recomp_jump(c, 0x8fecb6u); return;  /* 008fecb2 JMP 0x8fecb6 */
}
__attribute__((noinline)) void fn_008fecb4(X86 *RECOMP_CTX c) {
    {   /* 008fecb4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8fecb4u; recomp_jump(c, 0x8fecb6u); return;
}
__attribute__((noinline)) void fn_008fecb6(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x24u);  /* 008fecb6 LEA EDX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008fecba MOV dword ptr [ESP + 0x24],EAX */
    {   /* 008fecbe PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8fecbeu; recomp_jump(c, 0x8fecbfu); return;
}
__attribute__((noinline)) void fn_008fecbf(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x18cu);  /* 008fecbf LEA ECX,dword ptr [ESI + 0x18c] */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 008fecc5 MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 008feccd CALL 0x856300 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fecd2u);
        recomp_call(c, 0x856300u);
    }
    c->eip = 0x8feccdu; recomp_jump(c, 0x8fecd2u); return;
}
__attribute__((noinline)) void fn_008fecd2(X86 *RECOMP_CTX c) {
    c->eip = 0x8fecd2u; recomp_jump(c, 0x8fecdbu); return;  /* 008fecd2 JMP 0x8fecdb */
}
__attribute__((noinline)) void fn_008fecd4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 008fecd4 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 008fecd8 INC word ptr [EAX] */
        uint32_t ad_ = c->r[0];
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
    c->eip = 0x8fecd8u; recomp_jump(c, 0x8fecdbu); return;
}
__attribute__((noinline)) void fn_008fecdb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 008fecdb MOV EAX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 008fecdf MOV ECX,dword ptr [ESP + 0x4] */
    wr8(c->r[0], (uint8_t)(0x0u));  /* 008fece3 MOV byte ptr [EAX],0x0 */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008fece6 MOV dword ptr FS:[0x0],ECX */
    {   /* 008feced POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008fecee ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 60u; recomp_return(c); return;  /* 008fecf1 RET 0x38 */
}
__attribute__((noinline)) void fn_008fed00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 008fed00 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008fed06 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fed08 PUSH 0x993ebd */
        uint32_t v_ = 0x993ebdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fed0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 008fed0e MOV AL,byte ptr [ESP + 0x28] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008fed12 MOV dword ptr FS:[0x0],ESP */
    {   /* 008fed19 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x28u));  /* 008fed1a MOV ESI,dword ptr [ESP + 0x28] */
    {   /* 008fed1e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fed1f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x34u))) & 0xffu);  /* 008fed21 MOV AL,byte ptr [ESP + 0x34] */
    c->r[7] = c->r[1];  /* 008fed25 MOV EDI,ECX */
    if (!c->eflags_zf) { c->eip = 0x8fed27u; recomp_jump(c, 0x8fee8fu); return; }  /* 008fed27 JNE 0x8fee8f */
    c->eip = 0x8fed27u; recomp_jump(c, 0x8fed2du); return;
}
__attribute__((noinline)) void fn_008fed2d(X86 *RECOMP_CTX c) {
    {   /* 008fed2d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fed2fu; recomp_jump(c, 0x8fee3du); return; }  /* 008fed2f JNE 0x8fee3d */
    c->eip = 0x8fed2fu; recomp_jump(c, 0x8fed35u); return;
}
__attribute__((noinline)) void fn_008fed35(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x3cu))) & 0xffu);  /* 008fed35 MOV AL,byte ptr [ESP + 0x3c] */
    {   /* 008fed39 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fed3bu; recomp_jump(c, 0x8fedebu); return; }  /* 008fed3b JNE 0x8fedeb */
    c->eip = 0x8fed3bu; recomp_jump(c, 0x8fed41u); return;
}
__attribute__((noinline)) void fn_008fed41(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x40u))) & 0xffu);  /* 008fed41 MOV AL,byte ptr [ESP + 0x40] */
    {   /* 008fed45 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 008fed47 MOV AL,byte ptr [ESP + 0x28] */
    if (!c->eflags_zf) { c->eip = 0x8fed4bu; recomp_jump(c, 0x8fed9cu); return; }  /* 008fed4b JNE 0x8fed9c */
    c->eip = 0x8fed4bu; recomp_jump(c, 0x8fed4du); return;
}
__attribute__((noinline)) void fn_008fed4d(X86 *RECOMP_CTX c) {
    {   /* 008fed4d CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fed4fu; recomp_jump(c, 0x8fefa1u); return; }  /* 008fed4f JNE 0x8fefa1 */
    c->eip = 0x8fed4fu; recomp_jump(c, 0x8fed55u); return;
}
__attribute__((noinline)) void fn_008fed55(X86 *RECOMP_CTX c) {
    {   /* 008fed55 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fed57 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fed5cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8fed57u; recomp_jump(c, 0x8fed5cu); return;
}
__attribute__((noinline)) void fn_008fed5c(X86 *RECOMP_CTX c) {
    {   /* 008fed5c ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 008fed5f MOV dword ptr [ESP + 0x28],EAX */
    {   /* 008fed63 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 008fed65 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x8fed6du; recomp_jump(c, 0x8fef81u); return; }  /* 008fed6d JE 0x8fef81 */
    c->eip = 0x8fed6du; recomp_jump(c, 0x8fed73u); return;
}
__attribute__((noinline)) void fn_008fed73(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008fed73 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008fed77 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008fed7b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fed7c XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 008fed7e MOV CL,byte ptr [ESI] */
    {   /* 008fed80 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008fed81 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008fed85 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fed87 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fed88 PUSH 0xe8 */
        uint32_t v_ = 0xe8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fed8d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fed8e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fed8f CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fed94u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fed8fu; recomp_jump(c, 0x8fed94u); return;
}
__attribute__((noinline)) void fn_008fed94(X86 *RECOMP_CTX c) {
    {   /* 008fed94 ADD ESP,0x1c */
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
    c->eip = 0x8fed97u; recomp_jump(c, 0x8fef83u); return;  /* 008fed97 JMP 0x8fef83 */
}
__attribute__((noinline)) void fn_008fed9c(X86 *RECOMP_CTX c) {
    {   /* 008fed9c CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fed9eu; recomp_jump(c, 0x8fefa1u); return; }  /* 008fed9e JNE 0x8fefa1 */
    c->eip = 0x8fed9eu; recomp_jump(c, 0x8feda4u); return;
}
__attribute__((noinline)) void fn_008feda4(X86 *RECOMP_CTX c) {
    {   /* 008feda4 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feda6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fedabu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8feda6u; recomp_jump(c, 0x8fedabu); return;
}
__attribute__((noinline)) void fn_008fedab(X86 *RECOMP_CTX c) {
    {   /* 008fedab ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 008fedae MOV dword ptr [ESP + 0x28],EAX */
    {   /* 008fedb2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x1u));  /* 008fedb4 MOV dword ptr [ESP + 0x10],0x1 */
    if (c->eflags_zf) { c->eip = 0x8fedbcu; recomp_jump(c, 0x8fef81u); return; }  /* 008fedbc JE 0x8fef81 */
    c->eip = 0x8fedbcu; recomp_jump(c, 0x8fedc2u); return;
}
__attribute__((noinline)) void fn_008fedc2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008fedc2 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008fedc6 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008fedca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fedcb XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 008fedcd MOV CL,byte ptr [ESI] */
    {   /* 008fedcf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008fedd0 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008fedd4 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fedd6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fedd7 PUSH 0xee */
        uint32_t v_ = 0xeeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feddc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feddd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fedde CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fede3u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8feddeu; recomp_jump(c, 0x8fede3u); return;
}
__attribute__((noinline)) void fn_008fede3(X86 *RECOMP_CTX c) {
    {   /* 008fede3 ADD ESP,0x1c */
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
    c->eip = 0x8fede6u; recomp_jump(c, 0x8fef83u); return;  /* 008fede6 JMP 0x8fef83 */
}
__attribute__((noinline)) void fn_008fedeb(X86 *RECOMP_CTX c) {
    {   /* 008fedeb CMP byte ptr [ESP + 0x28],0x1 */
        uint32_t ad_ = (c->r[4] + 0x28u);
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
    if (!c->eflags_zf) { c->eip = 0x8fedf0u; recomp_jump(c, 0x8fefa1u); return; }  /* 008fedf0 JNE 0x8fefa1 */
    c->eip = 0x8fedf0u; recomp_jump(c, 0x8fedf6u); return;
}
__attribute__((noinline)) void fn_008fedf6(X86 *RECOMP_CTX c) {
    {   /* 008fedf6 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fedf8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fedfdu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8fedf8u; recomp_jump(c, 0x8fedfdu); return;
}
__attribute__((noinline)) void fn_008fedfd(X86 *RECOMP_CTX c) {
    {   /* 008fedfd ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 008fee00 MOV dword ptr [ESP + 0x28],EAX */
    {   /* 008fee04 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x2u));  /* 008fee06 MOV dword ptr [ESP + 0x10],0x2 */
    if (c->eflags_zf) { c->eip = 0x8fee0eu; recomp_jump(c, 0x8fef81u); return; }  /* 008fee0e JE 0x8fef81 */
    c->eip = 0x8fee0eu; recomp_jump(c, 0x8fee14u); return;
}
__attribute__((noinline)) void fn_008fee14(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008fee14 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008fee18 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008fee1c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fee1d XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 008fee1f MOV CL,byte ptr [ESI] */
    {   /* 008fee21 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008fee22 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008fee26 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fee28 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fee29 PUSH 0xea */
        uint32_t v_ = 0xeau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fee2e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fee2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fee30 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fee35u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fee30u; recomp_jump(c, 0x8fee35u); return;
}
__attribute__((noinline)) void fn_008fee35(X86 *RECOMP_CTX c) {
    {   /* 008fee35 ADD ESP,0x1c */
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
    c->eip = 0x8fee38u; recomp_jump(c, 0x8fef83u); return;  /* 008fee38 JMP 0x8fef83 */
}
__attribute__((noinline)) void fn_008fee3d(X86 *RECOMP_CTX c) {
    {   /* 008fee3d CMP byte ptr [ESP + 0x28],0x1 */
        uint32_t ad_ = (c->r[4] + 0x28u);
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
    if (!c->eflags_zf) { c->eip = 0x8fee42u; recomp_jump(c, 0x8fefa1u); return; }  /* 008fee42 JNE 0x8fefa1 */
    c->eip = 0x8fee42u; recomp_jump(c, 0x8fee48u); return;
}
__attribute__((noinline)) void fn_008fee48(X86 *RECOMP_CTX c) {
    {   /* 008fee48 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fee4a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fee4fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8fee4au; recomp_jump(c, 0x8fee4fu); return;
}
__attribute__((noinline)) void fn_008fee4f(X86 *RECOMP_CTX c) {
    {   /* 008fee4f ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 008fee52 MOV dword ptr [ESP + 0x28],EAX */
    {   /* 008fee56 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3u));  /* 008fee58 MOV dword ptr [ESP + 0x10],0x3 */
    if (c->eflags_zf) { c->eip = 0x8fee60u; recomp_jump(c, 0x8fef81u); return; }  /* 008fee60 JE 0x8fef81 */
    c->eip = 0x8fee60u; recomp_jump(c, 0x8fee66u); return;
}
__attribute__((noinline)) void fn_008fee66(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008fee66 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008fee6a MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008fee6e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fee6f XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 008fee71 MOV CL,byte ptr [ESI] */
    {   /* 008fee73 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008fee74 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008fee78 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fee7a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fee7b PUSH 0xe9 */
        uint32_t v_ = 0xe9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fee80 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fee81 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fee82 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fee87u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fee82u; recomp_jump(c, 0x8fee87u); return;
}
__attribute__((noinline)) void fn_008fee87(X86 *RECOMP_CTX c) {
    {   /* 008fee87 ADD ESP,0x1c */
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
    c->eip = 0x8fee8au; recomp_jump(c, 0x8fef83u); return;  /* 008fee8a JMP 0x8fef83 */
}
__attribute__((noinline)) void fn_008fee8f(X86 *RECOMP_CTX c) {
    {   /* 008fee8f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fee91u; recomp_jump(c, 0x8fef3au); return; }  /* 008fee91 JNE 0x8fef3a */
    c->eip = 0x8fee91u; recomp_jump(c, 0x8fee97u); return;
}
__attribute__((noinline)) void fn_008fee97(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x3cu))) & 0xffu);  /* 008fee97 MOV AL,byte ptr [ESP + 0x3c] */
    {   /* 008fee9b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 008fee9d MOV AL,byte ptr [ESP + 0x28] */
    if (!c->eflags_zf) { c->eip = 0x8feea1u; recomp_jump(c, 0x8feef2u); return; }  /* 008feea1 JNE 0x8feef2 */
    c->eip = 0x8feea1u; recomp_jump(c, 0x8feea3u); return;
}
__attribute__((noinline)) void fn_008feea3(X86 *RECOMP_CTX c) {
    {   /* 008feea3 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8feea5u; recomp_jump(c, 0x8fefa1u); return; }  /* 008feea5 JNE 0x8fefa1 */
    c->eip = 0x8feea5u; recomp_jump(c, 0x8feeabu); return;
}
__attribute__((noinline)) void fn_008feeab(X86 *RECOMP_CTX c) {
    {   /* 008feeab PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feead CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8feeb2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8feeadu; recomp_jump(c, 0x8feeb2u); return;
}
__attribute__((noinline)) void fn_008feeb2(X86 *RECOMP_CTX c) {
    {   /* 008feeb2 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 008feeb5 MOV dword ptr [ESP + 0x28],EAX */
    {   /* 008feeb9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x4u));  /* 008feebb MOV dword ptr [ESP + 0x10],0x4 */
    if (c->eflags_zf) { c->eip = 0x8feec3u; recomp_jump(c, 0x8fef81u); return; }  /* 008feec3 JE 0x8fef81 */
    c->eip = 0x8feec3u; recomp_jump(c, 0x8feec9u); return;
}
__attribute__((noinline)) void fn_008feec9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008feec9 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008feecd MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008feed1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feed2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 008feed4 MOV CL,byte ptr [ESI] */
    {   /* 008feed6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008feed7 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008feedb PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feedd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feede PUSH 0xeb */
        uint32_t v_ = 0xebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feee3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feee4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feee5 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8feeeau);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8feee5u; recomp_jump(c, 0x8feeeau); return;
}
__attribute__((noinline)) void fn_008feeea(X86 *RECOMP_CTX c) {
    {   /* 008feeea ADD ESP,0x1c */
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
    c->eip = 0x8feeedu; recomp_jump(c, 0x8fef83u); return;  /* 008feeed JMP 0x8fef83 */
}
__attribute__((noinline)) void fn_008feef2(X86 *RECOMP_CTX c) {
    {   /* 008feef2 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8feef4u; recomp_jump(c, 0x8fefa1u); return; }  /* 008feef4 JNE 0x8fefa1 */
    c->eip = 0x8feef4u; recomp_jump(c, 0x8feefau); return;
}
__attribute__((noinline)) void fn_008feefa(X86 *RECOMP_CTX c) {
    {   /* 008feefa PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008feefc CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fef01u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8feefcu; recomp_jump(c, 0x8fef01u); return;
}
__attribute__((noinline)) void fn_008fef01(X86 *RECOMP_CTX c) {
    {   /* 008fef01 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 008fef04 MOV dword ptr [ESP + 0x28],EAX */
    {   /* 008fef08 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x5u));  /* 008fef0a MOV dword ptr [ESP + 0x10],0x5 */
    if (c->eflags_zf) { c->eip = 0x8fef12u; recomp_jump(c, 0x8fef81u); return; }  /* 008fef12 JE 0x8fef81 */
    c->eip = 0x8fef12u; recomp_jump(c, 0x8fef14u); return;
}
__attribute__((noinline)) void fn_008fef14(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008fef14 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008fef18 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008fef1c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fef1d XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 008fef1f MOV CL,byte ptr [ESI] */
    {   /* 008fef21 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008fef22 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008fef26 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fef28 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fef29 PUSH 0xed */
        uint32_t v_ = 0xedu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fef2e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fef2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fef30 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fef35u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fef30u; recomp_jump(c, 0x8fef35u); return;
}
__attribute__((noinline)) void fn_008fef35(X86 *RECOMP_CTX c) {
    {   /* 008fef35 ADD ESP,0x1c */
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
    c->eip = 0x8fef38u; recomp_jump(c, 0x8fef83u); return;  /* 008fef38 JMP 0x8fef83 */
}
__attribute__((noinline)) void fn_008fef3a(X86 *RECOMP_CTX c) {
    {   /* 008fef3a CMP byte ptr [ESP + 0x28],0x1 */
        uint32_t ad_ = (c->r[4] + 0x28u);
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
    if (!c->eflags_zf) { c->eip = 0x8fef3fu; recomp_jump(c, 0x8fefa1u); return; }  /* 008fef3f JNE 0x8fefa1 */
    c->eip = 0x8fef3fu; recomp_jump(c, 0x8fef41u); return;
}
__attribute__((noinline)) void fn_008fef41(X86 *RECOMP_CTX c) {
    {   /* 008fef41 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fef43 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fef48u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8fef43u; recomp_jump(c, 0x8fef48u); return;
}
__attribute__((noinline)) void fn_008fef48(X86 *RECOMP_CTX c) {
    {   /* 008fef48 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 008fef4b MOV dword ptr [ESP + 0x28],EAX */
    {   /* 008fef4f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x6u));  /* 008fef51 MOV dword ptr [ESP + 0x10],0x6 */
    if (c->eflags_zf) { c->eip = 0x8fef59u; recomp_jump(c, 0x8fef81u); return; }  /* 008fef59 JE 0x8fef81 */
    c->eip = 0x8fef59u; recomp_jump(c, 0x8fef5bu); return;
}
__attribute__((noinline)) void fn_008fef5b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008fef5b MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008fef5f MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008fef63 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fef64 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 008fef66 MOV CL,byte ptr [ESI] */
    {   /* 008fef68 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008fef69 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008fef6d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fef6f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fef70 PUSH 0xec */
        uint32_t v_ = 0xecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fef75 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fef76 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fef77 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fef7cu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8fef77u; recomp_jump(c, 0x8fef7cu); return;
}
__attribute__((noinline)) void fn_008fef7c(X86 *RECOMP_CTX c) {
    {   /* 008fef7c ADD ESP,0x1c */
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
    c->eip = 0x8fef7fu; recomp_jump(c, 0x8fef83u); return;  /* 008fef7f JMP 0x8fef83 */
}
__attribute__((noinline)) void fn_008fef81(X86 *RECOMP_CTX c) {
    {   /* 008fef81 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8fef81u; recomp_jump(c, 0x8fef83u); return;
}
__attribute__((noinline)) void fn_008fef83(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 008fef83 MOV dword ptr [ESP + 0x28],EAX */
    c->r[0] = (c->r[4] + 0x28u);  /* 008fef87 LEA EAX,dword ptr [ESP + 0x28] */
    c->r[1] = (c->r[7] + 0x18cu);  /* 008fef8b LEA ECX,dword ptr [EDI + 0x18c] */
    {   /* 008fef91 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 008fef92 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 008fef9a CALL 0x856300 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fef9fu);
        recomp_call(c, 0x856300u);
    }
    c->eip = 0x8fef9au; recomp_jump(c, 0x8fef9fu); return;
}
__attribute__((noinline)) void fn_008fef9f(X86 *RECOMP_CTX c) {
    c->eip = 0x8fef9fu; recomp_jump(c, 0x8fefa8u); return;  /* 008fef9f JMP 0x8fefa8 */
}
__attribute__((noinline)) void fn_008fefa1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 008fefa1 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 008fefa5 INC word ptr [EAX] */
        uint32_t ad_ = c->r[0];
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
    c->eip = 0x8fefa5u; recomp_jump(c, 0x8fefa8u); return;
}
__attribute__((noinline)) void fn_008fefa8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 008fefa8 MOV ECX,dword ptr [ESP + 0x8] */
    wr8(c->r[6], (uint8_t)(0x0u));  /* 008fefac MOV byte ptr [ESI],0x0 */
    {   /* 008fefaf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008fefb0 MOV dword ptr FS:[0x0],ECX */
    {   /* 008fefb7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008fefb8 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 48u; recomp_return(c); return;  /* 008fefbb RET 0x2c */
}
__attribute__((noinline)) void fn_008fefc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 008fefc0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008fefc6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fefc8 PUSH 0x993f1d */
        uint32_t v_ = 0x993f1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fefcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 008fefce MOV AL,byte ptr [ESP + 0x2c] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008fefd2 MOV dword ptr FS:[0x0],ESP */
    {   /* 008fefd9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 008fefda MOV ESI,dword ptr [ESP + 0x2c] */
    {   /* 008fefde PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fefdf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 008fefe1 MOV AL,byte ptr [ESP + 0x38] */
    c->r[7] = c->r[1];  /* 008fefe5 MOV EDI,ECX */
    if (!c->eflags_zf) { c->eip = 0x8fefe7u; recomp_jump(c, 0x8ff163u); return; }  /* 008fefe7 JNE 0x8ff163 */
    c->eip = 0x8fefe7u; recomp_jump(c, 0x8fefedu); return;
}
__attribute__((noinline)) void fn_008fefed(X86 *RECOMP_CTX c) {
    {   /* 008fefed TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fefefu; recomp_jump(c, 0x8ff10cu); return; }  /* 008fefef JNE 0x8ff10c */
    c->eip = 0x8fefefu; recomp_jump(c, 0x8feff5u); return;
}
__attribute__((noinline)) void fn_008feff5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x40u))) & 0xffu);  /* 008feff5 MOV AL,byte ptr [ESP + 0x40] */
    {   /* 008feff9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8feffbu; recomp_jump(c, 0x8ff0b5u); return; }  /* 008feffb JNE 0x8ff0b5 */
    c->eip = 0x8feffbu; recomp_jump(c, 0x8ff001u); return;
}
__attribute__((noinline)) void fn_008ff001(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x44u))) & 0xffu);  /* 008ff001 MOV AL,byte ptr [ESP + 0x44] */
    {   /* 008ff005 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 008ff007 MOV AL,byte ptr [ESP + 0x2c] */
    if (!c->eflags_zf) { c->eip = 0x8ff00bu; recomp_jump(c, 0x8ff061u); return; }  /* 008ff00b JNE 0x8ff061 */
    c->eip = 0x8ff00bu; recomp_jump(c, 0x8ff00du); return;
}
__attribute__((noinline)) void fn_008ff00d(X86 *RECOMP_CTX c) {
    {   /* 008ff00d CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff00fu; recomp_jump(c, 0x8ff284u); return; }  /* 008ff00f JNE 0x8ff284 */
    c->eip = 0x8ff00fu; recomp_jump(c, 0x8ff015u); return;
}
__attribute__((noinline)) void fn_008ff015(X86 *RECOMP_CTX c) {
    {   /* 008ff015 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff017 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff01cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff017u; recomp_jump(c, 0x8ff01cu); return;
}
__attribute__((noinline)) void fn_008ff01c(X86 *RECOMP_CTX c) {
    {   /* 008ff01c ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 008ff01f MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 008ff023 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 008ff025 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x8ff02du; recomp_jump(c, 0x8ff264u); return; }  /* 008ff02d JE 0x8ff264 */
    c->eip = 0x8ff02du; recomp_jump(c, 0x8ff033u); return;
}
__attribute__((noinline)) void fn_008ff033(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff033 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008ff037 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008ff03b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008ff03c MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 008ff040 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff041 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 008ff043 MOV DL,byte ptr [ESI] */
    {   /* 008ff045 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff046 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 008ff04a PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff04c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff04d PUSH 0xf6 */
        uint32_t v_ = 0xf6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff052 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff053 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff054 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff059u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff054u; recomp_jump(c, 0x8ff059u); return;
}
__attribute__((noinline)) void fn_008ff059(X86 *RECOMP_CTX c) {
    {   /* 008ff059 ADD ESP,0x20 */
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
    c->eip = 0x8ff05cu; recomp_jump(c, 0x8ff266u); return;  /* 008ff05c JMP 0x8ff266 */
}
__attribute__((noinline)) void fn_008ff061(X86 *RECOMP_CTX c) {
    {   /* 008ff061 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff063u; recomp_jump(c, 0x8ff284u); return; }  /* 008ff063 JNE 0x8ff284 */
    c->eip = 0x8ff063u; recomp_jump(c, 0x8ff069u); return;
}
__attribute__((noinline)) void fn_008ff069(X86 *RECOMP_CTX c) {
    {   /* 008ff069 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff06b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff070u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff06bu; recomp_jump(c, 0x8ff070u); return;
}
__attribute__((noinline)) void fn_008ff070(X86 *RECOMP_CTX c) {
    {   /* 008ff070 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 008ff073 MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 008ff077 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x1u));  /* 008ff079 MOV dword ptr [ESP + 0x10],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ff081u; recomp_jump(c, 0x8ff264u); return; }  /* 008ff081 JE 0x8ff264 */
    c->eip = 0x8ff081u; recomp_jump(c, 0x8ff087u); return;
}
__attribute__((noinline)) void fn_008ff087(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff087 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008ff08b MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008ff08f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008ff090 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 008ff094 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff095 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 008ff097 MOV DL,byte ptr [ESI] */
    {   /* 008ff099 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff09a MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 008ff09e PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff0a0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff0a1 PUSH 0xfc */
        uint32_t v_ = 0xfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff0a6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff0a7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff0a8 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff0adu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff0a8u; recomp_jump(c, 0x8ff0adu); return;
}
__attribute__((noinline)) void fn_008ff0ad(X86 *RECOMP_CTX c) {
    {   /* 008ff0ad ADD ESP,0x20 */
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
    c->eip = 0x8ff0b0u; recomp_jump(c, 0x8ff266u); return;  /* 008ff0b0 JMP 0x8ff266 */
}
__attribute__((noinline)) void fn_008ff0b5(X86 *RECOMP_CTX c) {
    {   /* 008ff0b5 CMP byte ptr [ESP + 0x2c],0x1 */
        uint32_t ad_ = (c->r[4] + 0x2cu);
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
    if (!c->eflags_zf) { c->eip = 0x8ff0bau; recomp_jump(c, 0x8ff284u); return; }  /* 008ff0ba JNE 0x8ff284 */
    c->eip = 0x8ff0bau; recomp_jump(c, 0x8ff0c0u); return;
}
__attribute__((noinline)) void fn_008ff0c0(X86 *RECOMP_CTX c) {
    {   /* 008ff0c0 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff0c2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff0c7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff0c2u; recomp_jump(c, 0x8ff0c7u); return;
}
__attribute__((noinline)) void fn_008ff0c7(X86 *RECOMP_CTX c) {
    {   /* 008ff0c7 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 008ff0ca MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 008ff0ce TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x2u));  /* 008ff0d0 MOV dword ptr [ESP + 0x10],0x2 */
    if (c->eflags_zf) { c->eip = 0x8ff0d8u; recomp_jump(c, 0x8ff264u); return; }  /* 008ff0d8 JE 0x8ff264 */
    c->eip = 0x8ff0d8u; recomp_jump(c, 0x8ff0deu); return;
}
__attribute__((noinline)) void fn_008ff0de(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff0de MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008ff0e2 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008ff0e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008ff0e7 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 008ff0eb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff0ec XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 008ff0ee MOV DL,byte ptr [ESI] */
    {   /* 008ff0f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff0f1 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 008ff0f5 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff0f7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff0f8 PUSH 0xf8 */
        uint32_t v_ = 0xf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff0fd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff0fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff0ff CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff104u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff0ffu; recomp_jump(c, 0x8ff104u); return;
}
__attribute__((noinline)) void fn_008ff104(X86 *RECOMP_CTX c) {
    {   /* 008ff104 ADD ESP,0x20 */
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
    c->eip = 0x8ff107u; recomp_jump(c, 0x8ff266u); return;  /* 008ff107 JMP 0x8ff266 */
}
__attribute__((noinline)) void fn_008ff10c(X86 *RECOMP_CTX c) {
    {   /* 008ff10c CMP byte ptr [ESP + 0x2c],0x1 */
        uint32_t ad_ = (c->r[4] + 0x2cu);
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
    if (!c->eflags_zf) { c->eip = 0x8ff111u; recomp_jump(c, 0x8ff284u); return; }  /* 008ff111 JNE 0x8ff284 */
    c->eip = 0x8ff111u; recomp_jump(c, 0x8ff117u); return;
}
__attribute__((noinline)) void fn_008ff117(X86 *RECOMP_CTX c) {
    {   /* 008ff117 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff119 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff11eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff119u; recomp_jump(c, 0x8ff11eu); return;
}
__attribute__((noinline)) void fn_008ff11e(X86 *RECOMP_CTX c) {
    {   /* 008ff11e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 008ff121 MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 008ff125 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3u));  /* 008ff127 MOV dword ptr [ESP + 0x10],0x3 */
    if (c->eflags_zf) { c->eip = 0x8ff12fu; recomp_jump(c, 0x8ff264u); return; }  /* 008ff12f JE 0x8ff264 */
    c->eip = 0x8ff12fu; recomp_jump(c, 0x8ff135u); return;
}
__attribute__((noinline)) void fn_008ff135(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff135 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008ff139 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008ff13d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008ff13e MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 008ff142 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff143 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 008ff145 MOV DL,byte ptr [ESI] */
    {   /* 008ff147 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff148 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 008ff14c PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff14e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff14f PUSH 0xf7 */
        uint32_t v_ = 0xf7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff154 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff155 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff156 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff15bu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff156u; recomp_jump(c, 0x8ff15bu); return;
}
__attribute__((noinline)) void fn_008ff15b(X86 *RECOMP_CTX c) {
    {   /* 008ff15b ADD ESP,0x20 */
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
    c->eip = 0x8ff15eu; recomp_jump(c, 0x8ff266u); return;  /* 008ff15e JMP 0x8ff266 */
}
__attribute__((noinline)) void fn_008ff163(X86 *RECOMP_CTX c) {
    {   /* 008ff163 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff165u; recomp_jump(c, 0x8ff218u); return; }  /* 008ff165 JNE 0x8ff218 */
    c->eip = 0x8ff165u; recomp_jump(c, 0x8ff16bu); return;
}
__attribute__((noinline)) void fn_008ff16b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x40u))) & 0xffu);  /* 008ff16b MOV AL,byte ptr [ESP + 0x40] */
    {   /* 008ff16f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 008ff171 MOV AL,byte ptr [ESP + 0x2c] */
    if (!c->eflags_zf) { c->eip = 0x8ff175u; recomp_jump(c, 0x8ff1cbu); return; }  /* 008ff175 JNE 0x8ff1cb */
    c->eip = 0x8ff175u; recomp_jump(c, 0x8ff177u); return;
}
__attribute__((noinline)) void fn_008ff177(X86 *RECOMP_CTX c) {
    {   /* 008ff177 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff179u; recomp_jump(c, 0x8ff284u); return; }  /* 008ff179 JNE 0x8ff284 */
    c->eip = 0x8ff179u; recomp_jump(c, 0x8ff17fu); return;
}
__attribute__((noinline)) void fn_008ff17f(X86 *RECOMP_CTX c) {
    {   /* 008ff17f PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff181 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff186u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff181u; recomp_jump(c, 0x8ff186u); return;
}
__attribute__((noinline)) void fn_008ff186(X86 *RECOMP_CTX c) {
    {   /* 008ff186 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 008ff189 MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 008ff18d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x4u));  /* 008ff18f MOV dword ptr [ESP + 0x10],0x4 */
    if (c->eflags_zf) { c->eip = 0x8ff197u; recomp_jump(c, 0x8ff264u); return; }  /* 008ff197 JE 0x8ff264 */
    c->eip = 0x8ff197u; recomp_jump(c, 0x8ff19du); return;
}
__attribute__((noinline)) void fn_008ff19d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff19d MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008ff1a1 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008ff1a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008ff1a6 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 008ff1aa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff1ab XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 008ff1ad MOV DL,byte ptr [ESI] */
    {   /* 008ff1af PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff1b0 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 008ff1b4 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff1b6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff1b7 PUSH 0xf9 */
        uint32_t v_ = 0xf9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff1bc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff1bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff1be CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff1c3u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff1beu; recomp_jump(c, 0x8ff1c3u); return;
}
__attribute__((noinline)) void fn_008ff1c3(X86 *RECOMP_CTX c) {
    {   /* 008ff1c3 ADD ESP,0x20 */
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
    c->eip = 0x8ff1c6u; recomp_jump(c, 0x8ff266u); return;  /* 008ff1c6 JMP 0x8ff266 */
}
__attribute__((noinline)) void fn_008ff1cb(X86 *RECOMP_CTX c) {
    {   /* 008ff1cb CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff1cdu; recomp_jump(c, 0x8ff284u); return; }  /* 008ff1cd JNE 0x8ff284 */
    c->eip = 0x8ff1cdu; recomp_jump(c, 0x8ff1d3u); return;
}
__attribute__((noinline)) void fn_008ff1d3(X86 *RECOMP_CTX c) {
    {   /* 008ff1d3 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff1d5 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff1dau);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff1d5u; recomp_jump(c, 0x8ff1dau); return;
}
__attribute__((noinline)) void fn_008ff1da(X86 *RECOMP_CTX c) {
    {   /* 008ff1da ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 008ff1dd MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 008ff1e1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x5u));  /* 008ff1e3 MOV dword ptr [ESP + 0x10],0x5 */
    if (c->eflags_zf) { c->eip = 0x8ff1ebu; recomp_jump(c, 0x8ff264u); return; }  /* 008ff1eb JE 0x8ff264 */
    c->eip = 0x8ff1ebu; recomp_jump(c, 0x8ff1edu); return;
}
__attribute__((noinline)) void fn_008ff1ed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff1ed MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008ff1f1 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008ff1f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008ff1f6 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 008ff1fa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff1fb XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 008ff1fd MOV DL,byte ptr [ESI] */
    {   /* 008ff1ff PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff200 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 008ff204 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff206 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff207 PUSH 0xfb */
        uint32_t v_ = 0xfbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff20c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff20d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff20e CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff213u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff20eu; recomp_jump(c, 0x8ff213u); return;
}
__attribute__((noinline)) void fn_008ff213(X86 *RECOMP_CTX c) {
    {   /* 008ff213 ADD ESP,0x20 */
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
    c->eip = 0x8ff216u; recomp_jump(c, 0x8ff266u); return;  /* 008ff216 JMP 0x8ff266 */
}
__attribute__((noinline)) void fn_008ff218(X86 *RECOMP_CTX c) {
    {   /* 008ff218 CMP byte ptr [ESP + 0x2c],0x1 */
        uint32_t ad_ = (c->r[4] + 0x2cu);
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
    if (!c->eflags_zf) { c->eip = 0x8ff21du; recomp_jump(c, 0x8ff284u); return; }  /* 008ff21d JNE 0x8ff284 */
    c->eip = 0x8ff21du; recomp_jump(c, 0x8ff21fu); return;
}
__attribute__((noinline)) void fn_008ff21f(X86 *RECOMP_CTX c) {
    {   /* 008ff21f PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff221 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff226u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff221u; recomp_jump(c, 0x8ff226u); return;
}
__attribute__((noinline)) void fn_008ff226(X86 *RECOMP_CTX c) {
    {   /* 008ff226 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 008ff229 MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 008ff22d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x6u));  /* 008ff22f MOV dword ptr [ESP + 0x10],0x6 */
    if (c->eflags_zf) { c->eip = 0x8ff237u; recomp_jump(c, 0x8ff264u); return; }  /* 008ff237 JE 0x8ff264 */
    c->eip = 0x8ff237u; recomp_jump(c, 0x8ff239u); return;
}
__attribute__((noinline)) void fn_008ff239(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff239 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008ff23d MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008ff241 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008ff242 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 008ff246 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff247 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 008ff249 MOV DL,byte ptr [ESI] */
    {   /* 008ff24b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff24c MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 008ff250 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff252 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff253 PUSH 0xfa */
        uint32_t v_ = 0xfau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff258 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff259 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff25a CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff25fu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff25au; recomp_jump(c, 0x8ff25fu); return;
}
__attribute__((noinline)) void fn_008ff25f(X86 *RECOMP_CTX c) {
    {   /* 008ff25f ADD ESP,0x20 */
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
    c->eip = 0x8ff262u; recomp_jump(c, 0x8ff266u); return;  /* 008ff262 JMP 0x8ff266 */
}
__attribute__((noinline)) void fn_008ff264(X86 *RECOMP_CTX c) {
    {   /* 008ff264 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8ff264u; recomp_jump(c, 0x8ff266u); return;
}
__attribute__((noinline)) void fn_008ff266(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x2cu);  /* 008ff266 LEA EDX,dword ptr [ESP + 0x2c] */
    c->r[1] = (c->r[7] + 0x18cu);  /* 008ff26a LEA ECX,dword ptr [EDI + 0x18c] */
    {   /* 008ff270 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff271 MOV dword ptr [ESP + 0x30],EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 008ff275 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 008ff27d CALL 0x856300 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff282u);
        recomp_call(c, 0x856300u);
    }
    c->eip = 0x8ff27du; recomp_jump(c, 0x8ff282u); return;
}
__attribute__((noinline)) void fn_008ff282(X86 *RECOMP_CTX c) {
    c->eip = 0x8ff282u; recomp_jump(c, 0x8ff28bu); return;  /* 008ff282 JMP 0x8ff28b */
}
__attribute__((noinline)) void fn_008ff284(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 008ff284 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 008ff288 INC word ptr [EAX] */
        uint32_t ad_ = c->r[0];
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
    c->eip = 0x8ff288u; recomp_jump(c, 0x8ff28bu); return;
}
__attribute__((noinline)) void fn_008ff28b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 008ff28b MOV ECX,dword ptr [ESP + 0x8] */
    wr8(c->r[6], (uint8_t)(0x0u));  /* 008ff28f MOV byte ptr [ESI],0x0 */
    {   /* 008ff292 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008ff293 MOV dword ptr FS:[0x0],ECX */
    {   /* 008ff29a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008ff29b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 52u; recomp_return(c); return;  /* 008ff29e RET 0x30 */
}
__attribute__((noinline)) void fn_008ff2b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 008ff2b0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008ff2b6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff2b8 PUSH 0x993f46 */
        uint32_t v_ = 0x993f46u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff2bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x3cu))) & 0xffu);  /* 008ff2be MOV AL,byte ptr [ESP + 0x3c] */
    {   /* 008ff2c2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008ff2c4 MOV dword ptr FS:[0x0],ESP */
    {   /* 008ff2cb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008ff2cc MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x8ff2ceu; recomp_jump(c, 0x8ff3a9u); return; }  /* 008ff2ce JE 0x8ff3a9 */
    c->eip = 0x8ff2ceu; recomp_jump(c, 0x8ff2d4u); return;
}
__attribute__((noinline)) void fn_008ff2d4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 008ff2d4 MOV AL,byte ptr [ESP + 0x28] */
    {   /* 008ff2d8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x20u))) & 0xffu);  /* 008ff2da MOV AL,byte ptr [ESP + 0x20] */
    if (!c->eflags_zf) { c->eip = 0x8ff2deu; recomp_jump(c, 0x8ff339u); return; }  /* 008ff2de JNE 0x8ff339 */
    c->eip = 0x8ff2deu; recomp_jump(c, 0x8ff2e0u); return;
}
__attribute__((noinline)) void fn_008ff2e0(X86 *RECOMP_CTX c) {
    {   /* 008ff2e0 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff2e2u; recomp_jump(c, 0x8ff320u); return; }  /* 008ff2e2 JNE 0x8ff320 */
    c->eip = 0x8ff2e2u; recomp_jump(c, 0x8ff2e4u); return;
}
__attribute__((noinline)) void fn_008ff2e4(X86 *RECOMP_CTX c) {
    {   /* 008ff2e4 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff2e6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff2ebu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff2e6u; recomp_jump(c, 0x8ff2ebu); return;
}
__attribute__((noinline)) void fn_008ff2eb(X86 *RECOMP_CTX c) {
    {   /* 008ff2eb ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 008ff2ee MOV dword ptr [ESP + 0x40],EAX */
    {   /* 008ff2f2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 008ff2f4 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x8ff2fcu; recomp_jump(c, 0x8ff379u); return; }  /* 008ff2fc JE 0x8ff379 */
    c->eip = 0x8ff2fcu; recomp_jump(c, 0x8ff2feu); return;
}
__attribute__((noinline)) void fn_008ff2fe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff2fe MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 008ff302 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 008ff304 MOV DL,byte ptr [ECX] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008ff306 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008ff30a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff30c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff30e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff30f PUSH 0x10d */
        uint32_t v_ = 0x10du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff314 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff315 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff316 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff31bu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff316u; recomp_jump(c, 0x8ff31bu); return;
}
__attribute__((noinline)) void fn_008ff31b(X86 *RECOMP_CTX c) {
    {   /* 008ff31b ADD ESP,0x18 */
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
    c->eip = 0x8ff31eu; recomp_jump(c, 0x8ff37bu); return;  /* 008ff31e JMP 0x8ff37b */
}
__attribute__((noinline)) void fn_008ff320(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 008ff320 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 008ff324 INC word ptr [EAX] */
        uint32_t ad_ = c->r[0];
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
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 008ff327 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008ff32b MOV dword ptr FS:[0x0],ECX */
    {   /* 008ff332 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008ff333 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 56u; recomp_return(c); return;  /* 008ff336 RET 0x34 */
}
__attribute__((noinline)) void fn_008ff339(X86 *RECOMP_CTX c) {
    {   /* 008ff339 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff33bu; recomp_jump(c, 0x8ff320u); return; }  /* 008ff33b JNE 0x8ff320 */
    c->eip = 0x8ff33bu; recomp_jump(c, 0x8ff33du); return;
}
__attribute__((noinline)) void fn_008ff33d(X86 *RECOMP_CTX c) {
    {   /* 008ff33d PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff33f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff344u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff33fu; recomp_jump(c, 0x8ff344u); return;
}
__attribute__((noinline)) void fn_008ff344(X86 *RECOMP_CTX c) {
    {   /* 008ff344 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 008ff347 MOV dword ptr [ESP + 0x40],EAX */
    {   /* 008ff34b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x1u));  /* 008ff34d MOV dword ptr [ESP + 0xc],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ff355u; recomp_jump(c, 0x8ff379u); return; }  /* 008ff355 JE 0x8ff379 */
    c->eip = 0x8ff355u; recomp_jump(c, 0x8ff357u); return;
}
__attribute__((noinline)) void fn_008ff357(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ff357 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 008ff35b XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 008ff35d MOV DL,byte ptr [ECX] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008ff35f MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008ff363 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff365 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff367 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff368 PUSH 0x10e */
        uint32_t v_ = 0x10eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff36d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff36e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff36f CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff374u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff36fu; recomp_jump(c, 0x8ff374u); return;
}
__attribute__((noinline)) void fn_008ff374(X86 *RECOMP_CTX c) {
    {   /* 008ff374 ADD ESP,0x18 */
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
    c->eip = 0x8ff377u; recomp_jump(c, 0x8ff37bu); return;  /* 008ff377 JMP 0x8ff37b */
}
__attribute__((noinline)) void fn_008ff379(X86 *RECOMP_CTX c) {
    {   /* 008ff379 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8ff379u; recomp_jump(c, 0x8ff37bu); return;
}
__attribute__((noinline)) void fn_008ff37b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x40u);  /* 008ff37b LEA EDX,dword ptr [ESP + 0x40] */
    {   /* 008ff37f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x18cu);  /* 008ff380 LEA ECX,dword ptr [ESI + 0x18c] */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 008ff386 MOV dword ptr [ESP + 0x10],0xffffffff */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 008ff38e MOV dword ptr [ESP + 0x44],EAX */
    {   /* 008ff392 CALL 0x856300 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff397u);
        recomp_call(c, 0x856300u);
    }
    c->eip = 0x8ff392u; recomp_jump(c, 0x8ff397u); return;
}
__attribute__((noinline)) void fn_008ff397(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 008ff397 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008ff39b MOV dword ptr FS:[0x0],ECX */
    {   /* 008ff3a2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008ff3a3 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 56u; recomp_return(c); return;  /* 008ff3a6 RET 0x34 */
}
__attribute__((noinline)) void fn_008ff3a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 008ff3a9 MOV EAX,dword ptr [ESP + 0x44] */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 008ff3ad MOV ECX,dword ptr [ESP + 0x38] */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008ff3b1 MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 008ff3b5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008ff3b6 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 008ff3ba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 008ff3bb MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 008ff3bf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008ff3c0 MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 008ff3c4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008ff3c5 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 008ff3c9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 008ff3ca MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 008ff3ce PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008ff3cf MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 008ff3d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008ff3d4 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 008ff3d8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 008ff3d9 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 008ff3dd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff3de PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff3df PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ff3e0 MOV ECX,ESI */
    {   /* 008ff3e2 CALL 0x902ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff3e7u);
        recomp_call(c, 0x902ef0u);
    }
    c->eip = 0x8ff3e2u; recomp_jump(c, 0x8ff3e7u); return;
}
__attribute__((noinline)) void fn_008ff3e7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 008ff3e7 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008ff3eb MOV dword ptr FS:[0x0],ECX */
    {   /* 008ff3f2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008ff3f3 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 56u; recomp_return(c); return;  /* 008ff3f6 RET 0x34 */
}
__attribute__((noinline)) void fn_008ff400(X86 *RECOMP_CTX c) {
    {   /* 008ff400 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff402 PUSH 0x994037 */
        uint32_t v_ = 0x994037u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008ff407 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008ff40d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008ff40e MOV dword ptr FS:[0x0],ESP */
    {   /* 008ff415 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff416 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff417 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff418 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 008ff419 MOV ESI,dword ptr [ESP + 0x24] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0xfcu))) & 0xffu);  /* 008ff41d MOV AL,byte ptr [ESI + 0xfc] */
    c->r[5] = c->r[1];  /* 008ff423 MOV EBP,ECX */
    {   /* 008ff425 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 008ff426 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 008ff42a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ff42b MOV ECX,ESI */
    wr8((c->r[4] + 0x2cu), (uint8_t)((uint8_t)c->r[0]));  /* 008ff42d MOV byte ptr [ESP + 0x2c],AL */
    {   /* 008ff431 CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff436u);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x8ff431u; recomp_jump(c, 0x8ff436u); return;
}
__attribute__((noinline)) void fn_008ff436(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb483f0u));  /* 008ff436 FLD float ptr [0xb483f0] */
    c->r[1] = rd32(c->r[0]);  /* 008ff43c MOV ECX,dword ptr [EAX] */
    fpush(c, (double)rdf32((c->r[1] + 0x290u)));  /* 008ff43e FLD float ptr [ECX + 0x290] */
    {   /* 008ff444 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008ff446 FNSTSW AX */
    {   /* 008ff448 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x8ff44bu; recomp_jump(c, 0x8ff47bu); return; }  /* 008ff44b JP 0x8ff47b */
    c->eip = 0x8ff44bu; recomp_jump(c, 0x8ff44du); return;
}
__attribute__((noinline)) void fn_008ff44d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb483f4u));  /* 008ff44d FLD float ptr [0xb483f4] */
    fpush(c, (double)rdf32((c->r[1] + 0x294u)));  /* 008ff453 FLD float ptr [ECX + 0x294] */
    {   /* 008ff459 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008ff45b FNSTSW AX */
    {   /* 008ff45d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x8ff460u; recomp_jump(c, 0x8ff47bu); return; }  /* 008ff460 JP 0x8ff47b */
    c->eip = 0x8ff460u; recomp_jump(c, 0x8ff462u); return;
}
__attribute__((noinline)) void fn_008ff462(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb483f8u));  /* 008ff462 FLD float ptr [0xb483f8] */
    fpush(c, (double)rdf32((c->r[1] + 0x298u)));  /* 008ff468 FLD float ptr [ECX + 0x298] */
    {   /* 008ff46e FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008ff470 FNSTSW AX */
    {   /* 008ff472 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x8ff475u; recomp_jump(c, 0x8ff47bu); return; }  /* 008ff475 JP 0x8ff47b */
    c->eip = 0x8ff475u; recomp_jump(c, 0x8ff477u); return;
}
__attribute__((noinline)) void fn_008ff477(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 008ff477 MOV BL,0x1 */
    c->eip = 0x8ff479u; recomp_jump(c, 0x8ff47du); return;  /* 008ff479 JMP 0x8ff47d */
}
__attribute__((noinline)) void fn_008ff47b(X86 *RECOMP_CTX c) {
    {   /* 008ff47b XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8ff47bu; recomp_jump(c, 0x8ff47du); return;
}
__attribute__((noinline)) void fn_008ff47d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ff47d MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ff481 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8ff483u; recomp_jump(c, 0x8ff49fu); return; }  /* 008ff483 JE 0x8ff49f */
    c->eip = 0x8ff483u; recomp_jump(c, 0x8ff485u); return;
}
__attribute__((noinline)) void fn_008ff485(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 008ff485 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 008ff488 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff489 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8ff48fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8ff489u; recomp_jump(c, 0x8ff48fu); return;
}
__attribute__((noinline)) void fn_008ff48f(X86 *RECOMP_CTX c) {
    {   /* 008ff48f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff491u; recomp_jump(c, 0x8ff49fu); return; }  /* 008ff491 JNE 0x8ff49f */
    c->eip = 0x8ff491u; recomp_jump(c, 0x8ff493u); return;
}
__attribute__((noinline)) void fn_008ff493(X86 *RECOMP_CTX c) {
    {   /* 008ff493 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8ff495u; recomp_jump(c, 0x8ff49fu); return; }  /* 008ff495 JE 0x8ff49f */
    c->eip = 0x8ff495u; recomp_jump(c, 0x8ff497u); return;
}
__attribute__((noinline)) void fn_008ff497(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008ff497 MOV EAX,dword ptr [EDI] */
    {   /* 008ff499 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008ff49b MOV ECX,EDI */
    {   /* 008ff49d CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8ff49fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8ff49du; recomp_jump(c, 0x8ff49fu); return;
}
__attribute__((noinline)) void fn_008ff49f(X86 *RECOMP_CTX c) {
    {   /* 008ff49f TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff4a1u; recomp_jump(c, 0x8ffb61u); return; }  /* 008ff4a1 JNE 0x8ffb61 */
    c->eip = 0x8ff4a1u; recomp_jump(c, 0x8ff4a7u); return;
}
__attribute__((noinline)) void fn_008ff4a7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 008ff4a7 MOV AL,byte ptr [ESP + 0x38] */
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 008ff4ab MOV EDI,dword ptr [ESP + 0x34] */
    {   /* 008ff4af TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 008ff4b1 MOV AL,byte ptr [ESP + 0x28] */
    if (!c->eflags_zf) { c->eip = 0x8ff4b5u; recomp_jump(c, 0x8ff883u); return; }  /* 008ff4b5 JNE 0x8ff883 */
    c->eip = 0x8ff4b5u; recomp_jump(c, 0x8ff4bbu); return;
}
__attribute__((noinline)) void fn_008ff4bb(X86 *RECOMP_CTX c) {
    {   /* 008ff4bb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x44u))) & 0xffu);  /* 008ff4bd MOV AL,byte ptr [ESP + 0x44] */
    if (!c->eflags_zf) { c->eip = 0x8ff4c1u; recomp_jump(c, 0x8ff745u); return; }  /* 008ff4c1 JNE 0x8ff745 */
    c->eip = 0x8ff4c1u; recomp_jump(c, 0x8ff4c7u); return;
}
__attribute__((noinline)) void fn_008ff4c7(X86 *RECOMP_CTX c) {
    {   /* 008ff4c7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x40u))) & 0xffu);  /* 008ff4c9 MOV AL,byte ptr [ESP + 0x40] */
    if (!c->eflags_zf) { c->eip = 0x8ff4cdu; recomp_jump(c, 0x8ff6b1u); return; }  /* 008ff4cd JNE 0x8ff6b1 */
    c->eip = 0x8ff4cdu; recomp_jump(c, 0x8ff4d3u); return;
}
__attribute__((noinline)) void fn_008ff4d3(X86 *RECOMP_CTX c) {
    {   /* 008ff4d3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x48u))) & 0xffu);  /* 008ff4d5 MOV AL,byte ptr [ESP + 0x48] */
    if (!c->eflags_zf) { c->eip = 0x8ff4d9u; recomp_jump(c, 0x8ff5c8u); return; }  /* 008ff4d9 JNE 0x8ff5c8 */
    c->eip = 0x8ff4d9u; recomp_jump(c, 0x8ff4dfu); return;
}
__attribute__((noinline)) void fn_008ff4df(X86 *RECOMP_CTX c) {
    {   /* 008ff4df TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff4e1u; recomp_jump(c, 0x8ff57fu); return; }  /* 008ff4e1 JNE 0x8ff57f */
    c->eip = 0x8ff4e1u; recomp_jump(c, 0x8ff4e7u); return;
}
__attribute__((noinline)) void fn_008ff4e7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4cu))) & 0xffu);  /* 008ff4e7 MOV AL,byte ptr [ESP + 0x4c] */
    {   /* 008ff4eb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 008ff4ed MOV AL,byte ptr [ESP + 0x30] */
    if (!c->eflags_zf) { c->eip = 0x8ff4f1u; recomp_jump(c, 0x8ff539u); return; }  /* 008ff4f1 JNE 0x8ff539 */
    c->eip = 0x8ff4f1u; recomp_jump(c, 0x8ff4f3u); return;
}
__attribute__((noinline)) void fn_008ff4f3(X86 *RECOMP_CTX c) {
    {   /* 008ff4f3 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff4f5u; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff4f5 JNE 0x8ffb57 */
    c->eip = 0x8ff4f5u; recomp_jump(c, 0x8ff4fbu); return;
}
__attribute__((noinline)) void fn_008ff4fb(X86 *RECOMP_CTX c) {
    {   /* 008ff4fb PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff4fd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff502u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff4fdu; recomp_jump(c, 0x8ff502u); return;
}
__attribute__((noinline)) void fn_008ff502(X86 *RECOMP_CTX c) {
    {   /* 008ff502 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff505 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff509 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 008ff50b MOV dword ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x8ff513u; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff513 JE 0x8ffb37 */
    c->eip = 0x8ff513u; recomp_jump(c, 0x8ff519u); return;
}
__attribute__((noinline)) void fn_008ff519(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff519 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff51d XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff51f MOV CL,byte ptr [EDI] */
    {   /* 008ff521 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff522 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff524 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff525 PUSH 0x115 */
        uint32_t v_ = 0x115u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff52a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff52b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff52c CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff531u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff52cu; recomp_jump(c, 0x8ff531u); return;
}
__attribute__((noinline)) void fn_008ff531(X86 *RECOMP_CTX c) {
    {   /* 008ff531 ADD ESP,0x18 */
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
    c->eip = 0x8ff534u; recomp_jump(c, 0x8ffb39u); return;  /* 008ff534 JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff539(X86 *RECOMP_CTX c) {
    {   /* 008ff539 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff53bu; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff53b JNE 0x8ffb57 */
    c->eip = 0x8ff53bu; recomp_jump(c, 0x8ff541u); return;
}
__attribute__((noinline)) void fn_008ff541(X86 *RECOMP_CTX c) {
    {   /* 008ff541 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff543 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff548u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff543u; recomp_jump(c, 0x8ff548u); return;
}
__attribute__((noinline)) void fn_008ff548(X86 *RECOMP_CTX c) {
    {   /* 008ff548 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff54b MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff54f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x1u));  /* 008ff551 MOV dword ptr [ESP + 0x1c],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ff559u; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff559 JE 0x8ffb37 */
    c->eip = 0x8ff559u; recomp_jump(c, 0x8ff55fu); return;
}
__attribute__((noinline)) void fn_008ff55f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff55f MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff563 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff565 MOV CL,byte ptr [EDI] */
    {   /* 008ff567 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff568 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff56a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff56b PUSH 0x116 */
        uint32_t v_ = 0x116u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff570 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff571 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff572 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff577u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff572u; recomp_jump(c, 0x8ff577u); return;
}
__attribute__((noinline)) void fn_008ff577(X86 *RECOMP_CTX c) {
    {   /* 008ff577 ADD ESP,0x18 */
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
    c->eip = 0x8ff57au; recomp_jump(c, 0x8ffb39u); return;  /* 008ff57a JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff57f(X86 *RECOMP_CTX c) {
    {   /* 008ff57f CMP byte ptr [ESP + 0x30],0x1 */
        uint32_t ad_ = (c->r[4] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ff584u; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff584 JNE 0x8ffb57 */
    c->eip = 0x8ff584u; recomp_jump(c, 0x8ff58au); return;
}
__attribute__((noinline)) void fn_008ff58a(X86 *RECOMP_CTX c) {
    {   /* 008ff58a PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff58c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff591u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff58cu; recomp_jump(c, 0x8ff591u); return;
}
__attribute__((noinline)) void fn_008ff591(X86 *RECOMP_CTX c) {
    {   /* 008ff591 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff594 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff598 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x2u));  /* 008ff59a MOV dword ptr [ESP + 0x1c],0x2 */
    if (c->eflags_zf) { c->eip = 0x8ff5a2u; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff5a2 JE 0x8ffb37 */
    c->eip = 0x8ff5a2u; recomp_jump(c, 0x8ff5a8u); return;
}
__attribute__((noinline)) void fn_008ff5a8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff5a8 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff5ac XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff5ae MOV CL,byte ptr [EDI] */
    {   /* 008ff5b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff5b1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff5b3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff5b4 PUSH 0x11b */
        uint32_t v_ = 0x11bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff5b9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff5ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff5bb CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff5c0u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff5bbu; recomp_jump(c, 0x8ff5c0u); return;
}
__attribute__((noinline)) void fn_008ff5c0(X86 *RECOMP_CTX c) {
    {   /* 008ff5c0 ADD ESP,0x18 */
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
    c->eip = 0x8ff5c3u; recomp_jump(c, 0x8ffb39u); return;  /* 008ff5c3 JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff5c8(X86 *RECOMP_CTX c) {
    {   /* 008ff5c8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff5cau; recomp_jump(c, 0x8ff668u); return; }  /* 008ff5ca JNE 0x8ff668 */
    c->eip = 0x8ff5cau; recomp_jump(c, 0x8ff5d0u); return;
}
__attribute__((noinline)) void fn_008ff5d0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4cu))) & 0xffu);  /* 008ff5d0 MOV AL,byte ptr [ESP + 0x4c] */
    {   /* 008ff5d4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 008ff5d6 MOV AL,byte ptr [ESP + 0x30] */
    if (!c->eflags_zf) { c->eip = 0x8ff5dau; recomp_jump(c, 0x8ff622u); return; }  /* 008ff5da JNE 0x8ff622 */
    c->eip = 0x8ff5dau; recomp_jump(c, 0x8ff5dcu); return;
}
__attribute__((noinline)) void fn_008ff5dc(X86 *RECOMP_CTX c) {
    {   /* 008ff5dc CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff5deu; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff5de JNE 0x8ffb57 */
    c->eip = 0x8ff5deu; recomp_jump(c, 0x8ff5e4u); return;
}
__attribute__((noinline)) void fn_008ff5e4(X86 *RECOMP_CTX c) {
    {   /* 008ff5e4 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff5e6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff5ebu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff5e6u; recomp_jump(c, 0x8ff5ebu); return;
}
__attribute__((noinline)) void fn_008ff5eb(X86 *RECOMP_CTX c) {
    {   /* 008ff5eb ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff5ee MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff5f2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x3u));  /* 008ff5f4 MOV dword ptr [ESP + 0x1c],0x3 */
    if (c->eflags_zf) { c->eip = 0x8ff5fcu; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff5fc JE 0x8ffb37 */
    c->eip = 0x8ff5fcu; recomp_jump(c, 0x8ff602u); return;
}
__attribute__((noinline)) void fn_008ff602(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff602 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff606 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff608 MOV CL,byte ptr [EDI] */
    {   /* 008ff60a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff60b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff60d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff60e PUSH 0x11c */
        uint32_t v_ = 0x11cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff613 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff614 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff615 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff61au);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff615u; recomp_jump(c, 0x8ff61au); return;
}
__attribute__((noinline)) void fn_008ff61a(X86 *RECOMP_CTX c) {
    {   /* 008ff61a ADD ESP,0x18 */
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
    c->eip = 0x8ff61du; recomp_jump(c, 0x8ffb39u); return;  /* 008ff61d JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff622(X86 *RECOMP_CTX c) {
    {   /* 008ff622 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff624u; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff624 JNE 0x8ffb57 */
    c->eip = 0x8ff624u; recomp_jump(c, 0x8ff62au); return;
}
__attribute__((noinline)) void fn_008ff62a(X86 *RECOMP_CTX c) {
    {   /* 008ff62a PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff62c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff631u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff62cu; recomp_jump(c, 0x8ff631u); return;
}
__attribute__((noinline)) void fn_008ff631(X86 *RECOMP_CTX c) {
    {   /* 008ff631 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff634 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff638 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x4u));  /* 008ff63a MOV dword ptr [ESP + 0x1c],0x4 */
    if (c->eflags_zf) { c->eip = 0x8ff642u; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff642 JE 0x8ffb37 */
    c->eip = 0x8ff642u; recomp_jump(c, 0x8ff648u); return;
}
__attribute__((noinline)) void fn_008ff648(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff648 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff64c XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff64e MOV CL,byte ptr [EDI] */
    {   /* 008ff650 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff651 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff653 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff654 PUSH 0x11d */
        uint32_t v_ = 0x11du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff659 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff65a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff65b CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff660u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff65bu; recomp_jump(c, 0x8ff660u); return;
}
__attribute__((noinline)) void fn_008ff660(X86 *RECOMP_CTX c) {
    {   /* 008ff660 ADD ESP,0x18 */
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
    c->eip = 0x8ff663u; recomp_jump(c, 0x8ffb39u); return;  /* 008ff663 JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff668(X86 *RECOMP_CTX c) {
    {   /* 008ff668 CMP byte ptr [ESP + 0x30],0x1 */
        uint32_t ad_ = (c->r[4] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ff66du; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff66d JNE 0x8ffb57 */
    c->eip = 0x8ff66du; recomp_jump(c, 0x8ff673u); return;
}
__attribute__((noinline)) void fn_008ff673(X86 *RECOMP_CTX c) {
    {   /* 008ff673 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff675 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff67au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff675u; recomp_jump(c, 0x8ff67au); return;
}
__attribute__((noinline)) void fn_008ff67a(X86 *RECOMP_CTX c) {
    {   /* 008ff67a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff67d MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff681 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x5u));  /* 008ff683 MOV dword ptr [ESP + 0x1c],0x5 */
    if (c->eflags_zf) { c->eip = 0x8ff68bu; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff68b JE 0x8ffb37 */
    c->eip = 0x8ff68bu; recomp_jump(c, 0x8ff691u); return;
}
__attribute__((noinline)) void fn_008ff691(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff691 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff695 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff697 MOV CL,byte ptr [EDI] */
    {   /* 008ff699 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff69a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff69c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff69d PUSH 0x122 */
        uint32_t v_ = 0x122u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff6a2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff6a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff6a4 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff6a9u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff6a4u; recomp_jump(c, 0x8ff6a9u); return;
}
__attribute__((noinline)) void fn_008ff6a9(X86 *RECOMP_CTX c) {
    {   /* 008ff6a9 ADD ESP,0x18 */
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
    c->eip = 0x8ff6acu; recomp_jump(c, 0x8ffb39u); return;  /* 008ff6ac JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff6b1(X86 *RECOMP_CTX c) {
    {   /* 008ff6b1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 008ff6b3 MOV AL,byte ptr [ESP + 0x30] */
    if (!c->eflags_zf) { c->eip = 0x8ff6b7u; recomp_jump(c, 0x8ff6ffu); return; }  /* 008ff6b7 JNE 0x8ff6ff */
    c->eip = 0x8ff6b7u; recomp_jump(c, 0x8ff6b9u); return;
}
__attribute__((noinline)) void fn_008ff6b9(X86 *RECOMP_CTX c) {
    {   /* 008ff6b9 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff6bbu; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff6bb JNE 0x8ffb57 */
    c->eip = 0x8ff6bbu; recomp_jump(c, 0x8ff6c1u); return;
}
__attribute__((noinline)) void fn_008ff6c1(X86 *RECOMP_CTX c) {
    {   /* 008ff6c1 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff6c3 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff6c8u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff6c3u; recomp_jump(c, 0x8ff6c8u); return;
}
__attribute__((noinline)) void fn_008ff6c8(X86 *RECOMP_CTX c) {
    {   /* 008ff6c8 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff6cb MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff6cf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x6u));  /* 008ff6d1 MOV dword ptr [ESP + 0x1c],0x6 */
    if (c->eflags_zf) { c->eip = 0x8ff6d9u; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff6d9 JE 0x8ffb37 */
    c->eip = 0x8ff6d9u; recomp_jump(c, 0x8ff6dfu); return;
}
__attribute__((noinline)) void fn_008ff6df(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff6df MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff6e3 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff6e5 MOV CL,byte ptr [EDI] */
    {   /* 008ff6e7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff6e8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff6ea PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff6eb PUSH 0x117 */
        uint32_t v_ = 0x117u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff6f0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff6f1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff6f2 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff6f7u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff6f2u; recomp_jump(c, 0x8ff6f7u); return;
}
__attribute__((noinline)) void fn_008ff6f7(X86 *RECOMP_CTX c) {
    {   /* 008ff6f7 ADD ESP,0x18 */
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
    c->eip = 0x8ff6fau; recomp_jump(c, 0x8ffb39u); return;  /* 008ff6fa JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff6ff(X86 *RECOMP_CTX c) {
    {   /* 008ff6ff CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff701u; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff701 JNE 0x8ffb57 */
    c->eip = 0x8ff701u; recomp_jump(c, 0x8ff707u); return;
}
__attribute__((noinline)) void fn_008ff707(X86 *RECOMP_CTX c) {
    {   /* 008ff707 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff709 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff70eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff709u; recomp_jump(c, 0x8ff70eu); return;
}
__attribute__((noinline)) void fn_008ff70e(X86 *RECOMP_CTX c) {
    {   /* 008ff70e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff711 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff715 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x7u));  /* 008ff717 MOV dword ptr [ESP + 0x1c],0x7 */
    if (c->eflags_zf) { c->eip = 0x8ff71fu; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff71f JE 0x8ffb37 */
    c->eip = 0x8ff71fu; recomp_jump(c, 0x8ff725u); return;
}
__attribute__((noinline)) void fn_008ff725(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff725 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff729 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff72b MOV CL,byte ptr [EDI] */
    {   /* 008ff72d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff72e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff730 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff731 PUSH 0x11e */
        uint32_t v_ = 0x11eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff736 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff737 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff738 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff73du);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff738u; recomp_jump(c, 0x8ff73du); return;
}
__attribute__((noinline)) void fn_008ff73d(X86 *RECOMP_CTX c) {
    {   /* 008ff73d ADD ESP,0x18 */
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
    c->eip = 0x8ff740u; recomp_jump(c, 0x8ffb39u); return;  /* 008ff740 JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff745(X86 *RECOMP_CTX c) {
    {   /* 008ff745 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff747u; recomp_jump(c, 0x8ff83au); return; }  /* 008ff747 JNE 0x8ff83a */
    c->eip = 0x8ff747u; recomp_jump(c, 0x8ff74du); return;
}
__attribute__((noinline)) void fn_008ff74d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x48u))) & 0xffu);  /* 008ff74d MOV AL,byte ptr [ESP + 0x48] */
    {   /* 008ff751 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff753u; recomp_jump(c, 0x8ff7f1u); return; }  /* 008ff753 JNE 0x8ff7f1 */
    c->eip = 0x8ff753u; recomp_jump(c, 0x8ff759u); return;
}
__attribute__((noinline)) void fn_008ff759(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4cu))) & 0xffu);  /* 008ff759 MOV AL,byte ptr [ESP + 0x4c] */
    {   /* 008ff75d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 008ff75f MOV AL,byte ptr [ESP + 0x30] */
    if (!c->eflags_zf) { c->eip = 0x8ff763u; recomp_jump(c, 0x8ff7abu); return; }  /* 008ff763 JNE 0x8ff7ab */
    c->eip = 0x8ff763u; recomp_jump(c, 0x8ff765u); return;
}
__attribute__((noinline)) void fn_008ff765(X86 *RECOMP_CTX c) {
    {   /* 008ff765 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff767u; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff767 JNE 0x8ffb57 */
    c->eip = 0x8ff767u; recomp_jump(c, 0x8ff76du); return;
}
__attribute__((noinline)) void fn_008ff76d(X86 *RECOMP_CTX c) {
    {   /* 008ff76d PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff76f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff774u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff76fu; recomp_jump(c, 0x8ff774u); return;
}
__attribute__((noinline)) void fn_008ff774(X86 *RECOMP_CTX c) {
    {   /* 008ff774 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff777 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff77b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x8u));  /* 008ff77d MOV dword ptr [ESP + 0x1c],0x8 */
    if (c->eflags_zf) { c->eip = 0x8ff785u; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff785 JE 0x8ffb37 */
    c->eip = 0x8ff785u; recomp_jump(c, 0x8ff78bu); return;
}
__attribute__((noinline)) void fn_008ff78b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff78b MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff78f XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff791 MOV CL,byte ptr [EDI] */
    {   /* 008ff793 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff794 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff796 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff797 PUSH 0x123 */
        uint32_t v_ = 0x123u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff79c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff79d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff79e CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff7a3u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff79eu; recomp_jump(c, 0x8ff7a3u); return;
}
__attribute__((noinline)) void fn_008ff7a3(X86 *RECOMP_CTX c) {
    {   /* 008ff7a3 ADD ESP,0x18 */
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
    c->eip = 0x8ff7a6u; recomp_jump(c, 0x8ffb39u); return;  /* 008ff7a6 JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff7ab(X86 *RECOMP_CTX c) {
    {   /* 008ff7ab CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff7adu; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff7ad JNE 0x8ffb57 */
    c->eip = 0x8ff7adu; recomp_jump(c, 0x8ff7b3u); return;
}
__attribute__((noinline)) void fn_008ff7b3(X86 *RECOMP_CTX c) {
    {   /* 008ff7b3 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff7b5 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff7bau);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff7b5u; recomp_jump(c, 0x8ff7bau); return;
}
__attribute__((noinline)) void fn_008ff7ba(X86 *RECOMP_CTX c) {
    {   /* 008ff7ba ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff7bd MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff7c1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x9u));  /* 008ff7c3 MOV dword ptr [ESP + 0x1c],0x9 */
    if (c->eflags_zf) { c->eip = 0x8ff7cbu; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff7cb JE 0x8ffb37 */
    c->eip = 0x8ff7cbu; recomp_jump(c, 0x8ff7d1u); return;
}
__attribute__((noinline)) void fn_008ff7d1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff7d1 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff7d5 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff7d7 MOV CL,byte ptr [EDI] */
    {   /* 008ff7d9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff7da PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff7dc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff7dd PUSH 0x124 */
        uint32_t v_ = 0x124u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff7e2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff7e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff7e4 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff7e9u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff7e4u; recomp_jump(c, 0x8ff7e9u); return;
}
__attribute__((noinline)) void fn_008ff7e9(X86 *RECOMP_CTX c) {
    {   /* 008ff7e9 ADD ESP,0x18 */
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
    c->eip = 0x8ff7ecu; recomp_jump(c, 0x8ffb39u); return;  /* 008ff7ec JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff7f1(X86 *RECOMP_CTX c) {
    {   /* 008ff7f1 CMP byte ptr [ESP + 0x30],0x1 */
        uint32_t ad_ = (c->r[4] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ff7f6u; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff7f6 JNE 0x8ffb57 */
    c->eip = 0x8ff7f6u; recomp_jump(c, 0x8ff7fcu); return;
}
__attribute__((noinline)) void fn_008ff7fc(X86 *RECOMP_CTX c) {
    {   /* 008ff7fc PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff7fe CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff803u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff7feu; recomp_jump(c, 0x8ff803u); return;
}
__attribute__((noinline)) void fn_008ff803(X86 *RECOMP_CTX c) {
    {   /* 008ff803 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff806 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff80a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xau));  /* 008ff80c MOV dword ptr [ESP + 0x1c],0xa */
    if (c->eflags_zf) { c->eip = 0x8ff814u; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff814 JE 0x8ffb37 */
    c->eip = 0x8ff814u; recomp_jump(c, 0x8ff81au); return;
}
__attribute__((noinline)) void fn_008ff81a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff81a MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff81e XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff820 MOV CL,byte ptr [EDI] */
    {   /* 008ff822 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff823 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff825 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff826 PUSH 0x129 */
        uint32_t v_ = 0x129u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff82b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff82c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff82d CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff832u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff82du; recomp_jump(c, 0x8ff832u); return;
}
__attribute__((noinline)) void fn_008ff832(X86 *RECOMP_CTX c) {
    {   /* 008ff832 ADD ESP,0x18 */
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
    c->eip = 0x8ff835u; recomp_jump(c, 0x8ffb39u); return;  /* 008ff835 JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff83a(X86 *RECOMP_CTX c) {
    {   /* 008ff83a CMP byte ptr [ESP + 0x30],0x1 */
        uint32_t ad_ = (c->r[4] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ff83fu; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff83f JNE 0x8ffb57 */
    c->eip = 0x8ff83fu; recomp_jump(c, 0x8ff845u); return;
}
__attribute__((noinline)) void fn_008ff845(X86 *RECOMP_CTX c) {
    {   /* 008ff845 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff847 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff84cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff847u; recomp_jump(c, 0x8ff84cu); return;
}
__attribute__((noinline)) void fn_008ff84c(X86 *RECOMP_CTX c) {
    {   /* 008ff84c ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff84f MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff853 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xbu));  /* 008ff855 MOV dword ptr [ESP + 0x1c],0xb */
    if (c->eflags_zf) { c->eip = 0x8ff85du; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff85d JE 0x8ffb37 */
    c->eip = 0x8ff85du; recomp_jump(c, 0x8ff863u); return;
}
__attribute__((noinline)) void fn_008ff863(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff863 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff867 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff869 MOV CL,byte ptr [EDI] */
    {   /* 008ff86b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff86c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff86e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff86f PUSH 0x125 */
        uint32_t v_ = 0x125u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff874 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff875 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff876 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff87bu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff876u; recomp_jump(c, 0x8ff87bu); return;
}
__attribute__((noinline)) void fn_008ff87b(X86 *RECOMP_CTX c) {
    {   /* 008ff87b ADD ESP,0x18 */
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
    c->eip = 0x8ff87eu; recomp_jump(c, 0x8ffb39u); return;  /* 008ff87e JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff883(X86 *RECOMP_CTX c) {
    {   /* 008ff883 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x44u))) & 0xffu);  /* 008ff885 MOV AL,byte ptr [ESP + 0x44] */
    if (!c->eflags_zf) { c->eip = 0x8ff889u; recomp_jump(c, 0x8ffa63u); return; }  /* 008ff889 JNE 0x8ffa63 */
    c->eip = 0x8ff889u; recomp_jump(c, 0x8ff88fu); return;
}
__attribute__((noinline)) void fn_008ff88f(X86 *RECOMP_CTX c) {
    {   /* 008ff88f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x40u))) & 0xffu);  /* 008ff891 MOV AL,byte ptr [ESP + 0x40] */
    if (!c->eflags_zf) { c->eip = 0x8ff895u; recomp_jump(c, 0x8ff9cfu); return; }  /* 008ff895 JNE 0x8ff9cf */
    c->eip = 0x8ff895u; recomp_jump(c, 0x8ff89bu); return;
}
__attribute__((noinline)) void fn_008ff89b(X86 *RECOMP_CTX c) {
    {   /* 008ff89b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4cu))) & 0xffu);  /* 008ff89d MOV AL,byte ptr [ESP + 0x4c] */
    if (!c->eflags_zf) { c->eip = 0x8ff8a1u; recomp_jump(c, 0x8ff93bu); return; }  /* 008ff8a1 JNE 0x8ff93b */
    c->eip = 0x8ff8a1u; recomp_jump(c, 0x8ff8a7u); return;
}
__attribute__((noinline)) void fn_008ff8a7(X86 *RECOMP_CTX c) {
    {   /* 008ff8a7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 008ff8a9 MOV AL,byte ptr [ESP + 0x30] */
    if (!c->eflags_zf) { c->eip = 0x8ff8adu; recomp_jump(c, 0x8ff8f5u); return; }  /* 008ff8ad JNE 0x8ff8f5 */
    c->eip = 0x8ff8adu; recomp_jump(c, 0x8ff8afu); return;
}
__attribute__((noinline)) void fn_008ff8af(X86 *RECOMP_CTX c) {
    {   /* 008ff8af CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff8b1u; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff8b1 JNE 0x8ffb57 */
    c->eip = 0x8ff8b1u; recomp_jump(c, 0x8ff8b7u); return;
}
__attribute__((noinline)) void fn_008ff8b7(X86 *RECOMP_CTX c) {
    {   /* 008ff8b7 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff8b9 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff8beu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff8b9u; recomp_jump(c, 0x8ff8beu); return;
}
__attribute__((noinline)) void fn_008ff8be(X86 *RECOMP_CTX c) {
    {   /* 008ff8be ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff8c1 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff8c5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xcu));  /* 008ff8c7 MOV dword ptr [ESP + 0x1c],0xc */
    if (c->eflags_zf) { c->eip = 0x8ff8cfu; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff8cf JE 0x8ffb37 */
    c->eip = 0x8ff8cfu; recomp_jump(c, 0x8ff8d5u); return;
}
__attribute__((noinline)) void fn_008ff8d5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff8d5 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff8d9 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff8db MOV CL,byte ptr [EDI] */
    {   /* 008ff8dd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff8de PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff8e0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff8e1 PUSH 0x118 */
        uint32_t v_ = 0x118u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff8e6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff8e7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff8e8 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff8edu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff8e8u; recomp_jump(c, 0x8ff8edu); return;
}
__attribute__((noinline)) void fn_008ff8ed(X86 *RECOMP_CTX c) {
    {   /* 008ff8ed ADD ESP,0x18 */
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
    c->eip = 0x8ff8f0u; recomp_jump(c, 0x8ffb39u); return;  /* 008ff8f0 JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff8f5(X86 *RECOMP_CTX c) {
    {   /* 008ff8f5 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff8f7u; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff8f7 JNE 0x8ffb57 */
    c->eip = 0x8ff8f7u; recomp_jump(c, 0x8ff8fdu); return;
}
__attribute__((noinline)) void fn_008ff8fd(X86 *RECOMP_CTX c) {
    {   /* 008ff8fd PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff8ff CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff904u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff8ffu; recomp_jump(c, 0x8ff904u); return;
}
__attribute__((noinline)) void fn_008ff904(X86 *RECOMP_CTX c) {
    {   /* 008ff904 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff907 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff90b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xdu));  /* 008ff90d MOV dword ptr [ESP + 0x1c],0xd */
    if (c->eflags_zf) { c->eip = 0x8ff915u; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff915 JE 0x8ffb37 */
    c->eip = 0x8ff915u; recomp_jump(c, 0x8ff91bu); return;
}
__attribute__((noinline)) void fn_008ff91b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff91b MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff91f XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff921 MOV CL,byte ptr [EDI] */
    {   /* 008ff923 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff924 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff926 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff927 PUSH 0x119 */
        uint32_t v_ = 0x119u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff92c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff92d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff92e CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff933u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff92eu; recomp_jump(c, 0x8ff933u); return;
}
__attribute__((noinline)) void fn_008ff933(X86 *RECOMP_CTX c) {
    {   /* 008ff933 ADD ESP,0x18 */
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
    c->eip = 0x8ff936u; recomp_jump(c, 0x8ffb39u); return;  /* 008ff936 JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff93b(X86 *RECOMP_CTX c) {
    {   /* 008ff93b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 008ff93d MOV AL,byte ptr [ESP + 0x30] */
    if (!c->eflags_zf) { c->eip = 0x8ff941u; recomp_jump(c, 0x8ff989u); return; }  /* 008ff941 JNE 0x8ff989 */
    c->eip = 0x8ff941u; recomp_jump(c, 0x8ff943u); return;
}
__attribute__((noinline)) void fn_008ff943(X86 *RECOMP_CTX c) {
    {   /* 008ff943 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff945u; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff945 JNE 0x8ffb57 */
    c->eip = 0x8ff945u; recomp_jump(c, 0x8ff94bu); return;
}
__attribute__((noinline)) void fn_008ff94b(X86 *RECOMP_CTX c) {
    {   /* 008ff94b PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff94d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff952u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff94du; recomp_jump(c, 0x8ff952u); return;
}
__attribute__((noinline)) void fn_008ff952(X86 *RECOMP_CTX c) {
    {   /* 008ff952 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff955 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff959 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xeu));  /* 008ff95b MOV dword ptr [ESP + 0x1c],0xe */
    if (c->eflags_zf) { c->eip = 0x8ff963u; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff963 JE 0x8ffb37 */
    c->eip = 0x8ff963u; recomp_jump(c, 0x8ff969u); return;
}
__attribute__((noinline)) void fn_008ff969(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff969 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff96d XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff96f MOV CL,byte ptr [EDI] */
    {   /* 008ff971 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff972 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff974 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff975 PUSH 0x11f */
        uint32_t v_ = 0x11fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff97a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff97b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff97c CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff981u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff97cu; recomp_jump(c, 0x8ff981u); return;
}
__attribute__((noinline)) void fn_008ff981(X86 *RECOMP_CTX c) {
    {   /* 008ff981 ADD ESP,0x18 */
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
    c->eip = 0x8ff984u; recomp_jump(c, 0x8ffb39u); return;  /* 008ff984 JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff989(X86 *RECOMP_CTX c) {
    {   /* 008ff989 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff98bu; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff98b JNE 0x8ffb57 */
    c->eip = 0x8ff98bu; recomp_jump(c, 0x8ff991u); return;
}
__attribute__((noinline)) void fn_008ff991(X86 *RECOMP_CTX c) {
    {   /* 008ff991 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff993 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff998u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff993u; recomp_jump(c, 0x8ff998u); return;
}
__attribute__((noinline)) void fn_008ff998(X86 *RECOMP_CTX c) {
    {   /* 008ff998 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff99b MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff99f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xfu));  /* 008ff9a1 MOV dword ptr [ESP + 0x1c],0xf */
    if (c->eflags_zf) { c->eip = 0x8ff9a9u; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff9a9 JE 0x8ffb37 */
    c->eip = 0x8ff9a9u; recomp_jump(c, 0x8ff9afu); return;
}
__attribute__((noinline)) void fn_008ff9af(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff9af MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ff9b3 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ff9b5 MOV CL,byte ptr [EDI] */
    {   /* 008ff9b7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff9b8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff9ba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff9bb PUSH 0x120 */
        uint32_t v_ = 0x120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff9c0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff9c1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff9c2 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff9c7u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ff9c2u; recomp_jump(c, 0x8ff9c7u); return;
}
__attribute__((noinline)) void fn_008ff9c7(X86 *RECOMP_CTX c) {
    {   /* 008ff9c7 ADD ESP,0x18 */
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
    c->eip = 0x8ff9cau; recomp_jump(c, 0x8ffb39u); return;  /* 008ff9ca JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ff9cf(X86 *RECOMP_CTX c) {
    {   /* 008ff9cf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 008ff9d1 MOV AL,byte ptr [ESP + 0x30] */
    if (!c->eflags_zf) { c->eip = 0x8ff9d5u; recomp_jump(c, 0x8ffa1du); return; }  /* 008ff9d5 JNE 0x8ffa1d */
    c->eip = 0x8ff9d5u; recomp_jump(c, 0x8ff9d7u); return;
}
__attribute__((noinline)) void fn_008ff9d7(X86 *RECOMP_CTX c) {
    {   /* 008ff9d7 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ff9d9u; recomp_jump(c, 0x8ffb57u); return; }  /* 008ff9d9 JNE 0x8ffb57 */
    c->eip = 0x8ff9d9u; recomp_jump(c, 0x8ff9dfu); return;
}
__attribute__((noinline)) void fn_008ff9df(X86 *RECOMP_CTX c) {
    {   /* 008ff9df PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ff9e1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ff9e6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ff9e1u; recomp_jump(c, 0x8ff9e6u); return;
}
__attribute__((noinline)) void fn_008ff9e6(X86 *RECOMP_CTX c) {
    {   /* 008ff9e6 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ff9e9 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ff9ed TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x10u));  /* 008ff9ef MOV dword ptr [ESP + 0x1c],0x10 */
    if (c->eflags_zf) { c->eip = 0x8ff9f7u; recomp_jump(c, 0x8ffb37u); return; }  /* 008ff9f7 JE 0x8ffb37 */
    c->eip = 0x8ff9f7u; recomp_jump(c, 0x8ff9fdu); return;
}
__attribute__((noinline)) void fn_008ff9fd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ff9fd MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ffa01 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ffa03 MOV CL,byte ptr [EDI] */
    {   /* 008ffa05 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffa06 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffa08 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffa09 PUSH 0x11a */
        uint32_t v_ = 0x11au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffa0e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffa0f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffa10 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffa15u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ffa10u; recomp_jump(c, 0x8ffa15u); return;
}
__attribute__((noinline)) void fn_008ffa15(X86 *RECOMP_CTX c) {
    {   /* 008ffa15 ADD ESP,0x18 */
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
    c->eip = 0x8ffa18u; recomp_jump(c, 0x8ffb39u); return;  /* 008ffa18 JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ffa1d(X86 *RECOMP_CTX c) {
    {   /* 008ffa1d CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ffa1fu; recomp_jump(c, 0x8ffb57u); return; }  /* 008ffa1f JNE 0x8ffb57 */
    c->eip = 0x8ffa1fu; recomp_jump(c, 0x8ffa25u); return;
}
__attribute__((noinline)) void fn_008ffa25(X86 *RECOMP_CTX c) {
    {   /* 008ffa25 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffa27 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffa2cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ffa27u; recomp_jump(c, 0x8ffa2cu); return;
}
__attribute__((noinline)) void fn_008ffa2c(X86 *RECOMP_CTX c) {
    {   /* 008ffa2c ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ffa2f MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ffa33 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x11u));  /* 008ffa35 MOV dword ptr [ESP + 0x1c],0x11 */
    if (c->eflags_zf) { c->eip = 0x8ffa3du; recomp_jump(c, 0x8ffb37u); return; }  /* 008ffa3d JE 0x8ffb37 */
    c->eip = 0x8ffa3du; recomp_jump(c, 0x8ffa43u); return;
}
__attribute__((noinline)) void fn_008ffa43(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ffa43 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ffa47 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ffa49 MOV CL,byte ptr [EDI] */
    {   /* 008ffa4b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffa4c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffa4e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffa4f PUSH 0x121 */
        uint32_t v_ = 0x121u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffa54 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffa55 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffa56 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffa5bu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ffa56u; recomp_jump(c, 0x8ffa5bu); return;
}
__attribute__((noinline)) void fn_008ffa5b(X86 *RECOMP_CTX c) {
    {   /* 008ffa5b ADD ESP,0x18 */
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
    c->eip = 0x8ffa5eu; recomp_jump(c, 0x8ffb39u); return;  /* 008ffa5e JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ffa63(X86 *RECOMP_CTX c) {
    {   /* 008ffa63 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ffa65u; recomp_jump(c, 0x8ffaf9u); return; }  /* 008ffa65 JNE 0x8ffaf9 */
    c->eip = 0x8ffa65u; recomp_jump(c, 0x8ffa6bu); return;
}
__attribute__((noinline)) void fn_008ffa6b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4cu))) & 0xffu);  /* 008ffa6b MOV AL,byte ptr [ESP + 0x4c] */
    {   /* 008ffa6f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 008ffa71 MOV AL,byte ptr [ESP + 0x30] */
    if (!c->eflags_zf) { c->eip = 0x8ffa75u; recomp_jump(c, 0x8ffabau); return; }  /* 008ffa75 JNE 0x8ffaba */
    c->eip = 0x8ffa75u; recomp_jump(c, 0x8ffa77u); return;
}
__attribute__((noinline)) void fn_008ffa77(X86 *RECOMP_CTX c) {
    {   /* 008ffa77 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ffa79u; recomp_jump(c, 0x8ffb57u); return; }  /* 008ffa79 JNE 0x8ffb57 */
    c->eip = 0x8ffa79u; recomp_jump(c, 0x8ffa7fu); return;
}
__attribute__((noinline)) void fn_008ffa7f(X86 *RECOMP_CTX c) {
    {   /* 008ffa7f PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffa81 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffa86u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ffa81u; recomp_jump(c, 0x8ffa86u); return;
}
__attribute__((noinline)) void fn_008ffa86(X86 *RECOMP_CTX c) {
    {   /* 008ffa86 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ffa89 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ffa8d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x12u));  /* 008ffa8f MOV dword ptr [ESP + 0x1c],0x12 */
    if (c->eflags_zf) { c->eip = 0x8ffa97u; recomp_jump(c, 0x8ffb37u); return; }  /* 008ffa97 JE 0x8ffb37 */
    c->eip = 0x8ffa97u; recomp_jump(c, 0x8ffa9du); return;
}
__attribute__((noinline)) void fn_008ffa9d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ffa9d MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ffaa1 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ffaa3 MOV CL,byte ptr [EDI] */
    {   /* 008ffaa5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffaa6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffaa8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffaa9 PUSH 0x126 */
        uint32_t v_ = 0x126u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffaae PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffaaf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffab0 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffab5u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ffab0u; recomp_jump(c, 0x8ffab5u); return;
}
__attribute__((noinline)) void fn_008ffab5(X86 *RECOMP_CTX c) {
    {   /* 008ffab5 ADD ESP,0x18 */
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
    c->eip = 0x8ffab8u; recomp_jump(c, 0x8ffb39u); return;  /* 008ffab8 JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ffaba(X86 *RECOMP_CTX c) {
    {   /* 008ffaba CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ffabcu; recomp_jump(c, 0x8ffb57u); return; }  /* 008ffabc JNE 0x8ffb57 */
    c->eip = 0x8ffabcu; recomp_jump(c, 0x8ffac2u); return;
}
__attribute__((noinline)) void fn_008ffac2(X86 *RECOMP_CTX c) {
    {   /* 008ffac2 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffac4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffac9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ffac4u; recomp_jump(c, 0x8ffac9u); return;
}
__attribute__((noinline)) void fn_008ffac9(X86 *RECOMP_CTX c) {
    {   /* 008ffac9 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ffacc MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ffad0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x13u));  /* 008ffad2 MOV dword ptr [ESP + 0x1c],0x13 */
    if (c->eflags_zf) { c->eip = 0x8ffadau; recomp_jump(c, 0x8ffb37u); return; }  /* 008ffada JE 0x8ffb37 */
    c->eip = 0x8ffadau; recomp_jump(c, 0x8ffadcu); return;
}
__attribute__((noinline)) void fn_008ffadc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ffadc MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ffae0 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ffae2 MOV CL,byte ptr [EDI] */
    {   /* 008ffae4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffae5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffae7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffae8 PUSH 0x127 */
        uint32_t v_ = 0x127u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffaed PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffaee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffaef CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffaf4u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ffaefu; recomp_jump(c, 0x8ffaf4u); return;
}
__attribute__((noinline)) void fn_008ffaf4(X86 *RECOMP_CTX c) {
    {   /* 008ffaf4 ADD ESP,0x18 */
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
    c->eip = 0x8ffaf7u; recomp_jump(c, 0x8ffb39u); return;  /* 008ffaf7 JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ffaf9(X86 *RECOMP_CTX c) {
    {   /* 008ffaf9 CMP byte ptr [ESP + 0x30],0x1 */
        uint32_t ad_ = (c->r[4] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ffafeu; recomp_jump(c, 0x8ffb57u); return; }  /* 008ffafe JNE 0x8ffb57 */
    c->eip = 0x8ffafeu; recomp_jump(c, 0x8ffb00u); return;
}
__attribute__((noinline)) void fn_008ffb00(X86 *RECOMP_CTX c) {
    {   /* 008ffb00 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffb02 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffb07u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ffb02u; recomp_jump(c, 0x8ffb07u); return;
}
__attribute__((noinline)) void fn_008ffb07(X86 *RECOMP_CTX c) {
    {   /* 008ffb07 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ffb0a MOV dword ptr [ESP + 0x30],EAX */
    {   /* 008ffb0e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x14u));  /* 008ffb10 MOV dword ptr [ESP + 0x1c],0x14 */
    if (c->eflags_zf) { c->eip = 0x8ffb18u; recomp_jump(c, 0x8ffb37u); return; }  /* 008ffb18 JE 0x8ffb37 */
    c->eip = 0x8ffb18u; recomp_jump(c, 0x8ffb1au); return;
}
__attribute__((noinline)) void fn_008ffb1a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008ffb1a MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 008ffb1e XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 008ffb20 MOV CL,byte ptr [EDI] */
    {   /* 008ffb22 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffb23 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffb25 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffb26 PUSH 0x128 */
        uint32_t v_ = 0x128u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffb2b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffb2c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffb2d CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffb32u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ffb2du; recomp_jump(c, 0x8ffb32u); return;
}
__attribute__((noinline)) void fn_008ffb32(X86 *RECOMP_CTX c) {
    {   /* 008ffb32 ADD ESP,0x18 */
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
    c->eip = 0x8ffb35u; recomp_jump(c, 0x8ffb39u); return;  /* 008ffb35 JMP 0x8ffb39 */
}
__attribute__((noinline)) void fn_008ffb37(X86 *RECOMP_CTX c) {
    {   /* 008ffb37 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8ffb37u; recomp_jump(c, 0x8ffb39u); return;
}
__attribute__((noinline)) void fn_008ffb39(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 008ffb39 MOV dword ptr [ESP + 0x30],EAX */
    c->r[0] = (c->r[4] + 0x30u);  /* 008ffb3d LEA EAX,dword ptr [ESP + 0x30] */
    c->r[1] = (c->r[5] + 0x18cu);  /* 008ffb41 LEA ECX,dword ptr [EBP + 0x18c] */
    {   /* 008ffb47 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 008ffb48 MOV dword ptr [ESP + 0x20],0xffffffff */
    {   /* 008ffb50 CALL 0x856300 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffb55u);
        recomp_call(c, 0x856300u);
    }
    c->eip = 0x8ffb50u; recomp_jump(c, 0x8ffb55u); return;
}
__attribute__((noinline)) void fn_008ffb55(X86 *RECOMP_CTX c) {
    c->eip = 0x8ffb55u; recomp_jump(c, 0x8ffb5eu); return;  /* 008ffb55 JMP 0x8ffb5e */
}
__attribute__((noinline)) void fn_008ffb57(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 008ffb57 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 008ffb5b INC word ptr [EAX] */
        uint32_t ad_ = c->r[0];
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
    c->eip = 0x8ffb5bu; recomp_jump(c, 0x8ffb5eu); return;
}
__attribute__((noinline)) void fn_008ffb5e(X86 *RECOMP_CTX c) {
    wr8(c->r[7], (uint8_t)(0x0u));  /* 008ffb5e MOV byte ptr [EDI],0x0 */
    c->eip = 0x8ffb5eu; recomp_jump(c, 0x8ffb61u); return;
}
__attribute__((noinline)) void fn_008ffb61(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008ffb61 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008ffb65 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008ffb66 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008ffb67 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008ffb68 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008ffb69 MOV dword ptr FS:[0x0],ECX */
    {   /* 008ffb70 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 48u; recomp_return(c); return;  /* 008ffb73 RET 0x2c */
}
__attribute__((noinline)) void fn_008ffb80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 008ffb80 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008ffb86 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffb88 PUSH 0x994087 */
        uint32_t v_ = 0x994087u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffb8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 008ffb8e MOV AL,byte ptr [ESP + 0x28] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008ffb92 MOV dword ptr FS:[0x0],ESP */
    {   /* 008ffb99 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffb9a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffb9b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 008ffb9d MOV AL,byte ptr [ESP + 0x28] */
    {   /* 008ffba1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 008ffba2 MOV EBP,ECX */
    if (!c->eflags_zf) { c->eip = 0x8ffba4u; recomp_jump(c, 0x8ffc78u); return; }  /* 008ffba4 JNE 0x8ffc78 */
    c->eip = 0x8ffba4u; recomp_jump(c, 0x8ffbaau); return;
}
__attribute__((noinline)) void fn_008ffbaa(X86 *RECOMP_CTX c) {
    {   /* 008ffbaa CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ffbacu; recomp_jump(c, 0x8ffd26u); return; }  /* 008ffbac JNE 0x8ffd26 */
    c->eip = 0x8ffbacu; recomp_jump(c, 0x8ffbb2u); return;
}
__attribute__((noinline)) void fn_008ffbb2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 008ffbb2 MOV AL,byte ptr [ESP + 0x38] */
    {   /* 008ffbb6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8ffbb8u; recomp_jump(c, 0x8ffbc1u); return; }  /* 008ffbb8 JE 0x8ffbc1 */
    c->eip = 0x8ffbb8u; recomp_jump(c, 0x8ffbbau); return;
}
__attribute__((noinline)) void fn_008ffbba(X86 *RECOMP_CTX c) {
    c->r[6] = 0x186u;  /* 008ffbba MOV ESI,0x186 */
    c->eip = 0x8ffbbfu; recomp_jump(c, 0x8ffbd7u); return;  /* 008ffbbf JMP 0x8ffbd7 */
}
__attribute__((noinline)) void fn_008ffbc1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f369u)) & 0xffu);  /* 008ffbc1 MOV AL,byte ptr [0xb4f369] */
    {   /* 008ffbc6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8ffbc8u; recomp_jump(c, 0x8ffbd2u); return; }  /* 008ffbc8 JE 0x8ffbd2 */
    c->eip = 0x8ffbc8u; recomp_jump(c, 0x8ffbcau); return;
}
__attribute__((noinline)) void fn_008ffbca(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x3cu))) & 0xffu);  /* 008ffbca MOV AL,byte ptr [ESP + 0x3c] */
    {   /* 008ffbce TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8ffbd0u; recomp_jump(c, 0x8ffc35u); return; }  /* 008ffbd0 JE 0x8ffc35 */
    c->eip = 0x8ffbd0u; recomp_jump(c, 0x8ffbd2u); return;
}
__attribute__((noinline)) void fn_008ffbd2(X86 *RECOMP_CTX c) {
    c->r[6] = 0x183u;  /* 008ffbd2 MOV ESI,0x183 */
    c->eip = 0x8ffbd2u; recomp_jump(c, 0x8ffbd7u); return;
}
__attribute__((noinline)) void fn_008ffbd7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 008ffbd7 MOV EDI,dword ptr [ESP + 0x24] */
    {   /* 008ffbdb PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffbdd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffbe2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ffbddu; recomp_jump(c, 0x8ffbe2u); return;
}
__attribute__((noinline)) void fn_008ffbe2(X86 *RECOMP_CTX c) {
    {   /* 008ffbe2 ADD ESP,0x4 */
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
    {   /* 008ffbe5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 008ffbe7 MOV dword ptr [ESP + 0x2c],EAX */
    if (c->eflags_zf) { c->eip = 0x8ffbebu; recomp_jump(c, 0x8ffbfcu); return; }  /* 008ffbeb JE 0x8ffbfc */
    c->eip = 0x8ffbebu; recomp_jump(c, 0x8ffbedu); return;
}
__attribute__((noinline)) void fn_008ffbed(X86 *RECOMP_CTX c) {
    {   /* 008ffbed TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 008ffbef MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x8ffbf7u; recomp_jump(c, 0x8ffc68u); return; }  /* 008ffbf7 JE 0x8ffc68 */
    c->eip = 0x8ffbf7u; recomp_jump(c, 0x8ffbf9u); return;
}
__attribute__((noinline)) void fn_008ffbf9(X86 *RECOMP_CTX c) {
    {   /* 008ffbf9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8ffbfau; recomp_jump(c, 0x8ffc0du); return;  /* 008ffbfa JMP 0x8ffc0d */
}
__attribute__((noinline)) void fn_008ffbfc(X86 *RECOMP_CTX c) {
    {   /* 008ffbfc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x1u));  /* 008ffbfe MOV dword ptr [ESP + 0x14],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ffc06u; recomp_jump(c, 0x8ffc68u); return; }  /* 008ffc06 JE 0x8ffc68 */
    c->eip = 0x8ffc06u; recomp_jump(c, 0x8ffc08u); return;
}
__attribute__((noinline)) void fn_008ffc08(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008ffc08 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008ffc0c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8ffc0cu; recomp_jump(c, 0x8ffc0du); return;
}
__attribute__((noinline)) void fn_008ffc0d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 008ffc0d MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 008ffc11 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 008ffc13 MOV DL,byte ptr [ECX] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008ffc15 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 008ffc19 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffc1b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffc1c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffc1d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8ffc1du; recomp_jump(c, 0x8ffc1eu); return;
}
__attribute__((noinline)) void fn_008ffc1e(X86 *RECOMP_CTX c) {
    {   /* 008ffc1e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffc1f CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffc24u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ffc1fu; recomp_jump(c, 0x8ffc24u); return;
}
__attribute__((noinline)) void fn_008ffc24(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 008ffc24 MOV dword ptr [ESP + 0x44],EAX */
    {   /* 008ffc28 ADD ESP,0x18 */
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
    c->r[0] = (c->r[4] + 0x2cu);  /* 008ffc2b LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 008ffc2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8ffc30u; recomp_jump(c, 0x8ffcffu); return;  /* 008ffc30 JMP 0x8ffcff */
}
__attribute__((noinline)) void fn_008ffc35(X86 *RECOMP_CTX c) {
    {   /* 008ffc35 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffc37 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffc3cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ffc37u; recomp_jump(c, 0x8ffc3cu); return;
}
__attribute__((noinline)) void fn_008ffc3c(X86 *RECOMP_CTX c) {
    {   /* 008ffc3c ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 008ffc3f MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 008ffc43 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x2u));  /* 008ffc45 MOV dword ptr [ESP + 0x14],0x2 */
    if (c->eflags_zf) { c->eip = 0x8ffc4du; recomp_jump(c, 0x8ffc68u); return; }  /* 008ffc4d JE 0x8ffc68 */
    c->eip = 0x8ffc4du; recomp_jump(c, 0x8ffc4fu); return;
}
__attribute__((noinline)) void fn_008ffc4f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 008ffc4f MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 008ffc53 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[2])) & 0xffu);  /* 008ffc55 MOV CL,byte ptr [EDX] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008ffc57 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008ffc5b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffc5d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffc5f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffc60 PUSH 0x185 */
        uint32_t v_ = 0x185u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffc65 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8ffc66u; recomp_jump(c, 0x8ffc1eu); return;  /* 008ffc66 JMP 0x8ffc1e */
}
__attribute__((noinline)) void fn_008ffc68(X86 *RECOMP_CTX c) {
    {   /* 008ffc68 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 008ffc6a MOV dword ptr [ESP + 0x2c],EAX */
    c->r[0] = (c->r[4] + 0x2cu);  /* 008ffc6e LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 008ffc72 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8ffc73u; recomp_jump(c, 0x8ffcffu); return;  /* 008ffc73 JMP 0x8ffcff */
}
__attribute__((noinline)) void fn_008ffc78(X86 *RECOMP_CTX c) {
    {   /* 008ffc78 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ffc7au; recomp_jump(c, 0x8ffd26u); return; }  /* 008ffc7a JNE 0x8ffd26 */
    c->eip = 0x8ffc7au; recomp_jump(c, 0x8ffc80u); return;
}
__attribute__((noinline)) void fn_008ffc80(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 008ffc80 MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 008ffc84 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffc86 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffc8bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ffc86u; recomp_jump(c, 0x8ffc8bu); return;
}
__attribute__((noinline)) void fn_008ffc8b(X86 *RECOMP_CTX c) {
    {   /* 008ffc8b ADD ESP,0x4 */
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
    {   /* 008ffc8e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 008ffc90 MOV dword ptr [ESP + 0x2c],EAX */
    if (c->eflags_zf) { c->eip = 0x8ffc94u; recomp_jump(c, 0x8ffcc3u); return; }  /* 008ffc94 JE 0x8ffcc3 */
    c->eip = 0x8ffc94u; recomp_jump(c, 0x8ffc96u); return;
}
__attribute__((noinline)) void fn_008ffc96(X86 *RECOMP_CTX c) {
    {   /* 008ffc96 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3u));  /* 008ffc98 MOV dword ptr [ESP + 0x14],0x3 */
    if (c->eflags_zf) { c->eip = 0x8ffca0u; recomp_jump(c, 0x8ffcf4u); return; }  /* 008ffca0 JE 0x8ffcf4 */
    c->eip = 0x8ffca0u; recomp_jump(c, 0x8ffca2u); return;
}
__attribute__((noinline)) void fn_008ffca2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008ffca2 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 008ffca6 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 008ffca8 MOV DL,byte ptr [ECX] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008ffcaa MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 008ffcae PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffcaf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffcb1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffcb2 PUSH 0x184 */
        uint32_t v_ = 0x184u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffcb7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffcb8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffcb9 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffcbeu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ffcb9u; recomp_jump(c, 0x8ffcbeu); return;
}
__attribute__((noinline)) void fn_008ffcbe(X86 *RECOMP_CTX c) {
    {   /* 008ffcbe ADD ESP,0x18 */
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
    c->eip = 0x8ffcc1u; recomp_jump(c, 0x8ffcf6u); return;  /* 008ffcc1 JMP 0x8ffcf6 */
}
__attribute__((noinline)) void fn_008ffcc3(X86 *RECOMP_CTX c) {
    {   /* 008ffcc3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x4u));  /* 008ffcc5 MOV dword ptr [ESP + 0x14],0x4 */
    if (c->eflags_zf) { c->eip = 0x8ffccdu; recomp_jump(c, 0x8ffcf4u); return; }  /* 008ffccd JE 0x8ffcf4 */
    c->eip = 0x8ffccdu; recomp_jump(c, 0x8ffccfu); return;
}
__attribute__((noinline)) void fn_008ffccf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008ffccf MOV EDX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008ffcd3 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 008ffcd7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffcd8 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 008ffcda MOV DL,byte ptr [ECX] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008ffcdc MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 008ffce0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffce2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffce3 PUSH 0x184 */
        uint32_t v_ = 0x184u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffce8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffce9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffcea CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffcefu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ffceau; recomp_jump(c, 0x8ffcefu); return;
}
__attribute__((noinline)) void fn_008ffcef(X86 *RECOMP_CTX c) {
    {   /* 008ffcef ADD ESP,0x18 */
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
    c->eip = 0x8ffcf2u; recomp_jump(c, 0x8ffcf6u); return;  /* 008ffcf2 JMP 0x8ffcf6 */
}
__attribute__((noinline)) void fn_008ffcf4(X86 *RECOMP_CTX c) {
    {   /* 008ffcf4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8ffcf4u; recomp_jump(c, 0x8ffcf6u); return;
}
__attribute__((noinline)) void fn_008ffcf6(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x2cu);  /* 008ffcf6 LEA EDX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 008ffcfa MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 008ffcfe PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8ffcfeu; recomp_jump(c, 0x8ffcffu); return;
}
__attribute__((noinline)) void fn_008ffcff(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x18cu);  /* 008ffcff LEA ECX,dword ptr [EBP + 0x18c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 008ffd05 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 008ffd0d CALL 0x856300 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffd12u);
        recomp_call(c, 0x856300u);
    }
    c->eip = 0x8ffd0du; recomp_jump(c, 0x8ffd12u); return;
}
__attribute__((noinline)) void fn_008ffd12(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 008ffd12 MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008ffd16 MOV dword ptr FS:[0x0],ECX */
    {   /* 008ffd1d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008ffd1e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008ffd1f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008ffd20 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 40u; recomp_return(c); return;  /* 008ffd23 RET 0x24 */
}
__attribute__((noinline)) void fn_008ffd26(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 008ffd26 MOV EAX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 008ffd2a MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 008ffd2e INC word ptr [EAX] */
        uint32_t ad_ = c->r[0];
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
    {   /* 008ffd31 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008ffd32 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008ffd33 MOV dword ptr FS:[0x0],ECX */
    {   /* 008ffd3a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008ffd3b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 40u; recomp_return(c); return;  /* 008ffd3e RET 0x24 */
}
__attribute__((noinline)) void fn_008ffd50(X86 *RECOMP_CTX c) {
    {   /* 008ffd50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffd52 PUSH 0x9940b6 */
        uint32_t v_ = 0x9940b6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008ffd57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008ffd5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008ffd5e MOV dword ptr FS:[0x0],ESP */
    {   /* 008ffd65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 008ffd66 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 008ffd6a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008ffd6c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 008ffd6d MOV EBP,ECX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x8ffd6fu; recomp_jump(c, 0x8ffed0u); return; }  /* 008ffd6f JLE 0x8ffed0 */
    c->eip = 0x8ffd6fu; recomp_jump(c, 0x8ffd75u); return;
}
__attribute__((noinline)) void fn_008ffd75(X86 *RECOMP_CTX c) {
    {   /* 008ffd75 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffd76 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8ffd77u; recomp_jump(c, 0x8ffd80u); return;  /* 008ffd77 JMP 0x8ffd80 */
}
__attribute__((noinline)) void fn_008ffd80(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 008ffd80 MOV CL,byte ptr [ESP + 0x30] */
    {   /* 008ffd84 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 008ffd86 MOV CL,byte ptr [ESP + 0x28] */
    if (!c->eflags_zf) { c->eip = 0x8ffd8au; recomp_jump(c, 0x8ffe2bu); return; }  /* 008ffd8a JNE 0x8ffe2b */
    c->eip = 0x8ffd8au; recomp_jump(c, 0x8ffd90u); return;
}
__attribute__((noinline)) void fn_008ffd90(X86 *RECOMP_CTX c) {
    {   /* 008ffd90 CMP CL,0x1 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ffd93u; recomp_jump(c, 0x8ffeb5u); return; }  /* 008ffd93 JNE 0x8ffeb5 */
    c->eip = 0x8ffd93u; recomp_jump(c, 0x8ffd99u); return;
}
__attribute__((noinline)) void fn_008ffd99(X86 *RECOMP_CTX c) {
    {   /* 008ffd99 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffd9b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffda0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ffd9bu; recomp_jump(c, 0x8ffda0u); return;
}
__attribute__((noinline)) void fn_008ffda0(X86 *RECOMP_CTX c) {
    {   /* 008ffda0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 008ffda3 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 008ffda7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 008ffda9 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x8ffdb1u; recomp_jump(c, 0x8ffdd7u); return; }  /* 008ffdb1 JE 0x8ffdd7 */
    c->eip = 0x8ffdb1u; recomp_jump(c, 0x8ffdb3u); return;
}
__attribute__((noinline)) void fn_008ffdb3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 008ffdb3 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 008ffdb7 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 008ffdb9 MOV DL,byte ptr [ECX] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008ffdbb MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 008ffdbf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffdc1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffdc3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffdc4 PUSH 0x189 */
        uint32_t v_ = 0x189u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffdc9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffdca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffdcb CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffdd0u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ffdcbu; recomp_jump(c, 0x8ffdd0u); return;
}
__attribute__((noinline)) void fn_008ffdd0(X86 *RECOMP_CTX c) {
    {   /* 008ffdd0 ADD ESP,0x18 */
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
    c->r[7] = c->r[0];  /* 008ffdd3 MOV EDI,EAX */
    c->eip = 0x8ffdd5u; recomp_jump(c, 0x8ffdd9u); return;  /* 008ffdd5 JMP 0x8ffdd9 */
}
__attribute__((noinline)) void fn_008ffdd7(X86 *RECOMP_CTX c) {
    {   /* 008ffdd7 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8ffdd7u; recomp_jump(c, 0x8ffdd9u); return;
}
__attribute__((noinline)) void fn_008ffdd9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x18cu));  /* 008ffdd9 MOV EDX,dword ptr [EBP + 0x18c] */
    c->r[6] = (c->r[5] + 0x18cu);  /* 008ffddf LEA ESI,dword ptr [EBP + 0x18c] */
    c->r[1] = c->r[6];  /* 008ffde5 MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 008ffde7 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 008ffdef CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x8ffdf2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8ffdefu; recomp_jump(c, 0x8ffdf2u); return;
}
__attribute__((noinline)) void fn_008ffdf2(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[7]));  /* 008ffdf2 MOV dword ptr [EAX + 0x8],EDI */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 008ffdf5 MOV dword ptr [EAX],0x0 */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 008ffdfb MOV ECX,dword ptr [ESI + 0x8] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 008ffdfe MOV dword ptr [EAX + 0x4],ECX */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 008ffe01 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 008ffe04 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8ffe06u; recomp_jump(c, 0x8ffe19u); return; }  /* 008ffe06 JE 0x8ffe19 */
    c->eip = 0x8ffe06u; recomp_jump(c, 0x8ffe08u); return;
}
__attribute__((noinline)) void fn_008ffe08(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 008ffe08 MOV dword ptr [ECX],EAX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 008ffe0a MOV dword ptr [ESI + 0x8],EAX */
    {   /* 008ffe0d INC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008ffe10 MOV EAX,dword ptr [ESP + 0x34] */
    c->eip = 0x8ffe14u; recomp_jump(c, 0x8ffebcu); return;  /* 008ffe14 JMP 0x8ffebc */
}
__attribute__((noinline)) void fn_008ffe19(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 008ffe19 MOV dword ptr [ESI + 0x4],EAX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 008ffe1c MOV dword ptr [ESI + 0x8],EAX */
    {   /* 008ffe1f INC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008ffe22 MOV EAX,dword ptr [ESP + 0x34] */
    c->eip = 0x8ffe26u; recomp_jump(c, 0x8ffebcu); return;  /* 008ffe26 JMP 0x8ffebc */
}
__attribute__((noinline)) void fn_008ffe2b(X86 *RECOMP_CTX c) {
    {   /* 008ffe2b CMP CL,0x1 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8ffe2eu; recomp_jump(c, 0x8ffeb5u); return; }  /* 008ffe2e JNE 0x8ffeb5 */
    c->eip = 0x8ffe2eu; recomp_jump(c, 0x8ffe34u); return;
}
__attribute__((noinline)) void fn_008ffe34(X86 *RECOMP_CTX c) {
    {   /* 008ffe34 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffe36 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffe3bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8ffe36u; recomp_jump(c, 0x8ffe3bu); return;
}
__attribute__((noinline)) void fn_008ffe3b(X86 *RECOMP_CTX c) {
    {   /* 008ffe3b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 008ffe3e MOV dword ptr [ESP + 0xc],EAX */
    {   /* 008ffe42 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 008ffe44 MOV dword ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ffe4cu; recomp_jump(c, 0x8ffe72u); return; }  /* 008ffe4c JE 0x8ffe72 */
    c->eip = 0x8ffe4cu; recomp_jump(c, 0x8ffe4eu); return;
}
__attribute__((noinline)) void fn_008ffe4e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 008ffe4e MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 008ffe52 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[2])) & 0xffu);  /* 008ffe54 MOV CL,byte ptr [EDX] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008ffe56 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008ffe5a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffe5c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffe5e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffe5f PUSH 0x18a */
        uint32_t v_ = 0x18au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffe64 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffe65 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffe66 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ffe6bu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8ffe66u; recomp_jump(c, 0x8ffe6bu); return;
}
__attribute__((noinline)) void fn_008ffe6b(X86 *RECOMP_CTX c) {
    {   /* 008ffe6b ADD ESP,0x18 */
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
    c->r[7] = c->r[0];  /* 008ffe6e MOV EDI,EAX */
    c->eip = 0x8ffe70u; recomp_jump(c, 0x8ffe74u); return;  /* 008ffe70 JMP 0x8ffe74 */
}
__attribute__((noinline)) void fn_008ffe72(X86 *RECOMP_CTX c) {
    {   /* 008ffe72 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8ffe72u; recomp_jump(c, 0x8ffe74u); return;
}
__attribute__((noinline)) void fn_008ffe74(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x18cu));  /* 008ffe74 MOV EAX,dword ptr [EBP + 0x18c] */
    c->r[6] = (c->r[5] + 0x18cu);  /* 008ffe7a LEA ESI,dword ptr [EBP + 0x18c] */
    c->r[1] = c->r[6];  /* 008ffe80 MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 008ffe82 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 008ffe8a CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x8ffe8du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8ffe8au; recomp_jump(c, 0x8ffe8du); return;
}
__attribute__((noinline)) void fn_008ffe8d(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[7]));  /* 008ffe8d MOV dword ptr [EAX + 0x8],EDI */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 008ffe90 MOV dword ptr [EAX],0x0 */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 008ffe96 MOV ECX,dword ptr [ESI + 0x8] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 008ffe99 MOV dword ptr [EAX + 0x4],ECX */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 008ffe9c MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 008ffe9f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8ffea1u; recomp_jump(c, 0x8ffe19u); return; }  /* 008ffea1 JE 0x8ffe19 */
    c->eip = 0x8ffea1u; recomp_jump(c, 0x8ffea7u); return;
}
__attribute__((noinline)) void fn_008ffea7(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 008ffea7 MOV dword ptr [ECX],EAX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 008ffea9 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 008ffeac INC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008ffeaf MOV EAX,dword ptr [ESP + 0x34] */
    c->eip = 0x8ffeb3u; recomp_jump(c, 0x8ffebcu); return;  /* 008ffeb3 JMP 0x8ffebc */
}
__attribute__((noinline)) void fn_008ffeb5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008ffeb5 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 008ffeb9 INC word ptr [ECX] */
        uint32_t ad_ = c->r[1];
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
    c->eip = 0x8ffeb9u; recomp_jump(c, 0x8ffebcu); return;
}
__attribute__((noinline)) void fn_008ffebc(X86 *RECOMP_CTX c) {
    {   /* 008ffebc SUB EAX,dword ptr [0xb4f16c] */
        uint32_t a_ = c->r[0], b_ = rd32(0xb4f16cu);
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
    {   /* 008ffec2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 008ffec4 MOV dword ptr [ESP + 0x34],EAX */
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x8ffec8u; recomp_jump(c, 0x8ffd80u); return; }  /* 008ffec8 JG 0x8ffd80 */
    c->eip = 0x8ffec8u; recomp_jump(c, 0x8ffeceu); return;
}
__attribute__((noinline)) void fn_008ffece(X86 *RECOMP_CTX c) {
    {   /* 008ffece POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008ffecf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x8ffecfu; recomp_jump(c, 0x8ffed0u); return;
}
__attribute__((noinline)) void fn_008ffed0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 008ffed0 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 008ffed4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008ffed5 MOV dword ptr FS:[0x0],ECX */
    {   /* 008ffedc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 008ffedf RET 0x18 */
}
__attribute__((noinline)) void fn_008ffef0(X86 *RECOMP_CTX c) {
    {   /* 008ffef0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ffef2 PUSH 0x9940d6 */
        uint32_t v_ = 0x9940d6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008ffef7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008ffefd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008ffefe MOV dword ptr FS:[0x0],ESP */
    {   /* 008fff05 SUB ESP,0x20 */
        uint32_t a_ = c->r[4], b_ = 0x20u;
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
    {   /* 008fff08 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fff09 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x38u));  /* 008fff0a MOV EBP,dword ptr [ESP + 0x38] */
    {   /* 008fff0e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fff0f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 008fff10 MOV EBX,ECX */
    {   /* 008fff12 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 008fff14 MOV ECX,EBP */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 008fff16 MOV dword ptr [ESP + 0x18],EBX */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 008fff1a MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 008fff22 CALL 0x6fd340 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fff27u);
        recomp_call(c, 0x6fd340u);
    }
    c->eip = 0x8fff22u; recomp_jump(c, 0x8fff27u); return;
}
__attribute__((noinline)) void fn_008fff27(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x44u));  /* 008fff27 MOV ESI,dword ptr [ESP + 0x44] */
    c->r[0] = (c->r[4] + 0x44u);  /* 008fff2b LEA EAX,dword ptr [ESP + 0x44] */
    {   /* 008fff2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008fff30 MOV ECX,ESI */
    {   /* 008fff32 CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fff37u);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x8fff32u; recomp_jump(c, 0x8fff37u); return;
}
__attribute__((noinline)) void fn_008fff37(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 008fff37 MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 008fff3b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8fff3du; recomp_jump(c, 0x8fff5bu); return; }  /* 008fff3d JE 0x8fff5b */
    c->eip = 0x8fff3du; recomp_jump(c, 0x8fff3fu); return;
}
__attribute__((noinline)) void fn_008fff3f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 008fff3f MOV EDI,EAX */
    {   /* 008fff41 ADD EAX,0x4 */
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
    {   /* 008fff44 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fff45 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8fff4bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8fff45u; recomp_jump(c, 0x8fff4bu); return;
}
__attribute__((noinline)) void fn_008fff4b(X86 *RECOMP_CTX c) {
    {   /* 008fff4b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fff4du; recomp_jump(c, 0x8fff5bu); return; }  /* 008fff4d JNE 0x8fff5b */
    c->eip = 0x8fff4du; recomp_jump(c, 0x8fff4fu); return;
}
__attribute__((noinline)) void fn_008fff4f(X86 *RECOMP_CTX c) {
    {   /* 008fff4f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8fff51u; recomp_jump(c, 0x8fff5bu); return; }  /* 008fff51 JE 0x8fff5b */
    c->eip = 0x8fff51u; recomp_jump(c, 0x8fff53u); return;
}
__attribute__((noinline)) void fn_008fff53(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008fff53 MOV EDX,dword ptr [EDI] */
    {   /* 008fff55 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008fff57 MOV ECX,EDI */
    {   /* 008fff59 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8fff5bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8fff59u; recomp_jump(c, 0x8fff5bu); return;
}
__attribute__((noinline)) void fn_008fff5b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x58u));  /* 008fff5b MOV EAX,dword ptr [ESP + 0x58] */
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 008fff5f MOV ECX,dword ptr [ESP + 0x50] */
    c->r[2] = rd32((c->r[4] + 0x4cu));  /* 008fff63 MOV EDX,dword ptr [ESP + 0x4c] */
    {   /* 008fff67 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 008fff68 MOV EAX,dword ptr [ESP + 0x4c] */
    {   /* 008fff6c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fff6d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fff6e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fff6f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008fff70 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008fff71 MOV ECX,EBX */
    {   /* 008fff73 CALL 0x903910 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fff78u);
        recomp_call(c, 0x903910u);
    }
    c->eip = 0x8fff73u; recomp_jump(c, 0x8fff78u); return;
}
__attribute__((noinline)) void fn_008fff78(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad1f7cu);  /* 008fff78 MOV EAX,dword ptr [0xad1f7c] */
    {   /* 008fff7d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (uint32_t)(rd16((c->r[3] + 0x2b0u)));  /* 008fff7f MOVZX ECX,word ptr [EBX + 0x2b0] */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x8fff86u; recomp_jump(c, 0x8fff90u); return; }  /* 008fff86 JBE 0x8fff90 */
    c->eip = 0x8fff86u; recomp_jump(c, 0x8fff88u); return;
}
__attribute__((noinline)) void fn_008fff88(X86 *RECOMP_CTX c) {
    {   /* 008fff88 CMP ECX,EAX */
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
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[0]));  /* 008fff8a MOV dword ptr [ESP + 0x58],EAX */
    if (!c->eflags_cf) { c->eip = 0x8fff8eu; recomp_jump(c, 0x8fff94u); return; }  /* 008fff8e JAE 0x8fff94 */
    c->eip = 0x8fff8eu; recomp_jump(c, 0x8fff90u); return;
}
__attribute__((noinline)) void fn_008fff90(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[1]));  /* 008fff90 MOV dword ptr [ESP + 0x58],ECX */
    c->eip = 0x8fff90u; recomp_jump(c, 0x8fff94u); return;
}
__attribute__((noinline)) void fn_008fff94(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f16au)) & 0xffu);  /* 008fff94 MOV AL,byte ptr [0xb4f16a] */
    {   /* 008fff99 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8fff9bu; recomp_jump(c, 0x90056fu); return; }  /* 008fff9b JNE 0x90056f */
    c->eip = 0x8fff9bu; recomp_jump(c, 0x8fffa1u); return;
}
__attribute__((noinline)) void fn_008fffa1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 008fffa1 MOV ECX,EBX */
    {   /* 008fffa3 CALL 0x87f460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fffa8u);
        recomp_call(c, 0x87f460u);
    }
    c->eip = 0x8fffa3u; recomp_jump(c, 0x8fffa8u); return;
}
__attribute__((noinline)) void fn_008fffa8(X86 *RECOMP_CTX c) {
    {   /* 008fffa8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 008fffaa MOV dword ptr [ESP + 0x44],EAX */
    if (c->eflags_zf) { c->eip = 0x8fffaeu; recomp_jump(c, 0x90025cu); return; }  /* 008fffae JE 0x90025c */
    c->eip = 0x8fffaeu; recomp_jump(c, 0x8fffb4u); return;
}
__attribute__((noinline)) void fn_008fffb4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008fffb4 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008fffb8 CALL 0x87f6c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fffbdu);
        recomp_call(c, 0x87f6c0u);
    }
    c->eip = 0x8fffb8u; recomp_jump(c, 0x8fffbdu); return;
}
__attribute__((noinline)) void fn_008fffbd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0x9eb07cu);  /* 008fffbd MOV EDI,dword ptr [0x9eb07c] */
    c->eip = 0x8fffbdu; recomp_jump(c, 0x8fffc3u); return;
}
__attribute__((noinline)) void fn_008fffc3(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 008fffc3 MOV EBP,EAX */
    {   /* 008fffc5 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8fffc7u; recomp_jump(c, 0x90001fu); return; }  /* 008fffc7 JE 0x90001f */
    c->eip = 0x8fffc7u; recomp_jump(c, 0x8fffc9u); return;
}
__attribute__((noinline)) void fn_008fffc9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x24u);  /* 008fffc9 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 008fffcd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 008fffce MOV ECX,EBP */
    {   /* 008fffd0 CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x8fffd5u);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x8fffd0u; recomp_jump(c, 0x8fffd5u); return;
}
__attribute__((noinline)) void fn_008fffd5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb483f0u));  /* 008fffd5 FLD float ptr [0xb483f0] */
    {   /* 008fffdb OR dword ptr [ESP + 0x10],0x1 */
        uint32_t ad_ = (c->r[4] + 0x10u);
        uint32_t r_ = (rd32(ad_) | 0x1u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(c->r[0]);  /* 008fffe0 MOV ECX,dword ptr [EAX] */
    fpush(c, (double)rdf32((c->r[1] + 0x290u)));  /* 008fffe2 FLD float ptr [ECX + 0x290] */
    {   /* 008fffe8 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008fffea FNSTSW AX */
    {   /* 008fffec TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x8fffefu; recomp_jump(c, 0x90001fu); return; }  /* 008fffef JP 0x90001f */
    c->eip = 0x8fffefu; recomp_jump(c, 0x8ffff1u); return;
}
__attribute__((noinline)) void fn_008ffff1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb483f4u));  /* 008ffff1 FLD float ptr [0xb483f4] */
    fpush(c, (double)rdf32((c->r[1] + 0x294u)));  /* 008ffff7 FLD float ptr [ECX + 0x294] */
    {   /* 008ffffd FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008fffff FNSTSW AX */
    {   /* 00900001 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x900004u; recomp_jump(c, 0x90001fu); return; }  /* 00900004 JP 0x90001f */
    c->eip = 0x900004u; recomp_jump(c, 0x900006u); return;
}
bool unit_008fe7e7(X86* c, uint32_t va) {
    switch (va) {
    case 0x8fe7e7: fn_008fe7e7(c); return true;
    case 0x8fe7ef: fn_008fe7ef(c); return true;
    case 0x8fe7f7: fn_008fe7f7(c); return true;
    case 0x8fe7fe: fn_008fe7fe(c); return true;
    case 0x8fe815: fn_008fe815(c); return true;
    case 0x8fe833: fn_008fe833(c); return true;
    case 0x8fe83b: fn_008fe83b(c); return true;
    case 0x8fe846: fn_008fe846(c); return true;
    case 0x8fe84d: fn_008fe84d(c); return true;
    case 0x8fe864: fn_008fe864(c); return true;
    case 0x8fe882: fn_008fe882(c); return true;
    case 0x8fe88a: fn_008fe88a(c); return true;
    case 0x8fe892: fn_008fe892(c); return true;
    case 0x8fe89a: fn_008fe89a(c); return true;
    case 0x8fe8a1: fn_008fe8a1(c); return true;
    case 0x8fe8b8: fn_008fe8b8(c); return true;
    case 0x8fe8d6: fn_008fe8d6(c); return true;
    case 0x8fe8de: fn_008fe8de(c); return true;
    case 0x8fe8e6: fn_008fe8e6(c); return true;
    case 0x8fe8ed: fn_008fe8ed(c); return true;
    case 0x8fe904: fn_008fe904(c); return true;
    case 0x8fe922: fn_008fe922(c); return true;
    case 0x8fe92a: fn_008fe92a(c); return true;
    case 0x8fe936: fn_008fe936(c); return true;
    case 0x8fe93a: fn_008fe93a(c); return true;
    case 0x8fe947: fn_008fe947(c); return true;
    case 0x8fe950: fn_008fe950(c); return true;
    case 0x8fe958: fn_008fe958(c); return true;
    case 0x8fe968: fn_008fe968(c); return true;
    case 0x8fe970: fn_008fe970(c); return true;
    case 0x8fe978: fn_008fe978(c); return true;
    case 0x8fe97f: fn_008fe97f(c); return true;
    case 0x8fe996: fn_008fe996(c); return true;
    case 0x8fe9b4: fn_008fe9b4(c); return true;
    case 0x8fe9bc: fn_008fe9bc(c); return true;
    case 0x8fe9c4: fn_008fe9c4(c); return true;
    case 0x8fe9cb: fn_008fe9cb(c); return true;
    case 0x8fe9e2: fn_008fe9e2(c); return true;
    case 0x8fea00: fn_008fea00(c); return true;
    case 0x8fea08: fn_008fea08(c); return true;
    case 0x8fea10: fn_008fea10(c); return true;
    case 0x8fea18: fn_008fea18(c); return true;
    case 0x8fea1f: fn_008fea1f(c); return true;
    case 0x8fea36: fn_008fea36(c); return true;
    case 0x8fea54: fn_008fea54(c); return true;
    case 0x8fea5c: fn_008fea5c(c); return true;
    case 0x8fea64: fn_008fea64(c); return true;
    case 0x8fea6b: fn_008fea6b(c); return true;
    case 0x8fea82: fn_008fea82(c); return true;
    case 0x8feaa0: fn_008feaa0(c); return true;
    case 0x8feaa8: fn_008feaa8(c); return true;
    case 0x8feaac: fn_008feaac(c); return true;
    case 0x8feab9: fn_008feab9(c); return true;
    case 0x8feac2: fn_008feac2(c); return true;
    case 0x8feaca: fn_008feaca(c); return true;
    case 0x8feada: fn_008feada(c); return true;
    case 0x8feae6: fn_008feae6(c); return true;
    case 0x8feaee: fn_008feaee(c); return true;
    case 0x8feaf6: fn_008feaf6(c); return true;
    case 0x8feafd: fn_008feafd(c); return true;
    case 0x8feb14: fn_008feb14(c); return true;
    case 0x8feb32: fn_008feb32(c); return true;
    case 0x8feb3a: fn_008feb3a(c); return true;
    case 0x8feb42: fn_008feb42(c); return true;
    case 0x8feb49: fn_008feb49(c); return true;
    case 0x8feb60: fn_008feb60(c); return true;
    case 0x8feb7e: fn_008feb7e(c); return true;
    case 0x8feb86: fn_008feb86(c); return true;
    case 0x8feb8e: fn_008feb8e(c); return true;
    case 0x8feb96: fn_008feb96(c); return true;
    case 0x8feb9d: fn_008feb9d(c); return true;
    case 0x8febb4: fn_008febb4(c); return true;
    case 0x8febd2: fn_008febd2(c); return true;
    case 0x8febda: fn_008febda(c); return true;
    case 0x8febe2: fn_008febe2(c); return true;
    case 0x8febe9: fn_008febe9(c); return true;
    case 0x8fec00: fn_008fec00(c); return true;
    case 0x8fec1e: fn_008fec1e(c); return true;
    case 0x8fec26: fn_008fec26(c); return true;
    case 0x8fec2e: fn_008fec2e(c); return true;
    case 0x8fec36: fn_008fec36(c); return true;
    case 0x8fec3d: fn_008fec3d(c); return true;
    case 0x8fec50: fn_008fec50(c); return true;
    case 0x8fec6e: fn_008fec6e(c); return true;
    case 0x8fec73: fn_008fec73(c); return true;
    case 0x8fec77: fn_008fec77(c); return true;
    case 0x8fec7e: fn_008fec7e(c); return true;
    case 0x8fec91: fn_008fec91(c); return true;
    case 0x8fecaf: fn_008fecaf(c); return true;
    case 0x8fecb4: fn_008fecb4(c); return true;
    case 0x8fecb6: fn_008fecb6(c); return true;
    case 0x8fecbf: fn_008fecbf(c); return true;
    case 0x8fecd2: fn_008fecd2(c); return true;
    case 0x8fecd4: fn_008fecd4(c); return true;
    case 0x8fecdb: fn_008fecdb(c); return true;
    case 0x8fed00: fn_008fed00(c); return true;
    case 0x8fed2d: fn_008fed2d(c); return true;
    case 0x8fed35: fn_008fed35(c); return true;
    case 0x8fed41: fn_008fed41(c); return true;
    case 0x8fed4d: fn_008fed4d(c); return true;
    case 0x8fed55: fn_008fed55(c); return true;
    case 0x8fed5c: fn_008fed5c(c); return true;
    case 0x8fed73: fn_008fed73(c); return true;
    case 0x8fed94: fn_008fed94(c); return true;
    case 0x8fed9c: fn_008fed9c(c); return true;
    case 0x8feda4: fn_008feda4(c); return true;
    case 0x8fedab: fn_008fedab(c); return true;
    case 0x8fedc2: fn_008fedc2(c); return true;
    case 0x8fede3: fn_008fede3(c); return true;
    case 0x8fedeb: fn_008fedeb(c); return true;
    case 0x8fedf6: fn_008fedf6(c); return true;
    case 0x8fedfd: fn_008fedfd(c); return true;
    case 0x8fee14: fn_008fee14(c); return true;
    case 0x8fee35: fn_008fee35(c); return true;
    case 0x8fee3d: fn_008fee3d(c); return true;
    case 0x8fee48: fn_008fee48(c); return true;
    case 0x8fee4f: fn_008fee4f(c); return true;
    case 0x8fee66: fn_008fee66(c); return true;
    case 0x8fee87: fn_008fee87(c); return true;
    case 0x8fee8f: fn_008fee8f(c); return true;
    case 0x8fee97: fn_008fee97(c); return true;
    case 0x8feea3: fn_008feea3(c); return true;
    case 0x8feeab: fn_008feeab(c); return true;
    case 0x8feeb2: fn_008feeb2(c); return true;
    case 0x8feec9: fn_008feec9(c); return true;
    case 0x8feeea: fn_008feeea(c); return true;
    case 0x8feef2: fn_008feef2(c); return true;
    case 0x8feefa: fn_008feefa(c); return true;
    case 0x8fef01: fn_008fef01(c); return true;
    case 0x8fef14: fn_008fef14(c); return true;
    case 0x8fef35: fn_008fef35(c); return true;
    case 0x8fef3a: fn_008fef3a(c); return true;
    case 0x8fef41: fn_008fef41(c); return true;
    case 0x8fef48: fn_008fef48(c); return true;
    case 0x8fef5b: fn_008fef5b(c); return true;
    case 0x8fef7c: fn_008fef7c(c); return true;
    case 0x8fef81: fn_008fef81(c); return true;
    case 0x8fef83: fn_008fef83(c); return true;
    case 0x8fef9f: fn_008fef9f(c); return true;
    case 0x8fefa1: fn_008fefa1(c); return true;
    case 0x8fefa8: fn_008fefa8(c); return true;
    case 0x8fefc0: fn_008fefc0(c); return true;
    case 0x8fefed: fn_008fefed(c); return true;
    case 0x8feff5: fn_008feff5(c); return true;
    case 0x8ff001: fn_008ff001(c); return true;
    case 0x8ff00d: fn_008ff00d(c); return true;
    case 0x8ff015: fn_008ff015(c); return true;
    case 0x8ff01c: fn_008ff01c(c); return true;
    case 0x8ff033: fn_008ff033(c); return true;
    case 0x8ff059: fn_008ff059(c); return true;
    case 0x8ff061: fn_008ff061(c); return true;
    case 0x8ff069: fn_008ff069(c); return true;
    case 0x8ff070: fn_008ff070(c); return true;
    case 0x8ff087: fn_008ff087(c); return true;
    case 0x8ff0ad: fn_008ff0ad(c); return true;
    case 0x8ff0b5: fn_008ff0b5(c); return true;
    case 0x8ff0c0: fn_008ff0c0(c); return true;
    case 0x8ff0c7: fn_008ff0c7(c); return true;
    case 0x8ff0de: fn_008ff0de(c); return true;
    case 0x8ff104: fn_008ff104(c); return true;
    case 0x8ff10c: fn_008ff10c(c); return true;
    case 0x8ff117: fn_008ff117(c); return true;
    case 0x8ff11e: fn_008ff11e(c); return true;
    case 0x8ff135: fn_008ff135(c); return true;
    case 0x8ff15b: fn_008ff15b(c); return true;
    case 0x8ff163: fn_008ff163(c); return true;
    case 0x8ff16b: fn_008ff16b(c); return true;
    case 0x8ff177: fn_008ff177(c); return true;
    case 0x8ff17f: fn_008ff17f(c); return true;
    case 0x8ff186: fn_008ff186(c); return true;
    case 0x8ff19d: fn_008ff19d(c); return true;
    case 0x8ff1c3: fn_008ff1c3(c); return true;
    case 0x8ff1cb: fn_008ff1cb(c); return true;
    case 0x8ff1d3: fn_008ff1d3(c); return true;
    case 0x8ff1da: fn_008ff1da(c); return true;
    case 0x8ff1ed: fn_008ff1ed(c); return true;
    case 0x8ff213: fn_008ff213(c); return true;
    case 0x8ff218: fn_008ff218(c); return true;
    case 0x8ff21f: fn_008ff21f(c); return true;
    case 0x8ff226: fn_008ff226(c); return true;
    case 0x8ff239: fn_008ff239(c); return true;
    case 0x8ff25f: fn_008ff25f(c); return true;
    case 0x8ff264: fn_008ff264(c); return true;
    case 0x8ff266: fn_008ff266(c); return true;
    case 0x8ff282: fn_008ff282(c); return true;
    case 0x8ff284: fn_008ff284(c); return true;
    case 0x8ff28b: fn_008ff28b(c); return true;
    case 0x8ff2b0: fn_008ff2b0(c); return true;
    case 0x8ff2d4: fn_008ff2d4(c); return true;
    case 0x8ff2e0: fn_008ff2e0(c); return true;
    case 0x8ff2e4: fn_008ff2e4(c); return true;
    case 0x8ff2eb: fn_008ff2eb(c); return true;
    case 0x8ff2fe: fn_008ff2fe(c); return true;
    case 0x8ff31b: fn_008ff31b(c); return true;
    case 0x8ff320: fn_008ff320(c); return true;
    case 0x8ff339: fn_008ff339(c); return true;
    case 0x8ff33d: fn_008ff33d(c); return true;
    case 0x8ff344: fn_008ff344(c); return true;
    case 0x8ff357: fn_008ff357(c); return true;
    case 0x8ff374: fn_008ff374(c); return true;
    case 0x8ff379: fn_008ff379(c); return true;
    case 0x8ff37b: fn_008ff37b(c); return true;
    case 0x8ff397: fn_008ff397(c); return true;
    case 0x8ff3a9: fn_008ff3a9(c); return true;
    case 0x8ff3e7: fn_008ff3e7(c); return true;
    case 0x8ff400: fn_008ff400(c); return true;
    case 0x8ff436: fn_008ff436(c); return true;
    case 0x8ff44d: fn_008ff44d(c); return true;
    case 0x8ff462: fn_008ff462(c); return true;
    case 0x8ff477: fn_008ff477(c); return true;
    case 0x8ff47b: fn_008ff47b(c); return true;
    case 0x8ff47d: fn_008ff47d(c); return true;
    case 0x8ff485: fn_008ff485(c); return true;
    case 0x8ff48f: fn_008ff48f(c); return true;
    case 0x8ff493: fn_008ff493(c); return true;
    case 0x8ff497: fn_008ff497(c); return true;
    case 0x8ff49f: fn_008ff49f(c); return true;
    case 0x8ff4a7: fn_008ff4a7(c); return true;
    case 0x8ff4bb: fn_008ff4bb(c); return true;
    case 0x8ff4c7: fn_008ff4c7(c); return true;
    case 0x8ff4d3: fn_008ff4d3(c); return true;
    case 0x8ff4df: fn_008ff4df(c); return true;
    case 0x8ff4e7: fn_008ff4e7(c); return true;
    case 0x8ff4f3: fn_008ff4f3(c); return true;
    case 0x8ff4fb: fn_008ff4fb(c); return true;
    case 0x8ff502: fn_008ff502(c); return true;
    case 0x8ff519: fn_008ff519(c); return true;
    case 0x8ff531: fn_008ff531(c); return true;
    case 0x8ff539: fn_008ff539(c); return true;
    case 0x8ff541: fn_008ff541(c); return true;
    case 0x8ff548: fn_008ff548(c); return true;
    case 0x8ff55f: fn_008ff55f(c); return true;
    case 0x8ff577: fn_008ff577(c); return true;
    case 0x8ff57f: fn_008ff57f(c); return true;
    case 0x8ff58a: fn_008ff58a(c); return true;
    case 0x8ff591: fn_008ff591(c); return true;
    case 0x8ff5a8: fn_008ff5a8(c); return true;
    case 0x8ff5c0: fn_008ff5c0(c); return true;
    case 0x8ff5c8: fn_008ff5c8(c); return true;
    case 0x8ff5d0: fn_008ff5d0(c); return true;
    case 0x8ff5dc: fn_008ff5dc(c); return true;
    case 0x8ff5e4: fn_008ff5e4(c); return true;
    case 0x8ff5eb: fn_008ff5eb(c); return true;
    case 0x8ff602: fn_008ff602(c); return true;
    case 0x8ff61a: fn_008ff61a(c); return true;
    case 0x8ff622: fn_008ff622(c); return true;
    case 0x8ff62a: fn_008ff62a(c); return true;
    case 0x8ff631: fn_008ff631(c); return true;
    case 0x8ff648: fn_008ff648(c); return true;
    case 0x8ff660: fn_008ff660(c); return true;
    case 0x8ff668: fn_008ff668(c); return true;
    case 0x8ff673: fn_008ff673(c); return true;
    case 0x8ff67a: fn_008ff67a(c); return true;
    case 0x8ff691: fn_008ff691(c); return true;
    case 0x8ff6a9: fn_008ff6a9(c); return true;
    case 0x8ff6b1: fn_008ff6b1(c); return true;
    case 0x8ff6b9: fn_008ff6b9(c); return true;
    case 0x8ff6c1: fn_008ff6c1(c); return true;
    case 0x8ff6c8: fn_008ff6c8(c); return true;
    case 0x8ff6df: fn_008ff6df(c); return true;
    case 0x8ff6f7: fn_008ff6f7(c); return true;
    case 0x8ff6ff: fn_008ff6ff(c); return true;
    case 0x8ff707: fn_008ff707(c); return true;
    case 0x8ff70e: fn_008ff70e(c); return true;
    case 0x8ff725: fn_008ff725(c); return true;
    case 0x8ff73d: fn_008ff73d(c); return true;
    case 0x8ff745: fn_008ff745(c); return true;
    case 0x8ff74d: fn_008ff74d(c); return true;
    case 0x8ff759: fn_008ff759(c); return true;
    case 0x8ff765: fn_008ff765(c); return true;
    case 0x8ff76d: fn_008ff76d(c); return true;
    case 0x8ff774: fn_008ff774(c); return true;
    case 0x8ff78b: fn_008ff78b(c); return true;
    case 0x8ff7a3: fn_008ff7a3(c); return true;
    case 0x8ff7ab: fn_008ff7ab(c); return true;
    case 0x8ff7b3: fn_008ff7b3(c); return true;
    case 0x8ff7ba: fn_008ff7ba(c); return true;
    case 0x8ff7d1: fn_008ff7d1(c); return true;
    case 0x8ff7e9: fn_008ff7e9(c); return true;
    case 0x8ff7f1: fn_008ff7f1(c); return true;
    case 0x8ff7fc: fn_008ff7fc(c); return true;
    case 0x8ff803: fn_008ff803(c); return true;
    case 0x8ff81a: fn_008ff81a(c); return true;
    case 0x8ff832: fn_008ff832(c); return true;
    case 0x8ff83a: fn_008ff83a(c); return true;
    case 0x8ff845: fn_008ff845(c); return true;
    case 0x8ff84c: fn_008ff84c(c); return true;
    case 0x8ff863: fn_008ff863(c); return true;
    case 0x8ff87b: fn_008ff87b(c); return true;
    case 0x8ff883: fn_008ff883(c); return true;
    case 0x8ff88f: fn_008ff88f(c); return true;
    case 0x8ff89b: fn_008ff89b(c); return true;
    case 0x8ff8a7: fn_008ff8a7(c); return true;
    case 0x8ff8af: fn_008ff8af(c); return true;
    case 0x8ff8b7: fn_008ff8b7(c); return true;
    case 0x8ff8be: fn_008ff8be(c); return true;
    case 0x8ff8d5: fn_008ff8d5(c); return true;
    case 0x8ff8ed: fn_008ff8ed(c); return true;
    case 0x8ff8f5: fn_008ff8f5(c); return true;
    case 0x8ff8fd: fn_008ff8fd(c); return true;
    case 0x8ff904: fn_008ff904(c); return true;
    case 0x8ff91b: fn_008ff91b(c); return true;
    case 0x8ff933: fn_008ff933(c); return true;
    case 0x8ff93b: fn_008ff93b(c); return true;
    case 0x8ff943: fn_008ff943(c); return true;
    case 0x8ff94b: fn_008ff94b(c); return true;
    case 0x8ff952: fn_008ff952(c); return true;
    case 0x8ff969: fn_008ff969(c); return true;
    case 0x8ff981: fn_008ff981(c); return true;
    case 0x8ff989: fn_008ff989(c); return true;
    case 0x8ff991: fn_008ff991(c); return true;
    case 0x8ff998: fn_008ff998(c); return true;
    case 0x8ff9af: fn_008ff9af(c); return true;
    case 0x8ff9c7: fn_008ff9c7(c); return true;
    case 0x8ff9cf: fn_008ff9cf(c); return true;
    case 0x8ff9d7: fn_008ff9d7(c); return true;
    case 0x8ff9df: fn_008ff9df(c); return true;
    case 0x8ff9e6: fn_008ff9e6(c); return true;
    case 0x8ff9fd: fn_008ff9fd(c); return true;
    case 0x8ffa15: fn_008ffa15(c); return true;
    case 0x8ffa1d: fn_008ffa1d(c); return true;
    case 0x8ffa25: fn_008ffa25(c); return true;
    case 0x8ffa2c: fn_008ffa2c(c); return true;
    case 0x8ffa43: fn_008ffa43(c); return true;
    case 0x8ffa5b: fn_008ffa5b(c); return true;
    case 0x8ffa63: fn_008ffa63(c); return true;
    case 0x8ffa6b: fn_008ffa6b(c); return true;
    case 0x8ffa77: fn_008ffa77(c); return true;
    case 0x8ffa7f: fn_008ffa7f(c); return true;
    case 0x8ffa86: fn_008ffa86(c); return true;
    case 0x8ffa9d: fn_008ffa9d(c); return true;
    case 0x8ffab5: fn_008ffab5(c); return true;
    case 0x8ffaba: fn_008ffaba(c); return true;
    case 0x8ffac2: fn_008ffac2(c); return true;
    case 0x8ffac9: fn_008ffac9(c); return true;
    case 0x8ffadc: fn_008ffadc(c); return true;
    case 0x8ffaf4: fn_008ffaf4(c); return true;
    case 0x8ffaf9: fn_008ffaf9(c); return true;
    case 0x8ffb00: fn_008ffb00(c); return true;
    case 0x8ffb07: fn_008ffb07(c); return true;
    case 0x8ffb1a: fn_008ffb1a(c); return true;
    case 0x8ffb32: fn_008ffb32(c); return true;
    case 0x8ffb37: fn_008ffb37(c); return true;
    case 0x8ffb39: fn_008ffb39(c); return true;
    case 0x8ffb55: fn_008ffb55(c); return true;
    case 0x8ffb57: fn_008ffb57(c); return true;
    case 0x8ffb5e: fn_008ffb5e(c); return true;
    case 0x8ffb61: fn_008ffb61(c); return true;
    case 0x8ffb80: fn_008ffb80(c); return true;
    case 0x8ffbaa: fn_008ffbaa(c); return true;
    case 0x8ffbb2: fn_008ffbb2(c); return true;
    case 0x8ffbba: fn_008ffbba(c); return true;
    case 0x8ffbc1: fn_008ffbc1(c); return true;
    case 0x8ffbca: fn_008ffbca(c); return true;
    case 0x8ffbd2: fn_008ffbd2(c); return true;
    case 0x8ffbd7: fn_008ffbd7(c); return true;
    case 0x8ffbe2: fn_008ffbe2(c); return true;
    case 0x8ffbed: fn_008ffbed(c); return true;
    case 0x8ffbf9: fn_008ffbf9(c); return true;
    case 0x8ffbfc: fn_008ffbfc(c); return true;
    case 0x8ffc08: fn_008ffc08(c); return true;
    case 0x8ffc0d: fn_008ffc0d(c); return true;
    case 0x8ffc1e: fn_008ffc1e(c); return true;
    case 0x8ffc24: fn_008ffc24(c); return true;
    case 0x8ffc35: fn_008ffc35(c); return true;
    case 0x8ffc3c: fn_008ffc3c(c); return true;
    case 0x8ffc4f: fn_008ffc4f(c); return true;
    case 0x8ffc68: fn_008ffc68(c); return true;
    case 0x8ffc78: fn_008ffc78(c); return true;
    case 0x8ffc80: fn_008ffc80(c); return true;
    case 0x8ffc8b: fn_008ffc8b(c); return true;
    case 0x8ffc96: fn_008ffc96(c); return true;
    case 0x8ffca2: fn_008ffca2(c); return true;
    case 0x8ffcbe: fn_008ffcbe(c); return true;
    case 0x8ffcc3: fn_008ffcc3(c); return true;
    case 0x8ffccf: fn_008ffccf(c); return true;
    case 0x8ffcef: fn_008ffcef(c); return true;
    case 0x8ffcf4: fn_008ffcf4(c); return true;
    case 0x8ffcf6: fn_008ffcf6(c); return true;
    case 0x8ffcff: fn_008ffcff(c); return true;
    case 0x8ffd12: fn_008ffd12(c); return true;
    case 0x8ffd26: fn_008ffd26(c); return true;
    case 0x8ffd50: fn_008ffd50(c); return true;
    case 0x8ffd75: fn_008ffd75(c); return true;
    case 0x8ffd80: fn_008ffd80(c); return true;
    case 0x8ffd90: fn_008ffd90(c); return true;
    case 0x8ffd99: fn_008ffd99(c); return true;
    case 0x8ffda0: fn_008ffda0(c); return true;
    case 0x8ffdb3: fn_008ffdb3(c); return true;
    case 0x8ffdd0: fn_008ffdd0(c); return true;
    case 0x8ffdd7: fn_008ffdd7(c); return true;
    case 0x8ffdd9: fn_008ffdd9(c); return true;
    case 0x8ffdf2: fn_008ffdf2(c); return true;
    case 0x8ffe08: fn_008ffe08(c); return true;
    case 0x8ffe19: fn_008ffe19(c); return true;
    case 0x8ffe2b: fn_008ffe2b(c); return true;
    case 0x8ffe34: fn_008ffe34(c); return true;
    case 0x8ffe3b: fn_008ffe3b(c); return true;
    case 0x8ffe4e: fn_008ffe4e(c); return true;
    case 0x8ffe6b: fn_008ffe6b(c); return true;
    case 0x8ffe72: fn_008ffe72(c); return true;
    case 0x8ffe74: fn_008ffe74(c); return true;
    case 0x8ffe8d: fn_008ffe8d(c); return true;
    case 0x8ffea7: fn_008ffea7(c); return true;
    case 0x8ffeb5: fn_008ffeb5(c); return true;
    case 0x8ffebc: fn_008ffebc(c); return true;
    case 0x8ffece: fn_008ffece(c); return true;
    case 0x8ffed0: fn_008ffed0(c); return true;
    case 0x8ffef0: fn_008ffef0(c); return true;
    case 0x8fff27: fn_008fff27(c); return true;
    case 0x8fff37: fn_008fff37(c); return true;
    case 0x8fff3f: fn_008fff3f(c); return true;
    case 0x8fff4b: fn_008fff4b(c); return true;
    case 0x8fff4f: fn_008fff4f(c); return true;
    case 0x8fff53: fn_008fff53(c); return true;
    case 0x8fff5b: fn_008fff5b(c); return true;
    case 0x8fff78: fn_008fff78(c); return true;
    case 0x8fff88: fn_008fff88(c); return true;
    case 0x8fff90: fn_008fff90(c); return true;
    case 0x8fff94: fn_008fff94(c); return true;
    case 0x8fffa1: fn_008fffa1(c); return true;
    case 0x8fffa8: fn_008fffa8(c); return true;
    case 0x8fffb4: fn_008fffb4(c); return true;
    case 0x8fffbd: fn_008fffbd(c); return true;
    case 0x8fffc3: fn_008fffc3(c); return true;
    case 0x8fffc9: fn_008fffc9(c); return true;
    case 0x8fffd5: fn_008fffd5(c); return true;
    case 0x8ffff1: fn_008ffff1(c); return true;
    default: return false;
    }
}
