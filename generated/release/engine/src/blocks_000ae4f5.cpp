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
__attribute__((noinline)) void fn_004ae4f5(X86 *RECOMP_CTX c) {
    {   /* 004ae4f5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ae4f6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr8((c->r[4] + 0xbu), (uint8_t)(0x0u));  /* 004ae4f7 MOV byte ptr [ESP + 0xb],0x0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xbu))) & 0xffu);  /* 004ae4fc MOV AL,byte ptr [ESP + 0xb] */
    {   /* 004ae500 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004ae501 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004ae502 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ae505 RET */
}
__attribute__((noinline)) void fn_004ae506(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ae506 MOV ECX,ESI */
    {   /* 004ae508 CALL 0x5d4ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae50du);
        recomp_call(c, 0x5d4ba0u);
    }
    c->eip = 0x4ae508u; recomp_jump(c, 0x4ae50du); return;
}
__attribute__((noinline)) void fn_004ae50d(X86 *RECOMP_CTX c) {
    {   /* 004ae50d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae50fu; recomp_jump(c, 0x4ae51cu); return; }  /* 004ae50f JE 0x4ae51c */
    c->eip = 0x4ae50fu; recomp_jump(c, 0x4ae511u); return;
}
__attribute__((noinline)) void fn_004ae511(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ae511 MOV ECX,ESI */
    {   /* 004ae513 CALL 0x5d4ad0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae518u);
        recomp_call(c, 0x5d4ad0u);
    }
    c->eip = 0x4ae513u; recomp_jump(c, 0x4ae518u); return;
}
__attribute__((noinline)) void fn_004ae518(X86 *RECOMP_CTX c) {
    {   /* 004ae518 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae51au; recomp_jump(c, 0x4ae4a4u); return; }  /* 004ae51a JNE 0x4ae4a4 */
    c->eip = 0x4ae51au; recomp_jump(c, 0x4ae51cu); return;
}
__attribute__((noinline)) void fn_004ae51c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004ae51c MOV ECX,dword ptr [0xad51d4] */
    {   /* 004ae522 CMP ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae524u; recomp_jump(c, 0x4ae576u); return; }  /* 004ae524 JNE 0x4ae576 */
    c->eip = 0x4ae524u; recomp_jump(c, 0x4ae526u); return;
}
bool unit_004ae4f5(X86* c, uint32_t va) {
    switch (va) {
    case 0x4ae4f5: fn_004ae4f5(c); return true;
    case 0x4ae506: fn_004ae506(c); return true;
    case 0x4ae50d: fn_004ae50d(c); return true;
    case 0x4ae511: fn_004ae511(c); return true;
    case 0x4ae518: fn_004ae518(c); return true;
    case 0x4ae51c: fn_004ae51c(c); return true;
    default: return false;
    }
}
