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
__attribute__((noinline)) void fn_0060d47e(X86 *RECOMP_CTX c) {
    {   /* 0060d47e CMP ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d481u; recomp_jump(c, 0x60d659u); return; }  /* 0060d481 JE 0x60d659 */
    c->eip = 0x60d481u; recomp_jump(c, 0x60d487u); return;
}
__attribute__((noinline)) void fn_0060d487(X86 *RECOMP_CTX c) {
    {   /* 0060d487 CMP EAX,0x8 */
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
    if (c->eflags_zf) { c->eip = 0x60d48au; recomp_jump(c, 0x60d659u); return; }  /* 0060d48a JE 0x60d659 */
    c->eip = 0x60d48au; recomp_jump(c, 0x60d490u); return;
}
__attribute__((noinline)) void fn_0060d490(X86 *RECOMP_CTX c) {
    {   /* 0060d490 CMP EAX,0xe */
        uint32_t a_ = c->r[0], b_ = 0xeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d493u; recomp_jump(c, 0x60d659u); return; }  /* 0060d493 JE 0x60d659 */
    c->eip = 0x60d493u; recomp_jump(c, 0x60d499u); return;
}
__attribute__((noinline)) void fn_0060d499(X86 *RECOMP_CTX c) {
    {   /* 0060d499 CMP EAX,0xc */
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
    if (c->eflags_zf) { c->eip = 0x60d49cu; recomp_jump(c, 0x60d659u); return; }  /* 0060d49c JE 0x60d659 */
    c->eip = 0x60d49cu; recomp_jump(c, 0x60d4a2u); return;
}
__attribute__((noinline)) void fn_0060d4a2(X86 *RECOMP_CTX c) {
    {   /* 0060d4a2 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x60d4a5u; recomp_jump(c, 0x60d4b2u); return; }  /* 0060d4a5 JNE 0x60d4b2 */
    c->eip = 0x60d4a5u; recomp_jump(c, 0x60d4a7u); return;
}
__attribute__((noinline)) void fn_0060d4a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 0060d4a7 MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 0060d4aa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d4acu; recomp_jump(c, 0x60d659u); return; }  /* 0060d4ac JNE 0x60d659 */
    c->eip = 0x60d4acu; recomp_jump(c, 0x60d4b2u); return;
}
__attribute__((noinline)) void fn_0060d4b2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060d4b2 MOV ECX,ESI */
    {   /* 0060d4b4 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d4b9u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60d4b4u; recomp_jump(c, 0x60d4b9u); return;
}
__attribute__((noinline)) void fn_0060d4b9(X86 *RECOMP_CTX c) {
    {   /* 0060d4b9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d4bbu; recomp_jump(c, 0x60d659u); return; }  /* 0060d4bb JE 0x60d659 */
    c->eip = 0x60d4bbu; recomp_jump(c, 0x60d4c1u); return;
}
__attribute__((noinline)) void fn_0060d4c1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1a8u));  /* 0060d4c1 MOV EAX,dword ptr [ESI + 0x1a8] */
    {   /* 0060d4c7 CMP EAX,dword ptr [0xadd348] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadd348u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x60d4cdu; recomp_jump(c, 0x60d659u); return; }  /* 0060d4cd JL 0x60d659 */
    c->eip = 0x60d4cdu; recomp_jump(c, 0x60d4d3u); return;
}
__attribute__((noinline)) void fn_0060d4d3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x17du))) & 0xffu);  /* 0060d4d3 MOV AL,byte ptr [ESI + 0x17d] */
    {   /* 0060d4d9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d4dbu; recomp_jump(c, 0x60d4e9u); return; }  /* 0060d4db JE 0x60d4e9 */
    c->eip = 0x60d4dbu; recomp_jump(c, 0x60d4ddu); return;
}
__attribute__((noinline)) void fn_0060d4dd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060d4dd MOV ECX,ESI */
    {   /* 0060d4df CALL 0x60d340 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d4e4u);
        recomp_call(c, 0x60d340u);
    }
    c->eip = 0x60d4dfu; recomp_jump(c, 0x60d4e4u); return;
}
__attribute__((noinline)) void fn_0060d4e4(X86 *RECOMP_CTX c) {
    {   /* 0060d4e4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060d4e5 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060d4e8 RET */
}
__attribute__((noinline)) void fn_0060d4e9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x180u));  /* 0060d4e9 MOV ECX,dword ptr [ESI + 0x180] */
    {   /* 0060d4ef PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d4f0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0060d4f1 MOV EDI,dword ptr [ESI + 0x3c] */
    {   /* 0060d4f4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0060d4f5 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0060d4f9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060d4fa MOV ECX,ESI */
    {   /* 0060d4fc CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d501u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60d4fcu; recomp_jump(c, 0x60d501u); return;
}
__attribute__((noinline)) void fn_0060d501(X86 *RECOMP_CTX c) {
    {   /* 0060d501 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d502 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d503 CALL 0x60a840 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d508u);
        recomp_call(c, 0x60a840u);
    }
    c->eip = 0x60d503u; recomp_jump(c, 0x60d508u); return;
}
__attribute__((noinline)) void fn_0060d508(X86 *RECOMP_CTX c) {
    {   /* 0060d508 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d50c MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[0] = rd32(c->r[1]);  /* 0060d50f MOV EAX,dword ptr [ECX] */
    {   /* 0060d511 ADD ESP,0x10 */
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
    {   /* 0060d514 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d516 CALL dword ptr [EAX + 0x164] */
        uint32_t t_ = rd32((c->r[0] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d51cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d516u; recomp_jump(c, 0x60d51cu); return;
}
__attribute__((noinline)) void fn_0060d51c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060d51c MOV ECX,EAX */
    {   /* 0060d51e CALL 0x469eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d523u);
        recomp_call(c, 0x469eb0u);
    }
    c->eip = 0x60d51eu; recomp_jump(c, 0x60d523u); return;
}
__attribute__((noinline)) void fn_0060d523(X86 *RECOMP_CTX c) {
    {   /* 0060d523 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d524 CALL 0x510660 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d529u);
        recomp_call(c, 0x510660u);
    }
    c->eip = 0x60d524u; recomp_jump(c, 0x60d529u); return;
}
__attribute__((noinline)) void fn_0060d529(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d529 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0060d52c MOV EDX,dword ptr [ECX] */
    {   /* 0060d52e ADD ESP,0x4 */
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
    {   /* 0060d531 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[0]));  /* 0060d533 MOV byte ptr [ESP + 0x13],AL */
    {   /* 0060d537 CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d53du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d537u; recomp_jump(c, 0x60d53du); return;
}
__attribute__((noinline)) void fn_0060d53d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060d53d MOV ECX,EAX */
    {   /* 0060d53f CALL 0x469eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d544u);
        recomp_call(c, 0x469eb0u);
    }
    c->eip = 0x60d53fu; recomp_jump(c, 0x60d544u); return;
}
__attribute__((noinline)) void fn_0060d544(X86 *RECOMP_CTX c) {
    {   /* 0060d544 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d545 CALL 0x5106a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d54au);
        recomp_call(c, 0x5106a0u);
    }
    c->eip = 0x60d545u; recomp_jump(c, 0x60d54au); return;
}
__attribute__((noinline)) void fn_0060d54a(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0060d54a MOV BL,AL */
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060d54c MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 0060d54f ADD ESP,0x4 */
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
    {   /* 0060d552 CMP EAX,0x1 */
        uint32_t a_ = c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d555u; recomp_jump(c, 0x60d5fcu); return; }  /* 0060d555 JE 0x60d5fc */
    c->eip = 0x60d555u; recomp_jump(c, 0x60d55bu); return;
}
__attribute__((noinline)) void fn_0060d55b(X86 *RECOMP_CTX c) {
    {   /* 0060d55b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d55du; recomp_jump(c, 0x60d5fcu); return; }  /* 0060d55d JE 0x60d5fc */
    c->eip = 0x60d55du; recomp_jump(c, 0x60d563u); return;
}
__attribute__((noinline)) void fn_0060d563(X86 *RECOMP_CTX c) {
    {   /* 0060d563 CMP dword ptr [ESI + 0x70],0x6 */
        uint32_t ad_ = (c->r[6] + 0x70u);
        uint32_t a_ = rd32(ad_), b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d567u; recomp_jump(c, 0x60d5fcu); return; }  /* 0060d567 JE 0x60d5fc */
    c->eip = 0x60d567u; recomp_jump(c, 0x60d56du); return;
}
__attribute__((noinline)) void fn_0060d56d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d56d MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060d570 CALL 0x5d24e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d575u);
        recomp_call(c, 0x5d24e0u);
    }
    c->eip = 0x60d570u; recomp_jump(c, 0x60d575u); return;
}
__attribute__((noinline)) void fn_0060d575(X86 *RECOMP_CTX c) {
    {   /* 0060d575 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d577u; recomp_jump(c, 0x60d57du); return; }  /* 0060d577 JNE 0x60d57d */
    c->eip = 0x60d577u; recomp_jump(c, 0x60d579u); return;
}
__attribute__((noinline)) void fn_0060d579(X86 *RECOMP_CTX c) {
    {   /* 0060d579 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d57bu; recomp_jump(c, 0x60d5fcu); return; }  /* 0060d57b JE 0x60d5fc */
    c->eip = 0x60d57bu; recomp_jump(c, 0x60d57du); return;
}
__attribute__((noinline)) void fn_0060d57d(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ecd28u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 0060d587 FABS */
    {   /* 0060d589 FCOMP float ptr [0xadd1b0] */
        fcom(c, ST(c, 0), (double)rdf32(0xadd1b0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060d58f FNSTSW AX */
    {   /* 0060d591 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d594u; recomp_jump(c, 0x60d5bdu); return; }  /* 0060d594 JNE 0x60d5bd */
    c->eip = 0x60d594u; recomp_jump(c, 0x60d596u); return;
}
__attribute__((noinline)) void fn_0060d596(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0060d596 MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 0060d599 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d59a CALL 0x6021a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d59fu);
        recomp_call(c, 0x6021a0u);
    }
    c->eip = 0x60d59au; recomp_jump(c, 0x60d59fu); return;
}
__attribute__((noinline)) void fn_0060d59f(X86 *RECOMP_CTX c) {
    {   /* 0060d59f ADD ESP,0x4 */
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
    {   /* 0060d5a2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d5a4u; recomp_jump(c, 0x60d5bdu); return; }  /* 0060d5a4 JNE 0x60d5bd */
    c->eip = 0x60d5a4u; recomp_jump(c, 0x60d5a6u); return;
}
__attribute__((noinline)) void fn_0060d5a6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 0060d5a6 MOV AL,byte ptr [ESP + 0xf] */
    {   /* 0060d5aa TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d5acu; recomp_jump(c, 0x60d5bdu); return; }  /* 0060d5ac JNE 0x60d5bd */
    c->eip = 0x60d5acu; recomp_jump(c, 0x60d5aeu); return;
}
__attribute__((noinline)) void fn_0060d5ae(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060d5ae MOV ECX,ESI */
    {   /* 0060d5b0 CALL 0x601f90 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d5b5u);
        recomp_call(c, 0x601f90u);
    }
    c->eip = 0x60d5b0u; recomp_jump(c, 0x60d5b5u); return;
}
__attribute__((noinline)) void fn_0060d5b5(X86 *RECOMP_CTX c) {
    {   /* 0060d5b5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d5b7u; recomp_jump(c, 0x60d64bu); return; }  /* 0060d5b7 JE 0x60d64b */
    c->eip = 0x60d5b7u; recomp_jump(c, 0x60d5bdu); return;
}
__attribute__((noinline)) void fn_0060d5bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 0060d5bd MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 0060d5c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d5c1 CALL 0x6021a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d5c6u);
        recomp_call(c, 0x6021a0u);
    }
    c->eip = 0x60d5c1u; recomp_jump(c, 0x60d5c6u); return;
}
__attribute__((noinline)) void fn_0060d5c6(X86 *RECOMP_CTX c) {
    {   /* 0060d5c6 ADD ESP,0x4 */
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
    {   /* 0060d5c9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d5cbu; recomp_jump(c, 0x60d5e0u); return; }  /* 0060d5cb JE 0x60d5e0 */
    c->eip = 0x60d5cbu; recomp_jump(c, 0x60d5cdu); return;
}
__attribute__((noinline)) void fn_0060d5cd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0060d5cd FLD float ptr [ESP + 0x10] */
    fset(c, 0, fabs(ST(c, 0)));  /* 0060d5d1 FABS */
    {   /* 0060d5d3 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060d5d9 FNSTSW AX */
    {   /* 0060d5db TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d5deu; recomp_jump(c, 0x60d60cu); return; }  /* 0060d5de JE 0x60d60c */
    c->eip = 0x60d5deu; recomp_jump(c, 0x60d5e0u); return;
}
__attribute__((noinline)) void fn_0060d5e0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0060d5e0 MOV EDI,dword ptr [ESI + 0x3c] */
    c->r[3] = rd32(c->r[7]);  /* 0060d5e3 MOV EBX,dword ptr [EDI] */
    c->r[1] = c->r[6];  /* 0060d5e5 MOV ECX,ESI */
    {   /* 0060d5e7 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d5ecu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60d5e7u; recomp_jump(c, 0x60d5ecu); return;
}
__attribute__((noinline)) void fn_0060d5ec(X86 *RECOMP_CTX c) {
    {   /* 0060d5ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060d5ed MOV ECX,EDI */
    {   /* 0060d5ef CALL dword ptr [EBX + 0x1e4] */
        uint32_t t_ = rd32((c->r[3] + 0x1e4u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d5f5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d5efu; recomp_jump(c, 0x60d5f5u); return;
}
__attribute__((noinline)) void fn_0060d5f5(X86 *RECOMP_CTX c) {
    {   /* 0060d5f5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060d5f6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060d5f7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060d5f8 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060d5fb RET */
}
__attribute__((noinline)) void fn_0060d5fc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0060d5fc MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 0060d5ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d600 CALL 0x6021a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d605u);
        recomp_call(c, 0x6021a0u);
    }
    c->eip = 0x60d600u; recomp_jump(c, 0x60d605u); return;
}
__attribute__((noinline)) void fn_0060d605(X86 *RECOMP_CTX c) {
    {   /* 0060d605 ADD ESP,0x4 */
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
    {   /* 0060d608 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d60au; recomp_jump(c, 0x60d632u); return; }  /* 0060d60a JE 0x60d632 */
    c->eip = 0x60d60au; recomp_jump(c, 0x60d60cu); return;
}
__attribute__((noinline)) void fn_0060d60c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x3cu));  /* 0060d60c MOV ESI,dword ptr [ESI + 0x3c] */
    c->r[7] = rd32(c->r[6]);  /* 0060d60f MOV EDI,dword ptr [ESI] */
    c->r[2] = c->r[7];  /* 0060d611 MOV EDX,EDI */
    c->r[1] = c->r[6];  /* 0060d613 MOV ECX,ESI */
    {   /* 0060d615 CALL dword ptr [EDX + 0x1e0] */
        uint32_t t_ = rd32((c->r[2] + 0x1e0u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d61bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d615u; recomp_jump(c, 0x60d61bu); return;
}
__attribute__((noinline)) void fn_0060d61b(X86 *RECOMP_CTX c) {
    {   /* 0060d61b FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0060d61f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060d620 MOV ECX,ESI */
    {   /* 0060d622 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060d625 CALL dword ptr [EDI + 0x1e8] */
        uint32_t t_ = rd32((c->r[7] + 0x1e8u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d62bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d625u; recomp_jump(c, 0x60d62bu); return;
}
__attribute__((noinline)) void fn_0060d62b(X86 *RECOMP_CTX c) {
    {   /* 0060d62b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060d62c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060d62d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060d62e ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060d631 RET */
}
__attribute__((noinline)) void fn_0060d632(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ecd28u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 0060d63c FABS */
    {   /* 0060d63e FCOMP float ptr [0x9edc00] */
        fcom(c, ST(c, 0), (double)rdf32(0x9edc00u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060d644 FNSTSW AX */
    {   /* 0060d646 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d649u; recomp_jump(c, 0x60d5f5u); return; }  /* 0060d649 JNE 0x60d5f5 */
    c->eip = 0x60d649u; recomp_jump(c, 0x60d64bu); return;
}
__attribute__((noinline)) void fn_0060d64b(X86 *RECOMP_CTX c) {
    {   /* 0060d64b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060d64c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr8((c->r[6] + 0x17du), (uint8_t)(0x1u));  /* 0060d64d MOV byte ptr [ESI + 0x17d],0x1 */
    {   /* 0060d654 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060d655 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060d658 RET */
}
__attribute__((noinline)) void fn_0060d659(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060d659 MOV ECX,ESI */
    {   /* 0060d65b CALL 0x6057c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d660u);
        recomp_call(c, 0x6057c0u);
    }
    c->eip = 0x60d65bu; recomp_jump(c, 0x60d660u); return;
}
__attribute__((noinline)) void fn_0060d660(X86 *RECOMP_CTX c) {
    {   /* 0060d660 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060d661 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060d664 RET */
}
__attribute__((noinline)) void fn_0060d670(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0060d670 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0060d676 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d678 PUSH 0x98454b */
        uint32_t v_ = 0x98454bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d67d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0060d67e MOV dword ptr FS:[0x0],ESP */
    {   /* 0060d685 SUB ESP,0x10 */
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
    {   /* 0060d688 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0060d689 MOV EDI,ECX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x115u))) & 0xffu);  /* 0060d68b MOV CL,byte ptr [EDI + 0x115] */
    {   /* 0060d691 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060d693 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d695u; recomp_jump(c, 0x60d932u); return; }  /* 0060d695 JE 0x60d932 */
    c->eip = 0x60d695u; recomp_jump(c, 0x60d69bu); return;
}
__attribute__((noinline)) void fn_0060d69b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x118u));  /* 0060d69b MOV EAX,dword ptr [EDI + 0x118] */
    {   /* 0060d6a1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060d6a3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d6a4u; recomp_jump(c, 0x60d888u); return; }  /* 0060d6a4 JNE 0x60d888 */
    c->eip = 0x60d6a4u; recomp_jump(c, 0x60d6aau); return;
}
__attribute__((noinline)) void fn_0060d6aa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0060d6aa MOV ECX,dword ptr [EDI + 0x3c] */
    c->r[0] = rd32(c->r[1]);  /* 0060d6ad MOV EAX,dword ptr [ECX] */
    {   /* 0060d6af PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d6b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d6b2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d6b4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d6b5 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d6bbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d6b5u; recomp_jump(c, 0x60d6bbu); return;
}
__attribute__((noinline)) void fn_0060d6bb(X86 *RECOMP_CTX c) {
    {   /* 0060d6bb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d6bc CALL 0x667660 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d6c1u);
        recomp_call(c, 0x667660u);
    }
    c->eip = 0x60d6bcu; recomp_jump(c, 0x60d6c1u); return;
}
__attribute__((noinline)) void fn_0060d6c1(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0060d6c1 MOV EBX,EAX */
    {   /* 0060d6c3 ADD ESP,0x10 */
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
    {   /* 0060d6c6 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d6c8u; recomp_jump(c, 0x60d85au); return; }  /* 0060d6c8 JE 0x60d85a */
    c->eip = 0x60d6c8u; recomp_jump(c, 0x60d6ceu); return;
}
__attribute__((noinline)) void fn_0060d6ce(X86 *RECOMP_CTX c) {
    {   /* 0060d6ce PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[7] + 0x3cu));  /* 0060d6cf MOV EBP,dword ptr [EDI + 0x3c] */
    c->r[1] = c->r[3];  /* 0060d6d2 MOV ECX,EBX */
    {   /* 0060d6d4 CALL 0x4dde10 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d6d9u);
        recomp_call(c, 0x4dde10u);
    }
    c->eip = 0x60d6d4u; recomp_jump(c, 0x60d6d9u); return;
}
__attribute__((noinline)) void fn_0060d6d9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0060d6d9 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0060d6dc MOV ECX,EBP */
    c->r[6] = c->r[0];  /* 0060d6de MOV ESI,EAX */
    {   /* 0060d6e0 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d6e6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d6e0u; recomp_jump(c, 0x60d6e6u); return;
}
__attribute__((noinline)) void fn_0060d6e6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 0060d6e6 FLD float ptr [EAX + 0x8] */
    {   /* 0060d6e9 FSUB float ptr [ESI + 0x8] */
        double v_ = (double)rdf32((c->r[6] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 0060d6ec FLD float ptr [EAX + 0x4] */
    {   /* 0060d6ef FSUB float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(c->r[0]));  /* 0060d6f2 FLD float ptr [EAX] */
    {   /* 0060d6f4 FSUB float ptr [ESI] */
        double v_ = (double)rdf32(c->r[6]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0060d6f6 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0060d6f8 FMUL ST1 */
    fpush_st(c, 2);  /* 0060d6fa FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0060d6fc FMUL ST3 */
    {   /* 0060d6fe FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 0060d700 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 0060d702 FMUL ST4 */
    {   /* 0060d704 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060d706 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 0060d708 FSTP ST0 */
    fdrop(c);  /* 0060d70a FSTP ST0 */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0060d70c FSQRT */
    {   /* 0060d70e FCOMP float ptr [0x9eb6b8] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb6b8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060d714 FNSTSW AX */
    {   /* 0060d716 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x60d719u; recomp_jump(c, 0x60d859u); return; }  /* 0060d719 JP 0x60d859 */
    c->eip = 0x60d719u; recomp_jump(c, 0x60d71fu); return;
}
__attribute__((noinline)) void fn_0060d71f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x3cu));  /* 0060d71f MOV ESI,dword ptr [EDI + 0x3c] */
    c->r[1] = c->r[3];  /* 0060d722 MOV ECX,EBX */
    {   /* 0060d724 CALL 0x4dde10 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d729u);
        recomp_call(c, 0x4dde10u);
    }
    c->eip = 0x60d724u; recomp_jump(c, 0x60d729u); return;
}
__attribute__((noinline)) void fn_0060d729(X86 *RECOMP_CTX c) {
    {   /* 0060d729 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 0060d72a MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060d72c MOV ECX,ESI */
    {   /* 0060d72e CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d734u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d72eu; recomp_jump(c, 0x60d734u); return;
}
__attribute__((noinline)) void fn_0060d734(X86 *RECOMP_CTX c) {
    {   /* 0060d734 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d735 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d736 CALL 0x671790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d73bu);
        recomp_call(c, 0x671790u);
    }
    c->eip = 0x60d736u; recomp_jump(c, 0x60d73bu); return;
}
__attribute__((noinline)) void fn_0060d73b(X86 *RECOMP_CTX c) {
    {   /* 0060d73b ADD ESP,0xc */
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
    {   /* 0060d73e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d740u; recomp_jump(c, 0x60d859u); return; }  /* 0060d740 JE 0x60d859 */
    c->eip = 0x60d740u; recomp_jump(c, 0x60d746u); return;
}
__attribute__((noinline)) void fn_0060d746(X86 *RECOMP_CTX c) {
    {   /* 0060d746 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d748 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d74du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x60d748u; recomp_jump(c, 0x60d74du); return;
}
__attribute__((noinline)) void fn_0060d74d(X86 *RECOMP_CTX c) {
    {   /* 0060d74d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060d74f ADD ESP,0x4 */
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
    {   /* 0060d752 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x60d754u; recomp_jump(c, 0x60d763u); return; }  /* 0060d754 JE 0x60d763 */
    c->eip = 0x60d754u; recomp_jump(c, 0x60d756u); return;
}
__attribute__((noinline)) void fn_0060d756(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0060d756 MOV EBP,EAX */
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0060d758 MOV dword ptr [EAX],ESI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[6]));  /* 0060d75a MOV dword ptr [EAX + 0x4],ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0060d75d MOV dword ptr [ESP + 0x10],EBP */
    c->eip = 0x60d761u; recomp_jump(c, 0x60d769u); return;  /* 0060d761 JMP 0x60d769 */
}
__attribute__((noinline)) void fn_0060d763(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0060d763 MOV dword ptr [ESP + 0x10],ESI */
    c->r[5] = c->r[6];  /* 0060d767 MOV EBP,ESI */
    c->eip = 0x60d767u; recomp_jump(c, 0x60d769u); return;
}
__attribute__((noinline)) void fn_0060d769(X86 *RECOMP_CTX c) {
    {   /* 0060d769 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d76a PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0060d76f MOV ECX,EBX */
    {   /* 0060d771 CALL 0x4de0e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d776u);
        recomp_call(c, 0x4de0e0u);
    }
    c->eip = 0x60d771u; recomp_jump(c, 0x60d776u); return;
}
__attribute__((noinline)) void fn_0060d776(X86 *RECOMP_CTX c) {
    {   /* 0060d776 CMP EBP,ESI */
        uint32_t a_ = c->r[5], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d778u; recomp_jump(c, 0x60d859u); return; }  /* 0060d778 JE 0x60d859 */
    c->eip = 0x60d778u; recomp_jump(c, 0x60d77eu); return;
}
__attribute__((noinline)) void fn_0060d77e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0060d77e MOV ECX,EBP */
    {   /* 0060d780 CALL 0x668f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d785u);
        recomp_call(c, 0x668f40u);
    }
    c->eip = 0x60d780u; recomp_jump(c, 0x60d785u); return;
}
__attribute__((noinline)) void fn_0060d785(X86 *RECOMP_CTX c) {
    {   /* 0060d785 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d787u; recomp_jump(c, 0x60d7aeu); return; }  /* 0060d787 JNE 0x60d7ae */
    c->eip = 0x60d787u; recomp_jump(c, 0x60d789u); return;
}
__attribute__((noinline)) void fn_0060d789(X86 *RECOMP_CTX c) {
    {   /* 0060d789 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d78b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d790u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x60d78bu; recomp_jump(c, 0x60d790u); return;
}
__attribute__((noinline)) void fn_0060d790(X86 *RECOMP_CTX c) {
    {   /* 0060d790 ADD ESP,0x4 */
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
    {   /* 0060d793 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d795u; recomp_jump(c, 0x60d7a6u); return; }  /* 0060d795 JE 0x60d7a6 */
    c->eip = 0x60d795u; recomp_jump(c, 0x60d797u); return;
}
__attribute__((noinline)) void fn_0060d797(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0060d797 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0060d79d MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x60d7a4u; recomp_jump(c, 0x60d7a8u); return;  /* 0060d7a4 JMP 0x60d7a8 */
}
__attribute__((noinline)) void fn_0060d7a6(X86 *RECOMP_CTX c) {
    {   /* 0060d7a6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60d7a6u; recomp_jump(c, 0x60d7a8u); return;
}
__attribute__((noinline)) void fn_0060d7a8(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x118u), (uint32_t)(c->r[0]));  /* 0060d7a8 MOV dword ptr [EDI + 0x118],EAX */
    c->eip = 0x60d7a8u; recomp_jump(c, 0x60d7aeu); return;
}
__attribute__((noinline)) void fn_0060d7ae(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[5];  /* 0060d7ae MOV EBX,EBP */
    c->eip = 0x60d7aeu; recomp_jump(c, 0x60d7b0u); return;
}
__attribute__((noinline)) void fn_0060d7b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0060d7b0 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0060d7b3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d7b5u; recomp_jump(c, 0x60d7c0u); return; }  /* 0060d7b5 JNE 0x60d7c0 */
    c->eip = 0x60d7b5u; recomp_jump(c, 0x60d7b7u); return;
}
__attribute__((noinline)) void fn_0060d7b7(X86 *RECOMP_CTX c) {
    {   /* 0060d7b7 CMP dword ptr [EBX],0x0 */
        uint32_t ad_ = c->r[3];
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
    if (c->eflags_zf) { c->eip = 0x60d7bau; recomp_jump(c, 0x60d849u); return; }  /* 0060d7ba JE 0x60d849 */
    c->eip = 0x60d7bau; recomp_jump(c, 0x60d7c0u); return;
}
__attribute__((noinline)) void fn_0060d7c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0060d7c0 MOV ECX,dword ptr [EBX] */
    {   /* 0060d7c2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d7c4u; recomp_jump(c, 0x60d83eu); return; }  /* 0060d7c4 JE 0x60d83e */
    c->eip = 0x60d7c4u; recomp_jump(c, 0x60d7c6u); return;
}
__attribute__((noinline)) void fn_0060d7c6(X86 *RECOMP_CTX c) {
    {   /* 0060d7c6 CALL 0x668c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d7cbu);
        recomp_call(c, 0x668c20u);
    }
    c->eip = 0x60d7c6u; recomp_jump(c, 0x60d7cbu); return;
}
__attribute__((noinline)) void fn_0060d7cb(X86 *RECOMP_CTX c) {
    {   /* 0060d7cb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d7cdu; recomp_jump(c, 0x60d83eu); return; }  /* 0060d7cd JNE 0x60d83e */
    c->eip = 0x60d7cdu; recomp_jump(c, 0x60d7cfu); return;
}
__attribute__((noinline)) void fn_0060d7cf(X86 *RECOMP_CTX c) {
    {   /* 0060d7cf PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d7d1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d7d6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x60d7d1u; recomp_jump(c, 0x60d7d6u); return;
}
__attribute__((noinline)) void fn_0060d7d6(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0060d7d6 MOV ESI,EAX */
    {   /* 0060d7d8 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 0060d7db MOV dword ptr [ESP + 0x1c],ESI */
    {   /* 0060d7df TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0060d7e1 MOV dword ptr [ESP + 0x28],0x0 */
    if (c->eflags_zf) { c->eip = 0x60d7e9u; recomp_jump(c, 0x60d828u); return; }  /* 0060d7e9 JE 0x60d828 */
    c->eip = 0x60d7e9u; recomp_jump(c, 0x60d7ebu); return;
}
__attribute__((noinline)) void fn_0060d7eb(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[3]);  /* 0060d7eb MOV EBP,dword ptr [EBX] */
    c->r[1] = c->r[5];  /* 0060d7ed MOV ECX,EBP */
    {   /* 0060d7ef CALL 0x4dde10 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d7f4u);
        recomp_call(c, 0x4dde10u);
    }
    c->eip = 0x60d7efu; recomp_jump(c, 0x60d7f4u); return;
}
__attribute__((noinline)) void fn_0060d7f4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0060d7f4 MOV ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0060d7f7 MOV dword ptr [ESP + 0x18],ECX */
    c->r[1] = c->r[5];  /* 0060d7fb MOV ECX,EBP */
    {   /* 0060d7fd CALL 0x4dde10 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d802u);
        recomp_call(c, 0x4dde10u);
    }
    c->eip = 0x60d7fdu; recomp_jump(c, 0x60d802u); return;
}
__attribute__((noinline)) void fn_0060d802(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0060d802 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[1] = c->r[5];  /* 0060d805 MOV ECX,EBP */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0060d807 MOV dword ptr [ESP + 0x14],EDX */
    {   /* 0060d80b CALL 0x4dde10 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d810u);
        recomp_call(c, 0x4dde10u);
    }
    c->eip = 0x60d80bu; recomp_jump(c, 0x60d810u); return;
}
__attribute__((noinline)) void fn_0060d810(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0060d810 MOV EAX,dword ptr [EAX] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0060d812 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0060d816 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0060d81a MOV EBP,dword ptr [ESP + 0x10] */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0060d81e MOV dword ptr [ESI],EAX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0060d820 MOV dword ptr [ESI + 0x4],ECX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 0060d823 MOV dword ptr [ESI + 0x8],EDX */
    c->eip = 0x60d826u; recomp_jump(c, 0x60d82au); return;  /* 0060d826 JMP 0x60d82a */
}
__attribute__((noinline)) void fn_0060d828(X86 *RECOMP_CTX c) {
    {   /* 0060d828 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60d828u; recomp_jump(c, 0x60d82au); return;
}
__attribute__((noinline)) void fn_0060d82a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x118u));  /* 0060d82a MOV ECX,dword ptr [EDI + 0x118] */
    {   /* 0060d830 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0xffffffffu));  /* 0060d831 MOV dword ptr [ESP + 0x2c],0xffffffff */
    {   /* 0060d839 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d83eu);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x60d839u; recomp_jump(c, 0x60d83eu); return;
}
__attribute__((noinline)) void fn_0060d83e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0060d83e MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0060d841 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d843u; recomp_jump(c, 0x60d7b0u); return; }  /* 0060d843 JNE 0x60d7b0 */
    c->eip = 0x60d843u; recomp_jump(c, 0x60d849u); return;
}
__attribute__((noinline)) void fn_0060d849(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0060d849 MOV ECX,EBP */
    {   /* 0060d84b CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d850u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x60d84bu; recomp_jump(c, 0x60d850u); return;
}
__attribute__((noinline)) void fn_0060d850(X86 *RECOMP_CTX c) {
    {   /* 0060d850 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d851 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d856u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x60d851u; recomp_jump(c, 0x60d856u); return;
}
__attribute__((noinline)) void fn_0060d856(X86 *RECOMP_CTX c) {
    {   /* 0060d856 ADD ESP,0x4 */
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
    c->eip = 0x60d856u; recomp_jump(c, 0x60d859u); return;
}
__attribute__((noinline)) void fn_0060d859(X86 *RECOMP_CTX c) {
    {   /* 0060d859 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x60d859u; recomp_jump(c, 0x60d85au); return;
}
__attribute__((noinline)) void fn_0060d85a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x118u));  /* 0060d85a MOV EAX,dword ptr [EDI + 0x118] */
    {   /* 0060d860 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060d862 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x60d863u; recomp_jump(c, 0x60d888u); return; }  /* 0060d863 JNE 0x60d888 */
    c->eip = 0x60d863u; recomp_jump(c, 0x60d865u); return;
}
__attribute__((noinline)) void fn_0060d865(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0060d865 MOV ECX,dword ptr [EDI + 0x3c] */
    {   /* 0060d868 CALL 0x5d6920 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d86du);
        recomp_call(c, 0x5d6920u);
    }
    c->eip = 0x60d868u; recomp_jump(c, 0x60d86du); return;
}
__attribute__((noinline)) void fn_0060d86d(X86 *RECOMP_CTX c) {
    {   /* 0060d86d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d86fu; recomp_jump(c, 0x60d888u); return; }  /* 0060d86f JNE 0x60d888 */
    c->eip = 0x60d86fu; recomp_jump(c, 0x60d871u); return;
}
__attribute__((noinline)) void fn_0060d871(X86 *RECOMP_CTX c) {
    {   /* 0060d871 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr8((c->r[7] + 0x115u), (uint8_t)((uint8_t)c->r[0]));  /* 0060d872 MOV byte ptr [EDI + 0x115],AL */
    {   /* 0060d878 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0060d879 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0060d87d MOV dword ptr FS:[0x0],ECX */
    {   /* 0060d884 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060d887 RET */
}
__attribute__((noinline)) void fn_0060d888(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0060d888 MOV ECX,EDI */
    {   /* 0060d88a CALL 0x604070 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d88fu);
        recomp_call(c, 0x604070u);
    }
    c->eip = 0x60d88au; recomp_jump(c, 0x60d88fu); return;
}
__attribute__((noinline)) void fn_0060d88f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x6cu));  /* 0060d88f MOV EAX,dword ptr [EDI + 0x6c] */
    {   /* 0060d892 CMP EAX,0xb */
        uint32_t a_ = c->r[0], b_ = 0xbu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = 0xbf800000u;  /* 0060d895 MOV ESI,0xbf800000 */
    if (c->eflags_zf) { c->eip = 0x60d89au; recomp_jump(c, 0x60d8f9u); return; }  /* 0060d89a JE 0x60d8f9 */
    c->eip = 0x60d89au; recomp_jump(c, 0x60d89cu); return;
}
__attribute__((noinline)) void fn_0060d89c(X86 *RECOMP_CTX c) {
    {   /* 0060d89c CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x60d89fu; recomp_jump(c, 0x60d8a7u); return; }  /* 0060d89f JNE 0x60d8a7 */
    c->eip = 0x60d89fu; recomp_jump(c, 0x60d8a1u); return;
}
__attribute__((noinline)) void fn_0060d8a1(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0xccu), (uint32_t)(c->r[6]));  /* 0060d8a1 MOV dword ptr [EDI + 0xcc],ESI */
    c->eip = 0x60d8a1u; recomp_jump(c, 0x60d8a7u); return;
}
__attribute__((noinline)) void fn_0060d8a7(X86 *RECOMP_CTX c) {
    {   /* 0060d8a7 CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x60d8aau; recomp_jump(c, 0x60d8b6u); return; }  /* 0060d8aa JNE 0x60d8b6 */
    c->eip = 0x60d8aau; recomp_jump(c, 0x60d8acu); return;
}
__attribute__((noinline)) void fn_0060d8ac(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x12cu), (uint32_t)(0x0u));  /* 0060d8ac MOV dword ptr [EDI + 0x12c],0x0 */
    c->eip = 0x60d8acu; recomp_jump(c, 0x60d8b6u); return;
}
__attribute__((noinline)) void fn_0060d8b6(X86 *RECOMP_CTX c) {
    {   /* 0060d8b6 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x60d8b9u; recomp_jump(c, 0x60d8d6u); return; }  /* 0060d8b9 JNE 0x60d8d6 */
    c->eip = 0x60d8b9u; recomp_jump(c, 0x60d8bbu); return;
}
__attribute__((noinline)) void fn_0060d8bb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadd1c0u));  /* 0060d8bb FLD float ptr [0xadd1c0] */
    c->r[0] = rd32((c->r[7] + 0x44u));  /* 0060d8c1 MOV EAX,dword ptr [EDI + 0x44] */
    {   /* 0060d8c4 FSTP float ptr [EDI + 0xf0] */
        wrf32((c->r[7] + 0xf0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[7] + 0xecu), (uint32_t)(c->r[0]));  /* 0060d8ca MOV dword ptr [EDI + 0xec],EAX */
    wr32((c->r[7] + 0xf4u), (uint32_t)(c->r[6]));  /* 0060d8d0 MOV dword ptr [EDI + 0xf4],ESI */
    c->eip = 0x60d8d0u; recomp_jump(c, 0x60d8d6u); return;
}
__attribute__((noinline)) void fn_0060d8d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x6cu));  /* 0060d8d6 MOV EAX,dword ptr [EDI + 0x6c] */
    {   /* 0060d8d9 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x60d8dcu; recomp_jump(c, 0x60d8f9u); return; }  /* 0060d8dc JE 0x60d8f9 */
    c->eip = 0x60d8dcu; recomp_jump(c, 0x60d8deu); return;
}
__attribute__((noinline)) void fn_0060d8de(X86 *RECOMP_CTX c) {
    {   /* 0060d8de CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d8e1u; recomp_jump(c, 0x60d8f9u); return; }  /* 0060d8e1 JE 0x60d8f9 */
    c->eip = 0x60d8e1u; recomp_jump(c, 0x60d8e3u); return;
}
__attribute__((noinline)) void fn_0060d8e3(X86 *RECOMP_CTX c) {
    {   /* 0060d8e3 CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d8e6u; recomp_jump(c, 0x60d8f9u); return; }  /* 0060d8e6 JE 0x60d8f9 */
    c->eip = 0x60d8e6u; recomp_jump(c, 0x60d8e8u); return;
}
__attribute__((noinline)) void fn_0060d8e8(X86 *RECOMP_CTX c) {
    {   /* 0060d8e8 CMP EAX,0x8 */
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
    if (c->eflags_zf) { c->eip = 0x60d8ebu; recomp_jump(c, 0x60d8f9u); return; }  /* 0060d8eb JE 0x60d8f9 */
    c->eip = 0x60d8ebu; recomp_jump(c, 0x60d8edu); return;
}
__attribute__((noinline)) void fn_0060d8ed(X86 *RECOMP_CTX c) {
    {   /* 0060d8ed CMP EAX,0xc */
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
    if (c->eflags_zf) { c->eip = 0x60d8f0u; recomp_jump(c, 0x60d8f9u); return; }  /* 0060d8f0 JE 0x60d8f9 */
    c->eip = 0x60d8f0u; recomp_jump(c, 0x60d8f2u); return;
}
__attribute__((noinline)) void fn_0060d8f2(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + 0x191u), (uint8_t)(0x1u));  /* 0060d8f2 MOV byte ptr [EDI + 0x191],0x1 */
    c->eip = 0x60d8f2u; recomp_jump(c, 0x60d8f9u); return;
}
__attribute__((noinline)) void fn_0060d8f9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0060d8f9 MOV ECX,dword ptr [EDI + 0x3c] */
    wr32((c->r[7] + 0x6cu), (uint32_t)(0xbu));  /* 0060d8fc MOV dword ptr [EDI + 0x6c],0xb */
    {   /* 0060d903 CALL 0x5d6920 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d908u);
        recomp_call(c, 0x5d6920u);
    }
    c->eip = 0x60d903u; recomp_jump(c, 0x60d908u); return;
}
__attribute__((noinline)) void fn_0060d908(X86 *RECOMP_CTX c) {
    {   /* 0060d908 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d90au; recomp_jump(c, 0x60d914u); return; }  /* 0060d90a JE 0x60d914 */
    c->eip = 0x60d90au; recomp_jump(c, 0x60d90cu); return;
}
__attribute__((noinline)) void fn_0060d90c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa01ef8u));  /* 0060d90c FLD float ptr [0xa01ef8] */
    c->eip = 0x60d912u; recomp_jump(c, 0x60d91au); return;  /* 0060d912 JMP 0x60d91a */
}
__attribute__((noinline)) void fn_0060d914(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9ecd9cu));  /* 0060d914 FLD float ptr [0x9ecd9c] */
    c->eip = 0x60d914u; recomp_jump(c, 0x60d91au); return;
}
__attribute__((noinline)) void fn_0060d91a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x44u));  /* 0060d91a MOV ECX,dword ptr [EDI + 0x44] */
    {   /* 0060d91d FSTP float ptr [EDI + 0xd8] */
        wrf32((c->r[7] + 0xd8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[7] + 0xdcu), (uint32_t)(c->r[6]));  /* 0060d923 MOV dword ptr [EDI + 0xdc],ESI */
    wr32((c->r[7] + 0xd4u), (uint32_t)(c->r[1]));  /* 0060d929 MOV dword ptr [EDI + 0xd4],ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0060d92f MOV AL,0x1 */
    {   /* 0060d931 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x60d931u; recomp_jump(c, 0x60d932u); return;
}
__attribute__((noinline)) void fn_0060d932(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0060d932 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0060d936 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0060d937 MOV dword ptr FS:[0x0],ECX */
    {   /* 0060d93e ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060d941 RET */
}
__attribute__((noinline)) void fn_0060d950(X86 *RECOMP_CTX c) {
    {   /* 0060d950 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060d951 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d953 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060d956 CALL 0x5d1f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d95bu);
        recomp_call(c, 0x5d1f40u);
    }
    c->eip = 0x60d956u; recomp_jump(c, 0x60d95bu); return;
}
__attribute__((noinline)) void fn_0060d95b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060d95b MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 0060d95e CMP EAX,0xc */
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
    if (c->eflags_zf) { c->eip = 0x60d961u; recomp_jump(c, 0x60d9c8u); return; }  /* 0060d961 JE 0x60d9c8 */
    c->eip = 0x60d961u; recomp_jump(c, 0x60d963u); return;
}
__attribute__((noinline)) void fn_0060d963(X86 *RECOMP_CTX c) {
    {   /* 0060d963 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x60d966u; recomp_jump(c, 0x60d972u); return; }  /* 0060d966 JNE 0x60d972 */
    c->eip = 0x60d966u; recomp_jump(c, 0x60d968u); return;
}
__attribute__((noinline)) void fn_0060d968(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xccu), (uint32_t)(0xbf800000u));  /* 0060d968 MOV dword ptr [ESI + 0xcc],0xbf800000 */
    c->eip = 0x60d968u; recomp_jump(c, 0x60d972u); return;
}
__attribute__((noinline)) void fn_0060d972(X86 *RECOMP_CTX c) {
    {   /* 0060d972 CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x60d975u; recomp_jump(c, 0x60d981u); return; }  /* 0060d975 JNE 0x60d981 */
    c->eip = 0x60d975u; recomp_jump(c, 0x60d977u); return;
}
__attribute__((noinline)) void fn_0060d977(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x12cu), (uint32_t)(0x0u));  /* 0060d977 MOV dword ptr [ESI + 0x12c],0x0 */
    c->eip = 0x60d977u; recomp_jump(c, 0x60d981u); return;
}
__attribute__((noinline)) void fn_0060d981(X86 *RECOMP_CTX c) {
    {   /* 0060d981 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x60d984u; recomp_jump(c, 0x60d9a5u); return; }  /* 0060d984 JNE 0x60d9a5 */
    c->eip = 0x60d984u; recomp_jump(c, 0x60d986u); return;
}
__attribute__((noinline)) void fn_0060d986(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadd1c0u));  /* 0060d986 FLD float ptr [0xadd1c0] */
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0060d98c MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 0060d98f FSTP float ptr [ESI + 0xf0] */
        wrf32((c->r[6] + 0xf0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[6] + 0xecu), (uint32_t)(c->r[0]));  /* 0060d995 MOV dword ptr [ESI + 0xec],EAX */
    wr32((c->r[6] + 0xf4u), (uint32_t)(0xbf800000u));  /* 0060d99b MOV dword ptr [ESI + 0xf4],0xbf800000 */
    c->eip = 0x60d99bu; recomp_jump(c, 0x60d9a5u); return;
}
__attribute__((noinline)) void fn_0060d9a5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060d9a5 MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 0060d9a8 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x60d9abu; recomp_jump(c, 0x60d9c8u); return; }  /* 0060d9ab JE 0x60d9c8 */
    c->eip = 0x60d9abu; recomp_jump(c, 0x60d9adu); return;
}
__attribute__((noinline)) void fn_0060d9ad(X86 *RECOMP_CTX c) {
    {   /* 0060d9ad CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d9b0u; recomp_jump(c, 0x60d9c8u); return; }  /* 0060d9b0 JE 0x60d9c8 */
    c->eip = 0x60d9b0u; recomp_jump(c, 0x60d9b2u); return;
}
__attribute__((noinline)) void fn_0060d9b2(X86 *RECOMP_CTX c) {
    {   /* 0060d9b2 CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d9b5u; recomp_jump(c, 0x60d9c8u); return; }  /* 0060d9b5 JE 0x60d9c8 */
    c->eip = 0x60d9b5u; recomp_jump(c, 0x60d9b7u); return;
}
__attribute__((noinline)) void fn_0060d9b7(X86 *RECOMP_CTX c) {
    {   /* 0060d9b7 CMP EAX,0x8 */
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
    if (c->eflags_zf) { c->eip = 0x60d9bau; recomp_jump(c, 0x60d9c8u); return; }  /* 0060d9ba JE 0x60d9c8 */
    c->eip = 0x60d9bau; recomp_jump(c, 0x60d9bcu); return;
}
__attribute__((noinline)) void fn_0060d9bc(X86 *RECOMP_CTX c) {
    {   /* 0060d9bc CMP EAX,0xc */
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
    if (c->eflags_zf) { c->eip = 0x60d9bfu; recomp_jump(c, 0x60d9c8u); return; }  /* 0060d9bf JE 0x60d9c8 */
    c->eip = 0x60d9bfu; recomp_jump(c, 0x60d9c1u); return;
}
__attribute__((noinline)) void fn_0060d9c1(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x191u), (uint8_t)(0x1u));  /* 0060d9c1 MOV byte ptr [ESI + 0x191],0x1 */
    c->eip = 0x60d9c1u; recomp_jump(c, 0x60d9c8u); return;
}
__attribute__((noinline)) void fn_0060d9c8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d9c8 MOV ECX,dword ptr [ESI + 0x3c] */
    wr32((c->r[6] + 0x6cu), (uint32_t)(0xcu));  /* 0060d9cb MOV dword ptr [ESI + 0x6c],0xc */
    c->r[1] = rd32((c->r[1] + 0x58u));  /* 0060d9d2 MOV ECX,dword ptr [ECX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0060d9d5 MOV EDX,dword ptr [ECX] */
    {   /* 0060d9d7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d9d9 PUSH 0x101 */
        uint32_t v_ = 0x101u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d9de CALL dword ptr [EDX + 0x2c0] */
        uint32_t t_ = rd32((c->r[2] + 0x2c0u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d9e4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d9deu; recomp_jump(c, 0x60d9e4u); return;
}
__attribute__((noinline)) void fn_0060d9e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d9e4 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060d9e7 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d9e9 CALL 0x5d3f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d9eeu);
        recomp_call(c, 0x5d3f80u);
    }
    c->eip = 0x60d9e9u; recomp_jump(c, 0x60d9eeu); return;
}
__attribute__((noinline)) void fn_0060d9ee(X86 *RECOMP_CTX c) {
    {   /* 0060d9ee FCOMP float ptr [0x9eb534] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb534u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060d9f4 FNSTSW AX */
    {   /* 0060d9f6 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d9f9u; recomp_jump(c, 0x60da07u); return; }  /* 0060d9f9 JNE 0x60da07 */
    c->eip = 0x60d9f9u; recomp_jump(c, 0x60d9fbu); return;
}
__attribute__((noinline)) void fn_0060d9fb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d9fb MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060d9fe PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060da00 CALL 0x5d3f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x60da05u);
        recomp_call(c, 0x5d3f80u);
    }
    c->eip = 0x60da00u; recomp_jump(c, 0x60da05u); return;
}
__attribute__((noinline)) void fn_0060da05(X86 *RECOMP_CTX c) {
    c->eip = 0x60da05u; recomp_jump(c, 0x60da0du); return;  /* 0060da05 JMP 0x60da0d */
}
__attribute__((noinline)) void fn_0060da07(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb534u));  /* 0060da07 FLD float ptr [0x9eb534] */
    c->eip = 0x60da07u; recomp_jump(c, 0x60da0du); return;
}
__attribute__((noinline)) void fn_0060da0d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0060da0d MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 0060da10 FSTP float ptr [ESI + 0xf0] */
        wrf32((c->r[6] + 0xf0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0060da16 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[6] + 0xecu), (uint32_t)(c->r[0]));  /* 0060da1a MOV dword ptr [ESI + 0xec],EAX */
    wr32((c->r[6] + 0xf4u), (uint32_t)(0xbf800000u));  /* 0060da20 MOV dword ptr [ESI + 0xf4],0xbf800000 */
    wr32((c->r[6] + 0x11cu), (uint32_t)(c->r[1]));  /* 0060da2a MOV dword ptr [ESI + 0x11c],ECX */
    {   /* 0060da30 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060da31 RET 0x4 */
}
__attribute__((noinline)) void fn_0060da40(X86 *RECOMP_CTX c) {
    {   /* 0060da40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060da41 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060da43 MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 0060da46 CMP EAX,0xe */
        uint32_t a_ = c->r[0], b_ = 0xeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60da49u; recomp_jump(c, 0x60db70u); return; }  /* 0060da49 JE 0x60db70 */
    c->eip = 0x60da49u; recomp_jump(c, 0x60da4fu); return;
}
__attribute__((noinline)) void fn_0060da4f(X86 *RECOMP_CTX c) {
    {   /* 0060da4f CMP EAX,0x10 */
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
    if (c->eflags_zf) { c->eip = 0x60da52u; recomp_jump(c, 0x60db70u); return; }  /* 0060da52 JE 0x60db70 */
    c->eip = 0x60da52u; recomp_jump(c, 0x60da58u); return;
}
__attribute__((noinline)) void fn_0060da58(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0060da58 FLD float ptr [ESP + 0x10] */
    {   /* 0060da5c FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060da62 FNSTSW AX */
    {   /* 0060da64 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x60da67u; recomp_jump(c, 0x60db70u); return; }  /* 0060da67 JNP 0x60db70 */
    c->eip = 0x60da67u; recomp_jump(c, 0x60da6du); return;
}
__attribute__((noinline)) void fn_0060da6d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0060da6d FLD float ptr [ESP + 0xc] */
    {   /* 0060da71 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060da77 FNSTSW AX */
    {   /* 0060da79 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x60da7cu; recomp_jump(c, 0x60db70u); return; }  /* 0060da7c JNP 0x60db70 */
    c->eip = 0x60da7cu; recomp_jump(c, 0x60da82u); return;
}
__attribute__((noinline)) void fn_0060da82(X86 *RECOMP_CTX c) {
    {   /* 0060da82 CALL 0x6061f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60da87u);
        recomp_call(c, 0x6061f0u);
    }
    c->eip = 0x60da82u; recomp_jump(c, 0x60da87u); return;
}
__attribute__((noinline)) void fn_0060da87(X86 *RECOMP_CTX c) {
    {   /* 0060da87 FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060da8b FNSTSW AX */
    {   /* 0060da8d TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60da90u; recomp_jump(c, 0x60db70u); return; }  /* 0060da90 JE 0x60db70 */
    c->eip = 0x60da90u; recomp_jump(c, 0x60da96u); return;
}
__attribute__((noinline)) void fn_0060da96(X86 *RECOMP_CTX c) {
    {   /* 0060da96 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0060da97 MOV EDI,dword ptr [ESI + 0x3c] */
    {   /* 0060da9a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60da9cu; recomp_jump(c, 0x60db6fu); return; }  /* 0060da9c JE 0x60db6f */
    c->eip = 0x60da9cu; recomp_jump(c, 0x60daa2u); return;
}
__attribute__((noinline)) void fn_0060daa2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x58u));  /* 0060daa2 MOV EAX,dword ptr [EDI + 0x58] */
    {   /* 0060daa5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60daa7u; recomp_jump(c, 0x60db6fu); return; }  /* 0060daa7 JE 0x60db6f */
    c->eip = 0x60daa7u; recomp_jump(c, 0x60daadu); return;
}
__attribute__((noinline)) void fn_0060daad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0060daad MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0060dab1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060dab3 MOV ECX,ESI */
    wr32((c->r[6] + 0x170u), (uint32_t)(c->r[0]));  /* 0060dab5 MOV dword ptr [ESI + 0x170],EAX */
    {   /* 0060dabb CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dac0u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60dabbu; recomp_jump(c, 0x60dac0u); return;
}
__attribute__((noinline)) void fn_0060dac0(X86 *RECOMP_CTX c) {
    {   /* 0060dac0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060dac1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060dac2 CALL 0x602410 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dac7u);
        recomp_call(c, 0x602410u);
    }
    c->eip = 0x60dac2u; recomp_jump(c, 0x60dac7u); return;
}
__attribute__((noinline)) void fn_0060dac7(X86 *RECOMP_CTX c) {
    {   /* 0060dac7 ADD ESP,0xc */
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
    {   /* 0060daca TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60daccu; recomp_jump(c, 0x60db3cu); return; }  /* 0060dacc JE 0x60db3c */
    c->eip = 0x60daccu; recomp_jump(c, 0x60daceu); return;
}
__attribute__((noinline)) void fn_0060dace(X86 *RECOMP_CTX c) {
    {   /* 0060dace TEST byte ptr [ESI + 0x192],0x2 */
        uint32_t r_ = (rd8((c->r[6] + 0x192u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60dad5u; recomp_jump(c, 0x60db3cu); return; }  /* 0060dad5 JNE 0x60db3c */
    c->eip = 0x60dad5u; recomp_jump(c, 0x60dad7u); return;
}
__attribute__((noinline)) void fn_0060dad7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060dad7 MOV ECX,ESI */
    {   /* 0060dad9 CALL 0x6032e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dadeu);
        recomp_call(c, 0x6032e0u);
    }
    c->eip = 0x60dad9u; recomp_jump(c, 0x60dadeu); return;
}
__attribute__((noinline)) void fn_0060dade(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060dade MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060dae1 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060dae3 CALL 0x5d3f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dae8u);
        recomp_call(c, 0x5d3f80u);
    }
    c->eip = 0x60dae3u; recomp_jump(c, 0x60dae8u); return;
}
__attribute__((noinline)) void fn_0060dae8(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));  /* 0060dae8 FCOM float ptr [ESP + 0x10] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060daec FNSTSW AX */
    {   /* 0060daee TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60daf1u; recomp_jump(c, 0x60daf9u); return; }  /* 0060daf1 JE 0x60daf9 */
    c->eip = 0x60daf1u; recomp_jump(c, 0x60daf3u); return;
}
__attribute__((noinline)) void fn_0060daf3(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0060daf3 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0060daf5 FLD float ptr [ESP + 0x10] */
    c->eip = 0x60daf5u; recomp_jump(c, 0x60daf9u); return;
}
__attribute__((noinline)) void fn_0060daf9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0060daf9 MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 0060dafc FSTP float ptr [ESI + 0xd8] */
        wrf32((c->r[6] + 0xd8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0060db02 MOV EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[6] + 0xd4u), (uint32_t)(c->r[1]));  /* 0060db06 MOV dword ptr [ESI + 0xd4],ECX */
    {   /* 0060db0c PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060db0e MOV ECX,ESI */
    wr32((c->r[6] + 0xdcu), (uint32_t)(c->r[2]));  /* 0060db10 MOV dword ptr [ESI + 0xdc],EDX */
    {   /* 0060db16 CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60db1bu);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60db16u; recomp_jump(c, 0x60db1bu); return;
}
__attribute__((noinline)) void fn_0060db1b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060db1b MOV ECX,ESI */
    {   /* 0060db1d CALL 0x604070 */
        c->r[4] -= 4; wr32(c->r[4], 0x60db22u);
        recomp_call(c, 0x604070u);
    }
    c->eip = 0x60db1du; recomp_jump(c, 0x60db22u); return;
}
__attribute__((noinline)) void fn_0060db22(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0060db22 MOV EAX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0060db25 MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0060db28 MOV EDX,dword ptr [ECX] */
    {   /* 0060db2a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060db2c PUSH 0x102 */
        uint32_t v_ = 0x102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060db31 CALL dword ptr [EDX + 0x2c0] */
        uint32_t t_ = rd32((c->r[2] + 0x2c0u));
        c->r[4] -= 4; wr32(c->r[4], 0x60db37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60db31u; recomp_jump(c, 0x60db37u); return;
}
__attribute__((noinline)) void fn_0060db37(X86 *RECOMP_CTX c) {
    {   /* 0060db37 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060db38 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0060db39 RET 0xc */
}
__attribute__((noinline)) void fn_0060db3c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0060db3c MOV EAX,dword ptr [ESI + 0x44] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0060db3f MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[6] + 0xd8u), (uint32_t)(c->r[1]));  /* 0060db43 MOV dword ptr [ESI + 0xd8],ECX */
    {   /* 0060db49 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060db4b MOV ECX,ESI */
    wr32((c->r[6] + 0xd4u), (uint32_t)(c->r[0]));  /* 0060db4d MOV dword ptr [ESI + 0xd4],EAX */
    wr32((c->r[6] + 0xdcu), (uint32_t)(0xbf800000u));  /* 0060db53 MOV dword ptr [ESI + 0xdc],0xbf800000 */
    {   /* 0060db5d CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60db62u);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60db5du; recomp_jump(c, 0x60db62u); return;
}
__attribute__((noinline)) void fn_0060db62(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060db62 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0060db65 MOV EDX,dword ptr [ECX] */
    {   /* 0060db67 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060db69 CALL dword ptr [EDX + 0x180] */
        uint32_t t_ = rd32((c->r[2] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x60db6fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60db69u; recomp_jump(c, 0x60db6fu); return;
}
__attribute__((noinline)) void fn_0060db6f(X86 *RECOMP_CTX c) {
    {   /* 0060db6f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x60db6fu; recomp_jump(c, 0x60db70u); return;
}
__attribute__((noinline)) void fn_0060db70(X86 *RECOMP_CTX c) {
    {   /* 0060db70 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0060db71 RET 0xc */
}
__attribute__((noinline)) void fn_0060db80(X86 *RECOMP_CTX c) {
    {   /* 0060db80 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060db81 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060db82 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x6cu));  /* 0060db84 MOV ECX,dword ptr [ESI + 0x6c] */
    {   /* 0060db87 CMP ECX,0xe */
        uint32_t a_ = c->r[1], b_ = 0xeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60db8au; recomp_jump(c, 0x60db95u); return; }  /* 0060db8a JE 0x60db95 */
    c->eip = 0x60db8au; recomp_jump(c, 0x60db8cu); return;
}
__attribute__((noinline)) void fn_0060db8c(X86 *RECOMP_CTX c) {
    {   /* 0060db8c CMP ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60db8fu; recomp_jump(c, 0x60dd40u); return; }  /* 0060db8f JNE 0x60dd40 */
    c->eip = 0x60db8fu; recomp_jump(c, 0x60db95u); return;
}
__attribute__((noinline)) void fn_0060db95(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x44u)));  /* 0060db95 FLD float ptr [ESI + 0x44] */
    {   /* 0060db98 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060db99 FSUB float ptr [ESI + 0xd4] */
        double v_ = (double)rdf32((c->r[6] + 0xd4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0060db9f FCOMP float ptr [ESI + 0xd8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0xd8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060dba5 FNSTSW AX */
    {   /* 0060dba7 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60dbaau; recomp_jump(c, 0x60dbb0u); return; }  /* 0060dbaa JNE 0x60dbb0 */
    c->eip = 0x60dbaau; recomp_jump(c, 0x60dbacu); return;
}
__attribute__((noinline)) void fn_0060dbac(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0060dbac MOV BL,0x1 */
    c->eip = 0x60dbaeu; recomp_jump(c, 0x60dbb2u); return;  /* 0060dbae JMP 0x60dbb2 */
}
__attribute__((noinline)) void fn_0060dbb0(X86 *RECOMP_CTX c) {
    {   /* 0060dbb0 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60dbb0u; recomp_jump(c, 0x60dbb2u); return;
}
__attribute__((noinline)) void fn_0060dbb2(X86 *RECOMP_CTX c) {
    {   /* 0060dbb2 CMP ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060dbb5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0060dbb6 MOV EDI,dword ptr [ESI + 0x3c] */
    if (!c->eflags_zf) { c->eip = 0x60dbb9u; recomp_jump(c, 0x60dcacu); return; }  /* 0060dbb9 JNE 0x60dcac */
    c->eip = 0x60dbb9u; recomp_jump(c, 0x60dbbfu); return;
}
__attribute__((noinline)) void fn_0060dbbf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060dbbf MOV ECX,ESI */
    {   /* 0060dbc1 CALL 0x6061f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dbc6u);
        recomp_call(c, 0x6061f0u);
    }
    c->eip = 0x60dbc1u; recomp_jump(c, 0x60dbc6u); return;
}
__attribute__((noinline)) void fn_0060dbc6(X86 *RECOMP_CTX c) {
    {   /* 0060dbc6 FCOMP float ptr [ESI + 0x170] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x170u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060dbcc FNSTSW AX */
    {   /* 0060dbce TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60dbd1u; recomp_jump(c, 0x60dcf9u); return; }  /* 0060dbd1 JE 0x60dcf9 */
    c->eip = 0x60dbd1u; recomp_jump(c, 0x60dbd7u); return;
}
__attribute__((noinline)) void fn_0060dbd7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad51cau)) & 0xffu);  /* 0060dbd7 MOV AL,byte ptr [0xad51ca] */
    {   /* 0060dbdc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60dbdeu; recomp_jump(c, 0x60dc37u); return; }  /* 0060dbde JNE 0x60dc37 */
    c->eip = 0x60dbdeu; recomp_jump(c, 0x60dbe0u); return;
}
__attribute__((noinline)) void fn_0060dbe0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060dbe0 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[0] = rd32(c->r[1]);  /* 0060dbe3 MOV EAX,dword ptr [ECX] */
    {   /* 0060dbe5 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x60dbebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60dbe5u; recomp_jump(c, 0x60dbebu); return;
}
__attribute__((noinline)) void fn_0060dbeb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x198u)));  /* 0060dbeb FLD float ptr [ESI + 0x198] */
    {   /* 0060dbf1 FSUB float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[6] + 0x19cu)));  /* 0060dbf3 FLD float ptr [ESI + 0x19c] */
    {   /* 0060dbf9 FSUB float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[6] + 0x1a0u)));  /* 0060dbfc FLD float ptr [ESI + 0x1a0] */
    {   /* 0060dc02 FSUB float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0060dc05 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0060dc07 FMUL ST1 */
    fpush_st(c, 2);  /* 0060dc09 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0060dc0b FMUL ST3 */
    {   /* 0060dc0d FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 0060dc0f FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 0060dc11 FMUL ST4 */
    {   /* 0060dc13 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32(0xadd720u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xadd720u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0060dc21 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    fdrop(c);  /* 0060dc23 FSTP ST0 */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060dc25 FNSTSW AX */
    fdrop(c);  /* 0060dc27 FSTP ST0 */
    {   /* 0060dc29 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fdrop(c);  /* 0060dc2c FSTP ST0 */
    if (c->eflags_pf) { c->eip = 0x60dc2eu; recomp_jump(c, 0x60dc37u); return; }  /* 0060dc2e JP 0x60dc37 */
    c->eip = 0x60dc2eu; recomp_jump(c, 0x60dc30u); return;
}
__attribute__((noinline)) void fn_0060dc30(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060dc30 MOV ECX,ESI */
    {   /* 0060dc32 CALL 0x6032e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dc37u);
        recomp_call(c, 0x6032e0u);
    }
    c->eip = 0x60dc32u; recomp_jump(c, 0x60dc37u); return;
}
__attribute__((noinline)) void fn_0060dc37(X86 *RECOMP_CTX c) {
    {   /* 0060dc37 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x2u) & 0xffu);  /* 0060dc39 MOV AL,0x2 */
    if (!c->eflags_zf) { c->eip = 0x60dc3bu; recomp_jump(c, 0x60dc49u); return; }  /* 0060dc3b JNE 0x60dc49 */
    c->eip = 0x60dc3bu; recomp_jump(c, 0x60dc3du); return;
}
__attribute__((noinline)) void fn_0060dc3d(X86 *RECOMP_CTX c) {
    {   /* 0060dc3d TEST byte ptr [ESI + 0x192],AL */
        uint32_t r_ = (rd8((c->r[6] + 0x192u)) & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60dc43u; recomp_jump(c, 0x60dd3eu); return; }  /* 0060dc43 JE 0x60dd3e */
    c->eip = 0x60dc43u; recomp_jump(c, 0x60dc49u); return;
}
__attribute__((noinline)) void fn_0060dc49(X86 *RECOMP_CTX c) {
    {   /* 0060dc49 TEST byte ptr [ESI + 0x192],AL */
        uint32_t r_ = (rd8((c->r[6] + 0x192u)) & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60dc4fu; recomp_jump(c, 0x60dc62u); return; }  /* 0060dc4f JE 0x60dc62 */
    c->eip = 0x60dc4fu; recomp_jump(c, 0x60dc51u); return;
}
__attribute__((noinline)) void fn_0060dc51(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0060dc51 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060dc53 MOV ECX,EDI */
    {   /* 0060dc55 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60dc5bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60dc55u; recomp_jump(c, 0x60dc5bu); return;
}
__attribute__((noinline)) void fn_0060dc5b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060dc5b MOV ECX,EAX */
    {   /* 0060dc5d CALL 0x604070 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dc62u);
        recomp_call(c, 0x604070u);
    }
    c->eip = 0x60dc5du; recomp_jump(c, 0x60dc62u); return;
}
__attribute__((noinline)) void fn_0060dc62(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xdcu));  /* 0060dc62 MOV EAX,dword ptr [ESI + 0xdc] */
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060dc68 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060dc6b PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0060dc6d MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0060dc71 CALL 0x5d3f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dc76u);
        recomp_call(c, 0x5d3f80u);
    }
    c->eip = 0x60dc71u; recomp_jump(c, 0x60dc76u); return;
}
__attribute__((noinline)) void fn_0060dc76(X86 *RECOMP_CTX c) {
    {   /* 0060dc76 FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060dc7a FNSTSW AX */
    {   /* 0060dc7c TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60dc7fu; recomp_jump(c, 0x60dcf9u); return; }  /* 0060dc7f JE 0x60dcf9 */
    c->eip = 0x60dc7fu; recomp_jump(c, 0x60dc81u); return;
}
__attribute__((noinline)) void fn_0060dc81(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0060dc81 MOV ECX,dword ptr [ESI + 0x44] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0060dc84 MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0xd4u), (uint32_t)(c->r[1]));  /* 0060dc88 MOV dword ptr [ESI + 0xd4],ECX */
    {   /* 0060dc8e PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060dc90 MOV ECX,ESI */
    wr32((c->r[6] + 0xd8u), (uint32_t)(c->r[2]));  /* 0060dc92 MOV dword ptr [ESI + 0xd8],EDX */
    wr32((c->r[6] + 0xdcu), (uint32_t)(0xbf800000u));  /* 0060dc98 MOV dword ptr [ESI + 0xdc],0xbf800000 */
    {   /* 0060dca2 CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dca7u);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60dca2u; recomp_jump(c, 0x60dca7u); return;
}
__attribute__((noinline)) void fn_0060dca7(X86 *RECOMP_CTX c) {
    {   /* 0060dca7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060dca8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060dca9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060dcaa POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060dcab RET */
}
__attribute__((noinline)) void fn_0060dcac(X86 *RECOMP_CTX c) {
    {   /* 0060dcac TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60dcaeu; recomp_jump(c, 0x60dcb4u); return; }  /* 0060dcae JE 0x60dcb4 */
    c->eip = 0x60dcaeu; recomp_jump(c, 0x60dcb0u); return;
}
__attribute__((noinline)) void fn_0060dcb0(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0060dcb0 MOV BL,0x1 */
    c->eip = 0x60dcb2u; recomp_jump(c, 0x60dcceu); return;  /* 0060dcb2 JMP 0x60dcce */
}
__attribute__((noinline)) void fn_0060dcb4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x170u));  /* 0060dcb4 MOV EDX,dword ptr [ESI + 0x170] */
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0060dcba MOV ECX,dword ptr [EDI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0060dcbd MOV EAX,dword ptr [ECX] */
    {   /* 0060dcbf PUSH 0x201 */
        uint32_t v_ = 0x201u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060dcc4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060dcc5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060dcc6 CALL dword ptr [EAX + 0x23c] */
        uint32_t t_ = rd32((c->r[0] + 0x23cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60dcccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60dcc6u; recomp_jump(c, 0x60dcccu); return;
}
__attribute__((noinline)) void fn_0060dccc(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0060dccc MOV BL,AL */
    c->eip = 0x60dcccu; recomp_jump(c, 0x60dcceu); return;
}
__attribute__((noinline)) void fn_0060dcce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0060dcce MOV ECX,dword ptr [EDI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0060dcd1 MOV EAX,dword ptr [ECX] */
    {   /* 0060dcd3 CALL dword ptr [EAX + 0x180] */
        uint32_t t_ = rd32((c->r[0] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x60dcd9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60dcd3u; recomp_jump(c, 0x60dcd9u); return;
}
__attribute__((noinline)) void fn_0060dcd9(X86 *RECOMP_CTX c) {
    {   /* 0060dcd9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60dcdbu; recomp_jump(c, 0x60dd3eu); return; }  /* 0060dcdb JE 0x60dd3e */
    c->eip = 0x60dcdbu; recomp_jump(c, 0x60dcddu); return;
}
__attribute__((noinline)) void fn_0060dcdd(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + 0x20u)));  /* 0060dcdd MOVSX EAX,byte ptr [EAX + 0x20] */
    {   /* 0060dce1 CMP EAX,0xc */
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
    if (!c->eflags_zf) { c->eip = 0x60dce4u; recomp_jump(c, 0x60dd3eu); return; }  /* 0060dce4 JNE 0x60dd3e */
    c->eip = 0x60dce4u; recomp_jump(c, 0x60dce6u); return;
}
__attribute__((noinline)) void fn_0060dce6(X86 *RECOMP_CTX c) {
    {   /* 0060dce6 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60dce8u; recomp_jump(c, 0x60dcf9u); return; }  /* 0060dce8 JNE 0x60dcf9 */
    c->eip = 0x60dce8u; recomp_jump(c, 0x60dceau); return;
}
__attribute__((noinline)) void fn_0060dcea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0060dcea MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0060dced MOV EDX,dword ptr [ECX] */
    {   /* 0060dcef CALL dword ptr [EDX + 0xc4] */
        uint32_t t_ = rd32((c->r[2] + 0xc4u));
        c->r[4] -= 4; wr32(c->r[4], 0x60dcf5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60dcefu; recomp_jump(c, 0x60dcf5u); return;
}
__attribute__((noinline)) void fn_0060dcf5(X86 *RECOMP_CTX c) {
    {   /* 0060dcf5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60dcf7u; recomp_jump(c, 0x60dd3eu); return; }  /* 0060dcf7 JE 0x60dd3e */
    c->eip = 0x60dcf7u; recomp_jump(c, 0x60dcf9u); return;
}
__attribute__((noinline)) void fn_0060dcf9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0060dcf9 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060dcfb MOV ECX,EDI */
    {   /* 0060dcfd CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60dd03u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60dcfdu; recomp_jump(c, 0x60dd03u); return;
}
__attribute__((noinline)) void fn_0060dd03(X86 *RECOMP_CTX c) {
    {   /* 0060dd03 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60dd05u; recomp_jump(c, 0x60dd3eu); return; }  /* 0060dd05 JE 0x60dd3e */
    c->eip = 0x60dd05u; recomp_jump(c, 0x60dd07u); return;
}
__attribute__((noinline)) void fn_0060dd07(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0060dd07 MOV EDX,dword ptr [EDI] */
    {   /* 0060dd09 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060dd0b MOV ECX,EDI */
    {   /* 0060dd0d CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60dd13u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60dd0du; recomp_jump(c, 0x60dd13u); return;
}
__attribute__((noinline)) void fn_0060dd13(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060dd13 MOV ECX,EAX */
    {   /* 0060dd15 CALL 0x601ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dd1au);
        recomp_call(c, 0x601ff0u);
    }
    c->eip = 0x60dd15u; recomp_jump(c, 0x60dd1au); return;
}
__attribute__((noinline)) void fn_0060dd1a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0060dd1a MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060dd1c MOV ECX,EDI */
    {   /* 0060dd1e CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60dd24u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60dd1eu; recomp_jump(c, 0x60dd24u); return;
}
__attribute__((noinline)) void fn_0060dd24(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060dd24 MOV ECX,EAX */
    {   /* 0060dd26 CALL 0x604070 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dd2bu);
        recomp_call(c, 0x604070u);
    }
    c->eip = 0x60dd26u; recomp_jump(c, 0x60dd2bu); return;
}
__attribute__((noinline)) void fn_0060dd2b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0060dd2b MOV EDX,dword ptr [EDI] */
    {   /* 0060dd2d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060dd2f MOV ECX,EDI */
    {   /* 0060dd31 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60dd37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60dd31u; recomp_jump(c, 0x60dd37u); return;
}
__attribute__((noinline)) void fn_0060dd37(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060dd37 MOV ECX,EAX */
    {   /* 0060dd39 CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dd3eu);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60dd39u; recomp_jump(c, 0x60dd3eu); return;
}
__attribute__((noinline)) void fn_0060dd3e(X86 *RECOMP_CTX c) {
    {   /* 0060dd3e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060dd3f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x60dd3fu; recomp_jump(c, 0x60dd40u); return;
}
__attribute__((noinline)) void fn_0060dd40(X86 *RECOMP_CTX c) {
    {   /* 0060dd40 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060dd41 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060dd42 RET */
}
__attribute__((noinline)) void fn_0060dd50(X86 *RECOMP_CTX c) {
    {   /* 0060dd50 SUB ESP,0x10 */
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
    {   /* 0060dd53 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060dd54 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060dd56 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[0] = rd32(c->r[1]);  /* 0060dd59 MOV EAX,dword ptr [ECX] */
    {   /* 0060dd5b CALL dword ptr [EAX + 0x25c] */
        uint32_t t_ = rd32((c->r[0] + 0x25cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60dd61u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60dd5bu; recomp_jump(c, 0x60dd61u); return;
}
__attribute__((noinline)) void fn_0060dd61(X86 *RECOMP_CTX c) {
    {   /* 0060dd61 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60dd63u; recomp_jump(c, 0x60e1f3u); return; }  /* 0060dd63 JNE 0x60e1f3 */
    c->eip = 0x60dd63u; recomp_jump(c, 0x60dd69u); return;
}
__attribute__((noinline)) void fn_0060dd69(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060dd69 MOV ECX,ESI */
    {   /* 0060dd6b CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dd70u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60dd6bu; recomp_jump(c, 0x60dd70u); return;
}
__attribute__((noinline)) void fn_0060dd70(X86 *RECOMP_CTX c) {
    {   /* 0060dd70 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60dd72u; recomp_jump(c, 0x60e1f3u); return; }  /* 0060dd72 JE 0x60e1f3 */
    c->eip = 0x60dd72u; recomp_jump(c, 0x60dd78u); return;
}
__attribute__((noinline)) void fn_0060dd78(X86 *RECOMP_CTX c) {
    {   /* 0060dd78 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060dd79 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060dd7a MOV ECX,ESI */
    {   /* 0060dd7c CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dd81u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60dd7cu; recomp_jump(c, 0x60dd81u); return;
}
__attribute__((noinline)) void fn_0060dd81(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060dd81 MOV ECX,EAX */
    {   /* 0060dd83 CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dd88u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x60dd83u; recomp_jump(c, 0x60dd88u); return;
}
__attribute__((noinline)) void fn_0060dd88(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0060dd88 MOV EDI,dword ptr [ESI + 0x3c] */
    {   /* 0060dd8b CMP EAX,0x2 */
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
    wr8((c->r[4] + 0x14u), (uint8_t)((c->eflags_zf) ? 1u : 0u));  /* 0060dd8e SETE byte ptr [ESP + 0x14] */
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0060dd93 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0060dd97 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060dd98 MOV ECX,EDI */
    {   /* 0060dd9a CALL 0x5e8b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dd9fu);
        recomp_call(c, 0x5e8b60u);
    }
    c->eip = 0x60dd9au; recomp_jump(c, 0x60dd9fu); return;
}
__attribute__((noinline)) void fn_0060dd9f(X86 *RECOMP_CTX c) {
    {   /* 0060dd9f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060dda0 MOV ECX,EDI */
    {   /* 0060dda2 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060dda5 CALL 0x5d2770 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ddaau);
        recomp_call(c, 0x5d2770u);
    }
    c->eip = 0x60dda5u; recomp_jump(c, 0x60ddaau); return;
}
__attribute__((noinline)) void fn_0060ddaa(X86 *RECOMP_CTX c) {
    {   /* 0060ddaa CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ddafu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x60ddaau; recomp_jump(c, 0x60ddafu); return;
}
__attribute__((noinline)) void fn_0060ddaf(X86 *RECOMP_CTX c) {
    {   /* 0060ddaf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060ddb0 MOV ECX,EDI */
    {   /* 0060ddb2 CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ddb7u);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60ddb2u; recomp_jump(c, 0x60ddb7u); return;
}
__attribute__((noinline)) void fn_0060ddb7(X86 *RECOMP_CTX c) {
    {   /* 0060ddb7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ddb8 CALL 0x53b660 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ddbdu);
        recomp_call(c, 0x53b660u);
    }
    c->eip = 0x60ddb8u; recomp_jump(c, 0x60ddbdu); return;
}
__attribute__((noinline)) void fn_0060ddbd(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));  /* 0060ddbd FST float ptr [ESP + 0x1c] */
    {   /* 0060ddc1 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    {   /* 0060ddc7 ADD ESP,0x10 */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060ddca FNSTSW AX */
    {   /* 0060ddcc TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x60ddcfu; recomp_jump(c, 0x60ddd9u); return; }  /* 0060ddcf JP 0x60ddd9 */
    c->eip = 0x60ddcfu; recomp_jump(c, 0x60ddd1u); return;
}
__attribute__((noinline)) void fn_0060ddd1(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0060ddd1 MOV dword ptr [ESP + 0xc],0x0 */
    c->eip = 0x60ddd1u; recomp_jump(c, 0x60ddd9u); return;
}
__attribute__((noinline)) void fn_0060ddd9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0060ddd9 MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 0060dddc CMP EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x60dddfu; recomp_jump(c, 0x60dde6u); return; }  /* 0060dddf JE 0x60dde6 */
    c->eip = 0x60dddfu; recomp_jump(c, 0x60dde1u); return;
}
__attribute__((noinline)) void fn_0060dde1(X86 *RECOMP_CTX c) {
    {   /* 0060dde1 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x60dde4u; recomp_jump(c, 0x60de12u); return; }  /* 0060dde4 JNE 0x60de12 */
    c->eip = 0x60dde4u; recomp_jump(c, 0x60dde6u); return;
}
__attribute__((noinline)) void fn_0060dde6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[6] + 0x158u))) & 0xffu);  /* 0060dde6 MOV CL,byte ptr [ESI + 0x158] */
    {   /* 0060ddec TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ddeeu; recomp_jump(c, 0x60de04u); return; }  /* 0060ddee JE 0x60de04 */
    c->eip = 0x60ddeeu; recomp_jump(c, 0x60ddf0u); return;
}
__attribute__((noinline)) void fn_0060ddf0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[6] + 0x159u))) & 0xffu);  /* 0060ddf0 MOV CL,byte ptr [ESI + 0x159] */
    {   /* 0060ddf6 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60ddf8u; recomp_jump(c, 0x60de04u); return; }  /* 0060ddf8 JNE 0x60de04 */
    c->eip = 0x60ddf8u; recomp_jump(c, 0x60ddfau); return;
}
__attribute__((noinline)) void fn_0060ddfa(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[6] + 0x15bu))) & 0xffu);  /* 0060ddfa MOV CL,byte ptr [ESI + 0x15b] */
    {   /* 0060de00 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60de02u; recomp_jump(c, 0x60de12u); return; }  /* 0060de02 JE 0x60de12 */
    c->eip = 0x60de02u; recomp_jump(c, 0x60de04u); return;
}
__attribute__((noinline)) void fn_0060de04(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9fb0fcu);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0060de0e FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x60de0eu; recomp_jump(c, 0x60de12u); return;
}
__attribute__((noinline)) void fn_0060de12(X86 *RECOMP_CTX c) {
    {   /* 0060de12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60de14u; recomp_jump(c, 0x60de20u); return; }  /* 0060de14 JE 0x60de20 */
    c->eip = 0x60de14u; recomp_jump(c, 0x60de16u); return;
}
__attribute__((noinline)) void fn_0060de16(X86 *RECOMP_CTX c) {
    {   /* 0060de16 CMP EAX,0x1 */
        uint32_t a_ = c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60de19u; recomp_jump(c, 0x60de20u); return; }  /* 0060de19 JE 0x60de20 */
    c->eip = 0x60de19u; recomp_jump(c, 0x60de1bu); return;
}
__attribute__((noinline)) void fn_0060de1b(X86 *RECOMP_CTX c) {
    {   /* 0060de1b CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x60de1eu; recomp_jump(c, 0x60de38u); return; }  /* 0060de1e JNE 0x60de38 */
    c->eip = 0x60de1eu; recomp_jump(c, 0x60de20u); return;
}
__attribute__((noinline)) void fn_0060de20(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[6] + 0x15au))) & 0xffu);  /* 0060de20 MOV CL,byte ptr [ESI + 0x15a] */
    {   /* 0060de26 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60de28u; recomp_jump(c, 0x60de38u); return; }  /* 0060de28 JE 0x60de38 */
    c->eip = 0x60de28u; recomp_jump(c, 0x60de2au); return;
}
__attribute__((noinline)) void fn_0060de2a(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa0f95cu);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0060de34 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x60de34u; recomp_jump(c, 0x60de38u); return;
}
__attribute__((noinline)) void fn_0060de38(X86 *RECOMP_CTX c) {
    {   /* 0060de38 CMP dword ptr [ESI + 0x74],0x2 */
        uint32_t ad_ = (c->r[6] + 0x74u);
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
    if (!c->eflags_zf) { c->eip = 0x60de3cu; recomp_jump(c, 0x60de4cu); return; }  /* 0060de3c JNE 0x60de4c */
    c->eip = 0x60de3cu; recomp_jump(c, 0x60de3eu); return;
}
__attribute__((noinline)) void fn_0060de3e(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9edc00u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0060de48 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x60de48u; recomp_jump(c, 0x60de4cu); return;
}
__attribute__((noinline)) void fn_0060de4c(X86 *RECOMP_CTX c) {
    {   /* 0060de4c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60de4eu; recomp_jump(c, 0x60de5au); return; }  /* 0060de4e JE 0x60de5a */
    c->eip = 0x60de4eu; recomp_jump(c, 0x60de50u); return;
}
__attribute__((noinline)) void fn_0060de50(X86 *RECOMP_CTX c) {
    {   /* 0060de50 CMP EAX,0x1 */
        uint32_t a_ = c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60de53u; recomp_jump(c, 0x60de5au); return; }  /* 0060de53 JE 0x60de5a */
    c->eip = 0x60de53u; recomp_jump(c, 0x60de55u); return;
}
__attribute__((noinline)) void fn_0060de55(X86 *RECOMP_CTX c) {
    {   /* 0060de55 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x60de58u; recomp_jump(c, 0x60de8eu); return; }  /* 0060de58 JNE 0x60de8e */
    c->eip = 0x60de58u; recomp_jump(c, 0x60de5au); return;
}
__attribute__((noinline)) void fn_0060de5a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060de5a MOV ECX,ESI */
    {   /* 0060de5c CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60de61u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60de5cu; recomp_jump(c, 0x60de61u); return;
}
__attribute__((noinline)) void fn_0060de61(X86 *RECOMP_CTX c) {
    {   /* 0060de61 CMP EAX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[0], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60de67u; recomp_jump(c, 0x60de8eu); return; }  /* 0060de67 JE 0x60de8e */
    c->eip = 0x60de67u; recomp_jump(c, 0x60de69u); return;
}
__attribute__((noinline)) void fn_0060de69(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060de69 MOV ECX,ESI */
    {   /* 0060de6b CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60de70u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60de6bu; recomp_jump(c, 0x60de70u); return;
}
__attribute__((noinline)) void fn_0060de70(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0060de70 MOV EDX,dword ptr [EAX] */
    {   /* 0060de72 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0060de74 MOV ECX,EAX */
    {   /* 0060de76 CALL dword ptr [EDX + 0x334] */
        uint32_t t_ = rd32((c->r[2] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x60de7cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60de76u; recomp_jump(c, 0x60de7cu); return;
}
__attribute__((noinline)) void fn_0060de7c(X86 *RECOMP_CTX c) {
    {   /* 0060de7c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60de7eu; recomp_jump(c, 0x60de8eu); return; }  /* 0060de7e JNE 0x60de8e */
    c->eip = 0x60de7eu; recomp_jump(c, 0x60de80u); return;
}
__attribute__((noinline)) void fn_0060de80(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0060de80 FLD float ptr [ESP + 0xc] */
    {   /* 0060de84 FSUB float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0060de8a FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x60de8au; recomp_jump(c, 0x60de8eu); return;
}
__attribute__((noinline)) void fn_0060de8e(X86 *RECOMP_CTX c) {
    {   /* 0060de8e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060de90 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60de95u);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x60de90u; recomp_jump(c, 0x60de95u); return;
}
__attribute__((noinline)) void fn_0060de95(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0060de95 CDQ */
    c->r[1] = 0x64u;  /* 0060de96 MOV ECX,0x64 */
    {   /* 0060de9b IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x60de9bu);
        if (reob_fault) return;
    }
    {   /* 0060de9d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0060dea0 MOV dword ptr [ESP + 0x10],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060dea4 FILD dword ptr [ESP + 0x10] */
    {   /* 0060dea8 FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060deac FNSTSW AX */
    {   /* 0060deae TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x60deb1u; recomp_jump(c, 0x60e18au); return; }  /* 0060deb1 JP 0x60e18a */
    c->eip = 0x60deb1u; recomp_jump(c, 0x60deb7u); return;
}
__attribute__((noinline)) void fn_0060deb7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060deb7 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060deba CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60debfu);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x60debau; recomp_jump(c, 0x60debfu); return;
}
__attribute__((noinline)) void fn_0060debf(X86 *RECOMP_CTX c) {
    {   /* 0060debf CMP EAX,0x2 */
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
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0060dec2 SETE DL */
    c->r[1] = c->r[6];  /* 0060dec5 MOV ECX,ESI */
    wr8((c->r[4] + 0x18u), (uint8_t)((uint8_t)c->r[2]));  /* 0060dec7 MOV byte ptr [ESP + 0x18],DL */
    {   /* 0060decb CALL 0x6061f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ded0u);
        recomp_call(c, 0x6061f0u);
    }
    c->eip = 0x60decbu; recomp_jump(c, 0x60ded0u); return;
}
__attribute__((noinline)) void fn_0060ded0(X86 *RECOMP_CTX c) {
    {   /* 0060ded0 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0060ded4 MOV ECX,ESI */
    {   /* 0060ded6 CALL 0x603820 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dedbu);
        recomp_call(c, 0x603820u);
    }
    c->eip = 0x60ded6u; recomp_jump(c, 0x60dedbu); return;
}
__attribute__((noinline)) void fn_0060dedb(X86 *RECOMP_CTX c) {
    {   /* 0060dedb FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x159u))) & 0xffu);  /* 0060dedf MOV AL,byte ptr [ESI + 0x159] */
    {   /* 0060dee5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60dee7u; recomp_jump(c, 0x60def7u); return; }  /* 0060dee7 JNE 0x60def7 */
    c->eip = 0x60dee7u; recomp_jump(c, 0x60dee9u); return;
}
__attribute__((noinline)) void fn_0060dee9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x15au))) & 0xffu);  /* 0060dee9 MOV AL,byte ptr [ESI + 0x15a] */
    {   /* 0060deef TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60def1u; recomp_jump(c, 0x60def7u); return; }  /* 0060def1 JNE 0x60def7 */
    c->eip = 0x60def1u; recomp_jump(c, 0x60def3u); return;
}
__attribute__((noinline)) void fn_0060def3(X86 *RECOMP_CTX c) {
    {   /* 0060def3 XOR DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] ^ (uint8_t)c->r[2]) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60def5u; recomp_jump(c, 0x60def9u); return;  /* 0060def5 JMP 0x60def9 */
}
__attribute__((noinline)) void fn_0060def7(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0060def7 MOV DL,0x1 */
    c->eip = 0x60def7u; recomp_jump(c, 0x60def9u); return;
}
__attribute__((noinline)) void fn_0060def9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0060def9 MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 0060defc CMP EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x60deffu; recomp_jump(c, 0x60df0au); return; }  /* 0060deff JE 0x60df0a */
    c->eip = 0x60deffu; recomp_jump(c, 0x60df01u); return;
}
__attribute__((noinline)) void fn_0060df01(X86 *RECOMP_CTX c) {
    {   /* 0060df01 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x60df04u; recomp_jump(c, 0x60df0au); return; }  /* 0060df04 JE 0x60df0a */
    c->eip = 0x60df04u; recomp_jump(c, 0x60df06u); return;
}
__attribute__((noinline)) void fn_0060df06(X86 *RECOMP_CTX c) {
    {   /* 0060df06 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60df08u; recomp_jump(c, 0x60df0fu); return;  /* 0060df08 JMP 0x60df0f */
}
__attribute__((noinline)) void fn_0060df0a(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0060df0a MOV EAX,0x1 */
    c->eip = 0x60df0au; recomp_jump(c, 0x60df0fu); return;
}
__attribute__((noinline)) void fn_0060df0f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060df0f MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060df12 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16((c->r[6] + 0x192u))) & 0xffffu);  /* 0060df14 MOV DI,word ptr [ESI + 0x192] */
    {   /* 0060df1b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060df1c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0060df1d MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0060df21 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0060df22 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0060df26 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0060df27 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0060df2b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060df2c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060df2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060df2e CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60df33u);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60df2eu; recomp_jump(c, 0x60df33u); return;
}
__attribute__((noinline)) void fn_0060df33(X86 *RECOMP_CTX c) {
    {   /* 0060df33 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060df34 CALL 0x53b6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60df39u);
        recomp_call(c, 0x53b6f0u);
    }
    c->eip = 0x60df34u; recomp_jump(c, 0x60df39u); return;
}
__attribute__((noinline)) void fn_0060df39(X86 *RECOMP_CTX c) {
    {   /* 0060df39 ADD ESP,0x20 */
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
    c->r[3] = c->r[0];  /* 0060df3c MOV EBX,EAX */
    {   /* 0060df3e TEST BX,BX */
        uint32_t r_ = ((uint16_t)c->r[3] & (uint16_t)c->r[3]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060df41 MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x60df45u; recomp_jump(c, 0x60e1f1u); return; }  /* 0060df45 JE 0x60e1f1 */
    c->eip = 0x60df45u; recomp_jump(c, 0x60df4bu); return;
}
__attribute__((noinline)) void fn_0060df4b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060df4b MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0060df4e MOV EDX,dword ptr [ECX] */
    {   /* 0060df50 CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60df56u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60df50u; recomp_jump(c, 0x60df56u); return;
}
__attribute__((noinline)) void fn_0060df56(X86 *RECOMP_CTX c) {
    {   /* 0060df56 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60df58u; recomp_jump(c, 0x60e1f1u); return; }  /* 0060df58 JE 0x60e1f1 */
    c->eip = 0x60df58u; recomp_jump(c, 0x60df5eu); return;
}
__attribute__((noinline)) void fn_0060df5e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060df5e MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[0] = c->r[3];  /* 0060df61 MOV EAX,EBX */
    {   /* 0060df63 AND EAX,0xf */
        uint32_t r_ = (c->r[0] & 0xfu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060df66 SUB EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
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
    {   /* 0060df69 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = 0x3u;  /* 0060df6a MOV EDI,0x3 */
    if (c->eflags_zf) { c->eip = 0x60df6fu; recomp_jump(c, 0x60e02au); return; }  /* 0060df6f JE 0x60e02a */
    c->eip = 0x60df6fu; recomp_jump(c, 0x60df75u); return;
}
__attribute__((noinline)) void fn_0060df75(X86 *RECOMP_CTX c) {
    {   /* 0060df75 SUB EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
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
    if (c->eflags_zf) { c->eip = 0x60df78u; recomp_jump(c, 0x60dff9u); return; }  /* 0060df78 JE 0x60dff9 */
    c->eip = 0x60df78u; recomp_jump(c, 0x60df7au); return;
}
__attribute__((noinline)) void fn_0060df7a(X86 *RECOMP_CTX c) {
    {   /* 0060df7a SUB EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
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
    if (c->eflags_zf) { c->eip = 0x60df7du; recomp_jump(c, 0x60dfbbu); return; }  /* 0060df7d JE 0x60dfbb */
    c->eip = 0x60df7du; recomp_jump(c, 0x60df7fu); return;
}
__attribute__((noinline)) void fn_0060df7f(X86 *RECOMP_CTX c) {
    {   /* 0060df7f CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60df84u);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60df7fu; recomp_jump(c, 0x60df84u); return;
}
__attribute__((noinline)) void fn_0060df84(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060df84 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[5] = c->r[0];  /* 0060df87 MOV EBP,EAX */
    {   /* 0060df89 CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60df8eu);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60df89u; recomp_jump(c, 0x60df8eu); return;
}
__attribute__((noinline)) void fn_0060df8e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0060df8e MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32(c->r[5]);  /* 0060df92 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0060df95 MOV ECX,EBP */
    {   /* 0060df97 CALL dword ptr [EAX + 0xf4] */
        uint32_t t_ = rd32((c->r[0] + 0xf4u));
        c->r[4] -= 4; wr32(c->r[4], 0x60df9du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60df97u; recomp_jump(c, 0x60df9du); return;
}
__attribute__((noinline)) void fn_0060df9d(X86 *RECOMP_CTX c) {
    {   /* 0060df9d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0060df9e MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0060dfa2 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[1]);  /* 0060dfa5 MOV EDX,dword ptr [ECX] */
    {   /* 0060dfa7 CALL dword ptr [EDX + 0xf0] */
        uint32_t t_ = rd32((c->r[2] + 0xf0u));
        c->r[4] -= 4; wr32(c->r[4], 0x60dfadu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60dfa7u; recomp_jump(c, 0x60dfadu); return;
}
__attribute__((noinline)) void fn_0060dfad(X86 *RECOMP_CTX c) {
    {   /* 0060dfad PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060dfae FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060dfb1 CALL 0x53be80 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dfb6u);
        recomp_call(c, 0x53be80u);
    }
    c->eip = 0x60dfb1u; recomp_jump(c, 0x60dfb6u); return;
}
__attribute__((noinline)) void fn_0060dfb6(X86 *RECOMP_CTX c) {
    c->eip = 0x60dfb6u; recomp_jump(c, 0x60e066u); return;  /* 0060dfb6 JMP 0x60e066 */
}
__attribute__((noinline)) void fn_0060dfbb(X86 *RECOMP_CTX c) {
    c->r[7] = 0x6u;  /* 0060dfbb MOV EDI,0x6 */
    {   /* 0060dfc0 CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dfc5u);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60dfc0u; recomp_jump(c, 0x60dfc5u); return;
}
__attribute__((noinline)) void fn_0060dfc5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060dfc5 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[5] = c->r[0];  /* 0060dfc8 MOV EBP,EAX */
    {   /* 0060dfca CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dfcfu);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60dfcau; recomp_jump(c, 0x60dfcfu); return;
}
__attribute__((noinline)) void fn_0060dfcf(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0060dfcf MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32(c->r[5]);  /* 0060dfd3 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0060dfd6 MOV ECX,EBP */
    {   /* 0060dfd8 CALL dword ptr [EAX + 0xec] */
        uint32_t t_ = rd32((c->r[0] + 0xecu));
        c->r[4] -= 4; wr32(c->r[4], 0x60dfdeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60dfd8u; recomp_jump(c, 0x60dfdeu); return;
}
__attribute__((noinline)) void fn_0060dfde(X86 *RECOMP_CTX c) {
    {   /* 0060dfde PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0060dfdf MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0060dfe3 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[1]);  /* 0060dfe6 MOV EDX,dword ptr [ECX] */
    {   /* 0060dfe8 CALL dword ptr [EDX + 0xe8] */
        uint32_t t_ = rd32((c->r[2] + 0xe8u));
        c->r[4] -= 4; wr32(c->r[4], 0x60dfeeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60dfe8u; recomp_jump(c, 0x60dfeeu); return;
}
__attribute__((noinline)) void fn_0060dfee(X86 *RECOMP_CTX c) {
    {   /* 0060dfee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060dfef FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060dff2 CALL 0x53be80 */
        c->r[4] -= 4; wr32(c->r[4], 0x60dff7u);
        recomp_call(c, 0x53be80u);
    }
    c->eip = 0x60dff2u; recomp_jump(c, 0x60dff7u); return;
}
__attribute__((noinline)) void fn_0060dff7(X86 *RECOMP_CTX c) {
    c->eip = 0x60dff7u; recomp_jump(c, 0x60e066u); return;  /* 0060dff7 JMP 0x60e066 */
}
__attribute__((noinline)) void fn_0060dff9(X86 *RECOMP_CTX c) {
    c->r[7] = 0x5u;  /* 0060dff9 MOV EDI,0x5 */
    {   /* 0060dffe CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e003u);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60dffeu; recomp_jump(c, 0x60e003u); return;
}
__attribute__((noinline)) void fn_0060e003(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e003 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[5] = c->r[0];  /* 0060e006 MOV EBP,EAX */
    {   /* 0060e008 CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e00du);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60e008u; recomp_jump(c, 0x60e00du); return;
}
__attribute__((noinline)) void fn_0060e00d(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0060e00d MOV EBX,EAX */
    c->r[0] = rd32(c->r[5]);  /* 0060e00f MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0060e012 MOV ECX,EBP */
    {   /* 0060e014 CALL dword ptr [EAX + 0xec] */
        uint32_t t_ = rd32((c->r[0] + 0xecu));
        c->r[4] -= 4; wr32(c->r[4], 0x60e01au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e014u; recomp_jump(c, 0x60e01au); return;
}
__attribute__((noinline)) void fn_0060e01a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0060e01a MOV EDX,dword ptr [EBX] */
    {   /* 0060e01c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0060e01d MOV ECX,EBX */
    {   /* 0060e01f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060e022 CALL dword ptr [EDX + 0xe8] */
        uint32_t t_ = rd32((c->r[2] + 0xe8u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e028u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e022u; recomp_jump(c, 0x60e028u); return;
}
__attribute__((noinline)) void fn_0060e028(X86 *RECOMP_CTX c) {
    c->eip = 0x60e028u; recomp_jump(c, 0x60e059u); return;  /* 0060e028 JMP 0x60e059 */
}
__attribute__((noinline)) void fn_0060e02a(X86 *RECOMP_CTX c) {
    c->r[7] = 0x4u;  /* 0060e02a MOV EDI,0x4 */
    {   /* 0060e02f CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e034u);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60e02fu; recomp_jump(c, 0x60e034u); return;
}
__attribute__((noinline)) void fn_0060e034(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e034 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[5] = c->r[0];  /* 0060e037 MOV EBP,EAX */
    {   /* 0060e039 CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e03eu);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60e039u; recomp_jump(c, 0x60e03eu); return;
}
__attribute__((noinline)) void fn_0060e03e(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0060e03e MOV EBX,EAX */
    c->r[0] = rd32(c->r[5]);  /* 0060e040 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0060e043 MOV ECX,EBP */
    {   /* 0060e045 CALL dword ptr [EAX + 0xfc] */
        uint32_t t_ = rd32((c->r[0] + 0xfcu));
        c->r[4] -= 4; wr32(c->r[4], 0x60e04bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e045u; recomp_jump(c, 0x60e04bu); return;
}
__attribute__((noinline)) void fn_0060e04b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0060e04b MOV EDX,dword ptr [EBX] */
    {   /* 0060e04d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0060e04e MOV ECX,EBX */
    {   /* 0060e050 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060e053 CALL dword ptr [EDX + 0xf8] */
        uint32_t t_ = rd32((c->r[2] + 0xf8u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e059u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e053u; recomp_jump(c, 0x60e059u); return;
}
__attribute__((noinline)) void fn_0060e059(X86 *RECOMP_CTX c) {
    {   /* 0060e059 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e05a FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060e05d CALL 0x53be80 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e062u);
        recomp_call(c, 0x53be80u);
    }
    c->eip = 0x60e05du; recomp_jump(c, 0x60e062u); return;
}
__attribute__((noinline)) void fn_0060e062(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0060e062 MOV EBX,dword ptr [ESP + 0x1c] */
    c->eip = 0x60e062u; recomp_jump(c, 0x60e066u); return;
}
__attribute__((noinline)) void fn_0060e066(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e066 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e069 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060e06d ADD ESP,0x8 */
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
    {   /* 0060e070 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e072 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e074 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e075 CALL 0x5d3de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e07au);
        recomp_call(c, 0x5d3de0u);
    }
    c->eip = 0x60e075u; recomp_jump(c, 0x60e07au); return;
}
__attribute__((noinline)) void fn_0060e07a(X86 *RECOMP_CTX c) {
    {   /* 0060e07a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e07b CALL 0x5101f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e080u);
        recomp_call(c, 0x5101f0u);
    }
    c->eip = 0x60e07bu; recomp_jump(c, 0x60e080u); return;
}
__attribute__((noinline)) void fn_0060e080(X86 *RECOMP_CTX c) {
    {   /* 0060e080 ADD ESP,0x4 */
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
    {   /* 0060e083 CMP EAX,EDI */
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
    {   /* 0060e085 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x60e086u; recomp_jump(c, 0x60e138u); return; }  /* 0060e086 JNE 0x60e138 */
    c->eip = 0x60e086u; recomp_jump(c, 0x60e08cu); return;
}
__attribute__((noinline)) void fn_0060e08c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e08c MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e08f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e090 CALL 0x5d3f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e095u);
        recomp_call(c, 0x5d3f80u);
    }
    c->eip = 0x60e090u; recomp_jump(c, 0x60e095u); return;
}
__attribute__((noinline)) void fn_0060e095(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));  /* 0060e095 FST float ptr [ESP + 0x10] */
    {   /* 0060e099 FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060e09d FNSTSW AX */
    {   /* 0060e09f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e0a2u; recomp_jump(c, 0x60e0acu); return; }  /* 0060e0a2 JNE 0x60e0ac */
    c->eip = 0x60e0a2u; recomp_jump(c, 0x60e0a4u); return;
}
__attribute__((noinline)) void fn_0060e0a4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0060e0a4 MOV EAX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0060e0a8 MOV dword ptr [ESP + 0xc],EAX */
    c->eip = 0x60e0a8u; recomp_jump(c, 0x60e0acu); return;
}
__attribute__((noinline)) void fn_0060e0ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e0ac MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[1] + 0x58u));  /* 0060e0af MOV ECX,dword ptr [ECX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0060e0b2 MOV EDX,dword ptr [ECX] */
    {   /* 0060e0b4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e0b6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e0b7 CALL dword ptr [EDX + 0x2c0] */
        uint32_t t_ = rd32((c->r[2] + 0x2c0u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e0bdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e0b7u; recomp_jump(c, 0x60e0bdu); return;
}
__attribute__((noinline)) void fn_0060e0bd(X86 *RECOMP_CTX c) {
    {   /* 0060e0bd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e0bf CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e0c4u);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x60e0bfu; recomp_jump(c, 0x60e0c4u); return;
}
__attribute__((noinline)) void fn_0060e0c4(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0060e0c4 CDQ */
    c->r[1] = 0x64u;  /* 0060e0c5 MOV ECX,0x64 */
    {   /* 0060e0ca IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x60e0cau);
        if (reob_fault) return;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0060e0cc MOV AL,byte ptr [ESP + 0x18] */
    {   /* 0060e0d0 ADD ESP,0x4 */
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
    {   /* 0060e0d3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0060e0d5 MOV dword ptr [ESP + 0x18],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0060e0d9 FILD dword ptr [ESP + 0x18] */
    if (c->eflags_zf) { c->eip = 0x60e0ddu; recomp_jump(c, 0x60e0f3u); return; }  /* 0060e0dd JE 0x60e0f3 */
    c->eip = 0x60e0ddu; recomp_jump(c, 0x60e0dfu); return;
}
__attribute__((noinline)) void fn_0060e0df(X86 *RECOMP_CTX c) {
    {   /* 0060e0df FCOMP float ptr [0xadd710] */
        fcom(c, ST(c, 0), (double)rdf32(0xadd710u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060e0e5 FNSTSW AX */
    {   /* 0060e0e7 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e0eau; recomp_jump(c, 0x60e0f5u); return; }  /* 0060e0ea JNE 0x60e0f5 */
    c->eip = 0x60e0eau; recomp_jump(c, 0x60e0ecu); return;
}
__attribute__((noinline)) void fn_0060e0ec(X86 *RECOMP_CTX c) {
    c->r[0] = 0x200u;  /* 0060e0ec MOV EAX,0x200 */
    c->eip = 0x60e0f1u; recomp_jump(c, 0x60e0fau); return;  /* 0060e0f1 JMP 0x60e0fa */
}
__attribute__((noinline)) void fn_0060e0f3(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0060e0f3 FSTP ST0 */
    c->eip = 0x60e0f3u; recomp_jump(c, 0x60e0f5u); return;
}
__attribute__((noinline)) void fn_0060e0f5(X86 *RECOMP_CTX c) {
    c->r[0] = 0x100u;  /* 0060e0f5 MOV EAX,0x100 */
    c->eip = 0x60e0f5u; recomp_jump(c, 0x60e0fau); return;
}
__attribute__((noinline)) void fn_0060e0fa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x3cu));  /* 0060e0fa MOV EDX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[2] + 0x58u));  /* 0060e0fd MOV ECX,dword ptr [EDX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0060e100 MOV EDX,dword ptr [ECX] */
    {   /* 0060e102 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e104 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e105 CALL dword ptr [EDX + 0x2c0] */
        uint32_t t_ = rd32((c->r[2] + 0x2c0u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e10bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e105u; recomp_jump(c, 0x60e10bu); return;
}
__attribute__((noinline)) void fn_0060e10b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0060e10b MOV EAX,dword ptr [ESI + 0x44] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0060e10e MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0060e112 MOV EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[6] + 0xd8u), (uint32_t)(c->r[1]));  /* 0060e116 MOV dword ptr [ESI + 0xd8],ECX */
    {   /* 0060e11c PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e11e MOV ECX,ESI */
    wr32((c->r[6] + 0xd4u), (uint32_t)(c->r[0]));  /* 0060e120 MOV dword ptr [ESI + 0xd4],EAX */
    wr32((c->r[6] + 0xdcu), (uint32_t)(c->r[2]));  /* 0060e126 MOV dword ptr [ESI + 0xdc],EDX */
    {   /* 0060e12c CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e131u);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60e12cu; recomp_jump(c, 0x60e131u); return;
}
__attribute__((noinline)) void fn_0060e131(X86 *RECOMP_CTX c) {
    {   /* 0060e131 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060e132 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060e133 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060e134 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060e137 RET */
}
__attribute__((noinline)) void fn_0060e138(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae4148u)) & 0xffu);  /* 0060e138 MOV AL,byte ptr [0xae4148] */
    {   /* 0060e13d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e13fu; recomp_jump(c, 0x60e1f1u); return; }  /* 0060e13f JE 0x60e1f1 */
    c->eip = 0x60e13fu; recomp_jump(c, 0x60e145u); return;
}
__attribute__((noinline)) void fn_0060e145(X86 *RECOMP_CTX c) {
    {   /* 0060e145 TEST BL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e148u; recomp_jump(c, 0x60e151u); return; }  /* 0060e148 JE 0x60e151 */
    c->eip = 0x60e148u; recomp_jump(c, 0x60e14au); return;
}
__attribute__((noinline)) void fn_0060e14a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa24fccu;  /* 0060e14a MOV EAX,0xa24fcc */
    c->eip = 0x60e14fu; recomp_jump(c, 0x60e16cu); return;  /* 0060e14f JMP 0x60e16c */
}
__attribute__((noinline)) void fn_0060e151(X86 *RECOMP_CTX c) {
    {   /* 0060e151 TEST BL,0x8 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e154u; recomp_jump(c, 0x60e15du); return; }  /* 0060e154 JE 0x60e15d */
    c->eip = 0x60e154u; recomp_jump(c, 0x60e156u); return;
}
__attribute__((noinline)) void fn_0060e156(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa24fbcu;  /* 0060e156 MOV EAX,0xa24fbc */
    c->eip = 0x60e15bu; recomp_jump(c, 0x60e16cu); return;  /* 0060e15b JMP 0x60e16c */
}
__attribute__((noinline)) void fn_0060e15d(X86 *RECOMP_CTX c) {
    {   /* 0060e15d TEST BL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0xa2d72cu;  /* 0060e160 MOV EAX,0xa2d72c */
    if (!c->eflags_zf) { c->eip = 0x60e165u; recomp_jump(c, 0x60e16cu); return; }  /* 0060e165 JNE 0x60e16c */
    c->eip = 0x60e165u; recomp_jump(c, 0x60e167u); return;
}
__attribute__((noinline)) void fn_0060e167(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa2d224u;  /* 0060e167 MOV EAX,0xa2d224 */
    c->eip = 0x60e167u; recomp_jump(c, 0x60e16cu); return;
}
__attribute__((noinline)) void fn_0060e16c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e16c MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e16f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e170 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e175u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60e170u; recomp_jump(c, 0x60e175u); return;
}
__attribute__((noinline)) void fn_0060e175(X86 *RECOMP_CTX c) {
    {   /* 0060e175 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e176 PUSH 0xa2d6f0 */
        uint32_t v_ = 0xa2d6f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e17b CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e180u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x60e17bu; recomp_jump(c, 0x60e180u); return;
}
__attribute__((noinline)) void fn_0060e180(X86 *RECOMP_CTX c) {
    {   /* 0060e180 ADD ESP,0xc */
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
    {   /* 0060e183 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060e184 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060e185 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060e186 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060e189 RET */
}
__attribute__((noinline)) void fn_0060e18a(X86 *RECOMP_CTX c) {
    {   /* 0060e18a CMP dword ptr [ESI + 0x6c],0x1 */
        uint32_t ad_ = (c->r[6] + 0x6cu);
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
    if (c->eflags_zf) { c->eip = 0x60e18eu; recomp_jump(c, 0x60e1f1u); return; }  /* 0060e18e JE 0x60e1f1 */
    c->eip = 0x60e18eu; recomp_jump(c, 0x60e190u); return;
}
__attribute__((noinline)) void fn_0060e190(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e190 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e193 CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e198u);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60e193u; recomp_jump(c, 0x60e198u); return;
}
__attribute__((noinline)) void fn_0060e198(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e198 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[7] = c->r[0];  /* 0060e19b MOV EDI,EAX */
    {   /* 0060e19d CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e1a2u);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60e19du; recomp_jump(c, 0x60e1a2u); return;
}
__attribute__((noinline)) void fn_0060e1a2(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0060e1a2 MOV EBX,EAX */
    c->r[0] = rd32(c->r[7]);  /* 0060e1a4 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060e1a6 MOV ECX,EDI */
    {   /* 0060e1a8 CALL dword ptr [EAX + 0x104] */
        uint32_t t_ = rd32((c->r[0] + 0x104u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e1aeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e1a8u; recomp_jump(c, 0x60e1aeu); return;
}
__attribute__((noinline)) void fn_0060e1ae(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0060e1ae MOV EDX,dword ptr [EBX] */
    {   /* 0060e1b0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0060e1b1 MOV ECX,EBX */
    {   /* 0060e1b3 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060e1b6 CALL dword ptr [EDX + 0x100] */
        uint32_t t_ = rd32((c->r[2] + 0x100u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e1bcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e1b6u; recomp_jump(c, 0x60e1bcu); return;
}
__attribute__((noinline)) void fn_0060e1bc(X86 *RECOMP_CTX c) {
    {   /* 0060e1bc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e1bd FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060e1c0 CALL 0x53be80 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e1c5u);
        recomp_call(c, 0x53be80u);
    }
    c->eip = 0x60e1c0u; recomp_jump(c, 0x60e1c5u); return;
}
__attribute__((noinline)) void fn_0060e1c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0060e1c5 MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 0060e1c8 FSTP float ptr [ESI + 0xd8] */
        wrf32((c->r[6] + 0xd8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060e1ce ADD ESP,0x8 */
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
    c->r[1] = c->r[6];  /* 0060e1d1 MOV ECX,ESI */
    wr32((c->r[6] + 0xd4u), (uint32_t)(c->r[0]));  /* 0060e1d3 MOV dword ptr [ESI + 0xd4],EAX */
    wr32((c->r[6] + 0xdcu), (uint32_t)(0xbf800000u));  /* 0060e1d9 MOV dword ptr [ESI + 0xdc],0xbf800000 */
    {   /* 0060e1e3 CALL 0x604070 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e1e8u);
        recomp_call(c, 0x604070u);
    }
    c->eip = 0x60e1e3u; recomp_jump(c, 0x60e1e8u); return;
}
__attribute__((noinline)) void fn_0060e1e8(X86 *RECOMP_CTX c) {
    {   /* 0060e1e8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e1ea MOV ECX,ESI */
    {   /* 0060e1ec CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e1f1u);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60e1ecu; recomp_jump(c, 0x60e1f1u); return;
}
__attribute__((noinline)) void fn_0060e1f1(X86 *RECOMP_CTX c) {
    {   /* 0060e1f1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060e1f2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x60e1f2u; recomp_jump(c, 0x60e1f3u); return;
}
__attribute__((noinline)) void fn_0060e1f3(X86 *RECOMP_CTX c) {
    {   /* 0060e1f3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060e1f4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060e1f7 RET */
}
__attribute__((noinline)) void fn_0060e200(X86 *RECOMP_CTX c) {
    {   /* 0060e200 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060e201 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060e203 MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 0060e206 CMP EAX,0xe */
        uint32_t a_ = c->r[0], b_ = 0xeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e209u; recomp_jump(c, 0x60e2eau); return; }  /* 0060e209 JE 0x60e2ea */
    c->eip = 0x60e209u; recomp_jump(c, 0x60e20fu); return;
}
__attribute__((noinline)) void fn_0060e20f(X86 *RECOMP_CTX c) {
    {   /* 0060e20f CMP EAX,0x10 */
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
    if (c->eflags_zf) { c->eip = 0x60e212u; recomp_jump(c, 0x60e2eau); return; }  /* 0060e212 JE 0x60e2ea */
    c->eip = 0x60e212u; recomp_jump(c, 0x60e218u); return;
}
__attribute__((noinline)) void fn_0060e218(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e218 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[0] = rd32(c->r[1]);  /* 0060e21b MOV EAX,dword ptr [ECX] */
    {   /* 0060e21d CALL dword ptr [EAX + 0x25c] */
        uint32_t t_ = rd32((c->r[0] + 0x25cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60e223u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e21du; recomp_jump(c, 0x60e223u); return;
}
__attribute__((noinline)) void fn_0060e223(X86 *RECOMP_CTX c) {
    {   /* 0060e223 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e225u; recomp_jump(c, 0x60e2eau); return; }  /* 0060e225 JNE 0x60e2ea */
    c->eip = 0x60e225u; recomp_jump(c, 0x60e22bu); return;
}
__attribute__((noinline)) void fn_0060e22b(X86 *RECOMP_CTX c) {
    {   /* 0060e22b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e22d MOV ECX,ESI */
    {   /* 0060e22f CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e234u);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60e22fu; recomp_jump(c, 0x60e234u); return;
}
__attribute__((noinline)) void fn_0060e234(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x44u)));  /* 0060e234 FLD float ptr [ESI + 0x44] */
    {   /* 0060e237 FSUB float ptr [ESI + 0xec] */
        double v_ = (double)rdf32((c->r[6] + 0xecu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0060e23d FCOMP float ptr [ESI + 0xf0] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0xf0u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060e243 FNSTSW AX */
    {   /* 0060e245 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e248u; recomp_jump(c, 0x60e2a9u); return; }  /* 0060e248 JNE 0x60e2a9 */
    c->eip = 0x60e248u; recomp_jump(c, 0x60e24au); return;
}
__attribute__((noinline)) void fn_0060e24a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e24a MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e24d CALL 0x5d24e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e252u);
        recomp_call(c, 0x5d24e0u);
    }
    c->eip = 0x60e24du; recomp_jump(c, 0x60e252u); return;
}
__attribute__((noinline)) void fn_0060e252(X86 *RECOMP_CTX c) {
    {   /* 0060e252 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e254u; recomp_jump(c, 0x60e2a9u); return; }  /* 0060e254 JNE 0x60e2a9 */
    c->eip = 0x60e254u; recomp_jump(c, 0x60e256u); return;
}
__attribute__((noinline)) void fn_0060e256(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e256 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e259 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xd0u), (uint32_t)(0x101u));  /* 0060e25b MOV dword ptr [ESI + 0xd0],0x101 */
    {   /* 0060e265 CALL 0x5d3f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e26au);
        recomp_call(c, 0x5d3f80u);
    }
    c->eip = 0x60e265u; recomp_jump(c, 0x60e26au); return;
}
__attribute__((noinline)) void fn_0060e26a(X86 *RECOMP_CTX c) {
    {   /* 0060e26a FCOMP float ptr [0x9eb534] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb534u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060e270 FNSTSW AX */
    {   /* 0060e272 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e275u; recomp_jump(c, 0x60e292u); return; }  /* 0060e275 JNE 0x60e292 */
    c->eip = 0x60e275u; recomp_jump(c, 0x60e277u); return;
}
__attribute__((noinline)) void fn_0060e277(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e277 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e27a PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e27c CALL 0x5d3f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e281u);
        recomp_call(c, 0x5d3f80u);
    }
    c->eip = 0x60e27cu; recomp_jump(c, 0x60e281u); return;
}
__attribute__((noinline)) void fn_0060e281(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0060e281 MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 0060e284 FSTP float ptr [ESI + 0xf0] */
        wrf32((c->r[6] + 0xf0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[6] + 0xecu), (uint32_t)(c->r[1]));  /* 0060e28a MOV dword ptr [ESI + 0xec],ECX */
    c->eip = 0x60e290u; recomp_jump(c, 0x60e2c6u); return;  /* 0060e290 JMP 0x60e2c6 */
}
__attribute__((noinline)) void fn_0060e292(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0060e292 MOV ECX,dword ptr [ESI + 0x44] */
    fpush(c, (double)rdf32(0x9eb534u));  /* 0060e295 FLD float ptr [0x9eb534] */
    {   /* 0060e29b FSTP float ptr [ESI + 0xf0] */
        wrf32((c->r[6] + 0xf0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[6] + 0xecu), (uint32_t)(c->r[1]));  /* 0060e2a1 MOV dword ptr [ESI + 0xec],ECX */
    c->eip = 0x60e2a7u; recomp_jump(c, 0x60e2c6u); return;  /* 0060e2a7 JMP 0x60e2c6 */
}
__attribute__((noinline)) void fn_0060e2a9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x44u));  /* 0060e2a9 MOV EDX,dword ptr [ESI + 0x44] */
    wr32((c->r[6] + 0xd0u), (uint32_t)(0x201u));  /* 0060e2ac MOV dword ptr [ESI + 0xd0],0x201 */
    wr32((c->r[6] + 0xecu), (uint32_t)(c->r[2]));  /* 0060e2b6 MOV dword ptr [ESI + 0xec],EDX */
    wr32((c->r[6] + 0xf0u), (uint32_t)(0x0u));  /* 0060e2bc MOV dword ptr [ESI + 0xf0],0x0 */
    c->eip = 0x60e2bcu; recomp_jump(c, 0x60e2c6u); return;
}
__attribute__((noinline)) void fn_0060e2c6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xbf800000u;  /* 0060e2c6 MOV EAX,0xbf800000 */
    wr32((c->r[6] + 0xf4u), (uint32_t)(c->r[0]));  /* 0060e2cb MOV dword ptr [ESI + 0xf4],EAX */
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0060e2d1 MOV ECX,dword ptr [ESI + 0x44] */
    wr32((c->r[6] + 0xd4u), (uint32_t)(c->r[1]));  /* 0060e2d4 MOV dword ptr [ESI + 0xd4],ECX */
    wr32((c->r[6] + 0xd8u), (uint32_t)(0x40400000u));  /* 0060e2da MOV dword ptr [ESI + 0xd8],0x40400000 */
    wr32((c->r[6] + 0xdcu), (uint32_t)(c->r[0]));  /* 0060e2e4 MOV dword ptr [ESI + 0xdc],EAX */
    c->eip = 0x60e2e4u; recomp_jump(c, 0x60e2eau); return;
}
__attribute__((noinline)) void fn_0060e2ea(X86 *RECOMP_CTX c) {
    {   /* 0060e2ea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060e2eb RET */
}
__attribute__((noinline)) void fn_0060e2f0(X86 *RECOMP_CTX c) {
    {   /* 0060e2f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060e2f1 MOV ESI,ECX */
    {   /* 0060e2f3 CMP dword ptr [ESI + 0x6c],0x6 */
        uint32_t ad_ = (c->r[6] + 0x6cu);
        uint32_t a_ = rd32(ad_), b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e2f7u; recomp_jump(c, 0x60e376u); return; }  /* 0060e2f7 JNE 0x60e376 */
    c->eip = 0x60e2f7u; recomp_jump(c, 0x60e2f9u); return;
}
__attribute__((noinline)) void fn_0060e2f9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x44u)));  /* 0060e2f9 FLD float ptr [ESI + 0x44] */
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0060e2fc MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0060e2ff FSUB float ptr [ESI + 0xd4] */
        double v_ = (double)rdf32((c->r[6] + 0xd4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0060e305 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0x58u));  /* 0060e306 MOV EDI,dword ptr [EAX + 0x58] */
    {   /* 0060e309 FCOMP float ptr [ESI + 0xd8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0xd8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060e30f FNSTSW AX */
    {   /* 0060e311 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e314u; recomp_jump(c, 0x60e354u); return; }  /* 0060e314 JNE 0x60e354 */
    c->eip = 0x60e314u; recomp_jump(c, 0x60e316u); return;
}
__attribute__((noinline)) void fn_0060e316(X86 *RECOMP_CTX c) {
    {   /* 0060e316 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e318 CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e31du);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60e318u; recomp_jump(c, 0x60e31du); return;
}
__attribute__((noinline)) void fn_0060e31d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x12cu), (uint32_t)(0x0u));  /* 0060e31d MOV dword ptr [ESI + 0x12c],0x0 */
    c->r[2] = rd32(c->r[7]);  /* 0060e327 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060e329 MOV ECX,EDI */
    {   /* 0060e32b CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e331u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e32bu; recomp_jump(c, 0x60e331u); return;
}
__attribute__((noinline)) void fn_0060e331(X86 *RECOMP_CTX c) {
    {   /* 0060e331 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e333u; recomp_jump(c, 0x60e375u); return; }  /* 0060e333 JE 0x60e375 */
    c->eip = 0x60e333u; recomp_jump(c, 0x60e335u); return;
}
__attribute__((noinline)) void fn_0060e335(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0060e335 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060e337 MOV ECX,EDI */
    {   /* 0060e339 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e33fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e339u; recomp_jump(c, 0x60e33fu); return;
}
__attribute__((noinline)) void fn_0060e33f(X86 *RECOMP_CTX c) {
    {   /* 0060e33f CMP byte ptr [EAX + 0x20],0xc */
        uint32_t ad_ = (c->r[0] + 0x20u);
        uint32_t a_ = rd8(ad_), b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e343u; recomp_jump(c, 0x60e375u); return; }  /* 0060e343 JE 0x60e375 */
    c->eip = 0x60e343u; recomp_jump(c, 0x60e345u); return;
}
__attribute__((noinline)) void fn_0060e345(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0060e345 MOV EDX,dword ptr [EDI] */
    {   /* 0060e347 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060e349 MOV ECX,EDI */
    {   /* 0060e34b CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e351u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e34bu; recomp_jump(c, 0x60e351u); return;
}
__attribute__((noinline)) void fn_0060e351(X86 *RECOMP_CTX c) {
    {   /* 0060e351 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060e352 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060e353 RET */
}
__attribute__((noinline)) void fn_0060e354(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0060e354 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060e356 MOV ECX,EDI */
    {   /* 0060e358 CALL dword ptr [EAX + 0x180] */
        uint32_t t_ = rd32((c->r[0] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e35eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e358u; recomp_jump(c, 0x60e35eu); return;
}
__attribute__((noinline)) void fn_0060e35e(X86 *RECOMP_CTX c) {
    {   /* 0060e35e CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x60e360u; recomp_jump(c, 0x60e375u); return; }  /* 0060e360 JNE 0x60e375 */
    c->eip = 0x60e360u; recomp_jump(c, 0x60e362u); return;
}
__attribute__((noinline)) void fn_0060e362(X86 *RECOMP_CTX c) {
    {   /* 0060e362 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e364 MOV ECX,ESI */
    {   /* 0060e366 CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e36bu);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60e366u; recomp_jump(c, 0x60e36bu); return;
}
__attribute__((noinline)) void fn_0060e36b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x12cu), (uint32_t)(0x0u));  /* 0060e36b MOV dword ptr [ESI + 0x12c],0x0 */
    c->eip = 0x60e36bu; recomp_jump(c, 0x60e375u); return;
}
__attribute__((noinline)) void fn_0060e375(X86 *RECOMP_CTX c) {
    {   /* 0060e375 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x60e375u; recomp_jump(c, 0x60e376u); return;
}
__attribute__((noinline)) void fn_0060e376(X86 *RECOMP_CTX c) {
    {   /* 0060e376 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060e377 RET */
}
__attribute__((noinline)) void fn_0060e380(X86 *RECOMP_CTX c) {
    {   /* 0060e380 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e381 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060e382 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e384 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e387 CALL 0x5d2350 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e38cu);
        recomp_call(c, 0x5d2350u);
    }
    c->eip = 0x60e387u; recomp_jump(c, 0x60e38cu); return;
}
__attribute__((noinline)) void fn_0060e38c(X86 *RECOMP_CTX c) {
    {   /* 0060e38c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0060e38e MOV BL,byte ptr [ESP + 0x14] */
    if (c->eflags_zf) { c->eip = 0x60e392u; recomp_jump(c, 0x60e398u); return; }  /* 0060e392 JE 0x60e398 */
    c->eip = 0x60e392u; recomp_jump(c, 0x60e394u); return;
}
__attribute__((noinline)) void fn_0060e394(X86 *RECOMP_CTX c) {
    {   /* 0060e394 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60e396u; recomp_jump(c, 0x60e3d2u); return;  /* 0060e396 JMP 0x60e3d2 */
}
__attribute__((noinline)) void fn_0060e398(X86 *RECOMP_CTX c) {
    {   /* 0060e398 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e39au; recomp_jump(c, 0x60e3d8u); return; }  /* 0060e39a JNE 0x60e3d8 */
    c->eip = 0x60e39au; recomp_jump(c, 0x60e39cu); return;
}
__attribute__((noinline)) void fn_0060e39c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0060e39c MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 0060e39f CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e3a2u; recomp_jump(c, 0x60e474u); return; }  /* 0060e3a2 JE 0x60e474 */
    c->eip = 0x60e3a2u; recomp_jump(c, 0x60e3a8u); return;
}
__attribute__((noinline)) void fn_0060e3a8(X86 *RECOMP_CTX c) {
    {   /* 0060e3a8 CMP EAX,0xc */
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
    if (c->eflags_zf) { c->eip = 0x60e3abu; recomp_jump(c, 0x60e474u); return; }  /* 0060e3ab JE 0x60e474 */
    c->eip = 0x60e3abu; recomp_jump(c, 0x60e3b1u); return;
}
__attribute__((noinline)) void fn_0060e3b1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060e3b1 MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 0060e3b4 CMP EAX,0x8 */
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
    if (c->eflags_zf) { c->eip = 0x60e3b7u; recomp_jump(c, 0x60e474u); return; }  /* 0060e3b7 JE 0x60e474 */
    c->eip = 0x60e3b7u; recomp_jump(c, 0x60e3bdu); return;
}
__attribute__((noinline)) void fn_0060e3bd(X86 *RECOMP_CTX c) {
    {   /* 0060e3bd CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e3c0u; recomp_jump(c, 0x60e474u); return; }  /* 0060e3c0 JE 0x60e474 */
    c->eip = 0x60e3c0u; recomp_jump(c, 0x60e3c6u); return;
}
__attribute__((noinline)) void fn_0060e3c6(X86 *RECOMP_CTX c) {
    {   /* 0060e3c6 CMP EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e3c9u; recomp_jump(c, 0x60e474u); return; }  /* 0060e3c9 JE 0x60e474 */
    c->eip = 0x60e3c9u; recomp_jump(c, 0x60e3cfu); return;
}
__attribute__((noinline)) void fn_0060e3cf(X86 *RECOMP_CTX c) {
    {   /* 0060e3cf CMP EAX,0x6 */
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
    c->eip = 0x60e3cfu; recomp_jump(c, 0x60e3d2u); return;
}
__attribute__((noinline)) void fn_0060e3d2(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x60e3d2u; recomp_jump(c, 0x60e474u); return; }  /* 0060e3d2 JE 0x60e474 */
    c->eip = 0x60e3d2u; recomp_jump(c, 0x60e3d8u); return;
}
__attribute__((noinline)) void fn_0060e3d8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0060e3d8 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0060e3db PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0060e3dc MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0060e3e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e3e2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e3e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e3e4 CALL 0x6021c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e3e9u);
        recomp_call(c, 0x6021c0u);
    }
    c->eip = 0x60e3e4u; recomp_jump(c, 0x60e3e9u); return;
}
__attribute__((noinline)) void fn_0060e3e9(X86 *RECOMP_CTX c) {
    {   /* 0060e3e9 FCOMP float ptr [0xa0e974] */
        fcom(c, ST(c, 0), (double)rdf32(0xa0e974u));
        fdrop(c);
    }
    {   /* 0060e3ef ADD ESP,0xc */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060e3f2 FNSTSW AX */
    {   /* 0060e3f4 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x60e3f7u; recomp_jump(c, 0x60e3fdu); return; }  /* 0060e3f7 JNP 0x60e3fd */
    c->eip = 0x60e3f7u; recomp_jump(c, 0x60e3f9u); return;
}
__attribute__((noinline)) void fn_0060e3f9(X86 *RECOMP_CTX c) {
    {   /* 0060e3f9 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e3fbu; recomp_jump(c, 0x60e473u); return; }  /* 0060e3fb JE 0x60e473 */
    c->eip = 0x60e3fbu; recomp_jump(c, 0x60e3fdu); return;
}
__attribute__((noinline)) void fn_0060e3fd(X86 *RECOMP_CTX c) {
    {   /* 0060e3fd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0060e3fe MOV EDI,dword ptr [ESI + 0x3c] */
    c->r[3] = rd32(c->r[7]);  /* 0060e401 MOV EBX,dword ptr [EDI] */
    {   /* 0060e403 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e405 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e407 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e409 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e40b MOV ECX,ESI */
    {   /* 0060e40d CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e412u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60e40du; recomp_jump(c, 0x60e412u); return;
}
__attribute__((noinline)) void fn_0060e412(X86 *RECOMP_CTX c) {
    {   /* 0060e412 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060e413 MOV ECX,EDI */
    {   /* 0060e415 CALL dword ptr [EBX + 0x318] */
        uint32_t t_ = rd32((c->r[3] + 0x318u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e41bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e415u; recomp_jump(c, 0x60e41bu); return;
}
__attribute__((noinline)) void fn_0060e41b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e41b MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e41e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e420 PUSH 0xab5a5c */
        uint32_t v_ = 0xab5a5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e425 PUSH 0xab0394 */
        uint32_t v_ = 0xab0394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e42a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e42c CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e431u);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x60e42cu; recomp_jump(c, 0x60e431u); return;
}
__attribute__((noinline)) void fn_0060e431(X86 *RECOMP_CTX c) {
    {   /* 0060e431 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e432 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x60e437u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x60e432u; recomp_jump(c, 0x60e437u); return;
}
__attribute__((noinline)) void fn_0060e437(X86 *RECOMP_CTX c) {
    {   /* 0060e437 ADD ESP,0x14 */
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
    {   /* 0060e43a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060e43c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x60e43du; recomp_jump(c, 0x60e473u); return; }  /* 0060e43d JE 0x60e473 */
    c->eip = 0x60e43du; recomp_jump(c, 0x60e43fu); return;
}
__attribute__((noinline)) void fn_0060e43f(X86 *RECOMP_CTX c) {
    {   /* 0060e43f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0060e440 MOV ECX,EAX */
    {   /* 0060e442 CALL 0x6160c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e447u);
        recomp_call(c, 0x6160c0u);
    }
    c->eip = 0x60e442u; recomp_jump(c, 0x60e447u); return;
}
__attribute__((noinline)) void fn_0060e447(X86 *RECOMP_CTX c) {
    {   /* 0060e447 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e449 MOV ECX,ESI */
    wr32((c->r[6] + 0x12cu), (uint32_t)(c->r[5]));  /* 0060e44b MOV dword ptr [ESI + 0x12c],EBP */
    {   /* 0060e451 CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e456u);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60e451u; recomp_jump(c, 0x60e456u); return;
}
__attribute__((noinline)) void fn_0060e456(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0060e456 MOV EAX,dword ptr [ESI + 0x44] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0060e459 MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[6] + 0xd4u), (uint32_t)(c->r[0]));  /* 0060e45d MOV dword ptr [ESI + 0xd4],EAX */
    wr32((c->r[6] + 0xd8u), (uint32_t)(c->r[1]));  /* 0060e463 MOV dword ptr [ESI + 0xd8],ECX */
    wr32((c->r[6] + 0xdcu), (uint32_t)(0xbf800000u));  /* 0060e469 MOV dword ptr [ESI + 0xdc],0xbf800000 */
    c->eip = 0x60e469u; recomp_jump(c, 0x60e473u); return;
}
__attribute__((noinline)) void fn_0060e473(X86 *RECOMP_CTX c) {
    {   /* 0060e473 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x60e473u; recomp_jump(c, 0x60e474u); return;
}
__attribute__((noinline)) void fn_0060e474(X86 *RECOMP_CTX c) {
    {   /* 0060e474 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060e475 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0060e476 RET 0xc */
}
__attribute__((noinline)) void fn_0060e480(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0060e480 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0060e484 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 0060e488 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e48a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e48b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e48c CALL 0x60e380 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e491u);
        recomp_call(c, 0x60e380u);
    }
    c->eip = 0x60e48cu; recomp_jump(c, 0x60e491u); return;
}
__attribute__((noinline)) void fn_0060e491(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0060e491 RET 0x8 */
}
__attribute__((noinline)) void fn_0060e4a0(X86 *RECOMP_CTX c) {
    {   /* 0060e4a0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0060e4a1 MOV EDI,ECX */
    {   /* 0060e4a3 CMP dword ptr [EDI + 0x6c],0x9 */
        uint32_t ad_ = (c->r[7] + 0x6cu);
        uint32_t a_ = rd32(ad_), b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e4a7u; recomp_jump(c, 0x60e563u); return; }  /* 0060e4a7 JNE 0x60e563 */
    c->eip = 0x60e4a7u; recomp_jump(c, 0x60e4adu); return;
}
__attribute__((noinline)) void fn_0060e4ad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x3cu));  /* 0060e4ad MOV EAX,dword ptr [EDI + 0x3c] */
    {   /* 0060e4b0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e4b1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x58u));  /* 0060e4b2 MOV ESI,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[6]);  /* 0060e4b5 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060e4b7 MOV ECX,ESI */
    {   /* 0060e4b9 CALL dword ptr [EDX + 0x180] */
        uint32_t t_ = rd32((c->r[2] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e4bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e4b9u; recomp_jump(c, 0x60e4bfu); return;
}
__attribute__((noinline)) void fn_0060e4bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0060e4bf MOV ECX,dword ptr [EDI + 0x3c] */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[0] + 0x20u))) & 0xffu);  /* 0060e4c2 MOV BL,byte ptr [EAX + 0x20] */
    c->r[0] = rd32(c->r[1]);  /* 0060e4c5 MOV EAX,dword ptr [ECX] */
    {   /* 0060e4c7 CALL dword ptr [EAX + 0x380] */
        uint32_t t_ = rd32((c->r[0] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e4cdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e4c7u; recomp_jump(c, 0x60e4cdu); return;
}
__attribute__((noinline)) void fn_0060e4cd(X86 *RECOMP_CTX c) {
    {   /* 0060e4cd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e4cfu; recomp_jump(c, 0x60e524u); return; }  /* 0060e4cf JE 0x60e524 */
    c->eip = 0x60e4cfu; recomp_jump(c, 0x60e4d1u); return;
}
__attribute__((noinline)) void fn_0060e4d1(X86 *RECOMP_CTX c) {
    {   /* 0060e4d1 CMP BL,0x16 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x16u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e4d4u; recomp_jump(c, 0x60e561u); return; }  /* 0060e4d4 JE 0x60e561 */
    c->eip = 0x60e4d4u; recomp_jump(c, 0x60e4dau); return;
}
__attribute__((noinline)) void fn_0060e4da(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060e4da MOV EDX,dword ptr [ESI] */
    c->r[7] = rd32((c->r[7] + 0x3cu));  /* 0060e4dc MOV EDI,dword ptr [EDI + 0x3c] */
    c->r[1] = c->r[6];  /* 0060e4df MOV ECX,ESI */
    {   /* 0060e4e1 CALL dword ptr [EDX + 0x180] */
        uint32_t t_ = rd32((c->r[2] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e4e7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e4e1u; recomp_jump(c, 0x60e4e7u); return;
}
__attribute__((noinline)) void fn_0060e4e7(X86 *RECOMP_CTX c) {
    {   /* 0060e4e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e4e9u; recomp_jump(c, 0x60e4f1u); return; }  /* 0060e4e9 JE 0x60e4f1 */
    c->eip = 0x60e4e9u; recomp_jump(c, 0x60e4ebu); return;
}
__attribute__((noinline)) void fn_0060e4eb(X86 *RECOMP_CTX c) {
    {   /* 0060e4eb CMP byte ptr [EAX + 0x20],0x17 */
        uint32_t ad_ = (c->r[0] + 0x20u);
        uint32_t a_ = rd8(ad_), b_ = 0x17u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e4efu; recomp_jump(c, 0x60e561u); return; }  /* 0060e4ef JE 0x60e561 */
    c->eip = 0x60e4efu; recomp_jump(c, 0x60e4f1u); return;
}
__attribute__((noinline)) void fn_0060e4f1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0060e4f1 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060e4f3 MOV ECX,EDI */
    {   /* 0060e4f5 CALL dword ptr [EAX + 0x380] */
        uint32_t t_ = rd32((c->r[0] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e4fbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e4f5u; recomp_jump(c, 0x60e4fbu); return;
}
__attribute__((noinline)) void fn_0060e4fb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060e4fb MOV ECX,EAX */
    {   /* 0060e4fd CALL 0x5ddbb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e502u);
        recomp_call(c, 0x5ddbb0u);
    }
    c->eip = 0x60e4fdu; recomp_jump(c, 0x60e502u); return;
}
__attribute__((noinline)) void fn_0060e502(X86 *RECOMP_CTX c) {
    {   /* 0060e502 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e504u; recomp_jump(c, 0x60e517u); return; }  /* 0060e504 JNE 0x60e517 */
    c->eip = 0x60e504u; recomp_jump(c, 0x60e506u); return;
}
__attribute__((noinline)) void fn_0060e506(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0060e506 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060e508 MOV ECX,EDI */
    {   /* 0060e50a CALL dword ptr [EDX + 0x380] */
        uint32_t t_ = rd32((c->r[2] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e510u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e50au; recomp_jump(c, 0x60e510u); return;
}
__attribute__((noinline)) void fn_0060e510(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060e510 MOV ECX,EAX */
    {   /* 0060e512 CALL 0x5e41c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e517u);
        recomp_call(c, 0x5e41c0u);
    }
    c->eip = 0x60e512u; recomp_jump(c, 0x60e517u); return;
}
__attribute__((noinline)) void fn_0060e517(X86 *RECOMP_CTX c) {
L_0060e517: ;
    c->r[0] = rd32(c->r[7]);  /* 0060e517 MOV EAX,dword ptr [EDI] */
L_0060e519: ;
    {   /* 0060e519 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
L_0060e51a: ;
    {   /* 0060e51a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
L_0060e51b: ;
    c->r[1] = c->r[7];  /* 0060e51b MOV ECX,EDI */
L_0060e51d: ;
    {   /* 0060e51d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
L_0060e51e: ;
    {   /* 0060e51e JMP dword ptr [EAX + 0x230] */
        uint32_t t_ = rd32((c->r[0] + 0x230u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0060e524(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060e524 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060e526 MOV ECX,ESI */
    {   /* 0060e528 CALL dword ptr [EDX + 0x180] */
        uint32_t t_ = rd32((c->r[2] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e52eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e528u; recomp_jump(c, 0x60e52eu); return;
}
__attribute__((noinline)) void fn_0060e52e(X86 *RECOMP_CTX c) {
    {   /* 0060e52e CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x60e530u; recomp_jump(c, 0x60e53eu); return; }  /* 0060e530 JE 0x60e53e */
    c->eip = 0x60e530u; recomp_jump(c, 0x60e532u); return;
}
__attribute__((noinline)) void fn_0060e532(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0060e532 MOV EAX,dword ptr [ESI] */
    {   /* 0060e534 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e536 MOV ECX,ESI */
    {   /* 0060e538 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e53eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e538u; recomp_jump(c, 0x60e53eu); return;
}
__attribute__((noinline)) void fn_0060e53e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x70u));  /* 0060e53e MOV ECX,dword ptr [EDI + 0x70] */
    c->r[0] = 0xdu;  /* 0060e541 MOV EAX,0xd */
    {   /* 0060e546 CMP ECX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x60e548u; recomp_jump(c, 0x60e554u); return; }  /* 0060e548 JE 0x60e554 */
    c->eip = 0x60e548u; recomp_jump(c, 0x60e54au); return;
}
__attribute__((noinline)) void fn_0060e54a(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x188u), (uint32_t)(0xbf800000u));  /* 0060e54a MOV dword ptr [EDI + 0x188],0xbf800000 */
    c->eip = 0x60e54au; recomp_jump(c, 0x60e554u); return;
}
__attribute__((noinline)) void fn_0060e554(X86 *RECOMP_CTX c) {
    {   /* 0060e554 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060e555 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[7] + 0x70u), (uint32_t)(c->r[0]));  /* 0060e556 MOV dword ptr [EDI + 0x70],EAX */
    c->r[1] = c->r[7];  /* 0060e559 MOV ECX,EDI */
    {   /* 0060e55b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x60e55cu; recomp_jump(c, 0x60e200u); return;  /* 0060e55c JMP 0x60e200 */
}
__attribute__((noinline)) void fn_0060e561(X86 *RECOMP_CTX c) {
    {   /* 0060e561 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060e562 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x60e562u; recomp_jump(c, 0x60e563u); return;
}
__attribute__((noinline)) void fn_0060e563(X86 *RECOMP_CTX c) {
    {   /* 0060e563 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060e564 RET */
}
__attribute__((noinline)) void fn_0060e570(X86 *RECOMP_CTX c) {
    {   /* 0060e570 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0060e571 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0060e575 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060e577 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060e578 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x60e57au; recomp_jump(c, 0x60e670u); return; }  /* 0060e57a JE 0x60e670 */
    c->eip = 0x60e57au; recomp_jump(c, 0x60e580u); return;
}
__attribute__((noinline)) void fn_0060e580(X86 *RECOMP_CTX c) {
    {   /* 0060e580 CMP dword ptr [ESI + 0x70],0x8 */
        uint32_t ad_ = (c->r[6] + 0x70u);
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e584u; recomp_jump(c, 0x60e670u); return; }  /* 0060e584 JE 0x60e670 */
    c->eip = 0x60e584u; recomp_jump(c, 0x60e58au); return;
}
__attribute__((noinline)) void fn_0060e58a(X86 *RECOMP_CTX c) {
    {   /* 0060e58a CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e58fu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60e58au; recomp_jump(c, 0x60e58fu); return;
}
__attribute__((noinline)) void fn_0060e58f(X86 *RECOMP_CTX c) {
    {   /* 0060e58f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e591u; recomp_jump(c, 0x60e62fu); return; }  /* 0060e591 JE 0x60e62f */
    c->eip = 0x60e591u; recomp_jump(c, 0x60e597u); return;
}
__attribute__((noinline)) void fn_0060e597(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e597 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e59a CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e59fu);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60e59au; recomp_jump(c, 0x60e59fu); return;
}
__attribute__((noinline)) void fn_0060e59f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0060e59f MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0060e5a1 MOV ECX,EAX */
    {   /* 0060e5a3 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e5a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e5a3u; recomp_jump(c, 0x60e5a9u); return;
}
__attribute__((noinline)) void fn_0060e5a9(X86 *RECOMP_CTX c) {
    {   /* 0060e5a9 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060e5af FNSTSW AX */
    {   /* 0060e5b1 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e5b4u; recomp_jump(c, 0x60e62fu); return; }  /* 0060e5b4 JNE 0x60e62f */
    c->eip = 0x60e5b4u; recomp_jump(c, 0x60e5b6u); return;
}
__attribute__((noinline)) void fn_0060e5b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e5b6 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e5b9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e5ba CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e5bfu);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60e5bau; recomp_jump(c, 0x60e5bfu); return;
}
__attribute__((noinline)) void fn_0060e5bf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060e5bf MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 0060e5c1 MOV EDI,EAX */
    {   /* 0060e5c3 CALL 0x6061f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e5c8u);
        recomp_call(c, 0x6061f0u);
    }
    c->eip = 0x60e5c3u; recomp_jump(c, 0x60e5c8u); return;
}
__attribute__((noinline)) void fn_0060e5c8(X86 *RECOMP_CTX c) {
    {   /* 0060e5c8 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[7]);  /* 0060e5cc MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060e5ce MOV ECX,EDI */
    {   /* 0060e5d0 CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e5d6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e5d0u; recomp_jump(c, 0x60e5d6u); return;
}
__attribute__((noinline)) void fn_0060e5d6(X86 *RECOMP_CTX c) {
    {   /* 0060e5d6 FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    {   /* 0060e5da POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060e5db FNSTSW AX */
    {   /* 0060e5dd TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e5e0u; recomp_jump(c, 0x60e604u); return; }  /* 0060e5e0 JNE 0x60e604 */
    c->eip = 0x60e5e0u; recomp_jump(c, 0x60e5e2u); return;
}
__attribute__((noinline)) void fn_0060e5e2(X86 *RECOMP_CTX c) {
    {   /* 0060e5e2 CMP EBX,dword ptr [ESI + 0x94] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[6] + 0x94u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e5e8u; recomp_jump(c, 0x60e62fu); return; }  /* 0060e5e8 JE 0x60e62f */
    c->eip = 0x60e5e8u; recomp_jump(c, 0x60e5eau); return;
}
__attribute__((noinline)) void fn_0060e5ea(X86 *RECOMP_CTX c) {
    {   /* 0060e5ea CMP EBX,dword ptr [ESI + 0x98] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[6] + 0x98u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e5f0u; recomp_jump(c, 0x60e62fu); return; }  /* 0060e5f0 JE 0x60e62f */
    c->eip = 0x60e5f0u; recomp_jump(c, 0x60e5f2u); return;
}
__attribute__((noinline)) void fn_0060e5f2(X86 *RECOMP_CTX c) {
    {   /* 0060e5f2 CMP EBX,dword ptr [ESI + 0x9c] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[6] + 0x9cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e5f8u; recomp_jump(c, 0x60e62fu); return; }  /* 0060e5f8 JE 0x60e62f */
    c->eip = 0x60e5f8u; recomp_jump(c, 0x60e5fau); return;
}
__attribute__((noinline)) void fn_0060e5fa(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x1adu))) & 0xffu);  /* 0060e5fa MOV AL,byte ptr [ESI + 0x1ad] */
    {   /* 0060e600 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e602u; recomp_jump(c, 0x60e670u); return; }  /* 0060e602 JNE 0x60e670 */
    c->eip = 0x60e602u; recomp_jump(c, 0x60e604u); return;
}
__attribute__((noinline)) void fn_0060e604(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e604 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e607 CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e60cu);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60e607u; recomp_jump(c, 0x60e60cu); return;
}
__attribute__((noinline)) void fn_0060e60c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0060e60c MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0060e60e MOV ECX,EAX */
    {   /* 0060e610 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e616u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e610u; recomp_jump(c, 0x60e616u); return;
}
__attribute__((noinline)) void fn_0060e616(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadd804u);  /* 0060e616 MOV EAX,dword ptr [0xadd804] */
    {   /* 0060e61b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e61c FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060e61f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e620 MOV ECX,ESI */
    {   /* 0060e622 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e627u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60e622u; recomp_jump(c, 0x60e627u); return;
}
__attribute__((noinline)) void fn_0060e627(X86 *RECOMP_CTX c) {
    {   /* 0060e627 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e628 MOV ECX,ESI */
    {   /* 0060e62a CALL 0x60da40 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e62fu);
        recomp_call(c, 0x60da40u);
    }
    c->eip = 0x60e62au; recomp_jump(c, 0x60e62fu); return;
}
__attribute__((noinline)) void fn_0060e62f(X86 *RECOMP_CTX c) {
    {   /* 0060e62f CMP dword ptr [ESI + 0x70],0x8 */
        uint32_t ad_ = (c->r[6] + 0x70u);
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x8cu), (uint32_t)(c->r[3]));  /* 0060e633 MOV dword ptr [ESI + 0x8c],EBX */
    if (c->eflags_zf) { c->eip = 0x60e639u; recomp_jump(c, 0x60e669u); return; }  /* 0060e639 JE 0x60e669 */
    c->eip = 0x60e639u; recomp_jump(c, 0x60e63bu); return;
}
__attribute__((noinline)) void fn_0060e63b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae4148u)) & 0xffu);  /* 0060e63b MOV AL,byte ptr [0xae4148] */
    {   /* 0060e640 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e642u; recomp_jump(c, 0x60e65fu); return; }  /* 0060e642 JE 0x60e65f */
    c->eip = 0x60e642u; recomp_jump(c, 0x60e644u); return;
}
__attribute__((noinline)) void fn_0060e644(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e644 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e647 PUSH 0xa2ca10 */
        uint32_t v_ = 0xa2ca10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e64c CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e651u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60e64cu; recomp_jump(c, 0x60e651u); return;
}
__attribute__((noinline)) void fn_0060e651(X86 *RECOMP_CTX c) {
    {   /* 0060e651 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e652 PUSH 0xa2c9f8 */
        uint32_t v_ = 0xa2c9f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e657 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e65cu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x60e657u; recomp_jump(c, 0x60e65cu); return;
}
__attribute__((noinline)) void fn_0060e65c(X86 *RECOMP_CTX c) {
    {   /* 0060e65c ADD ESP,0xc */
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
    c->eip = 0x60e65cu; recomp_jump(c, 0x60e65fu); return;
}
__attribute__((noinline)) void fn_0060e65f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x188u), (uint32_t)(0xbf800000u));  /* 0060e65f MOV dword ptr [ESI + 0x188],0xbf800000 */
    c->eip = 0x60e65fu; recomp_jump(c, 0x60e669u); return;
}
__attribute__((noinline)) void fn_0060e669(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x70u), (uint32_t)(0x8u));  /* 0060e669 MOV dword ptr [ESI + 0x70],0x8 */
    c->eip = 0x60e669u; recomp_jump(c, 0x60e670u); return;
}
__attribute__((noinline)) void fn_0060e670(X86 *RECOMP_CTX c) {
    {   /* 0060e670 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060e671 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060e672 RET 0x4 */
}
__attribute__((noinline)) void fn_0060e680(X86 *RECOMP_CTX c) {
    {   /* 0060e680 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e681 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060e682 MOV ESI,ECX */
    {   /* 0060e684 CMP dword ptr [ESI + 0x70],0x8 */
        uint32_t ad_ = (c->r[6] + 0x70u);
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e688u; recomp_jump(c, 0x60e814u); return; }  /* 0060e688 JNE 0x60e814 */
    c->eip = 0x60e688u; recomp_jump(c, 0x60e68eu); return;
}
__attribute__((noinline)) void fn_0060e68e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e68e MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e691 CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e696u);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60e691u; recomp_jump(c, 0x60e696u); return;
}
__attribute__((noinline)) void fn_0060e696(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0060e696 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0060e698 MOV ECX,EAX */
    {   /* 0060e69a CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e6a0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e69au; recomp_jump(c, 0x60e6a0u); return;
}
__attribute__((noinline)) void fn_0060e6a0(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));  /* 0060e6a0 FST float ptr [ESP + 0x4] */
    {   /* 0060e6a4 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060e6aa FNSTSW AX */
    {   /* 0060e6ac TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e6afu; recomp_jump(c, 0x60e6c6u); return; }  /* 0060e6af JNE 0x60e6c6 */
    c->eip = 0x60e6afu; recomp_jump(c, 0x60e6b1u); return;
}
__attribute__((noinline)) void fn_0060e6b1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060e6b1 MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 0060e6b4 CMP EAX,0xe */
        uint32_t a_ = c->r[0], b_ = 0xeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e6b7u; recomp_jump(c, 0x60e814u); return; }  /* 0060e6b7 JE 0x60e814 */
    c->eip = 0x60e6b7u; recomp_jump(c, 0x60e6bdu); return;
}
__attribute__((noinline)) void fn_0060e6bd(X86 *RECOMP_CTX c) {
    {   /* 0060e6bd CMP EAX,0x10 */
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
    if (c->eflags_zf) { c->eip = 0x60e6c0u; recomp_jump(c, 0x60e814u); return; }  /* 0060e6c0 JE 0x60e814 */
    c->eip = 0x60e6c0u; recomp_jump(c, 0x60e6c6u); return;
}
__attribute__((noinline)) void fn_0060e6c6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e6c6 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[0] = rd32(c->r[1]);  /* 0060e6c9 MOV EAX,dword ptr [ECX] */
    {   /* 0060e6cb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e6cd CALL dword ptr [EAX + 0x164] */
        uint32_t t_ = rd32((c->r[0] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e6d3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e6cdu; recomp_jump(c, 0x60e6d3u); return;
}
__attribute__((noinline)) void fn_0060e6d3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060e6d3 MOV ECX,EAX */
    {   /* 0060e6d5 CALL 0x469eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e6dau);
        recomp_call(c, 0x469eb0u);
    }
    c->eip = 0x60e6d5u; recomp_jump(c, 0x60e6dau); return;
}
__attribute__((noinline)) void fn_0060e6da(X86 *RECOMP_CTX c) {
    {   /* 0060e6da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e6db CALL 0x510660 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e6e0u);
        recomp_call(c, 0x510660u);
    }
    c->eip = 0x60e6dbu; recomp_jump(c, 0x60e6e0u); return;
}
__attribute__((noinline)) void fn_0060e6e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8cu));  /* 0060e6e0 MOV ECX,dword ptr [ESI + 0x8c] */
    {   /* 0060e6e6 ADD ESP,0x4 */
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
    {   /* 0060e6e9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0060e6eb MOV DL,AL */
    if (c->eflags_zf) { c->eip = 0x60e6edu; recomp_jump(c, 0x60e7deu); return; }  /* 0060e6ed JE 0x60e7de */
    c->eip = 0x60e6edu; recomp_jump(c, 0x60e6f3u); return;
}
__attribute__((noinline)) void fn_0060e6f3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x44u)));  /* 0060e6f3 FLD float ptr [ESI + 0x44] */
    {   /* 0060e6f6 FSUB float ptr [ESI + 0x104] */
        double v_ = (double)rdf32((c->r[6] + 0x104u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0060e6fc FCOMP float ptr [ESI + 0x108] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x108u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060e702 FNSTSW AX */
    {   /* 0060e704 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e707u; recomp_jump(c, 0x60e814u); return; }  /* 0060e707 JNE 0x60e814 */
    c->eip = 0x60e707u; recomp_jump(c, 0x60e70du); return;
}
__attribute__((noinline)) void fn_0060e70d(X86 *RECOMP_CTX c) {
    {   /* 0060e70d TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e70fu; recomp_jump(c, 0x60e814u); return; }  /* 0060e70f JNE 0x60e814 */
    c->eip = 0x60e70fu; recomp_jump(c, 0x60e715u); return;
}
__attribute__((noinline)) void fn_0060e715(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0060e715 FLD float ptr [ESP + 0x4] */
    {   /* 0060e719 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060e71f FNSTSW AX */
    {   /* 0060e721 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e724u; recomp_jump(c, 0x60e759u); return; }  /* 0060e724 JNE 0x60e759 */
    c->eip = 0x60e724u; recomp_jump(c, 0x60e726u); return;
}
__attribute__((noinline)) void fn_0060e726(X86 *RECOMP_CTX c) {
    {   /* 0060e726 CMP ECX,dword ptr [ESI + 0x94] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[6] + 0x94u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e72cu; recomp_jump(c, 0x60e759u); return; }  /* 0060e72c JE 0x60e759 */
    c->eip = 0x60e72cu; recomp_jump(c, 0x60e72eu); return;
}
__attribute__((noinline)) void fn_0060e72e(X86 *RECOMP_CTX c) {
    {   /* 0060e72e CMP ECX,dword ptr [ESI + 0x98] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[6] + 0x98u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e734u; recomp_jump(c, 0x60e759u); return; }  /* 0060e734 JE 0x60e759 */
    c->eip = 0x60e734u; recomp_jump(c, 0x60e736u); return;
}
__attribute__((noinline)) void fn_0060e736(X86 *RECOMP_CTX c) {
    {   /* 0060e736 CMP ECX,dword ptr [ESI + 0x9c] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[6] + 0x9cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e73cu; recomp_jump(c, 0x60e759u); return; }  /* 0060e73c JE 0x60e759 */
    c->eip = 0x60e73cu; recomp_jump(c, 0x60e73eu); return;
}
__attribute__((noinline)) void fn_0060e73e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060e73e MOV ECX,ESI */
    {   /* 0060e740 CALL 0x6061f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e745u);
        recomp_call(c, 0x6061f0u);
    }
    c->eip = 0x60e740u; recomp_jump(c, 0x60e745u); return;
}
__attribute__((noinline)) void fn_0060e745(X86 *RECOMP_CTX c) {
    {   /* 0060e745 FCOMP float ptr [ESP + 0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060e749 FNSTSW AX */
    {   /* 0060e74b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x60e74eu; recomp_jump(c, 0x60e759u); return; }  /* 0060e74e JP 0x60e759 */
    c->eip = 0x60e74eu; recomp_jump(c, 0x60e750u); return;
}
__attribute__((noinline)) void fn_0060e750(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x1adu), (uint8_t)(0x1u));  /* 0060e750 MOV byte ptr [ESI + 0x1ad],0x1 */
    c->eip = 0x60e757u; recomp_jump(c, 0x60e778u); return;  /* 0060e757 JMP 0x60e778 */
}
__attribute__((noinline)) void fn_0060e759(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8cu));  /* 0060e759 MOV ECX,dword ptr [ESI + 0x8c] */
    {   /* 0060e75f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e761 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e762 MOV ECX,ESI */
    {   /* 0060e764 CALL 0x607eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e769u);
        recomp_call(c, 0x607eb0u);
    }
    c->eip = 0x60e764u; recomp_jump(c, 0x60e769u); return;
}
__attribute__((noinline)) void fn_0060e769(X86 *RECOMP_CTX c) {
    {   /* 0060e769 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[6] + 0x1adu), (uint8_t)(0x0u));  /* 0060e76b MOV byte ptr [ESI + 0x1ad],0x0 */
    if (c->eflags_zf) { c->eip = 0x60e772u; recomp_jump(c, 0x60e814u); return; }  /* 0060e772 JE 0x60e814 */
    c->eip = 0x60e772u; recomp_jump(c, 0x60e778u); return;
}
__attribute__((noinline)) void fn_0060e778(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadd7dcu));  /* 0060e778 FLD float ptr [0xadd7dc] */
    c->r[2] = rd32((c->r[6] + 0x44u));  /* 0060e77e MOV EDX,dword ptr [ESI + 0x44] */
    {   /* 0060e781 FSTP float ptr [ESI + 0x138] */
        wrf32((c->r[6] + 0x138u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[6] + 0x134u), (uint32_t)(c->r[2]));  /* 0060e787 MOV dword ptr [ESI + 0x134],EDX */
    c->r[0] = 0xbf800000u;  /* 0060e78d MOV EAX,0xbf800000 */
    wr32((c->r[6] + 0x13cu), (uint32_t)(c->r[0]));  /* 0060e792 MOV dword ptr [ESI + 0x13c],EAX */
    fpush(c, (double)rdf32(0xadd268u));  /* 0060e798 FLD float ptr [0xadd268] */
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0060e79e MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 0060e7a1 FSTP float ptr [ESI + 0x108] */
        wrf32((c->r[6] + 0x108u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[6] + 0x104u), (uint32_t)(c->r[1]));  /* 0060e7a7 MOV dword ptr [ESI + 0x104],ECX */
    wr32((c->r[6] + 0x10cu), (uint32_t)(c->r[0]));  /* 0060e7ad MOV dword ptr [ESI + 0x10c],EAX */
    c->r[2] = rd32((c->r[6] + 0x70u));  /* 0060e7b3 MOV EDX,dword ptr [ESI + 0x70] */
    c->r[1] = 0xdu;  /* 0060e7b6 MOV ECX,0xd */
    {   /* 0060e7bb CMP EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x8cu), (uint32_t)(0x0u));  /* 0060e7bd MOV dword ptr [ESI + 0x8c],0x0 */
    if (c->eflags_zf) { c->eip = 0x60e7c7u; recomp_jump(c, 0x60e808u); return; }  /* 0060e7c7 JE 0x60e808 */
    c->eip = 0x60e7c7u; recomp_jump(c, 0x60e7c9u); return;
}
__attribute__((noinline)) void fn_0060e7c9(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[1]));  /* 0060e7c9 MOV dword ptr [ESI + 0x70],ECX */
    c->r[1] = c->r[6];  /* 0060e7cc MOV ECX,ESI */
    {   /* 0060e7ce PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x188u), (uint32_t)(c->r[0]));  /* 0060e7d0 MOV dword ptr [ESI + 0x188],EAX */
    {   /* 0060e7d6 CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e7dbu);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60e7d6u; recomp_jump(c, 0x60e7dbu); return;
}
__attribute__((noinline)) void fn_0060e7db(X86 *RECOMP_CTX c) {
    {   /* 0060e7db POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060e7dc POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060e7dd RET */
}
__attribute__((noinline)) void fn_0060e7de(X86 *RECOMP_CTX c) {
    {   /* 0060e7de TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e7e0u; recomp_jump(c, 0x60e814u); return; }  /* 0060e7e0 JNE 0x60e814 */
    c->eip = 0x60e7e0u; recomp_jump(c, 0x60e7e2u); return;
}
__attribute__((noinline)) void fn_0060e7e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0060e7e2 MOV EAX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32((c->r[0] + 0x5cu));  /* 0060e7e5 MOV EDX,dword ptr [EAX + 0x5c] */
    c->r[1] = (c->r[0] + 0x5cu);  /* 0060e7e8 LEA ECX,dword ptr [EAX + 0x5c] */
    {   /* 0060e7eb CALL dword ptr [EDX + 0x30] */
        uint32_t t_ = rd32((c->r[2] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e7eeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e7ebu; recomp_jump(c, 0x60e7eeu); return;
}
__attribute__((noinline)) void fn_0060e7ee(X86 *RECOMP_CTX c) {
    {   /* 0060e7ee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e7f0u; recomp_jump(c, 0x60e814u); return; }  /* 0060e7f0 JNE 0x60e814 */
    c->eip = 0x60e7f0u; recomp_jump(c, 0x60e7f2u); return;
}
__attribute__((noinline)) void fn_0060e7f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0060e7f2 MOV EAX,dword ptr [ESI + 0x70] */
    c->r[1] = 0xdu;  /* 0060e7f5 MOV ECX,0xd */
    {   /* 0060e7fa CMP EAX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x60e7fcu; recomp_jump(c, 0x60e808u); return; }  /* 0060e7fc JE 0x60e808 */
    c->eip = 0x60e7fcu; recomp_jump(c, 0x60e7feu); return;
}
__attribute__((noinline)) void fn_0060e7fe(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x188u), (uint32_t)(0xbf800000u));  /* 0060e7fe MOV dword ptr [ESI + 0x188],0xbf800000 */
    c->eip = 0x60e7feu; recomp_jump(c, 0x60e808u); return;
}
__attribute__((noinline)) void fn_0060e808(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[1]));  /* 0060e808 MOV dword ptr [ESI + 0x70],ECX */
    c->r[1] = c->r[6];  /* 0060e80b MOV ECX,ESI */
    {   /* 0060e80d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e80f CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e814u);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60e80fu; recomp_jump(c, 0x60e814u); return;
}
__attribute__((noinline)) void fn_0060e814(X86 *RECOMP_CTX c) {
    {   /* 0060e814 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060e815 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060e816 RET */
}
__attribute__((noinline)) void fn_0060e820(X86 *RECOMP_CTX c) {
    {   /* 0060e820 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e821 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0060e822 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0060e826 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060e828 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060e82a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0060e82b MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x60e82du; recomp_jump(c, 0x60e875u); return; }  /* 0060e82d JE 0x60e875 */
    c->eip = 0x60e82du; recomp_jump(c, 0x60e82fu); return;
}
__attribute__((noinline)) void fn_0060e82f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0060e82f MOV ECX,dword ptr [ESI] */
    {   /* 0060e831 CALL 0x418af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e836u);
        recomp_call(c, 0x418af0u);
    }
    c->eip = 0x60e831u; recomp_jump(c, 0x60e836u); return;
}
__attribute__((noinline)) void fn_0060e836(X86 *RECOMP_CTX c) {
    {   /* 0060e836 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e838u; recomp_jump(c, 0x60e875u); return; }  /* 0060e838 JE 0x60e875 */
    c->eip = 0x60e838u; recomp_jump(c, 0x60e83au); return;
}
__attribute__((noinline)) void fn_0060e83a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0060e83a MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[7] + 0x3cu));  /* 0060e83c MOV EAX,dword ptr [EDI + 0x3c] */
    {   /* 0060e83f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x68u);  /* 0060e840 LEA ECX,dword ptr [EAX + 0x68] */
    {   /* 0060e843 CALL 0x68a550 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e848u);
        recomp_call(c, 0x68a550u);
    }
    c->eip = 0x60e843u; recomp_jump(c, 0x60e848u); return;
}
__attribute__((noinline)) void fn_0060e848(X86 *RECOMP_CTX c) {
    {   /* 0060e848 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e84au; recomp_jump(c, 0x60e875u); return; }  /* 0060e84a JNE 0x60e875 */
    c->eip = 0x60e84au; recomp_jump(c, 0x60e84cu); return;
}
__attribute__((noinline)) void fn_0060e84c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x3cu));  /* 0060e84c MOV EAX,dword ptr [EDI + 0x3c] */
    c->r[2] = rd32((c->r[0] + 0x5cu));  /* 0060e84f MOV EDX,dword ptr [EAX + 0x5c] */
    {   /* 0060e852 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e854 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x5cu);  /* 0060e856 LEA ECX,dword ptr [EAX + 0x5c] */
    c->r[0] = rd32(c->r[6]);  /* 0060e859 MOV EAX,dword ptr [ESI] */
    {   /* 0060e85b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e85d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e85e CALL dword ptr [EDX + 0x1c] */
        uint32_t t_ = rd32((c->r[2] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60e861u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e85eu; recomp_jump(c, 0x60e861u); return;
}
__attribute__((noinline)) void fn_0060e861(X86 *RECOMP_CTX c) {
    {   /* 0060e861 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e863u; recomp_jump(c, 0x60e875u); return; }  /* 0060e863 JE 0x60e875 */
    c->eip = 0x60e863u; recomp_jump(c, 0x60e865u); return;
}
__attribute__((noinline)) void fn_0060e865(X86 *RECOMP_CTX c) {
    {   /* 0060e865 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060e866 MOV ECX,EDI */
    {   /* 0060e868 CALL 0x60e570 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e86du);
        recomp_call(c, 0x60e570u);
    }
    c->eip = 0x60e868u; recomp_jump(c, 0x60e86du); return;
}
__attribute__((noinline)) void fn_0060e86d(X86 *RECOMP_CTX c) {
    {   /* 0060e86d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060e86e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0060e86f MOV AL,0x1 */
    {   /* 0060e871 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060e872 RET 0x4 */
}
__attribute__((noinline)) void fn_0060e875(X86 *RECOMP_CTX c) {
    {   /* 0060e875 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060e876 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0060e877 MOV AL,BL */
    {   /* 0060e879 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060e87a RET 0x4 */
}
__attribute__((noinline)) void fn_0060e880(X86 *RECOMP_CTX c) {
    {   /* 0060e880 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060e881 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 0060e883 MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 0060e886 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060e888 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060e88a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x60e88bu; recomp_jump(c, 0x60e8d6u); return; }  /* 0060e88b JE 0x60e8d6 */
    c->eip = 0x60e88bu; recomp_jump(c, 0x60e88du); return;
}
__attribute__((noinline)) void fn_0060e88d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0060e88d LEA ECX,dword ptr [ECX] */
    c->eip = 0x60e88du; recomp_jump(c, 0x60e890u); return;
}
__attribute__((noinline)) void fn_0060e890(X86 *RECOMP_CTX c) {
    {   /* 0060e890 CMP dword ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x60e893u; recomp_jump(c, 0x60e896u); return; }  /* 0060e893 JE 0x60e896 */
    c->eip = 0x60e893u; recomp_jump(c, 0x60e895u); return;
}
__attribute__((noinline)) void fn_0060e895(X86 *RECOMP_CTX c) {
    {   /* 0060e895 INC ECX */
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
    c->eip = 0x60e895u; recomp_jump(c, 0x60e896u); return;
}
__attribute__((noinline)) void fn_0060e896(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0060e896 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0060e899 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e89bu; recomp_jump(c, 0x60e890u); return; }  /* 0060e89b JNE 0x60e890 */
    c->eip = 0x60e89bu; recomp_jump(c, 0x60e89du); return;
}
__attribute__((noinline)) void fn_0060e89d(X86 *RECOMP_CTX c) {
    {   /* 0060e89d CMP ECX,0x1 */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x60e8a0u; recomp_jump(c, 0x60e8d6u); return; }  /* 0060e8a0 JBE 0x60e8d6 */
    c->eip = 0x60e8a0u; recomp_jump(c, 0x60e8a2u); return;
}
__attribute__((noinline)) void fn_0060e8a2(X86 *RECOMP_CTX c) {
    {   /* 0060e8a2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e8a3 MOV ECX,ESI */
    {   /* 0060e8a5 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e8aau);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60e8a5u; recomp_jump(c, 0x60e8aau); return;
}
__attribute__((noinline)) void fn_0060e8aa(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x40u));  /* 0060e8aa MOV EDI,dword ptr [ESI + 0x40] */
    {   /* 0060e8ad TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[0];  /* 0060e8af MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x60e8b1u; recomp_jump(c, 0x60e8c5u); return; }  /* 0060e8b1 JE 0x60e8c5 */
    c->eip = 0x60e8b1u; recomp_jump(c, 0x60e8b3u); return;
}
__attribute__((noinline)) void fn_0060e8b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0060e8b3 MOV EAX,dword ptr [EDI] */
    {   /* 0060e8b5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e8b7u; recomp_jump(c, 0x60e8c5u); return; }  /* 0060e8b7 JE 0x60e8c5 */
    c->eip = 0x60e8b7u; recomp_jump(c, 0x60e8b9u); return;
}
__attribute__((noinline)) void fn_0060e8b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0060e8b9 MOV EAX,dword ptr [EAX] */
    {   /* 0060e8bb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e8bc MOV ECX,ESI */
    {   /* 0060e8be CALL 0x604190 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e8c3u);
        recomp_call(c, 0x604190u);
    }
    c->eip = 0x60e8beu; recomp_jump(c, 0x60e8c3u); return;
}
__attribute__((noinline)) void fn_0060e8c3(X86 *RECOMP_CTX c) {
    c->eip = 0x60e8c3u; recomp_jump(c, 0x60e8b3u); return;  /* 0060e8c3 JMP 0x60e8b3 */
}
__attribute__((noinline)) void fn_0060e8c5(X86 *RECOMP_CTX c) {
    {   /* 0060e8c5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e8c7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e8c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e8cb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e8cd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e8ce MOV ECX,ESI */
    {   /* 0060e8d0 CALL 0x606500 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e8d5u);
        recomp_call(c, 0x606500u);
    }
    c->eip = 0x60e8d0u; recomp_jump(c, 0x60e8d5u); return;
}
__attribute__((noinline)) void fn_0060e8d5(X86 *RECOMP_CTX c) {
    {   /* 0060e8d5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x60e8d5u; recomp_jump(c, 0x60e8d6u); return;
}
__attribute__((noinline)) void fn_0060e8d6(X86 *RECOMP_CTX c) {
    {   /* 0060e8d6 CMP dword ptr [ESI + 0x6c],0x7 */
        uint32_t ad_ = (c->r[6] + 0x6cu);
        uint32_t a_ = rd32(ad_), b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e8dau; recomp_jump(c, 0x60e8feu); return; }  /* 0060e8da JNE 0x60e8fe */
    c->eip = 0x60e8dau; recomp_jump(c, 0x60e8dcu); return;
}
__attribute__((noinline)) void fn_0060e8dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e8dc MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[1] + 0x58u));  /* 0060e8df MOV ECX,dword ptr [ECX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0060e8e2 MOV EDX,dword ptr [ECX] */
    {   /* 0060e8e4 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e8eau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e8e4u; recomp_jump(c, 0x60e8eau); return;
}
__attribute__((noinline)) void fn_0060e8ea(X86 *RECOMP_CTX c) {
    {   /* 0060e8ea CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x60e8ecu; recomp_jump(c, 0x60e8feu); return; }  /* 0060e8ec JE 0x60e8fe */
    c->eip = 0x60e8ecu; recomp_jump(c, 0x60e8eeu); return;
}
__attribute__((noinline)) void fn_0060e8ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0060e8ee MOV EAX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0060e8f1 MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0060e8f4 MOV EDX,dword ptr [ECX] */
    {   /* 0060e8f6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e8f8 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e8feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e8f8u; recomp_jump(c, 0x60e8feu); return;
}
__attribute__((noinline)) void fn_0060e8fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0060e8fe MOV EAX,dword ptr [ESI + 0x70] */
    c->r[7] = 0x5u;  /* 0060e901 MOV EDI,0x5 */
    {   /* 0060e906 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x60e908u; recomp_jump(c, 0x60e938u); return; }  /* 0060e908 JE 0x60e938 */
    c->eip = 0x60e908u; recomp_jump(c, 0x60e90au); return;
}
__attribute__((noinline)) void fn_0060e90a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae4148u)) & 0xffu);  /* 0060e90a MOV AL,byte ptr [0xae4148] */
    {   /* 0060e90f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e911u; recomp_jump(c, 0x60e92eu); return; }  /* 0060e911 JE 0x60e92e */
    c->eip = 0x60e911u; recomp_jump(c, 0x60e913u); return;
}
__attribute__((noinline)) void fn_0060e913(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e913 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e916 PUSH 0xa2ca64 */
        uint32_t v_ = 0xa2ca64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e91b CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e920u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60e91bu; recomp_jump(c, 0x60e920u); return;
}
__attribute__((noinline)) void fn_0060e920(X86 *RECOMP_CTX c) {
    {   /* 0060e920 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e921 PUSH 0xa2c9f8 */
        uint32_t v_ = 0xa2c9f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e926 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e92bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x60e926u; recomp_jump(c, 0x60e92bu); return;
}
__attribute__((noinline)) void fn_0060e92b(X86 *RECOMP_CTX c) {
    {   /* 0060e92b ADD ESP,0xc */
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
    c->eip = 0x60e92bu; recomp_jump(c, 0x60e92eu); return;
}
__attribute__((noinline)) void fn_0060e92e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x188u), (uint32_t)(0xbf800000u));  /* 0060e92e MOV dword ptr [ESI + 0x188],0xbf800000 */
    c->eip = 0x60e92eu; recomp_jump(c, 0x60e938u); return;
}
__attribute__((noinline)) void fn_0060e938(X86 *RECOMP_CTX c) {
    {   /* 0060e938 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e93a MOV ECX,ESI */
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[7]));  /* 0060e93c MOV dword ptr [ESI + 0x70],EDI */
    {   /* 0060e93f CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e944u);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60e93fu; recomp_jump(c, 0x60e944u); return;
}
__attribute__((noinline)) void fn_0060e944(X86 *RECOMP_CTX c) {
    {   /* 0060e944 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = c->r[6];  /* 0060e945 MOV ECX,ESI */
    {   /* 0060e947 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x60e948u; recomp_jump(c, 0x605cc0u); return;  /* 0060e948 JMP 0x605cc0 */
}
__attribute__((noinline)) void fn_0060e950(X86 *RECOMP_CTX c) {
    {   /* 0060e950 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e951 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e952 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e953 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0060e954 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0060e958 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0060e95a MOV ESI,ECX */
    wr8((c->r[4] + 0xfu), (uint8_t)(0x0u));  /* 0060e95c MOV byte ptr [ESP + 0xf],0x0 */
    if (c->eflags_zf) { c->eip = 0x60e961u; recomp_jump(c, 0x60e9d5u); return; }  /* 0060e961 JE 0x60e9d5 */
    c->eip = 0x60e961u; recomp_jump(c, 0x60e963u); return;
}
__attribute__((noinline)) void fn_0060e963(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e963 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060e966 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060e967 CALL 0x5daee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e96cu);
        recomp_call(c, 0x5daee0u);
    }
    c->eip = 0x60e967u; recomp_jump(c, 0x60e96cu); return;
}
__attribute__((noinline)) void fn_0060e96c(X86 *RECOMP_CTX c) {
    {   /* 0060e96c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e96d MOV ECX,ESI */
    {   /* 0060e96f CALL 0x604190 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e974u);
        recomp_call(c, 0x604190u);
    }
    c->eip = 0x60e96fu; recomp_jump(c, 0x60e974u); return;
}
__attribute__((noinline)) void fn_0060e974(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 0060e974 MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 0060e977 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e979u; recomp_jump(c, 0x60e987u); return; }  /* 0060e979 JE 0x60e987 */
    c->eip = 0x60e979u; recomp_jump(c, 0x60e97bu); return;
}
__attribute__((noinline)) void fn_0060e97b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0060e97b MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0060e97e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e980u; recomp_jump(c, 0x60e98cu); return; }  /* 0060e980 JNE 0x60e98c */
    c->eip = 0x60e980u; recomp_jump(c, 0x60e982u); return;
}
__attribute__((noinline)) void fn_0060e982(X86 *RECOMP_CTX c) {
    {   /* 0060e982 CMP dword ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (!c->eflags_zf) { c->eip = 0x60e985u; recomp_jump(c, 0x60e98cu); return; }  /* 0060e985 JNE 0x60e98c */
    c->eip = 0x60e985u; recomp_jump(c, 0x60e987u); return;
}
__attribute__((noinline)) void fn_0060e987(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0xfu), (uint8_t)(0x1u));  /* 0060e987 MOV byte ptr [ESP + 0xf],0x1 */
    c->eip = 0x60e987u; recomp_jump(c, 0x60e98cu); return;
}
__attribute__((noinline)) void fn_0060e98c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060e98c MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 0060e98f CMP EAX,0x2 */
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
    c->r[5] = 0xdu;  /* 0060e992 MOV EBP,0xd */
    if (c->eflags_zf) { c->eip = 0x60e997u; recomp_jump(c, 0x60ea0bu); return; }  /* 0060e997 JE 0x60ea0b */
    c->eip = 0x60e997u; recomp_jump(c, 0x60e999u); return;
}
__attribute__((noinline)) void fn_0060e999(X86 *RECOMP_CTX c) {
    {   /* 0060e999 CMP EAX,0x3 */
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
    if (c->eflags_zf) { c->eip = 0x60e99cu; recomp_jump(c, 0x60ea0bu); return; }  /* 0060e99c JE 0x60ea0b */
    c->eip = 0x60e99cu; recomp_jump(c, 0x60e99eu); return;
}
__attribute__((noinline)) void fn_0060e99e(X86 *RECOMP_CTX c) {
    {   /* 0060e99e CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60e9a1u; recomp_jump(c, 0x60e9f2u); return; }  /* 0060e9a1 JNE 0x60e9f2 */
    c->eip = 0x60e9a1u; recomp_jump(c, 0x60e9a3u); return;
}
__attribute__((noinline)) void fn_0060e9a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060e9a3 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[7] = rd32((c->r[1] + 0x58u));  /* 0060e9a6 MOV EDI,dword ptr [ECX + 0x58] */
    c->r[2] = rd32(c->r[7]);  /* 0060e9a9 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060e9ab MOV ECX,EDI */
    {   /* 0060e9ad CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e9b3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e9adu; recomp_jump(c, 0x60e9b3u); return;
}
__attribute__((noinline)) void fn_0060e9b3(X86 *RECOMP_CTX c) {
    {   /* 0060e9b3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e9b5u; recomp_jump(c, 0x60ea12u); return; }  /* 0060e9b5 JE 0x60ea12 */
    c->eip = 0x60e9b5u; recomp_jump(c, 0x60e9b7u); return;
}
__attribute__((noinline)) void fn_0060e9b7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0060e9b7 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060e9b9 MOV ECX,EDI */
    {   /* 0060e9bb CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e9c1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e9bbu; recomp_jump(c, 0x60e9c1u); return;
}
__attribute__((noinline)) void fn_0060e9c1(X86 *RECOMP_CTX c) {
    {   /* 0060e9c1 CMP byte ptr [EAX + 0x20],0xc */
        uint32_t ad_ = (c->r[0] + 0x20u);
        uint32_t a_ = rd8(ad_), b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e9c5u; recomp_jump(c, 0x60ea12u); return; }  /* 0060e9c5 JE 0x60ea12 */
    c->eip = 0x60e9c5u; recomp_jump(c, 0x60e9c7u); return;
}
__attribute__((noinline)) void fn_0060e9c7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0060e9c7 MOV EDX,dword ptr [EDI] */
    {   /* 0060e9c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060e9cb MOV ECX,EDI */
    {   /* 0060e9cd CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x60e9d3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60e9cdu; recomp_jump(c, 0x60e9d3u); return;
}
__attribute__((noinline)) void fn_0060e9d3(X86 *RECOMP_CTX c) {
    c->eip = 0x60e9d3u; recomp_jump(c, 0x60ea12u); return;  /* 0060e9d3 JMP 0x60ea12 */
}
__attribute__((noinline)) void fn_0060e9d5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x40u));  /* 0060e9d5 MOV EDI,dword ptr [ESI + 0x40] */
    {   /* 0060e9d8 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e9dau; recomp_jump(c, 0x60e987u); return; }  /* 0060e9da JE 0x60e987 */
    c->eip = 0x60e9dau; recomp_jump(c, 0x60e9dcu); return;
}
__attribute__((noinline)) void fn_0060e9dc(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0060e9dc LEA ESP,dword ptr [ESP] */
    c->eip = 0x60e9dcu; recomp_jump(c, 0x60e9e0u); return;
}
__attribute__((noinline)) void fn_0060e9e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0060e9e0 MOV EAX,dword ptr [EDI] */
    {   /* 0060e9e2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60e9e4u; recomp_jump(c, 0x60e987u); return; }  /* 0060e9e4 JE 0x60e987 */
    c->eip = 0x60e9e4u; recomp_jump(c, 0x60e9e6u); return;
}
__attribute__((noinline)) void fn_0060e9e6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0060e9e6 MOV EAX,dword ptr [EAX] */
    {   /* 0060e9e8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e9e9 MOV ECX,ESI */
    {   /* 0060e9eb CALL 0x604190 */
        c->r[4] -= 4; wr32(c->r[4], 0x60e9f0u);
        recomp_call(c, 0x604190u);
    }
    c->eip = 0x60e9ebu; recomp_jump(c, 0x60e9f0u); return;
}
__attribute__((noinline)) void fn_0060e9f0(X86 *RECOMP_CTX c) {
    c->eip = 0x60e9f0u; recomp_jump(c, 0x60e9e0u); return;  /* 0060e9f0 JMP 0x60e9e0 */
}
__attribute__((noinline)) void fn_0060e9f2(X86 *RECOMP_CTX c) {
    {   /* 0060e9f2 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x60e9f5u; recomp_jump(c, 0x60ea24u); return; }  /* 0060e9f5 JNE 0x60ea24 */
    c->eip = 0x60e9f5u; recomp_jump(c, 0x60e9f7u); return;
}
__attribute__((noinline)) void fn_0060e9f7(X86 *RECOMP_CTX c) {
    {   /* 0060e9f7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060e9f9 MOV ECX,ESI */
    {   /* 0060e9fb CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ea00u);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60e9fbu; recomp_jump(c, 0x60ea00u); return;
}
__attribute__((noinline)) void fn_0060ea00(X86 *RECOMP_CTX c) {
    {   /* 0060ea00 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060ea02 MOV ECX,ESI */
    {   /* 0060ea04 CALL 0x601ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ea09u);
        recomp_call(c, 0x601ff0u);
    }
    c->eip = 0x60ea04u; recomp_jump(c, 0x60ea09u); return;
}
__attribute__((noinline)) void fn_0060ea09(X86 *RECOMP_CTX c) {
    c->eip = 0x60ea09u; recomp_jump(c, 0x60ea24u); return;  /* 0060ea09 JMP 0x60ea24 */
}
__attribute__((noinline)) void fn_0060ea0b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060ea0b MOV ECX,ESI */
    {   /* 0060ea0d CALL 0x604070 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ea12u);
        recomp_call(c, 0x604070u);
    }
    c->eip = 0x60ea0du; recomp_jump(c, 0x60ea12u); return;
}
__attribute__((noinline)) void fn_0060ea12(X86 *RECOMP_CTX c) {
    {   /* 0060ea12 CMP dword ptr [ESI + 0x70],EBP */
        uint32_t ad_ = (c->r[6] + 0x70u);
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
    if (c->eflags_zf) { c->eip = 0x60ea15u; recomp_jump(c, 0x60ea21u); return; }  /* 0060ea15 JE 0x60ea21 */
    c->eip = 0x60ea15u; recomp_jump(c, 0x60ea17u); return;
}
__attribute__((noinline)) void fn_0060ea17(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x188u), (uint32_t)(0xbf800000u));  /* 0060ea17 MOV dword ptr [ESI + 0x188],0xbf800000 */
    c->eip = 0x60ea17u; recomp_jump(c, 0x60ea21u); return;
}
__attribute__((noinline)) void fn_0060ea21(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[5]));  /* 0060ea21 MOV dword ptr [ESI + 0x70],EBP */
    c->eip = 0x60ea21u; recomp_jump(c, 0x60ea24u); return;
}
__attribute__((noinline)) void fn_0060ea24(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060ea24 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060ea27 CALL 0x5d9f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ea2cu);
        recomp_call(c, 0x5d9f70u);
    }
    c->eip = 0x60ea27u; recomp_jump(c, 0x60ea2cu); return;
}
__attribute__((noinline)) void fn_0060ea2c(X86 *RECOMP_CTX c) {
    {   /* 0060ea2c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ea2eu; recomp_jump(c, 0x60ea3au); return; }  /* 0060ea2e JE 0x60ea3a */
    c->eip = 0x60ea2eu; recomp_jump(c, 0x60ea30u); return;
}
__attribute__((noinline)) void fn_0060ea30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060ea30 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060ea33 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ea35 CALL 0x5e8ed0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ea3au);
        recomp_call(c, 0x5e8ed0u);
    }
    c->eip = 0x60ea35u; recomp_jump(c, 0x60ea3au); return;
}
__attribute__((noinline)) void fn_0060ea3a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 0060ea3a MOV DL,byte ptr [ESP + 0xf] */
    {   /* 0060ea3e TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ea40u; recomp_jump(c, 0x60eac6u); return; }  /* 0060ea40 JE 0x60eac6 */
    c->eip = 0x60ea40u; recomp_jump(c, 0x60ea46u); return;
}
__attribute__((noinline)) void fn_0060ea46(X86 *RECOMP_CTX c) {
    {   /* 0060ea46 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0x2cu;  /* 0060ea48 MOV ECX,0x2c */
    c->r[1] = c->r[1];  /* 0060ea4d LEA ECX,dword ptr [ECX] */
    c->eip = 0x60ea4du; recomp_jump(c, 0x60ea50u); return;
}
__attribute__((noinline)) void fn_0060ea50(X86 *RECOMP_CTX c) {
    {   /* 0060ea50 CMP dword ptr [EAX*0x4 + 0xac02e0],ECX */
        uint32_t ad_ = (c->r[0] * 4u + 0xac02e0u);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ea57u; recomp_jump(c, 0x60ea5fu); return; }  /* 0060ea57 JE 0x60ea5f */
    c->eip = 0x60ea57u; recomp_jump(c, 0x60ea59u); return;
}
__attribute__((noinline)) void fn_0060ea59(X86 *RECOMP_CTX c) {
    {   /* 0060ea59 INC EAX */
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
    {   /* 0060ea5a CMP EAX,0x2 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x60ea5du; recomp_jump(c, 0x60ea50u); return; }  /* 0060ea5d JL 0x60ea50 */
    c->eip = 0x60ea5du; recomp_jump(c, 0x60ea5fu); return;
}
__attribute__((noinline)) void fn_0060ea5f(X86 *RECOMP_CTX c) {
    {   /* 0060ea5f CMP EAX,0x2 */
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
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060ea62 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[1] + 0x58u));  /* 0060ea65 MOV ECX,dword ptr [ECX + 0x58] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x60ea68u; recomp_jump(c, 0x60ea77u); return; }  /* 0060ea68 JGE 0x60ea77 */
    c->eip = 0x60ea68u; recomp_jump(c, 0x60ea6au); return;
}
__attribute__((noinline)) void fn_0060ea6a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0060ea6a MOV EDX,dword ptr [ECX] */
    {   /* 0060ea6c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ea6d CALL dword ptr [EDX + 0x178] */
        uint32_t t_ = rd32((c->r[2] + 0x178u));
        c->r[4] -= 4; wr32(c->r[4], 0x60ea73u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60ea6du; recomp_jump(c, 0x60ea73u); return;
}
__attribute__((noinline)) void fn_0060ea73(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 0060ea73 MOV DL,byte ptr [ESP + 0xf] */
    c->eip = 0x60ea73u; recomp_jump(c, 0x60ea77u); return;
}
__attribute__((noinline)) void fn_0060ea77(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x9cu));  /* 0060ea77 MOV EAX,dword ptr [ESI + 0x9c] */
    {   /* 0060ea7d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ea7fu; recomp_jump(c, 0x60eb52u); return; }  /* 0060ea7f JE 0x60eb52 */
    c->eip = 0x60ea7fu; recomp_jump(c, 0x60ea85u); return;
}
__attribute__((noinline)) void fn_0060ea85(X86 *RECOMP_CTX c) {
    {   /* 0060ea85 CMP dword ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x60ea88u; recomp_jump(c, 0x60eb52u); return; }  /* 0060ea88 JE 0x60eb52 */
    c->eip = 0x60ea88u; recomp_jump(c, 0x60ea8eu); return;
}
__attribute__((noinline)) void fn_0060ea8e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060ea8e MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[0] = rd32(c->r[1]);  /* 0060ea91 MOV EAX,dword ptr [ECX] */
    {   /* 0060ea93 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ea95 CALL dword ptr [EAX + 0x198] */
        uint32_t t_ = rd32((c->r[0] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x60ea9bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60ea95u; recomp_jump(c, 0x60ea9bu); return;
}
__attribute__((noinline)) void fn_0060ea9b(X86 *RECOMP_CTX c) {
    {   /* 0060ea9b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60ea9du; recomp_jump(c, 0x60eb47u); return; }  /* 0060ea9d JNE 0x60eb47 */
    c->eip = 0x60ea9du; recomp_jump(c, 0x60eaa3u); return;
}
__attribute__((noinline)) void fn_0060eaa3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x9cu));  /* 0060eaa3 MOV ECX,dword ptr [ESI + 0x9c] */
    c->r[2] = rd32(c->r[1]);  /* 0060eaa9 MOV EDX,dword ptr [ECX] */
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060eaab MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060eaae PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060eab0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060eab2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060eab3 ADD ECX,0x68 */
        uint32_t a_ = c->r[1], b_ = 0x68u;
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
    {   /* 0060eab6 CALL 0x68a6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60eabbu);
        recomp_call(c, 0x68a6d0u);
    }
    c->eip = 0x60eab6u; recomp_jump(c, 0x60eabbu); return;
}
__attribute__((noinline)) void fn_0060eabb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 0060eabb MOV AL,byte ptr [ESP + 0xf] */
    {   /* 0060eabf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060eac0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060eac1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0060eac2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060eac3 RET 0x4 */
}
__attribute__((noinline)) void fn_0060eac6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060eac6 MOV ECX,ESI */
    {   /* 0060eac8 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60eacdu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60eac8u; recomp_jump(c, 0x60eacdu); return;
}
__attribute__((noinline)) void fn_0060eacd(X86 *RECOMP_CTX c) {
    {   /* 0060eacd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60eacfu; recomp_jump(c, 0x60eb47u); return; }  /* 0060eacf JE 0x60eb47 */
    c->eip = 0x60eacfu; recomp_jump(c, 0x60ead1u); return;
}
__attribute__((noinline)) void fn_0060ead1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x114u))) & 0xffu);  /* 0060ead1 MOV AL,byte ptr [ESI + 0x114] */
    {   /* 0060ead7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ead9u; recomp_jump(c, 0x60eaf3u); return; }  /* 0060ead9 JE 0x60eaf3 */
    c->eip = 0x60ead9u; recomp_jump(c, 0x60eadbu); return;
}
__attribute__((noinline)) void fn_0060eadb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0060eadb MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 0060eade TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60eae0u; recomp_jump(c, 0x60eaecu); return; }  /* 0060eae0 JE 0x60eaec */
    c->eip = 0x60eae0u; recomp_jump(c, 0x60eae2u); return;
}
__attribute__((noinline)) void fn_0060eae2(X86 *RECOMP_CTX c) {
    {   /* 0060eae2 CMP EAX,0x1 */
        uint32_t a_ = c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60eae5u; recomp_jump(c, 0x60eaecu); return; }  /* 0060eae5 JE 0x60eaec */
    c->eip = 0x60eae5u; recomp_jump(c, 0x60eae7u); return;
}
__attribute__((noinline)) void fn_0060eae7(X86 *RECOMP_CTX c) {
    {   /* 0060eae7 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x60eaeau; recomp_jump(c, 0x60eaf3u); return; }  /* 0060eaea JNE 0x60eaf3 */
    c->eip = 0x60eaeau; recomp_jump(c, 0x60eaecu); return;
}
__attribute__((noinline)) void fn_0060eaec(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x114u), (uint8_t)(0x0u));  /* 0060eaec MOV byte ptr [ESI + 0x114],0x0 */
    c->eip = 0x60eaecu; recomp_jump(c, 0x60eaf3u); return;
}
__attribute__((noinline)) void fn_0060eaf3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x28u));  /* 0060eaf3 MOV EDI,dword ptr [ESI + 0x28] */
    c->r[1] = c->r[6];  /* 0060eaf6 MOV ECX,ESI */
    {   /* 0060eaf8 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60eafdu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60eaf8u; recomp_jump(c, 0x60eafdu); return;
}
__attribute__((noinline)) void fn_0060eafd(X86 *RECOMP_CTX c) {
    {   /* 0060eafd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060eafe MOV ECX,EDI */
    {   /* 0060eb00 CALL 0x55dc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x60eb05u);
        recomp_call(c, 0x55dc60u);
    }
    c->eip = 0x60eb00u; recomp_jump(c, 0x60eb05u); return;
}
__attribute__((noinline)) void fn_0060eb05(X86 *RECOMP_CTX c) {
    {   /* 0060eb05 CMP dword ptr [ESI + 0x70],EBP */
        uint32_t ad_ = (c->r[6] + 0x70u);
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
    if (c->eflags_zf) { c->eip = 0x60eb08u; recomp_jump(c, 0x60eb14u); return; }  /* 0060eb08 JE 0x60eb14 */
    c->eip = 0x60eb08u; recomp_jump(c, 0x60eb0au); return;
}
__attribute__((noinline)) void fn_0060eb0a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x188u), (uint32_t)(0xbf800000u));  /* 0060eb0a MOV dword ptr [ESI + 0x188],0xbf800000 */
    c->eip = 0x60eb0au; recomp_jump(c, 0x60eb14u); return;
}
__attribute__((noinline)) void fn_0060eb14(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[5]));  /* 0060eb14 MOV dword ptr [ESI + 0x70],EBP */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae4148u)) & 0xffu);  /* 0060eb17 MOV AL,byte ptr [0xae4148] */
    {   /* 0060eb1c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60eb1eu; recomp_jump(c, 0x60eb47u); return; }  /* 0060eb1e JE 0x60eb47 */
    c->eip = 0x60eb1eu; recomp_jump(c, 0x60eb20u); return;
}
__attribute__((noinline)) void fn_0060eb20(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0060eb20 MOV EDI,dword ptr [ESI + 0x3c] */
    c->r[1] = c->r[6];  /* 0060eb23 MOV ECX,ESI */
    {   /* 0060eb25 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60eb2au);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60eb25u; recomp_jump(c, 0x60eb2au); return;
}
__attribute__((noinline)) void fn_0060eb2a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060eb2a MOV ECX,EAX */
    {   /* 0060eb2c CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60eb31u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60eb2cu; recomp_jump(c, 0x60eb31u); return;
}
__attribute__((noinline)) void fn_0060eb31(X86 *RECOMP_CTX c) {
    {   /* 0060eb31 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060eb32 MOV ECX,EDI */
    {   /* 0060eb34 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60eb39u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60eb34u; recomp_jump(c, 0x60eb39u); return;
}
__attribute__((noinline)) void fn_0060eb39(X86 *RECOMP_CTX c) {
    {   /* 0060eb39 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060eb3a PUSH 0xa2d738 */
        uint32_t v_ = 0xa2d738u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060eb3f CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60eb44u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x60eb3fu; recomp_jump(c, 0x60eb44u); return;
}
__attribute__((noinline)) void fn_0060eb44(X86 *RECOMP_CTX c) {
    {   /* 0060eb44 ADD ESP,0xc */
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
    c->eip = 0x60eb44u; recomp_jump(c, 0x60eb47u); return;
}
__attribute__((noinline)) void fn_0060eb47(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 0060eb47 MOV AL,byte ptr [ESP + 0xf] */
    {   /* 0060eb4b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060eb4c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060eb4d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0060eb4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060eb4f RET 0x4 */
}
__attribute__((noinline)) void fn_0060eb52(X86 *RECOMP_CTX c) {
    {   /* 0060eb52 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060eb53 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[2]) & 0xffu);  /* 0060eb54 MOV AL,DL */
    {   /* 0060eb56 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0060eb57 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060eb58 RET 0x4 */
}
__attribute__((noinline)) void fn_0060eb60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x44u));  /* 0060eb60 MOV EAX,dword ptr [ECX + 0x44] */
    wr8((c->r[1] + 0x48u), (uint8_t)(0x0u));  /* 0060eb63 MOV byte ptr [ECX + 0x48],0x0 */
    c->r[2] = 0xbf800000u;  /* 0060eb67 MOV EDX,0xbf800000 */
    {   /* 0060eb6c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xd4u), (uint32_t)(c->r[0]));  /* 0060eb6d MOV dword ptr [ECX + 0xd4],EAX */
    wr32((c->r[1] + 0xd8u), (uint32_t)(0x3f000000u));  /* 0060eb73 MOV dword ptr [ECX + 0xd8],0x3f000000 */
    wr32((c->r[1] + 0xdcu), (uint32_t)(c->r[2]));  /* 0060eb7d MOV dword ptr [ECX + 0xdc],EDX */
    c->r[0] = rd32((c->r[1] + 0x6cu));  /* 0060eb83 MOV EAX,dword ptr [ECX + 0x6c] */
    c->r[6] = 0xdu;  /* 0060eb86 MOV ESI,0xd */
    {   /* 0060eb8b CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x60eb8du; recomp_jump(c, 0x60ebf3u); return; }  /* 0060eb8d JE 0x60ebf3 */
    c->eip = 0x60eb8du; recomp_jump(c, 0x60eb8fu); return;
}
__attribute__((noinline)) void fn_0060eb8f(X86 *RECOMP_CTX c) {
    {   /* 0060eb8f CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x60eb92u; recomp_jump(c, 0x60eb9au); return; }  /* 0060eb92 JNE 0x60eb9a */
    c->eip = 0x60eb92u; recomp_jump(c, 0x60eb94u); return;
}
__attribute__((noinline)) void fn_0060eb94(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0xccu), (uint32_t)(c->r[2]));  /* 0060eb94 MOV dword ptr [ECX + 0xcc],EDX */
    c->eip = 0x60eb94u; recomp_jump(c, 0x60eb9au); return;
}
__attribute__((noinline)) void fn_0060eb9a(X86 *RECOMP_CTX c) {
    {   /* 0060eb9a CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x60eb9du; recomp_jump(c, 0x60eba9u); return; }  /* 0060eb9d JNE 0x60eba9 */
    c->eip = 0x60eb9du; recomp_jump(c, 0x60eb9fu); return;
}
__attribute__((noinline)) void fn_0060eb9f(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x12cu), (uint32_t)(0x0u));  /* 0060eb9f MOV dword ptr [ECX + 0x12c],0x0 */
    c->eip = 0x60eb9fu; recomp_jump(c, 0x60eba9u); return;
}
__attribute__((noinline)) void fn_0060eba9(X86 *RECOMP_CTX c) {
    {   /* 0060eba9 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x60ebacu; recomp_jump(c, 0x60ebc9u); return; }  /* 0060ebac JNE 0x60ebc9 */
    c->eip = 0x60ebacu; recomp_jump(c, 0x60ebaeu); return;
}
__attribute__((noinline)) void fn_0060ebae(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadd1c0u));  /* 0060ebae FLD float ptr [0xadd1c0] */
    c->r[0] = rd32((c->r[1] + 0x44u));  /* 0060ebb4 MOV EAX,dword ptr [ECX + 0x44] */
    {   /* 0060ebb7 FSTP float ptr [ECX + 0xf0] */
        wrf32((c->r[1] + 0xf0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[1] + 0xecu), (uint32_t)(c->r[0]));  /* 0060ebbd MOV dword ptr [ECX + 0xec],EAX */
    wr32((c->r[1] + 0xf4u), (uint32_t)(c->r[2]));  /* 0060ebc3 MOV dword ptr [ECX + 0xf4],EDX */
    c->eip = 0x60ebc3u; recomp_jump(c, 0x60ebc9u); return;
}
__attribute__((noinline)) void fn_0060ebc9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x6cu));  /* 0060ebc9 MOV EAX,dword ptr [ECX + 0x6c] */
    {   /* 0060ebcc CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x60ebcfu; recomp_jump(c, 0x60ebf3u); return; }  /* 0060ebcf JE 0x60ebf3 */
    c->eip = 0x60ebcfu; recomp_jump(c, 0x60ebd1u); return;
}
__attribute__((noinline)) void fn_0060ebd1(X86 *RECOMP_CTX c) {
    {   /* 0060ebd1 CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ebd4u; recomp_jump(c, 0x60ebf3u); return; }  /* 0060ebd4 JE 0x60ebf3 */
    c->eip = 0x60ebd4u; recomp_jump(c, 0x60ebd6u); return;
}
__attribute__((noinline)) void fn_0060ebd6(X86 *RECOMP_CTX c) {
    {   /* 0060ebd6 CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ebd9u; recomp_jump(c, 0x60ebf3u); return; }  /* 0060ebd9 JE 0x60ebf3 */
    c->eip = 0x60ebd9u; recomp_jump(c, 0x60ebdbu); return;
}
__attribute__((noinline)) void fn_0060ebdb(X86 *RECOMP_CTX c) {
    {   /* 0060ebdb CMP EAX,0x8 */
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
    if (c->eflags_zf) { c->eip = 0x60ebdeu; recomp_jump(c, 0x60ebf3u); return; }  /* 0060ebde JE 0x60ebf3 */
    c->eip = 0x60ebdeu; recomp_jump(c, 0x60ebe0u); return;
}
__attribute__((noinline)) void fn_0060ebe0(X86 *RECOMP_CTX c) {
    {   /* 0060ebe0 CMP EAX,0xc */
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
    wr32((c->r[1] + 0x6cu), (uint32_t)(c->r[6]));  /* 0060ebe3 MOV dword ptr [ECX + 0x6c],ESI */
    if (c->eflags_zf) { c->eip = 0x60ebe6u; recomp_jump(c, 0x60ebf6u); return; }  /* 0060ebe6 JE 0x60ebf6 */
    c->eip = 0x60ebe6u; recomp_jump(c, 0x60ebe8u); return;
}
__attribute__((noinline)) void fn_0060ebe8(X86 *RECOMP_CTX c) {
    wr8((c->r[1] + 0x191u), (uint8_t)(0x1u));  /* 0060ebe8 MOV byte ptr [ECX + 0x191],0x1 */
    {   /* 0060ebef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060ebf0 RET 0x4 */
}
__attribute__((noinline)) void fn_0060ebf3(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x6cu), (uint32_t)(c->r[6]));  /* 0060ebf3 MOV dword ptr [ECX + 0x6c],ESI */
    c->eip = 0x60ebf3u; recomp_jump(c, 0x60ebf6u); return;
}
__attribute__((noinline)) void fn_0060ebf6(X86 *RECOMP_CTX c) {
    {   /* 0060ebf6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060ebf7 RET 0x4 */
}
__attribute__((noinline)) void fn_0060ec00(X86 *RECOMP_CTX c) {
    {   /* 0060ec00 CMP dword ptr [ECX + 0x6c],0xd */
        uint32_t ad_ = (c->r[1] + 0x6cu);
        uint32_t a_ = rd32(ad_), b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60ec04u; recomp_jump(c, 0x60ec23u); return; }  /* 0060ec04 JNE 0x60ec23 */
    c->eip = 0x60ec04u; recomp_jump(c, 0x60ec06u); return;
}
__attribute__((noinline)) void fn_0060ec06(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x44u)));  /* 0060ec06 FLD float ptr [ECX + 0x44] */
    {   /* 0060ec09 FSUB float ptr [ECX + 0xd4] */
        double v_ = (double)rdf32((c->r[1] + 0xd4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0060ec0f FCOMP float ptr [ECX + 0xd8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[1] + 0xd8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060ec15 FNSTSW AX */
    {   /* 0060ec17 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60ec1au; recomp_jump(c, 0x60ec23u); return; }  /* 0060ec1a JNE 0x60ec23 */
    c->eip = 0x60ec1au; recomp_jump(c, 0x60ec1cu); return;
}
__attribute__((noinline)) void fn_0060ec1c(X86 *RECOMP_CTX c) {
    {   /* 0060ec1c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ec1e CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ec23u);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60ec1eu; recomp_jump(c, 0x60ec23u); return;
}
__attribute__((noinline)) void fn_0060ec23(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060ec23 RET */
}
__attribute__((noinline)) void fn_0060ec30(X86 *RECOMP_CTX c) {
    {   /* 0060ec30 SUB ESP,0x6c */
        uint32_t a_ = c->r[4], b_ = 0x6cu;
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
    {   /* 0060ec33 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ec34 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x7cu));  /* 0060ec35 MOV ESI,dword ptr [ESP + 0x7c] */
    {   /* 0060ec39 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x7cu));  /* 0060ec3a MOV EDI,dword ptr [ESP + 0x7c] */
    {   /* 0060ec3e XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060ec40 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ec41 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ec42 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ec43 CALL 0x6021c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ec48u);
        recomp_call(c, 0x6021c0u);
    }
    c->eip = 0x60ec43u; recomp_jump(c, 0x60ec48u); return;
}
__attribute__((noinline)) void fn_0060ec48(X86 *RECOMP_CTX c) {
    {   /* 0060ec48 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060ec4c PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 0060ec4e LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0060ec52 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ec53 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ec54 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ec55 CALL 0x60a840 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ec5au);
        recomp_call(c, 0x60a840u);
    }
    c->eip = 0x60ec55u; recomp_jump(c, 0x60ec5au); return;
}
__attribute__((noinline)) void fn_0060ec5a(X86 *RECOMP_CTX c) {
    {   /* 0060ec5a FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0xa0u));  /* 0060ec5e MOV ESI,dword ptr [ESP + 0xa0] */
    {   /* 0060ec65 ADD ESP,0x1c */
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
    {   /* 0060ec68 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ec6au; recomp_jump(c, 0x60ee01u); return; }  /* 0060ec6a JE 0x60ee01 */
    c->eip = 0x60ec6au; recomp_jump(c, 0x60ec70u); return;
}
__attribute__((noinline)) void fn_0060ec70(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0060ec70 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 0060ec73 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ec75u; recomp_jump(c, 0x60ee01u); return; }  /* 0060ec75 JE 0x60ee01 */
    c->eip = 0x60ec75u; recomp_jump(c, 0x60ec7bu); return;
}
__attribute__((noinline)) void fn_0060ec7b(X86 *RECOMP_CTX c) {
    {   /* 0060ec7b CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x60ec7du; recomp_jump(c, 0x60ee01u); return; }  /* 0060ec7d JE 0x60ee01 */
    c->eip = 0x60ec7du; recomp_jump(c, 0x60ec83u); return;
}
__attribute__((noinline)) void fn_0060ec83(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0060ec83 MOV EDX,dword ptr [ECX] */
    {   /* 0060ec85 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x60ec88u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60ec85u; recomp_jump(c, 0x60ec88u); return;
}
__attribute__((noinline)) void fn_0060ec88(X86 *RECOMP_CTX c) {
    {   /* 0060ec88 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60ec8au; recomp_jump(c, 0x60ee01u); return; }  /* 0060ec8a JNE 0x60ee01 */
    c->eip = 0x60ec8au; recomp_jump(c, 0x60ec90u); return;
}
__attribute__((noinline)) void fn_0060ec90(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x88u))) & 0xffu);  /* 0060ec90 MOV AL,byte ptr [ESP + 0x88] */
    {   /* 0060ec97 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ec99u; recomp_jump(c, 0x60ecafu); return; }  /* 0060ec99 JE 0x60ecaf */
    c->eip = 0x60ec99u; recomp_jump(c, 0x60ec9bu); return;
}
__attribute__((noinline)) void fn_0060ec9b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0060ec9b MOV EAX,dword ptr [ESI] */
    {   /* 0060ec9d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060ec9f MOV ECX,ESI */
    {   /* 0060eca1 CALL dword ptr [EAX + 0x334] */
        uint32_t t_ = rd32((c->r[0] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x60eca7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60eca1u; recomp_jump(c, 0x60eca7u); return;
}
__attribute__((noinline)) void fn_0060eca7(X86 *RECOMP_CTX c) {
    {   /* 0060eca7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60eca9u; recomp_jump(c, 0x60ee01u); return; }  /* 0060eca9 JE 0x60ee01 */
    c->eip = 0x60eca9u; recomp_jump(c, 0x60ecafu); return;
}
__attribute__((noinline)) void fn_0060ecaf(X86 *RECOMP_CTX c) {
    {   /* 0060ecaf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ecb1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ecb2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ecb3 CALL 0x6021c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ecb8u);
        recomp_call(c, 0x6021c0u);
    }
    c->eip = 0x60ecb3u; recomp_jump(c, 0x60ecb8u); return;
}
__attribute__((noinline)) void fn_0060ecb8(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x90u), fto_float(c, ST(c, 0)));  /* 0060ecb8 FST float ptr [ESP + 0x90] */
    {   /* 0060ecbf FCOMP float ptr [ESP + 0x18] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x18u)));
        fdrop(c);
    }
    {   /* 0060ecc3 ADD ESP,0xc */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060ecc6 FNSTSW AX */
    {   /* 0060ecc8 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x60eccbu; recomp_jump(c, 0x60ee01u); return; }  /* 0060eccb JP 0x60ee01 */
    c->eip = 0x60eccbu; recomp_jump(c, 0x60ecd1u); return;
}
__attribute__((noinline)) void fn_0060ecd1(X86 *RECOMP_CTX c) {
    {   /* 0060ecd1 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0060ecd3 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0060ecd7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ecd8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ecd9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ecda CALL 0x60a840 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ecdfu);
        recomp_call(c, 0x60a840u);
    }
    c->eip = 0x60ecdau; recomp_jump(c, 0x60ecdfu); return;
}
__attribute__((noinline)) void fn_0060ecdf(X86 *RECOMP_CTX c) {
    {   /* 0060ecdf FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[6]);  /* 0060ece3 MOV EDX,dword ptr [ESI] */
    {   /* 0060ece5 ADD ESP,0x10 */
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
    c->r[0] = (c->r[4] + 0x18u);  /* 0060ece8 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0060ecec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060eced MOV ECX,ESI */
    {   /* 0060ecef CALL dword ptr [EDX + 0x15c] */
        uint32_t t_ = rd32((c->r[2] + 0x15cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60ecf5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60ecefu; recomp_jump(c, 0x60ecf5u); return;
}
__attribute__((noinline)) void fn_0060ecf5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060ecf5 MOV EDX,dword ptr [ESI] */
    c->r[7] = c->r[0];  /* 0060ecf7 MOV EDI,EAX */
    c->r[0] = (c->r[4] + 0x24u);  /* 0060ecf9 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 0060ecfd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060ecfe MOV ECX,ESI */
    {   /* 0060ed00 CALL dword ptr [EDX + 0x158] */
        uint32_t t_ = rd32((c->r[2] + 0x158u));
        c->r[4] -= 4; wr32(c->r[4], 0x60ed06u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60ed00u; recomp_jump(c, 0x60ed06u); return;
}
__attribute__((noinline)) void fn_0060ed06(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[7]));  /* 0060ed06 FLD float ptr [EDI] */
    {   /* 0060ed08 FSUB float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = rd32(c->r[6]);  /* 0060ed0a MOV EDX,dword ptr [ESI] */
    c->r[0] = (c->r[4] + 0x30u);  /* 0060ed0c LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 0060ed10 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ed11 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0060ed15 MOV ECX,ESI */
    {   /* 0060ed17 CALL dword ptr [EDX + 0x15c] */
        uint32_t t_ = rd32((c->r[2] + 0x15cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60ed1du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60ed17u; recomp_jump(c, 0x60ed1du); return;
}
__attribute__((noinline)) void fn_0060ed1d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060ed1d MOV EDX,dword ptr [ESI] */
    c->r[7] = c->r[0];  /* 0060ed1f MOV EDI,EAX */
    c->r[0] = (c->r[4] + 0x3cu);  /* 0060ed21 LEA EAX,dword ptr [ESP + 0x3c] */
    {   /* 0060ed25 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060ed26 MOV ECX,ESI */
    {   /* 0060ed28 CALL dword ptr [EDX + 0x158] */
        uint32_t t_ = rd32((c->r[2] + 0x158u));
        c->r[4] -= 4; wr32(c->r[4], 0x60ed2eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60ed28u; recomp_jump(c, 0x60ed2eu); return;
}
__attribute__((noinline)) void fn_0060ed2e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x4u)));  /* 0060ed2e FLD float ptr [EDI + 0x4] */
    {   /* 0060ed31 FSUB float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = rd32(c->r[6]);  /* 0060ed34 MOV EDX,dword ptr [ESI] */
    {   /* 0060ed36 FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0060ed3a MOV ECX,ESI */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060ed3c FNSTSW AX */
    {   /* 0060ed3e TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x60ed41u; recomp_jump(c, 0x60ed65u); return; }  /* 0060ed41 JP 0x60ed65 */
    c->eip = 0x60ed41u; recomp_jump(c, 0x60ed43u); return;
}
__attribute__((noinline)) void fn_0060ed43(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x48u);  /* 0060ed43 LEA EAX,dword ptr [ESP + 0x48] */
    {   /* 0060ed47 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ed48 CALL dword ptr [EDX + 0x15c] */
        uint32_t t_ = rd32((c->r[2] + 0x15cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60ed4eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60ed48u; recomp_jump(c, 0x60ed4eu); return;
}
__attribute__((noinline)) void fn_0060ed4e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060ed4e MOV EDX,dword ptr [ESI] */
    c->r[7] = c->r[0];  /* 0060ed50 MOV EDI,EAX */
    c->r[0] = (c->r[4] + 0x54u);  /* 0060ed52 LEA EAX,dword ptr [ESP + 0x54] */
    {   /* 0060ed56 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060ed57 MOV ECX,ESI */
    {   /* 0060ed59 CALL dword ptr [EDX + 0x158] */
        uint32_t t_ = rd32((c->r[2] + 0x158u));
        c->r[4] -= 4; wr32(c->r[4], 0x60ed5fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60ed59u; recomp_jump(c, 0x60ed5fu); return;
}
__attribute__((noinline)) void fn_0060ed5f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[7]));  /* 0060ed5f FLD float ptr [EDI] */
    {   /* 0060ed61 FSUB float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->eip = 0x60ed63u; recomp_jump(c, 0x60ed87u); return;  /* 0060ed63 JMP 0x60ed87 */
}
__attribute__((noinline)) void fn_0060ed65(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x60u);  /* 0060ed65 LEA EAX,dword ptr [ESP + 0x60] */
    {   /* 0060ed69 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ed6a CALL dword ptr [EDX + 0x15c] */
        uint32_t t_ = rd32((c->r[2] + 0x15cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60ed70u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60ed6au; recomp_jump(c, 0x60ed70u); return;
}
__attribute__((noinline)) void fn_0060ed70(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060ed70 MOV EDX,dword ptr [ESI] */
    c->r[7] = c->r[0];  /* 0060ed72 MOV EDI,EAX */
    c->r[0] = (c->r[4] + 0x6cu);  /* 0060ed74 LEA EAX,dword ptr [ESP + 0x6c] */
    {   /* 0060ed78 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060ed79 MOV ECX,ESI */
    {   /* 0060ed7b CALL dword ptr [EDX + 0x158] */
        uint32_t t_ = rd32((c->r[2] + 0x158u));
        c->r[4] -= 4; wr32(c->r[4], 0x60ed81u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60ed7bu; recomp_jump(c, 0x60ed81u); return;
}
__attribute__((noinline)) void fn_0060ed81(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x4u)));  /* 0060ed81 FLD float ptr [EDI + 0x4] */
    {   /* 0060ed84 FSUB float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->eip = 0x60ed84u; recomp_jump(c, 0x60ed87u); return;
}
__attribute__((noinline)) void fn_0060ed87(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0060ed87 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0x84u)));  /* 0060ed8d FLD float ptr [ESP + 0x84] */
    {   /* 0060ed94 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060ed96 FNSTSW AX */
    {   /* 0060ed98 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x60ed9bu; recomp_jump(c, 0x60eda7u); return; }  /* 0060ed9b JP 0x60eda7 */
    c->eip = 0x60ed9bu; recomp_jump(c, 0x60ed9du); return;
}
__attribute__((noinline)) void fn_0060ed9d(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0060ed9d FSTP ST0 */
    fpush(c, (double)rdf32(0x9fe874u));  /* 0060ed9f FLD float ptr [0x9fe874] */
    c->eip = 0x60eda5u; recomp_jump(c, 0x60edb4u); return;  /* 0060eda5 JMP 0x60edb4 */
}
__attribute__((noinline)) void fn_0060eda7(X86 *RECOMP_CTX c) {
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0060eda7 FADD ST0,ST0 */
    {   /* 0060eda9 FDIV float ptr [ESP + 0x84] */
        double v_ = (double)rdf32((c->r[4] + 0x84u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    fpush(c, 1.0);  /* 0060edb0 FLD1 */
    {   /* 0060edb2 FPATAN */
        fset(c, 1, fx87_exact(c, atan2(ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    c->eip = 0x60edb2u; recomp_jump(c, 0x60edb4u); return;
}
__attribute__((noinline)) void fn_0060edb4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0060edb4 FLD float ptr [ESP + 0x14] */
    {   /* 0060edb8 FSUB float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 0060edbc FABS */
    {   /* 0060edbe FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060edc0 FNSTSW AX */
    fdrop(c);  /* 0060edc2 FSTP ST0 */
    {   /* 0060edc4 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x60edc7u; recomp_jump(c, 0x60ee01u); return; }  /* 0060edc7 JP 0x60ee01 */
    c->eip = 0x60edc7u; recomp_jump(c, 0x60edc9u); return;
}
__attribute__((noinline)) void fn_0060edc9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060edc9 MOV EDX,dword ptr [ESI] */
    {   /* 0060edcb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060edcd MOV ECX,ESI */
    {   /* 0060edcf CALL dword ptr [EDX + 0x334] */
        uint32_t t_ = rd32((c->r[2] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x60edd5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60edcfu; recomp_jump(c, 0x60edd5u); return;
}
__attribute__((noinline)) void fn_0060edd5(X86 *RECOMP_CTX c) {
    {   /* 0060edd5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60edd7u; recomp_jump(c, 0x60edf8u); return; }  /* 0060edd7 JE 0x60edf8 */
    c->eip = 0x60edd7u; recomp_jump(c, 0x60edd9u); return;
}
__attribute__((noinline)) void fn_0060edd9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0060edd9 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060eddb MOV ECX,ESI */
    {   /* 0060eddd CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60ede3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60edddu; recomp_jump(c, 0x60ede3u); return;
}
__attribute__((noinline)) void fn_0060ede3(X86 *RECOMP_CTX c) {
    {   /* 0060ede3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ede5u; recomp_jump(c, 0x60edf8u); return; }  /* 0060ede5 JE 0x60edf8 */
    c->eip = 0x60ede5u; recomp_jump(c, 0x60ede7u); return;
}
__attribute__((noinline)) void fn_0060ede7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x15au))) & 0xffu);  /* 0060ede7 MOV CL,byte ptr [EAX + 0x15a] */
    {   /* 0060eded TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60edefu; recomp_jump(c, 0x60edf8u); return; }  /* 0060edef JNE 0x60edf8 */
    c->eip = 0x60edefu; recomp_jump(c, 0x60edf1u); return;
}
__attribute__((noinline)) void fn_0060edf1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060edf1 MOV ECX,EAX */
    {   /* 0060edf3 CALL 0x6037b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60edf8u);
        recomp_call(c, 0x6037b0u);
    }
    c->eip = 0x60edf3u; recomp_jump(c, 0x60edf8u); return;
}
__attribute__((noinline)) void fn_0060edf8(X86 *RECOMP_CTX c) {
    {   /* 0060edf8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0060edf9 MOV EAX,ESI */
    {   /* 0060edfb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060edfc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060edfd ADD ESP,0x6c */
        uint32_t a_ = c->r[4], b_ = 0x6cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060ee00 RET */
}
__attribute__((noinline)) void fn_0060ee01(X86 *RECOMP_CTX c) {
    {   /* 0060ee01 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060ee02 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0060ee03 MOV EAX,EBX */
    {   /* 0060ee05 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060ee06 ADD ESP,0x6c */
        uint32_t a_ = c->r[4], b_ = 0x6cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060ee09 RET */
}
__attribute__((noinline)) void fn_0060ee10(X86 *RECOMP_CTX c) {
    {   /* 0060ee10 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ee11 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ee12 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0060ee13 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0060ee17 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060ee19 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0060ee1b MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x60ee1du; recomp_jump(c, 0x60ee23u); return; }  /* 0060ee1d JE 0x60ee23 */
    c->eip = 0x60ee1du; recomp_jump(c, 0x60ee1fu); return;
}
__attribute__((noinline)) void fn_0060ee1f(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0060ee1f MOV BL,0x1 */
    c->eip = 0x60ee21u; recomp_jump(c, 0x60ee34u); return;  /* 0060ee21 JMP 0x60ee34 */
}
__attribute__((noinline)) void fn_0060ee23(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060ee23 MOV ECX,ESI */
    {   /* 0060ee25 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ee2au);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60ee25u; recomp_jump(c, 0x60ee2au); return;
}
__attribute__((noinline)) void fn_0060ee2a(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0060ee2a MOV EDI,EAX */
    {   /* 0060ee2c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ee2eu; recomp_jump(c, 0x60ef32u); return; }  /* 0060ee2e JE 0x60ef32 */
    c->eip = 0x60ee2eu; recomp_jump(c, 0x60ee34u); return;
}
__attribute__((noinline)) void fn_0060ee34(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060ee34 MOV ECX,ESI */
    {   /* 0060ee36 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ee3bu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60ee36u; recomp_jump(c, 0x60ee3bu); return;
}
__attribute__((noinline)) void fn_0060ee3b(X86 *RECOMP_CTX c) {
    {   /* 0060ee3b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060ee3c MOV ECX,ESI */
    {   /* 0060ee3e CALL 0x604260 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ee43u);
        recomp_call(c, 0x604260u);
    }
    c->eip = 0x60ee3eu; recomp_jump(c, 0x60ee43u); return;
}
__attribute__((noinline)) void fn_0060ee43(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x8u))) & 0xffu);  /* 0060ee43 MOV CL,byte ptr [EAX + 0x8] */
    {   /* 0060ee46 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60ee48u; recomp_jump(c, 0x60ef2bu); return; }  /* 0060ee48 JNE 0x60ef2b */
    c->eip = 0x60ee48u; recomp_jump(c, 0x60ee4eu); return;
}
__attribute__((noinline)) void fn_0060ee4e(X86 *RECOMP_CTX c) {
    {   /* 0060ee4e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060ee50 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[6] + 0x40u));  /* 0060ee51 MOV EBP,dword ptr [ESI + 0x40] */
    if (c->eflags_zf) { c->eip = 0x60ee54u; recomp_jump(c, 0x60ef2au); return; }  /* 0060ee54 JE 0x60ef2a */
    c->eip = 0x60ee54u; recomp_jump(c, 0x60ee5au); return;
}
__attribute__((noinline)) void fn_0060ee5a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0060ee5a LEA EBX,dword ptr [EBX] */
    c->eip = 0x60ee5au; recomp_jump(c, 0x60ee60u); return;
}
__attribute__((noinline)) void fn_0060ee60(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 0060ee60 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 0060ee63 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060ee65 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ee67u; recomp_jump(c, 0x60eea8u); return; }  /* 0060ee67 JE 0x60eea8 */
    c->eip = 0x60ee67u; recomp_jump(c, 0x60ee69u); return;
}
__attribute__((noinline)) void fn_0060ee69(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0060ee69 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0060ee6c TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60ee6eu; recomp_jump(c, 0x60ee75u); return; }  /* 0060ee6e JNE 0x60ee75 */
    c->eip = 0x60ee6eu; recomp_jump(c, 0x60ee70u); return;
}
__attribute__((noinline)) void fn_0060ee70(X86 *RECOMP_CTX c) {
    {   /* 0060ee70 CMP dword ptr [ECX],0x0 */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x60ee73u; recomp_jump(c, 0x60eea8u); return; }  /* 0060ee73 JE 0x60eea8 */
    c->eip = 0x60ee73u; recomp_jump(c, 0x60ee75u); return;
}
__attribute__((noinline)) void fn_0060ee75(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0060ee75 MOV EAX,dword ptr [ECX] */
    {   /* 0060ee77 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ee79u; recomp_jump(c, 0x60ee7fu); return; }  /* 0060ee79 JE 0x60ee7f */
    c->eip = 0x60ee79u; recomp_jump(c, 0x60ee7bu); return;
}
__attribute__((noinline)) void fn_0060ee7b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0060ee7b MOV EAX,dword ptr [EAX] */
    c->eip = 0x60ee7du; recomp_jump(c, 0x60eea8u); return;  /* 0060ee7d JMP 0x60eea8 */
}
__attribute__((noinline)) void fn_0060ee7f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0060ee7f MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 0060ee82 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ee84u; recomp_jump(c, 0x60ee9bu); return; }  /* 0060ee84 JE 0x60ee9b */
    c->eip = 0x60ee84u; recomp_jump(c, 0x60ee86u); return;
}
__attribute__((noinline)) void fn_0060ee86(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0060ee86 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0060ee89 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(c->r[0]);  /* 0060ee8c MOV EDX,dword ptr [EAX] */
    {   /* 0060ee8e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0060ee8f MOV dword ptr [ECX],EDX */
    {   /* 0060ee91 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ee96u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x60ee91u; recomp_jump(c, 0x60ee96u); return;
}
__attribute__((noinline)) void fn_0060ee96(X86 *RECOMP_CTX c) {
    {   /* 0060ee96 ADD ESP,0x4 */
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
    c->eip = 0x60ee99u; recomp_jump(c, 0x60eea1u); return;  /* 0060ee99 JMP 0x60eea1 */
}
__attribute__((noinline)) void fn_0060ee9b(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0x0u));  /* 0060ee9b MOV dword ptr [ECX],0x0 */
    c->eip = 0x60ee9bu; recomp_jump(c, 0x60eea1u); return;
}
__attribute__((noinline)) void fn_0060eea1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060eea1 MOV ECX,ESI */
    {   /* 0060eea3 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60eea8u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60eea3u; recomp_jump(c, 0x60eea8u); return;
}
__attribute__((noinline)) void fn_0060eea8(X86 *RECOMP_CTX c) {
    {   /* 0060eea8 CMP EDI,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x60eeaau; recomp_jump(c, 0x60eefdu); return; }  /* 0060eeaa JNE 0x60eefd */
    c->eip = 0x60eeaau; recomp_jump(c, 0x60eeacu); return;
}
__attribute__((noinline)) void fn_0060eeac(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060eeac MOV ECX,ESI */
    {   /* 0060eeae CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60eeb3u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60eeaeu; recomp_jump(c, 0x60eeb3u); return;
}
__attribute__((noinline)) void fn_0060eeb3(X86 *RECOMP_CTX c) {
    {   /* 0060eeb3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60eeb5u; recomp_jump(c, 0x60eeecu); return; }  /* 0060eeb5 JE 0x60eeec */
    c->eip = 0x60eeb5u; recomp_jump(c, 0x60eeb7u); return;
}
__attribute__((noinline)) void fn_0060eeb7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060eeb7 MOV ECX,ESI */
    {   /* 0060eeb9 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60eebeu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60eeb9u; recomp_jump(c, 0x60eebeu); return;
}
__attribute__((noinline)) void fn_0060eebe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060eebe MOV ECX,EAX */
    {   /* 0060eec0 CALL 0x5d2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x60eec5u);
        recomp_call(c, 0x5d2450u);
    }
    c->eip = 0x60eec0u; recomp_jump(c, 0x60eec5u); return;
}
__attribute__((noinline)) void fn_0060eec5(X86 *RECOMP_CTX c) {
    {   /* 0060eec5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60eec7u; recomp_jump(c, 0x60eeecu); return; }  /* 0060eec7 JE 0x60eeec */
    c->eip = 0x60eec7u; recomp_jump(c, 0x60eec9u); return;
}
__attribute__((noinline)) void fn_0060eec9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060eec9 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060eecc CALL 0x5d2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x60eed1u);
        recomp_call(c, 0x5d2450u);
    }
    c->eip = 0x60eeccu; recomp_jump(c, 0x60eed1u); return;
}
__attribute__((noinline)) void fn_0060eed1(X86 *RECOMP_CTX c) {
    {   /* 0060eed1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60eed3u; recomp_jump(c, 0x60eeecu); return; }  /* 0060eed3 JNE 0x60eeec */
    c->eip = 0x60eed3u; recomp_jump(c, 0x60eed5u); return;
}
__attribute__((noinline)) void fn_0060eed5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060eed5 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060eed8 CALL 0x5d6780 */
        c->r[4] -= 4; wr32(c->r[4], 0x60eeddu);
        recomp_call(c, 0x5d6780u);
    }
    c->eip = 0x60eed8u; recomp_jump(c, 0x60eeddu); return;
}
__attribute__((noinline)) void fn_0060eedd(X86 *RECOMP_CTX c) {
    {   /* 0060eedd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60eedfu; recomp_jump(c, 0x60eeecu); return; }  /* 0060eedf JNE 0x60eeec */
    c->eip = 0x60eedfu; recomp_jump(c, 0x60eee1u); return;
}
__attribute__((noinline)) void fn_0060eee1(X86 *RECOMP_CTX c) {
    {   /* 0060eee1 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060eee3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0060eee5 SETE CL */
    c->r[0] = c->r[1];  /* 0060eee8 MOV EAX,ECX */
    c->eip = 0x60eeeau; recomp_jump(c, 0x60eeffu); return;  /* 0060eeea JMP 0x60eeff */
}
__attribute__((noinline)) void fn_0060eeec(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x174u))) & 0xffu);  /* 0060eeec MOV AL,byte ptr [ESI + 0x174] */
    {   /* 0060eef2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060eef4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0060eef6 SETE CL */
    c->r[0] = c->r[1];  /* 0060eef9 MOV EAX,ECX */
    c->eip = 0x60eefbu; recomp_jump(c, 0x60eeffu); return;  /* 0060eefb JMP 0x60eeff */
}
__attribute__((noinline)) void fn_0060eefd(X86 *RECOMP_CTX c) {
    {   /* 0060eefd XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60eefdu; recomp_jump(c, 0x60eeffu); return;
}
__attribute__((noinline)) void fn_0060eeff(X86 *RECOMP_CTX c) {
    {   /* 0060eeff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ef01 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ef02 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060ef03 MOV ECX,ESI */
    {   /* 0060ef05 CALL 0x60b3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ef0au);
        recomp_call(c, 0x60b3b0u);
    }
    c->eip = 0x60ef05u; recomp_jump(c, 0x60ef0au); return;
}
__attribute__((noinline)) void fn_0060ef0a(X86 *RECOMP_CTX c) {
    {   /* 0060ef0a TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60ef0cu; recomp_jump(c, 0x60ef2au); return; }  /* 0060ef0c JNE 0x60ef2a */
    c->eip = 0x60ef0cu; recomp_jump(c, 0x60ef0eu); return;
}
__attribute__((noinline)) void fn_0060ef0e(X86 *RECOMP_CTX c) {
    {   /* 0060ef0e TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ef10u; recomp_jump(c, 0x60ef22u); return; }  /* 0060ef10 JE 0x60ef22 */
    c->eip = 0x60ef10u; recomp_jump(c, 0x60ef12u); return;
}
__attribute__((noinline)) void fn_0060ef12(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 0060ef12 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 0060ef15 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ef17u; recomp_jump(c, 0x60ef2au); return; }  /* 0060ef17 JE 0x60ef2a */
    c->eip = 0x60ef17u; recomp_jump(c, 0x60ef19u); return;
}
__attribute__((noinline)) void fn_0060ef19(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0060ef19 MOV EAX,dword ptr [EBP] */
    {   /* 0060ef1c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ef1eu; recomp_jump(c, 0x60ef2au); return; }  /* 0060ef1e JE 0x60ef2a */
    c->eip = 0x60ef1eu; recomp_jump(c, 0x60ef20u); return;
}
__attribute__((noinline)) void fn_0060ef20(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 0060ef20 MOV EDI,dword ptr [EAX] */
    c->eip = 0x60ef20u; recomp_jump(c, 0x60ef22u); return;
}
__attribute__((noinline)) void fn_0060ef22(X86 *RECOMP_CTX c) {
    {   /* 0060ef22 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60ef24u; recomp_jump(c, 0x60ee60u); return; }  /* 0060ef24 JNE 0x60ee60 */
    c->eip = 0x60ef24u; recomp_jump(c, 0x60ef2au); return;
}
__attribute__((noinline)) void fn_0060ef2a(X86 *RECOMP_CTX c) {
    {   /* 0060ef2a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x60ef2au; recomp_jump(c, 0x60ef2bu); return;
}
__attribute__((noinline)) void fn_0060ef2b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060ef2b MOV ECX,ESI */
    {   /* 0060ef2d CALL 0x60b300 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ef32u);
        recomp_call(c, 0x60b300u);
    }
    c->eip = 0x60ef2du; recomp_jump(c, 0x60ef32u); return;
}
__attribute__((noinline)) void fn_0060ef32(X86 *RECOMP_CTX c) {
    {   /* 0060ef32 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060ef33 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060ef34 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060ef35 RET 0x4 */
}
__attribute__((noinline)) void fn_0060ef40(X86 *RECOMP_CTX c) {
    {   /* 0060ef40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ef41 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060ef42 MOV ESI,ECX */
    {   /* 0060ef44 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ef49u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60ef44u; recomp_jump(c, 0x60ef49u); return;
}
__attribute__((noinline)) void fn_0060ef49(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0060ef49 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0060ef4d CMP EDI,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x60ef4fu; recomp_jump(c, 0x60efbeu); return; }  /* 0060ef4f JNE 0x60efbe */
    c->eip = 0x60ef4fu; recomp_jump(c, 0x60ef51u); return;
}
__attribute__((noinline)) void fn_0060ef51(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060ef51 MOV ECX,ESI */
    {   /* 0060ef53 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ef58u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60ef53u; recomp_jump(c, 0x60ef58u); return;
}
__attribute__((noinline)) void fn_0060ef58(X86 *RECOMP_CTX c) {
    {   /* 0060ef58 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ef5au; recomp_jump(c, 0x60ef9fu); return; }  /* 0060ef5a JE 0x60ef9f */
    c->eip = 0x60ef5au; recomp_jump(c, 0x60ef5cu); return;
}
__attribute__((noinline)) void fn_0060ef5c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060ef5c MOV ECX,ESI */
    {   /* 0060ef5e CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ef63u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60ef5eu; recomp_jump(c, 0x60ef63u); return;
}
__attribute__((noinline)) void fn_0060ef63(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060ef63 MOV ECX,EAX */
    {   /* 0060ef65 CALL 0x5d2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ef6au);
        recomp_call(c, 0x5d2450u);
    }
    c->eip = 0x60ef65u; recomp_jump(c, 0x60ef6au); return;
}
__attribute__((noinline)) void fn_0060ef6a(X86 *RECOMP_CTX c) {
    {   /* 0060ef6a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ef6cu; recomp_jump(c, 0x60ef9fu); return; }  /* 0060ef6c JE 0x60ef9f */
    c->eip = 0x60ef6cu; recomp_jump(c, 0x60ef6eu); return;
}
__attribute__((noinline)) void fn_0060ef6e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060ef6e MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060ef71 CALL 0x5d2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ef76u);
        recomp_call(c, 0x5d2450u);
    }
    c->eip = 0x60ef71u; recomp_jump(c, 0x60ef76u); return;
}
__attribute__((noinline)) void fn_0060ef76(X86 *RECOMP_CTX c) {
    {   /* 0060ef76 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60ef78u; recomp_jump(c, 0x60ef9fu); return; }  /* 0060ef78 JNE 0x60ef9f */
    c->eip = 0x60ef78u; recomp_jump(c, 0x60ef7au); return;
}
__attribute__((noinline)) void fn_0060ef7a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060ef7a MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060ef7d CALL 0x5d6780 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ef82u);
        recomp_call(c, 0x5d6780u);
    }
    c->eip = 0x60ef7du; recomp_jump(c, 0x60ef82u); return;
}
__attribute__((noinline)) void fn_0060ef82(X86 *RECOMP_CTX c) {
    {   /* 0060ef82 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60ef84u; recomp_jump(c, 0x60ef9fu); return; }  /* 0060ef84 JNE 0x60ef9f */
    c->eip = 0x60ef84u; recomp_jump(c, 0x60ef86u); return;
}
__attribute__((noinline)) void fn_0060ef86(X86 *RECOMP_CTX c) {
    {   /* 0060ef86 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060ef88 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0060ef8a SETE CL */
    {   /* 0060ef8d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[1];  /* 0060ef8f MOV EAX,ECX */
    {   /* 0060ef91 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ef92 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060ef93 MOV ECX,ESI */
    {   /* 0060ef95 CALL 0x60b3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ef9au);
        recomp_call(c, 0x60b3b0u);
    }
    c->eip = 0x60ef95u; recomp_jump(c, 0x60ef9au); return;
}
__attribute__((noinline)) void fn_0060ef9a(X86 *RECOMP_CTX c) {
    {   /* 0060ef9a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060ef9b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060ef9c RET 0x4 */
}
__attribute__((noinline)) void fn_0060ef9f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x174u))) & 0xffu);  /* 0060ef9f MOV AL,byte ptr [ESI + 0x174] */
    {   /* 0060efa5 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060efa7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0060efa9 SETE CL */
    {   /* 0060efac PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[1];  /* 0060efae MOV EAX,ECX */
    {   /* 0060efb0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060efb1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060efb2 MOV ECX,ESI */
    {   /* 0060efb4 CALL 0x60b3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60efb9u);
        recomp_call(c, 0x60b3b0u);
    }
    c->eip = 0x60efb4u; recomp_jump(c, 0x60efb9u); return;
}
__attribute__((noinline)) void fn_0060efb9(X86 *RECOMP_CTX c) {
    {   /* 0060efb9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060efba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060efbb RET 0x4 */
}
__attribute__((noinline)) void fn_0060efbe(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0060efbe MOV EAX,0x1 */
    {   /* 0060efc3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060efc4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060efc5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060efc6 MOV ECX,ESI */
    {   /* 0060efc8 CALL 0x60b3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60efcdu);
        recomp_call(c, 0x60b3b0u);
    }
    c->eip = 0x60efc8u; recomp_jump(c, 0x60efcdu); return;
}
__attribute__((noinline)) void fn_0060efcd(X86 *RECOMP_CTX c) {
    {   /* 0060efcd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060efce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060efcf RET 0x4 */
}
__attribute__((noinline)) void fn_0060efe0(X86 *RECOMP_CTX c) {
    {   /* 0060efe0 SUB ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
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
    {   /* 0060efe3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060efe4 MOV ESI,ECX */
    {   /* 0060efe6 CMP dword ptr [ESI + 0x74],0x3 */
        uint32_t ad_ = (c->r[6] + 0x74u);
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
    if (!c->eflags_zf) { c->eip = 0x60efeau; recomp_jump(c, 0x60f8c3u); return; }  /* 0060efea JNE 0x60f8c3 */
    c->eip = 0x60efeau; recomp_jump(c, 0x60eff0u); return;
}
__attribute__((noinline)) void fn_0060eff0(X86 *RECOMP_CTX c) {
    {   /* 0060eff0 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60eff5u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60eff0u; recomp_jump(c, 0x60eff5u); return;
}
__attribute__((noinline)) void fn_0060eff5(X86 *RECOMP_CTX c) {
    {   /* 0060eff5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60eff7u; recomp_jump(c, 0x60f8c3u); return; }  /* 0060eff7 JE 0x60f8c3 */
    c->eip = 0x60eff7u; recomp_jump(c, 0x60effdu); return;
}
__attribute__((noinline)) void fn_0060effd(X86 *RECOMP_CTX c) {
    {   /* 0060effd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060effe PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060efff MOV ECX,ESI */
    wr32((c->r[6] + 0x50u), (uint32_t)(0xffu));  /* 0060f001 MOV dword ptr [ESI + 0x50],0xff */
    {   /* 0060f008 CALL 0x6061f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f00du);
        recomp_call(c, 0x6061f0u);
    }
    c->eip = 0x60f008u; recomp_jump(c, 0x60f00du); return;
}
__attribute__((noinline)) void fn_0060f00d(X86 *RECOMP_CTX c) {
    {   /* 0060f00d FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x40u))) & 0xffu);  /* 0060f011 MOV BL,byte ptr [ESP + 0x40] */
    {   /* 0060f015 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f017u; recomp_jump(c, 0x60f03au); return; }  /* 0060f017 JE 0x60f03a */
    c->eip = 0x60f017u; recomp_jump(c, 0x60f019u); return;
}
__attribute__((noinline)) void fn_0060f019(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0060f019 MOV EDI,dword ptr [ESI + 0x3c] */
    c->r[0] = rd32(c->r[7]);  /* 0060f01c MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060f01e MOV ECX,EDI */
    {   /* 0060f020 CALL dword ptr [EAX + 0x26c] */
        uint32_t t_ = rd32((c->r[0] + 0x26cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60f026u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f020u; recomp_jump(c, 0x60f026u); return;
}
__attribute__((noinline)) void fn_0060f026(X86 *RECOMP_CTX c) {
    {   /* 0060f026 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[7]);  /* 0060f02a MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060f02c MOV ECX,EDI */
    {   /* 0060f02e CALL dword ptr [EDX + 0xec] */
        uint32_t t_ = rd32((c->r[2] + 0xecu));
        c->r[4] -= 4; wr32(c->r[4], 0x60f034u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f02eu; recomp_jump(c, 0x60f034u); return;
}
__attribute__((noinline)) void fn_0060f034(X86 *RECOMP_CTX c) {
    {   /* 0060f034 FMUL float ptr [ESP + 0x34] */
        double v_ = (double)rdf32((c->r[4] + 0x34u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->eip = 0x60f038u; recomp_jump(c, 0x60f041u); return;  /* 0060f038 JMP 0x60f041 */
}
__attribute__((noinline)) void fn_0060f03a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f03a MOV ECX,ESI */
    {   /* 0060f03c CALL 0x603820 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f041u);
        recomp_call(c, 0x603820u);
    }
    c->eip = 0x60f03cu; recomp_jump(c, 0x60f041u); return;
}
__attribute__((noinline)) void fn_0060f041(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f041 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060f044 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[1]);  /* 0060f048 MOV EAX,dword ptr [ECX] */
    {   /* 0060f04a PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f04c CALL dword ptr [EAX + 0x164] */
        uint32_t t_ = rd32((c->r[0] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f052u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f04cu; recomp_jump(c, 0x60f052u); return;
}
__attribute__((noinline)) void fn_0060f052(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060f052 MOV ECX,EAX */
    {   /* 0060f054 CALL 0x469eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f059u);
        recomp_call(c, 0x469eb0u);
    }
    c->eip = 0x60f054u; recomp_jump(c, 0x60f059u); return;
}
__attribute__((noinline)) void fn_0060f059(X86 *RECOMP_CTX c) {
    {   /* 0060f059 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f05a CALL 0x510660 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f05fu);
        recomp_call(c, 0x510660u);
    }
    c->eip = 0x60f05au; recomp_jump(c, 0x60f05fu); return;
}
__attribute__((noinline)) void fn_0060f05f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f05f MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0060f062 MOV EDX,dword ptr [ECX] */
    {   /* 0060f064 ADD ESP,0x4 */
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
    {   /* 0060f067 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x2cu), (uint8_t)((uint8_t)c->r[0]));  /* 0060f069 MOV byte ptr [ESP + 0x2c],AL */
    {   /* 0060f06d CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f073u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f06du; recomp_jump(c, 0x60f073u); return;
}
__attribute__((noinline)) void fn_0060f073(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060f073 MOV ECX,EAX */
    {   /* 0060f075 CALL 0x469ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f07au);
        recomp_call(c, 0x469ee0u);
    }
    c->eip = 0x60f075u; recomp_jump(c, 0x60f07au); return;
}
__attribute__((noinline)) void fn_0060f07a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f07a MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060f07d CMP EAX,0x2 */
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
    wr8((c->r[4] + 0xdu), (uint8_t)((c->eflags_zf) ? 1u : 0u));  /* 0060f080 SETE byte ptr [ESP + 0xd] */
    {   /* 0060f085 CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f08au);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x60f085u; recomp_jump(c, 0x60f08au); return;
}
__attribute__((noinline)) void fn_0060f08a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f08a MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060f08d CMP EAX,0x3 */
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
    wr8((c->r[4] + 0xfu), (uint8_t)((c->eflags_zf) ? 1u : 0u));  /* 0060f090 SETE byte ptr [ESP + 0xf] */
    {   /* 0060f095 CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f09au);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x60f095u; recomp_jump(c, 0x60f09au); return;
}
__attribute__((noinline)) void fn_0060f09a(X86 *RECOMP_CTX c) {
    {   /* 0060f09a CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f09du; recomp_jump(c, 0x60f0b1u); return; }  /* 0060f09d JE 0x60f0b1 */
    c->eip = 0x60f09du; recomp_jump(c, 0x60f09fu); return;
}
__attribute__((noinline)) void fn_0060f09f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f09f MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060f0a2 CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f0a7u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x60f0a2u; recomp_jump(c, 0x60f0a7u); return;
}
__attribute__((noinline)) void fn_0060f0a7(X86 *RECOMP_CTX c) {
    {   /* 0060f0a7 CMP EAX,0x8 */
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
    wr8((c->r[4] + 0xcu), (uint8_t)(0x0u));  /* 0060f0aa MOV byte ptr [ESP + 0xc],0x0 */
    if (!c->eflags_zf) { c->eip = 0x60f0afu; recomp_jump(c, 0x60f0b6u); return; }  /* 0060f0af JNE 0x60f0b6 */
    c->eip = 0x60f0afu; recomp_jump(c, 0x60f0b1u); return;
}
__attribute__((noinline)) void fn_0060f0b1(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0xcu), (uint8_t)(0x1u));  /* 0060f0b1 MOV byte ptr [ESP + 0xc],0x1 */
    c->eip = 0x60f0b1u; recomp_jump(c, 0x60f0b6u); return;
}
__attribute__((noinline)) void fn_0060f0b6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f0b6 MOV ECX,ESI */
    {   /* 0060f0b8 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f0bdu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f0b8u; recomp_jump(c, 0x60f0bdu); return;
}
__attribute__((noinline)) void fn_0060f0bd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060f0bd MOV ECX,EAX */
    {   /* 0060f0bf CALL 0x5d9f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f0c4u);
        recomp_call(c, 0x5d9f40u);
    }
    c->eip = 0x60f0bfu; recomp_jump(c, 0x60f0c4u); return;
}
__attribute__((noinline)) void fn_0060f0c4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f0c4 MOV ECX,ESI */
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[0]));  /* 0060f0c6 MOV byte ptr [ESP + 0x20],AL */
    {   /* 0060f0ca CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f0cfu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f0cau; recomp_jump(c, 0x60f0cfu); return;
}
__attribute__((noinline)) void fn_0060f0cf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060f0cf MOV ECX,EAX */
    {   /* 0060f0d1 CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f0d6u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x60f0d1u; recomp_jump(c, 0x60f0d6u); return;
}
__attribute__((noinline)) void fn_0060f0d6(X86 *RECOMP_CTX c) {
    {   /* 0060f0d6 CMP EAX,0x3 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0060f0d9 SETE AL */
    c->r[1] = c->r[6];  /* 0060f0dc MOV ECX,ESI */
    wr8((c->r[4] + 0x38u), (uint8_t)((uint8_t)c->r[0]));  /* 0060f0de MOV byte ptr [ESP + 0x38],AL */
    {   /* 0060f0e2 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f0e7u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f0e2u; recomp_jump(c, 0x60f0e7u); return;
}
__attribute__((noinline)) void fn_0060f0e7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060f0e7 MOV ECX,EAX */
    {   /* 0060f0e9 CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f0eeu);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x60f0e9u; recomp_jump(c, 0x60f0eeu); return;
}
__attribute__((noinline)) void fn_0060f0ee(X86 *RECOMP_CTX c) {
    {   /* 0060f0ee CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f0f1u; recomp_jump(c, 0x60f10bu); return; }  /* 0060f0f1 JE 0x60f10b */
    c->eip = 0x60f0f1u; recomp_jump(c, 0x60f0f3u); return;
}
__attribute__((noinline)) void fn_0060f0f3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f0f3 MOV ECX,ESI */
    {   /* 0060f0f5 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f0fau);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f0f5u; recomp_jump(c, 0x60f0fau); return;
}
__attribute__((noinline)) void fn_0060f0fa(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060f0fa MOV ECX,EAX */
    {   /* 0060f0fc CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f101u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x60f0fcu; recomp_jump(c, 0x60f101u); return;
}
__attribute__((noinline)) void fn_0060f101(X86 *RECOMP_CTX c) {
    {   /* 0060f101 CMP EAX,0x8 */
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
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x0u));  /* 0060f104 MOV byte ptr [ESP + 0x1c],0x0 */
    if (!c->eflags_zf) { c->eip = 0x60f109u; recomp_jump(c, 0x60f110u); return; }  /* 0060f109 JNE 0x60f110 */
    c->eip = 0x60f109u; recomp_jump(c, 0x60f10bu); return;
}
__attribute__((noinline)) void fn_0060f10b(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x1u));  /* 0060f10b MOV byte ptr [ESP + 0x1c],0x1 */
    c->eip = 0x60f10bu; recomp_jump(c, 0x60f110u); return;
}
__attribute__((noinline)) void fn_0060f110(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f110 MOV ECX,ESI */
    {   /* 0060f112 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f117u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f112u; recomp_jump(c, 0x60f117u); return;
}
__attribute__((noinline)) void fn_0060f117(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0060f117 MOV EDX,dword ptr [EAX] */
    {   /* 0060f119 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0060f11b MOV ECX,EAX */
    {   /* 0060f11d CALL dword ptr [EDX + 0x334] */
        uint32_t t_ = rd32((c->r[2] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f123u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f11du; recomp_jump(c, 0x60f123u); return;
}
__attribute__((noinline)) void fn_0060f123(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f123 MOV ECX,ESI */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 0060f125 MOV byte ptr [ESP + 0xe],AL */
    {   /* 0060f129 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f12eu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f129u; recomp_jump(c, 0x60f12eu); return;
}
__attribute__((noinline)) void fn_0060f12e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060f12e MOV ECX,EAX */
    {   /* 0060f130 CALL 0x5d9f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f135u);
        recomp_call(c, 0x5d9f70u);
    }
    c->eip = 0x60f130u; recomp_jump(c, 0x60f135u); return;
}
__attribute__((noinline)) void fn_0060f135(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f135 MOV ECX,ESI */
    wr8((c->r[4] + 0x34u), (uint8_t)((uint8_t)c->r[0]));  /* 0060f137 MOV byte ptr [ESP + 0x34],AL */
    {   /* 0060f13b CALL 0x601fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f140u);
        recomp_call(c, 0x601fb0u);
    }
    c->eip = 0x60f13bu; recomp_jump(c, 0x60f140u); return;
}
__attribute__((noinline)) void fn_0060f140(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0060f140 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0060f144 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0060f148 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f14a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f14b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060f14c MOV ECX,ESI */
    {   /* 0060f14e CALL 0x6025b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f153u);
        recomp_call(c, 0x6025b0u);
    }
    c->eip = 0x60f14eu; recomp_jump(c, 0x60f153u); return;
}
__attribute__((noinline)) void fn_0060f153(X86 *RECOMP_CTX c) {
    {   /* 0060f153 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f155u; recomp_jump(c, 0x60f8c1u); return; }  /* 0060f155 JE 0x60f8c1 */
    c->eip = 0x60f155u; recomp_jump(c, 0x60f15bu); return;
}
__attribute__((noinline)) void fn_0060f15b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x3cu));  /* 0060f15b MOV EDX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[2] + 0x58u));  /* 0060f15e MOV ECX,dword ptr [EDX + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0060f161 MOV EAX,dword ptr [ECX] */
    {   /* 0060f163 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f164 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f166 CALL dword ptr [EAX + 0xf4] */
        uint32_t t_ = rd32((c->r[0] + 0xf4u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f16cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f166u; recomp_jump(c, 0x60f16cu); return;
}
__attribute__((noinline)) void fn_0060f16c(X86 *RECOMP_CTX c) {
    {   /* 0060f16c TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = c->r[0];  /* 0060f16e MOV EBP,EAX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[5]));  /* 0060f170 MOV dword ptr [ESP + 0x34],EBP */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0060f174 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x60f17cu; recomp_jump(c, 0x60f18du); return; }  /* 0060f17c JE 0x60f18d */
    c->eip = 0x60f17cu; recomp_jump(c, 0x60f17eu); return;
}
__attribute__((noinline)) void fn_0060f17e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f17e MOV ECX,ESI */
    {   /* 0060f180 CALL 0x601fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f185u);
        recomp_call(c, 0x601fb0u);
    }
    c->eip = 0x60f180u; recomp_jump(c, 0x60f185u); return;
}
__attribute__((noinline)) void fn_0060f185(X86 *RECOMP_CTX c) {
    {   /* 0060f185 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f187u; recomp_jump(c, 0x60f18du); return; }  /* 0060f187 JNE 0x60f18d */
    c->eip = 0x60f187u; recomp_jump(c, 0x60f189u); return;
}
__attribute__((noinline)) void fn_0060f189(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0060f189 MOV BL,0x1 */
    c->eip = 0x60f18bu; recomp_jump(c, 0x60f18fu); return;  /* 0060f18b JMP 0x60f18f */
}
__attribute__((noinline)) void fn_0060f18d(X86 *RECOMP_CTX c) {
    {   /* 0060f18d XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60f18du; recomp_jump(c, 0x60f18fu); return;
}
__attribute__((noinline)) void fn_0060f18f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x44u))) & 0xffu);  /* 0060f18f MOV AL,byte ptr [ESP + 0x44] */
    {   /* 0060f193 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f195u; recomp_jump(c, 0x60f1a9u); return; }  /* 0060f195 JNE 0x60f1a9 */
    c->eip = 0x60f195u; recomp_jump(c, 0x60f197u); return;
}
__attribute__((noinline)) void fn_0060f197(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f197 MOV ECX,ESI */
    {   /* 0060f199 CALL 0x601fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f19eu);
        recomp_call(c, 0x601fb0u);
    }
    c->eip = 0x60f199u; recomp_jump(c, 0x60f19eu); return;
}
__attribute__((noinline)) void fn_0060f19e(X86 *RECOMP_CTX c) {
    {   /* 0060f19e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f1a0u; recomp_jump(c, 0x60f1adu); return; }  /* 0060f1a0 JNE 0x60f1ad */
    c->eip = 0x60f1a0u; recomp_jump(c, 0x60f1a2u); return;
}
__attribute__((noinline)) void fn_0060f1a2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0060f1a2 MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 0060f1a5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f1a7u; recomp_jump(c, 0x60f1adu); return; }  /* 0060f1a7 JE 0x60f1ad */
    c->eip = 0x60f1a7u; recomp_jump(c, 0x60f1a9u); return;
}
__attribute__((noinline)) void fn_0060f1a9(X86 *RECOMP_CTX c) {
    {   /* 0060f1a9 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f1abu; recomp_jump(c, 0x60f207u); return; }  /* 0060f1ab JE 0x60f207 */
    c->eip = 0x60f1abu; recomp_jump(c, 0x60f1adu); return;
}
__attribute__((noinline)) void fn_0060f1ad(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f1ad MOV ECX,ESI */
    {   /* 0060f1af CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f1b4u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f1afu; recomp_jump(c, 0x60f1b4u); return;
}
__attribute__((noinline)) void fn_0060f1b4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0060f1b4 MOV ECX,dword ptr [ESP + 0x38] */
    c->r[2] = rd32(c->r[0]);  /* 0060f1b8 MOV EDX,dword ptr [EAX] */
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0060f1ba MOV EDI,dword ptr [ESI + 0x3c] */
    c->r[5] = rd32((c->r[6] + 0x70u));  /* 0060f1bd MOV EBP,dword ptr [ESI + 0x70] */
    {   /* 0060f1c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0060f1c1 MOV ECX,EAX */
    {   /* 0060f1c3 CALL dword ptr [EDX + 0x19c] */
        uint32_t t_ = rd32((c->r[2] + 0x19cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60f1c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f1c3u; recomp_jump(c, 0x60f1c9u); return;
}
__attribute__((noinline)) void fn_0060f1c9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0060f1c9 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0060f1cd TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0060f1cf SETE CL */
    {   /* 0060f1d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0060f1d3 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0060f1d7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 0060f1d8 MOV EAX,dword ptr [EDI] */
    {   /* 0060f1da PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f1db PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f1dc PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060f1de MOV ECX,EDI */
    {   /* 0060f1e0 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f1e6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f1e0u; recomp_jump(c, 0x60f1e6u); return;
}
__attribute__((noinline)) void fn_0060f1e6(X86 *RECOMP_CTX c) {
    {   /* 0060f1e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060f1e7 MOV ECX,ESI */
    {   /* 0060f1e9 CALL 0x602820 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f1eeu);
        recomp_call(c, 0x602820u);
    }
    c->eip = 0x60f1e9u; recomp_jump(c, 0x60f1eeu); return;
}
__attribute__((noinline)) void fn_0060f1ee(X86 *RECOMP_CTX c) {
    {   /* 0060f1ee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060f1ef MOV ECX,EDI */
    {   /* 0060f1f1 CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f1f6u);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60f1f1u; recomp_jump(c, 0x60f1f6u); return;
}
__attribute__((noinline)) void fn_0060f1f6(X86 *RECOMP_CTX c) {
    {   /* 0060f1f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f1f7 CALL 0x53b440 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f1fcu);
        recomp_call(c, 0x53b440u);
    }
    c->eip = 0x60f1f7u; recomp_jump(c, 0x60f1fcu); return;
}
__attribute__((noinline)) void fn_0060f1fc(X86 *RECOMP_CTX c) {
    {   /* 0060f1fc FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x54u));  /* 0060f200 MOV EBP,dword ptr [ESP + 0x54] */
    {   /* 0060f204 ADD ESP,0x20 */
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
    c->eip = 0x60f204u; recomp_jump(c, 0x60f207u); return;
}
__attribute__((noinline)) void fn_0060f207(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x7cu));  /* 0060f207 MOV ECX,dword ptr [ESI + 0x7c] */
    {   /* 0060f20a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x0u));  /* 0060f20c MOV dword ptr [ESP + 0x44],0x0 */
    if (c->eflags_zf) { c->eip = 0x60f214u; recomp_jump(c, 0x60f29du); return; }  /* 0060f214 JE 0x60f29d */
    c->eip = 0x60f214u; recomp_jump(c, 0x60f21au); return;
}
__attribute__((noinline)) void fn_0060f21a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x44u)));  /* 0060f21a FLD float ptr [ESI + 0x44] */
    {   /* 0060f21d FSUB float ptr [ESI + 0x104] */
        double v_ = (double)rdf32((c->r[6] + 0x104u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0060f223 FCOMP float ptr [ESI + 0x108] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x108u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f229 FNSTSW AX */
    {   /* 0060f22b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f22eu; recomp_jump(c, 0x60f29du); return; }  /* 0060f22e JNE 0x60f29d */
    c->eip = 0x60f22eu; recomp_jump(c, 0x60f230u); return;
}
__attribute__((noinline)) void fn_0060f230(X86 *RECOMP_CTX c) {
    {   /* 0060f230 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f232 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f234 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060f235 MOV ECX,ESI */
    {   /* 0060f237 CALL 0x6049f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f23cu);
        recomp_call(c, 0x6049f0u);
    }
    c->eip = 0x60f237u; recomp_jump(c, 0x60f23cu); return;
}
__attribute__((noinline)) void fn_0060f23c(X86 *RECOMP_CTX c) {
    {   /* 0060f23c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f23eu; recomp_jump(c, 0x60f29du); return; }  /* 0060f23e JE 0x60f29d */
    c->eip = 0x60f23eu; recomp_jump(c, 0x60f240u); return;
}
__attribute__((noinline)) void fn_0060f240(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f240 MOV ECX,ESI */
    {   /* 0060f242 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f247u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f242u; recomp_jump(c, 0x60f247u); return;
}
__attribute__((noinline)) void fn_0060f247(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0060f247 MOV EDX,dword ptr [EAX] */
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0060f249 MOV EDI,dword ptr [ESI + 0x3c] */
    {   /* 0060f24c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0060f24e MOV ECX,EAX */
    {   /* 0060f250 CALL dword ptr [EDX + 0x19c] */
        uint32_t t_ = rd32((c->r[2] + 0x19cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60f256u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f250u; recomp_jump(c, 0x60f256u); return;
}
__attribute__((noinline)) void fn_0060f256(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0060f256 MOV ECX,dword ptr [ESP + 0x28] */
    c->r[2] = rd32(c->r[7]);  /* 0060f25a MOV EDX,dword ptr [EDI] */
    {   /* 0060f25c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0060f25d MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0060f261 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f262 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f264 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f265 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060f267 MOV ECX,EDI */
    {   /* 0060f269 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f26fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f269u; recomp_jump(c, 0x60f26fu); return;
}
__attribute__((noinline)) void fn_0060f26f(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[7]);  /* 0060f26f MOV EBX,dword ptr [EDI] */
    {   /* 0060f271 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x7cu));  /* 0060f272 MOV EAX,dword ptr [ESI + 0x7c] */
    c->r[1] = rd32(c->r[0]);  /* 0060f275 MOV ECX,dword ptr [EAX] */
    {   /* 0060f277 ADD ECX,0xc */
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
    {   /* 0060f27a CALL 0x414b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f27fu);
        recomp_call(c, 0x414b20u);
    }
    c->eip = 0x60f27au; recomp_jump(c, 0x60f27fu); return;
}
__attribute__((noinline)) void fn_0060f27f(X86 *RECOMP_CTX c) {
    {   /* 0060f27f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060f280 MOV ECX,EDI */
    {   /* 0060f282 CALL dword ptr [EBX + 0x284] */
        uint32_t t_ = rd32((c->r[3] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f288u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f282u; recomp_jump(c, 0x60f288u); return;
}
__attribute__((noinline)) void fn_0060f288(X86 *RECOMP_CTX c) {
    {   /* 0060f288 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060f289 MOV ECX,EDI */
    {   /* 0060f28b CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f290u);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60f28bu; recomp_jump(c, 0x60f290u); return;
}
__attribute__((noinline)) void fn_0060f290(X86 *RECOMP_CTX c) {
    {   /* 0060f290 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f291 CALL 0x53b440 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f296u);
        recomp_call(c, 0x53b440u);
    }
    c->eip = 0x60f291u; recomp_jump(c, 0x60f296u); return;
}
__attribute__((noinline)) void fn_0060f296(X86 *RECOMP_CTX c) {
    {   /* 0060f296 FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060f29a ADD ESP,0x20 */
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
    c->eip = 0x60f29au; recomp_jump(c, 0x60f29du); return;
}
__attribute__((noinline)) void fn_0060f29d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0060f29d MOV AL,byte ptr [ESP + 0x12] */
    {   /* 0060f2a1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f2a3u; recomp_jump(c, 0x60f2e8u); return; }  /* 0060f2a3 JNE 0x60f2e8 */
    c->eip = 0x60f2a3u; recomp_jump(c, 0x60f2a5u); return;
}
__attribute__((noinline)) void fn_0060f2a5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f2a5 MOV ECX,ESI */
    {   /* 0060f2a7 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f2acu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f2a7u; recomp_jump(c, 0x60f2acu); return;
}
__attribute__((noinline)) void fn_0060f2ac(X86 *RECOMP_CTX c) {
    {   /* 0060f2ac CMP EAX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[0], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f2b2u; recomp_jump(c, 0x60f2e8u); return; }  /* 0060f2b2 JE 0x60f2e8 */
    c->eip = 0x60f2b2u; recomp_jump(c, 0x60f2b4u); return;
}
__attribute__((noinline)) void fn_0060f2b4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0060f2b4 FLD float ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[6] + 0x7cu));  /* 0060f2b8 MOV EAX,dword ptr [ESI + 0x7c] */
    {   /* 0060f2bb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060f2bd FADD float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0060f2c3 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x60f2c7u; recomp_jump(c, 0x60f2e8u); return; }  /* 0060f2c7 JE 0x60f2e8 */
    c->eip = 0x60f2c7u; recomp_jump(c, 0x60f2c9u); return;
}
__attribute__((noinline)) void fn_0060f2c9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 0060f2c9 FLD float ptr [ESP + 0x44] */
    {   /* 0060f2cd FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f2d3 FNSTSW AX */
    {   /* 0060f2d5 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f2d8u; recomp_jump(c, 0x60f2e8u); return; }  /* 0060f2d8 JNE 0x60f2e8 */
    c->eip = 0x60f2d8u; recomp_jump(c, 0x60f2dau); return;
}
__attribute__((noinline)) void fn_0060f2da(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x44u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ec940u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0060f2e4 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x60f2e4u; recomp_jump(c, 0x60f2e8u); return;
}
__attribute__((noinline)) void fn_0060f2e8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0060f2e8 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0060f2ec MOV EDI,dword ptr [ESI + 0x3c] */
    c->r[0] = rd32(c->r[7]);  /* 0060f2ef MOV EAX,dword ptr [EDI] */
    {   /* 0060f2f1 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0060f2f3 SETNE DL */
    {   /* 0060f2f6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060f2f7 MOV ECX,EDI */
    {   /* 0060f2f9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f2fa PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f2fc CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f302u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f2fcu; recomp_jump(c, 0x60f302u); return;
}
__attribute__((noinline)) void fn_0060f302(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0060f302 MOV EDX,dword ptr [EDI] */
    {   /* 0060f304 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f305 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060f307 MOV ECX,EDI */
    {   /* 0060f309 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f30fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f309u; recomp_jump(c, 0x60f30fu); return;
}
__attribute__((noinline)) void fn_0060f30f(X86 *RECOMP_CTX c) {
    {   /* 0060f30f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060f310 MOV ECX,EDI */
    {   /* 0060f312 CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f317u);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60f312u; recomp_jump(c, 0x60f317u); return;
}
__attribute__((noinline)) void fn_0060f317(X86 *RECOMP_CTX c) {
    {   /* 0060f317 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f318 CALL 0x53b390 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f31du);
        recomp_call(c, 0x53b390u);
    }
    c->eip = 0x60f318u; recomp_jump(c, 0x60f31du); return;
}
__attribute__((noinline)) void fn_0060f31d(X86 *RECOMP_CTX c) {
    {   /* 0060f31d FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x27u))) & 0xffu);  /* 0060f321 MOV AL,byte ptr [ESP + 0x27] */
    {   /* 0060f325 ADD ESP,0x14 */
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
    {   /* 0060f328 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f32au; recomp_jump(c, 0x60f334u); return; }  /* 0060f32a JE 0x60f334 */
    c->eip = 0x60f32au; recomp_jump(c, 0x60f32cu); return;
}
__attribute__((noinline)) void fn_0060f32c(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x44u), (uint32_t)(0x0u));  /* 0060f32c MOV dword ptr [ESP + 0x44],0x0 */
    c->eip = 0x60f32cu; recomp_jump(c, 0x60f334u); return;
}
__attribute__((noinline)) void fn_0060f334(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f334 MOV ECX,ESI */
    {   /* 0060f336 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f33bu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f336u; recomp_jump(c, 0x60f33bu); return;
}
__attribute__((noinline)) void fn_0060f33b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0060f33b MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0060f33d MOV ECX,EAX */
    {   /* 0060f33f CALL dword ptr [EDX + 0x1a0] */
        uint32_t t_ = rd32((c->r[2] + 0x1a0u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f345u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f33fu; recomp_jump(c, 0x60f345u); return;
}
__attribute__((noinline)) void fn_0060f345(X86 *RECOMP_CTX c) {
    {   /* 0060f345 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f347u; recomp_jump(c, 0x60f3a8u); return; }  /* 0060f347 JNE 0x60f3a8 */
    c->eip = 0x60f347u; recomp_jump(c, 0x60f349u); return;
}
__attribute__((noinline)) void fn_0060f349(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f349 MOV ECX,ESI */
    {   /* 0060f34b CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f350u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f34bu; recomp_jump(c, 0x60f350u); return;
}
__attribute__((noinline)) void fn_0060f350(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0060f350 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0060f352 MOV ECX,EAX */
    {   /* 0060f354 CALL dword ptr [EDX + 0x19c] */
        uint32_t t_ = rd32((c->r[2] + 0x19cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60f35au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f354u; recomp_jump(c, 0x60f35au); return;
}
__attribute__((noinline)) void fn_0060f35a(X86 *RECOMP_CTX c) {
    {   /* 0060f35a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f35cu; recomp_jump(c, 0x60f3a8u); return; }  /* 0060f35c JNE 0x60f3a8 */
    c->eip = 0x60f35cu; recomp_jump(c, 0x60f35eu); return;
}
__attribute__((noinline)) void fn_0060f35e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f35e MOV ECX,ESI */
    {   /* 0060f360 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f365u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f360u; recomp_jump(c, 0x60f365u); return;
}
__attribute__((noinline)) void fn_0060f365(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060f365 MOV ECX,EAX */
    {   /* 0060f367 CALL 0x5d47e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f36cu);
        recomp_call(c, 0x5d47e0u);
    }
    c->eip = 0x60f367u; recomp_jump(c, 0x60f36cu); return;
}
__attribute__((noinline)) void fn_0060f36c(X86 *RECOMP_CTX c) {
    {   /* 0060f36c CMP EAX,0x3 */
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
    if (c->eflags_zf) { c->eip = 0x60f36fu; recomp_jump(c, 0x60f3a8u); return; }  /* 0060f36f JE 0x60f3a8 */
    c->eip = 0x60f36fu; recomp_jump(c, 0x60f371u); return;
}
__attribute__((noinline)) void fn_0060f371(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f371 MOV ECX,ESI */
    {   /* 0060f373 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f378u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f373u; recomp_jump(c, 0x60f378u); return;
}
__attribute__((noinline)) void fn_0060f378(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060f378 MOV ECX,EAX */
    {   /* 0060f37a CALL 0x5d4f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f37fu);
        recomp_call(c, 0x5d4f50u);
    }
    c->eip = 0x60f37au; recomp_jump(c, 0x60f37fu); return;
}
__attribute__((noinline)) void fn_0060f37f(X86 *RECOMP_CTX c) {
    {   /* 0060f37f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f381u; recomp_jump(c, 0x60f3a8u); return; }  /* 0060f381 JNE 0x60f3a8 */
    c->eip = 0x60f381u; recomp_jump(c, 0x60f383u); return;
}
__attribute__((noinline)) void fn_0060f383(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f383 MOV ECX,ESI */
    {   /* 0060f385 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f38au);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f385u; recomp_jump(c, 0x60f38au); return;
}
__attribute__((noinline)) void fn_0060f38a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060f38a MOV ECX,EAX */
    {   /* 0060f38c CALL 0x5d47e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f391u);
        recomp_call(c, 0x5d47e0u);
    }
    c->eip = 0x60f38cu; recomp_jump(c, 0x60f391u); return;
}
__attribute__((noinline)) void fn_0060f391(X86 *RECOMP_CTX c) {
    {   /* 0060f391 CMP EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f394u; recomp_jump(c, 0x60f3a8u); return; }  /* 0060f394 JE 0x60f3a8 */
    c->eip = 0x60f394u; recomp_jump(c, 0x60f396u); return;
}
__attribute__((noinline)) void fn_0060f396(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f396 MOV ECX,ESI */
    {   /* 0060f398 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f39du);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f398u; recomp_jump(c, 0x60f39du); return;
}
__attribute__((noinline)) void fn_0060f39d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060f39d MOV ECX,EAX */
    {   /* 0060f39f CALL 0x5d47c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f3a4u);
        recomp_call(c, 0x5d47c0u);
    }
    c->eip = 0x60f39fu; recomp_jump(c, 0x60f3a4u); return;
}
__attribute__((noinline)) void fn_0060f3a4(X86 *RECOMP_CTX c) {
    {   /* 0060f3a4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f3a6u; recomp_jump(c, 0x60f3b0u); return; }  /* 0060f3a6 JNE 0x60f3b0 */
    c->eip = 0x60f3a6u; recomp_jump(c, 0x60f3a8u); return;
}
__attribute__((noinline)) void fn_0060f3a8(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0060f3a8 MOV dword ptr [ESP + 0x18],0x0 */
    c->eip = 0x60f3a8u; recomp_jump(c, 0x60f3b0u); return;
}
__attribute__((noinline)) void fn_0060f3b0(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 0060f3b0 MOV BL,byte ptr [ESP + 0x2c] */
    {   /* 0060f3b4 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f3b6u; recomp_jump(c, 0x60f3c7u); return; }  /* 0060f3b6 JE 0x60f3c7 */
    c->eip = 0x60f3b6u; recomp_jump(c, 0x60f3b8u); return;
}
__attribute__((noinline)) void fn_0060f3b8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0060f3b8 FLD float ptr [ESP + 0x14] */
    {   /* 0060f3bc FCOMP float ptr [ESP + 0x44] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x44u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f3c0 FNSTSW AX */
    {   /* 0060f3c2 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f3c5u; recomp_jump(c, 0x60f3d9u); return; }  /* 0060f3c5 JE 0x60f3d9 */
    c->eip = 0x60f3c5u; recomp_jump(c, 0x60f3c7u); return;
}
__attribute__((noinline)) void fn_0060f3c7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0060f3c7 MOV EAX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0060f3ca MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0060f3cd MOV EDX,dword ptr [ECX] */
    {   /* 0060f3cf CALL dword ptr [EDX + 0x2d8] */
        uint32_t t_ = rd32((c->r[2] + 0x2d8u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f3d5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f3cfu; recomp_jump(c, 0x60f3d5u); return;
}
__attribute__((noinline)) void fn_0060f3d5(X86 *RECOMP_CTX c) {
    {   /* 0060f3d5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f3d7u; recomp_jump(c, 0x60f3e7u); return; }  /* 0060f3d7 JE 0x60f3e7 */
    c->eip = 0x60f3d7u; recomp_jump(c, 0x60f3d9u); return;
}
__attribute__((noinline)) void fn_0060f3d9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x158u))) & 0xffu);  /* 0060f3d9 MOV AL,byte ptr [ESI + 0x158] */
    {   /* 0060f3df TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f3e1u; recomp_jump(c, 0x60f636u); return; }  /* 0060f3e1 JNE 0x60f636 */
    c->eip = 0x60f3e1u; recomp_jump(c, 0x60f3e7u); return;
}
__attribute__((noinline)) void fn_0060f3e7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x158u))) & 0xffu);  /* 0060f3e7 MOV AL,byte ptr [ESI + 0x158] */
    {   /* 0060f3ed TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0060f3ef MOV dword ptr [ESP + 0x14],0x0 */
    wr32((c->r[4] + 0x44u), (uint32_t)(0x0u));  /* 0060f3f7 MOV dword ptr [ESP + 0x44],0x0 */
    if (!c->eflags_zf) { c->eip = 0x60f3ffu; recomp_jump(c, 0x60f409u); return; }  /* 0060f3ff JNE 0x60f409 */
    c->eip = 0x60f3ffu; recomp_jump(c, 0x60f401u); return;
}
__attribute__((noinline)) void fn_0060f401(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0060f401 MOV dword ptr [ESP + 0x18],0x0 */
    c->eip = 0x60f401u; recomp_jump(c, 0x60f409u); return;
}
__attribute__((noinline)) void fn_0060f409(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0060f409 MOV EAX,dword ptr [ESP + 0x14] */
    c->eip = 0x60f409u; recomp_jump(c, 0x60f40du); return;
}
__attribute__((noinline)) void fn_0060f40d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0060f40d MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x60f40du; recomp_jump(c, 0x60f411u); return;
}
__attribute__((noinline)) void fn_0060f411(X86 *RECOMP_CTX c) {
    {   /* 0060f411 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f413u; recomp_jump(c, 0x60f41du); return; }  /* 0060f413 JE 0x60f41d */
    c->eip = 0x60f413u; recomp_jump(c, 0x60f415u); return;
}
__attribute__((noinline)) void fn_0060f415(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x11u))) & 0xffu);  /* 0060f415 MOV AL,byte ptr [ESP + 0x11] */
    {   /* 0060f419 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f41bu; recomp_jump(c, 0x60f42bu); return; }  /* 0060f41b JE 0x60f42b */
    c->eip = 0x60f41bu; recomp_jump(c, 0x60f41du); return;
}
__attribute__((noinline)) void fn_0060f41d(X86 *RECOMP_CTX c) {
    {   /* 0060f41d CMP dword ptr [ESI + 0x6c],0x4 */
        uint32_t ad_ = (c->r[6] + 0x6cu);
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
    if (c->eflags_zf) { c->eip = 0x60f421u; recomp_jump(c, 0x60f42bu); return; }  /* 0060f421 JE 0x60f42b */
    c->eip = 0x60f421u; recomp_jump(c, 0x60f423u); return;
}
__attribute__((noinline)) void fn_0060f423(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 0060f423 MOV AL,byte ptr [ESP + 0x10] */
    {   /* 0060f427 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f429u; recomp_jump(c, 0x60f433u); return; }  /* 0060f429 JE 0x60f433 */
    c->eip = 0x60f429u; recomp_jump(c, 0x60f42bu); return;
}
__attribute__((noinline)) void fn_0060f42b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0060f42b MOV dword ptr [ESP + 0x18],0x0 */
    c->eip = 0x60f42bu; recomp_jump(c, 0x60f433u); return;
}
__attribute__((noinline)) void fn_0060f433(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f433 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0060f436 MOV EDX,dword ptr [ECX] */
    {   /* 0060f438 CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f43eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f438u; recomp_jump(c, 0x60f43eu); return;
}
__attribute__((noinline)) void fn_0060f43e(X86 *RECOMP_CTX c) {
    {   /* 0060f43e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f440u; recomp_jump(c, 0x60f45au); return; }  /* 0060f440 JE 0x60f45a */
    c->eip = 0x60f440u; recomp_jump(c, 0x60f442u); return;
}
__attribute__((noinline)) void fn_0060f442(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f442 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[0] = rd32(c->r[1]);  /* 0060f445 MOV EAX,dword ptr [ECX] */
    {   /* 0060f447 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f449 CALL dword ptr [EAX + 0x164] */
        uint32_t t_ = rd32((c->r[0] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f44fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f449u; recomp_jump(c, 0x60f44fu); return;
}
__attribute__((noinline)) void fn_0060f44f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060f44f MOV ECX,EAX */
    {   /* 0060f451 CALL 0x46b1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f456u);
        recomp_call(c, 0x46b1c0u);
    }
    c->eip = 0x60f451u; recomp_jump(c, 0x60f456u); return;
}
__attribute__((noinline)) void fn_0060f456(X86 *RECOMP_CTX c) {
    {   /* 0060f456 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f458u; recomp_jump(c, 0x60f462u); return; }  /* 0060f458 JNE 0x60f462 */
    c->eip = 0x60f458u; recomp_jump(c, 0x60f45au); return;
}
__attribute__((noinline)) void fn_0060f45a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0060f45a MOV dword ptr [ESP + 0x18],0x0 */
    c->eip = 0x60f45au; recomp_jump(c, 0x60f462u); return;
}
__attribute__((noinline)) void fn_0060f462(X86 *RECOMP_CTX c) {
    {   /* 0060f462 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f464u; recomp_jump(c, 0x60f47cu); return; }  /* 0060f464 JNE 0x60f47c */
    c->eip = 0x60f464u; recomp_jump(c, 0x60f466u); return;
}
__attribute__((noinline)) void fn_0060f466(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f466 MOV ECX,ESI */
    {   /* 0060f468 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f46du);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f468u; recomp_jump(c, 0x60f46du); return;
}
__attribute__((noinline)) void fn_0060f46d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0060f46d MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0060f470 MOV EDX,dword ptr [ECX] */
    {   /* 0060f472 CALL dword ptr [EDX + 0x134] */
        uint32_t t_ = rd32((c->r[2] + 0x134u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f478u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f472u; recomp_jump(c, 0x60f478u); return;
}
__attribute__((noinline)) void fn_0060f478(X86 *RECOMP_CTX c) {
    {   /* 0060f478 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f47au; recomp_jump(c, 0x60f492u); return; }  /* 0060f47a JNE 0x60f492 */
    c->eip = 0x60f47au; recomp_jump(c, 0x60f47cu); return;
}
__attribute__((noinline)) void fn_0060f47c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f47c MOV ECX,ESI */
    {   /* 0060f47e CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f483u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f47eu; recomp_jump(c, 0x60f483u); return;
}
__attribute__((noinline)) void fn_0060f483(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0060f483 MOV ECX,dword ptr [EAX + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0060f486 MOV EAX,dword ptr [ECX] */
    {   /* 0060f488 CALL dword ptr [EAX + 0x138] */
        uint32_t t_ = rd32((c->r[0] + 0x138u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f48eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f488u; recomp_jump(c, 0x60f48eu); return;
}
__attribute__((noinline)) void fn_0060f48e(X86 *RECOMP_CTX c) {
    {   /* 0060f48e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f490u; recomp_jump(c, 0x60f49au); return; }  /* 0060f490 JE 0x60f49a */
    c->eip = 0x60f490u; recomp_jump(c, 0x60f492u); return;
}
__attribute__((noinline)) void fn_0060f492(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0060f492 MOV dword ptr [ESP + 0x18],0x0 */
    c->eip = 0x60f492u; recomp_jump(c, 0x60f49au); return;
}
__attribute__((noinline)) void fn_0060f49a(X86 *RECOMP_CTX c) {
    {   /* 0060f49a TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f49cu; recomp_jump(c, 0x60f4cdu); return; }  /* 0060f49c JE 0x60f4cd */
    c->eip = 0x60f49cu; recomp_jump(c, 0x60f49eu); return;
}
__attribute__((noinline)) void fn_0060f49e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0060f49e FLD float ptr [ESP + 0x18] */
    {   /* 0060f4a2 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f4a8 FNSTSW AX */
    {   /* 0060f4aa TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f4adu; recomp_jump(c, 0x60f4cdu); return; }  /* 0060f4ad JNE 0x60f4cd */
    c->eip = 0x60f4adu; recomp_jump(c, 0x60f4afu); return;
}
__attribute__((noinline)) void fn_0060f4af(X86 *RECOMP_CTX c) {
    {   /* 0060f4af PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0060f4b1 MOV ECX,EBP */
    {   /* 0060f4b3 CALL 0x47d890 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f4b8u);
        recomp_call(c, 0x47d890u);
    }
    c->eip = 0x60f4b3u; recomp_jump(c, 0x60f4b8u); return;
}
__attribute__((noinline)) void fn_0060f4b8(X86 *RECOMP_CTX c) {
    {   /* 0060f4b8 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f4be FNSTSW AX */
    {   /* 0060f4c0 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x60f4c3u; recomp_jump(c, 0x60f4cdu); return; }  /* 0060f4c3 JP 0x60f4cd */
    c->eip = 0x60f4c3u; recomp_jump(c, 0x60f4c5u); return;
}
__attribute__((noinline)) void fn_0060f4c5(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0060f4c5 MOV dword ptr [ESP + 0x18],0x0 */
    c->eip = 0x60f4c5u; recomp_jump(c, 0x60f4cdu); return;
}
__attribute__((noinline)) void fn_0060f4cd(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0060f4d5 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9ec940u));  /* 0060f4d9 FLD float ptr [0x9ec940] */
    {   /* 0060f4df FSUB float ptr [ESP + 0x38] */
        double v_ = (double)rdf32((c->r[4] + 0x38u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fcom(c, ST(c, 0), (double)rdf32(0xadd4acu));  /* 0060f4e3 FCOM float ptr [0xadd4ac] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f4e9 FNSTSW AX */
    {   /* 0060f4eb TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f4eeu; recomp_jump(c, 0x60f4f8u); return; }  /* 0060f4ee JE 0x60f4f8 */
    c->eip = 0x60f4eeu; recomp_jump(c, 0x60f4f0u); return;
}
__attribute__((noinline)) void fn_0060f4f0(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0060f4f0 FSTP ST0 */
    fpush(c, (double)rdf32(0xadd4acu));  /* 0060f4f2 FLD float ptr [0xadd4ac] */
    c->eip = 0x60f4f2u; recomp_jump(c, 0x60f4f8u); return;
}
__attribute__((noinline)) void fn_0060f4f8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060f4f8 MOV EAX,dword ptr [ESI + 0x6c] */
    c->r[5] = 0x1u;  /* 0060f4fb MOV EBP,0x1 */
    {   /* 0060f500 CMP EAX,EBP */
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
    if (!c->eflags_zf) { c->eip = 0x60f502u; recomp_jump(c, 0x60f50cu); return; }  /* 0060f502 JNE 0x60f50c */
    c->eip = 0x60f502u; recomp_jump(c, 0x60f504u); return;
}
__attribute__((noinline)) void fn_0060f504(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0060f504 FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 0060f506 FLD float ptr [0xa60f94] */
    c->eip = 0x60f506u; recomp_jump(c, 0x60f50cu); return;
}
__attribute__((noinline)) void fn_0060f50c(X86 *RECOMP_CTX c) {
    {   /* 0060f50c TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f50eu; recomp_jump(c, 0x60f520u); return; }  /* 0060f50e JE 0x60f520 */
    c->eip = 0x60f50eu; recomp_jump(c, 0x60f510u); return;
}
__attribute__((noinline)) void fn_0060f510(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x11u))) & 0xffu);  /* 0060f510 MOV AL,byte ptr [ESP + 0x11] */
    {   /* 0060f514 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f516u; recomp_jump(c, 0x60f520u); return; }  /* 0060f516 JNE 0x60f520 */
    c->eip = 0x60f516u; recomp_jump(c, 0x60f518u); return;
}
__attribute__((noinline)) void fn_0060f518(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0060f518 FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 0060f51a FLD float ptr [0xa60f94] */
    c->eip = 0x60f51au; recomp_jump(c, 0x60f520u); return;
}
__attribute__((noinline)) void fn_0060f520(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 0060f520 MOV EAX,dword ptr [ESI + 0x78] */
    c->r[3] = 0x2u;  /* 0060f523 MOV EBX,0x2 */
    {   /* 0060f528 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x60f52au; recomp_jump(c, 0x60f534u); return; }  /* 0060f52a JNE 0x60f534 */
    c->eip = 0x60f52au; recomp_jump(c, 0x60f52cu); return;
}
__attribute__((noinline)) void fn_0060f52c(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0060f52c FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 0060f52e FLD float ptr [0xa60f94] */
    c->eip = 0x60f52eu; recomp_jump(c, 0x60f534u); return;
}
__attribute__((noinline)) void fn_0060f534(X86 *RECOMP_CTX c) {
    {   /* 0060f534 FADD float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0060f538 FADD float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0060f53c CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f541u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x60f53cu; recomp_jump(c, 0x60f541u); return;
}
__attribute__((noinline)) void fn_0060f541(X86 *RECOMP_CTX c) {
    {   /* 0060f541 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 0060f543 MOV EDI,EAX */
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x60f545u; recomp_jump(c, 0x60f54cu); return; }  /* 0060f545 JG 0x60f54c */
    c->eip = 0x60f545u; recomp_jump(c, 0x60f547u); return;
}
__attribute__((noinline)) void fn_0060f547(X86 *RECOMP_CTX c) {
    c->r[7] = 0x64u;  /* 0060f547 MOV EDI,0x64 */
    c->eip = 0x60f547u; recomp_jump(c, 0x60f54cu); return;
}
__attribute__((noinline)) void fn_0060f54c(X86 *RECOMP_CTX c) {
    {   /* 0060f54c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f54e CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f553u);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x60f54eu; recomp_jump(c, 0x60f553u); return;
}
__attribute__((noinline)) void fn_0060f553(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0060f553 CDQ */
    {   /* 0060f554 IDIV EDI */
        idiv32(c, (uint32_t)(c->r[7]), 0x60f554u);
        if (reob_fault) return;
    }
    {   /* 0060f556 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 0060f559 MOV dword ptr [ESP + 0x34],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x34u)));  /* 0060f55d FILD dword ptr [ESP + 0x34] */
    wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));  /* 0060f561 FST float ptr [ESP + 0x34] */
    {   /* 0060f565 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f569 FNSTSW AX */
    {   /* 0060f56b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x60f56eu; recomp_jump(c, 0x60f821u); return; }  /* 0060f56e JP 0x60f821 */
    c->eip = 0x60f56eu; recomp_jump(c, 0x60f574u); return;
}
__attribute__((noinline)) void fn_0060f574(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0060f574 FLD float ptr [ESP + 0x14] */
    {   /* 0060f578 FCOMP float ptr [ESP + 0x44] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x44u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f57c FNSTSW AX */
    {   /* 0060f57e TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f581u; recomp_jump(c, 0x60f79bu); return; }  /* 0060f581 JNE 0x60f79b */
    c->eip = 0x60f581u; recomp_jump(c, 0x60f587u); return;
}
__attribute__((noinline)) void fn_0060f587(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x49u))) & 0xffu);  /* 0060f587 MOV AL,byte ptr [ESI + 0x49] */
    {   /* 0060f58a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f58cu; recomp_jump(c, 0x60f5a7u); return; }  /* 0060f58c JE 0x60f5a7 */
    c->eip = 0x60f58cu; recomp_jump(c, 0x60f58eu); return;
}
__attribute__((noinline)) void fn_0060f58e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f58e MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060f591 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f593 CALL 0x5e8ed0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f598u);
        recomp_call(c, 0x5e8ed0u);
    }
    c->eip = 0x60f593u; recomp_jump(c, 0x60f598u); return;
}
__attribute__((noinline)) void fn_0060f598(X86 *RECOMP_CTX c) {
    {   /* 0060f598 CMP dword ptr [ESI + 0x74],EBP */
        uint32_t ad_ = (c->r[6] + 0x74u);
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
    if (!c->eflags_zf) { c->eip = 0x60f59bu; recomp_jump(c, 0x60f5a7u); return; }  /* 0060f59b JNE 0x60f5a7 */
    c->eip = 0x60f59bu; recomp_jump(c, 0x60f59du); return;
}
__attribute__((noinline)) void fn_0060f59d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[5]));  /* 0060f59d MOV dword ptr [ESI + 0x78],EBP */
    wr32((c->r[6] + 0x74u), (uint32_t)(0x3u));  /* 0060f5a0 MOV dword ptr [ESI + 0x74],0x3 */
    c->eip = 0x60f5a0u; recomp_jump(c, 0x60f5a7u); return;
}
__attribute__((noinline)) void fn_0060f5a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0060f5a7 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = (c->r[4] + 0x1cu);  /* 0060f5ab LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0060f5af PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0060f5b0 MOV ECX,dword ptr [ESP + 0x40] */
    c->r[2] = (c->r[4] + 0x48u);  /* 0060f5b4 LEA EDX,dword ptr [ESP + 0x48] */
    {   /* 0060f5b8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0060f5b9 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0060f5bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0060f5be MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 0060f5c2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0060f5c3 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0060f5c7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 0060f5c8 MOV EDX,dword ptr [ESP + 0x40] */
    {   /* 0060f5cc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f5cd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f5ce PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060f5cf MOV ECX,ESI */
    wr8((c->r[4] + 0x64u), (uint8_t)(0x0u));  /* 0060f5d1 MOV byte ptr [ESP + 0x64],0x0 */
    wr8((c->r[4] + 0x3cu), (uint8_t)(0x0u));  /* 0060f5d6 MOV byte ptr [ESP + 0x3c],0x0 */
    {   /* 0060f5db CALL 0x60d040 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f5e0u);
        recomp_call(c, 0x60d040u);
    }
    c->eip = 0x60f5dbu; recomp_jump(c, 0x60f5e0u); return;
}
__attribute__((noinline)) void fn_0060f5e0(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0060f5e0 MOV EDI,EAX */
    {   /* 0060f5e2 CMP EDI,0xff */
        uint32_t a_ = c->r[7], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f5e8u; recomp_jump(c, 0x60f8c0u); return; }  /* 0060f5e8 JE 0x60f8c0 */
    c->eip = 0x60f5e8u; recomp_jump(c, 0x60f5eeu); return;
}
__attribute__((noinline)) void fn_0060f5ee(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x159u))) & 0xffu);  /* 0060f5ee MOV AL,byte ptr [ESI + 0x159] */
    {   /* 0060f5f4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f5f6u; recomp_jump(c, 0x60f8c0u); return; }  /* 0060f5f6 JNE 0x60f8c0 */
    c->eip = 0x60f5f6u; recomp_jump(c, 0x60f5fcu); return;
}
__attribute__((noinline)) void fn_0060f5fc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f5fc MOV ECX,ESI */
    {   /* 0060f5fe CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f603u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f5feu; recomp_jump(c, 0x60f603u); return;
}
__attribute__((noinline)) void fn_0060f603(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0060f603 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0060f605 MOV ECX,EAX */
    {   /* 0060f607 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f60du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f607u; recomp_jump(c, 0x60f60du); return;
}
__attribute__((noinline)) void fn_0060f60d(X86 *RECOMP_CTX c) {
    {   /* 0060f60d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f60fu; recomp_jump(c, 0x60f8c0u); return; }  /* 0060f60f JE 0x60f8c0 */
    c->eip = 0x60f60fu; recomp_jump(c, 0x60f615u); return;
}
__attribute__((noinline)) void fn_0060f615(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f615 MOV ECX,ESI */
    {   /* 0060f617 CALL 0x6047b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f61cu);
        recomp_call(c, 0x6047b0u);
    }
    c->eip = 0x60f617u; recomp_jump(c, 0x60f61cu); return;
}
__attribute__((noinline)) void fn_0060f61c(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x44u))) & 0xffu);  /* 0060f61c MOV BL,byte ptr [ESP + 0x44] */
    {   /* 0060f620 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f622u; recomp_jump(c, 0x60f735u); return; }  /* 0060f622 JE 0x60f735 */
    c->eip = 0x60f622u; recomp_jump(c, 0x60f628u); return;
}
__attribute__((noinline)) void fn_0060f628(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadd6e4u);  /* 0060f628 MOV EAX,dword ptr [0xadd6e4] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 0060f62d MOV dword ptr [ESP + 0x44],EAX */
    c->eip = 0x60f631u; recomp_jump(c, 0x60f73fu); return;  /* 0060f631 JMP 0x60f73f */
}
__attribute__((noinline)) void fn_0060f636(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 0060f636 FLD float ptr [ESP + 0x44] */
    {   /* 0060f63a FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f640 FNSTSW AX */
    {   /* 0060f642 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f645u; recomp_jump(c, 0x60f409u); return; }  /* 0060f645 JNE 0x60f409 */
    c->eip = 0x60f645u; recomp_jump(c, 0x60f64bu); return;
}
__attribute__((noinline)) void fn_0060f64b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0060f64b FLD float ptr [ESP + 0x14] */
    {   /* 0060f64f FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f655 FNSTSW AX */
    {   /* 0060f657 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f65au; recomp_jump(c, 0x60f728u); return; }  /* 0060f65a JNE 0x60f728 */
    c->eip = 0x60f65au; recomp_jump(c, 0x60f660u); return;
}
__attribute__((noinline)) void fn_0060f660(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 0060f660 FLD float ptr [ESP + 0x44] */
    {   /* 0060f664 FSUB float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 0060f668 FABS */
    fpush_st(c, 0);  /* 0060f66a FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 0060f66c FADD ST1 */
    {   /* 0060f66e CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f673u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x60f66eu; recomp_jump(c, 0x60f673u); return;
}
__attribute__((noinline)) void fn_0060f673(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0060f673 MOV dword ptr [ESP + 0x38],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0060f677 FILD dword ptr [ESP + 0x38] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0060f67b FSUB ST1 */
    {   /* 0060f67d CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f682u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x60f67du; recomp_jump(c, 0x60f682u); return;
}
__attribute__((noinline)) void fn_0060f682(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0060f682 FSTP ST0 */
    c->r[7] = c->r[0];  /* 0060f684 MOV EDI,EAX */
    {   /* 0060f686 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f688u; recomp_jump(c, 0x60f703u); return; }  /* 0060f688 JE 0x60f703 */
    c->eip = 0x60f688u; recomp_jump(c, 0x60f68au); return;
}
__attribute__((noinline)) void fn_0060f68a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 0060f68a FLD float ptr [ESP + 0x44] */
    {   /* 0060f68e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f690 FCOMP float ptr [ESP + 0x18] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x18u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f694 FNSTSW AX */
    {   /* 0060f696 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f699u; recomp_jump(c, 0x60f6ceu); return; }  /* 0060f699 JNE 0x60f6ce */
    c->eip = 0x60f699u; recomp_jump(c, 0x60f69bu); return;
}
__attribute__((noinline)) void fn_0060f69b(X86 *RECOMP_CTX c) {
    {   /* 0060f69b CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f6a0u);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x60f69bu; recomp_jump(c, 0x60f6a0u); return;
}
__attribute__((noinline)) void fn_0060f6a0(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0060f6a0 CDQ */
    {   /* 0060f6a1 IDIV EDI */
        idiv32(c, (uint32_t)(c->r[7]), 0x60f6a1u);
        if (reob_fault) return;
    }
    {   /* 0060f6a3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[2]));  /* 0060f6a5 MOV dword ptr [ESP + 0x40],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x40u)));  /* 0060f6a9 FILD dword ptr [ESP + 0x40] */
    {   /* 0060f6ad FSUBR float ptr [ESP + 0x4c] */
        double v_ = (double)rdf32((c->r[4] + 0x4cu));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 0060f6b1 FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060f6b5 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f6bau);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x60f6b5u; recomp_jump(c, 0x60f6bau); return;
}
__attribute__((noinline)) void fn_0060f6ba(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0060f6ba CDQ */
    {   /* 0060f6bb ADD ESP,0x8 */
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
    {   /* 0060f6be IDIV EDI */
        idiv32(c, (uint32_t)(c->r[7]), 0x60f6beu);
        if (reob_fault) return;
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[2]));  /* 0060f6c0 MOV dword ptr [ESP + 0x38],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0060f6c4 FILD dword ptr [ESP + 0x38] */
    {   /* 0060f6c8 FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x60f6ccu; recomp_jump(c, 0x60f6ffu); return;  /* 0060f6cc JMP 0x60f6ff */
}
__attribute__((noinline)) void fn_0060f6ce(X86 *RECOMP_CTX c) {
    {   /* 0060f6ce CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f6d3u);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x60f6ceu; recomp_jump(c, 0x60f6d3u); return;
}
__attribute__((noinline)) void fn_0060f6d3(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0060f6d3 CDQ */
    {   /* 0060f6d4 IDIV EDI */
        idiv32(c, (uint32_t)(c->r[7]), 0x60f6d4u);
        if (reob_fault) return;
    }
    {   /* 0060f6d6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[2]));  /* 0060f6d8 MOV dword ptr [ESP + 0x40],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x40u)));  /* 0060f6dc FILD dword ptr [ESP + 0x40] */
    {   /* 0060f6e0 FADD float ptr [ESP + 0x4c] */
        double v_ = (double)rdf32((c->r[4] + 0x4cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0060f6e4 FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060f6e8 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f6edu);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x60f6e8u; recomp_jump(c, 0x60f6edu); return;
}
__attribute__((noinline)) void fn_0060f6ed(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0060f6ed CDQ */
    {   /* 0060f6ee ADD ESP,0x8 */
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
    {   /* 0060f6f1 IDIV EDI */
        idiv32(c, (uint32_t)(c->r[7]), 0x60f6f1u);
        if (reob_fault) return;
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[2]));  /* 0060f6f3 MOV dword ptr [ESP + 0x38],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0060f6f7 FILD dword ptr [ESP + 0x38] */
    {   /* 0060f6fb FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->eip = 0x60f6fbu; recomp_jump(c, 0x60f6ffu); return;
}
__attribute__((noinline)) void fn_0060f6ff(X86 *RECOMP_CTX c) {
    {   /* 0060f6ff FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x60f6ffu; recomp_jump(c, 0x60f703u); return;
}
__attribute__((noinline)) void fn_0060f703(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 0060f703 FLD float ptr [ESP + 0x44] */
    {   /* 0060f707 FCOMP float ptr [ESP + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f70b FNSTSW AX */
    {   /* 0060f70d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f710u; recomp_jump(c, 0x60f71bu); return; }  /* 0060f710 JNE 0x60f71b */
    c->eip = 0x60f710u; recomp_jump(c, 0x60f712u); return;
}
__attribute__((noinline)) void fn_0060f712(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 0060f712 MOV EAX,dword ptr [ESP + 0x44] */
    c->eip = 0x60f716u; recomp_jump(c, 0x60f40du); return;  /* 0060f716 JMP 0x60f40d */
}
__attribute__((noinline)) void fn_0060f71b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0060f71b MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0060f71f MOV dword ptr [ESP + 0x1c],ECX */
    c->eip = 0x60f723u; recomp_jump(c, 0x60f411u); return;  /* 0060f723 JMP 0x60f411 */
}
__attribute__((noinline)) void fn_0060f728(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 0060f728 MOV EDX,dword ptr [ESP + 0x44] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0060f72c MOV dword ptr [ESP + 0x1c],EDX */
    c->eip = 0x60f730u; recomp_jump(c, 0x60f411u); return;  /* 0060f730 JMP 0x60f411 */
}
__attribute__((noinline)) void fn_0060f735(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadd3c4u);  /* 0060f735 MOV ECX,dword ptr [0xadd3c4] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[1]));  /* 0060f73b MOV dword ptr [ESP + 0x44],ECX */
    c->eip = 0x60f73bu; recomp_jump(c, 0x60f73fu); return;
}
__attribute__((noinline)) void fn_0060f73f(X86 *RECOMP_CTX c) {
    {   /* 0060f73f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f741 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f746u);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x60f741u; recomp_jump(c, 0x60f746u); return;
}
__attribute__((noinline)) void fn_0060f746(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 0060f746 MOV dword ptr [ESP + 0x40],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x40u)));  /* 0060f74a FILD dword ptr [ESP + 0x40] */
    {   /* 0060f74e ADD ESP,0x4 */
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
    {   /* 0060f751 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0060f757 FCOMP float ptr [ESP + 0x44] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x44u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f75b FNSTSW AX */
    {   /* 0060f75d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x60f760u; recomp_jump(c, 0x60f784u); return; }  /* 0060f760 JP 0x60f784 */
    c->eip = 0x60f760u; recomp_jump(c, 0x60f762u); return;
}
__attribute__((noinline)) void fn_0060f762(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x3cu));  /* 0060f762 MOV EBP,dword ptr [ESI + 0x3c] */
    {   /* 0060f765 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32(c->r[5]);  /* 0060f767 MOV EBX,dword ptr [EBP] */
    c->r[1] = c->r[6];  /* 0060f76a MOV ECX,ESI */
    {   /* 0060f76c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x60f76eu; recomp_jump(c, 0x60f774u); return; }  /* 0060f76e JE 0x60f774 */
    c->eip = 0x60f76eu; recomp_jump(c, 0x60f770u); return;
}
__attribute__((noinline)) void fn_0060f770(X86 *RECOMP_CTX c) {
    {   /* 0060f770 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x60f772u; recomp_jump(c, 0x60f776u); return;  /* 0060f772 JMP 0x60f776 */
}
__attribute__((noinline)) void fn_0060f774(X86 *RECOMP_CTX c) {
    {   /* 0060f774 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x60f774u; recomp_jump(c, 0x60f776u); return;
}
__attribute__((noinline)) void fn_0060f776(X86 *RECOMP_CTX c) {
    {   /* 0060f776 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f77bu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f776u; recomp_jump(c, 0x60f77bu); return;
}
__attribute__((noinline)) void fn_0060f77b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0060f77b MOV ECX,EBP */
    {   /* 0060f77d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f77e CALL dword ptr [EBX + 0x308] */
        uint32_t t_ = rd32((c->r[3] + 0x308u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f784u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f77eu; recomp_jump(c, 0x60f784u); return;
}
__attribute__((noinline)) void fn_0060f784(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0060f784 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0060f788 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f789 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060f78a MOV ECX,ESI */
    {   /* 0060f78c CALL 0x6036a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f791u);
        recomp_call(c, 0x6036a0u);
    }
    c->eip = 0x60f78cu; recomp_jump(c, 0x60f791u); return;
}
__attribute__((noinline)) void fn_0060f791(X86 *RECOMP_CTX c) {
    {   /* 0060f791 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0060f792 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060f793 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060f794 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060f795 ADD ESP,0x30 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060f798 RET 0x4 */
}
__attribute__((noinline)) void fn_0060f79b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 0060f79b FLD float ptr [ESP + 0x44] */
    {   /* 0060f79f FCOMP float ptr [ESP + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f7a3 FNSTSW AX */
    {   /* 0060f7a5 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f7a8u; recomp_jump(c, 0x60f821u); return; }  /* 0060f7a8 JNE 0x60f821 */
    c->eip = 0x60f7a8u; recomp_jump(c, 0x60f7aau); return;
}
__attribute__((noinline)) void fn_0060f7aa(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 0060f7aa MOV AL,byte ptr [ESP + 0x2c] */
    {   /* 0060f7ae TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f7b0u; recomp_jump(c, 0x60f821u); return; }  /* 0060f7b0 JNE 0x60f821 */
    c->eip = 0x60f7b0u; recomp_jump(c, 0x60f7b2u); return;
}
__attribute__((noinline)) void fn_0060f7b2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x49u))) & 0xffu);  /* 0060f7b2 MOV AL,byte ptr [ESI + 0x49] */
    {   /* 0060f7b5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f7b7u; recomp_jump(c, 0x60f7d2u); return; }  /* 0060f7b7 JE 0x60f7d2 */
    c->eip = 0x60f7b7u; recomp_jump(c, 0x60f7b9u); return;
}
__attribute__((noinline)) void fn_0060f7b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f7b9 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060f7bc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f7be CALL 0x5e8ed0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f7c3u);
        recomp_call(c, 0x5e8ed0u);
    }
    c->eip = 0x60f7beu; recomp_jump(c, 0x60f7c3u); return;
}
__attribute__((noinline)) void fn_0060f7c3(X86 *RECOMP_CTX c) {
    {   /* 0060f7c3 CMP dword ptr [ESI + 0x74],EBP */
        uint32_t ad_ = (c->r[6] + 0x74u);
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
    if (!c->eflags_zf) { c->eip = 0x60f7c6u; recomp_jump(c, 0x60f7d2u); return; }  /* 0060f7c6 JNE 0x60f7d2 */
    c->eip = 0x60f7c6u; recomp_jump(c, 0x60f7c8u); return;
}
__attribute__((noinline)) void fn_0060f7c8(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[5]));  /* 0060f7c8 MOV dword ptr [ESI + 0x78],EBP */
    wr32((c->r[6] + 0x74u), (uint32_t)(0x3u));  /* 0060f7cb MOV dword ptr [ESI + 0x74],0x3 */
    c->eip = 0x60f7cbu; recomp_jump(c, 0x60f7d2u); return;
}
__attribute__((noinline)) void fn_0060f7d2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060f7d2 MOV ECX,ESI */
    {   /* 0060f7d4 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f7d9u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60f7d4u; recomp_jump(c, 0x60f7d9u); return;
}
__attribute__((noinline)) void fn_0060f7d9(X86 *RECOMP_CTX c) {
    {   /* 0060f7d9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f7dbu; recomp_jump(c, 0x60f7e2u); return; }  /* 0060f7db JE 0x60f7e2 */
    c->eip = 0x60f7dbu; recomp_jump(c, 0x60f7ddu); return;
}
__attribute__((noinline)) void fn_0060f7dd(X86 *RECOMP_CTX c) {
    {   /* 0060f7dd ADD EAX,0x68 */
        uint32_t a_ = c->r[0], b_ = 0x68u;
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
    c->eip = 0x60f7e0u; recomp_jump(c, 0x60f7e4u); return;  /* 0060f7e0 JMP 0x60f7e4 */
}
__attribute__((noinline)) void fn_0060f7e2(X86 *RECOMP_CTX c) {
    {   /* 0060f7e2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60f7e2u; recomp_jump(c, 0x60f7e4u); return;
}
__attribute__((noinline)) void fn_0060f7e4(X86 *RECOMP_CTX c) {
    {   /* 0060f7e4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x7cu));  /* 0060f7e5 MOV EAX,dword ptr [ESI + 0x7c] */
    {   /* 0060f7e8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060f7e9 MOV ECX,ESI */
    {   /* 0060f7eb CALL 0x607eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f7f0u);
        recomp_call(c, 0x607eb0u);
    }
    c->eip = 0x60f7ebu; recomp_jump(c, 0x60f7f0u); return;
}
__attribute__((noinline)) void fn_0060f7f0(X86 *RECOMP_CTX c) {
    {   /* 0060f7f0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f7f2u; recomp_jump(c, 0x60f8c0u); return; }  /* 0060f7f2 JE 0x60f8c0 */
    c->eip = 0x60f7f2u; recomp_jump(c, 0x60f7f8u); return;
}
__attribute__((noinline)) void fn_0060f7f8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0060f7f8 MOV ECX,dword ptr [ESI + 0x44] */
    fpush(c, (double)rdf32(0xadd268u));  /* 0060f7fb FLD float ptr [0xadd268] */
    {   /* 0060f801 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0060f802 FSTP float ptr [ESI + 0x108] */
        wrf32((c->r[6] + 0x108u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060f808 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060f809 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[6] + 0x104u), (uint32_t)(c->r[1]));  /* 0060f80a MOV dword ptr [ESI + 0x104],ECX */
    wr32((c->r[6] + 0x10cu), (uint32_t)(0xbf800000u));  /* 0060f810 MOV dword ptr [ESI + 0x10c],0xbf800000 */
    {   /* 0060f81a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060f81b ADD ESP,0x30 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060f81e RET 0x4 */
}
__attribute__((noinline)) void fn_0060f821(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0060f821 FLD float ptr [ESP + 0x18] */
    {   /* 0060f825 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f82b FNSTSW AX */
    {   /* 0060f82d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f830u; recomp_jump(c, 0x60f85du); return; }  /* 0060f830 JNE 0x60f85d */
    c->eip = 0x60f830u; recomp_jump(c, 0x60f832u); return;
}
__attribute__((noinline)) void fn_0060f832(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0060f832 FLD float ptr [ESP + 0x34] */
    {   /* 0060f836 FCOMP float ptr [ESP + 0x38] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x38u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060f83a FNSTSW AX */
    {   /* 0060f83c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x60f83fu; recomp_jump(c, 0x60f85du); return; }  /* 0060f83f JP 0x60f85d */
    c->eip = 0x60f83fu; recomp_jump(c, 0x60f841u); return;
}
__attribute__((noinline)) void fn_0060f841(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f841 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060f844 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f845 CALL 0x5e8ed0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f84au);
        recomp_call(c, 0x5e8ed0u);
    }
    c->eip = 0x60f845u; recomp_jump(c, 0x60f84au); return;
}
__attribute__((noinline)) void fn_0060f84a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x74u));  /* 0060f84a MOV EDX,dword ptr [ESI + 0x74] */
    wr32((c->r[6] + 0x74u), (uint32_t)(c->r[5]));  /* 0060f84d MOV dword ptr [ESI + 0x74],EBP */
    {   /* 0060f850 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0060f851 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060f852 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[2]));  /* 0060f853 MOV dword ptr [ESI + 0x78],EDX */
    {   /* 0060f856 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060f857 ADD ESP,0x30 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060f85a RET 0x4 */
}
__attribute__((noinline)) void fn_0060f85d(X86 *RECOMP_CTX c) {
    {   /* 0060f85d CMP dword ptr [ESI + 0x78],EBX */
        uint32_t ad_ = (c->r[6] + 0x78u);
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
    if (c->eflags_zf) { c->eip = 0x60f860u; recomp_jump(c, 0x60f8c0u); return; }  /* 0060f860 JE 0x60f8c0 */
    c->eip = 0x60f860u; recomp_jump(c, 0x60f862u); return;
}
__attribute__((noinline)) void fn_0060f862(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 0060f862 MOV EAX,dword ptr [ESI + 0x74] */
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f865 MOV ECX,dword ptr [ESI + 0x3c] */
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0060f868 MOV dword ptr [ESI + 0x78],EAX */
    wr32((c->r[6] + 0x74u), (uint32_t)(0x2u));  /* 0060f86b MOV dword ptr [ESI + 0x74],0x2 */
    {   /* 0060f872 CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f877u);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60f872u; recomp_jump(c, 0x60f877u); return;
}
__attribute__((noinline)) void fn_0060f877(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f877 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[7] = c->r[0];  /* 0060f87a MOV EDI,EAX */
    {   /* 0060f87c CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f881u);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60f87cu; recomp_jump(c, 0x60f881u); return;
}
__attribute__((noinline)) void fn_0060f881(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0060f881 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060f883 MOV ECX,EDI */
    c->r[3] = c->r[0];  /* 0060f885 MOV EBX,EAX */
    {   /* 0060f887 CALL dword ptr [EDX + 0x140] */
        uint32_t t_ = rd32((c->r[2] + 0x140u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f88du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f887u; recomp_jump(c, 0x60f88du); return;
}
__attribute__((noinline)) void fn_0060f88d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0060f88d MOV EAX,dword ptr [EBX] */
    {   /* 0060f88f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0060f890 MOV ECX,EBX */
    {   /* 0060f892 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060f895 CALL dword ptr [EAX + 0x13c] */
        uint32_t t_ = rd32((c->r[0] + 0x13cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60f89bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f895u; recomp_jump(c, 0x60f89bu); return;
}
__attribute__((noinline)) void fn_0060f89b(X86 *RECOMP_CTX c) {
    {   /* 0060f89b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f89c FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060f89f CALL 0x53be80 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f8a4u);
        recomp_call(c, 0x53be80u);
    }
    c->eip = 0x60f89fu; recomp_jump(c, 0x60f8a4u); return;
}
__attribute__((noinline)) void fn_0060f8a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0060f8a4 MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 0060f8a7 FSTP float ptr [ESI + 0xe4] */
        wrf32((c->r[6] + 0xe4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060f8ad ADD ESP,0x8 */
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
    wr32((c->r[6] + 0xe0u), (uint32_t)(c->r[1]));  /* 0060f8b0 MOV dword ptr [ESI + 0xe0],ECX */
    wr32((c->r[6] + 0xe8u), (uint32_t)(0xbf800000u));  /* 0060f8b6 MOV dword ptr [ESI + 0xe8],0xbf800000 */
    c->eip = 0x60f8b6u; recomp_jump(c, 0x60f8c0u); return;
}
__attribute__((noinline)) void fn_0060f8c0(X86 *RECOMP_CTX c) {
    {   /* 0060f8c0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x60f8c0u; recomp_jump(c, 0x60f8c1u); return;
}
__attribute__((noinline)) void fn_0060f8c1(X86 *RECOMP_CTX c) {
    {   /* 0060f8c1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060f8c2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x60f8c2u; recomp_jump(c, 0x60f8c3u); return;
}
__attribute__((noinline)) void fn_0060f8c3(X86 *RECOMP_CTX c) {
    {   /* 0060f8c3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060f8c4 ADD ESP,0x30 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060f8c7 RET 0x4 */
}
__attribute__((noinline)) void fn_0060f8d0(X86 *RECOMP_CTX c) {
    {   /* 0060f8d0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f8d1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060f8d2 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 0060f8d4 MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 0060f8d7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f8d9u; recomp_jump(c, 0x60fa87u); return; }  /* 0060f8d9 JNE 0x60fa87 */
    c->eip = 0x60f8d9u; recomp_jump(c, 0x60f8dfu); return;
}
__attribute__((noinline)) void fn_0060f8df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0060f8df MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 0060f8e2 CMP EAX,0x4 */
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
    {   /* 0060f8e5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = 0x3u;  /* 0060f8e6 MOV EBX,0x3 */
    if (c->eflags_zf) { c->eip = 0x60f8ebu; recomp_jump(c, 0x60f8fbu); return; }  /* 0060f8eb JE 0x60f8fb */
    c->eip = 0x60f8ebu; recomp_jump(c, 0x60f8edu); return;
}
__attribute__((noinline)) void fn_0060f8ed(X86 *RECOMP_CTX c) {
    {   /* 0060f8ed CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x60f8efu; recomp_jump(c, 0x60f8fbu); return; }  /* 0060f8ef JE 0x60f8fb */
    c->eip = 0x60f8efu; recomp_jump(c, 0x60f8f1u); return;
}
__attribute__((noinline)) void fn_0060f8f1(X86 *RECOMP_CTX c) {
    {   /* 0060f8f1 CMP EAX,0x8 */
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
    if (c->eflags_zf) { c->eip = 0x60f8f4u; recomp_jump(c, 0x60f8fbu); return; }  /* 0060f8f4 JE 0x60f8fb */
    c->eip = 0x60f8f4u; recomp_jump(c, 0x60f8f6u); return;
}
__attribute__((noinline)) void fn_0060f8f6(X86 *RECOMP_CTX c) {
    {   /* 0060f8f6 CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f8f9u; recomp_jump(c, 0x60f90du); return; }  /* 0060f8f9 JNE 0x60f90d */
    c->eip = 0x60f8f9u; recomp_jump(c, 0x60f8fbu); return;
}
__attribute__((noinline)) void fn_0060f8fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0060f8fb MOV EAX,dword ptr [ESI + 0x3c] */
    c->r[1] = (c->r[0] + 0x5cu);  /* 0060f8fe LEA ECX,dword ptr [EAX + 0x5c] */
    c->r[0] = rd32(c->r[1]);  /* 0060f901 MOV EAX,dword ptr [ECX] */
    {   /* 0060f903 CALL dword ptr [EAX + 0x30] */
        uint32_t t_ = rd32((c->r[0] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f906u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f903u; recomp_jump(c, 0x60f906u); return;
}
__attribute__((noinline)) void fn_0060f906(X86 *RECOMP_CTX c) {
    {   /* 0060f906 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0060f908 SETNE AL */
    c->eip = 0x60f90bu; recomp_jump(c, 0x60f929u); return;  /* 0060f90b JMP 0x60f929 */
}
__attribute__((noinline)) void fn_0060f90d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f90d MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0060f910 MOV EDX,dword ptr [ECX] */
    {   /* 0060f912 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f913 CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f919u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f913u; recomp_jump(c, 0x60f919u); return;
}
__attribute__((noinline)) void fn_0060f919(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060f919 MOV ECX,EAX */
    {   /* 0060f91b CALL 0x469eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f920u);
        recomp_call(c, 0x469eb0u);
    }
    c->eip = 0x60f91bu; recomp_jump(c, 0x60f920u); return;
}
__attribute__((noinline)) void fn_0060f920(X86 *RECOMP_CTX c) {
    {   /* 0060f920 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f921 CALL 0x510660 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f926u);
        recomp_call(c, 0x510660u);
    }
    c->eip = 0x60f921u; recomp_jump(c, 0x60f926u); return;
}
__attribute__((noinline)) void fn_0060f926(X86 *RECOMP_CTX c) {
    {   /* 0060f926 ADD ESP,0x4 */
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
    c->eip = 0x60f926u; recomp_jump(c, 0x60f929u); return;
}
__attribute__((noinline)) void fn_0060f929(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 0060f929 MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 0060f92c CMP ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f92fu; recomp_jump(c, 0x60f93fu); return; }  /* 0060f92f JE 0x60f93f */
    c->eip = 0x60f92fu; recomp_jump(c, 0x60f931u); return;
}
__attribute__((noinline)) void fn_0060f931(X86 *RECOMP_CTX c) {
    {   /* 0060f931 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x60f933u; recomp_jump(c, 0x60f93fu); return; }  /* 0060f933 JE 0x60f93f */
    c->eip = 0x60f933u; recomp_jump(c, 0x60f935u); return;
}
__attribute__((noinline)) void fn_0060f935(X86 *RECOMP_CTX c) {
    {   /* 0060f935 CMP ECX,0x8 */
        uint32_t a_ = c->r[1], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f938u; recomp_jump(c, 0x60f93fu); return; }  /* 0060f938 JE 0x60f93f */
    c->eip = 0x60f938u; recomp_jump(c, 0x60f93au); return;
}
__attribute__((noinline)) void fn_0060f93a(X86 *RECOMP_CTX c) {
    {   /* 0060f93a CMP ECX,0x9 */
        uint32_t a_ = c->r[1], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f93du; recomp_jump(c, 0x60f95eu); return; }  /* 0060f93d JNE 0x60f95e */
    c->eip = 0x60f93du; recomp_jump(c, 0x60f93fu); return;
}
__attribute__((noinline)) void fn_0060f93f(X86 *RECOMP_CTX c) {
    {   /* 0060f93f CMP ECX,0x2 */
        uint32_t a_ = c->r[1], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f942u; recomp_jump(c, 0x60f95eu); return; }  /* 0060f942 JE 0x60f95e */
    c->eip = 0x60f942u; recomp_jump(c, 0x60f944u); return;
}
__attribute__((noinline)) void fn_0060f944(X86 *RECOMP_CTX c) {
    {   /* 0060f944 CMP ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f947u; recomp_jump(c, 0x60f95eu); return; }  /* 0060f947 JE 0x60f95e */
    c->eip = 0x60f947u; recomp_jump(c, 0x60f949u); return;
}
__attribute__((noinline)) void fn_0060f949(X86 *RECOMP_CTX c) {
    {   /* 0060f949 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f94bu; recomp_jump(c, 0x60fa86u); return; }  /* 0060f94b JNE 0x60fa86 */
    c->eip = 0x60f94bu; recomp_jump(c, 0x60f951u); return;
}
__attribute__((noinline)) void fn_0060f951(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 0060f951 MOV EAX,dword ptr [ESI + 0x74] */
    wr32((c->r[6] + 0x74u), (uint32_t)(c->r[3]));  /* 0060f954 MOV dword ptr [ESI + 0x74],EBX */
    {   /* 0060f957 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0060f958 MOV dword ptr [ESI + 0x78],EAX */
    {   /* 0060f95b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060f95c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060f95d RET */
}
__attribute__((noinline)) void fn_0060f95e(X86 *RECOMP_CTX c) {
    {   /* 0060f95e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f960u; recomp_jump(c, 0x60f96bu); return; }  /* 0060f960 JE 0x60f96b */
    c->eip = 0x60f960u; recomp_jump(c, 0x60f962u); return;
}
__attribute__((noinline)) void fn_0060f962(X86 *RECOMP_CTX c) {
    {   /* 0060f962 CMP ECX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x60f965u; recomp_jump(c, 0x60f96bu); return; }  /* 0060f965 JE 0x60f96b */
    c->eip = 0x60f965u; recomp_jump(c, 0x60f967u); return;
}
__attribute__((noinline)) void fn_0060f967(X86 *RECOMP_CTX c) {
    {   /* 0060f967 CMP ECX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x60f969u; recomp_jump(c, 0x60f9aeu); return; }  /* 0060f969 JNE 0x60f9ae */
    c->eip = 0x60f969u; recomp_jump(c, 0x60f96bu); return;
}
__attribute__((noinline)) void fn_0060f96b(X86 *RECOMP_CTX c) {
    {   /* 0060f96b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f96du; recomp_jump(c, 0x60f9a1u); return; }  /* 0060f96d JE 0x60f9a1 */
    c->eip = 0x60f96du; recomp_jump(c, 0x60f96fu); return;
}
__attribute__((noinline)) void fn_0060f96f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f96f MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0060f972 MOV EDX,dword ptr [ECX] */
    {   /* 0060f974 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f975 CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f97bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f975u; recomp_jump(c, 0x60f97bu); return;
}
__attribute__((noinline)) void fn_0060f97b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060f97b MOV ECX,EAX */
    {   /* 0060f97d CALL 0x469ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f982u);
        recomp_call(c, 0x469ee0u);
    }
    c->eip = 0x60f97du; recomp_jump(c, 0x60f982u); return;
}
__attribute__((noinline)) void fn_0060f982(X86 *RECOMP_CTX c) {
    {   /* 0060f982 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x60f985u; recomp_jump(c, 0x60fa86u); return; }  /* 0060f985 JNE 0x60fa86 */
    c->eip = 0x60f985u; recomp_jump(c, 0x60f98bu); return;
}
__attribute__((noinline)) void fn_0060f98b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 0060f98b MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 0060f98e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060f990 MOV ECX,ESI */
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0060f992 MOV dword ptr [ESI + 0x78],EAX */
    wr32((c->r[6] + 0x74u), (uint32_t)(c->r[3]));  /* 0060f995 MOV dword ptr [ESI + 0x74],EBX */
    {   /* 0060f998 CALL 0x60efe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f99du);
        recomp_call(c, 0x60efe0u);
    }
    c->eip = 0x60f998u; recomp_jump(c, 0x60f99du); return;
}
__attribute__((noinline)) void fn_0060f99d(X86 *RECOMP_CTX c) {
    {   /* 0060f99d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060f99e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060f99f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060f9a0 RET */
}
__attribute__((noinline)) void fn_0060f9a1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x74u));  /* 0060f9a1 MOV ECX,dword ptr [ESI + 0x74] */
    wr32((c->r[6] + 0x74u), (uint32_t)(c->r[3]));  /* 0060f9a4 MOV dword ptr [ESI + 0x74],EBX */
    {   /* 0060f9a7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[1]));  /* 0060f9a8 MOV dword ptr [ESI + 0x78],ECX */
    {   /* 0060f9ab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060f9ac POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060f9ad RET */
}
__attribute__((noinline)) void fn_0060f9ae(X86 *RECOMP_CTX c) {
    {   /* 0060f9ae CMP ECX,0x2 */
        uint32_t a_ = c->r[1], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f9b1u; recomp_jump(c, 0x60f9bcu); return; }  /* 0060f9b1 JE 0x60f9bc */
    c->eip = 0x60f9b1u; recomp_jump(c, 0x60f9b3u); return;
}
__attribute__((noinline)) void fn_0060f9b3(X86 *RECOMP_CTX c) {
    {   /* 0060f9b3 CMP ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60f9b6u; recomp_jump(c, 0x60fa86u); return; }  /* 0060f9b6 JNE 0x60fa86 */
    c->eip = 0x60f9b6u; recomp_jump(c, 0x60f9bcu); return;
}
__attribute__((noinline)) void fn_0060f9bc(X86 *RECOMP_CTX c) {
    {   /* 0060f9bc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f9beu; recomp_jump(c, 0x60fad9u); return; }  /* 0060f9be JE 0x60fad9 */
    c->eip = 0x60f9beu; recomp_jump(c, 0x60f9c4u); return;
}
__attribute__((noinline)) void fn_0060f9c4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x3cu));  /* 0060f9c4 MOV EDX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[2] + 0x58u));  /* 0060f9c7 MOV ECX,dword ptr [EDX + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0060f9ca MOV EAX,dword ptr [ECX] */
    {   /* 0060f9cc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f9cd CALL dword ptr [EAX + 0x134] */
        uint32_t t_ = rd32((c->r[0] + 0x134u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f9d3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f9cdu; recomp_jump(c, 0x60f9d3u); return;
}
__attribute__((noinline)) void fn_0060f9d3(X86 *RECOMP_CTX c) {
    {   /* 0060f9d3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60f9d5u; recomp_jump(c, 0x60fa91u); return; }  /* 0060f9d5 JE 0x60fa91 */
    c->eip = 0x60f9d5u; recomp_jump(c, 0x60f9dbu); return;
}
__attribute__((noinline)) void fn_0060f9db(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f9db MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0060f9de MOV EDX,dword ptr [ECX] */
    {   /* 0060f9e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060f9e1 CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60f9e7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f9e1u; recomp_jump(c, 0x60f9e7u); return;
}
__attribute__((noinline)) void fn_0060f9e7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060f9e7 MOV ECX,EAX */
    {   /* 0060f9e9 CALL 0x469ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60f9eeu);
        recomp_call(c, 0x469ee0u);
    }
    c->eip = 0x60f9e9u; recomp_jump(c, 0x60f9eeu); return;
}
__attribute__((noinline)) void fn_0060f9ee(X86 *RECOMP_CTX c) {
    {   /* 0060f9ee CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x60f9f1u; recomp_jump(c, 0x60fa85u); return; }  /* 0060f9f1 JNE 0x60fa85 */
    c->eip = 0x60f9f1u; recomp_jump(c, 0x60f9f7u); return;
}
__attribute__((noinline)) void fn_0060f9f7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060f9f7 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[0] = rd32(c->r[1]);  /* 0060f9fa MOV EAX,dword ptr [ECX] */
    {   /* 0060f9fc CALL dword ptr [EAX + 0x25c] */
        uint32_t t_ = rd32((c->r[0] + 0x25cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60fa02u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60f9fcu; recomp_jump(c, 0x60fa02u); return;
}
__attribute__((noinline)) void fn_0060fa02(X86 *RECOMP_CTX c) {
    {   /* 0060fa02 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fa04u; recomp_jump(c, 0x60fa85u); return; }  /* 0060fa04 JNE 0x60fa85 */
    c->eip = 0x60fa04u; recomp_jump(c, 0x60fa06u); return;
}
__attribute__((noinline)) void fn_0060fa06(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060fa06 MOV ECX,ESI */
    {   /* 0060fa08 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fa0du);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60fa08u; recomp_jump(c, 0x60fa0du); return;
}
__attribute__((noinline)) void fn_0060fa0d(X86 *RECOMP_CTX c) {
    {   /* 0060fa0d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fa0fu; recomp_jump(c, 0x60fa2du); return; }  /* 0060fa0f JE 0x60fa2d */
    c->eip = 0x60fa0fu; recomp_jump(c, 0x60fa11u); return;
}
__attribute__((noinline)) void fn_0060fa11(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060fa11 MOV ECX,ESI */
    {   /* 0060fa13 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fa18u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60fa13u; recomp_jump(c, 0x60fa18u); return;
}
__attribute__((noinline)) void fn_0060fa18(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060fa18 MOV ECX,EAX */
    {   /* 0060fa1a CALL 0x5d24e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fa1fu);
        recomp_call(c, 0x5d24e0u);
    }
    c->eip = 0x60fa1au; recomp_jump(c, 0x60fa1fu); return;
}
__attribute__((noinline)) void fn_0060fa1f(X86 *RECOMP_CTX c) {
    {   /* 0060fa1f NEG AL */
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
    {   /* 0060fa21 SBB EAX,EAX */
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
    {   /* 0060fa23 AND EAX,0xffffffd3 */
        uint32_t r_ = (c->r[0] & 0xffffffd3u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060fa26 ADD EAX,0x32 */
        uint32_t a_ = c->r[0], b_ = 0x32u;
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
    c->r[7] = c->r[0];  /* 0060fa29 MOV EDI,EAX */
    c->eip = 0x60fa2bu; recomp_jump(c, 0x60fa2fu); return;  /* 0060fa2b JMP 0x60fa2f */
}
__attribute__((noinline)) void fn_0060fa2d(X86 *RECOMP_CTX c) {
    {   /* 0060fa2d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60fa2du; recomp_jump(c, 0x60fa2fu); return;
}
__attribute__((noinline)) void fn_0060fa2f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x17eu))) & 0xffu);  /* 0060fa2f MOV AL,byte ptr [ESI + 0x17e] */
    {   /* 0060fa35 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fa37u; recomp_jump(c, 0x60fa48u); return; }  /* 0060fa37 JE 0x60fa48 */
    c->eip = 0x60fa37u; recomp_jump(c, 0x60fa39u); return;
}
__attribute__((noinline)) void fn_0060fa39(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[6] + 0x159u))) & 0xffu);  /* 0060fa39 MOV DL,byte ptr [ESI + 0x159] */
    {   /* 0060fa3f TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0060fa41 SETE AL */
    {   /* 0060fa44 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fa46u; recomp_jump(c, 0x60fa8au); return; }  /* 0060fa46 JNE 0x60fa8a */
    c->eip = 0x60fa46u; recomp_jump(c, 0x60fa48u); return;
}
__attribute__((noinline)) void fn_0060fa48(X86 *RECOMP_CTX c) {
    {   /* 0060fa48 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fa4a CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fa4fu);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x60fa4au; recomp_jump(c, 0x60fa4fu); return;
}
__attribute__((noinline)) void fn_0060fa4f(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0060fa4f CDQ */
    c->r[1] = 0x64u;  /* 0060fa50 MOV ECX,0x64 */
    {   /* 0060fa55 IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x60fa55u);
        if (reob_fault) return;
    }
    {   /* 0060fa57 ADD ESP,0x4 */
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
    {   /* 0060fa5a CMP EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x60fa5cu; recomp_jump(c, 0x60fa72u); return; }  /* 0060fa5c JGE 0x60fa72 */
    c->eip = 0x60fa5cu; recomp_jump(c, 0x60fa5eu); return;
}
__attribute__((noinline)) void fn_0060fa5e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x159u))) & 0xffu);  /* 0060fa5e MOV AL,byte ptr [ESI + 0x159] */
    {   /* 0060fa64 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fa66u; recomp_jump(c, 0x60fa72u); return; }  /* 0060fa66 JNE 0x60fa72 */
    c->eip = 0x60fa66u; recomp_jump(c, 0x60fa68u); return;
}
__attribute__((noinline)) void fn_0060fa68(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x158u))) & 0xffu);  /* 0060fa68 MOV AL,byte ptr [ESI + 0x158] */
    {   /* 0060fa6e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fa70u; recomp_jump(c, 0x60fa8au); return; }  /* 0060fa70 JNE 0x60fa8a */
    c->eip = 0x60fa70u; recomp_jump(c, 0x60fa72u); return;
}
__attribute__((noinline)) void fn_0060fa72(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060fa72 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0060fa75 MOV EDX,dword ptr [ECX] */
    {   /* 0060fa77 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fa78 CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60fa7eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60fa78u; recomp_jump(c, 0x60fa7eu); return;
}
__attribute__((noinline)) void fn_0060fa7e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060fa7e MOV ECX,EAX */
    {   /* 0060fa80 CALL 0x469dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fa85u);
        recomp_call(c, 0x469dd0u);
    }
    c->eip = 0x60fa80u; recomp_jump(c, 0x60fa85u); return;
}
__attribute__((noinline)) void fn_0060fa85(X86 *RECOMP_CTX c) {
    {   /* 0060fa85 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x60fa85u; recomp_jump(c, 0x60fa86u); return;
}
__attribute__((noinline)) void fn_0060fa86(X86 *RECOMP_CTX c) {
    {   /* 0060fa86 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x60fa86u; recomp_jump(c, 0x60fa87u); return;
}
__attribute__((noinline)) void fn_0060fa87(X86 *RECOMP_CTX c) {
    {   /* 0060fa87 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060fa88 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060fa89 RET */
}
__attribute__((noinline)) void fn_0060fa8a(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x17eu), (uint8_t)(0x0u));  /* 0060fa8a MOV byte ptr [ESI + 0x17e],0x0 */
    c->eip = 0x60fa8au; recomp_jump(c, 0x60fa91u); return;
}
__attribute__((noinline)) void fn_0060fa91(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x180u));  /* 0060fa91 MOV EAX,dword ptr [ESI + 0x180] */
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0060fa97 MOV EDI,dword ptr [ESI + 0x3c] */
    {   /* 0060fa9a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0060fa9b LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0060fa9f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060faa0 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0060faa2 MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 0060faaa CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60faafu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60faaau; recomp_jump(c, 0x60faafu); return;
}
__attribute__((noinline)) void fn_0060faaf(X86 *RECOMP_CTX c) {
    {   /* 0060faaf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fab0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fab1 CALL 0x60a840 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fab6u);
        recomp_call(c, 0x60a840u);
    }
    c->eip = 0x60fab1u; recomp_jump(c, 0x60fab6u); return;
}
__attribute__((noinline)) void fn_0060fab6(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0060fab6 FSTP ST0 */
    c->r[6] = rd32((c->r[6] + 0x3cu));  /* 0060fab8 MOV ESI,dword ptr [ESI + 0x3c] */
    {   /* 0060fabb ADD ESP,0x10 */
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
    c->r[1] = c->r[6];  /* 0060fabe MOV ECX,ESI */
    {   /* 0060fac0 CALL 0x4a20d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fac5u);
        recomp_call(c, 0x4a20d0u);
    }
    c->eip = 0x60fac0u; recomp_jump(c, 0x60fac5u); return;
}
__attribute__((noinline)) void fn_0060fac5(X86 *RECOMP_CTX c) {
    {   /* 0060fac5 FADD float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0060fac9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060faca MOV ECX,ESI */
    {   /* 0060facc FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060facf CALL 0x645840 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fad4u);
        recomp_call(c, 0x645840u);
    }
    c->eip = 0x60facfu; recomp_jump(c, 0x60fad4u); return;
}
__attribute__((noinline)) void fn_0060fad4(X86 *RECOMP_CTX c) {
    {   /* 0060fad4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060fad5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060fad6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060fad7 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060fad8 RET */
}
__attribute__((noinline)) void fn_0060fad9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x74u));  /* 0060fad9 MOV EDX,dword ptr [ESI + 0x74] */
    wr32((c->r[6] + 0x74u), (uint32_t)(c->r[3]));  /* 0060fadc MOV dword ptr [ESI + 0x74],EBX */
    {   /* 0060fadf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[2]));  /* 0060fae0 MOV dword ptr [ESI + 0x78],EDX */
    {   /* 0060fae3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060fae4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060fae5 RET */
}
__attribute__((noinline)) void fn_0060faf0(X86 *RECOMP_CTX c) {
    {   /* 0060faf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060faf1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060faf3 MOV ESI,ECX */
    {   /* 0060faf5 CALL 0x6059b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fafau);
        recomp_call(c, 0x6059b0u);
    }
    c->eip = 0x60faf5u; recomp_jump(c, 0x60fafau); return;
}
__attribute__((noinline)) void fn_0060fafa(X86 *RECOMP_CTX c) {
    {   /* 0060fafa TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fafcu; recomp_jump(c, 0x60fbaau); return; }  /* 0060fafc JNE 0x60fbaa */
    c->eip = 0x60fafcu; recomp_jump(c, 0x60fb02u); return;
}
__attribute__((noinline)) void fn_0060fb02(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060fb02 MOV ECX,ESI */
    wr8((c->r[6] + 0x17eu), (uint8_t)(0x1u));  /* 0060fb04 MOV byte ptr [ESI + 0x17e],0x1 */
    {   /* 0060fb0b CALL 0x60d670 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fb10u);
        recomp_call(c, 0x60d670u);
    }
    c->eip = 0x60fb0bu; recomp_jump(c, 0x60fb10u); return;
}
__attribute__((noinline)) void fn_0060fb10(X86 *RECOMP_CTX c) {
    {   /* 0060fb10 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fb12u; recomp_jump(c, 0x60fbaau); return; }  /* 0060fb12 JNE 0x60fbaa */
    c->eip = 0x60fb12u; recomp_jump(c, 0x60fb18u); return;
}
__attribute__((noinline)) void fn_0060fb18(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0060fb18 MOV EAX,dword ptr [ESI + 0x44] */
    c->r[1] = 0xbf800000u;  /* 0060fb1b MOV ECX,0xbf800000 */
    wr32((c->r[6] + 0xd4u), (uint32_t)(c->r[0]));  /* 0060fb20 MOV dword ptr [ESI + 0xd4],EAX */
    wr32((c->r[6] + 0xd8u), (uint32_t)(0x40400000u));  /* 0060fb26 MOV dword ptr [ESI + 0xd8],0x40400000 */
    wr32((c->r[6] + 0xdcu), (uint32_t)(c->r[1]));  /* 0060fb30 MOV dword ptr [ESI + 0xdc],ECX */
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060fb36 MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 0060fb39 CMP EAX,0xa */
        uint32_t a_ = c->r[0], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fb3cu; recomp_jump(c, 0x60fb9bu); return; }  /* 0060fb3c JE 0x60fb9b */
    c->eip = 0x60fb3cu; recomp_jump(c, 0x60fb3eu); return;
}
__attribute__((noinline)) void fn_0060fb3e(X86 *RECOMP_CTX c) {
    {   /* 0060fb3e CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x60fb41u; recomp_jump(c, 0x60fb49u); return; }  /* 0060fb41 JNE 0x60fb49 */
    c->eip = 0x60fb41u; recomp_jump(c, 0x60fb43u); return;
}
__attribute__((noinline)) void fn_0060fb43(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xccu), (uint32_t)(c->r[1]));  /* 0060fb43 MOV dword ptr [ESI + 0xcc],ECX */
    c->eip = 0x60fb43u; recomp_jump(c, 0x60fb49u); return;
}
__attribute__((noinline)) void fn_0060fb49(X86 *RECOMP_CTX c) {
    {   /* 0060fb49 CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x60fb4cu; recomp_jump(c, 0x60fb58u); return; }  /* 0060fb4c JNE 0x60fb58 */
    c->eip = 0x60fb4cu; recomp_jump(c, 0x60fb4eu); return;
}
__attribute__((noinline)) void fn_0060fb4e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x12cu), (uint32_t)(0x0u));  /* 0060fb4e MOV dword ptr [ESI + 0x12c],0x0 */
    c->eip = 0x60fb4eu; recomp_jump(c, 0x60fb58u); return;
}
__attribute__((noinline)) void fn_0060fb58(X86 *RECOMP_CTX c) {
    {   /* 0060fb58 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x60fb5bu; recomp_jump(c, 0x60fb78u); return; }  /* 0060fb5b JNE 0x60fb78 */
    c->eip = 0x60fb5bu; recomp_jump(c, 0x60fb5du); return;
}
__attribute__((noinline)) void fn_0060fb5d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadd1c0u));  /* 0060fb5d FLD float ptr [0xadd1c0] */
    c->r[2] = rd32((c->r[6] + 0x44u));  /* 0060fb63 MOV EDX,dword ptr [ESI + 0x44] */
    {   /* 0060fb66 FSTP float ptr [ESI + 0xf0] */
        wrf32((c->r[6] + 0xf0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[6] + 0xecu), (uint32_t)(c->r[2]));  /* 0060fb6c MOV dword ptr [ESI + 0xec],EDX */
    wr32((c->r[6] + 0xf4u), (uint32_t)(c->r[1]));  /* 0060fb72 MOV dword ptr [ESI + 0xf4],ECX */
    c->eip = 0x60fb72u; recomp_jump(c, 0x60fb78u); return;
}
__attribute__((noinline)) void fn_0060fb78(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060fb78 MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 0060fb7b CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x60fb7eu; recomp_jump(c, 0x60fb9bu); return; }  /* 0060fb7e JE 0x60fb9b */
    c->eip = 0x60fb7eu; recomp_jump(c, 0x60fb80u); return;
}
__attribute__((noinline)) void fn_0060fb80(X86 *RECOMP_CTX c) {
    {   /* 0060fb80 CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fb83u; recomp_jump(c, 0x60fb9bu); return; }  /* 0060fb83 JE 0x60fb9b */
    c->eip = 0x60fb83u; recomp_jump(c, 0x60fb85u); return;
}
__attribute__((noinline)) void fn_0060fb85(X86 *RECOMP_CTX c) {
    {   /* 0060fb85 CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fb88u; recomp_jump(c, 0x60fb9bu); return; }  /* 0060fb88 JE 0x60fb9b */
    c->eip = 0x60fb88u; recomp_jump(c, 0x60fb8au); return;
}
__attribute__((noinline)) void fn_0060fb8a(X86 *RECOMP_CTX c) {
    {   /* 0060fb8a CMP EAX,0x8 */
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
    if (c->eflags_zf) { c->eip = 0x60fb8du; recomp_jump(c, 0x60fb9bu); return; }  /* 0060fb8d JE 0x60fb9b */
    c->eip = 0x60fb8du; recomp_jump(c, 0x60fb8fu); return;
}
__attribute__((noinline)) void fn_0060fb8f(X86 *RECOMP_CTX c) {
    {   /* 0060fb8f CMP EAX,0xc */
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
    if (c->eflags_zf) { c->eip = 0x60fb92u; recomp_jump(c, 0x60fb9bu); return; }  /* 0060fb92 JE 0x60fb9b */
    c->eip = 0x60fb92u; recomp_jump(c, 0x60fb94u); return;
}
__attribute__((noinline)) void fn_0060fb94(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x191u), (uint8_t)(0x1u));  /* 0060fb94 MOV byte ptr [ESI + 0x191],0x1 */
    c->eip = 0x60fb94u; recomp_jump(c, 0x60fb9bu); return;
}
__attribute__((noinline)) void fn_0060fb9b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x6cu), (uint32_t)(0xau));  /* 0060fb9b MOV dword ptr [ESI + 0x6c],0xa */
    c->r[1] = c->r[6];  /* 0060fba2 MOV ECX,ESI */
    {   /* 0060fba4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x60fba5u; recomp_jump(c, 0x604070u); return;  /* 0060fba5 JMP 0x604070 */
}
__attribute__((noinline)) void fn_0060fbaa(X86 *RECOMP_CTX c) {
    {   /* 0060fbaa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060fbab RET */
}
__attribute__((noinline)) void fn_0060fbb0(X86 *RECOMP_CTX c) {
    {   /* 0060fbb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fbb1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060fbb3 MOV ESI,ECX */
    {   /* 0060fbb5 CALL 0x6059b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fbbau);
        recomp_call(c, 0x6059b0u);
    }
    c->eip = 0x60fbb5u; recomp_jump(c, 0x60fbbau); return;
}
__attribute__((noinline)) void fn_0060fbba(X86 *RECOMP_CTX c) {
    {   /* 0060fbba TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fbbcu; recomp_jump(c, 0x60fc62u); return; }  /* 0060fbbc JNE 0x60fc62 */
    c->eip = 0x60fbbcu; recomp_jump(c, 0x60fbc2u); return;
}
__attribute__((noinline)) void fn_0060fbc2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060fbc2 MOV ECX,ESI */
    wr8((c->r[6] + 0x17fu), (uint8_t)(0x1u));  /* 0060fbc4 MOV byte ptr [ESI + 0x17f],0x1 */
    {   /* 0060fbcb CALL 0x60d670 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fbd0u);
        recomp_call(c, 0x60d670u);
    }
    c->eip = 0x60fbcbu; recomp_jump(c, 0x60fbd0u); return;
}
__attribute__((noinline)) void fn_0060fbd0(X86 *RECOMP_CTX c) {
    {   /* 0060fbd0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fbd2u; recomp_jump(c, 0x60fc62u); return; }  /* 0060fbd2 JNE 0x60fc62 */
    c->eip = 0x60fbd2u; recomp_jump(c, 0x60fbd8u); return;
}
__attribute__((noinline)) void fn_0060fbd8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060fbd8 MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 0060fbdb CMP EAX,0xf */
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
    c->r[1] = 0xbf800000u;  /* 0060fbde MOV ECX,0xbf800000 */
    if (c->eflags_zf) { c->eip = 0x60fbe3u; recomp_jump(c, 0x60fc42u); return; }  /* 0060fbe3 JE 0x60fc42 */
    c->eip = 0x60fbe3u; recomp_jump(c, 0x60fbe5u); return;
}
__attribute__((noinline)) void fn_0060fbe5(X86 *RECOMP_CTX c) {
    {   /* 0060fbe5 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x60fbe8u; recomp_jump(c, 0x60fbf0u); return; }  /* 0060fbe8 JNE 0x60fbf0 */
    c->eip = 0x60fbe8u; recomp_jump(c, 0x60fbeau); return;
}
__attribute__((noinline)) void fn_0060fbea(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xccu), (uint32_t)(c->r[1]));  /* 0060fbea MOV dword ptr [ESI + 0xcc],ECX */
    c->eip = 0x60fbeau; recomp_jump(c, 0x60fbf0u); return;
}
__attribute__((noinline)) void fn_0060fbf0(X86 *RECOMP_CTX c) {
    {   /* 0060fbf0 CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x60fbf3u; recomp_jump(c, 0x60fbffu); return; }  /* 0060fbf3 JNE 0x60fbff */
    c->eip = 0x60fbf3u; recomp_jump(c, 0x60fbf5u); return;
}
__attribute__((noinline)) void fn_0060fbf5(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x12cu), (uint32_t)(0x0u));  /* 0060fbf5 MOV dword ptr [ESI + 0x12c],0x0 */
    c->eip = 0x60fbf5u; recomp_jump(c, 0x60fbffu); return;
}
__attribute__((noinline)) void fn_0060fbff(X86 *RECOMP_CTX c) {
    {   /* 0060fbff CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x60fc02u; recomp_jump(c, 0x60fc1fu); return; }  /* 0060fc02 JNE 0x60fc1f */
    c->eip = 0x60fc02u; recomp_jump(c, 0x60fc04u); return;
}
__attribute__((noinline)) void fn_0060fc04(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadd1c0u));  /* 0060fc04 FLD float ptr [0xadd1c0] */
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0060fc0a MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 0060fc0d FSTP float ptr [ESI + 0xf0] */
        wrf32((c->r[6] + 0xf0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[6] + 0xecu), (uint32_t)(c->r[0]));  /* 0060fc13 MOV dword ptr [ESI + 0xec],EAX */
    wr32((c->r[6] + 0xf4u), (uint32_t)(c->r[1]));  /* 0060fc19 MOV dword ptr [ESI + 0xf4],ECX */
    c->eip = 0x60fc19u; recomp_jump(c, 0x60fc1fu); return;
}
__attribute__((noinline)) void fn_0060fc1f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060fc1f MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 0060fc22 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x60fc25u; recomp_jump(c, 0x60fc42u); return; }  /* 0060fc25 JE 0x60fc42 */
    c->eip = 0x60fc25u; recomp_jump(c, 0x60fc27u); return;
}
__attribute__((noinline)) void fn_0060fc27(X86 *RECOMP_CTX c) {
    {   /* 0060fc27 CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fc2au; recomp_jump(c, 0x60fc42u); return; }  /* 0060fc2a JE 0x60fc42 */
    c->eip = 0x60fc2au; recomp_jump(c, 0x60fc2cu); return;
}
__attribute__((noinline)) void fn_0060fc2c(X86 *RECOMP_CTX c) {
    {   /* 0060fc2c CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fc2fu; recomp_jump(c, 0x60fc42u); return; }  /* 0060fc2f JE 0x60fc42 */
    c->eip = 0x60fc2fu; recomp_jump(c, 0x60fc31u); return;
}
__attribute__((noinline)) void fn_0060fc31(X86 *RECOMP_CTX c) {
    {   /* 0060fc31 CMP EAX,0x8 */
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
    if (c->eflags_zf) { c->eip = 0x60fc34u; recomp_jump(c, 0x60fc42u); return; }  /* 0060fc34 JE 0x60fc42 */
    c->eip = 0x60fc34u; recomp_jump(c, 0x60fc36u); return;
}
__attribute__((noinline)) void fn_0060fc36(X86 *RECOMP_CTX c) {
    {   /* 0060fc36 CMP EAX,0xc */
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
    if (c->eflags_zf) { c->eip = 0x60fc39u; recomp_jump(c, 0x60fc42u); return; }  /* 0060fc39 JE 0x60fc42 */
    c->eip = 0x60fc39u; recomp_jump(c, 0x60fc3bu); return;
}
__attribute__((noinline)) void fn_0060fc3b(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x191u), (uint8_t)(0x1u));  /* 0060fc3b MOV byte ptr [ESI + 0x191],0x1 */
    c->eip = 0x60fc3bu; recomp_jump(c, 0x60fc42u); return;
}
__attribute__((noinline)) void fn_0060fc42(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x44u));  /* 0060fc42 MOV EDX,dword ptr [ESI + 0x44] */
    wr32((c->r[6] + 0x6cu), (uint32_t)(0xfu));  /* 0060fc45 MOV dword ptr [ESI + 0x6c],0xf */
    wr32((c->r[6] + 0xd4u), (uint32_t)(c->r[2]));  /* 0060fc4c MOV dword ptr [ESI + 0xd4],EDX */
    wr32((c->r[6] + 0xd8u), (uint32_t)(0x40400000u));  /* 0060fc52 MOV dword ptr [ESI + 0xd8],0x40400000 */
    wr32((c->r[6] + 0xdcu), (uint32_t)(c->r[1]));  /* 0060fc5c MOV dword ptr [ESI + 0xdc],ECX */
    c->eip = 0x60fc5cu; recomp_jump(c, 0x60fc62u); return;
}
__attribute__((noinline)) void fn_0060fc62(X86 *RECOMP_CTX c) {
    {   /* 0060fc62 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060fc63 RET */
}
__attribute__((noinline)) void fn_0060fc70(X86 *RECOMP_CTX c) {
    {   /* 0060fc70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060fc71 MOV ESI,ECX */
    {   /* 0060fc73 CMP dword ptr [ESI + 0x70],0x8 */
        uint32_t ad_ = (c->r[6] + 0x70u);
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fc77u; recomp_jump(c, 0x60fd66u); return; }  /* 0060fc77 JE 0x60fd66 */
    c->eip = 0x60fc77u; recomp_jump(c, 0x60fc7du); return;
}
__attribute__((noinline)) void fn_0060fc7d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x44u)));  /* 0060fc7d FLD float ptr [ESI + 0x44] */
    {   /* 0060fc80 FSUB float ptr [ESI + 0x134] */
        double v_ = (double)rdf32((c->r[6] + 0x134u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0060fc86 FCOMP float ptr [ESI + 0x138] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x138u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060fc8c FNSTSW AX */
    {   /* 0060fc8e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fc91u; recomp_jump(c, 0x60fd66u); return; }  /* 0060fc91 JNE 0x60fd66 */
    c->eip = 0x60fc91u; recomp_jump(c, 0x60fc97u); return;
}
__attribute__((noinline)) void fn_0060fc97(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0060fc97 MOV EAX,dword ptr [ESI + 0x44] */
    fpush(c, (double)rdf32(0xadd7dcu));  /* 0060fc9a FLD float ptr [0xadd7dc] */
    {   /* 0060fca0 FSTP float ptr [ESI + 0x138] */
        wrf32((c->r[6] + 0x138u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[6] + 0x134u), (uint32_t)(c->r[0]));  /* 0060fca6 MOV dword ptr [ESI + 0x134],EAX */
    wr32((c->r[6] + 0x13cu), (uint32_t)(0xbf800000u));  /* 0060fcac MOV dword ptr [ESI + 0x13c],0xbf800000 */
    c->r[1] = rd32((c->r[6] + 0x178u));  /* 0060fcb6 MOV ECX,dword ptr [ESI + 0x178] */
    {   /* 0060fcbc CMP ECX,dword ptr [0xadd168] */
        uint32_t a_ = c->r[1], b_ = rd32(0xadd168u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x60fcc2u; recomp_jump(c, 0x60fce6u); return; }  /* 0060fcc2 JG 0x60fce6 */
    c->eip = 0x60fcc2u; recomp_jump(c, 0x60fcc4u); return;
}
__attribute__((noinline)) void fn_0060fcc4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060fcc4 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060fcc7 CALL 0x5d2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fcccu);
        recomp_call(c, 0x5d2450u);
    }
    c->eip = 0x60fcc7u; recomp_jump(c, 0x60fcccu); return;
}
__attribute__((noinline)) void fn_0060fccc(X86 *RECOMP_CTX c) {
    {   /* 0060fccc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fcceu; recomp_jump(c, 0x60fce6u); return; }  /* 0060fcce JNE 0x60fce6 */
    c->eip = 0x60fcceu; recomp_jump(c, 0x60fcd0u); return;
}
__attribute__((noinline)) void fn_0060fcd0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x9cu));  /* 0060fcd0 MOV EDX,dword ptr [ESI + 0x9c] */
    {   /* 0060fcd6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060fcd7 MOV ECX,ESI */
    {   /* 0060fcd9 CALL 0x60e820 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fcdeu);
        recomp_call(c, 0x60e820u);
    }
    c->eip = 0x60fcd9u; recomp_jump(c, 0x60fcdeu); return;
}
__attribute__((noinline)) void fn_0060fcde(X86 *RECOMP_CTX c) {
    {   /* 0060fcde TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fce0u; recomp_jump(c, 0x60fd66u); return; }  /* 0060fce0 JNE 0x60fd66 */
    c->eip = 0x60fce0u; recomp_jump(c, 0x60fce6u); return;
}
__attribute__((noinline)) void fn_0060fce6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x94u));  /* 0060fce6 MOV EAX,dword ptr [ESI + 0x94] */
    {   /* 0060fcec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060fced MOV ECX,ESI */
    {   /* 0060fcef CALL 0x60e820 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fcf4u);
        recomp_call(c, 0x60e820u);
    }
    c->eip = 0x60fcefu; recomp_jump(c, 0x60fcf4u); return;
}
__attribute__((noinline)) void fn_0060fcf4(X86 *RECOMP_CTX c) {
    {   /* 0060fcf4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fcf6u; recomp_jump(c, 0x60fd66u); return; }  /* 0060fcf6 JNE 0x60fd66 */
    c->eip = 0x60fcf6u; recomp_jump(c, 0x60fcf8u); return;
}
__attribute__((noinline)) void fn_0060fcf8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x98u));  /* 0060fcf8 MOV ECX,dword ptr [ESI + 0x98] */
    {   /* 0060fcfe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060fcff MOV ECX,ESI */
    {   /* 0060fd01 CALL 0x60e820 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fd06u);
        recomp_call(c, 0x60e820u);
    }
    c->eip = 0x60fd01u; recomp_jump(c, 0x60fd06u); return;
}
__attribute__((noinline)) void fn_0060fd06(X86 *RECOMP_CTX c) {
    {   /* 0060fd06 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fd08u; recomp_jump(c, 0x60fd66u); return; }  /* 0060fd08 JNE 0x60fd66 */
    c->eip = 0x60fd08u; recomp_jump(c, 0x60fd0au); return;
}
__attribute__((noinline)) void fn_0060fd0a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x90u));  /* 0060fd0a MOV EAX,dword ptr [ESI + 0x90] */
    {   /* 0060fd10 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fd12u; recomp_jump(c, 0x60fd58u); return; }  /* 0060fd12 JNE 0x60fd58 */
    c->eip = 0x60fd12u; recomp_jump(c, 0x60fd14u); return;
}
__attribute__((noinline)) void fn_0060fd14(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x68u));  /* 0060fd14 MOV EAX,dword ptr [ESI + 0x68] */
    {   /* 0060fd17 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fd19u; recomp_jump(c, 0x60fd58u); return; }  /* 0060fd19 JE 0x60fd58 */
    c->eip = 0x60fd19u; recomp_jump(c, 0x60fd1bu); return;
}
__attribute__((noinline)) void fn_0060fd1b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0060fd1b MOV EAX,dword ptr [EAX] */
    {   /* 0060fd1d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x90u), (uint32_t)(c->r[0]));  /* 0060fd1f MOV dword ptr [ESI + 0x90],EAX */
    if (c->eflags_zf) { c->eip = 0x60fd25u; recomp_jump(c, 0x60fd30u); return; }  /* 0060fd25 JE 0x60fd30 */
    c->eip = 0x60fd25u; recomp_jump(c, 0x60fd27u); return;
}
__attribute__((noinline)) void fn_0060fd27(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0060fd27 MOV ECX,dword ptr [EAX] */
    {   /* 0060fd29 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fd2b CALL 0x419270 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fd30u);
        recomp_call(c, 0x419270u);
    }
    c->eip = 0x60fd2bu; recomp_jump(c, 0x60fd30u); return;
}
__attribute__((noinline)) void fn_0060fd30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 0060fd30 MOV ECX,dword ptr [ESI + 0x68] */
    {   /* 0060fd33 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fd34 CALL 0x603490 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fd39u);
        recomp_call(c, 0x603490u);
    }
    c->eip = 0x60fd34u; recomp_jump(c, 0x60fd39u); return;
}
__attribute__((noinline)) void fn_0060fd39(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x68u));  /* 0060fd39 MOV EDI,dword ptr [ESI + 0x68] */
    c->r[1] = c->r[7];  /* 0060fd3c MOV ECX,EDI */
    {   /* 0060fd3e CALL 0x668f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fd43u);
        recomp_call(c, 0x668f40u);
    }
    c->eip = 0x60fd3eu; recomp_jump(c, 0x60fd43u); return;
}
__attribute__((noinline)) void fn_0060fd43(X86 *RECOMP_CTX c) {
    {   /* 0060fd43 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fd45u; recomp_jump(c, 0x60fd57u); return; }  /* 0060fd45 JE 0x60fd57 */
    c->eip = 0x60fd45u; recomp_jump(c, 0x60fd47u); return;
}
__attribute__((noinline)) void fn_0060fd47(X86 *RECOMP_CTX c) {
    {   /* 0060fd47 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fd48 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fd4du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x60fd48u; recomp_jump(c, 0x60fd4du); return;
}
__attribute__((noinline)) void fn_0060fd4d(X86 *RECOMP_CTX c) {
    {   /* 0060fd4d ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x68u), (uint32_t)(0x0u));  /* 0060fd50 MOV dword ptr [ESI + 0x68],0x0 */
    c->eip = 0x60fd50u; recomp_jump(c, 0x60fd57u); return;
}
__attribute__((noinline)) void fn_0060fd57(X86 *RECOMP_CTX c) {
    {   /* 0060fd57 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x60fd57u; recomp_jump(c, 0x60fd58u); return;
}
__attribute__((noinline)) void fn_0060fd58(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x90u));  /* 0060fd58 MOV EDX,dword ptr [ESI + 0x90] */
    {   /* 0060fd5e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060fd5f MOV ECX,ESI */
    {   /* 0060fd61 CALL 0x60e820 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fd66u);
        recomp_call(c, 0x60e820u);
    }
    c->eip = 0x60fd61u; recomp_jump(c, 0x60fd66u); return;
}
__attribute__((noinline)) void fn_0060fd66(X86 *RECOMP_CTX c) {
    {   /* 0060fd66 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060fd67 RET */
}
__attribute__((noinline)) void fn_0060fd70(X86 *RECOMP_CTX c) {
    {   /* 0060fd70 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x8u));  /* 0060fd71 MOV EDI,dword ptr [ESP + 0x8] */
    {   /* 0060fd75 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fd77u; recomp_jump(c, 0x60fe52u); return; }  /* 0060fd77 JE 0x60fe52 */
    c->eip = 0x60fd77u; recomp_jump(c, 0x60fd7du); return;
}
__attribute__((noinline)) void fn_0060fd7d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0060fd7d MOV ECX,dword ptr [EDI + 0x58] */
    {   /* 0060fd80 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fd82u; recomp_jump(c, 0x60fe52u); return; }  /* 0060fd82 JE 0x60fe52 */
    c->eip = 0x60fd82u; recomp_jump(c, 0x60fd88u); return;
}
__attribute__((noinline)) void fn_0060fd88(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0060fd88 MOV EAX,dword ptr [ECX] */
    {   /* 0060fd8a CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x60fd8du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60fd8au; recomp_jump(c, 0x60fd8du); return;
}
__attribute__((noinline)) void fn_0060fd8d(X86 *RECOMP_CTX c) {
    {   /* 0060fd8d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fd8fu; recomp_jump(c, 0x60fe52u); return; }  /* 0060fd8f JNE 0x60fe52 */
    c->eip = 0x60fd8fu; recomp_jump(c, 0x60fd95u); return;
}
__attribute__((noinline)) void fn_0060fd95(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0060fd95 MOV EDX,dword ptr [EDI] */
    {   /* 0060fd97 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fd98 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fd99 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060fd9a MOV ECX,EDI */
    {   /* 0060fd9c XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060fd9e CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60fda4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60fd9eu; recomp_jump(c, 0x60fda4u); return;
}
__attribute__((noinline)) void fn_0060fda4(X86 *RECOMP_CTX c) {
    {   /* 0060fda4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fda6u; recomp_jump(c, 0x60fdeeu); return; }  /* 0060fda6 JE 0x60fdee */
    c->eip = 0x60fda6u; recomp_jump(c, 0x60fda8u); return;
}
__attribute__((noinline)) void fn_0060fda8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0060fda8 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060fdaa MOV ECX,EDI */
    {   /* 0060fdac CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60fdb2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60fdacu; recomp_jump(c, 0x60fdb2u); return;
}
__attribute__((noinline)) void fn_0060fdb2(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0060fdb2 MOV ESI,EAX */
    {   /* 0060fdb4 ADD ESI,0x15c */
        uint32_t a_ = c->r[6], b_ = 0x15cu;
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
    if (c->eflags_zf) { c->eip = 0x60fdbau; recomp_jump(c, 0x60fe4bu); return; }  /* 0060fdba JE 0x60fe4b */
    c->eip = 0x60fdbau; recomp_jump(c, 0x60fdc0u); return;
}
__attribute__((noinline)) void fn_0060fdc0(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x24u));  /* 0060fdc0 MOV EBP,dword ptr [ESP + 0x24] */
    c->eip = 0x60fdc0u; recomp_jump(c, 0x60fdc4u); return;
}
__attribute__((noinline)) void fn_0060fdc4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0060fdc4 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 0060fdc8 MOV EAX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0060fdca MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0060fdce MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0060fdd1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fdd2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fdd3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fdd4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0060fdd5 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0060fdd9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fdda PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fddb CALL 0x60ec30 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fde0u);
        recomp_call(c, 0x60ec30u);
    }
    c->eip = 0x60fddbu; recomp_jump(c, 0x60fde0u); return;
}
__attribute__((noinline)) void fn_0060fde0(X86 *RECOMP_CTX c) {
    {   /* 0060fde0 ADD ESP,0x18 */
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
    {   /* 0060fde3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[0];  /* 0060fde5 MOV EBX,EAX */
    if (!c->eflags_zf) { c->eip = 0x60fde7u; recomp_jump(c, 0x60fdc4u); return; }  /* 0060fde7 JNE 0x60fdc4 */
    c->eip = 0x60fde7u; recomp_jump(c, 0x60fde9u); return;
}
__attribute__((noinline)) void fn_0060fde9(X86 *RECOMP_CTX c) {
    {   /* 0060fde9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060fdea POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0060fdeb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060fdec POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060fded RET */
}
__attribute__((noinline)) void fn_0060fdee(X86 *RECOMP_CTX c) {
    {   /* 0060fdee PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fdf0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4dc4u;  /* 0060fdf1 MOV ECX,0xae4dc4 */
    {   /* 0060fdf6 CALL 0x666b80 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fdfbu);
        recomp_call(c, 0x666b80u);
    }
    c->eip = 0x60fdf6u; recomp_jump(c, 0x60fdfbu); return;
}
__attribute__((noinline)) void fn_0060fdfb(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0060fdfb MOV ESI,EAX */
    {   /* 0060fdfd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0060fdff MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x60fe03u; recomp_jump(c, 0x60fe4bu); return; }  /* 0060fe03 JE 0x60fe4b */
    c->eip = 0x60fe03u; recomp_jump(c, 0x60fe05u); return;
}
__attribute__((noinline)) void fn_0060fe05(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x24u));  /* 0060fe05 MOV EBP,dword ptr [ESP + 0x24] */
    c->r[4] = c->r[4];  /* 0060fe09 LEA ESP,dword ptr [ESP] */
    c->eip = 0x60fe09u; recomp_jump(c, 0x60fe10u); return;
}
__attribute__((noinline)) void fn_0060fe10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0060fe10 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 0060fe14 MOV EAX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0060fe16 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32(c->r[0]);  /* 0060fe1a MOV EAX,dword ptr [EAX] */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0060fe1c MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0060fe1f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fe20 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0060fe21 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0060fe25 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fe26 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fe27 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fe28 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fe29 CALL 0x60ec30 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fe2eu);
        recomp_call(c, 0x60ec30u);
    }
    c->eip = 0x60fe29u; recomp_jump(c, 0x60fe2eu); return;
}
__attribute__((noinline)) void fn_0060fe2e(X86 *RECOMP_CTX c) {
    {   /* 0060fe2e ADD ESP,0x18 */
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
    {   /* 0060fe31 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[0];  /* 0060fe33 MOV EBX,EAX */
    if (!c->eflags_zf) { c->eip = 0x60fe35u; recomp_jump(c, 0x60fe10u); return; }  /* 0060fe35 JNE 0x60fe10 */
    c->eip = 0x60fe35u; recomp_jump(c, 0x60fe37u); return;
}
__attribute__((noinline)) void fn_0060fe37(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0060fe37 MOV ESI,dword ptr [ESP + 0x14] */
    c->r[1] = c->r[6];  /* 0060fe3b MOV ECX,ESI */
    {   /* 0060fe3d CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fe42u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x60fe3du; recomp_jump(c, 0x60fe42u); return;
}
__attribute__((noinline)) void fn_0060fe42(X86 *RECOMP_CTX c) {
    {   /* 0060fe42 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fe43 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fe48u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x60fe43u; recomp_jump(c, 0x60fe48u); return;
}
__attribute__((noinline)) void fn_0060fe48(X86 *RECOMP_CTX c) {
    {   /* 0060fe48 ADD ESP,0x4 */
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
    c->eip = 0x60fe48u; recomp_jump(c, 0x60fe4bu); return;
}
__attribute__((noinline)) void fn_0060fe4b(X86 *RECOMP_CTX c) {
    {   /* 0060fe4b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060fe4c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[3];  /* 0060fe4d MOV EAX,EBX */
    {   /* 0060fe4f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060fe50 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060fe51 RET */
}
__attribute__((noinline)) void fn_0060fe52(X86 *RECOMP_CTX c) {
    {   /* 0060fe52 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060fe54 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060fe55 RET */
}
__attribute__((noinline)) void fn_0060fe60(X86 *RECOMP_CTX c) {
    {   /* 0060fe60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060fe61 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 0060fe63 MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 0060fe66 CMP EAX,0x3 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x60fe69u; recomp_jump(c, 0x60ff35u); return; }  /* 0060fe69 JA 0x60ff35 */
    c->eip = 0x60fe69u; recomp_jump(c, 0x60fe6fu); return;
}
__attribute__((noinline)) void fn_0060fe6f(X86 *RECOMP_CTX c) {
    {   /* 0060fe6f JMP dword ptr [EAX*0x4 + 0x60ff38] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x60ff38u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0060fe76(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060fe76 MOV ECX,ESI */
    {   /* 0060fe78 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x60fe79u; recomp_jump(c, 0x60f8d0u); return;  /* 0060fe79 JMP 0x60f8d0 */
}
__attribute__((noinline)) void fn_0060fe7e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060fe7e MOV ECX,ESI */
    {   /* 0060fe80 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x60fe81u; recomp_jump(c, 0x60d210u); return;  /* 0060fe81 JMP 0x60d210 */
}
__attribute__((noinline)) void fn_0060fe86(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060fe86 MOV ECX,ESI */
    {   /* 0060fe88 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x60fe89u; recomp_jump(c, 0x603700u); return;  /* 0060fe89 JMP 0x603700 */
}
__attribute__((noinline)) void fn_0060fe8e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060fe8e MOV ECX,ESI */
    {   /* 0060fe90 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fe95u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60fe90u; recomp_jump(c, 0x60fe95u); return;
}
__attribute__((noinline)) void fn_0060fe95(X86 *RECOMP_CTX c) {
    {   /* 0060fe95 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fe97u; recomp_jump(c, 0x60febbu); return; }  /* 0060fe97 JE 0x60febb */
    c->eip = 0x60fe97u; recomp_jump(c, 0x60fe99u); return;
}
__attribute__((noinline)) void fn_0060fe99(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060fe99 MOV ECX,ESI */
    {   /* 0060fe9b CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fea0u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60fe9bu; recomp_jump(c, 0x60fea0u); return;
}
__attribute__((noinline)) void fn_0060fea0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0060fea0 MOV ECX,dword ptr [EAX + 0x58] */
    {   /* 0060fea3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fea5u; recomp_jump(c, 0x60febbu); return; }  /* 0060fea5 JE 0x60febb */
    c->eip = 0x60fea5u; recomp_jump(c, 0x60fea7u); return;
}
__attribute__((noinline)) void fn_0060fea7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060fea7 MOV ECX,ESI */
    {   /* 0060fea9 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60feaeu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60fea9u; recomp_jump(c, 0x60feaeu); return;
}
__attribute__((noinline)) void fn_0060feae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0060feae MOV ECX,dword ptr [EAX + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0060feb1 MOV EAX,dword ptr [ECX] */
    {   /* 0060feb3 CALL dword ptr [EAX + 0x478] */
        uint32_t t_ = rd32((c->r[0] + 0x478u));
        c->r[4] -= 4; wr32(c->r[4], 0x60feb9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60feb3u; recomp_jump(c, 0x60feb9u); return;
}
__attribute__((noinline)) void fn_0060feb9(X86 *RECOMP_CTX c) {
    c->eip = 0x60feb9u; recomp_jump(c, 0x60febdu); return;  /* 0060feb9 JMP 0x60febd */
}
__attribute__((noinline)) void fn_0060febb(X86 *RECOMP_CTX c) {
    {   /* 0060febb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60febbu; recomp_jump(c, 0x60febdu); return;
}
__attribute__((noinline)) void fn_0060febd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x1a8u));  /* 0060febd MOV ECX,dword ptr [ESI + 0x1a8] */
    {   /* 0060fec3 CMP ECX,dword ptr [0xadd348] */
        uint32_t a_ = c->r[1], b_ = rd32(0xadd348u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x60fec9u; recomp_jump(c, 0x60ff35u); return; }  /* 0060fec9 JL 0x60ff35 */
    c->eip = 0x60fec9u; recomp_jump(c, 0x60fecbu); return;
}
__attribute__((noinline)) void fn_0060fecb(X86 *RECOMP_CTX c) {
    {   /* 0060fecb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60fecdu; recomp_jump(c, 0x60ff35u); return; }  /* 0060fecd JNE 0x60ff35 */
    c->eip = 0x60fecdu; recomp_jump(c, 0x60fecfu); return;
}
__attribute__((noinline)) void fn_0060fecf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x70u));  /* 0060fecf MOV EDX,dword ptr [ESI + 0x70] */
    {   /* 0060fed2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fed3 CALL 0x602180 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fed8u);
        recomp_call(c, 0x602180u);
    }
    c->eip = 0x60fed3u; recomp_jump(c, 0x60fed8u); return;
}
__attribute__((noinline)) void fn_0060fed8(X86 *RECOMP_CTX c) {
    {   /* 0060fed8 ADD ESP,0x4 */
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
    {   /* 0060fedb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60feddu; recomp_jump(c, 0x60fee3u); return; }  /* 0060fedd JE 0x60fee3 */
    c->eip = 0x60feddu; recomp_jump(c, 0x60fedfu); return;
}
__attribute__((noinline)) void fn_0060fedf(X86 *RECOMP_CTX c) {
    {   /* 0060fedf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x60fee1u; recomp_jump(c, 0x60feecu); return;  /* 0060fee1 JMP 0x60feec */
}
__attribute__((noinline)) void fn_0060fee3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x7cu));  /* 0060fee3 MOV EAX,dword ptr [ESI + 0x7c] */
    {   /* 0060fee6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60fee8u; recomp_jump(c, 0x60fef3u); return; }  /* 0060fee8 JE 0x60fef3 */
    c->eip = 0x60fee8u; recomp_jump(c, 0x60feeau); return;
}
__attribute__((noinline)) void fn_0060feea(X86 *RECOMP_CTX c) {
    {   /* 0060feea PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x60feeau; recomp_jump(c, 0x60feecu); return;
}
__attribute__((noinline)) void fn_0060feec(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060feec MOV ECX,ESI */
    {   /* 0060feee CALL 0x60efe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60fef3u);
        recomp_call(c, 0x60efe0u);
    }
    c->eip = 0x60feeeu; recomp_jump(c, 0x60fef3u); return;
}
__attribute__((noinline)) void fn_0060fef3(X86 *RECOMP_CTX c) {
    {   /* 0060fef3 CMP dword ptr [ESI + 0x6c],0x4 */
        uint32_t ad_ = (c->r[6] + 0x6cu);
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
    if (c->eflags_zf) { c->eip = 0x60fef7u; recomp_jump(c, 0x60ff12u); return; }  /* 0060fef7 JE 0x60ff12 */
    c->eip = 0x60fef7u; recomp_jump(c, 0x60fef9u); return;
}
__attribute__((noinline)) void fn_0060fef9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0060fef9 MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 0060fefc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060fefd CALL 0x6021a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ff02u);
        recomp_call(c, 0x6021a0u);
    }
    c->eip = 0x60fefdu; recomp_jump(c, 0x60ff02u); return;
}
__attribute__((noinline)) void fn_0060ff02(X86 *RECOMP_CTX c) {
    {   /* 0060ff02 ADD ESP,0x4 */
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
    {   /* 0060ff05 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ff07u; recomp_jump(c, 0x60ff12u); return; }  /* 0060ff07 JE 0x60ff12 */
    c->eip = 0x60ff07u; recomp_jump(c, 0x60ff09u); return;
}
__attribute__((noinline)) void fn_0060ff09(X86 *RECOMP_CTX c) {
    {   /* 0060ff09 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060ff0b MOV ECX,ESI */
    {   /* 0060ff0d CALL 0x609c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ff12u);
        recomp_call(c, 0x609c20u);
    }
    c->eip = 0x60ff0du; recomp_jump(c, 0x60ff12u); return;
}
__attribute__((noinline)) void fn_0060ff12(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x80u));  /* 0060ff12 MOV EAX,dword ptr [ESI + 0x80] */
    {   /* 0060ff18 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ff1au; recomp_jump(c, 0x60ff35u); return; }  /* 0060ff1a JE 0x60ff35 */
    c->eip = 0x60ff1au; recomp_jump(c, 0x60ff1cu); return;
}
__attribute__((noinline)) void fn_0060ff1c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 0060ff1c MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 0060ff1f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ff20 CALL 0x6021a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ff25u);
        recomp_call(c, 0x6021a0u);
    }
    c->eip = 0x60ff20u; recomp_jump(c, 0x60ff25u); return;
}
__attribute__((noinline)) void fn_0060ff25(X86 *RECOMP_CTX c) {
    {   /* 0060ff25 ADD ESP,0x4 */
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
    {   /* 0060ff28 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60ff2au; recomp_jump(c, 0x60ff35u); return; }  /* 0060ff2a JNE 0x60ff35 */
    c->eip = 0x60ff2au; recomp_jump(c, 0x60ff2cu); return;
}
__attribute__((noinline)) void fn_0060ff2c(X86 *RECOMP_CTX c) {
    {   /* 0060ff2c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060ff2e MOV ECX,ESI */
    {   /* 0060ff30 CALL 0x609c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ff35u);
        recomp_call(c, 0x609c20u);
    }
    c->eip = 0x60ff30u; recomp_jump(c, 0x60ff35u); return;
}
__attribute__((noinline)) void fn_0060ff35(X86 *RECOMP_CTX c) {
    {   /* 0060ff35 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060ff36 RET */
}
__attribute__((noinline)) void fn_0060ff50(X86 *RECOMP_CTX c) {
    {   /* 0060ff50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060ff51 MOV ESI,ECX */
    {   /* 0060ff53 CALL 0x604070 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ff58u);
        recomp_call(c, 0x604070u);
    }
    c->eip = 0x60ff53u; recomp_jump(c, 0x60ff58u); return;
}
__attribute__((noinline)) void fn_0060ff58(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0060ff58 MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 0060ff5b CMP EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x60ff5eu; recomp_jump(c, 0x60ff65u); return; }  /* 0060ff5e JE 0x60ff65 */
    c->eip = 0x60ff5eu; recomp_jump(c, 0x60ff60u); return;
}
__attribute__((noinline)) void fn_0060ff60(X86 *RECOMP_CTX c) {
    {   /* 0060ff60 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x60ff63u; recomp_jump(c, 0x60ff6du); return; }  /* 0060ff63 JNE 0x60ff6d */
    c->eip = 0x60ff63u; recomp_jump(c, 0x60ff65u); return;
}
__attribute__((noinline)) void fn_0060ff65(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060ff65 MOV ECX,ESI */
    {   /* 0060ff67 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x60ff68u; recomp_jump(c, 0x60faf0u); return;  /* 0060ff68 JMP 0x60faf0 */
}
__attribute__((noinline)) void fn_0060ff6d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060ff6d MOV ECX,ESI */
    {   /* 0060ff6f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x60ff70u; recomp_jump(c, 0x60fbb0u); return;  /* 0060ff70 JMP 0x60fbb0 */
}
__attribute__((noinline)) void fn_0060ff80(X86 *RECOMP_CTX c) {
    {   /* 0060ff80 SUB ESP,0xc */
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
    {   /* 0060ff83 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060ff84 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060ff86 MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 0060ff89 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = 0x2u;  /* 0060ff8a MOV EDI,0x2 */
    {   /* 0060ff8f CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x60ff91u; recomp_jump(c, 0x6102c0u); return; }  /* 0060ff91 JNE 0x6102c0 */
    c->eip = 0x60ff91u; recomp_jump(c, 0x60ff97u); return;
}
__attribute__((noinline)) void fn_0060ff97(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0060ff97 MOV ECX,dword ptr [ESI + 0x44] */
    c->r[0] = (c->r[4] + 0xbu);  /* 0060ff9a LEA EAX,dword ptr [ESP + 0xb] */
    {   /* 0060ff9e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ff9f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0xd4u);  /* 0060ffa0 LEA ECX,dword ptr [ESI + 0xd4] */
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 0060ffa6 MOV byte ptr [ESP + 0x13],0x1 */
    {   /* 0060ffab CALL 0x602c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ffb0u);
        recomp_call(c, 0x602c50u);
    }
    c->eip = 0x60ffabu; recomp_jump(c, 0x60ffb0u); return;
}
__attribute__((noinline)) void fn_0060ffb0(X86 *RECOMP_CTX c) {
    {   /* 0060ffb0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ffb2u; recomp_jump(c, 0x610001u); return; }  /* 0060ffb2 JE 0x610001 */
    c->eip = 0x60ffb2u; recomp_jump(c, 0x60ffb4u); return;
}
__attribute__((noinline)) void fn_0060ffb4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060ffb4 MOV ECX,ESI */
    {   /* 0060ffb6 CALL 0x604070 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ffbbu);
        recomp_call(c, 0x604070u);
    }
    c->eip = 0x60ffb6u; recomp_jump(c, 0x60ffbbu); return;
}
__attribute__((noinline)) void fn_0060ffbb(X86 *RECOMP_CTX c) {
    {   /* 0060ffbb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060ffbd MOV ECX,ESI */
    {   /* 0060ffbf CALL 0x60a790 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ffc4u);
        recomp_call(c, 0x60a790u);
    }
    c->eip = 0x60ffbfu; recomp_jump(c, 0x60ffc4u); return;
}
__attribute__((noinline)) void fn_0060ffc4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060ffc4 MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 0060ffc7 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x60ffcau; recomp_jump(c, 0x6102c0u); return; }  /* 0060ffca JE 0x6102c0 */
    c->eip = 0x60ffcau; recomp_jump(c, 0x60ffd0u); return;
}
__attribute__((noinline)) void fn_0060ffd0(X86 *RECOMP_CTX c) {
    {   /* 0060ffd0 CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ffd3u; recomp_jump(c, 0x6102c0u); return; }  /* 0060ffd3 JE 0x6102c0 */
    c->eip = 0x60ffd3u; recomp_jump(c, 0x60ffd9u); return;
}
__attribute__((noinline)) void fn_0060ffd9(X86 *RECOMP_CTX c) {
    {   /* 0060ffd9 CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ffdcu; recomp_jump(c, 0x6102c0u); return; }  /* 0060ffdc JE 0x6102c0 */
    c->eip = 0x60ffdcu; recomp_jump(c, 0x60ffe2u); return;
}
__attribute__((noinline)) void fn_0060ffe2(X86 *RECOMP_CTX c) {
    {   /* 0060ffe2 CMP EAX,0x8 */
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
    if (c->eflags_zf) { c->eip = 0x60ffe5u; recomp_jump(c, 0x6102c0u); return; }  /* 0060ffe5 JE 0x6102c0 */
    c->eip = 0x60ffe5u; recomp_jump(c, 0x60ffebu); return;
}
__attribute__((noinline)) void fn_0060ffeb(X86 *RECOMP_CTX c) {
    {   /* 0060ffeb CMP EAX,0xc */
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
    if (c->eflags_zf) { c->eip = 0x60ffeeu; recomp_jump(c, 0x6102c0u); return; }  /* 0060ffee JE 0x6102c0 */
    c->eip = 0x60ffeeu; recomp_jump(c, 0x60fff4u); return;
}
__attribute__((noinline)) void fn_0060fff4(X86 *RECOMP_CTX c) {
    {   /* 0060fff4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[6] + 0x191u), (uint8_t)(0x1u));  /* 0060fff5 MOV byte ptr [ESI + 0x191],0x1 */
    {   /* 0060fffc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060fffd ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00610000 RET */
}
bool unit_0060d47e(X86* c, uint32_t va) {
    switch (va) {
    case 0x60d47e: fn_0060d47e(c); return true;
    case 0x60d487: fn_0060d487(c); return true;
    case 0x60d490: fn_0060d490(c); return true;
    case 0x60d499: fn_0060d499(c); return true;
    case 0x60d4a2: fn_0060d4a2(c); return true;
    case 0x60d4a7: fn_0060d4a7(c); return true;
    case 0x60d4b2: fn_0060d4b2(c); return true;
    case 0x60d4b9: fn_0060d4b9(c); return true;
    case 0x60d4c1: fn_0060d4c1(c); return true;
    case 0x60d4d3: fn_0060d4d3(c); return true;
    case 0x60d4dd: fn_0060d4dd(c); return true;
    case 0x60d4e4: fn_0060d4e4(c); return true;
    case 0x60d4e9: fn_0060d4e9(c); return true;
    case 0x60d501: fn_0060d501(c); return true;
    case 0x60d508: fn_0060d508(c); return true;
    case 0x60d51c: fn_0060d51c(c); return true;
    case 0x60d523: fn_0060d523(c); return true;
    case 0x60d529: fn_0060d529(c); return true;
    case 0x60d53d: fn_0060d53d(c); return true;
    case 0x60d544: fn_0060d544(c); return true;
    case 0x60d54a: fn_0060d54a(c); return true;
    case 0x60d55b: fn_0060d55b(c); return true;
    case 0x60d563: fn_0060d563(c); return true;
    case 0x60d56d: fn_0060d56d(c); return true;
    case 0x60d575: fn_0060d575(c); return true;
    case 0x60d579: fn_0060d579(c); return true;
    case 0x60d57d: fn_0060d57d(c); return true;
    case 0x60d596: fn_0060d596(c); return true;
    case 0x60d59f: fn_0060d59f(c); return true;
    case 0x60d5a6: fn_0060d5a6(c); return true;
    case 0x60d5ae: fn_0060d5ae(c); return true;
    case 0x60d5b5: fn_0060d5b5(c); return true;
    case 0x60d5bd: fn_0060d5bd(c); return true;
    case 0x60d5c6: fn_0060d5c6(c); return true;
    case 0x60d5cd: fn_0060d5cd(c); return true;
    case 0x60d5e0: fn_0060d5e0(c); return true;
    case 0x60d5ec: fn_0060d5ec(c); return true;
    case 0x60d5f5: fn_0060d5f5(c); return true;
    case 0x60d5fc: fn_0060d5fc(c); return true;
    case 0x60d605: fn_0060d605(c); return true;
    case 0x60d60c: fn_0060d60c(c); return true;
    case 0x60d61b: fn_0060d61b(c); return true;
    case 0x60d62b: fn_0060d62b(c); return true;
    case 0x60d632: fn_0060d632(c); return true;
    case 0x60d64b: fn_0060d64b(c); return true;
    case 0x60d659: fn_0060d659(c); return true;
    case 0x60d660: fn_0060d660(c); return true;
    case 0x60d670: fn_0060d670(c); return true;
    case 0x60d69b: fn_0060d69b(c); return true;
    case 0x60d6aa: fn_0060d6aa(c); return true;
    case 0x60d6bb: fn_0060d6bb(c); return true;
    case 0x60d6c1: fn_0060d6c1(c); return true;
    case 0x60d6ce: fn_0060d6ce(c); return true;
    case 0x60d6d9: fn_0060d6d9(c); return true;
    case 0x60d6e6: fn_0060d6e6(c); return true;
    case 0x60d71f: fn_0060d71f(c); return true;
    case 0x60d729: fn_0060d729(c); return true;
    case 0x60d734: fn_0060d734(c); return true;
    case 0x60d73b: fn_0060d73b(c); return true;
    case 0x60d746: fn_0060d746(c); return true;
    case 0x60d74d: fn_0060d74d(c); return true;
    case 0x60d756: fn_0060d756(c); return true;
    case 0x60d763: fn_0060d763(c); return true;
    case 0x60d769: fn_0060d769(c); return true;
    case 0x60d776: fn_0060d776(c); return true;
    case 0x60d77e: fn_0060d77e(c); return true;
    case 0x60d785: fn_0060d785(c); return true;
    case 0x60d789: fn_0060d789(c); return true;
    case 0x60d790: fn_0060d790(c); return true;
    case 0x60d797: fn_0060d797(c); return true;
    case 0x60d7a6: fn_0060d7a6(c); return true;
    case 0x60d7a8: fn_0060d7a8(c); return true;
    case 0x60d7ae: fn_0060d7ae(c); return true;
    case 0x60d7b0: fn_0060d7b0(c); return true;
    case 0x60d7b7: fn_0060d7b7(c); return true;
    case 0x60d7c0: fn_0060d7c0(c); return true;
    case 0x60d7c6: fn_0060d7c6(c); return true;
    case 0x60d7cb: fn_0060d7cb(c); return true;
    case 0x60d7cf: fn_0060d7cf(c); return true;
    case 0x60d7d6: fn_0060d7d6(c); return true;
    case 0x60d7eb: fn_0060d7eb(c); return true;
    case 0x60d7f4: fn_0060d7f4(c); return true;
    case 0x60d802: fn_0060d802(c); return true;
    case 0x60d810: fn_0060d810(c); return true;
    case 0x60d828: fn_0060d828(c); return true;
    case 0x60d82a: fn_0060d82a(c); return true;
    case 0x60d83e: fn_0060d83e(c); return true;
    case 0x60d849: fn_0060d849(c); return true;
    case 0x60d850: fn_0060d850(c); return true;
    case 0x60d856: fn_0060d856(c); return true;
    case 0x60d859: fn_0060d859(c); return true;
    case 0x60d85a: fn_0060d85a(c); return true;
    case 0x60d865: fn_0060d865(c); return true;
    case 0x60d86d: fn_0060d86d(c); return true;
    case 0x60d871: fn_0060d871(c); return true;
    case 0x60d888: fn_0060d888(c); return true;
    case 0x60d88f: fn_0060d88f(c); return true;
    case 0x60d89c: fn_0060d89c(c); return true;
    case 0x60d8a1: fn_0060d8a1(c); return true;
    case 0x60d8a7: fn_0060d8a7(c); return true;
    case 0x60d8ac: fn_0060d8ac(c); return true;
    case 0x60d8b6: fn_0060d8b6(c); return true;
    case 0x60d8bb: fn_0060d8bb(c); return true;
    case 0x60d8d6: fn_0060d8d6(c); return true;
    case 0x60d8de: fn_0060d8de(c); return true;
    case 0x60d8e3: fn_0060d8e3(c); return true;
    case 0x60d8e8: fn_0060d8e8(c); return true;
    case 0x60d8ed: fn_0060d8ed(c); return true;
    case 0x60d8f2: fn_0060d8f2(c); return true;
    case 0x60d8f9: fn_0060d8f9(c); return true;
    case 0x60d908: fn_0060d908(c); return true;
    case 0x60d90c: fn_0060d90c(c); return true;
    case 0x60d914: fn_0060d914(c); return true;
    case 0x60d91a: fn_0060d91a(c); return true;
    case 0x60d932: fn_0060d932(c); return true;
    case 0x60d950: fn_0060d950(c); return true;
    case 0x60d95b: fn_0060d95b(c); return true;
    case 0x60d963: fn_0060d963(c); return true;
    case 0x60d968: fn_0060d968(c); return true;
    case 0x60d972: fn_0060d972(c); return true;
    case 0x60d977: fn_0060d977(c); return true;
    case 0x60d981: fn_0060d981(c); return true;
    case 0x60d986: fn_0060d986(c); return true;
    case 0x60d9a5: fn_0060d9a5(c); return true;
    case 0x60d9ad: fn_0060d9ad(c); return true;
    case 0x60d9b2: fn_0060d9b2(c); return true;
    case 0x60d9b7: fn_0060d9b7(c); return true;
    case 0x60d9bc: fn_0060d9bc(c); return true;
    case 0x60d9c1: fn_0060d9c1(c); return true;
    case 0x60d9c8: fn_0060d9c8(c); return true;
    case 0x60d9e4: fn_0060d9e4(c); return true;
    case 0x60d9ee: fn_0060d9ee(c); return true;
    case 0x60d9fb: fn_0060d9fb(c); return true;
    case 0x60da05: fn_0060da05(c); return true;
    case 0x60da07: fn_0060da07(c); return true;
    case 0x60da0d: fn_0060da0d(c); return true;
    case 0x60da40: fn_0060da40(c); return true;
    case 0x60da4f: fn_0060da4f(c); return true;
    case 0x60da58: fn_0060da58(c); return true;
    case 0x60da6d: fn_0060da6d(c); return true;
    case 0x60da82: fn_0060da82(c); return true;
    case 0x60da87: fn_0060da87(c); return true;
    case 0x60da96: fn_0060da96(c); return true;
    case 0x60daa2: fn_0060daa2(c); return true;
    case 0x60daad: fn_0060daad(c); return true;
    case 0x60dac0: fn_0060dac0(c); return true;
    case 0x60dac7: fn_0060dac7(c); return true;
    case 0x60dace: fn_0060dace(c); return true;
    case 0x60dad7: fn_0060dad7(c); return true;
    case 0x60dade: fn_0060dade(c); return true;
    case 0x60dae8: fn_0060dae8(c); return true;
    case 0x60daf3: fn_0060daf3(c); return true;
    case 0x60daf9: fn_0060daf9(c); return true;
    case 0x60db1b: fn_0060db1b(c); return true;
    case 0x60db22: fn_0060db22(c); return true;
    case 0x60db37: fn_0060db37(c); return true;
    case 0x60db3c: fn_0060db3c(c); return true;
    case 0x60db62: fn_0060db62(c); return true;
    case 0x60db6f: fn_0060db6f(c); return true;
    case 0x60db70: fn_0060db70(c); return true;
    case 0x60db80: fn_0060db80(c); return true;
    case 0x60db8c: fn_0060db8c(c); return true;
    case 0x60db95: fn_0060db95(c); return true;
    case 0x60dbac: fn_0060dbac(c); return true;
    case 0x60dbb0: fn_0060dbb0(c); return true;
    case 0x60dbb2: fn_0060dbb2(c); return true;
    case 0x60dbbf: fn_0060dbbf(c); return true;
    case 0x60dbc6: fn_0060dbc6(c); return true;
    case 0x60dbd7: fn_0060dbd7(c); return true;
    case 0x60dbe0: fn_0060dbe0(c); return true;
    case 0x60dbeb: fn_0060dbeb(c); return true;
    case 0x60dc30: fn_0060dc30(c); return true;
    case 0x60dc37: fn_0060dc37(c); return true;
    case 0x60dc3d: fn_0060dc3d(c); return true;
    case 0x60dc49: fn_0060dc49(c); return true;
    case 0x60dc51: fn_0060dc51(c); return true;
    case 0x60dc5b: fn_0060dc5b(c); return true;
    case 0x60dc62: fn_0060dc62(c); return true;
    case 0x60dc76: fn_0060dc76(c); return true;
    case 0x60dc81: fn_0060dc81(c); return true;
    case 0x60dca7: fn_0060dca7(c); return true;
    case 0x60dcac: fn_0060dcac(c); return true;
    case 0x60dcb0: fn_0060dcb0(c); return true;
    case 0x60dcb4: fn_0060dcb4(c); return true;
    case 0x60dccc: fn_0060dccc(c); return true;
    case 0x60dcce: fn_0060dcce(c); return true;
    case 0x60dcd9: fn_0060dcd9(c); return true;
    case 0x60dcdd: fn_0060dcdd(c); return true;
    case 0x60dce6: fn_0060dce6(c); return true;
    case 0x60dcea: fn_0060dcea(c); return true;
    case 0x60dcf5: fn_0060dcf5(c); return true;
    case 0x60dcf9: fn_0060dcf9(c); return true;
    case 0x60dd03: fn_0060dd03(c); return true;
    case 0x60dd07: fn_0060dd07(c); return true;
    case 0x60dd13: fn_0060dd13(c); return true;
    case 0x60dd1a: fn_0060dd1a(c); return true;
    case 0x60dd24: fn_0060dd24(c); return true;
    case 0x60dd2b: fn_0060dd2b(c); return true;
    case 0x60dd37: fn_0060dd37(c); return true;
    case 0x60dd3e: fn_0060dd3e(c); return true;
    case 0x60dd40: fn_0060dd40(c); return true;
    case 0x60dd50: fn_0060dd50(c); return true;
    case 0x60dd61: fn_0060dd61(c); return true;
    case 0x60dd69: fn_0060dd69(c); return true;
    case 0x60dd70: fn_0060dd70(c); return true;
    case 0x60dd78: fn_0060dd78(c); return true;
    case 0x60dd81: fn_0060dd81(c); return true;
    case 0x60dd88: fn_0060dd88(c); return true;
    case 0x60dd9f: fn_0060dd9f(c); return true;
    case 0x60ddaa: fn_0060ddaa(c); return true;
    case 0x60ddaf: fn_0060ddaf(c); return true;
    case 0x60ddb7: fn_0060ddb7(c); return true;
    case 0x60ddbd: fn_0060ddbd(c); return true;
    case 0x60ddd1: fn_0060ddd1(c); return true;
    case 0x60ddd9: fn_0060ddd9(c); return true;
    case 0x60dde1: fn_0060dde1(c); return true;
    case 0x60dde6: fn_0060dde6(c); return true;
    case 0x60ddf0: fn_0060ddf0(c); return true;
    case 0x60ddfa: fn_0060ddfa(c); return true;
    case 0x60de04: fn_0060de04(c); return true;
    case 0x60de12: fn_0060de12(c); return true;
    case 0x60de16: fn_0060de16(c); return true;
    case 0x60de1b: fn_0060de1b(c); return true;
    case 0x60de20: fn_0060de20(c); return true;
    case 0x60de2a: fn_0060de2a(c); return true;
    case 0x60de38: fn_0060de38(c); return true;
    case 0x60de3e: fn_0060de3e(c); return true;
    case 0x60de4c: fn_0060de4c(c); return true;
    case 0x60de50: fn_0060de50(c); return true;
    case 0x60de55: fn_0060de55(c); return true;
    case 0x60de5a: fn_0060de5a(c); return true;
    case 0x60de61: fn_0060de61(c); return true;
    case 0x60de69: fn_0060de69(c); return true;
    case 0x60de70: fn_0060de70(c); return true;
    case 0x60de7c: fn_0060de7c(c); return true;
    case 0x60de80: fn_0060de80(c); return true;
    case 0x60de8e: fn_0060de8e(c); return true;
    case 0x60de95: fn_0060de95(c); return true;
    case 0x60deb7: fn_0060deb7(c); return true;
    case 0x60debf: fn_0060debf(c); return true;
    case 0x60ded0: fn_0060ded0(c); return true;
    case 0x60dedb: fn_0060dedb(c); return true;
    case 0x60dee9: fn_0060dee9(c); return true;
    case 0x60def3: fn_0060def3(c); return true;
    case 0x60def7: fn_0060def7(c); return true;
    case 0x60def9: fn_0060def9(c); return true;
    case 0x60df01: fn_0060df01(c); return true;
    case 0x60df06: fn_0060df06(c); return true;
    case 0x60df0a: fn_0060df0a(c); return true;
    case 0x60df0f: fn_0060df0f(c); return true;
    case 0x60df33: fn_0060df33(c); return true;
    case 0x60df39: fn_0060df39(c); return true;
    case 0x60df4b: fn_0060df4b(c); return true;
    case 0x60df56: fn_0060df56(c); return true;
    case 0x60df5e: fn_0060df5e(c); return true;
    case 0x60df75: fn_0060df75(c); return true;
    case 0x60df7a: fn_0060df7a(c); return true;
    case 0x60df7f: fn_0060df7f(c); return true;
    case 0x60df84: fn_0060df84(c); return true;
    case 0x60df8e: fn_0060df8e(c); return true;
    case 0x60df9d: fn_0060df9d(c); return true;
    case 0x60dfad: fn_0060dfad(c); return true;
    case 0x60dfb6: fn_0060dfb6(c); return true;
    case 0x60dfbb: fn_0060dfbb(c); return true;
    case 0x60dfc5: fn_0060dfc5(c); return true;
    case 0x60dfcf: fn_0060dfcf(c); return true;
    case 0x60dfde: fn_0060dfde(c); return true;
    case 0x60dfee: fn_0060dfee(c); return true;
    case 0x60dff7: fn_0060dff7(c); return true;
    case 0x60dff9: fn_0060dff9(c); return true;
    case 0x60e003: fn_0060e003(c); return true;
    case 0x60e00d: fn_0060e00d(c); return true;
    case 0x60e01a: fn_0060e01a(c); return true;
    case 0x60e028: fn_0060e028(c); return true;
    case 0x60e02a: fn_0060e02a(c); return true;
    case 0x60e034: fn_0060e034(c); return true;
    case 0x60e03e: fn_0060e03e(c); return true;
    case 0x60e04b: fn_0060e04b(c); return true;
    case 0x60e059: fn_0060e059(c); return true;
    case 0x60e062: fn_0060e062(c); return true;
    case 0x60e066: fn_0060e066(c); return true;
    case 0x60e07a: fn_0060e07a(c); return true;
    case 0x60e080: fn_0060e080(c); return true;
    case 0x60e08c: fn_0060e08c(c); return true;
    case 0x60e095: fn_0060e095(c); return true;
    case 0x60e0a4: fn_0060e0a4(c); return true;
    case 0x60e0ac: fn_0060e0ac(c); return true;
    case 0x60e0bd: fn_0060e0bd(c); return true;
    case 0x60e0c4: fn_0060e0c4(c); return true;
    case 0x60e0df: fn_0060e0df(c); return true;
    case 0x60e0ec: fn_0060e0ec(c); return true;
    case 0x60e0f3: fn_0060e0f3(c); return true;
    case 0x60e0f5: fn_0060e0f5(c); return true;
    case 0x60e0fa: fn_0060e0fa(c); return true;
    case 0x60e10b: fn_0060e10b(c); return true;
    case 0x60e131: fn_0060e131(c); return true;
    case 0x60e138: fn_0060e138(c); return true;
    case 0x60e145: fn_0060e145(c); return true;
    case 0x60e14a: fn_0060e14a(c); return true;
    case 0x60e151: fn_0060e151(c); return true;
    case 0x60e156: fn_0060e156(c); return true;
    case 0x60e15d: fn_0060e15d(c); return true;
    case 0x60e167: fn_0060e167(c); return true;
    case 0x60e16c: fn_0060e16c(c); return true;
    case 0x60e175: fn_0060e175(c); return true;
    case 0x60e180: fn_0060e180(c); return true;
    case 0x60e18a: fn_0060e18a(c); return true;
    case 0x60e190: fn_0060e190(c); return true;
    case 0x60e198: fn_0060e198(c); return true;
    case 0x60e1a2: fn_0060e1a2(c); return true;
    case 0x60e1ae: fn_0060e1ae(c); return true;
    case 0x60e1bc: fn_0060e1bc(c); return true;
    case 0x60e1c5: fn_0060e1c5(c); return true;
    case 0x60e1e8: fn_0060e1e8(c); return true;
    case 0x60e1f1: fn_0060e1f1(c); return true;
    case 0x60e1f3: fn_0060e1f3(c); return true;
    case 0x60e200: fn_0060e200(c); return true;
    case 0x60e20f: fn_0060e20f(c); return true;
    case 0x60e218: fn_0060e218(c); return true;
    case 0x60e223: fn_0060e223(c); return true;
    case 0x60e22b: fn_0060e22b(c); return true;
    case 0x60e234: fn_0060e234(c); return true;
    case 0x60e24a: fn_0060e24a(c); return true;
    case 0x60e252: fn_0060e252(c); return true;
    case 0x60e256: fn_0060e256(c); return true;
    case 0x60e26a: fn_0060e26a(c); return true;
    case 0x60e277: fn_0060e277(c); return true;
    case 0x60e281: fn_0060e281(c); return true;
    case 0x60e292: fn_0060e292(c); return true;
    case 0x60e2a9: fn_0060e2a9(c); return true;
    case 0x60e2c6: fn_0060e2c6(c); return true;
    case 0x60e2ea: fn_0060e2ea(c); return true;
    case 0x60e2f0: fn_0060e2f0(c); return true;
    case 0x60e2f9: fn_0060e2f9(c); return true;
    case 0x60e316: fn_0060e316(c); return true;
    case 0x60e31d: fn_0060e31d(c); return true;
    case 0x60e331: fn_0060e331(c); return true;
    case 0x60e335: fn_0060e335(c); return true;
    case 0x60e33f: fn_0060e33f(c); return true;
    case 0x60e345: fn_0060e345(c); return true;
    case 0x60e351: fn_0060e351(c); return true;
    case 0x60e354: fn_0060e354(c); return true;
    case 0x60e35e: fn_0060e35e(c); return true;
    case 0x60e362: fn_0060e362(c); return true;
    case 0x60e36b: fn_0060e36b(c); return true;
    case 0x60e375: fn_0060e375(c); return true;
    case 0x60e376: fn_0060e376(c); return true;
    case 0x60e380: fn_0060e380(c); return true;
    case 0x60e38c: fn_0060e38c(c); return true;
    case 0x60e394: fn_0060e394(c); return true;
    case 0x60e398: fn_0060e398(c); return true;
    case 0x60e39c: fn_0060e39c(c); return true;
    case 0x60e3a8: fn_0060e3a8(c); return true;
    case 0x60e3b1: fn_0060e3b1(c); return true;
    case 0x60e3bd: fn_0060e3bd(c); return true;
    case 0x60e3c6: fn_0060e3c6(c); return true;
    case 0x60e3cf: fn_0060e3cf(c); return true;
    case 0x60e3d2: fn_0060e3d2(c); return true;
    case 0x60e3d8: fn_0060e3d8(c); return true;
    case 0x60e3e9: fn_0060e3e9(c); return true;
    case 0x60e3f9: fn_0060e3f9(c); return true;
    case 0x60e3fd: fn_0060e3fd(c); return true;
    case 0x60e412: fn_0060e412(c); return true;
    case 0x60e41b: fn_0060e41b(c); return true;
    case 0x60e431: fn_0060e431(c); return true;
    case 0x60e437: fn_0060e437(c); return true;
    case 0x60e43f: fn_0060e43f(c); return true;
    case 0x60e447: fn_0060e447(c); return true;
    case 0x60e456: fn_0060e456(c); return true;
    case 0x60e473: fn_0060e473(c); return true;
    case 0x60e474: fn_0060e474(c); return true;
    case 0x60e480: fn_0060e480(c); return true;
    case 0x60e491: fn_0060e491(c); return true;
    case 0x60e4a0: fn_0060e4a0(c); return true;
    case 0x60e4ad: fn_0060e4ad(c); return true;
    case 0x60e4bf: fn_0060e4bf(c); return true;
    case 0x60e4cd: fn_0060e4cd(c); return true;
    case 0x60e4d1: fn_0060e4d1(c); return true;
    case 0x60e4da: fn_0060e4da(c); return true;
    case 0x60e4e7: fn_0060e4e7(c); return true;
    case 0x60e4eb: fn_0060e4eb(c); return true;
    case 0x60e4f1: fn_0060e4f1(c); return true;
    case 0x60e4fb: fn_0060e4fb(c); return true;
    case 0x60e502: fn_0060e502(c); return true;
    case 0x60e506: fn_0060e506(c); return true;
    case 0x60e510: fn_0060e510(c); return true;
    case 0x60e517: fn_0060e517(c); return true;
    case 0x60e524: fn_0060e524(c); return true;
    case 0x60e52e: fn_0060e52e(c); return true;
    case 0x60e532: fn_0060e532(c); return true;
    case 0x60e53e: fn_0060e53e(c); return true;
    case 0x60e54a: fn_0060e54a(c); return true;
    case 0x60e554: fn_0060e554(c); return true;
    case 0x60e561: fn_0060e561(c); return true;
    case 0x60e563: fn_0060e563(c); return true;
    case 0x60e570: fn_0060e570(c); return true;
    case 0x60e580: fn_0060e580(c); return true;
    case 0x60e58a: fn_0060e58a(c); return true;
    case 0x60e58f: fn_0060e58f(c); return true;
    case 0x60e597: fn_0060e597(c); return true;
    case 0x60e59f: fn_0060e59f(c); return true;
    case 0x60e5a9: fn_0060e5a9(c); return true;
    case 0x60e5b6: fn_0060e5b6(c); return true;
    case 0x60e5bf: fn_0060e5bf(c); return true;
    case 0x60e5c8: fn_0060e5c8(c); return true;
    case 0x60e5d6: fn_0060e5d6(c); return true;
    case 0x60e5e2: fn_0060e5e2(c); return true;
    case 0x60e5ea: fn_0060e5ea(c); return true;
    case 0x60e5f2: fn_0060e5f2(c); return true;
    case 0x60e5fa: fn_0060e5fa(c); return true;
    case 0x60e604: fn_0060e604(c); return true;
    case 0x60e60c: fn_0060e60c(c); return true;
    case 0x60e616: fn_0060e616(c); return true;
    case 0x60e627: fn_0060e627(c); return true;
    case 0x60e62f: fn_0060e62f(c); return true;
    case 0x60e63b: fn_0060e63b(c); return true;
    case 0x60e644: fn_0060e644(c); return true;
    case 0x60e651: fn_0060e651(c); return true;
    case 0x60e65c: fn_0060e65c(c); return true;
    case 0x60e65f: fn_0060e65f(c); return true;
    case 0x60e669: fn_0060e669(c); return true;
    case 0x60e670: fn_0060e670(c); return true;
    case 0x60e680: fn_0060e680(c); return true;
    case 0x60e68e: fn_0060e68e(c); return true;
    case 0x60e696: fn_0060e696(c); return true;
    case 0x60e6a0: fn_0060e6a0(c); return true;
    case 0x60e6b1: fn_0060e6b1(c); return true;
    case 0x60e6bd: fn_0060e6bd(c); return true;
    case 0x60e6c6: fn_0060e6c6(c); return true;
    case 0x60e6d3: fn_0060e6d3(c); return true;
    case 0x60e6da: fn_0060e6da(c); return true;
    case 0x60e6e0: fn_0060e6e0(c); return true;
    case 0x60e6f3: fn_0060e6f3(c); return true;
    case 0x60e70d: fn_0060e70d(c); return true;
    case 0x60e715: fn_0060e715(c); return true;
    case 0x60e726: fn_0060e726(c); return true;
    case 0x60e72e: fn_0060e72e(c); return true;
    case 0x60e736: fn_0060e736(c); return true;
    case 0x60e73e: fn_0060e73e(c); return true;
    case 0x60e745: fn_0060e745(c); return true;
    case 0x60e750: fn_0060e750(c); return true;
    case 0x60e759: fn_0060e759(c); return true;
    case 0x60e769: fn_0060e769(c); return true;
    case 0x60e778: fn_0060e778(c); return true;
    case 0x60e7c9: fn_0060e7c9(c); return true;
    case 0x60e7db: fn_0060e7db(c); return true;
    case 0x60e7de: fn_0060e7de(c); return true;
    case 0x60e7e2: fn_0060e7e2(c); return true;
    case 0x60e7ee: fn_0060e7ee(c); return true;
    case 0x60e7f2: fn_0060e7f2(c); return true;
    case 0x60e7fe: fn_0060e7fe(c); return true;
    case 0x60e808: fn_0060e808(c); return true;
    case 0x60e814: fn_0060e814(c); return true;
    case 0x60e820: fn_0060e820(c); return true;
    case 0x60e82f: fn_0060e82f(c); return true;
    case 0x60e836: fn_0060e836(c); return true;
    case 0x60e83a: fn_0060e83a(c); return true;
    case 0x60e848: fn_0060e848(c); return true;
    case 0x60e84c: fn_0060e84c(c); return true;
    case 0x60e861: fn_0060e861(c); return true;
    case 0x60e865: fn_0060e865(c); return true;
    case 0x60e86d: fn_0060e86d(c); return true;
    case 0x60e875: fn_0060e875(c); return true;
    case 0x60e880: fn_0060e880(c); return true;
    case 0x60e88d: fn_0060e88d(c); return true;
    case 0x60e890: fn_0060e890(c); return true;
    case 0x60e895: fn_0060e895(c); return true;
    case 0x60e896: fn_0060e896(c); return true;
    case 0x60e89d: fn_0060e89d(c); return true;
    case 0x60e8a2: fn_0060e8a2(c); return true;
    case 0x60e8aa: fn_0060e8aa(c); return true;
    case 0x60e8b3: fn_0060e8b3(c); return true;
    case 0x60e8b9: fn_0060e8b9(c); return true;
    case 0x60e8c3: fn_0060e8c3(c); return true;
    case 0x60e8c5: fn_0060e8c5(c); return true;
    case 0x60e8d5: fn_0060e8d5(c); return true;
    case 0x60e8d6: fn_0060e8d6(c); return true;
    case 0x60e8dc: fn_0060e8dc(c); return true;
    case 0x60e8ea: fn_0060e8ea(c); return true;
    case 0x60e8ee: fn_0060e8ee(c); return true;
    case 0x60e8fe: fn_0060e8fe(c); return true;
    case 0x60e90a: fn_0060e90a(c); return true;
    case 0x60e913: fn_0060e913(c); return true;
    case 0x60e920: fn_0060e920(c); return true;
    case 0x60e92b: fn_0060e92b(c); return true;
    case 0x60e92e: fn_0060e92e(c); return true;
    case 0x60e938: fn_0060e938(c); return true;
    case 0x60e944: fn_0060e944(c); return true;
    case 0x60e950: fn_0060e950(c); return true;
    case 0x60e963: fn_0060e963(c); return true;
    case 0x60e96c: fn_0060e96c(c); return true;
    case 0x60e974: fn_0060e974(c); return true;
    case 0x60e97b: fn_0060e97b(c); return true;
    case 0x60e982: fn_0060e982(c); return true;
    case 0x60e987: fn_0060e987(c); return true;
    case 0x60e98c: fn_0060e98c(c); return true;
    case 0x60e999: fn_0060e999(c); return true;
    case 0x60e99e: fn_0060e99e(c); return true;
    case 0x60e9a3: fn_0060e9a3(c); return true;
    case 0x60e9b3: fn_0060e9b3(c); return true;
    case 0x60e9b7: fn_0060e9b7(c); return true;
    case 0x60e9c1: fn_0060e9c1(c); return true;
    case 0x60e9c7: fn_0060e9c7(c); return true;
    case 0x60e9d3: fn_0060e9d3(c); return true;
    case 0x60e9d5: fn_0060e9d5(c); return true;
    case 0x60e9dc: fn_0060e9dc(c); return true;
    case 0x60e9e0: fn_0060e9e0(c); return true;
    case 0x60e9e6: fn_0060e9e6(c); return true;
    case 0x60e9f0: fn_0060e9f0(c); return true;
    case 0x60e9f2: fn_0060e9f2(c); return true;
    case 0x60e9f7: fn_0060e9f7(c); return true;
    case 0x60ea00: fn_0060ea00(c); return true;
    case 0x60ea09: fn_0060ea09(c); return true;
    case 0x60ea0b: fn_0060ea0b(c); return true;
    case 0x60ea12: fn_0060ea12(c); return true;
    case 0x60ea17: fn_0060ea17(c); return true;
    case 0x60ea21: fn_0060ea21(c); return true;
    case 0x60ea24: fn_0060ea24(c); return true;
    case 0x60ea2c: fn_0060ea2c(c); return true;
    case 0x60ea30: fn_0060ea30(c); return true;
    case 0x60ea3a: fn_0060ea3a(c); return true;
    case 0x60ea46: fn_0060ea46(c); return true;
    case 0x60ea50: fn_0060ea50(c); return true;
    case 0x60ea59: fn_0060ea59(c); return true;
    case 0x60ea5f: fn_0060ea5f(c); return true;
    case 0x60ea6a: fn_0060ea6a(c); return true;
    case 0x60ea73: fn_0060ea73(c); return true;
    case 0x60ea77: fn_0060ea77(c); return true;
    case 0x60ea85: fn_0060ea85(c); return true;
    case 0x60ea8e: fn_0060ea8e(c); return true;
    case 0x60ea9b: fn_0060ea9b(c); return true;
    case 0x60eaa3: fn_0060eaa3(c); return true;
    case 0x60eabb: fn_0060eabb(c); return true;
    case 0x60eac6: fn_0060eac6(c); return true;
    case 0x60eacd: fn_0060eacd(c); return true;
    case 0x60ead1: fn_0060ead1(c); return true;
    case 0x60eadb: fn_0060eadb(c); return true;
    case 0x60eae2: fn_0060eae2(c); return true;
    case 0x60eae7: fn_0060eae7(c); return true;
    case 0x60eaec: fn_0060eaec(c); return true;
    case 0x60eaf3: fn_0060eaf3(c); return true;
    case 0x60eafd: fn_0060eafd(c); return true;
    case 0x60eb05: fn_0060eb05(c); return true;
    case 0x60eb0a: fn_0060eb0a(c); return true;
    case 0x60eb14: fn_0060eb14(c); return true;
    case 0x60eb20: fn_0060eb20(c); return true;
    case 0x60eb2a: fn_0060eb2a(c); return true;
    case 0x60eb31: fn_0060eb31(c); return true;
    case 0x60eb39: fn_0060eb39(c); return true;
    case 0x60eb44: fn_0060eb44(c); return true;
    case 0x60eb47: fn_0060eb47(c); return true;
    case 0x60eb52: fn_0060eb52(c); return true;
    case 0x60eb60: fn_0060eb60(c); return true;
    case 0x60eb8f: fn_0060eb8f(c); return true;
    case 0x60eb94: fn_0060eb94(c); return true;
    case 0x60eb9a: fn_0060eb9a(c); return true;
    case 0x60eb9f: fn_0060eb9f(c); return true;
    case 0x60eba9: fn_0060eba9(c); return true;
    case 0x60ebae: fn_0060ebae(c); return true;
    case 0x60ebc9: fn_0060ebc9(c); return true;
    case 0x60ebd1: fn_0060ebd1(c); return true;
    case 0x60ebd6: fn_0060ebd6(c); return true;
    case 0x60ebdb: fn_0060ebdb(c); return true;
    case 0x60ebe0: fn_0060ebe0(c); return true;
    case 0x60ebe8: fn_0060ebe8(c); return true;
    case 0x60ebf3: fn_0060ebf3(c); return true;
    case 0x60ebf6: fn_0060ebf6(c); return true;
    case 0x60ec00: fn_0060ec00(c); return true;
    case 0x60ec06: fn_0060ec06(c); return true;
    case 0x60ec1c: fn_0060ec1c(c); return true;
    case 0x60ec23: fn_0060ec23(c); return true;
    case 0x60ec30: fn_0060ec30(c); return true;
    case 0x60ec48: fn_0060ec48(c); return true;
    case 0x60ec5a: fn_0060ec5a(c); return true;
    case 0x60ec70: fn_0060ec70(c); return true;
    case 0x60ec7b: fn_0060ec7b(c); return true;
    case 0x60ec83: fn_0060ec83(c); return true;
    case 0x60ec88: fn_0060ec88(c); return true;
    case 0x60ec90: fn_0060ec90(c); return true;
    case 0x60ec9b: fn_0060ec9b(c); return true;
    case 0x60eca7: fn_0060eca7(c); return true;
    case 0x60ecaf: fn_0060ecaf(c); return true;
    case 0x60ecb8: fn_0060ecb8(c); return true;
    case 0x60ecd1: fn_0060ecd1(c); return true;
    case 0x60ecdf: fn_0060ecdf(c); return true;
    case 0x60ecf5: fn_0060ecf5(c); return true;
    case 0x60ed06: fn_0060ed06(c); return true;
    case 0x60ed1d: fn_0060ed1d(c); return true;
    case 0x60ed2e: fn_0060ed2e(c); return true;
    case 0x60ed43: fn_0060ed43(c); return true;
    case 0x60ed4e: fn_0060ed4e(c); return true;
    case 0x60ed5f: fn_0060ed5f(c); return true;
    case 0x60ed65: fn_0060ed65(c); return true;
    case 0x60ed70: fn_0060ed70(c); return true;
    case 0x60ed81: fn_0060ed81(c); return true;
    case 0x60ed87: fn_0060ed87(c); return true;
    case 0x60ed9d: fn_0060ed9d(c); return true;
    case 0x60eda7: fn_0060eda7(c); return true;
    case 0x60edb4: fn_0060edb4(c); return true;
    case 0x60edc9: fn_0060edc9(c); return true;
    case 0x60edd5: fn_0060edd5(c); return true;
    case 0x60edd9: fn_0060edd9(c); return true;
    case 0x60ede3: fn_0060ede3(c); return true;
    case 0x60ede7: fn_0060ede7(c); return true;
    case 0x60edf1: fn_0060edf1(c); return true;
    case 0x60edf8: fn_0060edf8(c); return true;
    case 0x60ee01: fn_0060ee01(c); return true;
    case 0x60ee10: fn_0060ee10(c); return true;
    case 0x60ee1f: fn_0060ee1f(c); return true;
    case 0x60ee23: fn_0060ee23(c); return true;
    case 0x60ee2a: fn_0060ee2a(c); return true;
    case 0x60ee34: fn_0060ee34(c); return true;
    case 0x60ee3b: fn_0060ee3b(c); return true;
    case 0x60ee43: fn_0060ee43(c); return true;
    case 0x60ee4e: fn_0060ee4e(c); return true;
    case 0x60ee5a: fn_0060ee5a(c); return true;
    case 0x60ee60: fn_0060ee60(c); return true;
    case 0x60ee69: fn_0060ee69(c); return true;
    case 0x60ee70: fn_0060ee70(c); return true;
    case 0x60ee75: fn_0060ee75(c); return true;
    case 0x60ee7b: fn_0060ee7b(c); return true;
    case 0x60ee7f: fn_0060ee7f(c); return true;
    case 0x60ee86: fn_0060ee86(c); return true;
    case 0x60ee96: fn_0060ee96(c); return true;
    case 0x60ee9b: fn_0060ee9b(c); return true;
    case 0x60eea1: fn_0060eea1(c); return true;
    case 0x60eea8: fn_0060eea8(c); return true;
    case 0x60eeac: fn_0060eeac(c); return true;
    case 0x60eeb3: fn_0060eeb3(c); return true;
    case 0x60eeb7: fn_0060eeb7(c); return true;
    case 0x60eebe: fn_0060eebe(c); return true;
    case 0x60eec5: fn_0060eec5(c); return true;
    case 0x60eec9: fn_0060eec9(c); return true;
    case 0x60eed1: fn_0060eed1(c); return true;
    case 0x60eed5: fn_0060eed5(c); return true;
    case 0x60eedd: fn_0060eedd(c); return true;
    case 0x60eee1: fn_0060eee1(c); return true;
    case 0x60eeec: fn_0060eeec(c); return true;
    case 0x60eefd: fn_0060eefd(c); return true;
    case 0x60eeff: fn_0060eeff(c); return true;
    case 0x60ef0a: fn_0060ef0a(c); return true;
    case 0x60ef0e: fn_0060ef0e(c); return true;
    case 0x60ef12: fn_0060ef12(c); return true;
    case 0x60ef19: fn_0060ef19(c); return true;
    case 0x60ef20: fn_0060ef20(c); return true;
    case 0x60ef22: fn_0060ef22(c); return true;
    case 0x60ef2a: fn_0060ef2a(c); return true;
    case 0x60ef2b: fn_0060ef2b(c); return true;
    case 0x60ef32: fn_0060ef32(c); return true;
    case 0x60ef40: fn_0060ef40(c); return true;
    case 0x60ef49: fn_0060ef49(c); return true;
    case 0x60ef51: fn_0060ef51(c); return true;
    case 0x60ef58: fn_0060ef58(c); return true;
    case 0x60ef5c: fn_0060ef5c(c); return true;
    case 0x60ef63: fn_0060ef63(c); return true;
    case 0x60ef6a: fn_0060ef6a(c); return true;
    case 0x60ef6e: fn_0060ef6e(c); return true;
    case 0x60ef76: fn_0060ef76(c); return true;
    case 0x60ef7a: fn_0060ef7a(c); return true;
    case 0x60ef82: fn_0060ef82(c); return true;
    case 0x60ef86: fn_0060ef86(c); return true;
    case 0x60ef9a: fn_0060ef9a(c); return true;
    case 0x60ef9f: fn_0060ef9f(c); return true;
    case 0x60efb9: fn_0060efb9(c); return true;
    case 0x60efbe: fn_0060efbe(c); return true;
    case 0x60efcd: fn_0060efcd(c); return true;
    case 0x60efe0: fn_0060efe0(c); return true;
    case 0x60eff0: fn_0060eff0(c); return true;
    case 0x60eff5: fn_0060eff5(c); return true;
    case 0x60effd: fn_0060effd(c); return true;
    case 0x60f00d: fn_0060f00d(c); return true;
    case 0x60f019: fn_0060f019(c); return true;
    case 0x60f026: fn_0060f026(c); return true;
    case 0x60f034: fn_0060f034(c); return true;
    case 0x60f03a: fn_0060f03a(c); return true;
    case 0x60f041: fn_0060f041(c); return true;
    case 0x60f052: fn_0060f052(c); return true;
    case 0x60f059: fn_0060f059(c); return true;
    case 0x60f05f: fn_0060f05f(c); return true;
    case 0x60f073: fn_0060f073(c); return true;
    case 0x60f07a: fn_0060f07a(c); return true;
    case 0x60f08a: fn_0060f08a(c); return true;
    case 0x60f09a: fn_0060f09a(c); return true;
    case 0x60f09f: fn_0060f09f(c); return true;
    case 0x60f0a7: fn_0060f0a7(c); return true;
    case 0x60f0b1: fn_0060f0b1(c); return true;
    case 0x60f0b6: fn_0060f0b6(c); return true;
    case 0x60f0bd: fn_0060f0bd(c); return true;
    case 0x60f0c4: fn_0060f0c4(c); return true;
    case 0x60f0cf: fn_0060f0cf(c); return true;
    case 0x60f0d6: fn_0060f0d6(c); return true;
    case 0x60f0e7: fn_0060f0e7(c); return true;
    case 0x60f0ee: fn_0060f0ee(c); return true;
    case 0x60f0f3: fn_0060f0f3(c); return true;
    case 0x60f0fa: fn_0060f0fa(c); return true;
    case 0x60f101: fn_0060f101(c); return true;
    case 0x60f10b: fn_0060f10b(c); return true;
    case 0x60f110: fn_0060f110(c); return true;
    case 0x60f117: fn_0060f117(c); return true;
    case 0x60f123: fn_0060f123(c); return true;
    case 0x60f12e: fn_0060f12e(c); return true;
    case 0x60f135: fn_0060f135(c); return true;
    case 0x60f140: fn_0060f140(c); return true;
    case 0x60f153: fn_0060f153(c); return true;
    case 0x60f15b: fn_0060f15b(c); return true;
    case 0x60f16c: fn_0060f16c(c); return true;
    case 0x60f17e: fn_0060f17e(c); return true;
    case 0x60f185: fn_0060f185(c); return true;
    case 0x60f189: fn_0060f189(c); return true;
    case 0x60f18d: fn_0060f18d(c); return true;
    case 0x60f18f: fn_0060f18f(c); return true;
    case 0x60f197: fn_0060f197(c); return true;
    case 0x60f19e: fn_0060f19e(c); return true;
    case 0x60f1a2: fn_0060f1a2(c); return true;
    case 0x60f1a9: fn_0060f1a9(c); return true;
    case 0x60f1ad: fn_0060f1ad(c); return true;
    case 0x60f1b4: fn_0060f1b4(c); return true;
    case 0x60f1c9: fn_0060f1c9(c); return true;
    case 0x60f1e6: fn_0060f1e6(c); return true;
    case 0x60f1ee: fn_0060f1ee(c); return true;
    case 0x60f1f6: fn_0060f1f6(c); return true;
    case 0x60f1fc: fn_0060f1fc(c); return true;
    case 0x60f207: fn_0060f207(c); return true;
    case 0x60f21a: fn_0060f21a(c); return true;
    case 0x60f230: fn_0060f230(c); return true;
    case 0x60f23c: fn_0060f23c(c); return true;
    case 0x60f240: fn_0060f240(c); return true;
    case 0x60f247: fn_0060f247(c); return true;
    case 0x60f256: fn_0060f256(c); return true;
    case 0x60f26f: fn_0060f26f(c); return true;
    case 0x60f27f: fn_0060f27f(c); return true;
    case 0x60f288: fn_0060f288(c); return true;
    case 0x60f290: fn_0060f290(c); return true;
    case 0x60f296: fn_0060f296(c); return true;
    case 0x60f29d: fn_0060f29d(c); return true;
    case 0x60f2a5: fn_0060f2a5(c); return true;
    case 0x60f2ac: fn_0060f2ac(c); return true;
    case 0x60f2b4: fn_0060f2b4(c); return true;
    case 0x60f2c9: fn_0060f2c9(c); return true;
    case 0x60f2da: fn_0060f2da(c); return true;
    case 0x60f2e8: fn_0060f2e8(c); return true;
    case 0x60f302: fn_0060f302(c); return true;
    case 0x60f30f: fn_0060f30f(c); return true;
    case 0x60f317: fn_0060f317(c); return true;
    case 0x60f31d: fn_0060f31d(c); return true;
    case 0x60f32c: fn_0060f32c(c); return true;
    case 0x60f334: fn_0060f334(c); return true;
    case 0x60f33b: fn_0060f33b(c); return true;
    case 0x60f345: fn_0060f345(c); return true;
    case 0x60f349: fn_0060f349(c); return true;
    case 0x60f350: fn_0060f350(c); return true;
    case 0x60f35a: fn_0060f35a(c); return true;
    case 0x60f35e: fn_0060f35e(c); return true;
    case 0x60f365: fn_0060f365(c); return true;
    case 0x60f36c: fn_0060f36c(c); return true;
    case 0x60f371: fn_0060f371(c); return true;
    case 0x60f378: fn_0060f378(c); return true;
    case 0x60f37f: fn_0060f37f(c); return true;
    case 0x60f383: fn_0060f383(c); return true;
    case 0x60f38a: fn_0060f38a(c); return true;
    case 0x60f391: fn_0060f391(c); return true;
    case 0x60f396: fn_0060f396(c); return true;
    case 0x60f39d: fn_0060f39d(c); return true;
    case 0x60f3a4: fn_0060f3a4(c); return true;
    case 0x60f3a8: fn_0060f3a8(c); return true;
    case 0x60f3b0: fn_0060f3b0(c); return true;
    case 0x60f3b8: fn_0060f3b8(c); return true;
    case 0x60f3c7: fn_0060f3c7(c); return true;
    case 0x60f3d5: fn_0060f3d5(c); return true;
    case 0x60f3d9: fn_0060f3d9(c); return true;
    case 0x60f3e7: fn_0060f3e7(c); return true;
    case 0x60f401: fn_0060f401(c); return true;
    case 0x60f409: fn_0060f409(c); return true;
    case 0x60f40d: fn_0060f40d(c); return true;
    case 0x60f411: fn_0060f411(c); return true;
    case 0x60f415: fn_0060f415(c); return true;
    case 0x60f41d: fn_0060f41d(c); return true;
    case 0x60f423: fn_0060f423(c); return true;
    case 0x60f42b: fn_0060f42b(c); return true;
    case 0x60f433: fn_0060f433(c); return true;
    case 0x60f43e: fn_0060f43e(c); return true;
    case 0x60f442: fn_0060f442(c); return true;
    case 0x60f44f: fn_0060f44f(c); return true;
    case 0x60f456: fn_0060f456(c); return true;
    case 0x60f45a: fn_0060f45a(c); return true;
    case 0x60f462: fn_0060f462(c); return true;
    case 0x60f466: fn_0060f466(c); return true;
    case 0x60f46d: fn_0060f46d(c); return true;
    case 0x60f478: fn_0060f478(c); return true;
    case 0x60f47c: fn_0060f47c(c); return true;
    case 0x60f483: fn_0060f483(c); return true;
    case 0x60f48e: fn_0060f48e(c); return true;
    case 0x60f492: fn_0060f492(c); return true;
    case 0x60f49a: fn_0060f49a(c); return true;
    case 0x60f49e: fn_0060f49e(c); return true;
    case 0x60f4af: fn_0060f4af(c); return true;
    case 0x60f4b8: fn_0060f4b8(c); return true;
    case 0x60f4c5: fn_0060f4c5(c); return true;
    case 0x60f4cd: fn_0060f4cd(c); return true;
    case 0x60f4f0: fn_0060f4f0(c); return true;
    case 0x60f4f8: fn_0060f4f8(c); return true;
    case 0x60f504: fn_0060f504(c); return true;
    case 0x60f50c: fn_0060f50c(c); return true;
    case 0x60f510: fn_0060f510(c); return true;
    case 0x60f518: fn_0060f518(c); return true;
    case 0x60f520: fn_0060f520(c); return true;
    case 0x60f52c: fn_0060f52c(c); return true;
    case 0x60f534: fn_0060f534(c); return true;
    case 0x60f541: fn_0060f541(c); return true;
    case 0x60f547: fn_0060f547(c); return true;
    case 0x60f54c: fn_0060f54c(c); return true;
    case 0x60f553: fn_0060f553(c); return true;
    case 0x60f574: fn_0060f574(c); return true;
    case 0x60f587: fn_0060f587(c); return true;
    case 0x60f58e: fn_0060f58e(c); return true;
    case 0x60f598: fn_0060f598(c); return true;
    case 0x60f59d: fn_0060f59d(c); return true;
    case 0x60f5a7: fn_0060f5a7(c); return true;
    case 0x60f5e0: fn_0060f5e0(c); return true;
    case 0x60f5ee: fn_0060f5ee(c); return true;
    case 0x60f5fc: fn_0060f5fc(c); return true;
    case 0x60f603: fn_0060f603(c); return true;
    case 0x60f60d: fn_0060f60d(c); return true;
    case 0x60f615: fn_0060f615(c); return true;
    case 0x60f61c: fn_0060f61c(c); return true;
    case 0x60f628: fn_0060f628(c); return true;
    case 0x60f636: fn_0060f636(c); return true;
    case 0x60f64b: fn_0060f64b(c); return true;
    case 0x60f660: fn_0060f660(c); return true;
    case 0x60f673: fn_0060f673(c); return true;
    case 0x60f682: fn_0060f682(c); return true;
    case 0x60f68a: fn_0060f68a(c); return true;
    case 0x60f69b: fn_0060f69b(c); return true;
    case 0x60f6a0: fn_0060f6a0(c); return true;
    case 0x60f6ba: fn_0060f6ba(c); return true;
    case 0x60f6ce: fn_0060f6ce(c); return true;
    case 0x60f6d3: fn_0060f6d3(c); return true;
    case 0x60f6ed: fn_0060f6ed(c); return true;
    case 0x60f6ff: fn_0060f6ff(c); return true;
    case 0x60f703: fn_0060f703(c); return true;
    case 0x60f712: fn_0060f712(c); return true;
    case 0x60f71b: fn_0060f71b(c); return true;
    case 0x60f728: fn_0060f728(c); return true;
    case 0x60f735: fn_0060f735(c); return true;
    case 0x60f73f: fn_0060f73f(c); return true;
    case 0x60f746: fn_0060f746(c); return true;
    case 0x60f762: fn_0060f762(c); return true;
    case 0x60f770: fn_0060f770(c); return true;
    case 0x60f774: fn_0060f774(c); return true;
    case 0x60f776: fn_0060f776(c); return true;
    case 0x60f77b: fn_0060f77b(c); return true;
    case 0x60f784: fn_0060f784(c); return true;
    case 0x60f791: fn_0060f791(c); return true;
    case 0x60f79b: fn_0060f79b(c); return true;
    case 0x60f7aa: fn_0060f7aa(c); return true;
    case 0x60f7b2: fn_0060f7b2(c); return true;
    case 0x60f7b9: fn_0060f7b9(c); return true;
    case 0x60f7c3: fn_0060f7c3(c); return true;
    case 0x60f7c8: fn_0060f7c8(c); return true;
    case 0x60f7d2: fn_0060f7d2(c); return true;
    case 0x60f7d9: fn_0060f7d9(c); return true;
    case 0x60f7dd: fn_0060f7dd(c); return true;
    case 0x60f7e2: fn_0060f7e2(c); return true;
    case 0x60f7e4: fn_0060f7e4(c); return true;
    case 0x60f7f0: fn_0060f7f0(c); return true;
    case 0x60f7f8: fn_0060f7f8(c); return true;
    case 0x60f821: fn_0060f821(c); return true;
    case 0x60f832: fn_0060f832(c); return true;
    case 0x60f841: fn_0060f841(c); return true;
    case 0x60f84a: fn_0060f84a(c); return true;
    case 0x60f85d: fn_0060f85d(c); return true;
    case 0x60f862: fn_0060f862(c); return true;
    case 0x60f877: fn_0060f877(c); return true;
    case 0x60f881: fn_0060f881(c); return true;
    case 0x60f88d: fn_0060f88d(c); return true;
    case 0x60f89b: fn_0060f89b(c); return true;
    case 0x60f8a4: fn_0060f8a4(c); return true;
    case 0x60f8c0: fn_0060f8c0(c); return true;
    case 0x60f8c1: fn_0060f8c1(c); return true;
    case 0x60f8c3: fn_0060f8c3(c); return true;
    case 0x60f8d0: fn_0060f8d0(c); return true;
    case 0x60f8df: fn_0060f8df(c); return true;
    case 0x60f8ed: fn_0060f8ed(c); return true;
    case 0x60f8f1: fn_0060f8f1(c); return true;
    case 0x60f8f6: fn_0060f8f6(c); return true;
    case 0x60f8fb: fn_0060f8fb(c); return true;
    case 0x60f906: fn_0060f906(c); return true;
    case 0x60f90d: fn_0060f90d(c); return true;
    case 0x60f919: fn_0060f919(c); return true;
    case 0x60f920: fn_0060f920(c); return true;
    case 0x60f926: fn_0060f926(c); return true;
    case 0x60f929: fn_0060f929(c); return true;
    case 0x60f931: fn_0060f931(c); return true;
    case 0x60f935: fn_0060f935(c); return true;
    case 0x60f93a: fn_0060f93a(c); return true;
    case 0x60f93f: fn_0060f93f(c); return true;
    case 0x60f944: fn_0060f944(c); return true;
    case 0x60f949: fn_0060f949(c); return true;
    case 0x60f951: fn_0060f951(c); return true;
    case 0x60f95e: fn_0060f95e(c); return true;
    case 0x60f962: fn_0060f962(c); return true;
    case 0x60f967: fn_0060f967(c); return true;
    case 0x60f96b: fn_0060f96b(c); return true;
    case 0x60f96f: fn_0060f96f(c); return true;
    case 0x60f97b: fn_0060f97b(c); return true;
    case 0x60f982: fn_0060f982(c); return true;
    case 0x60f98b: fn_0060f98b(c); return true;
    case 0x60f99d: fn_0060f99d(c); return true;
    case 0x60f9a1: fn_0060f9a1(c); return true;
    case 0x60f9ae: fn_0060f9ae(c); return true;
    case 0x60f9b3: fn_0060f9b3(c); return true;
    case 0x60f9bc: fn_0060f9bc(c); return true;
    case 0x60f9c4: fn_0060f9c4(c); return true;
    case 0x60f9d3: fn_0060f9d3(c); return true;
    case 0x60f9db: fn_0060f9db(c); return true;
    case 0x60f9e7: fn_0060f9e7(c); return true;
    case 0x60f9ee: fn_0060f9ee(c); return true;
    case 0x60f9f7: fn_0060f9f7(c); return true;
    case 0x60fa02: fn_0060fa02(c); return true;
    case 0x60fa06: fn_0060fa06(c); return true;
    case 0x60fa0d: fn_0060fa0d(c); return true;
    case 0x60fa11: fn_0060fa11(c); return true;
    case 0x60fa18: fn_0060fa18(c); return true;
    case 0x60fa1f: fn_0060fa1f(c); return true;
    case 0x60fa2d: fn_0060fa2d(c); return true;
    case 0x60fa2f: fn_0060fa2f(c); return true;
    case 0x60fa39: fn_0060fa39(c); return true;
    case 0x60fa48: fn_0060fa48(c); return true;
    case 0x60fa4f: fn_0060fa4f(c); return true;
    case 0x60fa5e: fn_0060fa5e(c); return true;
    case 0x60fa68: fn_0060fa68(c); return true;
    case 0x60fa72: fn_0060fa72(c); return true;
    case 0x60fa7e: fn_0060fa7e(c); return true;
    case 0x60fa85: fn_0060fa85(c); return true;
    case 0x60fa86: fn_0060fa86(c); return true;
    case 0x60fa87: fn_0060fa87(c); return true;
    case 0x60fa8a: fn_0060fa8a(c); return true;
    case 0x60fa91: fn_0060fa91(c); return true;
    case 0x60faaf: fn_0060faaf(c); return true;
    case 0x60fab6: fn_0060fab6(c); return true;
    case 0x60fac5: fn_0060fac5(c); return true;
    case 0x60fad4: fn_0060fad4(c); return true;
    case 0x60fad9: fn_0060fad9(c); return true;
    case 0x60faf0: fn_0060faf0(c); return true;
    case 0x60fafa: fn_0060fafa(c); return true;
    case 0x60fb02: fn_0060fb02(c); return true;
    case 0x60fb10: fn_0060fb10(c); return true;
    case 0x60fb18: fn_0060fb18(c); return true;
    case 0x60fb3e: fn_0060fb3e(c); return true;
    case 0x60fb43: fn_0060fb43(c); return true;
    case 0x60fb49: fn_0060fb49(c); return true;
    case 0x60fb4e: fn_0060fb4e(c); return true;
    case 0x60fb58: fn_0060fb58(c); return true;
    case 0x60fb5d: fn_0060fb5d(c); return true;
    case 0x60fb78: fn_0060fb78(c); return true;
    case 0x60fb80: fn_0060fb80(c); return true;
    case 0x60fb85: fn_0060fb85(c); return true;
    case 0x60fb8a: fn_0060fb8a(c); return true;
    case 0x60fb8f: fn_0060fb8f(c); return true;
    case 0x60fb94: fn_0060fb94(c); return true;
    case 0x60fb9b: fn_0060fb9b(c); return true;
    case 0x60fbaa: fn_0060fbaa(c); return true;
    case 0x60fbb0: fn_0060fbb0(c); return true;
    case 0x60fbba: fn_0060fbba(c); return true;
    case 0x60fbc2: fn_0060fbc2(c); return true;
    case 0x60fbd0: fn_0060fbd0(c); return true;
    case 0x60fbd8: fn_0060fbd8(c); return true;
    case 0x60fbe5: fn_0060fbe5(c); return true;
    case 0x60fbea: fn_0060fbea(c); return true;
    case 0x60fbf0: fn_0060fbf0(c); return true;
    case 0x60fbf5: fn_0060fbf5(c); return true;
    case 0x60fbff: fn_0060fbff(c); return true;
    case 0x60fc04: fn_0060fc04(c); return true;
    case 0x60fc1f: fn_0060fc1f(c); return true;
    case 0x60fc27: fn_0060fc27(c); return true;
    case 0x60fc2c: fn_0060fc2c(c); return true;
    case 0x60fc31: fn_0060fc31(c); return true;
    case 0x60fc36: fn_0060fc36(c); return true;
    case 0x60fc3b: fn_0060fc3b(c); return true;
    case 0x60fc42: fn_0060fc42(c); return true;
    case 0x60fc62: fn_0060fc62(c); return true;
    case 0x60fc70: fn_0060fc70(c); return true;
    case 0x60fc7d: fn_0060fc7d(c); return true;
    case 0x60fc97: fn_0060fc97(c); return true;
    case 0x60fcc4: fn_0060fcc4(c); return true;
    case 0x60fccc: fn_0060fccc(c); return true;
    case 0x60fcd0: fn_0060fcd0(c); return true;
    case 0x60fcde: fn_0060fcde(c); return true;
    case 0x60fce6: fn_0060fce6(c); return true;
    case 0x60fcf4: fn_0060fcf4(c); return true;
    case 0x60fcf8: fn_0060fcf8(c); return true;
    case 0x60fd06: fn_0060fd06(c); return true;
    case 0x60fd0a: fn_0060fd0a(c); return true;
    case 0x60fd14: fn_0060fd14(c); return true;
    case 0x60fd1b: fn_0060fd1b(c); return true;
    case 0x60fd27: fn_0060fd27(c); return true;
    case 0x60fd30: fn_0060fd30(c); return true;
    case 0x60fd39: fn_0060fd39(c); return true;
    case 0x60fd43: fn_0060fd43(c); return true;
    case 0x60fd47: fn_0060fd47(c); return true;
    case 0x60fd4d: fn_0060fd4d(c); return true;
    case 0x60fd57: fn_0060fd57(c); return true;
    case 0x60fd58: fn_0060fd58(c); return true;
    case 0x60fd66: fn_0060fd66(c); return true;
    case 0x60fd70: fn_0060fd70(c); return true;
    case 0x60fd7d: fn_0060fd7d(c); return true;
    case 0x60fd88: fn_0060fd88(c); return true;
    case 0x60fd8d: fn_0060fd8d(c); return true;
    case 0x60fd95: fn_0060fd95(c); return true;
    case 0x60fda4: fn_0060fda4(c); return true;
    case 0x60fda8: fn_0060fda8(c); return true;
    case 0x60fdb2: fn_0060fdb2(c); return true;
    case 0x60fdc0: fn_0060fdc0(c); return true;
    case 0x60fdc4: fn_0060fdc4(c); return true;
    case 0x60fde0: fn_0060fde0(c); return true;
    case 0x60fde9: fn_0060fde9(c); return true;
    case 0x60fdee: fn_0060fdee(c); return true;
    case 0x60fdfb: fn_0060fdfb(c); return true;
    case 0x60fe05: fn_0060fe05(c); return true;
    case 0x60fe10: fn_0060fe10(c); return true;
    case 0x60fe2e: fn_0060fe2e(c); return true;
    case 0x60fe37: fn_0060fe37(c); return true;
    case 0x60fe42: fn_0060fe42(c); return true;
    case 0x60fe48: fn_0060fe48(c); return true;
    case 0x60fe4b: fn_0060fe4b(c); return true;
    case 0x60fe52: fn_0060fe52(c); return true;
    case 0x60fe60: fn_0060fe60(c); return true;
    case 0x60fe6f: fn_0060fe6f(c); return true;
    case 0x60fe76: fn_0060fe76(c); return true;
    case 0x60fe7e: fn_0060fe7e(c); return true;
    case 0x60fe86: fn_0060fe86(c); return true;
    case 0x60fe8e: fn_0060fe8e(c); return true;
    case 0x60fe95: fn_0060fe95(c); return true;
    case 0x60fe99: fn_0060fe99(c); return true;
    case 0x60fea0: fn_0060fea0(c); return true;
    case 0x60fea7: fn_0060fea7(c); return true;
    case 0x60feae: fn_0060feae(c); return true;
    case 0x60feb9: fn_0060feb9(c); return true;
    case 0x60febb: fn_0060febb(c); return true;
    case 0x60febd: fn_0060febd(c); return true;
    case 0x60fecb: fn_0060fecb(c); return true;
    case 0x60fecf: fn_0060fecf(c); return true;
    case 0x60fed8: fn_0060fed8(c); return true;
    case 0x60fedf: fn_0060fedf(c); return true;
    case 0x60fee3: fn_0060fee3(c); return true;
    case 0x60feea: fn_0060feea(c); return true;
    case 0x60feec: fn_0060feec(c); return true;
    case 0x60fef3: fn_0060fef3(c); return true;
    case 0x60fef9: fn_0060fef9(c); return true;
    case 0x60ff02: fn_0060ff02(c); return true;
    case 0x60ff09: fn_0060ff09(c); return true;
    case 0x60ff12: fn_0060ff12(c); return true;
    case 0x60ff1c: fn_0060ff1c(c); return true;
    case 0x60ff25: fn_0060ff25(c); return true;
    case 0x60ff2c: fn_0060ff2c(c); return true;
    case 0x60ff35: fn_0060ff35(c); return true;
    case 0x60ff50: fn_0060ff50(c); return true;
    case 0x60ff58: fn_0060ff58(c); return true;
    case 0x60ff60: fn_0060ff60(c); return true;
    case 0x60ff65: fn_0060ff65(c); return true;
    case 0x60ff6d: fn_0060ff6d(c); return true;
    case 0x60ff80: fn_0060ff80(c); return true;
    case 0x60ff97: fn_0060ff97(c); return true;
    case 0x60ffb0: fn_0060ffb0(c); return true;
    case 0x60ffb4: fn_0060ffb4(c); return true;
    case 0x60ffbb: fn_0060ffbb(c); return true;
    case 0x60ffc4: fn_0060ffc4(c); return true;
    case 0x60ffd0: fn_0060ffd0(c); return true;
    case 0x60ffd9: fn_0060ffd9(c); return true;
    case 0x60ffe2: fn_0060ffe2(c); return true;
    case 0x60ffeb: fn_0060ffeb(c); return true;
    case 0x60fff4: fn_0060fff4(c); return true;
    default: return false;
    }
}
