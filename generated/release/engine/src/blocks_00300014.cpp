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
__attribute__((noinline)) void fn_00700014(X86 *RECOMP_CTX c) {
    {   /* 00700014 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 00700017 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0070001b XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070001d CMP EAX,ESI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0070001f MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x700023u; recomp_jump(c, 0x70002eu); return; }  /* 00700023 JE 0x70002e */
    c->eip = 0x700023u; recomp_jump(c, 0x700025u); return;
}
__attribute__((noinline)) void fn_00700025(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00700025 MOV ECX,EAX */
    {   /* 00700027 CALL 0x6ffd60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70002cu);
        recomp_call(c, 0x6ffd60u);
    }
    c->eip = 0x700027u; recomp_jump(c, 0x70002cu); return;
}
__attribute__((noinline)) void fn_0070002c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0070002c MOV ESI,EAX */
    c->eip = 0x70002cu; recomp_jump(c, 0x70002eu); return;
}
__attribute__((noinline)) void fn_0070002e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0070002e MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00700032 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700033 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00700034 MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 00700036 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 0070003e CALL 0x6ffeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x700043u);
        recomp_call(c, 0x6ffeb0u);
    }
    c->eip = 0x70003eu; recomp_jump(c, 0x700043u); return;
}
__attribute__((noinline)) void fn_00700043(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00700043 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00700047 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 00700048 MOV EAX,ESI */
    {   /* 0070004a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070004b MOV dword ptr FS:[0x0],ECX */
    {   /* 00700052 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00700055 RET 0x4 */
}
__attribute__((noinline)) void fn_00700060(X86 *RECOMP_CTX c) {
    {   /* 00700060 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700061 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00700062 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00700066 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00700067 MOV ESI,ECX */
    {   /* 00700069 CALL 0x778110 */
        c->r[4] -= 4; wr32(c->r[4], 0x70006eu);
        recomp_call(c, 0x778110u);
    }
    c->eip = 0x700069u; recomp_jump(c, 0x70006eu); return;
}
__attribute__((noinline)) void fn_0070006e(X86 *RECOMP_CTX c) {
    {   /* 0070006e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x700070u; recomp_jump(c, 0x7000ffu); return; }  /* 00700070 JE 0x7000ff */
    c->eip = 0x700070u; recomp_jump(c, 0x700076u); return;
}
__attribute__((noinline)) void fn_00700076(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x104u);  /* 00700076 LEA EAX,dword ptr [EDI + 0x104] */
    {   /* 0070007c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x104u);  /* 0070007d LEA ECX,dword ptr [ESI + 0x104] */
    {   /* 00700083 CALL 0x42a1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x700088u);
        recomp_call(c, 0x42a1c0u);
    }
    c->eip = 0x700083u; recomp_jump(c, 0x700088u); return;
}
__attribute__((noinline)) void fn_00700088(X86 *RECOMP_CTX c) {
    {   /* 00700088 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x70008au; recomp_jump(c, 0x7000ffu); return; }  /* 0070008a JNE 0x7000ff */
    c->eip = 0x70008au; recomp_jump(c, 0x70008cu); return;
}
__attribute__((noinline)) void fn_0070008c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x110u);  /* 0070008c LEA ECX,dword ptr [EDI + 0x110] */
    {   /* 00700092 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x110u);  /* 00700093 LEA ECX,dword ptr [ESI + 0x110] */
    {   /* 00700099 CALL 0x42a1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70009eu);
        recomp_call(c, 0x42a1c0u);
    }
    c->eip = 0x700099u; recomp_jump(c, 0x70009eu); return;
}
__attribute__((noinline)) void fn_0070009e(X86 *RECOMP_CTX c) {
    {   /* 0070009e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7000a0u; recomp_jump(c, 0x7000ffu); return; }  /* 007000a0 JNE 0x7000ff */
    c->eip = 0x7000a0u; recomp_jump(c, 0x7000a2u); return;
}
__attribute__((noinline)) void fn_007000a2(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x11cu);  /* 007000a2 LEA EDX,dword ptr [EDI + 0x11c] */
    {   /* 007000a8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x11cu);  /* 007000a9 LEA ECX,dword ptr [ESI + 0x11c] */
    {   /* 007000af CALL 0x42a1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7000b4u);
        recomp_call(c, 0x42a1c0u);
    }
    c->eip = 0x7000afu; recomp_jump(c, 0x7000b4u); return;
}
__attribute__((noinline)) void fn_007000b4(X86 *RECOMP_CTX c) {
    {   /* 007000b4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7000b6u; recomp_jump(c, 0x7000ffu); return; }  /* 007000b6 JNE 0x7000ff */
    c->eip = 0x7000b6u; recomp_jump(c, 0x7000b8u); return;
}
__attribute__((noinline)) void fn_007000b8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x128u);  /* 007000b8 LEA EAX,dword ptr [EDI + 0x128] */
    {   /* 007000be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x128u);  /* 007000bf LEA ECX,dword ptr [ESI + 0x128] */
    {   /* 007000c5 CALL 0x42a1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7000cau);
        recomp_call(c, 0x42a1c0u);
    }
    c->eip = 0x7000c5u; recomp_jump(c, 0x7000cau); return;
}
__attribute__((noinline)) void fn_007000ca(X86 *RECOMP_CTX c) {
    {   /* 007000ca TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7000ccu; recomp_jump(c, 0x7000ffu); return; }  /* 007000cc JNE 0x7000ff */
    c->eip = 0x7000ccu; recomp_jump(c, 0x7000ceu); return;
}
__attribute__((noinline)) void fn_007000ce(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x134u)));  /* 007000ce FLD float ptr [EDI + 0x134] */
    fpush(c, (double)rdf32((c->r[6] + 0x134u)));  /* 007000d4 FLD float ptr [ESI + 0x134] */
    {   /* 007000da FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007000dc FNSTSW AX */
    {   /* 007000de TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7000e1u; recomp_jump(c, 0x7000ffu); return; }  /* 007000e1 JP 0x7000ff */
    c->eip = 0x7000e1u; recomp_jump(c, 0x7000e3u); return;
}
__attribute__((noinline)) void fn_007000e3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x138u)));  /* 007000e3 FLD float ptr [EDI + 0x138] */
    fpush(c, (double)rdf32((c->r[6] + 0x138u)));  /* 007000e9 FLD float ptr [ESI + 0x138] */
    {   /* 007000ef FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007000f1 FNSTSW AX */
    {   /* 007000f3 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7000f6u; recomp_jump(c, 0x7000ffu); return; }  /* 007000f6 JP 0x7000ff */
    c->eip = 0x7000f6u; recomp_jump(c, 0x7000f8u); return;
}
__attribute__((noinline)) void fn_007000f8(X86 *RECOMP_CTX c) {
    {   /* 007000f8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 007000f9 MOV AL,0x1 */
    {   /* 007000fb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007000fc RET 0x4 */
}
__attribute__((noinline)) void fn_007000ff(X86 *RECOMP_CTX c) {
    {   /* 007000ff POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00700100 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00700102 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00700103 RET 0x4 */
}
__attribute__((noinline)) void fn_00700110(X86 *RECOMP_CTX c) {
    {   /* 00700110 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700112 PUSH 0x9879cb */
        uint32_t v_ = 0x9879cbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00700117 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0070011d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0070011e MOV dword ptr FS:[0x0],ESP */
    {   /* 00700125 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700126 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700127 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070012c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x700131u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x70012cu; recomp_jump(c, 0x700131u); return;
}
__attribute__((noinline)) void fn_00700131(X86 *RECOMP_CTX c) {
    {   /* 00700131 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 00700134 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 00700138 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0070013a MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x700142u; recomp_jump(c, 0x70014fu); return; }  /* 00700142 JE 0x70014f */
    c->eip = 0x700142u; recomp_jump(c, 0x700144u); return;
}
__attribute__((noinline)) void fn_00700144(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00700144 MOV ECX,EAX */
    {   /* 00700146 CALL 0x6ffd60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70014bu);
        recomp_call(c, 0x6ffd60u);
    }
    c->eip = 0x700146u; recomp_jump(c, 0x70014bu); return;
}
__attribute__((noinline)) void fn_0070014b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0070014b MOV ESI,EAX */
    c->eip = 0x70014du; recomp_jump(c, 0x700151u); return;  /* 0070014d JMP 0x700151 */
}
__attribute__((noinline)) void fn_0070014f(X86 *RECOMP_CTX c) {
    {   /* 0070014f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x70014fu; recomp_jump(c, 0x700151u); return;
}
__attribute__((noinline)) void fn_00700151(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb483fcu);  /* 00700151 MOV EAX,dword ptr [0xb483fc] */
    {   /* 00700156 CMP EAX,ESI */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 00700158 MOV dword ptr [ESP + 0x10],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x700160u; recomp_jump(c, 0x700198u); return; }  /* 00700160 JE 0x700198 */
    c->eip = 0x700160u; recomp_jump(c, 0x700162u); return;
}
__attribute__((noinline)) void fn_00700162(X86 *RECOMP_CTX c) {
    {   /* 00700162 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x700164u; recomp_jump(c, 0x700184u); return; }  /* 00700164 JE 0x700184 */
    c->eip = 0x700164u; recomp_jump(c, 0x700166u); return;
}
__attribute__((noinline)) void fn_00700166(X86 *RECOMP_CTX c) {
    {   /* 00700166 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 00700167 MOV EDI,EAX */
    {   /* 00700169 ADD EAX,0x4 */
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
    {   /* 0070016c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070016d CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x700173u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70016du; recomp_jump(c, 0x700173u); return;
}
__attribute__((noinline)) void fn_00700173(X86 *RECOMP_CTX c) {
    {   /* 00700173 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x700175u; recomp_jump(c, 0x700183u); return; }  /* 00700175 JNE 0x700183 */
    c->eip = 0x700175u; recomp_jump(c, 0x700177u); return;
}
__attribute__((noinline)) void fn_00700177(X86 *RECOMP_CTX c) {
    {   /* 00700177 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x700179u; recomp_jump(c, 0x700183u); return; }  /* 00700179 JE 0x700183 */
    c->eip = 0x700179u; recomp_jump(c, 0x70017bu); return;
}
__attribute__((noinline)) void fn_0070017b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0070017b MOV EAX,dword ptr [EDI] */
    {   /* 0070017d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0070017f MOV ECX,EDI */
    {   /* 00700181 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x700183u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x700181u; recomp_jump(c, 0x700183u); return;
}
__attribute__((noinline)) void fn_00700183(X86 *RECOMP_CTX c) {
    {   /* 00700183 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x700183u; recomp_jump(c, 0x700184u); return;
}
__attribute__((noinline)) void fn_00700184(X86 *RECOMP_CTX c) {
    {   /* 00700184 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb483fcu, (uint32_t)(c->r[6]));  /* 00700186 MOV dword ptr [0xb483fc],ESI */
    if (c->eflags_zf) { c->eip = 0x70018cu; recomp_jump(c, 0x700198u); return; }  /* 0070018c JE 0x700198 */
    c->eip = 0x70018cu; recomp_jump(c, 0x70018eu); return;
}
__attribute__((noinline)) void fn_0070018e(X86 *RECOMP_CTX c) {
    {   /* 0070018e ADD ESI,0x4 */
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
    {   /* 00700191 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700192 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x700198u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x700192u; recomp_jump(c, 0x700198u); return;
}
__attribute__((noinline)) void fn_00700198(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00700198 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0070019c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0070019d MOV dword ptr FS:[0x0],ECX */
    {   /* 007001a4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007001a7 RET */
}
__attribute__((noinline)) void fn_007001b0(X86 *RECOMP_CTX c) {
    {   /* 007001b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb483fcu);  /* 007001b1 MOV ESI,dword ptr [0xb483fc] */
    {   /* 007001b7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7001b9u; recomp_jump(c, 0x7001dfu); return; }  /* 007001b9 JE 0x7001df */
    c->eip = 0x7001b9u; recomp_jump(c, 0x7001bbu); return;
}
__attribute__((noinline)) void fn_007001bb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 007001bb LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 007001be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007001bf CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7001c5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7001bfu; recomp_jump(c, 0x7001c5u); return;
}
__attribute__((noinline)) void fn_007001c5(X86 *RECOMP_CTX c) {
    {   /* 007001c5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7001c7u; recomp_jump(c, 0x7001d5u); return; }  /* 007001c7 JNE 0x7001d5 */
    c->eip = 0x7001c7u; recomp_jump(c, 0x7001c9u); return;
}
__attribute__((noinline)) void fn_007001c9(X86 *RECOMP_CTX c) {
    {   /* 007001c9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7001cbu; recomp_jump(c, 0x7001d5u); return; }  /* 007001cb JE 0x7001d5 */
    c->eip = 0x7001cbu; recomp_jump(c, 0x7001cdu); return;
}
__attribute__((noinline)) void fn_007001cd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007001cd MOV EDX,dword ptr [ESI] */
    {   /* 007001cf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007001d1 MOV ECX,ESI */
    {   /* 007001d3 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7001d5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7001d3u; recomp_jump(c, 0x7001d5u); return;
}
__attribute__((noinline)) void fn_007001d5(X86 *RECOMP_CTX c) {
    wr32(0xb483fcu, (uint32_t)(0x0u));  /* 007001d5 MOV dword ptr [0xb483fc],0x0 */
    c->eip = 0x7001d5u; recomp_jump(c, 0x7001dfu); return;
}
__attribute__((noinline)) void fn_007001df(X86 *RECOMP_CTX c) {
    {   /* 007001df POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007001e0 RET */
}
__attribute__((noinline)) void fn_007001f0(X86 *RECOMP_CTX c) {
    {   /* 007001f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007001f1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 007001f2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 007001f6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007001f7 MOV ESI,ECX */
    {   /* 007001f9 CALL 0x6f1010 */
        c->r[4] -= 4; wr32(c->r[4], 0x7001feu);
        recomp_call(c, 0x6f1010u);
    }
    c->eip = 0x7001f9u; recomp_jump(c, 0x7001feu); return;
}
__attribute__((noinline)) void fn_007001fe(X86 *RECOMP_CTX c) {
    {   /* 007001fe PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x104u);  /* 007001ff LEA ECX,dword ptr [ESI + 0x104] */
    {   /* 00700205 CALL 0x6ffc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x70020au);
        recomp_call(c, 0x6ffc70u);
    }
    c->eip = 0x700205u; recomp_jump(c, 0x70020au); return;
}
__attribute__((noinline)) void fn_0070020a(X86 *RECOMP_CTX c) {
    {   /* 0070020a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x110u);  /* 0070020b LEA ECX,dword ptr [ESI + 0x110] */
    {   /* 00700211 CALL 0x6ffc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x700216u);
        recomp_call(c, 0x6ffc70u);
    }
    c->eip = 0x700211u; recomp_jump(c, 0x700216u); return;
}
__attribute__((noinline)) void fn_00700216(X86 *RECOMP_CTX c) {
    {   /* 00700216 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x11cu);  /* 00700217 LEA ECX,dword ptr [ESI + 0x11c] */
    {   /* 0070021d CALL 0x6ffc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x700222u);
        recomp_call(c, 0x6ffc70u);
    }
    c->eip = 0x70021du; recomp_jump(c, 0x700222u); return;
}
__attribute__((noinline)) void fn_00700222(X86 *RECOMP_CTX c) {
    {   /* 00700222 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x128u);  /* 00700223 LEA ECX,dword ptr [ESI + 0x128] */
    {   /* 00700229 CALL 0x6ffc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x70022eu);
        recomp_call(c, 0x6ffc70u);
    }
    c->eip = 0x700229u; recomp_jump(c, 0x70022eu); return;
}
__attribute__((noinline)) void fn_0070022e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 0070022e MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00700234 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 00700236 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0070023a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070023b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x134u);  /* 0070023d LEA EDX,dword ptr [ESI + 0x134] */
    {   /* 00700243 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700244 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 00700245 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 0070024d CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x700250u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70024du; recomp_jump(c, 0x700250u); return;
}
__attribute__((noinline)) void fn_00700250(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x21cu));  /* 00700250 MOV EDI,dword ptr [EDI + 0x21c] */
    {   /* 00700256 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 00700258 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 0070025c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070025d PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070025f ADD ESI,0x138 */
        uint32_t a_ = c->r[6], b_ = 0x138u;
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
    {   /* 00700265 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700266 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x4u));  /* 00700267 MOV dword ptr [ESP + 0x34],0x4 */
    {   /* 0070026f CALL dword ptr [EDI + 0x4] */
        uint32_t t_ = rd32((c->r[7] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x700272u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x70026fu; recomp_jump(c, 0x700272u); return;
}
__attribute__((noinline)) void fn_00700272(X86 *RECOMP_CTX c) {
    {   /* 00700272 ADD ESP,0x28 */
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
    {   /* 00700275 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00700276 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00700277 RET 0x4 */
}
__attribute__((noinline)) void fn_00700280(X86 *RECOMP_CTX c) {
    {   /* 00700280 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700281 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00700282 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00700286 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00700287 MOV ESI,ECX */
    {   /* 00700289 CALL 0x778100 */
        c->r[4] -= 4; wr32(c->r[4], 0x70028eu);
        recomp_call(c, 0x778100u);
    }
    c->eip = 0x700289u; recomp_jump(c, 0x70028eu); return;
}
__attribute__((noinline)) void fn_0070028e(X86 *RECOMP_CTX c) {
    {   /* 0070028e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x104u);  /* 0070028f LEA ECX,dword ptr [ESI + 0x104] */
    {   /* 00700295 CALL 0x6fcfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x70029au);
        recomp_call(c, 0x6fcfb0u);
    }
    c->eip = 0x700295u; recomp_jump(c, 0x70029au); return;
}
__attribute__((noinline)) void fn_0070029a(X86 *RECOMP_CTX c) {
    {   /* 0070029a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x110u);  /* 0070029b LEA ECX,dword ptr [ESI + 0x110] */
    {   /* 007002a1 CALL 0x6fcfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7002a6u);
        recomp_call(c, 0x6fcfb0u);
    }
    c->eip = 0x7002a1u; recomp_jump(c, 0x7002a6u); return;
}
__attribute__((noinline)) void fn_007002a6(X86 *RECOMP_CTX c) {
    {   /* 007002a6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x11cu);  /* 007002a7 LEA ECX,dword ptr [ESI + 0x11c] */
    {   /* 007002ad CALL 0x6fcfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7002b2u);
        recomp_call(c, 0x6fcfb0u);
    }
    c->eip = 0x7002adu; recomp_jump(c, 0x7002b2u); return;
}
__attribute__((noinline)) void fn_007002b2(X86 *RECOMP_CTX c) {
    {   /* 007002b2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x128u);  /* 007002b3 LEA ECX,dword ptr [ESI + 0x128] */
    {   /* 007002b9 CALL 0x6fcfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7002beu);
        recomp_call(c, 0x6fcfb0u);
    }
    c->eip = 0x7002b9u; recomp_jump(c, 0x7002beu); return;
}
__attribute__((noinline)) void fn_007002be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 007002be MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 007002c4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 007002c6 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 007002ca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007002cb PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x134u);  /* 007002cd LEA EDX,dword ptr [ESI + 0x134] */
    {   /* 007002d3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007002d4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 007002d5 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 007002dd CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7002e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7002ddu; recomp_jump(c, 0x7002e0u); return;
}
__attribute__((noinline)) void fn_007002e0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x220u));  /* 007002e0 MOV EDI,dword ptr [EDI + 0x220] */
    {   /* 007002e6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 007002e8 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 007002ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007002ed PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007002ef ADD ESI,0x138 */
        uint32_t a_ = c->r[6], b_ = 0x138u;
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
    {   /* 007002f5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007002f6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x4u));  /* 007002f7 MOV dword ptr [ESP + 0x34],0x4 */
    {   /* 007002ff CALL dword ptr [EDI + 0x8] */
        uint32_t t_ = rd32((c->r[7] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x700302u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7002ffu; recomp_jump(c, 0x700302u); return;
}
__attribute__((noinline)) void fn_00700302(X86 *RECOMP_CTX c) {
    {   /* 00700302 ADD ESP,0x28 */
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
    {   /* 00700305 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00700306 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00700307 RET 0x4 */
}
__attribute__((noinline)) void fn_00700310(X86 *RECOMP_CTX c) {
    {   /* 00700310 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700311 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00700312 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 00700316 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700317 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00700318 MOV EDI,ECX */
    {   /* 0070031a CALL 0x6f1060 */
        c->r[4] -= 4; wr32(c->r[4], 0x70031fu);
        recomp_call(c, 0x6f1060u);
    }
    c->eip = 0x70031au; recomp_jump(c, 0x70031fu); return;
}
__attribute__((noinline)) void fn_0070031f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb48400u);  /* 0070031f MOV EAX,dword ptr [0xb48400] */
    {   /* 00700324 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700325 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x70032au);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x700325u; recomp_jump(c, 0x70032au); return;
}
__attribute__((noinline)) void fn_0070032a(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0070032a MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0070032e MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00700332 ADD ESP,0x4 */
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
    {   /* 00700335 CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00700337 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x70033bu; recomp_jump(c, 0x70034bu); return; }  /* 0070033b JB 0x70034b */
    c->eip = 0x70033bu; recomp_jump(c, 0x70033du); return;
}
__attribute__((noinline)) void fn_0070033d(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0070033d MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00700341 ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 00700343 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00700344 MOV ECX,ESI */
    {   /* 00700346 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x70034bu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x700346u; recomp_jump(c, 0x70034bu); return;
}
__attribute__((noinline)) void fn_0070034b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0070034b LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0070034f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700350 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00700351 MOV ECX,ESI */
    {   /* 00700353 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x700358u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x700353u; recomp_jump(c, 0x700358u); return;
}
__attribute__((noinline)) void fn_00700358(X86 *RECOMP_CTX c) {
    {   /* 00700358 PUSH 0xa3aea4 */
        uint32_t v_ = 0xa3aea4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x104u);  /* 0070035d LEA ECX,dword ptr [EDI + 0x104] */
    {   /* 00700363 CALL 0x6ffbb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x700368u);
        recomp_call(c, 0x6ffbb0u);
    }
    c->eip = 0x700363u; recomp_jump(c, 0x700368u); return;
}
__attribute__((noinline)) void fn_00700368(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00700368 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0070036c MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00700370 CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00700372 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x700376u; recomp_jump(c, 0x700386u); return; }  /* 00700376 JB 0x700386 */
    c->eip = 0x700376u; recomp_jump(c, 0x700378u); return;
}
__attribute__((noinline)) void fn_00700378(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00700378 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0070037c ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 0070037e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070037f MOV ECX,ESI */
    {   /* 00700381 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x700386u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x700381u; recomp_jump(c, 0x700386u); return;
}
__attribute__((noinline)) void fn_00700386(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00700386 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0070038a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070038b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070038c MOV ECX,ESI */
    {   /* 0070038e CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x700393u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x70038eu; recomp_jump(c, 0x700393u); return;
}
__attribute__((noinline)) void fn_00700393(X86 *RECOMP_CTX c) {
    {   /* 00700393 PUSH 0xa3ae9c */
        uint32_t v_ = 0xa3ae9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x110u);  /* 00700398 LEA ECX,dword ptr [EDI + 0x110] */
    {   /* 0070039e CALL 0x6ffbb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7003a3u);
        recomp_call(c, 0x6ffbb0u);
    }
    c->eip = 0x70039eu; recomp_jump(c, 0x7003a3u); return;
}
__attribute__((noinline)) void fn_007003a3(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007003a3 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007003a7 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 007003ab CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007003ad MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x7003b1u; recomp_jump(c, 0x7003c1u); return; }  /* 007003b1 JB 0x7003c1 */
    c->eip = 0x7003b1u; recomp_jump(c, 0x7003b3u); return;
}
__attribute__((noinline)) void fn_007003b3(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007003b3 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007003b7 ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 007003b9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007003ba MOV ECX,ESI */
    {   /* 007003bc CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7003c1u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7003bcu; recomp_jump(c, 0x7003c1u); return;
}
__attribute__((noinline)) void fn_007003c1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 007003c1 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 007003c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007003c6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007003c7 MOV ECX,ESI */
    {   /* 007003c9 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7003ceu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7003c9u; recomp_jump(c, 0x7003ceu); return;
}
__attribute__((noinline)) void fn_007003ce(X86 *RECOMP_CTX c) {
    {   /* 007003ce PUSH 0xa3ae94 */
        uint32_t v_ = 0xa3ae94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x11cu);  /* 007003d3 LEA ECX,dword ptr [EDI + 0x11c] */
    {   /* 007003d9 CALL 0x6ffbb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7003deu);
        recomp_call(c, 0x6ffbb0u);
    }
    c->eip = 0x7003d9u; recomp_jump(c, 0x7003deu); return;
}
__attribute__((noinline)) void fn_007003de(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007003de MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007003e2 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 007003e6 CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007003e8 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x7003ecu; recomp_jump(c, 0x7003fcu); return; }  /* 007003ec JB 0x7003fc */
    c->eip = 0x7003ecu; recomp_jump(c, 0x7003eeu); return;
}
__attribute__((noinline)) void fn_007003ee(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007003ee MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007003f2 ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 007003f4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007003f5 MOV ECX,ESI */
    {   /* 007003f7 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7003fcu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7003f7u; recomp_jump(c, 0x7003fcu); return;
}
__attribute__((noinline)) void fn_007003fc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 007003fc LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00700400 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700401 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00700402 MOV ECX,ESI */
    {   /* 00700404 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x700409u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x700404u; recomp_jump(c, 0x700409u); return;
}
__attribute__((noinline)) void fn_00700409(X86 *RECOMP_CTX c) {
    {   /* 00700409 PUSH 0xa3ae8c */
        uint32_t v_ = 0xa3ae8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x128u);  /* 0070040e LEA ECX,dword ptr [EDI + 0x128] */
    {   /* 00700414 CALL 0x6ffbb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x700419u);
        recomp_call(c, 0x6ffbb0u);
    }
    c->eip = 0x700414u; recomp_jump(c, 0x700419u); return;
}
__attribute__((noinline)) void fn_00700419(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00700419 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0070041d MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00700421 CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00700423 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x700427u; recomp_jump(c, 0x700437u); return; }  /* 00700427 JB 0x700437 */
    c->eip = 0x700427u; recomp_jump(c, 0x700429u); return;
}
__attribute__((noinline)) void fn_00700429(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00700429 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0070042d ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 0070042f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00700430 MOV ECX,ESI */
    {   /* 00700432 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x700437u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x700432u; recomp_jump(c, 0x700437u); return;
}
__attribute__((noinline)) void fn_00700437(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00700437 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0070043b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070043c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070043d MOV ECX,ESI */
    {   /* 0070043f CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x700444u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x70043fu; recomp_jump(c, 0x700444u); return;
}
__attribute__((noinline)) void fn_00700444(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x134u));  /* 00700444 MOV ECX,dword ptr [EDI + 0x134] */
    {   /* 0070044a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070044b PUSH 0xa3ae80 */
        uint32_t v_ = 0xa3ae80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00700450 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x700455u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x700450u; recomp_jump(c, 0x700455u); return;
}
__attribute__((noinline)) void fn_00700455(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00700455 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00700459 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 0070045d ADD ESP,0x8 */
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
    {   /* 00700460 CMP EBX,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00700462 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x700466u; recomp_jump(c, 0x700476u); return; }  /* 00700466 JB 0x700476 */
    c->eip = 0x700466u; recomp_jump(c, 0x700468u); return;
}
__attribute__((noinline)) void fn_00700468(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00700468 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 0070046c ADD EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    {   /* 0070046e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070046f MOV ECX,ESI */
    {   /* 00700471 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x700476u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x700471u; recomp_jump(c, 0x700476u); return;
}
__attribute__((noinline)) void fn_00700476(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00700476 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0070047a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070047b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0070047c MOV ECX,ESI */
    {   /* 0070047e CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x700483u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x70047eu; recomp_jump(c, 0x700483u); return;
}
__attribute__((noinline)) void fn_00700483(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x138u));  /* 00700483 MOV EDX,dword ptr [EDI + 0x138] */
    {   /* 00700489 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070048a PUSH 0xa3ae74 */
        uint32_t v_ = 0xa3ae74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0070048f CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x700494u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x70048fu; recomp_jump(c, 0x700494u); return;
}
__attribute__((noinline)) void fn_00700494(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00700494 MOVZX EDI,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00700498 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0070049c MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 007004a0 ADD ESP,0x8 */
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
    {   /* 007004a3 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x7004a5u; recomp_jump(c, 0x7004b5u); return; }  /* 007004a5 JB 0x7004b5 */
    c->eip = 0x7004a5u; recomp_jump(c, 0x7004a7u); return;
}
__attribute__((noinline)) void fn_007004a7(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007004a7 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 007004ab ADD ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    {   /* 007004ad PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007004ae MOV ECX,ESI */
    {   /* 007004b0 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7004b5u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7004b0u; recomp_jump(c, 0x7004b5u); return;
}
__attribute__((noinline)) void fn_007004b5(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 007004b5 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 007004b9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007004ba PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007004bb MOV ECX,ESI */
    {   /* 007004bd CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7004c2u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7004bdu; recomp_jump(c, 0x7004c2u); return;
}
__attribute__((noinline)) void fn_007004c2(X86 *RECOMP_CTX c) {
    {   /* 007004c2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007004c3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007004c4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007004c5 RET 0x4 */
}
__attribute__((noinline)) void fn_007004d0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb48408u;  /* 007004d0 MOV EAX,0xb48408 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007004d5 RET */
}
__attribute__((noinline)) void fn_007004e0(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa3aec0u));  /* 007004e0 MOV dword ptr [ECX],0xa3aec0 */
    c->eip = 0x7004e6u; recomp_jump(c, 0x741550u); return;  /* 007004e6 JMP 0x741550 */
}
bool unit_00700014(X86* c, uint32_t va) {
    switch (va) {
    case 0x700014: fn_00700014(c); return true;
    case 0x700025: fn_00700025(c); return true;
    case 0x70002c: fn_0070002c(c); return true;
    case 0x70002e: fn_0070002e(c); return true;
    case 0x700043: fn_00700043(c); return true;
    case 0x700060: fn_00700060(c); return true;
    case 0x70006e: fn_0070006e(c); return true;
    case 0x700076: fn_00700076(c); return true;
    case 0x700088: fn_00700088(c); return true;
    case 0x70008c: fn_0070008c(c); return true;
    case 0x70009e: fn_0070009e(c); return true;
    case 0x7000a2: fn_007000a2(c); return true;
    case 0x7000b4: fn_007000b4(c); return true;
    case 0x7000b8: fn_007000b8(c); return true;
    case 0x7000ca: fn_007000ca(c); return true;
    case 0x7000ce: fn_007000ce(c); return true;
    case 0x7000e3: fn_007000e3(c); return true;
    case 0x7000f8: fn_007000f8(c); return true;
    case 0x7000ff: fn_007000ff(c); return true;
    case 0x700110: fn_00700110(c); return true;
    case 0x700131: fn_00700131(c); return true;
    case 0x700144: fn_00700144(c); return true;
    case 0x70014b: fn_0070014b(c); return true;
    case 0x70014f: fn_0070014f(c); return true;
    case 0x700151: fn_00700151(c); return true;
    case 0x700162: fn_00700162(c); return true;
    case 0x700166: fn_00700166(c); return true;
    case 0x700173: fn_00700173(c); return true;
    case 0x700177: fn_00700177(c); return true;
    case 0x70017b: fn_0070017b(c); return true;
    case 0x700183: fn_00700183(c); return true;
    case 0x700184: fn_00700184(c); return true;
    case 0x70018e: fn_0070018e(c); return true;
    case 0x700198: fn_00700198(c); return true;
    case 0x7001b0: fn_007001b0(c); return true;
    case 0x7001bb: fn_007001bb(c); return true;
    case 0x7001c5: fn_007001c5(c); return true;
    case 0x7001c9: fn_007001c9(c); return true;
    case 0x7001cd: fn_007001cd(c); return true;
    case 0x7001d5: fn_007001d5(c); return true;
    case 0x7001df: fn_007001df(c); return true;
    case 0x7001f0: fn_007001f0(c); return true;
    case 0x7001fe: fn_007001fe(c); return true;
    case 0x70020a: fn_0070020a(c); return true;
    case 0x700216: fn_00700216(c); return true;
    case 0x700222: fn_00700222(c); return true;
    case 0x70022e: fn_0070022e(c); return true;
    case 0x700250: fn_00700250(c); return true;
    case 0x700272: fn_00700272(c); return true;
    case 0x700280: fn_00700280(c); return true;
    case 0x70028e: fn_0070028e(c); return true;
    case 0x70029a: fn_0070029a(c); return true;
    case 0x7002a6: fn_007002a6(c); return true;
    case 0x7002b2: fn_007002b2(c); return true;
    case 0x7002be: fn_007002be(c); return true;
    case 0x7002e0: fn_007002e0(c); return true;
    case 0x700302: fn_00700302(c); return true;
    case 0x700310: fn_00700310(c); return true;
    case 0x70031f: fn_0070031f(c); return true;
    case 0x70032a: fn_0070032a(c); return true;
    case 0x70033d: fn_0070033d(c); return true;
    case 0x70034b: fn_0070034b(c); return true;
    case 0x700358: fn_00700358(c); return true;
    case 0x700368: fn_00700368(c); return true;
    case 0x700378: fn_00700378(c); return true;
    case 0x700386: fn_00700386(c); return true;
    case 0x700393: fn_00700393(c); return true;
    case 0x7003a3: fn_007003a3(c); return true;
    case 0x7003b3: fn_007003b3(c); return true;
    case 0x7003c1: fn_007003c1(c); return true;
    case 0x7003ce: fn_007003ce(c); return true;
    case 0x7003de: fn_007003de(c); return true;
    case 0x7003ee: fn_007003ee(c); return true;
    case 0x7003fc: fn_007003fc(c); return true;
    case 0x700409: fn_00700409(c); return true;
    case 0x700419: fn_00700419(c); return true;
    case 0x700429: fn_00700429(c); return true;
    case 0x700437: fn_00700437(c); return true;
    case 0x700444: fn_00700444(c); return true;
    case 0x700455: fn_00700455(c); return true;
    case 0x700468: fn_00700468(c); return true;
    case 0x700476: fn_00700476(c); return true;
    case 0x700483: fn_00700483(c); return true;
    case 0x700494: fn_00700494(c); return true;
    case 0x7004a7: fn_007004a7(c); return true;
    case 0x7004b5: fn_007004b5(c); return true;
    case 0x7004c2: fn_007004c2(c); return true;
    case 0x7004d0: fn_007004d0(c); return true;
    case 0x7004e0: fn_007004e0(c); return true;
    default: return false;
    }
}
