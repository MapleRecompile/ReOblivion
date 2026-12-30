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
__attribute__((noinline)) void fn_006e0000(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 006e0000 MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[2] * 2u + 0xae7180u))) & 0xffffu);  /* 006e0004 MOV AX,word ptr [EDX*0x2 + 0xae7180] */
    {   /* 006e000c CMP AX,0x8 */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6e0010u; recomp_jump(c, 0x6e0034u); return; }  /* 006e0010 JAE 0x6e0034 */
    c->eip = 0x6e0010u; recomp_jump(c, 0x6e0012u); return;
}
__attribute__((noinline)) void fn_006e0012(X86 *RECOMP_CTX c) {
    {   /* 006e0012 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[1]);  /* 006e0013 MOV ESI,dword ptr [ECX] */
    {   /* 006e0015 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (uint32_t)((uint16_t)c->r[0]);  /* 006e0016 MOVZX EDI,AX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 006e0019 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 006e001d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[7] + c->r[0] * 8u);  /* 006e001f LEA EDI,dword ptr [EDI + EAX*0x8] */
    c->r[7] = rd32((c->r[1] + c->r[7] * 8u + 0x924u));  /* 006e0022 MOV EDI,dword ptr [ECX + EDI*0x8 + 0x924] */
    {   /* 006e0029 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e002a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e002b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e002c CALL dword ptr [ESI + 0xc8] */
        uint32_t t_ = rd32((c->r[6] + 0xc8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e0032u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e002cu; recomp_jump(c, 0x6e0032u); return;
}
__attribute__((noinline)) void fn_006e0032(X86 *RECOMP_CTX c) {
    {   /* 006e0032 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006e0033 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6e0033u; recomp_jump(c, 0x6e0034u); return;
}
__attribute__((noinline)) void fn_006e0034(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006e0034 RET 0x8 */
}
__attribute__((noinline)) void fn_006e0040(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0xfa0u);  /* 006e0040 LEA EAX,dword ptr [ECX + 0xfa0] */
    {   /* 006e0046 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006e0048 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 006e004a MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006e004d MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 006e0050 MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 006e0053 MOV dword ptr [EAX + 0x10],ECX */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[1]));  /* 006e0056 MOV dword ptr [EAX + 0x14],ECX */
    wr32((c->r[0] + 0x18u), (uint32_t)(c->r[1]));  /* 006e0059 MOV dword ptr [EAX + 0x18],ECX */
    wr32((c->r[0] + 0x1cu), (uint32_t)(c->r[1]));  /* 006e005c MOV dword ptr [EAX + 0x1c],ECX */
    wr32((c->r[0] + 0x20u), (uint32_t)(c->r[1]));  /* 006e005f MOV dword ptr [EAX + 0x20],ECX */
    wr32((c->r[0] + 0x24u), (uint32_t)(c->r[1]));  /* 006e0062 MOV dword ptr [EAX + 0x24],ECX */
    wr32((c->r[0] + 0x28u), (uint32_t)(c->r[1]));  /* 006e0065 MOV dword ptr [EAX + 0x28],ECX */
    wr32((c->r[0] + 0x2cu), (uint32_t)(c->r[1]));  /* 006e0068 MOV dword ptr [EAX + 0x2c],ECX */
    wr32((c->r[0] + 0x30u), (uint32_t)(c->r[1]));  /* 006e006b MOV dword ptr [EAX + 0x30],ECX */
    wr32((c->r[0] + 0x34u), (uint32_t)(c->r[1]));  /* 006e006e MOV dword ptr [EAX + 0x34],ECX */
    wr32((c->r[0] + 0x38u), (uint32_t)(c->r[1]));  /* 006e0071 MOV dword ptr [EAX + 0x38],ECX */
    wr32((c->r[0] + 0x3cu), (uint32_t)(c->r[1]));  /* 006e0074 MOV dword ptr [EAX + 0x3c],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e0077 RET */
}
__attribute__((noinline)) void fn_006e0080(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006e0080 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 006e0084 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 006e0088 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0089 CMP dword ptr [ECX + EAX*0x4 + 0xfa0],EDX */
        uint32_t ad_ = (c->r[1] + c->r[0] * 4u + 0xfa0u);
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e0090u; recomp_jump(c, 0x6e00aau); return; }  /* 006e0090 JE 0x6e00aa */
    c->eip = 0x6e0090u; recomp_jump(c, 0x6e0092u); return;
}
__attribute__((noinline)) void fn_006e0092(X86 *RECOMP_CTX c) {
    {   /* 006e0092 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + c->r[0] * 4u + 0xfa0u), (uint32_t)(c->r[2]));  /* 006e0093 MOV dword ptr [ECX + EAX*0x4 + 0xfa0],EDX */
    c->r[1] = rd32((c->r[1] + 0xff8u));  /* 006e009a MOV ECX,dword ptr [ECX + 0xff8] */
    c->r[6] = rd32(c->r[1]);  /* 006e00a0 MOV ESI,dword ptr [ECX] */
    {   /* 006e00a2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e00a3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e00a4 CALL dword ptr [ESI + 0x104] */
        uint32_t t_ = rd32((c->r[6] + 0x104u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e00aau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e00a4u; recomp_jump(c, 0x6e00aau); return;
}
__attribute__((noinline)) void fn_006e00aa(X86 *RECOMP_CTX c) {
    {   /* 006e00aa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006e00ab RET 0x8 */
}
__attribute__((noinline)) void fn_006e00b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006e00b0 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u + 0xfa0u));  /* 006e00b4 MOV EAX,dword ptr [ECX + EAX*0x4 + 0xfa0] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006e00bb RET 0x4 */
}
__attribute__((noinline)) void fn_006e00c0(X86 *RECOMP_CTX c) {
    {   /* 006e00c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e00c1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 006e00c2 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 006e00c6 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 006e00c8 MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x6e00cau; recomp_jump(c, 0x6e00fdu); return; }  /* 006e00ca JE 0x6e00fd */
    c->eip = 0x6e00cau; recomp_jump(c, 0x6e00ccu); return;
}
__attribute__((noinline)) void fn_006e00cc(X86 *RECOMP_CTX c) {
    {   /* 006e00cc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e00cd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e00ce XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[3] + 0xfa0u);  /* 006e00d0 LEA EDI,dword ptr [EBX + 0xfa0] */
    c->eip = 0x6e00d0u; recomp_jump(c, 0x6e00d6u); return;
}
__attribute__((noinline)) void fn_006e00d6(X86 *RECOMP_CTX c) {
    {   /* 006e00d6 CMP dword ptr [EDI],EBP */
        uint32_t ad_ = c->r[7];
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
    if (!c->eflags_zf) { c->eip = 0x6e00d8u; recomp_jump(c, 0x6e00f2u); return; }  /* 006e00d8 JNE 0x6e00f2 */
    c->eip = 0x6e00d8u; recomp_jump(c, 0x6e00dau); return;
}
__attribute__((noinline)) void fn_006e00da(X86 *RECOMP_CTX c) {
    {   /* 006e00da PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[7], (uint32_t)(0x0u));  /* 006e00dc MOV dword ptr [EDI],0x0 */
    c->r[0] = rd32((c->r[3] + 0xff8u));  /* 006e00e2 MOV EAX,dword ptr [EBX + 0xff8] */
    c->r[1] = rd32(c->r[0]);  /* 006e00e8 MOV ECX,dword ptr [EAX] */
    {   /* 006e00ea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e00eb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e00ec CALL dword ptr [ECX + 0x104] */
        uint32_t t_ = rd32((c->r[1] + 0x104u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e00f2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e00ecu; recomp_jump(c, 0x6e00f2u); return;
}
__attribute__((noinline)) void fn_006e00f2(X86 *RECOMP_CTX c) {
    {   /* 006e00f2 INC ESI */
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
    {   /* 006e00f3 ADD EDI,0x4 */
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
    {   /* 006e00f6 CMP ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6e00f9u; recomp_jump(c, 0x6e00d6u); return; }  /* 006e00f9 JB 0x6e00d6 */
    c->eip = 0x6e00f9u; recomp_jump(c, 0x6e00fbu); return;
}
__attribute__((noinline)) void fn_006e00fb(X86 *RECOMP_CTX c) {
    {   /* 006e00fb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006e00fc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6e00fcu; recomp_jump(c, 0x6e00fdu); return;
}
__attribute__((noinline)) void fn_006e00fd(X86 *RECOMP_CTX c) {
    {   /* 006e00fd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006e00fe POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006e00ff RET 0x4 */
}
__attribute__((noinline)) void fn_006e0110(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 006e0110 MOV AL,byte ptr [ESP + 0x4] */
    wr8((c->r[1] + 0xff4u), (uint8_t)((uint8_t)c->r[0]));  /* 006e0114 MOV byte ptr [ECX + 0xff4],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006e011a RET 0x4 */
}
__attribute__((noinline)) void fn_006e0120(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0xff4u))) & 0xffu);  /* 006e0120 MOV AL,byte ptr [ECX + 0xff4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e0126 RET */
}
__attribute__((noinline)) void fn_006e0130(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 006e0130 MOV AL,byte ptr [ESP + 0x4] */
    wr8((c->r[1] + 0xff5u), (uint8_t)((uint8_t)c->r[0]));  /* 006e0134 MOV byte ptr [ECX + 0xff5],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006e013a RET 0x4 */
}
__attribute__((noinline)) void fn_006e0140(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0xff5u))) & 0xffu);  /* 006e0140 MOV AL,byte ptr [ECX + 0xff5] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e0146 RET */
}
__attribute__((noinline)) void fn_006e0150(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x8u))) & 0xffu);  /* 006e0150 MOV AL,byte ptr [ESP + 0x8] */
    {   /* 006e0154 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e0156u; recomp_jump(c, 0x6e0164u); return; }  /* 006e0156 JE 0x6e0164 */
    c->eip = 0x6e0156u; recomp_jump(c, 0x6e0158u); return;
}
__attribute__((noinline)) void fn_006e0158(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xfe0u));  /* 006e0158 MOV EAX,dword ptr [ECX + 0xfe0] */
    wr32((c->r[1] + 0xfe4u), (uint32_t)(c->r[0]));  /* 006e015e MOV dword ptr [ECX + 0xfe4],EAX */
    c->eip = 0x6e015eu; recomp_jump(c, 0x6e0164u); return;
}
__attribute__((noinline)) void fn_006e0164(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006e0164 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006e0168 CMP dword ptr [ECX + 0xfe0],EAX */
        uint32_t ad_ = (c->r[1] + 0xfe0u);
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
    if (c->eflags_zf) { c->eip = 0x6e016eu; recomp_jump(c, 0x6e018cu); return; }  /* 006e016e JE 0x6e018c */
    c->eip = 0x6e016eu; recomp_jump(c, 0x6e0170u); return;
}
__attribute__((noinline)) void fn_006e0170(X86 *RECOMP_CTX c) {
L_006e0170: ;
    wr32((c->r[1] + 0xfe0u), (uint32_t)(c->r[0]));  /* 006e0170 MOV dword ptr [ECX + 0xfe0],EAX */
L_006e0176: ;
    c->r[1] = rd32((c->r[1] + 0xff8u));  /* 006e0176 MOV ECX,dword ptr [ECX + 0xff8] */
L_006e017c: ;
    c->r[2] = rd32(c->r[1]);  /* 006e017c MOV EDX,dword ptr [ECX] */
L_006e017e: ;
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 006e017e MOV dword ptr [ESP + 0x8],EAX */
L_006e0182: ;
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 006e0182 MOV dword ptr [ESP + 0x4],ECX */
L_006e0186: ;
    {   /* 006e0186 JMP dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_006e018c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006e018c RET 0x8 */
}
__attribute__((noinline)) void fn_006e0190(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xfe0u));  /* 006e0190 MOV EAX,dword ptr [ECX + 0xfe0] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e0196 RET */
}
__attribute__((noinline)) void fn_006e01a0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0xfe4u));  /* 006e01a0 MOV EDX,dword ptr [ECX + 0xfe4] */
    c->r[0] = rd32(c->r[1]);  /* 006e01a6 MOV EAX,dword ptr [ECX] */
    {   /* 006e01a8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e01aa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e01ab CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e01b1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e01abu; recomp_jump(c, 0x6e01b1u); return;
}
__attribute__((noinline)) void fn_006e01b1(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e01b1 RET */
}
__attribute__((noinline)) void fn_006e01c0(X86 *RECOMP_CTX c) {
    {   /* 006e01c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006e01c1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xfe0u));  /* 006e01c3 MOV EAX,dword ptr [ESI + 0xfe0] */
    {   /* 006e01c9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006e01ca MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 006e01ce CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x6e01d0u; recomp_jump(c, 0x6e01edu); return; }  /* 006e01d0 JNE 0x6e01ed */
    c->eip = 0x6e01d0u; recomp_jump(c, 0x6e01d2u); return;
}
__attribute__((noinline)) void fn_006e01d2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xff8u));  /* 006e01d2 MOV EAX,dword ptr [ESI + 0xff8] */
    {   /* 006e01d8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xfe0u), (uint32_t)(0x0u));  /* 006e01da MOV dword ptr [ESI + 0xfe0],0x0 */
    c->r[1] = rd32(c->r[0]);  /* 006e01e4 MOV ECX,dword ptr [EAX] */
    {   /* 006e01e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e01e7 CALL dword ptr [ECX + 0x170] */
        uint32_t t_ = rd32((c->r[1] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e01edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e01e7u; recomp_jump(c, 0x6e01edu); return;
}
__attribute__((noinline)) void fn_006e01ed(X86 *RECOMP_CTX c) {
    {   /* 006e01ed CMP dword ptr [ESI + 0xfe4],EDI */
        uint32_t ad_ = (c->r[6] + 0xfe4u);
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
    if (!c->eflags_zf) { c->eip = 0x6e01f3u; recomp_jump(c, 0x6e01ffu); return; }  /* 006e01f3 JNE 0x6e01ff */
    c->eip = 0x6e01f3u; recomp_jump(c, 0x6e01f5u); return;
}
__attribute__((noinline)) void fn_006e01f5(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xfe4u), (uint32_t)(0x0u));  /* 006e01f5 MOV dword ptr [ESI + 0xfe4],0x0 */
    c->eip = 0x6e01f5u; recomp_jump(c, 0x6e01ffu); return;
}
__attribute__((noinline)) void fn_006e01ff(X86 *RECOMP_CTX c) {
    {   /* 006e01ff POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006e0200 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006e0201 RET 0x4 */
}
__attribute__((noinline)) void fn_006e0210(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006e0210 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006e0214 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e0216u; recomp_jump(c, 0x6e0261u); return; }  /* 006e0216 JE 0x6e0261 */
    c->eip = 0x6e0216u; recomp_jump(c, 0x6e0218u); return;
}
__attribute__((noinline)) void fn_006e0218(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x1000u))) & 0xffu);  /* 006e0218 MOV DL,byte ptr [ECX + 0x1000] */
    {   /* 006e021e TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6e0220u; recomp_jump(c, 0x6e022au); return; }  /* 006e0220 JNE 0x6e022a */
    c->eip = 0x6e0220u; recomp_jump(c, 0x6e0222u); return;
}
__attribute__((noinline)) void fn_006e0222(X86 *RECOMP_CTX c) {
    {   /* 006e0222 CMP dword ptr [ECX + 0x1004],EAX */
        uint32_t ad_ = (c->r[1] + 0x1004u);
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
    if (c->eflags_zf) { c->eip = 0x6e0228u; recomp_jump(c, 0x6e0261u); return; }  /* 006e0228 JE 0x6e0261 */
    c->eip = 0x6e0228u; recomp_jump(c, 0x6e022au); return;
}
__attribute__((noinline)) void fn_006e022a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x8u))) & 0xffu);  /* 006e022a MOV DL,byte ptr [ESP + 0x8] */
    {   /* 006e022e TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[1] + 0x1000u), (uint8_t)(0x0u));  /* 006e0230 MOV byte ptr [ECX + 0x1000],0x0 */
    if (c->eflags_zf) { c->eip = 0x6e0237u; recomp_jump(c, 0x6e0245u); return; }  /* 006e0237 JE 0x6e0245 */
    c->eip = 0x6e0237u; recomp_jump(c, 0x6e0239u); return;
}
__attribute__((noinline)) void fn_006e0239(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x1004u));  /* 006e0239 MOV EDX,dword ptr [ECX + 0x1004] */
    wr32((c->r[1] + 0x1008u), (uint32_t)(c->r[2]));  /* 006e023f MOV dword ptr [ECX + 0x1008],EDX */
    c->eip = 0x6e023fu; recomp_jump(c, 0x6e0245u); return;
}
__attribute__((noinline)) void fn_006e0245(X86 *RECOMP_CTX c) {
L_006e0245: ;
    wr32((c->r[1] + 0x1004u), (uint32_t)(c->r[0]));  /* 006e0245 MOV dword ptr [ECX + 0x1004],EAX */
L_006e024b: ;
    c->r[1] = rd32((c->r[1] + 0xff8u));  /* 006e024b MOV ECX,dword ptr [ECX + 0xff8] */
L_006e0251: ;
    c->r[2] = rd32(c->r[1]);  /* 006e0251 MOV EDX,dword ptr [ECX] */
L_006e0253: ;
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 006e0253 MOV dword ptr [ESP + 0x8],EAX */
L_006e0257: ;
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 006e0257 MOV dword ptr [ESP + 0x4],ECX */
L_006e025b: ;
    {   /* 006e025b JMP dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_006e0261(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006e0261 RET 0x8 */
}
__attribute__((noinline)) void fn_006e0270(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x1000u))) & 0xffu);  /* 006e0270 MOV AL,byte ptr [ECX + 0x1000] */
    {   /* 006e0276 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e0278u; recomp_jump(c, 0x6e027du); return; }  /* 006e0278 JE 0x6e027d */
    c->eip = 0x6e0278u; recomp_jump(c, 0x6e027au); return;
}
__attribute__((noinline)) void fn_006e027a(X86 *RECOMP_CTX c) {
    {   /* 006e027a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e027c RET */
}
__attribute__((noinline)) void fn_006e027d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x1004u));  /* 006e027d MOV EAX,dword ptr [ECX + 0x1004] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e0283 RET */
}
__attribute__((noinline)) void fn_006e0290(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x1008u));  /* 006e0290 MOV EDX,dword ptr [ECX + 0x1008] */
    c->r[0] = rd32(c->r[1]);  /* 006e0296 MOV EAX,dword ptr [ECX] */
    {   /* 006e0298 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e029a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e029b CALL dword ptr [EAX + 0x98] */
        uint32_t t_ = rd32((c->r[0] + 0x98u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e02a1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e029bu; recomp_jump(c, 0x6e02a1u); return;
}
__attribute__((noinline)) void fn_006e02a1(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e02a1 RET */
}
__attribute__((noinline)) void fn_006e02b0(X86 *RECOMP_CTX c) {
    {   /* 006e02b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e02b1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006e02b2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 006e02b6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 006e02b8 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x6e02bau; recomp_jump(c, 0x6e02fbu); return; }  /* 006e02ba JE 0x6e02fb */
    c->eip = 0x6e02bau; recomp_jump(c, 0x6e02bcu); return;
}
__attribute__((noinline)) void fn_006e02bc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x1000u))) & 0xffu);  /* 006e02bc MOV AL,byte ptr [ESI + 0x1000] */
    {   /* 006e02c2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6e02c4u; recomp_jump(c, 0x6e02fbu); return; }  /* 006e02c4 JNE 0x6e02fb */
    c->eip = 0x6e02c4u; recomp_jump(c, 0x6e02c6u); return;
}
__attribute__((noinline)) void fn_006e02c6(X86 *RECOMP_CTX c) {
    {   /* 006e02c6 CMP dword ptr [ESI + 0x1004],EDI */
        uint32_t ad_ = (c->r[6] + 0x1004u);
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
    if (!c->eflags_zf) { c->eip = 0x6e02ccu; recomp_jump(c, 0x6e02e9u); return; }  /* 006e02cc JNE 0x6e02e9 */
    c->eip = 0x6e02ccu; recomp_jump(c, 0x6e02ceu); return;
}
__attribute__((noinline)) void fn_006e02ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xff8u));  /* 006e02ce MOV EAX,dword ptr [ESI + 0xff8] */
    {   /* 006e02d4 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x1004u), (uint32_t)(0x2u));  /* 006e02d6 MOV dword ptr [ESI + 0x1004],0x2 */
    c->r[1] = rd32(c->r[0]);  /* 006e02e0 MOV ECX,dword ptr [EAX] */
    {   /* 006e02e2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e02e3 CALL dword ptr [ECX + 0x164] */
        uint32_t t_ = rd32((c->r[1] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e02e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e02e3u; recomp_jump(c, 0x6e02e9u); return;
}
__attribute__((noinline)) void fn_006e02e9(X86 *RECOMP_CTX c) {
    {   /* 006e02e9 CMP dword ptr [ESI + 0x1008],EDI */
        uint32_t ad_ = (c->r[6] + 0x1008u);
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
    if (!c->eflags_zf) { c->eip = 0x6e02efu; recomp_jump(c, 0x6e02fbu); return; }  /* 006e02ef JNE 0x6e02fb */
    c->eip = 0x6e02efu; recomp_jump(c, 0x6e02f1u); return;
}
__attribute__((noinline)) void fn_006e02f1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x1008u), (uint32_t)(0x2u));  /* 006e02f1 MOV dword ptr [ESI + 0x1008],0x2 */
    c->eip = 0x6e02f1u; recomp_jump(c, 0x6e02fbu); return;
}
__attribute__((noinline)) void fn_006e02fb(X86 *RECOMP_CTX c) {
    {   /* 006e02fb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006e02fc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006e02fd RET 0x4 */
}
__attribute__((noinline)) void fn_006e0300(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006e0300 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006e0304 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e0306u; recomp_jump(c, 0x6e0351u); return; }  /* 006e0306 JE 0x6e0351 */
    c->eip = 0x6e0306u; recomp_jump(c, 0x6e0308u); return;
}
__attribute__((noinline)) void fn_006e0308(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x1000u))) & 0xffu);  /* 006e0308 MOV DL,byte ptr [ECX + 0x1000] */
    {   /* 006e030e TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e0310u; recomp_jump(c, 0x6e031au); return; }  /* 006e0310 JE 0x6e031a */
    c->eip = 0x6e0310u; recomp_jump(c, 0x6e0312u); return;
}
__attribute__((noinline)) void fn_006e0312(X86 *RECOMP_CTX c) {
    {   /* 006e0312 CMP dword ptr [ECX + 0x100c],EAX */
        uint32_t ad_ = (c->r[1] + 0x100cu);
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
    if (c->eflags_zf) { c->eip = 0x6e0318u; recomp_jump(c, 0x6e0351u); return; }  /* 006e0318 JE 0x6e0351 */
    c->eip = 0x6e0318u; recomp_jump(c, 0x6e031au); return;
}
__attribute__((noinline)) void fn_006e031a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x8u))) & 0xffu);  /* 006e031a MOV DL,byte ptr [ESP + 0x8] */
    {   /* 006e031e TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[1] + 0x1000u), (uint8_t)(0x1u));  /* 006e0320 MOV byte ptr [ECX + 0x1000],0x1 */
    if (c->eflags_zf) { c->eip = 0x6e0327u; recomp_jump(c, 0x6e0335u); return; }  /* 006e0327 JE 0x6e0335 */
    c->eip = 0x6e0327u; recomp_jump(c, 0x6e0329u); return;
}
__attribute__((noinline)) void fn_006e0329(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x100cu));  /* 006e0329 MOV EDX,dword ptr [ECX + 0x100c] */
    wr32((c->r[1] + 0x1010u), (uint32_t)(c->r[2]));  /* 006e032f MOV dword ptr [ECX + 0x1010],EDX */
    c->eip = 0x6e032fu; recomp_jump(c, 0x6e0335u); return;
}
__attribute__((noinline)) void fn_006e0335(X86 *RECOMP_CTX c) {
L_006e0335: ;
    wr32((c->r[1] + 0x100cu), (uint32_t)(c->r[0]));  /* 006e0335 MOV dword ptr [ECX + 0x100c],EAX */
L_006e033b: ;
    c->r[1] = rd32((c->r[1] + 0xff8u));  /* 006e033b MOV ECX,dword ptr [ECX + 0xff8] */
L_006e0341: ;
    c->r[2] = rd32(c->r[1]);  /* 006e0341 MOV EDX,dword ptr [ECX] */
L_006e0343: ;
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 006e0343 MOV dword ptr [ESP + 0x8],EAX */
L_006e0347: ;
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 006e0347 MOV dword ptr [ESP + 0x4],ECX */
L_006e034b: ;
    {   /* 006e034b JMP dword ptr [EDX + 0x15c] */
        uint32_t t_ = rd32((c->r[2] + 0x15cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_006e0351(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006e0351 RET 0x8 */
}
__attribute__((noinline)) void fn_006e0360(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x1000u))) & 0xffu);  /* 006e0360 MOV AL,byte ptr [ECX + 0x1000] */
    {   /* 006e0366 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e0368u; recomp_jump(c, 0x6e0371u); return; }  /* 006e0368 JE 0x6e0371 */
    c->eip = 0x6e0368u; recomp_jump(c, 0x6e036au); return;
}
__attribute__((noinline)) void fn_006e036a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x100cu));  /* 006e036a MOV EAX,dword ptr [ECX + 0x100c] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e0370 RET */
}
__attribute__((noinline)) void fn_006e0371(X86 *RECOMP_CTX c) {
    {   /* 006e0371 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e0373 RET */
}
__attribute__((noinline)) void fn_006e0380(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x1010u));  /* 006e0380 MOV EDX,dword ptr [ECX + 0x1010] */
    c->r[0] = rd32(c->r[1]);  /* 006e0386 MOV EAX,dword ptr [ECX] */
    {   /* 006e0388 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e038a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e038b CALL dword ptr [EAX + 0xa8] */
        uint32_t t_ = rd32((c->r[0] + 0xa8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e0391u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e038bu; recomp_jump(c, 0x6e0391u); return;
}
__attribute__((noinline)) void fn_006e0391(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e0391 RET */
}
__attribute__((noinline)) void fn_006e03a0(X86 *RECOMP_CTX c) {
    {   /* 006e03a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e03a1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006e03a2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 006e03a6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 006e03a8 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x6e03aau; recomp_jump(c, 0x6e03ebu); return; }  /* 006e03aa JE 0x6e03eb */
    c->eip = 0x6e03aau; recomp_jump(c, 0x6e03acu); return;
}
__attribute__((noinline)) void fn_006e03ac(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x1000u))) & 0xffu);  /* 006e03ac MOV AL,byte ptr [ESI + 0x1000] */
    {   /* 006e03b2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e03b4u; recomp_jump(c, 0x6e03ebu); return; }  /* 006e03b4 JE 0x6e03eb */
    c->eip = 0x6e03b4u; recomp_jump(c, 0x6e03b6u); return;
}
__attribute__((noinline)) void fn_006e03b6(X86 *RECOMP_CTX c) {
    {   /* 006e03b6 CMP dword ptr [ESI + 0x100c],EDI */
        uint32_t ad_ = (c->r[6] + 0x100cu);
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
    if (!c->eflags_zf) { c->eip = 0x6e03bcu; recomp_jump(c, 0x6e03d9u); return; }  /* 006e03bc JNE 0x6e03d9 */
    c->eip = 0x6e03bcu; recomp_jump(c, 0x6e03beu); return;
}
__attribute__((noinline)) void fn_006e03be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xff8u));  /* 006e03be MOV EAX,dword ptr [ESI + 0xff8] */
    {   /* 006e03c4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x100cu), (uint32_t)(0x0u));  /* 006e03c6 MOV dword ptr [ESI + 0x100c],0x0 */
    c->r[1] = rd32(c->r[0]);  /* 006e03d0 MOV ECX,dword ptr [EAX] */
    {   /* 006e03d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e03d3 CALL dword ptr [ECX + 0x15c] */
        uint32_t t_ = rd32((c->r[1] + 0x15cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6e03d9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e03d3u; recomp_jump(c, 0x6e03d9u); return;
}
__attribute__((noinline)) void fn_006e03d9(X86 *RECOMP_CTX c) {
    {   /* 006e03d9 CMP dword ptr [ESI + 0x1010],EDI */
        uint32_t ad_ = (c->r[6] + 0x1010u);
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
    if (!c->eflags_zf) { c->eip = 0x6e03dfu; recomp_jump(c, 0x6e03ebu); return; }  /* 006e03df JNE 0x6e03eb */
    c->eip = 0x6e03dfu; recomp_jump(c, 0x6e03e1u); return;
}
__attribute__((noinline)) void fn_006e03e1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x1010u), (uint32_t)(0x0u));  /* 006e03e1 MOV dword ptr [ESI + 0x1010],0x0 */
    c->eip = 0x6e03e1u; recomp_jump(c, 0x6e03ebu); return;
}
__attribute__((noinline)) void fn_006e03eb(X86 *RECOMP_CTX c) {
    {   /* 006e03eb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006e03ec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006e03ed RET 0x4 */
}
__attribute__((noinline)) void fn_006e03f0(X86 *RECOMP_CTX c) {
    {   /* 006e03f0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006e03f1 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[7] * 2u + 0xae7150u))) & 0xffffu);  /* 006e03f5 MOV AX,word ptr [EDI*0x2 + 0xae7150] */
    {   /* 006e03fd CMP AX,0x5 */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6e0401u; recomp_jump(c, 0x6e0446u); return; }  /* 006e0401 JAE 0x6e0446 */
    c->eip = 0x6e0401u; recomp_jump(c, 0x6e0403u); return;
}
__attribute__((noinline)) void fn_006e0403(X86 *RECOMP_CTX c) {
    {   /* 006e0403 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0404 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 006e0405 MOV ESI,dword ptr [ESP + 0x10] */
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 006e0409 MOVZX EAX,AX */
    c->r[2] = (c->r[6] + c->r[6] * 4u + 0x1a4u);  /* 006e040c LEA EDX,dword ptr [ESI + ESI*0x4 + 0x1a4] */
    {   /* 006e0413 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    c->r[3] = rd32((c->r[1] + c->r[2] * 8u));  /* 006e0415 MOV EBX,dword ptr [ECX + EDX*0x8] */
    c->r[0] = (c->r[1] + c->r[2] * 8u);  /* 006e0418 LEA EAX,dword ptr [ECX + EDX*0x8] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 006e041b MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 006e041f CMP EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e0421u; recomp_jump(c, 0x6e0444u); return; }  /* 006e0421 JE 0x6e0444 */
    c->eip = 0x6e0421u; recomp_jump(c, 0x6e0423u); return;
}
__attribute__((noinline)) void fn_006e0423(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 006e0423 MOV BL,byte ptr [ESP + 0x1c] */
    {   /* 006e0427 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e0429u; recomp_jump(c, 0x6e0430u); return; }  /* 006e0429 JE 0x6e0430 */
    c->eip = 0x6e0429u; recomp_jump(c, 0x6e042bu); return;
}
__attribute__((noinline)) void fn_006e042b(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[0]);  /* 006e042b MOV EBX,dword ptr [EAX] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 006e042d MOV dword ptr [EAX + 0x4],EBX */
    c->eip = 0x6e042du; recomp_jump(c, 0x6e0430u); return;
}
__attribute__((noinline)) void fn_006e0430(X86 *RECOMP_CTX c) {
    {   /* 006e0430 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0431 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 006e0432 MOV dword ptr [EAX],EDX */
    c->r[0] = rd32((c->r[1] + 0xff8u));  /* 006e0434 MOV EAX,dword ptr [ECX + 0xff8] */
    c->r[1] = rd32(c->r[0]);  /* 006e043a MOV ECX,dword ptr [EAX] */
    {   /* 006e043c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e043d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e043e CALL dword ptr [ECX + 0x114] */
        uint32_t t_ = rd32((c->r[1] + 0x114u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e0444u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e043eu; recomp_jump(c, 0x6e0444u); return;
}
__attribute__((noinline)) void fn_006e0444(X86 *RECOMP_CTX c) {
    {   /* 006e0444 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006e0445 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x6e0445u; recomp_jump(c, 0x6e0446u); return;
}
__attribute__((noinline)) void fn_006e0446(X86 *RECOMP_CTX c) {
    {   /* 006e0446 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 006e0447 RET 0x10 */
}
__attribute__((noinline)) void fn_006e0450(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006e0450 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[0] * 2u + 0xae7150u))) & 0xffffu);  /* 006e0454 MOV AX,word ptr [EAX*0x2 + 0xae7150] */
    {   /* 006e045c CMP AX,0x5 */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6e0460u; recomp_jump(c, 0x6e0478u); return; }  /* 006e0460 JAE 0x6e0478 */
    c->eip = 0x6e0460u; recomp_jump(c, 0x6e0462u); return;
}
__attribute__((noinline)) void fn_006e0462(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 006e0462 MOV EDX,dword ptr [ESP + 0x4] */
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 006e0466 MOVZX EAX,AX */
    c->r[2] = (c->r[2] + c->r[2] * 4u + 0x1a4u);  /* 006e0469 LEA EDX,dword ptr [EDX + EDX*0x4 + 0x1a4] */
    {   /* 006e0470 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    c->r[0] = rd32((c->r[1] + c->r[2] * 8u));  /* 006e0472 MOV EAX,dword ptr [ECX + EDX*0x8] */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006e0475 RET 0x8 */
}
__attribute__((noinline)) void fn_006e0478(X86 *RECOMP_CTX c) {
    {   /* 006e0478 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006e047a RET 0x8 */
}
__attribute__((noinline)) void fn_006e0480(X86 *RECOMP_CTX c) {
    {   /* 006e0480 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 006e0481 MOV ESI,dword ptr [ESP + 0xc] */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[6] * 2u + 0xae7150u))) & 0xffffu);  /* 006e0485 MOV DX,word ptr [ESI*0x2 + 0xae7150] */
    {   /* 006e048d CMP DX,0x5 */
        uint32_t a_ = (uint16_t)c->r[2], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6e0491u; recomp_jump(c, 0x6e04b7u); return; }  /* 006e0491 JAE 0x6e04b7 */
    c->eip = 0x6e0491u; recomp_jump(c, 0x6e0493u); return;
}
__attribute__((noinline)) void fn_006e0493(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006e0493 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 006e0497 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (uint32_t)((uint16_t)c->r[2]);  /* 006e0498 MOVZX EDX,DX */
    {   /* 006e049b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[1]);  /* 006e049c MOV EDI,dword ptr [ECX] */
    c->r[3] = (c->r[0] + c->r[0] * 4u);  /* 006e049e LEA EBX,dword ptr [EAX + EAX*0x4] */
    {   /* 006e04a1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e04a3 ADD EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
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
    c->r[2] = rd32((c->r[1] + c->r[3] * 8u + 0xd24u));  /* 006e04a5 MOV EDX,dword ptr [ECX + EBX*0x8 + 0xd24] */
    {   /* 006e04ac PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e04ad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e04ae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e04af CALL dword ptr [EDI + 0xd0] */
        uint32_t t_ = rd32((c->r[7] + 0xd0u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e04b5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e04afu; recomp_jump(c, 0x6e04b5u); return;
}
__attribute__((noinline)) void fn_006e04b5(X86 *RECOMP_CTX c) {
    {   /* 006e04b5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006e04b6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x6e04b6u; recomp_jump(c, 0x6e04b7u); return;
}
__attribute__((noinline)) void fn_006e04b7(X86 *RECOMP_CTX c) {
    {   /* 006e04b7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006e04b8 RET 0x8 */
}
__attribute__((noinline)) void fn_006e04c0(X86 *RECOMP_CTX c) {
    {   /* 006e04c0 ADD ECX,0xf8 */
        uint32_t a_ = c->r[1], b_ = 0xf8u;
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
    c->eip = 0x6e04c6u; recomp_jump(c, 0x6e5980u); return;  /* 006e04c6 JMP 0x6e5980 */
}
__attribute__((noinline)) void fn_006e04d0(X86 *RECOMP_CTX c) {
    {   /* 006e04d0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = 0x1u;  /* 006e04d2 MOV EDX,0x1 */
    wr8((c->r[1] + 0x1000u), (uint8_t)((uint8_t)c->r[0]));  /* 006e04d7 MOV byte ptr [ECX + 0x1000],AL */
    wr32((c->r[1] + 0x1004u), (uint32_t)(c->r[0]));  /* 006e04dd MOV dword ptr [ECX + 0x1004],EAX */
    wr32((c->r[1] + 0x1008u), (uint32_t)(c->r[2]));  /* 006e04e3 MOV dword ptr [ECX + 0x1008],EDX */
    wr32((c->r[1] + 0x100cu), (uint32_t)(c->r[0]));  /* 006e04e9 MOV dword ptr [ECX + 0x100c],EAX */
    wr32((c->r[1] + 0x1010u), (uint32_t)(c->r[2]));  /* 006e04ef MOV dword ptr [ECX + 0x1010],EDX */
    c->eip = 0x6e04f5u; recomp_jump(c, 0x6e4f50u); return;  /* 006e04f5 JMP 0x6e4f50 */
}
__attribute__((noinline)) void fn_006e0500(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x1004u));  /* 006e0500 MOV EAX,dword ptr [ECX + 0x1004] */
    c->r[2] = rd32((c->r[1] + 0x100cu));  /* 006e0506 MOV EDX,dword ptr [ECX + 0x100c] */
    wr32((c->r[1] + 0x1008u), (uint32_t)(c->r[0]));  /* 006e050c MOV dword ptr [ECX + 0x1008],EAX */
    wr32((c->r[1] + 0x1010u), (uint32_t)(c->r[2]));  /* 006e0512 MOV dword ptr [ECX + 0x1010],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e0518 RET */
}
__attribute__((noinline)) void fn_006e0520(X86 *RECOMP_CTX c) {
    {   /* 006e0520 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006e0521 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 006e0523 MOV EAX,dword ptr [ESI] */
    {   /* 006e0525 CALL dword ptr [EAX + 0xa0] */
        uint32_t t_ = rd32((c->r[0] + 0xa0u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e052bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e0525u; recomp_jump(c, 0x6e052bu); return;
}
__attribute__((noinline)) void fn_006e052b(X86 *RECOMP_CTX c) {
L_006e052b: ;
    c->r[2] = rd32(c->r[6]);  /* 006e052b MOV EDX,dword ptr [ESI] */
L_006e052d: ;
    c->r[1] = c->r[6];  /* 006e052d MOV ECX,ESI */
L_006e052f: ;
    {   /* 006e052f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
L_006e0530: ;
    {   /* 006e0530 JMP dword ptr [EDX + 0xb0] */
        uint32_t t_ = rd32((c->r[2] + 0xb0u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_006e0540(X86 *RECOMP_CTX c) {
    {   /* 006e0540 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006e0541 MOV ESI,ECX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x8u))) & 0xffu);  /* 006e0543 MOV CL,byte ptr [ESP + 0x8] */
    {   /* 006e0547 CMP CL,byte ptr [ESI + 0x1014] */
        uint32_t a_ = (uint8_t)c->r[1], b_ = rd8((c->r[6] + 0x1014u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e054du; recomp_jump(c, 0x6e0589u); return; }  /* 006e054d JE 0x6e0589 */
    c->eip = 0x6e054du; recomp_jump(c, 0x6e054fu); return;
}
__attribute__((noinline)) void fn_006e054f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xffcu));  /* 006e054f MOV EAX,dword ptr [ESI + 0xffc] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x5c9u))) & 0xffu);  /* 006e0555 MOV DL,byte ptr [EAX + 0x5c9] */
    {   /* 006e055b TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e055du; recomp_jump(c, 0x6e0589u); return; }  /* 006e055d JE 0x6e0589 */
    c->eip = 0x6e055du; recomp_jump(c, 0x6e055fu); return;
}
__attribute__((noinline)) void fn_006e055f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xff8u));  /* 006e055f MOV EAX,dword ptr [ESI + 0xff8] */
    wr8((c->r[6] + 0x1014u), (uint8_t)((uint8_t)c->r[1]));  /* 006e0565 MOV byte ptr [ESI + 0x1014],CL */
    c->r[2] = rd32(c->r[0]);  /* 006e056b MOV EDX,dword ptr [EAX] */
    c->r[1] = (uint32_t)((uint8_t)c->r[1]);  /* 006e056d MOVZX ECX,CL */
    {   /* 006e0570 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0571 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0572 CALL dword ptr [EDX + 0x134] */
        uint32_t t_ = rd32((c->r[2] + 0x134u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e0578u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e0572u; recomp_jump(c, 0x6e0578u); return;
}
__attribute__((noinline)) void fn_006e0578(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xfe0u));  /* 006e0578 MOV EAX,dword ptr [ESI + 0xfe0] */
    c->r[2] = rd32(c->r[6]);  /* 006e057e MOV EDX,dword ptr [ESI] */
    {   /* 006e0580 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e0581 MOV ECX,ESI */
    {   /* 006e0583 CALL dword ptr [EDX + 0x94] */
        uint32_t t_ = rd32((c->r[2] + 0x94u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e0589u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e0583u; recomp_jump(c, 0x6e0589u); return;
}
__attribute__((noinline)) void fn_006e0589(X86 *RECOMP_CTX c) {
    {   /* 006e0589 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006e058a RET 0x4 */
}
__attribute__((noinline)) void fn_006e0590(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x1014u))) & 0xffu);  /* 006e0590 MOV AL,byte ptr [ECX + 0x1014] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e0596 RET */
}
__attribute__((noinline)) void fn_006e05a0(X86 *RECOMP_CTX c) {
    {   /* 006e05a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006e05a1 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 006e05a3 MOV EAX,dword ptr [ESI] */
    {   /* 006e05a5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e05a6 CALL dword ptr [EAX + 0x54] */
        uint32_t t_ = rd32((c->r[0] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e05a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e05a6u; recomp_jump(c, 0x6e05a9u); return;
}
__attribute__((noinline)) void fn_006e05a9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006e05a9 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006e05ab MOV ECX,ESI */
    {   /* 006e05ad CALL dword ptr [EDX + 0x6c] */
        uint32_t t_ = rd32((c->r[2] + 0x6cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6e05b0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e05adu; recomp_jump(c, 0x6e05b0u); return;
}
__attribute__((noinline)) void fn_006e05b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006e05b0 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006e05b2 MOV ECX,ESI */
    {   /* 006e05b4 CALL dword ptr [EAX + 0xb8] */
        uint32_t t_ = rd32((c->r[0] + 0xb8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e05bau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e05b4u; recomp_jump(c, 0x6e05bau); return;
}
__attribute__((noinline)) void fn_006e05ba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006e05ba MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006e05bc MOV ECX,ESI */
    {   /* 006e05be CALL dword ptr [EDX + 0xdc] */
        uint32_t t_ = rd32((c->r[2] + 0xdcu));
        c->r[4] -= 4; wr32(c->r[4], 0x6e05c4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e05beu; recomp_jump(c, 0x6e05c4u); return;
}
__attribute__((noinline)) void fn_006e05c4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0xf8u);  /* 006e05c4 LEA ECX,dword ptr [ESI + 0xf8] */
    {   /* 006e05ca CALL 0x6e5a40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6e05cfu);
        recomp_call(c, 0x6e5a40u);
    }
    c->eip = 0x6e05cau; recomp_jump(c, 0x6e05cfu); return;
}
__attribute__((noinline)) void fn_006e05cf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006e05cf MOV EAX,dword ptr [ESI] */
    {   /* 006e05d1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e05d3 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e05d5 PUSH 0x16 */
        uint32_t v_ = 0x16u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e05d7 MOV ECX,ESI */
    {   /* 006e05d9 CALL dword ptr [EAX + 0x64] */
        uint32_t t_ = rd32((c->r[0] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e05dcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e05d9u; recomp_jump(c, 0x6e05dcu); return;
}
__attribute__((noinline)) void fn_006e05dc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006e05dc MOV EDX,dword ptr [ESI] */
    {   /* 006e05de PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e05e0 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e05e2 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e05e4 MOV ECX,ESI */
    {   /* 006e05e6 CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e05e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e05e6u; recomp_jump(c, 0x6e05e9u); return;
}
__attribute__((noinline)) void fn_006e05e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006e05e9 MOV EAX,dword ptr [ESI] */
    {   /* 006e05eb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e05ed PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e05ef PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e05f1 MOV ECX,ESI */
    {   /* 006e05f3 CALL dword ptr [EAX + 0x64] */
        uint32_t t_ = rd32((c->r[0] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e05f6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e05f3u; recomp_jump(c, 0x6e05f6u); return;
}
__attribute__((noinline)) void fn_006e05f6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006e05f6 MOV EDX,dword ptr [ESI] */
    {   /* 006e05f8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e05fa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e05fc PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e05fe MOV ECX,ESI */
    {   /* 006e0600 CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e0603u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e0600u; recomp_jump(c, 0x6e0603u); return;
}
__attribute__((noinline)) void fn_006e0603(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 006e0603 MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = rd32(c->r[6]);  /* 006e0606 MOV EAX,dword ptr [ESI] */
    {   /* 006e0608 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e060a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e060b PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e060d MOV ECX,ESI */
    {   /* 006e060f CALL dword ptr [EAX + 0x64] */
        uint32_t t_ = rd32((c->r[0] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e0612u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e060fu; recomp_jump(c, 0x6e0612u); return;
}
__attribute__((noinline)) void fn_006e0612(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 006e0612 MOV EAX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[6]);  /* 006e0615 MOV EDX,dword ptr [ESI] */
    {   /* 006e0617 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0619 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e061a PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e061c MOV ECX,ESI */
    {   /* 006e061e CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e0621u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e061eu; recomp_jump(c, 0x6e0621u); return;
}
__attribute__((noinline)) void fn_006e0621(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006e0621 MOV EDX,dword ptr [ESI] */
    {   /* 006e0623 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0625 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0627 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e0629 MOV ECX,ESI */
    {   /* 006e062b CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e062eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e062bu; recomp_jump(c, 0x6e062eu); return;
}
__attribute__((noinline)) void fn_006e062e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006e062e MOV EAX,dword ptr [ESI] */
    {   /* 006e0630 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0632 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0634 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e0636 MOV ECX,ESI */
    {   /* 006e0638 CALL dword ptr [EAX + 0x64] */
        uint32_t t_ = rd32((c->r[0] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e063bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e0638u; recomp_jump(c, 0x6e063bu); return;
}
__attribute__((noinline)) void fn_006e063b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006e063b MOV EDX,dword ptr [ESI] */
    {   /* 006e063d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e063f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0641 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e0643 MOV ECX,ESI */
    {   /* 006e0645 CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e0648u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e0645u; recomp_jump(c, 0x6e0648u); return;
}
__attribute__((noinline)) void fn_006e0648(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006e0648 MOV EAX,dword ptr [ESI] */
    {   /* 006e064a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e064c PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e064e PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e0650 MOV ECX,ESI */
    {   /* 006e0652 CALL dword ptr [EAX + 0x64] */
        uint32_t t_ = rd32((c->r[0] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e0655u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e0652u; recomp_jump(c, 0x6e0655u); return;
}
__attribute__((noinline)) void fn_006e0655(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006e0655 MOV EDX,dword ptr [ESI] */
    {   /* 006e0657 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0659 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e065b PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e065d MOV ECX,ESI */
    {   /* 006e065f CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e0662u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e065fu; recomp_jump(c, 0x6e0662u); return;
}
__attribute__((noinline)) void fn_006e0662(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006e0662 MOV EAX,dword ptr [ESI] */
    {   /* 006e0664 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0666 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0668 PUSH 0x1a */
        uint32_t v_ = 0x1au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e066a MOV ECX,ESI */
    {   /* 006e066c CALL dword ptr [EAX + 0x64] */
        uint32_t t_ = rd32((c->r[0] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e066fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e066cu; recomp_jump(c, 0x6e066fu); return;
}
__attribute__((noinline)) void fn_006e066f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006e066f MOV EDX,dword ptr [ESI] */
    {   /* 006e0671 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0673 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0675 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e0677 MOV ECX,ESI */
    {   /* 006e0679 CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e067cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e0679u; recomp_jump(c, 0x6e067cu); return;
}
__attribute__((noinline)) void fn_006e067c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006e067c MOV EAX,dword ptr [ESI] */
    {   /* 006e067e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0680 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0682 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e0684 MOV ECX,ESI */
    {   /* 006e0686 CALL dword ptr [EAX + 0x64] */
        uint32_t t_ = rd32((c->r[0] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e0689u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e0686u; recomp_jump(c, 0x6e0689u); return;
}
__attribute__((noinline)) void fn_006e0689(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x8u))) & 0xffu);  /* 006e0689 MOV AL,byte ptr [ESI + 0x8] */
    c->r[2] = rd32(c->r[6]);  /* 006e068c MOV EDX,dword ptr [ESI] */
    {   /* 006e068e AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006e0690 NEG AL */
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
    {   /* 006e0692 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e0694 MOV ECX,ESI */
    {   /* 006e0696 SBB EAX,EAX */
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
    {   /* 006e0698 AND EAX,0x3 */
        uint32_t r_ = (c->r[0] & 0x3u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006e069b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e069c PUSH 0x23 */
        uint32_t v_ = 0x23u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e069e CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e06a1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e069eu; recomp_jump(c, 0x6e06a1u); return;
}
__attribute__((noinline)) void fn_006e06a1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006e06a1 MOV EDX,dword ptr [ESI] */
    {   /* 006e06a3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e06a5 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e06a7 PUSH 0x8c */
        uint32_t v_ = 0x8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e06ac MOV ECX,ESI */
    {   /* 006e06ae CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e06b1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e06aeu; recomp_jump(c, 0x6e06b1u); return;
}
__attribute__((noinline)) void fn_006e06b1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006e06b1 MOV EAX,dword ptr [ESI] */
    {   /* 006e06b3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e06b5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e06b7 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e06b9 MOV ECX,ESI */
    {   /* 006e06bb CALL dword ptr [EAX + 0x64] */
        uint32_t t_ = rd32((c->r[0] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e06beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e06bbu; recomp_jump(c, 0x6e06beu); return;
}
__attribute__((noinline)) void fn_006e06be(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006e06be MOV EDX,dword ptr [ESI] */
    {   /* 006e06c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e06c2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e06c4 PUSH 0x22 */
        uint32_t v_ = 0x22u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e06c6 MOV ECX,ESI */
    {   /* 006e06c8 CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e06cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e06c8u; recomp_jump(c, 0x6e06cbu); return;
}
__attribute__((noinline)) void fn_006e06cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006e06cb MOV EAX,dword ptr [ESI] */
    {   /* 006e06cd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e06cf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e06d1 PUSH 0x8f */
        uint32_t v_ = 0x8fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e06d6 MOV ECX,ESI */
    {   /* 006e06d8 CALL dword ptr [EAX + 0x64] */
        uint32_t t_ = rd32((c->r[0] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e06dbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e06d8u; recomp_jump(c, 0x6e06dbu); return;
}
__attribute__((noinline)) void fn_006e06db(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006e06db MOV EDX,dword ptr [ESI] */
    {   /* 006e06dd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e06df PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e06e1 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e06e3 MOV ECX,ESI */
    {   /* 006e06e5 CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e06e8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e06e5u; recomp_jump(c, 0x6e06e8u); return;
}
__attribute__((noinline)) void fn_006e06e8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006e06e8 MOV EAX,dword ptr [ESI] */
    {   /* 006e06ea PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e06ec PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e06ee PUSH 0x8d */
        uint32_t v_ = 0x8du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006e06f3 MOV ECX,ESI */
    {   /* 006e06f5 CALL dword ptr [EAX + 0x64] */
        uint32_t t_ = rd32((c->r[0] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e06f8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e06f5u; recomp_jump(c, 0x6e06f8u); return;
}
__attribute__((noinline)) void fn_006e06f8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb483f0u);  /* 006e06f8 MOV EDX,dword ptr [0xb483f0] */
    c->r[0] = (c->r[6] + 0x8cu);  /* 006e06fe LEA EAX,dword ptr [ESI + 0x8c] */
    c->r[1] = c->r[0];  /* 006e0704 MOV ECX,EAX */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006e0706 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xb483f4u);  /* 006e0708 MOV EDX,dword ptr [0xb483f4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006e070e MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(0xb483f8u);  /* 006e0711 MOV EDX,dword ptr [0xb483f8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006e0717 MOV dword ptr [ECX + 0x8],EDX */
    { const uint32_t left_ = rd32(c->r[0]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa021d8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006e0722 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x6e0727u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x6e0722u; recomp_jump(c, 0x6e0727u); return;
}
__attribute__((noinline)) void fn_006e0727(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)((uint8_t)c->r[0]);  /* 006e0727 MOVZX EDI,AL */
    {   /* 006e072a OR EDI,0xffffff00 */
        uint32_t r_ = (c->r[7] | 0xffffff00u) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32((c->r[6] + 0x90u)));  /* 006e0730 FLD float ptr [ESI + 0x90] */
    c->r[7] = shl32_f(c, c->r[7], 0x8u);  /* 006e0736 SHL EDI,0x8 */
    {   /* 006e0739 FMUL float ptr [0xa021d8] */
        double v_ = (double)rdf32(0xa021d8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006e073f CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x6e0744u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x6e073fu; recomp_jump(c, 0x6e0744u); return;
}
__attribute__((noinline)) void fn_006e0744(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[6] + 0x94u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa021d8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 006e0750 MOVZX EAX,AL */
    {   /* 006e0753 OR EDI,EAX */
        uint32_t r_ = (c->r[7] | c->r[0]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = shl32_f(c, c->r[7], 0x8u);  /* 006e0755 SHL EDI,0x8 */
    {   /* 006e0758 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x6e075du);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x6e0758u; recomp_jump(c, 0x6e075du); return;
}
__attribute__((noinline)) void fn_006e075d(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint8_t)c->r[0]);  /* 006e075d MOVZX ECX,AL */
    {   /* 006e0760 OR EDI,ECX */
        uint32_t r_ = (c->r[7] | c->r[1]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x98u), (uint32_t)(c->r[7]));  /* 006e0762 MOV dword ptr [ESI + 0x98],EDI */
    {   /* 006e0768 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006e0769 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e076a RET */
}
__attribute__((noinline)) void fn_006e0770(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 006e0770 MOV EAX,ECX */
    c->r[1] = rd32((c->r[0] + 0x103cu));  /* 006e0772 MOV ECX,dword ptr [EAX + 0x103c] */
    {   /* 006e0778 TEST CH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[1] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e077bu; recomp_jump(c, 0x6e078du); return; }  /* 006e077b JE 0x6e078d */
    c->eip = 0x6e077bu; recomp_jump(c, 0x6e077du); return;
}
__attribute__((noinline)) void fn_006e077d(X86 *RECOMP_CTX c) {
    {   /* 006e077d TEST ECX,0x100000 */
        uint32_t r_ = (c->r[1] & 0x100000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e0783u; recomp_jump(c, 0x6e078du); return; }  /* 006e0783 JE 0x6e078d */
    c->eip = 0x6e0783u; recomp_jump(c, 0x6e0785u); return;
}
__attribute__((noinline)) void fn_006e0785(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 006e0785 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 006e0788 OR ECX,0x1 */
        uint32_t r_ = (c->r[1] | 0x1u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6e078bu; recomp_jump(c, 0x6e0793u); return;  /* 006e078b JMP 0x6e0793 */
}
__attribute__((noinline)) void fn_006e078d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 006e078d MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 006e0790 AND ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] & 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6e0790u; recomp_jump(c, 0x6e0793u); return;
}
__attribute__((noinline)) void fn_006e0793(X86 *RECOMP_CTX c) {
    {   /* 006e0793 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0794 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x1044u));  /* 006e0795 MOV ESI,dword ptr [EAX + 0x1044] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006e079b MOV dword ptr [EAX + 0x8],ECX */
    {   /* 006e079e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0x1048u));  /* 006e079f MOV EDI,dword ptr [EAX + 0x1048] */
    wr32((c->r[0] + 0x70u), (uint32_t)(0x0u));  /* 006e07a5 MOV dword ptr [EAX + 0x70],0x0 */
    wr32((c->r[0] + 0x6cu), (uint32_t)(0x0u));  /* 006e07ac MOV dword ptr [EAX + 0x6c],0x0 */
    {   /* 006e07b3 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[0] + 0x20u);  /* 006e07b5 LEA EDX,dword ptr [EAX + 0x20] */
    c->eip = 0x6e07b5u; recomp_jump(c, 0x6e07b8u); return;
}
__attribute__((noinline)) void fn_006e07b8(X86 *RECOMP_CTX c) {
    {   /* 006e07b8 TEST dword ptr [EDX],ESI */
        uint32_t r_ = (rd32(c->r[2]) & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e07bau; recomp_jump(c, 0x6e07c6u); return; }  /* 006e07ba JE 0x6e07c6 */
    c->eip = 0x6e07bau; recomp_jump(c, 0x6e07bcu); return;
}
__attribute__((noinline)) void fn_006e07bc(X86 *RECOMP_CTX c) {
    c->r[5] = 0x1u;  /* 006e07bc MOV EBP,0x1 */
    c->r[5] = shl32_f(c, c->r[5], (uint32_t)(uint8_t)c->r[1]);  /* 006e07c1 SHL EBP,CL */
    {   /* 006e07c3 OR dword ptr [EAX + 0x6c],EBP */
        uint32_t ad_ = (c->r[0] + 0x6cu);
        uint32_t r_ = (rd32(ad_) | c->r[5]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6e07c3u; recomp_jump(c, 0x6e07c6u); return;
}
__attribute__((noinline)) void fn_006e07c6(X86 *RECOMP_CTX c) {
    {   /* 006e07c6 TEST dword ptr [EDX],EDI */
        uint32_t r_ = (rd32(c->r[2]) & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e07c8u; recomp_jump(c, 0x6e07d4u); return; }  /* 006e07c8 JE 0x6e07d4 */
    c->eip = 0x6e07c8u; recomp_jump(c, 0x6e07cau); return;
}
__attribute__((noinline)) void fn_006e07ca(X86 *RECOMP_CTX c) {
    c->r[5] = 0x1u;  /* 006e07ca MOV EBP,0x1 */
    c->r[5] = shl32_f(c, c->r[5], (uint32_t)(uint8_t)c->r[1]);  /* 006e07cf SHL EBP,CL */
    {   /* 006e07d1 OR dword ptr [EAX + 0x70],EBP */
        uint32_t ad_ = (c->r[0] + 0x70u);
        uint32_t r_ = (rd32(ad_) | c->r[5]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6e07d1u; recomp_jump(c, 0x6e07d4u); return;
}
__attribute__((noinline)) void fn_006e07d4(X86 *RECOMP_CTX c) {
    {   /* 006e07d4 INC ECX */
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
    {   /* 006e07d5 ADD EDX,0x4 */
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
    {   /* 006e07d8 CMP ECX,0xb */
        uint32_t a_ = c->r[1], b_ = 0xbu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6e07dbu; recomp_jump(c, 0x6e07b8u); return; }  /* 006e07db JB 0x6e07b8 */
    c->eip = 0x6e07dbu; recomp_jump(c, 0x6e07ddu); return;
}
__attribute__((noinline)) void fn_006e07dd(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x1064u))) & 0xffu);  /* 006e07dd MOV CL,byte ptr [EAX + 0x1064] */
    {   /* 006e07e3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006e07e4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006e07e5 TEST CL,0x10 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 006e07e8 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 006e07eb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x6e07ecu; recomp_jump(c, 0x6e07f3u); return; }  /* 006e07ec JE 0x6e07f3 */
    c->eip = 0x6e07ecu; recomp_jump(c, 0x6e07eeu); return;
}
__attribute__((noinline)) void fn_006e07ee(X86 *RECOMP_CTX c) {
    {   /* 006e07ee OR ECX,0x4 */
        uint32_t r_ = (c->r[1] | 0x4u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6e07f1u; recomp_jump(c, 0x6e07f6u); return;  /* 006e07f1 JMP 0x6e07f6 */
}
__attribute__((noinline)) void fn_006e07f3(X86 *RECOMP_CTX c) {
    {   /* 006e07f3 AND ECX,0xfffffffb */
        uint32_t r_ = (c->r[1] & 0xfffffffbu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6e07f3u; recomp_jump(c, 0x6e07f6u); return;
}
__attribute__((noinline)) void fn_006e07f6(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006e07f6 MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = rd32((c->r[0] + 0xffcu));  /* 006e07f9 MOV ECX,dword ptr [EAX + 0xffc] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x5c8u))) & 0xffu);  /* 006e07ff MOV DL,byte ptr [ECX + 0x5c8] */
    {   /* 006e0805 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e0807u; recomp_jump(c, 0x6e081fu); return; }  /* 006e0807 JE 0x6e081f */
    c->eip = 0x6e0807u; recomp_jump(c, 0x6e0809u); return;
}
__attribute__((noinline)) void fn_006e0809(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x5c9u))) & 0xffu);  /* 006e0809 MOV DL,byte ptr [ECX + 0x5c9] */
    {   /* 006e080f TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6e0811u; recomp_jump(c, 0x6e081fu); return; }  /* 006e0811 JNE 0x6e081f */
    c->eip = 0x6e0811u; recomp_jump(c, 0x6e0813u); return;
}
__attribute__((noinline)) void fn_006e0813(X86 *RECOMP_CTX c) {
    c->r[1] = 0x1u;  /* 006e0813 MOV ECX,0x1 */
    wr8((c->r[0] + 0x1014u), (uint8_t)((uint8_t)c->r[1]));  /* 006e0818 MOV byte ptr [EAX + 0x1014],CL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e081e RET */
}
__attribute__((noinline)) void fn_006e081f(X86 *RECOMP_CTX c) {
    {   /* 006e081f XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[0] + 0x1014u), (uint8_t)((uint8_t)c->r[1]));  /* 006e0821 MOV byte ptr [EAX + 0x1014],CL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e0827 RET */
}
__attribute__((noinline)) void fn_006e0830(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x74u));  /* 006e0830 MOV EDX,dword ptr [ECX + 0x74] */
    c->r[0] = rd32(c->r[1]);  /* 006e0833 MOV EAX,dword ptr [ECX] */
    {   /* 006e0835 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0836 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6e0839u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6e0836u; recomp_jump(c, 0x6e0839u); return;
}
__attribute__((noinline)) void fn_006e0839(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006e0839 RET */
}
__attribute__((noinline)) void fn_006e0840(X86 *RECOMP_CTX c) {
    {   /* 006e0840 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006e0841 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa386d0u));  /* 006e0843 MOV dword ptr [ESI],0xa386d0 */
    {   /* 006e0849 CALL 0x6e5780 */
        c->r[4] -= 4; wr32(c->r[4], 0x6e084eu);
        recomp_call(c, 0x6e5780u);
    }
    c->eip = 0x6e0849u; recomp_jump(c, 0x6e084eu); return;
}
__attribute__((noinline)) void fn_006e084e(X86 *RECOMP_CTX c) {
    {   /* 006e084e TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6e0853u; recomp_jump(c, 0x6e085eu); return; }  /* 006e0853 JE 0x6e085e */
    c->eip = 0x6e0853u; recomp_jump(c, 0x6e0855u); return;
}
__attribute__((noinline)) void fn_006e0855(X86 *RECOMP_CTX c) {
    {   /* 006e0855 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006e0856 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6e085bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6e0856u; recomp_jump(c, 0x6e085bu); return;
}
__attribute__((noinline)) void fn_006e085b(X86 *RECOMP_CTX c) {
    {   /* 006e085b ADD ESP,0x4 */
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
    c->eip = 0x6e085bu; recomp_jump(c, 0x6e085eu); return;
}
__attribute__((noinline)) void fn_006e085e(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006e085e MOV EAX,ESI */
    {   /* 006e0860 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006e0861 RET 0x4 */
}
bool unit_006e0000(X86* c, uint32_t va) {
    switch (va) {
    case 0x6e0000: fn_006e0000(c); return true;
    case 0x6e0012: fn_006e0012(c); return true;
    case 0x6e0032: fn_006e0032(c); return true;
    case 0x6e0034: fn_006e0034(c); return true;
    case 0x6e0040: fn_006e0040(c); return true;
    case 0x6e0080: fn_006e0080(c); return true;
    case 0x6e0092: fn_006e0092(c); return true;
    case 0x6e00aa: fn_006e00aa(c); return true;
    case 0x6e00b0: fn_006e00b0(c); return true;
    case 0x6e00c0: fn_006e00c0(c); return true;
    case 0x6e00cc: fn_006e00cc(c); return true;
    case 0x6e00d6: fn_006e00d6(c); return true;
    case 0x6e00da: fn_006e00da(c); return true;
    case 0x6e00f2: fn_006e00f2(c); return true;
    case 0x6e00fb: fn_006e00fb(c); return true;
    case 0x6e00fd: fn_006e00fd(c); return true;
    case 0x6e0110: fn_006e0110(c); return true;
    case 0x6e0120: fn_006e0120(c); return true;
    case 0x6e0130: fn_006e0130(c); return true;
    case 0x6e0140: fn_006e0140(c); return true;
    case 0x6e0150: fn_006e0150(c); return true;
    case 0x6e0158: fn_006e0158(c); return true;
    case 0x6e0164: fn_006e0164(c); return true;
    case 0x6e0170: fn_006e0170(c); return true;
    case 0x6e018c: fn_006e018c(c); return true;
    case 0x6e0190: fn_006e0190(c); return true;
    case 0x6e01a0: fn_006e01a0(c); return true;
    case 0x6e01b1: fn_006e01b1(c); return true;
    case 0x6e01c0: fn_006e01c0(c); return true;
    case 0x6e01d2: fn_006e01d2(c); return true;
    case 0x6e01ed: fn_006e01ed(c); return true;
    case 0x6e01f5: fn_006e01f5(c); return true;
    case 0x6e01ff: fn_006e01ff(c); return true;
    case 0x6e0210: fn_006e0210(c); return true;
    case 0x6e0218: fn_006e0218(c); return true;
    case 0x6e0222: fn_006e0222(c); return true;
    case 0x6e022a: fn_006e022a(c); return true;
    case 0x6e0239: fn_006e0239(c); return true;
    case 0x6e0245: fn_006e0245(c); return true;
    case 0x6e0261: fn_006e0261(c); return true;
    case 0x6e0270: fn_006e0270(c); return true;
    case 0x6e027a: fn_006e027a(c); return true;
    case 0x6e027d: fn_006e027d(c); return true;
    case 0x6e0290: fn_006e0290(c); return true;
    case 0x6e02a1: fn_006e02a1(c); return true;
    case 0x6e02b0: fn_006e02b0(c); return true;
    case 0x6e02bc: fn_006e02bc(c); return true;
    case 0x6e02c6: fn_006e02c6(c); return true;
    case 0x6e02ce: fn_006e02ce(c); return true;
    case 0x6e02e9: fn_006e02e9(c); return true;
    case 0x6e02f1: fn_006e02f1(c); return true;
    case 0x6e02fb: fn_006e02fb(c); return true;
    case 0x6e0300: fn_006e0300(c); return true;
    case 0x6e0308: fn_006e0308(c); return true;
    case 0x6e0312: fn_006e0312(c); return true;
    case 0x6e031a: fn_006e031a(c); return true;
    case 0x6e0329: fn_006e0329(c); return true;
    case 0x6e0335: fn_006e0335(c); return true;
    case 0x6e0351: fn_006e0351(c); return true;
    case 0x6e0360: fn_006e0360(c); return true;
    case 0x6e036a: fn_006e036a(c); return true;
    case 0x6e0371: fn_006e0371(c); return true;
    case 0x6e0380: fn_006e0380(c); return true;
    case 0x6e0391: fn_006e0391(c); return true;
    case 0x6e03a0: fn_006e03a0(c); return true;
    case 0x6e03ac: fn_006e03ac(c); return true;
    case 0x6e03b6: fn_006e03b6(c); return true;
    case 0x6e03be: fn_006e03be(c); return true;
    case 0x6e03d9: fn_006e03d9(c); return true;
    case 0x6e03e1: fn_006e03e1(c); return true;
    case 0x6e03eb: fn_006e03eb(c); return true;
    case 0x6e03f0: fn_006e03f0(c); return true;
    case 0x6e0403: fn_006e0403(c); return true;
    case 0x6e0423: fn_006e0423(c); return true;
    case 0x6e042b: fn_006e042b(c); return true;
    case 0x6e0430: fn_006e0430(c); return true;
    case 0x6e0444: fn_006e0444(c); return true;
    case 0x6e0446: fn_006e0446(c); return true;
    case 0x6e0450: fn_006e0450(c); return true;
    case 0x6e0462: fn_006e0462(c); return true;
    case 0x6e0478: fn_006e0478(c); return true;
    case 0x6e0480: fn_006e0480(c); return true;
    case 0x6e0493: fn_006e0493(c); return true;
    case 0x6e04b5: fn_006e04b5(c); return true;
    case 0x6e04b7: fn_006e04b7(c); return true;
    case 0x6e04c0: fn_006e04c0(c); return true;
    case 0x6e04d0: fn_006e04d0(c); return true;
    case 0x6e0500: fn_006e0500(c); return true;
    case 0x6e0520: fn_006e0520(c); return true;
    case 0x6e052b: fn_006e052b(c); return true;
    case 0x6e0540: fn_006e0540(c); return true;
    case 0x6e054f: fn_006e054f(c); return true;
    case 0x6e055f: fn_006e055f(c); return true;
    case 0x6e0578: fn_006e0578(c); return true;
    case 0x6e0589: fn_006e0589(c); return true;
    case 0x6e0590: fn_006e0590(c); return true;
    case 0x6e05a0: fn_006e05a0(c); return true;
    case 0x6e05a9: fn_006e05a9(c); return true;
    case 0x6e05b0: fn_006e05b0(c); return true;
    case 0x6e05ba: fn_006e05ba(c); return true;
    case 0x6e05c4: fn_006e05c4(c); return true;
    case 0x6e05cf: fn_006e05cf(c); return true;
    case 0x6e05dc: fn_006e05dc(c); return true;
    case 0x6e05e9: fn_006e05e9(c); return true;
    case 0x6e05f6: fn_006e05f6(c); return true;
    case 0x6e0603: fn_006e0603(c); return true;
    case 0x6e0612: fn_006e0612(c); return true;
    case 0x6e0621: fn_006e0621(c); return true;
    case 0x6e062e: fn_006e062e(c); return true;
    case 0x6e063b: fn_006e063b(c); return true;
    case 0x6e0648: fn_006e0648(c); return true;
    case 0x6e0655: fn_006e0655(c); return true;
    case 0x6e0662: fn_006e0662(c); return true;
    case 0x6e066f: fn_006e066f(c); return true;
    case 0x6e067c: fn_006e067c(c); return true;
    case 0x6e0689: fn_006e0689(c); return true;
    case 0x6e06a1: fn_006e06a1(c); return true;
    case 0x6e06b1: fn_006e06b1(c); return true;
    case 0x6e06be: fn_006e06be(c); return true;
    case 0x6e06cb: fn_006e06cb(c); return true;
    case 0x6e06db: fn_006e06db(c); return true;
    case 0x6e06e8: fn_006e06e8(c); return true;
    case 0x6e06f8: fn_006e06f8(c); return true;
    case 0x6e0727: fn_006e0727(c); return true;
    case 0x6e0744: fn_006e0744(c); return true;
    case 0x6e075d: fn_006e075d(c); return true;
    case 0x6e0770: fn_006e0770(c); return true;
    case 0x6e077d: fn_006e077d(c); return true;
    case 0x6e0785: fn_006e0785(c); return true;
    case 0x6e078d: fn_006e078d(c); return true;
    case 0x6e0793: fn_006e0793(c); return true;
    case 0x6e07b8: fn_006e07b8(c); return true;
    case 0x6e07bc: fn_006e07bc(c); return true;
    case 0x6e07c6: fn_006e07c6(c); return true;
    case 0x6e07ca: fn_006e07ca(c); return true;
    case 0x6e07d4: fn_006e07d4(c); return true;
    case 0x6e07dd: fn_006e07dd(c); return true;
    case 0x6e07ee: fn_006e07ee(c); return true;
    case 0x6e07f3: fn_006e07f3(c); return true;
    case 0x6e07f6: fn_006e07f6(c); return true;
    case 0x6e0809: fn_006e0809(c); return true;
    case 0x6e0813: fn_006e0813(c); return true;
    case 0x6e081f: fn_006e081f(c); return true;
    case 0x6e0830: fn_006e0830(c); return true;
    case 0x6e0839: fn_006e0839(c); return true;
    case 0x6e0840: fn_006e0840(c); return true;
    case 0x6e084e: fn_006e084e(c); return true;
    case 0x6e0855: fn_006e0855(c); return true;
    case 0x6e085b: fn_006e085b(c); return true;
    case 0x6e085e: fn_006e085e(c); return true;
    default: return false;
    }
}
