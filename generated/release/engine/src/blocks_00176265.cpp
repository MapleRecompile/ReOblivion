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
__attribute__((noinline)) void fn_00576265(X86 *RECOMP_CTX c) {
    {   /* 00576265 FMUL float ptr [0x9ecd28] */
        double v_ = (double)rdf32(0x9ecd28u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0057626b CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x576270u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x57626bu; recomp_jump(c, 0x576270u); return;
}
__attribute__((noinline)) void fn_00576270(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x58u)));  /* 00576270 FLD float ptr [ESP + 0x58] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00576274 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00576278 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00576279 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0057627d SUB ESP,0x18 */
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
    {   /* 00576280 FSTP double ptr [ESP + 0x10] */
        wrf64((c->r[4] + 0x10u), ST(c, 0));
        fdrop(c);
    }
    c->r[2] = (c->r[4] + 0x3cu);  /* 00576284 LEA EDX,dword ptr [ESP + 0x3c] */
    fpush(c, (double)rdf32((c->r[4] + 0x70u)));  /* 00576288 FLD float ptr [ESP + 0x70] */
    {   /* 0057628c FSTP double ptr [ESP + 0x8] */
        wrf64((c->r[4] + 0x8u), ST(c, 0));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x6cu)));  /* 00576290 FLD float ptr [ESP + 0x6c] */
    {   /* 00576294 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 00576297 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576298 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576299 PUSH 0xa257b8 */
        uint32_t v_ = 0xa257b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057629e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057629f CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5762a4u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x57629fu; recomp_jump(c, 0x5762a4u); return;
}
__attribute__((noinline)) void fn_005762a4(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x44u)));  /* 005762a4 FILD dword ptr [ESP + 0x44] */
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 005762a8 MOV EAX,dword ptr [ESP + 0x4c] */
    {   /* 005762ac ADD ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005762af PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005762b1 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005762b6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005762b8 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005762ba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005762bb FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005762be PUSH 0x44200000 */
        uint32_t v_ = 0x44200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005762c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5762c4u; recomp_jump(c, 0x576316u); return;  /* 005762c4 JMP 0x576316 */
}
__attribute__((noinline)) void fn_005762c6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005762c6 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 005762ca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005762cb CALL 0x4a6a40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5762d0u);
        recomp_call(c, 0x4a6a40u);
    }
    c->eip = 0x5762cbu; recomp_jump(c, 0x5762d0u); return;
}
__attribute__((noinline)) void fn_005762d0(X86 *RECOMP_CTX c) {
    {   /* 005762d0 ADD ESP,0x4 */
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
    {   /* 005762d3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0xa201e8u;  /* 005762d5 MOV EAX,0xa201e8 */
    if (!c->eflags_zf) { c->eip = 0x5762dau; recomp_jump(c, 0x5762e1u); return; }  /* 005762da JNE 0x5762e1 */
    c->eip = 0x5762dau; recomp_jump(c, 0x5762dcu); return;
}
__attribute__((noinline)) void fn_005762dc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa1d8b4u;  /* 005762dc MOV EAX,0xa1d8b4 */
    c->eip = 0x5762dcu; recomp_jump(c, 0x5762e1u); return;
}
__attribute__((noinline)) void fn_005762e1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 005762e1 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 005762e5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005762e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 005762e7 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 005762eb PUSH 0xa257a0 */
        uint32_t v_ = 0xa257a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005762f0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005762f1 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5762f6u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5762f1u; recomp_jump(c, 0x5762f6u); return;
}
__attribute__((noinline)) void fn_005762f6(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005762f6 FILD dword ptr [ESP + 0x24] */
    {   /* 005762fa ADD ESP,0x10 */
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
    {   /* 005762fd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005762ff PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576304 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576306 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576308 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00576309 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0057630d FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00576310 PUSH 0x44200000 */
        uint32_t v_ = 0x44200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576315 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x576315u; recomp_jump(c, 0x576316u); return;
}
__attribute__((noinline)) void fn_00576316(X86 *RECOMP_CTX c) {
    {   /* 00576316 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576318 CALL 0x565430 */
        c->r[4] -= 4; wr32(c->r[4], 0x57631du);
        recomp_call(c, 0x565430u);
    }
    c->eip = 0x576318u; recomp_jump(c, 0x57631du); return;
}
__attribute__((noinline)) void fn_0057631d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0057631d MOV ECX,EAX */
    {   /* 0057631f ADD ESP,0x4 */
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
    {   /* 00576322 CALL 0x565880 */
        c->r[4] -= 4; wr32(c->r[4], 0x576327u);
        recomp_call(c, 0x565880u);
    }
    c->eip = 0x576322u; recomp_jump(c, 0x576327u); return;
}
__attribute__((noinline)) void fn_00576327(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00576327 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32((c->r[6] + 0xbcu));  /* 0057632b MOV ECX,dword ptr [ESI + 0xbc] */
    c->r[2] = (c->r[4] + 0x3cu);  /* 00576331 LEA EDX,dword ptr [ESP + 0x3c] */
    {   /* 00576335 ADD EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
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
    {   /* 00576337 INC EAX */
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
    {   /* 00576338 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576339 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0057633a MOV dword ptr [ESP + 0x1c],EBX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0057633e MOV dword ptr [ESP + 0x34],EAX */
    {   /* 00576342 CALL 0x4d1480 */
        c->r[4] -= 4; wr32(c->r[4], 0x576347u);
        recomp_call(c, 0x4d1480u);
    }
    c->eip = 0x576342u; recomp_jump(c, 0x576347u); return;
}
__attribute__((noinline)) void fn_00576347(X86 *RECOMP_CTX c) {
    {   /* 00576347 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x576349u; recomp_jump(c, 0x5761b0u); return; }  /* 00576349 JNE 0x5761b0 */
    c->eip = 0x576349u; recomp_jump(c, 0x57634fu); return;
}
__attribute__((noinline)) void fn_0057634f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xbcu));  /* 0057634f MOV ECX,dword ptr [ESI + 0xbc] */
    {   /* 00576355 CALL 0x4cdf00 */
        c->r[4] -= 4; wr32(c->r[4], 0x57635au);
        recomp_call(c, 0x4cdf00u);
    }
    c->eip = 0x576355u; recomp_jump(c, 0x57635au); return;
}
__attribute__((noinline)) void fn_0057635a(X86 *RECOMP_CTX c) {
    {   /* 0057635a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57635cu; recomp_jump(c, 0x576450u); return; }  /* 0057635c JE 0x576450 */
    c->eip = 0x57635cu; recomp_jump(c, 0x576362u); return;
}
__attribute__((noinline)) void fn_00576362(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xbcu));  /* 00576362 MOV ECX,dword ptr [ESI + 0xbc] */
    {   /* 00576368 CALL 0x4cdf00 */
        c->r[4] -= 4; wr32(c->r[4], 0x57636du);
        recomp_call(c, 0x4cdf00u);
    }
    c->eip = 0x576368u; recomp_jump(c, 0x57636du); return;
}
__attribute__((noinline)) void fn_0057636d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0057636d MOV ECX,EAX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0057636f MOV dword ptr [ESP + 0x24],EAX */
    {   /* 00576373 CALL 0x427950 */
        c->r[4] -= 4; wr32(c->r[4], 0x576378u);
        recomp_call(c, 0x427950u);
    }
    c->eip = 0x576373u; recomp_jump(c, 0x576378u); return;
}
__attribute__((noinline)) void fn_00576378(X86 *RECOMP_CTX c) {
    {   /* 00576378 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0xa25798u));  /* 0057637a MOV dword ptr [ESP + 0xc],0xa25798 */
    if (!c->eflags_zf) { c->eip = 0x576382u; recomp_jump(c, 0x57638cu); return; }  /* 00576382 JNE 0x57638c */
    c->eip = 0x576382u; recomp_jump(c, 0x576384u); return;
}
__attribute__((noinline)) void fn_00576384(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0xa2578cu));  /* 00576384 MOV dword ptr [ESP + 0xc],0xa2578c */
    c->eip = 0x576384u; recomp_jump(c, 0x57638cu); return;
}
__attribute__((noinline)) void fn_0057638c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0057638c MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 00576390 CALL 0x428f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x576395u);
        recomp_call(c, 0x428f30u);
    }
    c->eip = 0x576390u; recomp_jump(c, 0x576395u); return;
}
__attribute__((noinline)) void fn_00576395(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] * 4u + 0xab0434u));  /* 00576395 MOV EAX,dword ptr [EAX*0x4 + 0xab0434] */
    {   /* 0057639c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57639eu; recomp_jump(c, 0x5763a4u); return; }  /* 0057639e JE 0x5763a4 */
    c->eip = 0x57639eu; recomp_jump(c, 0x5763a0u); return;
}
__attribute__((noinline)) void fn_005763a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 005763a0 MOV EAX,dword ptr [EAX] */
    c->eip = 0x5763a2u; recomp_jump(c, 0x5763a6u); return;  /* 005763a2 JMP 0x5763a6 */
}
__attribute__((noinline)) void fn_005763a4(X86 *RECOMP_CTX c) {
    {   /* 005763a4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5763a4u; recomp_jump(c, 0x5763a6u); return;
}
__attribute__((noinline)) void fn_005763a6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005763a6 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005763aa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005763ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 005763ac LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 005763b0 PUSH 0xa2577c */
        uint32_t v_ = 0xa2577cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005763b5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005763b6 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5763bbu);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5763b6u; recomp_jump(c, 0x5763bbu); return;
}
__attribute__((noinline)) void fn_005763bb(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005763bb FILD dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 005763bf MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 005763c3 ADD ESP,0x10 */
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
    {   /* 005763c6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005763c8 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005763cd PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005763cf PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005763d1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005763d2 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005763d5 PUSH 0x44200000 */
        uint32_t v_ = 0x44200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005763da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005763db PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005763dd CALL 0x565430 */
        c->r[4] -= 4; wr32(c->r[4], 0x5763e2u);
        recomp_call(c, 0x565430u);
    }
    c->eip = 0x5763ddu; recomp_jump(c, 0x5763e2u); return;
}
__attribute__((noinline)) void fn_005763e2(X86 *RECOMP_CTX c) {
    {   /* 005763e2 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 005763e5 MOV ECX,EAX */
    {   /* 005763e7 CALL 0x565880 */
        c->r[4] -= 4; wr32(c->r[4], 0x5763ecu);
        recomp_call(c, 0x565880u);
    }
    c->eip = 0x5763e7u; recomp_jump(c, 0x5763ecu); return;
}
__attribute__((noinline)) void fn_005763ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 005763ec MOV ECX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 005763f0 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 005763f3 ADD EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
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
    {   /* 005763f5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 005763f7 MOV dword ptr [ESP + 0x14],EBX */
    if (c->eflags_zf) { c->eip = 0x5763fbu; recomp_jump(c, 0x576450u); return; }  /* 005763fb JE 0x576450 */
    c->eip = 0x5763fbu; recomp_jump(c, 0x5763fdu); return;
}
__attribute__((noinline)) void fn_005763fd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x28u));  /* 005763fd MOV EAX,dword ptr [EAX + 0x28] */
    {   /* 00576400 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x576402u; recomp_jump(c, 0x576409u); return; }  /* 00576402 JNE 0x576409 */
    c->eip = 0x576402u; recomp_jump(c, 0x576404u); return;
}
__attribute__((noinline)) void fn_00576404(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 00576404 MOV EAX,0x9eb416 */
    c->eip = 0x576404u; recomp_jump(c, 0x576409u); return;
}
__attribute__((noinline)) void fn_00576409(X86 *RECOMP_CTX c) {
    {   /* 00576409 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0057640a LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0057640e PUSH 0xa25770 */
        uint32_t v_ = 0xa25770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576413 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576414 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x576419u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x576414u; recomp_jump(c, 0x576419u); return;
}
__attribute__((noinline)) void fn_00576419(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 00576419 FILD dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0057641d MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 00576421 ADD ESP,0xc */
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
    {   /* 00576424 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576426 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057642b PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057642d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057642f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576430 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00576433 PUSH 0x44200000 */
        uint32_t v_ = 0x44200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576438 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576439 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057643b CALL 0x565430 */
        c->r[4] -= 4; wr32(c->r[4], 0x576440u);
        recomp_call(c, 0x565430u);
    }
    c->eip = 0x57643bu; recomp_jump(c, 0x576440u); return;
}
__attribute__((noinline)) void fn_00576440(X86 *RECOMP_CTX c) {
    {   /* 00576440 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 00576443 MOV ECX,EAX */
    {   /* 00576445 CALL 0x565880 */
        c->r[4] -= 4; wr32(c->r[4], 0x57644au);
        recomp_call(c, 0x565880u);
    }
    c->eip = 0x576445u; recomp_jump(c, 0x57644au); return;
}
__attribute__((noinline)) void fn_0057644a(X86 *RECOMP_CTX c) {
    {   /* 0057644a ADD EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0057644c MOV dword ptr [ESP + 0x14],EBX */
    c->eip = 0x57644cu; recomp_jump(c, 0x576450u); return;
}
__attribute__((noinline)) void fn_00576450(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xbcu));  /* 00576450 MOV ECX,dword ptr [ESI + 0xbc] */
    {   /* 00576456 CALL 0x4cde00 */
        c->r[4] -= 4; wr32(c->r[4], 0x57645bu);
        recomp_call(c, 0x4cde00u);
    }
    c->eip = 0x576456u; recomp_jump(c, 0x57645bu); return;
}
__attribute__((noinline)) void fn_0057645b(X86 *RECOMP_CTX c) {
    {   /* 0057645b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57645du; recomp_jump(c, 0x576541u); return; }  /* 0057645d JE 0x576541 */
    c->eip = 0x57645du; recomp_jump(c, 0x576463u); return;
}
__attribute__((noinline)) void fn_00576463(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xbcu));  /* 00576463 MOV ECX,dword ptr [ESI + 0xbc] */
    {   /* 00576469 CALL 0x4cde00 */
        c->r[4] -= 4; wr32(c->r[4], 0x57646eu);
        recomp_call(c, 0x4cde00u);
    }
    c->eip = 0x576469u; recomp_jump(c, 0x57646eu); return;
}
__attribute__((noinline)) void fn_0057646e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0057646e MOV ECX,EAX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 00576470 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 00576474 CALL 0x429d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x576479u);
        recomp_call(c, 0x429d60u);
    }
    c->eip = 0x576474u; recomp_jump(c, 0x576479u); return;
}
__attribute__((noinline)) void fn_00576479(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00576479 MOV ECX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0057647d MOV dword ptr [ESP + 0xc],EAX */
    {   /* 00576481 CALL 0x6756b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x576486u);
        recomp_call(c, 0x6756b0u);
    }
    c->eip = 0x576481u; recomp_jump(c, 0x576486u); return;
}
__attribute__((noinline)) void fn_00576486(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00576486 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = 0xa25768u;  /* 0057648a MOV EAX,0xa25768 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0057648f MOV dword ptr [ESP + 0x2c],EAX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 00576493 MOV dword ptr [ESP + 0x24],EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00576497 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0057649b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57649du; recomp_jump(c, 0x5764b3u); return; }  /* 0057649d JE 0x5764b3 */
    c->eip = 0x57649du; recomp_jump(c, 0x57649fu); return;
}
__attribute__((noinline)) void fn_0057649f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0057649f MOV ECX,EAX */
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 005764a1 MOV EAX,dword ptr [ECX + 0x1c] */
    {   /* 005764a4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5764a6u; recomp_jump(c, 0x5764adu); return; }  /* 005764a6 JNE 0x5764ad */
    c->eip = 0x5764a6u; recomp_jump(c, 0x5764a8u); return;
}
__attribute__((noinline)) void fn_005764a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005764a8 MOV EAX,0x9eb416 */
    c->eip = 0x5764a8u; recomp_jump(c, 0x5764adu); return;
}
__attribute__((noinline)) void fn_005764ad(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 005764ad MOV dword ptr [ESP + 0x2c],EAX */
    c->eip = 0x5764b1u; recomp_jump(c, 0x5764d1u); return;  /* 005764b1 JMP 0x5764d1 */
}
__attribute__((noinline)) void fn_005764b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005764b3 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 005764b7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5764b9u; recomp_jump(c, 0x5764f1u); return; }  /* 005764b9 JE 0x5764f1 */
    c->eip = 0x5764b9u; recomp_jump(c, 0x5764bbu); return;
}
__attribute__((noinline)) void fn_005764bb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005764bb MOV ECX,EAX */
    {   /* 005764bd ADD ECX,0x44 */
        uint32_t a_ = c->r[1], b_ = 0x44u;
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
    {   /* 005764c0 CALL 0x41e7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5764c5u);
        recomp_call(c, 0x41e7c0u);
    }
    c->eip = 0x5764c0u; recomp_jump(c, 0x5764c5u); return;
}
__attribute__((noinline)) void fn_005764c5(X86 *RECOMP_CTX c) {
    {   /* 005764c5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5764c7u; recomp_jump(c, 0x5764d1u); return; }  /* 005764c7 JE 0x5764d1 */
    c->eip = 0x5764c7u; recomp_jump(c, 0x5764c9u); return;
}
__attribute__((noinline)) void fn_005764c9(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x2cu), (uint32_t)(0xa2575cu));  /* 005764c9 MOV dword ptr [ESP + 0x2c],0xa2575c */
    c->eip = 0x5764c9u; recomp_jump(c, 0x5764d1u); return;
}
__attribute__((noinline)) void fn_005764d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005764d1 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 005764d5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5764d7u; recomp_jump(c, 0x5764f1u); return; }  /* 005764d7 JE 0x5764f1 */
    c->eip = 0x5764d7u; recomp_jump(c, 0x5764d9u); return;
}
__attribute__((noinline)) void fn_005764d9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005764d9 MOV ECX,EAX */
    {   /* 005764db CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5764e0u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5764dbu; recomp_jump(c, 0x5764e0u); return;
}
__attribute__((noinline)) void fn_005764e0(X86 *RECOMP_CTX c) {
    {   /* 005764e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5764e2u; recomp_jump(c, 0x5764f1u); return; }  /* 005764e2 JE 0x5764f1 */
    c->eip = 0x5764e2u; recomp_jump(c, 0x5764e4u); return;
}
__attribute__((noinline)) void fn_005764e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005764e4 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 005764e8 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5764edu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5764e8u; recomp_jump(c, 0x5764edu); return;
}
__attribute__((noinline)) void fn_005764ed(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005764ed MOV dword ptr [ESP + 0x24],EAX */
    c->eip = 0x5764edu; recomp_jump(c, 0x5764f1u); return;
}
__attribute__((noinline)) void fn_005764f1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 005764f1 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 005764f5 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 005764f9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005764fa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 005764fb LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 005764ff PUSH 0xa2573c */
        uint32_t v_ = 0xa2573cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576504 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576505 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57650au);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x576505u; recomp_jump(c, 0x57650au); return;
}
__attribute__((noinline)) void fn_0057650a(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 0057650a FILD dword ptr [ESP + 0x24] */
    {   /* 0057650e ADD ESP,0x10 */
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
    {   /* 00576511 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576513 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576518 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057651a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057651c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0057651d MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00576521 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00576524 PUSH 0x44200000 */
        uint32_t v_ = 0x44200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576529 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057652a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057652c CALL 0x565430 */
        c->r[4] -= 4; wr32(c->r[4], 0x576531u);
        recomp_call(c, 0x565430u);
    }
    c->eip = 0x57652cu; recomp_jump(c, 0x576531u); return;
}
__attribute__((noinline)) void fn_00576531(X86 *RECOMP_CTX c) {
    {   /* 00576531 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 00576534 MOV ECX,EAX */
    {   /* 00576536 CALL 0x565880 */
        c->r[4] -= 4; wr32(c->r[4], 0x57653bu);
        recomp_call(c, 0x565880u);
    }
    c->eip = 0x576536u; recomp_jump(c, 0x57653bu); return;
}
__attribute__((noinline)) void fn_0057653b(X86 *RECOMP_CTX c) {
    {   /* 0057653b ADD EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0057653d MOV dword ptr [ESP + 0x14],EBX */
    c->eip = 0x57653du; recomp_jump(c, 0x576541u); return;
}
__attribute__((noinline)) void fn_00576541(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xbcu));  /* 00576541 MOV ECX,dword ptr [ESI + 0xbc] */
    {   /* 00576547 CALL 0x4ce640 */
        c->r[4] -= 4; wr32(c->r[4], 0x57654cu);
        recomp_call(c, 0x4ce640u);
    }
    c->eip = 0x576547u; recomp_jump(c, 0x57654cu); return;
}
__attribute__((noinline)) void fn_0057654c(X86 *RECOMP_CTX c) {
    {   /* 0057654c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57654eu; recomp_jump(c, 0x5766c5u); return; }  /* 0057654e JE 0x5766c5 */
    c->eip = 0x57654eu; recomp_jump(c, 0x576554u); return;
}
__attribute__((noinline)) void fn_00576554(X86 *RECOMP_CTX c) {
    {   /* 00576554 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(0xa2572cu);  /* 00576556 MOV EDX,dword ptr [0xa2572c] */
    c->r[1] = rd32(0xa25730u);  /* 0057655c MOV ECX,dword ptr [0xa25730] */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[2]));  /* 00576562 MOV dword ptr [ESP + 0xa0],EDX */
    c->r[2] = rd32(0xa25734u);  /* 00576569 MOV EDX,dword ptr [0xa25734] */
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[1]));  /* 0057656f MOV dword ptr [ESP + 0xa4],ECX */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16(0xa25738u)) & 0xffffu);  /* 00576576 MOV CX,word ptr [0xa25738] */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[2]));  /* 0057657d MOV dword ptr [ESP + 0xa8],EDX */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(0xa2573au)) & 0xffu);  /* 00576584 MOV DL,byte ptr [0xa2573a] */
    wr16((c->r[4] + 0xacu), (uint16_t)((uint16_t)c->r[1]));  /* 0057658a MOV word ptr [ESP + 0xac],CX */
    wr8((c->r[4] + 0xaeu), (uint8_t)((uint8_t)c->r[2]));  /* 00576592 MOV byte ptr [ESP + 0xae],DL */
    if (c->eflags_zf) { c->eip = 0x576599u; recomp_jump(c, 0x5765c9u); return; }  /* 00576599 JE 0x5765c9 */
    c->eip = 0x576599u; recomp_jump(c, 0x57659bu); return;
}
__attribute__((noinline)) void fn_0057659b(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + 0xa0u);  /* 0057659b LEA EDI,dword ptr [ESP + 0xa0] */
    {   /* 005765a2 DEC EDI */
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
    c->eip = 0x5765a2u; recomp_jump(c, 0x5765a3u); return;
}
__attribute__((noinline)) void fn_005765a3(X86 *RECOMP_CTX c) {
L_005765a3: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x1u))) & 0xffu);  /* 005765a3 MOV CL,byte ptr [EDI + 0x1] */
    {   /* 005765a6 INC EDI */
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
    {   /* 005765a7 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x005765a3u); }  /* 005765a9 JNE 0x5765a3 */
    c->eip = 0x5765a9u; recomp_jump(c, 0x5765abu); return;
}
__attribute__((noinline)) void fn_005765ab(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xa25720u);  /* 005765ab MOV ECX,dword ptr [0xa25720] */
    c->r[2] = rd32(0xa25724u);  /* 005765b1 MOV EDX,dword ptr [0xa25724] */
    wr32(c->r[7], (uint32_t)(c->r[1]));  /* 005765b7 MOV dword ptr [EDI],ECX */
    c->r[1] = rd32(0xa25728u);  /* 005765b9 MOV ECX,dword ptr [0xa25728] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[2]));  /* 005765bf MOV dword ptr [EDI + 0x4],EDX */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[1]));  /* 005765c2 MOV dword ptr [EDI + 0x8],ECX */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 005765c5 MOV EDI,dword ptr [ESP + 0x10] */
    c->eip = 0x5765c5u; recomp_jump(c, 0x5765c9u); return;
}
__attribute__((noinline)) void fn_005765c9(X86 *RECOMP_CTX c) {
    {   /* 005765c9 TEST AL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5765cbu; recomp_jump(c, 0x576606u); return; }  /* 005765cb JE 0x576606 */
    c->eip = 0x5765cbu; recomp_jump(c, 0x5765cdu); return;
}
__attribute__((noinline)) void fn_005765cd(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + 0xa0u);  /* 005765cd LEA EDI,dword ptr [ESP + 0xa0] */
    {   /* 005765d4 DEC EDI */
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
    c->eip = 0x5765d4u; recomp_jump(c, 0x5765d5u); return;
}
__attribute__((noinline)) void fn_005765d5(X86 *RECOMP_CTX c) {
L_005765d5: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x1u))) & 0xffu);  /* 005765d5 MOV CL,byte ptr [EDI + 0x1] */
    {   /* 005765d8 INC EDI */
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
    {   /* 005765d9 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x005765d5u); }  /* 005765db JNE 0x5765d5 */
    c->eip = 0x5765dbu; recomp_jump(c, 0x5765ddu); return;
}
__attribute__((noinline)) void fn_005765dd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xa25714u);  /* 005765dd MOV EDX,dword ptr [0xa25714] */
    c->r[1] = rd32(0xa25718u);  /* 005765e3 MOV ECX,dword ptr [0xa25718] */
    wr32(c->r[7], (uint32_t)(c->r[2]));  /* 005765e9 MOV dword ptr [EDI],EDX */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16(0xa2571cu)) & 0xffffu);  /* 005765eb MOV DX,word ptr [0xa2571c] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[1]));  /* 005765f2 MOV dword ptr [EDI + 0x4],ECX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xa2571eu)) & 0xffu);  /* 005765f5 MOV CL,byte ptr [0xa2571e] */
    wr16((c->r[7] + 0x8u), (uint16_t)((uint16_t)c->r[2]));  /* 005765fb MOV word ptr [EDI + 0x8],DX */
    wr8((c->r[7] + 0xau), (uint8_t)((uint8_t)c->r[1]));  /* 005765ff MOV byte ptr [EDI + 0xa],CL */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00576602 MOV EDI,dword ptr [ESP + 0x10] */
    c->eip = 0x576602u; recomp_jump(c, 0x576606u); return;
}
__attribute__((noinline)) void fn_00576606(X86 *RECOMP_CTX c) {
    {   /* 00576606 TEST AL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x576608u; recomp_jump(c, 0x576638u); return; }  /* 00576608 JE 0x576638 */
    c->eip = 0x576608u; recomp_jump(c, 0x57660au); return;
}
__attribute__((noinline)) void fn_0057660a(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + 0xa0u);  /* 0057660a LEA EDI,dword ptr [ESP + 0xa0] */
    {   /* 00576611 DEC EDI */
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
    c->eip = 0x576611u; recomp_jump(c, 0x576612u); return;
}
__attribute__((noinline)) void fn_00576612(X86 *RECOMP_CTX c) {
L_00576612: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x1u))) & 0xffu);  /* 00576612 MOV CL,byte ptr [EDI + 0x1] */
    {   /* 00576615 INC EDI */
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
    {   /* 00576616 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x00576612u); }  /* 00576618 JNE 0x576612 */
    c->eip = 0x576618u; recomp_jump(c, 0x57661au); return;
}
__attribute__((noinline)) void fn_0057661a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xa25708u);  /* 0057661a MOV EDX,dword ptr [0xa25708] */
    c->r[1] = rd32(0xa2570cu);  /* 00576620 MOV ECX,dword ptr [0xa2570c] */
    wr32(c->r[7], (uint32_t)(c->r[2]));  /* 00576626 MOV dword ptr [EDI],EDX */
    c->r[2] = rd32(0xa25710u);  /* 00576628 MOV EDX,dword ptr [0xa25710] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[1]));  /* 0057662e MOV dword ptr [EDI + 0x4],ECX */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[2]));  /* 00576631 MOV dword ptr [EDI + 0x8],EDX */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00576634 MOV EDI,dword ptr [ESP + 0x10] */
    c->eip = 0x576634u; recomp_jump(c, 0x576638u); return;
}
__attribute__((noinline)) void fn_00576638(X86 *RECOMP_CTX c) {
    {   /* 00576638 TEST AL,0x8 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x57663au; recomp_jump(c, 0x57667cu); return; }  /* 0057663a JE 0x57667c */
    c->eip = 0x57663au; recomp_jump(c, 0x57663cu); return;
}
__attribute__((noinline)) void fn_0057663c(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + 0xa0u);  /* 0057663c LEA EDI,dword ptr [ESP + 0xa0] */
    {   /* 00576643 DEC EDI */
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
    c->eip = 0x576643u; recomp_jump(c, 0x576644u); return;
}
__attribute__((noinline)) void fn_00576644(X86 *RECOMP_CTX c) {
L_00576644: ;
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x1u))) & 0xffu);  /* 00576644 MOV AL,byte ptr [EDI + 0x1] */
    {   /* 00576647 INC EDI */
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
    {   /* 00576648 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x00576644u); }  /* 0057664a JNE 0x576644 */
    c->eip = 0x57664au; recomp_jump(c, 0x57664cu); return;
}
__attribute__((noinline)) void fn_0057664c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xa256f4u);  /* 0057664c MOV EAX,dword ptr [0xa256f4] */
    c->r[1] = rd32(0xa256f8u);  /* 00576651 MOV ECX,dword ptr [0xa256f8] */
    c->r[2] = rd32(0xa256fcu);  /* 00576657 MOV EDX,dword ptr [0xa256fc] */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0057665d MOV dword ptr [EDI],EAX */
    c->r[0] = rd32(0xa25700u);  /* 0057665f MOV EAX,dword ptr [0xa25700] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[1]));  /* 00576664 MOV dword ptr [EDI + 0x4],ECX */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16(0xa25704u)) & 0xffffu);  /* 00576667 MOV CX,word ptr [0xa25704] */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[2]));  /* 0057666e MOV dword ptr [EDI + 0x8],EDX */
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[0]));  /* 00576671 MOV dword ptr [EDI + 0xc],EAX */
    wr16((c->r[7] + 0x10u), (uint16_t)((uint16_t)c->r[1]));  /* 00576674 MOV word ptr [EDI + 0x10],CX */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00576678 MOV EDI,dword ptr [ESP + 0x10] */
    c->eip = 0x576678u; recomp_jump(c, 0x57667cu); return;
}
__attribute__((noinline)) void fn_0057667c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xa0u);  /* 0057667c LEA EDX,dword ptr [ESP + 0xa0] */
    {   /* 00576683 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 00576684 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 00576688 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576689 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57668eu);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x576689u; recomp_jump(c, 0x57668eu); return;
}
__attribute__((noinline)) void fn_0057668e(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0057668e FILD dword ptr [ESP + 0x1c] */
    {   /* 00576692 ADD ESP,0x8 */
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
    {   /* 00576695 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576697 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057669c PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057669e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005766a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 005766a1 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 005766a5 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005766a8 PUSH 0x44200000 */
        uint32_t v_ = 0x44200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005766ad PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005766ae PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005766b0 CALL 0x565430 */
        c->r[4] -= 4; wr32(c->r[4], 0x5766b5u);
        recomp_call(c, 0x565430u);
    }
    c->eip = 0x5766b0u; recomp_jump(c, 0x5766b5u); return;
}
__attribute__((noinline)) void fn_005766b5(X86 *RECOMP_CTX c) {
    {   /* 005766b5 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 005766b8 MOV ECX,EAX */
    {   /* 005766ba CALL 0x565880 */
        c->r[4] -= 4; wr32(c->r[4], 0x5766bfu);
        recomp_call(c, 0x565880u);
    }
    c->eip = 0x5766bau; recomp_jump(c, 0x5766bfu); return;
}
__attribute__((noinline)) void fn_005766bf(X86 *RECOMP_CTX c) {
    {   /* 005766bf ADD EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 005766c1 MOV dword ptr [ESP + 0x14],EBX */
    c->eip = 0x5766c1u; recomp_jump(c, 0x5766c5u); return;
}
__attribute__((noinline)) void fn_005766c5(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x2bu), (uint8_t)(0x0u));  /* 005766c5 MOV byte ptr [ESP + 0x2b],0x0 */
    c->eip = 0x5766c5u; recomp_jump(c, 0x5766cau); return;
}
__attribute__((noinline)) void fn_005766ca(X86 *RECOMP_CTX c) {
    {   /* 005766ca CMP EBX,dword ptr [0xae1600] */
        uint32_t a_ = c->r[3], b_ = rd32(0xae1600u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 005766d0 MOV dword ptr [ESP + 0xc],EBX */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5766d4u; recomp_jump(c, 0x57671du); return; }  /* 005766d4 JGE 0x57671d */
    c->eip = 0x5766d4u; recomp_jump(c, 0x5766d6u); return;
}
__attribute__((noinline)) void fn_005766d6(X86 *RECOMP_CTX c) {
    c->eip = 0x5766d6u; recomp_jump(c, 0x5766e0u); return;  /* 005766d6 JMP 0x5766e0 */
}
__attribute__((noinline)) void fn_005766e0(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005766e0 FILD dword ptr [ESP + 0x14] */
    {   /* 005766e4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005766e6 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005766eb PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005766ed PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005766ef PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005766f0 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005766f3 PUSH 0x44200000 */
        uint32_t v_ = 0x44200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005766f8 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005766fd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005766ff CALL 0x565430 */
        c->r[4] -= 4; wr32(c->r[4], 0x576704u);
        recomp_call(c, 0x565430u);
    }
    c->eip = 0x5766ffu; recomp_jump(c, 0x576704u); return;
}
__attribute__((noinline)) void fn_00576704(X86 *RECOMP_CTX c) {
    {   /* 00576704 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 00576707 MOV ECX,EAX */
    {   /* 00576709 CALL 0x565880 */
        c->r[4] -= 4; wr32(c->r[4], 0x57670eu);
        recomp_call(c, 0x565880u);
    }
    c->eip = 0x576709u; recomp_jump(c, 0x57670eu); return;
}
__attribute__((noinline)) void fn_0057670e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae1600u);  /* 0057670e MOV EAX,dword ptr [0xae1600] */
    {   /* 00576713 ADD EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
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
    {   /* 00576715 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 00576717 MOV dword ptr [ESP + 0x14],EBX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x57671bu; recomp_jump(c, 0x5766e0u); return; }  /* 0057671b JL 0x5766e0 */
    c->eip = 0x57671bu; recomp_jump(c, 0x57671du); return;
}
__attribute__((noinline)) void fn_0057671d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x2bu))) & 0xffu);  /* 0057671d MOV AL,byte ptr [ESP + 0x2b] */
    {   /* 00576721 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 00576723 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xae1600u, (uint32_t)(c->r[2]));  /* 00576727 MOV dword ptr [0xae1600],EDX */
    if (c->eflags_zf) { c->eip = 0x57672du; recomp_jump(c, 0x576773u); return; }  /* 0057672d JE 0x576773 */
    c->eip = 0x57672du; recomp_jump(c, 0x57672fu); return;
}
__attribute__((noinline)) void fn_0057672f(X86 *RECOMP_CTX c) {
    {   /* 0057672f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576731 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xbcu), (uint32_t)(0x0u));  /* 00576736 MOV dword ptr [ESI + 0xbc],0x0 */
    c->r[0] = rd32(0xad5244u);  /* 00576740 MOV EAX,dword ptr [0xad5244] */
    {   /* 00576745 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576747 ADD EAX,0x14 */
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
    {   /* 0057674a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0057674c MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 00576750 FILD dword ptr [ESP + 0x1c] */
    {   /* 00576754 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576755 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00576758 PUSH 0x44200000 */
        uint32_t v_ = 0x44200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057675d PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576762 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576764 CALL 0x565430 */
        c->r[4] -= 4; wr32(c->r[4], 0x576769u);
        recomp_call(c, 0x565430u);
    }
    c->eip = 0x576764u; recomp_jump(c, 0x576769u); return;
}
__attribute__((noinline)) void fn_00576769(X86 *RECOMP_CTX c) {
    {   /* 00576769 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0057676c MOV ECX,EAX */
    {   /* 0057676e CALL 0x565880 */
        c->r[4] -= 4; wr32(c->r[4], 0x576773u);
        recomp_call(c, 0x565880u);
    }
    c->eip = 0x57676eu; recomp_jump(c, 0x576773u); return;
}
__attribute__((noinline)) void fn_00576773(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x58u);  /* 00576773 LEA ECX,dword ptr [ESP + 0x58] */
    wr8((c->r[4] + 0x1b4u), (uint8_t)(0x0u));  /* 00576777 MOV byte ptr [ESP + 0x1b4],0x0 */
    {   /* 0057677f CALL 0x6a2160 */
        c->r[4] -= 4; wr32(c->r[4], 0x576784u);
        recomp_call(c, 0x6a2160u);
    }
    c->eip = 0x57677fu; recomp_jump(c, 0x576784u); return;
}
__attribute__((noinline)) void fn_00576784(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 00576784 MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 00576788 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0057678a CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x57678cu; recomp_jump(c, 0x5767ecu); return; }  /* 0057678c JE 0x5767ec */
    c->eip = 0x57678cu; recomp_jump(c, 0x57678eu); return;
}
__attribute__((noinline)) void fn_0057678e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x9cu));  /* 0057678e MOV EAX,dword ptr [ESI + 0x9c] */
    {   /* 00576794 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x576796u; recomp_jump(c, 0x5767bau); return; }  /* 00576796 JE 0x5767ba */
    c->eip = 0x576796u; recomp_jump(c, 0x576798u); return;
}
__attribute__((noinline)) void fn_00576798(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x98u));  /* 00576798 MOV ECX,dword ptr [ESI + 0x98] */
    c->r[7] = rd32(c->r[0]);  /* 0057679e MOV EDI,dword ptr [EAX] */
    {   /* 005767a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005767a1 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005767a6 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5767abu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5767a6u; recomp_jump(c, 0x5767abu); return;
}
__attribute__((noinline)) void fn_005767ab(X86 *RECOMP_CTX c) {
    {   /* 005767ab CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5767b0u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5767abu; recomp_jump(c, 0x5767b0u); return;
}
__attribute__((noinline)) void fn_005767b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x9cu));  /* 005767b0 MOV ECX,dword ptr [ESI + 0x9c] */
    {   /* 005767b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005767b7 CALL dword ptr [EDI + 0x20] */
        uint32_t t_ = rd32((c->r[7] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x5767bau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5767b7u; recomp_jump(c, 0x5767bau); return;
}
__attribute__((noinline)) void fn_005767ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xa4u));  /* 005767ba MOV EAX,dword ptr [ESI + 0xa4] */
    {   /* 005767c0 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5767c2u; recomp_jump(c, 0x57682au); return; }  /* 005767c2 JE 0x57682a */
    c->eip = 0x5767c2u; recomp_jump(c, 0x5767c4u); return;
}
__attribute__((noinline)) void fn_005767c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x98u));  /* 005767c4 MOV ECX,dword ptr [ESI + 0x98] */
    {   /* 005767ca CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5767ccu; recomp_jump(c, 0x57682au); return; }  /* 005767cc JE 0x57682a */
    c->eip = 0x5767ccu; recomp_jump(c, 0x5767ceu); return;
}
__attribute__((noinline)) void fn_005767ce(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 005767ce MOV EDI,dword ptr [EAX] */
    {   /* 005767d0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005767d1 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005767d6 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5767dbu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5767d6u; recomp_jump(c, 0x5767dbu); return;
}
__attribute__((noinline)) void fn_005767db(X86 *RECOMP_CTX c) {
    {   /* 005767db CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5767e0u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5767dbu; recomp_jump(c, 0x5767e0u); return;
}
__attribute__((noinline)) void fn_005767e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa4u));  /* 005767e0 MOV ECX,dword ptr [ESI + 0xa4] */
    {   /* 005767e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005767e7 CALL dword ptr [EDI + 0x24] */
        uint32_t t_ = rd32((c->r[7] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x5767eau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5767e7u; recomp_jump(c, 0x5767eau); return;
}
__attribute__((noinline)) void fn_005767ea(X86 *RECOMP_CTX c) {
    c->eip = 0x5767eau; recomp_jump(c, 0x57682au); return;  /* 005767ea JMP 0x57682a */
}
__attribute__((noinline)) void fn_005767ec(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 005767ec FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[6] + 0x38u)));  /* 005767f2 FLD float ptr [ESI + 0x38] */
    {   /* 005767f5 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005767f7 FNSTSW AX */
    {   /* 005767f9 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5767fcu; recomp_jump(c, 0x57682au); return; }  /* 005767fc JNP 0x57682a */
    c->eip = 0x5767fcu; recomp_jump(c, 0x5767feu); return;
}
__attribute__((noinline)) void fn_005767fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x9cu));  /* 005767fe MOV EAX,dword ptr [ESI + 0x9c] */
    {   /* 00576804 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x576806u; recomp_jump(c, 0x57682au); return; }  /* 00576806 JE 0x57682a */
    c->eip = 0x576806u; recomp_jump(c, 0x576808u); return;
}
__attribute__((noinline)) void fn_00576808(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x98u));  /* 00576808 MOV ECX,dword ptr [ESI + 0x98] */
    c->r[7] = rd32(c->r[0]);  /* 0057680e MOV EDI,dword ptr [EAX] */
    {   /* 00576810 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576811 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576816 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x57681bu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x576816u; recomp_jump(c, 0x57681bu); return;
}
__attribute__((noinline)) void fn_0057681b(X86 *RECOMP_CTX c) {
    {   /* 0057681b CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x576820u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x57681bu; recomp_jump(c, 0x576820u); return;
}
__attribute__((noinline)) void fn_00576820(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x9cu));  /* 00576820 MOV ECX,dword ptr [ESI + 0x9c] */
    {   /* 00576826 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576827 CALL dword ptr [EDI + 0x28] */
        uint32_t t_ = rd32((c->r[7] + 0x28u));
        c->r[4] -= 4; wr32(c->r[4], 0x57682au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x576827u; recomp_jump(c, 0x57682au); return;
}
__attribute__((noinline)) void fn_0057682a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51a8u);  /* 0057682a MOV ECX,dword ptr [0xad51a8] */
    c->r[2] = (c->r[4] + 0x10u);  /* 00576830 LEA EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 00576834 MOV dword ptr [ESP + 0x10],EBX */
    c->r[1] = rd32((c->r[1] + 0x1cu));  /* 00576838 MOV ECX,dword ptr [ECX + 0x1c] */
    {   /* 0057683b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0057683c CALL 0x403010 */
        c->r[4] -= 4; wr32(c->r[4], 0x576841u);
        recomp_call(c, 0x403010u);
    }
    c->eip = 0x57683cu; recomp_jump(c, 0x576841u); return;
}
__attribute__((noinline)) void fn_00576841(X86 *RECOMP_CTX c) {
    {   /* 00576841 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x576844u; recomp_jump(c, 0x57688cu); return; }  /* 00576844 JNE 0x57688c */
    c->eip = 0x576844u; recomp_jump(c, 0x576846u); return;
}
__attribute__((noinline)) void fn_00576846(X86 *RECOMP_CTX c) {
    c->eip = 0x576846u; recomp_jump(c, 0x576850u); return;  /* 00576846 JMP 0x576850 */
}
__attribute__((noinline)) void fn_00576850(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7ee8u);  /* 00576850 MOV ECX,dword ptr [0xad7ee8] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00576856 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0057685a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x120u), (uint32_t)(c->r[1]));  /* 0057685b MOV dword ptr [ESI + 0x120],ECX */
    {   /* 00576861 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00576862 MOV ECX,ESI */
    wr32((c->r[6] + 0x124u), (uint32_t)(c->r[3]));  /* 00576864 MOV dword ptr [ESI + 0x124],EBX */
    wr32((c->r[6] + 0x11cu), (uint32_t)(c->r[3]));  /* 0057686a MOV dword ptr [ESI + 0x11c],EBX */
    {   /* 00576870 CALL 0x572050 */
        c->r[4] -= 4; wr32(c->r[4], 0x576875u);
        recomp_call(c, 0x572050u);
    }
    c->eip = 0x576870u; recomp_jump(c, 0x576875u); return;
}
__attribute__((noinline)) void fn_00576875(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 00576875 MOV EAX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0057687a MOV ECX,dword ptr [EAX + 0x1c] */
    c->r[2] = (c->r[4] + 0x10u);  /* 0057687d LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00576881 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576882 CALL 0x403010 */
        c->r[4] -= 4; wr32(c->r[4], 0x576887u);
        recomp_call(c, 0x403010u);
    }
    c->eip = 0x576882u; recomp_jump(c, 0x576887u); return;
}
__attribute__((noinline)) void fn_00576887(X86 *RECOMP_CTX c) {
    {   /* 00576887 CMP EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x57688au; recomp_jump(c, 0x576850u); return; }  /* 0057688a JE 0x576850 */
    c->eip = 0x57688au; recomp_jump(c, 0x57688cu); return;
}
__attribute__((noinline)) void fn_0057688c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0057688c MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00576890 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576891 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00576892 MOV ECX,ESI */
    {   /* 00576894 CALL 0x572050 */
        c->r[4] -= 4; wr32(c->r[4], 0x576899u);
        recomp_call(c, 0x572050u);
    }
    c->eip = 0x576894u; recomp_jump(c, 0x576899u); return;
}
__attribute__((noinline)) void fn_00576899(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00576899 MOV EDI,EAX */
    {   /* 0057689b CMP EDI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x57689du; recomp_jump(c, 0x5768adu); return; }  /* 0057689d JNE 0x5768ad */
    c->eip = 0x57689du; recomp_jump(c, 0x57689fu); return;
}
__attribute__((noinline)) void fn_0057689f(X86 *RECOMP_CTX c) {
    {   /* 0057689f PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005768a4 MOV ECX,ESI */
    {   /* 005768a6 CALL 0x570da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5768abu);
        recomp_call(c, 0x570da0u);
    }
    c->eip = 0x5768a6u; recomp_jump(c, 0x5768abu); return;
}
__attribute__((noinline)) void fn_005768ab(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005768ab MOV EDI,EAX */
    c->eip = 0x5768abu; recomp_jump(c, 0x5768adu); return;
}
__attribute__((noinline)) void fn_005768ad(X86 *RECOMP_CTX c) {
    {   /* 005768ad PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005768ae CALL 0x579270 */
        c->r[4] -= 4; wr32(c->r[4], 0x5768b3u);
        recomp_call(c, 0x579270u);
    }
    c->eip = 0x5768aeu; recomp_jump(c, 0x5768b3u); return;
}
__attribute__((noinline)) void fn_005768b3(X86 *RECOMP_CTX c) {
    {   /* 005768b3 ADD ESP,0x4 */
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
    {   /* 005768b6 CMP EDI,EBX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 005768b8 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_zf) { c->eip = 0x5768bcu; recomp_jump(c, 0x576a1bu); return; }  /* 005768bc JE 0x576a1b */
    c->eip = 0x5768bcu; recomp_jump(c, 0x5768c2u); return;
}
__attribute__((noinline)) void fn_005768c2(X86 *RECOMP_CTX c) {
    {   /* 005768c2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5768c4u; recomp_jump(c, 0x576960u); return; }  /* 005768c4 JE 0x576960 */
    c->eip = 0x5768c4u; recomp_jump(c, 0x5768cau); return;
}
__attribute__((noinline)) void fn_005768ca(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 005768ca LEA EBX,dword ptr [EBX] */
    c->eip = 0x5768cau; recomp_jump(c, 0x5768d0u); return;
}
__attribute__((noinline)) void fn_005768d0(X86 *RECOMP_CTX c) {
    {   /* 005768d0 CMP dword ptr [ESP + 0x10],0x29 */
        uint32_t ad_ = (c->r[4] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = 0x29u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5768d5u; recomp_jump(c, 0x5768dbu); return; }  /* 005768d5 JNE 0x5768db */
    c->eip = 0x5768d5u; recomp_jump(c, 0x5768d7u); return;
}
__attribute__((noinline)) void fn_005768d7(X86 *RECOMP_CTX c) {
    {   /* 005768d7 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5768d9u; recomp_jump(c, 0x576950u); return;  /* 005768d9 JMP 0x576950 */
}
__attribute__((noinline)) void fn_005768db(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005768db MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005768df PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005768e0 CALL 0x579600 */
        c->r[4] -= 4; wr32(c->r[4], 0x5768e5u);
        recomp_call(c, 0x579600u);
    }
    c->eip = 0x5768e0u; recomp_jump(c, 0x5768e5u); return;
}
__attribute__((noinline)) void fn_005768e5(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 005768e5 MOV BL,AL */
    {   /* 005768e7 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5768e9u; recomp_jump(c, 0x576950u); return; }  /* 005768e9 JE 0x576950 */
    c->eip = 0x5768e9u; recomp_jump(c, 0x5768ebu); return;
}
__attribute__((noinline)) void fn_005768eb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51a8u);  /* 005768eb MOV EDX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[2] + 0x1cu));  /* 005768f1 MOV ECX,dword ptr [EDX + 0x1c] */
    c->r[0] = (c->r[4] + 0x10u);  /* 005768f4 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 005768f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005768f9 CALL 0x403010 */
        c->r[4] -= 4; wr32(c->r[4], 0x5768feu);
        recomp_call(c, 0x403010u);
    }
    c->eip = 0x5768f9u; recomp_jump(c, 0x5768feu); return;
}
__attribute__((noinline)) void fn_005768fe(X86 *RECOMP_CTX c) {
    {   /* 005768fe CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x576901u; recomp_jump(c, 0x576941u); return; }  /* 00576901 JNE 0x576941 */
    c->eip = 0x576901u; recomp_jump(c, 0x576903u); return;
}
__attribute__((noinline)) void fn_00576903(X86 *RECOMP_CTX c) {
    {   /* 00576903 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x576903u; recomp_jump(c, 0x576905u); return;
}
__attribute__((noinline)) void fn_00576905(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7ee8u);  /* 00576905 MOV ECX,dword ptr [0xad7ee8] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0057690b MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0057690f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x120u), (uint32_t)(c->r[1]));  /* 00576910 MOV dword ptr [ESI + 0x120],ECX */
    {   /* 00576916 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00576917 MOV ECX,ESI */
    wr32((c->r[6] + 0x124u), (uint32_t)(c->r[7]));  /* 00576919 MOV dword ptr [ESI + 0x124],EDI */
    wr32((c->r[6] + 0x11cu), (uint32_t)(c->r[7]));  /* 0057691f MOV dword ptr [ESI + 0x11c],EDI */
    {   /* 00576925 CALL 0x572050 */
        c->r[4] -= 4; wr32(c->r[4], 0x57692au);
        recomp_call(c, 0x572050u);
    }
    c->eip = 0x576925u; recomp_jump(c, 0x57692au); return;
}
__attribute__((noinline)) void fn_0057692a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 0057692a MOV EAX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0057692f MOV ECX,dword ptr [EAX + 0x1c] */
    c->r[2] = (c->r[4] + 0x10u);  /* 00576932 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00576936 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576937 CALL 0x403010 */
        c->r[4] -= 4; wr32(c->r[4], 0x57693cu);
        recomp_call(c, 0x403010u);
    }
    c->eip = 0x576937u; recomp_jump(c, 0x57693cu); return;
}
__attribute__((noinline)) void fn_0057693c(X86 *RECOMP_CTX c) {
    {   /* 0057693c CMP EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x57693fu; recomp_jump(c, 0x576905u); return; }  /* 0057693f JE 0x576905 */
    c->eip = 0x57693fu; recomp_jump(c, 0x576941u); return;
}
__attribute__((noinline)) void fn_00576941(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00576941 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00576945 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576946 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00576947 MOV ECX,ESI */
    {   /* 00576949 CALL 0x572050 */
        c->r[4] -= 4; wr32(c->r[4], 0x57694eu);
        recomp_call(c, 0x572050u);
    }
    c->eip = 0x576949u; recomp_jump(c, 0x57694eu); return;
}
__attribute__((noinline)) void fn_0057694e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0057694e MOV EDI,EAX */
    c->eip = 0x57694eu; recomp_jump(c, 0x576950u); return;
}
__attribute__((noinline)) void fn_00576950(X86 *RECOMP_CTX c) {
    {   /* 00576950 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x576952u; recomp_jump(c, 0x576a1bu); return; }  /* 00576952 JE 0x576a1b */
    c->eip = 0x576952u; recomp_jump(c, 0x576958u); return;
}
__attribute__((noinline)) void fn_00576958(X86 *RECOMP_CTX c) {
    {   /* 00576958 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x57695au; recomp_jump(c, 0x5768d0u); return; }  /* 0057695a JNE 0x5768d0 */
    c->eip = 0x57695au; recomp_jump(c, 0x576960u); return;
}
__attribute__((noinline)) void fn_00576960(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00576960 MOV ECX,ESI */
    {   /* 00576962 CALL 0x570860 */
        c->r[4] -= 4; wr32(c->r[4], 0x576967u);
        recomp_call(c, 0x570860u);
    }
    c->eip = 0x576962u; recomp_jump(c, 0x576967u); return;
}
__attribute__((noinline)) void fn_00576967(X86 *RECOMP_CTX c) {
    {   /* 00576967 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00576968 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x57696du);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x576968u; recomp_jump(c, 0x57696du); return;
}
__attribute__((noinline)) void fn_0057696d(X86 *RECOMP_CTX c) {
    {   /* 0057696d ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 00576970 MOV ECX,EAX */
    {   /* 00576972 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x576977u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x576972u; recomp_jump(c, 0x576977u); return;
}
__attribute__((noinline)) void fn_00576977(X86 *RECOMP_CTX c) {
    {   /* 00576977 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x576979u; recomp_jump(c, 0x57698bu); return; }  /* 00576979 JE 0x57698b */
    c->eip = 0x576979u; recomp_jump(c, 0x57697bu); return;
}
__attribute__((noinline)) void fn_0057697b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0057697b MOV EDX,dword ptr [EAX] */
    {   /* 0057697d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0057697e MOV ECX,EAX */
    {   /* 00576980 CALL dword ptr [EDX + 0x30] */
        uint32_t t_ = rd32((c->r[2] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x576983u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x576980u; recomp_jump(c, 0x576983u); return;
}
__attribute__((noinline)) void fn_00576983(X86 *RECOMP_CTX c) {
    {   /* 00576983 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x576985u; recomp_jump(c, 0x576a1bu); return; }  /* 00576985 JNE 0x576a1b */
    c->eip = 0x576985u; recomp_jump(c, 0x57698bu); return;
}
__attribute__((noinline)) void fn_0057698b(X86 *RECOMP_CTX c) {
    {   /* 0057698b ADD EDI,0x7fffffff */
        uint32_t a_ = c->r[7], b_ = 0x7fffffffu;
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
    {   /* 00576991 CMP EDI,0x7 */
        uint32_t a_ = c->r[7], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x576994u; recomp_jump(c, 0x576a1bu); return; }  /* 00576994 JA 0x576a1b */
    c->eip = 0x576994u; recomp_jump(c, 0x57699au); return;
}
__attribute__((noinline)) void fn_0057699a(X86 *RECOMP_CTX c) {
    {   /* 0057699a JMP dword ptr [EDI*0x4 + 0x57700c] */
        uint32_t t_ = rd32((c->r[7] * 4u + 0x57700cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005769a1(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 005769a1 MOV EAX,0x1 */
    c->eip = 0x5769a6u; recomp_jump(c, 0x576a06u); return;  /* 005769a6 JMP 0x576a06 */
}
__attribute__((noinline)) void fn_005769a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0x2u;  /* 005769a8 MOV EAX,0x2 */
    c->eip = 0x5769adu; recomp_jump(c, 0x576a06u); return;  /* 005769ad JMP 0x576a06 */
}
__attribute__((noinline)) void fn_005769af(X86 *RECOMP_CTX c) {
    c->r[0] = 0x4u;  /* 005769af MOV EAX,0x4 */
    c->eip = 0x5769b4u; recomp_jump(c, 0x5769d3u); return;  /* 005769b4 JMP 0x5769d3 */
}
__attribute__((noinline)) void fn_005769b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3u;  /* 005769b6 MOV EAX,0x3 */
    c->eip = 0x5769bbu; recomp_jump(c, 0x5769edu); return;  /* 005769bb JMP 0x5769ed */
}
__attribute__((noinline)) void fn_005769bd(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[6] + 0xb9u))) & 0xffu);  /* 005769bd MOV BL,byte ptr [ESI + 0xb9] */
    {   /* 005769c3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005769c5 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005769c7 SETNE AL */
    {   /* 005769ca DEC EAX */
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
    {   /* 005769cb AND EAX,0xfffffffe */
        uint32_t r_ = (c->r[0] & 0xfffffffeu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005769ce CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5769d1u; recomp_jump(c, 0x5769e8u); return; }  /* 005769d1 JNE 0x5769e8 */
    c->eip = 0x5769d1u; recomp_jump(c, 0x5769d3u); return;
}
__attribute__((noinline)) void fn_005769d3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x118u));  /* 005769d3 MOV ECX,dword ptr [ESI + 0x118] */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 005769d9 SHR ECX,0x2 */
    {   /* 005769dc TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5769dfu; recomp_jump(c, 0x576a06u); return; }  /* 005769df JE 0x576a06 */
    c->eip = 0x5769dfu; recomp_jump(c, 0x5769e1u); return;
}
__attribute__((noinline)) void fn_005769e1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xdu;  /* 005769e1 MOV EAX,0xd */
    c->eip = 0x5769e6u; recomp_jump(c, 0x576a06u); return;  /* 005769e6 JMP 0x576a06 */
}
__attribute__((noinline)) void fn_005769e8(X86 *RECOMP_CTX c) {
    {   /* 005769e8 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x5769ebu; recomp_jump(c, 0x576a02u); return; }  /* 005769eb JNE 0x576a02 */
    c->eip = 0x5769ebu; recomp_jump(c, 0x5769edu); return;
}
__attribute__((noinline)) void fn_005769ed(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x118u));  /* 005769ed MOV EDX,dword ptr [ESI + 0x118] */
    c->r[2] = shr32_f(c, c->r[2], 0x2u);  /* 005769f3 SHR EDX,0x2 */
    {   /* 005769f6 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5769f9u; recomp_jump(c, 0x576a06u); return; }  /* 005769f9 JE 0x576a06 */
    c->eip = 0x5769f9u; recomp_jump(c, 0x5769fbu); return;
}
__attribute__((noinline)) void fn_005769fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xeu;  /* 005769fb MOV EAX,0xe */
    c->eip = 0x576a00u; recomp_jump(c, 0x576a06u); return;  /* 00576a00 JMP 0x576a06 */
}
__attribute__((noinline)) void fn_00576a02(X86 *RECOMP_CTX c) {
    {   /* 00576a02 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x576a04u; recomp_jump(c, 0x576a1bu); return; }  /* 00576a04 JE 0x576a1b */
    c->eip = 0x576a04u; recomp_jump(c, 0x576a06u); return;
}
__attribute__((noinline)) void fn_00576a06(X86 *RECOMP_CTX c) {
    {   /* 00576a06 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00576a07 MOV ECX,ESI */
    {   /* 00576a09 CALL 0x574840 */
        c->r[4] -= 4; wr32(c->r[4], 0x576a0eu);
        recomp_call(c, 0x574840u);
    }
    c->eip = 0x576a09u; recomp_jump(c, 0x576a0eu); return;
}
bool unit_00576265(X86* c, uint32_t va) {
    switch (va) {
    case 0x576265: fn_00576265(c); return true;
    case 0x576270: fn_00576270(c); return true;
    case 0x5762a4: fn_005762a4(c); return true;
    case 0x5762c6: fn_005762c6(c); return true;
    case 0x5762d0: fn_005762d0(c); return true;
    case 0x5762dc: fn_005762dc(c); return true;
    case 0x5762e1: fn_005762e1(c); return true;
    case 0x5762f6: fn_005762f6(c); return true;
    case 0x576316: fn_00576316(c); return true;
    case 0x57631d: fn_0057631d(c); return true;
    case 0x576327: fn_00576327(c); return true;
    case 0x576347: fn_00576347(c); return true;
    case 0x57634f: fn_0057634f(c); return true;
    case 0x57635a: fn_0057635a(c); return true;
    case 0x576362: fn_00576362(c); return true;
    case 0x57636d: fn_0057636d(c); return true;
    case 0x576378: fn_00576378(c); return true;
    case 0x576384: fn_00576384(c); return true;
    case 0x57638c: fn_0057638c(c); return true;
    case 0x576395: fn_00576395(c); return true;
    case 0x5763a0: fn_005763a0(c); return true;
    case 0x5763a4: fn_005763a4(c); return true;
    case 0x5763a6: fn_005763a6(c); return true;
    case 0x5763bb: fn_005763bb(c); return true;
    case 0x5763e2: fn_005763e2(c); return true;
    case 0x5763ec: fn_005763ec(c); return true;
    case 0x5763fd: fn_005763fd(c); return true;
    case 0x576404: fn_00576404(c); return true;
    case 0x576409: fn_00576409(c); return true;
    case 0x576419: fn_00576419(c); return true;
    case 0x576440: fn_00576440(c); return true;
    case 0x57644a: fn_0057644a(c); return true;
    case 0x576450: fn_00576450(c); return true;
    case 0x57645b: fn_0057645b(c); return true;
    case 0x576463: fn_00576463(c); return true;
    case 0x57646e: fn_0057646e(c); return true;
    case 0x576479: fn_00576479(c); return true;
    case 0x576486: fn_00576486(c); return true;
    case 0x57649f: fn_0057649f(c); return true;
    case 0x5764a8: fn_005764a8(c); return true;
    case 0x5764ad: fn_005764ad(c); return true;
    case 0x5764b3: fn_005764b3(c); return true;
    case 0x5764bb: fn_005764bb(c); return true;
    case 0x5764c5: fn_005764c5(c); return true;
    case 0x5764c9: fn_005764c9(c); return true;
    case 0x5764d1: fn_005764d1(c); return true;
    case 0x5764d9: fn_005764d9(c); return true;
    case 0x5764e0: fn_005764e0(c); return true;
    case 0x5764e4: fn_005764e4(c); return true;
    case 0x5764ed: fn_005764ed(c); return true;
    case 0x5764f1: fn_005764f1(c); return true;
    case 0x57650a: fn_0057650a(c); return true;
    case 0x576531: fn_00576531(c); return true;
    case 0x57653b: fn_0057653b(c); return true;
    case 0x576541: fn_00576541(c); return true;
    case 0x57654c: fn_0057654c(c); return true;
    case 0x576554: fn_00576554(c); return true;
    case 0x57659b: fn_0057659b(c); return true;
    case 0x5765a3: fn_005765a3(c); return true;
    case 0x5765ab: fn_005765ab(c); return true;
    case 0x5765c9: fn_005765c9(c); return true;
    case 0x5765cd: fn_005765cd(c); return true;
    case 0x5765d5: fn_005765d5(c); return true;
    case 0x5765dd: fn_005765dd(c); return true;
    case 0x576606: fn_00576606(c); return true;
    case 0x57660a: fn_0057660a(c); return true;
    case 0x576612: fn_00576612(c); return true;
    case 0x57661a: fn_0057661a(c); return true;
    case 0x576638: fn_00576638(c); return true;
    case 0x57663c: fn_0057663c(c); return true;
    case 0x576644: fn_00576644(c); return true;
    case 0x57664c: fn_0057664c(c); return true;
    case 0x57667c: fn_0057667c(c); return true;
    case 0x57668e: fn_0057668e(c); return true;
    case 0x5766b5: fn_005766b5(c); return true;
    case 0x5766bf: fn_005766bf(c); return true;
    case 0x5766c5: fn_005766c5(c); return true;
    case 0x5766ca: fn_005766ca(c); return true;
    case 0x5766d6: fn_005766d6(c); return true;
    case 0x5766e0: fn_005766e0(c); return true;
    case 0x576704: fn_00576704(c); return true;
    case 0x57670e: fn_0057670e(c); return true;
    case 0x57671d: fn_0057671d(c); return true;
    case 0x57672f: fn_0057672f(c); return true;
    case 0x576769: fn_00576769(c); return true;
    case 0x576773: fn_00576773(c); return true;
    case 0x576784: fn_00576784(c); return true;
    case 0x57678e: fn_0057678e(c); return true;
    case 0x576798: fn_00576798(c); return true;
    case 0x5767ab: fn_005767ab(c); return true;
    case 0x5767b0: fn_005767b0(c); return true;
    case 0x5767ba: fn_005767ba(c); return true;
    case 0x5767c4: fn_005767c4(c); return true;
    case 0x5767ce: fn_005767ce(c); return true;
    case 0x5767db: fn_005767db(c); return true;
    case 0x5767e0: fn_005767e0(c); return true;
    case 0x5767ea: fn_005767ea(c); return true;
    case 0x5767ec: fn_005767ec(c); return true;
    case 0x5767fe: fn_005767fe(c); return true;
    case 0x576808: fn_00576808(c); return true;
    case 0x57681b: fn_0057681b(c); return true;
    case 0x576820: fn_00576820(c); return true;
    case 0x57682a: fn_0057682a(c); return true;
    case 0x576841: fn_00576841(c); return true;
    case 0x576846: fn_00576846(c); return true;
    case 0x576850: fn_00576850(c); return true;
    case 0x576875: fn_00576875(c); return true;
    case 0x576887: fn_00576887(c); return true;
    case 0x57688c: fn_0057688c(c); return true;
    case 0x576899: fn_00576899(c); return true;
    case 0x57689f: fn_0057689f(c); return true;
    case 0x5768ab: fn_005768ab(c); return true;
    case 0x5768ad: fn_005768ad(c); return true;
    case 0x5768b3: fn_005768b3(c); return true;
    case 0x5768c2: fn_005768c2(c); return true;
    case 0x5768ca: fn_005768ca(c); return true;
    case 0x5768d0: fn_005768d0(c); return true;
    case 0x5768d7: fn_005768d7(c); return true;
    case 0x5768db: fn_005768db(c); return true;
    case 0x5768e5: fn_005768e5(c); return true;
    case 0x5768eb: fn_005768eb(c); return true;
    case 0x5768fe: fn_005768fe(c); return true;
    case 0x576903: fn_00576903(c); return true;
    case 0x576905: fn_00576905(c); return true;
    case 0x57692a: fn_0057692a(c); return true;
    case 0x57693c: fn_0057693c(c); return true;
    case 0x576941: fn_00576941(c); return true;
    case 0x57694e: fn_0057694e(c); return true;
    case 0x576950: fn_00576950(c); return true;
    case 0x576958: fn_00576958(c); return true;
    case 0x576960: fn_00576960(c); return true;
    case 0x576967: fn_00576967(c); return true;
    case 0x57696d: fn_0057696d(c); return true;
    case 0x576977: fn_00576977(c); return true;
    case 0x57697b: fn_0057697b(c); return true;
    case 0x576983: fn_00576983(c); return true;
    case 0x57698b: fn_0057698b(c); return true;
    case 0x57699a: fn_0057699a(c); return true;
    case 0x5769a1: fn_005769a1(c); return true;
    case 0x5769a8: fn_005769a8(c); return true;
    case 0x5769af: fn_005769af(c); return true;
    case 0x5769b6: fn_005769b6(c); return true;
    case 0x5769bd: fn_005769bd(c); return true;
    case 0x5769d3: fn_005769d3(c); return true;
    case 0x5769e1: fn_005769e1(c); return true;
    case 0x5769e8: fn_005769e8(c); return true;
    case 0x5769ed: fn_005769ed(c); return true;
    case 0x5769fb: fn_005769fb(c); return true;
    case 0x576a02: fn_00576a02(c); return true;
    case 0x576a06: fn_00576a06(c); return true;
    default: return false;
    }
}
