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
__attribute__((noinline)) void fn_0076ffd5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0076ffd5 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0076ffd8 CMP dword ptr [ESI + 0x8],EAX */
        uint32_t ad_ = (c->r[6] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x76ffdbu; recomp_jump(c, 0x76fff2u); return; }  /* 0076ffdb JNE 0x76fff2 */
    c->eip = 0x76ffdbu; recomp_jump(c, 0x76ffddu); return;
}
__attribute__((noinline)) void fn_0076ffdd(X86 *RECOMP_CTX c) {
    {   /* 0076ffdd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x76ffdfu; recomp_jump(c, 0x76ffe5u); return; }  /* 0076ffdf JBE 0x76ffe5 */
    c->eip = 0x76ffdfu; recomp_jump(c, 0x76ffe1u); return;
}
__attribute__((noinline)) void fn_0076ffe1(X86 *RECOMP_CTX c) {
    {   /* 0076ffe1 ADD EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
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
    c->eip = 0x76ffe3u; recomp_jump(c, 0x76ffeau); return;  /* 0076ffe3 JMP 0x76ffea */
}
__attribute__((noinline)) void fn_0076ffe5(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0076ffe5 MOV EAX,0x1 */
    c->eip = 0x76ffe5u; recomp_jump(c, 0x76ffeau); return;
}
__attribute__((noinline)) void fn_0076ffea(X86 *RECOMP_CTX c) {
    {   /* 0076ffea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0076ffeb MOV ECX,ESI */
    {   /* 0076ffed CALL 0x6c43a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76fff2u);
        recomp_call(c, 0x6c43a0u);
    }
    c->eip = 0x76ffedu; recomp_jump(c, 0x76fff2u); return;
}
__attribute__((noinline)) void fn_0076fff2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0076fff2 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32(c->r[6]);  /* 0076fff5 MOV ECX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0076fff7 MOV EDX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + c->r[0] * 4u), (uint32_t)(c->r[2]));  /* 0076fffb MOV dword ptr [ECX + EAX*0x4],EDX */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0076fffe MOV EDX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00770001 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00770005 INC EDX */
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 00770006 MOV dword ptr [ESI + 0x8],EDX */
    {   /* 00770009 CALL 0x70e430 */
        c->r[4] -= 4; wr32(c->r[4], 0x77000eu);
        recomp_call(c, 0x70e430u);
    }
    c->eip = 0x770009u; recomp_jump(c, 0x77000eu); return;
}
bool unit_0076ffd5(X86* c, uint32_t va) {
    switch (va) {
    case 0x76ffd5: fn_0076ffd5(c); return true;
    case 0x76ffdd: fn_0076ffdd(c); return true;
    case 0x76ffe1: fn_0076ffe1(c); return true;
    case 0x76ffe5: fn_0076ffe5(c); return true;
    case 0x76ffea: fn_0076ffea(c); return true;
    case 0x76fff2: fn_0076fff2(c); return true;
    default: return false;
    }
}
