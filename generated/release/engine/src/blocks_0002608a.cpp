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
__attribute__((noinline)) void fn_0042608a(X86 *RECOMP_CTX c) {
    {   /* 0042608a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42608cu; recomp_jump(c, 0x4260b6u); return; }  /* 0042608c JE 0x4260b6 */
    c->eip = 0x42608cu; recomp_jump(c, 0x42608eu); return;
}
__attribute__((noinline)) void fn_0042608e(X86 *RECOMP_CTX c) {
    {   /* 0042608e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426090 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426095 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042609a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042609c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042609d CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4260a2u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x42609du; recomp_jump(c, 0x4260a2u); return;
}
__attribute__((noinline)) void fn_004260a2(X86 *RECOMP_CTX c) {
    {   /* 004260a2 ADD ESP,0x4 */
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
    {   /* 004260a5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004260a6 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4260abu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4260a6u; recomp_jump(c, 0x4260abu); return;
}
__attribute__((noinline)) void fn_004260ab(X86 *RECOMP_CTX c) {
    {   /* 004260ab ADD ESP,0x14 */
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
    {   /* 004260ae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004260af MOV ECX,ESI */
    {   /* 004260b1 CALL 0x61bb00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4260b6u);
        recomp_call(c, 0x61bb00u);
    }
    c->eip = 0x4260b1u; recomp_jump(c, 0x4260b6u); return;
}
__attribute__((noinline)) void fn_004260b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004260b6 MOV EAX,dword ptr [EDI] */
    {   /* 004260b8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004260ba MOV ECX,EDI */
    {   /* 004260bc CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4260bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4260bcu; recomp_jump(c, 0x4260bfu); return;
}
__attribute__((noinline)) void fn_004260bf(X86 *RECOMP_CTX c) {
    {   /* 004260bf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004260c0 CALL 0x677bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4260c5u);
        recomp_call(c, 0x677bd0u);
    }
    c->eip = 0x4260c0u; recomp_jump(c, 0x4260c5u); return;
}
__attribute__((noinline)) void fn_004260c5(X86 *RECOMP_CTX c) {
    {   /* 004260c5 ADD ESP,0x8 */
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
    c->eip = 0x4260c5u; recomp_jump(c, 0x4260c8u); return;
}
__attribute__((noinline)) void fn_004260c8(X86 *RECOMP_CTX c) {
    {   /* 004260c8 TEST dword ptr [ESP + 0x20],0x100000 */
        uint32_t r_ = (rd32((c->r[4] + 0x20u)) & 0x100000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4260d0u; recomp_jump(c, 0x4260efu); return; }  /* 004260d0 JE 0x4260ef */
    c->eip = 0x4260d0u; recomp_jump(c, 0x4260d2u); return;
}
__attribute__((noinline)) void fn_004260d2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004260d2 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 004260d6 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004260d8 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4260ddu);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x4260d8u; recomp_jump(c, 0x4260ddu); return;
}
__attribute__((noinline)) void fn_004260dd(X86 *RECOMP_CTX c) {
    {   /* 004260dd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4260dfu; recomp_jump(c, 0x4260e6u); return; }  /* 004260df JE 0x4260e6 */
    c->eip = 0x4260dfu; recomp_jump(c, 0x4260e1u); return;
}
__attribute__((noinline)) void fn_004260e1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 004260e1 MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = 0x4260e4u; recomp_jump(c, 0x4260e8u); return;  /* 004260e4 JMP 0x4260e8 */
}
__attribute__((noinline)) void fn_004260e6(X86 *RECOMP_CTX c) {
    {   /* 004260e6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4260e6u; recomp_jump(c, 0x4260e8u); return;
}
__attribute__((noinline)) void fn_004260e8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004260e8 MOV ECX,EAX */
    {   /* 004260ea CALL 0x42a180 */
        c->r[4] -= 4; wr32(c->r[4], 0x4260efu);
        recomp_call(c, 0x42a180u);
    }
    c->eip = 0x4260eau; recomp_jump(c, 0x4260efu); return;
}
__attribute__((noinline)) void fn_004260ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 004260ef MOV ECX,dword ptr [0xad7800] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x80u))) & 0xffu);  /* 004260f5 MOV AL,byte ptr [ECX + 0x80] */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x46u) & 0xffu);  /* 004260fb MOV BL,0x46 */
    {   /* 004260fd CMP AL,BL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4260ffu; recomp_jump(c, 0x4261bcu); return; }  /* 004260ff JAE 0x4261bc */
    c->eip = 0x4260ffu; recomp_jump(c, 0x426105u); return;
}
__attribute__((noinline)) void fn_00426105(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00426105 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00426109 PUSH 0x42 */
        uint32_t v_ = 0x42u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042610b XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042610d CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x426112u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x42610du; recomp_jump(c, 0x426112u); return;
}
__attribute__((noinline)) void fn_00426112(X86 *RECOMP_CTX c) {
    {   /* 00426112 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426114u; recomp_jump(c, 0x426119u); return; }  /* 00426114 JE 0x426119 */
    c->eip = 0x426114u; recomp_jump(c, 0x426116u); return;
}
__attribute__((noinline)) void fn_00426116(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[0] + 0xcu);  /* 00426116 LEA ESI,dword ptr [EAX + 0xc] */
    c->eip = 0x426116u; recomp_jump(c, 0x426119u); return;
}
__attribute__((noinline)) void fn_00426119(X86 *RECOMP_CTX c) {
    {   /* 00426119 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042611b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42611du; recomp_jump(c, 0x4261bcu); return; }  /* 0042611d JE 0x4261bc */
    c->eip = 0x42611du; recomp_jump(c, 0x426123u); return;
}
__attribute__((noinline)) void fn_00426123(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00426123 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 00426126 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x426128u; recomp_jump(c, 0x426133u); return; }  /* 00426128 JNE 0x426133 */
    c->eip = 0x426128u; recomp_jump(c, 0x42612au); return;
}
__attribute__((noinline)) void fn_0042612a(X86 *RECOMP_CTX c) {
    {   /* 0042612a CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x42612du; recomp_jump(c, 0x4261bcu); return; }  /* 0042612d JE 0x4261bc */
    c->eip = 0x42612du; recomp_jump(c, 0x426133u); return;
}
__attribute__((noinline)) void fn_00426133(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00426133 MOV EAX,dword ptr [ESI] */
    {   /* 00426135 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 00426137 MOV EDI,EAX */
    if (c->eflags_zf) { c->eip = 0x426139u; recomp_jump(c, 0x42615fu); return; }  /* 00426139 JE 0x42615f */
    c->eip = 0x426139u; recomp_jump(c, 0x42613bu); return;
}
__attribute__((noinline)) void fn_0042613b(X86 *RECOMP_CTX c) {
    {   /* 0042613b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042613d PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426142 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426147 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426149 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042614a CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x42614fu);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x42614au; recomp_jump(c, 0x42614fu); return;
}
__attribute__((noinline)) void fn_0042614f(X86 *RECOMP_CTX c) {
    {   /* 0042614f ADD ESP,0x4 */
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
    {   /* 00426152 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426153 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x426158u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x426153u; recomp_jump(c, 0x426158u); return;
}
__attribute__((noinline)) void fn_00426158(X86 *RECOMP_CTX c) {
    {   /* 00426158 ADD ESP,0x14 */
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
    {   /* 0042615b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42615du; recomp_jump(c, 0x4261a0u); return; }  /* 0042615d JNE 0x4261a0 */
    c->eip = 0x42615du; recomp_jump(c, 0x42615fu); return;
}
__attribute__((noinline)) void fn_0042615f(X86 *RECOMP_CTX c) {
    {   /* 0042615f TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x426161u; recomp_jump(c, 0x426193u); return; }  /* 00426161 JNE 0x426193 */
    c->eip = 0x426161u; recomp_jump(c, 0x426163u); return;
}
__attribute__((noinline)) void fn_00426163(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00426163 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 00426166 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426168u; recomp_jump(c, 0x42617fu); return; }  /* 00426168 JE 0x42617f */
    c->eip = 0x426168u; recomp_jump(c, 0x42616au); return;
}
__attribute__((noinline)) void fn_0042616a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0042616a MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0042616d MOV dword ptr [ESI + 0x4],EDX */
    c->r[1] = rd32(c->r[0]);  /* 00426170 MOV ECX,dword ptr [EAX] */
    {   /* 00426172 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 00426173 MOV dword ptr [ESI],ECX */
    {   /* 00426175 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42617au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x426175u; recomp_jump(c, 0x42617au); return;
}
__attribute__((noinline)) void fn_0042617a(X86 *RECOMP_CTX c) {
    {   /* 0042617a ADD ESP,0x4 */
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
    c->eip = 0x42617du; recomp_jump(c, 0x426185u); return;  /* 0042617d JMP 0x426185 */
}
__attribute__((noinline)) void fn_0042617f(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 0042617f MOV dword ptr [ESI],0x0 */
    c->eip = 0x42617fu; recomp_jump(c, 0x426185u); return;
}
__attribute__((noinline)) void fn_00426185(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00426185 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 00426188 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42618au; recomp_jump(c, 0x4261b4u); return; }  /* 0042618a JNE 0x4261b4 */
    c->eip = 0x42618au; recomp_jump(c, 0x42618cu); return;
}
__attribute__((noinline)) void fn_0042618c(X86 *RECOMP_CTX c) {
    {   /* 0042618c CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x42618fu; recomp_jump(c, 0x4261bcu); return; }  /* 0042618f JE 0x4261bc */
    c->eip = 0x42618fu; recomp_jump(c, 0x426191u); return;
}
__attribute__((noinline)) void fn_00426191(X86 *RECOMP_CTX c) {
    c->eip = 0x426191u; recomp_jump(c, 0x4261b4u); return;  /* 00426191 JMP 0x4261b4 */
}
__attribute__((noinline)) void fn_00426193(X86 *RECOMP_CTX c) {
    {   /* 00426193 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00426194 MOV ECX,EBP */
    {   /* 00426196 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x42619bu);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x426196u; recomp_jump(c, 0x42619bu); return;
}
__attribute__((noinline)) void fn_0042619b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x4u));  /* 0042619b MOV ESI,dword ptr [EBP + 0x4] */
    c->eip = 0x42619eu; recomp_jump(c, 0x4261b4u); return;  /* 0042619e JMP 0x4261b4 */
}
__attribute__((noinline)) void fn_004261a0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 004261a0 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 004261a4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x44u);  /* 004261a5 LEA ECX,dword ptr [EAX + 0x44] */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 004261a8 MOV dword ptr [ESI],EAX */
    {   /* 004261aa CALL 0x41eb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x4261afu);
        recomp_call(c, 0x41eb80u);
    }
    c->eip = 0x4261aau; recomp_jump(c, 0x4261afu); return;
}
__attribute__((noinline)) void fn_004261af(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[6];  /* 004261af MOV EBP,ESI */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 004261b1 MOV ESI,dword ptr [ESI + 0x4] */
    c->eip = 0x4261b1u; recomp_jump(c, 0x4261b4u); return;
}
__attribute__((noinline)) void fn_004261b4(X86 *RECOMP_CTX c) {
    {   /* 004261b4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4261b6u; recomp_jump(c, 0x426123u); return; }  /* 004261b6 JNE 0x426123 */
    c->eip = 0x4261b6u; recomp_jump(c, 0x4261bcu); return;
}
__attribute__((noinline)) void fn_004261bc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 004261bc MOV EAX,dword ptr [0xad7800] */
    {   /* 004261c1 CMP byte ptr [EAX + 0x80],BL */
        uint32_t ad_ = (c->r[0] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 004261c7 MOV EBP,dword ptr [ESP + 0x14] */
    if (c->eflags_cf) { c->eip = 0x4261cbu; recomp_jump(c, 0x42621cu); return; }  /* 004261cb JB 0x42621c */
    c->eip = 0x4261cbu; recomp_jump(c, 0x4261cdu); return;
}
__attribute__((noinline)) void fn_004261cd(X86 *RECOMP_CTX c) {
    {   /* 004261cd PUSH 0x41 */
        uint32_t v_ = 0x41u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004261cf MOV ECX,EBP */
    {   /* 004261d1 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4261d6u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x4261d1u; recomp_jump(c, 0x4261d6u); return;
}
__attribute__((noinline)) void fn_004261d6(X86 *RECOMP_CTX c) {
    {   /* 004261d6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4261d8u; recomp_jump(c, 0x42621cu); return; }  /* 004261d8 JE 0x42621c */
    c->eip = 0x4261d8u; recomp_jump(c, 0x4261dau); return;
}
__attribute__((noinline)) void fn_004261da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 004261da MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 004261dd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4261dfu; recomp_jump(c, 0x42621cu); return; }  /* 004261df JE 0x42621c */
    c->eip = 0x4261dfu; recomp_jump(c, 0x4261e1u); return;
}
__attribute__((noinline)) void fn_004261e1(X86 *RECOMP_CTX c) {
    {   /* 004261e1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004261e3 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004261e8 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004261ed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004261ef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004261f0 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4261f5u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4261f0u; recomp_jump(c, 0x4261f5u); return;
}
__attribute__((noinline)) void fn_004261f5(X86 *RECOMP_CTX c) {
    {   /* 004261f5 ADD ESP,0x4 */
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
    {   /* 004261f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004261f9 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4261feu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4261f9u; recomp_jump(c, 0x4261feu); return;
}
__attribute__((noinline)) void fn_004261fe(X86 *RECOMP_CTX c) {
    {   /* 004261fe ADD ESP,0x14 */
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
    c->r[6] = c->r[0];  /* 00426201 MOV ESI,EAX */
    {   /* 00426203 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00426204 MOV ECX,EBP */
    {   /* 00426206 CALL 0x41eb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x42620bu);
        recomp_call(c, 0x41eb80u);
    }
    c->eip = 0x426206u; recomp_jump(c, 0x42620bu); return;
}
__attribute__((noinline)) void fn_0042620b(X86 *RECOMP_CTX c) {
    {   /* 0042620b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42620du; recomp_jump(c, 0x42621cu); return; }  /* 0042620d JE 0x42621c */
    c->eip = 0x42620du; recomp_jump(c, 0x42620fu); return;
}
__attribute__((noinline)) void fn_0042620f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0042620f MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 00426213 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 00426214 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 00426217 CALL 0x424480 */
        c->r[4] -= 4; wr32(c->r[4], 0x42621cu);
        recomp_call(c, 0x424480u);
    }
    c->eip = 0x426217u; recomp_jump(c, 0x42621cu); return;
}
__attribute__((noinline)) void fn_0042621c(X86 *RECOMP_CTX c) {
    {   /* 0042621c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042621e PUSH 0xab0090 */
        uint32_t v_ = 0xab0090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426223 PUSH 0xaafe68 */
        uint32_t v_ = 0xaafe68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426228 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042622a PUSH 0x4e */
        uint32_t v_ = 0x4eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0042622c MOV ECX,EBP */
    {   /* 0042622e CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x426233u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x42622eu; recomp_jump(c, 0x426233u); return;
}
__attribute__((noinline)) void fn_00426233(X86 *RECOMP_CTX c) {
    {   /* 00426233 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426234 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x426239u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x426234u; recomp_jump(c, 0x426239u); return;
}
__attribute__((noinline)) void fn_00426239(X86 *RECOMP_CTX c) {
    {   /* 00426239 ADD ESP,0x14 */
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
    {   /* 0042623c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42623eu; recomp_jump(c, 0x4262b0u); return; }  /* 0042623e JE 0x4262b0 */
    c->eip = 0x42623eu; recomp_jump(c, 0x426240u); return;
}
__attribute__((noinline)) void fn_00426240(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0xcu));  /* 00426240 MOV ESI,dword ptr [EAX + 0xc] */
    {   /* 00426243 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426245u; recomp_jump(c, 0x4262b0u); return; }  /* 00426245 JE 0x4262b0 */
    c->eip = 0x426245u; recomp_jump(c, 0x426247u); return;
}
__attribute__((noinline)) void fn_00426247(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 00426247 MOV EDI,dword ptr [ESI] */
    {   /* 00426249 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42624bu; recomp_jump(c, 0x4262a9u); return; }  /* 0042624b JE 0x4262a9 */
    c->eip = 0x42624bu; recomp_jump(c, 0x42624du); return;
}
__attribute__((noinline)) void fn_0042624d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0042624d MOV EAX,dword ptr [EDI] */
    {   /* 0042624f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426251 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426256 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042625b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042625d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042625e CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x426263u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x42625eu; recomp_jump(c, 0x426263u); return;
}
__attribute__((noinline)) void fn_00426263(X86 *RECOMP_CTX c) {
    {   /* 00426263 ADD ESP,0x4 */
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
    {   /* 00426266 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426267 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x42626cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x426267u; recomp_jump(c, 0x42626cu); return;
}
__attribute__((noinline)) void fn_0042626c(X86 *RECOMP_CTX c) {
    {   /* 0042626c ADD ESP,0x14 */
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
    {   /* 0042626f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 00426271 MOV dword ptr [EDI],EAX */
    if (!c->eflags_zf) { c->eip = 0x426273u; recomp_jump(c, 0x4262a9u); return; }  /* 00426273 JNE 0x4262a9 */
    c->eip = 0x426273u; recomp_jump(c, 0x426275u); return;
}
__attribute__((noinline)) void fn_00426275(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00426275 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 00426278 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42627au; recomp_jump(c, 0x426291u); return; }  /* 0042627a JE 0x426291 */
    c->eip = 0x42627au; recomp_jump(c, 0x42627cu); return;
}
__attribute__((noinline)) void fn_0042627c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0042627c MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0042627f MOV dword ptr [ESI + 0x4],EDX */
    c->r[1] = rd32(c->r[0]);  /* 00426282 MOV ECX,dword ptr [EAX] */
    {   /* 00426284 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 00426285 MOV dword ptr [ESI],ECX */
    {   /* 00426287 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42628cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x426287u; recomp_jump(c, 0x42628cu); return;
}
__attribute__((noinline)) void fn_0042628c(X86 *RECOMP_CTX c) {
    {   /* 0042628c ADD ESP,0x4 */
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
    c->eip = 0x42628fu; recomp_jump(c, 0x426297u); return;  /* 0042628f JMP 0x426297 */
}
__attribute__((noinline)) void fn_00426291(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 00426291 MOV dword ptr [ESI],0x0 */
    c->eip = 0x426291u; recomp_jump(c, 0x426297u); return;
}
__attribute__((noinline)) void fn_00426297(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00426297 MOV ECX,EDI */
    {   /* 00426299 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x42629eu);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x426299u; recomp_jump(c, 0x42629eu); return;
}
__attribute__((noinline)) void fn_0042629e(X86 *RECOMP_CTX c) {
    {   /* 0042629e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042629f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4262a4u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x42629fu; recomp_jump(c, 0x4262a4u); return;
}
__attribute__((noinline)) void fn_004262a4(X86 *RECOMP_CTX c) {
    {   /* 004262a4 ADD ESP,0x4 */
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
    c->eip = 0x4262a7u; recomp_jump(c, 0x4262acu); return;  /* 004262a7 JMP 0x4262ac */
}
__attribute__((noinline)) void fn_004262a9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 004262a9 MOV ESI,dword ptr [ESI + 0x4] */
    c->eip = 0x4262a9u; recomp_jump(c, 0x4262acu); return;
}
__attribute__((noinline)) void fn_004262ac(X86 *RECOMP_CTX c) {
    {   /* 004262ac TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4262aeu; recomp_jump(c, 0x426247u); return; }  /* 004262ae JNE 0x426247 */
    c->eip = 0x4262aeu; recomp_jump(c, 0x4262b0u); return;
}
__attribute__((noinline)) void fn_004262b0(X86 *RECOMP_CTX c) {
    {   /* 004262b0 PUSH 0x4f */
        uint32_t v_ = 0x4fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004262b2 MOV ECX,EBP */
    {   /* 004262b4 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4262b9u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x4262b4u; recomp_jump(c, 0x4262b9u); return;
}
__attribute__((noinline)) void fn_004262b9(X86 *RECOMP_CTX c) {
    {   /* 004262b9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4262bbu; recomp_jump(c, 0x4262ecu); return; }  /* 004262bb JE 0x4262ec */
    c->eip = 0x4262bbu; recomp_jump(c, 0x4262bdu); return;
}
__attribute__((noinline)) void fn_004262bd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 004262bd MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 004262c0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4262c2u; recomp_jump(c, 0x4262ecu); return; }  /* 004262c2 JE 0x4262ec */
    c->eip = 0x4262c2u; recomp_jump(c, 0x4262c4u); return;
}
__attribute__((noinline)) void fn_004262c4(X86 *RECOMP_CTX c) {
    {   /* 004262c4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004262c6 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004262cb PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004262d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004262d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004262d3 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4262d8u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4262d3u; recomp_jump(c, 0x4262d8u); return;
}
__attribute__((noinline)) void fn_004262d8(X86 *RECOMP_CTX c) {
    {   /* 004262d8 ADD ESP,0x4 */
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
    {   /* 004262db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004262dc CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4262e1u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4262dcu; recomp_jump(c, 0x4262e1u); return;
}
__attribute__((noinline)) void fn_004262e1(X86 *RECOMP_CTX c) {
    {   /* 004262e1 ADD ESP,0x14 */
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
    {   /* 004262e4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004262e5 MOV ECX,EBP */
    {   /* 004262e7 CALL 0x420850 */
        c->r[4] -= 4; wr32(c->r[4], 0x4262ecu);
        recomp_call(c, 0x420850u);
    }
    c->eip = 0x4262e7u; recomp_jump(c, 0x4262ecu); return;
}
__attribute__((noinline)) void fn_004262ec(X86 *RECOMP_CTX c) {
    {   /* 004262ec POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004262ed POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004262ee POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004262ef POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004262f0 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004262f3 RET 0x10 */
}
__attribute__((noinline)) void fn_00426300(X86 *RECOMP_CTX c) {
    {   /* 00426300 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426301 PUSH 0x59 */
        uint32_t v_ = 0x59u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426303 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00426305 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x42630au);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x426305u; recomp_jump(c, 0x42630au); return;
}
__attribute__((noinline)) void fn_0042630a(X86 *RECOMP_CTX c) {
    {   /* 0042630a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42630cu; recomp_jump(c, 0x426349u); return; }  /* 0042630c JE 0x426349 */
    c->eip = 0x42630cu; recomp_jump(c, 0x42630eu); return;
}
__attribute__((noinline)) void fn_0042630e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0xcu));  /* 0042630e MOV ESI,dword ptr [EAX + 0xc] */
    {   /* 00426311 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426313u; recomp_jump(c, 0x426349u); return; }  /* 00426313 JE 0x426349 */
    c->eip = 0x426313u; recomp_jump(c, 0x426315u); return;
}
__attribute__((noinline)) void fn_00426315(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0xcu);  /* 00426315 LEA EAX,dword ptr [ESI + 0xc] */
    {   /* 00426318 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042631a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42631cu; recomp_jump(c, 0x426331u); return; }  /* 0042631c JE 0x426331 */
    c->eip = 0x42631cu; recomp_jump(c, 0x42631eu); return;
}
__attribute__((noinline)) void fn_0042631e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0042631e MOV EDI,EDI */
    c->eip = 0x42631eu; recomp_jump(c, 0x426320u); return;
}
__attribute__((noinline)) void fn_00426320(X86 *RECOMP_CTX c) {
    {   /* 00426320 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x426323u; recomp_jump(c, 0x426326u); return; }  /* 00426323 JE 0x426326 */
    c->eip = 0x426323u; recomp_jump(c, 0x426325u); return;
}
__attribute__((noinline)) void fn_00426325(X86 *RECOMP_CTX c) {
    {   /* 00426325 INC ECX */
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
    c->eip = 0x426325u; recomp_jump(c, 0x426326u); return;
}
__attribute__((noinline)) void fn_00426326(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00426326 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 00426329 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42632bu; recomp_jump(c, 0x426320u); return; }  /* 0042632b JNE 0x426320 */
    c->eip = 0x42632bu; recomp_jump(c, 0x42632du); return;
}
__attribute__((noinline)) void fn_0042632d(X86 *RECOMP_CTX c) {
    {   /* 0042632d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42632fu; recomp_jump(c, 0x426349u); return; }  /* 0042632f JNE 0x426349 */
    c->eip = 0x42632fu; recomp_jump(c, 0x426331u); return;
}
__attribute__((noinline)) void fn_00426331(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00426331 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 00426335 MOV ECX,dword ptr [ESI + 0x18] */
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 00426338 MOV EDX,dword ptr [ESI + 0x24] */
    {   /* 0042633b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0042633c MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0042633f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426340 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426341 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00426342 MOV ECX,ESI */
    {   /* 00426344 CALL 0x69f580 */
        c->r[4] -= 4; wr32(c->r[4], 0x426349u);
        recomp_call(c, 0x69f580u);
    }
    c->eip = 0x426344u; recomp_jump(c, 0x426349u); return;
}
__attribute__((noinline)) void fn_00426349(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00426349 MOV EAX,ESI */
    {   /* 0042634b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042634c RET 0x4 */
}
__attribute__((noinline)) void fn_00426350(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00426350 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00426356 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426358 PUSH 0x975a81 */
        uint32_t v_ = 0x975a81u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042635d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0042635e MOV dword ptr FS:[0x0],ESP */
    {   /* 00426365 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426366 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426367 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 00426368 MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 0042636c XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0042636e CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00426370 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00426371 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x426373u; recomp_jump(c, 0x426ba0u); return; }  /* 00426373 JE 0x426ba0 */
    c->eip = 0x426373u; recomp_jump(c, 0x426379u); return;
}
__attribute__((noinline)) void fn_00426379(X86 *RECOMP_CTX c) {
    {   /* 00426379 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042637a CALL 0x41ce60 */
        c->r[4] -= 4; wr32(c->r[4], 0x42637fu);
        recomp_call(c, 0x41ce60u);
    }
    c->eip = 0x42637au; recomp_jump(c, 0x42637fu); return;
}
__attribute__((noinline)) void fn_0042637f(X86 *RECOMP_CTX c) {
    {   /* 0042637f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426381u; recomp_jump(c, 0x426ba0u); return; }  /* 00426381 JE 0x426ba0 */
    c->eip = 0x426381u; recomp_jump(c, 0x426387u); return;
}
__attribute__((noinline)) void fn_00426387(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[6] + 0x4u))) & 0xffu);  /* 00426387 MOV CL,byte ptr [ESI + 0x4] */
    c->r[0] = (uint32_t)((uint8_t)c->r[1]);  /* 0042638a MOVZX EAX,CL */
    {   /* 0042638d ADD EAX,-0x3 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffdu;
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
    {   /* 00426390 CMP EAX,0x55 */
        uint32_t a_ = c->r[0], b_ = 0x55u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x426393u; recomp_jump(c, 0x426b8fu); return; }  /* 00426393 JA 0x426b8f */
    c->eip = 0x426393u; recomp_jump(c, 0x426399u); return;
}
__attribute__((noinline)) void fn_00426399(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x426c7cu)));  /* 00426399 MOVZX EAX,byte ptr [EAX + 0x426c7c] */
    {   /* 004263a0 JMP dword ptr [EAX*0x4 + 0x426bb8] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x426bb8u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_004263a7(X86 *RECOMP_CTX c) {
    {   /* 004263a7 PUSH 0x57 */
        uint32_t v_ = 0x57u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004263a9 MOV ECX,EDI */
    {   /* 004263ab CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4263b0u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x4263abu; recomp_jump(c, 0x4263b0u); return;
}
__attribute__((noinline)) void fn_004263b0(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004263b0 MOV EBP,EAX */
    {   /* 004263b2 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4263b4u; recomp_jump(c, 0x4263eau); return; }  /* 004263b4 JNE 0x4263ea */
    c->eip = 0x4263b4u; recomp_jump(c, 0x4263b6u); return;
}
__attribute__((noinline)) void fn_004263b6(X86 *RECOMP_CTX c) {
    {   /* 004263b6 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004263b8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4263bdu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4263b8u; recomp_jump(c, 0x4263bdu); return;
}
__attribute__((noinline)) void fn_004263bd(X86 *RECOMP_CTX c) {
    {   /* 004263bd ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 004263c0 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 004263c4 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 004263c6 MOV dword ptr [ESP + 0x18],EBX */
    if (c->eflags_zf) { c->eip = 0x4263cau; recomp_jump(c, 0x4263d6u); return; }  /* 004263ca JE 0x4263d6 */
    c->eip = 0x4263cau; recomp_jump(c, 0x4263ccu); return;
}
__attribute__((noinline)) void fn_004263cc(X86 *RECOMP_CTX c) {
    {   /* 004263cc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004263cd MOV ECX,EAX */
    {   /* 004263cf CALL 0x4296c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4263d4u);
        recomp_call(c, 0x4296c0u);
    }
    c->eip = 0x4263cfu; recomp_jump(c, 0x4263d4u); return;
}
__attribute__((noinline)) void fn_004263d4(X86 *RECOMP_CTX c) {
    c->eip = 0x4263d4u; recomp_jump(c, 0x4263d8u); return;  /* 004263d4 JMP 0x4263d8 */
}
__attribute__((noinline)) void fn_004263d6(X86 *RECOMP_CTX c) {
    {   /* 004263d6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4263d6u; recomp_jump(c, 0x4263d8u); return;
}
__attribute__((noinline)) void fn_004263d8(X86 *RECOMP_CTX c) {
    {   /* 004263d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004263d9 MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 004263db MOV dword ptr [ESP + 0x1c],0xffffffff */
    c->r[5] = c->r[0];  /* 004263e3 MOV EBP,EAX */
    {   /* 004263e5 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4263eau);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x4263e5u; recomp_jump(c, 0x4263eau); return;
}
__attribute__((noinline)) void fn_004263ea(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x24u);  /* 004263ea LEA ECX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32(c->r[1]);  /* 004263ed MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[5] + 0x24u);  /* 004263ef LEA EDX,dword ptr [EBP + 0x24] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 004263f2 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 004263f4 MOV EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 004263f7 MOV dword ptr [EDX + 0x4],EAX */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 004263fa MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 004263fd MOV dword ptr [EDX + 0x8],ECX */
    c->r[2] = (c->r[6] + 0xcu);  /* 00426400 LEA EDX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32(c->r[2]);  /* 00426403 MOV ECX,dword ptr [EDX] */
    c->r[0] = (c->r[5] + 0xcu);  /* 00426405 LEA EAX,dword ptr [EBP + 0xc] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00426408 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 0042640a MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0042640d MOV dword ptr [EAX + 0x4],ECX */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 00426410 MOV EDX,dword ptr [EDX + 0x8] */
    {   /* 00426413 ADD ESI,0x18 */
        uint32_t a_ = c->r[6], b_ = 0x18u;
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
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 00426416 MOV dword ptr [EAX + 0x8],EDX */
    c->r[0] = rd32(c->r[6]);  /* 00426419 MOV EAX,dword ptr [ESI] */
    {   /* 0042641b ADD EBP,0x18 */
        uint32_t a_ = c->r[5], b_ = 0x18u;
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
    wr32(c->r[5], (uint32_t)(c->r[0]));  /* 0042641e MOV dword ptr [EBP],EAX */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00426421 MOV ECX,dword ptr [ESI + 0x4] */
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[1]));  /* 00426424 MOV dword ptr [EBP + 0x4],ECX */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 00426427 MOV EDX,dword ptr [ESI + 0x8] */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[2]));  /* 0042642a MOV dword ptr [EBP + 0x8],EDX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042642d MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426431 MOV dword ptr FS:[0x0],ECX */
    {   /* 00426438 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426439 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042643a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042643b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042643c ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042643f RET 0x4 */
}
__attribute__((noinline)) void fn_00426442(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0xcu)));  /* 00426442 MOVZX EAX,byte ptr [ESI + 0xc] */
    {   /* 00426446 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426447 MOV ECX,EDI */
    {   /* 00426449 CALL 0x420c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x42644eu);
        recomp_call(c, 0x420c20u);
    }
    c->eip = 0x426449u; recomp_jump(c, 0x42644eu); return;
}
__attribute__((noinline)) void fn_0042644e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042644e MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426452 MOV dword ptr FS:[0x0],ECX */
    {   /* 00426459 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042645a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042645b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042645c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042645d ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426460 RET 0x4 */
}
__attribute__((noinline)) void fn_00426463(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 00426463 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 00426466 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426467 MOV ECX,EDI */
    {   /* 00426469 CALL 0x420570 */
        c->r[4] -= 4; wr32(c->r[4], 0x42646eu);
        recomp_call(c, 0x420570u);
    }
    c->eip = 0x426469u; recomp_jump(c, 0x42646eu); return;
}
__attribute__((noinline)) void fn_0042646e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042646e MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426472 MOV dword ptr FS:[0x0],ECX */
    {   /* 00426479 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042647a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042647b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042647c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042647d ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426480 RET 0x4 */
}
__attribute__((noinline)) void fn_00426483(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 00426483 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 00426486 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426487 MOV ECX,EDI */
    {   /* 00426489 CALL 0x420620 */
        c->r[4] -= 4; wr32(c->r[4], 0x42648eu);
        recomp_call(c, 0x420620u);
    }
    c->eip = 0x426489u; recomp_jump(c, 0x42648eu); return;
}
__attribute__((noinline)) void fn_0042648e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042648e MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426492 MOV dword ptr FS:[0x0],ECX */
    {   /* 00426499 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042649a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042649b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042649c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042649d ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004264a0 RET 0x4 */
}
__attribute__((noinline)) void fn_004264a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004264a3 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 004264a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004264a7 MOV ECX,EDI */
    {   /* 004264a9 CALL 0x4206d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4264aeu);
        recomp_call(c, 0x4206d0u);
    }
    c->eip = 0x4264a9u; recomp_jump(c, 0x4264aeu); return;
}
__attribute__((noinline)) void fn_004264ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004264ae MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004264b2 MOV dword ptr FS:[0x0],ECX */
    {   /* 004264b9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004264ba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004264bb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004264bc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004264bd ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004264c0 RET 0x4 */
}
__attribute__((noinline)) void fn_004264c3(X86 *RECOMP_CTX c) {
    {   /* 004264c3 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[6] + 0xcu))) & 0xffffu);  /* 004264c5 MOV CX,word ptr [ESI + 0xc] */
    {   /* 004264c9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004264ca MOV ECX,EDI */
    {   /* 004264cc CALL 0x420790 */
        c->r[4] -= 4; wr32(c->r[4], 0x4264d1u);
        recomp_call(c, 0x420790u);
    }
    c->eip = 0x4264ccu; recomp_jump(c, 0x4264d1u); return;
}
__attribute__((noinline)) void fn_004264d1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004264d1 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004264d5 MOV dword ptr FS:[0x0],ECX */
    {   /* 004264dc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004264dd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004264de POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004264df POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004264e0 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004264e3 RET 0x4 */
}
__attribute__((noinline)) void fn_004264e6(X86 *RECOMP_CTX c) {
    {   /* 004264e6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004264e7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004264e9 MOV ECX,EDI */
    {   /* 004264eb CALL 0x41dc00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4264f0u);
        recomp_call(c, 0x41dc00u);
    }
    c->eip = 0x4264ebu; recomp_jump(c, 0x4264f0u); return;
}
__attribute__((noinline)) void fn_004264f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004264f0 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004264f4 MOV dword ptr FS:[0x0],ECX */
    {   /* 004264fb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004264fc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004264fd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004264fe POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004264ff ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426502 RET 0x4 */
}
__attribute__((noinline)) void fn_00426505(X86 *RECOMP_CTX c) {
    {   /* 00426505 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[6] + 0xcu))) & 0xffu);  /* 00426507 MOV DL,byte ptr [ESI + 0xc] */
    c->r[1] = c->r[7];  /* 0042650a MOV ECX,EDI */
    {   /* 0042650c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042650d CALL 0x41fa90 */
        c->r[4] -= 4; wr32(c->r[4], 0x426512u);
        recomp_call(c, 0x41fa90u);
    }
    c->eip = 0x42650du; recomp_jump(c, 0x426512u); return;
}
__attribute__((noinline)) void fn_00426512(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426512 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426516 MOV dword ptr FS:[0x0],ECX */
    {   /* 0042651d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042651e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042651f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426520 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426521 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426524 RET 0x4 */
}
__attribute__((noinline)) void fn_00426527(X86 *RECOMP_CTX c) {
    {   /* 00426527 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426529 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0042652b MOV ECX,EDI */
    {   /* 0042652d CALL 0x41dc00 */
        c->r[4] -= 4; wr32(c->r[4], 0x426532u);
        recomp_call(c, 0x41dc00u);
    }
    c->eip = 0x42652du; recomp_jump(c, 0x426532u); return;
}
__attribute__((noinline)) void fn_00426532(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426532 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426536 MOV dword ptr FS:[0x0],ECX */
    {   /* 0042653d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042653e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042653f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426540 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426541 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426544 RET 0x4 */
}
__attribute__((noinline)) void fn_00426547(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00426547 MOV ECX,EDI */
    {   /* 00426549 CALL 0x41dcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42654eu);
        recomp_call(c, 0x41dcf0u);
    }
    c->eip = 0x426549u; recomp_jump(c, 0x42654eu); return;
}
__attribute__((noinline)) void fn_0042654e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042654e MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426552 MOV dword ptr FS:[0x0],ECX */
    {   /* 00426559 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042655a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042655b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042655c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042655d ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426560 RET 0x4 */
}
__attribute__((noinline)) void fn_00426563(X86 *RECOMP_CTX c) {
    {   /* 00426563 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0xcu))) & 0xffu);  /* 00426565 MOV AL,byte ptr [ESI + 0xc] */
    c->r[1] = c->r[7];  /* 00426568 MOV ECX,EDI */
    {   /* 0042656a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042656b CALL 0x420a70 */
        c->r[4] -= 4; wr32(c->r[4], 0x426570u);
        recomp_call(c, 0x420a70u);
    }
    c->eip = 0x42656bu; recomp_jump(c, 0x426570u); return;
}
__attribute__((noinline)) void fn_00426570(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426570 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426574 MOV dword ptr FS:[0x0],ECX */
    {   /* 0042657b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042657c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042657d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042657e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042657f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426582 RET 0x4 */
}
__attribute__((noinline)) void fn_00426585(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 00426585 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 00426588 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426589 MOV ECX,EDI */
    {   /* 0042658b CALL 0x41e6e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x426590u);
        recomp_call(c, 0x41e6e0u);
    }
    c->eip = 0x42658bu; recomp_jump(c, 0x426590u); return;
}
__attribute__((noinline)) void fn_00426590(X86 *RECOMP_CTX c) {
    {   /* 00426590 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[6] + 0x10u))) & 0xffu);  /* 00426592 MOV DL,byte ptr [ESI + 0x10] */
    c->r[1] = c->r[7];  /* 00426595 MOV ECX,EDI */
    {   /* 00426597 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426598 CALL 0x41e780 */
        c->r[4] -= 4; wr32(c->r[4], 0x42659du);
        recomp_call(c, 0x41e780u);
    }
    c->eip = 0x426598u; recomp_jump(c, 0x42659du); return;
}
__attribute__((noinline)) void fn_0042659d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042659d MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004265a1 MOV dword ptr FS:[0x0],ECX */
    {   /* 004265a8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004265a9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004265aa POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004265ab POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004265ac ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004265af RET 0x4 */
}
__attribute__((noinline)) void fn_004265b2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004265b2 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 004265b5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004265b6 MOV ECX,EDI */
    {   /* 004265b8 CALL 0x41d730 */
        c->r[4] -= 4; wr32(c->r[4], 0x4265bdu);
        recomp_call(c, 0x41d730u);
    }
    c->eip = 0x4265b8u; recomp_jump(c, 0x4265bdu); return;
}
__attribute__((noinline)) void fn_004265bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004265bd MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004265c1 MOV dword ptr FS:[0x0],ECX */
    {   /* 004265c8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004265c9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004265ca POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004265cb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004265cc ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004265cf RET 0x4 */
}
__attribute__((noinline)) void fn_004265d2(X86 *RECOMP_CTX c) {
    {   /* 004265d2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[6] + 0xcu))) & 0xffu);  /* 004265d4 MOV CL,byte ptr [ESI + 0xc] */
    {   /* 004265d7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004265d8 MOV ECX,EDI */
    {   /* 004265da CALL 0x41d7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4265dfu);
        recomp_call(c, 0x41d7c0u);
    }
    c->eip = 0x4265dau; recomp_jump(c, 0x4265dfu); return;
}
__attribute__((noinline)) void fn_004265df(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004265df MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004265e3 MOV dword ptr FS:[0x0],ECX */
    {   /* 004265ea POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004265eb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004265ec POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004265ed POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004265ee ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004265f1 RET 0x4 */
}
__attribute__((noinline)) void fn_004265f4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 004265f4 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 004265f7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004265f8 MOV ECX,EDI */
    {   /* 004265fa CALL 0x41d850 */
        c->r[4] -= 4; wr32(c->r[4], 0x4265ffu);
        recomp_call(c, 0x41d850u);
    }
    c->eip = 0x4265fau; recomp_jump(c, 0x4265ffu); return;
}
__attribute__((noinline)) void fn_004265ff(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004265ff MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426603 MOV dword ptr FS:[0x0],ECX */
    {   /* 0042660a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042660b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042660c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042660d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042660e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426611 RET 0x4 */
}
__attribute__((noinline)) void fn_00426614(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00426614 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00426617 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426618 MOV ECX,EDI */
    {   /* 0042661a CALL 0x41d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42661fu);
        recomp_call(c, 0x41d8e0u);
    }
    c->eip = 0x42661au; recomp_jump(c, 0x42661fu); return;
}
__attribute__((noinline)) void fn_0042661f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042661f MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426623 MOV dword ptr FS:[0x0],ECX */
    {   /* 0042662a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042662b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042662c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042662d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042662e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426631 RET 0x4 */
}
__attribute__((noinline)) void fn_00426634(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[6] + 0xcu)));  /* 00426634 MOVSX ECX,byte ptr [ESI + 0xc] */
    {   /* 00426638 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426639 MOV ECX,EDI */
    {   /* 0042663b CALL 0x41d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x426640u);
        recomp_call(c, 0x41d970u);
    }
    c->eip = 0x42663bu; recomp_jump(c, 0x426640u); return;
}
__attribute__((noinline)) void fn_00426640(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426640 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426644 MOV dword ptr FS:[0x0],ECX */
    {   /* 0042664b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042664c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042664d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042664e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042664f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426652 RET 0x4 */
}
__attribute__((noinline)) void fn_00426655(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 00426655 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 00426658 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426659 MOV ECX,EDI */
    {   /* 0042665b CALL 0x41dab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x426660u);
        recomp_call(c, 0x41dab0u);
    }
    c->eip = 0x42665bu; recomp_jump(c, 0x426660u); return;
}
__attribute__((noinline)) void fn_00426660(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 00426660 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 00426663 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426664 MOV ECX,EDI */
    {   /* 00426666 CALL 0x41db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x42666bu);
        recomp_call(c, 0x41db40u);
    }
    c->eip = 0x426666u; recomp_jump(c, 0x42666bu); return;
}
__attribute__((noinline)) void fn_0042666b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042666b MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0042666f MOV dword ptr FS:[0x0],ECX */
    {   /* 00426676 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426677 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426678 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426679 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042667a ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042667d RET 0x4 */
}
__attribute__((noinline)) void fn_00426680(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 00426680 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 00426683 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426684 MOV ECX,EDI */
    {   /* 00426686 CALL 0x420900 */
        c->r[4] -= 4; wr32(c->r[4], 0x42668bu);
        recomp_call(c, 0x420900u);
    }
    c->eip = 0x426686u; recomp_jump(c, 0x42668bu); return;
}
__attribute__((noinline)) void fn_0042668b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042668b MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0042668f MOV dword ptr FS:[0x0],ECX */
    {   /* 00426696 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426697 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426698 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426699 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042669a ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042669d RET 0x4 */
}
__attribute__((noinline)) void fn_004266a0(X86 *RECOMP_CTX c) {
    {   /* 004266a0 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004266a2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4266a7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4266a2u; recomp_jump(c, 0x4266a7u); return;
}
__attribute__((noinline)) void fn_004266a7(X86 *RECOMP_CTX c) {
    {   /* 004266a7 ADD ESP,0x4 */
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
    {   /* 004266aa CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4266acu; recomp_jump(c, 0x4266b8u); return; }  /* 004266ac JE 0x4266b8 */
    c->eip = 0x4266acu; recomp_jump(c, 0x4266aeu); return;
}
__attribute__((noinline)) void fn_004266ae(X86 *RECOMP_CTX c) {
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[3]));  /* 004266ae MOV byte ptr [EAX],BL */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 004266b0 MOV dword ptr [EAX + 0x4],EBX */
    wr8((c->r[0] + 0x8u), (uint8_t)((uint8_t)c->r[3]));  /* 004266b3 MOV byte ptr [EAX + 0x8],BL */
    c->eip = 0x4266b6u; recomp_jump(c, 0x4266bau); return;  /* 004266b6 JMP 0x4266ba */
}
__attribute__((noinline)) void fn_004266b8(X86 *RECOMP_CTX c) {
    {   /* 004266b8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4266b8u; recomp_jump(c, 0x4266bau); return;
}
__attribute__((noinline)) void fn_004266ba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 004266ba MOV EDX,dword ptr [ESI + 0xc] */
    c->r[6] = rd32(c->r[2]);  /* 004266bd MOV ESI,dword ptr [EDX] */
    c->r[1] = c->r[0];  /* 004266bf MOV ECX,EAX */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 004266c1 MOV dword ptr [ECX],ESI */
    c->r[6] = rd32((c->r[2] + 0x4u));  /* 004266c3 MOV ESI,dword ptr [EDX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[6]));  /* 004266c6 MOV dword ptr [ECX + 0x4],ESI */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 004266c9 MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 004266cc MOV dword ptr [ECX + 0x8],EDX */
    {   /* 004266cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004266d0 MOV ECX,EDI */
    {   /* 004266d2 CALL 0x41d590 */
        c->r[4] -= 4; wr32(c->r[4], 0x4266d7u);
        recomp_call(c, 0x41d590u);
    }
    c->eip = 0x4266d2u; recomp_jump(c, 0x4266d7u); return;
}
__attribute__((noinline)) void fn_004266d7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004266d7 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004266db MOV dword ptr FS:[0x0],ECX */
    {   /* 004266e2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004266e3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004266e4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004266e5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004266e6 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004266e9 RET 0x4 */
}
__attribute__((noinline)) void fn_004266ec(X86 *RECOMP_CTX c) {
    {   /* 004266ec PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004266ee CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4266f3u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4266eeu; recomp_jump(c, 0x4266f3u); return;
}
__attribute__((noinline)) void fn_004266f3(X86 *RECOMP_CTX c) {
    {   /* 004266f3 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 004266f6 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 004266fa CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 004266fc MOV dword ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x426704u; recomp_jump(c, 0x42670fu); return; }  /* 00426704 JE 0x42670f */
    c->eip = 0x426704u; recomp_jump(c, 0x426706u); return;
}
__attribute__((noinline)) void fn_00426706(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00426706 MOV ECX,EAX */
    {   /* 00426708 CALL 0x429c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x42670du);
        recomp_call(c, 0x429c90u);
    }
    c->eip = 0x426708u; recomp_jump(c, 0x42670du); return;
}
__attribute__((noinline)) void fn_0042670d(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0042670d MOV EBX,EAX */
    c->eip = 0x42670du; recomp_jump(c, 0x42670fu); return;
}
__attribute__((noinline)) void fn_0042670f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0042670f MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00426712 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00426713 MOV ECX,EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 00426715 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 0042671d CALL 0x42a090 */
        c->r[4] -= 4; wr32(c->r[4], 0x426722u);
        recomp_call(c, 0x42a090u);
    }
    c->eip = 0x42671du; recomp_jump(c, 0x426722u); return;
}
__attribute__((noinline)) void fn_00426722(X86 *RECOMP_CTX c) {
    {   /* 00426722 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426723 MOV ECX,EDI */
    {   /* 00426725 CALL 0x420400 */
        c->r[4] -= 4; wr32(c->r[4], 0x42672au);
        recomp_call(c, 0x420400u);
    }
    c->eip = 0x426725u; recomp_jump(c, 0x42672au); return;
}
__attribute__((noinline)) void fn_0042672a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042672a MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0042672e MOV dword ptr FS:[0x0],ECX */
    {   /* 00426735 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426736 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426737 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426738 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426739 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042673c RET 0x4 */
}
__attribute__((noinline)) void fn_0042673f(X86 *RECOMP_CTX c) {
    {   /* 0042673f PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426741 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x426746u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x426741u; recomp_jump(c, 0x426746u); return;
}
__attribute__((noinline)) void fn_00426746(X86 *RECOMP_CTX c) {
    {   /* 00426746 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00426749 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0042674d CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0x2u));  /* 0042674f MOV dword ptr [ESP + 0x18],0x2 */
    if (c->eflags_zf) { c->eip = 0x426757u; recomp_jump(c, 0x426762u); return; }  /* 00426757 JE 0x426762 */
    c->eip = 0x426757u; recomp_jump(c, 0x426759u); return;
}
__attribute__((noinline)) void fn_00426759(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00426759 MOV ECX,EAX */
    {   /* 0042675b CALL 0x429c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x426760u);
        recomp_call(c, 0x429c70u);
    }
    c->eip = 0x42675bu; recomp_jump(c, 0x426760u); return;
}
__attribute__((noinline)) void fn_00426760(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00426760 MOV EBX,EAX */
    c->eip = 0x426760u; recomp_jump(c, 0x426762u); return;
}
__attribute__((noinline)) void fn_00426762(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 00426762 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 00426765 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00426766 MOV ECX,EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 00426768 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 00426770 CALL 0x429b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x426775u);
        recomp_call(c, 0x429b20u);
    }
    c->eip = 0x426770u; recomp_jump(c, 0x426775u); return;
}
__attribute__((noinline)) void fn_00426775(X86 *RECOMP_CTX c) {
    {   /* 00426775 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426776 MOV ECX,EDI */
    {   /* 00426778 CALL 0x4204b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42677du);
        recomp_call(c, 0x4204b0u);
    }
    c->eip = 0x426778u; recomp_jump(c, 0x42677du); return;
}
__attribute__((noinline)) void fn_0042677d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042677d MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426781 MOV dword ptr FS:[0x0],ECX */
    {   /* 00426788 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426789 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042678a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042678b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042678c ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042678f RET 0x4 */
}
__attribute__((noinline)) void fn_00426792(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 00426792 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 00426795 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426796 PUSH 0xaaf708 */
        uint32_t v_ = 0xaaf708u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042679b PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004267a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004267a1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004267a2 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4267a7u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4267a2u; recomp_jump(c, 0x4267a7u); return;
}
__attribute__((noinline)) void fn_004267a7(X86 *RECOMP_CTX c) {
    {   /* 004267a7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004267a8 PUSH 0xaaf724 */
        uint32_t v_ = 0xaaf724u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004267ad PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[0];  /* 004267b2 MOV EBP,EAX */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004267b4 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 004267b7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004267b8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004267b9 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4267beu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4267b9u; recomp_jump(c, 0x4267beu); return;
}
__attribute__((noinline)) void fn_004267be(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x1cu));  /* 004267be MOV ECX,dword ptr [ESI + 0x1c] */
    {   /* 004267c1 ADD ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004267c4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004267c5 ADD ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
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
    {   /* 004267c8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004267c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004267ca PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004267cb MOV ECX,EDI */
    {   /* 004267cd CALL 0x41dea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4267d2u);
        recomp_call(c, 0x41dea0u);
    }
    c->eip = 0x4267cdu; recomp_jump(c, 0x4267d2u); return;
}
__attribute__((noinline)) void fn_004267d2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004267d2 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004267d6 MOV dword ptr FS:[0x0],ECX */
    {   /* 004267dd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004267de POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004267df POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004267e0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004267e1 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004267e4 RET 0x4 */
}
__attribute__((noinline)) void fn_004267e7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 004267e7 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 004267ea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004267eb MOV ECX,EDI */
    {   /* 004267ed CALL 0x421720 */
        c->r[4] -= 4; wr32(c->r[4], 0x4267f2u);
        recomp_call(c, 0x421720u);
    }
    c->eip = 0x4267edu; recomp_jump(c, 0x4267f2u); return;
}
__attribute__((noinline)) void fn_004267f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004267f2 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004267f6 MOV dword ptr FS:[0x0],ECX */
    {   /* 004267fd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004267fe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004267ff POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426800 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426801 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426804 RET 0x4 */
}
__attribute__((noinline)) void fn_00426807(X86 *RECOMP_CTX c) {
    {   /* 00426807 ADD ESI,0xc */
        uint32_t a_ = c->r[6], b_ = 0xcu;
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
    {   /* 0042680a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0042680b MOV ECX,EDI */
    {   /* 0042680d CALL 0x41e880 */
        c->r[4] -= 4; wr32(c->r[4], 0x426812u);
        recomp_call(c, 0x41e880u);
    }
    c->eip = 0x42680du; recomp_jump(c, 0x426812u); return;
}
__attribute__((noinline)) void fn_00426812(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426812 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426816 MOV dword ptr FS:[0x0],ECX */
    {   /* 0042681d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042681e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042681f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426820 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426821 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426824 RET 0x4 */
}
__attribute__((noinline)) void fn_00426827(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0xcu));  /* 00426827 MOV ESI,dword ptr [ESI + 0xc] */
    {   /* 0042682a CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42682cu; recomp_jump(c, 0x426ba0u); return; }  /* 0042682c JE 0x426ba0 */
    c->eip = 0x42682cu; recomp_jump(c, 0x426832u); return;
}
__attribute__((noinline)) void fn_00426832(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00426832 MOV EAX,dword ptr [ESI] */
    {   /* 00426834 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x426836u; recomp_jump(c, 0x426ba0u); return; }  /* 00426836 JE 0x426ba0 */
    c->eip = 0x426836u; recomp_jump(c, 0x42683cu); return;
}
__attribute__((noinline)) void fn_0042683c(X86 *RECOMP_CTX c) {
    {   /* 0042683c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0042683d MOV ECX,EDI */
    {   /* 0042683f CALL 0x424520 */
        c->r[4] -= 4; wr32(c->r[4], 0x426844u);
        recomp_call(c, 0x424520u);
    }
    c->eip = 0x42683fu; recomp_jump(c, 0x426844u); return;
}
__attribute__((noinline)) void fn_00426844(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 00426844 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 00426847 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x426849u; recomp_jump(c, 0x426832u); return; }  /* 00426849 JNE 0x426832 */
    c->eip = 0x426849u; recomp_jump(c, 0x42684bu); return;
}
__attribute__((noinline)) void fn_0042684b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042684b MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0042684f MOV dword ptr FS:[0x0],ECX */
    {   /* 00426856 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426857 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426858 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426859 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042685a ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042685d RET 0x4 */
}
__attribute__((noinline)) void fn_00426860(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0xcu));  /* 00426860 MOV ESI,dword ptr [ESI + 0xc] */
    {   /* 00426863 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426865u; recomp_jump(c, 0x426ba0u); return; }  /* 00426865 JE 0x426ba0 */
    c->eip = 0x426865u; recomp_jump(c, 0x42686bu); return;
}
__attribute__((noinline)) void fn_0042686b(X86 *RECOMP_CTX c) {
    c->eip = 0x42686bu; recomp_jump(c, 0x426870u); return;  /* 0042686b JMP 0x426870 */
}
__attribute__((noinline)) void fn_00426870(X86 *RECOMP_CTX c) {
    {   /* 00426870 CMP dword ptr [ESI],EBX */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x426872u; recomp_jump(c, 0x426ba0u); return; }  /* 00426872 JE 0x426ba0 */
    c->eip = 0x426872u; recomp_jump(c, 0x426878u); return;
}
__attribute__((noinline)) void fn_00426878(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 00426878 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0042687b CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42687du; recomp_jump(c, 0x426870u); return; }  /* 0042687d JNE 0x426870 */
    c->eip = 0x42687du; recomp_jump(c, 0x42687fu); return;
}
__attribute__((noinline)) void fn_0042687f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042687f MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426883 MOV dword ptr FS:[0x0],ECX */
    {   /* 0042688a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042688b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042688c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042688d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042688e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426891 RET 0x4 */
}
__attribute__((noinline)) void fn_00426894(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00426894 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00426897 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426898 MOV ECX,EDI */
    {   /* 0042689a CALL 0x420850 */
        c->r[4] -= 4; wr32(c->r[4], 0x42689fu);
        recomp_call(c, 0x420850u);
    }
    c->eip = 0x42689au; recomp_jump(c, 0x42689fu); return;
}
__attribute__((noinline)) void fn_0042689f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042689f MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004268a3 MOV dword ptr FS:[0x0],ECX */
    {   /* 004268aa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004268ab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004268ac POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004268ad POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004268ae ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004268b1 RET 0x4 */
}
__attribute__((noinline)) void fn_004268b4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 004268b4 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 004268b7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004268b8 MOV ECX,EDI */
    {   /* 004268ba CALL 0x41da00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4268bfu);
        recomp_call(c, 0x41da00u);
    }
    c->eip = 0x4268bau; recomp_jump(c, 0x4268bfu); return;
}
__attribute__((noinline)) void fn_004268bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004268bf MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004268c3 MOV dword ptr FS:[0x0],ECX */
    {   /* 004268ca POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004268cb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004268cc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004268cd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004268ce ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004268d1 RET 0x4 */
}
__attribute__((noinline)) void fn_004268d4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 004268d4 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 004268d7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004268d8 MOV ECX,EDI */
    {   /* 004268da CALL 0x420d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4268dfu);
        recomp_call(c, 0x420d90u);
    }
    c->eip = 0x4268dau; recomp_jump(c, 0x4268dfu); return;
}
__attribute__((noinline)) void fn_004268df(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004268df MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004268e3 MOV dword ptr FS:[0x0],ECX */
    {   /* 004268ea POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004268eb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004268ec POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004268ed POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004268ee ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004268f1 RET 0x4 */
}
__attribute__((noinline)) void fn_004268f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004268f4 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 004268f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004268f8 MOV ECX,EDI */
    {   /* 004268fa CALL 0x420e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4268ffu);
        recomp_call(c, 0x420e70u);
    }
    c->eip = 0x4268fau; recomp_jump(c, 0x4268ffu); return;
}
__attribute__((noinline)) void fn_004268ff(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004268ff MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426903 MOV dword ptr FS:[0x0],ECX */
    {   /* 0042690a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042690b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042690c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042690d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042690e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426911 RET 0x4 */
}
__attribute__((noinline)) void fn_00426914(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 00426914 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 00426917 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426918 MOV ECX,EDI */
    {   /* 0042691a CALL 0x41ec80 */
        c->r[4] -= 4; wr32(c->r[4], 0x42691fu);
        recomp_call(c, 0x41ec80u);
    }
    c->eip = 0x42691au; recomp_jump(c, 0x42691fu); return;
}
__attribute__((noinline)) void fn_0042691f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042691f MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426923 MOV dword ptr FS:[0x0],ECX */
    {   /* 0042692a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042692b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042692c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042692d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042692e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426931 RET 0x4 */
}
__attribute__((noinline)) void fn_00426934(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[6] + 0xcu)));  /* 00426934 MOVSX EDX,byte ptr [ESI + 0xc] */
    {   /* 00426938 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426939 MOV ECX,EDI */
    {   /* 0042693b CALL 0x421220 */
        c->r[4] -= 4; wr32(c->r[4], 0x426940u);
        recomp_call(c, 0x421220u);
    }
    c->eip = 0x42693bu; recomp_jump(c, 0x426940u); return;
}
__attribute__((noinline)) void fn_00426940(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426940 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426944 MOV dword ptr FS:[0x0],ECX */
    {   /* 0042694b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042694c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042694d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0042694e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0042694f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426952 RET 0x4 */
}
__attribute__((noinline)) void fn_00426955(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 00426955 MOV ECX,dword ptr [ESI + 0x10] */
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 00426958 MOV EDX,dword ptr [ESI + 0xc] */
    c->r[0] = (c->r[4] + 0x20u);  /* 0042695b LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0042695f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426960 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426961 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426962 MOV ECX,EDI */
    {   /* 00426964 CALL 0x421380 */
        c->r[4] -= 4; wr32(c->r[4], 0x426969u);
        recomp_call(c, 0x421380u);
    }
    c->eip = 0x426964u; recomp_jump(c, 0x426969u); return;
}
__attribute__((noinline)) void fn_00426969(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 00426969 MOV ECX,dword ptr [ESI + 0x18] */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0042696c MOV EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 00426970 MOV dword ptr [EAX + 0x4],ECX */
    c->r[2] = rd32((c->r[6] + 0x14u));  /* 00426973 MOV EDX,dword ptr [ESI + 0x14] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 00426976 MOV dword ptr [EAX],EDX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426978 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0042697c MOV dword ptr FS:[0x0],ECX */
    {   /* 00426983 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426984 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426985 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426986 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426987 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042698a RET 0x4 */
}
__attribute__((noinline)) void fn_0042698d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0042698d MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00426990 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426991 MOV ECX,EDI */
    {   /* 00426993 CALL 0x4212d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x426998u);
        recomp_call(c, 0x4212d0u);
    }
    c->eip = 0x426993u; recomp_jump(c, 0x426998u); return;
}
__attribute__((noinline)) void fn_00426998(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426998 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0042699c MOV dword ptr FS:[0x0],ECX */
    {   /* 004269a3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004269a4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004269a5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004269a6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004269a7 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004269aa RET 0x4 */
}
__attribute__((noinline)) void fn_004269ad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 004269ad MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 004269b0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004269b1 MOV ECX,EDI */
    {   /* 004269b3 CALL 0x41e2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4269b8u);
        recomp_call(c, 0x41e2b0u);
    }
    c->eip = 0x4269b3u; recomp_jump(c, 0x4269b8u); return;
}
__attribute__((noinline)) void fn_004269b8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004269b8 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004269bc MOV dword ptr FS:[0x0],ECX */
    {   /* 004269c3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004269c4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004269c5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004269c6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004269c7 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004269ca RET 0x4 */
}
__attribute__((noinline)) void fn_004269cd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 004269cd MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 004269d0 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[6] + 0x19u))) & 0xffu);  /* 004269d2 MOV DL,byte ptr [ESI + 0x19] */
    {   /* 004269d5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x18u))) & 0xffu);  /* 004269d7 MOV AL,byte ptr [ESI + 0x18] */
    {   /* 004269da PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[6] + 0x10u));  /* 004269db MOV EDX,dword ptr [ESI + 0x10] */
    {   /* 004269de PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004269df MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 004269e2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004269e3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004269e4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004269e5 MOV ECX,EDI */
    {   /* 004269e7 CALL 0x424210 */
        c->r[4] -= 4; wr32(c->r[4], 0x4269ecu);
        recomp_call(c, 0x424210u);
    }
    c->eip = 0x4269e7u; recomp_jump(c, 0x4269ecu); return;
}
__attribute__((noinline)) void fn_004269ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004269ec MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004269f0 MOV dword ptr FS:[0x0],ECX */
    {   /* 004269f7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004269f8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004269f9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004269fa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004269fb ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004269fe RET 0x4 */
}
__attribute__((noinline)) void fn_00426a01(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 00426a01 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 00426a04 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426a05 MOV ECX,EDI */
    {   /* 00426a07 CALL 0x41e420 */
        c->r[4] -= 4; wr32(c->r[4], 0x426a0cu);
        recomp_call(c, 0x41e420u);
    }
    c->eip = 0x426a07u; recomp_jump(c, 0x426a0cu); return;
}
__attribute__((noinline)) void fn_00426a0c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426a0c MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426a10 MOV dword ptr FS:[0x0],ECX */
    {   /* 00426a17 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426a18 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426a19 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426a1a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426a1b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426a1e RET 0x4 */
}
__attribute__((noinline)) void fn_00426a21(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0xcu));  /* 00426a21 MOV ESI,dword ptr [ESI + 0xc] */
    {   /* 00426a24 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426a26u; recomp_jump(c, 0x426ba0u); return; }  /* 00426a26 JE 0x426ba0 */
    c->eip = 0x426a26u; recomp_jump(c, 0x426a2cu); return;
}
__attribute__((noinline)) void fn_00426a2c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 00426a2c LEA ESP,dword ptr [ESP] */
    c->eip = 0x426a2cu; recomp_jump(c, 0x426a30u); return;
}
__attribute__((noinline)) void fn_00426a30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00426a30 MOV EAX,dword ptr [ESI] */
    {   /* 00426a32 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x426a34u; recomp_jump(c, 0x426a46u); return; }  /* 00426a34 JE 0x426a46 */
    c->eip = 0x426a34u; recomp_jump(c, 0x426a36u); return;
}
__attribute__((noinline)) void fn_00426a36(X86 *RECOMP_CTX c) {
    {   /* 00426a36 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x4u))) & 0xffu);  /* 00426a38 MOV DL,byte ptr [EAX + 0x4] */
    c->r[0] = rd32(c->r[0]);  /* 00426a3b MOV EAX,dword ptr [EAX] */
    c->r[1] = c->r[7];  /* 00426a3d MOV ECX,EDI */
    {   /* 00426a3f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426a40 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426a41 CALL 0x41e800 */
        c->r[4] -= 4; wr32(c->r[4], 0x426a46u);
        recomp_call(c, 0x41e800u);
    }
    c->eip = 0x426a41u; recomp_jump(c, 0x426a46u); return;
}
__attribute__((noinline)) void fn_00426a46(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 00426a46 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 00426a49 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x426a4bu; recomp_jump(c, 0x426a30u); return; }  /* 00426a4b JNE 0x426a30 */
    c->eip = 0x426a4bu; recomp_jump(c, 0x426a4du); return;
}
__attribute__((noinline)) void fn_00426a4d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426a4d MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426a51 MOV dword ptr FS:[0x0],ECX */
    {   /* 00426a58 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426a59 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426a5a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426a5b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426a5c ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426a5f RET 0x4 */
}
__attribute__((noinline)) void fn_00426a62(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 00426a62 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 00426a65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426a66 MOV ECX,EDI */
    {   /* 00426a68 CALL 0x41d210 */
        c->r[4] -= 4; wr32(c->r[4], 0x426a6du);
        recomp_call(c, 0x41d210u);
    }
    c->eip = 0x426a68u; recomp_jump(c, 0x426a6du); return;
}
__attribute__((noinline)) void fn_00426a6d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426a6d MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426a71 MOV dword ptr FS:[0x0],ECX */
    {   /* 00426a78 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426a79 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426a7a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426a7b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426a7c ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426a7f RET 0x4 */
}
__attribute__((noinline)) void fn_00426a82(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 00426a82 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 00426a85 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426a86 MOV ECX,EDI */
    {   /* 00426a88 CALL 0x41ea20 */
        c->r[4] -= 4; wr32(c->r[4], 0x426a8du);
        recomp_call(c, 0x41ea20u);
    }
    c->eip = 0x426a88u; recomp_jump(c, 0x426a8du); return;
}
__attribute__((noinline)) void fn_00426a8d(X86 *RECOMP_CTX c) {
    {   /* 00426a8d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x10u))) & 0xffu);  /* 00426a8f MOV AL,byte ptr [ESI + 0x10] */
    c->r[1] = c->r[7];  /* 00426a92 MOV ECX,EDI */
    {   /* 00426a94 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426a95 CALL 0x41eb20 */
        c->r[4] -= 4; wr32(c->r[4], 0x426a9au);
        recomp_call(c, 0x41eb20u);
    }
    c->eip = 0x426a95u; recomp_jump(c, 0x426a9au); return;
}
__attribute__((noinline)) void fn_00426a9a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426a9a MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426a9e MOV dword ptr FS:[0x0],ECX */
    {   /* 00426aa5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426aa6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426aa7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426aa8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426aa9 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426aac RET 0x4 */
}
__attribute__((noinline)) void fn_00426aaf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 00426aaf MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 00426ab2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426ab3 MOV ECX,EDI */
    {   /* 00426ab5 CALL 0x41ed50 */
        c->r[4] -= 4; wr32(c->r[4], 0x426abau);
        recomp_call(c, 0x41ed50u);
    }
    c->eip = 0x426ab5u; recomp_jump(c, 0x426abau); return;
}
__attribute__((noinline)) void fn_00426aba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426aba MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426abe MOV dword ptr FS:[0x0],ECX */
    {   /* 00426ac5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426ac6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426ac7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426ac8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426ac9 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426acc RET 0x4 */
}
__attribute__((noinline)) void fn_00426acf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 00426acf MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 00426ad2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426ad3 MOV ECX,EDI */
    {   /* 00426ad5 CALL 0x41ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x426adau);
        recomp_call(c, 0x41ee20u);
    }
    c->eip = 0x426ad5u; recomp_jump(c, 0x426adau); return;
}
__attribute__((noinline)) void fn_00426ada(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426ada MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426ade MOV dword ptr FS:[0x0],ECX */
    {   /* 00426ae5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426ae6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426ae7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426ae8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426ae9 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426aec RET 0x4 */
}
__attribute__((noinline)) void fn_00426aef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00426aef MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00426af2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426af3 MOV ECX,EDI */
    {   /* 00426af5 CALL 0x41efc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x426afau);
        recomp_call(c, 0x41efc0u);
    }
    c->eip = 0x426af5u; recomp_jump(c, 0x426afau); return;
}
__attribute__((noinline)) void fn_00426afa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426afa MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426afe MOV dword ptr FS:[0x0],ECX */
    {   /* 00426b05 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426b06 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426b07 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426b08 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426b09 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426b0c RET 0x4 */
}
__attribute__((noinline)) void fn_00426b0f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 00426b0f MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 00426b12 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426b13 MOV ECX,EDI */
    {   /* 00426b15 CALL 0x41f460 */
        c->r[4] -= 4; wr32(c->r[4], 0x426b1au);
        recomp_call(c, 0x41f460u);
    }
    c->eip = 0x426b15u; recomp_jump(c, 0x426b1au); return;
}
__attribute__((noinline)) void fn_00426b1a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426b1a MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426b1e MOV dword ptr FS:[0x0],ECX */
    {   /* 00426b25 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426b26 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426b27 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426b28 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426b29 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426b2c RET 0x4 */
}
__attribute__((noinline)) void fn_00426b2f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 00426b2f MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 00426b32 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426b33 MOV ECX,EDI */
    {   /* 00426b35 CALL 0x41eef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x426b3au);
        recomp_call(c, 0x41eef0u);
    }
    c->eip = 0x426b35u; recomp_jump(c, 0x426b3au); return;
}
__attribute__((noinline)) void fn_00426b3a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426b3a MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426b3e MOV dword ptr FS:[0x0],ECX */
    {   /* 00426b45 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426b46 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426b47 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426b48 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426b49 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426b4c RET 0x4 */
}
__attribute__((noinline)) void fn_00426b4f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00426b4f MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00426b52 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426b53 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426b55 MOV ECX,EDI */
    {   /* 00426b57 CALL 0x421990 */
        c->r[4] -= 4; wr32(c->r[4], 0x426b5cu);
        recomp_call(c, 0x421990u);
    }
    c->eip = 0x426b57u; recomp_jump(c, 0x426b5cu); return;
}
__attribute__((noinline)) void fn_00426b5c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426b5c MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426b60 MOV dword ptr FS:[0x0],ECX */
    {   /* 00426b67 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426b68 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426b69 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426b6a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426b6b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426b6e RET 0x4 */
}
__attribute__((noinline)) void fn_00426b71(X86 *RECOMP_CTX c) {
    {   /* 00426b71 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426b73 MOV ECX,EDI */
    {   /* 00426b75 CALL 0x41dd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x426b7au);
        recomp_call(c, 0x41dd70u);
    }
    c->eip = 0x426b75u; recomp_jump(c, 0x426b7au); return;
}
__attribute__((noinline)) void fn_00426b7a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426b7a MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426b7e MOV dword ptr FS:[0x0],ECX */
    {   /* 00426b85 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426b86 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426b87 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00426b88 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426b89 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426b8c RET 0x4 */
}
__attribute__((noinline)) void fn_00426b8f(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint8_t)c->r[1]);  /* 00426b8f MOVZX ECX,CL */
    {   /* 00426b92 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426b93 PUSH 0x9f107c */
        uint32_t v_ = 0x9f107cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426b98 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x426b9du);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x426b98u; recomp_jump(c, 0x426b9du); return;
}
__attribute__((noinline)) void fn_00426b9d(X86 *RECOMP_CTX c) {
    {   /* 00426b9d ADD ESP,0x8 */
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
    c->eip = 0x426b9du; recomp_jump(c, 0x426ba0u); return;
}
__attribute__((noinline)) void fn_00426ba0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00426ba0 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00426ba4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426ba5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426ba6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00426ba7 MOV dword ptr FS:[0x0],ECX */
    {   /* 00426bae POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00426baf ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426bb2 RET 0x4 */
}
__attribute__((noinline)) void fn_00426ce0(X86 *RECOMP_CTX c) {
    {   /* 00426ce0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426ce1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00426ce3 MOV EDI,ECX */
    {   /* 00426ce5 CALL 0x41cef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x426ceau);
        recomp_call(c, 0x41cef0u);
    }
    c->eip = 0x426ce5u; recomp_jump(c, 0x426ceau); return;
}
__attribute__((noinline)) void fn_00426cea(X86 *RECOMP_CTX c) {
    {   /* 00426cea PUSH 0x9f10b0 */
        uint32_t v_ = 0x9f10b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5b00u;  /* 00426cef MOV ECX,0xad5b00 */
    {   /* 00426cf4 CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x426cf9u);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x426cf4u; recomp_jump(c, 0x426cf9u); return;
}
__attribute__((noinline)) void fn_00426cf9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00426cf9 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 00426cfd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426cffu; recomp_jump(c, 0x426d20u); return; }  /* 00426cff JE 0x426d20 */
    c->eip = 0x426cffu; recomp_jump(c, 0x426d01u); return;
}
__attribute__((noinline)) void fn_00426d01(X86 *RECOMP_CTX c) {
    {   /* 00426d01 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 00426d02 MOV ESI,dword ptr [EAX + 0x4] */
    {   /* 00426d05 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426d07u; recomp_jump(c, 0x426d1fu); return; }  /* 00426d07 JE 0x426d1f */
    c->eip = 0x426d07u; recomp_jump(c, 0x426d09u); return;
}
__attribute__((noinline)) void fn_00426d09(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 00426d09 LEA ESP,dword ptr [ESP] */
    c->eip = 0x426d09u; recomp_jump(c, 0x426d10u); return;
}
__attribute__((noinline)) void fn_00426d10(X86 *RECOMP_CTX c) {
    {   /* 00426d10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426d11 MOV ECX,EDI */
    {   /* 00426d13 CALL 0x426350 */
        c->r[4] -= 4; wr32(c->r[4], 0x426d18u);
        recomp_call(c, 0x426350u);
    }
    c->eip = 0x426d13u; recomp_jump(c, 0x426d18u); return;
}
__attribute__((noinline)) void fn_00426d18(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 00426d18 MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 00426d1b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x426d1du; recomp_jump(c, 0x426d10u); return; }  /* 00426d1d JNE 0x426d10 */
    c->eip = 0x426d1du; recomp_jump(c, 0x426d1fu); return;
}
__attribute__((noinline)) void fn_00426d1f(X86 *RECOMP_CTX c) {
    {   /* 00426d1f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x426d1fu; recomp_jump(c, 0x426d20u); return;
}
__attribute__((noinline)) void fn_00426d20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b00u;  /* 00426d20 MOV ECX,0xad5b00 */
    {   /* 00426d25 CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x426d2au);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x426d25u; recomp_jump(c, 0x426d2au); return;
}
__attribute__((noinline)) void fn_00426d2a(X86 *RECOMP_CTX c) {
    {   /* 00426d2a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426d2b RET 0x4 */
}
__attribute__((noinline)) void fn_00426d30(X86 *RECOMP_CTX c) {
    {   /* 00426d30 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426d31 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426d32 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 00426d33 MOV EBP,ECX */
    {   /* 00426d35 PUSH 0x9f10c8 */
        uint32_t v_ = 0x9f10c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5b00u;  /* 00426d3a MOV ECX,0xad5b00 */
    {   /* 00426d3f CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x426d44u);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x426d3fu; recomp_jump(c, 0x426d44u); return;
}
__attribute__((noinline)) void fn_00426d44(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00426d44 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 00426d48 MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 00426d4b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426d4du; recomp_jump(c, 0x426db5u); return; }  /* 00426d4d JE 0x426db5 */
    c->eip = 0x426d4du; recomp_jump(c, 0x426d4fu); return;
}
__attribute__((noinline)) void fn_00426d4f(X86 *RECOMP_CTX c) {
    {   /* 00426d4f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x426d4fu; recomp_jump(c, 0x426d50u); return;
}
__attribute__((noinline)) void fn_00426d50(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0x4u)));  /* 00426d50 MOVZX EAX,byte ptr [ESI + 0x4] */
    {   /* 00426d54 ADD EAX,-0x12 */
        uint32_t a_ = c->r[0], b_ = 0xffffffeeu;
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
    {   /* 00426d57 CMP EAX,0x43 */
        uint32_t a_ = c->r[0], b_ = 0x43u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00426d5a MOV BL,0x1 */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x426d5cu; recomp_jump(c, 0x426da5u); return; }  /* 00426d5c JA 0x426da5 */
    c->eip = 0x426d5cu; recomp_jump(c, 0x426d5eu); return;
}
__attribute__((noinline)) void fn_00426d5e(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x426dd4u)));  /* 00426d5e MOVZX EAX,byte ptr [EAX + 0x426dd4] */
    {   /* 00426d65 JMP dword ptr [EAX*0x4 + 0x426dc8] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x426dc8u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_00426d6c(X86 *RECOMP_CTX c) {
    {   /* 00426d6c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00426d6d MOV ECX,EBP */
    {   /* 00426d6f CALL 0x426350 */
        c->r[4] -= 4; wr32(c->r[4], 0x426d74u);
        recomp_call(c, 0x426350u);
    }
    c->eip = 0x426d6fu; recomp_jump(c, 0x426d74u); return;
}
__attribute__((noinline)) void fn_00426d74(X86 *RECOMP_CTX c) {
    {   /* 00426d74 CMP byte ptr [ESI + 0x4],0x37 */
        uint32_t ad_ = (c->r[6] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x37u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426d78u; recomp_jump(c, 0x426da5u); return; }  /* 00426d78 JE 0x426da5 */
    c->eip = 0x426d78u; recomp_jump(c, 0x426d7au); return;
}
__attribute__((noinline)) void fn_00426d7a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 00426d7a MOV AL,byte ptr [ESP + 0x18] */
    {   /* 00426d7e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x426d80u; recomp_jump(c, 0x426da5u); return; }  /* 00426d80 JNE 0x426da5 */
    c->eip = 0x426d80u; recomp_jump(c, 0x426d82u); return;
}
__attribute__((noinline)) void fn_00426d82(X86 *RECOMP_CTX c) {
    {   /* 00426d82 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x426d84u; recomp_jump(c, 0x426d98u); return;  /* 00426d84 JMP 0x426d98 */
}
__attribute__((noinline)) void fn_00426d86(X86 *RECOMP_CTX c) {
    {   /* 00426d86 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00426d87 MOV ECX,EBP */
    {   /* 00426d89 CALL 0x426350 */
        c->r[4] -= 4; wr32(c->r[4], 0x426d8eu);
        recomp_call(c, 0x426350u);
    }
    c->eip = 0x426d89u; recomp_jump(c, 0x426d8eu); return;
}
__attribute__((noinline)) void fn_00426d8e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 00426d8e MOV AL,byte ptr [ESP + 0x18] */
    {   /* 00426d92 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x426d94u; recomp_jump(c, 0x426da5u); return; }  /* 00426d94 JNE 0x426da5 */
    c->eip = 0x426d94u; recomp_jump(c, 0x426d96u); return;
}
__attribute__((noinline)) void fn_00426d96(X86 *RECOMP_CTX c) {
    {   /* 00426d96 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x426d96u; recomp_jump(c, 0x426d98u); return;
}
__attribute__((noinline)) void fn_00426d98(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00426d98 MOV ECX,EDI */
    {   /* 00426d9a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426d9b CALL 0x41fcb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x426da0u);
        recomp_call(c, 0x41fcb0u);
    }
    c->eip = 0x426d9bu; recomp_jump(c, 0x426da0u); return;
}
__attribute__((noinline)) void fn_00426da0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 00426da0 MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 00426da3 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x426da3u; recomp_jump(c, 0x426da5u); return;
}
__attribute__((noinline)) void fn_00426da5(X86 *RECOMP_CTX c) {
    {   /* 00426da5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426da7u; recomp_jump(c, 0x426db4u); return; }  /* 00426da7 JE 0x426db4 */
    c->eip = 0x426da7u; recomp_jump(c, 0x426da9u); return;
}
__attribute__((noinline)) void fn_00426da9(X86 *RECOMP_CTX c) {
    {   /* 00426da9 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426dabu; recomp_jump(c, 0x426db0u); return; }  /* 00426dab JE 0x426db0 */
    c->eip = 0x426dabu; recomp_jump(c, 0x426dadu); return;
}
__attribute__((noinline)) void fn_00426dad(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 00426dad MOV ESI,dword ptr [ESI + 0x8] */
    c->eip = 0x426dadu; recomp_jump(c, 0x426db0u); return;
}
__attribute__((noinline)) void fn_00426db0(X86 *RECOMP_CTX c) {
    {   /* 00426db0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x426db2u; recomp_jump(c, 0x426d50u); return; }  /* 00426db2 JNE 0x426d50 */
    c->eip = 0x426db2u; recomp_jump(c, 0x426db4u); return;
}
__attribute__((noinline)) void fn_00426db4(X86 *RECOMP_CTX c) {
    {   /* 00426db4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x426db4u; recomp_jump(c, 0x426db5u); return;
}
__attribute__((noinline)) void fn_00426db5(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b00u;  /* 00426db5 MOV ECX,0xad5b00 */
    {   /* 00426dba CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x426dbfu);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x426dbau; recomp_jump(c, 0x426dbfu); return;
}
__attribute__((noinline)) void fn_00426dbf(X86 *RECOMP_CTX c) {
    {   /* 00426dbf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426dc0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00426dc1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00426dc2 RET 0x8 */
}
__attribute__((noinline)) void fn_00426e20(X86 *RECOMP_CTX c) {
    {   /* 00426e20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426e21 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00426e22 MOV EDI,ECX */
    {   /* 00426e24 PUSH 0x9f10ec */
        uint32_t v_ = 0x9f10ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5b00u;  /* 00426e29 MOV ECX,0xad5b00 */
    {   /* 00426e2e CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x426e33u);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x426e2eu; recomp_jump(c, 0x426e33u); return;
}
__attribute__((noinline)) void fn_00426e33(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00426e33 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 00426e37 MOV ESI,dword ptr [EAX + 0x4] */
    {   /* 00426e3a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426e3cu; recomp_jump(c, 0x426e69u); return; }  /* 00426e3c JE 0x426e69 */
    c->eip = 0x426e3cu; recomp_jump(c, 0x426e3eu); return;
}
__attribute__((noinline)) void fn_00426e3e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 00426e3e MOV EDI,EDI */
    c->eip = 0x426e3eu; recomp_jump(c, 0x426e40u); return;
}
__attribute__((noinline)) void fn_00426e40(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0x4u)));  /* 00426e40 MOVZX EAX,byte ptr [ESI + 0x4] */
    {   /* 00426e44 ADD EAX,-0x12 */
        uint32_t a_ = c->r[0], b_ = 0xffffffeeu;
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
    {   /* 00426e47 CMP EAX,0x43 */
        uint32_t a_ = c->r[0], b_ = 0x43u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x426e4au; recomp_jump(c, 0x426e62u); return; }  /* 00426e4a JA 0x426e62 */
    c->eip = 0x426e4au; recomp_jump(c, 0x426e4cu); return;
}
__attribute__((noinline)) void fn_00426e4c(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x426e80u)));  /* 00426e4c MOVZX ECX,byte ptr [EAX + 0x426e80] */
    {   /* 00426e53 JMP dword ptr [ECX*0x4 + 0x426e78] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x426e78u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_00426e5a(X86 *RECOMP_CTX c) {
    {   /* 00426e5a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426e5b MOV ECX,EDI */
    {   /* 00426e5d CALL 0x426350 */
        c->r[4] -= 4; wr32(c->r[4], 0x426e62u);
        recomp_call(c, 0x426350u);
    }
    c->eip = 0x426e5du; recomp_jump(c, 0x426e62u); return;
}
__attribute__((noinline)) void fn_00426e62(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 00426e62 MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 00426e65 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x426e67u; recomp_jump(c, 0x426e40u); return; }  /* 00426e67 JNE 0x426e40 */
    c->eip = 0x426e67u; recomp_jump(c, 0x426e69u); return;
}
__attribute__((noinline)) void fn_00426e69(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b00u;  /* 00426e69 MOV ECX,0xad5b00 */
    {   /* 00426e6e CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x426e73u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x426e6eu; recomp_jump(c, 0x426e73u); return;
}
__attribute__((noinline)) void fn_00426e73(X86 *RECOMP_CTX c) {
    {   /* 00426e73 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00426e74 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00426e75 RET 0x4 */
}
__attribute__((noinline)) void fn_00426ed0(X86 *RECOMP_CTX c) {
    {   /* 00426ed0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426ed2 PUSH 0x975a9b */
        uint32_t v_ = 0x975a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00426ed7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00426edd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00426ede MOV dword ptr FS:[0x0],ESP */
    {   /* 00426ee5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426ee6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426ee7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426ee8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 00426ee9 MOV EBX,ECX */
    {   /* 00426eeb PUSH 0x9f111c */
        uint32_t v_ = 0x9f111cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5b00u;  /* 00426ef0 MOV ECX,0xad5b00 */
    {   /* 00426ef5 CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x426efau);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x426ef5u; recomp_jump(c, 0x426efau); return;
}
__attribute__((noinline)) void fn_00426efa(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 00426efa MOV EDI,dword ptr [ESP + 0x20] */
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 00426efe MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 00426f01 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426f03u; recomp_jump(c, 0x427011u); return; }  /* 00426f03 JE 0x427011 */
    c->eip = 0x426f03u; recomp_jump(c, 0x426f09u); return;
}
__attribute__((noinline)) void fn_00426f09(X86 *RECOMP_CTX c) {
    {   /* 00426f09 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[3];  /* 00426f0a LEA EBX,dword ptr [EBX] */
    c->eip = 0x426f0au; recomp_jump(c, 0x426f10u); return;
}
__attribute__((noinline)) void fn_00426f10(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0x4u)));  /* 00426f10 MOVZX EAX,byte ptr [ESI + 0x4] */
    {   /* 00426f14 ADD EAX,-0x12 */
        uint32_t a_ = c->r[0], b_ = 0xffffffeeu;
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
    {   /* 00426f17 CMP EAX,0x36 */
        uint32_t a_ = c->r[0], b_ = 0x36u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 00426f1a MOV byte ptr [ESP + 0x24],0x1 */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x426f1fu; recomp_jump(c, 0x426ff9u); return; }  /* 00426f1f JA 0x426ff9 */
    c->eip = 0x426f1fu; recomp_jump(c, 0x426f25u); return;
}
__attribute__((noinline)) void fn_00426f25(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x42703cu)));  /* 00426f25 MOVZX EAX,byte ptr [EAX + 0x42703c] */
    {   /* 00426f2c JMP dword ptr [EAX*0x4 + 0x427030] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x427030u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_00426f33(X86 *RECOMP_CTX c) {
    {   /* 00426f33 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00426f34 MOV ECX,EBX */
    {   /* 00426f36 CALL 0x426350 */
        c->r[4] -= 4; wr32(c->r[4], 0x426f3bu);
        recomp_call(c, 0x426350u);
    }
    c->eip = 0x426f36u; recomp_jump(c, 0x426f3bu); return;
}
__attribute__((noinline)) void fn_00426f3b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 00426f3b MOV AL,byte ptr [ESP + 0x28] */
    {   /* 00426f3f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426f41u; recomp_jump(c, 0x426ff9u); return; }  /* 00426f41 JE 0x426ff9 */
    c->eip = 0x426f41u; recomp_jump(c, 0x426f47u); return;
}
__attribute__((noinline)) void fn_00426f47(X86 *RECOMP_CTX c) {
    {   /* 00426f47 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426f49 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426f4a MOV ECX,EDI */
    {   /* 00426f4c CALL 0x41fcb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x426f51u);
        recomp_call(c, 0x41fcb0u);
    }
    c->eip = 0x426f4cu; recomp_jump(c, 0x426f51u); return;
}
__attribute__((noinline)) void fn_00426f51(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 00426f51 MOV ESI,dword ptr [EDI + 0x4] */
    wr8((c->r[4] + 0x24u), (uint8_t)(0x0u));  /* 00426f54 MOV byte ptr [ESP + 0x24],0x0 */
    c->eip = 0x426f59u; recomp_jump(c, 0x426ff9u); return;  /* 00426f59 JMP 0x426ff9 */
}
__attribute__((noinline)) void fn_00426f5e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 00426f5e MOV AL,byte ptr [ESP + 0x28] */
    {   /* 00426f62 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426f64u; recomp_jump(c, 0x426f82u); return; }  /* 00426f64 JE 0x426f82 */
    c->eip = 0x426f64u; recomp_jump(c, 0x426f66u); return;
}
__attribute__((noinline)) void fn_00426f66(X86 *RECOMP_CTX c) {
    {   /* 00426f66 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00426f67 MOV ECX,EBX */
    {   /* 00426f69 CALL 0x426350 */
        c->r[4] -= 4; wr32(c->r[4], 0x426f6eu);
        recomp_call(c, 0x426350u);
    }
    c->eip = 0x426f69u; recomp_jump(c, 0x426f6eu); return;
}
__attribute__((noinline)) void fn_00426f6e(X86 *RECOMP_CTX c) {
    {   /* 00426f6e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426f70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426f71 MOV ECX,EDI */
    {   /* 00426f73 CALL 0x41fcb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x426f78u);
        recomp_call(c, 0x41fcb0u);
    }
    c->eip = 0x426f73u; recomp_jump(c, 0x426f78u); return;
}
__attribute__((noinline)) void fn_00426f78(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 00426f78 MOV ESI,dword ptr [EDI + 0x4] */
    wr8((c->r[4] + 0x24u), (uint8_t)(0x0u));  /* 00426f7b MOV byte ptr [ESP + 0x24],0x0 */
    c->eip = 0x426f80u; recomp_jump(c, 0x426ff9u); return;  /* 00426f80 JMP 0x426ff9 */
}
__attribute__((noinline)) void fn_00426f82(X86 *RECOMP_CTX c) {
    {   /* 00426f82 PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426f84 MOV ECX,EDI */
    {   /* 00426f86 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x426f8bu);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x426f86u; recomp_jump(c, 0x426f8bu); return;
}
__attribute__((noinline)) void fn_00426f8b(X86 *RECOMP_CTX c) {
    {   /* 00426f8b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426f8du; recomp_jump(c, 0x426f94u); return; }  /* 00426f8d JE 0x426f94 */
    c->eip = 0x426f8du; recomp_jump(c, 0x426f8fu); return;
}
__attribute__((noinline)) void fn_00426f8f(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[0] + 0xcu));  /* 00426f8f MOV EBP,dword ptr [EAX + 0xc] */
    c->eip = 0x426f92u; recomp_jump(c, 0x426f96u); return;  /* 00426f92 JMP 0x426f96 */
}
__attribute__((noinline)) void fn_00426f94(X86 *RECOMP_CTX c) {
    {   /* 00426f94 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x426f94u; recomp_jump(c, 0x426f96u); return;
}
__attribute__((noinline)) void fn_00426f96(X86 *RECOMP_CTX c) {
    {   /* 00426f96 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00426f98 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x426f9du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x426f98u; recomp_jump(c, 0x426f9du); return;
}
__attribute__((noinline)) void fn_00426f9d(X86 *RECOMP_CTX c) {
    {   /* 00426f9d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00426fa0 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 00426fa4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 00426fa6 MOV dword ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x426faeu; recomp_jump(c, 0x426fbau); return; }  /* 00426fae JE 0x426fba */
    c->eip = 0x426faeu; recomp_jump(c, 0x426fb0u); return;
}
__attribute__((noinline)) void fn_00426fb0(X86 *RECOMP_CTX c) {
    {   /* 00426fb0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00426fb1 MOV ECX,EAX */
    {   /* 00426fb3 CALL 0x428170 */
        c->r[4] -= 4; wr32(c->r[4], 0x426fb8u);
        recomp_call(c, 0x428170u);
    }
    c->eip = 0x426fb3u; recomp_jump(c, 0x426fb8u); return;
}
__attribute__((noinline)) void fn_00426fb8(X86 *RECOMP_CTX c) {
    c->eip = 0x426fb8u; recomp_jump(c, 0x426fbcu); return;  /* 00426fb8 JMP 0x426fbc */
}
__attribute__((noinline)) void fn_00426fba(X86 *RECOMP_CTX c) {
    {   /* 00426fba XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x426fbau; recomp_jump(c, 0x426fbcu); return;
}
__attribute__((noinline)) void fn_00426fbc(X86 *RECOMP_CTX c) {
    {   /* 00426fbc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00426fbd MOV ECX,EBX */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 00426fbf MOV dword ptr [ESP + 0x20],0xffffffff */
    {   /* 00426fc7 CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x426fccu);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x426fc7u; recomp_jump(c, 0x426fccu); return;
}
__attribute__((noinline)) void fn_00426fcc(X86 *RECOMP_CTX c) {
    {   /* 00426fcc PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00426fce MOV ECX,EDI */
    {   /* 00426fd0 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x426fd5u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x426fd0u; recomp_jump(c, 0x426fd5u); return;
}
__attribute__((noinline)) void fn_00426fd5(X86 *RECOMP_CTX c) {
    {   /* 00426fd5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426fd7u; recomp_jump(c, 0x426fdeu); return; }  /* 00426fd7 JE 0x426fde */
    c->eip = 0x426fd7u; recomp_jump(c, 0x426fd9u); return;
}
__attribute__((noinline)) void fn_00426fd9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 00426fd9 MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = 0x426fdcu; recomp_jump(c, 0x426fe0u); return;  /* 00426fdc JMP 0x426fe0 */
}
__attribute__((noinline)) void fn_00426fde(X86 *RECOMP_CTX c) {
    {   /* 00426fde XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x426fdeu; recomp_jump(c, 0x426fe0u); return;
}
__attribute__((noinline)) void fn_00426fe0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00426fe0 MOV ECX,EAX */
    {   /* 00426fe2 CALL 0x4f1dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x426fe7u);
        recomp_call(c, 0x4f1dc0u);
    }
    c->eip = 0x426fe2u; recomp_jump(c, 0x426fe7u); return;
}
__attribute__((noinline)) void fn_00426fe7(X86 *RECOMP_CTX c) {
    {   /* 00426fe7 PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00426fe9 MOV ECX,EBX */
    c->r[5] = c->r[0];  /* 00426feb MOV EBP,EAX */
    {   /* 00426fed CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x426ff2u);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x426fedu; recomp_jump(c, 0x426ff2u); return;
}
__attribute__((noinline)) void fn_00426ff2(X86 *RECOMP_CTX c) {
    {   /* 00426ff2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426ff4u; recomp_jump(c, 0x426ff9u); return; }  /* 00426ff4 JE 0x426ff9 */
    c->eip = 0x426ff4u; recomp_jump(c, 0x426ff6u); return;
}
__attribute__((noinline)) void fn_00426ff6(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[5]));  /* 00426ff6 MOV dword ptr [EAX + 0x10],EBP */
    c->eip = 0x426ff6u; recomp_jump(c, 0x426ff9u); return;
}
__attribute__((noinline)) void fn_00426ff9(X86 *RECOMP_CTX c) {
    {   /* 00426ff9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x426ffbu; recomp_jump(c, 0x427010u); return; }  /* 00426ffb JE 0x427010 */
    c->eip = 0x426ffbu; recomp_jump(c, 0x426ffdu); return;
}
__attribute__((noinline)) void fn_00426ffd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x24u))) & 0xffu);  /* 00426ffd MOV AL,byte ptr [ESP + 0x24] */
    {   /* 00427001 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x427003u; recomp_jump(c, 0x427008u); return; }  /* 00427003 JE 0x427008 */
    c->eip = 0x427003u; recomp_jump(c, 0x427005u); return;
}
__attribute__((noinline)) void fn_00427005(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 00427005 MOV ESI,dword ptr [ESI + 0x8] */
    c->eip = 0x427005u; recomp_jump(c, 0x427008u); return;
}
__attribute__((noinline)) void fn_00427008(X86 *RECOMP_CTX c) {
    {   /* 00427008 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42700au; recomp_jump(c, 0x426f10u); return; }  /* 0042700a JNE 0x426f10 */
    c->eip = 0x42700au; recomp_jump(c, 0x427010u); return;
}
__attribute__((noinline)) void fn_00427010(X86 *RECOMP_CTX c) {
    {   /* 00427010 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x427010u; recomp_jump(c, 0x427011u); return;
}
__attribute__((noinline)) void fn_00427011(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b00u;  /* 00427011 MOV ECX,0xad5b00 */
    {   /* 00427016 CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x42701bu);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x427016u; recomp_jump(c, 0x42701bu); return;
}
__attribute__((noinline)) void fn_0042701b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0042701b MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0042701f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00427020 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00427021 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00427022 MOV dword ptr FS:[0x0],ECX */
    {   /* 00427029 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0042702c RET 0x8 */
}
__attribute__((noinline)) void fn_00427080(X86 *RECOMP_CTX c) {
    {   /* 00427080 SUB ESP,0x8 */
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
    {   /* 00427083 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427084 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427085 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427086 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 00427087 MOV EBP,ECX */
    {   /* 00427089 PUSH 0x9f1528 */
        uint32_t v_ = 0x9f1528u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5b00u;  /* 0042708e MOV ECX,0xad5b00 */
    {   /* 00427093 CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x427098u);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x427093u; recomp_jump(c, 0x427098u); return;
}
__attribute__((noinline)) void fn_00427098(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 00427098 MOV EBX,dword ptr [ESP + 0x1c] */
    c->r[6] = rd32((c->r[5] + 0x4u));  /* 0042709c MOV ESI,dword ptr [EBP + 0x4] */
    {   /* 0042709f PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004270a1 MOV ECX,EBX */
    {   /* 004270a3 CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4270a8u);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x4270a3u; recomp_jump(c, 0x4270a8u); return;
}
__attribute__((noinline)) void fn_004270a8(X86 *RECOMP_CTX c) {
    {   /* 004270a8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 004270aa MOV EDI,EAX */
    if (c->eflags_zf) { c->eip = 0x4270acu; recomp_jump(c, 0x427524u); return; }  /* 004270ac JE 0x427524 */
    c->eip = 0x4270acu; recomp_jump(c, 0x4270b2u); return;
}
__attribute__((noinline)) void fn_004270b2(X86 *RECOMP_CTX c) {
    c->eip = 0x4270b2u; recomp_jump(c, 0x4270c0u); return;  /* 004270b2 JMP 0x4270c0 */
}
__attribute__((noinline)) void fn_004270b4(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 004270b4 MOV EBX,dword ptr [ESP + 0x1c] */
    c->eip = 0x4270b8u; recomp_jump(c, 0x4270c0u); return;  /* 004270b8 JMP 0x4270c0 */
}
__attribute__((noinline)) void fn_004270c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 004270c0 MOV EAX,dword ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 004270c3 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0x4u)));  /* 004270c7 MOVZX EAX,byte ptr [ESI + 0x4] */
    {   /* 004270cb ADD EAX,-0x5 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffbu;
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
    {   /* 004270ce CMP EAX,0x53 */
        uint32_t a_ = c->r[0], b_ = 0x53u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4270d1u; recomp_jump(c, 0x427518u); return; }  /* 004270d1 JA 0x427518 */
    c->eip = 0x4270d1u; recomp_jump(c, 0x4270d7u); return;
}
__attribute__((noinline)) void fn_004270d7(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x427570u)));  /* 004270d7 MOVZX ECX,byte ptr [EAX + 0x427570] */
    {   /* 004270de JMP dword ptr [ECX*0x4 + 0x427538] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x427538u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_004270e5(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0xcu));  /* 004270e5 MOV EBX,dword ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 004270e8 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 004270eb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4270edu; recomp_jump(c, 0x427518u); return; }  /* 004270ed JE 0x427518 */
    c->eip = 0x4270edu; recomp_jump(c, 0x4270f3u); return;
}
__attribute__((noinline)) void fn_004270f3(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 004270f3 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 004270f7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004270f8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004270f9 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 004270fd CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x427102u);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x4270fdu; recomp_jump(c, 0x427102u); return;
}
__attribute__((noinline)) void fn_00427102(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00427102 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00427106 ADD ESP,0x8 */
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
    {   /* 00427109 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042710b PUSH 0xab03c8 */
        uint32_t v_ = 0xab03c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427110 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427115 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427117 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427118 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x42711du);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x427118u; recomp_jump(c, 0x42711du); return;
}
__attribute__((noinline)) void fn_0042711d(X86 *RECOMP_CTX c) {
    {   /* 0042711d ADD ESP,0x4 */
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
    {   /* 00427120 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427121 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x427126u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x427121u; recomp_jump(c, 0x427126u); return;
}
__attribute__((noinline)) void fn_00427126(X86 *RECOMP_CTX c) {
    {   /* 00427126 ADD ESP,0x14 */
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
    {   /* 00427129 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[0]));  /* 0042712b MOV dword ptr [EBX + 0x4],EAX */
    if (!c->eflags_zf) { c->eip = 0x42712eu; recomp_jump(c, 0x427518u); return; }  /* 0042712e JNE 0x427518 */
    c->eip = 0x42712eu; recomp_jump(c, 0x427134u); return;
}
__attribute__((noinline)) void fn_00427134(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00427134 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00427138 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427139 PUSH 0x9f14e8 */
        uint32_t v_ = 0x9f14e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x42713eu; recomp_jump(c, 0x427506u); return;  /* 0042713e JMP 0x427506 */
}
__attribute__((noinline)) void fn_00427143(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 00427143 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 00427146 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427147 CALL 0x429e40 */
        c->r[4] -= 4; wr32(c->r[4], 0x42714cu);
        recomp_call(c, 0x429e40u);
    }
    c->eip = 0x427147u; recomp_jump(c, 0x42714cu); return;
}
__attribute__((noinline)) void fn_0042714c(X86 *RECOMP_CTX c) {
    {   /* 0042714c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42714eu; recomp_jump(c, 0x427518u); return; }  /* 0042714e JNE 0x427518 */
    c->eip = 0x42714eu; recomp_jump(c, 0x427154u); return;
}
__attribute__((noinline)) void fn_00427154(X86 *RECOMP_CTX c) {
    c->eip = 0x427154u; recomp_jump(c, 0x42750eu); return;  /* 00427154 JMP 0x42750e */
}
__attribute__((noinline)) void fn_00427159(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 00427159 MOV EDX,dword ptr [ESI + 0xc] */
    c->r[0] = (c->r[4] + 0x10u);  /* 0042715c LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00427160 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427161 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 00427162 MOV dword ptr [ESP + 0x18],EDX */
    {   /* 00427166 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x42716bu);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x427166u; recomp_jump(c, 0x42716bu); return;
}
__attribute__((noinline)) void fn_0042716b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0042716b MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0042716f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427170 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x427175u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x427170u; recomp_jump(c, 0x427175u); return;
}
__attribute__((noinline)) void fn_00427175(X86 *RECOMP_CTX c) {
    {   /* 00427175 ADD ESP,0xc */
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
    {   /* 00427178 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0042717a MOV dword ptr [ESI + 0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x42717du; recomp_jump(c, 0x427518u); return; }  /* 0042717d JNE 0x427518 */
    c->eip = 0x42717du; recomp_jump(c, 0x427183u); return;
}
__attribute__((noinline)) void fn_00427183(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00427183 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 00427187 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427188 PUSH 0x9f14a0 */
        uint32_t v_ = 0x9f14a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x42718du; recomp_jump(c, 0x427506u); return;  /* 0042718d JMP 0x427506 */
}
__attribute__((noinline)) void fn_00427192(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00427192 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = (c->r[4] + 0x10u);  /* 00427195 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00427199 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042719a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0042719b MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0042719f CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x4271a4u);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x42719fu; recomp_jump(c, 0x4271a4u); return;
}
__attribute__((noinline)) void fn_004271a4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 004271a4 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 004271a8 ADD ESP,0x8 */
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
    {   /* 004271ab PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004271ad PUSH 0xab03b0 */
        uint32_t v_ = 0xab03b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004271b2 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004271b7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004271b9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004271ba CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4271bfu);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4271bau; recomp_jump(c, 0x4271bfu); return;
}
__attribute__((noinline)) void fn_004271bf(X86 *RECOMP_CTX c) {
    {   /* 004271bf ADD ESP,0x4 */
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
    {   /* 004271c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004271c3 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4271c8u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4271c3u; recomp_jump(c, 0x4271c8u); return;
}
__attribute__((noinline)) void fn_004271c8(X86 *RECOMP_CTX c) {
    {   /* 004271c8 ADD ESP,0x14 */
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
    {   /* 004271cb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 004271cd MOV dword ptr [ESI + 0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x4271d0u; recomp_jump(c, 0x427518u); return; }  /* 004271d0 JNE 0x427518 */
    c->eip = 0x4271d0u; recomp_jump(c, 0x4271d6u); return;
}
__attribute__((noinline)) void fn_004271d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004271d6 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004271da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004271db PUSH 0x9f1450 */
        uint32_t v_ = 0x9f1450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4271e0u; recomp_jump(c, 0x427506u); return;  /* 004271e0 JMP 0x427506 */
}
__attribute__((noinline)) void fn_004271e5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 004271e5 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = (c->r[4] + 0x10u);  /* 004271e8 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 004271ec PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004271ed PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 004271ee MOV dword ptr [ESP + 0x18],ECX */
    {   /* 004271f2 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x4271f7u);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x4271f2u; recomp_jump(c, 0x4271f7u); return;
}
__attribute__((noinline)) void fn_004271f7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 004271f7 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 004271fb ADD ESP,0x8 */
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
    {   /* 004271fe PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427200 PUSH 0xaaf868 */
        uint32_t v_ = 0xaaf868u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427205 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042720a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042720c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042720d CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x427212u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x42720du; recomp_jump(c, 0x427212u); return;
}
__attribute__((noinline)) void fn_00427212(X86 *RECOMP_CTX c) {
    {   /* 00427212 ADD ESP,0x4 */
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
    {   /* 00427215 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427216 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x42721bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x427216u; recomp_jump(c, 0x42721bu); return;
}
__attribute__((noinline)) void fn_0042721b(X86 *RECOMP_CTX c) {
    {   /* 0042721b ADD ESP,0x14 */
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
    {   /* 0042721e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 00427220 MOV dword ptr [ESI + 0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x427223u; recomp_jump(c, 0x427518u); return; }  /* 00427223 JNE 0x427518 */
    c->eip = 0x427223u; recomp_jump(c, 0x427229u); return;
}
__attribute__((noinline)) void fn_00427229(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00427229 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0042722d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042722e PUSH 0x9f1410 */
        uint32_t v_ = 0x9f1410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x427233u; recomp_jump(c, 0x427506u); return;  /* 00427233 JMP 0x427506 */
}
__attribute__((noinline)) void fn_00427238(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 00427238 MOV EDX,dword ptr [ESI + 0xc] */
    c->r[0] = (c->r[4] + 0x10u);  /* 0042723b LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0042723f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427240 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 00427241 MOV dword ptr [ESP + 0x18],EDX */
    {   /* 00427245 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x42724au);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x427245u; recomp_jump(c, 0x42724au); return;
}
__attribute__((noinline)) void fn_0042724a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0042724a MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0042724e ADD ESP,0x8 */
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
    {   /* 00427251 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427253 PUSH 0xab03fc */
        uint32_t v_ = 0xab03fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427258 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042725d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042725f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427260 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x427265u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x427260u; recomp_jump(c, 0x427265u); return;
}
__attribute__((noinline)) void fn_00427265(X86 *RECOMP_CTX c) {
    {   /* 00427265 ADD ESP,0x4 */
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
    {   /* 00427268 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427269 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x42726eu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x427269u; recomp_jump(c, 0x42726eu); return;
}
__attribute__((noinline)) void fn_0042726e(X86 *RECOMP_CTX c) {
    {   /* 0042726e ADD ESP,0x14 */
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
    {   /* 00427271 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 00427273 MOV dword ptr [ESI + 0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x427276u; recomp_jump(c, 0x427518u); return; }  /* 00427276 JNE 0x427518 */
    c->eip = 0x427276u; recomp_jump(c, 0x42727cu); return;
}
__attribute__((noinline)) void fn_0042727c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0042727c MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 00427280 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427281 PUSH 0x9f13d0 */
        uint32_t v_ = 0x9f13d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x427286u; recomp_jump(c, 0x427506u); return;  /* 00427286 JMP 0x427506 */
}
__attribute__((noinline)) void fn_0042728b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0042728b MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = (c->r[4] + 0x10u);  /* 0042728e LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00427292 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427293 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00427294 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 00427298 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x42729du);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x427298u; recomp_jump(c, 0x42729du); return;
}
__attribute__((noinline)) void fn_0042729d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0042729d MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 004272a1 ADD ESP,0x8 */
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
    {   /* 004272a4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004272a6 PUSH 0xab03e0 */
        uint32_t v_ = 0xab03e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004272ab PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004272b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004272b2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004272b3 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4272b8u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4272b3u; recomp_jump(c, 0x4272b8u); return;
}
__attribute__((noinline)) void fn_004272b8(X86 *RECOMP_CTX c) {
    {   /* 004272b8 ADD ESP,0x4 */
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
    {   /* 004272bb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004272bc CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4272c1u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4272bcu; recomp_jump(c, 0x4272c1u); return;
}
__attribute__((noinline)) void fn_004272c1(X86 *RECOMP_CTX c) {
    {   /* 004272c1 ADD ESP,0x14 */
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
    {   /* 004272c4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 004272c6 MOV dword ptr [ESI + 0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x4272c9u; recomp_jump(c, 0x427518u); return; }  /* 004272c9 JNE 0x427518 */
    c->eip = 0x4272c9u; recomp_jump(c, 0x4272cfu); return;
}
__attribute__((noinline)) void fn_004272cf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004272cf MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004272d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004272d4 PUSH 0x9f1388 */
        uint32_t v_ = 0x9f1388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4272d9u; recomp_jump(c, 0x427506u); return;  /* 004272d9 JMP 0x427506 */
}
__attribute__((noinline)) void fn_004272de(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 004272de MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = (c->r[4] + 0x10u);  /* 004272e1 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 004272e5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004272e6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 004272e7 MOV dword ptr [ESP + 0x18],ECX */
    {   /* 004272eb CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x4272f0u);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x4272ebu; recomp_jump(c, 0x4272f0u); return;
}
__attribute__((noinline)) void fn_004272f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 004272f0 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 004272f4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004272f5 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4272fau);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4272f5u; recomp_jump(c, 0x4272fau); return;
}
__attribute__((noinline)) void fn_004272fa(X86 *RECOMP_CTX c) {
    {   /* 004272fa ADD ESP,0xc */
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
    {   /* 004272fd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 004272ff MOV dword ptr [ESI + 0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x427302u; recomp_jump(c, 0x427518u); return; }  /* 00427302 JNE 0x427518 */
    c->eip = 0x427302u; recomp_jump(c, 0x427308u); return;
}
__attribute__((noinline)) void fn_00427308(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00427308 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0042730c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042730d PUSH 0x9f1320 */
        uint32_t v_ = 0x9f1320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x427312u; recomp_jump(c, 0x427506u); return;  /* 00427312 JMP 0x427506 */
}
__attribute__((noinline)) void fn_00427317(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 00427317 MOV EDX,dword ptr [ESI + 0xc] */
    c->r[0] = (c->r[4] + 0x10u);  /* 0042731a LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0042731e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042731f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 00427320 MOV dword ptr [ESP + 0x18],EDX */
    {   /* 00427324 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x427329u);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x427324u; recomp_jump(c, 0x427329u); return;
}
__attribute__((noinline)) void fn_00427329(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00427329 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0042732d ADD ESP,0x8 */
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
    {   /* 00427330 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427332 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427337 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042733c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042733e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042733f CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x427344u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x42733fu; recomp_jump(c, 0x427344u); return;
}
__attribute__((noinline)) void fn_00427344(X86 *RECOMP_CTX c) {
    {   /* 00427344 ADD ESP,0x4 */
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
    {   /* 00427347 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427348 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x42734du);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x427348u; recomp_jump(c, 0x42734du); return;
}
__attribute__((noinline)) void fn_0042734d(X86 *RECOMP_CTX c) {
    {   /* 0042734d ADD ESP,0x14 */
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
    {   /* 00427350 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 00427352 MOV dword ptr [ESI + 0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x427355u; recomp_jump(c, 0x427366u); return; }  /* 00427355 JNE 0x427366 */
    c->eip = 0x427355u; recomp_jump(c, 0x427357u); return;
}
__attribute__((noinline)) void fn_00427357(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00427357 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0042735b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042735c PUSH 0x9f12c8 */
        uint32_t v_ = 0x9f12c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x427361u; recomp_jump(c, 0x427506u); return;  /* 00427361 JMP 0x427506 */
}
__attribute__((noinline)) void fn_00427366(X86 *RECOMP_CTX c) {
    {   /* 00427366 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427368 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042736d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427372 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427374 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427375 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x42737au);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x427375u; recomp_jump(c, 0x42737au); return;
}
__attribute__((noinline)) void fn_0042737a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0042737a MOV EBX,EAX */
    {   /* 0042737c ADD ESP,0x14 */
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
    {   /* 0042737f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x427381u; recomp_jump(c, 0x42739fu); return; }  /* 00427381 JE 0x42739f */
    c->eip = 0x427381u; recomp_jump(c, 0x427383u); return;
}
__attribute__((noinline)) void fn_00427383(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00427383 MOV ECX,EBX */
    {   /* 00427385 CALL 0x4d8360 */
        c->r[4] -= 4; wr32(c->r[4], 0x42738au);
        recomp_call(c, 0x4d8360u);
    }
    c->eip = 0x427385u; recomp_jump(c, 0x42738au); return;
}
__attribute__((noinline)) void fn_0042738a(X86 *RECOMP_CTX c) {
    {   /* 0042738a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42738cu; recomp_jump(c, 0x42739fu); return; }  /* 0042738c JE 0x42739f */
    c->eip = 0x42738cu; recomp_jump(c, 0x42738eu); return;
}
__attribute__((noinline)) void fn_0042738e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0042738e MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 00427391 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427392 ADD ECX,0x44 */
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
    {   /* 00427395 CALL 0x4243e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42739au);
        recomp_call(c, 0x4243e0u);
    }
    c->eip = 0x427395u; recomp_jump(c, 0x42739au); return;
}
__attribute__((noinline)) void fn_0042739a(X86 *RECOMP_CTX c) {
    c->eip = 0x42739au; recomp_jump(c, 0x427518u); return;  /* 0042739a JMP 0x427518 */
}
__attribute__((noinline)) void fn_0042739f(X86 *RECOMP_CTX c) {
    {   /* 0042739f PUSH 0x9f1294 */
        uint32_t v_ = 0x9f1294u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004273a4 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4273a9u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4273a4u; recomp_jump(c, 0x4273a9u); return;
}
__attribute__((noinline)) void fn_004273a9(X86 *RECOMP_CTX c) {
    {   /* 004273a9 ADD ESP,0x4 */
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
    c->eip = 0x4273acu; recomp_jump(c, 0x42750eu); return;  /* 004273ac JMP 0x42750e */
}
__attribute__((noinline)) void fn_004273b1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004273b1 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = (c->r[4] + 0x10u);  /* 004273b4 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 004273b8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004273b9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004273ba MOV dword ptr [ESP + 0x18],EAX */
    {   /* 004273be CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x4273c3u);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x4273beu; recomp_jump(c, 0x4273c3u); return;
}
__attribute__((noinline)) void fn_004273c3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 004273c3 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 004273c7 ADD ESP,0x8 */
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
    {   /* 004273ca PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004273cc PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004273d1 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004273d6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004273d8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004273d9 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4273deu);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4273d9u; recomp_jump(c, 0x4273deu); return;
}
__attribute__((noinline)) void fn_004273de(X86 *RECOMP_CTX c) {
    {   /* 004273de ADD ESP,0x4 */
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
    {   /* 004273e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004273e2 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4273e7u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4273e2u; recomp_jump(c, 0x4273e7u); return;
}
__attribute__((noinline)) void fn_004273e7(X86 *RECOMP_CTX c) {
    {   /* 004273e7 ADD ESP,0x14 */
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
    {   /* 004273ea TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 004273ec MOV dword ptr [ESI + 0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x4273efu; recomp_jump(c, 0x427518u); return; }  /* 004273ef JNE 0x427518 */
    c->eip = 0x4273efu; recomp_jump(c, 0x4273f5u); return;
}
__attribute__((noinline)) void fn_004273f5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004273f5 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004273f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004273fa PUSH 0x9f1230 */
        uint32_t v_ = 0x9f1230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4273ffu; recomp_jump(c, 0x427506u); return;  /* 004273ff JMP 0x427506 */
}
__attribute__((noinline)) void fn_00427404(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 00427404 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = (c->r[4] + 0x10u);  /* 00427407 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0042740b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042740c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0042740d MOV dword ptr [ESP + 0x18],ECX */
    {   /* 00427411 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x427416u);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x427411u; recomp_jump(c, 0x427416u); return;
}
__attribute__((noinline)) void fn_00427416(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00427416 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0042741a ADD ESP,0x8 */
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
    {   /* 0042741d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042741f PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427424 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427429 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042742b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042742c CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x427431u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x42742cu; recomp_jump(c, 0x427431u); return;
}
__attribute__((noinline)) void fn_00427431(X86 *RECOMP_CTX c) {
    {   /* 00427431 ADD ESP,0x4 */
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
    {   /* 00427434 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427435 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x42743au);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x427435u; recomp_jump(c, 0x42743au); return;
}
__attribute__((noinline)) void fn_0042743a(X86 *RECOMP_CTX c) {
    {   /* 0042743a ADD ESP,0x14 */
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
    {   /* 0042743d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0042743f MOV dword ptr [ESI + 0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x427442u; recomp_jump(c, 0x427518u); return; }  /* 00427442 JNE 0x427518 */
    c->eip = 0x427442u; recomp_jump(c, 0x427448u); return;
}
__attribute__((noinline)) void fn_00427448(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00427448 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0042744c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042744d PUSH 0x9f11d8 */
        uint32_t v_ = 0x9f11d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x427452u; recomp_jump(c, 0x427506u); return;  /* 00427452 JMP 0x427506 */
}
__attribute__((noinline)) void fn_00427457(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 00427457 MOV EDX,dword ptr [ESI + 0xc] */
    c->r[0] = (c->r[4] + 0x10u);  /* 0042745a LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0042745e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042745f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 00427460 MOV dword ptr [ESP + 0x18],EDX */
    {   /* 00427464 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x427469u);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x427464u; recomp_jump(c, 0x427469u); return;
}
__attribute__((noinline)) void fn_00427469(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00427469 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0042746d ADD ESP,0x8 */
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
    {   /* 00427470 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427472 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427477 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042747c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042747e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042747f CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x427484u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x42747fu; recomp_jump(c, 0x427484u); return;
}
__attribute__((noinline)) void fn_00427484(X86 *RECOMP_CTX c) {
    {   /* 00427484 ADD ESP,0x4 */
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
    {   /* 00427487 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427488 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x42748du);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x427488u; recomp_jump(c, 0x42748du); return;
}
__attribute__((noinline)) void fn_0042748d(X86 *RECOMP_CTX c) {
    {   /* 0042748d ADD ESP,0x14 */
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
    {   /* 00427490 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 00427492 MOV dword ptr [ESI + 0xc],EAX */
    if (c->eflags_zf) { c->eip = 0x427495u; recomp_jump(c, 0x4274a9u); return; }  /* 00427495 JE 0x4274a9 */
    c->eip = 0x427495u; recomp_jump(c, 0x427497u); return;
}
__attribute__((noinline)) void fn_00427497(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00427497 MOV ECX,EAX */
    {   /* 00427499 CALL 0x4cdc90 */
        c->r[4] -= 4; wr32(c->r[4], 0x42749eu);
        recomp_call(c, 0x4cdc90u);
    }
    c->eip = 0x427499u; recomp_jump(c, 0x42749eu); return;
}
__attribute__((noinline)) void fn_0042749e(X86 *RECOMP_CTX c) {
    {   /* 0042749e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4274a0u; recomp_jump(c, 0x4274a9u); return; }  /* 004274a0 JNE 0x4274a9 */
    c->eip = 0x4274a0u; recomp_jump(c, 0x4274a2u); return;
}
__attribute__((noinline)) void fn_004274a2(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 004274a2 MOV dword ptr [ESI + 0xc],0x0 */
    c->eip = 0x4274a2u; recomp_jump(c, 0x4274a9u); return;
}
__attribute__((noinline)) void fn_004274a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004274a9 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 004274ac TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4274aeu; recomp_jump(c, 0x427518u); return; }  /* 004274ae JNE 0x427518 */
    c->eip = 0x4274aeu; recomp_jump(c, 0x4274b0u); return;
}
__attribute__((noinline)) void fn_004274b0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 004274b0 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 004274b4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004274b5 PUSH 0x9f1190 */
        uint32_t v_ = 0x9f1190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4274bau; recomp_jump(c, 0x427506u); return;  /* 004274ba JMP 0x427506 */
}
__attribute__((noinline)) void fn_004274bc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004274bc MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = (c->r[4] + 0x10u);  /* 004274bf LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 004274c3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004274c4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004274c5 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 004274c9 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x4274ceu);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x4274c9u; recomp_jump(c, 0x4274ceu); return;
}
__attribute__((noinline)) void fn_004274ce(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 004274ce MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 004274d2 ADD ESP,0x8 */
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
    {   /* 004274d5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004274d7 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004274dc PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004274e1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004274e3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004274e4 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4274e9u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4274e4u; recomp_jump(c, 0x4274e9u); return;
}
__attribute__((noinline)) void fn_004274e9(X86 *RECOMP_CTX c) {
    {   /* 004274e9 ADD ESP,0x4 */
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
    {   /* 004274ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004274ed CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4274f2u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4274edu; recomp_jump(c, 0x4274f2u); return;
}
__attribute__((noinline)) void fn_004274f2(X86 *RECOMP_CTX c) {
    {   /* 004274f2 ADD ESP,0x14 */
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
    {   /* 004274f5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 004274f7 MOV dword ptr [ESI + 0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x4274fau; recomp_jump(c, 0x427518u); return; }  /* 004274fa JNE 0x427518 */
    c->eip = 0x4274fau; recomp_jump(c, 0x4274fcu); return;
}
__attribute__((noinline)) void fn_004274fc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004274fc MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00427500 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427501 PUSH 0x9f1140 */
        uint32_t v_ = 0x9f1140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x427501u; recomp_jump(c, 0x427506u); return;
}
__attribute__((noinline)) void fn_00427506(X86 *RECOMP_CTX c) {
    {   /* 00427506 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42750bu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x427506u; recomp_jump(c, 0x42750bu); return;
}
__attribute__((noinline)) void fn_0042750b(X86 *RECOMP_CTX c) {
    {   /* 0042750b ADD ESP,0x8 */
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
    c->eip = 0x42750bu; recomp_jump(c, 0x42750eu); return;
}
__attribute__((noinline)) void fn_0042750e(X86 *RECOMP_CTX c) {
    {   /* 0042750e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00427510 MOV ECX,EBP */
    {   /* 00427512 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00427513 CALL 0x41fcb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x427518u);
        recomp_call(c, 0x41fcb0u);
    }
    c->eip = 0x427513u; recomp_jump(c, 0x427518u); return;
}
__attribute__((noinline)) void fn_00427518(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 00427518 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0042751c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42751eu; recomp_jump(c, 0x4270b4u); return; }  /* 0042751e JNE 0x4270b4 */
    c->eip = 0x42751eu; recomp_jump(c, 0x427524u); return;
}
__attribute__((noinline)) void fn_00427524(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5b00u;  /* 00427524 MOV ECX,0xad5b00 */
    {   /* 00427529 CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x42752eu);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x427529u; recomp_jump(c, 0x42752eu); return;
}
__attribute__((noinline)) void fn_0042752e(X86 *RECOMP_CTX c) {
    {   /* 0042752e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042752f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00427530 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00427531 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00427532 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00427535 RET 0x4 */
}
bool unit_0042608a(X86* c, uint32_t va) {
    switch (va) {
    case 0x42608a: fn_0042608a(c); return true;
    case 0x42608e: fn_0042608e(c); return true;
    case 0x4260a2: fn_004260a2(c); return true;
    case 0x4260ab: fn_004260ab(c); return true;
    case 0x4260b6: fn_004260b6(c); return true;
    case 0x4260bf: fn_004260bf(c); return true;
    case 0x4260c5: fn_004260c5(c); return true;
    case 0x4260c8: fn_004260c8(c); return true;
    case 0x4260d2: fn_004260d2(c); return true;
    case 0x4260dd: fn_004260dd(c); return true;
    case 0x4260e1: fn_004260e1(c); return true;
    case 0x4260e6: fn_004260e6(c); return true;
    case 0x4260e8: fn_004260e8(c); return true;
    case 0x4260ef: fn_004260ef(c); return true;
    case 0x426105: fn_00426105(c); return true;
    case 0x426112: fn_00426112(c); return true;
    case 0x426116: fn_00426116(c); return true;
    case 0x426119: fn_00426119(c); return true;
    case 0x426123: fn_00426123(c); return true;
    case 0x42612a: fn_0042612a(c); return true;
    case 0x426133: fn_00426133(c); return true;
    case 0x42613b: fn_0042613b(c); return true;
    case 0x42614f: fn_0042614f(c); return true;
    case 0x426158: fn_00426158(c); return true;
    case 0x42615f: fn_0042615f(c); return true;
    case 0x426163: fn_00426163(c); return true;
    case 0x42616a: fn_0042616a(c); return true;
    case 0x42617a: fn_0042617a(c); return true;
    case 0x42617f: fn_0042617f(c); return true;
    case 0x426185: fn_00426185(c); return true;
    case 0x42618c: fn_0042618c(c); return true;
    case 0x426191: fn_00426191(c); return true;
    case 0x426193: fn_00426193(c); return true;
    case 0x42619b: fn_0042619b(c); return true;
    case 0x4261a0: fn_004261a0(c); return true;
    case 0x4261af: fn_004261af(c); return true;
    case 0x4261b4: fn_004261b4(c); return true;
    case 0x4261bc: fn_004261bc(c); return true;
    case 0x4261cd: fn_004261cd(c); return true;
    case 0x4261d6: fn_004261d6(c); return true;
    case 0x4261da: fn_004261da(c); return true;
    case 0x4261e1: fn_004261e1(c); return true;
    case 0x4261f5: fn_004261f5(c); return true;
    case 0x4261fe: fn_004261fe(c); return true;
    case 0x42620b: fn_0042620b(c); return true;
    case 0x42620f: fn_0042620f(c); return true;
    case 0x42621c: fn_0042621c(c); return true;
    case 0x426233: fn_00426233(c); return true;
    case 0x426239: fn_00426239(c); return true;
    case 0x426240: fn_00426240(c); return true;
    case 0x426247: fn_00426247(c); return true;
    case 0x42624d: fn_0042624d(c); return true;
    case 0x426263: fn_00426263(c); return true;
    case 0x42626c: fn_0042626c(c); return true;
    case 0x426275: fn_00426275(c); return true;
    case 0x42627c: fn_0042627c(c); return true;
    case 0x42628c: fn_0042628c(c); return true;
    case 0x426291: fn_00426291(c); return true;
    case 0x426297: fn_00426297(c); return true;
    case 0x42629e: fn_0042629e(c); return true;
    case 0x4262a4: fn_004262a4(c); return true;
    case 0x4262a9: fn_004262a9(c); return true;
    case 0x4262ac: fn_004262ac(c); return true;
    case 0x4262b0: fn_004262b0(c); return true;
    case 0x4262b9: fn_004262b9(c); return true;
    case 0x4262bd: fn_004262bd(c); return true;
    case 0x4262c4: fn_004262c4(c); return true;
    case 0x4262d8: fn_004262d8(c); return true;
    case 0x4262e1: fn_004262e1(c); return true;
    case 0x4262ec: fn_004262ec(c); return true;
    case 0x426300: fn_00426300(c); return true;
    case 0x42630a: fn_0042630a(c); return true;
    case 0x42630e: fn_0042630e(c); return true;
    case 0x426315: fn_00426315(c); return true;
    case 0x42631e: fn_0042631e(c); return true;
    case 0x426320: fn_00426320(c); return true;
    case 0x426325: fn_00426325(c); return true;
    case 0x426326: fn_00426326(c); return true;
    case 0x42632d: fn_0042632d(c); return true;
    case 0x426331: fn_00426331(c); return true;
    case 0x426349: fn_00426349(c); return true;
    case 0x426350: fn_00426350(c); return true;
    case 0x426379: fn_00426379(c); return true;
    case 0x42637f: fn_0042637f(c); return true;
    case 0x426387: fn_00426387(c); return true;
    case 0x426399: fn_00426399(c); return true;
    case 0x4263a7: fn_004263a7(c); return true;
    case 0x4263b0: fn_004263b0(c); return true;
    case 0x4263b6: fn_004263b6(c); return true;
    case 0x4263bd: fn_004263bd(c); return true;
    case 0x4263cc: fn_004263cc(c); return true;
    case 0x4263d4: fn_004263d4(c); return true;
    case 0x4263d6: fn_004263d6(c); return true;
    case 0x4263d8: fn_004263d8(c); return true;
    case 0x4263ea: fn_004263ea(c); return true;
    case 0x426442: fn_00426442(c); return true;
    case 0x42644e: fn_0042644e(c); return true;
    case 0x426463: fn_00426463(c); return true;
    case 0x42646e: fn_0042646e(c); return true;
    case 0x426483: fn_00426483(c); return true;
    case 0x42648e: fn_0042648e(c); return true;
    case 0x4264a3: fn_004264a3(c); return true;
    case 0x4264ae: fn_004264ae(c); return true;
    case 0x4264c3: fn_004264c3(c); return true;
    case 0x4264d1: fn_004264d1(c); return true;
    case 0x4264e6: fn_004264e6(c); return true;
    case 0x4264f0: fn_004264f0(c); return true;
    case 0x426505: fn_00426505(c); return true;
    case 0x426512: fn_00426512(c); return true;
    case 0x426527: fn_00426527(c); return true;
    case 0x426532: fn_00426532(c); return true;
    case 0x426547: fn_00426547(c); return true;
    case 0x42654e: fn_0042654e(c); return true;
    case 0x426563: fn_00426563(c); return true;
    case 0x426570: fn_00426570(c); return true;
    case 0x426585: fn_00426585(c); return true;
    case 0x426590: fn_00426590(c); return true;
    case 0x42659d: fn_0042659d(c); return true;
    case 0x4265b2: fn_004265b2(c); return true;
    case 0x4265bd: fn_004265bd(c); return true;
    case 0x4265d2: fn_004265d2(c); return true;
    case 0x4265df: fn_004265df(c); return true;
    case 0x4265f4: fn_004265f4(c); return true;
    case 0x4265ff: fn_004265ff(c); return true;
    case 0x426614: fn_00426614(c); return true;
    case 0x42661f: fn_0042661f(c); return true;
    case 0x426634: fn_00426634(c); return true;
    case 0x426640: fn_00426640(c); return true;
    case 0x426655: fn_00426655(c); return true;
    case 0x426660: fn_00426660(c); return true;
    case 0x42666b: fn_0042666b(c); return true;
    case 0x426680: fn_00426680(c); return true;
    case 0x42668b: fn_0042668b(c); return true;
    case 0x4266a0: fn_004266a0(c); return true;
    case 0x4266a7: fn_004266a7(c); return true;
    case 0x4266ae: fn_004266ae(c); return true;
    case 0x4266b8: fn_004266b8(c); return true;
    case 0x4266ba: fn_004266ba(c); return true;
    case 0x4266d7: fn_004266d7(c); return true;
    case 0x4266ec: fn_004266ec(c); return true;
    case 0x4266f3: fn_004266f3(c); return true;
    case 0x426706: fn_00426706(c); return true;
    case 0x42670d: fn_0042670d(c); return true;
    case 0x42670f: fn_0042670f(c); return true;
    case 0x426722: fn_00426722(c); return true;
    case 0x42672a: fn_0042672a(c); return true;
    case 0x42673f: fn_0042673f(c); return true;
    case 0x426746: fn_00426746(c); return true;
    case 0x426759: fn_00426759(c); return true;
    case 0x426760: fn_00426760(c); return true;
    case 0x426762: fn_00426762(c); return true;
    case 0x426775: fn_00426775(c); return true;
    case 0x42677d: fn_0042677d(c); return true;
    case 0x426792: fn_00426792(c); return true;
    case 0x4267a7: fn_004267a7(c); return true;
    case 0x4267be: fn_004267be(c); return true;
    case 0x4267d2: fn_004267d2(c); return true;
    case 0x4267e7: fn_004267e7(c); return true;
    case 0x4267f2: fn_004267f2(c); return true;
    case 0x426807: fn_00426807(c); return true;
    case 0x426812: fn_00426812(c); return true;
    case 0x426827: fn_00426827(c); return true;
    case 0x426832: fn_00426832(c); return true;
    case 0x42683c: fn_0042683c(c); return true;
    case 0x426844: fn_00426844(c); return true;
    case 0x42684b: fn_0042684b(c); return true;
    case 0x426860: fn_00426860(c); return true;
    case 0x42686b: fn_0042686b(c); return true;
    case 0x426870: fn_00426870(c); return true;
    case 0x426878: fn_00426878(c); return true;
    case 0x42687f: fn_0042687f(c); return true;
    case 0x426894: fn_00426894(c); return true;
    case 0x42689f: fn_0042689f(c); return true;
    case 0x4268b4: fn_004268b4(c); return true;
    case 0x4268bf: fn_004268bf(c); return true;
    case 0x4268d4: fn_004268d4(c); return true;
    case 0x4268df: fn_004268df(c); return true;
    case 0x4268f4: fn_004268f4(c); return true;
    case 0x4268ff: fn_004268ff(c); return true;
    case 0x426914: fn_00426914(c); return true;
    case 0x42691f: fn_0042691f(c); return true;
    case 0x426934: fn_00426934(c); return true;
    case 0x426940: fn_00426940(c); return true;
    case 0x426955: fn_00426955(c); return true;
    case 0x426969: fn_00426969(c); return true;
    case 0x42698d: fn_0042698d(c); return true;
    case 0x426998: fn_00426998(c); return true;
    case 0x4269ad: fn_004269ad(c); return true;
    case 0x4269b8: fn_004269b8(c); return true;
    case 0x4269cd: fn_004269cd(c); return true;
    case 0x4269ec: fn_004269ec(c); return true;
    case 0x426a01: fn_00426a01(c); return true;
    case 0x426a0c: fn_00426a0c(c); return true;
    case 0x426a21: fn_00426a21(c); return true;
    case 0x426a2c: fn_00426a2c(c); return true;
    case 0x426a30: fn_00426a30(c); return true;
    case 0x426a36: fn_00426a36(c); return true;
    case 0x426a46: fn_00426a46(c); return true;
    case 0x426a4d: fn_00426a4d(c); return true;
    case 0x426a62: fn_00426a62(c); return true;
    case 0x426a6d: fn_00426a6d(c); return true;
    case 0x426a82: fn_00426a82(c); return true;
    case 0x426a8d: fn_00426a8d(c); return true;
    case 0x426a9a: fn_00426a9a(c); return true;
    case 0x426aaf: fn_00426aaf(c); return true;
    case 0x426aba: fn_00426aba(c); return true;
    case 0x426acf: fn_00426acf(c); return true;
    case 0x426ada: fn_00426ada(c); return true;
    case 0x426aef: fn_00426aef(c); return true;
    case 0x426afa: fn_00426afa(c); return true;
    case 0x426b0f: fn_00426b0f(c); return true;
    case 0x426b1a: fn_00426b1a(c); return true;
    case 0x426b2f: fn_00426b2f(c); return true;
    case 0x426b3a: fn_00426b3a(c); return true;
    case 0x426b4f: fn_00426b4f(c); return true;
    case 0x426b5c: fn_00426b5c(c); return true;
    case 0x426b71: fn_00426b71(c); return true;
    case 0x426b7a: fn_00426b7a(c); return true;
    case 0x426b8f: fn_00426b8f(c); return true;
    case 0x426b9d: fn_00426b9d(c); return true;
    case 0x426ba0: fn_00426ba0(c); return true;
    case 0x426ce0: fn_00426ce0(c); return true;
    case 0x426cea: fn_00426cea(c); return true;
    case 0x426cf9: fn_00426cf9(c); return true;
    case 0x426d01: fn_00426d01(c); return true;
    case 0x426d09: fn_00426d09(c); return true;
    case 0x426d10: fn_00426d10(c); return true;
    case 0x426d18: fn_00426d18(c); return true;
    case 0x426d1f: fn_00426d1f(c); return true;
    case 0x426d20: fn_00426d20(c); return true;
    case 0x426d2a: fn_00426d2a(c); return true;
    case 0x426d30: fn_00426d30(c); return true;
    case 0x426d44: fn_00426d44(c); return true;
    case 0x426d4f: fn_00426d4f(c); return true;
    case 0x426d50: fn_00426d50(c); return true;
    case 0x426d5e: fn_00426d5e(c); return true;
    case 0x426d6c: fn_00426d6c(c); return true;
    case 0x426d74: fn_00426d74(c); return true;
    case 0x426d7a: fn_00426d7a(c); return true;
    case 0x426d82: fn_00426d82(c); return true;
    case 0x426d86: fn_00426d86(c); return true;
    case 0x426d8e: fn_00426d8e(c); return true;
    case 0x426d96: fn_00426d96(c); return true;
    case 0x426d98: fn_00426d98(c); return true;
    case 0x426da0: fn_00426da0(c); return true;
    case 0x426da5: fn_00426da5(c); return true;
    case 0x426da9: fn_00426da9(c); return true;
    case 0x426dad: fn_00426dad(c); return true;
    case 0x426db0: fn_00426db0(c); return true;
    case 0x426db4: fn_00426db4(c); return true;
    case 0x426db5: fn_00426db5(c); return true;
    case 0x426dbf: fn_00426dbf(c); return true;
    case 0x426e20: fn_00426e20(c); return true;
    case 0x426e33: fn_00426e33(c); return true;
    case 0x426e3e: fn_00426e3e(c); return true;
    case 0x426e40: fn_00426e40(c); return true;
    case 0x426e4c: fn_00426e4c(c); return true;
    case 0x426e5a: fn_00426e5a(c); return true;
    case 0x426e62: fn_00426e62(c); return true;
    case 0x426e69: fn_00426e69(c); return true;
    case 0x426e73: fn_00426e73(c); return true;
    case 0x426ed0: fn_00426ed0(c); return true;
    case 0x426efa: fn_00426efa(c); return true;
    case 0x426f09: fn_00426f09(c); return true;
    case 0x426f10: fn_00426f10(c); return true;
    case 0x426f25: fn_00426f25(c); return true;
    case 0x426f33: fn_00426f33(c); return true;
    case 0x426f3b: fn_00426f3b(c); return true;
    case 0x426f47: fn_00426f47(c); return true;
    case 0x426f51: fn_00426f51(c); return true;
    case 0x426f5e: fn_00426f5e(c); return true;
    case 0x426f66: fn_00426f66(c); return true;
    case 0x426f6e: fn_00426f6e(c); return true;
    case 0x426f78: fn_00426f78(c); return true;
    case 0x426f82: fn_00426f82(c); return true;
    case 0x426f8b: fn_00426f8b(c); return true;
    case 0x426f8f: fn_00426f8f(c); return true;
    case 0x426f94: fn_00426f94(c); return true;
    case 0x426f96: fn_00426f96(c); return true;
    case 0x426f9d: fn_00426f9d(c); return true;
    case 0x426fb0: fn_00426fb0(c); return true;
    case 0x426fb8: fn_00426fb8(c); return true;
    case 0x426fba: fn_00426fba(c); return true;
    case 0x426fbc: fn_00426fbc(c); return true;
    case 0x426fcc: fn_00426fcc(c); return true;
    case 0x426fd5: fn_00426fd5(c); return true;
    case 0x426fd9: fn_00426fd9(c); return true;
    case 0x426fde: fn_00426fde(c); return true;
    case 0x426fe0: fn_00426fe0(c); return true;
    case 0x426fe7: fn_00426fe7(c); return true;
    case 0x426ff2: fn_00426ff2(c); return true;
    case 0x426ff6: fn_00426ff6(c); return true;
    case 0x426ff9: fn_00426ff9(c); return true;
    case 0x426ffd: fn_00426ffd(c); return true;
    case 0x427005: fn_00427005(c); return true;
    case 0x427008: fn_00427008(c); return true;
    case 0x427010: fn_00427010(c); return true;
    case 0x427011: fn_00427011(c); return true;
    case 0x42701b: fn_0042701b(c); return true;
    case 0x427080: fn_00427080(c); return true;
    case 0x427098: fn_00427098(c); return true;
    case 0x4270a8: fn_004270a8(c); return true;
    case 0x4270b2: fn_004270b2(c); return true;
    case 0x4270b4: fn_004270b4(c); return true;
    case 0x4270c0: fn_004270c0(c); return true;
    case 0x4270d7: fn_004270d7(c); return true;
    case 0x4270e5: fn_004270e5(c); return true;
    case 0x4270f3: fn_004270f3(c); return true;
    case 0x427102: fn_00427102(c); return true;
    case 0x42711d: fn_0042711d(c); return true;
    case 0x427126: fn_00427126(c); return true;
    case 0x427134: fn_00427134(c); return true;
    case 0x427143: fn_00427143(c); return true;
    case 0x42714c: fn_0042714c(c); return true;
    case 0x427154: fn_00427154(c); return true;
    case 0x427159: fn_00427159(c); return true;
    case 0x42716b: fn_0042716b(c); return true;
    case 0x427175: fn_00427175(c); return true;
    case 0x427183: fn_00427183(c); return true;
    case 0x427192: fn_00427192(c); return true;
    case 0x4271a4: fn_004271a4(c); return true;
    case 0x4271bf: fn_004271bf(c); return true;
    case 0x4271c8: fn_004271c8(c); return true;
    case 0x4271d6: fn_004271d6(c); return true;
    case 0x4271e5: fn_004271e5(c); return true;
    case 0x4271f7: fn_004271f7(c); return true;
    case 0x427212: fn_00427212(c); return true;
    case 0x42721b: fn_0042721b(c); return true;
    case 0x427229: fn_00427229(c); return true;
    case 0x427238: fn_00427238(c); return true;
    case 0x42724a: fn_0042724a(c); return true;
    case 0x427265: fn_00427265(c); return true;
    case 0x42726e: fn_0042726e(c); return true;
    case 0x42727c: fn_0042727c(c); return true;
    case 0x42728b: fn_0042728b(c); return true;
    case 0x42729d: fn_0042729d(c); return true;
    case 0x4272b8: fn_004272b8(c); return true;
    case 0x4272c1: fn_004272c1(c); return true;
    case 0x4272cf: fn_004272cf(c); return true;
    case 0x4272de: fn_004272de(c); return true;
    case 0x4272f0: fn_004272f0(c); return true;
    case 0x4272fa: fn_004272fa(c); return true;
    case 0x427308: fn_00427308(c); return true;
    case 0x427317: fn_00427317(c); return true;
    case 0x427329: fn_00427329(c); return true;
    case 0x427344: fn_00427344(c); return true;
    case 0x42734d: fn_0042734d(c); return true;
    case 0x427357: fn_00427357(c); return true;
    case 0x427366: fn_00427366(c); return true;
    case 0x42737a: fn_0042737a(c); return true;
    case 0x427383: fn_00427383(c); return true;
    case 0x42738a: fn_0042738a(c); return true;
    case 0x42738e: fn_0042738e(c); return true;
    case 0x42739a: fn_0042739a(c); return true;
    case 0x42739f: fn_0042739f(c); return true;
    case 0x4273a9: fn_004273a9(c); return true;
    case 0x4273b1: fn_004273b1(c); return true;
    case 0x4273c3: fn_004273c3(c); return true;
    case 0x4273de: fn_004273de(c); return true;
    case 0x4273e7: fn_004273e7(c); return true;
    case 0x4273f5: fn_004273f5(c); return true;
    case 0x427404: fn_00427404(c); return true;
    case 0x427416: fn_00427416(c); return true;
    case 0x427431: fn_00427431(c); return true;
    case 0x42743a: fn_0042743a(c); return true;
    case 0x427448: fn_00427448(c); return true;
    case 0x427457: fn_00427457(c); return true;
    case 0x427469: fn_00427469(c); return true;
    case 0x427484: fn_00427484(c); return true;
    case 0x42748d: fn_0042748d(c); return true;
    case 0x427497: fn_00427497(c); return true;
    case 0x42749e: fn_0042749e(c); return true;
    case 0x4274a2: fn_004274a2(c); return true;
    case 0x4274a9: fn_004274a9(c); return true;
    case 0x4274b0: fn_004274b0(c); return true;
    case 0x4274bc: fn_004274bc(c); return true;
    case 0x4274ce: fn_004274ce(c); return true;
    case 0x4274e9: fn_004274e9(c); return true;
    case 0x4274f2: fn_004274f2(c); return true;
    case 0x4274fc: fn_004274fc(c); return true;
    case 0x427506: fn_00427506(c); return true;
    case 0x42750b: fn_0042750b(c); return true;
    case 0x42750e: fn_0042750e(c); return true;
    case 0x427518: fn_00427518(c); return true;
    case 0x427524: fn_00427524(c); return true;
    case 0x42752e: fn_0042752e(c); return true;
    default: return false;
    }
}
