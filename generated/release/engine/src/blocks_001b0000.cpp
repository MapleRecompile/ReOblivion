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
__attribute__((noinline)) void fn_005b0000(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 005b0000 MOV AL,byte ptr [ESP + 0xc] */
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 005b0004 MOVZX EDX,AL */
    {   /* 005b0007 CMP EDX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x5b0009u; recomp_jump(c, 0x5b0069u); return; }  /* 005b0009 JE 0x5b0069 */
    c->eip = 0x5b0009u; recomp_jump(c, 0x5b000bu); return;
}
__attribute__((noinline)) void fn_005b000b(X86 *RECOMP_CTX c) {
    {   /* 005b000b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b000d CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005b000f SETE CL */
    {   /* 005b0012 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0013 INC ECX */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 005b0014 MOV dword ptr [ESP + 0x8],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 005b0018 FILD dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[6] + 0x98u));  /* 005b001c MOV ECX,dword ptr [ESI + 0x98] */
    {   /* 005b0022 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[4] + 0x8u));  /* 005b0026 MOV EDI,dword ptr [ESP + 0x8] */
    {   /* 005b002a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b002b PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0030 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0035u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0030u; recomp_jump(c, 0x5b0035u); return;
}
__attribute__((noinline)) void fn_005b0035(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x9cu));  /* 005b0035 MOV ECX,dword ptr [ESI + 0x9c] */
    {   /* 005b003b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b003c PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0041 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0046u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0041u; recomp_jump(c, 0x5b0046u); return;
}
__attribute__((noinline)) void fn_005b0046(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 005b0046 MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 005b004c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b004d PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0052 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0057u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0052u; recomp_jump(c, 0x5b0057u); return;
}
__attribute__((noinline)) void fn_005b0057(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa4u));  /* 005b0057 MOV ECX,dword ptr [ESI + 0xa4] */
    {   /* 005b005d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b005e PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0063 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0068u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0063u; recomp_jump(c, 0x5b0068u); return;
}
__attribute__((noinline)) void fn_005b0068(X86 *RECOMP_CTX c) {
    {   /* 005b0068 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5b0068u; recomp_jump(c, 0x5b0069u); return;
}
__attribute__((noinline)) void fn_005b0069(X86 *RECOMP_CTX c) {
    {   /* 005b0069 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5b0069u; recomp_jump(c, 0x5b006au); return;
}
__attribute__((noinline)) void fn_005b006a(X86 *RECOMP_CTX c) {
    {   /* 005b006a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b006b RET */
}
__attribute__((noinline)) void fn_005b0070(X86 *RECOMP_CTX c) {
    {   /* 005b0070 SUB ESP,0x8 */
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
    {   /* 005b0073 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005b0074 MOV ESI,ECX */
    fpush(c, (double)rdf32((c->r[6] + 0x7cu)));  /* 005b0076 FLD float ptr [ESI + 0x7c] */
    {   /* 005b0079 FCOMP float ptr [0x9f83c4] */
        fcom(c, ST(c, 0), (double)rdf32(0x9f83c4u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005b007f FNSTSW AX */
    {   /* 005b0081 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5b0084u; recomp_jump(c, 0x5b0090u); return; }  /* 005b0084 JP 0x5b0090 */
    c->eip = 0x5b0084u; recomp_jump(c, 0x5b0086u); return;
}
__attribute__((noinline)) void fn_005b0086(X86 *RECOMP_CTX c) {
    {   /* 005b0086 CMP dword ptr [ESI + 0x28],0x2 */
        uint32_t ad_ = (c->r[6] + 0x28u);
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
    if (!c->eflags_zf) { c->eip = 0x5b008au; recomp_jump(c, 0x5b015au); return; }  /* 005b008a JNE 0x5b015a */
    c->eip = 0x5b008au; recomp_jump(c, 0x5b0090u); return;
}
__attribute__((noinline)) void fn_005b0090(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b0090 MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005b0096 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0098 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b009du);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x5b0098u; recomp_jump(c, 0x5b009du); return;
}
__attribute__((noinline)) void fn_005b009d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0x24u);  /* 005b009d LEA ECX,dword ptr [EAX + 0x24] */
    c->r[0] = rd32(c->r[1]);  /* 005b00a0 MOV EAX,dword ptr [ECX] */
    {   /* 005b00a2 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b00a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b00a2u; recomp_jump(c, 0x5b00a5u); return;
}
__attribute__((noinline)) void fn_005b00a5(X86 *RECOMP_CTX c) {
    {   /* 005b00a5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b00a7u; recomp_jump(c, 0x5b015au); return; }  /* 005b00a7 JNE 0x5b015a */
    c->eip = 0x5b00a7u; recomp_jump(c, 0x5b00adu); return;
}
__attribute__((noinline)) void fn_005b00ad(X86 *RECOMP_CTX c) {
    {   /* 005b00ad PUSH 0x40a */
        uint32_t v_ = 0x40au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b00b2 CALL 0x56f700 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b00b7u);
        recomp_call(c, 0x56f700u);
    }
    c->eip = 0x5b00b2u; recomp_jump(c, 0x5b00b7u); return;
}
__attribute__((noinline)) void fn_005b00b7(X86 *RECOMP_CTX c) {
    {   /* 005b00b7 ADD ESP,0x4 */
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
    {   /* 005b00ba TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b00bcu; recomp_jump(c, 0x5b015au); return; }  /* 005b00bc JE 0x5b015a */
    c->eip = 0x5b00bcu; recomp_jump(c, 0x5b00c2u); return;
}
__attribute__((noinline)) void fn_005b00c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b00c2 MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[0] = rd32(0xad51d4u);  /* 005b00c8 MOV EAX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005b00cd MOV EDX,dword ptr [ECX] */
    {   /* 005b00cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b00d0 CALL dword ptr [EDX + 0x224] */
        uint32_t t_ = rd32((c->r[2] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b00d6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b00d0u; recomp_jump(c, 0x5b00d6u); return;
}
__attribute__((noinline)) void fn_005b00d6(X86 *RECOMP_CTX c) {
    {   /* 005b00d6 CMP EAX,0x64 */
        uint32_t a_ = c->r[0], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5b00d9u; recomp_jump(c, 0x5b00e1u); return; }  /* 005b00d9 JL 0x5b00e1 */
    c->eip = 0x5b00d9u; recomp_jump(c, 0x5b00dbu); return;
}
__attribute__((noinline)) void fn_005b00db(X86 *RECOMP_CTX c) {
    {   /* 005b00db CMP dword ptr [ESI + 0x28],0x2 */
        uint32_t ad_ = (c->r[6] + 0x28u);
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
    if (!c->eflags_zf) { c->eip = 0x5b00dfu; recomp_jump(c, 0x5b015au); return; }  /* 005b00df JNE 0x5b015a */
    c->eip = 0x5b00dfu; recomp_jump(c, 0x5b00e1u); return;
}
__attribute__((noinline)) void fn_005b00e1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b00e1 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005b00e7 MOV EDX,dword ptr [ECX] */
    {   /* 005b00e9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b00ea PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0xd8u));  /* 005b00eb MOV EDI,dword ptr [ESI + 0xd8] */
    {   /* 005b00f1 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[7];  /* 005b00f3 MOV EBX,EDI */
    {   /* 005b00f5 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b00fbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b00f5u; recomp_jump(c, 0x5b00fbu); return;
}
__attribute__((noinline)) void fn_005b00fb(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 005b00fb MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 005b00ff FILD dword ptr [ESP + 0xc] */
    c->r[0] = rd32(c->r[7]);  /* 005b0103 MOV EAX,dword ptr [EDI] */
    {   /* 005b0105 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b0107 MOV ECX,EDI */
    {   /* 005b0109 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b010d CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b0113u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b010du; recomp_jump(c, 0x5b0113u); return;
}
__attribute__((noinline)) void fn_005b0113(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 005b0113 MOV EDX,dword ptr [EBX] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 005b0115 MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 005b0119 FILD dword ptr [ESP + 0xc] */
    c->r[0] = rd32(0xad51d4u);  /* 005b011d MOV EAX,dword ptr [0xad51d4] */
    {   /* 005b0122 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005b0123 MOV ECX,EBX */
    {   /* 005b0125 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005b0129 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005b012f FIADD dword ptr [0xadf530] */
        double v_ = (double)(int32_t)rd32(0xadf530u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005b0135 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b0139 CALL dword ptr [EDX + 0x224] */
        uint32_t t_ = rd32((c->r[2] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b013fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b0139u; recomp_jump(c, 0x5b013fu); return;
}
__attribute__((noinline)) void fn_005b013f(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005b013f MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005b0143 FILD dword ptr [ESP + 0x10] */
    {   /* 005b0147 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b0148 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005b0149 FCOMP float ptr [ESP + 0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005b014d FNSTSW AX */
    {   /* 005b014f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b0152u; recomp_jump(c, 0x5b0161u); return; }  /* 005b0152 JNE 0x5b0161 */
    c->eip = 0x5b0152u; recomp_jump(c, 0x5b0154u); return;
}
__attribute__((noinline)) void fn_005b0154(X86 *RECOMP_CTX c) {
    {   /* 005b0154 CMP dword ptr [ESI + 0x28],0x2 */
        uint32_t ad_ = (c->r[6] + 0x28u);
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
    if (c->eflags_zf) { c->eip = 0x5b0158u; recomp_jump(c, 0x5b0161u); return; }  /* 005b0158 JE 0x5b0161 */
    c->eip = 0x5b0158u; recomp_jump(c, 0x5b015au); return;
}
__attribute__((noinline)) void fn_005b015a(X86 *RECOMP_CTX c) {
    {   /* 005b015a XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b015c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005b015d ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b0160 RET */
}
__attribute__((noinline)) void fn_005b0161(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005b0161 MOV AL,0x1 */
    {   /* 005b0163 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005b0164 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b0167 RET */
}
__attribute__((noinline)) void fn_005b0170(X86 *RECOMP_CTX c) {
    {   /* 005b0170 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005b0171 MOV ESI,ECX */
    {   /* 005b0173 CALL 0x5af7e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0178u);
        recomp_call(c, 0x5af7e0u);
    }
    c->eip = 0x5b0173u; recomp_jump(c, 0x5b0178u); return;
}
__attribute__((noinline)) void fn_005b0178(X86 *RECOMP_CTX c) {
    {   /* 005b0178 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b017du; recomp_jump(c, 0x5b0188u); return; }  /* 005b017d JE 0x5b0188 */
    c->eip = 0x5b017du; recomp_jump(c, 0x5b017fu); return;
}
__attribute__((noinline)) void fn_005b017f(X86 *RECOMP_CTX c) {
    {   /* 005b017f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0180 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0185u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5b0180u; recomp_jump(c, 0x5b0185u); return;
}
__attribute__((noinline)) void fn_005b0185(X86 *RECOMP_CTX c) {
    {   /* 005b0185 ADD ESP,0x4 */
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
    c->eip = 0x5b0185u; recomp_jump(c, 0x5b0188u); return;
}
__attribute__((noinline)) void fn_005b0188(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005b0188 MOV EAX,ESI */
    {   /* 005b018a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005b018b RET 0x4 */
}
__attribute__((noinline)) void fn_005b0190(X86 *RECOMP_CTX c) {
    {   /* 005b0190 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 005b0191 MOV EBX,ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005b0193 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 005b0197 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b0199 CMP ECX,0x6 */
        uint32_t a_ = c->r[1], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b019c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5b019du; recomp_jump(c, 0x5b0267u); return; }  /* 005b019d JA 0x5b0267 */
    c->eip = 0x5b019du; recomp_jump(c, 0x5b01a3u); return;
}
__attribute__((noinline)) void fn_005b01a3(X86 *RECOMP_CTX c) {
    {   /* 005b01a3 JMP dword ptr [ECX*0x4 + 0x5b0318] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x5b0318u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005b01aa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005b01aa MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005b01ae CMP ECX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5b01b1u; recomp_jump(c, 0x5b01bau); return; }  /* 005b01b1 JNE 0x5b01ba */
    c->eip = 0x5b01b1u; recomp_jump(c, 0x5b01b3u); return;
}
__attribute__((noinline)) void fn_005b01b3(X86 *RECOMP_CTX c) {
    {   /* 005b01b3 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b01b5u; recomp_jump(c, 0x5b025du); return;  /* 005b01b5 JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b01ba(X86 *RECOMP_CTX c) {
    {   /* 005b01ba CMP ECX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x5b01bdu; recomp_jump(c, 0x5b01c6u); return; }  /* 005b01bd JNE 0x5b01c6 */
    c->eip = 0x5b01bdu; recomp_jump(c, 0x5b01bfu); return;
}
__attribute__((noinline)) void fn_005b01bf(X86 *RECOMP_CTX c) {
    {   /* 005b01bf PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b01c1u; recomp_jump(c, 0x5b025du); return;  /* 005b01c1 JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b01c6(X86 *RECOMP_CTX c) {
    {   /* 005b01c6 CMP ECX,0x3 */
        uint32_t a_ = c->r[1], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b01c9u; recomp_jump(c, 0x5b01d2u); return; }  /* 005b01c9 JNE 0x5b01d2 */
    c->eip = 0x5b01c9u; recomp_jump(c, 0x5b01cbu); return;
}
__attribute__((noinline)) void fn_005b01cb(X86 *RECOMP_CTX c) {
    {   /* 005b01cb PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b01cdu; recomp_jump(c, 0x5b025du); return;  /* 005b01cd JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b01d2(X86 *RECOMP_CTX c) {
    {   /* 005b01d2 CMP ECX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5b01d5u; recomp_jump(c, 0x5b0267u); return; }  /* 005b01d5 JNE 0x5b0267 */
    c->eip = 0x5b01d5u; recomp_jump(c, 0x5b01dbu); return;
}
__attribute__((noinline)) void fn_005b01db(X86 *RECOMP_CTX c) {
    {   /* 005b01db PUSH 0x16 */
        uint32_t v_ = 0x16u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b01ddu; recomp_jump(c, 0x5b025du); return;  /* 005b01dd JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b01df(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005b01df MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005b01e3 CMP ECX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5b01e6u; recomp_jump(c, 0x5b01ecu); return; }  /* 005b01e6 JNE 0x5b01ec */
    c->eip = 0x5b01e6u; recomp_jump(c, 0x5b01e8u); return;
}
__attribute__((noinline)) void fn_005b01e8(X86 *RECOMP_CTX c) {
    {   /* 005b01e8 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b01eau; recomp_jump(c, 0x5b025du); return;  /* 005b01ea JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b01ec(X86 *RECOMP_CTX c) {
    {   /* 005b01ec CMP ECX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x5b01efu; recomp_jump(c, 0x5b01f5u); return; }  /* 005b01ef JNE 0x5b01f5 */
    c->eip = 0x5b01efu; recomp_jump(c, 0x5b01f1u); return;
}
__attribute__((noinline)) void fn_005b01f1(X86 *RECOMP_CTX c) {
    {   /* 005b01f1 PUSH 0x21 */
        uint32_t v_ = 0x21u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b01f3u; recomp_jump(c, 0x5b025du); return;  /* 005b01f3 JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b01f5(X86 *RECOMP_CTX c) {
    {   /* 005b01f5 CMP ECX,0x3 */
        uint32_t a_ = c->r[1], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b01f8u; recomp_jump(c, 0x5b01feu); return; }  /* 005b01f8 JNE 0x5b01fe */
    c->eip = 0x5b01f8u; recomp_jump(c, 0x5b01fau); return;
}
__attribute__((noinline)) void fn_005b01fa(X86 *RECOMP_CTX c) {
    {   /* 005b01fa PUSH 0x23 */
        uint32_t v_ = 0x23u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b01fcu; recomp_jump(c, 0x5b025du); return;  /* 005b01fc JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b01fe(X86 *RECOMP_CTX c) {
    {   /* 005b01fe CMP ECX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5b0201u; recomp_jump(c, 0x5b0267u); return; }  /* 005b0201 JNE 0x5b0267 */
    c->eip = 0x5b0201u; recomp_jump(c, 0x5b0203u); return;
}
__attribute__((noinline)) void fn_005b0203(X86 *RECOMP_CTX c) {
    {   /* 005b0203 PUSH 0x22 */
        uint32_t v_ = 0x22u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b0205u; recomp_jump(c, 0x5b025du); return;  /* 005b0205 JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b0207(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005b0207 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005b020b CMP ECX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5b020eu; recomp_jump(c, 0x5b0214u); return; }  /* 005b020e JNE 0x5b0214 */
    c->eip = 0x5b020eu; recomp_jump(c, 0x5b0210u); return;
}
__attribute__((noinline)) void fn_005b0210(X86 *RECOMP_CTX c) {
    {   /* 005b0210 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b0212u; recomp_jump(c, 0x5b025du); return;  /* 005b0212 JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b0214(X86 *RECOMP_CTX c) {
    {   /* 005b0214 CMP ECX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x5b0217u; recomp_jump(c, 0x5b021du); return; }  /* 005b0217 JNE 0x5b021d */
    c->eip = 0x5b0217u; recomp_jump(c, 0x5b0219u); return;
}
__attribute__((noinline)) void fn_005b0219(X86 *RECOMP_CTX c) {
    {   /* 005b0219 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b021bu; recomp_jump(c, 0x5b025du); return;  /* 005b021b JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b021d(X86 *RECOMP_CTX c) {
    {   /* 005b021d CMP ECX,0x3 */
        uint32_t a_ = c->r[1], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b0220u; recomp_jump(c, 0x5b0226u); return; }  /* 005b0220 JNE 0x5b0226 */
    c->eip = 0x5b0220u; recomp_jump(c, 0x5b0222u); return;
}
__attribute__((noinline)) void fn_005b0222(X86 *RECOMP_CTX c) {
    {   /* 005b0222 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b0224u; recomp_jump(c, 0x5b025du); return;  /* 005b0224 JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b0226(X86 *RECOMP_CTX c) {
    {   /* 005b0226 CMP ECX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5b0229u; recomp_jump(c, 0x5b0267u); return; }  /* 005b0229 JNE 0x5b0267 */
    c->eip = 0x5b0229u; recomp_jump(c, 0x5b022bu); return;
}
__attribute__((noinline)) void fn_005b022b(X86 *RECOMP_CTX c) {
    {   /* 005b022b PUSH 0x1a */
        uint32_t v_ = 0x1au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b022du; recomp_jump(c, 0x5b025du); return;  /* 005b022d JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b022f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005b022f MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005b0233 CMP ECX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5b0236u; recomp_jump(c, 0x5b023cu); return; }  /* 005b0236 JNE 0x5b023c */
    c->eip = 0x5b0236u; recomp_jump(c, 0x5b0238u); return;
}
__attribute__((noinline)) void fn_005b0238(X86 *RECOMP_CTX c) {
    {   /* 005b0238 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b023au; recomp_jump(c, 0x5b025du); return;  /* 005b023a JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b023c(X86 *RECOMP_CTX c) {
    {   /* 005b023c CMP ECX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x5b023fu; recomp_jump(c, 0x5b0245u); return; }  /* 005b023f JNE 0x5b0245 */
    c->eip = 0x5b023fu; recomp_jump(c, 0x5b0241u); return;
}
__attribute__((noinline)) void fn_005b0241(X86 *RECOMP_CTX c) {
    {   /* 005b0241 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b0243u; recomp_jump(c, 0x5b025du); return;  /* 005b0243 JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b0245(X86 *RECOMP_CTX c) {
    {   /* 005b0245 CMP ECX,0x3 */
        uint32_t a_ = c->r[1], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b0248u; recomp_jump(c, 0x5b024eu); return; }  /* 005b0248 JNE 0x5b024e */
    c->eip = 0x5b0248u; recomp_jump(c, 0x5b024au); return;
}
__attribute__((noinline)) void fn_005b024a(X86 *RECOMP_CTX c) {
    {   /* 005b024a PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b024cu; recomp_jump(c, 0x5b025du); return;  /* 005b024c JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b024e(X86 *RECOMP_CTX c) {
    {   /* 005b024e CMP ECX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5b0251u; recomp_jump(c, 0x5b0267u); return; }  /* 005b0251 JNE 0x5b0267 */
    c->eip = 0x5b0251u; recomp_jump(c, 0x5b0253u); return;
}
__attribute__((noinline)) void fn_005b0253(X86 *RECOMP_CTX c) {
    {   /* 005b0253 PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b0255u; recomp_jump(c, 0x5b025du); return;  /* 005b0255 JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b0257(X86 *RECOMP_CTX c) {
    {   /* 005b0257 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b0259u; recomp_jump(c, 0x5b025du); return;  /* 005b0259 JMP 0x5b025d */
}
__attribute__((noinline)) void fn_005b025b(X86 *RECOMP_CTX c) {
    {   /* 005b025b PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b025bu; recomp_jump(c, 0x5b025du); return;
}
__attribute__((noinline)) void fn_005b025d(X86 *RECOMP_CTX c) {
    {   /* 005b025d PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b025f CALL 0x523c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0264u);
        recomp_call(c, 0x523c90u);
    }
    c->eip = 0x5b025fu; recomp_jump(c, 0x5b0264u); return;
}
__attribute__((noinline)) void fn_005b0264(X86 *RECOMP_CTX c) {
    {   /* 005b0264 ADD ESP,0x8 */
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
    c->eip = 0x5b0264u; recomp_jump(c, 0x5b0267u); return;
}
__attribute__((noinline)) void fn_005b0267(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b0267 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32((c->r[3] + 0xd8u));  /* 005b026d MOV EDX,dword ptr [EBX + 0xd8] */
    {   /* 005b0273 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0275 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0277 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0278 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b0279 MOV ECX,EAX */
    {   /* 005b027b CALL 0x524710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0280u);
        recomp_call(c, 0x524710u);
    }
    c->eip = 0x5b027bu; recomp_jump(c, 0x5b0280u); return;
}
__attribute__((noinline)) void fn_005b0280(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005b0280 MOV EDI,EAX */
    {   /* 005b0282 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b0284u; recomp_jump(c, 0x5b0313u); return; }  /* 005b0284 JE 0x5b0313 */
    c->eip = 0x5b0284u; recomp_jump(c, 0x5b028au); return;
}
__attribute__((noinline)) void fn_005b028a(X86 *RECOMP_CTX c) {
    {   /* 005b028a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b028b MOV ECX,EDI */
    {   /* 005b028d CALL 0x69e850 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0292u);
        recomp_call(c, 0x69e850u);
    }
    c->eip = 0x5b028du; recomp_jump(c, 0x5b0292u); return;
}
__attribute__((noinline)) void fn_005b0292(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005b0292 MOV ECX,EDI */
    {   /* 005b0294 CALL 0x69e1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0299u);
        recomp_call(c, 0x69e1a0u);
    }
    c->eip = 0x5b0294u; recomp_jump(c, 0x5b0299u); return;
}
__attribute__((noinline)) void fn_005b0299(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005b0299 MOV ESI,EAX */
    {   /* 005b029b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b029du; recomp_jump(c, 0x5b0302u); return; }  /* 005b029d JE 0x5b0302 */
    c->eip = 0x5b029du; recomp_jump(c, 0x5b029fu); return;
}
__attribute__((noinline)) void fn_005b029f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0xd8u));  /* 005b029f MOV ECX,dword ptr [EBX + 0xd8] */
    {   /* 005b02a5 CALL 0x5d5990 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b02aau);
        recomp_call(c, 0x5d5990u);
    }
    c->eip = 0x5b02a5u; recomp_jump(c, 0x5b02aau); return;
}
__attribute__((noinline)) void fn_005b02aa(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0x1dbu), (uint8_t)(0x0u));  /* 005b02aa MOV byte ptr [EAX + 0x1db],0x0 */
    c->r[0] = rd32((c->r[3] + 0xd8u));  /* 005b02b1 MOV EAX,dword ptr [EBX + 0xd8] */
    wr32((c->r[0] + 0x70u), (uint32_t)(0x7u));  /* 005b02b7 MOV dword ptr [EAX + 0x70],0x7 */
    c->r[1] = rd32((c->r[3] + 0xd8u));  /* 005b02be MOV ECX,dword ptr [EBX + 0xd8] */
    c->r[0] = rd32(0xad7ee4u);  /* 005b02c4 MOV EAX,dword ptr [0xad7ee4] */
    c->r[2] = rd32(c->r[1]);  /* 005b02c9 MOV EDX,dword ptr [ECX] */
    {   /* 005b02cb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b02cc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b02cd CALL dword ptr [EDX + 0x304] */
        uint32_t t_ = rd32((c->r[2] + 0x304u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b02d3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b02cdu; recomp_jump(c, 0x5b02d3u); return;
}
__attribute__((noinline)) void fn_005b02d3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae14a8u)) & 0xffu);  /* 005b02d3 MOV AL,byte ptr [0xae14a8] */
    {   /* 005b02d8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b02dau; recomp_jump(c, 0x5b0302u); return; }  /* 005b02da JE 0x5b0302 */
    c->eip = 0x5b02dau; recomp_jump(c, 0x5b02dcu); return;
}
__attribute__((noinline)) void fn_005b02dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0xd8u));  /* 005b02dc MOV ECX,dword ptr [EBX + 0xd8] */
    c->r[1] = rd32((c->r[1] + 0x58u));  /* 005b02e2 MOV ECX,dword ptr [ECX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005b02e5 MOV EDX,dword ptr [ECX] */
    c->r[6] = rd32(c->r[6]);  /* 005b02e7 MOV ESI,dword ptr [ESI] */
    {   /* 005b02e9 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b02ee PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b02f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b02f2 CALL dword ptr [EDX + 0x338] */
        uint32_t t_ = rd32((c->r[2] + 0x338u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b02f8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b02f2u; recomp_jump(c, 0x5b02f8u); return;
}
__attribute__((noinline)) void fn_005b02f8(X86 *RECOMP_CTX c) {
    {   /* 005b02f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b02f9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b02fa CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b02ffu);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x5b02fau; recomp_jump(c, 0x5b02ffu); return;
}
__attribute__((noinline)) void fn_005b02ff(X86 *RECOMP_CTX c) {
    {   /* 005b02ff ADD ESP,0x10 */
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
    c->eip = 0x5b02ffu; recomp_jump(c, 0x5b0302u); return;
}
__attribute__((noinline)) void fn_005b0302(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005b0302 MOV ECX,EDI */
    {   /* 005b0304 CALL 0x69ee80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0309u);
        recomp_call(c, 0x69ee80u);
    }
    c->eip = 0x5b0304u; recomp_jump(c, 0x5b0309u); return;
}
__attribute__((noinline)) void fn_005b0309(X86 *RECOMP_CTX c) {
    {   /* 005b0309 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b030a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b030fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5b030au; recomp_jump(c, 0x5b030fu); return;
}
__attribute__((noinline)) void fn_005b030f(X86 *RECOMP_CTX c) {
    {   /* 005b030f ADD ESP,0x4 */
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
    {   /* 005b0312 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5b0312u; recomp_jump(c, 0x5b0313u); return;
}
__attribute__((noinline)) void fn_005b0313(X86 *RECOMP_CTX c) {
    {   /* 005b0313 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b0314 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b0315 RET 0x8 */
}
__attribute__((noinline)) void fn_005b0340(X86 *RECOMP_CTX c) {
    {   /* 005b0340 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005b0342 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005b0348 PUSH 0x982d28 */
        uint32_t v_ = 0x982d28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b034d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005b034e MOV dword ptr FS:[0x0],ESP */
    {   /* 005b0355 SUB ESP,0x20 */
        uint32_t a_ = c->r[4], b_ = 0x20u;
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
    {   /* 005b0358 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0359 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b035a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b035b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b035c PUSH 0x40a */
        uint32_t v_ = 0x40au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005b0361 MOV ESI,ECX */
    {   /* 005b0363 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0368u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5b0363u; recomp_jump(c, 0x5b0368u); return;
}
__attribute__((noinline)) void fn_005b0368(X86 *RECOMP_CTX c) {
    {   /* 005b0368 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b036a ADD ESP,0x4 */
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
    {   /* 005b036d CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b036fu; recomp_jump(c, 0x5b07b2u); return; }  /* 005b036f JE 0x5b07b2 */
    c->eip = 0x5b036fu; recomp_jump(c, 0x5b0375u); return;
}
__attribute__((noinline)) void fn_005b0375(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005b0375 MOV ECX,EAX */
    {   /* 005b0377 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b037cu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5b0377u; recomp_jump(c, 0x5b037cu); return;
}
__attribute__((noinline)) void fn_005b037c(X86 *RECOMP_CTX c) {
    {   /* 005b037c PUSH 0x40a */
        uint32_t v_ = 0x40au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005b0381 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 005b0385 CALL 0x56f700 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b038au);
        recomp_call(c, 0x56f700u);
    }
    c->eip = 0x5b0385u; recomp_jump(c, 0x5b038au); return;
}
__attribute__((noinline)) void fn_005b038a(X86 *RECOMP_CTX c) {
    {   /* 005b038a ADD ESP,0x4 */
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
    {   /* 005b038d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b038fu; recomp_jump(c, 0x5b03aau); return; }  /* 005b038f JNE 0x5b03aa */
    c->eip = 0x5b038fu; recomp_jump(c, 0x5b0391u); return;
}
__attribute__((noinline)) void fn_005b0391(X86 *RECOMP_CTX c) {
    {   /* 005b0391 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0393 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0394 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0399u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5b0394u; recomp_jump(c, 0x5b0399u); return;
}
__attribute__((noinline)) void fn_005b0399(X86 *RECOMP_CTX c) {
    {   /* 005b0399 ADD ESP,0x8 */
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
    {   /* 005b039c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b039e PUSH 0xa25670 */
        uint32_t v_ = 0xa25670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b03a3 MOV ECX,EAX */
    {   /* 005b03a5 CALL 0x570cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b03aau);
        recomp_call(c, 0x570cc0u);
    }
    c->eip = 0x5b03a5u; recomp_jump(c, 0x5b03aau); return;
}
__attribute__((noinline)) void fn_005b03aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xd8u));  /* 005b03aa MOV EAX,dword ptr [ESI + 0xd8] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 005b03b0 MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005b03b3 MOV EDX,dword ptr [ECX] */
    {   /* 005b03b5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b03b6 CALL dword ptr [EDX + 0x338] */
        uint32_t t_ = rd32((c->r[2] + 0x338u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b03bcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b03b6u; recomp_jump(c, 0x5b03bcu); return;
}
__attribute__((noinline)) void fn_005b03bc(X86 *RECOMP_CTX c) {
    {   /* 005b03bc CMP EAX,EBX */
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
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 005b03be MOV byte ptr [ESP + 0x13],0x0 */
    if (c->eflags_zf) { c->eip = 0x5b03c3u; recomp_jump(c, 0x5b03d5u); return; }  /* 005b03c3 JE 0x5b03d5 */
    c->eip = 0x5b03c3u; recomp_jump(c, 0x5b03c5u); return;
}
__attribute__((noinline)) void fn_005b03c5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005b03c5 MOV ECX,EAX */
    {   /* 005b03c7 CALL 0x69df60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b03ccu);
        recomp_call(c, 0x69df60u);
    }
    c->eip = 0x5b03c7u; recomp_jump(c, 0x5b03ccu); return;
}
__attribute__((noinline)) void fn_005b03cc(X86 *RECOMP_CTX c) {
    {   /* 005b03cc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b03ceu; recomp_jump(c, 0x5b03d5u); return; }  /* 005b03ce JE 0x5b03d5 */
    c->eip = 0x5b03ceu; recomp_jump(c, 0x5b03d0u); return;
}
__attribute__((noinline)) void fn_005b03d0(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 005b03d0 MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x5b03d0u; recomp_jump(c, 0x5b03d5u); return;
}
__attribute__((noinline)) void fn_005b03d5(X86 *RECOMP_CTX c) {
    {   /* 005b03d5 CMP dword ptr [ESI + 0x28],0x2 */
        uint32_t ad_ = (c->r[6] + 0x28u);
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
    if (!c->eflags_zf) { c->eip = 0x5b03d9u; recomp_jump(c, 0x5b0781u); return; }  /* 005b03d9 JNE 0x5b0781 */
    c->eip = 0x5b03d9u; recomp_jump(c, 0x5b03dfu); return;
}
__attribute__((noinline)) void fn_005b03df(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b03df MOV ECX,ESI */
    {   /* 005b03e1 CALL 0x5b0070 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b03e6u);
        recomp_call(c, 0x5b0070u);
    }
    c->eip = 0x5b03e1u; recomp_jump(c, 0x5b03e6u); return;
}
__attribute__((noinline)) void fn_005b03e6(X86 *RECOMP_CTX c) {
    {   /* 005b03e6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b03e8u; recomp_jump(c, 0x5b0781u); return; }  /* 005b03e8 JE 0x5b0781 */
    c->eip = 0x5b03e8u; recomp_jump(c, 0x5b03eeu); return;
}
__attribute__((noinline)) void fn_005b03ee(X86 *RECOMP_CTX c) {
    {   /* 005b03ee XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x38u);  /* 005b03f0 LEA EAX,dword ptr [ESI + 0x38] */
    c->r[1] = 0x4u;  /* 005b03f3 MOV ECX,0x4 */
    c->eip = 0x5b03f3u; recomp_jump(c, 0x5b03f8u); return;
}
__attribute__((noinline)) void fn_005b03f8(X86 *RECOMP_CTX c) {
    {   /* 005b03f8 CMP byte ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b03fbu; recomp_jump(c, 0x5b03feu); return; }  /* 005b03fb JE 0x5b03fe */
    c->eip = 0x5b03fbu; recomp_jump(c, 0x5b03fdu); return;
}
__attribute__((noinline)) void fn_005b03fd(X86 *RECOMP_CTX c) {
    {   /* 005b03fd INC EDI */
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
    c->eip = 0x5b03fdu; recomp_jump(c, 0x5b03feu); return;
}
__attribute__((noinline)) void fn_005b03fe(X86 *RECOMP_CTX c) {
    {   /* 005b03fe ADD EAX,0x14 */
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
    {   /* 005b0401 DEC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b0402u; recomp_jump(c, 0x5b03f8u); return; }  /* 005b0402 JNE 0x5b03f8 */
    c->eip = 0x5b0402u; recomp_jump(c, 0x5b0404u); return;
}
__attribute__((noinline)) void fn_005b0404(X86 *RECOMP_CTX c) {
    {   /* 005b0404 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0406 CALL 0x5affb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b040bu);
        recomp_call(c, 0x5affb0u);
    }
    c->eip = 0x5b0406u; recomp_jump(c, 0x5b040bu); return;
}
__attribute__((noinline)) void fn_005b040b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b040b MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b0411 ADD ESP,0x4 */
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
    {   /* 005b0414 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0416 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b041bu);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5b0416u; recomp_jump(c, 0x5b041bu); return;
}
__attribute__((noinline)) void fn_005b041b(X86 *RECOMP_CTX c) {
    {   /* 005b041b CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x5b041eu; recomp_jump(c, 0x5b0432u); return; }  /* 005b041e JE 0x5b0432 */
    c->eip = 0x5b041eu; recomp_jump(c, 0x5b0420u); return;
}
__attribute__((noinline)) void fn_005b0420(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b0420 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b0426 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0428 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b042du);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5b0428u; recomp_jump(c, 0x5b042du); return;
}
__attribute__((noinline)) void fn_005b042d(X86 *RECOMP_CTX c) {
    {   /* 005b042d CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x5b0430u; recomp_jump(c, 0x5b0462u); return; }  /* 005b0430 JNE 0x5b0462 */
    c->eip = 0x5b0430u; recomp_jump(c, 0x5b0432u); return;
}
__attribute__((noinline)) void fn_005b0432(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b0432 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b0438 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b043a CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b043fu);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5b043au; recomp_jump(c, 0x5b043fu); return;
}
__attribute__((noinline)) void fn_005b043f(X86 *RECOMP_CTX c) {
    {   /* 005b043f CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x5b0442u; recomp_jump(c, 0x5b045au); return; }  /* 005b0442 JE 0x5b045a */
    c->eip = 0x5b0442u; recomp_jump(c, 0x5b0444u); return;
}
__attribute__((noinline)) void fn_005b0444(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b0444 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b044a PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b044c CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0451u);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5b044cu; recomp_jump(c, 0x5b0451u); return;
}
__attribute__((noinline)) void fn_005b0451(X86 *RECOMP_CTX c) {
    {   /* 005b0451 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x5b0454u; recomp_jump(c, 0x5b0543u); return; }  /* 005b0454 JNE 0x5b0543 */
    c->eip = 0x5b0454u; recomp_jump(c, 0x5b045au); return;
}
__attribute__((noinline)) void fn_005b045a(X86 *RECOMP_CTX c) {
    {   /* 005b045a CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b045cu; recomp_jump(c, 0x5b0543u); return; }  /* 005b045c JE 0x5b0543 */
    c->eip = 0x5b045cu; recomp_jump(c, 0x5b0462u); return;
}
__attribute__((noinline)) void fn_005b0462(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b0462 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b0468 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b046a CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b046fu);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5b046au; recomp_jump(c, 0x5b046fu); return;
}
__attribute__((noinline)) void fn_005b046f(X86 *RECOMP_CTX c) {
    {   /* 005b046f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b0471u; recomp_jump(c, 0x5b0494u); return; }  /* 005b0471 JE 0x5b0494 */
    c->eip = 0x5b0471u; recomp_jump(c, 0x5b0473u); return;
}
__attribute__((noinline)) void fn_005b0473(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b0473 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b0479 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b047b CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0480u);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5b047bu; recomp_jump(c, 0x5b0480u); return;
}
__attribute__((noinline)) void fn_005b0480(X86 *RECOMP_CTX c) {
    {   /* 005b0480 CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x5b0483u; recomp_jump(c, 0x5b0494u); return; }  /* 005b0483 JE 0x5b0494 */
    c->eip = 0x5b0483u; recomp_jump(c, 0x5b0485u); return;
}
__attribute__((noinline)) void fn_005b0485(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadf950u));  /* 005b0485 FLD float ptr [0xadf950] */
    {   /* 005b048b CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0490u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b048bu; recomp_jump(c, 0x5b0490u); return;
}
__attribute__((noinline)) void fn_005b0490(X86 *RECOMP_CTX c) {
    c->r[0] = shl32_f(c, c->r[0], 0x1u);  /* 005b0490 SHL EAX,0x1 */
    c->eip = 0x5b0492u; recomp_jump(c, 0x5b049fu); return;  /* 005b0492 JMP 0x5b049f */
}
__attribute__((noinline)) void fn_005b0494(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadf950u));  /* 005b0494 FLD float ptr [0xadf950] */
    {   /* 005b049a CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b049fu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b049au; recomp_jump(c, 0x5b049fu); return;
}
__attribute__((noinline)) void fn_005b049f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7ee8u);  /* 005b049f MOV ECX,dword ptr [0xad7ee8] */
    {   /* 005b04a5 SUB ECX,dword ptr [ESI + 0x80] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[6] + 0x80u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b04ab CMP ECX,EAX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x5b04adu; recomp_jump(c, 0x5b0543u); return; }  /* 005b04ad JBE 0x5b0543 */
    c->eip = 0x5b04adu; recomp_jump(c, 0x5b04b3u); return;
}
__attribute__((noinline)) void fn_005b04b3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 005b04b3 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 005b04b7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b04b9u; recomp_jump(c, 0x5b0543u); return; }  /* 005b04b9 JNE 0x5b0543 */
    c->eip = 0x5b04b9u; recomp_jump(c, 0x5b04bfu); return;
}
__attribute__((noinline)) void fn_005b04bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b04bf MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[0] = rd32(0xad51d4u);  /* 005b04c5 MOV EAX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005b04ca MOV EDX,dword ptr [ECX] */
    {   /* 005b04cc PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b04d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b04d2 CALL dword ptr [EDX + 0x374] */
        uint32_t t_ = rd32((c->r[2] + 0x374u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b04d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b04d2u; recomp_jump(c, 0x5b04d8u); return;
}
__attribute__((noinline)) void fn_005b04d8(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 005b04d8 MOV dword ptr [ESP + 0x14],EBX */
    wr16((c->r[4] + 0x18u), (uint16_t)((uint16_t)c->r[3]));  /* 005b04dc MOV word ptr [ESP + 0x18],BX */
    wr16((c->r[4] + 0x1au), (uint16_t)((uint16_t)c->r[3]));  /* 005b04e1 MOV word ptr [ESP + 0x1a],BX */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b04e6 MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[0] = rd32(0xad51d4u);  /* 005b04ec MOV EAX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005b04f1 MOV EDX,dword ptr [ECX] */
    {   /* 005b04f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[3]));  /* 005b04f4 MOV dword ptr [ESP + 0x3c],EBX */
    {   /* 005b04f8 CALL dword ptr [EDX + 0x224] */
        uint32_t t_ = rd32((c->r[2] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b04feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b04f8u; recomp_jump(c, 0x5b04feu); return;
}
__attribute__((noinline)) void fn_005b04fe(X86 *RECOMP_CTX c) {
    {   /* 005b04fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 005b04ff LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 005b0503 PUSH 0x9ec034 */
        uint32_t v_ = 0x9ec034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0508 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0509 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b050eu);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5b0509u; recomp_jump(c, 0x5b050eu); return;
}
__attribute__((noinline)) void fn_005b050e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 005b050e MOV EDI,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[6] + 0xccu));  /* 005b0512 MOV ECX,dword ptr [ESI + 0xcc] */
    {   /* 005b0518 ADD ESP,0xc */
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
    {   /* 005b051b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b051c PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0521 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0526u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b0521u; recomp_jump(c, 0x5b0526u); return;
}
__attribute__((noinline)) void fn_005b0526(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad7ee8u);  /* 005b0526 MOV EDX,dword ptr [0xad7ee8] */
    {   /* 005b052c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x80u), (uint32_t)(c->r[2]));  /* 005b052d MOV dword ptr [ESI + 0x80],EDX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0xffffffffu));  /* 005b0533 MOV dword ptr [ESP + 0x3c],0xffffffff */
    {   /* 005b053b CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0540u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5b053bu; recomp_jump(c, 0x5b0540u); return;
}
__attribute__((noinline)) void fn_005b0540(X86 *RECOMP_CTX c) {
    {   /* 005b0540 ADD ESP,0x4 */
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
    c->eip = 0x5b0540u; recomp_jump(c, 0x5b0543u); return;
}
__attribute__((noinline)) void fn_005b0543(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x3cu);  /* 005b0543 LEA EDI,dword ptr [ESI + 0x3c] */
    c->r[5] = 0x4u;  /* 005b0546 MOV EBP,0x4 */
    c->eip = 0x5b054bu; recomp_jump(c, 0x5b0550u); return;  /* 005b054b JMP 0x5b0550 */
}
__attribute__((noinline)) void fn_005b0550(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0xfffffffcu))) & 0xffu);  /* 005b0550 MOV AL,byte ptr [EDI + -0x4] */
    {   /* 005b0553 NEG AL */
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
    {   /* 005b0555 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[7]);  /* 005b0556 MOV ECX,dword ptr [EDI] */
    {   /* 005b0558 SBB EAX,EAX */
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
    {   /* 005b055a AND EAX,0xff */
        uint32_t r_ = (c->r[0] & 0xffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005b055f MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 005b0563 FILD dword ptr [ESP + 0x18] */
    {   /* 005b0567 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b056a PUSH 0xfa7 */
        uint32_t v_ = 0xfa7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b056f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0574u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b056fu; recomp_jump(c, 0x5b0574u); return;
}
__attribute__((noinline)) void fn_005b0574(X86 *RECOMP_CTX c) {
    {   /* 005b0574 ADD EDI,0x14 */
        uint32_t a_ = c->r[7], b_ = 0x14u;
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
    {   /* 005b0577 DEC EBP */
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
    if (!c->eflags_zf) { c->eip = 0x5b0578u; recomp_jump(c, 0x5b0550u); return; }  /* 005b0578 JNE 0x5b0550 */
    c->eip = 0x5b0578u; recomp_jump(c, 0x5b057au); return;
}
__attribute__((noinline)) void fn_005b057a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 005b057a MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 005b057e CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b0580u; recomp_jump(c, 0x5b075cu); return; }  /* 005b0580 JE 0x5b075c */
    c->eip = 0x5b0580u; recomp_jump(c, 0x5b0586u); return;
}
__attribute__((noinline)) void fn_005b0586(X86 *RECOMP_CTX c) {
    {   /* 005b0586 CMP dword ptr [EAX + 0x24],0x1 */
        uint32_t ad_ = (c->r[0] + 0x24u);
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
    if (!c->eflags_zf) { c->eip = 0x5b058au; recomp_jump(c, 0x5b075cu); return; }  /* 005b058a JNE 0x5b075c */
    c->eip = 0x5b058au; recomp_jump(c, 0x5b0590u); return;
}
__attribute__((noinline)) void fn_005b0590(X86 *RECOMP_CTX c) {
    {   /* 005b0590 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0592 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0593 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0598u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5b0593u; recomp_jump(c, 0x5b0598u); return;
}
__attribute__((noinline)) void fn_005b0598(X86 *RECOMP_CTX c) {
    {   /* 005b0598 ADD ESP,0x8 */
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
    c->r[7] = c->r[0];  /* 005b059b MOV EDI,EAX */
    {   /* 005b059d CALL 0x570b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b05a2u);
        recomp_call(c, 0x570b20u);
    }
    c->eip = 0x5b059du; recomp_jump(c, 0x5b05a2u); return;
}
__attribute__((noinline)) void fn_005b05a2(X86 *RECOMP_CTX c) {
    {   /* 005b05a2 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005b05a8 FADD float ptr [EDI + 0x20] */
        double v_ = (double)rdf32((c->r[7] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005b05ab CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b05b0u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b05abu; recomp_jump(c, 0x5b05b0u); return;
}
__attribute__((noinline)) void fn_005b05b0(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 005b05b0 MOV dword ptr [ESP + 0x20],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 005b05b4 FILD dword ptr [ESP + 0x20] */
    {   /* 005b05b8 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b05bc CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b05c1u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5b05bcu; recomp_jump(c, 0x5b05c1u); return;
}
__attribute__((noinline)) void fn_005b05c1(X86 *RECOMP_CTX c) {
    {   /* 005b05c1 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b05c5 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b05cau);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5b05c5u; recomp_jump(c, 0x5b05cau); return;
}
__attribute__((noinline)) void fn_005b05ca(X86 *RECOMP_CTX c) {
    {   /* 005b05ca FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005b05d0 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005b05d3 FSUBR float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005b05d7 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b05dcu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b05d7u; recomp_jump(c, 0x5b05dcu); return;
}
__attribute__((noinline)) void fn_005b05dc(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 005b05dc MOV dword ptr [ESP + 0x20],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 005b05e0 FILD dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 005b05e4 MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 005b05ec FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[6] + 0xe4u)));  /* 005b05f0 FILD dword ptr [ESI + 0xe4] */
    fpush_int(c, (int32_t)rd32((c->r[6] + 0xe0u)));  /* 005b05f6 FILD dword ptr [ESI + 0xe0] */
    {   /* 005b05fc FSUB float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005b0600 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b0604 FSUB float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 005b0608 FLD ST0 */
    {   /* 005b060a FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 005b0614 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 005b0616 FSQRT */
    fpush_int(c, (int32_t)rd32((c->r[6] + 0xdcu)));  /* 005b0618 FILD dword ptr [ESI + 0xdc] */
    fpush_st(c, 1);  /* 005b061e FLD ST1 */
    {   /* 005b0620 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005b0622 FNSTSW AX */
    {   /* 005b0624 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5b0627u; recomp_jump(c, 0x5b0679u); return; }  /* 005b0627 JP 0x5b0679 */
    c->eip = 0x5b0627u; recomp_jump(c, 0x5b0629u); return;
}
__attribute__((noinline)) void fn_005b0629(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[6] + 0xe8u)));  /* 005b0629 FILD dword ptr [ESI + 0xe8] */
    fxch(c, 1);  /* 005b062f FXCH ST0,ST1 */
    {   /* 005b0631 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005b0633 FNSTSW AX */
    {   /* 005b0635 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b0638u; recomp_jump(c, 0x5b067bu); return; }  /* 005b0638 JNE 0x5b067b */
    c->eip = 0x5b0638u; recomp_jump(c, 0x5b063au); return;
}
__attribute__((noinline)) void fn_005b063a(X86 *RECOMP_CTX c) {
    {   /* 005b063a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b063c PUSH 0xa29800 */
        uint32_t v_ = 0xa29800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b0641 MOV ECX,EDI */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005b0643 MOV BL,0x1 */
    {   /* 005b0645 CALL 0x570cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b064au);
        recomp_call(c, 0x570cc0u);
    }
    c->eip = 0x5b0645u; recomp_jump(c, 0x5b064au); return;
}
__attribute__((noinline)) void fn_005b064a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 005b064a MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005b064e MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 005b0652 SUB ESP,0xc */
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
    c->r[1] = c->r[4];  /* 005b0655 MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 005b0657 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 005b0659 MOV EDX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 005b065d MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 005b0660 MOV dword ptr [ECX + 0x8],EDX */
    c->r[1] = c->r[6];  /* 005b0663 MOV ECX,ESI */
    {   /* 005b0665 CALL 0x5afc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b066au);
        recomp_call(c, 0x5afc60u);
    }
    c->eip = 0x5b0665u; recomp_jump(c, 0x5b066au); return;
}
__attribute__((noinline)) void fn_005b066a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b066a MOV ECX,ESI */
    wr32((c->r[6] + 0x84u), (uint32_t)(c->r[0]));  /* 005b066c MOV dword ptr [ESI + 0x84],EAX */
    {   /* 005b0672 CALL 0x5afd60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0677u);
        recomp_call(c, 0x5afd60u);
    }
    c->eip = 0x5b0672u; recomp_jump(c, 0x5b0677u); return;
}
__attribute__((noinline)) void fn_005b0677(X86 *RECOMP_CTX c) {
    c->eip = 0x5b0677u; recomp_jump(c, 0x5b068bu); return;  /* 005b0677 JMP 0x5b068b */
}
__attribute__((noinline)) void fn_005b0679(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 005b0679 FSTP ST0 */
    c->eip = 0x5b0679u; recomp_jump(c, 0x5b067bu); return;
}
__attribute__((noinline)) void fn_005b067b(X86 *RECOMP_CTX c) {
    {   /* 005b067b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b067d PUSH 0xa25670 */
        uint32_t v_ = 0xa25670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b0682 MOV ECX,EDI */
    {   /* 005b0684 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b0686 CALL 0x570cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b068bu);
        recomp_call(c, 0x570cc0u);
    }
    c->eip = 0x5b0686u; recomp_jump(c, 0x5b068bu); return;
}
__attribute__((noinline)) void fn_005b068b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 005b068b MOV AL,byte ptr [ESP + 0x13] */
    {   /* 005b068f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b0691u; recomp_jump(c, 0x5b072eu); return; }  /* 005b0691 JNE 0x5b072e */
    c->eip = 0x5b0691u; recomp_jump(c, 0x5b0697u); return;
}
__attribute__((noinline)) void fn_005b0697(X86 *RECOMP_CTX c) {
    {   /* 005b0697 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b0699u; recomp_jump(c, 0x5b072eu); return; }  /* 005b0699 JE 0x5b072e */
    c->eip = 0x5b0699u; recomp_jump(c, 0x5b069fu); return;
}
__attribute__((noinline)) void fn_005b069f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 005b069f MOV EAX,dword ptr [ESI + 0x84] */
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 005b06a5 LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = rd32((c->r[6] + c->r[0] * 4u + 0x2cu));  /* 005b06a8 MOV EAX,dword ptr [ESI + EAX*0x4 + 0x2c] */
    {   /* 005b06ac DEC EAX */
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
    {   /* 005b06ad CMP EAX,0x3 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5b06b0u; recomp_jump(c, 0x5b071au); return; }  /* 005b06b0 JA 0x5b071a */
    c->eip = 0x5b06b0u; recomp_jump(c, 0x5b06b2u); return;
}
__attribute__((noinline)) void fn_005b06b2(X86 *RECOMP_CTX c) {
    {   /* 005b06b2 JMP dword ptr [EAX*0x4 + 0x5b07c8] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x5b07c8u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005b06b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b06b9 MOV ECX,dword ptr [ESI + 0xd8] */
    wr32((c->r[1] + 0x70u), (uint32_t)(0x5u));  /* 005b06bf MOV dword ptr [ECX + 0x70],0x5 */
    c->eip = 0x5b06c6u; recomp_jump(c, 0x5b070du); return;  /* 005b06c6 JMP 0x5b070d */
}
__attribute__((noinline)) void fn_005b06c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xd8u));  /* 005b06c8 MOV EAX,dword ptr [ESI + 0xd8] */
    wr32((c->r[0] + 0x70u), (uint32_t)(0x5u));  /* 005b06ce MOV dword ptr [EAX + 0x70],0x5 */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b06d5 MOV ECX,dword ptr [ESI + 0xd8] */
    wr32((c->r[1] + 0x74u), (uint32_t)(0x3e4ccccdu));  /* 005b06db MOV dword ptr [ECX + 0x74],0x3e4ccccd */
    c->eip = 0x5b06e2u; recomp_jump(c, 0x5b071au); return;  /* 005b06e2 JMP 0x5b071a */
}
__attribute__((noinline)) void fn_005b06e4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xd8u));  /* 005b06e4 MOV EDX,dword ptr [ESI + 0xd8] */
    wr32((c->r[2] + 0x70u), (uint32_t)(0x1u));  /* 005b06ea MOV dword ptr [EDX + 0x70],0x1 */
    c->r[0] = rd32((c->r[6] + 0xd8u));  /* 005b06f1 MOV EAX,dword ptr [ESI + 0xd8] */
    wr32((c->r[0] + 0x74u), (uint32_t)(0x3e4ccccdu));  /* 005b06f7 MOV dword ptr [EAX + 0x74],0x3e4ccccd */
    c->eip = 0x5b06feu; recomp_jump(c, 0x5b071au); return;  /* 005b06fe JMP 0x5b071a */
}
__attribute__((noinline)) void fn_005b0700(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b0700 MOV ECX,dword ptr [ESI + 0xd8] */
    wr32((c->r[1] + 0x70u), (uint32_t)(0x1u));  /* 005b0706 MOV dword ptr [ECX + 0x70],0x1 */
    c->eip = 0x5b0706u; recomp_jump(c, 0x5b070du); return;
}
__attribute__((noinline)) void fn_005b070d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xd8u));  /* 005b070d MOV EDX,dword ptr [ESI + 0xd8] */
    wr32((c->r[2] + 0x74u), (uint32_t)(0x3f800000u));  /* 005b0713 MOV dword ptr [EDX + 0x74],0x3f800000 */
    c->eip = 0x5b0713u; recomp_jump(c, 0x5b071au); return;
}
__attribute__((noinline)) void fn_005b071a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b071a MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005b0720 CALL 0x5d5990 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0725u);
        recomp_call(c, 0x5d5990u);
    }
    c->eip = 0x5b0720u; recomp_jump(c, 0x5b0725u); return;
}
__attribute__((noinline)) void fn_005b0725(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0x1dbu), (uint8_t)(0x1u));  /* 005b0725 MOV byte ptr [EAX + 0x1db],0x1 */
    c->eip = 0x5b072cu; recomp_jump(c, 0x5b075au); return;  /* 005b072c JMP 0x5b075a */
}
__attribute__((noinline)) void fn_005b072e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xd8u));  /* 005b072e MOV EAX,dword ptr [ESI + 0xd8] */
    wr32((c->r[0] + 0x70u), (uint32_t)(0x7u));  /* 005b0734 MOV dword ptr [EAX + 0x70],0x7 */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b073b MOV ECX,dword ptr [ESI + 0xd8] */
    wr32((c->r[1] + 0x74u), (uint32_t)(0x0u));  /* 005b0741 MOV dword ptr [ECX + 0x74],0x0 */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b0748 MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005b074e CALL 0x5d5990 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0753u);
        recomp_call(c, 0x5d5990u);
    }
    c->eip = 0x5b074eu; recomp_jump(c, 0x5b0753u); return;
}
__attribute__((noinline)) void fn_005b0753(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0x1dbu), (uint8_t)(0x0u));  /* 005b0753 MOV byte ptr [EAX + 0x1db],0x0 */
    c->eip = 0x5b0753u; recomp_jump(c, 0x5b075au); return;
}
__attribute__((noinline)) void fn_005b075a(X86 *RECOMP_CTX c) {
    {   /* 005b075a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5b075au; recomp_jump(c, 0x5b075cu); return;
}
__attribute__((noinline)) void fn_005b075c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0xd8u));  /* 005b075c MOV ESI,dword ptr [ESI + 0xd8] */
    c->r[2] = rd32(c->r[6]);  /* 005b0762 MOV EDX,dword ptr [ESI] */
    {   /* 005b0764 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0765 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005b0766 MOV ECX,ESI */
    {   /* 005b0768 CALL dword ptr [EDX + 0x304] */
        uint32_t t_ = rd32((c->r[2] + 0x304u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b076eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b0768u; recomp_jump(c, 0x5b076eu); return;
}
__attribute__((noinline)) void fn_005b076e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 005b076e MOV ECX,dword ptr [ESP + 0x30] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005b0772 MOV dword ptr FS:[0x0],ECX */
    {   /* 005b0779 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b077a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005b077b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005b077c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005b077d ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b0780 RET */
}
__attribute__((noinline)) void fn_005b0781(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xd8u));  /* 005b0781 MOV EAX,dword ptr [ESI + 0xd8] */
    wr32((c->r[0] + 0x70u), (uint32_t)(0x7u));  /* 005b0787 MOV dword ptr [EAX + 0x70],0x7 */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b078e MOV ECX,dword ptr [ESI + 0xd8] */
    wr32((c->r[1] + 0x74u), (uint32_t)(c->r[3]));  /* 005b0794 MOV dword ptr [ECX + 0x74],EBX */
    c->r[6] = rd32((c->r[6] + 0xd8u));  /* 005b0797 MOV ESI,dword ptr [ESI + 0xd8] */
    c->r[2] = rd32(c->r[6]);  /* 005b079d MOV EDX,dword ptr [ESI] */
    {   /* 005b079f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b07a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005b07a1 MOV ECX,ESI */
    {   /* 005b07a3 CALL dword ptr [EDX + 0x304] */
        uint32_t t_ = rd32((c->r[2] + 0x304u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b07a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b07a3u; recomp_jump(c, 0x5b07a9u); return;
}
__attribute__((noinline)) void fn_005b07a9(X86 *RECOMP_CTX c) {
    {   /* 005b07a9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b07aa CALL 0x5affb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b07afu);
        recomp_call(c, 0x5affb0u);
    }
    c->eip = 0x5b07aau; recomp_jump(c, 0x5b07afu); return;
}
__attribute__((noinline)) void fn_005b07af(X86 *RECOMP_CTX c) {
    {   /* 005b07af ADD ESP,0x4 */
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
    c->eip = 0x5b07afu; recomp_jump(c, 0x5b07b2u); return;
}
__attribute__((noinline)) void fn_005b07b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 005b07b2 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 005b07b6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b07b7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005b07b8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005b07b9 MOV dword ptr FS:[0x0],ECX */
    {   /* 005b07c0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005b07c1 ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b07c4 RET */
}
__attribute__((noinline)) void fn_005b07e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 005b07e0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005b07e6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b07e8 PUSH 0x982d48 */
        uint32_t v_ = 0x982d48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b07ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005b07ee MOV dword ptr FS:[0x0],ESP */
    {   /* 005b07f5 SUB ESP,0x14 */
        uint32_t a_ = c->r[4], b_ = 0x14u;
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
    {   /* 005b07f8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b07f9 PUSH 0x40a */
        uint32_t v_ = 0x40au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b07fe CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0803u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5b07feu; recomp_jump(c, 0x5b0803u); return;
}
__attribute__((noinline)) void fn_005b0803(X86 *RECOMP_CTX c) {
    {   /* 005b0803 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b0805 ADD ESP,0x4 */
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
    {   /* 005b0808 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b080au; recomp_jump(c, 0x5b0a8au); return; }  /* 005b080a JE 0x5b0a8a */
    c->eip = 0x5b080au; recomp_jump(c, 0x5b0810u); return;
}
__attribute__((noinline)) void fn_005b0810(X86 *RECOMP_CTX c) {
    {   /* 005b0810 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b0811 MOV ECX,EAX */
    {   /* 005b0813 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0818u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5b0813u; recomp_jump(c, 0x5b0818u); return;
}
__attribute__((noinline)) void fn_005b0818(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005b0818 MOV ESI,EAX */
    {   /* 005b081a CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b081cu; recomp_jump(c, 0x5b0a89u); return; }  /* 005b081c JE 0x5b0a89 */
    c->eip = 0x5b081cu; recomp_jump(c, 0x5b0822u); return;
}
__attribute__((noinline)) void fn_005b0822(X86 *RECOMP_CTX c) {
    {   /* 005b0822 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0823 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 005b0824 MOV dword ptr [ESP + 0x1c],EBX */
    wr16((c->r[4] + 0x20u), (uint16_t)((uint16_t)c->r[3]));  /* 005b0828 MOV word ptr [ESP + 0x20],BX */
    wr16((c->r[4] + 0x22u), (uint16_t)((uint16_t)c->r[3]));  /* 005b082d MOV word ptr [ESP + 0x22],BX */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b0832 MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[2] = rd32(0xad51d4u);  /* 005b0838 MOV EDX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005b083e MOV EAX,dword ptr [ECX] */
    {   /* 005b0840 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 005b0841 MOV dword ptr [ESP + 0x30],EBX */
    {   /* 005b0845 CALL dword ptr [EAX + 0x224] */
        uint32_t t_ = rd32((c->r[0] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b084bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b0845u; recomp_jump(c, 0x5b084bu); return;
}
__attribute__((noinline)) void fn_005b084b(X86 *RECOMP_CTX c) {
    {   /* 005b084b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 005b084c LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 005b0850 PUSH 0x9ec034 */
        uint32_t v_ = 0x9ec034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0855 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0856 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b085bu);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5b0856u; recomp_jump(c, 0x5b085bu); return;
}
__attribute__((noinline)) void fn_005b085b(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x28u));  /* 005b085b MOV EBP,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[6] + 0xccu));  /* 005b085f MOV ECX,dword ptr [ESI + 0xcc] */
    {   /* 005b0865 ADD ESP,0xc */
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
    {   /* 005b0868 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0869 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b086e CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0873u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b086eu; recomp_jump(c, 0x5b0873u); return;
}
__attribute__((noinline)) void fn_005b0873(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf658u);  /* 005b0873 MOV EDX,dword ptr [0xadf658] */
    c->r[1] = rd32(0xadf580u);  /* 005b0879 MOV ECX,dword ptr [0xadf580] */
    c->r[0] = rd32(0xadf770u);  /* 005b087f MOV EAX,dword ptr [0xadf770] */
    c->r[7] = rd32(0xadea10u);  /* 005b0884 MOV EDI,dword ptr [0xadea10] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 005b088a MOV dword ptr [ESP + 0x14],EDX */
    c->r[2] = rd32(0xadf250u);  /* 005b088e MOV EDX,dword ptr [0xadf250] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 005b0894 MOV dword ptr [ESP + 0x10],ECX */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b0898 MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005b089e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005b089f MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32(c->r[1]);  /* 005b08a3 MOV EAX,dword ptr [ECX] */
    {   /* 005b08a5 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b08a7 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b08adu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b08a7u; recomp_jump(c, 0x5b08adu); return;
}
__attribute__((noinline)) void fn_005b08ad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b08ad MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005b08b3 MOV EDX,dword ptr [ECX] */
    {   /* 005b08b5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b08b6 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b08b8 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b08beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b08b8u; recomp_jump(c, 0x5b08beu); return;
}
__attribute__((noinline)) void fn_005b08be(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 005b08be MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 005b08c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005b08c3 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005b08c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b08c8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b08c9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b08ca MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005b08d0 CALL 0x5d6bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b08d5u);
        recomp_call(c, 0x5d6bc0u);
    }
    c->eip = 0x5b08d0u; recomp_jump(c, 0x5b08d5u); return;
}
__attribute__((noinline)) void fn_005b08d5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b08d5 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = (uint32_t)((uint16_t)c->r[0]);  /* 005b08db MOVZX EDX,AX */
    {   /* 005b08de PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b08df CALL 0x5d6bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b08e4u);
        recomp_call(c, 0x5d6bc0u);
    }
    c->eip = 0x5b08dfu; recomp_jump(c, 0x5b08e4u); return;
}
__attribute__((noinline)) void fn_005b08e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 005b08e4 MOV ECX,dword ptr [ESP + 0x34] */
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 005b08e8 MOVZX EAX,AX */
    {   /* 005b08eb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b08ec PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b08ed CALL 0x53c8d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b08f2u);
        recomp_call(c, 0x53c8d0u);
    }
    c->eip = 0x5b08edu; recomp_jump(c, 0x5b08f2u); return;
}
__attribute__((noinline)) void fn_005b08f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b08f2 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b08f8 ADD ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    {   /* 005b08fb PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005b08fd MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005b0901 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0906u);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5b0901u; recomp_jump(c, 0x5b0906u); return;
}
__attribute__((noinline)) void fn_005b0906(X86 *RECOMP_CTX c) {
    {   /* 005b0906 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5b0909u; recomp_jump(c, 0x5b091eu); return; }  /* 005b0909 JNE 0x5b091e */
    c->eip = 0x5b0909u; recomp_jump(c, 0x5b090bu); return;
}
__attribute__((noinline)) void fn_005b090b(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005b090b FILD dword ptr [ESP + 0x10] */
    {   /* 005b090f FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005b0915 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b091au);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b0915u; recomp_jump(c, 0x5b091au); return;
}
__attribute__((noinline)) void fn_005b091a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005b091a MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x5b091au; recomp_jump(c, 0x5b091eu); return;
}
__attribute__((noinline)) void fn_005b091e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xd8u));  /* 005b091e MOV EAX,dword ptr [ESI + 0xd8] */
    c->r[2] = rd32(0xadefc8u);  /* 005b0924 MOV EDX,dword ptr [0xadefc8] */
    c->r[7] = c->r[0];  /* 005b092a MOV EDI,EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 005b092c MOV dword ptr [ESP + 0x18],EDX */
    c->r[2] = rd32(c->r[7]);  /* 005b0930 MOV EDX,dword ptr [EDI] */
    {   /* 005b0932 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b0934 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005b0936 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 005b093a CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b0940u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b093au; recomp_jump(c, 0x5b0940u); return;
}
__attribute__((noinline)) void fn_005b0940(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b0940 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b0946 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[1]);  /* 005b0947 MOV EAX,dword ptr [ECX] */
    {   /* 005b0949 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b094b CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b0951u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b094bu; recomp_jump(c, 0x5b0951u); return;
}
__attribute__((noinline)) void fn_005b0951(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005b0951 MOV EDX,dword ptr [EDI] */
    {   /* 005b0953 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0954 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b0956 MOV ECX,EDI */
    {   /* 005b0958 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b095eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b0958u; recomp_jump(c, 0x5b095eu); return;
}
__attribute__((noinline)) void fn_005b095e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005b095e MOV EDX,dword ptr [EDI] */
    {   /* 005b0960 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 005b0961 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 005b0965 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xad51d4u);  /* 005b0966 MOV EAX,dword ptr [0xad51d4] */
    {   /* 005b096b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b096c MOV ECX,EDI */
    {   /* 005b096e CALL dword ptr [EDX + 0x224] */
        uint32_t t_ = rd32((c->r[2] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b0974u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b096eu; recomp_jump(c, 0x5b0974u); return;
}
__attribute__((noinline)) void fn_005b0974(X86 *RECOMP_CTX c) {
    {   /* 005b0974 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0975 CALL 0x53c910 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b097au);
        recomp_call(c, 0x53c910u);
    }
    c->eip = 0x5b0975u; recomp_jump(c, 0x5b097au); return;
}
__attribute__((noinline)) void fn_005b097a(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005b097a FILD dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[6] + 0xb0u));  /* 005b097e MOV ECX,dword ptr [ESI + 0xb0] */
    {   /* 005b0984 ADD ESP,0x10 */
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
    {   /* 005b0987 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = c->r[0];  /* 005b098a MOV EDI,EAX */
    {   /* 005b098c PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 005b0991 MOV dword ptr [ESP + 0x20],EDI */
    {   /* 005b0995 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b099au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0995u; recomp_jump(c, 0x5b099au); return;
}
__attribute__((noinline)) void fn_005b099a(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 005b099a FILD dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[6] + 0xb0u));  /* 005b099e MOV ECX,dword ptr [ESI + 0xb0] */
    {   /* 005b09a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b09a5 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b09a8 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b09ad CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b09b2u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b09adu; recomp_jump(c, 0x5b09b2u); return;
}
__attribute__((noinline)) void fn_005b09b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b09b2 MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005b09b8 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b09bdu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5b09b8u; recomp_jump(c, 0x5b09bdu); return;
}
__attribute__((noinline)) void fn_005b09bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd4u));  /* 005b09bd MOV ECX,dword ptr [ESI + 0xd4] */
    {   /* 005b09c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b09c4 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b09c9 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b09ceu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b09c9u; recomp_jump(c, 0x5b09ceu); return;
}
__attribute__((noinline)) void fn_005b09ce(X86 *RECOMP_CTX c) {
    {   /* 005b09ce CMP EDI,EBX */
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
    c->r[1] = rd32((c->r[6] + 0xb0u));  /* 005b09d0 MOV ECX,dword ptr [ESI + 0xb0] */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5b09d6u; recomp_jump(c, 0x5b09dfu); return; }  /* 005b09d6 JLE 0x5b09df */
    c->eip = 0x5b09d6u; recomp_jump(c, 0x5b09d8u); return;
}
__attribute__((noinline)) void fn_005b09d8(X86 *RECOMP_CTX c) {
    {   /* 005b09d8 PUSH 0x437f0000 */
        uint32_t v_ = 0x437f0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b09ddu; recomp_jump(c, 0x5b09e0u); return;  /* 005b09dd JMP 0x5b09e0 */
}
__attribute__((noinline)) void fn_005b09df(X86 *RECOMP_CTX c) {
    {   /* 005b09df PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b09dfu; recomp_jump(c, 0x5b09e0u); return;
}
__attribute__((noinline)) void fn_005b09e0(X86 *RECOMP_CTX c) {
    {   /* 005b09e0 PUSH 0xfa7 */
        uint32_t v_ = 0xfa7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b09e5 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b09eau);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b09e5u; recomp_jump(c, 0x5b09eau); return;
}
__attribute__((noinline)) void fn_005b09ea(X86 *RECOMP_CTX c) {
    {   /* 005b09ea CMP byte ptr [ESP + 0x34],BL */
        uint32_t ad_ = (c->r[4] + 0x34u);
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
    if (!c->eflags_zf) { c->eip = 0x5b09eeu; recomp_jump(c, 0x5b0a7eu); return; }  /* 005b09ee JNE 0x5b0a7e */
    c->eip = 0x5b09eeu; recomp_jump(c, 0x5b09f4u); return;
}
__attribute__((noinline)) void fn_005b09f4(X86 *RECOMP_CTX c) {
    c->r[7] = 0x1u;  /* 005b09f4 MOV EDI,0x1 */
    c->r[1] = c->r[6];  /* 005b09f9 MOV ECX,ESI */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[7]));  /* 005b09fb MOV dword ptr [ESI + 0x28],EDI */
    {   /* 005b09fe CALL 0x5b0070 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0a03u);
        recomp_call(c, 0x5b0070u);
    }
    c->eip = 0x5b09feu; recomp_jump(c, 0x5b0a03u); return;
}
__attribute__((noinline)) void fn_005b0a03(X86 *RECOMP_CTX c) {
    {   /* 005b0a03 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x90u));  /* 005b0a05 MOV ECX,dword ptr [ESI + 0x90] */
    {   /* 005b0a0b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0a0c PUSH 0xfa7 */
        uint32_t v_ = 0xfa7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b0a11u; recomp_jump(c, 0x5b0a65u); return; }  /* 005b0a11 JNE 0x5b0a65 */
    c->eip = 0x5b0a11u; recomp_jump(c, 0x5b0a13u); return;
}
__attribute__((noinline)) void fn_005b0a13(X86 *RECOMP_CTX c) {
    {   /* 005b0a13 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0a18u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0a13u; recomp_jump(c, 0x5b0a18u); return;
}
__attribute__((noinline)) void fn_005b0a18(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x94u));  /* 005b0a18 MOV ECX,dword ptr [ESI + 0x94] */
    {   /* 005b0a1e PUSH 0x437f0000 */
        uint32_t v_ = 0x437f0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0a23 PUSH 0xfa7 */
        uint32_t v_ = 0xfa7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0a28 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0a2du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0a28u; recomp_jump(c, 0x5b0a2du); return;
}
__attribute__((noinline)) void fn_005b0a2d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xc4u));  /* 005b0a2d MOV ECX,dword ptr [ESI + 0xc4] */
    {   /* 005b0a33 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0a38 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0a3d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0a42u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0a3du; recomp_jump(c, 0x5b0a42u); return;
}
__attribute__((noinline)) void fn_005b0a42(X86 *RECOMP_CTX c) {
    {   /* 005b0a42 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0a43 CALL 0x5affb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0a48u);
        recomp_call(c, 0x5affb0u);
    }
    c->eip = 0x5b0a43u; recomp_jump(c, 0x5b0a48u); return;
}
__attribute__((noinline)) void fn_005b0a48(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xbcu));  /* 005b0a48 MOV ECX,dword ptr [ESI + 0xbc] */
    {   /* 005b0a4e ADD ESP,0x4 */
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
    {   /* 005b0a51 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0a56 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0a5b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0a60u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0a5bu; recomp_jump(c, 0x5b0a60u); return;
}
__attribute__((noinline)) void fn_005b0a60(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[7]));  /* 005b0a60 MOV dword ptr [ESI + 0x28],EDI */
    c->eip = 0x5b0a63u; recomp_jump(c, 0x5b0a7eu); return;  /* 005b0a63 JMP 0x5b0a7e */
}
__attribute__((noinline)) void fn_005b0a65(X86 *RECOMP_CTX c) {
    {   /* 005b0a65 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0a6au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0a65u; recomp_jump(c, 0x5b0a6au); return;
}
__attribute__((noinline)) void fn_005b0a6a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x94u));  /* 005b0a6a MOV ECX,dword ptr [ESI + 0x94] */
    {   /* 005b0a70 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0a71 PUSH 0xfa7 */
        uint32_t v_ = 0xfa7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0a76 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0a7bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0a76u; recomp_jump(c, 0x5b0a7bu); return;
}
__attribute__((noinline)) void fn_005b0a7b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[3]));  /* 005b0a7b MOV dword ptr [ESI + 0x28],EBX */
    c->eip = 0x5b0a7bu; recomp_jump(c, 0x5b0a7eu); return;
}
__attribute__((noinline)) void fn_005b0a7e(X86 *RECOMP_CTX c) {
    {   /* 005b0a7e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0a7f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0a84u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5b0a7fu; recomp_jump(c, 0x5b0a84u); return;
}
__attribute__((noinline)) void fn_005b0a84(X86 *RECOMP_CTX c) {
    {   /* 005b0a84 ADD ESP,0x4 */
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
    {   /* 005b0a87 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b0a88 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x5b0a88u; recomp_jump(c, 0x5b0a89u); return;
}
__attribute__((noinline)) void fn_005b0a89(X86 *RECOMP_CTX c) {
    {   /* 005b0a89 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5b0a89u; recomp_jump(c, 0x5b0a8au); return;
}
__attribute__((noinline)) void fn_005b0a8a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005b0a8a MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 005b0a8e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005b0a8f MOV dword ptr FS:[0x0],ECX */
    {   /* 005b0a96 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b0a99 RET */
}
__attribute__((noinline)) void fn_005b0aa0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 005b0aa0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005b0aa6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0aa8 PUSH 0x982d48 */
        uint32_t v_ = 0x982d48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0aad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005b0aae MOV dword ptr FS:[0x0],ESP */
    {   /* 005b0ab5 SUB ESP,0x10 */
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
    {   /* 005b0ab8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0ab9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0aba PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005b0abb MOV ESI,ECX */
    {   /* 005b0abd CALL 0x5afdc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0ac2u);
        recomp_call(c, 0x5afdc0u);
    }
    c->eip = 0x5b0abdu; recomp_jump(c, 0x5b0ac2u); return;
}
__attribute__((noinline)) void fn_005b0ac2(X86 *RECOMP_CTX c) {
    {   /* 005b0ac2 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b0ac4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b0ac6u; recomp_jump(c, 0x5b0d3cu); return; }  /* 005b0ac6 JE 0x5b0d3c */
    c->eip = 0x5b0ac6u; recomp_jump(c, 0x5b0accu); return;
}
__attribute__((noinline)) void fn_005b0acc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0xd8u));  /* 005b0acc MOV EDI,dword ptr [ESI + 0xd8] */
    {   /* 005b0ad2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5064u;  /* 005b0ad3 MOV ECX,0xad5064 */
    {   /* 005b0ad8 ADD EDI,0x44 */
        uint32_t a_ = c->r[7], b_ = 0x44u;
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
    {   /* 005b0adb CALL 0x4029a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0ae0u);
        recomp_call(c, 0x4029a0u);
    }
    c->eip = 0x5b0adbu; recomp_jump(c, 0x5b0ae0u); return;
}
__attribute__((noinline)) void fn_005b0ae0(X86 *RECOMP_CTX c) {
    {   /* 005b0ae0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5064u;  /* 005b0ae1 MOV ECX,0xad5064 */
    {   /* 005b0ae6 CALL 0x4029c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0aebu);
        recomp_call(c, 0x4029c0u);
    }
    c->eip = 0x5b0ae6u; recomp_jump(c, 0x5b0aebu); return;
}
__attribute__((noinline)) void fn_005b0aeb(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5064u;  /* 005b0aeb MOV ECX,0xad5064 */
    {   /* 005b0af0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0af1 CALL 0x4029e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0af6u);
        recomp_call(c, 0x4029e0u);
    }
    c->eip = 0x5b0af1u; recomp_jump(c, 0x5b0af6u); return;
}
__attribute__((noinline)) void fn_005b0af6(X86 *RECOMP_CTX c) {
    {   /* 005b0af6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0af7 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b0afa PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b0afb MOV ECX,EDI */
    {   /* 005b0afd CALL 0x41f620 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0b02u);
        recomp_call(c, 0x41f620u);
    }
    c->eip = 0x5b0afdu; recomp_jump(c, 0x5b0b02u); return;
}
__attribute__((noinline)) void fn_005b0b02(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf580u);  /* 005b0b02 MOV EAX,dword ptr [0xadf580] */
    c->r[1] = rd32(0xadf658u);  /* 005b0b07 MOV ECX,dword ptr [0xadf658] */
    c->r[2] = rd32(0xadf770u);  /* 005b0b0d MOV EDX,dword ptr [0xadf770] */
    c->r[7] = rd32(0xadea10u);  /* 005b0b13 MOV EDI,dword ptr [0xadea10] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005b0b19 MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = rd32(0xadf250u);  /* 005b0b1d MOV EAX,dword ptr [0xadf250] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 005b0b22 MOV dword ptr [ESP + 0x14],ECX */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b0b26 MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005b0b2c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 005b0b2d MOV dword ptr [ESP + 0x1c],EDX */
    c->r[2] = rd32(c->r[1]);  /* 005b0b31 MOV EDX,dword ptr [ECX] */
    {   /* 005b0b33 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0b35 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b0b3bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b0b35u; recomp_jump(c, 0x5b0b3bu); return;
}
__attribute__((noinline)) void fn_005b0b3b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b0b3b MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b0b41 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[1]);  /* 005b0b42 MOV EAX,dword ptr [ECX] */
    {   /* 005b0b44 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0b46 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b0b4cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b0b46u; recomp_jump(c, 0x5b0b4cu); return;
}
__attribute__((noinline)) void fn_005b0b4c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005b0b4c MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 005b0b50 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 005b0b54 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0b55 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b0b56 MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005b0b5c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0b5d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0b5e CALL 0x5d6bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0b63u);
        recomp_call(c, 0x5d6bc0u);
    }
    c->eip = 0x5b0b5eu; recomp_jump(c, 0x5b0b63u); return;
}
__attribute__((noinline)) void fn_005b0b63(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b0b63 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 005b0b69 MOVZX EAX,AX */
    {   /* 005b0b6c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0b6d CALL 0x5d6bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0b72u);
        recomp_call(c, 0x5d6bc0u);
    }
    c->eip = 0x5b0b6du; recomp_jump(c, 0x5b0b72u); return;
}
__attribute__((noinline)) void fn_005b0b72(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 005b0b72 MOV EDX,dword ptr [ESP + 0x34] */
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 005b0b76 MOVZX ECX,AX */
    {   /* 005b0b79 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0b7a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0b7b CALL 0x53c8d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0b80u);
        recomp_call(c, 0x53c8d0u);
    }
    c->eip = 0x5b0b7bu; recomp_jump(c, 0x5b0b80u); return;
}
__attribute__((noinline)) void fn_005b0b80(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b0b80 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b0b86 ADD ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    c->r[5] = c->r[0];  /* 005b0b89 MOV EBP,EAX */
    {   /* 005b0b8b PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 005b0b8d MOV dword ptr [ESP + 0x1c],EBP */
    {   /* 005b0b91 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0b96u);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5b0b91u; recomp_jump(c, 0x5b0b96u); return;
}
__attribute__((noinline)) void fn_005b0b96(X86 *RECOMP_CTX c) {
    {   /* 005b0b96 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5b0b99u; recomp_jump(c, 0x5b0bacu); return; }  /* 005b0b99 JNE 0x5b0bac */
    c->eip = 0x5b0b99u; recomp_jump(c, 0x5b0b9bu); return;
}
__attribute__((noinline)) void fn_005b0b9b(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 005b0b9b FILD dword ptr [ESP + 0x18] */
    {   /* 005b0b9f FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005b0ba5 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0baau);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b0ba5u; recomp_jump(c, 0x5b0baau); return;
}
__attribute__((noinline)) void fn_005b0baa(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005b0baa MOV EBP,EAX */
    c->eip = 0x5b0baau; recomp_jump(c, 0x5b0bacu); return;
}
__attribute__((noinline)) void fn_005b0bac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b0bac MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[0] = rd32(0xadefc8u);  /* 005b0bb2 MOV EAX,dword ptr [0xadefc8] */
    c->r[7] = c->r[1];  /* 005b0bb7 MOV EDI,ECX */
    c->r[2] = rd32(c->r[7]);  /* 005b0bb9 MOV EDX,dword ptr [EDI] */
    {   /* 005b0bbb PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005b0bbd MOV dword ptr [ESP + 0x1c],EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 005b0bc1 MOV dword ptr [ESP + 0x18],ECX */
    {   /* 005b0bc5 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b0bcbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b0bc5u; recomp_jump(c, 0x5b0bcbu); return;
}
__attribute__((noinline)) void fn_005b0bcb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b0bcb MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b0bd1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[1]);  /* 005b0bd2 MOV EAX,dword ptr [ECX] */
    {   /* 005b0bd4 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0bd6 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b0bdcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b0bd6u; recomp_jump(c, 0x5b0bdcu); return;
}
__attribute__((noinline)) void fn_005b0bdc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005b0bdc MOV EDX,dword ptr [EDI] */
    {   /* 005b0bde PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0bdf PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b0be1 MOV ECX,EDI */
    {   /* 005b0be3 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b0be9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b0be3u; recomp_jump(c, 0x5b0be9u); return;
}
__attribute__((noinline)) void fn_005b0be9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005b0be9 MOV EDX,dword ptr [EDI] */
    {   /* 005b0beb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 005b0bec MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 005b0bf0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xad51d4u);  /* 005b0bf1 MOV EAX,dword ptr [0xad51d4] */
    {   /* 005b0bf6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b0bf7 MOV ECX,EDI */
    {   /* 005b0bf9 CALL dword ptr [EDX + 0x224] */
        uint32_t t_ = rd32((c->r[2] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b0bffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b0bf9u; recomp_jump(c, 0x5b0bffu); return;
}
__attribute__((noinline)) void fn_005b0bff(X86 *RECOMP_CTX c) {
    {   /* 005b0bff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0c00 CALL 0x53c910 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0c05u);
        recomp_call(c, 0x53c910u);
    }
    c->eip = 0x5b0c00u; recomp_jump(c, 0x5b0c05u); return;
}
__attribute__((noinline)) void fn_005b0c05(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b0c05 MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[2] = rd32(c->r[1]);  /* 005b0c0b MOV EDX,dword ptr [ECX] */
    c->r[7] = c->r[0];  /* 005b0c0d MOV EDI,EAX */
    c->r[0] = rd32(0xad51d4u);  /* 005b0c0f MOV EAX,dword ptr [0xad51d4] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 005b0c14 MOV dword ptr [ESP + 0x2c],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x2cu)));  /* 005b0c18 FILD dword ptr [ESP + 0x2c] */
    {   /* 005b0c1c ADD ESP,0x10 */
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
    {   /* 005b0c1f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b0c22 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0c23 CALL dword ptr [EDX + 0x374] */
        uint32_t t_ = rd32((c->r[2] + 0x374u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b0c29u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b0c23u; recomp_jump(c, 0x5b0c29u); return;
}
__attribute__((noinline)) void fn_005b0c29(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xf8u));  /* 005b0c29 MOV EDX,dword ptr [ESI + 0xf8] */
    {   /* 005b0c2f ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    wr32((c->r[6] + 0xf4u), (uint32_t)(c->r[7]));  /* 005b0c31 MOV dword ptr [ESI + 0xf4],EDI */
    wr32((c->r[6] + 0xf8u), (uint32_t)(c->r[2]));  /* 005b0c37 MOV dword ptr [ESI + 0xf8],EDX */
    c->r[1] = rd32(0xad51d4u);  /* 005b0c3d MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b0c43 ADD ECX,0x44 */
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
    {   /* 005b0c46 CALL 0x41d1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0c4bu);
        recomp_call(c, 0x41d1f0u);
    }
    c->eip = 0x5b0c46u; recomp_jump(c, 0x5b0c4bu); return;
}
__attribute__((noinline)) void fn_005b0c4b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b0c4b MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b0c51 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0c52 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0c53 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b0c54 MOV ECX,EAX */
    {   /* 005b0c56 CALL 0x489db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0c5bu);
        recomp_call(c, 0x489db0u);
    }
    c->eip = 0x5b0c56u; recomp_jump(c, 0x5b0c5bu); return;
}
__attribute__((noinline)) void fn_005b0c5b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 005b0c5b MOV ECX,dword ptr [0xad76b4] */
    {   /* 005b0c61 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0c63 CALL 0x443840 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0c68u);
        recomp_call(c, 0x443840u);
    }
    c->eip = 0x5b0c63u; recomp_jump(c, 0x5b0c68u); return;
}
__attribute__((noinline)) void fn_005b0c68(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b0c68 MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[2] = rd32(c->r[1]);  /* 005b0c6e MOV EDX,dword ptr [ECX] */
    {   /* 005b0c70 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0c71 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0c72 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0c73 CALL dword ptr [EDX + 0x114] */
        uint32_t t_ = rd32((c->r[2] + 0x114u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b0c79u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b0c73u; recomp_jump(c, 0x5b0c79u); return;
}
__attribute__((noinline)) void fn_005b0c79(X86 *RECOMP_CTX c) {
    {   /* 005b0c79 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0c7b PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0c7d CALL 0x523c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0c82u);
        recomp_call(c, 0x523c90u);
    }
    c->eip = 0x5b0c7du; recomp_jump(c, 0x5b0c82u); return;
}
__attribute__((noinline)) void fn_005b0c82(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b0c82 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32((c->r[6] + 0xd8u));  /* 005b0c88 MOV EDX,dword ptr [ESI + 0xd8] */
    {   /* 005b0c8e ADD ESP,0x8 */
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
    {   /* 005b0c91 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0c92 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0c93 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0c94 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b0c95 MOV ECX,EAX */
    {   /* 005b0c97 CALL 0x524710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0c9cu);
        recomp_call(c, 0x524710u);
    }
    c->eip = 0x5b0c97u; recomp_jump(c, 0x5b0c9cu); return;
}
__attribute__((noinline)) void fn_005b0c9c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005b0c9c MOV EDI,EAX */
    {   /* 005b0c9e CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b0ca0u; recomp_jump(c, 0x5b0d2au); return; }  /* 005b0ca0 JE 0x5b0d2a */
    c->eip = 0x5b0ca0u; recomp_jump(c, 0x5b0ca6u); return;
}
__attribute__((noinline)) void fn_005b0ca6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005b0ca6 MOV ECX,EDI */
    {   /* 005b0ca8 CALL 0x69e850 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0cadu);
        recomp_call(c, 0x69e850u);
    }
    c->eip = 0x5b0ca8u; recomp_jump(c, 0x5b0cadu); return;
}
__attribute__((noinline)) void fn_005b0cad(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005b0cad MOV ECX,EDI */
    {   /* 005b0caf CALL 0x69e1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0cb4u);
        recomp_call(c, 0x69e1a0u);
    }
    c->eip = 0x5b0cafu; recomp_jump(c, 0x5b0cb4u); return;
}
__attribute__((noinline)) void fn_005b0cb4(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005b0cb4 MOV EBP,EAX */
    {   /* 005b0cb6 CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b0cb8u; recomp_jump(c, 0x5b0d1au); return; }  /* 005b0cb8 JE 0x5b0d1a */
    c->eip = 0x5b0cb8u; recomp_jump(c, 0x5b0cbau); return;
}
__attribute__((noinline)) void fn_005b0cba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b0cba MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005b0cc0 CALL 0x5d5990 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0cc5u);
        recomp_call(c, 0x5d5990u);
    }
    c->eip = 0x5b0cc0u; recomp_jump(c, 0x5b0cc5u); return;
}
__attribute__((noinline)) void fn_005b0cc5(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0x1dbu), (uint8_t)((uint8_t)c->r[3]));  /* 005b0cc5 MOV byte ptr [EAX + 0x1db],BL */
    c->r[0] = rd32((c->r[6] + 0xd8u));  /* 005b0ccb MOV EAX,dword ptr [ESI + 0xd8] */
    wr32((c->r[0] + 0x70u), (uint32_t)(0x7u));  /* 005b0cd1 MOV dword ptr [EAX + 0x70],0x7 */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b0cd8 MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[0] = rd32(0xad7ee4u);  /* 005b0cde MOV EAX,dword ptr [0xad7ee4] */
    c->r[2] = rd32(c->r[1]);  /* 005b0ce3 MOV EDX,dword ptr [ECX] */
    {   /* 005b0ce5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0ce6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0ce7 CALL dword ptr [EDX + 0x304] */
        uint32_t t_ = rd32((c->r[2] + 0x304u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b0cedu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b0ce7u; recomp_jump(c, 0x5b0cedu); return;
}
__attribute__((noinline)) void fn_005b0ced(X86 *RECOMP_CTX c) {
    {   /* 005b0ced CMP byte ptr [0xae14a8],BL */
        uint32_t ad_ = 0xae14a8u;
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
    if (c->eflags_zf) { c->eip = 0x5b0cf3u; recomp_jump(c, 0x5b0d1au); return; }  /* 005b0cf3 JE 0x5b0d1a */
    c->eip = 0x5b0cf3u; recomp_jump(c, 0x5b0cf5u); return;
}
__attribute__((noinline)) void fn_005b0cf5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b0cf5 MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[1] = rd32((c->r[1] + 0x58u));  /* 005b0cfb MOV ECX,dword ptr [ECX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005b0cfe MOV EDX,dword ptr [ECX] */
    c->r[5] = rd32(c->r[5]);  /* 005b0d00 MOV EBP,dword ptr [EBP] */
    {   /* 005b0d03 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0d08 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0d09 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0d0a CALL dword ptr [EDX + 0x338] */
        uint32_t t_ = rd32((c->r[2] + 0x338u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b0d10u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b0d0au; recomp_jump(c, 0x5b0d10u); return;
}
__attribute__((noinline)) void fn_005b0d10(X86 *RECOMP_CTX c) {
    {   /* 005b0d10 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0d11 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0d12 CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0d17u);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x5b0d12u; recomp_jump(c, 0x5b0d17u); return;
}
__attribute__((noinline)) void fn_005b0d17(X86 *RECOMP_CTX c) {
    {   /* 005b0d17 ADD ESP,0x10 */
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
    c->eip = 0x5b0d17u; recomp_jump(c, 0x5b0d1au); return;
}
__attribute__((noinline)) void fn_005b0d1a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005b0d1a MOV ECX,EDI */
    {   /* 005b0d1c CALL 0x69ee80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0d21u);
        recomp_call(c, 0x69ee80u);
    }
    c->eip = 0x5b0d1cu; recomp_jump(c, 0x5b0d21u); return;
}
__attribute__((noinline)) void fn_005b0d21(X86 *RECOMP_CTX c) {
    {   /* 005b0d21 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0d22 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0d27u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5b0d22u; recomp_jump(c, 0x5b0d27u); return;
}
__attribute__((noinline)) void fn_005b0d27(X86 *RECOMP_CTX c) {
    {   /* 005b0d27 ADD ESP,0x4 */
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
    c->eip = 0x5b0d27u; recomp_jump(c, 0x5b0d2au); return;
}
__attribute__((noinline)) void fn_005b0d2a(X86 *RECOMP_CTX c) {
    {   /* 005b0d2a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0d2c CALL 0x5b07e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0d31u);
        recomp_call(c, 0x5b07e0u);
    }
    c->eip = 0x5b0d2cu; recomp_jump(c, 0x5b0d31u); return;
}
__attribute__((noinline)) void fn_005b0d31(X86 *RECOMP_CTX c) {
    {   /* 005b0d31 PUSH 0x23 */
        uint32_t v_ = 0x23u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0d33 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0d38u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5b0d33u; recomp_jump(c, 0x5b0d38u); return;
}
__attribute__((noinline)) void fn_005b0d38(X86 *RECOMP_CTX c) {
    {   /* 005b0d38 ADD ESP,0x8 */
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
    {   /* 005b0d3b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x5b0d3bu; recomp_jump(c, 0x5b0d3cu); return;
}
__attribute__((noinline)) void fn_005b0d3c(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 005b0d3c MOV dword ptr [ESP + 0x14],EBX */
    wr16((c->r[4] + 0x18u), (uint16_t)((uint16_t)c->r[3]));  /* 005b0d40 MOV word ptr [ESP + 0x18],BX */
    wr16((c->r[4] + 0x1au), (uint16_t)((uint16_t)c->r[3]));  /* 005b0d45 MOV word ptr [ESP + 0x1a],BX */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b0d4a MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[2] = rd32(0xad51d4u);  /* 005b0d50 MOV EDX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005b0d56 MOV EAX,dword ptr [ECX] */
    {   /* 005b0d58 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 005b0d59 MOV dword ptr [ESP + 0x28],EBX */
    {   /* 005b0d5d CALL dword ptr [EAX + 0x224] */
        uint32_t t_ = rd32((c->r[0] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b0d63u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b0d5du; recomp_jump(c, 0x5b0d63u); return;
}
__attribute__((noinline)) void fn_005b0d63(X86 *RECOMP_CTX c) {
    {   /* 005b0d63 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 005b0d64 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 005b0d68 PUSH 0x9ec034 */
        uint32_t v_ = 0x9ec034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0d6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0d6e CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0d73u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5b0d6eu; recomp_jump(c, 0x5b0d73u); return;
}
__attribute__((noinline)) void fn_005b0d73(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 005b0d73 MOV EDI,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[6] + 0xccu));  /* 005b0d77 MOV ECX,dword ptr [ESI + 0xcc] */
    {   /* 005b0d7d ADD ESP,0xc */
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
    {   /* 005b0d80 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0d81 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0d86 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0d8bu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b0d86u; recomp_jump(c, 0x5b0d8bu); return;
}
__attribute__((noinline)) void fn_005b0d8b(X86 *RECOMP_CTX c) {
    {   /* 005b0d8b CALL 0x5afdc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0d90u);
        recomp_call(c, 0x5afdc0u);
    }
    c->eip = 0x5b0d8bu; recomp_jump(c, 0x5b0d90u); return;
}
__attribute__((noinline)) void fn_005b0d90(X86 *RECOMP_CTX c) {
    {   /* 005b0d90 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b0d92u; recomp_jump(c, 0x5b0da9u); return; }  /* 005b0d92 JNE 0x5b0da9 */
    c->eip = 0x5b0d92u; recomp_jump(c, 0x5b0d94u); return;
}
__attribute__((noinline)) void fn_005b0d94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xb8u));  /* 005b0d94 MOV ECX,dword ptr [ESI + 0xb8] */
    {   /* 005b0d9a PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0d9f PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0da4 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0da9u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0da4u; recomp_jump(c, 0x5b0da9u); return;
}
__attribute__((noinline)) void fn_005b0da9(X86 *RECOMP_CTX c) {
    {   /* 005b0da9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0daa CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0dafu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5b0daau; recomp_jump(c, 0x5b0dafu); return;
}
__attribute__((noinline)) void fn_005b0daf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 005b0daf MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 005b0db3 ADD ESP,0x4 */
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
    {   /* 005b0db6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b0db7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005b0db8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005b0db9 MOV dword ptr FS:[0x0],ECX */
    {   /* 005b0dc0 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b0dc3 RET */
}
__attribute__((noinline)) void fn_005b0dd0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 005b0dd0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005b0dd6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0dd8 PUSH 0x982d48 */
        uint32_t v_ = 0x982d48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0ddd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005b0dde MOV dword ptr FS:[0x0],ESP */
    {   /* 005b0de5 SUB ESP,0x8 */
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
    {   /* 005b0de8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0de9 PUSH 0x40a */
        uint32_t v_ = 0x40au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0dee CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0df3u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5b0deeu; recomp_jump(c, 0x5b0df3u); return;
}
__attribute__((noinline)) void fn_005b0df3(X86 *RECOMP_CTX c) {
    {   /* 005b0df3 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b0df5 ADD ESP,0x4 */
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
    {   /* 005b0df8 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b0dfau; recomp_jump(c, 0x5b10b1u); return; }  /* 005b0dfa JE 0x5b10b1 */
    c->eip = 0x5b0dfau; recomp_jump(c, 0x5b0e00u); return;
}
__attribute__((noinline)) void fn_005b0e00(X86 *RECOMP_CTX c) {
    {   /* 005b0e00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b0e01 MOV ECX,EAX */
    {   /* 005b0e03 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0e08u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5b0e03u; recomp_jump(c, 0x5b0e08u); return;
}
__attribute__((noinline)) void fn_005b0e08(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005b0e08 MOV ESI,EAX */
    {   /* 005b0e0a CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b0e0cu; recomp_jump(c, 0x5b10b0u); return; }  /* 005b0e0c JE 0x5b10b0 */
    c->eip = 0x5b0e0cu; recomp_jump(c, 0x5b0e12u); return;
}
__attribute__((noinline)) void fn_005b0e12(X86 *RECOMP_CTX c) {
    {   /* 005b0e12 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0e13 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0e14 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5b0e14u; recomp_jump(c, 0x5b0e16u); return;
}
__attribute__((noinline)) void fn_005b0e16(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + c->r[7] * 4u);  /* 005b0e16 LEA EAX,dword ptr [EDI + EDI*0x4] */
    c->r[5] = (c->r[6] + c->r[0] * 4u);  /* 005b0e19 LEA EBP,dword ptr [ESI + EAX*0x4] */
    {   /* 005b0e1c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + c->r[7] * 4u + 0xfu);  /* 005b0e1d LEA ECX,dword ptr [EDI + EDI*0x4 + 0xf] */
    c->r[1] = rd32((c->r[6] + c->r[1] * 4u));  /* 005b0e21 MOV ECX,dword ptr [ESI + ECX*0x4] */
    {   /* 005b0e24 PUSH 0xfa7 */
        uint32_t v_ = 0xfa7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0x34u), (uint32_t)(0xffffffffu));  /* 005b0e29 MOV dword ptr [EBP + 0x34],0xffffffff */
    wr32((c->r[5] + 0x2cu), (uint32_t)(c->r[3]));  /* 005b0e30 MOV dword ptr [EBP + 0x2c],EBX */
    wr8((c->r[5] + 0x38u), (uint8_t)(0x0u));  /* 005b0e33 MOV byte ptr [EBP + 0x38],0x0 */
    {   /* 005b0e37 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0e3cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0e37u; recomp_jump(c, 0x5b0e3cu); return;
}
__attribute__((noinline)) void fn_005b0e3c(X86 *RECOMP_CTX c) {
    {   /* 005b0e3c CMP EDI,0x3 */
        uint32_t a_ = c->r[7], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5b0e3fu; recomp_jump(c, 0x5b0e66u); return; }  /* 005b0e3f JA 0x5b0e66 */
    c->eip = 0x5b0e3fu; recomp_jump(c, 0x5b0e41u); return;
}
__attribute__((noinline)) void fn_005b0e41(X86 *RECOMP_CTX c) {
    {   /* 005b0e41 JMP dword ptr [EDI*0x4 + 0x5b10c4] */
        uint32_t t_ = rd32((c->r[7] * 4u + 0x5b10c4u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005b0e48(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[3]));  /* 005b0e48 MOV dword ptr [EBP + 0x30],EBX */
    c->eip = 0x5b0e4bu; recomp_jump(c, 0x5b0e66u); return;  /* 005b0e4b JMP 0x5b0e66 */
}
__attribute__((noinline)) void fn_005b0e4d(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(0x1u));  /* 005b0e4d MOV dword ptr [EBP + 0x30],0x1 */
    c->eip = 0x5b0e54u; recomp_jump(c, 0x5b0e66u); return;  /* 005b0e54 JMP 0x5b0e66 */
}
__attribute__((noinline)) void fn_005b0e56(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(0x2u));  /* 005b0e56 MOV dword ptr [EBP + 0x30],0x2 */
    c->eip = 0x5b0e5du; recomp_jump(c, 0x5b0e66u); return;  /* 005b0e5d JMP 0x5b0e66 */
}
__attribute__((noinline)) void fn_005b0e5f(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(0x3u));  /* 005b0e5f MOV dword ptr [EBP + 0x30],0x3 */
    c->eip = 0x5b0e5fu; recomp_jump(c, 0x5b0e66u); return;
}
__attribute__((noinline)) void fn_005b0e66(X86 *RECOMP_CTX c) {
    {   /* 005b0e66 INC EDI */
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
    {   /* 005b0e67 CMP EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5b0e6au; recomp_jump(c, 0x5b0e16u); return; }  /* 005b0e6a JL 0x5b0e16 */
    c->eip = 0x5b0e6au; recomp_jump(c, 0x5b0e6cu); return;
}
__attribute__((noinline)) void fn_005b0e6c(X86 *RECOMP_CTX c) {
    c->r[3] = 0x64u;  /* 005b0e6c MOV EBX,0x64 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x4u));  /* 005b0e71 MOV dword ptr [ESP + 0x10],0x4 */
    c->r[4] = c->r[4];  /* 005b0e79 LEA ESP,dword ptr [ESP] */
    c->eip = 0x5b0e79u; recomp_jump(c, 0x5b0e80u); return;
}
__attribute__((noinline)) void fn_005b0e80(X86 *RECOMP_CTX c) {
    {   /* 005b0e80 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0e82 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0e87u);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x5b0e82u; recomp_jump(c, 0x5b0e87u); return;
}
__attribute__((noinline)) void fn_005b0e87(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad7ee4u));  /* 005b0e87 FLD float ptr [0xad7ee4] */
    c->r[5] = c->r[0];  /* 005b0e8d MOV EBP,EAX */
    {   /* 005b0e8f CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0e94u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b0e8fu; recomp_jump(c, 0x5b0e94u); return;
}
__attribute__((noinline)) void fn_005b0e94(X86 *RECOMP_CTX c) {
    {   /* 005b0e94 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0e95 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0e9au);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x5b0e95u; recomp_jump(c, 0x5b0e9au); return;
}
__attribute__((noinline)) void fn_005b0e9a(X86 *RECOMP_CTX c) {
    {   /* 005b0e9a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005b0e9b MOV EDI,EAX */
    {   /* 005b0e9d CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0ea2u);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x5b0e9du; recomp_jump(c, 0x5b0ea2u); return;
}
__attribute__((noinline)) void fn_005b0ea2(X86 *RECOMP_CTX c) {
    {   /* 005b0ea2 ADD ESP,0xc */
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
    {   /* 005b0ea5 AND EDI,0x3 */
        uint32_t r_ = (c->r[7] & 0x3u) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = 0x0u;  /* 005b0ea8 MOV EBP,0x0 */
    c->r[0] = c->r[5];  /* 005b0ead MOV EAX,EBP */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5b0eafu; recomp_jump(c, 0x5b0ec8u); return; }  /* 005b0eaf JL 0x5b0ec8 */
    c->eip = 0x5b0eafu; recomp_jump(c, 0x5b0eb1u); return;
}
__attribute__((noinline)) void fn_005b0eb1(X86 *RECOMP_CTX c) {
    {   /* 005b0eb1 INC EAX */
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
    {   /* 005b0eb2 CMP EAX,0x3 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5b0eb5u; recomp_jump(c, 0x5b0eb9u); return; }  /* 005b0eb5 JLE 0x5b0eb9 */
    c->eip = 0x5b0eb5u; recomp_jump(c, 0x5b0eb7u); return;
}
__attribute__((noinline)) void fn_005b0eb7(X86 *RECOMP_CTX c) {
    {   /* 005b0eb7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5b0eb7u; recomp_jump(c, 0x5b0eb9u); return;
}
__attribute__((noinline)) void fn_005b0eb9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + c->r[0] * 4u);  /* 005b0eb9 LEA EDX,dword ptr [EAX + EAX*0x4] */
    {   /* 005b0ebc CMP dword ptr [ESI + EDX*0x4 + 0x34],-0x1 */
        uint32_t ad_ = (c->r[6] + c->r[2] * 4u + 0x34u);
        uint32_t a_ = rd32(ad_), b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b0ec1u; recomp_jump(c, 0x5b0ec4u); return; }  /* 005b0ec1 JNE 0x5b0ec4 */
    c->eip = 0x5b0ec1u; recomp_jump(c, 0x5b0ec3u); return;
}
__attribute__((noinline)) void fn_005b0ec3(X86 *RECOMP_CTX c) {
    {   /* 005b0ec3 DEC EDI */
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
    c->eip = 0x5b0ec3u; recomp_jump(c, 0x5b0ec4u); return;
}
__attribute__((noinline)) void fn_005b0ec4(X86 *RECOMP_CTX c) {
    {   /* 005b0ec4 CMP EDI,EBP */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5b0ec6u; recomp_jump(c, 0x5b0eb1u); return; }  /* 005b0ec6 JGE 0x5b0eb1 */
    c->eip = 0x5b0ec6u; recomp_jump(c, 0x5b0ec8u); return;
}
__attribute__((noinline)) void fn_005b0ec8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 005b0ec8 LEA EAX,dword ptr [EAX + EAX*0x4] */
    wr32((c->r[6] + c->r[0] * 4u + 0x34u), (uint32_t)(c->r[3]));  /* 005b0ecb MOV dword ptr [ESI + EAX*0x4 + 0x34],EBX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005b0ecf MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 005b0ed3 SUB EBX,0x19 */
        uint32_t a_ = c->r[3], b_ = 0x19u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b0ed6 DEC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005b0ed7 MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x5b0edbu; recomp_jump(c, 0x5b0e80u); return; }  /* 005b0edb JNE 0x5b0e80 */
    c->eip = 0x5b0edbu; recomp_jump(c, 0x5b0eddu); return;
}
__attribute__((noinline)) void fn_005b0edd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b0edd MOV ECX,ESI */
    {   /* 005b0edf CALL 0x5afab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0ee4u);
        recomp_call(c, 0x5afab0u);
    }
    c->eip = 0x5b0edfu; recomp_jump(c, 0x5b0ee4u); return;
}
__attribute__((noinline)) void fn_005b0ee4(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x30u);  /* 005b0ee4 LEA EDI,dword ptr [ESI + 0x30] */
    c->r[3] = 0x4u;  /* 005b0ee7 MOV EBX,0x4 */
    c->r[4] = c->r[4];  /* 005b0eec LEA ESP,dword ptr [ESP] */
    c->eip = 0x5b0eecu; recomp_jump(c, 0x5b0ef0u); return;
}
__attribute__((noinline)) void fn_005b0ef0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 005b0ef0 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 005b0ef3 ADD EAX,-0x19 */
        uint32_t a_ = c->r[0], b_ = 0xffffffe7u;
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
    {   /* 005b0ef6 CMP EAX,0x4b */
        uint32_t a_ = c->r[0], b_ = 0x4bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5b0ef9u; recomp_jump(c, 0x5b0f4eu); return; }  /* 005b0ef9 JA 0x5b0f4e */
    c->eip = 0x5b0ef9u; recomp_jump(c, 0x5b0efbu); return;
}
__attribute__((noinline)) void fn_005b0efb(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x5b10e8u)));  /* 005b0efb MOVZX ECX,byte ptr [EAX + 0x5b10e8] */
    {   /* 005b0f02 JMP dword ptr [ECX*0x4 + 0x5b10d4] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x5b10d4u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005b0f09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x98u));  /* 005b0f09 MOV ECX,dword ptr [ESI + 0x98] */
    c->eip = 0x5b0f0fu; recomp_jump(c, 0x5b0f35u); return;  /* 005b0f0f JMP 0x5b0f35 */
}
__attribute__((noinline)) void fn_005b0f11(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005b0f11 MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32((c->r[6] + 0x9cu));  /* 005b0f13 MOV ECX,dword ptr [ESI + 0x9c] */
    {   /* 005b0f19 INC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005b0f1a MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x5b0f1eu; recomp_jump(c, 0x5b0f3cu); return;  /* 005b0f1e JMP 0x5b0f3c */
}
__attribute__((noinline)) void fn_005b0f20(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 005b0f20 MOV ECX,dword ptr [EDI] */
    {   /* 005b0f22 INC ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 005b0f23 MOV dword ptr [ESP + 0x10],ECX */
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 005b0f27 MOV ECX,dword ptr [ESI + 0xa0] */
    c->eip = 0x5b0f2du; recomp_jump(c, 0x5b0f3cu); return;  /* 005b0f2d JMP 0x5b0f3c */
}
__attribute__((noinline)) void fn_005b0f2f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa4u));  /* 005b0f2f MOV ECX,dword ptr [ESI + 0xa4] */
    c->eip = 0x5b0f2fu; recomp_jump(c, 0x5b0f35u); return;
}
__attribute__((noinline)) void fn_005b0f35(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005b0f35 MOV EDX,dword ptr [EDI] */
    {   /* 005b0f37 INC EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 005b0f38 MOV dword ptr [ESP + 0x10],EDX */
    c->eip = 0x5b0f38u; recomp_jump(c, 0x5b0f3cu); return;
}
__attribute__((noinline)) void fn_005b0f3c(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005b0f3c FILD dword ptr [ESP + 0x10] */
    {   /* 005b0f40 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0f41 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b0f44 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0f49 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0f4eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0f49u; recomp_jump(c, 0x5b0f4eu); return;
}
__attribute__((noinline)) void fn_005b0f4e(X86 *RECOMP_CTX c) {
    {   /* 005b0f4e ADD EDI,0x14 */
        uint32_t a_ = c->r[7], b_ = 0x14u;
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
    {   /* 005b0f51 DEC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b0f52u; recomp_jump(c, 0x5b0ef0u); return; }  /* 005b0f52 JNE 0x5b0ef0 */
    c->eip = 0x5b0f52u; recomp_jump(c, 0x5b0f54u); return;
}
__attribute__((noinline)) void fn_005b0f54(X86 *RECOMP_CTX c) {
    {   /* 005b0f54 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0f55 CALL 0x5affb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0f5au);
        recomp_call(c, 0x5affb0u);
    }
    c->eip = 0x5b0f55u; recomp_jump(c, 0x5b0f5au); return;
}
__attribute__((noinline)) void fn_005b0f5a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xbcu));  /* 005b0f5a MOV ECX,dword ptr [ESI + 0xbc] */
    {   /* 005b0f60 ADD ESP,0x4 */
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
    {   /* 005b0f63 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0f68 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x88u), (uint32_t)(c->r[5]));  /* 005b0f6d MOV dword ptr [ESI + 0x88],EBP */
    {   /* 005b0f73 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0f78u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0f73u; recomp_jump(c, 0x5b0f78u); return;
}
__attribute__((noinline)) void fn_005b0f78(X86 *RECOMP_CTX c) {
    {   /* 005b0f78 CALL 0x5afdc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0f7du);
        recomp_call(c, 0x5afdc0u);
    }
    c->eip = 0x5b0f78u; recomp_jump(c, 0x5b0f7du); return;
}
__attribute__((noinline)) void fn_005b0f7d(X86 *RECOMP_CTX c) {
    {   /* 005b0f7d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0xb8u));  /* 005b0f7f MOV ECX,dword ptr [ESI + 0xb8] */
    if (!c->eflags_zf) { c->eip = 0x5b0f85u; recomp_jump(c, 0x5b0f8eu); return; }  /* 005b0f85 JNE 0x5b0f8e */
    c->eip = 0x5b0f85u; recomp_jump(c, 0x5b0f87u); return;
}
__attribute__((noinline)) void fn_005b0f87(X86 *RECOMP_CTX c) {
    {   /* 005b0f87 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b0f8cu; recomp_jump(c, 0x5b0f93u); return;  /* 005b0f8c JMP 0x5b0f93 */
}
__attribute__((noinline)) void fn_005b0f8e(X86 *RECOMP_CTX c) {
    {   /* 005b0f8e PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b0f8eu; recomp_jump(c, 0x5b0f93u); return;
}
__attribute__((noinline)) void fn_005b0f93(X86 *RECOMP_CTX c) {
    {   /* 005b0f93 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0f98 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0f9du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0f98u; recomp_jump(c, 0x5b0f9du); return;
}
__attribute__((noinline)) void fn_005b0f9d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b0f9d MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b0fa3 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0fa5 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0faau);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5b0fa5u; recomp_jump(c, 0x5b0faau); return;
}
__attribute__((noinline)) void fn_005b0faa(X86 *RECOMP_CTX c) {
    {   /* 005b0faa CMP EAX,0x1 */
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
    c->r[1] = rd32((c->r[6] + 0xc0u));  /* 005b0fad MOV ECX,dword ptr [ESI + 0xc0] */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5b0fb3u; recomp_jump(c, 0x5b0fd6u); return; }  /* 005b0fb3 JL 0x5b0fd6 */
    c->eip = 0x5b0fb3u; recomp_jump(c, 0x5b0fb5u); return;
}
__attribute__((noinline)) void fn_005b0fb5(X86 *RECOMP_CTX c) {
    {   /* 005b0fb5 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0fba PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0fbf CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0fc4u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0fbfu; recomp_jump(c, 0x5b0fc4u); return;
}
__attribute__((noinline)) void fn_005b0fc4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xc0u));  /* 005b0fc4 MOV ECX,dword ptr [ESI + 0xc0] */
    {   /* 005b0fca PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0fcf PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b0fd4u; recomp_jump(c, 0x5b0fe0u); return;  /* 005b0fd4 JMP 0x5b0fe0 */
}
__attribute__((noinline)) void fn_005b0fd6(X86 *RECOMP_CTX c) {
    {   /* 005b0fd6 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b0fdb PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b0fdbu; recomp_jump(c, 0x5b0fe0u); return;
}
__attribute__((noinline)) void fn_005b0fe0(X86 *RECOMP_CTX c) {
    {   /* 005b0fe0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b0fe5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b0fe0u; recomp_jump(c, 0x5b0fe5u); return;
}
__attribute__((noinline)) void fn_005b0fe5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf058u);  /* 005b0fe5 MOV ECX,dword ptr [0xadf058] */
    c->r[0] = rd32((c->r[6] + 0xd8u));  /* 005b0feb MOV EAX,dword ptr [ESI + 0xd8] */
    c->r[2] = rd32(0xadf1d0u);  /* 005b0ff1 MOV EDX,dword ptr [0xadf1d0] */
    {   /* 005b0ff7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005b0ff8 MOV EDI,EAX */
    {   /* 005b0ffa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005b0ffb MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32(c->r[7]);  /* 005b0fff MOV EAX,dword ptr [EDI] */
    {   /* 005b1001 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b1003 MOV ECX,EDI */
    {   /* 005b1005 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b100bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b1005u; recomp_jump(c, 0x5b100bu); return;
}
__attribute__((noinline)) void fn_005b100b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b100b MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005b1011 MOV EDX,dword ptr [ECX] */
    {   /* 005b1013 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1014 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1016 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b101cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b1016u; recomp_jump(c, 0x5b101cu); return;
}
__attribute__((noinline)) void fn_005b101c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b101c MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b1022 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 005b1023 MOV EAX,dword ptr [EDI] */
    {   /* 005b1025 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b1026 MOV ECX,EDI */
    {   /* 005b1028 CALL dword ptr [EAX + 0x224] */
        uint32_t t_ = rd32((c->r[0] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b102eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b1028u; recomp_jump(c, 0x5b102eu); return;
}
__attribute__((noinline)) void fn_005b102e(X86 *RECOMP_CTX c) {
    {   /* 005b102e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b102f CALL 0x53c870 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1034u);
        recomp_call(c, 0x53c870u);
    }
    c->eip = 0x5b102fu; recomp_jump(c, 0x5b1034u); return;
}
__attribute__((noinline)) void fn_005b1034(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005b1034 MOV dword ptr [ESP + 0x24],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005b1038 FILD dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[5]));  /* 005b103c MOV dword ptr [ESP + 0x24],EBP */
    wr16((c->r[4] + 0x28u), (uint16_t)((uint16_t)c->r[5]));  /* 005b1040 MOV word ptr [ESP + 0x28],BP */
    wrf32((c->r[6] + 0x7cu), fto_float(c, ST(c, 0)));  /* 005b1045 FST float ptr [ESI + 0x7c] */
    wr16((c->r[4] + 0x2au), (uint16_t)((uint16_t)c->r[5]));  /* 005b1048 MOV word ptr [ESP + 0x2a],BP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[5]));  /* 005b104d MOV dword ptr [ESP + 0x34],EBP */
    {   /* 005b1051 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1056u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b1051u; recomp_jump(c, 0x5b1056u); return;
}
__attribute__((noinline)) void fn_005b1056(X86 *RECOMP_CTX c) {
    {   /* 005b1056 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x28u);  /* 005b1057 LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 005b105b PUSH 0x9ec034 */
        uint32_t v_ = 0x9ec034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1060 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1061 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1066u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5b1061u; recomp_jump(c, 0x5b1066u); return;
}
__attribute__((noinline)) void fn_005b1066(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x30u));  /* 005b1066 MOV EDI,dword ptr [ESP + 0x30] */
    c->r[1] = rd32((c->r[6] + 0x90u));  /* 005b106a MOV ECX,dword ptr [ESI + 0x90] */
    {   /* 005b1070 ADD ESP,0x20 */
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
    {   /* 005b1073 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1074 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1079 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b107eu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b1079u; recomp_jump(c, 0x5b107eu); return;
}
__attribute__((noinline)) void fn_005b107e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b107e MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[2] = rd32(0xad51d4u);  /* 005b1084 MOV EDX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005b108a MOV EAX,dword ptr [ECX] */
    {   /* 005b108c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b108d CALL dword ptr [EAX + 0x224] */
        uint32_t t_ = rd32((c->r[0] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b1093u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b108du; recomp_jump(c, 0x5b1093u); return;
}
__attribute__((noinline)) void fn_005b1093(X86 *RECOMP_CTX c) {
    {   /* 005b1093 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xecu), (uint32_t)(c->r[0]));  /* 005b1094 MOV dword ptr [ESI + 0xec],EAX */
    wr32((c->r[6] + 0xf0u), (uint32_t)(c->r[5]));  /* 005b109a MOV dword ptr [ESI + 0xf0],EBP */
    {   /* 005b10a0 CALL 0x5b07e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b10a5u);
        recomp_call(c, 0x5b07e0u);
    }
    c->eip = 0x5b10a0u; recomp_jump(c, 0x5b10a5u); return;
}
__attribute__((noinline)) void fn_005b10a5(X86 *RECOMP_CTX c) {
    {   /* 005b10a5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b10a6 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b10abu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5b10a6u; recomp_jump(c, 0x5b10abu); return;
}
__attribute__((noinline)) void fn_005b10ab(X86 *RECOMP_CTX c) {
    {   /* 005b10ab ADD ESP,0x8 */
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
    {   /* 005b10ae POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b10af POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x5b10afu; recomp_jump(c, 0x5b10b0u); return;
}
__attribute__((noinline)) void fn_005b10b0(X86 *RECOMP_CTX c) {
    {   /* 005b10b0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5b10b0u; recomp_jump(c, 0x5b10b1u); return;
}
__attribute__((noinline)) void fn_005b10b1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005b10b1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005b10b5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005b10b6 MOV dword ptr FS:[0x0],ECX */
    {   /* 005b10bd ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b10c0 RET */
}
__attribute__((noinline)) void fn_005b1140(X86 *RECOMP_CTX c) {
    {   /* 005b1140 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005b1142 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005b1148 PUSH 0x982d68 */
        uint32_t v_ = 0x982d68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b114d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005b114e MOV dword ptr FS:[0x0],ESP */
    {   /* 005b1155 SUB ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    {   /* 005b1158 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1159 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b115a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005b115b MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005b115d MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005b1160 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b1162 CMP EAX,0x2 */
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
    {   /* 005b1165 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b1166u; recomp_jump(c, 0x5b15f0u); return; }  /* 005b1166 JNE 0x5b15f0 */
    c->eip = 0x5b1166u; recomp_jump(c, 0x5b116cu); return;
}
__attribute__((noinline)) void fn_005b116c(X86 *RECOMP_CTX c) {
    {   /* 005b116c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b116e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b116f CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1174u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5b116fu; recomp_jump(c, 0x5b1174u); return;
}
__attribute__((noinline)) void fn_005b1174(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005b1174 MOV EDI,EAX */
    {   /* 005b1176 CALL 0x570b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b117bu);
        recomp_call(c, 0x570b20u);
    }
    c->eip = 0x5b1176u; recomp_jump(c, 0x5b117bu); return;
}
__attribute__((noinline)) void fn_005b117b(X86 *RECOMP_CTX c) {
    {   /* 005b117b FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005b1181 FADD float ptr [EDI + 0x20] */
        double v_ = (double)rdf32((c->r[7] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005b1184 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1189u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b1184u; recomp_jump(c, 0x5b1189u); return;
}
__attribute__((noinline)) void fn_005b1189(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005b1189 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 005b118d CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1192u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5b118du; recomp_jump(c, 0x5b1192u); return;
}
__attribute__((noinline)) void fn_005b1192(X86 *RECOMP_CTX c) {
    {   /* 005b1192 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b1196 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b119bu);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5b1196u; recomp_jump(c, 0x5b119bu); return;
}
__attribute__((noinline)) void fn_005b119b(X86 *RECOMP_CTX c) {
    {   /* 005b119b FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005b11a1 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005b11a4 FSUBR float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005b11a8 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b11adu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b11a8u; recomp_jump(c, 0x5b11adu); return;
}
__attribute__((noinline)) void fn_005b11ad(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005b11ad FILD dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005b11b1 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 005b11b5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b11b6 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 005b11ba MOV ECX,dword ptr [ESP + 0x20] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005b11be FILD dword ptr [ESP + 0x1c] */
    c->r[0] = c->r[4];  /* 005b11c2 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 005b11c4 MOV dword ptr [EAX],ECX */
    c->r[1] = c->r[3];  /* 005b11c6 MOV ECX,EBX */
    {   /* 005b11c8 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 005b11cc MOV EDX,dword ptr [ESP + 0x24] */
    fpush_int(c, (int32_t)rd32((c->r[6] + 0xe0u)));  /* 005b11d0 FILD dword ptr [ESI + 0xe0] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 005b11d6 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 005b11d9 MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = c->r[6];  /* 005b11dc MOV ECX,ESI */
    {   /* 005b11de FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 005b11e2 MOV dword ptr [ESP + 0x28],EBX */
    fpush_int(c, (int32_t)rd32((c->r[6] + 0xe4u)));  /* 005b11e6 FILD dword ptr [ESI + 0xe4] */
    {   /* 005b11ec FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b11f0 CALL 0x5afc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b11f5u);
        recomp_call(c, 0x5afc60u);
    }
    c->eip = 0x5b11f0u; recomp_jump(c, 0x5b11f5u); return;
}
__attribute__((noinline)) void fn_005b11f5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 005b11f5 FLD float ptr [ESP + 0x24] */
    c->r[1] = c->r[0];  /* 005b11f9 MOV ECX,EAX */
    {   /* 005b11fb FSUB float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wr32((c->r[6] + 0x84u), (uint32_t)(c->r[1]));  /* 005b11ff MOV dword ptr [ESI + 0x84],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 005b1205 FLD float ptr [ESP + 0x20] */
    {   /* 005b1209 FSUB float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 005b120d FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 005b120f FMUL ST1 */
    fpush_st(c, 2);  /* 005b1211 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 005b1213 FMUL ST3 */
    {   /* 005b1215 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b1217 FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    fdrop(c);  /* 005b1219 FSTP ST0 */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 005b121b FSQRT */
    fpush_int(c, (int32_t)rd32((c->r[6] + 0xdcu)));  /* 005b121d FILD dword ptr [ESI + 0xdc] */
    fpush_st(c, 1);  /* 005b1223 FLD ST1 */
    {   /* 005b1225 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005b1227 FNSTSW AX */
    {   /* 005b1229 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b122cu; recomp_jump(c, 0x5b1695u); return; }  /* 005b122c JE 0x5b1695 */
    c->eip = 0x5b122cu; recomp_jump(c, 0x5b1232u); return;
}
__attribute__((noinline)) void fn_005b1232(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[6] + 0xe8u)));  /* 005b1232 FILD dword ptr [ESI + 0xe8] */
    fxch(c, 1);  /* 005b1238 FXCH ST0,ST1 */
    {   /* 005b123a FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005b123c FNSTSW AX */
    {   /* 005b123e TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5b1241u; recomp_jump(c, 0x5b1697u); return; }  /* 005b1241 JNP 0x5b1697 */
    c->eip = 0x5b1241u; recomp_jump(c, 0x5b1247u); return;
}
__attribute__((noinline)) void fn_005b1247(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[1] + c->r[1] * 4u);  /* 005b1247 LEA EDX,dword ptr [ECX + ECX*0x4] */
    {   /* 005b124a CMP byte ptr [ESI + EDX*0x4 + 0x38],0x1 */
        uint32_t ad_ = (c->r[6] + c->r[2] * 4u + 0x38u);
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b124fu; recomp_jump(c, 0x5b1697u); return; }  /* 005b124f JE 0x5b1697 */
    c->eip = 0x5b124fu; recomp_jump(c, 0x5b1255u); return;
}
__attribute__((noinline)) void fn_005b1255(X86 *RECOMP_CTX c) {
    {   /* 005b1255 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1257 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b125cu);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5b1257u; recomp_jump(c, 0x5b125cu); return;
}
__attribute__((noinline)) void fn_005b125c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 005b125c MOV EAX,dword ptr [ESI + 0x84] */
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 005b1262 LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[6] + c->r[0] * 4u + 0x38u))) & 0xffu);  /* 005b1265 MOV CL,byte ptr [ESI + EAX*0x4 + 0x38] */
    c->r[0] = (c->r[6] + c->r[0] * 4u + 0x38u);  /* 005b1269 LEA EAX,dword ptr [ESI + EAX*0x4 + 0x38] */
    {   /* 005b126d ADD ESP,0x4 */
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
    {   /* 005b1270 CMP CL,BL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b1272u; recomp_jump(c, 0x5b1343u); return; }  /* 005b1272 JNE 0x5b1343 */
    c->eip = 0x5b1272u; recomp_jump(c, 0x5b1278u); return;
}
__attribute__((noinline)) void fn_005b1278(X86 *RECOMP_CTX c) {
    wr8(c->r[0], (uint8_t)(0x1u));  /* 005b1278 MOV byte ptr [EAX],0x1 */
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 005b127b MOV EAX,dword ptr [ESI + 0x84] */
    c->r[1] = (c->r[0] + c->r[0] * 4u);  /* 005b1281 LEA ECX,dword ptr [EAX + EAX*0x4] */
    c->r[2] = rd32((c->r[6] + c->r[1] * 4u + 0x2cu));  /* 005b1284 MOV EDX,dword ptr [ESI + ECX*0x4 + 0x2c] */
    {   /* 005b1288 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005b1289 MOV ECX,ESI */
    {   /* 005b128b CALL 0x5afce0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1290u);
        recomp_call(c, 0x5afce0u);
    }
    c->eip = 0x5b128bu; recomp_jump(c, 0x5b1290u); return;
}
__attribute__((noinline)) void fn_005b1290(X86 *RECOMP_CTX c) {
    {   /* 005b1290 FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 005b1296 MOV EAX,dword ptr [ESI + 0x84] */
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 005b129c LEA EAX,dword ptr [EAX + EAX*0x4] */
    fpush_int(c, (int32_t)rd32((c->r[6] + c->r[0] * 4u + 0x34u)));  /* 005b129f FILD dword ptr [ESI + EAX*0x4 + 0x34] */
    {   /* 005b12a3 FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005b12a9 FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b12ab FMUL float ptr [ESI + 0x7c] */
        double v_ = (double)rdf32((c->r[6] + 0x7cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005b12ae CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b12b3u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b12aeu; recomp_jump(c, 0x5b12b3u); return;
}
__attribute__((noinline)) void fn_005b12b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b12b3 MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[2] = rd32(c->r[1]);  /* 005b12b9 MOV EDX,dword ptr [ECX] */
    c->r[7] = c->r[0];  /* 005b12bb MOV EDI,EAX */
    c->r[0] = rd32(0xad51d4u);  /* 005b12bd MOV EAX,dword ptr [0xad51d4] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 005b12c2 MOV dword ptr [ESP + 0x14],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005b12c6 FILD dword ptr [ESP + 0x14] */
    {   /* 005b12ca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b12cb FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b12ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b12cf CALL dword ptr [EDX + 0x374] */
        uint32_t t_ = rd32((c->r[2] + 0x374u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b12d5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b12cfu; recomp_jump(c, 0x5b12d5u); return;
}
__attribute__((noinline)) void fn_005b12d5(X86 *RECOMP_CTX c) {
    {   /* 005b12d5 ADD dword ptr [ESI + 0xf8],EDI */
        uint32_t ad_ = (c->r[6] + 0xf8u);
        uint32_t a_ = rd32(ad_), b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 005b12db MOV dword ptr [ESP + 0x14],EBX */
    wr16((c->r[4] + 0x18u), (uint16_t)((uint16_t)c->r[3]));  /* 005b12df MOV word ptr [ESP + 0x18],BX */
    wr16((c->r[4] + 0x1au), (uint16_t)((uint16_t)c->r[3]));  /* 005b12e4 MOV word ptr [ESP + 0x1a],BX */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b12e9 MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[0] = rd32(0xad51d4u);  /* 005b12ef MOV EAX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005b12f4 MOV EDX,dword ptr [ECX] */
    {   /* 005b12f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[3]));  /* 005b12f7 MOV dword ptr [ESP + 0x38],EBX */
    {   /* 005b12fb CALL dword ptr [EDX + 0x224] */
        uint32_t t_ = rd32((c->r[2] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b1301u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b12fbu; recomp_jump(c, 0x5b1301u); return;
}
__attribute__((noinline)) void fn_005b1301(X86 *RECOMP_CTX c) {
    {   /* 005b1301 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 005b1302 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 005b1306 PUSH 0x9ec034 */
        uint32_t v_ = 0x9ec034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b130b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b130c CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1311u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5b130cu; recomp_jump(c, 0x5b1311u); return;
}
__attribute__((noinline)) void fn_005b1311(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 005b1311 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[6] + 0xccu));  /* 005b1315 MOV ECX,dword ptr [ESI + 0xcc] */
    {   /* 005b131b ADD ESP,0xc */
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
    {   /* 005b131e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b131f PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1324 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1329u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b1324u; recomp_jump(c, 0x5b1329u); return;
}
__attribute__((noinline)) void fn_005b1329(X86 *RECOMP_CTX c) {
    {   /* 005b1329 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005b132b MOV ECX,ESI */
    {   /* 005b132d CALL 0x5afb30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1332u);
        recomp_call(c, 0x5afb30u);
    }
    c->eip = 0x5b132du; recomp_jump(c, 0x5b1332u); return;
}
__attribute__((noinline)) void fn_005b1332(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 005b1332 LEA ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 005b1336 MOV dword ptr [ESP + 0x34],0xffffffff */
    {   /* 005b133e CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1343u);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x5b133eu; recomp_jump(c, 0x5b1343u); return;
}
__attribute__((noinline)) void fn_005b1343(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 005b1343 MOV EAX,dword ptr [ESI + 0x84] */
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 005b1349 LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[2] = (c->r[6] + c->r[0] * 4u);  /* 005b134c LEA EDX,dword ptr [ESI + EAX*0x4] */
    c->r[0] = rd32((c->r[2] + 0x2cu));  /* 005b134f MOV EAX,dword ptr [EDX + 0x2c] */
    {   /* 005b1352 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5b1355u; recomp_jump(c, 0x5b1369u); return; }  /* 005b1355 JNE 0x5b1369 */
    c->eip = 0x5b1355u; recomp_jump(c, 0x5b1357u); return;
}
__attribute__((noinline)) void fn_005b1357(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[2] + 0x30u));  /* 005b1357 MOV ECX,dword ptr [EDX + 0x30] */
    {   /* 005b135a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b135c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005b135d MOV ECX,ESI */
    {   /* 005b135f CALL 0x5b0190 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1364u);
        recomp_call(c, 0x5b0190u);
    }
    c->eip = 0x5b135fu; recomp_jump(c, 0x5b1364u); return;
}
__attribute__((noinline)) void fn_005b1364(X86 *RECOMP_CTX c) {
    c->eip = 0x5b1364u; recomp_jump(c, 0x5b151fu); return;  /* 005b1364 JMP 0x5b151f */
}
__attribute__((noinline)) void fn_005b1369(X86 *RECOMP_CTX c) {
    {   /* 005b1369 CMP EAX,0x1 */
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
    c->r[2] = rd32((c->r[2] + 0x30u));  /* 005b136c MOV EDX,dword ptr [EDX + 0x30] */
    if (!c->eflags_zf) { c->eip = 0x5b136fu; recomp_jump(c, 0x5b142au); return; }  /* 005b136f JNE 0x5b142a */
    c->eip = 0x5b136fu; recomp_jump(c, 0x5b1375u); return;
}
__attribute__((noinline)) void fn_005b1375(X86 *RECOMP_CTX c) {
    {   /* 005b1375 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b1377 CMP EDX,0x6 */
        uint32_t a_ = c->r[2], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5b137au; recomp_jump(c, 0x5b13a3u); return; }  /* 005b137a JA 0x5b13a3 */
    c->eip = 0x5b137au; recomp_jump(c, 0x5b137cu); return;
}
__attribute__((noinline)) void fn_005b137c(X86 *RECOMP_CTX c) {
    {   /* 005b137c JMP dword ptr [EDX*0x4 + 0x5b16ac] */
        uint32_t t_ = rd32((c->r[2] * 4u + 0x5b16acu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005b1383(X86 *RECOMP_CTX c) {
    {   /* 005b1383 PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b1385u; recomp_jump(c, 0x5b1399u); return;  /* 005b1385 JMP 0x5b1399 */
}
__attribute__((noinline)) void fn_005b1387(X86 *RECOMP_CTX c) {
    {   /* 005b1387 PUSH 0x21 */
        uint32_t v_ = 0x21u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b1389u; recomp_jump(c, 0x5b1399u); return;  /* 005b1389 JMP 0x5b1399 */
}
__attribute__((noinline)) void fn_005b138b(X86 *RECOMP_CTX c) {
    {   /* 005b138b PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b138du; recomp_jump(c, 0x5b1399u); return;  /* 005b138d JMP 0x5b1399 */
}
__attribute__((noinline)) void fn_005b138f(X86 *RECOMP_CTX c) {
    {   /* 005b138f PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b1391u; recomp_jump(c, 0x5b1399u); return;  /* 005b1391 JMP 0x5b1399 */
}
__attribute__((noinline)) void fn_005b1393(X86 *RECOMP_CTX c) {
    {   /* 005b1393 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b1395u; recomp_jump(c, 0x5b1399u); return;  /* 005b1395 JMP 0x5b1399 */
}
__attribute__((noinline)) void fn_005b1397(X86 *RECOMP_CTX c) {
    {   /* 005b1397 PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b1397u; recomp_jump(c, 0x5b1399u); return;
}
__attribute__((noinline)) void fn_005b1399(X86 *RECOMP_CTX c) {
    {   /* 005b1399 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b139b CALL 0x523c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b13a0u);
        recomp_call(c, 0x523c90u);
    }
    c->eip = 0x5b139bu; recomp_jump(c, 0x5b13a0u); return;
}
__attribute__((noinline)) void fn_005b13a0(X86 *RECOMP_CTX c) {
    {   /* 005b13a0 ADD ESP,0x8 */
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
    c->eip = 0x5b13a0u; recomp_jump(c, 0x5b13a3u); return;
}
__attribute__((noinline)) void fn_005b13a3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51d4u);  /* 005b13a3 MOV EDX,dword ptr [0xad51d4] */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b13a9 MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005b13af PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b13b0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b13b1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b13b2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b13b3 MOV ECX,EAX */
    {   /* 005b13b5 CALL 0x524710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b13bau);
        recomp_call(c, 0x524710u);
    }
    c->eip = 0x5b13b5u; recomp_jump(c, 0x5b13bau); return;
}
__attribute__((noinline)) void fn_005b13ba(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005b13ba MOV EBP,EAX */
    {   /* 005b13bc CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b13beu; recomp_jump(c, 0x5b151fu); return; }  /* 005b13be JE 0x5b151f */
    c->eip = 0x5b13beu; recomp_jump(c, 0x5b13c4u); return;
}
__attribute__((noinline)) void fn_005b13c4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005b13c4 MOV ECX,EBP */
    {   /* 005b13c6 CALL 0x69e850 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b13cbu);
        recomp_call(c, 0x69e850u);
    }
    c->eip = 0x5b13c6u; recomp_jump(c, 0x5b13cbu); return;
}
__attribute__((noinline)) void fn_005b13cb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005b13cb MOV ECX,EBP */
    {   /* 005b13cd CALL 0x69e1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b13d2u);
        recomp_call(c, 0x69e1a0u);
    }
    c->eip = 0x5b13cdu; recomp_jump(c, 0x5b13d2u); return;
}
__attribute__((noinline)) void fn_005b13d2(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005b13d2 MOV EDI,EAX */
    {   /* 005b13d4 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b13d6u; recomp_jump(c, 0x5b150fu); return; }  /* 005b13d6 JE 0x5b150f */
    c->eip = 0x5b13d6u; recomp_jump(c, 0x5b13dcu); return;
}
__attribute__((noinline)) void fn_005b13dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b13dc MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005b13e2 CALL 0x5d5990 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b13e7u);
        recomp_call(c, 0x5d5990u);
    }
    c->eip = 0x5b13e2u; recomp_jump(c, 0x5b13e7u); return;
}
__attribute__((noinline)) void fn_005b13e7(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0x1dbu), (uint8_t)((uint8_t)c->r[3]));  /* 005b13e7 MOV byte ptr [EAX + 0x1db],BL */
    c->r[2] = rd32((c->r[6] + 0xd8u));  /* 005b13ed MOV EDX,dword ptr [ESI + 0xd8] */
    wr32((c->r[2] + 0x70u), (uint32_t)(0x7u));  /* 005b13f3 MOV dword ptr [EDX + 0x70],0x7 */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b13fa MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[2] = rd32(0xad7ee4u);  /* 005b1400 MOV EDX,dword ptr [0xad7ee4] */
    c->r[0] = rd32(c->r[1]);  /* 005b1406 MOV EAX,dword ptr [ECX] */
    {   /* 005b1408 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1409 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b140a CALL dword ptr [EAX + 0x304] */
        uint32_t t_ = rd32((c->r[0] + 0x304u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b1410u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b140au; recomp_jump(c, 0x5b1410u); return;
}
__attribute__((noinline)) void fn_005b1410(X86 *RECOMP_CTX c) {
    {   /* 005b1410 CMP byte ptr [0xae14a8],BL */
        uint32_t ad_ = 0xae14a8u;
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
    if (c->eflags_zf) { c->eip = 0x5b1416u; recomp_jump(c, 0x5b150fu); return; }  /* 005b1416 JE 0x5b150f */
    c->eip = 0x5b1416u; recomp_jump(c, 0x5b141cu); return;
}
__attribute__((noinline)) void fn_005b141c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xd8u));  /* 005b141c MOV EAX,dword ptr [ESI + 0xd8] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 005b1422 MOV ECX,dword ptr [EAX + 0x58] */
    c->eip = 0x5b1425u; recomp_jump(c, 0x5b14f4u); return;  /* 005b1425 JMP 0x5b14f4 */
}
__attribute__((noinline)) void fn_005b142a(X86 *RECOMP_CTX c) {
    {   /* 005b142a CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x5b142du; recomp_jump(c, 0x5b144du); return; }  /* 005b142d JNE 0x5b144d */
    c->eip = 0x5b142du; recomp_jump(c, 0x5b142fu); return;
}
__attribute__((noinline)) void fn_005b142f(X86 *RECOMP_CTX c) {
    {   /* 005b142f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b1431 CMP EDX,0x6 */
        uint32_t a_ = c->r[2], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5b1434u; recomp_jump(c, 0x5b147bu); return; }  /* 005b1434 JA 0x5b147b */
    c->eip = 0x5b1434u; recomp_jump(c, 0x5b1436u); return;
}
__attribute__((noinline)) void fn_005b1436(X86 *RECOMP_CTX c) {
    {   /* 005b1436 JMP dword ptr [EDX*0x4 + 0x5b16c8] */
        uint32_t t_ = rd32((c->r[2] * 4u + 0x5b16c8u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005b143d(X86 *RECOMP_CTX c) {
    {   /* 005b143d PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b143fu; recomp_jump(c, 0x5b1471u); return;  /* 005b143f JMP 0x5b1471 */
}
__attribute__((noinline)) void fn_005b1441(X86 *RECOMP_CTX c) {
    {   /* 005b1441 PUSH 0x23 */
        uint32_t v_ = 0x23u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b1443u; recomp_jump(c, 0x5b1471u); return;  /* 005b1443 JMP 0x5b1471 */
}
__attribute__((noinline)) void fn_005b1445(X86 *RECOMP_CTX c) {
    {   /* 005b1445 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b1447u; recomp_jump(c, 0x5b1471u); return;  /* 005b1447 JMP 0x5b1471 */
}
__attribute__((noinline)) void fn_005b1449(X86 *RECOMP_CTX c) {
    {   /* 005b1449 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b144bu; recomp_jump(c, 0x5b1471u); return;  /* 005b144b JMP 0x5b1471 */
}
__attribute__((noinline)) void fn_005b144d(X86 *RECOMP_CTX c) {
    {   /* 005b144d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b144f CMP EDX,0x6 */
        uint32_t a_ = c->r[2], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5b1452u; recomp_jump(c, 0x5b147bu); return; }  /* 005b1452 JA 0x5b147b */
    c->eip = 0x5b1452u; recomp_jump(c, 0x5b1454u); return;
}
__attribute__((noinline)) void fn_005b1454(X86 *RECOMP_CTX c) {
    {   /* 005b1454 JMP dword ptr [EDX*0x4 + 0x5b16e4] */
        uint32_t t_ = rd32((c->r[2] * 4u + 0x5b16e4u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005b145b(X86 *RECOMP_CTX c) {
    {   /* 005b145b PUSH 0x16 */
        uint32_t v_ = 0x16u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b145du; recomp_jump(c, 0x5b1471u); return;  /* 005b145d JMP 0x5b1471 */
}
__attribute__((noinline)) void fn_005b145f(X86 *RECOMP_CTX c) {
    {   /* 005b145f PUSH 0x22 */
        uint32_t v_ = 0x22u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b1461u; recomp_jump(c, 0x5b1471u); return;  /* 005b1461 JMP 0x5b1471 */
}
__attribute__((noinline)) void fn_005b1463(X86 *RECOMP_CTX c) {
    {   /* 005b1463 PUSH 0x1a */
        uint32_t v_ = 0x1au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b1465u; recomp_jump(c, 0x5b1471u); return;  /* 005b1465 JMP 0x5b1471 */
}
__attribute__((noinline)) void fn_005b1467(X86 *RECOMP_CTX c) {
    {   /* 005b1467 PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b1469u; recomp_jump(c, 0x5b1471u); return;  /* 005b1469 JMP 0x5b1471 */
}
__attribute__((noinline)) void fn_005b146b(X86 *RECOMP_CTX c) {
    {   /* 005b146b PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b146du; recomp_jump(c, 0x5b1471u); return;  /* 005b146d JMP 0x5b1471 */
}
__attribute__((noinline)) void fn_005b146f(X86 *RECOMP_CTX c) {
    {   /* 005b146f PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b146fu; recomp_jump(c, 0x5b1471u); return;
}
__attribute__((noinline)) void fn_005b1471(X86 *RECOMP_CTX c) {
    {   /* 005b1471 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1473 CALL 0x523c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1478u);
        recomp_call(c, 0x523c90u);
    }
    c->eip = 0x5b1473u; recomp_jump(c, 0x5b1478u); return;
}
__attribute__((noinline)) void fn_005b1478(X86 *RECOMP_CTX c) {
    {   /* 005b1478 ADD ESP,0x8 */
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
    c->eip = 0x5b1478u; recomp_jump(c, 0x5b147bu); return;
}
__attribute__((noinline)) void fn_005b147b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b147b MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32((c->r[6] + 0xd8u));  /* 005b1481 MOV EDX,dword ptr [ESI + 0xd8] */
    {   /* 005b1487 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1488 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1489 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b148a MOV ECX,EAX */
    {   /* 005b148c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b148d CALL 0x524710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1492u);
        recomp_call(c, 0x524710u);
    }
    c->eip = 0x5b148du; recomp_jump(c, 0x5b1492u); return;
}
__attribute__((noinline)) void fn_005b1492(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005b1492 MOV EBP,EAX */
    {   /* 005b1494 CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b1496u; recomp_jump(c, 0x5b151fu); return; }  /* 005b1496 JE 0x5b151f */
    c->eip = 0x5b1496u; recomp_jump(c, 0x5b149cu); return;
}
__attribute__((noinline)) void fn_005b149c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005b149c MOV ECX,EBP */
    {   /* 005b149e CALL 0x69e850 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b14a3u);
        recomp_call(c, 0x69e850u);
    }
    c->eip = 0x5b149eu; recomp_jump(c, 0x5b14a3u); return;
}
__attribute__((noinline)) void fn_005b14a3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005b14a3 MOV ECX,EBP */
    {   /* 005b14a5 CALL 0x69e1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b14aau);
        recomp_call(c, 0x69e1a0u);
    }
    c->eip = 0x5b14a5u; recomp_jump(c, 0x5b14aau); return;
}
__attribute__((noinline)) void fn_005b14aa(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005b14aa MOV EDI,EAX */
    {   /* 005b14ac CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b14aeu; recomp_jump(c, 0x5b150fu); return; }  /* 005b14ae JE 0x5b150f */
    c->eip = 0x5b14aeu; recomp_jump(c, 0x5b14b0u); return;
}
__attribute__((noinline)) void fn_005b14b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b14b0 MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005b14b6 CALL 0x5d5990 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b14bbu);
        recomp_call(c, 0x5d5990u);
    }
    c->eip = 0x5b14b6u; recomp_jump(c, 0x5b14bbu); return;
}
__attribute__((noinline)) void fn_005b14bb(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0x1dbu), (uint8_t)((uint8_t)c->r[3]));  /* 005b14bb MOV byte ptr [EAX + 0x1db],BL */
    c->r[0] = rd32((c->r[6] + 0xd8u));  /* 005b14c1 MOV EAX,dword ptr [ESI + 0xd8] */
    wr32((c->r[0] + 0x70u), (uint32_t)(0x7u));  /* 005b14c7 MOV dword ptr [EAX + 0x70],0x7 */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b14ce MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[0] = rd32(0xad7ee4u);  /* 005b14d4 MOV EAX,dword ptr [0xad7ee4] */
    c->r[2] = rd32(c->r[1]);  /* 005b14d9 MOV EDX,dword ptr [ECX] */
    {   /* 005b14db PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b14dc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b14dd CALL dword ptr [EDX + 0x304] */
        uint32_t t_ = rd32((c->r[2] + 0x304u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b14e3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b14ddu; recomp_jump(c, 0x5b14e3u); return;
}
__attribute__((noinline)) void fn_005b14e3(X86 *RECOMP_CTX c) {
    {   /* 005b14e3 CMP byte ptr [0xae14a8],BL */
        uint32_t ad_ = 0xae14a8u;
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
    if (c->eflags_zf) { c->eip = 0x5b14e9u; recomp_jump(c, 0x5b150fu); return; }  /* 005b14e9 JE 0x5b150f */
    c->eip = 0x5b14e9u; recomp_jump(c, 0x5b14ebu); return;
}
__attribute__((noinline)) void fn_005b14eb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b14eb MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[1] = rd32((c->r[1] + 0x58u));  /* 005b14f1 MOV ECX,dword ptr [ECX + 0x58] */
    c->eip = 0x5b14f1u; recomp_jump(c, 0x5b14f4u); return;
}
__attribute__((noinline)) void fn_005b14f4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 005b14f4 MOV EDX,dword ptr [ECX] */
    c->r[7] = rd32(c->r[7]);  /* 005b14f6 MOV EDI,dword ptr [EDI] */
    {   /* 005b14f8 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b14fd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b14fe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b14ff CALL dword ptr [EDX + 0x338] */
        uint32_t t_ = rd32((c->r[2] + 0x338u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b1505u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b14ffu; recomp_jump(c, 0x5b1505u); return;
}
__attribute__((noinline)) void fn_005b1505(X86 *RECOMP_CTX c) {
    {   /* 005b1505 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1506 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1507 CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b150cu);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x5b1507u; recomp_jump(c, 0x5b150cu); return;
}
__attribute__((noinline)) void fn_005b150c(X86 *RECOMP_CTX c) {
    {   /* 005b150c ADD ESP,0x10 */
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
    c->eip = 0x5b150cu; recomp_jump(c, 0x5b150fu); return;
}
__attribute__((noinline)) void fn_005b150f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005b150f MOV ECX,EBP */
    {   /* 005b1511 CALL 0x69ee80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1516u);
        recomp_call(c, 0x69ee80u);
    }
    c->eip = 0x5b1511u; recomp_jump(c, 0x5b1516u); return;
}
__attribute__((noinline)) void fn_005b1516(X86 *RECOMP_CTX c) {
    {   /* 005b1516 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1517 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b151cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5b1517u; recomp_jump(c, 0x5b151cu); return;
}
__attribute__((noinline)) void fn_005b151c(X86 *RECOMP_CTX c) {
    {   /* 005b151c ADD ESP,0x4 */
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
    c->eip = 0x5b151cu; recomp_jump(c, 0x5b151fu); return;
}
__attribute__((noinline)) void fn_005b151f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 005b151f MOV EAX,dword ptr [ESI + 0x84] */
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 005b1525 LEA EAX,dword ptr [EAX + EAX*0x4] */
    {   /* 005b1528 CMP dword ptr [ESI + EAX*0x4 + 0x30],0x1 */
        uint32_t ad_ = (c->r[6] + c->r[0] * 4u + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x5b152du; recomp_jump(c, 0x5b153au); return; }  /* 005b152d JNE 0x5b153a */
    c->eip = 0x5b152du; recomp_jump(c, 0x5b152fu); return;
}
__attribute__((noinline)) void fn_005b152f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 005b152f MOV EAX,dword ptr [0xad51d4] */
    {   /* 005b1534 INC dword ptr [EAX + 0x6bc] */
        uint32_t ad_ = (c->r[0] + 0x6bcu);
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
    c->eip = 0x5b1534u; recomp_jump(c, 0x5b153au); return;
}
__attribute__((noinline)) void fn_005b153a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005b153a MOV DL,0x1 */
    c->r[0] = (c->r[6] + 0x38u);  /* 005b153c LEA EAX,dword ptr [ESI + 0x38] */
    c->r[1] = 0x4u;  /* 005b153f MOV ECX,0x4 */
    c->eip = 0x5b153fu; recomp_jump(c, 0x5b1544u); return;
}
__attribute__((noinline)) void fn_005b1544(X86 *RECOMP_CTX c) {
    {   /* 005b1544 CMP byte ptr [EAX],BL */
        uint32_t ad_ = c->r[0];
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
    if (!c->eflags_zf) { c->eip = 0x5b1546u; recomp_jump(c, 0x5b154au); return; }  /* 005b1546 JNE 0x5b154a */
    c->eip = 0x5b1546u; recomp_jump(c, 0x5b1548u); return;
}
__attribute__((noinline)) void fn_005b1548(X86 *RECOMP_CTX c) {
    {   /* 005b1548 XOR DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] ^ (uint8_t)c->r[2]) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5b1548u; recomp_jump(c, 0x5b154au); return;
}
__attribute__((noinline)) void fn_005b154a(X86 *RECOMP_CTX c) {
    {   /* 005b154a ADD EAX,0x14 */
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
    {   /* 005b154d DEC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b154eu; recomp_jump(c, 0x5b1544u); return; }  /* 005b154e JNE 0x5b1544 */
    c->eip = 0x5b154eu; recomp_jump(c, 0x5b1550u); return;
}
__attribute__((noinline)) void fn_005b1550(X86 *RECOMP_CTX c) {
    {   /* 005b1550 CMP DL,0x1 */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b1553u; recomp_jump(c, 0x5b1678u); return; }  /* 005b1553 JNE 0x5b1678 */
    c->eip = 0x5b1553u; recomp_jump(c, 0x5b1559u); return;
}
__attribute__((noinline)) void fn_005b1559(X86 *RECOMP_CTX c) {
    {   /* 005b1559 CMP dword ptr [ESI + 0xf0],EBX */
        uint32_t ad_ = (c->r[6] + 0xf0u);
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
    if (!c->eflags_zf) { c->eip = 0x5b155fu; recomp_jump(c, 0x5b157du); return; }  /* 005b155f JNE 0x5b157d */
    c->eip = 0x5b155fu; recomp_jump(c, 0x5b1561u); return;
}
__attribute__((noinline)) void fn_005b1561(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b1561 MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[0] = rd32(0xad51d4u);  /* 005b1567 MOV EAX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005b156c MOV EDX,dword ptr [ECX] */
    {   /* 005b156e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b156f CALL dword ptr [EDX + 0x224] */
        uint32_t t_ = rd32((c->r[2] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b1575u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b156fu; recomp_jump(c, 0x5b1575u); return;
}
__attribute__((noinline)) void fn_005b1575(X86 *RECOMP_CTX c) {
    {   /* 005b1575 CMP dword ptr [ESI + 0xec],EAX */
        uint32_t ad_ = (c->r[6] + 0xecu);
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
    if (c->eflags_zf) { c->eip = 0x5b157bu; recomp_jump(c, 0x5b158fu); return; }  /* 005b157b JE 0x5b158f */
    c->eip = 0x5b157bu; recomp_jump(c, 0x5b157du); return;
}
__attribute__((noinline)) void fn_005b157d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b157d MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005b1583 MOV EDX,dword ptr [ECX] */
    {   /* 005b1585 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1586 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1587 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1589 CALL dword ptr [EDX + 0x39c] */
        uint32_t t_ = rd32((c->r[2] + 0x39cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5b158fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b1589u; recomp_jump(c, 0x5b158fu); return;
}
__attribute__((noinline)) void fn_005b158f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xbcu));  /* 005b158f MOV ECX,dword ptr [ESI + 0xbc] */
    {   /* 005b1595 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b159a PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b159f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b15a4u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b159fu; recomp_jump(c, 0x5b15a4u); return;
}
__attribute__((noinline)) void fn_005b15a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xc4u));  /* 005b15a4 MOV ECX,dword ptr [ESI + 0xc4] */
    {   /* 005b15aa PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b15af PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b15b4 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b15b9u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b15b4u; recomp_jump(c, 0x5b15b9u); return;
}
__attribute__((noinline)) void fn_005b15b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xc0u));  /* 005b15b9 MOV ECX,dword ptr [ESI + 0xc0] */
    {   /* 005b15bf PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b15c4 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b15c9 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b15ceu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b15c9u; recomp_jump(c, 0x5b15ceu); return;
}
__attribute__((noinline)) void fn_005b15ce(X86 *RECOMP_CTX c) {
    {   /* 005b15ce CALL 0x5b0dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b15d3u);
        recomp_call(c, 0x5b0dd0u);
    }
    c->eip = 0x5b15ceu; recomp_jump(c, 0x5b15d3u); return;
}
__attribute__((noinline)) void fn_005b15d3(X86 *RECOMP_CTX c) {
    {   /* 005b15d3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b15d5 CALL 0x5b07e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b15dau);
        recomp_call(c, 0x5b07e0u);
    }
    c->eip = 0x5b15d5u; recomp_jump(c, 0x5b15dau); return;
}
__attribute__((noinline)) void fn_005b15da(X86 *RECOMP_CTX c) {
    {   /* 005b15da ADD ESP,0x4 */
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
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 005b15dd MOV ECX,dword ptr [ESP + 0x2c] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005b15e1 MOV dword ptr FS:[0x0],ECX */
    {   /* 005b15e8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b15e9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005b15ea POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005b15eb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005b15ec ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b15ef RET */
}
__attribute__((noinline)) void fn_005b15f0(X86 *RECOMP_CTX c) {
    {   /* 005b15f0 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5b15f2u; recomp_jump(c, 0x5b1678u); return; }  /* 005b15f2 JNE 0x5b1678 */
    c->eip = 0x5b15f2u; recomp_jump(c, 0x5b15f8u); return;
}
__attribute__((noinline)) void fn_005b15f8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xc4u));  /* 005b15f8 MOV ECX,dword ptr [ESI + 0xc4] */
    {   /* 005b15fe PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1603 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[6] + 0x8cu), (uint8_t)(0x1u));  /* 005b1608 MOV byte ptr [ESI + 0x8c],0x1 */
    {   /* 005b160f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1614u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b160fu; recomp_jump(c, 0x5b1614u); return;
}
__attribute__((noinline)) void fn_005b1614(X86 *RECOMP_CTX c) {
    {   /* 005b1614 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1616 CALL 0x5affb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b161bu);
        recomp_call(c, 0x5affb0u);
    }
    c->eip = 0x5b1616u; recomp_jump(c, 0x5b161bu); return;
}
__attribute__((noinline)) void fn_005b161b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xbcu));  /* 005b161b MOV ECX,dword ptr [ESI + 0xbc] */
    {   /* 005b1621 ADD ESP,0x4 */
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
    {   /* 005b1624 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1629 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b162e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1633u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b162eu; recomp_jump(c, 0x5b1633u); return;
}
__attribute__((noinline)) void fn_005b1633(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7ee8u);  /* 005b1633 MOV EAX,dword ptr [0xad7ee8] */
    wr32((c->r[6] + 0x80u), (uint32_t)(c->r[0]));  /* 005b1638 MOV dword ptr [ESI + 0x80],EAX */
    wr32((c->r[6] + 0xf8u), (uint32_t)(c->r[3]));  /* 005b163e MOV dword ptr [ESI + 0xf8],EBX */
    c->r[1] = rd32(0xad51d4u);  /* 005b1644 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b164a PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b164c CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1651u);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5b164cu; recomp_jump(c, 0x5b1651u); return;
}
__attribute__((noinline)) void fn_005b1651(X86 *RECOMP_CTX c) {
    {   /* 005b1651 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0xc0u));  /* 005b1653 MOV ECX,dword ptr [ESI + 0xc0] */
    if (!c->eflags_zf) { c->eip = 0x5b1659u; recomp_jump(c, 0x5b1662u); return; }  /* 005b1659 JNE 0x5b1662 */
    c->eip = 0x5b1659u; recomp_jump(c, 0x5b165bu); return;
}
__attribute__((noinline)) void fn_005b165b(X86 *RECOMP_CTX c) {
    {   /* 005b165b PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b1660u; recomp_jump(c, 0x5b1667u); return;  /* 005b1660 JMP 0x5b1667 */
}
__attribute__((noinline)) void fn_005b1662(X86 *RECOMP_CTX c) {
    {   /* 005b1662 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b1662u; recomp_jump(c, 0x5b1667u); return;
}
__attribute__((noinline)) void fn_005b1667(X86 *RECOMP_CTX c) {
    {   /* 005b1667 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b166c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1671u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b166cu; recomp_jump(c, 0x5b1671u); return;
}
__attribute__((noinline)) void fn_005b1671(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x28u), (uint32_t)(0x2u));  /* 005b1671 MOV dword ptr [ESI + 0x28],0x2 */
    c->eip = 0x5b1671u; recomp_jump(c, 0x5b1678u); return;
}
__attribute__((noinline)) void fn_005b1678(X86 *RECOMP_CTX c) {
    {   /* 005b1678 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b167a CALL 0x5b07e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b167fu);
        recomp_call(c, 0x5b07e0u);
    }
    c->eip = 0x5b167au; recomp_jump(c, 0x5b167fu); return;
}
__attribute__((noinline)) void fn_005b167f(X86 *RECOMP_CTX c) {
    {   /* 005b167f ADD ESP,0x4 */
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
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 005b1682 MOV ECX,dword ptr [ESP + 0x2c] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005b1686 MOV dword ptr FS:[0x0],ECX */
    {   /* 005b168d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b168e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005b168f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005b1690 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005b1691 ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b1694 RET */
}
__attribute__((noinline)) void fn_005b1695(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 005b1695 FSTP ST0 */
    c->eip = 0x5b1695u; recomp_jump(c, 0x5b1697u); return;
}
__attribute__((noinline)) void fn_005b1697(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 005b1697 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 005b169b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b169c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005b169d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005b169e MOV dword ptr FS:[0x0],ECX */
    {   /* 005b16a5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005b16a6 ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b16a9 RET */
}
__attribute__((noinline)) void fn_005b1700(X86 *RECOMP_CTX c) {
    {   /* 005b1700 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 005b1701 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 005b1705 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b1707u; recomp_jump(c, 0x5b170du); return; }  /* 005b1707 JNE 0x5b170d */
    c->eip = 0x5b1707u; recomp_jump(c, 0x5b1709u); return;
}
__attribute__((noinline)) void fn_005b1709(X86 *RECOMP_CTX c) {
    {   /* 005b1709 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b170b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b170c RET */
}
__attribute__((noinline)) void fn_005b170d(X86 *RECOMP_CTX c) {
    {   /* 005b170d PUSH 0x40a */
        uint32_t v_ = 0x40au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1712 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1717u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5b1712u; recomp_jump(c, 0x5b1717u); return;
}
__attribute__((noinline)) void fn_005b1717(X86 *RECOMP_CTX c) {
    {   /* 005b1717 ADD ESP,0x4 */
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
    {   /* 005b171a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b171cu; recomp_jump(c, 0x5b1726u); return; }  /* 005b171c JE 0x5b1726 */
    c->eip = 0x5b171cu; recomp_jump(c, 0x5b171eu); return;
}
__attribute__((noinline)) void fn_005b171e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005b171e MOV EDX,dword ptr [EAX] */
    {   /* 005b1720 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b1722 MOV ECX,EAX */
    {   /* 005b1724 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5b1726u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b1724u; recomp_jump(c, 0x5b1726u); return;
}
__attribute__((noinline)) void fn_005b1726(X86 *RECOMP_CTX c) {
    {   /* 005b1726 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1727 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1728 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b172a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b172c CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1731u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5b172cu; recomp_jump(c, 0x5b1731u); return;
}
__attribute__((noinline)) void fn_005b1731(X86 *RECOMP_CTX c) {
    {   /* 005b1731 ADD ESP,0x8 */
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
    c->r[6] = c->r[0];  /* 005b1734 MOV ESI,EAX */
    {   /* 005b1736 CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b173bu);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x5b1736u; recomp_jump(c, 0x5b173bu); return;
}
__attribute__((noinline)) void fn_005b173b(X86 *RECOMP_CTX c) {
    {   /* 005b173b FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 005b173f MOV ECX,dword ptr [ESI + 0x68] */
    {   /* 005b1742 PUSH 0xa29824 */
        uint32_t v_ = 0xa29824u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1747 CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b174cu);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x5b1747u; recomp_jump(c, 0x5b174cu); return;
}
__attribute__((noinline)) void fn_005b174c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005b174c MOV EDI,EAX */
    c->r[1] = c->r[7];  /* 005b174e MOV ECX,EDI */
    {   /* 005b1750 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1755u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5b1750u; recomp_jump(c, 0x5b1755u); return;
}
__attribute__((noinline)) void fn_005b1755(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005b1755 MOV ESI,EAX */
    {   /* 005b1757 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b1759u; recomp_jump(c, 0x5b194cu); return; }  /* 005b1759 JE 0x5b194c */
    c->eip = 0x5b1759u; recomp_jump(c, 0x5b175fu); return;
}
__attribute__((noinline)) void fn_005b175f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005b175f MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005b1761 MOV ECX,ESI */
    {   /* 005b1763 CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b1766u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b1763u; recomp_jump(c, 0x5b1766u); return;
}
__attribute__((noinline)) void fn_005b1766(X86 *RECOMP_CTX c) {
    {   /* 005b1766 CMP EAX,0x40a */
        uint32_t a_ = c->r[0], b_ = 0x40au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b176bu; recomp_jump(c, 0x5b193du); return; }  /* 005b176b JNE 0x5b193d */
    c->eip = 0x5b176bu; recomp_jump(c, 0x5b1771u); return;
}
__attribute__((noinline)) void fn_005b1771(X86 *RECOMP_CTX c) {
    {   /* 005b1771 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1773 PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1778 PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b177d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b177f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1780 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1785u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5b1780u; recomp_jump(c, 0x5b1785u); return;
}
__attribute__((noinline)) void fn_005b1785(X86 *RECOMP_CTX c) {
    {   /* 005b1785 ADD ESP,0x14 */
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
    {   /* 005b1788 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005b1789 MOV ECX,ESI */
    {   /* 005b178b CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1790u);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x5b178bu; recomp_jump(c, 0x5b1790u); return;
}
__attribute__((noinline)) void fn_005b1790(X86 *RECOMP_CTX c) {
    {   /* 005b1790 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b1795 MOV ECX,EDI */
    {   /* 005b1797 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b179cu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5b1797u; recomp_jump(c, 0x5b179cu); return;
}
__attribute__((noinline)) void fn_005b179c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 005b179c FLD float ptr [0xa25b74] */
    {   /* 005b17a2 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005b17a4 FNSTSW AX */
    {   /* 005b17a6 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5b17a9u; recomp_jump(c, 0x5b17c6u); return; }  /* 005b17a9 JNP 0x5b17c6 */
    c->eip = 0x5b17a9u; recomp_jump(c, 0x5b17abu); return;
}
__attribute__((noinline)) void fn_005b17ab(X86 *RECOMP_CTX c) {
    {   /* 005b17ab PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b17b0 MOV ECX,EDI */
    {   /* 005b17b2 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b17b7u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5b17b2u; recomp_jump(c, 0x5b17b7u); return;
}
__attribute__((noinline)) void fn_005b17b7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 005b17b7 FLD float ptr [0xa25b78] */
    {   /* 005b17bd FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005b17bf FNSTSW AX */
    {   /* 005b17c1 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5b17c4u; recomp_jump(c, 0x5b17d7u); return; }  /* 005b17c4 JP 0x5b17d7 */
    c->eip = 0x5b17c4u; recomp_jump(c, 0x5b17c6u); return;
}
__attribute__((noinline)) void fn_005b17c6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005b17c6 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005b17ca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b17cb PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b17d0 MOV ECX,EDI */
    {   /* 005b17d2 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b17d7u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b17d2u; recomp_jump(c, 0x5b17d7u); return;
}
__attribute__((noinline)) void fn_005b17d7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa8u));  /* 005b17d7 MOV ECX,dword ptr [ESI + 0xa8] */
    {   /* 005b17dd PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xd8u), (uint32_t)(c->r[3]));  /* 005b17e2 MOV dword ptr [ESI + 0xd8],EBX */
    {   /* 005b17e8 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b17edu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5b17e8u; recomp_jump(c, 0x5b17edu); return;
}
__attribute__((noinline)) void fn_005b17ed(X86 *RECOMP_CTX c) {
    {   /* 005b17ed CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b17f2u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b17edu; recomp_jump(c, 0x5b17f2u); return;
}
__attribute__((noinline)) void fn_005b17f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa8u));  /* 005b17f2 MOV ECX,dword ptr [ESI + 0xa8] */
    {   /* 005b17f8 PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xdcu), (uint32_t)(c->r[0]));  /* 005b17fd MOV dword ptr [ESI + 0xdc],EAX */
    {   /* 005b1803 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1808u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5b1803u; recomp_jump(c, 0x5b1808u); return;
}
__attribute__((noinline)) void fn_005b1808(X86 *RECOMP_CTX c) {
    {   /* 005b1808 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b180du);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b1808u; recomp_jump(c, 0x5b180du); return;
}
__attribute__((noinline)) void fn_005b180d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa8u));  /* 005b180d MOV ECX,dword ptr [ESI + 0xa8] */
    {   /* 005b1813 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xe0u), (uint32_t)(c->r[0]));  /* 005b1818 MOV dword ptr [ESI + 0xe0],EAX */
    {   /* 005b181e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1823u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5b181eu; recomp_jump(c, 0x5b1823u); return;
}
__attribute__((noinline)) void fn_005b1823(X86 *RECOMP_CTX c) {
    {   /* 005b1823 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1828u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b1823u; recomp_jump(c, 0x5b1828u); return;
}
__attribute__((noinline)) void fn_005b1828(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa8u));  /* 005b1828 MOV ECX,dword ptr [ESI + 0xa8] */
    {   /* 005b182e PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xe4u), (uint32_t)(c->r[0]));  /* 005b1833 MOV dword ptr [ESI + 0xe4],EAX */
    {   /* 005b1839 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b183eu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5b1839u; recomp_jump(c, 0x5b183eu); return;
}
__attribute__((noinline)) void fn_005b183e(X86 *RECOMP_CTX c) {
    {   /* 005b183e CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1843u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b183eu; recomp_jump(c, 0x5b1843u); return;
}
__attribute__((noinline)) void fn_005b1843(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xbcu));  /* 005b1843 MOV ECX,dword ptr [ESI + 0xbc] */
    {   /* 005b1849 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b184e PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xe8u), (uint32_t)(c->r[0]));  /* 005b1853 MOV dword ptr [ESI + 0xe8],EAX */
    {   /* 005b1859 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b185eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b1859u; recomp_jump(c, 0x5b185eu); return;
}
__attribute__((noinline)) void fn_005b185e(X86 *RECOMP_CTX c) {
    {   /* 005b185e PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1860 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x84u), (uint32_t)(0x0u));  /* 005b1862 MOV dword ptr [ESI + 0x84],0x0 */
    {   /* 005b186c CALL 0x523c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1871u);
        recomp_call(c, 0x523c90u);
    }
    c->eip = 0x5b186cu; recomp_jump(c, 0x5b1871u); return;
}
__attribute__((noinline)) void fn_005b1871(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51d4u);  /* 005b1871 MOV EDX,dword ptr [0xad51d4] */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b1877 MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005b187d ADD ESP,0x8 */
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
    {   /* 005b1880 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1882 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1884 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1885 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b1886 MOV ECX,EAX */
    {   /* 005b1888 CALL 0x524710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b188du);
        recomp_call(c, 0x524710u);
    }
    c->eip = 0x5b1888u; recomp_jump(c, 0x5b188du); return;
}
__attribute__((noinline)) void fn_005b188d(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005b188d MOV EBX,EAX */
    {   /* 005b188f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b1891u; recomp_jump(c, 0x5b1922u); return; }  /* 005b1891 JE 0x5b1922 */
    c->eip = 0x5b1891u; recomp_jump(c, 0x5b1897u); return;
}
__attribute__((noinline)) void fn_005b1897(X86 *RECOMP_CTX c) {
    {   /* 005b1897 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005b1898 MOV ECX,EBX */
    {   /* 005b189a CALL 0x69e850 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b189fu);
        recomp_call(c, 0x69e850u);
    }
    c->eip = 0x5b189au; recomp_jump(c, 0x5b189fu); return;
}
__attribute__((noinline)) void fn_005b189f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005b189f MOV ECX,EBX */
    {   /* 005b18a1 CALL 0x69e1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b18a6u);
        recomp_call(c, 0x69e1a0u);
    }
    c->eip = 0x5b18a1u; recomp_jump(c, 0x5b18a6u); return;
}
__attribute__((noinline)) void fn_005b18a6(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005b18a6 MOV EBP,EAX */
    {   /* 005b18a8 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b18aau; recomp_jump(c, 0x5b1911u); return; }  /* 005b18aa JE 0x5b1911 */
    c->eip = 0x5b18aau; recomp_jump(c, 0x5b18acu); return;
}
__attribute__((noinline)) void fn_005b18ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b18ac MOV ECX,dword ptr [ESI + 0xd8] */
    {   /* 005b18b2 CALL 0x5d5990 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b18b7u);
        recomp_call(c, 0x5d5990u);
    }
    c->eip = 0x5b18b2u; recomp_jump(c, 0x5b18b7u); return;
}
__attribute__((noinline)) void fn_005b18b7(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0x1dbu), (uint8_t)(0x0u));  /* 005b18b7 MOV byte ptr [EAX + 0x1db],0x0 */
    c->r[2] = rd32((c->r[6] + 0xd8u));  /* 005b18be MOV EDX,dword ptr [ESI + 0xd8] */
    wr32((c->r[2] + 0x70u), (uint32_t)(0x7u));  /* 005b18c4 MOV dword ptr [EDX + 0x70],0x7 */
    c->r[1] = rd32((c->r[6] + 0xd8u));  /* 005b18cb MOV ECX,dword ptr [ESI + 0xd8] */
    c->r[2] = rd32(0xad7ee4u);  /* 005b18d1 MOV EDX,dword ptr [0xad7ee4] */
    c->r[0] = rd32(c->r[1]);  /* 005b18d7 MOV EAX,dword ptr [ECX] */
    {   /* 005b18d9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b18da PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b18db CALL dword ptr [EAX + 0x304] */
        uint32_t t_ = rd32((c->r[0] + 0x304u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b18e1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b18dbu; recomp_jump(c, 0x5b18e1u); return;
}
__attribute__((noinline)) void fn_005b18e1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae14a8u)) & 0xffu);  /* 005b18e1 MOV AL,byte ptr [0xae14a8] */
    {   /* 005b18e6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b18e8u; recomp_jump(c, 0x5b1911u); return; }  /* 005b18e8 JE 0x5b1911 */
    c->eip = 0x5b18e8u; recomp_jump(c, 0x5b18eau); return;
}
__attribute__((noinline)) void fn_005b18ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xd8u));  /* 005b18ea MOV EAX,dword ptr [ESI + 0xd8] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 005b18f0 MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005b18f3 MOV EDX,dword ptr [ECX] */
    c->r[5] = rd32(c->r[5]);  /* 005b18f5 MOV EBP,dword ptr [EBP] */
    {   /* 005b18f8 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b18fd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b18ff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1901 CALL dword ptr [EDX + 0x338] */
        uint32_t t_ = rd32((c->r[2] + 0x338u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b1907u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b1901u; recomp_jump(c, 0x5b1907u); return;
}
__attribute__((noinline)) void fn_005b1907(X86 *RECOMP_CTX c) {
    {   /* 005b1907 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1908 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1909 CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b190eu);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x5b1909u; recomp_jump(c, 0x5b190eu); return;
}
__attribute__((noinline)) void fn_005b190e(X86 *RECOMP_CTX c) {
    {   /* 005b190e ADD ESP,0x10 */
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
    c->eip = 0x5b190eu; recomp_jump(c, 0x5b1911u); return;
}
__attribute__((noinline)) void fn_005b1911(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005b1911 MOV ECX,EBX */
    {   /* 005b1913 CALL 0x69ee80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1918u);
        recomp_call(c, 0x69ee80u);
    }
    c->eip = 0x5b1913u; recomp_jump(c, 0x5b1918u); return;
}
__attribute__((noinline)) void fn_005b1918(X86 *RECOMP_CTX c) {
    {   /* 005b1918 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1919 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b191eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5b1919u; recomp_jump(c, 0x5b191eu); return;
}
__attribute__((noinline)) void fn_005b191e(X86 *RECOMP_CTX c) {
    {   /* 005b191e ADD ESP,0x4 */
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
    {   /* 005b1921 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x5b1921u; recomp_jump(c, 0x5b1922u); return;
}
__attribute__((noinline)) void fn_005b1922(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x8cu), (uint8_t)(0x0u));  /* 005b1922 MOV byte ptr [ESI + 0x8c],0x0 */
    {   /* 005b1929 CALL 0x5b0dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b192eu);
        recomp_call(c, 0x5b0dd0u);
    }
    c->eip = 0x5b1929u; recomp_jump(c, 0x5b192eu); return;
}
__attribute__((noinline)) void fn_005b192e(X86 *RECOMP_CTX c) {
    {   /* 005b192e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005b1930 MOV ECX,ESI */
    {   /* 005b1932 CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1937u);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x5b1932u; recomp_jump(c, 0x5b1937u); return;
}
__attribute__((noinline)) void fn_005b1937(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 005b1937 MOV EAX,EDI */
    {   /* 005b1939 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b193a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005b193b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b193c RET */
}
__attribute__((noinline)) void fn_005b193d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 005b193d MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 005b1940 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b1942u; recomp_jump(c, 0x5b194cu); return; }  /* 005b1942 JE 0x5b194c */
    c->eip = 0x5b1942u; recomp_jump(c, 0x5b1944u); return;
}
__attribute__((noinline)) void fn_005b1944(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005b1944 MOV EAX,dword ptr [ESI] */
    {   /* 005b1946 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005b1948 MOV ECX,ESI */
    {   /* 005b194a CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x5b194cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b194au; recomp_jump(c, 0x5b194cu); return;
}
__attribute__((noinline)) void fn_005b194c(X86 *RECOMP_CTX c) {
    {   /* 005b194c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b194d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005b194e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b1950 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b1951 RET */
}
__attribute__((noinline)) void fn_005b1960(X86 *RECOMP_CTX c) {
    {   /* 005b1960 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005b1961 MOV ESI,ECX */
    {   /* 005b1963 CMP dword ptr [ESI + 0x28],0x2 */
        uint32_t ad_ = (c->r[6] + 0x28u);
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
    {   /* 005b1967 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 005b1968 MOV EDI,dword ptr [ESP + 0xc] */
    if (!c->eflags_zf) { c->eip = 0x5b196cu; recomp_jump(c, 0x5b198du); return; }  /* 005b196c JNE 0x5b198d */
    c->eip = 0x5b196cu; recomp_jump(c, 0x5b196eu); return;
}
__attribute__((noinline)) void fn_005b196e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x94u));  /* 005b196e MOV ECX,dword ptr [ESI + 0x94] */
    {   /* 005b1974 PUSH 0xfa7 */
        uint32_t v_ = 0xfa7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1979 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b197eu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5b1979u; recomp_jump(c, 0x5b197eu); return;
}
__attribute__((noinline)) void fn_005b197e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa021d8u));  /* 005b197e FLD float ptr [0xa021d8] */
    {   /* 005b1984 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005b1986 FNSTSW AX */
    {   /* 005b1988 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5b198bu; recomp_jump(c, 0x5b199cu); return; }  /* 005b198b JP 0x5b199c */
    c->eip = 0x5b198bu; recomp_jump(c, 0x5b198du); return;
}
__attribute__((noinline)) void fn_005b198d(X86 *RECOMP_CTX c) {
    {   /* 005b198d CMP EDI,0x1a */
        uint32_t a_ = c->r[7], b_ = 0x1au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b1990u; recomp_jump(c, 0x5b19a1u); return; }  /* 005b1990 JE 0x5b19a1 */
    c->eip = 0x5b1990u; recomp_jump(c, 0x5b1992u); return;
}
__attribute__((noinline)) void fn_005b1992(X86 *RECOMP_CTX c) {
    {   /* 005b1992 CMP EDI,0x9 */
        uint32_t a_ = c->r[7], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b1995u; recomp_jump(c, 0x5b199cu); return; }  /* 005b1995 JE 0x5b199c */
    c->eip = 0x5b1995u; recomp_jump(c, 0x5b1997u); return;
}
__attribute__((noinline)) void fn_005b1997(X86 *RECOMP_CTX c) {
    {   /* 005b1997 CMP EDI,0x8 */
        uint32_t a_ = c->r[7], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b199au; recomp_jump(c, 0x5b19dau); return; }  /* 005b199a JNE 0x5b19da */
    c->eip = 0x5b199au; recomp_jump(c, 0x5b199cu); return;
}
__attribute__((noinline)) void fn_005b199c(X86 *RECOMP_CTX c) {
    {   /* 005b199c CMP EDI,0x1a */
        uint32_t a_ = c->r[7], b_ = 0x1au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5b199fu; recomp_jump(c, 0x5b19dau); return; }  /* 005b199f JA 0x5b19da */
    c->eip = 0x5b199fu; recomp_jump(c, 0x5b19a1u); return;
}
__attribute__((noinline)) void fn_005b19a1(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[7] + 0x5b19f4u)));  /* 005b19a1 MOVZX EAX,byte ptr [EDI + 0x5b19f4] */
    {   /* 005b19a8 JMP dword ptr [EAX*0x4 + 0x5b19e0] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x5b19e0u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005b19af(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b19af MOV ECX,ESI */
    {   /* 005b19b1 CALL 0x5aff30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b19b6u);
        recomp_call(c, 0x5aff30u);
    }
    c->eip = 0x5b19b1u; recomp_jump(c, 0x5b19b6u); return;
}
__attribute__((noinline)) void fn_005b19b6(X86 *RECOMP_CTX c) {
    {   /* 005b19b6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b19b7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b19b8 RET 0x8 */
}
__attribute__((noinline)) void fn_005b19bb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b19bb MOV ECX,ESI */
    {   /* 005b19bd CALL 0x5aff60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b19c2u);
        recomp_call(c, 0x5aff60u);
    }
    c->eip = 0x5b19bdu; recomp_jump(c, 0x5b19c2u); return;
}
__attribute__((noinline)) void fn_005b19c2(X86 *RECOMP_CTX c) {
    {   /* 005b19c2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b19c3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b19c4 RET 0x8 */
}
__attribute__((noinline)) void fn_005b19c7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b19c7 MOV ECX,ESI */
    {   /* 005b19c9 CALL 0x5b0aa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b19ceu);
        recomp_call(c, 0x5b0aa0u);
    }
    c->eip = 0x5b19c9u; recomp_jump(c, 0x5b19ceu); return;
}
__attribute__((noinline)) void fn_005b19ce(X86 *RECOMP_CTX c) {
    {   /* 005b19ce POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b19cf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b19d0 RET 0x8 */
}
__attribute__((noinline)) void fn_005b19d3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b19d3 MOV ECX,ESI */
    {   /* 005b19d5 CALL 0x5b1140 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b19dau);
        recomp_call(c, 0x5b1140u);
    }
    c->eip = 0x5b19d5u; recomp_jump(c, 0x5b19dau); return;
}
__attribute__((noinline)) void fn_005b19da(X86 *RECOMP_CTX c) {
    {   /* 005b19da POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b19db POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b19dc RET 0x8 */
}
__attribute__((noinline)) void fn_005b1a10(X86 *RECOMP_CTX c) {
    {   /* 005b1a10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005b1a11 MOV ESI,ECX */
    {   /* 005b1a13 CALL 0x577ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1a18u);
        recomp_call(c, 0x577ca0u);
    }
    c->eip = 0x5b1a13u; recomp_jump(c, 0x5b1a18u); return;
}
__attribute__((noinline)) void fn_005b1a18(X86 *RECOMP_CTX c) {
    {   /* 005b1a18 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 005b1a1a MOV dword ptr [ESI + 0x2c],EAX */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 005b1a1d MOV dword ptr [ESI + 0x28],EAX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 005b1a20 MOV dword ptr [ESI + 0x30],EAX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 005b1a23 MOV dword ptr [ESI + 0x34],EAX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 005b1a26 MOV dword ptr [ESI + 0x38],EAX */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 005b1a29 MOV dword ptr [ESI + 0x3c],EAX */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[0]));  /* 005b1a2c MOV dword ptr [ESI + 0x54],EAX */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[0]));  /* 005b1a2f MOV dword ptr [ESI + 0x50],EAX */
    wr32(c->r[6], (uint32_t)(0xa2985cu));  /* 005b1a32 MOV dword ptr [ESI],0xa2985c */
    wr32((c->r[6] + 0x40u), (uint32_t)(0x1u));  /* 005b1a38 MOV dword ptr [ESI + 0x40],0x1 */
    c->r[0] = c->r[6];  /* 005b1a3f MOV EAX,ESI */
    {   /* 005b1a41 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b1a42 RET */
}
__attribute__((noinline)) void fn_005b1a50(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3f8u;  /* 005b1a50 MOV EAX,0x3f8 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b1a55 RET */
}
__attribute__((noinline)) void fn_005b1a60(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa2985cu));  /* 005b1a60 MOV dword ptr [ECX],0xa2985c */
    c->eip = 0x5b1a66u; recomp_jump(c, 0x578930u); return;  /* 005b1a66 JMP 0x578930 */
}
__attribute__((noinline)) void fn_005b1a70(X86 *RECOMP_CTX c) {
    {   /* 005b1a70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1a71 PUSH 0x3f8 */
        uint32_t v_ = 0x3f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1a76 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1a7bu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5b1a76u; recomp_jump(c, 0x5b1a7bu); return;
}
__attribute__((noinline)) void fn_005b1a7b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005b1a7b MOV ESI,EAX */
    {   /* 005b1a7d ADD ESP,0x4 */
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
    {   /* 005b1a80 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b1a82u; recomp_jump(c, 0x5b1ab2u); return; }  /* 005b1a82 JE 0x5b1ab2 */
    c->eip = 0x5b1a82u; recomp_jump(c, 0x5b1a84u); return;
}
__attribute__((noinline)) void fn_005b1a84(X86 *RECOMP_CTX c) {
    {   /* 005b1a84 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005b1a85 MOV ECX,ESI */
    {   /* 005b1a87 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1a8cu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5b1a87u; recomp_jump(c, 0x5b1a8cu); return;
}
__attribute__((noinline)) void fn_005b1a8c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005b1a8c MOV EDI,EAX */
    {   /* 005b1a8e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b1a90u; recomp_jump(c, 0x5b1ab1u); return; }  /* 005b1a90 JE 0x5b1ab1 */
    c->eip = 0x5b1a90u; recomp_jump(c, 0x5b1a92u); return;
}
__attribute__((noinline)) void fn_005b1a92(X86 *RECOMP_CTX c) {
    {   /* 005b1a92 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1a97 PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005b1a9c MOV ECX,ESI */
    {   /* 005b1a9e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1aa3u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b1a9eu; recomp_jump(c, 0x5b1aa3u); return;
}
__attribute__((noinline)) void fn_005b1aa3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005b1aa3 MOV ECX,EDI */
    {   /* 005b1aa5 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1aaau);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x5b1aa5u; recomp_jump(c, 0x5b1aaau); return;
}
__attribute__((noinline)) void fn_005b1aaa(X86 *RECOMP_CTX c) {
    {   /* 005b1aaa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b1aab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5b1aacu; recomp_jump(c, 0x58b450u); return;  /* 005b1aac JMP 0x58b450 */
}
__attribute__((noinline)) void fn_005b1ab1(X86 *RECOMP_CTX c) {
    {   /* 005b1ab1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5b1ab1u; recomp_jump(c, 0x5b1ab2u); return;
}
__attribute__((noinline)) void fn_005b1ab2(X86 *RECOMP_CTX c) {
    {   /* 005b1ab2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b1ab3 RET */
}
__attribute__((noinline)) void fn_005b1ac0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005b1ac0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005b1ac4 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5b1ac7u; recomp_jump(c, 0x5b1ad3u); return; }  /* 005b1ac7 JNE 0x5b1ad3 */
    c->eip = 0x5b1ac7u; recomp_jump(c, 0x5b1ac9u); return;
}
__attribute__((noinline)) void fn_005b1ac9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005b1ac9 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[0]));  /* 005b1acd MOV dword ptr [ECX + 0x28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b1ad0 RET 0x8 */
}
__attribute__((noinline)) void fn_005b1ad3(X86 *RECOMP_CTX c) {
    {   /* 005b1ad3 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x5b1ad6u; recomp_jump(c, 0x5b1ae2u); return; }  /* 005b1ad6 JNE 0x5b1ae2 */
    c->eip = 0x5b1ad6u; recomp_jump(c, 0x5b1ad8u); return;
}
__attribute__((noinline)) void fn_005b1ad8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005b1ad8 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[2]));  /* 005b1adc MOV dword ptr [ECX + 0x2c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b1adf RET 0x8 */
}
__attribute__((noinline)) void fn_005b1ae2(X86 *RECOMP_CTX c) {
    {   /* 005b1ae2 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x5b1ae5u; recomp_jump(c, 0x5b1af1u); return; }  /* 005b1ae5 JNE 0x5b1af1 */
    c->eip = 0x5b1ae5u; recomp_jump(c, 0x5b1ae7u); return;
}
__attribute__((noinline)) void fn_005b1ae7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005b1ae7 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x30u), (uint32_t)(c->r[0]));  /* 005b1aeb MOV dword ptr [ECX + 0x30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b1aee RET 0x8 */
}
__attribute__((noinline)) void fn_005b1af1(X86 *RECOMP_CTX c) {
    {   /* 005b1af1 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5b1af4u; recomp_jump(c, 0x5b1b00u); return; }  /* 005b1af4 JNE 0x5b1b00 */
    c->eip = 0x5b1af4u; recomp_jump(c, 0x5b1af6u); return;
}
__attribute__((noinline)) void fn_005b1af6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005b1af6 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x34u), (uint32_t)(c->r[2]));  /* 005b1afa MOV dword ptr [ECX + 0x34],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b1afd RET 0x8 */
}
__attribute__((noinline)) void fn_005b1b00(X86 *RECOMP_CTX c) {
    {   /* 005b1b00 CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x5b1b03u; recomp_jump(c, 0x5b1b0fu); return; }  /* 005b1b03 JNE 0x5b1b0f */
    c->eip = 0x5b1b03u; recomp_jump(c, 0x5b1b05u); return;
}
__attribute__((noinline)) void fn_005b1b05(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005b1b05 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x38u), (uint32_t)(c->r[0]));  /* 005b1b09 MOV dword ptr [ECX + 0x38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b1b0c RET 0x8 */
}
__attribute__((noinline)) void fn_005b1b0f(X86 *RECOMP_CTX c) {
    {   /* 005b1b0f CMP EAX,0x7 */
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
    if (!c->eflags_zf) { c->eip = 0x5b1b12u; recomp_jump(c, 0x5b1b1bu); return; }  /* 005b1b12 JNE 0x5b1b1b */
    c->eip = 0x5b1b12u; recomp_jump(c, 0x5b1b14u); return;
}
__attribute__((noinline)) void fn_005b1b14(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005b1b14 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x3cu), (uint32_t)(c->r[2]));  /* 005b1b18 MOV dword ptr [ECX + 0x3c],EDX */
    c->eip = 0x5b1b18u; recomp_jump(c, 0x5b1b1bu); return;
}
__attribute__((noinline)) void fn_005b1b1b(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b1b1b RET 0x8 */
}
__attribute__((noinline)) void fn_005b1b20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005b1b20 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005b1b24 CMP EAX,0x6 */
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
    {   /* 005b1b27 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005b1b28 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x5b1b2au; recomp_jump(c, 0x5b1c41u); return; }  /* 005b1b2a JNE 0x5b1c41 */
    c->eip = 0x5b1b2au; recomp_jump(c, 0x5b1b30u); return;
}
__attribute__((noinline)) void fn_005b1b30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005b1b30 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005b1b33 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1b34 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1b35 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1b36 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1b3b CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1b40u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5b1b3bu; recomp_jump(c, 0x5b1b40u); return;
}
__attribute__((noinline)) void fn_005b1b40(X86 *RECOMP_CTX c) {
    {   /* 005b1b40 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1b45u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b1b40u; recomp_jump(c, 0x5b1b45u); return;
}
__attribute__((noinline)) void fn_005b1b45(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x44u));  /* 005b1b45 MOV EBX,dword ptr [ESI + 0x44] */
    c->r[5] = rd32((c->r[6] + 0x4cu));  /* 005b1b48 MOV EBP,dword ptr [ESI + 0x4c] */
    {   /* 005b1b4b PUSH 0x3f0 */
        uint32_t v_ = 0x3f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005b1b50 MOV EDI,EAX */
    {   /* 005b1b52 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1b57u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5b1b52u; recomp_jump(c, 0x5b1b57u); return;
}
__attribute__((noinline)) void fn_005b1b57(X86 *RECOMP_CTX c) {
    {   /* 005b1b57 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005b1b5a MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005b1b5e CALL 0x5b1a70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1b63u);
        recomp_call(c, 0x5b1a70u);
    }
    c->eip = 0x5b1b5eu; recomp_jump(c, 0x5b1b63u); return;
}
__attribute__((noinline)) void fn_005b1b63(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x50u));  /* 005b1b63 MOV EAX,dword ptr [ESI + 0x50] */
    {   /* 005b1b66 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b1b68u; recomp_jump(c, 0x5b1bc2u); return; }  /* 005b1b68 JE 0x5b1bc2 */
    c->eip = 0x5b1b68u; recomp_jump(c, 0x5b1b6au); return;
}
__attribute__((noinline)) void fn_005b1b6a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0x44u);  /* 005b1b6a LEA ECX,dword ptr [EAX + 0x44] */
    {   /* 005b1b6d CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1b72u);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x5b1b6du; recomp_jump(c, 0x5b1b72u); return;
}
__attribute__((noinline)) void fn_005b1b72(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b1b72 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005b1b78 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1b7a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 005b1b7c MOVSX EBX,AX */
    c->r[0] = rd32((c->r[6] + 0x50u));  /* 005b1b7f MOV EAX,dword ptr [ESI + 0x50] */
    {   /* 005b1b82 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1b83 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1b84 SUB EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b1b86 CALL 0x4d2c60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1b8bu);
        recomp_call(c, 0x4d2c60u);
    }
    c->eip = 0x5b1b86u; recomp_jump(c, 0x5b1b8bu); return;
}
__attribute__((noinline)) void fn_005b1b8b(X86 *RECOMP_CTX c) {
    {   /* 005b1b8b TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 005b1b8d MOV ECX,dword ptr [ESI + 0x50] */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5b1b90u; recomp_jump(c, 0x5b1ba9u); return; }  /* 005b1b90 JLE 0x5b1ba9 */
    c->eip = 0x5b1b90u; recomp_jump(c, 0x5b1b92u); return;
}
__attribute__((noinline)) void fn_005b1b92(X86 *RECOMP_CTX c) {
    {   /* 005b1b92 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1b93 ADD ECX,0x44 */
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
    {   /* 005b1b96 CALL 0x420790 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1b9bu);
        recomp_call(c, 0x420790u);
    }
    c->eip = 0x5b1b96u; recomp_jump(c, 0x5b1b9bu); return;
}
__attribute__((noinline)) void fn_005b1b9b(X86 *RECOMP_CTX c) {
    {   /* 005b1b9b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b1b9c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005b1b9d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[6] + 0x50u), (uint32_t)(0x0u));  /* 005b1b9e MOV dword ptr [ESI + 0x50],0x0 */
    {   /* 005b1ba5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b1ba6 RET 0x8 */
}
__attribute__((noinline)) void fn_005b1ba9(X86 *RECOMP_CTX c) {
    {   /* 005b1ba9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b1babu; recomp_jump(c, 0x5b1bb4u); return; }  /* 005b1bab JE 0x5b1bb4 */
    c->eip = 0x5b1babu; recomp_jump(c, 0x5b1badu); return;
}
__attribute__((noinline)) void fn_005b1bad(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 005b1bad MOV EDX,dword ptr [ECX] */
    {   /* 005b1baf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1bb1 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b1bb4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b1bb1u; recomp_jump(c, 0x5b1bb4u); return;
}
__attribute__((noinline)) void fn_005b1bb4(X86 *RECOMP_CTX c) {
    {   /* 005b1bb4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b1bb5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005b1bb6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[6] + 0x50u), (uint32_t)(0x0u));  /* 005b1bb7 MOV dword ptr [ESI + 0x50],0x0 */
    {   /* 005b1bbe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b1bbf RET 0x8 */
}
__attribute__((noinline)) void fn_005b1bc2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005b1bc2 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005b1bc6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b1bc8u; recomp_jump(c, 0x5b1bfcu); return; }  /* 005b1bc8 JE 0x5b1bfc */
    c->eip = 0x5b1bc8u; recomp_jump(c, 0x5b1bcau); return;
}
__attribute__((noinline)) void fn_005b1bca(X86 *RECOMP_CTX c) {
    {   /* 005b1bca PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1bcc PUSH 0xabe83c */
        uint32_t v_ = 0xabe83cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1bd1 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1bd6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1bd8 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1bddu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5b1bd8u; recomp_jump(c, 0x5b1bddu); return;
}
__attribute__((noinline)) void fn_005b1bdd(X86 *RECOMP_CTX c) {
    {   /* 005b1bdd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1bde CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1be3u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5b1bdeu; recomp_jump(c, 0x5b1be3u); return;
}
__attribute__((noinline)) void fn_005b1be3(X86 *RECOMP_CTX c) {
    {   /* 005b1be3 ADD ESP,0x14 */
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
    {   /* 005b1be6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xabf360u, (uint32_t)(c->r[7]));  /* 005b1be7 MOV dword ptr [0xabf360],EDI */
    c->r[2] = rd32(c->r[0]);  /* 005b1bed MOV EDX,dword ptr [EAX] */
    {   /* 005b1bef PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b1bf0 MOV ECX,EAX */
    {   /* 005b1bf2 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5b1bf5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b1bf2u; recomp_jump(c, 0x5b1bf5u); return;
}
__attribute__((noinline)) void fn_005b1bf5(X86 *RECOMP_CTX c) {
    {   /* 005b1bf5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b1bf6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005b1bf7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5b1bf7u; recomp_jump(c, 0x5b1bf8u); return;
}
__attribute__((noinline)) void fn_005b1bf8(X86 *RECOMP_CTX c) {
    {   /* 005b1bf8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b1bf9 RET 0x8 */
}
__attribute__((noinline)) void fn_005b1bfc(X86 *RECOMP_CTX c) {
    {   /* 005b1bfc PUSH 0x3ea */
        uint32_t v_ = 0x3eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1c01 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1c06u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5b1c01u; recomp_jump(c, 0x5b1c06u); return;
}
__attribute__((noinline)) void fn_005b1c06(X86 *RECOMP_CTX c) {
    {   /* 005b1c06 ADD ESP,0x4 */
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
    {   /* 005b1c09 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b1c0bu; recomp_jump(c, 0x5b1bf5u); return; }  /* 005b1c0b JE 0x5b1bf5 */
    c->eip = 0x5b1c0bu; recomp_jump(c, 0x5b1c0du); return;
}
__attribute__((noinline)) void fn_005b1c0d(X86 *RECOMP_CTX c) {
    {   /* 005b1c0d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1c0f PUSH 0xabf5a8 */
        uint32_t v_ = 0xabf5a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1c14 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1c19 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b1c1b MOV ECX,EAX */
    {   /* 005b1c1d CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1c22u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5b1c1du; recomp_jump(c, 0x5b1c22u); return;
}
__attribute__((noinline)) void fn_005b1c22(X86 *RECOMP_CTX c) {
    {   /* 005b1c22 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1c23 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1c28u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5b1c23u; recomp_jump(c, 0x5b1c28u); return;
}
__attribute__((noinline)) void fn_005b1c28(X86 *RECOMP_CTX c) {
    {   /* 005b1c28 ADD ESP,0x14 */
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
    {   /* 005b1c2b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xabf5a4u, (uint32_t)(c->r[7]));  /* 005b1c2c MOV dword ptr [0xabf5a4],EDI */
    c->r[2] = rd32(c->r[0]);  /* 005b1c32 MOV EDX,dword ptr [EAX] */
    {   /* 005b1c34 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b1c35 MOV ECX,EAX */
    {   /* 005b1c37 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5b1c3au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b1c37u; recomp_jump(c, 0x5b1c3au); return;
}
__attribute__((noinline)) void fn_005b1c3a(X86 *RECOMP_CTX c) {
    {   /* 005b1c3a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b1c3b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005b1c3c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005b1c3d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b1c3e RET 0x8 */
}
__attribute__((noinline)) void fn_005b1c41(X86 *RECOMP_CTX c) {
    {   /* 005b1c41 CMP EAX,0x7 */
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
    if (!c->eflags_zf) { c->eip = 0x5b1c44u; recomp_jump(c, 0x5b1bf8u); return; }  /* 005b1c44 JNE 0x5b1bf8 */
    c->eip = 0x5b1c44u; recomp_jump(c, 0x5b1c46u); return;
}
__attribute__((noinline)) void fn_005b1c46(X86 *RECOMP_CTX c) {
    {   /* 005b1c46 PUSH 0x3ea */
        uint32_t v_ = 0x3eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1c4b CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1c50u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5b1c4bu; recomp_jump(c, 0x5b1c50u); return;
}
__attribute__((noinline)) void fn_005b1c50(X86 *RECOMP_CTX c) {
    {   /* 005b1c50 ADD ESP,0x4 */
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
    {   /* 005b1c53 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b1c55u; recomp_jump(c, 0x5b1c80u); return; }  /* 005b1c55 JE 0x5b1c80 */
    c->eip = 0x5b1c55u; recomp_jump(c, 0x5b1c57u); return;
}
__attribute__((noinline)) void fn_005b1c57(X86 *RECOMP_CTX c) {
    {   /* 005b1c57 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1c59 PUSH 0xabf5a8 */
        uint32_t v_ = 0xabf5a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1c5e PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1c63 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b1c65 MOV ECX,EAX */
    {   /* 005b1c67 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1c6cu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5b1c67u; recomp_jump(c, 0x5b1c6cu); return;
}
__attribute__((noinline)) void fn_005b1c6c(X86 *RECOMP_CTX c) {
    {   /* 005b1c6c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1c6d CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1c72u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5b1c6du; recomp_jump(c, 0x5b1c72u); return;
}
__attribute__((noinline)) void fn_005b1c72(X86 *RECOMP_CTX c) {
    {   /* 005b1c72 ADD ESP,0x14 */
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
    {   /* 005b1c75 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b1c77u; recomp_jump(c, 0x5b1c80u); return; }  /* 005b1c77 JE 0x5b1c80 */
    c->eip = 0x5b1c77u; recomp_jump(c, 0x5b1c79u); return;
}
__attribute__((noinline)) void fn_005b1c79(X86 *RECOMP_CTX c) {
    wr8(0xae2c98u, (uint8_t)(0x0u));  /* 005b1c79 MOV byte ptr [0xae2c98],0x0 */
    c->eip = 0x5b1c79u; recomp_jump(c, 0x5b1c80u); return;
}
__attribute__((noinline)) void fn_005b1c80(X86 *RECOMP_CTX c) {
    {   /* 005b1c80 CALL 0x5b1a70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1c85u);
        recomp_call(c, 0x5b1a70u);
    }
    c->eip = 0x5b1c80u; recomp_jump(c, 0x5b1c85u); return;
}
__attribute__((noinline)) void fn_005b1c85(X86 *RECOMP_CTX c) {
    {   /* 005b1c85 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b1c86 RET 0x8 */
}
__attribute__((noinline)) void fn_005b1c90(X86 *RECOMP_CTX c) {
    {   /* 005b1c90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1c91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1c92 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1c94 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005b1c96 MOV ESI,ECX */
    {   /* 005b1c98 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1c9du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5b1c98u; recomp_jump(c, 0x5b1c9du); return;
}
__attribute__((noinline)) void fn_005b1c9d(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005b1c9d MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005b1c9f MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 005b1ca3 ADD ESP,0x8 */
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
    {   /* 005b1ca6 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5b1ca9u; recomp_jump(c, 0x5b1cd9u); return; }  /* 005b1ca9 JNE 0x5b1cd9 */
    c->eip = 0x5b1ca9u; recomp_jump(c, 0x5b1cabu); return;
}
__attribute__((noinline)) void fn_005b1cab(X86 *RECOMP_CTX c) {
    {   /* 005b1cab CALL 0x570b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1cb0u);
        recomp_call(c, 0x570b20u);
    }
    c->eip = 0x5b1cabu; recomp_jump(c, 0x5b1cb0u); return;
}
__attribute__((noinline)) void fn_005b1cb0(X86 *RECOMP_CTX c) {
    {   /* 005b1cb0 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005b1cb6 FADD float ptr [EDI + 0x20] */
        double v_ = (double)rdf32((c->r[7] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005b1cb9 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1cbeu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5b1cb9u; recomp_jump(c, 0x5b1cbeu); return;
}
__attribute__((noinline)) void fn_005b1cbe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005b1cbe MOV ECX,dword ptr [ESI + 0x34] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 005b1cc1 MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 005b1cc5 FILD dword ptr [ESP + 0xc] */
    {   /* 005b1cc9 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b1ccd CALL 0x57c730 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1cd2u);
        recomp_call(c, 0x57c730u);
    }
    c->eip = 0x5b1ccdu; recomp_jump(c, 0x5b1cd2u); return;
}
__attribute__((noinline)) void fn_005b1cd2(X86 *RECOMP_CTX c) {
    {   /* 005b1cd2 FSUBR float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005b1cd6 FSTP float ptr [ESI + 0x54] */
        wrf32((c->r[6] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5b1cd6u; recomp_jump(c, 0x5b1cd9u); return;
}
__attribute__((noinline)) void fn_005b1cd9(X86 *RECOMP_CTX c) {
    {   /* 005b1cd9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b1cda POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b1cdb RET 0x8 */
}
__attribute__((noinline)) void fn_005b1ce0(X86 *RECOMP_CTX c) {
    {   /* 005b1ce0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1ce1 PUSH 0x3f8 */
        uint32_t v_ = 0x3f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005b1ce6 MOV ESI,ECX */
    {   /* 005b1ce8 CALL 0x56f700 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1cedu);
        recomp_call(c, 0x56f700u);
    }
    c->eip = 0x5b1ce8u; recomp_jump(c, 0x5b1cedu); return;
}
__attribute__((noinline)) void fn_005b1ced(X86 *RECOMP_CTX c) {
    {   /* 005b1ced ADD ESP,0x4 */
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
    {   /* 005b1cf0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b1cf2u; recomp_jump(c, 0x5b1d8au); return; }  /* 005b1cf2 JE 0x5b1d8a */
    c->eip = 0x5b1cf2u; recomp_jump(c, 0x5b1cf8u); return;
}
__attribute__((noinline)) void fn_005b1cf8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005b1cf8 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 005b1cfc CMP EAX,0xf */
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
    if (!c->eflags_zf) { c->eip = 0x5b1cffu; recomp_jump(c, 0x5b1d43u); return; }  /* 005b1cff JNE 0x5b1d43 */
    c->eip = 0x5b1cffu; recomp_jump(c, 0x5b1d01u); return;
}
__attribute__((noinline)) void fn_005b1d01(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 005b1d01 FLD float ptr [ESP + 0xc] */
    {   /* 005b1d05 FCOMP double ptr [0x9ebfb8] */
        fcom(c, ST(c, 0), rdf64(0x9ebfb8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005b1d0b FNSTSW AX */
    {   /* 005b1d0d TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b1d10u; recomp_jump(c, 0x5b1d8au); return; }  /* 005b1d10 JNE 0x5b1d8a */
    c->eip = 0x5b1d10u; recomp_jump(c, 0x5b1d12u); return;
}
__attribute__((noinline)) void fn_005b1d12(X86 *RECOMP_CTX c) {
    {   /* 005b1d12 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1d14 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1d19u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5b1d14u; recomp_jump(c, 0x5b1d19u); return;
}
__attribute__((noinline)) void fn_005b1d19(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005b1d19 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005b1d1c ADD ESP,0x4 */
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
    {   /* 005b1d1f PUSH 0xce6e6b28 */
        uint32_t v_ = 0xce6e6b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1d24 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1d29 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1d2eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b1d29u; recomp_jump(c, 0x5b1d2eu); return;
}
__attribute__((noinline)) void fn_005b1d2e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005b1d2e MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005b1d31 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1d33 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1d38 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1d3du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b1d38u; recomp_jump(c, 0x5b1d3du); return;
}
__attribute__((noinline)) void fn_005b1d3d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005b1d3d MOV AL,0x1 */
    {   /* 005b1d3f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b1d40 RET 0x8 */
}
__attribute__((noinline)) void fn_005b1d43(X86 *RECOMP_CTX c) {
    {   /* 005b1d43 CMP EAX,0x10 */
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
    if (!c->eflags_zf) { c->eip = 0x5b1d46u; recomp_jump(c, 0x5b1d8au); return; }  /* 005b1d46 JNE 0x5b1d8a */
    c->eip = 0x5b1d46u; recomp_jump(c, 0x5b1d48u); return;
}
__attribute__((noinline)) void fn_005b1d48(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 005b1d48 FLD float ptr [ESP + 0xc] */
    {   /* 005b1d4c FCOMP double ptr [0x9ebfb8] */
        fcom(c, ST(c, 0), rdf64(0x9ebfb8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005b1d52 FNSTSW AX */
    {   /* 005b1d54 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b1d57u; recomp_jump(c, 0x5b1d8au); return; }  /* 005b1d57 JNE 0x5b1d8a */
    c->eip = 0x5b1d57u; recomp_jump(c, 0x5b1d59u); return;
}
__attribute__((noinline)) void fn_005b1d59(X86 *RECOMP_CTX c) {
    {   /* 005b1d59 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1d5b CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1d60u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5b1d5bu; recomp_jump(c, 0x5b1d60u); return;
}
__attribute__((noinline)) void fn_005b1d60(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005b1d60 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005b1d63 ADD ESP,0x4 */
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
    {   /* 005b1d66 PUSH 0x4e6e6b28 */
        uint32_t v_ = 0x4e6e6b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1d6b PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1d70 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1d75u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b1d70u; recomp_jump(c, 0x5b1d75u); return;
}
__attribute__((noinline)) void fn_005b1d75(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005b1d75 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005b1d78 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1d7a PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1d7f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1d84u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b1d7fu; recomp_jump(c, 0x5b1d84u); return;
}
__attribute__((noinline)) void fn_005b1d84(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005b1d84 MOV AL,0x1 */
    {   /* 005b1d86 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b1d87 RET 0x8 */
}
__attribute__((noinline)) void fn_005b1d8a(X86 *RECOMP_CTX c) {
    {   /* 005b1d8a XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b1d8c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005b1d8d RET 0x8 */
}
__attribute__((noinline)) void fn_005b1d90(X86 *RECOMP_CTX c) {
    {   /* 005b1d90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005b1d91 MOV ESI,ECX */
    {   /* 005b1d93 CALL 0x5b1a60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1d98u);
        recomp_call(c, 0x5b1a60u);
    }
    c->eip = 0x5b1d93u; recomp_jump(c, 0x5b1d98u); return;
}
__attribute__((noinline)) void fn_005b1d98(X86 *RECOMP_CTX c) {
    {   /* 005b1d98 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b1d9du; recomp_jump(c, 0x5b1da8u); return; }  /* 005b1d9d JE 0x5b1da8 */
    c->eip = 0x5b1d9du; recomp_jump(c, 0x5b1d9fu); return;
}
__attribute__((noinline)) void fn_005b1d9f(X86 *RECOMP_CTX c) {
    {   /* 005b1d9f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b1da0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b1da5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5b1da0u; recomp_jump(c, 0x5b1da5u); return;
}
__attribute__((noinline)) void fn_005b1da5(X86 *RECOMP_CTX c) {
    {   /* 005b1da5 ADD ESP,0x4 */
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
    c->eip = 0x5b1da5u; recomp_jump(c, 0x5b1da8u); return;
}
__attribute__((noinline)) void fn_005b1da8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005b1da8 MOV EAX,ESI */
    {   /* 005b1daa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005b1dab RET 0x4 */
}
bool unit_005b0000(X86* c, uint32_t va) {
    switch (va) {
    case 0x5b0000: fn_005b0000(c); return true;
    case 0x5b000b: fn_005b000b(c); return true;
    case 0x5b0035: fn_005b0035(c); return true;
    case 0x5b0046: fn_005b0046(c); return true;
    case 0x5b0057: fn_005b0057(c); return true;
    case 0x5b0068: fn_005b0068(c); return true;
    case 0x5b0069: fn_005b0069(c); return true;
    case 0x5b006a: fn_005b006a(c); return true;
    case 0x5b0070: fn_005b0070(c); return true;
    case 0x5b0086: fn_005b0086(c); return true;
    case 0x5b0090: fn_005b0090(c); return true;
    case 0x5b009d: fn_005b009d(c); return true;
    case 0x5b00a5: fn_005b00a5(c); return true;
    case 0x5b00ad: fn_005b00ad(c); return true;
    case 0x5b00b7: fn_005b00b7(c); return true;
    case 0x5b00c2: fn_005b00c2(c); return true;
    case 0x5b00d6: fn_005b00d6(c); return true;
    case 0x5b00db: fn_005b00db(c); return true;
    case 0x5b00e1: fn_005b00e1(c); return true;
    case 0x5b00fb: fn_005b00fb(c); return true;
    case 0x5b0113: fn_005b0113(c); return true;
    case 0x5b013f: fn_005b013f(c); return true;
    case 0x5b0154: fn_005b0154(c); return true;
    case 0x5b015a: fn_005b015a(c); return true;
    case 0x5b0161: fn_005b0161(c); return true;
    case 0x5b0170: fn_005b0170(c); return true;
    case 0x5b0178: fn_005b0178(c); return true;
    case 0x5b017f: fn_005b017f(c); return true;
    case 0x5b0185: fn_005b0185(c); return true;
    case 0x5b0188: fn_005b0188(c); return true;
    case 0x5b0190: fn_005b0190(c); return true;
    case 0x5b01a3: fn_005b01a3(c); return true;
    case 0x5b01aa: fn_005b01aa(c); return true;
    case 0x5b01b3: fn_005b01b3(c); return true;
    case 0x5b01ba: fn_005b01ba(c); return true;
    case 0x5b01bf: fn_005b01bf(c); return true;
    case 0x5b01c6: fn_005b01c6(c); return true;
    case 0x5b01cb: fn_005b01cb(c); return true;
    case 0x5b01d2: fn_005b01d2(c); return true;
    case 0x5b01db: fn_005b01db(c); return true;
    case 0x5b01df: fn_005b01df(c); return true;
    case 0x5b01e8: fn_005b01e8(c); return true;
    case 0x5b01ec: fn_005b01ec(c); return true;
    case 0x5b01f1: fn_005b01f1(c); return true;
    case 0x5b01f5: fn_005b01f5(c); return true;
    case 0x5b01fa: fn_005b01fa(c); return true;
    case 0x5b01fe: fn_005b01fe(c); return true;
    case 0x5b0203: fn_005b0203(c); return true;
    case 0x5b0207: fn_005b0207(c); return true;
    case 0x5b0210: fn_005b0210(c); return true;
    case 0x5b0214: fn_005b0214(c); return true;
    case 0x5b0219: fn_005b0219(c); return true;
    case 0x5b021d: fn_005b021d(c); return true;
    case 0x5b0222: fn_005b0222(c); return true;
    case 0x5b0226: fn_005b0226(c); return true;
    case 0x5b022b: fn_005b022b(c); return true;
    case 0x5b022f: fn_005b022f(c); return true;
    case 0x5b0238: fn_005b0238(c); return true;
    case 0x5b023c: fn_005b023c(c); return true;
    case 0x5b0241: fn_005b0241(c); return true;
    case 0x5b0245: fn_005b0245(c); return true;
    case 0x5b024a: fn_005b024a(c); return true;
    case 0x5b024e: fn_005b024e(c); return true;
    case 0x5b0253: fn_005b0253(c); return true;
    case 0x5b0257: fn_005b0257(c); return true;
    case 0x5b025b: fn_005b025b(c); return true;
    case 0x5b025d: fn_005b025d(c); return true;
    case 0x5b0264: fn_005b0264(c); return true;
    case 0x5b0267: fn_005b0267(c); return true;
    case 0x5b0280: fn_005b0280(c); return true;
    case 0x5b028a: fn_005b028a(c); return true;
    case 0x5b0292: fn_005b0292(c); return true;
    case 0x5b0299: fn_005b0299(c); return true;
    case 0x5b029f: fn_005b029f(c); return true;
    case 0x5b02aa: fn_005b02aa(c); return true;
    case 0x5b02d3: fn_005b02d3(c); return true;
    case 0x5b02dc: fn_005b02dc(c); return true;
    case 0x5b02f8: fn_005b02f8(c); return true;
    case 0x5b02ff: fn_005b02ff(c); return true;
    case 0x5b0302: fn_005b0302(c); return true;
    case 0x5b0309: fn_005b0309(c); return true;
    case 0x5b030f: fn_005b030f(c); return true;
    case 0x5b0313: fn_005b0313(c); return true;
    case 0x5b0340: fn_005b0340(c); return true;
    case 0x5b0368: fn_005b0368(c); return true;
    case 0x5b0375: fn_005b0375(c); return true;
    case 0x5b037c: fn_005b037c(c); return true;
    case 0x5b038a: fn_005b038a(c); return true;
    case 0x5b0391: fn_005b0391(c); return true;
    case 0x5b0399: fn_005b0399(c); return true;
    case 0x5b03aa: fn_005b03aa(c); return true;
    case 0x5b03bc: fn_005b03bc(c); return true;
    case 0x5b03c5: fn_005b03c5(c); return true;
    case 0x5b03cc: fn_005b03cc(c); return true;
    case 0x5b03d0: fn_005b03d0(c); return true;
    case 0x5b03d5: fn_005b03d5(c); return true;
    case 0x5b03df: fn_005b03df(c); return true;
    case 0x5b03e6: fn_005b03e6(c); return true;
    case 0x5b03ee: fn_005b03ee(c); return true;
    case 0x5b03f8: fn_005b03f8(c); return true;
    case 0x5b03fd: fn_005b03fd(c); return true;
    case 0x5b03fe: fn_005b03fe(c); return true;
    case 0x5b0404: fn_005b0404(c); return true;
    case 0x5b040b: fn_005b040b(c); return true;
    case 0x5b041b: fn_005b041b(c); return true;
    case 0x5b0420: fn_005b0420(c); return true;
    case 0x5b042d: fn_005b042d(c); return true;
    case 0x5b0432: fn_005b0432(c); return true;
    case 0x5b043f: fn_005b043f(c); return true;
    case 0x5b0444: fn_005b0444(c); return true;
    case 0x5b0451: fn_005b0451(c); return true;
    case 0x5b045a: fn_005b045a(c); return true;
    case 0x5b0462: fn_005b0462(c); return true;
    case 0x5b046f: fn_005b046f(c); return true;
    case 0x5b0473: fn_005b0473(c); return true;
    case 0x5b0480: fn_005b0480(c); return true;
    case 0x5b0485: fn_005b0485(c); return true;
    case 0x5b0490: fn_005b0490(c); return true;
    case 0x5b0494: fn_005b0494(c); return true;
    case 0x5b049f: fn_005b049f(c); return true;
    case 0x5b04b3: fn_005b04b3(c); return true;
    case 0x5b04bf: fn_005b04bf(c); return true;
    case 0x5b04d8: fn_005b04d8(c); return true;
    case 0x5b04fe: fn_005b04fe(c); return true;
    case 0x5b050e: fn_005b050e(c); return true;
    case 0x5b0526: fn_005b0526(c); return true;
    case 0x5b0540: fn_005b0540(c); return true;
    case 0x5b0543: fn_005b0543(c); return true;
    case 0x5b0550: fn_005b0550(c); return true;
    case 0x5b0574: fn_005b0574(c); return true;
    case 0x5b057a: fn_005b057a(c); return true;
    case 0x5b0586: fn_005b0586(c); return true;
    case 0x5b0590: fn_005b0590(c); return true;
    case 0x5b0598: fn_005b0598(c); return true;
    case 0x5b05a2: fn_005b05a2(c); return true;
    case 0x5b05b0: fn_005b05b0(c); return true;
    case 0x5b05c1: fn_005b05c1(c); return true;
    case 0x5b05ca: fn_005b05ca(c); return true;
    case 0x5b05dc: fn_005b05dc(c); return true;
    case 0x5b0629: fn_005b0629(c); return true;
    case 0x5b063a: fn_005b063a(c); return true;
    case 0x5b064a: fn_005b064a(c); return true;
    case 0x5b066a: fn_005b066a(c); return true;
    case 0x5b0677: fn_005b0677(c); return true;
    case 0x5b0679: fn_005b0679(c); return true;
    case 0x5b067b: fn_005b067b(c); return true;
    case 0x5b068b: fn_005b068b(c); return true;
    case 0x5b0697: fn_005b0697(c); return true;
    case 0x5b069f: fn_005b069f(c); return true;
    case 0x5b06b2: fn_005b06b2(c); return true;
    case 0x5b06b9: fn_005b06b9(c); return true;
    case 0x5b06c8: fn_005b06c8(c); return true;
    case 0x5b06e4: fn_005b06e4(c); return true;
    case 0x5b0700: fn_005b0700(c); return true;
    case 0x5b070d: fn_005b070d(c); return true;
    case 0x5b071a: fn_005b071a(c); return true;
    case 0x5b0725: fn_005b0725(c); return true;
    case 0x5b072e: fn_005b072e(c); return true;
    case 0x5b0753: fn_005b0753(c); return true;
    case 0x5b075a: fn_005b075a(c); return true;
    case 0x5b075c: fn_005b075c(c); return true;
    case 0x5b076e: fn_005b076e(c); return true;
    case 0x5b0781: fn_005b0781(c); return true;
    case 0x5b07a9: fn_005b07a9(c); return true;
    case 0x5b07af: fn_005b07af(c); return true;
    case 0x5b07b2: fn_005b07b2(c); return true;
    case 0x5b07e0: fn_005b07e0(c); return true;
    case 0x5b0803: fn_005b0803(c); return true;
    case 0x5b0810: fn_005b0810(c); return true;
    case 0x5b0818: fn_005b0818(c); return true;
    case 0x5b0822: fn_005b0822(c); return true;
    case 0x5b084b: fn_005b084b(c); return true;
    case 0x5b085b: fn_005b085b(c); return true;
    case 0x5b0873: fn_005b0873(c); return true;
    case 0x5b08ad: fn_005b08ad(c); return true;
    case 0x5b08be: fn_005b08be(c); return true;
    case 0x5b08d5: fn_005b08d5(c); return true;
    case 0x5b08e4: fn_005b08e4(c); return true;
    case 0x5b08f2: fn_005b08f2(c); return true;
    case 0x5b0906: fn_005b0906(c); return true;
    case 0x5b090b: fn_005b090b(c); return true;
    case 0x5b091a: fn_005b091a(c); return true;
    case 0x5b091e: fn_005b091e(c); return true;
    case 0x5b0940: fn_005b0940(c); return true;
    case 0x5b0951: fn_005b0951(c); return true;
    case 0x5b095e: fn_005b095e(c); return true;
    case 0x5b0974: fn_005b0974(c); return true;
    case 0x5b097a: fn_005b097a(c); return true;
    case 0x5b099a: fn_005b099a(c); return true;
    case 0x5b09b2: fn_005b09b2(c); return true;
    case 0x5b09bd: fn_005b09bd(c); return true;
    case 0x5b09ce: fn_005b09ce(c); return true;
    case 0x5b09d8: fn_005b09d8(c); return true;
    case 0x5b09df: fn_005b09df(c); return true;
    case 0x5b09e0: fn_005b09e0(c); return true;
    case 0x5b09ea: fn_005b09ea(c); return true;
    case 0x5b09f4: fn_005b09f4(c); return true;
    case 0x5b0a03: fn_005b0a03(c); return true;
    case 0x5b0a13: fn_005b0a13(c); return true;
    case 0x5b0a18: fn_005b0a18(c); return true;
    case 0x5b0a2d: fn_005b0a2d(c); return true;
    case 0x5b0a42: fn_005b0a42(c); return true;
    case 0x5b0a48: fn_005b0a48(c); return true;
    case 0x5b0a60: fn_005b0a60(c); return true;
    case 0x5b0a65: fn_005b0a65(c); return true;
    case 0x5b0a6a: fn_005b0a6a(c); return true;
    case 0x5b0a7b: fn_005b0a7b(c); return true;
    case 0x5b0a7e: fn_005b0a7e(c); return true;
    case 0x5b0a84: fn_005b0a84(c); return true;
    case 0x5b0a89: fn_005b0a89(c); return true;
    case 0x5b0a8a: fn_005b0a8a(c); return true;
    case 0x5b0aa0: fn_005b0aa0(c); return true;
    case 0x5b0ac2: fn_005b0ac2(c); return true;
    case 0x5b0acc: fn_005b0acc(c); return true;
    case 0x5b0ae0: fn_005b0ae0(c); return true;
    case 0x5b0aeb: fn_005b0aeb(c); return true;
    case 0x5b0af6: fn_005b0af6(c); return true;
    case 0x5b0b02: fn_005b0b02(c); return true;
    case 0x5b0b3b: fn_005b0b3b(c); return true;
    case 0x5b0b4c: fn_005b0b4c(c); return true;
    case 0x5b0b63: fn_005b0b63(c); return true;
    case 0x5b0b72: fn_005b0b72(c); return true;
    case 0x5b0b80: fn_005b0b80(c); return true;
    case 0x5b0b96: fn_005b0b96(c); return true;
    case 0x5b0b9b: fn_005b0b9b(c); return true;
    case 0x5b0baa: fn_005b0baa(c); return true;
    case 0x5b0bac: fn_005b0bac(c); return true;
    case 0x5b0bcb: fn_005b0bcb(c); return true;
    case 0x5b0bdc: fn_005b0bdc(c); return true;
    case 0x5b0be9: fn_005b0be9(c); return true;
    case 0x5b0bff: fn_005b0bff(c); return true;
    case 0x5b0c05: fn_005b0c05(c); return true;
    case 0x5b0c29: fn_005b0c29(c); return true;
    case 0x5b0c4b: fn_005b0c4b(c); return true;
    case 0x5b0c5b: fn_005b0c5b(c); return true;
    case 0x5b0c68: fn_005b0c68(c); return true;
    case 0x5b0c79: fn_005b0c79(c); return true;
    case 0x5b0c82: fn_005b0c82(c); return true;
    case 0x5b0c9c: fn_005b0c9c(c); return true;
    case 0x5b0ca6: fn_005b0ca6(c); return true;
    case 0x5b0cad: fn_005b0cad(c); return true;
    case 0x5b0cb4: fn_005b0cb4(c); return true;
    case 0x5b0cba: fn_005b0cba(c); return true;
    case 0x5b0cc5: fn_005b0cc5(c); return true;
    case 0x5b0ced: fn_005b0ced(c); return true;
    case 0x5b0cf5: fn_005b0cf5(c); return true;
    case 0x5b0d10: fn_005b0d10(c); return true;
    case 0x5b0d17: fn_005b0d17(c); return true;
    case 0x5b0d1a: fn_005b0d1a(c); return true;
    case 0x5b0d21: fn_005b0d21(c); return true;
    case 0x5b0d27: fn_005b0d27(c); return true;
    case 0x5b0d2a: fn_005b0d2a(c); return true;
    case 0x5b0d31: fn_005b0d31(c); return true;
    case 0x5b0d38: fn_005b0d38(c); return true;
    case 0x5b0d3c: fn_005b0d3c(c); return true;
    case 0x5b0d63: fn_005b0d63(c); return true;
    case 0x5b0d73: fn_005b0d73(c); return true;
    case 0x5b0d8b: fn_005b0d8b(c); return true;
    case 0x5b0d90: fn_005b0d90(c); return true;
    case 0x5b0d94: fn_005b0d94(c); return true;
    case 0x5b0da9: fn_005b0da9(c); return true;
    case 0x5b0daf: fn_005b0daf(c); return true;
    case 0x5b0dd0: fn_005b0dd0(c); return true;
    case 0x5b0df3: fn_005b0df3(c); return true;
    case 0x5b0e00: fn_005b0e00(c); return true;
    case 0x5b0e08: fn_005b0e08(c); return true;
    case 0x5b0e12: fn_005b0e12(c); return true;
    case 0x5b0e16: fn_005b0e16(c); return true;
    case 0x5b0e3c: fn_005b0e3c(c); return true;
    case 0x5b0e41: fn_005b0e41(c); return true;
    case 0x5b0e48: fn_005b0e48(c); return true;
    case 0x5b0e4d: fn_005b0e4d(c); return true;
    case 0x5b0e56: fn_005b0e56(c); return true;
    case 0x5b0e5f: fn_005b0e5f(c); return true;
    case 0x5b0e66: fn_005b0e66(c); return true;
    case 0x5b0e6c: fn_005b0e6c(c); return true;
    case 0x5b0e80: fn_005b0e80(c); return true;
    case 0x5b0e87: fn_005b0e87(c); return true;
    case 0x5b0e94: fn_005b0e94(c); return true;
    case 0x5b0e9a: fn_005b0e9a(c); return true;
    case 0x5b0ea2: fn_005b0ea2(c); return true;
    case 0x5b0eb1: fn_005b0eb1(c); return true;
    case 0x5b0eb7: fn_005b0eb7(c); return true;
    case 0x5b0eb9: fn_005b0eb9(c); return true;
    case 0x5b0ec3: fn_005b0ec3(c); return true;
    case 0x5b0ec4: fn_005b0ec4(c); return true;
    case 0x5b0ec8: fn_005b0ec8(c); return true;
    case 0x5b0edd: fn_005b0edd(c); return true;
    case 0x5b0ee4: fn_005b0ee4(c); return true;
    case 0x5b0ef0: fn_005b0ef0(c); return true;
    case 0x5b0efb: fn_005b0efb(c); return true;
    case 0x5b0f09: fn_005b0f09(c); return true;
    case 0x5b0f11: fn_005b0f11(c); return true;
    case 0x5b0f20: fn_005b0f20(c); return true;
    case 0x5b0f2f: fn_005b0f2f(c); return true;
    case 0x5b0f35: fn_005b0f35(c); return true;
    case 0x5b0f3c: fn_005b0f3c(c); return true;
    case 0x5b0f4e: fn_005b0f4e(c); return true;
    case 0x5b0f54: fn_005b0f54(c); return true;
    case 0x5b0f5a: fn_005b0f5a(c); return true;
    case 0x5b0f78: fn_005b0f78(c); return true;
    case 0x5b0f7d: fn_005b0f7d(c); return true;
    case 0x5b0f87: fn_005b0f87(c); return true;
    case 0x5b0f8e: fn_005b0f8e(c); return true;
    case 0x5b0f93: fn_005b0f93(c); return true;
    case 0x5b0f9d: fn_005b0f9d(c); return true;
    case 0x5b0faa: fn_005b0faa(c); return true;
    case 0x5b0fb5: fn_005b0fb5(c); return true;
    case 0x5b0fc4: fn_005b0fc4(c); return true;
    case 0x5b0fd6: fn_005b0fd6(c); return true;
    case 0x5b0fe0: fn_005b0fe0(c); return true;
    case 0x5b0fe5: fn_005b0fe5(c); return true;
    case 0x5b100b: fn_005b100b(c); return true;
    case 0x5b101c: fn_005b101c(c); return true;
    case 0x5b102e: fn_005b102e(c); return true;
    case 0x5b1034: fn_005b1034(c); return true;
    case 0x5b1056: fn_005b1056(c); return true;
    case 0x5b1066: fn_005b1066(c); return true;
    case 0x5b107e: fn_005b107e(c); return true;
    case 0x5b1093: fn_005b1093(c); return true;
    case 0x5b10a5: fn_005b10a5(c); return true;
    case 0x5b10ab: fn_005b10ab(c); return true;
    case 0x5b10b0: fn_005b10b0(c); return true;
    case 0x5b10b1: fn_005b10b1(c); return true;
    case 0x5b1140: fn_005b1140(c); return true;
    case 0x5b116c: fn_005b116c(c); return true;
    case 0x5b1174: fn_005b1174(c); return true;
    case 0x5b117b: fn_005b117b(c); return true;
    case 0x5b1189: fn_005b1189(c); return true;
    case 0x5b1192: fn_005b1192(c); return true;
    case 0x5b119b: fn_005b119b(c); return true;
    case 0x5b11ad: fn_005b11ad(c); return true;
    case 0x5b11f5: fn_005b11f5(c); return true;
    case 0x5b1232: fn_005b1232(c); return true;
    case 0x5b1247: fn_005b1247(c); return true;
    case 0x5b1255: fn_005b1255(c); return true;
    case 0x5b125c: fn_005b125c(c); return true;
    case 0x5b1278: fn_005b1278(c); return true;
    case 0x5b1290: fn_005b1290(c); return true;
    case 0x5b12b3: fn_005b12b3(c); return true;
    case 0x5b12d5: fn_005b12d5(c); return true;
    case 0x5b1301: fn_005b1301(c); return true;
    case 0x5b1311: fn_005b1311(c); return true;
    case 0x5b1329: fn_005b1329(c); return true;
    case 0x5b1332: fn_005b1332(c); return true;
    case 0x5b1343: fn_005b1343(c); return true;
    case 0x5b1357: fn_005b1357(c); return true;
    case 0x5b1364: fn_005b1364(c); return true;
    case 0x5b1369: fn_005b1369(c); return true;
    case 0x5b1375: fn_005b1375(c); return true;
    case 0x5b137c: fn_005b137c(c); return true;
    case 0x5b1383: fn_005b1383(c); return true;
    case 0x5b1387: fn_005b1387(c); return true;
    case 0x5b138b: fn_005b138b(c); return true;
    case 0x5b138f: fn_005b138f(c); return true;
    case 0x5b1393: fn_005b1393(c); return true;
    case 0x5b1397: fn_005b1397(c); return true;
    case 0x5b1399: fn_005b1399(c); return true;
    case 0x5b13a0: fn_005b13a0(c); return true;
    case 0x5b13a3: fn_005b13a3(c); return true;
    case 0x5b13ba: fn_005b13ba(c); return true;
    case 0x5b13c4: fn_005b13c4(c); return true;
    case 0x5b13cb: fn_005b13cb(c); return true;
    case 0x5b13d2: fn_005b13d2(c); return true;
    case 0x5b13dc: fn_005b13dc(c); return true;
    case 0x5b13e7: fn_005b13e7(c); return true;
    case 0x5b1410: fn_005b1410(c); return true;
    case 0x5b141c: fn_005b141c(c); return true;
    case 0x5b142a: fn_005b142a(c); return true;
    case 0x5b142f: fn_005b142f(c); return true;
    case 0x5b1436: fn_005b1436(c); return true;
    case 0x5b143d: fn_005b143d(c); return true;
    case 0x5b1441: fn_005b1441(c); return true;
    case 0x5b1445: fn_005b1445(c); return true;
    case 0x5b1449: fn_005b1449(c); return true;
    case 0x5b144d: fn_005b144d(c); return true;
    case 0x5b1454: fn_005b1454(c); return true;
    case 0x5b145b: fn_005b145b(c); return true;
    case 0x5b145f: fn_005b145f(c); return true;
    case 0x5b1463: fn_005b1463(c); return true;
    case 0x5b1467: fn_005b1467(c); return true;
    case 0x5b146b: fn_005b146b(c); return true;
    case 0x5b146f: fn_005b146f(c); return true;
    case 0x5b1471: fn_005b1471(c); return true;
    case 0x5b1478: fn_005b1478(c); return true;
    case 0x5b147b: fn_005b147b(c); return true;
    case 0x5b1492: fn_005b1492(c); return true;
    case 0x5b149c: fn_005b149c(c); return true;
    case 0x5b14a3: fn_005b14a3(c); return true;
    case 0x5b14aa: fn_005b14aa(c); return true;
    case 0x5b14b0: fn_005b14b0(c); return true;
    case 0x5b14bb: fn_005b14bb(c); return true;
    case 0x5b14e3: fn_005b14e3(c); return true;
    case 0x5b14eb: fn_005b14eb(c); return true;
    case 0x5b14f4: fn_005b14f4(c); return true;
    case 0x5b1505: fn_005b1505(c); return true;
    case 0x5b150c: fn_005b150c(c); return true;
    case 0x5b150f: fn_005b150f(c); return true;
    case 0x5b1516: fn_005b1516(c); return true;
    case 0x5b151c: fn_005b151c(c); return true;
    case 0x5b151f: fn_005b151f(c); return true;
    case 0x5b152f: fn_005b152f(c); return true;
    case 0x5b153a: fn_005b153a(c); return true;
    case 0x5b1544: fn_005b1544(c); return true;
    case 0x5b1548: fn_005b1548(c); return true;
    case 0x5b154a: fn_005b154a(c); return true;
    case 0x5b1550: fn_005b1550(c); return true;
    case 0x5b1559: fn_005b1559(c); return true;
    case 0x5b1561: fn_005b1561(c); return true;
    case 0x5b1575: fn_005b1575(c); return true;
    case 0x5b157d: fn_005b157d(c); return true;
    case 0x5b158f: fn_005b158f(c); return true;
    case 0x5b15a4: fn_005b15a4(c); return true;
    case 0x5b15b9: fn_005b15b9(c); return true;
    case 0x5b15ce: fn_005b15ce(c); return true;
    case 0x5b15d3: fn_005b15d3(c); return true;
    case 0x5b15da: fn_005b15da(c); return true;
    case 0x5b15f0: fn_005b15f0(c); return true;
    case 0x5b15f8: fn_005b15f8(c); return true;
    case 0x5b1614: fn_005b1614(c); return true;
    case 0x5b161b: fn_005b161b(c); return true;
    case 0x5b1633: fn_005b1633(c); return true;
    case 0x5b1651: fn_005b1651(c); return true;
    case 0x5b165b: fn_005b165b(c); return true;
    case 0x5b1662: fn_005b1662(c); return true;
    case 0x5b1667: fn_005b1667(c); return true;
    case 0x5b1671: fn_005b1671(c); return true;
    case 0x5b1678: fn_005b1678(c); return true;
    case 0x5b167f: fn_005b167f(c); return true;
    case 0x5b1695: fn_005b1695(c); return true;
    case 0x5b1697: fn_005b1697(c); return true;
    case 0x5b1700: fn_005b1700(c); return true;
    case 0x5b1709: fn_005b1709(c); return true;
    case 0x5b170d: fn_005b170d(c); return true;
    case 0x5b1717: fn_005b1717(c); return true;
    case 0x5b171e: fn_005b171e(c); return true;
    case 0x5b1726: fn_005b1726(c); return true;
    case 0x5b1731: fn_005b1731(c); return true;
    case 0x5b173b: fn_005b173b(c); return true;
    case 0x5b174c: fn_005b174c(c); return true;
    case 0x5b1755: fn_005b1755(c); return true;
    case 0x5b175f: fn_005b175f(c); return true;
    case 0x5b1766: fn_005b1766(c); return true;
    case 0x5b1771: fn_005b1771(c); return true;
    case 0x5b1785: fn_005b1785(c); return true;
    case 0x5b1790: fn_005b1790(c); return true;
    case 0x5b179c: fn_005b179c(c); return true;
    case 0x5b17ab: fn_005b17ab(c); return true;
    case 0x5b17b7: fn_005b17b7(c); return true;
    case 0x5b17c6: fn_005b17c6(c); return true;
    case 0x5b17d7: fn_005b17d7(c); return true;
    case 0x5b17ed: fn_005b17ed(c); return true;
    case 0x5b17f2: fn_005b17f2(c); return true;
    case 0x5b1808: fn_005b1808(c); return true;
    case 0x5b180d: fn_005b180d(c); return true;
    case 0x5b1823: fn_005b1823(c); return true;
    case 0x5b1828: fn_005b1828(c); return true;
    case 0x5b183e: fn_005b183e(c); return true;
    case 0x5b1843: fn_005b1843(c); return true;
    case 0x5b185e: fn_005b185e(c); return true;
    case 0x5b1871: fn_005b1871(c); return true;
    case 0x5b188d: fn_005b188d(c); return true;
    case 0x5b1897: fn_005b1897(c); return true;
    case 0x5b189f: fn_005b189f(c); return true;
    case 0x5b18a6: fn_005b18a6(c); return true;
    case 0x5b18ac: fn_005b18ac(c); return true;
    case 0x5b18b7: fn_005b18b7(c); return true;
    case 0x5b18e1: fn_005b18e1(c); return true;
    case 0x5b18ea: fn_005b18ea(c); return true;
    case 0x5b1907: fn_005b1907(c); return true;
    case 0x5b190e: fn_005b190e(c); return true;
    case 0x5b1911: fn_005b1911(c); return true;
    case 0x5b1918: fn_005b1918(c); return true;
    case 0x5b191e: fn_005b191e(c); return true;
    case 0x5b1922: fn_005b1922(c); return true;
    case 0x5b192e: fn_005b192e(c); return true;
    case 0x5b1937: fn_005b1937(c); return true;
    case 0x5b193d: fn_005b193d(c); return true;
    case 0x5b1944: fn_005b1944(c); return true;
    case 0x5b194c: fn_005b194c(c); return true;
    case 0x5b1960: fn_005b1960(c); return true;
    case 0x5b196e: fn_005b196e(c); return true;
    case 0x5b197e: fn_005b197e(c); return true;
    case 0x5b198d: fn_005b198d(c); return true;
    case 0x5b1992: fn_005b1992(c); return true;
    case 0x5b1997: fn_005b1997(c); return true;
    case 0x5b199c: fn_005b199c(c); return true;
    case 0x5b19a1: fn_005b19a1(c); return true;
    case 0x5b19af: fn_005b19af(c); return true;
    case 0x5b19b6: fn_005b19b6(c); return true;
    case 0x5b19bb: fn_005b19bb(c); return true;
    case 0x5b19c2: fn_005b19c2(c); return true;
    case 0x5b19c7: fn_005b19c7(c); return true;
    case 0x5b19ce: fn_005b19ce(c); return true;
    case 0x5b19d3: fn_005b19d3(c); return true;
    case 0x5b19da: fn_005b19da(c); return true;
    case 0x5b1a10: fn_005b1a10(c); return true;
    case 0x5b1a18: fn_005b1a18(c); return true;
    case 0x5b1a50: fn_005b1a50(c); return true;
    case 0x5b1a60: fn_005b1a60(c); return true;
    case 0x5b1a70: fn_005b1a70(c); return true;
    case 0x5b1a7b: fn_005b1a7b(c); return true;
    case 0x5b1a84: fn_005b1a84(c); return true;
    case 0x5b1a8c: fn_005b1a8c(c); return true;
    case 0x5b1a92: fn_005b1a92(c); return true;
    case 0x5b1aa3: fn_005b1aa3(c); return true;
    case 0x5b1aaa: fn_005b1aaa(c); return true;
    case 0x5b1ab1: fn_005b1ab1(c); return true;
    case 0x5b1ab2: fn_005b1ab2(c); return true;
    case 0x5b1ac0: fn_005b1ac0(c); return true;
    case 0x5b1ac9: fn_005b1ac9(c); return true;
    case 0x5b1ad3: fn_005b1ad3(c); return true;
    case 0x5b1ad8: fn_005b1ad8(c); return true;
    case 0x5b1ae2: fn_005b1ae2(c); return true;
    case 0x5b1ae7: fn_005b1ae7(c); return true;
    case 0x5b1af1: fn_005b1af1(c); return true;
    case 0x5b1af6: fn_005b1af6(c); return true;
    case 0x5b1b00: fn_005b1b00(c); return true;
    case 0x5b1b05: fn_005b1b05(c); return true;
    case 0x5b1b0f: fn_005b1b0f(c); return true;
    case 0x5b1b14: fn_005b1b14(c); return true;
    case 0x5b1b1b: fn_005b1b1b(c); return true;
    case 0x5b1b20: fn_005b1b20(c); return true;
    case 0x5b1b30: fn_005b1b30(c); return true;
    case 0x5b1b40: fn_005b1b40(c); return true;
    case 0x5b1b45: fn_005b1b45(c); return true;
    case 0x5b1b57: fn_005b1b57(c); return true;
    case 0x5b1b63: fn_005b1b63(c); return true;
    case 0x5b1b6a: fn_005b1b6a(c); return true;
    case 0x5b1b72: fn_005b1b72(c); return true;
    case 0x5b1b8b: fn_005b1b8b(c); return true;
    case 0x5b1b92: fn_005b1b92(c); return true;
    case 0x5b1b9b: fn_005b1b9b(c); return true;
    case 0x5b1ba9: fn_005b1ba9(c); return true;
    case 0x5b1bad: fn_005b1bad(c); return true;
    case 0x5b1bb4: fn_005b1bb4(c); return true;
    case 0x5b1bc2: fn_005b1bc2(c); return true;
    case 0x5b1bca: fn_005b1bca(c); return true;
    case 0x5b1bdd: fn_005b1bdd(c); return true;
    case 0x5b1be3: fn_005b1be3(c); return true;
    case 0x5b1bf5: fn_005b1bf5(c); return true;
    case 0x5b1bf8: fn_005b1bf8(c); return true;
    case 0x5b1bfc: fn_005b1bfc(c); return true;
    case 0x5b1c06: fn_005b1c06(c); return true;
    case 0x5b1c0d: fn_005b1c0d(c); return true;
    case 0x5b1c22: fn_005b1c22(c); return true;
    case 0x5b1c28: fn_005b1c28(c); return true;
    case 0x5b1c3a: fn_005b1c3a(c); return true;
    case 0x5b1c41: fn_005b1c41(c); return true;
    case 0x5b1c46: fn_005b1c46(c); return true;
    case 0x5b1c50: fn_005b1c50(c); return true;
    case 0x5b1c57: fn_005b1c57(c); return true;
    case 0x5b1c6c: fn_005b1c6c(c); return true;
    case 0x5b1c72: fn_005b1c72(c); return true;
    case 0x5b1c79: fn_005b1c79(c); return true;
    case 0x5b1c80: fn_005b1c80(c); return true;
    case 0x5b1c85: fn_005b1c85(c); return true;
    case 0x5b1c90: fn_005b1c90(c); return true;
    case 0x5b1c9d: fn_005b1c9d(c); return true;
    case 0x5b1cab: fn_005b1cab(c); return true;
    case 0x5b1cb0: fn_005b1cb0(c); return true;
    case 0x5b1cbe: fn_005b1cbe(c); return true;
    case 0x5b1cd2: fn_005b1cd2(c); return true;
    case 0x5b1cd9: fn_005b1cd9(c); return true;
    case 0x5b1ce0: fn_005b1ce0(c); return true;
    case 0x5b1ced: fn_005b1ced(c); return true;
    case 0x5b1cf8: fn_005b1cf8(c); return true;
    case 0x5b1d01: fn_005b1d01(c); return true;
    case 0x5b1d12: fn_005b1d12(c); return true;
    case 0x5b1d19: fn_005b1d19(c); return true;
    case 0x5b1d2e: fn_005b1d2e(c); return true;
    case 0x5b1d3d: fn_005b1d3d(c); return true;
    case 0x5b1d43: fn_005b1d43(c); return true;
    case 0x5b1d48: fn_005b1d48(c); return true;
    case 0x5b1d59: fn_005b1d59(c); return true;
    case 0x5b1d60: fn_005b1d60(c); return true;
    case 0x5b1d75: fn_005b1d75(c); return true;
    case 0x5b1d84: fn_005b1d84(c); return true;
    case 0x5b1d8a: fn_005b1d8a(c); return true;
    case 0x5b1d90: fn_005b1d90(c); return true;
    case 0x5b1d98: fn_005b1d98(c); return true;
    case 0x5b1d9f: fn_005b1d9f(c); return true;
    case 0x5b1da5: fn_005b1da5(c); return true;
    case 0x5b1da8: fn_005b1da8(c); return true;
    default: return false;
    }
}
