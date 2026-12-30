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
__attribute__((noinline)) void fn_008df7f7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008df7f7 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008df7fb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008df7fd MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8df802u; recomp_jump(c, 0x8df81au); return; }  /* 008df802 JE 0x8df81a */
    c->eip = 0x8df802u; recomp_jump(c, 0x8df804u); return;
}
__attribute__((noinline)) void fn_008df804(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008df804 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008df807 MOV ECX,EAX */
    {   /* 008df809 ADD EAX,0x5c */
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
    {   /* 008df80c DEC EDI */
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
    c->r[2] = c->r[7];  /* 008df80d MOV EDX,EDI */
    {   /* 008df80f TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008df811 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8df813u; recomp_jump(c, 0x8df81au); return; }  /* 008df813 JNE 0x8df81a */
    c->eip = 0x8df813u; recomp_jump(c, 0x8df815u); return;
}
__attribute__((noinline)) void fn_008df815(X86 *RECOMP_CTX c) {
    {   /* 008df815 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df81au);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8df815u; recomp_jump(c, 0x8df81au); return;
}
__attribute__((noinline)) void fn_008df81a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008df81a MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008df81e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df820 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df822 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df824 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df825 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df82au);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8df825u; recomp_jump(c, 0x8df82au); return;
}
__attribute__((noinline)) void fn_008df82a(X86 *RECOMP_CTX c) {
    {   /* 008df82a ADD ESP,0x10 */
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
    {   /* 008df82d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df82e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008df830 MOV ECX,ESI */
    {   /* 008df832 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df837u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8df832u; recomp_jump(c, 0x8df837u); return;
}
__attribute__((noinline)) void fn_008df837(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008df837 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008df83b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df83c CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df841u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8df83cu; recomp_jump(c, 0x8df841u); return;
}
__attribute__((noinline)) void fn_008df841(X86 *RECOMP_CTX c) {
    {   /* 008df841 ADD ESP,0x4 */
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
    {   /* 008df844 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008df845 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x37u));  /* 008df849 MOV byte ptr [ESP + 0x28],0x37 */
    {   /* 008df84e CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df853u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8df84eu; recomp_jump(c, 0x8df853u); return;
}
__attribute__((noinline)) void fn_008df853(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008df853 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008df857 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008df859 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8df85eu; recomp_jump(c, 0x8df876u); return; }  /* 008df85e JE 0x8df876 */
    c->eip = 0x8df85eu; recomp_jump(c, 0x8df860u); return;
}
__attribute__((noinline)) void fn_008df860(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008df860 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008df863 MOV ECX,EAX */
    {   /* 008df865 ADD EAX,0x5c */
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
    {   /* 008df868 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008df869 MOV EDX,EDI */
    {   /* 008df86b TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008df86d MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8df86fu; recomp_jump(c, 0x8df876u); return; }  /* 008df86f JNE 0x8df876 */
    c->eip = 0x8df86fu; recomp_jump(c, 0x8df871u); return;
}
__attribute__((noinline)) void fn_008df871(X86 *RECOMP_CTX c) {
    {   /* 008df871 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df876u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8df871u; recomp_jump(c, 0x8df876u); return;
}
__attribute__((noinline)) void fn_008df876(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008df876 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008df87a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df87c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df87e PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df880 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df881 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df886u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8df881u; recomp_jump(c, 0x8df886u); return;
}
__attribute__((noinline)) void fn_008df886(X86 *RECOMP_CTX c) {
    {   /* 008df886 ADD ESP,0x10 */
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
    {   /* 008df889 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df88a PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008df88c MOV ECX,ESI */
    {   /* 008df88e CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df893u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8df88eu; recomp_jump(c, 0x8df893u); return;
}
__attribute__((noinline)) void fn_008df893(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb51690u);  /* 008df893 MOV ECX,dword ptr [0xb51690] */
    {   /* 008df899 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008df89a MOV ECX,ESI */
    {   /* 008df89c CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df8a1u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8df89cu; recomp_jump(c, 0x8df8a1u); return;
}
__attribute__((noinline)) void fn_008df8a1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb51918u);  /* 008df8a1 MOV EDX,dword ptr [0xb51918] */
    {   /* 008df8a7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008df8a8 MOV ECX,ESI */
    {   /* 008df8aa CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df8afu);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8df8aau; recomp_jump(c, 0x8df8afu); return;
}
__attribute__((noinline)) void fn_008df8af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008df8af MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008df8b2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8df8b4u; recomp_jump(c, 0x8df8beu); return; }  /* 008df8b4 JNE 0x8df8be */
    c->eip = 0x8df8b4u; recomp_jump(c, 0x8df8b6u); return;
}
__attribute__((noinline)) void fn_008df8b6(X86 *RECOMP_CTX c) {
    {   /* 008df8b6 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df8bbu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8df8b6u; recomp_jump(c, 0x8df8bbu); return;
}
__attribute__((noinline)) void fn_008df8bb(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008df8bb MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8df8bbu; recomp_jump(c, 0x8df8beu); return;
}
__attribute__((noinline)) void fn_008df8be(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008df8be MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008df8c1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df8c3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df8c5 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df8c7 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df8ccu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8df8c7u; recomp_jump(c, 0x8df8ccu); return;
}
__attribute__((noinline)) void fn_008df8cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008df8cc MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008df8cf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8df8d1u; recomp_jump(c, 0x8df8dbu); return; }  /* 008df8d1 JNE 0x8df8db */
    c->eip = 0x8df8d1u; recomp_jump(c, 0x8df8d3u); return;
}
__attribute__((noinline)) void fn_008df8d3(X86 *RECOMP_CTX c) {
    {   /* 008df8d3 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df8d8u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8df8d3u; recomp_jump(c, 0x8df8d8u); return;
}
__attribute__((noinline)) void fn_008df8d8(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008df8d8 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8df8d8u; recomp_jump(c, 0x8df8dbu); return;
}
__attribute__((noinline)) void fn_008df8db(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008df8db MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008df8de PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df8e0 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df8e2 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df8e4 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df8e9u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8df8e4u; recomp_jump(c, 0x8df8e9u); return;
}
__attribute__((noinline)) void fn_008df8e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008df8e9 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008df8ec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8df8eeu; recomp_jump(c, 0x8df8f8u); return; }  /* 008df8ee JNE 0x8df8f8 */
    c->eip = 0x8df8eeu; recomp_jump(c, 0x8df8f0u); return;
}
__attribute__((noinline)) void fn_008df8f0(X86 *RECOMP_CTX c) {
    {   /* 008df8f0 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df8f5u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8df8f0u; recomp_jump(c, 0x8df8f5u); return;
}
__attribute__((noinline)) void fn_008df8f5(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008df8f5 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8df8f5u; recomp_jump(c, 0x8df8f8u); return;
}
__attribute__((noinline)) void fn_008df8f8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008df8f8 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008df8fb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df8fd PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df8ff PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df901 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df906u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8df901u; recomp_jump(c, 0x8df906u); return;
}
__attribute__((noinline)) void fn_008df906(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008df906 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008df909 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8df90bu; recomp_jump(c, 0x8df915u); return; }  /* 008df90b JNE 0x8df915 */
    c->eip = 0x8df90bu; recomp_jump(c, 0x8df90du); return;
}
__attribute__((noinline)) void fn_008df90d(X86 *RECOMP_CTX c) {
    {   /* 008df90d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df912u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8df90du; recomp_jump(c, 0x8df912u); return;
}
__attribute__((noinline)) void fn_008df912(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008df912 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8df912u; recomp_jump(c, 0x8df915u); return;
}
__attribute__((noinline)) void fn_008df915(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008df915 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008df918 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df91a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df91c PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df91e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df923u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8df91eu; recomp_jump(c, 0x8df923u); return;
}
__attribute__((noinline)) void fn_008df923(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008df923 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008df926 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8df928u; recomp_jump(c, 0x8df932u); return; }  /* 008df928 JNE 0x8df932 */
    c->eip = 0x8df928u; recomp_jump(c, 0x8df92au); return;
}
__attribute__((noinline)) void fn_008df92a(X86 *RECOMP_CTX c) {
    {   /* 008df92a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df92fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8df92au; recomp_jump(c, 0x8df92fu); return;
}
__attribute__((noinline)) void fn_008df92f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008df92f MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8df92fu; recomp_jump(c, 0x8df932u); return;
}
__attribute__((noinline)) void fn_008df932(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008df932 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008df935 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df937 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df939 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df93b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df940u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8df93bu; recomp_jump(c, 0x8df940u); return;
}
__attribute__((noinline)) void fn_008df940(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008df940 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008df943 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8df945u; recomp_jump(c, 0x8df94fu); return; }  /* 008df945 JNE 0x8df94f */
    c->eip = 0x8df945u; recomp_jump(c, 0x8df947u); return;
}
__attribute__((noinline)) void fn_008df947(X86 *RECOMP_CTX c) {
    {   /* 008df947 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df94cu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8df947u; recomp_jump(c, 0x8df94cu); return;
}
__attribute__((noinline)) void fn_008df94c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008df94c MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8df94cu; recomp_jump(c, 0x8df94fu); return;
}
__attribute__((noinline)) void fn_008df94f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008df94f MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008df952 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df954 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df956 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df958 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df95du);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8df958u; recomp_jump(c, 0x8df95du); return;
}
__attribute__((noinline)) void fn_008df95d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008df95d MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008df960 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8df962u; recomp_jump(c, 0x8df96cu); return; }  /* 008df962 JNE 0x8df96c */
    c->eip = 0x8df962u; recomp_jump(c, 0x8df964u); return;
}
__attribute__((noinline)) void fn_008df964(X86 *RECOMP_CTX c) {
    {   /* 008df964 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df969u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8df964u; recomp_jump(c, 0x8df969u); return;
}
__attribute__((noinline)) void fn_008df969(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008df969 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8df969u; recomp_jump(c, 0x8df96cu); return;
}
__attribute__((noinline)) void fn_008df96c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008df96c MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008df96f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df971 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df973 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df975 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df97au);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8df975u; recomp_jump(c, 0x8df97au); return;
}
__attribute__((noinline)) void fn_008df97a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008df97a MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008df97d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8df97fu; recomp_jump(c, 0x8df989u); return; }  /* 008df97f JNE 0x8df989 */
    c->eip = 0x8df97fu; recomp_jump(c, 0x8df981u); return;
}
__attribute__((noinline)) void fn_008df981(X86 *RECOMP_CTX c) {
    {   /* 008df981 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df986u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8df981u; recomp_jump(c, 0x8df986u); return;
}
__attribute__((noinline)) void fn_008df986(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008df986 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8df986u; recomp_jump(c, 0x8df989u); return;
}
__attribute__((noinline)) void fn_008df989(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008df989 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008df98c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df98e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df990 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df992 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df997u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8df992u; recomp_jump(c, 0x8df997u); return;
}
__attribute__((noinline)) void fn_008df997(X86 *RECOMP_CTX c) {
    {   /* 008df997 CMP ESI,dword ptr [0xb51f08] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb51f08u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = 0x20802u;  /* 008df99d MOV EBP,0x20802 */
    c->r[3] = 0x108u;  /* 008df9a2 MOV EBX,0x108 */
    wr32(0xb504a4u, (uint32_t)(c->r[5]));  /* 008df9a7 MOV dword ptr [0xb504a4],EBP */
    wr32(0xb50b2cu, (uint32_t)(c->r[3]));  /* 008df9ad MOV dword ptr [0xb50b2c],EBX */
    if (c->eflags_zf) { c->eip = 0x8df9b3u; recomp_jump(c, 0x8df9d2u); return; }  /* 008df9b3 JE 0x8df9d2 */
    c->eip = 0x8df9b3u; recomp_jump(c, 0x8df9b5u); return;
}
__attribute__((noinline)) void fn_008df9b5(X86 *RECOMP_CTX c) {
    {   /* 008df9b5 DEC dword ptr [ESI + 0x60] */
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
    if (!c->eflags_zf) { c->eip = 0x8df9b8u; recomp_jump(c, 0x8df9c1u); return; }  /* 008df9b8 JNE 0x8df9c1 */
    c->eip = 0x8df9b8u; recomp_jump(c, 0x8df9bau); return;
}
__attribute__((noinline)) void fn_008df9ba(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008df9ba MOV ECX,ESI */
    {   /* 008df9bc CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df9c1u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8df9bcu; recomp_jump(c, 0x8df9c1u); return;
}
__attribute__((noinline)) void fn_008df9c1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb51f08u);  /* 008df9c1 MOV ESI,dword ptr [0xb51f08] */
    {   /* 008df9c7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008df9c9 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8df9cdu; recomp_jump(c, 0x8df9d2u); return; }  /* 008df9cd JE 0x8df9d2 */
    c->eip = 0x8df9cdu; recomp_jump(c, 0x8df9cfu); return;
}
__attribute__((noinline)) void fn_008df9cf(X86 *RECOMP_CTX c) {
    {   /* 008df9cf INC dword ptr [ESI + 0x60] */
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
    c->eip = 0x8df9cfu; recomp_jump(c, 0x8df9d2u); return;
}
__attribute__((noinline)) void fn_008df9d2(X86 *RECOMP_CTX c) {
    {   /* 008df9d2 CMP dword ptr [ESI + 0x18],0x6 */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    if (!c->eflags_cf) { c->eip = 0x8df9d6u; recomp_jump(c, 0x8dfc14u); return; }  /* 008df9d6 JAE 0x8dfc14 */
    c->eip = 0x8df9d6u; recomp_jump(c, 0x8df9dcu); return;
}
__attribute__((noinline)) void fn_008df9dc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008df9dc LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008df9e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008df9e1 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df9e6u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8df9e1u; recomp_jump(c, 0x8df9e6u); return;
}
__attribute__((noinline)) void fn_008df9e6(X86 *RECOMP_CTX c) {
    {   /* 008df9e6 ADD ESP,0x4 */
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
    {   /* 008df9e9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008df9ea LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x38u));  /* 008df9ee MOV byte ptr [ESP + 0x28],0x38 */
    {   /* 008df9f3 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8df9f8u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8df9f3u; recomp_jump(c, 0x8df9f8u); return;
}
__attribute__((noinline)) void fn_008df9f8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008df9f8 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008df9fc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008df9fe MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8dfa03u; recomp_jump(c, 0x8dfa1bu); return; }  /* 008dfa03 JE 0x8dfa1b */
    c->eip = 0x8dfa03u; recomp_jump(c, 0x8dfa05u); return;
}
__attribute__((noinline)) void fn_008dfa05(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008dfa05 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008dfa08 MOV ECX,EAX */
    {   /* 008dfa0a ADD EAX,0x5c */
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
    {   /* 008dfa0d DEC EDI */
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
    c->r[2] = c->r[7];  /* 008dfa0e MOV EDX,EDI */
    {   /* 008dfa10 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008dfa12 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8dfa14u; recomp_jump(c, 0x8dfa1bu); return; }  /* 008dfa14 JNE 0x8dfa1b */
    c->eip = 0x8dfa14u; recomp_jump(c, 0x8dfa16u); return;
}
__attribute__((noinline)) void fn_008dfa16(X86 *RECOMP_CTX c) {
    {   /* 008dfa16 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfa1bu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8dfa16u; recomp_jump(c, 0x8dfa1bu); return;
}
__attribute__((noinline)) void fn_008dfa1b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008dfa1b MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008dfa1f PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfa21 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfa23 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfa25 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfa26 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfa2bu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8dfa26u; recomp_jump(c, 0x8dfa2bu); return;
}
__attribute__((noinline)) void fn_008dfa2b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 008dfa2b MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 008dfa2e ADD ESP,0x10 */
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
    {   /* 008dfa31 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfa32 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dfa33 MOV ECX,ESI */
    {   /* 008dfa35 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfa3au);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8dfa35u; recomp_jump(c, 0x8dfa3au); return;
}
__attribute__((noinline)) void fn_008dfa3a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 008dfa3a LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 008dfa3e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfa3f CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfa44u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8dfa3fu; recomp_jump(c, 0x8dfa44u); return;
}
__attribute__((noinline)) void fn_008dfa44(X86 *RECOMP_CTX c) {
    {   /* 008dfa44 ADD ESP,0x4 */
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
    {   /* 008dfa47 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008dfa48 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x39u));  /* 008dfa4c MOV byte ptr [ESP + 0x28],0x39 */
    {   /* 008dfa51 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfa56u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8dfa51u; recomp_jump(c, 0x8dfa56u); return;
}
__attribute__((noinline)) void fn_008dfa56(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008dfa56 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008dfa5a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008dfa5c MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8dfa61u; recomp_jump(c, 0x8dfa79u); return; }  /* 008dfa61 JE 0x8dfa79 */
    c->eip = 0x8dfa61u; recomp_jump(c, 0x8dfa63u); return;
}
__attribute__((noinline)) void fn_008dfa63(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008dfa63 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008dfa66 MOV ECX,EAX */
    {   /* 008dfa68 ADD EAX,0x5c */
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
    {   /* 008dfa6b DEC EDI */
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
    c->r[2] = c->r[7];  /* 008dfa6c MOV EDX,EDI */
    {   /* 008dfa6e TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008dfa70 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8dfa72u; recomp_jump(c, 0x8dfa79u); return; }  /* 008dfa72 JNE 0x8dfa79 */
    c->eip = 0x8dfa72u; recomp_jump(c, 0x8dfa74u); return;
}
__attribute__((noinline)) void fn_008dfa74(X86 *RECOMP_CTX c) {
    {   /* 008dfa74 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfa79u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8dfa74u; recomp_jump(c, 0x8dfa79u); return;
}
__attribute__((noinline)) void fn_008dfa79(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008dfa79 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008dfa7d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfa7f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfa81 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfa83 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfa84 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfa89u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8dfa84u; recomp_jump(c, 0x8dfa89u); return;
}
__attribute__((noinline)) void fn_008dfa89(X86 *RECOMP_CTX c) {
    {   /* 008dfa89 ADD ESP,0x10 */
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
    {   /* 008dfa8c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfa8d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dfa8f MOV ECX,ESI */
    {   /* 008dfa91 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfa96u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8dfa91u; recomp_jump(c, 0x8dfa96u); return;
}
__attribute__((noinline)) void fn_008dfa96(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008dfa96 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008dfa9a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfa9b CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfaa0u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8dfa9bu; recomp_jump(c, 0x8dfaa0u); return;
}
__attribute__((noinline)) void fn_008dfaa0(X86 *RECOMP_CTX c) {
    {   /* 008dfaa0 ADD ESP,0x4 */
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
    {   /* 008dfaa3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008dfaa4 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x3au));  /* 008dfaa8 MOV byte ptr [ESP + 0x28],0x3a */
    {   /* 008dfaad CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfab2u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8dfaadu; recomp_jump(c, 0x8dfab2u); return;
}
__attribute__((noinline)) void fn_008dfab2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008dfab2 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008dfab6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008dfab8 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8dfabdu; recomp_jump(c, 0x8dfad5u); return; }  /* 008dfabd JE 0x8dfad5 */
    c->eip = 0x8dfabdu; recomp_jump(c, 0x8dfabfu); return;
}
__attribute__((noinline)) void fn_008dfabf(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008dfabf MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008dfac2 MOV ECX,EAX */
    {   /* 008dfac4 ADD EAX,0x5c */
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
    {   /* 008dfac7 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008dfac8 MOV EDX,EDI */
    {   /* 008dfaca TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008dfacc MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8dfaceu; recomp_jump(c, 0x8dfad5u); return; }  /* 008dface JNE 0x8dfad5 */
    c->eip = 0x8dfaceu; recomp_jump(c, 0x8dfad0u); return;
}
__attribute__((noinline)) void fn_008dfad0(X86 *RECOMP_CTX c) {
    {   /* 008dfad0 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfad5u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8dfad0u; recomp_jump(c, 0x8dfad5u); return;
}
__attribute__((noinline)) void fn_008dfad5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008dfad5 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008dfad9 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfadb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfadd PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfadf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfae0 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfae5u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8dfae0u; recomp_jump(c, 0x8dfae5u); return;
}
__attribute__((noinline)) void fn_008dfae5(X86 *RECOMP_CTX c) {
    {   /* 008dfae5 ADD ESP,0x10 */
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
    {   /* 008dfae8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfae9 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dfaeb MOV ECX,ESI */
    {   /* 008dfaed CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfaf2u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8dfaedu; recomp_jump(c, 0x8dfaf2u); return;
}
__attribute__((noinline)) void fn_008dfaf2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 008dfaf2 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 008dfaf6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfaf7 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfafcu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8dfaf7u; recomp_jump(c, 0x8dfafcu); return;
}
__attribute__((noinline)) void fn_008dfafc(X86 *RECOMP_CTX c) {
    {   /* 008dfafc ADD ESP,0x4 */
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
    {   /* 008dfaff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008dfb00 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x3bu));  /* 008dfb04 MOV byte ptr [ESP + 0x28],0x3b */
    {   /* 008dfb09 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfb0eu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8dfb09u; recomp_jump(c, 0x8dfb0eu); return;
}
__attribute__((noinline)) void fn_008dfb0e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008dfb0e MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008dfb12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008dfb14 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8dfb19u; recomp_jump(c, 0x8dfb31u); return; }  /* 008dfb19 JE 0x8dfb31 */
    c->eip = 0x8dfb19u; recomp_jump(c, 0x8dfb1bu); return;
}
__attribute__((noinline)) void fn_008dfb1b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008dfb1b MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008dfb1e MOV ECX,EAX */
    {   /* 008dfb20 ADD EAX,0x5c */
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
    {   /* 008dfb23 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008dfb24 MOV EDX,EDI */
    {   /* 008dfb26 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008dfb28 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8dfb2au; recomp_jump(c, 0x8dfb31u); return; }  /* 008dfb2a JNE 0x8dfb31 */
    c->eip = 0x8dfb2au; recomp_jump(c, 0x8dfb2cu); return;
}
__attribute__((noinline)) void fn_008dfb2c(X86 *RECOMP_CTX c) {
    {   /* 008dfb2c CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfb31u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8dfb2cu; recomp_jump(c, 0x8dfb31u); return;
}
__attribute__((noinline)) void fn_008dfb31(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f420u);  /* 008dfb31 MOV EDX,dword ptr [0xb4f420] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008dfb37 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008dfb3b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008dfb3c MOV ECX,EDI */
    {   /* 008dfb3e CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfb43u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8dfb3eu; recomp_jump(c, 0x8dfb43u); return;
}
__attribute__((noinline)) void fn_008dfb43(X86 *RECOMP_CTX c) {
    {   /* 008dfb43 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfb45 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfb47 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfb49 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfb4a CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfb4fu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8dfb4au; recomp_jump(c, 0x8dfb4fu); return;
}
__attribute__((noinline)) void fn_008dfb4f(X86 *RECOMP_CTX c) {
    {   /* 008dfb4f ADD ESP,0x10 */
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
    {   /* 008dfb52 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfb53 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dfb55 MOV ECX,ESI */
    {   /* 008dfb57 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfb5cu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8dfb57u; recomp_jump(c, 0x8dfb5cu); return;
}
__attribute__((noinline)) void fn_008dfb5c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008dfb5c LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008dfb60 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfb61 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfb66u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8dfb61u; recomp_jump(c, 0x8dfb66u); return;
}
__attribute__((noinline)) void fn_008dfb66(X86 *RECOMP_CTX c) {
    {   /* 008dfb66 ADD ESP,0x4 */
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
    {   /* 008dfb69 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008dfb6a LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x3cu));  /* 008dfb6e MOV byte ptr [ESP + 0x28],0x3c */
    {   /* 008dfb73 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfb78u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8dfb73u; recomp_jump(c, 0x8dfb78u); return;
}
__attribute__((noinline)) void fn_008dfb78(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008dfb78 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008dfb7c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008dfb7e MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8dfb83u; recomp_jump(c, 0x8dfb9bu); return; }  /* 008dfb83 JE 0x8dfb9b */
    c->eip = 0x8dfb83u; recomp_jump(c, 0x8dfb85u); return;
}
__attribute__((noinline)) void fn_008dfb85(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008dfb85 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008dfb88 MOV ECX,EAX */
    {   /* 008dfb8a ADD EAX,0x5c */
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
    {   /* 008dfb8d DEC EDI */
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
    c->r[2] = c->r[7];  /* 008dfb8e MOV EDX,EDI */
    {   /* 008dfb90 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008dfb92 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8dfb94u; recomp_jump(c, 0x8dfb9bu); return; }  /* 008dfb94 JNE 0x8dfb9b */
    c->eip = 0x8dfb94u; recomp_jump(c, 0x8dfb96u); return;
}
__attribute__((noinline)) void fn_008dfb96(X86 *RECOMP_CTX c) {
    {   /* 008dfb96 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfb9bu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8dfb96u; recomp_jump(c, 0x8dfb9bu); return;
}
__attribute__((noinline)) void fn_008dfb9b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008dfb9b MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008dfb9f PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfba1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfba3 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfba5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfba6 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfbabu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8dfba6u; recomp_jump(c, 0x8dfbabu); return;
}
__attribute__((noinline)) void fn_008dfbab(X86 *RECOMP_CTX c) {
    {   /* 008dfbab ADD ESP,0x10 */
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
    {   /* 008dfbae PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfbaf PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dfbb1 MOV ECX,ESI */
    {   /* 008dfbb3 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfbb8u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8dfbb3u; recomp_jump(c, 0x8dfbb8u); return;
}
__attribute__((noinline)) void fn_008dfbb8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 008dfbb8 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 008dfbbc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfbbd CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfbc2u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8dfbbdu; recomp_jump(c, 0x8dfbc2u); return;
}
__attribute__((noinline)) void fn_008dfbc2(X86 *RECOMP_CTX c) {
    {   /* 008dfbc2 ADD ESP,0x4 */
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
    {   /* 008dfbc5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008dfbc6 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x3du));  /* 008dfbca MOV byte ptr [ESP + 0x28],0x3d */
    {   /* 008dfbcf CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfbd4u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8dfbcfu; recomp_jump(c, 0x8dfbd4u); return;
}
__attribute__((noinline)) void fn_008dfbd4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008dfbd4 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008dfbd8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008dfbda MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8dfbdfu; recomp_jump(c, 0x8dfbf7u); return; }  /* 008dfbdf JE 0x8dfbf7 */
    c->eip = 0x8dfbdfu; recomp_jump(c, 0x8dfbe1u); return;
}
__attribute__((noinline)) void fn_008dfbe1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008dfbe1 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008dfbe4 MOV ECX,EAX */
    {   /* 008dfbe6 ADD EAX,0x5c */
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
    {   /* 008dfbe9 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008dfbea MOV EDX,EDI */
    {   /* 008dfbec TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008dfbee MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8dfbf0u; recomp_jump(c, 0x8dfbf7u); return; }  /* 008dfbf0 JNE 0x8dfbf7 */
    c->eip = 0x8dfbf0u; recomp_jump(c, 0x8dfbf2u); return;
}
__attribute__((noinline)) void fn_008dfbf2(X86 *RECOMP_CTX c) {
    {   /* 008dfbf2 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfbf7u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8dfbf2u; recomp_jump(c, 0x8dfbf7u); return;
}
__attribute__((noinline)) void fn_008dfbf7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008dfbf7 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008dfbfb PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfbfd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfbff PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfc01 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfc02 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfc07u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8dfc02u; recomp_jump(c, 0x8dfc07u); return;
}
__attribute__((noinline)) void fn_008dfc07(X86 *RECOMP_CTX c) {
    {   /* 008dfc07 ADD ESP,0x10 */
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
    {   /* 008dfc0a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfc0b PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dfc0d MOV ECX,ESI */
    {   /* 008dfc0f CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfc14u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8dfc0fu; recomp_jump(c, 0x8dfc14u); return;
}
__attribute__((noinline)) void fn_008dfc14(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb51690u);  /* 008dfc14 MOV EDX,dword ptr [0xb51690] */
    {   /* 008dfc1a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dfc1b MOV ECX,ESI */
    {   /* 008dfc1d CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfc22u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8dfc1du; recomp_jump(c, 0x8dfc22u); return;
}
__attribute__((noinline)) void fn_008dfc22(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb5191cu);  /* 008dfc22 MOV EAX,dword ptr [0xb5191c] */
    {   /* 008dfc27 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dfc28 MOV ECX,ESI */
    {   /* 008dfc2a CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfc2fu);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8dfc2au; recomp_jump(c, 0x8dfc2fu); return;
}
__attribute__((noinline)) void fn_008dfc2f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008dfc2f MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008dfc32 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8dfc34u; recomp_jump(c, 0x8dfc3eu); return; }  /* 008dfc34 JNE 0x8dfc3e */
    c->eip = 0x8dfc34u; recomp_jump(c, 0x8dfc36u); return;
}
__attribute__((noinline)) void fn_008dfc36(X86 *RECOMP_CTX c) {
    {   /* 008dfc36 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfc3bu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8dfc36u; recomp_jump(c, 0x8dfc3bu); return;
}
__attribute__((noinline)) void fn_008dfc3b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008dfc3b MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8dfc3bu; recomp_jump(c, 0x8dfc3eu); return;
}
__attribute__((noinline)) void fn_008dfc3e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008dfc3e MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008dfc41 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfc43 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfc45 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfc47 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfc4cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8dfc47u; recomp_jump(c, 0x8dfc4cu); return;
}
__attribute__((noinline)) void fn_008dfc4c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008dfc4c MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008dfc4f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8dfc51u; recomp_jump(c, 0x8dfc5bu); return; }  /* 008dfc51 JNE 0x8dfc5b */
    c->eip = 0x8dfc51u; recomp_jump(c, 0x8dfc53u); return;
}
__attribute__((noinline)) void fn_008dfc53(X86 *RECOMP_CTX c) {
    {   /* 008dfc53 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfc58u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8dfc53u; recomp_jump(c, 0x8dfc58u); return;
}
__attribute__((noinline)) void fn_008dfc58(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008dfc58 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8dfc58u; recomp_jump(c, 0x8dfc5bu); return;
}
__attribute__((noinline)) void fn_008dfc5b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008dfc5b MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008dfc5e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfc60 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfc62 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfc64 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfc69u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8dfc64u; recomp_jump(c, 0x8dfc69u); return;
}
__attribute__((noinline)) void fn_008dfc69(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008dfc69 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008dfc6c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8dfc6eu; recomp_jump(c, 0x8dfc78u); return; }  /* 008dfc6e JNE 0x8dfc78 */
    c->eip = 0x8dfc6eu; recomp_jump(c, 0x8dfc70u); return;
}
__attribute__((noinline)) void fn_008dfc70(X86 *RECOMP_CTX c) {
    {   /* 008dfc70 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfc75u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8dfc70u; recomp_jump(c, 0x8dfc75u); return;
}
__attribute__((noinline)) void fn_008dfc75(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008dfc75 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8dfc75u; recomp_jump(c, 0x8dfc78u); return;
}
__attribute__((noinline)) void fn_008dfc78(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008dfc78 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008dfc7b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfc7d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfc7f PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfc81 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfc86u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8dfc81u; recomp_jump(c, 0x8dfc86u); return;
}
__attribute__((noinline)) void fn_008dfc86(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008dfc86 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008dfc89 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8dfc8bu; recomp_jump(c, 0x8dfc95u); return; }  /* 008dfc8b JNE 0x8dfc95 */
    c->eip = 0x8dfc8bu; recomp_jump(c, 0x8dfc8du); return;
}
__attribute__((noinline)) void fn_008dfc8d(X86 *RECOMP_CTX c) {
    {   /* 008dfc8d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfc92u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8dfc8du; recomp_jump(c, 0x8dfc92u); return;
}
__attribute__((noinline)) void fn_008dfc92(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008dfc92 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8dfc92u; recomp_jump(c, 0x8dfc95u); return;
}
__attribute__((noinline)) void fn_008dfc95(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008dfc95 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008dfc98 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfc9a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfc9c PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfc9e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfca3u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8dfc9eu; recomp_jump(c, 0x8dfca3u); return;
}
__attribute__((noinline)) void fn_008dfca3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008dfca3 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008dfca6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8dfca8u; recomp_jump(c, 0x8dfcb2u); return; }  /* 008dfca8 JNE 0x8dfcb2 */
    c->eip = 0x8dfca8u; recomp_jump(c, 0x8dfcaau); return;
}
__attribute__((noinline)) void fn_008dfcaa(X86 *RECOMP_CTX c) {
    {   /* 008dfcaa CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfcafu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8dfcaau; recomp_jump(c, 0x8dfcafu); return;
}
__attribute__((noinline)) void fn_008dfcaf(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008dfcaf MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8dfcafu; recomp_jump(c, 0x8dfcb2u); return;
}
__attribute__((noinline)) void fn_008dfcb2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008dfcb2 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008dfcb5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfcb7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfcb9 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfcbb CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfcc0u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8dfcbbu; recomp_jump(c, 0x8dfcc0u); return;
}
__attribute__((noinline)) void fn_008dfcc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008dfcc0 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008dfcc3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8dfcc5u; recomp_jump(c, 0x8dfccfu); return; }  /* 008dfcc5 JNE 0x8dfccf */
    c->eip = 0x8dfcc5u; recomp_jump(c, 0x8dfcc7u); return;
}
__attribute__((noinline)) void fn_008dfcc7(X86 *RECOMP_CTX c) {
    {   /* 008dfcc7 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfcccu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8dfcc7u; recomp_jump(c, 0x8dfcccu); return;
}
__attribute__((noinline)) void fn_008dfccc(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008dfccc MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8dfcccu; recomp_jump(c, 0x8dfccfu); return;
}
__attribute__((noinline)) void fn_008dfccf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008dfccf MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008dfcd2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfcd4 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfcd6 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfcd8 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfcddu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8dfcd8u; recomp_jump(c, 0x8dfcddu); return;
}
__attribute__((noinline)) void fn_008dfcdd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008dfcdd MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008dfce0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8dfce2u; recomp_jump(c, 0x8dfcecu); return; }  /* 008dfce2 JNE 0x8dfcec */
    c->eip = 0x8dfce2u; recomp_jump(c, 0x8dfce4u); return;
}
__attribute__((noinline)) void fn_008dfce4(X86 *RECOMP_CTX c) {
    {   /* 008dfce4 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfce9u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8dfce4u; recomp_jump(c, 0x8dfce9u); return;
}
__attribute__((noinline)) void fn_008dfce9(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008dfce9 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8dfce9u; recomp_jump(c, 0x8dfcecu); return;
}
__attribute__((noinline)) void fn_008dfcec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008dfcec MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008dfcef PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfcf1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfcf3 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfcf5 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfcfau);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8dfcf5u; recomp_jump(c, 0x8dfcfau); return;
}
__attribute__((noinline)) void fn_008dfcfa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008dfcfa MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008dfcfd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8dfcffu; recomp_jump(c, 0x8dfd09u); return; }  /* 008dfcff JNE 0x8dfd09 */
    c->eip = 0x8dfcffu; recomp_jump(c, 0x8dfd01u); return;
}
__attribute__((noinline)) void fn_008dfd01(X86 *RECOMP_CTX c) {
    {   /* 008dfd01 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfd06u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8dfd01u; recomp_jump(c, 0x8dfd06u); return;
}
__attribute__((noinline)) void fn_008dfd06(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008dfd06 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8dfd06u; recomp_jump(c, 0x8dfd09u); return;
}
__attribute__((noinline)) void fn_008dfd09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008dfd09 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008dfd0c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfd0e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfd10 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfd12 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfd17u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8dfd12u; recomp_jump(c, 0x8dfd17u); return;
}
__attribute__((noinline)) void fn_008dfd17(X86 *RECOMP_CTX c) {
    {   /* 008dfd17 CMP ESI,dword ptr [0xb51f10] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb51f10u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb504a8u, (uint32_t)(c->r[5]));  /* 008dfd1d MOV dword ptr [0xb504a8],EBP */
    wr32(0xb50b30u, (uint32_t)(c->r[3]));  /* 008dfd23 MOV dword ptr [0xb50b30],EBX */
    if (c->eflags_zf) { c->eip = 0x8dfd29u; recomp_jump(c, 0x8dfd48u); return; }  /* 008dfd29 JE 0x8dfd48 */
    c->eip = 0x8dfd29u; recomp_jump(c, 0x8dfd2bu); return;
}
__attribute__((noinline)) void fn_008dfd2b(X86 *RECOMP_CTX c) {
    {   /* 008dfd2b DEC dword ptr [ESI + 0x60] */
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
    if (!c->eflags_zf) { c->eip = 0x8dfd2eu; recomp_jump(c, 0x8dfd37u); return; }  /* 008dfd2e JNE 0x8dfd37 */
    c->eip = 0x8dfd2eu; recomp_jump(c, 0x8dfd30u); return;
}
__attribute__((noinline)) void fn_008dfd30(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008dfd30 MOV ECX,ESI */
    {   /* 008dfd32 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfd37u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8dfd32u; recomp_jump(c, 0x8dfd37u); return;
}
__attribute__((noinline)) void fn_008dfd37(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb51f10u);  /* 008dfd37 MOV ESI,dword ptr [0xb51f10] */
    {   /* 008dfd3d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008dfd3f MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8dfd43u; recomp_jump(c, 0x8dfd48u); return; }  /* 008dfd43 JE 0x8dfd48 */
    c->eip = 0x8dfd43u; recomp_jump(c, 0x8dfd45u); return;
}
__attribute__((noinline)) void fn_008dfd45(X86 *RECOMP_CTX c) {
    {   /* 008dfd45 INC dword ptr [ESI + 0x60] */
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
    c->eip = 0x8dfd45u; recomp_jump(c, 0x8dfd48u); return;
}
__attribute__((noinline)) void fn_008dfd48(X86 *RECOMP_CTX c) {
    {   /* 008dfd48 CMP dword ptr [ESI + 0x18],0x6 */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    if (!c->eflags_cf) { c->eip = 0x8dfd4cu; recomp_jump(c, 0x8dff89u); return; }  /* 008dfd4c JAE 0x8dff89 */
    c->eip = 0x8dfd4cu; recomp_jump(c, 0x8dfd52u); return;
}
__attribute__((noinline)) void fn_008dfd52(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 008dfd52 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 008dfd56 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfd57 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfd5cu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8dfd57u; recomp_jump(c, 0x8dfd5cu); return;
}
__attribute__((noinline)) void fn_008dfd5c(X86 *RECOMP_CTX c) {
    {   /* 008dfd5c ADD ESP,0x4 */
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
    {   /* 008dfd5f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008dfd60 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x3eu));  /* 008dfd64 MOV byte ptr [ESP + 0x28],0x3e */
    {   /* 008dfd69 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfd6eu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8dfd69u; recomp_jump(c, 0x8dfd6eu); return;
}
__attribute__((noinline)) void fn_008dfd6e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008dfd6e MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008dfd72 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008dfd74 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8dfd79u; recomp_jump(c, 0x8dfd91u); return; }  /* 008dfd79 JE 0x8dfd91 */
    c->eip = 0x8dfd79u; recomp_jump(c, 0x8dfd7bu); return;
}
__attribute__((noinline)) void fn_008dfd7b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008dfd7b MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008dfd7e MOV ECX,EAX */
    {   /* 008dfd80 ADD EAX,0x5c */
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
    {   /* 008dfd83 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008dfd84 MOV EDX,EDI */
    {   /* 008dfd86 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008dfd88 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8dfd8au; recomp_jump(c, 0x8dfd91u); return; }  /* 008dfd8a JNE 0x8dfd91 */
    c->eip = 0x8dfd8au; recomp_jump(c, 0x8dfd8cu); return;
}
__attribute__((noinline)) void fn_008dfd8c(X86 *RECOMP_CTX c) {
    {   /* 008dfd8c CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfd91u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8dfd8cu; recomp_jump(c, 0x8dfd91u); return;
}
__attribute__((noinline)) void fn_008dfd91(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008dfd91 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008dfd95 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfd97 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfd99 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfd9b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfd9c CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfda1u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8dfd9cu; recomp_jump(c, 0x8dfda1u); return;
}
__attribute__((noinline)) void fn_008dfda1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x14u));  /* 008dfda1 MOV EDX,dword ptr [ESI + 0x14] */
    {   /* 008dfda4 ADD ESP,0x10 */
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
    {   /* 008dfda7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfda8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dfda9 MOV ECX,ESI */
    {   /* 008dfdab CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfdb0u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8dfdabu; recomp_jump(c, 0x8dfdb0u); return;
}
__attribute__((noinline)) void fn_008dfdb0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 008dfdb0 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008dfdb4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfdb5 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfdbau);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8dfdb5u; recomp_jump(c, 0x8dfdbau); return;
}
__attribute__((noinline)) void fn_008dfdba(X86 *RECOMP_CTX c) {
    {   /* 008dfdba ADD ESP,0x4 */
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
    {   /* 008dfdbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008dfdbe LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x3fu));  /* 008dfdc2 MOV byte ptr [ESP + 0x28],0x3f */
    {   /* 008dfdc7 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfdccu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8dfdc7u; recomp_jump(c, 0x8dfdccu); return;
}
__attribute__((noinline)) void fn_008dfdcc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008dfdcc MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008dfdd0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008dfdd2 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8dfdd7u; recomp_jump(c, 0x8dfdefu); return; }  /* 008dfdd7 JE 0x8dfdef */
    c->eip = 0x8dfdd7u; recomp_jump(c, 0x8dfdd9u); return;
}
__attribute__((noinline)) void fn_008dfdd9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008dfdd9 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008dfddc MOV ECX,EAX */
    {   /* 008dfdde ADD EAX,0x5c */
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
    {   /* 008dfde1 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008dfde2 MOV EDX,EDI */
    {   /* 008dfde4 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008dfde6 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8dfde8u; recomp_jump(c, 0x8dfdefu); return; }  /* 008dfde8 JNE 0x8dfdef */
    c->eip = 0x8dfde8u; recomp_jump(c, 0x8dfdeau); return;
}
__attribute__((noinline)) void fn_008dfdea(X86 *RECOMP_CTX c) {
    {   /* 008dfdea CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfdefu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8dfdeau; recomp_jump(c, 0x8dfdefu); return;
}
__attribute__((noinline)) void fn_008dfdef(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008dfdef MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008dfdf3 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfdf5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfdf7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfdf9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfdfa CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfdffu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8dfdfau; recomp_jump(c, 0x8dfdffu); return;
}
__attribute__((noinline)) void fn_008dfdff(X86 *RECOMP_CTX c) {
    {   /* 008dfdff ADD ESP,0x10 */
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
    {   /* 008dfe02 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfe03 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dfe05 MOV ECX,ESI */
    {   /* 008dfe07 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfe0cu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8dfe07u; recomp_jump(c, 0x8dfe0cu); return;
}
__attribute__((noinline)) void fn_008dfe0c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 008dfe0c LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 008dfe10 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfe11 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfe16u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8dfe11u; recomp_jump(c, 0x8dfe16u); return;
}
__attribute__((noinline)) void fn_008dfe16(X86 *RECOMP_CTX c) {
    {   /* 008dfe16 ADD ESP,0x4 */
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
    {   /* 008dfe19 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008dfe1a LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x40u));  /* 008dfe1e MOV byte ptr [ESP + 0x28],0x40 */
    {   /* 008dfe23 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfe28u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8dfe23u; recomp_jump(c, 0x8dfe28u); return;
}
__attribute__((noinline)) void fn_008dfe28(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008dfe28 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008dfe2c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008dfe2e MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8dfe33u; recomp_jump(c, 0x8dfe4bu); return; }  /* 008dfe33 JE 0x8dfe4b */
    c->eip = 0x8dfe33u; recomp_jump(c, 0x8dfe35u); return;
}
__attribute__((noinline)) void fn_008dfe35(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008dfe35 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008dfe38 MOV ECX,EAX */
    {   /* 008dfe3a ADD EAX,0x5c */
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
    {   /* 008dfe3d DEC EDI */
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
    c->r[2] = c->r[7];  /* 008dfe3e MOV EDX,EDI */
    {   /* 008dfe40 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008dfe42 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8dfe44u; recomp_jump(c, 0x8dfe4bu); return; }  /* 008dfe44 JNE 0x8dfe4b */
    c->eip = 0x8dfe44u; recomp_jump(c, 0x8dfe46u); return;
}
__attribute__((noinline)) void fn_008dfe46(X86 *RECOMP_CTX c) {
    {   /* 008dfe46 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfe4bu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8dfe46u; recomp_jump(c, 0x8dfe4bu); return;
}
__attribute__((noinline)) void fn_008dfe4b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008dfe4b MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008dfe4f PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfe51 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfe53 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfe55 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfe56 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfe5bu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8dfe56u; recomp_jump(c, 0x8dfe5bu); return;
}
__attribute__((noinline)) void fn_008dfe5b(X86 *RECOMP_CTX c) {
    {   /* 008dfe5b ADD ESP,0x10 */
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
    {   /* 008dfe5e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfe5f PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dfe61 MOV ECX,ESI */
    {   /* 008dfe63 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfe68u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8dfe63u; recomp_jump(c, 0x8dfe68u); return;
}
__attribute__((noinline)) void fn_008dfe68(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 008dfe68 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 008dfe6c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfe6d CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfe72u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8dfe6du; recomp_jump(c, 0x8dfe72u); return;
}
__attribute__((noinline)) void fn_008dfe72(X86 *RECOMP_CTX c) {
    {   /* 008dfe72 ADD ESP,0x4 */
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
    {   /* 008dfe75 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008dfe76 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x41u));  /* 008dfe7a MOV byte ptr [ESP + 0x28],0x41 */
    {   /* 008dfe7f CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfe84u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8dfe7fu; recomp_jump(c, 0x8dfe84u); return;
}
__attribute__((noinline)) void fn_008dfe84(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008dfe84 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008dfe88 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008dfe8a MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8dfe8fu; recomp_jump(c, 0x8dfea7u); return; }  /* 008dfe8f JE 0x8dfea7 */
    c->eip = 0x8dfe8fu; recomp_jump(c, 0x8dfe91u); return;
}
__attribute__((noinline)) void fn_008dfe91(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008dfe91 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008dfe94 MOV ECX,EAX */
    {   /* 008dfe96 ADD EAX,0x5c */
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
    {   /* 008dfe99 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008dfe9a MOV EDX,EDI */
    {   /* 008dfe9c TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008dfe9e MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8dfea0u; recomp_jump(c, 0x8dfea7u); return; }  /* 008dfea0 JNE 0x8dfea7 */
    c->eip = 0x8dfea0u; recomp_jump(c, 0x8dfea2u); return;
}
__attribute__((noinline)) void fn_008dfea2(X86 *RECOMP_CTX c) {
    {   /* 008dfea2 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfea7u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8dfea2u; recomp_jump(c, 0x8dfea7u); return;
}
__attribute__((noinline)) void fn_008dfea7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f420u);  /* 008dfea7 MOV EAX,dword ptr [0xb4f420] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008dfeac MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008dfeb0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008dfeb1 MOV ECX,EDI */
    {   /* 008dfeb3 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfeb8u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8dfeb3u; recomp_jump(c, 0x8dfeb8u); return;
}
__attribute__((noinline)) void fn_008dfeb8(X86 *RECOMP_CTX c) {
    {   /* 008dfeb8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfeba PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfebc PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfebe PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfebf CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfec4u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8dfebfu; recomp_jump(c, 0x8dfec4u); return;
}
__attribute__((noinline)) void fn_008dfec4(X86 *RECOMP_CTX c) {
    {   /* 008dfec4 ADD ESP,0x10 */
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
    {   /* 008dfec7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfec8 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dfeca MOV ECX,ESI */
    {   /* 008dfecc CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfed1u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8dfeccu; recomp_jump(c, 0x8dfed1u); return;
}
__attribute__((noinline)) void fn_008dfed1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 008dfed1 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 008dfed5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfed6 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfedbu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8dfed6u; recomp_jump(c, 0x8dfedbu); return;
}
__attribute__((noinline)) void fn_008dfedb(X86 *RECOMP_CTX c) {
    {   /* 008dfedb ADD ESP,0x4 */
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
    {   /* 008dfede PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008dfedf LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x42u));  /* 008dfee3 MOV byte ptr [ESP + 0x28],0x42 */
    {   /* 008dfee8 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfeedu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8dfee8u; recomp_jump(c, 0x8dfeedu); return;
}
__attribute__((noinline)) void fn_008dfeed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008dfeed MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008dfef1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008dfef3 MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8dfef8u; recomp_jump(c, 0x8dff10u); return; }  /* 008dfef8 JE 0x8dff10 */
    c->eip = 0x8dfef8u; recomp_jump(c, 0x8dfefau); return;
}
__attribute__((noinline)) void fn_008dfefa(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008dfefa MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008dfefd MOV ECX,EAX */
    {   /* 008dfeff ADD EAX,0x5c */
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
    {   /* 008dff02 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008dff03 MOV EDX,EDI */
    {   /* 008dff05 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008dff07 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8dff09u; recomp_jump(c, 0x8dff10u); return; }  /* 008dff09 JNE 0x8dff10 */
    c->eip = 0x8dff09u; recomp_jump(c, 0x8dff0bu); return;
}
__attribute__((noinline)) void fn_008dff0b(X86 *RECOMP_CTX c) {
    {   /* 008dff0b CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dff10u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8dff0bu; recomp_jump(c, 0x8dff10u); return;
}
__attribute__((noinline)) void fn_008dff10(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008dff10 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008dff14 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dff16 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dff18 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dff1a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dff1b CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dff20u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8dff1bu; recomp_jump(c, 0x8dff20u); return;
}
__attribute__((noinline)) void fn_008dff20(X86 *RECOMP_CTX c) {
    {   /* 008dff20 ADD ESP,0x10 */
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
    {   /* 008dff23 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dff24 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dff26 MOV ECX,ESI */
    {   /* 008dff28 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dff2du);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8dff28u; recomp_jump(c, 0x8dff2du); return;
}
__attribute__((noinline)) void fn_008dff2d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 008dff2d LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 008dff31 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dff32 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dff37u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8dff32u; recomp_jump(c, 0x8dff37u); return;
}
__attribute__((noinline)) void fn_008dff37(X86 *RECOMP_CTX c) {
    {   /* 008dff37 ADD ESP,0x4 */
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
    {   /* 008dff3a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008dff3b LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x43u));  /* 008dff3f MOV byte ptr [ESP + 0x28],0x43 */
    {   /* 008dff44 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dff49u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8dff44u; recomp_jump(c, 0x8dff49u); return;
}
__attribute__((noinline)) void fn_008dff49(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008dff49 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008dff4d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 008dff4f MOV byte ptr [ESP + 0x24],0x1 */
    if (c->eflags_zf) { c->eip = 0x8dff54u; recomp_jump(c, 0x8dff6cu); return; }  /* 008dff54 JE 0x8dff6c */
    c->eip = 0x8dff54u; recomp_jump(c, 0x8dff56u); return;
}
__attribute__((noinline)) void fn_008dff56(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008dff56 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008dff59 MOV ECX,EAX */
    {   /* 008dff5b ADD EAX,0x5c */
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
    {   /* 008dff5e DEC EDI */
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
    c->r[2] = c->r[7];  /* 008dff5f MOV EDX,EDI */
    {   /* 008dff61 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008dff63 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8dff65u; recomp_jump(c, 0x8dff6cu); return; }  /* 008dff65 JNE 0x8dff6c */
    c->eip = 0x8dff65u; recomp_jump(c, 0x8dff67u); return;
}
__attribute__((noinline)) void fn_008dff67(X86 *RECOMP_CTX c) {
    {   /* 008dff67 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dff6cu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8dff67u; recomp_jump(c, 0x8dff6cu); return;
}
__attribute__((noinline)) void fn_008dff6c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008dff6c MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008dff70 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dff72 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dff74 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dff76 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dff77 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dff7cu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8dff77u; recomp_jump(c, 0x8dff7cu); return;
}
__attribute__((noinline)) void fn_008dff7c(X86 *RECOMP_CTX c) {
    {   /* 008dff7c ADD ESP,0x10 */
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
    {   /* 008dff7f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dff80 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dff82 MOV ECX,ESI */
    {   /* 008dff84 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dff89u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8dff84u; recomp_jump(c, 0x8dff89u); return;
}
__attribute__((noinline)) void fn_008dff89(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51694u);  /* 008dff89 MOV EAX,dword ptr [0xb51694] */
    {   /* 008dff8e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dff8f MOV ECX,ESI */
    {   /* 008dff91 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dff96u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8dff91u; recomp_jump(c, 0x8dff96u); return;
}
__attribute__((noinline)) void fn_008dff96(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb51918u);  /* 008dff96 MOV ECX,dword ptr [0xb51918] */
    {   /* 008dff9c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008dff9d MOV ECX,ESI */
    {   /* 008dff9f CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dffa4u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8dff9fu; recomp_jump(c, 0x8dffa4u); return;
}
__attribute__((noinline)) void fn_008dffa4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008dffa4 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008dffa7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8dffa9u; recomp_jump(c, 0x8dffb3u); return; }  /* 008dffa9 JNE 0x8dffb3 */
    c->eip = 0x8dffa9u; recomp_jump(c, 0x8dffabu); return;
}
__attribute__((noinline)) void fn_008dffab(X86 *RECOMP_CTX c) {
    {   /* 008dffab CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dffb0u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8dffabu; recomp_jump(c, 0x8dffb0u); return;
}
__attribute__((noinline)) void fn_008dffb0(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008dffb0 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8dffb0u; recomp_jump(c, 0x8dffb3u); return;
}
__attribute__((noinline)) void fn_008dffb3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008dffb3 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008dffb6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dffb8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dffba PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dffbc CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dffc1u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8dffbcu; recomp_jump(c, 0x8dffc1u); return;
}
__attribute__((noinline)) void fn_008dffc1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008dffc1 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008dffc4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8dffc6u; recomp_jump(c, 0x8dffd0u); return; }  /* 008dffc6 JNE 0x8dffd0 */
    c->eip = 0x8dffc6u; recomp_jump(c, 0x8dffc8u); return;
}
__attribute__((noinline)) void fn_008dffc8(X86 *RECOMP_CTX c) {
    {   /* 008dffc8 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dffcdu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8dffc8u; recomp_jump(c, 0x8dffcdu); return;
}
__attribute__((noinline)) void fn_008dffcd(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008dffcd MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8dffcdu; recomp_jump(c, 0x8dffd0u); return;
}
__attribute__((noinline)) void fn_008dffd0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008dffd0 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008dffd3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dffd5 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dffd7 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dffd9 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dffdeu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8dffd9u; recomp_jump(c, 0x8dffdeu); return;
}
__attribute__((noinline)) void fn_008dffde(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008dffde MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008dffe1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8dffe3u; recomp_jump(c, 0x8dffedu); return; }  /* 008dffe3 JNE 0x8dffed */
    c->eip = 0x8dffe3u; recomp_jump(c, 0x8dffe5u); return;
}
__attribute__((noinline)) void fn_008dffe5(X86 *RECOMP_CTX c) {
    {   /* 008dffe5 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dffeau);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8dffe5u; recomp_jump(c, 0x8dffeau); return;
}
__attribute__((noinline)) void fn_008dffea(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008dffea MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8dffeau; recomp_jump(c, 0x8dffedu); return;
}
__attribute__((noinline)) void fn_008dffed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008dffed MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008dfff0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfff2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfff4 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008dfff6 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8dfffbu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8dfff6u; recomp_jump(c, 0x8dfffbu); return;
}
__attribute__((noinline)) void fn_008dfffb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008dfffb MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008dfffe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8e0000u; recomp_jump(c, 0x8e000au); return; }  /* 008e0000 JNE 0x8e000a */
    c->eip = 0x8e0000u; recomp_jump(c, 0x8e0002u); return;
}
bool unit_008df7f7(X86* c, uint32_t va) {
    switch (va) {
    case 0x8df7f7: fn_008df7f7(c); return true;
    case 0x8df804: fn_008df804(c); return true;
    case 0x8df815: fn_008df815(c); return true;
    case 0x8df81a: fn_008df81a(c); return true;
    case 0x8df82a: fn_008df82a(c); return true;
    case 0x8df837: fn_008df837(c); return true;
    case 0x8df841: fn_008df841(c); return true;
    case 0x8df853: fn_008df853(c); return true;
    case 0x8df860: fn_008df860(c); return true;
    case 0x8df871: fn_008df871(c); return true;
    case 0x8df876: fn_008df876(c); return true;
    case 0x8df886: fn_008df886(c); return true;
    case 0x8df893: fn_008df893(c); return true;
    case 0x8df8a1: fn_008df8a1(c); return true;
    case 0x8df8af: fn_008df8af(c); return true;
    case 0x8df8b6: fn_008df8b6(c); return true;
    case 0x8df8bb: fn_008df8bb(c); return true;
    case 0x8df8be: fn_008df8be(c); return true;
    case 0x8df8cc: fn_008df8cc(c); return true;
    case 0x8df8d3: fn_008df8d3(c); return true;
    case 0x8df8d8: fn_008df8d8(c); return true;
    case 0x8df8db: fn_008df8db(c); return true;
    case 0x8df8e9: fn_008df8e9(c); return true;
    case 0x8df8f0: fn_008df8f0(c); return true;
    case 0x8df8f5: fn_008df8f5(c); return true;
    case 0x8df8f8: fn_008df8f8(c); return true;
    case 0x8df906: fn_008df906(c); return true;
    case 0x8df90d: fn_008df90d(c); return true;
    case 0x8df912: fn_008df912(c); return true;
    case 0x8df915: fn_008df915(c); return true;
    case 0x8df923: fn_008df923(c); return true;
    case 0x8df92a: fn_008df92a(c); return true;
    case 0x8df92f: fn_008df92f(c); return true;
    case 0x8df932: fn_008df932(c); return true;
    case 0x8df940: fn_008df940(c); return true;
    case 0x8df947: fn_008df947(c); return true;
    case 0x8df94c: fn_008df94c(c); return true;
    case 0x8df94f: fn_008df94f(c); return true;
    case 0x8df95d: fn_008df95d(c); return true;
    case 0x8df964: fn_008df964(c); return true;
    case 0x8df969: fn_008df969(c); return true;
    case 0x8df96c: fn_008df96c(c); return true;
    case 0x8df97a: fn_008df97a(c); return true;
    case 0x8df981: fn_008df981(c); return true;
    case 0x8df986: fn_008df986(c); return true;
    case 0x8df989: fn_008df989(c); return true;
    case 0x8df997: fn_008df997(c); return true;
    case 0x8df9b5: fn_008df9b5(c); return true;
    case 0x8df9ba: fn_008df9ba(c); return true;
    case 0x8df9c1: fn_008df9c1(c); return true;
    case 0x8df9cf: fn_008df9cf(c); return true;
    case 0x8df9d2: fn_008df9d2(c); return true;
    case 0x8df9dc: fn_008df9dc(c); return true;
    case 0x8df9e6: fn_008df9e6(c); return true;
    case 0x8df9f8: fn_008df9f8(c); return true;
    case 0x8dfa05: fn_008dfa05(c); return true;
    case 0x8dfa16: fn_008dfa16(c); return true;
    case 0x8dfa1b: fn_008dfa1b(c); return true;
    case 0x8dfa2b: fn_008dfa2b(c); return true;
    case 0x8dfa3a: fn_008dfa3a(c); return true;
    case 0x8dfa44: fn_008dfa44(c); return true;
    case 0x8dfa56: fn_008dfa56(c); return true;
    case 0x8dfa63: fn_008dfa63(c); return true;
    case 0x8dfa74: fn_008dfa74(c); return true;
    case 0x8dfa79: fn_008dfa79(c); return true;
    case 0x8dfa89: fn_008dfa89(c); return true;
    case 0x8dfa96: fn_008dfa96(c); return true;
    case 0x8dfaa0: fn_008dfaa0(c); return true;
    case 0x8dfab2: fn_008dfab2(c); return true;
    case 0x8dfabf: fn_008dfabf(c); return true;
    case 0x8dfad0: fn_008dfad0(c); return true;
    case 0x8dfad5: fn_008dfad5(c); return true;
    case 0x8dfae5: fn_008dfae5(c); return true;
    case 0x8dfaf2: fn_008dfaf2(c); return true;
    case 0x8dfafc: fn_008dfafc(c); return true;
    case 0x8dfb0e: fn_008dfb0e(c); return true;
    case 0x8dfb1b: fn_008dfb1b(c); return true;
    case 0x8dfb2c: fn_008dfb2c(c); return true;
    case 0x8dfb31: fn_008dfb31(c); return true;
    case 0x8dfb43: fn_008dfb43(c); return true;
    case 0x8dfb4f: fn_008dfb4f(c); return true;
    case 0x8dfb5c: fn_008dfb5c(c); return true;
    case 0x8dfb66: fn_008dfb66(c); return true;
    case 0x8dfb78: fn_008dfb78(c); return true;
    case 0x8dfb85: fn_008dfb85(c); return true;
    case 0x8dfb96: fn_008dfb96(c); return true;
    case 0x8dfb9b: fn_008dfb9b(c); return true;
    case 0x8dfbab: fn_008dfbab(c); return true;
    case 0x8dfbb8: fn_008dfbb8(c); return true;
    case 0x8dfbc2: fn_008dfbc2(c); return true;
    case 0x8dfbd4: fn_008dfbd4(c); return true;
    case 0x8dfbe1: fn_008dfbe1(c); return true;
    case 0x8dfbf2: fn_008dfbf2(c); return true;
    case 0x8dfbf7: fn_008dfbf7(c); return true;
    case 0x8dfc07: fn_008dfc07(c); return true;
    case 0x8dfc14: fn_008dfc14(c); return true;
    case 0x8dfc22: fn_008dfc22(c); return true;
    case 0x8dfc2f: fn_008dfc2f(c); return true;
    case 0x8dfc36: fn_008dfc36(c); return true;
    case 0x8dfc3b: fn_008dfc3b(c); return true;
    case 0x8dfc3e: fn_008dfc3e(c); return true;
    case 0x8dfc4c: fn_008dfc4c(c); return true;
    case 0x8dfc53: fn_008dfc53(c); return true;
    case 0x8dfc58: fn_008dfc58(c); return true;
    case 0x8dfc5b: fn_008dfc5b(c); return true;
    case 0x8dfc69: fn_008dfc69(c); return true;
    case 0x8dfc70: fn_008dfc70(c); return true;
    case 0x8dfc75: fn_008dfc75(c); return true;
    case 0x8dfc78: fn_008dfc78(c); return true;
    case 0x8dfc86: fn_008dfc86(c); return true;
    case 0x8dfc8d: fn_008dfc8d(c); return true;
    case 0x8dfc92: fn_008dfc92(c); return true;
    case 0x8dfc95: fn_008dfc95(c); return true;
    case 0x8dfca3: fn_008dfca3(c); return true;
    case 0x8dfcaa: fn_008dfcaa(c); return true;
    case 0x8dfcaf: fn_008dfcaf(c); return true;
    case 0x8dfcb2: fn_008dfcb2(c); return true;
    case 0x8dfcc0: fn_008dfcc0(c); return true;
    case 0x8dfcc7: fn_008dfcc7(c); return true;
    case 0x8dfccc: fn_008dfccc(c); return true;
    case 0x8dfccf: fn_008dfccf(c); return true;
    case 0x8dfcdd: fn_008dfcdd(c); return true;
    case 0x8dfce4: fn_008dfce4(c); return true;
    case 0x8dfce9: fn_008dfce9(c); return true;
    case 0x8dfcec: fn_008dfcec(c); return true;
    case 0x8dfcfa: fn_008dfcfa(c); return true;
    case 0x8dfd01: fn_008dfd01(c); return true;
    case 0x8dfd06: fn_008dfd06(c); return true;
    case 0x8dfd09: fn_008dfd09(c); return true;
    case 0x8dfd17: fn_008dfd17(c); return true;
    case 0x8dfd2b: fn_008dfd2b(c); return true;
    case 0x8dfd30: fn_008dfd30(c); return true;
    case 0x8dfd37: fn_008dfd37(c); return true;
    case 0x8dfd45: fn_008dfd45(c); return true;
    case 0x8dfd48: fn_008dfd48(c); return true;
    case 0x8dfd52: fn_008dfd52(c); return true;
    case 0x8dfd5c: fn_008dfd5c(c); return true;
    case 0x8dfd6e: fn_008dfd6e(c); return true;
    case 0x8dfd7b: fn_008dfd7b(c); return true;
    case 0x8dfd8c: fn_008dfd8c(c); return true;
    case 0x8dfd91: fn_008dfd91(c); return true;
    case 0x8dfda1: fn_008dfda1(c); return true;
    case 0x8dfdb0: fn_008dfdb0(c); return true;
    case 0x8dfdba: fn_008dfdba(c); return true;
    case 0x8dfdcc: fn_008dfdcc(c); return true;
    case 0x8dfdd9: fn_008dfdd9(c); return true;
    case 0x8dfdea: fn_008dfdea(c); return true;
    case 0x8dfdef: fn_008dfdef(c); return true;
    case 0x8dfdff: fn_008dfdff(c); return true;
    case 0x8dfe0c: fn_008dfe0c(c); return true;
    case 0x8dfe16: fn_008dfe16(c); return true;
    case 0x8dfe28: fn_008dfe28(c); return true;
    case 0x8dfe35: fn_008dfe35(c); return true;
    case 0x8dfe46: fn_008dfe46(c); return true;
    case 0x8dfe4b: fn_008dfe4b(c); return true;
    case 0x8dfe5b: fn_008dfe5b(c); return true;
    case 0x8dfe68: fn_008dfe68(c); return true;
    case 0x8dfe72: fn_008dfe72(c); return true;
    case 0x8dfe84: fn_008dfe84(c); return true;
    case 0x8dfe91: fn_008dfe91(c); return true;
    case 0x8dfea2: fn_008dfea2(c); return true;
    case 0x8dfea7: fn_008dfea7(c); return true;
    case 0x8dfeb8: fn_008dfeb8(c); return true;
    case 0x8dfec4: fn_008dfec4(c); return true;
    case 0x8dfed1: fn_008dfed1(c); return true;
    case 0x8dfedb: fn_008dfedb(c); return true;
    case 0x8dfeed: fn_008dfeed(c); return true;
    case 0x8dfefa: fn_008dfefa(c); return true;
    case 0x8dff0b: fn_008dff0b(c); return true;
    case 0x8dff10: fn_008dff10(c); return true;
    case 0x8dff20: fn_008dff20(c); return true;
    case 0x8dff2d: fn_008dff2d(c); return true;
    case 0x8dff37: fn_008dff37(c); return true;
    case 0x8dff49: fn_008dff49(c); return true;
    case 0x8dff56: fn_008dff56(c); return true;
    case 0x8dff67: fn_008dff67(c); return true;
    case 0x8dff6c: fn_008dff6c(c); return true;
    case 0x8dff7c: fn_008dff7c(c); return true;
    case 0x8dff89: fn_008dff89(c); return true;
    case 0x8dff96: fn_008dff96(c); return true;
    case 0x8dffa4: fn_008dffa4(c); return true;
    case 0x8dffab: fn_008dffab(c); return true;
    case 0x8dffb0: fn_008dffb0(c); return true;
    case 0x8dffb3: fn_008dffb3(c); return true;
    case 0x8dffc1: fn_008dffc1(c); return true;
    case 0x8dffc8: fn_008dffc8(c); return true;
    case 0x8dffcd: fn_008dffcd(c); return true;
    case 0x8dffd0: fn_008dffd0(c); return true;
    case 0x8dffde: fn_008dffde(c); return true;
    case 0x8dffe5: fn_008dffe5(c); return true;
    case 0x8dffea: fn_008dffea(c); return true;
    case 0x8dffed: fn_008dffed(c); return true;
    case 0x8dfffb: fn_008dfffb(c); return true;
    default: return false;
    }
}
