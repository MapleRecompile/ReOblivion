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
__attribute__((noinline)) void fn_006d0000(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4829cu);  /* 006d0000 MOV EDX,dword ptr [0xb4829c] */
    c->r[1] = rd32(c->r[5]);  /* 006d0006 MOV ECX,dword ptr [EBP] */
    {   /* 006d0009 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d000a CALL 0x6c8b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d000fu);
        recomp_call(c, 0x6c8b20u);
    }
    c->eip = 0x6d000au; recomp_jump(c, 0x6d000fu); return;
}
__attribute__((noinline)) void fn_006d000f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006d000f MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006d0013 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 006d0017 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[3] + 0xcu), (uint32_t)(c->r[0]));  /* 006d0018 MOV dword ptr [EBX + 0xc],EAX */
    wr32((c->r[3] + 0x10u), (uint32_t)(c->r[1]));  /* 006d001b MOV dword ptr [EBX + 0x10],ECX */
    {   /* 006d001e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x6d001eu; recomp_jump(c, 0x6d001fu); return;
}
__attribute__((noinline)) void fn_006d001f(X86 *RECOMP_CTX c) {
    {   /* 006d001f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6d001fu; recomp_jump(c, 0x6d0020u); return;
}
__attribute__((noinline)) void fn_006d0020(X86 *RECOMP_CTX c) {
    {   /* 006d0020 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006d0021 ADD ESP,0x4c */
        uint32_t a_ = c->r[4], b_ = 0x4cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006d0024 RET 0x4 */
}
__attribute__((noinline)) void fn_006d0030(X86 *RECOMP_CTX c) {
    c->eip = 0x6d0030u; recomp_jump(c, 0x6ce500u); return;  /* 006d0030 JMP 0x6ce500 */
}
__attribute__((noinline)) void fn_006d0040(X86 *RECOMP_CTX c) {
    {   /* 006d0040 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006d0041 MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006d0043 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 006d0047 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d0049 CALL 0x6dddc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d004eu);
        recomp_call(c, 0x6dddc0u);
    }
    c->eip = 0x6d0049u; recomp_jump(c, 0x6d004eu); return;
}
__attribute__((noinline)) void fn_006d004e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x8u);  /* 006d004e LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 006d0052 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x904u);  /* 006d0053 LEA ECX,dword ptr [ESI + 0x904] */
    {   /* 006d0059 CALL 0x5b2cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d005eu);
        recomp_call(c, 0x5b2cb0u);
    }
    c->eip = 0x6d0059u; recomp_jump(c, 0x6d005eu); return;
}
__attribute__((noinline)) void fn_006d005e(X86 *RECOMP_CTX c) {
    {   /* 006d005e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006d005f RET 0x4 */
}
__attribute__((noinline)) void fn_006d0070(X86 *RECOMP_CTX c) {
    {   /* 006d0070 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 006d0071 MOV ESI,dword ptr [ESP + 0x8] */
    c->r[0] = rd32(c->r[6]);  /* 006d0075 MOV EAX,dword ptr [ESI] */
    {   /* 006d0077 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006d0078 MOV EDI,ECX */
    c->r[1] = c->r[6];  /* 006d007a MOV ECX,ESI */
    {   /* 006d007c CALL dword ptr [EAX + 0x60] */
        uint32_t t_ = rd32((c->r[0] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x6d007fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d007cu; recomp_jump(c, 0x6d007fu); return;
}
__attribute__((noinline)) void fn_006d007f(X86 *RECOMP_CTX c) {
    {   /* 006d007f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006d0081 MOV ECX,ESI */
    {   /* 006d0083 CALL 0x6dddc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d0088u);
        recomp_call(c, 0x6dddc0u);
    }
    c->eip = 0x6d0083u; recomp_jump(c, 0x6d0088u); return;
}
__attribute__((noinline)) void fn_006d0088(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 006d0088 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 006d008c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x904u);  /* 006d008d LEA ECX,dword ptr [EDI + 0x904] */
    {   /* 006d0093 CALL 0x5b2cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d0098u);
        recomp_call(c, 0x5b2cb0u);
    }
    c->eip = 0x6d0093u; recomp_jump(c, 0x6d0098u); return;
}
__attribute__((noinline)) void fn_006d0098(X86 *RECOMP_CTX c) {
    {   /* 006d0098 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006d0099 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006d009a RET 0x4 */
}
__attribute__((noinline)) void fn_006d00a0(X86 *RECOMP_CTX c) {
    {   /* 006d00a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d00a1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006d00a2 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x910u));  /* 006d00a4 MOV EAX,dword ptr [EDI + 0x910] */
    {   /* 006d00aa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d00acu; recomp_jump(c, 0x6d0115u); return; }  /* 006d00ac JE 0x6d0115 */
    c->eip = 0x6d00acu; recomp_jump(c, 0x6d00aeu); return;
}
__attribute__((noinline)) void fn_006d00ae(X86 *RECOMP_CTX c) {
    {   /* 006d00ae PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d00af PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d00b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[7] + 0x904u);  /* 006d00b1 LEA EBX,dword ptr [EDI + 0x904] */
    c->eip = 0x6d00b7u; recomp_jump(c, 0x6d00c0u); return;  /* 006d00b7 JMP 0x6d00c0 */
}
__attribute__((noinline)) void fn_006d00c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x908u));  /* 006d00c0 MOV EAX,dword ptr [EDI + 0x908] */
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 006d00c6 MOV ESI,dword ptr [EAX + 0x8] */
    c->r[2] = rd32(c->r[6]);  /* 006d00c9 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006d00cb MOV ECX,ESI */
    {   /* 006d00cd CALL dword ptr [EDX + 0x60] */
        uint32_t t_ = rd32((c->r[2] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x6d00d0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d00cdu; recomp_jump(c, 0x6d00d0u); return;
}
__attribute__((noinline)) void fn_006d00d0(X86 *RECOMP_CTX c) {
    {   /* 006d00d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006d00d2 MOV ECX,ESI */
    {   /* 006d00d4 CALL 0x6dddc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d00d9u);
        recomp_call(c, 0x6dddc0u);
    }
    c->eip = 0x6d00d4u; recomp_jump(c, 0x6d00d9u); return;
}
__attribute__((noinline)) void fn_006d00d9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 006d00d9 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 006d00dc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d00deu; recomp_jump(c, 0x6d00f2u); return; }  /* 006d00de JE 0x6d00f2 */
    c->eip = 0x6d00deu; recomp_jump(c, 0x6d00e0u); return;
}
__attribute__((noinline)) void fn_006d00e0(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[0] + 0x8u));  /* 006d00e0 MOV EBP,dword ptr [EAX + 0x8] */
    {   /* 006d00e3 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[0] + 0x8u);  /* 006d00e5 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[2] = c->r[0];  /* 006d00e8 MOV EDX,EAX */
    c->r[0] = rd32(c->r[0]);  /* 006d00ea MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x6d00ecu; recomp_jump(c, 0x6d00f4u); return; }  /* 006d00ec JE 0x6d00f4 */
    c->eip = 0x6d00ecu; recomp_jump(c, 0x6d00eeu); return;
}
__attribute__((noinline)) void fn_006d00ee(X86 *RECOMP_CTX c) {
    {   /* 006d00ee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d00f0u; recomp_jump(c, 0x6d00e0u); return; }  /* 006d00f0 JNE 0x6d00e0 */
    c->eip = 0x6d00f0u; recomp_jump(c, 0x6d00f2u); return;
}
__attribute__((noinline)) void fn_006d00f2(X86 *RECOMP_CTX c) {
    {   /* 006d00f2 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6d00f2u; recomp_jump(c, 0x6d00f4u); return;
}
__attribute__((noinline)) void fn_006d00f4(X86 *RECOMP_CTX c) {
    {   /* 006d00f4 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 006d00f6 MOV dword ptr [ESP + 0x10],EDX */
    if (c->eflags_zf) { c->eip = 0x6d00fau; recomp_jump(c, 0x6d0108u); return; }  /* 006d00fa JE 0x6d0108 */
    c->eip = 0x6d00fau; recomp_jump(c, 0x6d00fcu); return;
}
__attribute__((noinline)) void fn_006d00fc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 006d00fc LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 006d0100 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006d0101 MOV ECX,EBX */
    {   /* 006d0103 CALL 0x6d28b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d0108u);
        recomp_call(c, 0x6d28b0u);
    }
    c->eip = 0x6d0103u; recomp_jump(c, 0x6d0108u); return;
}
__attribute__((noinline)) void fn_006d0108(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x910u));  /* 006d0108 MOV EAX,dword ptr [EDI + 0x910] */
    {   /* 006d010e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d0110u; recomp_jump(c, 0x6d00c0u); return; }  /* 006d0110 JNE 0x6d00c0 */
    c->eip = 0x6d0110u; recomp_jump(c, 0x6d0112u); return;
}
__attribute__((noinline)) void fn_006d0112(X86 *RECOMP_CTX c) {
    {   /* 006d0112 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006d0113 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006d0114 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x6d0114u; recomp_jump(c, 0x6d0115u); return;
}
__attribute__((noinline)) void fn_006d0115(X86 *RECOMP_CTX c) {
    {   /* 006d0115 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006d0116 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006d0117 RET */
}
__attribute__((noinline)) void fn_006d0120(X86 *RECOMP_CTX c) {
    {   /* 006d0120 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006d0121 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x280u));  /* 006d0123 MOV EAX,dword ptr [ESI + 0x280] */
    c->r[1] = rd32(c->r[0]);  /* 006d0129 MOV ECX,dword ptr [EAX] */
    {   /* 006d012b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d012c CALL dword ptr [ECX + 0xc] */
        uint32_t t_ = rd32((c->r[1] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x6d012fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d012cu; recomp_jump(c, 0x6d012fu); return;
}
__attribute__((noinline)) void fn_006d012f(X86 *RECOMP_CTX c) {
    {   /* 006d012f CMP EAX,0x88760869 */
        uint32_t a_ = c->r[0], b_ = 0x88760869u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d0134u; recomp_jump(c, 0x6d014au); return; }  /* 006d0134 JNE 0x6d014a */
    c->eip = 0x6d0134u; recomp_jump(c, 0x6d0136u); return;
}
__attribute__((noinline)) void fn_006d0136(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006d0136 MOV ECX,ESI */
    {   /* 006d0138 CALL 0x6cf600 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d013du);
        recomp_call(c, 0x6cf600u);
    }
    c->eip = 0x6d0138u; recomp_jump(c, 0x6d013du); return;
}
__attribute__((noinline)) void fn_006d013d(X86 *RECOMP_CTX c) {
    {   /* 006d013d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 006d013f SETE DL */
    wr8((c->r[6] + 0x6f0u), (uint8_t)((uint8_t)c->r[2]));  /* 006d0142 MOV byte ptr [ESI + 0x6f0],DL */
    {   /* 006d0148 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006d0149 RET */
}
__attribute__((noinline)) void fn_006d014a(X86 *RECOMP_CTX c) {
    {   /* 006d014a CMP EAX,0x88760868 */
        uint32_t a_ = c->r[0], b_ = 0x88760868u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d014fu; recomp_jump(c, 0x6d01afu); return; }  /* 006d014f JNE 0x6d01af */
    c->eip = 0x6d014fu; recomp_jump(c, 0x6d0151u); return;
}
__attribute__((noinline)) void fn_006d0151(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x6f0u))) & 0xffu);  /* 006d0151 MOV AL,byte ptr [ESI + 0x6f0] */
    {   /* 006d0157 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006d0159 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d015a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d015bu; recomp_jump(c, 0x6d01a9u); return; }  /* 006d015b JNE 0x6d01a9 */
    c->eip = 0x6d015bu; recomp_jump(c, 0x6d015du); return;
}
__attribute__((noinline)) void fn_006d015d(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xac2u)));  /* 006d015d MOVZX EBX,word ptr [ESI + 0xac2] */
    {   /* 006d0164 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006d0166 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[6] + 0x6f0u), (uint8_t)(0x1u));  /* 006d0168 MOV byte ptr [ESI + 0x6f0],0x1 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6d016fu; recomp_jump(c, 0x6d01a9u); return; }  /* 006d016f JBE 0x6d01a9 */
    c->eip = 0x6d016fu; recomp_jump(c, 0x6d0171u); return;
}
__attribute__((noinline)) void fn_006d0171(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xabcu));  /* 006d0171 MOV EAX,dword ptr [ESI + 0xabc] */
    c->r[0] = rd32((c->r[0] + c->r[7] * 4u));  /* 006d0177 MOV EAX,dword ptr [EAX + EDI*0x4] */
    {   /* 006d017a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0xaccu));  /* 006d017c MOV ECX,dword ptr [ESI + 0xacc] */
    c->r[1] = rd32((c->r[1] + c->r[7] * 4u));  /* 006d0182 MOV ECX,dword ptr [ECX + EDI*0x4] */
    if (c->eflags_zf) { c->eip = 0x6d0185u; recomp_jump(c, 0x6d0191u); return; }  /* 006d0185 JE 0x6d0191 */
    c->eip = 0x6d0185u; recomp_jump(c, 0x6d0187u); return;
}
__attribute__((noinline)) void fn_006d0187(X86 *RECOMP_CTX c) {
    {   /* 006d0187 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d0188 CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x6d018au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0188u; recomp_jump(c, 0x6d018au); return;
}
__attribute__((noinline)) void fn_006d018a(X86 *RECOMP_CTX c) {
    {   /* 006d018a ADD ESP,0x4 */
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
    {   /* 006d018d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d018fu; recomp_jump(c, 0x6d019cu); return; }  /* 006d018f JE 0x6d019c */
    c->eip = 0x6d018fu; recomp_jump(c, 0x6d0191u); return;
}
__attribute__((noinline)) void fn_006d0191(X86 *RECOMP_CTX c) {
    {   /* 006d0191 INC EDI */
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
    {   /* 006d0192 CMP EDI,EBX */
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
    if (c->eflags_cf) { c->eip = 0x6d0194u; recomp_jump(c, 0x6d0171u); return; }  /* 006d0194 JB 0x6d0171 */
    c->eip = 0x6d0194u; recomp_jump(c, 0x6d0196u); return;
}
__attribute__((noinline)) void fn_006d0196(X86 *RECOMP_CTX c) {
    {   /* 006d0196 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006d0197 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006d0198 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006d019a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006d019b RET */
}
__attribute__((noinline)) void fn_006d019c(X86 *RECOMP_CTX c) {
    {   /* 006d019c PUSH 0xa37360 */
        uint32_t v_ = 0xa37360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d01a1 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d01a6u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x6d01a1u; recomp_jump(c, 0x6d01a6u); return;
}
__attribute__((noinline)) void fn_006d01a6(X86 *RECOMP_CTX c) {
    {   /* 006d01a6 ADD ESP,0x4 */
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
    c->eip = 0x6d01a6u; recomp_jump(c, 0x6d01a9u); return;
}
__attribute__((noinline)) void fn_006d01a9(X86 *RECOMP_CTX c) {
    {   /* 006d01a9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006d01aa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006d01ab XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006d01ad POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006d01ae RET */
}
__attribute__((noinline)) void fn_006d01af(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006d01af MOV AL,0x1 */
    {   /* 006d01b1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006d01b2 RET */
}
__attribute__((noinline)) void fn_006d01c0(X86 *RECOMP_CTX c) {
    {   /* 006d01c0 SUB ESP,0xc */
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
    {   /* 006d01c3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006d01c4 MOV EBX,ECX */
    c->r[0] = rd32((c->r[3] + 0x280u));  /* 006d01c6 MOV EAX,dword ptr [EBX + 0x280] */
    {   /* 006d01cc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006d01ce PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d01cf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[3], (uint32_t)(0xa36bf0u));  /* 006d01d0 MOV dword ptr [EBX],0xa36bf0 */
    if (c->eflags_zf) { c->eip = 0x6d01d6u; recomp_jump(c, 0x6d0252u); return; }  /* 006d01d6 JE 0x6d0252 */
    c->eip = 0x6d01d6u; recomp_jump(c, 0x6d01d8u); return;
}
__attribute__((noinline)) void fn_006d01d8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8acu));  /* 006d01d8 MOV EAX,dword ptr [EBX + 0x8ac] */
    {   /* 006d01de TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d01e0u; recomp_jump(c, 0x6d020bu); return; }  /* 006d01e0 JE 0x6d020b */
    c->eip = 0x6d01e0u; recomp_jump(c, 0x6d01e2u); return;
}
__attribute__((noinline)) void fn_006d01e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xaced38u);  /* 006d01e2 MOV EAX,dword ptr [0xaced38] */
    {   /* 006d01e7 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006d01e9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6d01ebu; recomp_jump(c, 0x6d020bu); return; }  /* 006d01eb JBE 0x6d020b */
    c->eip = 0x6d01ebu; recomp_jump(c, 0x6d01edu); return;
}
__attribute__((noinline)) void fn_006d01ed(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 006d01ed LEA ECX,dword ptr [ECX] */
    c->eip = 0x6d01edu; recomp_jump(c, 0x6d01f0u); return;
}
__attribute__((noinline)) void fn_006d01f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8acu));  /* 006d01f0 MOV ECX,dword ptr [EBX + 0x8ac] */
    c->r[0] = rd32(c->r[1]);  /* 006d01f6 MOV EAX,dword ptr [ECX] */
    {   /* 006d01f8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d01fa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d01fb CALL dword ptr [EAX + 0xe0] */
        uint32_t t_ = rd32((c->r[0] + 0xe0u));
        c->r[4] -= 4; wr32(c->r[4], 0x6d0201u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d01fbu; recomp_jump(c, 0x6d0201u); return;
}
__attribute__((noinline)) void fn_006d0201(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xaced38u);  /* 006d0201 MOV EAX,dword ptr [0xaced38] */
    {   /* 006d0206 INC ESI */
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
    {   /* 006d0207 CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6d0209u; recomp_jump(c, 0x6d01f0u); return; }  /* 006d0209 JB 0x6d01f0 */
    c->eip = 0x6d0209u; recomp_jump(c, 0x6d020bu); return;
}
__attribute__((noinline)) void fn_006d020b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x6dcu));  /* 006d020b MOV EAX,dword ptr [EBX + 0x6dc] */
    {   /* 006d0211 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006d0213 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6d0215u; recomp_jump(c, 0x6d0241u); return; }  /* 006d0215 JBE 0x6d0241 */
    c->eip = 0x6d0215u; recomp_jump(c, 0x6d0217u); return;
}
__attribute__((noinline)) void fn_006d0217(X86 *RECOMP_CTX c) {
    c->eip = 0x6d0217u; recomp_jump(c, 0x6d0220u); return;  /* 006d0217 JMP 0x6d0220 */
}
__attribute__((noinline)) void fn_006d0220(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x280u));  /* 006d0220 MOV EAX,dword ptr [EBX + 0x280] */
    c->r[1] = rd32(c->r[0]);  /* 006d0226 MOV ECX,dword ptr [EAX] */
    {   /* 006d0228 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d022a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d022c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d022e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d022f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d0230 CALL dword ptr [ECX + 0x190] */
        uint32_t t_ = rd32((c->r[1] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x6d0236u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0230u; recomp_jump(c, 0x6d0236u); return;
}
__attribute__((noinline)) void fn_006d0236(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x6dcu));  /* 006d0236 MOV EAX,dword ptr [EBX + 0x6dc] */
    {   /* 006d023c INC ESI */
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
    {   /* 006d023d CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6d023fu; recomp_jump(c, 0x6d0220u); return; }  /* 006d023f JB 0x6d0220 */
    c->eip = 0x6d023fu; recomp_jump(c, 0x6d0241u); return;
}
__attribute__((noinline)) void fn_006d0241(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x280u));  /* 006d0241 MOV EAX,dword ptr [EBX + 0x280] */
    c->r[2] = rd32(c->r[0]);  /* 006d0247 MOV EDX,dword ptr [EAX] */
    {   /* 006d0249 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d024b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d024c CALL dword ptr [EDX + 0x1a0] */
        uint32_t t_ = rd32((c->r[2] + 0x1a0u));
        c->r[4] -= 4; wr32(c->r[4], 0x6d0252u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d024cu; recomp_jump(c, 0x6d0252u); return;
}
__attribute__((noinline)) void fn_006d0252(X86 *RECOMP_CTX c) {
    {   /* 006d0252 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[3] + 0x864u);  /* 006d0253 LEA EDI,dword ptr [EBX + 0x864] */
    c->r[6] = (c->r[3] + 0x6f4u);  /* 006d0259 LEA ESI,dword ptr [EBX + 0x6f4] */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x4u));  /* 006d025f MOV dword ptr [ESP + 0x10],0x4 */
    c->eip = 0x6d025fu; recomp_jump(c, 0x6d0267u); return;
}
__attribute__((noinline)) void fn_006d0267(X86 *RECOMP_CTX c) {
    c->r[5] = 0x16u;  /* 006d0267 MOV EBP,0x16 */
    c->r[4] = c->r[4];  /* 006d026c LEA ESP,dword ptr [ESP] */
    c->eip = 0x6d026cu; recomp_jump(c, 0x6d0270u); return;
}
__attribute__((noinline)) void fn_006d0270(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006d0270 MOV EAX,dword ptr [ESI] */
    {   /* 006d0272 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d0273 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d0278u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d0273u; recomp_jump(c, 0x6d0278u); return;
}
__attribute__((noinline)) void fn_006d0278(X86 *RECOMP_CTX c) {
    {   /* 006d0278 ADD ESP,0x4 */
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
    {   /* 006d027b ADD ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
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
    {   /* 006d027e DEC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d027fu; recomp_jump(c, 0x6d0270u); return; }  /* 006d027f JNE 0x6d0270 */
    c->eip = 0x6d027fu; recomp_jump(c, 0x6d0281u); return;
}
__attribute__((noinline)) void fn_006d0281(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[7]);  /* 006d0281 MOV EBP,dword ptr [EDI] */
    {   /* 006d0283 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d0285u; recomp_jump(c, 0x6d02a8u); return; }  /* 006d0285 JE 0x6d02a8 */
    c->eip = 0x6d0285u; recomp_jump(c, 0x6d0287u); return;
}
__attribute__((noinline)) void fn_006d0287(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 006d0287 LEA ECX,dword ptr [EBP + 0x4] */
    {   /* 006d028a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d028b CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6d0291u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d028bu; recomp_jump(c, 0x6d0291u); return;
}
__attribute__((noinline)) void fn_006d0291(X86 *RECOMP_CTX c) {
    {   /* 006d0291 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d0293u; recomp_jump(c, 0x6d02a2u); return; }  /* 006d0293 JNE 0x6d02a2 */
    c->eip = 0x6d0293u; recomp_jump(c, 0x6d0295u); return;
}
__attribute__((noinline)) void fn_006d0295(X86 *RECOMP_CTX c) {
    {   /* 006d0295 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d0297u; recomp_jump(c, 0x6d02a2u); return; }  /* 006d0297 JE 0x6d02a2 */
    c->eip = 0x6d0297u; recomp_jump(c, 0x6d0299u); return;
}
__attribute__((noinline)) void fn_006d0299(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 006d0299 MOV EDX,dword ptr [EBP] */
    {   /* 006d029c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 006d029e MOV ECX,EBP */
    {   /* 006d02a0 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d02a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d02a0u; recomp_jump(c, 0x6d02a2u); return;
}
__attribute__((noinline)) void fn_006d02a2(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x0u));  /* 006d02a2 MOV dword ptr [EDI],0x0 */
    c->eip = 0x6d02a2u; recomp_jump(c, 0x6d02a8u); return;
}
__attribute__((noinline)) void fn_006d02a8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006d02a8 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 006d02ac ADD EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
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
    {   /* 006d02af DEC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006d02b0 MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x6d02b4u; recomp_jump(c, 0x6d0267u); return; }  /* 006d02b4 JNE 0x6d0267 */
    c->eip = 0x6d02b4u; recomp_jump(c, 0x6d02b6u); return;
}
__attribute__((noinline)) void fn_006d02b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x614u));  /* 006d02b6 MOV EAX,dword ptr [EBX + 0x614] */
    {   /* 006d02bc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d02beu; recomp_jump(c, 0x6d02d7u); return; }  /* 006d02be JE 0x6d02d7 */
    c->eip = 0x6d02beu; recomp_jump(c, 0x6d02c0u); return;
}
__attribute__((noinline)) void fn_006d02c0(X86 *RECOMP_CTX c) {
L_006d02c0: ;
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 006d02c0 MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 006d02c3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(0xae6b08u);  /* 006d02c5 MOV EDX,dword ptr [0xae6b08] */
    wr32(0xae6b08u, (uint32_t)(c->r[0]));  /* 006d02cb MOV dword ptr [0xae6b08],EAX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 006d02d0 MOV dword ptr [EAX + 0xc],EDX */
    c->r[0] = c->r[1];  /* 006d02d3 MOV EAX,ECX */
    if (!c->eflags_zf) { recomp_jump(c, 0x006d02c0u); }  /* 006d02d5 JNE 0x6d02c0 */
    c->eip = 0x6d02d5u; recomp_jump(c, 0x6d02d7u); return;
}
__attribute__((noinline)) void fn_006d02d7(X86 *RECOMP_CTX c) {
    {   /* 006d02d7 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x614u), (uint32_t)(c->r[7]));  /* 006d02d9 MOV dword ptr [EBX + 0x614],EDI */
    wr32((c->r[3] + 0x618u), (uint32_t)(c->r[7]));  /* 006d02df MOV dword ptr [EBX + 0x618],EDI */
    c->r[0] = rd32(0xae6b08u);  /* 006d02e5 MOV EAX,dword ptr [0xae6b08] */
    {   /* 006d02ea CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x6d02ecu; recomp_jump(c, 0x6d0302u); return; }  /* 006d02ec JE 0x6d0302 */
    c->eip = 0x6d02ecu; recomp_jump(c, 0x6d02eeu); return;
}
__attribute__((noinline)) void fn_006d02ee(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 006d02ee MOV EDI,EDI */
    c->eip = 0x6d02eeu; recomp_jump(c, 0x6d02f0u); return;
}
__attribute__((noinline)) void fn_006d02f0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0xcu));  /* 006d02f0 MOV ESI,dword ptr [EAX + 0xc] */
    {   /* 006d02f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d02f4 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d02f9u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d02f4u; recomp_jump(c, 0x6d02f9u); return;
}
__attribute__((noinline)) void fn_006d02f9(X86 *RECOMP_CTX c) {
    {   /* 006d02f9 ADD ESP,0x4 */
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
    {   /* 006d02fc CMP ESI,EDI */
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
    c->r[0] = c->r[6];  /* 006d02fe MOV EAX,ESI */
    if (!c->eflags_zf) { c->eip = 0x6d0300u; recomp_jump(c, 0x6d02f0u); return; }  /* 006d0300 JNE 0x6d02f0 */
    c->eip = 0x6d0300u; recomp_jump(c, 0x6d0302u); return;
}
__attribute__((noinline)) void fn_006d0302(X86 *RECOMP_CTX c) {
    wr32(0xae6b08u, (uint32_t)(c->r[7]));  /* 006d0302 MOV dword ptr [0xae6b08],EDI */
    c->r[2] = rd32((c->r[3] + 0x608u));  /* 006d0308 MOV EDX,dword ptr [EBX + 0x608] */
    {   /* 006d030e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006d0310 CMP EDX,EDI */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6d0312u; recomp_jump(c, 0x6d032cu); return; }  /* 006d0312 JBE 0x6d032c */
    c->eip = 0x6d0312u; recomp_jump(c, 0x6d0314u); return;
}
__attribute__((noinline)) void fn_006d0314(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x60cu));  /* 006d0314 MOV ESI,dword ptr [EBX + 0x60c] */
    c->r[1] = c->r[6];  /* 006d031a MOV ECX,ESI */
    c->r[4] = c->r[4];  /* 006d031c LEA ESP,dword ptr [ESP] */
    c->eip = 0x6d031cu; recomp_jump(c, 0x6d0320u); return;
}
__attribute__((noinline)) void fn_006d0320(X86 *RECOMP_CTX c) {
    {   /* 006d0320 CMP dword ptr [ECX],EDI */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd32(ad_), b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d0322u; recomp_jump(c, 0x6d0342u); return; }  /* 006d0322 JNE 0x6d0342 */
    c->eip = 0x6d0322u; recomp_jump(c, 0x6d0324u); return;
}
__attribute__((noinline)) void fn_006d0324(X86 *RECOMP_CTX c) {
    {   /* 006d0324 INC EAX */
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
    {   /* 006d0325 ADD ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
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
    {   /* 006d0328 CMP EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6d032au; recomp_jump(c, 0x6d0320u); return; }  /* 006d032a JB 0x6d0320 */
    c->eip = 0x6d032au; recomp_jump(c, 0x6d032cu); return;
}
__attribute__((noinline)) void fn_006d032c(X86 *RECOMP_CTX c) {
    {   /* 006d032c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6d032cu; recomp_jump(c, 0x6d032eu); return;
}
__attribute__((noinline)) void fn_006d032e(X86 *RECOMP_CTX c) {
    {   /* 006d032e CMP EAX,EDI */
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
    c->r[5] = c->r[0];  /* 006d0330 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x6d0332u; recomp_jump(c, 0x6d039au); return; }  /* 006d0332 JE 0x6d039a */
    c->eip = 0x6d0332u; recomp_jump(c, 0x6d0334u); return;
}
__attribute__((noinline)) void fn_006d0334(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 006d0334 MOV EAX,dword ptr [EBP] */
    {   /* 006d0337 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 006d0339 MOV EDI,dword ptr [EBP + 0x8] */
    if (c->eflags_zf) { c->eip = 0x6d033cu; recomp_jump(c, 0x6d0347u); return; }  /* 006d033c JE 0x6d0347 */
    c->eip = 0x6d033cu; recomp_jump(c, 0x6d033eu); return;
}
__attribute__((noinline)) void fn_006d033e(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 006d033e MOV EBP,EAX */
    c->eip = 0x6d0340u; recomp_jump(c, 0x6d0380u); return;  /* 006d0340 JMP 0x6d0380 */
}
__attribute__((noinline)) void fn_006d0342(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[0] * 4u));  /* 006d0342 MOV EAX,dword ptr [ESI + EAX*0x4] */
    c->eip = 0x6d0345u; recomp_jump(c, 0x6d032eu); return;  /* 006d0345 JMP 0x6d032e */
}
__attribute__((noinline)) void fn_006d0347(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 006d0347 MOV ECX,dword ptr [EBP + 0x4] */
    c->r[0] = rd32((c->r[3] + 0x604u));  /* 006d034a MOV EAX,dword ptr [EBX + 0x604] */
    c->r[6] = (c->r[3] + 0x604u);  /* 006d0350 LEA ESI,dword ptr [EBX + 0x604] */
    {   /* 006d0356 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006d0357 MOV ECX,ESI */
    {   /* 006d0359 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6d035cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0359u; recomp_jump(c, 0x6d035cu); return;
}
__attribute__((noinline)) void fn_006d035c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 006d035c MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 006d035f INC EAX */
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
    {   /* 006d0360 CMP EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6d0362u; recomp_jump(c, 0x6d037eu); return; }  /* 006d0362 JAE 0x6d037e */
    c->eip = 0x6d0362u; recomp_jump(c, 0x6d0364u); return;
}
__attribute__((noinline)) void fn_006d0364(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 006d0364 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[1] = (c->r[1] + c->r[0] * 4u);  /* 006d0367 LEA ECX,dword ptr [ECX + EAX*0x4] */
    c->r[3] = c->r[3];  /* 006d036a LEA EBX,dword ptr [EBX] */
    c->eip = 0x6d036au; recomp_jump(c, 0x6d0370u); return;
}
__attribute__((noinline)) void fn_006d0370(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[1]);  /* 006d0370 MOV EBP,dword ptr [ECX] */
    {   /* 006d0372 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d0374u; recomp_jump(c, 0x6d0380u); return; }  /* 006d0374 JNE 0x6d0380 */
    c->eip = 0x6d0374u; recomp_jump(c, 0x6d0376u); return;
}
__attribute__((noinline)) void fn_006d0376(X86 *RECOMP_CTX c) {
    {   /* 006d0376 INC EAX */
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
    {   /* 006d0377 ADD ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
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
    {   /* 006d037a CMP EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6d037cu; recomp_jump(c, 0x6d0370u); return; }  /* 006d037c JB 0x6d0370 */
    c->eip = 0x6d037cu; recomp_jump(c, 0x6d037eu); return;
}
__attribute__((noinline)) void fn_006d037e(X86 *RECOMP_CTX c) {
    {   /* 006d037e XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6d037eu; recomp_jump(c, 0x6d0380u); return;
}
__attribute__((noinline)) void fn_006d0380(X86 *RECOMP_CTX c) {
    {   /* 006d0380 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d0382u; recomp_jump(c, 0x6d0396u); return; }  /* 006d0382 JE 0x6d0396 */
    c->eip = 0x6d0382u; recomp_jump(c, 0x6d0384u); return;
}
__attribute__((noinline)) void fn_006d0384(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x20u));  /* 006d0384 MOV ESI,dword ptr [EDI + 0x20] */
    {   /* 006d0387 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d0388 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d038du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d0388u; recomp_jump(c, 0x6d038du); return;
}
__attribute__((noinline)) void fn_006d038d(X86 *RECOMP_CTX c) {
    {   /* 006d038d ADD ESP,0x4 */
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
    {   /* 006d0390 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[6];  /* 006d0392 MOV EDI,ESI */
    if (!c->eflags_zf) { c->eip = 0x6d0394u; recomp_jump(c, 0x6d0384u); return; }  /* 006d0394 JNE 0x6d0384 */
    c->eip = 0x6d0394u; recomp_jump(c, 0x6d0396u); return;
}
__attribute__((noinline)) void fn_006d0396(X86 *RECOMP_CTX c) {
    {   /* 006d0396 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d0398u; recomp_jump(c, 0x6d0334u); return; }  /* 006d0398 JNE 0x6d0334 */
    c->eip = 0x6d0398u; recomp_jump(c, 0x6d039au); return;
}
__attribute__((noinline)) void fn_006d039a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 006d039a MOV ECX,EBX */
    {   /* 006d039c CALL 0x6d00a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d03a1u);
        recomp_call(c, 0x6d00a0u);
    }
    c->eip = 0x6d039cu; recomp_jump(c, 0x6d03a1u); return;
}
__attribute__((noinline)) void fn_006d03a1(X86 *RECOMP_CTX c) {
    {   /* 006d03a1 CALL 0x6ddcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d03a6u);
        recomp_call(c, 0x6ddcf0u);
    }
    c->eip = 0x6d03a1u; recomp_jump(c, 0x6d03a6u); return;
}
__attribute__((noinline)) void fn_006d03a6(X86 *RECOMP_CTX c) {
    {   /* 006d03a6 CALL 0x6d2720 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d03abu);
        recomp_call(c, 0x6d2720u);
    }
    c->eip = 0x6d03a6u; recomp_jump(c, 0x6d03abu); return;
}
__attribute__((noinline)) void fn_006d03ab(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x8c0u);  /* 006d03ab LEA ECX,dword ptr [EBX + 0x8c0] */
    {   /* 006d03b1 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d03b6u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x6d03b1u; recomp_jump(c, 0x6d03b6u); return;
}
__attribute__((noinline)) void fn_006d03b6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x8d0u);  /* 006d03b6 LEA ECX,dword ptr [EBX + 0x8d0] */
    {   /* 006d03bc CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d03c1u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x6d03bcu; recomp_jump(c, 0x6d03c1u); return;
}
__attribute__((noinline)) void fn_006d03c1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x8e0u);  /* 006d03c1 LEA ECX,dword ptr [EBX + 0x8e0] */
    {   /* 006d03c7 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d03ccu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x6d03c7u; recomp_jump(c, 0x6d03ccu); return;
}
__attribute__((noinline)) void fn_006d03cc(X86 *RECOMP_CTX c) {
    {   /* 006d03cc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d03cd CALL 0x6d9090 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d03d2u);
        recomp_call(c, 0x6d9090u);
    }
    c->eip = 0x6d03cdu; recomp_jump(c, 0x6d03d2u); return;
}
__attribute__((noinline)) void fn_006d03d2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x888u));  /* 006d03d2 MOV ECX,dword ptr [EBX + 0x888] */
    {   /* 006d03d8 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006d03da ADD ESP,0x4 */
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
    {   /* 006d03dd XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006d03df CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6d03e1u; recomp_jump(c, 0x6d0400u); return; }  /* 006d03e1 JBE 0x6d0400 */
    c->eip = 0x6d03e1u; recomp_jump(c, 0x6d03e3u); return;
}
__attribute__((noinline)) void fn_006d03e3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x88cu));  /* 006d03e3 MOV ESI,dword ptr [EBX + 0x88c] */
    c->r[2] = c->r[6];  /* 006d03e9 MOV EDX,ESI */
    c->eip = 0x6d03ebu; recomp_jump(c, 0x6d03f0u); return;  /* 006d03eb JMP 0x6d03f0 */
}
__attribute__((noinline)) void fn_006d03f0(X86 *RECOMP_CTX c) {
    {   /* 006d03f0 CMP dword ptr [EDX],EBP */
        uint32_t ad_ = c->r[2];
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
    if (!c->eflags_zf) { c->eip = 0x6d03f2u; recomp_jump(c, 0x6d08e9u); return; }  /* 006d03f2 JNE 0x6d08e9 */
    c->eip = 0x6d03f2u; recomp_jump(c, 0x6d03f8u); return;
}
__attribute__((noinline)) void fn_006d03f8(X86 *RECOMP_CTX c) {
    {   /* 006d03f8 INC EAX */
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
    {   /* 006d03f9 ADD EDX,0x4 */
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
    {   /* 006d03fc CMP EAX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x6d03feu; recomp_jump(c, 0x6d03f0u); return; }  /* 006d03fe JB 0x6d03f0 */
    c->eip = 0x6d03feu; recomp_jump(c, 0x6d0400u); return;
}
__attribute__((noinline)) void fn_006d0400(X86 *RECOMP_CTX c) {
    {   /* 006d0400 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6d0400u; recomp_jump(c, 0x6d0402u); return;
}
__attribute__((noinline)) void fn_006d0402(X86 *RECOMP_CTX c) {
    {   /* 006d0402 CMP EAX,EBP */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006d0404 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_zf) { c->eip = 0x6d0408u; recomp_jump(c, 0x6d04f4u); return; }  /* 006d0408 JE 0x6d04f4 */
    c->eip = 0x6d0408u; recomp_jump(c, 0x6d040eu); return;
}
__attribute__((noinline)) void fn_006d040e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 006d040e MOV EDI,EDI */
    c->eip = 0x6d040eu; recomp_jump(c, 0x6d0410u); return;
}
__attribute__((noinline)) void fn_006d0410(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 006d0410 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 006d0414 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 006d0415 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 006d0419 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 006d041a LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 006d041e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x884u);  /* 006d041f LEA ECX,dword ptr [EBX + 0x884] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 006d0425 MOV dword ptr [ESP + 0x1c],EBP */
    {   /* 006d0429 CALL 0x8563f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d042eu);
        recomp_call(c, 0x8563f0u);
    }
    c->eip = 0x6d0429u; recomp_jump(c, 0x6d042eu); return;
}
__attribute__((noinline)) void fn_006d042e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 006d042e MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 006d0432 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d0434u; recomp_jump(c, 0x6d04e6u); return; }  /* 006d0434 JE 0x6d04e6 */
    c->eip = 0x6d0434u; recomp_jump(c, 0x6d043au); return;
}
__attribute__((noinline)) void fn_006d043a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006d043a MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006d043c MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 006d043e MOV dword ptr [ESP + 0x10],EBP */
    {   /* 006d0442 CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6d0445u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0442u; recomp_jump(c, 0x6d0445u); return;
}
__attribute__((noinline)) void fn_006d0445(X86 *RECOMP_CTX c) {
    {   /* 006d0445 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6d0447u; recomp_jump(c, 0x6d049au); return; }  /* 006d0447 JBE 0x6d049a */
    c->eip = 0x6d0447u; recomp_jump(c, 0x6d0449u); return;
}
__attribute__((noinline)) void fn_006d0449(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 006d0449 LEA ESP,dword ptr [ESP] */
    c->eip = 0x6d0449u; recomp_jump(c, 0x6d0450u); return;
}
__attribute__((noinline)) void fn_006d0450(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006d0450 MOV EAX,dword ptr [ESI] */
    {   /* 006d0452 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006d0453 MOV ECX,ESI */
    {   /* 006d0455 CALL dword ptr [EAX + 0x70] */
        uint32_t t_ = rd32((c->r[0] + 0x70u));
        c->r[4] -= 4; wr32(c->r[4], 0x6d0458u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0455u; recomp_jump(c, 0x6d0458u); return;
}
__attribute__((noinline)) void fn_006d0458(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 006d0458 MOV EBP,EAX */
    {   /* 006d045a TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d045cu; recomp_jump(c, 0x6d0486u); return; }  /* 006d045c JE 0x6d0486 */
    c->eip = 0x6d045cu; recomp_jump(c, 0x6d045eu); return;
}
__attribute__((noinline)) void fn_006d045e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 006d045e MOV EDI,dword ptr [EBP + 0x10] */
    {   /* 006d0461 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d0463u; recomp_jump(c, 0x6d0486u); return; }  /* 006d0463 JE 0x6d0486 */
    c->eip = 0x6d0463u; recomp_jump(c, 0x6d0465u); return;
}
__attribute__((noinline)) void fn_006d0465(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 006d0465 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 006d0468 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d0469 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6d046fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0469u; recomp_jump(c, 0x6d046fu); return;
}
__attribute__((noinline)) void fn_006d046f(X86 *RECOMP_CTX c) {
    {   /* 006d046f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d0471u; recomp_jump(c, 0x6d047fu); return; }  /* 006d0471 JNE 0x6d047f */
    c->eip = 0x6d0471u; recomp_jump(c, 0x6d0473u); return;
}
__attribute__((noinline)) void fn_006d0473(X86 *RECOMP_CTX c) {
    {   /* 006d0473 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d0475u; recomp_jump(c, 0x6d047fu); return; }  /* 006d0475 JE 0x6d047f */
    c->eip = 0x6d0475u; recomp_jump(c, 0x6d0477u); return;
}
__attribute__((noinline)) void fn_006d0477(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 006d0477 MOV EDX,dword ptr [EDI] */
    {   /* 006d0479 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006d047b MOV ECX,EDI */
    {   /* 006d047d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d047fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d047du; recomp_jump(c, 0x6d047fu); return;
}
__attribute__((noinline)) void fn_006d047f(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x10u), (uint32_t)(0x0u));  /* 006d047f MOV dword ptr [EBP + 0x10],0x0 */
    c->eip = 0x6d047fu; recomp_jump(c, 0x6d0486u); return;
}
__attribute__((noinline)) void fn_006d0486(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 006d0486 MOV EBP,dword ptr [ESP + 0x10] */
    c->r[0] = rd32(c->r[6]);  /* 006d048a MOV EAX,dword ptr [ESI] */
    {   /* 006d048c INC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 006d048d MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 006d048f MOV dword ptr [ESP + 0x10],EBP */
    {   /* 006d0493 CALL dword ptr [EAX + 0x64] */
        uint32_t t_ = rd32((c->r[0] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6d0496u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0493u; recomp_jump(c, 0x6d0496u); return;
}
__attribute__((noinline)) void fn_006d0496(X86 *RECOMP_CTX c) {
    {   /* 006d0496 CMP EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6d0498u; recomp_jump(c, 0x6d0450u); return; }  /* 006d0498 JB 0x6d0450 */
    c->eip = 0x6d0498u; recomp_jump(c, 0x6d049au); return;
}
__attribute__((noinline)) void fn_006d049a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006d049a MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006d049c MOV ECX,ESI */
    {   /* 006d049e CALL dword ptr [EDX + 0x74] */
        uint32_t t_ = rd32((c->r[2] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x6d04a1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d049eu; recomp_jump(c, 0x6d04a1u); return;
}
__attribute__((noinline)) void fn_006d04a1(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 006d04a1 MOV EDI,EAX */
    {   /* 006d04a3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d04a5u; recomp_jump(c, 0x6d04d0u); return; }  /* 006d04a5 JE 0x6d04d0 */
    c->eip = 0x6d04a5u; recomp_jump(c, 0x6d04a7u); return;
}
__attribute__((noinline)) void fn_006d04a7(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x10u));  /* 006d04a7 MOV EBP,dword ptr [EDI + 0x10] */
    {   /* 006d04aa TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d04acu; recomp_jump(c, 0x6d04d0u); return; }  /* 006d04ac JE 0x6d04d0 */
    c->eip = 0x6d04acu; recomp_jump(c, 0x6d04aeu); return;
}
__attribute__((noinline)) void fn_006d04ae(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x4u);  /* 006d04ae LEA EAX,dword ptr [EBP + 0x4] */
    {   /* 006d04b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d04b2 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6d04b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d04b2u; recomp_jump(c, 0x6d04b8u); return;
}
__attribute__((noinline)) void fn_006d04b8(X86 *RECOMP_CTX c) {
    {   /* 006d04b8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d04bau; recomp_jump(c, 0x6d04c9u); return; }  /* 006d04ba JNE 0x6d04c9 */
    c->eip = 0x6d04bau; recomp_jump(c, 0x6d04bcu); return;
}
__attribute__((noinline)) void fn_006d04bc(X86 *RECOMP_CTX c) {
    {   /* 006d04bc TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d04beu; recomp_jump(c, 0x6d04c9u); return; }  /* 006d04be JE 0x6d04c9 */
    c->eip = 0x6d04beu; recomp_jump(c, 0x6d04c0u); return;
}
__attribute__((noinline)) void fn_006d04c0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 006d04c0 MOV EDX,dword ptr [EBP] */
    {   /* 006d04c3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 006d04c5 MOV ECX,EBP */
    {   /* 006d04c7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d04c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d04c7u; recomp_jump(c, 0x6d04c9u); return;
}
__attribute__((noinline)) void fn_006d04c9(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x10u), (uint32_t)(0x0u));  /* 006d04c9 MOV dword ptr [EDI + 0x10],0x0 */
    c->eip = 0x6d04c9u; recomp_jump(c, 0x6d04d0u); return;
}
__attribute__((noinline)) void fn_006d04d0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006d04d0 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006d04d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d04d4 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6d04dau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d04d4u; recomp_jump(c, 0x6d04dau); return;
}
__attribute__((noinline)) void fn_006d04da(X86 *RECOMP_CTX c) {
    {   /* 006d04da TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d04dcu; recomp_jump(c, 0x6d04e6u); return; }  /* 006d04dc JNE 0x6d04e6 */
    c->eip = 0x6d04dcu; recomp_jump(c, 0x6d04deu); return;
}
__attribute__((noinline)) void fn_006d04de(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006d04de MOV EDX,dword ptr [ESI] */
    {   /* 006d04e0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006d04e2 MOV ECX,ESI */
    {   /* 006d04e4 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d04e6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d04e4u; recomp_jump(c, 0x6d04e6u); return;
}
__attribute__((noinline)) void fn_006d04e6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006d04e6 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 006d04ea XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006d04ec CMP EAX,EBP */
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
    if (!c->eflags_zf) { c->eip = 0x6d04eeu; recomp_jump(c, 0x6d0410u); return; }  /* 006d04ee JNE 0x6d0410 */
    c->eip = 0x6d04eeu; recomp_jump(c, 0x6d04f4u); return;
}
__attribute__((noinline)) void fn_006d04f4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x884u);  /* 006d04f4 LEA ECX,dword ptr [EBX + 0x884] */
    {   /* 006d04fa CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d04ffu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x6d04fau; recomp_jump(c, 0x6d04ffu); return;
}
__attribute__((noinline)) void fn_006d04ff(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x89cu));  /* 006d04ff MOV ESI,dword ptr [EBX + 0x89c] */
    {   /* 006d0505 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d0507u; recomp_jump(c, 0x6d0529u); return; }  /* 006d0507 JE 0x6d0529 */
    c->eip = 0x6d0507u; recomp_jump(c, 0x6d0509u); return;
}
__attribute__((noinline)) void fn_006d0509(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006d0509 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006d050c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d050d CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6d0513u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d050du; recomp_jump(c, 0x6d0513u); return;
}
__attribute__((noinline)) void fn_006d0513(X86 *RECOMP_CTX c) {
    {   /* 006d0513 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d0515u; recomp_jump(c, 0x6d0523u); return; }  /* 006d0515 JNE 0x6d0523 */
    c->eip = 0x6d0515u; recomp_jump(c, 0x6d0517u); return;
}
__attribute__((noinline)) void fn_006d0517(X86 *RECOMP_CTX c) {
    {   /* 006d0517 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d0519u; recomp_jump(c, 0x6d0523u); return; }  /* 006d0519 JE 0x6d0523 */
    c->eip = 0x6d0519u; recomp_jump(c, 0x6d051bu); return;
}
__attribute__((noinline)) void fn_006d051b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006d051b MOV EDX,dword ptr [ESI] */
    {   /* 006d051d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006d051f MOV ECX,ESI */
    {   /* 006d0521 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d0523u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0521u; recomp_jump(c, 0x6d0523u); return;
}
__attribute__((noinline)) void fn_006d0523(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x89cu), (uint32_t)(c->r[5]));  /* 006d0523 MOV dword ptr [EBX + 0x89c],EBP */
    c->eip = 0x6d0523u; recomp_jump(c, 0x6d0529u); return;
}
__attribute__((noinline)) void fn_006d0529(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8b0u));  /* 006d0529 MOV ECX,dword ptr [EBX + 0x8b0] */
    {   /* 006d052f CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d0531u; recomp_jump(c, 0x6d0539u); return; }  /* 006d0531 JE 0x6d0539 */
    c->eip = 0x6d0531u; recomp_jump(c, 0x6d0533u); return;
}
__attribute__((noinline)) void fn_006d0533(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 006d0533 MOV EAX,dword ptr [ECX] */
    {   /* 006d0535 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d0537 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d0539u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0537u; recomp_jump(c, 0x6d0539u); return;
}
__attribute__((noinline)) void fn_006d0539(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8b4u));  /* 006d0539 MOV ECX,dword ptr [EBX + 0x8b4] */
    {   /* 006d053f CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x8b0u), (uint32_t)(c->r[5]));  /* 006d0541 MOV dword ptr [EBX + 0x8b0],EBP */
    if (c->eflags_zf) { c->eip = 0x6d0547u; recomp_jump(c, 0x6d0555u); return; }  /* 006d0547 JE 0x6d0555 */
    c->eip = 0x6d0547u; recomp_jump(c, 0x6d0549u); return;
}
__attribute__((noinline)) void fn_006d0549(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 006d0549 MOV EDX,dword ptr [ECX] */
    {   /* 006d054b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d054d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d054fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d054du; recomp_jump(c, 0x6d054fu); return;
}
__attribute__((noinline)) void fn_006d054f(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x8b4u), (uint32_t)(c->r[5]));  /* 006d054f MOV dword ptr [EBX + 0x8b4],EBP */
    c->eip = 0x6d054fu; recomp_jump(c, 0x6d0555u); return;
}
__attribute__((noinline)) void fn_006d0555(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8a0u));  /* 006d0555 MOV ECX,dword ptr [EBX + 0x8a0] */
    {   /* 006d055b CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d055du; recomp_jump(c, 0x6d0593u); return; }  /* 006d055d JE 0x6d0593 */
    c->eip = 0x6d055du; recomp_jump(c, 0x6d055fu); return;
}
__attribute__((noinline)) void fn_006d055f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x8a4u));  /* 006d055f MOV EDX,dword ptr [EBX + 0x8a4] */
    c->r[0] = rd32(c->r[1]);  /* 006d0565 MOV EAX,dword ptr [ECX] */
    {   /* 006d0567 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d0568 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6d056bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0568u; recomp_jump(c, 0x6d056bu); return;
}
__attribute__((noinline)) void fn_006d056b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8a0u));  /* 006d056b MOV ECX,dword ptr [EBX + 0x8a0] */
    c->r[2] = rd32((c->r[3] + 0x8a8u));  /* 006d0571 MOV EDX,dword ptr [EBX + 0x8a8] */
    c->r[0] = rd32(c->r[1]);  /* 006d0577 MOV EAX,dword ptr [ECX] */
    {   /* 006d0579 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d057a CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6d057du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d057au; recomp_jump(c, 0x6d057du); return;
}
__attribute__((noinline)) void fn_006d057d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8a0u));  /* 006d057d MOV ECX,dword ptr [EBX + 0x8a0] */
    {   /* 006d0583 CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d0585u; recomp_jump(c, 0x6d058du); return; }  /* 006d0585 JE 0x6d058d */
    c->eip = 0x6d0585u; recomp_jump(c, 0x6d0587u); return;
}
__attribute__((noinline)) void fn_006d0587(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 006d0587 MOV EAX,dword ptr [ECX] */
    {   /* 006d0589 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d058b CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d058du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d058bu; recomp_jump(c, 0x6d058du); return;
}
__attribute__((noinline)) void fn_006d058d(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x8a0u), (uint32_t)(c->r[5]));  /* 006d058d MOV dword ptr [EBX + 0x8a0],EBP */
    c->eip = 0x6d058du; recomp_jump(c, 0x6d0593u); return;
}
__attribute__((noinline)) void fn_006d0593(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8acu));  /* 006d0593 MOV ECX,dword ptr [EBX + 0x8ac] */
    {   /* 006d0599 CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d059bu; recomp_jump(c, 0x6d05a3u); return; }  /* 006d059b JE 0x6d05a3 */
    c->eip = 0x6d059bu; recomp_jump(c, 0x6d059du); return;
}
__attribute__((noinline)) void fn_006d059d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 006d059d MOV EDX,dword ptr [ECX] */
    {   /* 006d059f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d05a1 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d05a3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d05a1u; recomp_jump(c, 0x6d05a3u); return;
}
__attribute__((noinline)) void fn_006d05a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8b8u));  /* 006d05a3 MOV ECX,dword ptr [EBX + 0x8b8] */
    {   /* 006d05a9 CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x8acu), (uint32_t)(c->r[5]));  /* 006d05ab MOV dword ptr [EBX + 0x8ac],EBP */
    if (c->eflags_zf) { c->eip = 0x6d05b1u; recomp_jump(c, 0x6d05b9u); return; }  /* 006d05b1 JE 0x6d05b9 */
    c->eip = 0x6d05b1u; recomp_jump(c, 0x6d05b3u); return;
}
__attribute__((noinline)) void fn_006d05b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 006d05b3 MOV EAX,dword ptr [ECX] */
    {   /* 006d05b5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d05b7 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d05b9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d05b7u; recomp_jump(c, 0x6d05b9u); return;
}
__attribute__((noinline)) void fn_006d05b9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x8bcu));  /* 006d05b9 MOV ESI,dword ptr [EBX + 0x8bc] */
    {   /* 006d05bf CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x8b8u), (uint32_t)(c->r[5]));  /* 006d05c1 MOV dword ptr [EBX + 0x8b8],EBP */
    if (c->eflags_zf) { c->eip = 0x6d05c7u; recomp_jump(c, 0x6d05d9u); return; }  /* 006d05c7 JE 0x6d05d9 */
    c->eip = 0x6d05c7u; recomp_jump(c, 0x6d05c9u); return;
}
__attribute__((noinline)) void fn_006d05c9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006d05c9 MOV ECX,ESI */
    {   /* 006d05cb CALL 0x6db1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d05d0u);
        recomp_call(c, 0x6db1f0u);
    }
    c->eip = 0x6d05cbu; recomp_jump(c, 0x6d05d0u); return;
}
__attribute__((noinline)) void fn_006d05d0(X86 *RECOMP_CTX c) {
    {   /* 006d05d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d05d1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d05d6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d05d1u; recomp_jump(c, 0x6d05d6u); return;
}
__attribute__((noinline)) void fn_006d05d6(X86 *RECOMP_CTX c) {
    {   /* 006d05d6 ADD ESP,0x4 */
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
    c->eip = 0x6d05d6u; recomp_jump(c, 0x6d05d9u); return;
}
__attribute__((noinline)) void fn_006d05d9(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x8bcu), (uint32_t)(c->r[5]));  /* 006d05d9 MOV dword ptr [EBX + 0x8bc],EBP */
    {   /* 006d05df XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6d05dfu; recomp_jump(c, 0x6d05e1u); return;
}
__attribute__((noinline)) void fn_006d05e1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0xae6b18u));  /* 006d05e1 MOV ESI,dword ptr [EDI + 0xae6b18] */
    {   /* 006d05e7 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d05e9u; recomp_jump(c, 0x6d060bu); return; }  /* 006d05e9 JE 0x6d060b */
    c->eip = 0x6d05e9u; recomp_jump(c, 0x6d05ebu); return;
}
__attribute__((noinline)) void fn_006d05eb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 006d05eb LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006d05ee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d05ef CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6d05f5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d05efu; recomp_jump(c, 0x6d05f5u); return;
}
__attribute__((noinline)) void fn_006d05f5(X86 *RECOMP_CTX c) {
    {   /* 006d05f5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d05f7u; recomp_jump(c, 0x6d0605u); return; }  /* 006d05f7 JNE 0x6d0605 */
    c->eip = 0x6d05f7u; recomp_jump(c, 0x6d05f9u); return;
}
__attribute__((noinline)) void fn_006d05f9(X86 *RECOMP_CTX c) {
    {   /* 006d05f9 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d05fbu; recomp_jump(c, 0x6d0605u); return; }  /* 006d05fb JE 0x6d0605 */
    c->eip = 0x6d05fbu; recomp_jump(c, 0x6d05fdu); return;
}
__attribute__((noinline)) void fn_006d05fd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006d05fd MOV EDX,dword ptr [ESI] */
    {   /* 006d05ff PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006d0601 MOV ECX,ESI */
    {   /* 006d0603 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d0605u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0603u; recomp_jump(c, 0x6d0605u); return;
}
__attribute__((noinline)) void fn_006d0605(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0xae6b18u), (uint32_t)(c->r[5]));  /* 006d0605 MOV dword ptr [EDI + 0xae6b18],EBP */
    c->eip = 0x6d0605u; recomp_jump(c, 0x6d060bu); return;
}
__attribute__((noinline)) void fn_006d060b(X86 *RECOMP_CTX c) {
    {   /* 006d060b ADD EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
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
    {   /* 006d060e CMP EDI,0x400 */
        uint32_t a_ = c->r[7], b_ = 0x400u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6d0614u; recomp_jump(c, 0x6d05e1u); return; }  /* 006d0614 JB 0x6d05e1 */
    c->eip = 0x6d0614u; recomp_jump(c, 0x6d0616u); return;
}
__attribute__((noinline)) void fn_006d0616(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x280u));  /* 006d0616 MOV EAX,dword ptr [EBX + 0x280] */
    {   /* 006d061c CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x6d061eu; recomp_jump(c, 0x6d062cu); return; }  /* 006d061e JE 0x6d062c */
    c->eip = 0x6d061eu; recomp_jump(c, 0x6d0620u); return;
}
__attribute__((noinline)) void fn_006d0620(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 006d0620 MOV ECX,dword ptr [EAX] */
    {   /* 006d0622 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d0623 CALL dword ptr [ECX + 0x8] */
        uint32_t t_ = rd32((c->r[1] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6d0626u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0623u; recomp_jump(c, 0x6d0626u); return;
}
__attribute__((noinline)) void fn_006d0626(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x280u), (uint32_t)(c->r[5]));  /* 006d0626 MOV dword ptr [EBX + 0x280],EBP */
    c->eip = 0x6d0626u; recomp_jump(c, 0x6d062cu); return;
}
__attribute__((noinline)) void fn_006d062c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0xa40u));  /* 006d062c MOV EDX,dword ptr [EBX + 0xa40] */
    {   /* 006d0632 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d0633 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d0638u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d0633u; recomp_jump(c, 0x6d0638u); return;
}
__attribute__((noinline)) void fn_006d0638(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xa44u));  /* 006d0638 MOV EAX,dword ptr [EBX + 0xa44] */
    {   /* 006d063e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d063f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d0644u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d063fu; recomp_jump(c, 0x6d0644u); return;
}
__attribute__((noinline)) void fn_006d0644(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0xa48u));  /* 006d0644 MOV ECX,dword ptr [EBX + 0xa48] */
    {   /* 006d064a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d064b CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d0650u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d064bu; recomp_jump(c, 0x6d0650u); return;
}
__attribute__((noinline)) void fn_006d0650(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0xa50u));  /* 006d0650 MOV EDX,dword ptr [EBX + 0xa50] */
    {   /* 006d0656 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d0657 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d065cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d0657u; recomp_jump(c, 0x6d065cu); return;
}
__attribute__((noinline)) void fn_006d065c(X86 *RECOMP_CTX c) {
    {   /* 006d065c ADD ESP,0x10 */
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
    c->r[1] = c->r[3];  /* 006d065f MOV ECX,EBX */
    {   /* 006d0661 CALL 0x6c8cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d0666u);
        recomp_call(c, 0x6c8cb0u);
    }
    c->eip = 0x6d0661u; recomp_jump(c, 0x6d0666u); return;
}
__attribute__((noinline)) void fn_006d0666(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 006d0666 MOV ECX,EBX */
    {   /* 006d0668 CALL 0x6c8d20 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d066du);
        recomp_call(c, 0x6c8d20u);
    }
    c->eip = 0x6d0668u; recomp_jump(c, 0x6d066du); return;
}
__attribute__((noinline)) void fn_006d066d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xaccu));  /* 006d066d MOV EAX,dword ptr [EBX + 0xacc] */
    c->r[6] = 0xa3687cu;  /* 006d0673 MOV ESI,0xa3687c */
    {   /* 006d0678 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[3] + 0xac8u), (uint32_t)(c->r[6]));  /* 006d0679 MOV dword ptr [EBX + 0xac8],ESI */
    {   /* 006d067f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d0684u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d067fu; recomp_jump(c, 0x6d0684u); return;
}
__attribute__((noinline)) void fn_006d0684(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0xabcu));  /* 006d0684 MOV ECX,dword ptr [EBX + 0xabc] */
    {   /* 006d068a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[3] + 0xab8u), (uint32_t)(0xa36880u));  /* 006d068b MOV dword ptr [EBX + 0xab8],0xa36880 */
    {   /* 006d0695 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d069au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d0695u; recomp_jump(c, 0x6d069au); return;
}
__attribute__((noinline)) void fn_006d069a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0xaacu));  /* 006d069a MOV EDX,dword ptr [EBX + 0xaac] */
    {   /* 006d06a0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[3] + 0xaa8u), (uint32_t)(c->r[6]));  /* 006d06a1 MOV dword ptr [EBX + 0xaa8],ESI */
    {   /* 006d06a7 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d06acu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d06a7u; recomp_jump(c, 0x6d06acu); return;
}
__attribute__((noinline)) void fn_006d06ac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xa9cu));  /* 006d06ac MOV EAX,dword ptr [EBX + 0xa9c] */
    {   /* 006d06b2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[3] + 0xa98u), (uint32_t)(0xa36878u));  /* 006d06b3 MOV dword ptr [EBX + 0xa98],0xa36878 */
    {   /* 006d06bd CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d06c2u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d06bdu; recomp_jump(c, 0x6d06c2u); return;
}
__attribute__((noinline)) void fn_006d06c2(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0xa94u));  /* 006d06c2 MOV ESI,dword ptr [EBX + 0xa94] */
    {   /* 006d06c8 ADD ESP,0x10 */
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
    {   /* 006d06cb CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d06cdu; recomp_jump(c, 0x6d06e9u); return; }  /* 006d06cd JE 0x6d06e9 */
    c->eip = 0x6d06cdu; recomp_jump(c, 0x6d06cfu); return;
}
__attribute__((noinline)) void fn_006d06cf(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 006d06cf LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006d06d2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d06d3 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6d06d9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d06d3u; recomp_jump(c, 0x6d06d9u); return;
}
__attribute__((noinline)) void fn_006d06d9(X86 *RECOMP_CTX c) {
    {   /* 006d06d9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d06dbu; recomp_jump(c, 0x6d06e9u); return; }  /* 006d06db JNE 0x6d06e9 */
    c->eip = 0x6d06dbu; recomp_jump(c, 0x6d06ddu); return;
}
__attribute__((noinline)) void fn_006d06dd(X86 *RECOMP_CTX c) {
    {   /* 006d06dd CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d06dfu; recomp_jump(c, 0x6d06e9u); return; }  /* 006d06df JE 0x6d06e9 */
    c->eip = 0x6d06dfu; recomp_jump(c, 0x6d06e1u); return;
}
__attribute__((noinline)) void fn_006d06e1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006d06e1 MOV EDX,dword ptr [ESI] */
    {   /* 006d06e3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006d06e5 MOV ECX,ESI */
    {   /* 006d06e7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d06e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d06e7u; recomp_jump(c, 0x6d06e9u); return;
}
__attribute__((noinline)) void fn_006d06e9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x908u));  /* 006d06e9 MOV EDI,dword ptr [EBX + 0x908] */
    c->r[6] = (c->r[3] + 0x904u);  /* 006d06ef LEA ESI,dword ptr [EBX + 0x904] */
    {   /* 006d06f5 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006d06f7 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa368a8u));  /* 006d06f9 MOV dword ptr [ESI],0xa368a8 */
    if (c->eflags_zf) { c->eip = 0x6d06ffu; recomp_jump(c, 0x6d0711u); return; }  /* 006d06ff JE 0x6d0711 */
    c->eip = 0x6d06ffu; recomp_jump(c, 0x6d0701u); return;
}
__attribute__((noinline)) void fn_006d0701(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006d0701 MOV EDX,dword ptr [ESI] */
    c->r[0] = c->r[7];  /* 006d0703 MOV EAX,EDI */
    c->r[7] = rd32(c->r[7]);  /* 006d0705 MOV EDI,dword ptr [EDI] */
    {   /* 006d0707 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006d0708 MOV ECX,ESI */
    {   /* 006d070a CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6d070du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d070au; recomp_jump(c, 0x6d070du); return;
}
__attribute__((noinline)) void fn_006d070d(X86 *RECOMP_CTX c) {
    {   /* 006d070d CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d070fu; recomp_jump(c, 0x6d0701u); return; }  /* 006d070f JNE 0x6d0701 */
    c->eip = 0x6d070fu; recomp_jump(c, 0x6d0711u); return;
}
__attribute__((noinline)) void fn_006d0711(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[5]));  /* 006d0711 MOV dword ptr [ESI + 0xc],EBP */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[5]));  /* 006d0714 MOV dword ptr [ESI + 0x4],EBP */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[5]));  /* 006d0717 MOV dword ptr [ESI + 0x8],EBP */
    wr32(c->r[6], (uint32_t)(0xa3686cu));  /* 006d071a MOV dword ptr [ESI],0xa3686c */
    c->r[7] = rd32((c->r[3] + 0x8f8u));  /* 006d0720 MOV EDI,dword ptr [EBX + 0x8f8] */
    {   /* 006d0726 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = (c->r[3] + 0x8f4u);  /* 006d0728 LEA ESI,dword ptr [EBX + 0x8f4] */
    wr32(c->r[6], (uint32_t)(0xa3689cu));  /* 006d072e MOV dword ptr [ESI],0xa3689c */
    if (c->eflags_zf) { c->eip = 0x6d0734u; recomp_jump(c, 0x6d0746u); return; }  /* 006d0734 JE 0x6d0746 */
    c->eip = 0x6d0734u; recomp_jump(c, 0x6d0736u); return;
}
__attribute__((noinline)) void fn_006d0736(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006d0736 MOV EDX,dword ptr [ESI] */
    c->r[0] = c->r[7];  /* 006d0738 MOV EAX,EDI */
    c->r[7] = rd32(c->r[7]);  /* 006d073a MOV EDI,dword ptr [EDI] */
    {   /* 006d073c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006d073d MOV ECX,ESI */
    {   /* 006d073f CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6d0742u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d073fu; recomp_jump(c, 0x6d0742u); return;
}
__attribute__((noinline)) void fn_006d0742(X86 *RECOMP_CTX c) {
    {   /* 006d0742 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d0744u; recomp_jump(c, 0x6d0736u); return; }  /* 006d0744 JNE 0x6d0736 */
    c->eip = 0x6d0744u; recomp_jump(c, 0x6d0746u); return;
}
__attribute__((noinline)) void fn_006d0746(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[5]));  /* 006d0746 MOV dword ptr [ESI + 0xc],EBP */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[5]));  /* 006d0749 MOV dword ptr [ESI + 0x4],EBP */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[5]));  /* 006d074c MOV dword ptr [ESI + 0x8],EBP */
    wr32(c->r[6], (uint32_t)(0xa36860u));  /* 006d074f MOV dword ptr [ESI],0xa36860 */
    c->r[6] = rd32((c->r[3] + 0x8f0u));  /* 006d0755 MOV ESI,dword ptr [EBX + 0x8f0] */
    {   /* 006d075b CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d075du; recomp_jump(c, 0x6d0779u); return; }  /* 006d075d JE 0x6d0779 */
    c->eip = 0x6d075du; recomp_jump(c, 0x6d075fu); return;
}
__attribute__((noinline)) void fn_006d075f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006d075f LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006d0762 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d0763 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6d0769u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0763u; recomp_jump(c, 0x6d0769u); return;
}
__attribute__((noinline)) void fn_006d0769(X86 *RECOMP_CTX c) {
    {   /* 006d0769 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d076bu; recomp_jump(c, 0x6d0779u); return; }  /* 006d076b JNE 0x6d0779 */
    c->eip = 0x6d076bu; recomp_jump(c, 0x6d076du); return;
}
__attribute__((noinline)) void fn_006d076d(X86 *RECOMP_CTX c) {
    {   /* 006d076d CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d076fu; recomp_jump(c, 0x6d0779u); return; }  /* 006d076f JE 0x6d0779 */
    c->eip = 0x6d076fu; recomp_jump(c, 0x6d0771u); return;
}
__attribute__((noinline)) void fn_006d0771(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006d0771 MOV EDX,dword ptr [ESI] */
    {   /* 006d0773 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006d0775 MOV ECX,ESI */
    {   /* 006d0777 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d0779u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0777u; recomp_jump(c, 0x6d0779u); return;
}
__attribute__((noinline)) void fn_006d0779(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0x8e0u);  /* 006d0779 LEA ESI,dword ptr [EBX + 0x8e0] */
    c->r[1] = c->r[6];  /* 006d077f MOV ECX,ESI */
    wr32(c->r[6], (uint32_t)(0xa36bd0u));  /* 006d0781 MOV dword ptr [ESI],0xa36bd0 */
    {   /* 006d0787 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d078cu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x6d0787u; recomp_jump(c, 0x6d078cu); return;
}
__attribute__((noinline)) void fn_006d078c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006d078c MOV ECX,ESI */
    wr32(c->r[6], (uint32_t)(0xa36844u));  /* 006d078e MOV dword ptr [ESI],0xa36844 */
    {   /* 006d0794 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d0799u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x6d0794u; recomp_jump(c, 0x6d0799u); return;
}
__attribute__((noinline)) void fn_006d0799(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 006d0799 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 006d079c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d079d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d07a2u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d079du; recomp_jump(c, 0x6d07a2u); return;
}
__attribute__((noinline)) void fn_006d07a2(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0x8d0u);  /* 006d07a2 LEA ESI,dword ptr [EBX + 0x8d0] */
    {   /* 006d07a8 ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 006d07ab MOV ECX,ESI */
    wr32(c->r[6], (uint32_t)(0xa36bb4u));  /* 006d07ad MOV dword ptr [ESI],0xa36bb4 */
    {   /* 006d07b3 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d07b8u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x6d07b3u; recomp_jump(c, 0x6d07b8u); return;
}
__attribute__((noinline)) void fn_006d07b8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006d07b8 MOV ECX,ESI */
    wr32(c->r[6], (uint32_t)(0xa36828u));  /* 006d07ba MOV dword ptr [ESI],0xa36828 */
    {   /* 006d07c0 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d07c5u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x6d07c0u; recomp_jump(c, 0x6d07c5u); return;
}
__attribute__((noinline)) void fn_006d07c5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 006d07c5 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 006d07c8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d07c9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d07ceu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d07c9u; recomp_jump(c, 0x6d07ceu); return;
}
__attribute__((noinline)) void fn_006d07ce(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0x8c0u);  /* 006d07ce LEA ESI,dword ptr [EBX + 0x8c0] */
    {   /* 006d07d4 ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 006d07d7 MOV ECX,ESI */
    wr32(c->r[6], (uint32_t)(0xa36b98u));  /* 006d07d9 MOV dword ptr [ESI],0xa36b98 */
    {   /* 006d07df CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d07e4u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x6d07dfu; recomp_jump(c, 0x6d07e4u); return;
}
__attribute__((noinline)) void fn_006d07e4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006d07e4 MOV ECX,ESI */
    wr32(c->r[6], (uint32_t)(0xa3680cu));  /* 006d07e6 MOV dword ptr [ESI],0xa3680c */
    {   /* 006d07ec CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d07f1u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x6d07ecu; recomp_jump(c, 0x6d07f1u); return;
}
__attribute__((noinline)) void fn_006d07f1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 006d07f1 MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 006d07f4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d07f5 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d07fau);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d07f5u; recomp_jump(c, 0x6d07fau); return;
}
__attribute__((noinline)) void fn_006d07fa(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x89cu));  /* 006d07fa MOV ESI,dword ptr [EBX + 0x89c] */
    {   /* 006d0800 ADD ESP,0x4 */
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
    {   /* 006d0803 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d0805u; recomp_jump(c, 0x6d0821u); return; }  /* 006d0805 JE 0x6d0821 */
    c->eip = 0x6d0805u; recomp_jump(c, 0x6d0807u); return;
}
__attribute__((noinline)) void fn_006d0807(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006d0807 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006d080a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d080b CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6d0811u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d080bu; recomp_jump(c, 0x6d0811u); return;
}
__attribute__((noinline)) void fn_006d0811(X86 *RECOMP_CTX c) {
    {   /* 006d0811 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d0813u; recomp_jump(c, 0x6d0821u); return; }  /* 006d0813 JNE 0x6d0821 */
    c->eip = 0x6d0813u; recomp_jump(c, 0x6d0815u); return;
}
__attribute__((noinline)) void fn_006d0815(X86 *RECOMP_CTX c) {
    {   /* 006d0815 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d0817u; recomp_jump(c, 0x6d0821u); return; }  /* 006d0817 JE 0x6d0821 */
    c->eip = 0x6d0817u; recomp_jump(c, 0x6d0819u); return;
}
__attribute__((noinline)) void fn_006d0819(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006d0819 MOV EDX,dword ptr [ESI] */
    {   /* 006d081b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006d081d MOV ECX,ESI */
    {   /* 006d081f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d0821u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d081fu; recomp_jump(c, 0x6d0821u); return;
}
__attribute__((noinline)) void fn_006d0821(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0x884u);  /* 006d0821 LEA ESI,dword ptr [EBX + 0x884] */
    c->r[1] = c->r[6];  /* 006d0827 MOV ECX,ESI */
    wr32(c->r[6], (uint32_t)(0xa36b7cu));  /* 006d0829 MOV dword ptr [ESI],0xa36b7c */
    {   /* 006d082f CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d0834u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x6d082fu; recomp_jump(c, 0x6d0834u); return;
}
__attribute__((noinline)) void fn_006d0834(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006d0834 MOV ECX,ESI */
    wr32(c->r[6], (uint32_t)(0xa367f0u));  /* 006d0836 MOV dword ptr [ESI],0xa367f0 */
    {   /* 006d083c CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d0841u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x6d083cu; recomp_jump(c, 0x6d0841u); return;
}
__attribute__((noinline)) void fn_006d0841(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 006d0841 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 006d0844 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d0845 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d084au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d0845u; recomp_jump(c, 0x6d084au); return;
}
__attribute__((noinline)) void fn_006d084a(X86 *RECOMP_CTX c) {
    {   /* 006d084a ADD ESP,0x4 */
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
    c->r[7] = (c->r[3] + 0x874u);  /* 006d084d LEA EDI,dword ptr [EBX + 0x874] */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x4u));  /* 006d0853 MOV dword ptr [ESP + 0x14],0x4 */
    c->eip = 0x6d085bu; recomp_jump(c, 0x6d0860u); return;  /* 006d085b JMP 0x6d0860 */
}
__attribute__((noinline)) void fn_006d0860(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0xfffffffcu));  /* 006d0860 MOV ESI,dword ptr [EDI + -0x4] */
    {   /* 006d0863 SUB EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006d0866 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d0868u; recomp_jump(c, 0x6d0884u); return; }  /* 006d0868 JE 0x6d0884 */
    c->eip = 0x6d0868u; recomp_jump(c, 0x6d086au); return;
}
__attribute__((noinline)) void fn_006d086a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 006d086a LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006d086d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d086e CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6d0874u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d086eu; recomp_jump(c, 0x6d0874u); return;
}
__attribute__((noinline)) void fn_006d0874(X86 *RECOMP_CTX c) {
    {   /* 006d0874 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d0876u; recomp_jump(c, 0x6d0884u); return; }  /* 006d0876 JNE 0x6d0884 */
    c->eip = 0x6d0876u; recomp_jump(c, 0x6d0878u); return;
}
__attribute__((noinline)) void fn_006d0878(X86 *RECOMP_CTX c) {
    {   /* 006d0878 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d087au; recomp_jump(c, 0x6d0884u); return; }  /* 006d087a JE 0x6d0884 */
    c->eip = 0x6d087au; recomp_jump(c, 0x6d087cu); return;
}
__attribute__((noinline)) void fn_006d087c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006d087c MOV EDX,dword ptr [ESI] */
    {   /* 006d087e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006d0880 MOV ECX,ESI */
    {   /* 006d0882 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d0884u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0882u; recomp_jump(c, 0x6d0884u); return;
}
__attribute__((noinline)) void fn_006d0884(X86 *RECOMP_CTX c) {
    {   /* 006d0884 DEC dword ptr [ESP + 0x14] */
        uint32_t ad_ = (c->r[4] + 0x14u);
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
    if (!c->eflags_zf) { c->eip = 0x6d0888u; recomp_jump(c, 0x6d0860u); return; }  /* 006d0888 JNE 0x6d0860 */
    c->eip = 0x6d0888u; recomp_jump(c, 0x6d088au); return;
}
__attribute__((noinline)) void fn_006d088a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x624u));  /* 006d088a MOV ESI,dword ptr [EBX + 0x624] */
    {   /* 006d0890 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006d0892 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x6d0893u; recomp_jump(c, 0x6d08afu); return; }  /* 006d0893 JE 0x6d08af */
    c->eip = 0x6d0893u; recomp_jump(c, 0x6d0895u); return;
}
__attribute__((noinline)) void fn_006d0895(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006d0895 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006d0898 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d0899 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6d089fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d0899u; recomp_jump(c, 0x6d089fu); return;
}
__attribute__((noinline)) void fn_006d089f(X86 *RECOMP_CTX c) {
    {   /* 006d089f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6d08a1u; recomp_jump(c, 0x6d08afu); return; }  /* 006d08a1 JNE 0x6d08af */
    c->eip = 0x6d08a1u; recomp_jump(c, 0x6d08a3u); return;
}
__attribute__((noinline)) void fn_006d08a3(X86 *RECOMP_CTX c) {
    {   /* 006d08a3 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6d08a5u; recomp_jump(c, 0x6d08afu); return; }  /* 006d08a5 JE 0x6d08af */
    c->eip = 0x6d08a5u; recomp_jump(c, 0x6d08a7u); return;
}
__attribute__((noinline)) void fn_006d08a7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006d08a7 MOV EDX,dword ptr [ESI] */
    {   /* 006d08a9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006d08ab MOV ECX,ESI */
    {   /* 006d08ad CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6d08afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6d08adu; recomp_jump(c, 0x6d08afu); return;
}
__attribute__((noinline)) void fn_006d08af(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0x604u);  /* 006d08af LEA ESI,dword ptr [EBX + 0x604] */
    c->r[1] = c->r[6];  /* 006d08b5 MOV ECX,ESI */
    wr32(c->r[6], (uint32_t)(0xa36b60u));  /* 006d08b7 MOV dword ptr [ESI],0xa36b60 */
    {   /* 006d08bd CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d08c2u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x6d08bdu; recomp_jump(c, 0x6d08c2u); return;
}
__attribute__((noinline)) void fn_006d08c2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006d08c2 MOV ECX,ESI */
    wr32(c->r[6], (uint32_t)(0xa367d4u));  /* 006d08c4 MOV dword ptr [ESI],0xa367d4 */
    {   /* 006d08ca CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d08cfu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x6d08cau; recomp_jump(c, 0x6d08cfu); return;
}
__attribute__((noinline)) void fn_006d08cf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 006d08cf MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 006d08d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006d08d3 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d08d8u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6d08d3u; recomp_jump(c, 0x6d08d8u); return;
}
__attribute__((noinline)) void fn_006d08d8(X86 *RECOMP_CTX c) {
    {   /* 006d08d8 ADD ESP,0x4 */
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
    c->r[1] = c->r[3];  /* 006d08db MOV ECX,EBX */
    {   /* 006d08dd CALL 0x6f31e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6d08e2u);
        recomp_call(c, 0x6f31e0u);
    }
    c->eip = 0x6d08ddu; recomp_jump(c, 0x6d08e2u); return;
}
__attribute__((noinline)) void fn_006d08e2(X86 *RECOMP_CTX c) {
    {   /* 006d08e2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006d08e3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006d08e4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006d08e5 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006d08e8 RET */
}
__attribute__((noinline)) void fn_006d08e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[0] * 4u));  /* 006d08e9 MOV EAX,dword ptr [ESI + EAX*0x4] */
    c->eip = 0x6d08ecu; recomp_jump(c, 0x6d0402u); return;  /* 006d08ec JMP 0x6d0402 */
}
bool unit_006d0000(X86* c, uint32_t va) {
    switch (va) {
    case 0x6d0000: fn_006d0000(c); return true;
    case 0x6d000f: fn_006d000f(c); return true;
    case 0x6d001f: fn_006d001f(c); return true;
    case 0x6d0020: fn_006d0020(c); return true;
    case 0x6d0030: fn_006d0030(c); return true;
    case 0x6d0040: fn_006d0040(c); return true;
    case 0x6d004e: fn_006d004e(c); return true;
    case 0x6d005e: fn_006d005e(c); return true;
    case 0x6d0070: fn_006d0070(c); return true;
    case 0x6d007f: fn_006d007f(c); return true;
    case 0x6d0088: fn_006d0088(c); return true;
    case 0x6d0098: fn_006d0098(c); return true;
    case 0x6d00a0: fn_006d00a0(c); return true;
    case 0x6d00ae: fn_006d00ae(c); return true;
    case 0x6d00c0: fn_006d00c0(c); return true;
    case 0x6d00d0: fn_006d00d0(c); return true;
    case 0x6d00d9: fn_006d00d9(c); return true;
    case 0x6d00e0: fn_006d00e0(c); return true;
    case 0x6d00ee: fn_006d00ee(c); return true;
    case 0x6d00f2: fn_006d00f2(c); return true;
    case 0x6d00f4: fn_006d00f4(c); return true;
    case 0x6d00fc: fn_006d00fc(c); return true;
    case 0x6d0108: fn_006d0108(c); return true;
    case 0x6d0112: fn_006d0112(c); return true;
    case 0x6d0115: fn_006d0115(c); return true;
    case 0x6d0120: fn_006d0120(c); return true;
    case 0x6d012f: fn_006d012f(c); return true;
    case 0x6d0136: fn_006d0136(c); return true;
    case 0x6d013d: fn_006d013d(c); return true;
    case 0x6d014a: fn_006d014a(c); return true;
    case 0x6d0151: fn_006d0151(c); return true;
    case 0x6d015d: fn_006d015d(c); return true;
    case 0x6d0171: fn_006d0171(c); return true;
    case 0x6d0187: fn_006d0187(c); return true;
    case 0x6d018a: fn_006d018a(c); return true;
    case 0x6d0191: fn_006d0191(c); return true;
    case 0x6d0196: fn_006d0196(c); return true;
    case 0x6d019c: fn_006d019c(c); return true;
    case 0x6d01a6: fn_006d01a6(c); return true;
    case 0x6d01a9: fn_006d01a9(c); return true;
    case 0x6d01af: fn_006d01af(c); return true;
    case 0x6d01c0: fn_006d01c0(c); return true;
    case 0x6d01d8: fn_006d01d8(c); return true;
    case 0x6d01e2: fn_006d01e2(c); return true;
    case 0x6d01ed: fn_006d01ed(c); return true;
    case 0x6d01f0: fn_006d01f0(c); return true;
    case 0x6d0201: fn_006d0201(c); return true;
    case 0x6d020b: fn_006d020b(c); return true;
    case 0x6d0217: fn_006d0217(c); return true;
    case 0x6d0220: fn_006d0220(c); return true;
    case 0x6d0236: fn_006d0236(c); return true;
    case 0x6d0241: fn_006d0241(c); return true;
    case 0x6d0252: fn_006d0252(c); return true;
    case 0x6d0267: fn_006d0267(c); return true;
    case 0x6d0270: fn_006d0270(c); return true;
    case 0x6d0278: fn_006d0278(c); return true;
    case 0x6d0281: fn_006d0281(c); return true;
    case 0x6d0287: fn_006d0287(c); return true;
    case 0x6d0291: fn_006d0291(c); return true;
    case 0x6d0295: fn_006d0295(c); return true;
    case 0x6d0299: fn_006d0299(c); return true;
    case 0x6d02a2: fn_006d02a2(c); return true;
    case 0x6d02a8: fn_006d02a8(c); return true;
    case 0x6d02b6: fn_006d02b6(c); return true;
    case 0x6d02c0: fn_006d02c0(c); return true;
    case 0x6d02d7: fn_006d02d7(c); return true;
    case 0x6d02ee: fn_006d02ee(c); return true;
    case 0x6d02f0: fn_006d02f0(c); return true;
    case 0x6d02f9: fn_006d02f9(c); return true;
    case 0x6d0302: fn_006d0302(c); return true;
    case 0x6d0314: fn_006d0314(c); return true;
    case 0x6d0320: fn_006d0320(c); return true;
    case 0x6d0324: fn_006d0324(c); return true;
    case 0x6d032c: fn_006d032c(c); return true;
    case 0x6d032e: fn_006d032e(c); return true;
    case 0x6d0334: fn_006d0334(c); return true;
    case 0x6d033e: fn_006d033e(c); return true;
    case 0x6d0342: fn_006d0342(c); return true;
    case 0x6d0347: fn_006d0347(c); return true;
    case 0x6d035c: fn_006d035c(c); return true;
    case 0x6d0364: fn_006d0364(c); return true;
    case 0x6d0370: fn_006d0370(c); return true;
    case 0x6d0376: fn_006d0376(c); return true;
    case 0x6d037e: fn_006d037e(c); return true;
    case 0x6d0380: fn_006d0380(c); return true;
    case 0x6d0384: fn_006d0384(c); return true;
    case 0x6d038d: fn_006d038d(c); return true;
    case 0x6d0396: fn_006d0396(c); return true;
    case 0x6d039a: fn_006d039a(c); return true;
    case 0x6d03a1: fn_006d03a1(c); return true;
    case 0x6d03a6: fn_006d03a6(c); return true;
    case 0x6d03ab: fn_006d03ab(c); return true;
    case 0x6d03b6: fn_006d03b6(c); return true;
    case 0x6d03c1: fn_006d03c1(c); return true;
    case 0x6d03cc: fn_006d03cc(c); return true;
    case 0x6d03d2: fn_006d03d2(c); return true;
    case 0x6d03e3: fn_006d03e3(c); return true;
    case 0x6d03f0: fn_006d03f0(c); return true;
    case 0x6d03f8: fn_006d03f8(c); return true;
    case 0x6d0400: fn_006d0400(c); return true;
    case 0x6d0402: fn_006d0402(c); return true;
    case 0x6d040e: fn_006d040e(c); return true;
    case 0x6d0410: fn_006d0410(c); return true;
    case 0x6d042e: fn_006d042e(c); return true;
    case 0x6d043a: fn_006d043a(c); return true;
    case 0x6d0445: fn_006d0445(c); return true;
    case 0x6d0449: fn_006d0449(c); return true;
    case 0x6d0450: fn_006d0450(c); return true;
    case 0x6d0458: fn_006d0458(c); return true;
    case 0x6d045e: fn_006d045e(c); return true;
    case 0x6d0465: fn_006d0465(c); return true;
    case 0x6d046f: fn_006d046f(c); return true;
    case 0x6d0473: fn_006d0473(c); return true;
    case 0x6d0477: fn_006d0477(c); return true;
    case 0x6d047f: fn_006d047f(c); return true;
    case 0x6d0486: fn_006d0486(c); return true;
    case 0x6d0496: fn_006d0496(c); return true;
    case 0x6d049a: fn_006d049a(c); return true;
    case 0x6d04a1: fn_006d04a1(c); return true;
    case 0x6d04a7: fn_006d04a7(c); return true;
    case 0x6d04ae: fn_006d04ae(c); return true;
    case 0x6d04b8: fn_006d04b8(c); return true;
    case 0x6d04bc: fn_006d04bc(c); return true;
    case 0x6d04c0: fn_006d04c0(c); return true;
    case 0x6d04c9: fn_006d04c9(c); return true;
    case 0x6d04d0: fn_006d04d0(c); return true;
    case 0x6d04da: fn_006d04da(c); return true;
    case 0x6d04de: fn_006d04de(c); return true;
    case 0x6d04e6: fn_006d04e6(c); return true;
    case 0x6d04f4: fn_006d04f4(c); return true;
    case 0x6d04ff: fn_006d04ff(c); return true;
    case 0x6d0509: fn_006d0509(c); return true;
    case 0x6d0513: fn_006d0513(c); return true;
    case 0x6d0517: fn_006d0517(c); return true;
    case 0x6d051b: fn_006d051b(c); return true;
    case 0x6d0523: fn_006d0523(c); return true;
    case 0x6d0529: fn_006d0529(c); return true;
    case 0x6d0533: fn_006d0533(c); return true;
    case 0x6d0539: fn_006d0539(c); return true;
    case 0x6d0549: fn_006d0549(c); return true;
    case 0x6d054f: fn_006d054f(c); return true;
    case 0x6d0555: fn_006d0555(c); return true;
    case 0x6d055f: fn_006d055f(c); return true;
    case 0x6d056b: fn_006d056b(c); return true;
    case 0x6d057d: fn_006d057d(c); return true;
    case 0x6d0587: fn_006d0587(c); return true;
    case 0x6d058d: fn_006d058d(c); return true;
    case 0x6d0593: fn_006d0593(c); return true;
    case 0x6d059d: fn_006d059d(c); return true;
    case 0x6d05a3: fn_006d05a3(c); return true;
    case 0x6d05b3: fn_006d05b3(c); return true;
    case 0x6d05b9: fn_006d05b9(c); return true;
    case 0x6d05c9: fn_006d05c9(c); return true;
    case 0x6d05d0: fn_006d05d0(c); return true;
    case 0x6d05d6: fn_006d05d6(c); return true;
    case 0x6d05d9: fn_006d05d9(c); return true;
    case 0x6d05e1: fn_006d05e1(c); return true;
    case 0x6d05eb: fn_006d05eb(c); return true;
    case 0x6d05f5: fn_006d05f5(c); return true;
    case 0x6d05f9: fn_006d05f9(c); return true;
    case 0x6d05fd: fn_006d05fd(c); return true;
    case 0x6d0605: fn_006d0605(c); return true;
    case 0x6d060b: fn_006d060b(c); return true;
    case 0x6d0616: fn_006d0616(c); return true;
    case 0x6d0620: fn_006d0620(c); return true;
    case 0x6d0626: fn_006d0626(c); return true;
    case 0x6d062c: fn_006d062c(c); return true;
    case 0x6d0638: fn_006d0638(c); return true;
    case 0x6d0644: fn_006d0644(c); return true;
    case 0x6d0650: fn_006d0650(c); return true;
    case 0x6d065c: fn_006d065c(c); return true;
    case 0x6d0666: fn_006d0666(c); return true;
    case 0x6d066d: fn_006d066d(c); return true;
    case 0x6d0684: fn_006d0684(c); return true;
    case 0x6d069a: fn_006d069a(c); return true;
    case 0x6d06ac: fn_006d06ac(c); return true;
    case 0x6d06c2: fn_006d06c2(c); return true;
    case 0x6d06cf: fn_006d06cf(c); return true;
    case 0x6d06d9: fn_006d06d9(c); return true;
    case 0x6d06dd: fn_006d06dd(c); return true;
    case 0x6d06e1: fn_006d06e1(c); return true;
    case 0x6d06e9: fn_006d06e9(c); return true;
    case 0x6d0701: fn_006d0701(c); return true;
    case 0x6d070d: fn_006d070d(c); return true;
    case 0x6d0711: fn_006d0711(c); return true;
    case 0x6d0736: fn_006d0736(c); return true;
    case 0x6d0742: fn_006d0742(c); return true;
    case 0x6d0746: fn_006d0746(c); return true;
    case 0x6d075f: fn_006d075f(c); return true;
    case 0x6d0769: fn_006d0769(c); return true;
    case 0x6d076d: fn_006d076d(c); return true;
    case 0x6d0771: fn_006d0771(c); return true;
    case 0x6d0779: fn_006d0779(c); return true;
    case 0x6d078c: fn_006d078c(c); return true;
    case 0x6d0799: fn_006d0799(c); return true;
    case 0x6d07a2: fn_006d07a2(c); return true;
    case 0x6d07b8: fn_006d07b8(c); return true;
    case 0x6d07c5: fn_006d07c5(c); return true;
    case 0x6d07ce: fn_006d07ce(c); return true;
    case 0x6d07e4: fn_006d07e4(c); return true;
    case 0x6d07f1: fn_006d07f1(c); return true;
    case 0x6d07fa: fn_006d07fa(c); return true;
    case 0x6d0807: fn_006d0807(c); return true;
    case 0x6d0811: fn_006d0811(c); return true;
    case 0x6d0815: fn_006d0815(c); return true;
    case 0x6d0819: fn_006d0819(c); return true;
    case 0x6d0821: fn_006d0821(c); return true;
    case 0x6d0834: fn_006d0834(c); return true;
    case 0x6d0841: fn_006d0841(c); return true;
    case 0x6d084a: fn_006d084a(c); return true;
    case 0x6d0860: fn_006d0860(c); return true;
    case 0x6d086a: fn_006d086a(c); return true;
    case 0x6d0874: fn_006d0874(c); return true;
    case 0x6d0878: fn_006d0878(c); return true;
    case 0x6d087c: fn_006d087c(c); return true;
    case 0x6d0884: fn_006d0884(c); return true;
    case 0x6d088a: fn_006d088a(c); return true;
    case 0x6d0895: fn_006d0895(c); return true;
    case 0x6d089f: fn_006d089f(c); return true;
    case 0x6d08a3: fn_006d08a3(c); return true;
    case 0x6d08a7: fn_006d08a7(c); return true;
    case 0x6d08af: fn_006d08af(c); return true;
    case 0x6d08c2: fn_006d08c2(c); return true;
    case 0x6d08cf: fn_006d08cf(c); return true;
    case 0x6d08d8: fn_006d08d8(c); return true;
    case 0x6d08e2: fn_006d08e2(c); return true;
    case 0x6d08e9: fn_006d08e9(c); return true;
    default: return false;
    }
}
