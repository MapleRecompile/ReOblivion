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
__attribute__((noinline)) void fn_0052597c(X86 *RECOMP_CTX c) {
    {   /* 0052597c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052597d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[3] + 0x8u);  /* 0052597e LEA EDI,dword ptr [EBX + 0x8] */
    c->r[1] = c->r[7];  /* 00525981 MOV ECX,EDI */
    {   /* 00525983 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x525988u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x525983u; recomp_jump(c, 0x525988u); return;
}
__attribute__((noinline)) void fn_00525988(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00525988 MOV ECX,EBX */
    {   /* 0052598a CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x52598fu);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x52598au; recomp_jump(c, 0x52598fu); return;
}
__attribute__((noinline)) void fn_0052598f(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[5] + 0x8u);  /* 0052598f LEA ESI,dword ptr [EBP + 0x8] */
    {   /* 00525992 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x525994u; recomp_jump(c, 0x5259abu); return; }  /* 00525994 JE 0x5259ab */
    c->eip = 0x525994u; recomp_jump(c, 0x525996u); return;
}
__attribute__((noinline)) void fn_00525996(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00525996 MOV EAX,dword ptr [ESI] */
    {   /* 00525998 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52599au; recomp_jump(c, 0x5259abu); return; }  /* 0052599a JE 0x5259ab */
    c->eip = 0x52599au; recomp_jump(c, 0x52599cu); return;
}
__attribute__((noinline)) void fn_0052599c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0052599c MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0052599f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005259a0 MOV ECX,EDI */
    {   /* 005259a2 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5259a7u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x5259a2u; recomp_jump(c, 0x5259a7u); return;
}
__attribute__((noinline)) void fn_005259a7(X86 *RECOMP_CTX c) {
    {   /* 005259a7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5259a9u; recomp_jump(c, 0x525996u); return; }  /* 005259a9 JNE 0x525996 */
    c->eip = 0x5259a9u; recomp_jump(c, 0x5259abu); return;
}
__attribute__((noinline)) void fn_005259ab(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[5];  /* 005259ab MOV ESI,EBP */
    c->r[1] = c->r[1];  /* 005259ad LEA ECX,dword ptr [ECX] */
    c->eip = 0x5259adu; recomp_jump(c, 0x5259b0u); return;
}
__attribute__((noinline)) void fn_005259b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005259b0 MOV EAX,dword ptr [ESI] */
    {   /* 005259b2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5259b4u; recomp_jump(c, 0x5259c5u); return; }  /* 005259b4 JE 0x5259c5 */
    c->eip = 0x5259b4u; recomp_jump(c, 0x5259b6u); return;
}
__attribute__((noinline)) void fn_005259b6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 005259b6 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 005259b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005259ba MOV ECX,EBX */
    {   /* 005259bc CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5259c1u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x5259bcu; recomp_jump(c, 0x5259c1u); return;
}
bool unit_0052597c(X86* c, uint32_t va) {
    switch (va) {
    case 0x52597c: fn_0052597c(c); return true;
    case 0x525988: fn_00525988(c); return true;
    case 0x52598f: fn_0052598f(c); return true;
    case 0x525996: fn_00525996(c); return true;
    case 0x52599c: fn_0052599c(c); return true;
    case 0x5259a7: fn_005259a7(c); return true;
    case 0x5259ab: fn_005259ab(c); return true;
    case 0x5259b0: fn_005259b0(c); return true;
    case 0x5259b6: fn_005259b6(c); return true;
    default: return false;
    }
}
