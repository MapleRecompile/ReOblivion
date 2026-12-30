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
__attribute__((noinline)) void fn_0065eded(X86 *RECOMP_CTX c) {
    {   /* 0065eded PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065edef CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65edf4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x65edefu; recomp_jump(c, 0x65edf4u); return;
}
__attribute__((noinline)) void fn_0065edf4(X86 *RECOMP_CTX c) {
    {   /* 0065edf4 ADD ESP,0x4 */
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
    {   /* 0065edf7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65edf9u; recomp_jump(c, 0x65ee08u); return; }  /* 0065edf9 JE 0x65ee08 */
    c->eip = 0x65edf9u; recomp_jump(c, 0x65edfbu); return;
}
__attribute__((noinline)) void fn_0065edfb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0065edfb MOV ECX,dword ptr [EDI] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0065edfd MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0065edff MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x65ee06u; recomp_jump(c, 0x65ee0au); return;  /* 0065ee06 JMP 0x65ee0a */
}
__attribute__((noinline)) void fn_0065ee08(X86 *RECOMP_CTX c) {
    {   /* 0065ee08 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65ee08u; recomp_jump(c, 0x65ee0au); return;
}
__attribute__((noinline)) void fn_0065ee0a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0065ee0a MOV EDX,dword ptr [EDI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0065ee0d MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 0065ee10 MOV dword ptr [EDI + 0x4],EAX */
    c->eip = 0x65ee10u; recomp_jump(c, 0x65ee13u); return;
}
__attribute__((noinline)) void fn_0065ee13(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 0065ee13 MOV dword ptr [EDI],ESI */
    c->eip = 0x65ee13u; recomp_jump(c, 0x65ee15u); return;
}
__attribute__((noinline)) void fn_0065ee15(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0065ee15 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0065ee18 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65ee1au; recomp_jump(c, 0x65edd0u); return; }  /* 0065ee1a JNE 0x65edd0 */
    c->eip = 0x65ee1au; recomp_jump(c, 0x65ee1cu); return;
}
__attribute__((noinline)) void fn_0065ee1c(X86 *RECOMP_CTX c) {
    {   /* 0065ee1c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ee1eu; recomp_jump(c, 0x65ef32u); return; }  /* 0065ee1e JE 0x65ef32 */
    c->eip = 0x65ee1eu; recomp_jump(c, 0x65ee24u); return;
}
__attribute__((noinline)) void fn_0065ee24(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x2u) & 0xffu);  /* 0065ee24 MOV BL,0x2 */
    c->eip = 0x65ee24u; recomp_jump(c, 0x65ee26u); return;
}
__attribute__((noinline)) void fn_0065ee26(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0065ee26 MOV ESI,dword ptr [EDI] */
    {   /* 0065ee28 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ee2au; recomp_jump(c, 0x65ef32u); return; }  /* 0065ee2a JE 0x65ef32 */
    c->eip = 0x65ee2au; recomp_jump(c, 0x65ee30u); return;
}
__attribute__((noinline)) void fn_0065ee30(X86 *RECOMP_CTX c) {
    {   /* 0065ee30 CMP ESI,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[6], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ee36u; recomp_jump(c, 0x65ef08u); return; }  /* 0065ee36 JE 0x65ef08 */
    c->eip = 0x65ee36u; recomp_jump(c, 0x65ee3cu); return;
}
__attribute__((noinline)) void fn_0065ee3c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0065ee3c MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0065ee3f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ee41u; recomp_jump(c, 0x65ef08u); return; }  /* 0065ee41 JE 0x65ef08 */
    c->eip = 0x65ee41u; recomp_jump(c, 0x65ee47u); return;
}
__attribute__((noinline)) void fn_0065ee47(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0065ee47 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = c->r[0];  /* 0065ee4a MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x5u);  /* 0065ee4c SHR ECX,0x5 */
    {   /* 0065ee4f TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65ee52u; recomp_jump(c, 0x65ef08u); return; }  /* 0065ee52 JNE 0x65ef08 */
    c->eip = 0x65ee52u; recomp_jump(c, 0x65ee58u); return;
}
__attribute__((noinline)) void fn_0065ee58(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0xbu);  /* 0065ee58 SHR EAX,0xb */
    {   /* 0065ee5b TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65ee5du; recomp_jump(c, 0x65ef08u); return; }  /* 0065ee5d JNE 0x65ef08 */
    c->eip = 0x65ee5du; recomp_jump(c, 0x65ee63u); return;
}
__attribute__((noinline)) void fn_0065ee63(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0065ee63 MOV EDX,dword ptr [ESI] */
    {   /* 0065ee65 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065ee67 MOV ECX,ESI */
    {   /* 0065ee69 CALL dword ptr [EDX + 0x334] */
        uint32_t t_ = rd32((c->r[2] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x65ee6fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65ee69u; recomp_jump(c, 0x65ee6fu); return;
}
__attribute__((noinline)) void fn_0065ee6f(X86 *RECOMP_CTX c) {
    {   /* 0065ee6f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65ee71u; recomp_jump(c, 0x65ef08u); return; }  /* 0065ee71 JNE 0x65ef08 */
    c->eip = 0x65ee71u; recomp_jump(c, 0x65ee77u); return;
}
__attribute__((noinline)) void fn_0065ee77(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065ee77 MOV ECX,ESI */
    {   /* 0065ee79 CALL 0x645460 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ee7eu);
        recomp_call(c, 0x645460u);
    }
    c->eip = 0x65ee79u; recomp_jump(c, 0x65ee7eu); return;
}
__attribute__((noinline)) void fn_0065ee7e(X86 *RECOMP_CTX c) {
    {   /* 0065ee7e FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = 0xad5064u;  /* 0065ee82 MOV ECX,0xad5064 */
    {   /* 0065ee87 CALL 0x4029e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ee8cu);
        recomp_call(c, 0x4029e0u);
    }
    c->eip = 0x65ee87u; recomp_jump(c, 0x65ee8cu); return;
}
__attribute__((noinline)) void fn_0065ee8c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0065ee8c FLD float ptr [ESP + 0xc] */
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 0065ee90 FSUBR ST1 */
    {   /* 0065ee92 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));  /* 0065ee96 FCOM float ptr [ESP + 0xc] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065ee9a FNSTSW AX */
    {   /* 0065ee9c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x65ee9fu; recomp_jump(c, 0x65eeb1u); return; }  /* 0065ee9f JP 0x65eeb1 */
    c->eip = 0x65ee9fu; recomp_jump(c, 0x65eea1u); return;
}
__attribute__((noinline)) void fn_0065eea1(X86 *RECOMP_CTX c) {
    {   /* 0065eea1 FADD float ptr [0x9eb4e4] */
        double v_ = (double)rdf32(0x9eb4e4u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0065eea7 FSUB float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0065eeab FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x65eeafu; recomp_jump(c, 0x65eeb3u); return;  /* 0065eeaf JMP 0x65eeb3 */
}
__attribute__((noinline)) void fn_0065eeb1(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0065eeb1 FSTP ST0 */
    c->eip = 0x65eeb1u; recomp_jump(c, 0x65eeb3u); return;
}
__attribute__((noinline)) void fn_0065eeb3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0065eeb3 FLD float ptr [ESP + 0x14] */
    {   /* 0065eeb7 FCOMP double ptr [0x9ebf28] */
        fcom(c, ST(c, 0), rdf64(0x9ebf28u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065eebd FNSTSW AX */
    {   /* 0065eebf TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x65eec2u; recomp_jump(c, 0x65eeccu); return; }  /* 0065eec2 JP 0x65eecc */
    c->eip = 0x65eec2u; recomp_jump(c, 0x65eec4u); return;
}
__attribute__((noinline)) void fn_0065eec4(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0065eec4 MOV dword ptr [ESP + 0x14],0x0 */
    c->eip = 0x65eec4u; recomp_jump(c, 0x65eeccu); return;
}
__attribute__((noinline)) void fn_0065eecc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0065eecc MOV EAX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0065eecf MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0065eed2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65eed4u; recomp_jump(c, 0x65eedbu); return; }  /* 0065eed4 JE 0x65eedb */
    c->eip = 0x65eed4u; recomp_jump(c, 0x65eed6u); return;
}
__attribute__((noinline)) void fn_0065eed6(X86 *RECOMP_CTX c) {
    {   /* 0065eed6 CMP byte ptr [EAX + 0x20],BL */
        uint32_t ad_ = (c->r[0] + 0x20u);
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
    if (c->eflags_zf) { c->eip = 0x65eed9u; recomp_jump(c, 0x65eee6u); return; }  /* 0065eed9 JE 0x65eee6 */
    c->eip = 0x65eed9u; recomp_jump(c, 0x65eedbu); return;
}
__attribute__((noinline)) void fn_0065eedb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065eedb MOV ECX,ESI */
    {   /* 0065eedd CALL 0x5d2270 */
        c->r[4] -= 4; wr32(c->r[4], 0x65eee2u);
        recomp_call(c, 0x5d2270u);
    }
    c->eip = 0x65eeddu; recomp_jump(c, 0x65eee2u); return;
}
__attribute__((noinline)) void fn_0065eee2(X86 *RECOMP_CTX c) {
    {   /* 0065eee2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65eee4u; recomp_jump(c, 0x65eef9u); return; }  /* 0065eee4 JE 0x65eef9 */
    c->eip = 0x65eee4u; recomp_jump(c, 0x65eee6u); return;
}
__attribute__((noinline)) void fn_0065eee6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065eee6 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0065eee9 MOV EDX,dword ptr [ECX] */
    {   /* 0065eeeb CALL dword ptr [EDX + 0xc8] */
        uint32_t t_ = rd32((c->r[2] + 0xc8u));
        c->r[4] -= 4; wr32(c->r[4], 0x65eef1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65eeebu; recomp_jump(c, 0x65eef1u); return;
}
__attribute__((noinline)) void fn_0065eef1(X86 *RECOMP_CTX c) {
    {   /* 0065eef1 CMP EAX,dword ptr [0xad51d4] */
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
    if (c->eflags_zf) { c->eip = 0x65eef7u; recomp_jump(c, 0x65ef08u); return; }  /* 0065eef7 JE 0x65ef08 */
    c->eip = 0x65eef7u; recomp_jump(c, 0x65eef9u); return;
}
__attribute__((noinline)) void fn_0065eef9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0065eef9 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[6]);  /* 0065eefd MOV EAX,dword ptr [ESI] */
    {   /* 0065eeff PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065ef00 MOV ECX,ESI */
    {   /* 0065ef02 CALL dword ptr [EAX + 0x1c0] */
        uint32_t t_ = rd32((c->r[0] + 0x1c0u));
        c->r[4] -= 4; wr32(c->r[4], 0x65ef08u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65ef02u; recomp_jump(c, 0x65ef08u); return;
}
__attribute__((noinline)) void fn_0065ef08(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0065ef08 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0065ef0b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ef0du; recomp_jump(c, 0x65ef27u); return; }  /* 0065ef0d JE 0x65ef27 */
    c->eip = 0x65ef0du; recomp_jump(c, 0x65ef0fu); return;
}
__attribute__((noinline)) void fn_0065ef0f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0065ef0f MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[2]));  /* 0065ef12 MOV dword ptr [EDI + 0x4],EDX */
    c->r[1] = rd32(c->r[0]);  /* 0065ef15 MOV ECX,dword ptr [EAX] */
    {   /* 0065ef17 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[7], (uint32_t)(c->r[1]));  /* 0065ef18 MOV dword ptr [EDI],ECX */
    {   /* 0065ef1a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ef1fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x65ef1au; recomp_jump(c, 0x65ef1fu); return;
}
__attribute__((noinline)) void fn_0065ef1f(X86 *RECOMP_CTX c) {
    {   /* 0065ef1f ADD ESP,0x4 */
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
    c->eip = 0x65ef22u; recomp_jump(c, 0x65ee26u); return;  /* 0065ef22 JMP 0x65ee26 */
}
__attribute__((noinline)) void fn_0065ef27(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x0u));  /* 0065ef27 MOV dword ptr [EDI],0x0 */
    c->eip = 0x65ef2du; recomp_jump(c, 0x65ee26u); return;  /* 0065ef2d JMP 0x65ee26 */
}
__attribute__((noinline)) void fn_0065ef32(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0065ef32 MOV ECX,EDI */
    {   /* 0065ef34 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ef39u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x65ef34u; recomp_jump(c, 0x65ef39u); return;
}
__attribute__((noinline)) void fn_0065ef39(X86 *RECOMP_CTX c) {
    {   /* 0065ef39 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065ef3a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ef3fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x65ef3au; recomp_jump(c, 0x65ef3fu); return;
}
__attribute__((noinline)) void fn_0065ef3f(X86 *RECOMP_CTX c) {
    {   /* 0065ef3f ADD ESP,0x4 */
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
    {   /* 0065ef42 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065ef43 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065ef44 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0065ef45 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065ef46 RET 0x4 */
}
__attribute__((noinline)) void fn_0065ef50(X86 *RECOMP_CTX c) {
    {   /* 0065ef50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[1] + 0x60u);  /* 0065ef51 LEA ESI,dword ptr [ECX + 0x60] */
    c->eip = 0x65ef51u; recomp_jump(c, 0x65ef54u); return;
}
__attribute__((noinline)) void fn_0065ef54(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0065ef54 MOV EAX,ESI */
    {   /* 0065ef56 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065ef58 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ef5au; recomp_jump(c, 0x65efa0u); return; }  /* 0065ef5a JE 0x65efa0 */
    c->eip = 0x65ef5au; recomp_jump(c, 0x65ef5cu); return;
}
__attribute__((noinline)) void fn_0065ef5c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0065ef5c LEA ESP,dword ptr [ESP] */
    c->eip = 0x65ef5cu; recomp_jump(c, 0x65ef60u); return;
}
__attribute__((noinline)) void fn_0065ef60(X86 *RECOMP_CTX c) {
    {   /* 0065ef60 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65ef63u; recomp_jump(c, 0x65ef66u); return; }  /* 0065ef63 JE 0x65ef66 */
    c->eip = 0x65ef63u; recomp_jump(c, 0x65ef65u); return;
}
__attribute__((noinline)) void fn_0065ef65(X86 *RECOMP_CTX c) {
    {   /* 0065ef65 INC ECX */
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
    c->eip = 0x65ef65u; recomp_jump(c, 0x65ef66u); return;
}
__attribute__((noinline)) void fn_0065ef66(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0065ef66 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0065ef69 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65ef6bu; recomp_jump(c, 0x65ef60u); return; }  /* 0065ef6b JNE 0x65ef60 */
    c->eip = 0x65ef6bu; recomp_jump(c, 0x65ef6du); return;
}
__attribute__((noinline)) void fn_0065ef6d(X86 *RECOMP_CTX c) {
    {   /* 0065ef6d CMP ECX,dword ptr [0xadd0d8] */
        uint32_t a_ = c->r[1], b_ = rd32(0xadd0d8u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 0065ef73 MOV EAX,ESI */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x65ef75u; recomp_jump(c, 0x65efa2u); return; }  /* 0065ef75 JBE 0x65efa2 */
    c->eip = 0x65ef75u; recomp_jump(c, 0x65ef77u); return;
}
__attribute__((noinline)) void fn_0065ef77(X86 *RECOMP_CTX c) {
    {   /* 0065ef77 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ef79u; recomp_jump(c, 0x65ef54u); return; }  /* 0065ef79 JE 0x65ef54 */
    c->eip = 0x65ef79u; recomp_jump(c, 0x65ef7bu); return;
}
__attribute__((noinline)) void fn_0065ef7b(X86 *RECOMP_CTX c) {
    c->eip = 0x65ef7bu; recomp_jump(c, 0x65ef80u); return;  /* 0065ef7b JMP 0x65ef80 */
}
__attribute__((noinline)) void fn_0065ef80(X86 *RECOMP_CTX c) {
    {   /* 0065ef80 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65ef83u; recomp_jump(c, 0x65ef54u); return; }  /* 0065ef83 JE 0x65ef54 */
    c->eip = 0x65ef83u; recomp_jump(c, 0x65ef85u); return;
}
__attribute__((noinline)) void fn_0065ef85(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0065ef85 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0065ef88 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ef8au; recomp_jump(c, 0x65ef94u); return; }  /* 0065ef8a JE 0x65ef94 */
    c->eip = 0x65ef8au; recomp_jump(c, 0x65ef8cu); return;
}
__attribute__((noinline)) void fn_0065ef8c(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0065ef8c MOV EAX,ECX */
    {   /* 0065ef8e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65ef90u; recomp_jump(c, 0x65ef80u); return; }  /* 0065ef90 JNE 0x65ef80 */
    c->eip = 0x65ef90u; recomp_jump(c, 0x65ef92u); return;
}
__attribute__((noinline)) void fn_0065ef92(X86 *RECOMP_CTX c) {
    c->eip = 0x65ef92u; recomp_jump(c, 0x65ef54u); return;  /* 0065ef92 JMP 0x65ef54 */
}
__attribute__((noinline)) void fn_0065ef94(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0065ef94 MOV EAX,dword ptr [EAX] */
    {   /* 0065ef96 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065ef97 MOV ECX,ESI */
    {   /* 0065ef99 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ef9eu);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x65ef99u; recomp_jump(c, 0x65ef9eu); return;
}
__attribute__((noinline)) void fn_0065ef9e(X86 *RECOMP_CTX c) {
    c->eip = 0x65ef9eu; recomp_jump(c, 0x65ef54u); return;  /* 0065ef9e JMP 0x65ef54 */
}
__attribute__((noinline)) void fn_0065efa0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0065efa0 MOV EAX,ESI */
    c->eip = 0x65efa0u; recomp_jump(c, 0x65efa2u); return;
}
__attribute__((noinline)) void fn_0065efa2(X86 *RECOMP_CTX c) {
    {   /* 0065efa2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0065efa3 RET */
}
__attribute__((noinline)) void fn_0065efb0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0065efb0 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 0065efb4 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65efb6u; recomp_jump(c, 0x65efd1u); return; }  /* 0065efb6 JE 0x65efd1 */
    c->eip = 0x65efb6u; recomp_jump(c, 0x65efb8u); return;
}
__attribute__((noinline)) void fn_0065efb8(X86 *RECOMP_CTX c) {
    {   /* 0065efb8 ADD ECX,0x60 */
        uint32_t a_ = c->r[1], b_ = 0x60u;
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
    c->r[0] = c->r[1];  /* 0065efbb MOV EAX,ECX */
    if (c->eflags_zf) { c->eip = 0x65efbdu; recomp_jump(c, 0x65efcbu); return; }  /* 0065efbd JE 0x65efcb */
    c->eip = 0x65efbdu; recomp_jump(c, 0x65efbfu); return;
}
__attribute__((noinline)) void fn_0065efbf(X86 *RECOMP_CTX c) {
    ;  /* 0065efbf NOP */
    c->eip = 0x65efbfu; recomp_jump(c, 0x65efc0u); return;
}
__attribute__((noinline)) void fn_0065efc0(X86 *RECOMP_CTX c) {
    {   /* 0065efc0 CMP dword ptr [EAX],EDX */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x65efc2u; recomp_jump(c, 0x65efd1u); return; }  /* 0065efc2 JE 0x65efd1 */
    c->eip = 0x65efc2u; recomp_jump(c, 0x65efc4u); return;
}
__attribute__((noinline)) void fn_0065efc4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0065efc4 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0065efc7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65efc9u; recomp_jump(c, 0x65efc0u); return; }  /* 0065efc9 JNE 0x65efc0 */
    c->eip = 0x65efc9u; recomp_jump(c, 0x65efcbu); return;
}
__attribute__((noinline)) void fn_0065efcb(X86 *RECOMP_CTX c) {
    {   /* 0065efcb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065efcc CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x65efd1u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x65efccu; recomp_jump(c, 0x65efd1u); return;
}
__attribute__((noinline)) void fn_0065efd1(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0065efd1 RET 0x8 */
}
__attribute__((noinline)) void fn_0065efe0(X86 *RECOMP_CTX c) {
    {   /* 0065efe0 ADD ECX,0x60 */
        uint32_t a_ = c->r[1], b_ = 0x60u;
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
    c->eip = 0x65efe3u; recomp_jump(c, 0x467c30u); return;  /* 0065efe3 JMP 0x467c30 */
}
__attribute__((noinline)) void fn_0065eff0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0065eff0 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 0065eff4 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65eff6u; recomp_jump(c, 0x65f031u); return; }  /* 0065eff6 JE 0x65f031 */
    c->eip = 0x65eff6u; recomp_jump(c, 0x65eff8u); return;
}
__attribute__((noinline)) void fn_0065eff8(X86 *RECOMP_CTX c) {
    {   /* 0065eff8 CMP EDX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[2], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65effeu; recomp_jump(c, 0x65f031u); return; }  /* 0065effe JE 0x65f031 */
    c->eip = 0x65effeu; recomp_jump(c, 0x65f000u); return;
}
__attribute__((noinline)) void fn_0065f000(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0x60u);  /* 0065f000 LEA EAX,dword ptr [ECX + 0x60] */
    {   /* 0065f003 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f005 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x65f006u; recomp_jump(c, 0x65f025u); return; }  /* 0065f006 JE 0x65f025 */
    c->eip = 0x65f006u; recomp_jump(c, 0x65f008u); return;
}
__attribute__((noinline)) void fn_0065f008(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0065f008 MOV ESI,dword ptr [ESP + 0xc] */
    c->r[4] = c->r[4];  /* 0065f00c LEA ESP,dword ptr [ESP] */
    c->eip = 0x65f00cu; recomp_jump(c, 0x65f010u); return;
}
__attribute__((noinline)) void fn_0065f010(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0065f010 MOV ECX,dword ptr [EAX] */
    {   /* 0065f012 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f014u; recomp_jump(c, 0x65f025u); return; }  /* 0065f014 JE 0x65f025 */
    c->eip = 0x65f014u; recomp_jump(c, 0x65f016u); return;
}
__attribute__((noinline)) void fn_0065f016(X86 *RECOMP_CTX c) {
    {   /* 0065f016 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x65f018u; recomp_jump(c, 0x65f025u); return; }  /* 0065f018 JLE 0x65f025 */
    c->eip = 0x65f018u; recomp_jump(c, 0x65f01au); return;
}
__attribute__((noinline)) void fn_0065f01a(X86 *RECOMP_CTX c) {
    {   /* 0065f01a CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f01cu; recomp_jump(c, 0x65f02bu); return; }  /* 0065f01c JE 0x65f02b */
    c->eip = 0x65f01cu; recomp_jump(c, 0x65f01eu); return;
}
__attribute__((noinline)) void fn_0065f01e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0065f01e MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0065f021 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f023u; recomp_jump(c, 0x65f010u); return; }  /* 0065f023 JNE 0x65f010 */
    c->eip = 0x65f023u; recomp_jump(c, 0x65f025u); return;
}
__attribute__((noinline)) void fn_0065f025(X86 *RECOMP_CTX c) {
    {   /* 0065f025 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f027 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0065f028 RET 0x8 */
}
__attribute__((noinline)) void fn_0065f02b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0065f02b MOV AL,0x1 */
    {   /* 0065f02d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0065f02e RET 0x8 */
}
__attribute__((noinline)) void fn_0065f031(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0065f031 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0065f033 RET 0x8 */
}
__attribute__((noinline)) void fn_0065f040(X86 *RECOMP_CTX c) {
    {   /* 0065f040 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[1] + 0x58u);  /* 0065f041 LEA EBP,dword ptr [ECX + 0x58] */
    c->r[0] = c->r[5];  /* 0065f044 MOV EAX,EBP */
    {   /* 0065f046 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f048 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0065f049 MOV ESI,dword ptr [ESP + 0xc] */
    if (c->eflags_zf) { c->eip = 0x65f04du; recomp_jump(c, 0x65f05bu); return; }  /* 0065f04d JE 0x65f05b */
    c->eip = 0x65f04du; recomp_jump(c, 0x65f04fu); return;
}
__attribute__((noinline)) void fn_0065f04f(X86 *RECOMP_CTX c) {
    ;  /* 0065f04f NOP */
    c->eip = 0x65f04fu; recomp_jump(c, 0x65f050u); return;
}
__attribute__((noinline)) void fn_0065f050(X86 *RECOMP_CTX c) {
    {   /* 0065f050 CMP dword ptr [EAX],ESI */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd32(ad_), b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f052u; recomp_jump(c, 0x65f0c7u); return; }  /* 0065f052 JE 0x65f0c7 */
    c->eip = 0x65f052u; recomp_jump(c, 0x65f054u); return;
}
__attribute__((noinline)) void fn_0065f054(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0065f054 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0065f057 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f059u; recomp_jump(c, 0x65f050u); return; }  /* 0065f059 JNE 0x65f050 */
    c->eip = 0x65f059u; recomp_jump(c, 0x65f05bu); return;
}
__attribute__((noinline)) void fn_0065f05b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065f05b MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 0065f05e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f060u; recomp_jump(c, 0x65f0c7u); return; }  /* 0065f060 JE 0x65f0c7 */
    c->eip = 0x65f060u; recomp_jump(c, 0x65f062u); return;
}
__attribute__((noinline)) void fn_0065f062(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0065f062 MOV EAX,dword ptr [ECX] */
    {   /* 0065f064 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f065 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f066 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f069u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f066u; recomp_jump(c, 0x65f069u); return;
}
__attribute__((noinline)) void fn_0065f069(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065f069 MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 0065f06b MOV EDI,EAX */
    {   /* 0065f06d CALL 0x646530 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f072u);
        recomp_call(c, 0x646530u);
    }
    c->eip = 0x65f06du; recomp_jump(c, 0x65f072u); return;
}
__attribute__((noinline)) void fn_0065f072(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0065f072 MOV EDX,dword ptr [ESI] */
    {   /* 0065f074 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065f076 MOV ECX,ESI */
    c->r[3] = c->r[0];  /* 0065f078 MOV EBX,EAX */
    {   /* 0065f07a CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f080u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f07au; recomp_jump(c, 0x65f080u); return;
}
__attribute__((noinline)) void fn_0065f080(X86 *RECOMP_CTX c) {
    {   /* 0065f080 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f082u; recomp_jump(c, 0x65f0b1u); return; }  /* 0065f082 JNE 0x65f0b1 */
    c->eip = 0x65f082u; recomp_jump(c, 0x65f084u); return;
}
__attribute__((noinline)) void fn_0065f084(X86 *RECOMP_CTX c) {
    {   /* 0065f084 CMP EDI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x65f086u; recomp_jump(c, 0x65f0b1u); return; }  /* 0065f086 JNE 0x65f0b1 */
    c->eip = 0x65f086u; recomp_jump(c, 0x65f088u); return;
}
__attribute__((noinline)) void fn_0065f088(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065f088 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0065f08b MOV EAX,dword ptr [ECX] */
    {   /* 0065f08d CALL dword ptr [EAX + 0x244] */
        uint32_t t_ = rd32((c->r[0] + 0x244u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f093u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f08du; recomp_jump(c, 0x65f093u); return;
}
__attribute__((noinline)) void fn_0065f093(X86 *RECOMP_CTX c) {
    {   /* 0065f093 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f095u; recomp_jump(c, 0x65f0b1u); return; }  /* 0065f095 JNE 0x65f0b1 */
    c->eip = 0x65f095u; recomp_jump(c, 0x65f097u); return;
}
__attribute__((noinline)) void fn_0065f097(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0065f097 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[1] = shr32_f(c, c->r[1], 0x5u);  /* 0065f09a SHR ECX,0x5 */
    {   /* 0065f09d TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f0a0u; recomp_jump(c, 0x65f0b1u); return; }  /* 0065f0a0 JNE 0x65f0b1 */
    c->eip = 0x65f0a0u; recomp_jump(c, 0x65f0a2u); return;
}
__attribute__((noinline)) void fn_0065f0a2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0065f0a2 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0065f0a8 CALL 0x649540 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f0adu);
        recomp_call(c, 0x649540u);
    }
    c->eip = 0x65f0a8u; recomp_jump(c, 0x65f0adu); return;
}
__attribute__((noinline)) void fn_0065f0ad(X86 *RECOMP_CTX c) {
    {   /* 0065f0ad TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f0afu; recomp_jump(c, 0x65f0c5u); return; }  /* 0065f0af JE 0x65f0c5 */
    c->eip = 0x65f0afu; recomp_jump(c, 0x65f0b1u); return;
}
__attribute__((noinline)) void fn_0065f0b1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0065f0b1 MOV EDX,dword ptr [ESI] */
    {   /* 0065f0b3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065f0b5 MOV ECX,ESI */
    {   /* 0065f0b7 CALL dword ptr [EDX + 0xa0] */
        uint32_t t_ = rd32((c->r[2] + 0xa0u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f0bdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f0b7u; recomp_jump(c, 0x65f0bdu); return;
}
__attribute__((noinline)) void fn_0065f0bd(X86 *RECOMP_CTX c) {
    {   /* 0065f0bd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065f0be MOV ECX,EBP */
    {   /* 0065f0c0 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f0c5u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x65f0c0u; recomp_jump(c, 0x65f0c5u); return;
}
__attribute__((noinline)) void fn_0065f0c5(X86 *RECOMP_CTX c) {
    {   /* 0065f0c5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065f0c6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x65f0c6u; recomp_jump(c, 0x65f0c7u); return;
}
__attribute__((noinline)) void fn_0065f0c7(X86 *RECOMP_CTX c) {
    {   /* 0065f0c7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065f0c8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065f0c9 RET 0x4 */
}
__attribute__((noinline)) void fn_0065f0d0(X86 *RECOMP_CTX c) {
    {   /* 0065f0d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[1] + 0x58u);  /* 0065f0d1 LEA EBX,dword ptr [ECX + 0x58] */
    {   /* 0065f0d4 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f0d6u; recomp_jump(c, 0x65f187u); return; }  /* 0065f0d6 JE 0x65f187 */
    c->eip = 0x65f0d6u; recomp_jump(c, 0x65f0dcu); return;
}
__attribute__((noinline)) void fn_0065f0dc(X86 *RECOMP_CTX c) {
    {   /* 0065f0dc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f0dd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f0de PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    ;  /* 0065f0df NOP */
    c->eip = 0x65f0dfu; recomp_jump(c, 0x65f0e0u); return;
}
__attribute__((noinline)) void fn_0065f0e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0065f0e0 MOV ECX,dword ptr [EBX] */
    {   /* 0065f0e2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f0e4u; recomp_jump(c, 0x65f184u); return; }  /* 0065f0e4 JE 0x65f184 */
    c->eip = 0x65f0e4u; recomp_jump(c, 0x65f0eau); return;
}
__attribute__((noinline)) void fn_0065f0ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0065f0ea MOV EAX,dword ptr [ECX] */
    {   /* 0065f0ec CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f0f2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f0ecu; recomp_jump(c, 0x65f0f2u); return;
}
__attribute__((noinline)) void fn_0065f0f2(X86 *RECOMP_CTX c) {
    {   /* 0065f0f2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f0f4u; recomp_jump(c, 0x65f179u); return; }  /* 0065f0f4 JE 0x65f179 */
    c->eip = 0x65f0f4u; recomp_jump(c, 0x65f0fau); return;
}
__attribute__((noinline)) void fn_0065f0fa(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[3]);  /* 0065f0fa MOV ESI,dword ptr [EBX] */
    {   /* 0065f0fc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f0feu; recomp_jump(c, 0x65f179u); return; }  /* 0065f0fe JE 0x65f179 */
    c->eip = 0x65f0feu; recomp_jump(c, 0x65f100u); return;
}
__attribute__((noinline)) void fn_0065f100(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065f100 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 0065f103 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f105u; recomp_jump(c, 0x65f179u); return; }  /* 0065f105 JE 0x65f179 */
    c->eip = 0x65f105u; recomp_jump(c, 0x65f107u); return;
}
__attribute__((noinline)) void fn_0065f107(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0065f107 MOV EDX,dword ptr [ECX] */
    {   /* 0065f109 CALL dword ptr [EDX + 0x180] */
        uint32_t t_ = rd32((c->r[2] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f10fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f109u; recomp_jump(c, 0x65f10fu); return;
}
__attribute__((noinline)) void fn_0065f10f(X86 *RECOMP_CTX c) {
    {   /* 0065f10f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f111u; recomp_jump(c, 0x65f179u); return; }  /* 0065f111 JE 0x65f179 */
    c->eip = 0x65f111u; recomp_jump(c, 0x65f113u); return;
}
__attribute__((noinline)) void fn_0065f113(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065f113 MOV ECX,ESI */
    {   /* 0065f115 CALL 0x5d2090 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f11au);
        recomp_call(c, 0x5d2090u);
    }
    c->eip = 0x65f115u; recomp_jump(c, 0x65f11au); return;
}
__attribute__((noinline)) void fn_0065f11a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065f11a MOV ECX,dword ptr [ESI + 0x58] */
    c->r[5] = c->r[0];  /* 0065f11d MOV EBP,EAX */
    c->r[0] = rd32(c->r[1]);  /* 0065f11f MOV EAX,dword ptr [ECX] */
    {   /* 0065f121 CALL dword ptr [EAX + 0x180] */
        uint32_t t_ = rd32((c->r[0] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f127u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f121u; recomp_jump(c, 0x65f127u); return;
}
__attribute__((noinline)) void fn_0065f127(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0065f127 MOV EDI,EAX */
    {   /* 0065f129 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f12bu; recomp_jump(c, 0x65f15du); return; }  /* 0065f12b JE 0x65f15d */
    c->eip = 0x65f12bu; recomp_jump(c, 0x65f12du); return;
}
__attribute__((noinline)) void fn_0065f12d(X86 *RECOMP_CTX c) {
    {   /* 0065f12d CMP byte ptr [EDI + 0x20],0x2 */
        uint32_t ad_ = (c->r[7] + 0x20u);
        uint32_t a_ = rd8(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f131u; recomp_jump(c, 0x65f15du); return; }  /* 0065f131 JNE 0x65f15d */
    c->eip = 0x65f131u; recomp_jump(c, 0x65f133u); return;
}
__attribute__((noinline)) void fn_0065f133(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065f133 MOV ECX,ESI */
    {   /* 0065f135 CALL 0x5d2090 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f13au);
        recomp_call(c, 0x5d2090u);
    }
    c->eip = 0x65f135u; recomp_jump(c, 0x65f13au); return;
}
__attribute__((noinline)) void fn_0065f13a(X86 *RECOMP_CTX c) {
    {   /* 0065f13a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f13cu; recomp_jump(c, 0x65f179u); return; }  /* 0065f13c JE 0x65f179 */
    c->eip = 0x65f13cu; recomp_jump(c, 0x65f13eu); return;
}
__attribute__((noinline)) void fn_0065f13e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0065f13e MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0065f140 MOV ECX,EAX */
    {   /* 0065f142 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f148u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f142u; recomp_jump(c, 0x65f148u); return;
}
__attribute__((noinline)) void fn_0065f148(X86 *RECOMP_CTX c) {
    {   /* 0065f148 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f14au; recomp_jump(c, 0x65f179u); return; }  /* 0065f14a JE 0x65f179 */
    c->eip = 0x65f14au; recomp_jump(c, 0x65f14cu); return;
}
__attribute__((noinline)) void fn_0065f14c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065f14c MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0065f14f MOV EAX,dword ptr [ECX] */
    {   /* 0065f151 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f153 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f154 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f155 CALL dword ptr [EAX + 0x84] */
        uint32_t t_ = rd32((c->r[0] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f15bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f155u; recomp_jump(c, 0x65f15bu); return;
}
__attribute__((noinline)) void fn_0065f15b(X86 *RECOMP_CTX c) {
    c->eip = 0x65f15bu; recomp_jump(c, 0x65f179u); return;  /* 0065f15b JMP 0x65f179 */
}
__attribute__((noinline)) void fn_0065f15d(X86 *RECOMP_CTX c) {
    {   /* 0065f15d TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f15fu; recomp_jump(c, 0x65f179u); return; }  /* 0065f15f JE 0x65f179 */
    c->eip = 0x65f15fu; recomp_jump(c, 0x65f161u); return;
}
__attribute__((noinline)) void fn_0065f161(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0065f161 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0065f164 MOV ECX,EBP */
    {   /* 0065f166 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f16cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f166u; recomp_jump(c, 0x65f16cu); return;
}
__attribute__((noinline)) void fn_0065f16c(X86 *RECOMP_CTX c) {
    {   /* 0065f16c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f16eu; recomp_jump(c, 0x65f179u); return; }  /* 0065f16e JE 0x65f179 */
    c->eip = 0x65f16eu; recomp_jump(c, 0x65f170u); return;
}
__attribute__((noinline)) void fn_0065f170(X86 *RECOMP_CTX c) {
    {   /* 0065f170 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 0065f171 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 0065f174 CALL 0x424520 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f179u);
        recomp_call(c, 0x424520u);
    }
    c->eip = 0x65f174u; recomp_jump(c, 0x65f179u); return;
}
__attribute__((noinline)) void fn_0065f179(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0065f179 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0065f17c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f17eu; recomp_jump(c, 0x65f0e0u); return; }  /* 0065f17e JNE 0x65f0e0 */
    c->eip = 0x65f17eu; recomp_jump(c, 0x65f184u); return;
}
__attribute__((noinline)) void fn_0065f184(X86 *RECOMP_CTX c) {
    {   /* 0065f184 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065f185 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065f186 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x65f186u; recomp_jump(c, 0x65f187u); return;
}
__attribute__((noinline)) void fn_0065f187(X86 *RECOMP_CTX c) {
    {   /* 0065f187 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0065f188 RET */
}
__attribute__((noinline)) void fn_0065f190(X86 *RECOMP_CTX c) {
    {   /* 0065f190 SUB ESP,0x8 */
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
    {   /* 0065f193 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0065f194 MOV ESI,ECX */
    c->r[1] = rd32(0xad51d4u);  /* 0065f196 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0065f19c CALL 0x649540 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f1a1u);
        recomp_call(c, 0x649540u);
    }
    c->eip = 0x65f19cu; recomp_jump(c, 0x65f1a1u); return;
}
__attribute__((noinline)) void fn_0065f1a1(X86 *RECOMP_CTX c) {
    {   /* 0065f1a1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f1a3u; recomp_jump(c, 0x65f54eu); return; }  /* 0065f1a3 JNE 0x65f54e */
    c->eip = 0x65f1a3u; recomp_jump(c, 0x65f1a9u); return;
}
__attribute__((noinline)) void fn_0065f1a9(X86 *RECOMP_CTX c) {
    {   /* 0065f1a9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f1aa PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[6] + 0x58u);  /* 0065f1ab LEA EBP,dword ptr [ESI + 0x58] */
    {   /* 0065f1ae TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[5];  /* 0065f1b0 MOV EBX,EBP */
    if (c->eflags_zf) { c->eip = 0x65f1b2u; recomp_jump(c, 0x65f52fu); return; }  /* 0065f1b2 JE 0x65f52f */
    c->eip = 0x65f1b2u; recomp_jump(c, 0x65f1b8u); return;
}
__attribute__((noinline)) void fn_0065f1b8(X86 *RECOMP_CTX c) {
    {   /* 0065f1b8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[4] = c->r[4];  /* 0065f1b9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x65f1b9u; recomp_jump(c, 0x65f1c0u); return;
}
__attribute__((noinline)) void fn_0065f1c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0065f1c0 MOV ECX,dword ptr [EBX] */
    {   /* 0065f1c2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f1c4u; recomp_jump(c, 0x65f52eu); return; }  /* 0065f1c4 JE 0x65f52e */
    c->eip = 0x65f1c4u; recomp_jump(c, 0x65f1cau); return;
}
__attribute__((noinline)) void fn_0065f1ca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0065f1ca MOV EAX,dword ptr [ECX] */
    wr32(0xae4c30u, (uint32_t)(0x0u));  /* 0065f1cc MOV dword ptr [0xae4c30],0x0 */
    {   /* 0065f1d6 CALL dword ptr [EAX + 0x188] */
        uint32_t t_ = rd32((c->r[0] + 0x188u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f1dcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f1d6u; recomp_jump(c, 0x65f1dcu); return;
}
__attribute__((noinline)) void fn_0065f1dc(X86 *RECOMP_CTX c) {
    {   /* 0065f1dc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f1deu; recomp_jump(c, 0x65f1eau); return; }  /* 0065f1de JE 0x65f1ea */
    c->eip = 0x65f1deu; recomp_jump(c, 0x65f1e0u); return;
}
__attribute__((noinline)) void fn_0065f1e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0065f1e0 MOV ECX,dword ptr [EBX] */
    wr32(0xae4c30u, (uint32_t)(c->r[1]));  /* 0065f1e2 MOV dword ptr [0xae4c30],ECX */
    c->eip = 0x65f1e8u; recomp_jump(c, 0x65f1f0u); return;  /* 0065f1e8 JMP 0x65f1f0 */
}
__attribute__((noinline)) void fn_0065f1ea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae4c30u);  /* 0065f1ea MOV ECX,dword ptr [0xae4c30] */
    c->eip = 0x65f1eau; recomp_jump(c, 0x65f1f0u); return;
}
__attribute__((noinline)) void fn_0065f1f0(X86 *RECOMP_CTX c) {
    {   /* 0065f1f0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f1f2u; recomp_jump(c, 0x65f526u); return; }  /* 0065f1f2 JE 0x65f526 */
    c->eip = 0x65f1f2u; recomp_jump(c, 0x65f1f8u); return;
}
__attribute__((noinline)) void fn_0065f1f8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0065f1f8 MOV EDX,dword ptr [ECX] */
    {   /* 0065f1fa XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f1fc CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f202u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f1fcu; recomp_jump(c, 0x65f202u); return;
}
__attribute__((noinline)) void fn_0065f202(X86 *RECOMP_CTX c) {
    {   /* 0065f202 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(0xae4c30u);  /* 0065f204 MOV ECX,dword ptr [0xae4c30] */
    if (c->eflags_zf) { c->eip = 0x65f20au; recomp_jump(c, 0x65f20eu); return; }  /* 0065f20a JE 0x65f20e */
    c->eip = 0x65f20au; recomp_jump(c, 0x65f20cu); return;
}
__attribute__((noinline)) void fn_0065f20c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[1];  /* 0065f20c MOV ESI,ECX */
    c->eip = 0x65f20cu; recomp_jump(c, 0x65f20eu); return;
}
__attribute__((noinline)) void fn_0065f20e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x58u));  /* 0065f20e MOV EAX,dword ptr [ECX + 0x58] */
    {   /* 0065f211 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0065f213 MOV EBX,dword ptr [EBX + 0x4] */
    if (!c->eflags_zf) { c->eip = 0x65f216u; recomp_jump(c, 0x65f2a4u); return; }  /* 0065f216 JNE 0x65f2a4 */
    c->eip = 0x65f216u; recomp_jump(c, 0x65f21cu); return;
}
__attribute__((noinline)) void fn_0065f21c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0065f21c MOV EAX,dword ptr [ECX + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 0065f21f SHR EAX,0x5 */
    {   /* 0065f222 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f224u; recomp_jump(c, 0x65f255u); return; }  /* 0065f224 JE 0x65f255 */
    c->eip = 0x65f224u; recomp_jump(c, 0x65f226u); return;
}
__attribute__((noinline)) void fn_0065f226(X86 *RECOMP_CTX c) {
    {   /* 0065f226 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f228 CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f22du);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x65f228u; recomp_jump(c, 0x65f22du); return;
}
__attribute__((noinline)) void fn_0065f22d(X86 *RECOMP_CTX c) {
    {   /* 0065f22d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(0xae4c30u);  /* 0065f22f MOV ECX,dword ptr [0xae4c30] */
    if (!c->eflags_zf) { c->eip = 0x65f235u; recomp_jump(c, 0x65f255u); return; }  /* 0065f235 JNE 0x65f255 */
    c->eip = 0x65f235u; recomp_jump(c, 0x65f237u); return;
}
__attribute__((noinline)) void fn_0065f237(X86 *RECOMP_CTX c) {
    {   /* 0065f237 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f239u; recomp_jump(c, 0x65f297u); return; }  /* 0065f239 JE 0x65f297 */
    c->eip = 0x65f239u; recomp_jump(c, 0x65f23bu); return;
}
__attribute__((noinline)) void fn_0065f23b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0065f23b MOV EDX,dword ptr [ECX] */
    {   /* 0065f23d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f23f CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f242u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f23fu; recomp_jump(c, 0x65f242u); return;
}
__attribute__((noinline)) void fn_0065f242(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae4c30u);  /* 0065f242 MOV ECX,dword ptr [0xae4c30] */
    {   /* 0065f248 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065f249 MOV ECX,EBP */
    {   /* 0065f24b CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f250u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x65f24bu; recomp_jump(c, 0x65f250u); return;
}
__attribute__((noinline)) void fn_0065f250(X86 *RECOMP_CTX c) {
    c->eip = 0x65f250u; recomp_jump(c, 0x65f524u); return;  /* 0065f250 JMP 0x65f524 */
}
__attribute__((noinline)) void fn_0065f255(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0065f255 MOV EAX,dword ptr [ECX + 0x8] */
    c->r[2] = c->r[0];  /* 0065f258 MOV EDX,EAX */
    c->r[2] = shr32_f(c, c->r[2], 0x5u);  /* 0065f25a SHR EDX,0x5 */
    {   /* 0065f25d TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f260u; recomp_jump(c, 0x65f269u); return; }  /* 0065f260 JNE 0x65f269 */
    c->eip = 0x65f260u; recomp_jump(c, 0x65f262u); return;
}
__attribute__((noinline)) void fn_0065f262(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0xbu);  /* 0065f262 SHR EAX,0xb */
    {   /* 0065f265 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f267u; recomp_jump(c, 0x65f297u); return; }  /* 0065f267 JE 0x65f297 */
    c->eip = 0x65f267u; recomp_jump(c, 0x65f269u); return;
}
__attribute__((noinline)) void fn_0065f269(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x58u));  /* 0065f269 MOV EAX,dword ptr [ECX + 0x58] */
    {   /* 0065f26c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f26eu; recomp_jump(c, 0x65f297u); return; }  /* 0065f26e JE 0x65f297 */
    c->eip = 0x65f26eu; recomp_jump(c, 0x65f270u); return;
}
__attribute__((noinline)) void fn_0065f270(X86 *RECOMP_CTX c) {
    {   /* 0065f270 CALL 0x6454b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f275u);
        recomp_call(c, 0x6454b0u);
    }
    c->eip = 0x65f270u; recomp_jump(c, 0x65f275u); return;
}
__attribute__((noinline)) void fn_0065f275(X86 *RECOMP_CTX c) {
    {   /* 0065f275 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xae4c30u);  /* 0065f276 MOV EAX,dword ptr [0xae4c30] */
    {   /* 0065f27b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 0065f27c MOV ECX,0xae4c60 */
    {   /* 0065f281 CALL 0x65ed20 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f286u);
        recomp_call(c, 0x65ed20u);
    }
    c->eip = 0x65f281u; recomp_jump(c, 0x65f286u); return;
}
__attribute__((noinline)) void fn_0065f286(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae4c30u);  /* 0065f286 MOV ECX,dword ptr [0xae4c30] */
    {   /* 0065f28c CALL 0x645900 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f291u);
        recomp_call(c, 0x645900u);
    }
    c->eip = 0x65f28cu; recomp_jump(c, 0x65f291u); return;
}
__attribute__((noinline)) void fn_0065f291(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae4c30u);  /* 0065f291 MOV ECX,dword ptr [0xae4c30] */
    c->eip = 0x65f291u; recomp_jump(c, 0x65f297u); return;
}
__attribute__((noinline)) void fn_0065f297(X86 *RECOMP_CTX c) {
    {   /* 0065f297 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065f298 MOV ECX,EBP */
    {   /* 0065f29a CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f29fu);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x65f29au; recomp_jump(c, 0x65f29fu); return;
}
__attribute__((noinline)) void fn_0065f29f(X86 *RECOMP_CTX c) {
    c->eip = 0x65f29fu; recomp_jump(c, 0x65f524u); return;  /* 0065f29f JMP 0x65f524 */
}
__attribute__((noinline)) void fn_0065f2a4(X86 *RECOMP_CTX c) {
    {   /* 0065f2a4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f2a6u; recomp_jump(c, 0x65f3f2u); return; }  /* 0065f2a6 JE 0x65f3f2 */
    c->eip = 0x65f2a6u; recomp_jump(c, 0x65f2acu); return;
}
__attribute__((noinline)) void fn_0065f2ac(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0065f2ac MOV EDX,dword ptr [ESI] */
    {   /* 0065f2ae PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065f2b0 MOV ECX,ESI */
    {   /* 0065f2b2 CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f2b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f2b2u; recomp_jump(c, 0x65f2b8u); return;
}
__attribute__((noinline)) void fn_0065f2b8(X86 *RECOMP_CTX c) {
    {   /* 0065f2b8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f2bau; recomp_jump(c, 0x65f3ecu); return; }  /* 0065f2ba JE 0x65f3ec */
    c->eip = 0x65f2bau; recomp_jump(c, 0x65f2c0u); return;
}
__attribute__((noinline)) void fn_0065f2c0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065f2c0 MOV ECX,ESI */
    {   /* 0065f2c2 CALL 0x5d67e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f2c7u);
        recomp_call(c, 0x5d67e0u);
    }
    c->eip = 0x65f2c2u; recomp_jump(c, 0x65f2c7u); return;
}
__attribute__((noinline)) void fn_0065f2c7(X86 *RECOMP_CTX c) {
    {   /* 0065f2c7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f2c9u; recomp_jump(c, 0x65f3ecu); return; }  /* 0065f2c9 JNE 0x65f3ec */
    c->eip = 0x65f2c9u; recomp_jump(c, 0x65f2cfu); return;
}
__attribute__((noinline)) void fn_0065f2cf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065f2cf MOV ECX,ESI */
    {   /* 0065f2d1 CALL 0x5d6810 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f2d6u);
        recomp_call(c, 0x5d6810u);
    }
    c->eip = 0x65f2d1u; recomp_jump(c, 0x65f2d6u); return;
}
__attribute__((noinline)) void fn_0065f2d6(X86 *RECOMP_CTX c) {
    {   /* 0065f2d6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f2d8u; recomp_jump(c, 0x65f3ecu); return; }  /* 0065f2d8 JE 0x65f3ec */
    c->eip = 0x65f2d8u; recomp_jump(c, 0x65f2deu); return;
}
__attribute__((noinline)) void fn_0065f2de(X86 *RECOMP_CTX c) {
    {   /* 0065f2de PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065f2e0 MOV ECX,ESI */
    {   /* 0065f2e2 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f2e7u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x65f2e2u; recomp_jump(c, 0x65f2e7u); return;
}
__attribute__((noinline)) void fn_0065f2e7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51b0u);  /* 0065f2e7 MOV ECX,dword ptr [0xad51b0] */
    {   /* 0065f2ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f2ee CALL 0x43a7e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f2f3u);
        recomp_call(c, 0x43a7e0u);
    }
    c->eip = 0x65f2eeu; recomp_jump(c, 0x65f2f3u); return;
}
__attribute__((noinline)) void fn_0065f2f3(X86 *RECOMP_CTX c) {
    {   /* 0065f2f3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f2f5u; recomp_jump(c, 0x65f3ecu); return; }  /* 0065f2f5 JNE 0x65f3ec */
    c->eip = 0x65f2f5u; recomp_jump(c, 0x65f2fbu); return;
}
__attribute__((noinline)) void fn_0065f2fb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065f2fb MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0065f2fe MOV EAX,dword ptr [ECX] */
    {   /* 0065f300 CALL dword ptr [EAX + 0x4ec] */
        uint32_t t_ = rd32((c->r[0] + 0x4ecu));
        c->r[4] -= 4; wr32(c->r[4], 0x65f306u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f300u; recomp_jump(c, 0x65f306u); return;
}
__attribute__((noinline)) void fn_0065f306(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0065f306 FLD float ptr [0xa60f94] */
    {   /* 0065f30c FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065f30e FNSTSW AX */
    {   /* 0065f310 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x65f313u; recomp_jump(c, 0x65f3ecu); return; }  /* 0065f313 JNP 0x65f3ec */
    c->eip = 0x65f313u; recomp_jump(c, 0x65f319u); return;
}
__attribute__((noinline)) void fn_0065f319(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065f319 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0065f31c MOV EDX,dword ptr [ECX] */
    c->r[7] = rd32(0xadb3b0u);  /* 0065f31e MOV EDI,dword ptr [0xadb3b0] */
    {   /* 0065f324 CALL dword ptr [EDX + 0x4ec] */
        uint32_t t_ = rd32((c->r[2] + 0x4ecu));
        c->r[4] -= 4; wr32(c->r[4], 0x65f32au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f324u; recomp_jump(c, 0x65f32au); return;
}
__attribute__((noinline)) void fn_0065f32a(X86 *RECOMP_CTX c) {
    {   /* 0065f32a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0065f32c MOV dword ptr [ESP + 0x14],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0065f330 FILD dword ptr [ESP + 0x14] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x65f334u; recomp_jump(c, 0x65f33cu); return; }  /* 0065f334 JGE 0x65f33c */
    c->eip = 0x65f334u; recomp_jump(c, 0x65f336u); return;
}
__attribute__((noinline)) void fn_0065f336(X86 *RECOMP_CTX c) {
    {   /* 0065f336 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x65f336u; recomp_jump(c, 0x65f33cu); return;
}
__attribute__((noinline)) void fn_0065f33c(X86 *RECOMP_CTX c) {
    {   /* 0065f33c FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = 0xad5064u;  /* 0065f33e MOV ECX,0xad5064 */
    {   /* 0065f343 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0065f347 CALL 0x402a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f34cu);
        recomp_call(c, 0x402a00u);
    }
    c->eip = 0x65f347u; recomp_jump(c, 0x65f34cu); return;
}
__attribute__((noinline)) void fn_0065f34c(X86 *RECOMP_CTX c) {
    {   /* 0065f34c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0065f34e MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0065f352 FILD dword ptr [ESP + 0x10] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x65f356u; recomp_jump(c, 0x65f35eu); return; }  /* 0065f356 JGE 0x65f35e */
    c->eip = 0x65f356u; recomp_jump(c, 0x65f358u); return;
}
__attribute__((noinline)) void fn_0065f358(X86 *RECOMP_CTX c) {
    {   /* 0065f358 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x65f358u; recomp_jump(c, 0x65f35eu); return;
}
__attribute__((noinline)) void fn_0065f35e(X86 *RECOMP_CTX c) {
    {   /* 0065f35e FMUL float ptr [0x9eb4e4] */
        double v_ = (double)rdf32(0x9eb4e4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = 0xad5064u;  /* 0065f364 MOV ECX,0xad5064 */
    {   /* 0065f369 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0065f36d CALL 0x4029e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f372u);
        recomp_call(c, 0x4029e0u);
    }
    c->eip = 0x65f36du; recomp_jump(c, 0x65f372u); return;
}
__attribute__((noinline)) void fn_0065f372(X86 *RECOMP_CTX c) {
    {   /* 0065f372 FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0065f376 FCOMP float ptr [ESP + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065f37a FNSTSW AX */
    {   /* 0065f37c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f37fu; recomp_jump(c, 0x65f3ecu); return; }  /* 0065f37f JNE 0x65f3ec */
    c->eip = 0x65f37fu; recomp_jump(c, 0x65f381u); return;
}
__attribute__((noinline)) void fn_0065f381(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0065f381 MOV EAX,dword ptr [ESI] */
    {   /* 0065f383 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f385 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f387 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065f389 MOV ECX,ESI */
    {   /* 0065f38b CALL dword ptr [EAX + 0x20c] */
        uint32_t t_ = rd32((c->r[0] + 0x20cu));
        c->r[4] -= 4; wr32(c->r[4], 0x65f391u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f38bu; recomp_jump(c, 0x65f391u); return;
}
__attribute__((noinline)) void fn_0065f391(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[6] + 0x44u);  /* 0065f391 LEA EBX,dword ptr [ESI + 0x44] */
    c->r[1] = c->r[3];  /* 0065f394 MOV ECX,EBX */
    {   /* 0065f396 CALL 0x41ec20 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f39bu);
        recomp_call(c, 0x41ec20u);
    }
    c->eip = 0x65f396u; recomp_jump(c, 0x65f39bu); return;
}
__attribute__((noinline)) void fn_0065f39b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0065f39b MOV EDI,EAX */
    {   /* 0065f39d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f39fu; recomp_jump(c, 0x65f3dau); return; }  /* 0065f39f JE 0x65f3da */
    c->eip = 0x65f39fu; recomp_jump(c, 0x65f3a1u); return;
}
__attribute__((noinline)) void fn_0065f3a1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0065f3a1 MOV ECX,EDI */
    {   /* 0065f3a3 CALL 0x668f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f3a8u);
        recomp_call(c, 0x668f40u);
    }
    c->eip = 0x65f3a3u; recomp_jump(c, 0x65f3a8u); return;
}
__attribute__((noinline)) void fn_0065f3a8(X86 *RECOMP_CTX c) {
    {   /* 0065f3a8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f3aau; recomp_jump(c, 0x65f3d3u); return; }  /* 0065f3aa JNE 0x65f3d3 */
    c->eip = 0x65f3aau; recomp_jump(c, 0x65f3acu); return;
}
__attribute__((noinline)) void fn_0065f3ac(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0065f3ac MOV ESI,dword ptr [EDI] */
    {   /* 0065f3ae PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 0065f3b0 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 0065f3b3 CALL 0x41eb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f3b8u);
        recomp_call(c, 0x41eb80u);
    }
    c->eip = 0x65f3b3u; recomp_jump(c, 0x65f3b8u); return;
}
__attribute__((noinline)) void fn_0065f3b8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0065f3b8 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0065f3ba MOV ECX,ESI */
    {   /* 0065f3bc CALL dword ptr [EDX + 0x78] */
        uint32_t t_ = rd32((c->r[2] + 0x78u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f3bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f3bcu; recomp_jump(c, 0x65f3bfu); return;
}
__attribute__((noinline)) void fn_0065f3bf(X86 *RECOMP_CTX c) {
    {   /* 0065f3bf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f3c1u; recomp_jump(c, 0x65f3cau); return; }  /* 0065f3c1 JNE 0x65f3ca */
    c->eip = 0x65f3c1u; recomp_jump(c, 0x65f3c3u); return;
}
__attribute__((noinline)) void fn_0065f3c3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065f3c3 MOV ECX,ESI */
    {   /* 0065f3c5 CALL 0x4ce480 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f3cau);
        recomp_call(c, 0x4ce480u);
    }
    c->eip = 0x65f3c5u; recomp_jump(c, 0x65f3cau); return;
}
__attribute__((noinline)) void fn_0065f3ca(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0065f3ca MOV ECX,EDI */
    {   /* 0065f3cc CALL 0x603490 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f3d1u);
        recomp_call(c, 0x603490u);
    }
    c->eip = 0x65f3ccu; recomp_jump(c, 0x65f3d1u); return;
}
__attribute__((noinline)) void fn_0065f3d1(X86 *RECOMP_CTX c) {
    c->eip = 0x65f3d1u; recomp_jump(c, 0x65f3a1u); return;  /* 0065f3d1 JMP 0x65f3a1 */
}
__attribute__((noinline)) void fn_0065f3d3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0065f3d3 MOV ECX,EBX */
    {   /* 0065f3d5 CALL 0x41ec40 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f3dau);
        recomp_call(c, 0x41ec40u);
    }
    c->eip = 0x65f3d5u; recomp_jump(c, 0x65f3dau); return;
}
__attribute__((noinline)) void fn_0065f3da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae4c30u);  /* 0065f3da MOV EAX,dword ptr [0xae4c30] */
    {   /* 0065f3df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065f3e0 MOV ECX,EBP */
    {   /* 0065f3e2 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f3e7u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x65f3e2u; recomp_jump(c, 0x65f3e7u); return;
}
__attribute__((noinline)) void fn_0065f3e7(X86 *RECOMP_CTX c) {
    c->eip = 0x65f3e7u; recomp_jump(c, 0x65f524u); return;  /* 0065f3e7 JMP 0x65f524 */
}
__attribute__((noinline)) void fn_0065f3ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae4c30u);  /* 0065f3ec MOV ECX,dword ptr [0xae4c30] */
    c->eip = 0x65f3ecu; recomp_jump(c, 0x65f3f2u); return;
}
__attribute__((noinline)) void fn_0065f3f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0065f3f2 MOV EAX,dword ptr [ECX + 0x8] */
    c->r[6] = 0x20000u;  /* 0065f3f5 MOV ESI,0x20000 */
    {   /* 0065f3fa TEST ESI,EAX */
        uint32_t r_ = (c->r[6] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f3fcu; recomp_jump(c, 0x65f526u); return; }  /* 0065f3fc JE 0x65f526 */
    c->eip = 0x65f3fcu; recomp_jump(c, 0x65f402u); return;
}
__attribute__((noinline)) void fn_0065f402(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0065f402 MOV EDX,dword ptr [ECX] */
    {   /* 0065f404 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f406 CALL dword ptr [EDX + 0xa0] */
        uint32_t t_ = rd32((c->r[2] + 0xa0u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f40cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f406u; recomp_jump(c, 0x65f40cu); return;
}
__attribute__((noinline)) void fn_0065f40c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae4c30u);  /* 0065f40c MOV EAX,dword ptr [0xae4c30] */
    {   /* 0065f411 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065f412 MOV ECX,EBP */
    {   /* 0065f414 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f419u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x65f414u; recomp_jump(c, 0x65f419u); return;
}
__attribute__((noinline)) void fn_0065f419(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae4c30u);  /* 0065f419 MOV ECX,dword ptr [0xae4c30] */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0065f41f MOV EDX,dword ptr [ECX + 0x8] */
    c->r[2] = shr32_f(c, c->r[2], 0x5u);  /* 0065f422 SHR EDX,0x5 */
    {   /* 0065f425 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f428u; recomp_jump(c, 0x65f44fu); return; }  /* 0065f428 JE 0x65f44f */
    c->eip = 0x65f428u; recomp_jump(c, 0x65f42au); return;
}
__attribute__((noinline)) void fn_0065f42a(X86 *RECOMP_CTX c) {
    {   /* 0065f42a PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f42c CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f431u);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x65f42cu; recomp_jump(c, 0x65f431u); return;
}
__attribute__((noinline)) void fn_0065f431(X86 *RECOMP_CTX c) {
    {   /* 0065f431 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(0xae4c30u);  /* 0065f433 MOV ECX,dword ptr [0xae4c30] */
    if (!c->eflags_zf) { c->eip = 0x65f439u; recomp_jump(c, 0x65f44fu); return; }  /* 0065f439 JNE 0x65f44f */
    c->eip = 0x65f439u; recomp_jump(c, 0x65f43bu); return;
}
__attribute__((noinline)) void fn_0065f43b(X86 *RECOMP_CTX c) {
    {   /* 0065f43b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f43du; recomp_jump(c, 0x65f524u); return; }  /* 0065f43d JE 0x65f524 */
    c->eip = 0x65f43du; recomp_jump(c, 0x65f443u); return;
}
__attribute__((noinline)) void fn_0065f443(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0065f443 MOV EAX,dword ptr [ECX] */
    {   /* 0065f445 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f447 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f44au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f447u; recomp_jump(c, 0x65f44au); return;
}
__attribute__((noinline)) void fn_0065f44a(X86 *RECOMP_CTX c) {
    c->eip = 0x65f44au; recomp_jump(c, 0x65f524u); return;  /* 0065f44a JMP 0x65f524 */
}
__attribute__((noinline)) void fn_0065f44f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0065f44f MOV EAX,dword ptr [ECX + 0x8] */
    c->r[2] = c->r[0];  /* 0065f452 MOV EDX,EAX */
    c->r[2] = shr32_f(c, c->r[2], 0x5u);  /* 0065f454 SHR EDX,0x5 */
    {   /* 0065f457 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f45au; recomp_jump(c, 0x65f4fbu); return; }  /* 0065f45a JNE 0x65f4fb */
    c->eip = 0x65f45au; recomp_jump(c, 0x65f460u); return;
}
__attribute__((noinline)) void fn_0065f460(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0xbu);  /* 0065f460 SHR EAX,0xb */
    {   /* 0065f463 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f465u; recomp_jump(c, 0x65f4fbu); return; }  /* 0065f465 JNE 0x65f4fb */
    c->eip = 0x65f465u; recomp_jump(c, 0x65f46bu); return;
}
__attribute__((noinline)) void fn_0065f46b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x58u));  /* 0065f46b MOV EAX,dword ptr [ECX + 0x58] */
    {   /* 0065f46e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f470u; recomp_jump(c, 0x65f4d8u); return; }  /* 0065f470 JE 0x65f4d8 */
    c->eip = 0x65f470u; recomp_jump(c, 0x65f472u); return;
}
__attribute__((noinline)) void fn_0065f472(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0065f472 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0065f474 MOV ECX,EAX */
    {   /* 0065f476 CALL dword ptr [EDX + 0x244] */
        uint32_t t_ = rd32((c->r[2] + 0x244u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f47cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f476u; recomp_jump(c, 0x65f47cu); return;
}
__attribute__((noinline)) void fn_0065f47c(X86 *RECOMP_CTX c) {
    {   /* 0065f47c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f47eu; recomp_jump(c, 0x65f4d2u); return; }  /* 0065f47e JE 0x65f4d2 */
    c->eip = 0x65f47eu; recomp_jump(c, 0x65f480u); return;
}
__attribute__((noinline)) void fn_0065f480(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae4c30u);  /* 0065f480 MOV EAX,dword ptr [0xae4c30] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0065f485 MOV ECX,dword ptr [EAX + 0x58] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0065f488 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0065f48b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f48du; recomp_jump(c, 0x65f4a2u); return; }  /* 0065f48d JE 0x65f4a2 */
    c->eip = 0x65f48du; recomp_jump(c, 0x65f48fu); return;
}
__attribute__((noinline)) void fn_0065f48f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0x20u))) & 0xffu);  /* 0065f48f MOV AL,byte ptr [EAX + 0x20] */
    {   /* 0065f492 CMP AL,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x65f494u; recomp_jump(c, 0x65f524u); return; }  /* 0065f494 JE 0x65f524 */
    c->eip = 0x65f494u; recomp_jump(c, 0x65f49au); return;
}
__attribute__((noinline)) void fn_0065f49a(X86 *RECOMP_CTX c) {
    {   /* 0065f49a CMP AL,0x2 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f49cu; recomp_jump(c, 0x65f524u); return; }  /* 0065f49c JE 0x65f524 */
    c->eip = 0x65f49cu; recomp_jump(c, 0x65f4a2u); return;
}
__attribute__((noinline)) void fn_0065f4a2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0065f4a2 MOV EDX,dword ptr [ECX] */
    {   /* 0065f4a4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f4a6 CALL dword ptr [EDX + 0x248] */
        uint32_t t_ = rd32((c->r[2] + 0x248u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f4acu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f4a6u; recomp_jump(c, 0x65f4acu); return;
}
__attribute__((noinline)) void fn_0065f4ac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae4c30u);  /* 0065f4ac MOV EAX,dword ptr [0xae4c30] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0065f4b1 MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0065f4b4 MOV EDX,dword ptr [ECX] */
    {   /* 0065f4b6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f4b8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f4ba PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f4bc CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f4bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f4bcu; recomp_jump(c, 0x65f4bfu); return;
}
__attribute__((noinline)) void fn_0065f4bf(X86 *RECOMP_CTX c) {
    {   /* 0065f4bf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xae4c30u);  /* 0065f4c0 MOV EAX,dword ptr [0xae4c30] */
    {   /* 0065f4c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 0065f4c6 MOV ECX,0xae4c60 */
    {   /* 0065f4cb CALL 0x65e180 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f4d0u);
        recomp_call(c, 0x65e180u);
    }
    c->eip = 0x65f4cbu; recomp_jump(c, 0x65f4d0u); return;
}
__attribute__((noinline)) void fn_0065f4d0(X86 *RECOMP_CTX c) {
    c->eip = 0x65f4d0u; recomp_jump(c, 0x65f524u); return;  /* 0065f4d0 JMP 0x65f524 */
}
__attribute__((noinline)) void fn_0065f4d2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae4c30u);  /* 0065f4d2 MOV ECX,dword ptr [0xae4c30] */
    c->eip = 0x65f4d2u; recomp_jump(c, 0x65f4d8u); return;
}
__attribute__((noinline)) void fn_0065f4d8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0065f4d8 MOV EDX,dword ptr [ECX] */
    {   /* 0065f4da CALL dword ptr [EDX + 0x1c4] */
        uint32_t t_ = rd32((c->r[2] + 0x1c4u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f4e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f4dau; recomp_jump(c, 0x65f4e0u); return;
}
__attribute__((noinline)) void fn_0065f4e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae4c30u);  /* 0065f4e0 MOV ECX,dword ptr [0xae4c30] */
    {   /* 0065f4e6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f4e8u; recomp_jump(c, 0x65f524u); return; }  /* 0065f4e8 JE 0x65f524 */
    c->eip = 0x65f4e8u; recomp_jump(c, 0x65f4eau); return;
}
__attribute__((noinline)) void fn_0065f4ea(X86 *RECOMP_CTX c) {
    {   /* 0065f4ea TEST dword ptr [ECX + 0x8],ESI */
        uint32_t r_ = (rd32((c->r[1] + 0x8u)) & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f4edu; recomp_jump(c, 0x65f524u); return; }  /* 0065f4ed JE 0x65f524 */
    c->eip = 0x65f4edu; recomp_jump(c, 0x65f4efu); return;
}
__attribute__((noinline)) void fn_0065f4ef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0065f4ef MOV EAX,dword ptr [ECX] */
    {   /* 0065f4f1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f4f3 CALL dword ptr [EAX + 0xa0] */
        uint32_t t_ = rd32((c->r[0] + 0xa0u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f4f9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f4f3u; recomp_jump(c, 0x65f4f9u); return;
}
__attribute__((noinline)) void fn_0065f4f9(X86 *RECOMP_CTX c) {
    c->eip = 0x65f4f9u; recomp_jump(c, 0x65f524u); return;  /* 0065f4f9 JMP 0x65f524 */
}
__attribute__((noinline)) void fn_0065f4fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x58u));  /* 0065f4fb MOV EAX,dword ptr [ECX + 0x58] */
    {   /* 0065f4fe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f500u; recomp_jump(c, 0x65f524u); return; }  /* 0065f500 JE 0x65f524 */
    c->eip = 0x65f500u; recomp_jump(c, 0x65f502u); return;
}
__attribute__((noinline)) void fn_0065f502(X86 *RECOMP_CTX c) {
    {   /* 0065f502 CALL 0x6454b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f507u);
        recomp_call(c, 0x6454b0u);
    }
    c->eip = 0x65f502u; recomp_jump(c, 0x65f507u); return;
}
__attribute__((noinline)) void fn_0065f507(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae4c30u);  /* 0065f507 MOV ECX,dword ptr [0xae4c30] */
    {   /* 0065f50d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f50e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 0065f50f MOV ECX,0xae4c60 */
    {   /* 0065f514 CALL 0x65ed20 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f519u);
        recomp_call(c, 0x65ed20u);
    }
    c->eip = 0x65f514u; recomp_jump(c, 0x65f519u); return;
}
__attribute__((noinline)) void fn_0065f519(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae4c30u);  /* 0065f519 MOV ECX,dword ptr [0xae4c30] */
    {   /* 0065f51f CALL 0x645900 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f524u);
        recomp_call(c, 0x645900u);
    }
    c->eip = 0x65f51fu; recomp_jump(c, 0x65f524u); return;
}
__attribute__((noinline)) void fn_0065f524(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[5];  /* 0065f524 MOV EBX,EBP */
    c->eip = 0x65f524u; recomp_jump(c, 0x65f526u); return;
}
__attribute__((noinline)) void fn_0065f526(X86 *RECOMP_CTX c) {
    {   /* 0065f526 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f528u; recomp_jump(c, 0x65f1c0u); return; }  /* 0065f528 JNE 0x65f1c0 */
    c->eip = 0x65f528u; recomp_jump(c, 0x65f52eu); return;
}
__attribute__((noinline)) void fn_0065f52e(X86 *RECOMP_CTX c) {
    {   /* 0065f52e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x65f52eu; recomp_jump(c, 0x65f52fu); return;
}
__attribute__((noinline)) void fn_0065f52f(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[5];  /* 0065f52f MOV ESI,EBP */
    {   /* 0065f531 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f533 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065f534 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x65f535u; recomp_jump(c, 0x65f54eu); return; }  /* 0065f535 JE 0x65f54e */
    c->eip = 0x65f535u; recomp_jump(c, 0x65f537u); return;
}
__attribute__((noinline)) void fn_0065f537(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0065f537 MOV ECX,dword ptr [ESI] */
    {   /* 0065f539 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f53bu; recomp_jump(c, 0x65f54eu); return; }  /* 0065f53b JE 0x65f54e */
    c->eip = 0x65f53bu; recomp_jump(c, 0x65f53du); return;
}
__attribute__((noinline)) void fn_0065f53d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0065f53d MOV EDX,dword ptr [ECX] */
    {   /* 0065f53f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f541 CALL dword ptr [EDX + 0xa0] */
        uint32_t t_ = rd32((c->r[2] + 0xa0u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f547u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f541u; recomp_jump(c, 0x65f547u); return;
}
__attribute__((noinline)) void fn_0065f547(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0065f547 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0065f54a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f54cu; recomp_jump(c, 0x65f537u); return; }  /* 0065f54c JNE 0x65f537 */
    c->eip = 0x65f54cu; recomp_jump(c, 0x65f54eu); return;
}
__attribute__((noinline)) void fn_0065f54e(X86 *RECOMP_CTX c) {
    {   /* 0065f54e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065f54f ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0065f552 RET */
}
__attribute__((noinline)) void fn_0065f560(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0065f560 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0065f564 CMP EAX,dword ptr [0xae4c30] */
        uint32_t a_ = c->r[0], b_ = rd32(0xae4c30u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f56au; recomp_jump(c, 0x65f576u); return; }  /* 0065f56a JNE 0x65f576 */
    c->eip = 0x65f56au; recomp_jump(c, 0x65f56cu); return;
}
__attribute__((noinline)) void fn_0065f56c(X86 *RECOMP_CTX c) {
    wr32(0xae4c30u, (uint32_t)(0x0u));  /* 0065f56c MOV dword ptr [0xae4c30],0x0 */
    c->eip = 0x65f56cu; recomp_jump(c, 0x65f576u); return;
}
__attribute__((noinline)) void fn_0065f576(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0065f576 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0065f57a ADD ECX,0x58 */
        uint32_t a_ = c->r[1], b_ = 0x58u;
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
    c->eip = 0x65f57du; recomp_jump(c, 0x467c30u); return;  /* 0065f57d JMP 0x467c30 */
}
__attribute__((noinline)) void fn_0065f590(X86 *RECOMP_CTX c) {
    {   /* 0065f590 SUB ESP,0x8 */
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
    {   /* 0065f593 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f594 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f595 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f596 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f597 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f599 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0065f59b MOV ESI,ECX */
    {   /* 0065f59d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0065f59f MOV dword ptr [ESP + 0x14],ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0065f5a3 MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x65f5a7u; recomp_jump(c, 0x65f5b0u); return;  /* 0065f5a7 JMP 0x65f5b0 */
}
__attribute__((noinline)) void fn_0065f5a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0065f5a9 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = c->r[1];  /* 0065f5ad LEA ECX,dword ptr [ECX] */
    c->eip = 0x65f5adu; recomp_jump(c, 0x65f5b0u); return;
}
__attribute__((noinline)) void fn_0065f5b0(X86 *RECOMP_CTX c) {
    {   /* 0065f5b0 CMP EAX,EBP */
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
    if (!c->eflags_zf) { c->eip = 0x65f5b2u; recomp_jump(c, 0x65f5b9u); return; }  /* 0065f5b2 JNE 0x65f5b9 */
    c->eip = 0x65f5b2u; recomp_jump(c, 0x65f5b4u); return;
}
__attribute__((noinline)) void fn_0065f5b4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x68u);  /* 0065f5b4 LEA ECX,dword ptr [ESI + 0x68] */
    c->eip = 0x65f5b7u; recomp_jump(c, 0x65f5cdu); return;  /* 0065f5b7 JMP 0x65f5cd */
}
__attribute__((noinline)) void fn_0065f5b9(X86 *RECOMP_CTX c) {
    {   /* 0065f5b9 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x65f5bcu; recomp_jump(c, 0x65f5c2u); return; }  /* 0065f5bc JNE 0x65f5c2 */
    c->eip = 0x65f5bcu; recomp_jump(c, 0x65f5beu); return;
}
__attribute__((noinline)) void fn_0065f5be(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065f5be MOV ECX,ESI */
    c->eip = 0x65f5c0u; recomp_jump(c, 0x65f5cdu); return;  /* 0065f5c0 JMP 0x65f5cd */
}
__attribute__((noinline)) void fn_0065f5c2(X86 *RECOMP_CTX c) {
    {   /* 0065f5c2 CMP EAX,0x2 */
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
    c->r[1] = (c->r[6] + 0xcu);  /* 0065f5c5 LEA ECX,dword ptr [ESI + 0xc] */
    if (c->eflags_zf) { c->eip = 0x65f5c8u; recomp_jump(c, 0x65f5cdu); return; }  /* 0065f5c8 JE 0x65f5cd */
    c->eip = 0x65f5c8u; recomp_jump(c, 0x65f5cau); return;
}
__attribute__((noinline)) void fn_0065f5ca(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x18u);  /* 0065f5ca LEA ECX,dword ptr [ESI + 0x18] */
    c->eip = 0x65f5cau; recomp_jump(c, 0x65f5cdu); return;
}
__attribute__((noinline)) void fn_0065f5cd(X86 *RECOMP_CTX c) {
    {   /* 0065f5cd CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f5d2u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65f5cdu; recomp_jump(c, 0x65f5d2u); return;
}
__attribute__((noinline)) void fn_0065f5d2(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0065f5d2 MOV EBX,EAX */
    {   /* 0065f5d4 CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f5d6u; recomp_jump(c, 0x65f68eu); return; }  /* 0065f5d6 JE 0x65f68e */
    c->eip = 0x65f5d6u; recomp_jump(c, 0x65f5dcu); return;
}
__attribute__((noinline)) void fn_0065f5dc(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0065f5dc LEA ESP,dword ptr [ESP] */
    c->eip = 0x65f5dcu; recomp_jump(c, 0x65f5e0u); return;
}
__attribute__((noinline)) void fn_0065f5e0(X86 *RECOMP_CTX c) {
    {   /* 0065f5e0 CMP dword ptr [EBX + 0x4],EBP */
        uint32_t ad_ = (c->r[3] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x65f5e3u; recomp_jump(c, 0x65f5edu); return; }  /* 0065f5e3 JNE 0x65f5ed */
    c->eip = 0x65f5e3u; recomp_jump(c, 0x65f5e5u); return;
}
__attribute__((noinline)) void fn_0065f5e5(X86 *RECOMP_CTX c) {
    {   /* 0065f5e5 CMP dword ptr [EBX],EBP */
        uint32_t ad_ = c->r[3];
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
    if (c->eflags_zf) { c->eip = 0x65f5e7u; recomp_jump(c, 0x65f68eu); return; }  /* 0065f5e7 JE 0x65f68e */
    c->eip = 0x65f5e7u; recomp_jump(c, 0x65f5edu); return;
}
__attribute__((noinline)) void fn_0065f5ed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0065f5ed MOV ECX,dword ptr [EBX] */
    c->r[0] = rd32(c->r[1]);  /* 0065f5ef MOV EAX,dword ptr [ECX] */
    {   /* 0065f5f1 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f5f7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f5f1u; recomp_jump(c, 0x65f5f7u); return;
}
__attribute__((noinline)) void fn_0065f5f7(X86 *RECOMP_CTX c) {
    {   /* 0065f5f7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f5f9u; recomp_jump(c, 0x65f67fu); return; }  /* 0065f5f9 JE 0x65f67f */
    c->eip = 0x65f5f9u; recomp_jump(c, 0x65f5ffu); return;
}
__attribute__((noinline)) void fn_0065f5ff(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[3]);  /* 0065f5ff MOV ESI,dword ptr [EBX] */
    {   /* 0065f601 CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x65f603u; recomp_jump(c, 0x65f67fu); return; }  /* 0065f603 JE 0x65f67f */
    c->eip = 0x65f603u; recomp_jump(c, 0x65f605u); return;
}
__attribute__((noinline)) void fn_0065f605(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065f605 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 0065f608 CMP ECX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x65f60au; recomp_jump(c, 0x65f619u); return; }  /* 0065f60a JE 0x65f619 */
    c->eip = 0x65f60au; recomp_jump(c, 0x65f60cu); return;
}
__attribute__((noinline)) void fn_0065f60c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0065f60c MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32(c->r[1]);  /* 0065f610 MOV EDX,dword ptr [ECX] */
    {   /* 0065f612 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f613 CALL dword ptr [EDX + 0x32c] */
        uint32_t t_ = rd32((c->r[2] + 0x32cu));
        c->r[4] -= 4; wr32(c->r[4], 0x65f619u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f613u; recomp_jump(c, 0x65f619u); return;
}
__attribute__((noinline)) void fn_0065f619(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065f619 MOV ECX,ESI */
    {   /* 0065f61b CALL 0x5d7ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f620u);
        recomp_call(c, 0x5d7ca0u);
    }
    c->eip = 0x65f61bu; recomp_jump(c, 0x65f620u); return;
}
__attribute__((noinline)) void fn_0065f620(X86 *RECOMP_CTX c) {
    {   /* 0065f620 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f622u; recomp_jump(c, 0x65f67fu); return; }  /* 0065f622 JE 0x65f67f */
    c->eip = 0x65f622u; recomp_jump(c, 0x65f624u); return;
}
__attribute__((noinline)) void fn_0065f624(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065f624 MOV ECX,ESI */
    {   /* 0065f626 CALL 0x5d7ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f62bu);
        recomp_call(c, 0x5d7ca0u);
    }
    c->eip = 0x65f626u; recomp_jump(c, 0x65f62bu); return;
}
__attribute__((noinline)) void fn_0065f62b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0065f62b MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0065f62f CMP dword ptr [EAX + 0xc],ECX */
        uint32_t ad_ = (c->r[0] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x65f632u; recomp_jump(c, 0x65f67fu); return; }  /* 0065f632 JNE 0x65f67f */
    c->eip = 0x65f632u; recomp_jump(c, 0x65f634u); return;
}
__attribute__((noinline)) void fn_0065f634(X86 *RECOMP_CTX c) {
    {   /* 0065f634 CMP dword ptr [ESP + 0x20],ESI */
        uint32_t ad_ = (c->r[4] + 0x20u);
        uint32_t a_ = rd32(ad_), b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f638u; recomp_jump(c, 0x65f67fu); return; }  /* 0065f638 JE 0x65f67f */
    c->eip = 0x65f638u; recomp_jump(c, 0x65f63au); return;
}
__attribute__((noinline)) void fn_0065f63a(X86 *RECOMP_CTX c) {
    {   /* 0065f63a CMP EDI,EBP */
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
    if (!c->eflags_zf) { c->eip = 0x65f63cu; recomp_jump(c, 0x65f657u); return; }  /* 0065f63c JNE 0x65f657 */
    c->eip = 0x65f63cu; recomp_jump(c, 0x65f63eu); return;
}
__attribute__((noinline)) void fn_0065f63e(X86 *RECOMP_CTX c) {
    {   /* 0065f63e PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f640 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f645u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x65f640u; recomp_jump(c, 0x65f645u); return;
}
__attribute__((noinline)) void fn_0065f645(X86 *RECOMP_CTX c) {
    {   /* 0065f645 ADD ESP,0x4 */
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
    {   /* 0065f648 CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x65f64au; recomp_jump(c, 0x65f653u); return; }  /* 0065f64a JE 0x65f653 */
    c->eip = 0x65f64au; recomp_jump(c, 0x65f64cu); return;
}
__attribute__((noinline)) void fn_0065f64c(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 0065f64c MOV dword ptr [EAX],EBP */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 0065f64e MOV dword ptr [EAX + 0x4],EBP */
    c->eip = 0x65f651u; recomp_jump(c, 0x65f655u); return;  /* 0065f651 JMP 0x65f655 */
}
__attribute__((noinline)) void fn_0065f653(X86 *RECOMP_CTX c) {
    {   /* 0065f653 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65f653u; recomp_jump(c, 0x65f655u); return;
}
__attribute__((noinline)) void fn_0065f655(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0065f655 MOV EDI,EAX */
    c->eip = 0x65f655u; recomp_jump(c, 0x65f657u); return;
}
__attribute__((noinline)) void fn_0065f657(X86 *RECOMP_CTX c) {
    {   /* 0065f657 CMP dword ptr [EDI],EBP */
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
    if (c->eflags_zf) { c->eip = 0x65f659u; recomp_jump(c, 0x65f67du); return; }  /* 0065f659 JE 0x65f67d */
    c->eip = 0x65f659u; recomp_jump(c, 0x65f65bu); return;
}
__attribute__((noinline)) void fn_0065f65b(X86 *RECOMP_CTX c) {
    {   /* 0065f65b PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f65d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f662u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x65f65du; recomp_jump(c, 0x65f662u); return;
}
__attribute__((noinline)) void fn_0065f662(X86 *RECOMP_CTX c) {
    {   /* 0065f662 ADD ESP,0x4 */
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
    {   /* 0065f665 CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x65f667u; recomp_jump(c, 0x65f672u); return; }  /* 0065f667 JE 0x65f672 */
    c->eip = 0x65f667u; recomp_jump(c, 0x65f669u); return;
}
__attribute__((noinline)) void fn_0065f669(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0065f669 MOV EDX,dword ptr [EDI] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0065f66b MOV dword ptr [EAX],EDX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 0065f66d MOV dword ptr [EAX + 0x4],EBP */
    c->eip = 0x65f670u; recomp_jump(c, 0x65f674u); return;  /* 0065f670 JMP 0x65f674 */
}
__attribute__((noinline)) void fn_0065f672(X86 *RECOMP_CTX c) {
    {   /* 0065f672 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65f672u; recomp_jump(c, 0x65f674u); return;
}
__attribute__((noinline)) void fn_0065f674(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0065f674 MOV ECX,dword ptr [EDI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0065f677 MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 0065f67a MOV dword ptr [EDI + 0x4],EAX */
    c->eip = 0x65f67au; recomp_jump(c, 0x65f67du); return;
}
__attribute__((noinline)) void fn_0065f67d(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 0065f67d MOV dword ptr [EDI],ESI */
    c->eip = 0x65f67du; recomp_jump(c, 0x65f67fu); return;
}
__attribute__((noinline)) void fn_0065f67f(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0065f67f MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0065f682 CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0065f684 MOV ESI,dword ptr [ESP + 0x14] */
    if (!c->eflags_zf) { c->eip = 0x65f688u; recomp_jump(c, 0x65f5e0u); return; }  /* 0065f688 JNE 0x65f5e0 */
    c->eip = 0x65f688u; recomp_jump(c, 0x65f68eu); return;
}
__attribute__((noinline)) void fn_0065f68e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0065f68e MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0065f692 INC EAX */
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
    {   /* 0065f693 CMP EAX,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0065f696 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x65f69au; recomp_jump(c, 0x65f5a9u); return; }  /* 0065f69a JL 0x65f5a9 */
    c->eip = 0x65f69au; recomp_jump(c, 0x65f6a0u); return;
}
__attribute__((noinline)) void fn_0065f6a0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0065f6a0 MOV EAX,EDI */
    {   /* 0065f6a2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065f6a3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065f6a4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065f6a5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0065f6a6 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0065f6a9 RET 0x8 */
}
__attribute__((noinline)) void fn_0065f6b0(X86 *RECOMP_CTX c) {
    {   /* 0065f6b0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0065f6b1 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0065f6b5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[1];  /* 0065f6b7 MOV EDX,ECX */
    wr32(c->r[4], (uint32_t)(c->r[2]));  /* 0065f6b9 MOV dword ptr [ESP],EDX */
    if (c->eflags_zf) { c->eip = 0x65f6bcu; recomp_jump(c, 0x65f762u); return; }  /* 0065f6bc JE 0x65f762 */
    c->eip = 0x65f6bcu; recomp_jump(c, 0x65f6c2u); return;
}
__attribute__((noinline)) void fn_0065f6c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 0065f6c2 MOV ECX,dword ptr [0xad76b4] */
    {   /* 0065f6c8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f6cau; recomp_jump(c, 0x65f762u); return; }  /* 0065f6ca JE 0x65f762 */
    c->eip = 0x65f6cau; recomp_jump(c, 0x65f6d0u); return;
}
__attribute__((noinline)) void fn_0065f6d0(X86 *RECOMP_CTX c) {
    {   /* 0065f6d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[1] + 0xccdu))) & 0xffu);  /* 0065f6d1 MOV BL,byte ptr [ECX + 0xccd] */
    {   /* 0065f6d7 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f6d9u; recomp_jump(c, 0x65f761u); return; }  /* 0065f6d9 JNE 0x65f761 */
    c->eip = 0x65f6d9u; recomp_jump(c, 0x65f6dfu); return;
}
__attribute__((noinline)) void fn_0065f6df(X86 *RECOMP_CTX c) {
    {   /* 0065f6df PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[0] + 0x8u));  /* 0065f6e0 MOV EBP,dword ptr [EAX + 0x8] */
    {   /* 0065f6e3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f6e4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f6e5 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65f6e7u; recomp_jump(c, 0x65f6f0u); return;  /* 0065f6e7 JMP 0x65f6f0 */
}
__attribute__((noinline)) void fn_0065f6e9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0065f6e9 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = c->r[1];  /* 0065f6ed LEA ECX,dword ptr [ECX] */
    c->eip = 0x65f6edu; recomp_jump(c, 0x65f6f0u); return;
}
__attribute__((noinline)) void fn_0065f6f0(X86 *RECOMP_CTX c) {
    {   /* 0065f6f0 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f6f2u; recomp_jump(c, 0x65f6f9u); return; }  /* 0065f6f2 JNE 0x65f6f9 */
    c->eip = 0x65f6f2u; recomp_jump(c, 0x65f6f4u); return;
}
__attribute__((noinline)) void fn_0065f6f4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[2] + 0x68u);  /* 0065f6f4 LEA ECX,dword ptr [EDX + 0x68] */
    c->eip = 0x65f6f7u; recomp_jump(c, 0x65f700u); return;  /* 0065f6f7 JMP 0x65f700 */
}
__attribute__((noinline)) void fn_0065f6f9(X86 *RECOMP_CTX c) {
    {   /* 0065f6f9 CMP EBX,0x1 */
        uint32_t a_ = c->r[3], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f6fcu; recomp_jump(c, 0x65f758u); return; }  /* 0065f6fc JNE 0x65f758 */
    c->eip = 0x65f6fcu; recomp_jump(c, 0x65f6feu); return;
}
__attribute__((noinline)) void fn_0065f6fe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[2];  /* 0065f6fe MOV ECX,EDX */
    c->eip = 0x65f6feu; recomp_jump(c, 0x65f700u); return;
}
__attribute__((noinline)) void fn_0065f700(X86 *RECOMP_CTX c) {
    {   /* 0065f700 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f705u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65f700u; recomp_jump(c, 0x65f705u); return;
}
__attribute__((noinline)) void fn_0065f705(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0065f705 MOV ESI,EAX */
    {   /* 0065f707 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f709u; recomp_jump(c, 0x65f758u); return; }  /* 0065f709 JE 0x65f758 */
    c->eip = 0x65f709u; recomp_jump(c, 0x65f70bu); return;
}
__attribute__((noinline)) void fn_0065f70b(X86 *RECOMP_CTX c) {
    c->eip = 0x65f70bu; recomp_jump(c, 0x65f710u); return;  /* 0065f70b JMP 0x65f710 */
}
__attribute__((noinline)) void fn_0065f710(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0065f710 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0065f713 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f715u; recomp_jump(c, 0x65f71cu); return; }  /* 0065f715 JNE 0x65f71c */
    c->eip = 0x65f715u; recomp_jump(c, 0x65f717u); return;
}
__attribute__((noinline)) void fn_0065f717(X86 *RECOMP_CTX c) {
    {   /* 0065f717 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65f71au; recomp_jump(c, 0x65f758u); return; }  /* 0065f71a JE 0x65f758 */
    c->eip = 0x65f71au; recomp_jump(c, 0x65f71cu); return;
}
__attribute__((noinline)) void fn_0065f71c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0065f71c MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32(c->r[1]);  /* 0065f71e MOV EAX,dword ptr [ECX] */
    {   /* 0065f720 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f726u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f720u; recomp_jump(c, 0x65f726u); return;
}
__attribute__((noinline)) void fn_0065f726(X86 *RECOMP_CTX c) {
    {   /* 0065f726 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f728u; recomp_jump(c, 0x65f751u); return; }  /* 0065f728 JE 0x65f751 */
    c->eip = 0x65f728u; recomp_jump(c, 0x65f72au); return;
}
__attribute__((noinline)) void fn_0065f72a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0065f72a MOV EDI,dword ptr [ESI] */
    {   /* 0065f72c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f72eu; recomp_jump(c, 0x65f751u); return; }  /* 0065f72e JE 0x65f751 */
    c->eip = 0x65f72eu; recomp_jump(c, 0x65f730u); return;
}
__attribute__((noinline)) void fn_0065f730(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0065f730 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0065f733 MOV EDX,dword ptr [ECX] */
    {   /* 0065f735 CALL dword ptr [EDX + 0x180] */
        uint32_t t_ = rd32((c->r[2] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f73bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f735u; recomp_jump(c, 0x65f73bu); return;
}
__attribute__((noinline)) void fn_0065f73b(X86 *RECOMP_CTX c) {
    {   /* 0065f73b CMP EBP,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x65f73du; recomp_jump(c, 0x65f751u); return; }  /* 0065f73d JNE 0x65f751 */
    c->eip = 0x65f73du; recomp_jump(c, 0x65f73fu); return;
}
__attribute__((noinline)) void fn_0065f73f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0065f73f MOV ECX,EDI */
    {   /* 0065f741 CALL 0x5d7d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f746u);
        recomp_call(c, 0x5d7d00u);
    }
    c->eip = 0x65f741u; recomp_jump(c, 0x65f746u); return;
}
__attribute__((noinline)) void fn_0065f746(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0065f746 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0065f749 MOV EAX,dword ptr [ECX] */
    {   /* 0065f74b CALL dword ptr [EAX + 0x498] */
        uint32_t t_ = rd32((c->r[0] + 0x498u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f751u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f74bu; recomp_jump(c, 0x65f751u); return;
}
__attribute__((noinline)) void fn_0065f751(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0065f751 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0065f754 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f756u; recomp_jump(c, 0x65f710u); return; }  /* 0065f756 JNE 0x65f710 */
    c->eip = 0x65f756u; recomp_jump(c, 0x65f758u); return;
}
__attribute__((noinline)) void fn_0065f758(X86 *RECOMP_CTX c) {
    {   /* 0065f758 INC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f759 CMP EBX,0x2 */
        uint32_t a_ = c->r[3], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x65f75cu; recomp_jump(c, 0x65f6e9u); return; }  /* 0065f75c JL 0x65f6e9 */
    c->eip = 0x65f75cu; recomp_jump(c, 0x65f75eu); return;
}
__attribute__((noinline)) void fn_0065f75e(X86 *RECOMP_CTX c) {
    {   /* 0065f75e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065f75f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065f760 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x65f760u; recomp_jump(c, 0x65f761u); return;
}
__attribute__((noinline)) void fn_0065f761(X86 *RECOMP_CTX c) {
    {   /* 0065f761 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x65f761u; recomp_jump(c, 0x65f762u); return;
}
__attribute__((noinline)) void fn_0065f762(X86 *RECOMP_CTX c) {
    {   /* 0065f762 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065f763 RET 0x4 */
}
__attribute__((noinline)) void fn_0065f770(X86 *RECOMP_CTX c) {
    {   /* 0065f770 SUB ESP,0xc */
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
    {   /* 0065f773 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f774 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f775 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0065f776 MOV EBX,ECX */
    {   /* 0065f778 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f77a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0065f77b MOV dword ptr [ESP + 0x18],EBX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0065f77f MOV dword ptr [ESP + 0x14],ESI */
    c->eip = 0x65f77fu; recomp_jump(c, 0x65f783u); return;
}
__attribute__((noinline)) void fn_0065f783(X86 *RECOMP_CTX c) {
    {   /* 0065f783 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f785u; recomp_jump(c, 0x65f78cu); return; }  /* 0065f785 JNE 0x65f78c */
    c->eip = 0x65f785u; recomp_jump(c, 0x65f787u); return;
}
__attribute__((noinline)) void fn_0065f787(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x68u);  /* 0065f787 LEA ECX,dword ptr [EBX + 0x68] */
    c->eip = 0x65f78au; recomp_jump(c, 0x65f7a0u); return;  /* 0065f78a JMP 0x65f7a0 */
}
__attribute__((noinline)) void fn_0065f78c(X86 *RECOMP_CTX c) {
    {   /* 0065f78c CMP ESI,0x1 */
        uint32_t a_ = c->r[6], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f78fu; recomp_jump(c, 0x65f795u); return; }  /* 0065f78f JNE 0x65f795 */
    c->eip = 0x65f78fu; recomp_jump(c, 0x65f791u); return;
}
__attribute__((noinline)) void fn_0065f791(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0065f791 MOV ECX,EBX */
    c->eip = 0x65f793u; recomp_jump(c, 0x65f7a0u); return;  /* 0065f793 JMP 0x65f7a0 */
}
__attribute__((noinline)) void fn_0065f795(X86 *RECOMP_CTX c) {
    {   /* 0065f795 CMP ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[3] + 0xcu);  /* 0065f798 LEA ECX,dword ptr [EBX + 0xc] */
    if (c->eflags_zf) { c->eip = 0x65f79bu; recomp_jump(c, 0x65f7a0u); return; }  /* 0065f79b JE 0x65f7a0 */
    c->eip = 0x65f79bu; recomp_jump(c, 0x65f79du); return;
}
__attribute__((noinline)) void fn_0065f79d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x18u);  /* 0065f79d LEA ECX,dword ptr [EBX + 0x18] */
    c->eip = 0x65f79du; recomp_jump(c, 0x65f7a0u); return;
}
__attribute__((noinline)) void fn_0065f7a0(X86 *RECOMP_CTX c) {
    {   /* 0065f7a0 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f7a5u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65f7a0u; recomp_jump(c, 0x65f7a5u); return;
}
__attribute__((noinline)) void fn_0065f7a5(X86 *RECOMP_CTX c) {
    {   /* 0065f7a5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0065f7a7 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x65f7abu; recomp_jump(c, 0x65f8d4u); return; }  /* 0065f7ab JE 0x65f8d4 */
    c->eip = 0x65f7abu; recomp_jump(c, 0x65f7b1u); return;
}
__attribute__((noinline)) void fn_0065f7b1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0065f7b1 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0065f7b5 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0065f7b8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f7bau; recomp_jump(c, 0x65f7c5u); return; }  /* 0065f7ba JNE 0x65f7c5 */
    c->eip = 0x65f7bau; recomp_jump(c, 0x65f7bcu); return;
}
__attribute__((noinline)) void fn_0065f7bc(X86 *RECOMP_CTX c) {
    {   /* 0065f7bc CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x65f7bfu; recomp_jump(c, 0x65f8d4u); return; }  /* 0065f7bf JE 0x65f8d4 */
    c->eip = 0x65f7bfu; recomp_jump(c, 0x65f7c5u); return;
}
__attribute__((noinline)) void fn_0065f7c5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0065f7c5 MOV ECX,dword ptr [EDI] */
    c->r[0] = rd32(c->r[1]);  /* 0065f7c7 MOV EAX,dword ptr [ECX] */
    {   /* 0065f7c9 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f7cb CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f7d1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f7cbu; recomp_jump(c, 0x65f7d1u); return;
}
__attribute__((noinline)) void fn_0065f7d1(X86 *RECOMP_CTX c) {
    {   /* 0065f7d1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f7d3u; recomp_jump(c, 0x65f7d7u); return; }  /* 0065f7d3 JE 0x65f7d7 */
    c->eip = 0x65f7d3u; recomp_jump(c, 0x65f7d5u); return;
}
__attribute__((noinline)) void fn_0065f7d5(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0065f7d5 MOV ESI,dword ptr [EDI] */
    c->eip = 0x65f7d5u; recomp_jump(c, 0x65f7d7u); return;
}
__attribute__((noinline)) void fn_0065f7d7(X86 *RECOMP_CTX c) {
    {   /* 0065f7d7 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f7d9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f7dbu; recomp_jump(c, 0x65f8c1u); return; }  /* 0065f7db JE 0x65f8c1 */
    c->eip = 0x65f7dbu; recomp_jump(c, 0x65f7e1u); return;
}
__attribute__((noinline)) void fn_0065f7e1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065f7e1 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 0065f7e4 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f7e6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f7e8u; recomp_jump(c, 0x65f7f4u); return; }  /* 0065f7e8 JE 0x65f7f4 */
    c->eip = 0x65f7e8u; recomp_jump(c, 0x65f7eau); return;
}
__attribute__((noinline)) void fn_0065f7ea(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0065f7ea MOV EDX,dword ptr [ECX] */
    {   /* 0065f7ec CALL dword ptr [EDX + 0x180] */
        uint32_t t_ = rd32((c->r[2] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f7f2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f7ecu; recomp_jump(c, 0x65f7f2u); return;
}
__attribute__((noinline)) void fn_0065f7f2(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0065f7f2 MOV EBX,EAX */
    c->eip = 0x65f7f2u; recomp_jump(c, 0x65f7f4u); return;
}
__attribute__((noinline)) void fn_0065f7f4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065f7f4 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 0065f7f7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f7f9u; recomp_jump(c, 0x65f82bu); return; }  /* 0065f7f9 JE 0x65f82b */
    c->eip = 0x65f7f9u; recomp_jump(c, 0x65f7fbu); return;
}
__attribute__((noinline)) void fn_0065f7fb(X86 *RECOMP_CTX c) {
    {   /* 0065f7fb CMP EBX,dword ptr [ECX + 0x8] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[1] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f7feu; recomp_jump(c, 0x65f82bu); return; }  /* 0065f7fe JE 0x65f82b */
    c->eip = 0x65f7feu; recomp_jump(c, 0x65f800u); return;
}
__attribute__((noinline)) void fn_0065f800(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0065f800 MOV EAX,dword ptr [ECX] */
    {   /* 0065f802 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f804 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f807u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f804u; recomp_jump(c, 0x65f807u); return;
}
__attribute__((noinline)) void fn_0065f807(X86 *RECOMP_CTX c) {
    {   /* 0065f807 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x65f809u; recomp_jump(c, 0x65f813u); return; }  /* 0065f809 JL 0x65f813 */
    c->eip = 0x65f809u; recomp_jump(c, 0x65f80bu); return;
}
__attribute__((noinline)) void fn_0065f80b(X86 *RECOMP_CTX c) {
    {   /* 0065f80b CMP EAX,0x1 */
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
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x65f80eu; recomp_jump(c, 0x65f813u); return; }  /* 0065f80e JG 0x65f813 */
    c->eip = 0x65f80eu; recomp_jump(c, 0x65f810u); return;
}
__attribute__((noinline)) void fn_0065f810(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 0065f810 MOV EDI,dword ptr [ESI + 0x58] */
    c->eip = 0x65f810u; recomp_jump(c, 0x65f813u); return;
}
__attribute__((noinline)) void fn_0065f813(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0065f813 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0065f817 CMP EBX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x65f819u; recomp_jump(c, 0x65f82fu); return; }  /* 0065f819 JNE 0x65f82f */
    c->eip = 0x65f819u; recomp_jump(c, 0x65f81bu); return;
}
__attribute__((noinline)) void fn_0065f81b(X86 *RECOMP_CTX c) {
    {   /* 0065f81b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f81du; recomp_jump(c, 0x65f82fu); return; }  /* 0065f81d JE 0x65f82f */
    c->eip = 0x65f81du; recomp_jump(c, 0x65f81fu); return;
}
__attribute__((noinline)) void fn_0065f81f(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0xc0u), (uint32_t)(0x0u));  /* 0065f81f MOV dword ptr [EDI + 0xc0],0x0 */
    c->eip = 0x65f829u; recomp_jump(c, 0x65f82fu); return;  /* 0065f829 JMP 0x65f82f */
}
__attribute__((noinline)) void fn_0065f82b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0065f82b MOV ECX,dword ptr [ESP + 0x20] */
    c->eip = 0x65f82bu; recomp_jump(c, 0x65f82fu); return;
}
__attribute__((noinline)) void fn_0065f82f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0065f82f MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0065f832 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f834u; recomp_jump(c, 0x65f871u); return; }  /* 0065f834 JE 0x65f871 */
    c->eip = 0x65f834u; recomp_jump(c, 0x65f836u); return;
}
__attribute__((noinline)) void fn_0065f836(X86 *RECOMP_CTX c) {
    {   /* 0065f836 CMP dword ptr [EAX + 0x8],ECX */
        uint32_t ad_ = (c->r[0] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x65f839u; recomp_jump(c, 0x65f871u); return; }  /* 0065f839 JNE 0x65f871 */
    c->eip = 0x65f839u; recomp_jump(c, 0x65f83bu); return;
}
__attribute__((noinline)) void fn_0065f83b(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(0x0u));  /* 0065f83b MOV dword ptr [EAX + 0x8],0x0 */
    {   /* 0065f842 CALL 0x55b100 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f847u);
        recomp_call(c, 0x55b100u);
    }
    c->eip = 0x65f842u; recomp_jump(c, 0x65f847u); return;
}
__attribute__((noinline)) void fn_0065f847(X86 *RECOMP_CTX c) {
    {   /* 0065f847 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f849u; recomp_jump(c, 0x65f857u); return; }  /* 0065f849 JE 0x65f857 */
    c->eip = 0x65f849u; recomp_jump(c, 0x65f84bu); return;
}
__attribute__((noinline)) void fn_0065f84b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0065f84b MOV EDX,dword ptr [ESI] */
    {   /* 0065f84d PUSH 0x30000 */
        uint32_t v_ = 0x30000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065f852 MOV ECX,ESI */
    {   /* 0065f854 CALL dword ptr [EDX + 0x44] */
        uint32_t t_ = rd32((c->r[2] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f857u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f854u; recomp_jump(c, 0x65f857u); return;
}
__attribute__((noinline)) void fn_0065f857(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0065f857 MOV ECX,dword ptr [0xad7800] */
    {   /* 0065f85d CALL 0x4529a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f862u);
        recomp_call(c, 0x4529a0u);
    }
    c->eip = 0x65f85du; recomp_jump(c, 0x65f862u); return;
}
__attribute__((noinline)) void fn_0065f862(X86 *RECOMP_CTX c) {
    {   /* 0065f862 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f864u; recomp_jump(c, 0x65f871u); return; }  /* 0065f864 JNE 0x65f871 */
    c->eip = 0x65f864u; recomp_jump(c, 0x65f866u); return;
}
__attribute__((noinline)) void fn_0065f866(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065f866 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0065f869 MOV EAX,dword ptr [ECX] */
    {   /* 0065f86b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f86d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f86e CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f871u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f86eu; recomp_jump(c, 0x65f871u); return;
}
__attribute__((noinline)) void fn_0065f871(X86 *RECOMP_CTX c) {
    {   /* 0065f871 ADD ESI,0x44 */
        uint32_t a_ = c->r[6], b_ = 0x44u;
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
    c->r[1] = c->r[6];  /* 0065f874 MOV ECX,ESI */
    {   /* 0065f876 CALL 0x41e380 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f87bu);
        recomp_call(c, 0x41e380u);
    }
    c->eip = 0x65f876u; recomp_jump(c, 0x65f87bu); return;
}
__attribute__((noinline)) void fn_0065f87b(X86 *RECOMP_CTX c) {
    {   /* 0065f87b CMP EAX,dword ptr [ESP + 0x20] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0x20u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f87fu; recomp_jump(c, 0x65f892u); return; }  /* 0065f87f JNE 0x65f892 */
    c->eip = 0x65f87fu; recomp_jump(c, 0x65f881u); return;
}
__attribute__((noinline)) void fn_0065f881(X86 *RECOMP_CTX c) {
    {   /* 0065f881 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f883 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f885 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f887 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f889 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065f88b MOV ECX,ESI */
    {   /* 0065f88d CALL 0x424210 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f892u);
        recomp_call(c, 0x424210u);
    }
    c->eip = 0x65f88du; recomp_jump(c, 0x65f892u); return;
}
__attribute__((noinline)) void fn_0065f892(X86 *RECOMP_CTX c) {
    {   /* 0065f892 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f894u; recomp_jump(c, 0x65f8b9u); return; }  /* 0065f894 JE 0x65f8b9 */
    c->eip = 0x65f894u; recomp_jump(c, 0x65f896u); return;
}
__attribute__((noinline)) void fn_0065f896(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0065f896 MOV ECX,dword ptr [EBP] */
    {   /* 0065f899 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f89bu; recomp_jump(c, 0x65f8b9u); return; }  /* 0065f89b JE 0x65f8b9 */
    c->eip = 0x65f89bu; recomp_jump(c, 0x65f89du); return;
}
__attribute__((noinline)) void fn_0065f89d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0065f89d MOV EDX,dword ptr [ECX] */
    {   /* 0065f89f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f8a1 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f8a7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f8a1u; recomp_jump(c, 0x65f8a7u); return;
}
__attribute__((noinline)) void fn_0065f8a7(X86 *RECOMP_CTX c) {
    {   /* 0065f8a7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f8a9u; recomp_jump(c, 0x65f8aeu); return; }  /* 0065f8a9 JE 0x65f8ae */
    c->eip = 0x65f8a9u; recomp_jump(c, 0x65f8abu); return;
}
__attribute__((noinline)) void fn_0065f8ab(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[5]);  /* 0065f8ab MOV ESI,dword ptr [EBP] */
    c->eip = 0x65f8abu; recomp_jump(c, 0x65f8aeu); return;
}
__attribute__((noinline)) void fn_0065f8ae(X86 *RECOMP_CTX c) {
    {   /* 0065f8ae TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 0065f8b0 MOV EBP,dword ptr [EBP + 0x4] */
    if (!c->eflags_zf) { c->eip = 0x65f8b3u; recomp_jump(c, 0x65f7e1u); return; }  /* 0065f8b3 JNE 0x65f7e1 */
    c->eip = 0x65f8b3u; recomp_jump(c, 0x65f8b9u); return;
}
__attribute__((noinline)) void fn_0065f8b9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0065f8b9 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0065f8bd MOV EBX,dword ptr [ESP + 0x18] */
    c->eip = 0x65f8bdu; recomp_jump(c, 0x65f8c1u); return;
}
__attribute__((noinline)) void fn_0065f8c1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0065f8c1 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0065f8c4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0065f8c6 MOV ESI,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0065f8ca MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x65f8ceu; recomp_jump(c, 0x65f7b1u); return; }  /* 0065f8ce JNE 0x65f7b1 */
    c->eip = 0x65f8ceu; recomp_jump(c, 0x65f8d4u); return;
}
__attribute__((noinline)) void fn_0065f8d4(X86 *RECOMP_CTX c) {
    {   /* 0065f8d4 INC ESI */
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
    {   /* 0065f8d5 CMP ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0065f8d8 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x65f8dcu; recomp_jump(c, 0x65f783u); return; }  /* 0065f8dc JL 0x65f783 */
    c->eip = 0x65f8dcu; recomp_jump(c, 0x65f8e2u); return;
}
__attribute__((noinline)) void fn_0065f8e2(X86 *RECOMP_CTX c) {
    {   /* 0065f8e2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065f8e3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065f8e4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065f8e5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0065f8e6 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065f8e9 RET 0x4 */
}
__attribute__((noinline)) void fn_0065f8f0(X86 *RECOMP_CTX c) {
    {   /* 0065f8f0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f8f1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f8f2 ADD ECX,0x68 */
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
    {   /* 0065f8f5 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f8f7 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f8fcu);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65f8f7u; recomp_jump(c, 0x65f8fcu); return;
}
__attribute__((noinline)) void fn_0065f8fc(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0065f8fc MOV ESI,EAX */
    {   /* 0065f8fe TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f900u; recomp_jump(c, 0x65f95bu); return; }  /* 0065f900 JE 0x65f95b */
    c->eip = 0x65f900u; recomp_jump(c, 0x65f902u); return;
}
__attribute__((noinline)) void fn_0065f902(X86 *RECOMP_CTX c) {
    {   /* 0065f902 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0065f903 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0065f907 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x65f907u; recomp_jump(c, 0x65f908u); return;
}
__attribute__((noinline)) void fn_0065f908(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0065f908 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0065f90b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f90du; recomp_jump(c, 0x65f914u); return; }  /* 0065f90d JNE 0x65f914 */
    c->eip = 0x65f90du; recomp_jump(c, 0x65f90fu); return;
}
__attribute__((noinline)) void fn_0065f90f(X86 *RECOMP_CTX c) {
    {   /* 0065f90f CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65f912u; recomp_jump(c, 0x65f952u); return; }  /* 0065f912 JE 0x65f952 */
    c->eip = 0x65f912u; recomp_jump(c, 0x65f914u); return;
}
__attribute__((noinline)) void fn_0065f914(X86 *RECOMP_CTX c) {
    {   /* 0065f914 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f916u; recomp_jump(c, 0x65f952u); return; }  /* 0065f916 JNE 0x65f952 */
    c->eip = 0x65f916u; recomp_jump(c, 0x65f918u); return;
}
__attribute__((noinline)) void fn_0065f918(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0065f918 MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32(c->r[1]);  /* 0065f91a MOV EAX,dword ptr [ECX] */
    {   /* 0065f91c CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f922u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f91cu; recomp_jump(c, 0x65f922u); return;
}
__attribute__((noinline)) void fn_0065f922(X86 *RECOMP_CTX c) {
    {   /* 0065f922 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f924u; recomp_jump(c, 0x65f94bu); return; }  /* 0065f924 JE 0x65f94b */
    c->eip = 0x65f924u; recomp_jump(c, 0x65f926u); return;
}
__attribute__((noinline)) void fn_0065f926(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0065f926 MOV EDI,dword ptr [ESI] */
    {   /* 0065f928 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f92au; recomp_jump(c, 0x65f94bu); return; }  /* 0065f92a JE 0x65f94b */
    c->eip = 0x65f92au; recomp_jump(c, 0x65f92cu); return;
}
__attribute__((noinline)) void fn_0065f92c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0065f92c MOV ECX,EDI */
    {   /* 0065f92e CALL 0x4ce540 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f933u);
        recomp_call(c, 0x4ce540u);
    }
    c->eip = 0x65f92eu; recomp_jump(c, 0x65f933u); return;
}
__attribute__((noinline)) void fn_0065f933(X86 *RECOMP_CTX c) {
    {   /* 0065f933 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f935u; recomp_jump(c, 0x65f94bu); return; }  /* 0065f935 JE 0x65f94b */
    c->eip = 0x65f935u; recomp_jump(c, 0x65f937u); return;
}
__attribute__((noinline)) void fn_0065f937(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0065f937 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0065f939 MOV ECX,EDI */
    {   /* 0065f93b CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f941u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f93bu; recomp_jump(c, 0x65f941u); return;
}
__attribute__((noinline)) void fn_0065f941(X86 *RECOMP_CTX c) {
    {   /* 0065f941 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f943u; recomp_jump(c, 0x65f94bu); return; }  /* 0065f943 JE 0x65f94b */
    c->eip = 0x65f943u; recomp_jump(c, 0x65f945u); return;
}
__attribute__((noinline)) void fn_0065f945(X86 *RECOMP_CTX c) {
    {   /* 0065f945 CMP EBP,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x65f947u; recomp_jump(c, 0x65f94bu); return; }  /* 0065f947 JNE 0x65f94b */
    c->eip = 0x65f947u; recomp_jump(c, 0x65f949u); return;
}
__attribute__((noinline)) void fn_0065f949(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 0065f949 MOV EBX,EDI */
    c->eip = 0x65f949u; recomp_jump(c, 0x65f94bu); return;
}
__attribute__((noinline)) void fn_0065f94b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0065f94b MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0065f94e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f950u; recomp_jump(c, 0x65f908u); return; }  /* 0065f950 JNE 0x65f908 */
    c->eip = 0x65f950u; recomp_jump(c, 0x65f952u); return;
}
__attribute__((noinline)) void fn_0065f952(X86 *RECOMP_CTX c) {
    {   /* 0065f952 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065f953 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065f954 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0065f955 MOV EAX,EBX */
    {   /* 0065f957 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065f958 RET 0x4 */
}
__attribute__((noinline)) void fn_0065f95b(X86 *RECOMP_CTX c) {
    {   /* 0065f95b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0065f95c MOV EAX,EBX */
    {   /* 0065f95e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065f95f RET 0x4 */
}
__attribute__((noinline)) void fn_0065f970(X86 *RECOMP_CTX c) {
    {   /* 0065f970 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f971 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f972 ADD ECX,0x68 */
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
    {   /* 0065f975 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f977 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f97cu);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65f977u; recomp_jump(c, 0x65f97cu); return;
}
__attribute__((noinline)) void fn_0065f97c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0065f97c MOV EDI,EAX */
    {   /* 0065f97e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f980u; recomp_jump(c, 0x65f9e0u); return; }  /* 0065f980 JE 0x65f9e0 */
    c->eip = 0x65f980u; recomp_jump(c, 0x65f982u); return;
}
__attribute__((noinline)) void fn_0065f982(X86 *RECOMP_CTX c) {
    {   /* 0065f982 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0065f983 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0065f987 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x65f987u; recomp_jump(c, 0x65f988u); return;
}
__attribute__((noinline)) void fn_0065f988(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0065f988 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0065f98b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f98du; recomp_jump(c, 0x65f994u); return; }  /* 0065f98d JNE 0x65f994 */
    c->eip = 0x65f98du; recomp_jump(c, 0x65f98fu); return;
}
__attribute__((noinline)) void fn_0065f98f(X86 *RECOMP_CTX c) {
    {   /* 0065f98f CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x65f992u; recomp_jump(c, 0x65f9d7u); return; }  /* 0065f992 JE 0x65f9d7 */
    c->eip = 0x65f992u; recomp_jump(c, 0x65f994u); return;
}
__attribute__((noinline)) void fn_0065f994(X86 *RECOMP_CTX c) {
    {   /* 0065f994 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f996u; recomp_jump(c, 0x65f9d7u); return; }  /* 0065f996 JNE 0x65f9d7 */
    c->eip = 0x65f996u; recomp_jump(c, 0x65f998u); return;
}
__attribute__((noinline)) void fn_0065f998(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0065f998 MOV ECX,dword ptr [EDI] */
    c->r[0] = rd32(c->r[1]);  /* 0065f99a MOV EAX,dword ptr [ECX] */
    {   /* 0065f99c CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65f9a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65f99cu; recomp_jump(c, 0x65f9a2u); return;
}
__attribute__((noinline)) void fn_0065f9a2(X86 *RECOMP_CTX c) {
    {   /* 0065f9a2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f9a4u; recomp_jump(c, 0x65f9d0u); return; }  /* 0065f9a4 JE 0x65f9d0 */
    c->eip = 0x65f9a4u; recomp_jump(c, 0x65f9a6u); return;
}
__attribute__((noinline)) void fn_0065f9a6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0065f9a6 MOV ESI,dword ptr [EDI] */
    {   /* 0065f9a8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65f9aau; recomp_jump(c, 0x65f9d0u); return; }  /* 0065f9aa JE 0x65f9d0 */
    c->eip = 0x65f9aau; recomp_jump(c, 0x65f9acu); return;
}
__attribute__((noinline)) void fn_0065f9ac(X86 *RECOMP_CTX c) {
    {   /* 0065f9ac CMP ESI,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[6], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0065f9b2 SETE CL */
    {   /* 0065f9b5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f9b6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f9b7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065f9b8 MOV ECX,ESI */
    {   /* 0065f9ba CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f9bfu);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x65f9bau; recomp_jump(c, 0x65f9bfu); return;
}
__attribute__((noinline)) void fn_0065f9bf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0065f9bf MOV ECX,EAX */
    {   /* 0065f9c1 ADD ECX,0x24 */
        uint32_t a_ = c->r[1], b_ = 0x24u;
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
    {   /* 0065f9c4 CALL 0x461270 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f9c9u);
        recomp_call(c, 0x461270u);
    }
    c->eip = 0x65f9c4u; recomp_jump(c, 0x65f9c9u); return;
}
__attribute__((noinline)) void fn_0065f9c9(X86 *RECOMP_CTX c) {
    {   /* 0065f9c9 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x65f9ccu; recomp_jump(c, 0x65f9d0u); return; }  /* 0065f9cc JLE 0x65f9d0 */
    c->eip = 0x65f9ccu; recomp_jump(c, 0x65f9ceu); return;
}
__attribute__((noinline)) void fn_0065f9ce(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[6];  /* 0065f9ce MOV EBX,ESI */
    c->eip = 0x65f9ceu; recomp_jump(c, 0x65f9d0u); return;
}
__attribute__((noinline)) void fn_0065f9d0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0065f9d0 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0065f9d3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f9d5u; recomp_jump(c, 0x65f988u); return; }  /* 0065f9d5 JNE 0x65f988 */
    c->eip = 0x65f9d5u; recomp_jump(c, 0x65f9d7u); return;
}
__attribute__((noinline)) void fn_0065f9d7(X86 *RECOMP_CTX c) {
    {   /* 0065f9d7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065f9d8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065f9d9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[3];  /* 0065f9da MOV EAX,EBX */
    {   /* 0065f9dc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065f9dd RET 0x4 */
}
__attribute__((noinline)) void fn_0065f9e0(X86 *RECOMP_CTX c) {
    {   /* 0065f9e0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[3];  /* 0065f9e1 MOV EAX,EBX */
    {   /* 0065f9e3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065f9e4 RET 0x4 */
}
__attribute__((noinline)) void fn_0065f9f0(X86 *RECOMP_CTX c) {
    {   /* 0065f9f0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f9f1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[1] + 0x18u);  /* 0065f9f2 LEA EBP,dword ptr [ECX + 0x18] */
    {   /* 0065f9f5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065f9f6 MOV ECX,EBP */
    {   /* 0065f9f8 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f9fdu);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65f9f8u; recomp_jump(c, 0x65f9fdu); return;
}
__attribute__((noinline)) void fn_0065f9fd(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0065f9fd MOV EDI,EAX */
    {   /* 0065f9ff XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065fa01 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fa03u; recomp_jump(c, 0x65fa6du); return; }  /* 0065fa03 JE 0x65fa6d */
    c->eip = 0x65fa03u; recomp_jump(c, 0x65fa05u); return;
}
__attribute__((noinline)) void fn_0065fa05(X86 *RECOMP_CTX c) {
    {   /* 0065fa05 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x65fa05u; recomp_jump(c, 0x65fa06u); return;
}
__attribute__((noinline)) void fn_0065fa06(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0065fa06 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0065fa09 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65fa0bu; recomp_jump(c, 0x65fa12u); return; }  /* 0065fa0b JNE 0x65fa12 */
    c->eip = 0x65fa0bu; recomp_jump(c, 0x65fa0du); return;
}
__attribute__((noinline)) void fn_0065fa0d(X86 *RECOMP_CTX c) {
    {   /* 0065fa0d CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x65fa10u; recomp_jump(c, 0x65fa6cu); return; }  /* 0065fa10 JE 0x65fa6c */
    c->eip = 0x65fa10u; recomp_jump(c, 0x65fa12u); return;
}
__attribute__((noinline)) void fn_0065fa12(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0065fa12 MOV ECX,dword ptr [EDI] */
    c->r[0] = rd32(c->r[1]);  /* 0065fa14 MOV EAX,dword ptr [ECX] */
    {   /* 0065fa16 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65fa1cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65fa16u; recomp_jump(c, 0x65fa1cu); return;
}
__attribute__((noinline)) void fn_0065fa1c(X86 *RECOMP_CTX c) {
    {   /* 0065fa1c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fa1eu; recomp_jump(c, 0x65fa68u); return; }  /* 0065fa1e JE 0x65fa68 */
    c->eip = 0x65fa1eu; recomp_jump(c, 0x65fa20u); return;
}
__attribute__((noinline)) void fn_0065fa20(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0065fa20 MOV ESI,dword ptr [EDI] */
    {   /* 0065fa22 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fa24u; recomp_jump(c, 0x65fa68u); return; }  /* 0065fa24 JE 0x65fa68 */
    c->eip = 0x65fa24u; recomp_jump(c, 0x65fa26u); return;
}
__attribute__((noinline)) void fn_0065fa26(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x44u);  /* 0065fa26 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 0065fa29 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fa2a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fa2b CALL 0x4effc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fa30u);
        recomp_call(c, 0x4effc0u);
    }
    c->eip = 0x65fa2bu; recomp_jump(c, 0x65fa30u); return;
}
__attribute__((noinline)) void fn_0065fa30(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0065fa30 MOV EDX,dword ptr [ESI + 0x8] */
    c->r[2] = shr32_f(c, c->r[2], 0x5u);  /* 0065fa33 SHR EDX,0x5 */
    {   /* 0065fa36 ADD ESP,0x8 */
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
    {   /* 0065fa39 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65fa3cu; recomp_jump(c, 0x65fa71u); return; }  /* 0065fa3c JNE 0x65fa71 */
    c->eip = 0x65fa3cu; recomp_jump(c, 0x65fa3eu); return;
}
__attribute__((noinline)) void fn_0065fa3e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0065fa3e MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0065fa40 MOV ECX,ESI */
    {   /* 0065fa42 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x65fa48u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65fa42u; recomp_jump(c, 0x65fa48u); return;
}
__attribute__((noinline)) void fn_0065fa48(X86 *RECOMP_CTX c) {
    {   /* 0065fa48 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fa4au; recomp_jump(c, 0x65fa71u); return; }  /* 0065fa4a JE 0x65fa71 */
    c->eip = 0x65fa4au; recomp_jump(c, 0x65fa4cu); return;
}
__attribute__((noinline)) void fn_0065fa4c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0065fa4c MOV EDX,dword ptr [ESI] */
    {   /* 0065fa4e PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065fa50 MOV ECX,ESI */
    {   /* 0065fa52 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x65fa58u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65fa52u; recomp_jump(c, 0x65fa58u); return;
}
__attribute__((noinline)) void fn_0065fa58(X86 *RECOMP_CTX c) {
    {   /* 0065fa58 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x65fa5au; recomp_jump(c, 0x65fa71u); return; }  /* 0065fa5a JLE 0x65fa71 */
    c->eip = 0x65fa5au; recomp_jump(c, 0x65fa5cu); return;
}
__attribute__((noinline)) void fn_0065fa5c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065fa5c MOV ECX,ESI */
    {   /* 0065fa5e CALL 0x5d9790 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fa63u);
        recomp_call(c, 0x5d9790u);
    }
    c->eip = 0x65fa5eu; recomp_jump(c, 0x65fa63u); return;
}
__attribute__((noinline)) void fn_0065fa63(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 0065fa63 MOV EBX,EDI */
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0065fa65 MOV EDI,dword ptr [EDI + 0x4] */
    c->eip = 0x65fa65u; recomp_jump(c, 0x65fa68u); return;
}
__attribute__((noinline)) void fn_0065fa68(X86 *RECOMP_CTX c) {
    {   /* 0065fa68 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65fa6au; recomp_jump(c, 0x65fa06u); return; }  /* 0065fa6a JNE 0x65fa06 */
    c->eip = 0x65fa6au; recomp_jump(c, 0x65fa6cu); return;
}
__attribute__((noinline)) void fn_0065fa6c(X86 *RECOMP_CTX c) {
    {   /* 0065fa6c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x65fa6cu; recomp_jump(c, 0x65fa6du); return;
}
__attribute__((noinline)) void fn_0065fa6d(X86 *RECOMP_CTX c) {
    {   /* 0065fa6d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065fa6e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065fa6f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0065fa70 RET */
}
__attribute__((noinline)) void fn_0065fa71(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0065fa71 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 0065fa74 SHR EAX,0x5 */
    {   /* 0065fa77 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65fa79u; recomp_jump(c, 0x65faa2u); return; }  /* 0065fa79 JNE 0x65faa2 */
    c->eip = 0x65fa79u; recomp_jump(c, 0x65fa7bu); return;
}
__attribute__((noinline)) void fn_0065fa7b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0065fa7b MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0065fa7d MOV ECX,ESI */
    {   /* 0065fa7f CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x65fa85u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65fa7fu; recomp_jump(c, 0x65fa85u); return;
}
__attribute__((noinline)) void fn_0065fa85(X86 *RECOMP_CTX c) {
    {   /* 0065fa85 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fa87u; recomp_jump(c, 0x65faa2u); return; }  /* 0065fa87 JE 0x65faa2 */
    c->eip = 0x65fa87u; recomp_jump(c, 0x65fa89u); return;
}
__attribute__((noinline)) void fn_0065fa89(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0065fa89 MOV EAX,dword ptr [ESI] */
    {   /* 0065fa8b PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065fa8d MOV ECX,ESI */
    {   /* 0065fa8f CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x65fa95u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65fa8fu; recomp_jump(c, 0x65fa95u); return;
}
__attribute__((noinline)) void fn_0065fa95(X86 *RECOMP_CTX c) {
    {   /* 0065fa95 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x65fa97u; recomp_jump(c, 0x65faa2u); return; }  /* 0065fa97 JG 0x65faa2 */
    c->eip = 0x65fa97u; recomp_jump(c, 0x65fa99u); return;
}
__attribute__((noinline)) void fn_0065fa99(X86 *RECOMP_CTX c) {
    {   /* 0065fa99 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065fa9b MOV ECX,ESI */
    {   /* 0065fa9d CALL 0x5daa20 */
        c->r[4] -= 4; wr32(c->r[4], 0x65faa2u);
        recomp_call(c, 0x5daa20u);
    }
    c->eip = 0x65fa9du; recomp_jump(c, 0x65faa2u); return;
}
__attribute__((noinline)) void fn_0065faa2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0065faa2 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0065faa5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65faa7u; recomp_jump(c, 0x65fa63u); return; }  /* 0065faa7 JE 0x65fa63 */
    c->eip = 0x65faa7u; recomp_jump(c, 0x65faa9u); return;
}
__attribute__((noinline)) void fn_0065faa9(X86 *RECOMP_CTX c) {
    {   /* 0065faa9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065faaa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065faab MOV ECX,EBP */
    {   /* 0065faad CALL 0x665430 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fab2u);
        recomp_call(c, 0x665430u);
    }
    c->eip = 0x65faadu; recomp_jump(c, 0x65fab2u); return;
}
__attribute__((noinline)) void fn_0065fab2(X86 *RECOMP_CTX c) {
    {   /* 0065fab2 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fab4u; recomp_jump(c, 0x65fabbu); return; }  /* 0065fab4 JE 0x65fabb */
    c->eip = 0x65fab4u; recomp_jump(c, 0x65fab6u); return;
}
__attribute__((noinline)) void fn_0065fab6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 0065fab6 MOV EDI,dword ptr [EBX + 0x4] */
    c->eip = 0x65fab9u; recomp_jump(c, 0x65fa68u); return;  /* 0065fab9 JMP 0x65fa68 */
}
__attribute__((noinline)) void fn_0065fabb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065fabb MOV ECX,EBP */
    {   /* 0065fabd CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fac2u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65fabdu; recomp_jump(c, 0x65fac2u); return;
}
__attribute__((noinline)) void fn_0065fac2(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0065fac2 MOV EDI,EAX */
    c->eip = 0x65fac4u; recomp_jump(c, 0x65fa68u); return;  /* 0065fac4 JMP 0x65fa68 */
}
__attribute__((noinline)) void fn_0065fad0(X86 *RECOMP_CTX c) {
    {   /* 0065fad0 SUB ESP,0x20 */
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
    {   /* 0065fad3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fad4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fad5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fad6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0065fad7 MOV EDI,ECX */
    {   /* 0065fad9 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0065fadb MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 0065fadf CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fae4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x65fadfu; recomp_jump(c, 0x65fae4u); return;
}
__attribute__((noinline)) void fn_0065fae4(X86 *RECOMP_CTX c) {
    {   /* 0065fae4 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065fae6 ADD ESP,0x4 */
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
    {   /* 0065fae9 CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x65faebu; recomp_jump(c, 0x65fafau); return; }  /* 0065faeb JE 0x65fafa */
    c->eip = 0x65faebu; recomp_jump(c, 0x65faedu); return;
}
__attribute__((noinline)) void fn_0065faed(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0065faed MOV EBX,EAX */
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 0065faef MOV dword ptr [EAX],EBP */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 0065faf1 MOV dword ptr [EAX + 0x4],EBP */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0065faf4 MOV dword ptr [ESP + 0x14],EBX */
    c->eip = 0x65faf8u; recomp_jump(c, 0x65fb00u); return;  /* 0065faf8 JMP 0x65fb00 */
}
__attribute__((noinline)) void fn_0065fafa(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0065fafa MOV dword ptr [ESP + 0x14],EBP */
    c->r[3] = c->r[5];  /* 0065fafe MOV EBX,EBP */
    c->eip = 0x65fafeu; recomp_jump(c, 0x65fb00u); return;
}
__attribute__((noinline)) void fn_0065fb00(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x34u));  /* 0065fb00 MOV ESI,dword ptr [ESP + 0x34] */
    c->r[1] = c->r[6];  /* 0065fb04 MOV ECX,ESI */
    {   /* 0065fb06 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fb0bu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x65fb06u; recomp_jump(c, 0x65fb0bu); return;
}
__attribute__((noinline)) void fn_0065fb0b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065fb0b MOV ECX,ESI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0065fb0d MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0065fb11 CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fb16u);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x65fb11u; recomp_jump(c, 0x65fb16u); return;
}
__attribute__((noinline)) void fn_0065fb16(X86 *RECOMP_CTX c) {
    {   /* 0065fb16 CMP ESI,EBP */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0065fb18 MOV dword ptr [ESP + 0x2c],EAX */
    if (c->eflags_zf) { c->eip = 0x65fb1cu; recomp_jump(c, 0x65fddfu); return; }  /* 0065fb1c JE 0x65fddf */
    c->eip = 0x65fb1cu; recomp_jump(c, 0x65fb22u); return;
}
__attribute__((noinline)) void fn_0065fb22(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0065fb22 MOV EAX,dword ptr [0xad51d4] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0065fb27 MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0065fb2a MOV EDX,dword ptr [ECX] */
    {   /* 0065fb2c CALL dword ptr [EDX + 0x440] */
        uint32_t t_ = rd32((c->r[2] + 0x440u));
        c->r[4] -= 4; wr32(c->r[4], 0x65fb32u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65fb2cu; recomp_jump(c, 0x65fb32u); return;
}
__attribute__((noinline)) void fn_0065fb32(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0065fb32 MOV ECX,dword ptr [0xad51d4] */
    c->r[1] = rd32((c->r[1] + 0x58u));  /* 0065fb38 MOV ECX,dword ptr [ECX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0065fb3b MOV EDX,dword ptr [ECX] */
    c->r[6] = 0x1u;  /* 0065fb3d MOV ESI,0x1 */
    {   /* 0065fb42 SUB ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065fb44 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fb45 CALL dword ptr [EDX + 0x444] */
        uint32_t t_ = rd32((c->r[2] + 0x444u));
        c->r[4] -= 4; wr32(c->r[4], 0x65fb4bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65fb45u; recomp_jump(c, 0x65fb4bu); return;
}
__attribute__((noinline)) void fn_0065fb4b(X86 *RECOMP_CTX c) {
    {   /* 0065fb4b XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0065fb4d MOV dword ptr [ESP + 0x18],ESI */
    c->eip = 0x65fb51u; recomp_jump(c, 0x65fb57u); return;  /* 0065fb51 JMP 0x65fb57 */
}
__attribute__((noinline)) void fn_0065fb53(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0065fb53 MOV EDI,dword ptr [ESP + 0x28] */
    c->eip = 0x65fb53u; recomp_jump(c, 0x65fb57u); return;
}
__attribute__((noinline)) void fn_0065fb57(X86 *RECOMP_CTX c) {
    {   /* 0065fb57 CMP ESI,EBP */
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
    if (!c->eflags_zf) { c->eip = 0x65fb59u; recomp_jump(c, 0x65fb67u); return; }  /* 0065fb59 JNE 0x65fb67 */
    c->eip = 0x65fb59u; recomp_jump(c, 0x65fb5bu); return;
}
__attribute__((noinline)) void fn_0065fb5b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x68u);  /* 0065fb5b LEA ECX,dword ptr [EDI + 0x68] */
    {   /* 0065fb5e CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fb63u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65fb5eu; recomp_jump(c, 0x65fb63u); return;
}
__attribute__((noinline)) void fn_0065fb63(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0065fb63 MOV EDI,EAX */
    c->eip = 0x65fb65u; recomp_jump(c, 0x65fb86u); return;  /* 0065fb65 JMP 0x65fb86 */
}
__attribute__((noinline)) void fn_0065fb67(X86 *RECOMP_CTX c) {
    {   /* 0065fb67 CMP ESI,0x1 */
        uint32_t a_ = c->r[6], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65fb6au; recomp_jump(c, 0x65fb70u); return; }  /* 0065fb6a JNE 0x65fb70 */
    c->eip = 0x65fb6au; recomp_jump(c, 0x65fb6cu); return;
}
__attribute__((noinline)) void fn_0065fb6c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0065fb6c MOV ECX,EDI */
    c->eip = 0x65fb6eu; recomp_jump(c, 0x65fb7bu); return;  /* 0065fb6e JMP 0x65fb7b */
}
__attribute__((noinline)) void fn_0065fb70(X86 *RECOMP_CTX c) {
    {   /* 0065fb70 CMP ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[7] + 0xcu);  /* 0065fb73 LEA ECX,dword ptr [EDI + 0xc] */
    if (c->eflags_zf) { c->eip = 0x65fb76u; recomp_jump(c, 0x65fb7bu); return; }  /* 0065fb76 JE 0x65fb7b */
    c->eip = 0x65fb76u; recomp_jump(c, 0x65fb78u); return;
}
__attribute__((noinline)) void fn_0065fb78(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x18u);  /* 0065fb78 LEA ECX,dword ptr [EDI + 0x18] */
    c->eip = 0x65fb78u; recomp_jump(c, 0x65fb7bu); return;
}
__attribute__((noinline)) void fn_0065fb7b(X86 *RECOMP_CTX c) {
    {   /* 0065fb7b CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fb80u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65fb7bu; recomp_jump(c, 0x65fb80u); return;
}
__attribute__((noinline)) void fn_0065fb80(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0065fb80 MOV dword ptr [ESP + 0x10],EAX */
    c->r[7] = c->r[0];  /* 0065fb84 MOV EDI,EAX */
    c->eip = 0x65fb84u; recomp_jump(c, 0x65fb86u); return;
}
__attribute__((noinline)) void fn_0065fb86(X86 *RECOMP_CTX c) {
    {   /* 0065fb86 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x65fb88u; recomp_jump(c, 0x65fdd1u); return; }  /* 0065fb88 JE 0x65fdd1 */
    c->eip = 0x65fb88u; recomp_jump(c, 0x65fb8eu); return;
}
__attribute__((noinline)) void fn_0065fb8e(X86 *RECOMP_CTX c) {
    c->eip = 0x65fb8eu; recomp_jump(c, 0x65fb94u); return;  /* 0065fb8e JMP 0x65fb94 */
}
__attribute__((noinline)) void fn_0065fb90(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0065fb90 MOV EDI,dword ptr [ESP + 0x10] */
    c->eip = 0x65fb90u; recomp_jump(c, 0x65fb94u); return;
}
__attribute__((noinline)) void fn_0065fb94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0065fb94 MOV ECX,dword ptr [EDI] */
    {   /* 0065fb96 CMP ECX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x65fb98u; recomp_jump(c, 0x65fdd1u); return; }  /* 0065fb98 JE 0x65fdd1 */
    c->eip = 0x65fb98u; recomp_jump(c, 0x65fb9eu); return;
}
__attribute__((noinline)) void fn_0065fb9e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0065fb9e MOV EAX,dword ptr [ECX] */
    {   /* 0065fba0 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065fba2 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65fba8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65fba2u; recomp_jump(c, 0x65fba8u); return;
}
__attribute__((noinline)) void fn_0065fba8(X86 *RECOMP_CTX c) {
    {   /* 0065fba8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fbaau; recomp_jump(c, 0x65fbaeu); return; }  /* 0065fbaa JE 0x65fbae */
    c->eip = 0x65fbaau; recomp_jump(c, 0x65fbacu); return;
}
__attribute__((noinline)) void fn_0065fbac(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0065fbac MOV ESI,dword ptr [EDI] */
    c->eip = 0x65fbacu; recomp_jump(c, 0x65fbaeu); return;
}
__attribute__((noinline)) void fn_0065fbae(X86 *RECOMP_CTX c) {
    {   /* 0065fbae CMP ESI,EBP */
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
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0065fbb0 MOV ECX,dword ptr [EDI + 0x4] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0065fbb3 MOV dword ptr [ESP + 0x10],ECX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[5]));  /* 0065fbb7 MOV dword ptr [ESP + 0x24],EBP */
    if (c->eflags_zf) { c->eip = 0x65fbbbu; recomp_jump(c, 0x65fdc3u); return; }  /* 0065fbbb JE 0x65fdc3 */
    c->eip = 0x65fbbbu; recomp_jump(c, 0x65fbc1u); return;
}
__attribute__((noinline)) void fn_0065fbc1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065fbc1 MOV ECX,ESI */
    {   /* 0065fbc3 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fbc8u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x65fbc3u; recomp_jump(c, 0x65fbc8u); return;
}
__attribute__((noinline)) void fn_0065fbc8(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0065fbc8 MOV EBP,EAX */
    c->r[1] = c->r[6];  /* 0065fbca MOV ECX,ESI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[5]));  /* 0065fbcc MOV dword ptr [ESP + 0x20],EBP */
    {   /* 0065fbd0 CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fbd5u);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x65fbd0u; recomp_jump(c, 0x65fbd5u); return;
}
__attribute__((noinline)) void fn_0065fbd5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0065fbd5 MOV EDX,dword ptr [ESI] */
    {   /* 0065fbd7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065fbd9 MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 0065fbdb MOV EDI,EAX */
    {   /* 0065fbdd CALL dword ptr [EDX + 0x334] */
        uint32_t t_ = rd32((c->r[2] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x65fbe3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65fbddu; recomp_jump(c, 0x65fbe3u); return;
}
__attribute__((noinline)) void fn_0065fbe3(X86 *RECOMP_CTX c) {
    {   /* 0065fbe3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65fbe5u; recomp_jump(c, 0x65fd94u); return; }  /* 0065fbe5 JNE 0x65fd94 */
    c->eip = 0x65fbe5u; recomp_jump(c, 0x65fbebu); return;
}
__attribute__((noinline)) void fn_0065fbeb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065fbeb MOV ECX,ESI */
    {   /* 0065fbed CALL 0x5d4ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fbf2u);
        recomp_call(c, 0x5d4ba0u);
    }
    c->eip = 0x65fbedu; recomp_jump(c, 0x65fbf2u); return;
}
__attribute__((noinline)) void fn_0065fbf2(X86 *RECOMP_CTX c) {
    {   /* 0065fbf2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fbf4u; recomp_jump(c, 0x65fd94u); return; }  /* 0065fbf4 JE 0x65fd94 */
    c->eip = 0x65fbf4u; recomp_jump(c, 0x65fbfau); return;
}
__attribute__((noinline)) void fn_0065fbfa(X86 *RECOMP_CTX c) {
    {   /* 0065fbfa TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fbfcu; recomp_jump(c, 0x65fc0fu); return; }  /* 0065fbfc JE 0x65fc0f */
    c->eip = 0x65fbfcu; recomp_jump(c, 0x65fbfeu); return;
}
__attribute__((noinline)) void fn_0065fbfe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065fbfe MOV ECX,EBP */
    {   /* 0065fc00 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fc05u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x65fc00u; recomp_jump(c, 0x65fc05u); return;
}
__attribute__((noinline)) void fn_0065fc05(X86 *RECOMP_CTX c) {
    {   /* 0065fc05 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fc07u; recomp_jump(c, 0x65fc0fu); return; }  /* 0065fc07 JE 0x65fc0f */
    c->eip = 0x65fc07u; recomp_jump(c, 0x65fc09u); return;
}
__attribute__((noinline)) void fn_0065fc09(X86 *RECOMP_CTX c) {
    {   /* 0065fc09 CMP EBP,dword ptr [ESP + 0x1c] */
        uint32_t a_ = c->r[5], b_ = rd32((c->r[4] + 0x1cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fc0du; recomp_jump(c, 0x65fc41u); return; }  /* 0065fc0d JE 0x65fc41 */
    c->eip = 0x65fc0du; recomp_jump(c, 0x65fc0fu); return;
}
__attribute__((noinline)) void fn_0065fc0f(X86 *RECOMP_CTX c) {
    {   /* 0065fc0f CMP dword ptr [ESP + 0x2c],EDI */
        uint32_t ad_ = (c->r[4] + 0x2cu);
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
    if (!c->eflags_zf) { c->eip = 0x65fc13u; recomp_jump(c, 0x65fcc1u); return; }  /* 0065fc13 JNE 0x65fcc1 */
    c->eip = 0x65fc13u; recomp_jump(c, 0x65fc19u); return;
}
__attribute__((noinline)) void fn_0065fc19(X86 *RECOMP_CTX c) {
    {   /* 0065fc19 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fc1bu; recomp_jump(c, 0x65fc28u); return; }  /* 0065fc1b JE 0x65fc28 */
    c->eip = 0x65fc1bu; recomp_jump(c, 0x65fc1du); return;
}
__attribute__((noinline)) void fn_0065fc1d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065fc1d MOV ECX,EBP */
    {   /* 0065fc1f CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fc24u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x65fc1fu; recomp_jump(c, 0x65fc24u); return;
}
__attribute__((noinline)) void fn_0065fc24(X86 *RECOMP_CTX c) {
    {   /* 0065fc24 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fc26u; recomp_jump(c, 0x65fc41u); return; }  /* 0065fc26 JE 0x65fc41 */
    c->eip = 0x65fc26u; recomp_jump(c, 0x65fc28u); return;
}
__attribute__((noinline)) void fn_0065fc28(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0065fc28 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0065fc2c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fc2eu; recomp_jump(c, 0x65fcc1u); return; }  /* 0065fc2e JE 0x65fcc1 */
    c->eip = 0x65fc2eu; recomp_jump(c, 0x65fc34u); return;
}
__attribute__((noinline)) void fn_0065fc34(X86 *RECOMP_CTX c) {
    {   /* 0065fc34 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fc39u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x65fc34u; recomp_jump(c, 0x65fc39u); return;
}
__attribute__((noinline)) void fn_0065fc39(X86 *RECOMP_CTX c) {
    {   /* 0065fc39 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65fc3bu; recomp_jump(c, 0x65fcc1u); return; }  /* 0065fc3b JNE 0x65fcc1 */
    c->eip = 0x65fc3bu; recomp_jump(c, 0x65fc41u); return;
}
__attribute__((noinline)) void fn_0065fc41(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 0065fc41 MOV EDI,dword ptr [ESP + 0x34] */
    {   /* 0065fc45 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fc47 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065fc48 MOV ECX,ESI */
    {   /* 0065fc4a CALL 0x4d2150 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fc4fu);
        recomp_call(c, 0x4d2150u);
    }
    c->eip = 0x65fc4au; recomp_jump(c, 0x65fc4fu); return;
}
__attribute__((noinline)) void fn_0065fc4f(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32(0xadccb8u));  /* 0065fc4f FILD dword ptr [0xadccb8] */
    fxch(c, 1);  /* 0065fc55 FXCH ST0,ST1 */
    {   /* 0065fc57 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065fc59 FNSTSW AX */
    {   /* 0065fc5b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x65fc5eu; recomp_jump(c, 0x65fd94u); return; }  /* 0065fc5e JP 0x65fd94 */
    c->eip = 0x65fc5eu; recomp_jump(c, 0x65fc64u); return;
}
__attribute__((noinline)) void fn_0065fc64(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065fc64 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0065fc67 MOV EAX,dword ptr [ECX] */
    {   /* 0065fc69 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fc6b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fc6d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fc6f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fc71 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fc73 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fc75 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fc77 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fc79 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fc7a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fc7b CALL dword ptr [EAX + 0x224] */
        uint32_t t_ = rd32((c->r[0] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x65fc81u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65fc7bu; recomp_jump(c, 0x65fc81u); return;
}
__attribute__((noinline)) void fn_0065fc81(X86 *RECOMP_CTX c) {
    {   /* 0065fc81 CMP dword ptr [EBX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65fc84u; recomp_jump(c, 0x65fcbau); return; }  /* 0065fc84 JE 0x65fcba */
    c->eip = 0x65fc84u; recomp_jump(c, 0x65fc86u); return;
}
__attribute__((noinline)) void fn_0065fc86(X86 *RECOMP_CTX c) {
    {   /* 0065fc86 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fc88 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fc8du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x65fc88u; recomp_jump(c, 0x65fc8du); return;
}
__attribute__((noinline)) void fn_0065fc8d(X86 *RECOMP_CTX c) {
    {   /* 0065fc8d ADD ESP,0x4 */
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
    {   /* 0065fc90 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fc92u; recomp_jump(c, 0x65fcafu); return; }  /* 0065fc92 JE 0x65fcaf */
    c->eip = 0x65fc92u; recomp_jump(c, 0x65fc94u); return;
}
__attribute__((noinline)) void fn_0065fc94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0065fc94 MOV ECX,dword ptr [EBX] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0065fc96 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0065fc98 MOV dword ptr [EAX + 0x4],0x0 */
    c->r[2] = rd32((c->r[3] + 0x4u));  /* 0065fc9f MOV EDX,dword ptr [EBX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0065fca2 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[0]));  /* 0065fca5 MOV dword ptr [EBX + 0x4],EAX */
    wr32(c->r[3], (uint32_t)(c->r[6]));  /* 0065fca8 MOV dword ptr [EBX],ESI */
    c->eip = 0x65fcaau; recomp_jump(c, 0x65fd94u); return;  /* 0065fcaa JMP 0x65fd94 */
}
__attribute__((noinline)) void fn_0065fcaf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x4u));  /* 0065fcaf MOV EDX,dword ptr [EBX + 0x4] */
    {   /* 0065fcb2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0065fcb4 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[0]));  /* 0065fcb7 MOV dword ptr [EBX + 0x4],EAX */
    c->eip = 0x65fcb7u; recomp_jump(c, 0x65fcbau); return;
}
__attribute__((noinline)) void fn_0065fcba(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(c->r[6]));  /* 0065fcba MOV dword ptr [EBX],ESI */
    c->eip = 0x65fcbcu; recomp_jump(c, 0x65fd94u); return;  /* 0065fcbc JMP 0x65fd94 */
}
__attribute__((noinline)) void fn_0065fcc1(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x38u));  /* 0065fcc1 MOV EBX,dword ptr [ESP + 0x38] */
    {   /* 0065fcc5 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fcc7u; recomp_jump(c, 0x65fd90u); return; }  /* 0065fcc7 JE 0x65fd90 */
    c->eip = 0x65fcc7u; recomp_jump(c, 0x65fccdu); return;
}
__attribute__((noinline)) void fn_0065fccd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0065fccd LEA ECX,dword ptr [ECX] */
    c->eip = 0x65fccdu; recomp_jump(c, 0x65fcd0u); return;
}
__attribute__((noinline)) void fn_0065fcd0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0065fcd0 MOV ECX,dword ptr [EBX] */
    {   /* 0065fcd2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fcd4u; recomp_jump(c, 0x65fd90u); return; }  /* 0065fcd4 JE 0x65fd90 */
    c->eip = 0x65fcd4u; recomp_jump(c, 0x65fcdau); return;
}
__attribute__((noinline)) void fn_0065fcda(X86 *RECOMP_CTX c) {
    {   /* 0065fcda CALL 0x4cde00 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fcdfu);
        recomp_call(c, 0x4cde00u);
    }
    c->eip = 0x65fcdau; recomp_jump(c, 0x65fcdfu); return;
}
__attribute__((noinline)) void fn_0065fcdf(X86 *RECOMP_CTX c) {
    {   /* 0065fcdf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fce1u; recomp_jump(c, 0x65fd35u); return; }  /* 0065fce1 JE 0x65fd35 */
    c->eip = 0x65fce1u; recomp_jump(c, 0x65fce3u); return;
}
__attribute__((noinline)) void fn_0065fce3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0065fce3 MOV ECX,EAX */
    {   /* 0065fce5 CALL 0x6756b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fceau);
        recomp_call(c, 0x6756b0u);
    }
    c->eip = 0x65fce5u; recomp_jump(c, 0x65fceau); return;
}
__attribute__((noinline)) void fn_0065fcea(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0065fcea MOV EDI,EAX */
    c->r[1] = c->r[7];  /* 0065fcec MOV ECX,EDI */
    {   /* 0065fcee CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fcf3u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x65fceeu; recomp_jump(c, 0x65fcf3u); return;
}
__attribute__((noinline)) void fn_0065fcf3(X86 *RECOMP_CTX c) {
    {   /* 0065fcf3 CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x65fcf5u; recomp_jump(c, 0x65fd1au); return; }  /* 0065fcf5 JE 0x65fd1a */
    c->eip = 0x65fcf5u; recomp_jump(c, 0x65fcf7u); return;
}
__attribute__((noinline)) void fn_0065fcf7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0065fcf7 MOV ECX,EDI */
    {   /* 0065fcf9 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fcfeu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x65fcf9u; recomp_jump(c, 0x65fcfeu); return;
}
__attribute__((noinline)) void fn_0065fcfe(X86 *RECOMP_CTX c) {
    {   /* 0065fcfe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65fd00u; recomp_jump(c, 0x65fd35u); return; }  /* 0065fd00 JNE 0x65fd35 */
    c->eip = 0x65fd00u; recomp_jump(c, 0x65fd02u); return;
}
__attribute__((noinline)) void fn_0065fd02(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0065fd02 MOV ECX,EDI */
    {   /* 0065fd04 CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fd09u);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x65fd04u; recomp_jump(c, 0x65fd09u); return;
}
__attribute__((noinline)) void fn_0065fd09(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065fd09 MOV ECX,ESI */
    c->r[5] = c->r[0];  /* 0065fd0b MOV EBP,EAX */
    {   /* 0065fd0d CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fd12u);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x65fd0du; recomp_jump(c, 0x65fd12u); return;
}
__attribute__((noinline)) void fn_0065fd12(X86 *RECOMP_CTX c) {
    {   /* 0065fd12 CMP EBP,EAX */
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
    c->r[5] = rd32((c->r[4] + 0x20u));  /* 0065fd14 MOV EBP,dword ptr [ESP + 0x20] */
    if (!c->eflags_zf) { c->eip = 0x65fd18u; recomp_jump(c, 0x65fd35u); return; }  /* 0065fd18 JNE 0x65fd35 */
    c->eip = 0x65fd18u; recomp_jump(c, 0x65fd1au); return;
}
__attribute__((noinline)) void fn_0065fd1a(X86 *RECOMP_CTX c) {
    {   /* 0065fd1a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fd1c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065fd1d MOV ECX,ESI */
    {   /* 0065fd1f CALL 0x4d2150 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fd24u);
        recomp_call(c, 0x4d2150u);
    }
    c->eip = 0x65fd1fu; recomp_jump(c, 0x65fd24u); return;
}
__attribute__((noinline)) void fn_0065fd24(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32(0xadccb8u));  /* 0065fd24 FILD dword ptr [0xadccb8] */
    fxch(c, 1);  /* 0065fd2a FXCH ST0,ST1 */
    {   /* 0065fd2c FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065fd2e FNSTSW AX */
    {   /* 0065fd30 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x65fd33u; recomp_jump(c, 0x65fd3eu); return; }  /* 0065fd33 JNP 0x65fd3e */
    c->eip = 0x65fd33u; recomp_jump(c, 0x65fd35u); return;
}
__attribute__((noinline)) void fn_0065fd35(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0065fd35 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0065fd38 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65fd3au; recomp_jump(c, 0x65fcd0u); return; }  /* 0065fd3a JNE 0x65fcd0 */
    c->eip = 0x65fd3au; recomp_jump(c, 0x65fd3cu); return;
}
__attribute__((noinline)) void fn_0065fd3c(X86 *RECOMP_CTX c) {
    c->eip = 0x65fd3cu; recomp_jump(c, 0x65fd90u); return;  /* 0065fd3c JMP 0x65fd90 */
}
__attribute__((noinline)) void fn_0065fd3e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0065fd3e MOV EDX,dword ptr [ESP + 0x34] */
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065fd42 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0065fd45 MOV EAX,dword ptr [ECX] */
    {   /* 0065fd47 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fd49 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fd4b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fd4d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fd4f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fd51 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fd53 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fd55 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fd57 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fd58 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fd59 CALL dword ptr [EAX + 0x224] */
        uint32_t t_ = rd32((c->r[0] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x65fd5fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65fd59u; recomp_jump(c, 0x65fd5fu); return;
}
__attribute__((noinline)) void fn_0065fd5f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0065fd5f MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0065fd63 CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x65fd66u; recomp_jump(c, 0x65fd8eu); return; }  /* 0065fd66 JE 0x65fd8e */
    c->eip = 0x65fd66u; recomp_jump(c, 0x65fd68u); return;
}
__attribute__((noinline)) void fn_0065fd68(X86 *RECOMP_CTX c) {
    {   /* 0065fd68 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fd6a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fd6fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x65fd6au; recomp_jump(c, 0x65fd6fu); return;
}
__attribute__((noinline)) void fn_0065fd6f(X86 *RECOMP_CTX c) {
    {   /* 0065fd6f ADD ESP,0x4 */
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
    {   /* 0065fd72 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fd74u; recomp_jump(c, 0x65fd83u); return; }  /* 0065fd74 JE 0x65fd83 */
    c->eip = 0x65fd74u; recomp_jump(c, 0x65fd76u); return;
}
__attribute__((noinline)) void fn_0065fd76(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0065fd76 MOV ECX,dword ptr [EDI] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0065fd78 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0065fd7a MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x65fd81u; recomp_jump(c, 0x65fd85u); return;  /* 0065fd81 JMP 0x65fd85 */
}
__attribute__((noinline)) void fn_0065fd83(X86 *RECOMP_CTX c) {
    {   /* 0065fd83 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65fd83u; recomp_jump(c, 0x65fd85u); return;
}
__attribute__((noinline)) void fn_0065fd85(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0065fd85 MOV EDX,dword ptr [EDI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0065fd88 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 0065fd8b MOV dword ptr [EDI + 0x4],EAX */
    c->eip = 0x65fd8bu; recomp_jump(c, 0x65fd8eu); return;
}
__attribute__((noinline)) void fn_0065fd8e(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 0065fd8e MOV dword ptr [EDI],ESI */
    c->eip = 0x65fd8eu; recomp_jump(c, 0x65fd90u); return;
}
__attribute__((noinline)) void fn_0065fd90(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0065fd90 MOV EBX,dword ptr [ESP + 0x14] */
    c->eip = 0x65fd90u; recomp_jump(c, 0x65fd94u); return;
}
__attribute__((noinline)) void fn_0065fd94(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 0065fd94 MOV EDI,dword ptr [ESP + 0x24] */
    {   /* 0065fd98 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fd9au; recomp_jump(c, 0x65fdc1u); return; }  /* 0065fd9a JE 0x65fdc1 */
    c->eip = 0x65fd9au; recomp_jump(c, 0x65fd9cu); return;
}
__attribute__((noinline)) void fn_0065fd9c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0065fd9c MOV ECX,dword ptr [EDI] */
    {   /* 0065fd9e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fda0u; recomp_jump(c, 0x65fdc1u); return; }  /* 0065fda0 JE 0x65fdc1 */
    c->eip = 0x65fda0u; recomp_jump(c, 0x65fda2u); return;
}
__attribute__((noinline)) void fn_0065fda2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0065fda2 MOV EAX,dword ptr [ECX] */
    {   /* 0065fda4 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065fda6 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65fdacu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65fda6u; recomp_jump(c, 0x65fdacu); return;
}
__attribute__((noinline)) void fn_0065fdac(X86 *RECOMP_CTX c) {
    {   /* 0065fdac TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fdaeu; recomp_jump(c, 0x65fdb2u); return; }  /* 0065fdae JE 0x65fdb2 */
    c->eip = 0x65fdaeu; recomp_jump(c, 0x65fdb0u); return;
}
__attribute__((noinline)) void fn_0065fdb0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0065fdb0 MOV ESI,dword ptr [EDI] */
    c->eip = 0x65fdb0u; recomp_jump(c, 0x65fdb2u); return;
}
__attribute__((noinline)) void fn_0065fdb2(X86 *RECOMP_CTX c) {
    {   /* 0065fdb2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0065fdb4 MOV ECX,dword ptr [EDI + 0x4] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 0065fdb7 MOV dword ptr [ESP + 0x24],ECX */
    if (!c->eflags_zf) { c->eip = 0x65fdbbu; recomp_jump(c, 0x65fbc1u); return; }  /* 0065fdbb JNE 0x65fbc1 */
    c->eip = 0x65fdbbu; recomp_jump(c, 0x65fdc1u); return;
}
__attribute__((noinline)) void fn_0065fdc1(X86 *RECOMP_CTX c) {
    {   /* 0065fdc1 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65fdc1u; recomp_jump(c, 0x65fdc3u); return;
}
__attribute__((noinline)) void fn_0065fdc3(X86 *RECOMP_CTX c) {
    {   /* 0065fdc3 CMP dword ptr [ESP + 0x10],EBP */
        uint32_t ad_ = (c->r[4] + 0x10u);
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
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0065fdc7 MOV ESI,dword ptr [ESP + 0x18] */
    if (!c->eflags_zf) { c->eip = 0x65fdcbu; recomp_jump(c, 0x65fb90u); return; }  /* 0065fdcb JNE 0x65fb90 */
    c->eip = 0x65fdcbu; recomp_jump(c, 0x65fdd1u); return;
}
__attribute__((noinline)) void fn_0065fdd1(X86 *RECOMP_CTX c) {
    {   /* 0065fdd1 INC ESI */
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
    {   /* 0065fdd2 CMP ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0065fdd5 MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x65fdd9u; recomp_jump(c, 0x65fb53u); return; }  /* 0065fdd9 JL 0x65fb53 */
    c->eip = 0x65fdd9u; recomp_jump(c, 0x65fddfu); return;
}
__attribute__((noinline)) void fn_0065fddf(X86 *RECOMP_CTX c) {
    {   /* 0065fddf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065fde0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065fde1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[3];  /* 0065fde2 MOV EAX,EBX */
    {   /* 0065fde4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0065fde5 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0065fde8 RET 0x8 */
}
__attribute__((noinline)) void fn_0065fdf0(X86 *RECOMP_CTX c) {
    {   /* 0065fdf0 SUB ESP,0x8 */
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
    {   /* 0065fdf3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fdf4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fdf5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fdf6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fdf7 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0065fdf9 MOV ESI,ECX */
    {   /* 0065fdfb XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0065fdfd MOV dword ptr [ESP + 0x14],ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0065fe01 MOV dword ptr [ESP + 0x10],EBP */
    c->eip = 0x65fe01u; recomp_jump(c, 0x65fe05u); return;
}
__attribute__((noinline)) void fn_0065fe05(X86 *RECOMP_CTX c) {
    {   /* 0065fe05 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65fe07u; recomp_jump(c, 0x65fe0eu); return; }  /* 0065fe07 JNE 0x65fe0e */
    c->eip = 0x65fe07u; recomp_jump(c, 0x65fe09u); return;
}
__attribute__((noinline)) void fn_0065fe09(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x68u);  /* 0065fe09 LEA ECX,dword ptr [ESI + 0x68] */
    c->eip = 0x65fe0cu; recomp_jump(c, 0x65fe22u); return;  /* 0065fe0c JMP 0x65fe22 */
}
__attribute__((noinline)) void fn_0065fe0e(X86 *RECOMP_CTX c) {
    {   /* 0065fe0e CMP EBP,0x1 */
        uint32_t a_ = c->r[5], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65fe11u; recomp_jump(c, 0x65fe17u); return; }  /* 0065fe11 JNE 0x65fe17 */
    c->eip = 0x65fe11u; recomp_jump(c, 0x65fe13u); return;
}
__attribute__((noinline)) void fn_0065fe13(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065fe13 MOV ECX,ESI */
    c->eip = 0x65fe15u; recomp_jump(c, 0x65fe22u); return;  /* 0065fe15 JMP 0x65fe22 */
}
__attribute__((noinline)) void fn_0065fe17(X86 *RECOMP_CTX c) {
    {   /* 0065fe17 CMP EBP,0x2 */
        uint32_t a_ = c->r[5], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[6] + 0xcu);  /* 0065fe1a LEA ECX,dword ptr [ESI + 0xc] */
    if (c->eflags_zf) { c->eip = 0x65fe1du; recomp_jump(c, 0x65fe22u); return; }  /* 0065fe1d JE 0x65fe22 */
    c->eip = 0x65fe1du; recomp_jump(c, 0x65fe1fu); return;
}
__attribute__((noinline)) void fn_0065fe1f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x18u);  /* 0065fe1f LEA ECX,dword ptr [ESI + 0x18] */
    c->eip = 0x65fe1fu; recomp_jump(c, 0x65fe22u); return;
}
__attribute__((noinline)) void fn_0065fe22(X86 *RECOMP_CTX c) {
    {   /* 0065fe22 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fe27u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65fe22u; recomp_jump(c, 0x65fe27u); return;
}
__attribute__((noinline)) void fn_0065fe27(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0065fe27 MOV EBX,EAX */
    {   /* 0065fe29 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fe2bu; recomp_jump(c, 0x65feecu); return; }  /* 0065fe2b JE 0x65feec */
    c->eip = 0x65fe2bu; recomp_jump(c, 0x65fe31u); return;
}
__attribute__((noinline)) void fn_0065fe31(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0065fe31 MOV ECX,dword ptr [EBX] */
    {   /* 0065fe33 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fe35u; recomp_jump(c, 0x65feecu); return; }  /* 0065fe35 JE 0x65feec */
    c->eip = 0x65fe35u; recomp_jump(c, 0x65fe3bu); return;
}
__attribute__((noinline)) void fn_0065fe3b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0065fe3b MOV EAX,dword ptr [ECX] */
    {   /* 0065fe3d CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65fe43u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65fe3du; recomp_jump(c, 0x65fe43u); return;
}
__attribute__((noinline)) void fn_0065fe43(X86 *RECOMP_CTX c) {
    {   /* 0065fe43 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fe45u; recomp_jump(c, 0x65fed9u); return; }  /* 0065fe45 JE 0x65fed9 */
    c->eip = 0x65fe45u; recomp_jump(c, 0x65fe4bu); return;
}
__attribute__((noinline)) void fn_0065fe4b(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[3]);  /* 0065fe4b MOV EBP,dword ptr [EBX] */
    {   /* 0065fe4d TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fe4fu; recomp_jump(c, 0x65fed9u); return; }  /* 0065fe4f JE 0x65fed9 */
    c->eip = 0x65fe4fu; recomp_jump(c, 0x65fe55u); return;
}
__attribute__((noinline)) void fn_0065fe55(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065fe55 MOV ECX,EBP */
    {   /* 0065fe57 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fe5cu);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x65fe57u; recomp_jump(c, 0x65fe5cu); return;
}
__attribute__((noinline)) void fn_0065fe5c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0065fe5c MOV ESI,EAX */
    {   /* 0065fe5e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fe60u; recomp_jump(c, 0x65fed9u); return; }  /* 0065fe60 JE 0x65fed9 */
    c->eip = 0x65fe60u; recomp_jump(c, 0x65fe62u); return;
}
__attribute__((noinline)) void fn_0065fe62(X86 *RECOMP_CTX c) {
    {   /* 0065fe62 CMP byte ptr [ESI + 0x20],0xf */
        uint32_t ad_ = (c->r[6] + 0x20u);
        uint32_t a_ = rd8(ad_), b_ = 0xfu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65fe66u; recomp_jump(c, 0x65fed9u); return; }  /* 0065fe66 JNE 0x65fed9 */
    c->eip = 0x65fe66u; recomp_jump(c, 0x65fe68u); return;
}
__attribute__((noinline)) void fn_0065fe68(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0065fe68 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0065fe6c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065fe6d MOV ECX,ESI */
    {   /* 0065fe6f CALL 0x5f70d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fe74u);
        recomp_call(c, 0x5f70d0u);
    }
    c->eip = 0x65fe6fu; recomp_jump(c, 0x65fe74u); return;
}
__attribute__((noinline)) void fn_0065fe74(X86 *RECOMP_CTX c) {
    {   /* 0065fe74 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fe76u; recomp_jump(c, 0x65fed9u); return; }  /* 0065fe76 JE 0x65fed9 */
    c->eip = 0x65fe76u; recomp_jump(c, 0x65fe78u); return;
}
__attribute__((noinline)) void fn_0065fe78(X86 *RECOMP_CTX c) {
    {   /* 0065fe78 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65fe7au; recomp_jump(c, 0x65fe95u); return; }  /* 0065fe7a JNE 0x65fe95 */
    c->eip = 0x65fe7au; recomp_jump(c, 0x65fe7cu); return;
}
__attribute__((noinline)) void fn_0065fe7c(X86 *RECOMP_CTX c) {
    {   /* 0065fe7c PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fe7e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65fe83u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x65fe7eu; recomp_jump(c, 0x65fe83u); return;
}
__attribute__((noinline)) void fn_0065fe83(X86 *RECOMP_CTX c) {
    {   /* 0065fe83 ADD ESP,0x4 */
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
    {   /* 0065fe86 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fe88u; recomp_jump(c, 0x65fe91u); return; }  /* 0065fe88 JE 0x65fe91 */
    c->eip = 0x65fe88u; recomp_jump(c, 0x65fe8au); return;
}
__attribute__((noinline)) void fn_0065fe8a(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0065fe8a MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 0065fe8c MOV dword ptr [EAX + 0x4],EDI */
    c->eip = 0x65fe8fu; recomp_jump(c, 0x65fe93u); return;  /* 0065fe8f JMP 0x65fe93 */
}
__attribute__((noinline)) void fn_0065fe91(X86 *RECOMP_CTX c) {
    {   /* 0065fe91 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65fe91u; recomp_jump(c, 0x65fe93u); return;
}
__attribute__((noinline)) void fn_0065fe93(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0065fe93 MOV EDI,EAX */
    c->eip = 0x65fe93u; recomp_jump(c, 0x65fe95u); return;
}
__attribute__((noinline)) void fn_0065fe95(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x20u))) & 0xffu);  /* 0065fe95 MOV AL,byte ptr [ESP + 0x20] */
    {   /* 0065fe99 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fe9bu; recomp_jump(c, 0x65feacu); return; }  /* 0065fe9b JE 0x65feac */
    c->eip = 0x65fe9bu; recomp_jump(c, 0x65fe9du); return;
}
__attribute__((noinline)) void fn_0065fe9d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0065fe9d MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0065fea1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065fea2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065fea3 MOV ECX,ESI */
    {   /* 0065fea5 CALL 0x5f7110 */
        c->r[4] -= 4; wr32(c->r[4], 0x65feaau);
        recomp_call(c, 0x5f7110u);
    }
    c->eip = 0x65fea5u; recomp_jump(c, 0x65feaau); return;
}
__attribute__((noinline)) void fn_0065feaa(X86 *RECOMP_CTX c) {
    c->eip = 0x65feaau; recomp_jump(c, 0x65fed9u); return;  /* 0065feaa JMP 0x65fed9 */
}
__attribute__((noinline)) void fn_0065feac(X86 *RECOMP_CTX c) {
    {   /* 0065feac CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x65feafu; recomp_jump(c, 0x65fed7u); return; }  /* 0065feaf JE 0x65fed7 */
    c->eip = 0x65feafu; recomp_jump(c, 0x65feb1u); return;
}
__attribute__((noinline)) void fn_0065feb1(X86 *RECOMP_CTX c) {
    {   /* 0065feb1 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065feb3 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65feb8u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x65feb3u; recomp_jump(c, 0x65feb8u); return;
}
__attribute__((noinline)) void fn_0065feb8(X86 *RECOMP_CTX c) {
    {   /* 0065feb8 ADD ESP,0x4 */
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
    {   /* 0065febb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65febdu; recomp_jump(c, 0x65feccu); return; }  /* 0065febd JE 0x65fecc */
    c->eip = 0x65febdu; recomp_jump(c, 0x65febfu); return;
}
__attribute__((noinline)) void fn_0065febf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0065febf MOV ECX,dword ptr [EDI] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0065fec1 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0065fec3 MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x65fecau; recomp_jump(c, 0x65feceu); return;  /* 0065feca JMP 0x65fece */
}
__attribute__((noinline)) void fn_0065fecc(X86 *RECOMP_CTX c) {
    {   /* 0065fecc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65feccu; recomp_jump(c, 0x65feceu); return;
}
__attribute__((noinline)) void fn_0065fece(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0065fece MOV EDX,dword ptr [EDI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0065fed1 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 0065fed4 MOV dword ptr [EDI + 0x4],EAX */
    c->eip = 0x65fed4u; recomp_jump(c, 0x65fed7u); return;
}
__attribute__((noinline)) void fn_0065fed7(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[5]));  /* 0065fed7 MOV dword ptr [EDI],EBP */
    c->eip = 0x65fed7u; recomp_jump(c, 0x65fed9u); return;
}
__attribute__((noinline)) void fn_0065fed9(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0065fed9 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0065fedc TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0065fede MOV ESI,dword ptr [ESP + 0x14] */
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0065fee2 MOV EBP,dword ptr [ESP + 0x10] */
    if (!c->eflags_zf) { c->eip = 0x65fee6u; recomp_jump(c, 0x65fe31u); return; }  /* 0065fee6 JNE 0x65fe31 */
    c->eip = 0x65fee6u; recomp_jump(c, 0x65feecu); return;
}
__attribute__((noinline)) void fn_0065feec(X86 *RECOMP_CTX c) {
    {   /* 0065feec INC EBP */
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
    {   /* 0065feed CMP EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0065fef0 MOV dword ptr [ESP + 0x10],EBP */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x65fef4u; recomp_jump(c, 0x65fe05u); return; }  /* 0065fef4 JL 0x65fe05 */
    c->eip = 0x65fef4u; recomp_jump(c, 0x65fefau); return;
}
__attribute__((noinline)) void fn_0065fefa(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x20u))) & 0xffu);  /* 0065fefa MOV AL,byte ptr [ESP + 0x20] */
    {   /* 0065fefe TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ff00u; recomp_jump(c, 0x65ff17u); return; }  /* 0065ff00 JE 0x65ff17 */
    c->eip = 0x65ff00u; recomp_jump(c, 0x65ff02u); return;
}
__attribute__((noinline)) void fn_0065ff02(X86 *RECOMP_CTX c) {
    {   /* 0065ff02 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065ff03 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ff08u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x65ff03u; recomp_jump(c, 0x65ff08u); return;
}
__attribute__((noinline)) void fn_0065ff08(X86 *RECOMP_CTX c) {
    {   /* 0065ff08 ADD ESP,0x4 */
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
    {   /* 0065ff0b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065ff0c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065ff0d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065ff0e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065ff10 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0065ff11 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0065ff14 RET 0x8 */
}
__attribute__((noinline)) void fn_0065ff17(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0065ff17 MOV EAX,EDI */
    {   /* 0065ff19 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065ff1a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065ff1b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065ff1c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0065ff1d ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0065ff20 RET 0x8 */
}
__attribute__((noinline)) void fn_0065ff80(X86 *RECOMP_CTX c) {
    {   /* 0065ff80 SUB ESP,0xc */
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
    {   /* 0065ff83 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065ff84 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065ff85 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065ff86 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065ff87 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065ff89 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0065ff8b MOV ESI,ECX */
    {   /* 0065ff8d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0065ff8f MOV dword ptr [ESP + 0x18],ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0065ff93 MOV dword ptr [ESP + 0x14],EDI */
    c->eip = 0x65ff93u; recomp_jump(c, 0x65ff97u); return;
}
__attribute__((noinline)) void fn_0065ff97(X86 *RECOMP_CTX c) {
    {   /* 0065ff97 CMP EDI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x65ff99u; recomp_jump(c, 0x65ffa0u); return; }  /* 0065ff99 JNE 0x65ffa0 */
    c->eip = 0x65ff99u; recomp_jump(c, 0x65ff9bu); return;
}
__attribute__((noinline)) void fn_0065ff9b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x68u);  /* 0065ff9b LEA ECX,dword ptr [ESI + 0x68] */
    c->eip = 0x65ff9eu; recomp_jump(c, 0x65ffbfu); return;  /* 0065ff9e JMP 0x65ffbf */
}
__attribute__((noinline)) void fn_0065ffa0(X86 *RECOMP_CTX c) {
    {   /* 0065ffa0 CMP EDI,0x1 */
        uint32_t a_ = c->r[7], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65ffa3u; recomp_jump(c, 0x65ffa9u); return; }  /* 0065ffa3 JNE 0x65ffa9 */
    c->eip = 0x65ffa3u; recomp_jump(c, 0x65ffa5u); return;
}
__attribute__((noinline)) void fn_0065ffa5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065ffa5 MOV ECX,ESI */
    c->eip = 0x65ffa7u; recomp_jump(c, 0x65ffbfu); return;  /* 0065ffa7 JMP 0x65ffbf */
}
__attribute__((noinline)) void fn_0065ffa9(X86 *RECOMP_CTX c) {
    {   /* 0065ffa9 CMP EDI,0x2 */
        uint32_t a_ = c->r[7], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65ffacu; recomp_jump(c, 0x65ffb3u); return; }  /* 0065ffac JNE 0x65ffb3 */
    c->eip = 0x65ffacu; recomp_jump(c, 0x65ffaeu); return;
}
__attribute__((noinline)) void fn_0065ffae(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0xcu);  /* 0065ffae LEA ECX,dword ptr [ESI + 0xc] */
    c->eip = 0x65ffb1u; recomp_jump(c, 0x65ffbfu); return;  /* 0065ffb1 JMP 0x65ffbf */
}
__attribute__((noinline)) void fn_0065ffb3(X86 *RECOMP_CTX c) {
    {   /* 0065ffb3 CMP EDI,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x65ffb6u; recomp_jump(c, 0x6601a1u); return; }  /* 0065ffb6 JNE 0x6601a1 */
    c->eip = 0x65ffb6u; recomp_jump(c, 0x65ffbcu); return;
}
__attribute__((noinline)) void fn_0065ffbc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x18u);  /* 0065ffbc LEA ECX,dword ptr [ESI + 0x18] */
    c->eip = 0x65ffbcu; recomp_jump(c, 0x65ffbfu); return;
}
__attribute__((noinline)) void fn_0065ffbf(X86 *RECOMP_CTX c) {
    {   /* 0065ffbf CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ffc4u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65ffbfu; recomp_jump(c, 0x65ffc4u); return;
}
__attribute__((noinline)) void fn_0065ffc4(X86 *RECOMP_CTX c) {
    {   /* 0065ffc4 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0065ffc6 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x65ffcau; recomp_jump(c, 0x6601a1u); return; }  /* 0065ffca JE 0x6601a1 */
    c->eip = 0x65ffcau; recomp_jump(c, 0x65ffd0u); return;
}
__attribute__((noinline)) void fn_0065ffd0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0065ffd0 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32(c->r[0]);  /* 0065ffd4 MOV ESI,dword ptr [EAX] */
    {   /* 0065ffd6 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x65ffd8u; recomp_jump(c, 0x66019du); return; }  /* 0065ffd8 JE 0x66019d */
    c->eip = 0x65ffd8u; recomp_jump(c, 0x65ffdeu); return;
}
__attribute__((noinline)) void fn_0065ffde(X86 *RECOMP_CTX c) {
    {   /* 0065ffde CMP byte ptr [ESP + 0x28],BL */
        uint32_t ad_ = (c->r[4] + 0x28u);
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
    if (c->eflags_zf) { c->eip = 0x65ffe2u; recomp_jump(c, 0x65ffecu); return; }  /* 0065ffe2 JE 0x65ffec */
    c->eip = 0x65ffe2u; recomp_jump(c, 0x65ffe4u); return;
}
__attribute__((noinline)) void fn_0065ffe4(X86 *RECOMP_CTX c) {
    {   /* 0065ffe4 CMP EDI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x65ffe6u; recomp_jump(c, 0x66019du); return; }  /* 0065ffe6 JNE 0x66019d */
    c->eip = 0x65ffe6u; recomp_jump(c, 0x65ffecu); return;
}
__attribute__((noinline)) void fn_0065ffec(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0065ffec MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0065ffee MOV ECX,ESI */
    {   /* 0065fff0 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65fff6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65fff0u; recomp_jump(c, 0x65fff6u); return;
}
__attribute__((noinline)) void fn_0065fff6(X86 *RECOMP_CTX c) {
    {   /* 0065fff6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65fff8u; recomp_jump(c, 0x66018au); return; }  /* 0065fff8 JE 0x66018a */
    c->eip = 0x65fff8u; recomp_jump(c, 0x65fffeu); return;
}
__attribute__((noinline)) void fn_0065fffe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0065fffe MOV EAX,dword ptr [ESI] */
    {   /* 00660000 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00660002 MOV ECX,ESI */
    {   /* 00660004 CALL dword ptr [EAX + 0x334] */
        uint32_t t_ = rd32((c->r[0] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x66000au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x660004u; recomp_jump(c, 0x66000au); return;
}
bool unit_0065eded(X86* c, uint32_t va) {
    switch (va) {
    case 0x65eded: fn_0065eded(c); return true;
    case 0x65edf4: fn_0065edf4(c); return true;
    case 0x65edfb: fn_0065edfb(c); return true;
    case 0x65ee08: fn_0065ee08(c); return true;
    case 0x65ee0a: fn_0065ee0a(c); return true;
    case 0x65ee13: fn_0065ee13(c); return true;
    case 0x65ee15: fn_0065ee15(c); return true;
    case 0x65ee1c: fn_0065ee1c(c); return true;
    case 0x65ee24: fn_0065ee24(c); return true;
    case 0x65ee26: fn_0065ee26(c); return true;
    case 0x65ee30: fn_0065ee30(c); return true;
    case 0x65ee3c: fn_0065ee3c(c); return true;
    case 0x65ee47: fn_0065ee47(c); return true;
    case 0x65ee58: fn_0065ee58(c); return true;
    case 0x65ee63: fn_0065ee63(c); return true;
    case 0x65ee6f: fn_0065ee6f(c); return true;
    case 0x65ee77: fn_0065ee77(c); return true;
    case 0x65ee7e: fn_0065ee7e(c); return true;
    case 0x65ee8c: fn_0065ee8c(c); return true;
    case 0x65eea1: fn_0065eea1(c); return true;
    case 0x65eeb1: fn_0065eeb1(c); return true;
    case 0x65eeb3: fn_0065eeb3(c); return true;
    case 0x65eec4: fn_0065eec4(c); return true;
    case 0x65eecc: fn_0065eecc(c); return true;
    case 0x65eed6: fn_0065eed6(c); return true;
    case 0x65eedb: fn_0065eedb(c); return true;
    case 0x65eee2: fn_0065eee2(c); return true;
    case 0x65eee6: fn_0065eee6(c); return true;
    case 0x65eef1: fn_0065eef1(c); return true;
    case 0x65eef9: fn_0065eef9(c); return true;
    case 0x65ef08: fn_0065ef08(c); return true;
    case 0x65ef0f: fn_0065ef0f(c); return true;
    case 0x65ef1f: fn_0065ef1f(c); return true;
    case 0x65ef27: fn_0065ef27(c); return true;
    case 0x65ef32: fn_0065ef32(c); return true;
    case 0x65ef39: fn_0065ef39(c); return true;
    case 0x65ef3f: fn_0065ef3f(c); return true;
    case 0x65ef50: fn_0065ef50(c); return true;
    case 0x65ef54: fn_0065ef54(c); return true;
    case 0x65ef5c: fn_0065ef5c(c); return true;
    case 0x65ef60: fn_0065ef60(c); return true;
    case 0x65ef65: fn_0065ef65(c); return true;
    case 0x65ef66: fn_0065ef66(c); return true;
    case 0x65ef6d: fn_0065ef6d(c); return true;
    case 0x65ef77: fn_0065ef77(c); return true;
    case 0x65ef7b: fn_0065ef7b(c); return true;
    case 0x65ef80: fn_0065ef80(c); return true;
    case 0x65ef85: fn_0065ef85(c); return true;
    case 0x65ef8c: fn_0065ef8c(c); return true;
    case 0x65ef92: fn_0065ef92(c); return true;
    case 0x65ef94: fn_0065ef94(c); return true;
    case 0x65ef9e: fn_0065ef9e(c); return true;
    case 0x65efa0: fn_0065efa0(c); return true;
    case 0x65efa2: fn_0065efa2(c); return true;
    case 0x65efb0: fn_0065efb0(c); return true;
    case 0x65efb8: fn_0065efb8(c); return true;
    case 0x65efbf: fn_0065efbf(c); return true;
    case 0x65efc0: fn_0065efc0(c); return true;
    case 0x65efc4: fn_0065efc4(c); return true;
    case 0x65efcb: fn_0065efcb(c); return true;
    case 0x65efd1: fn_0065efd1(c); return true;
    case 0x65efe0: fn_0065efe0(c); return true;
    case 0x65eff0: fn_0065eff0(c); return true;
    case 0x65eff8: fn_0065eff8(c); return true;
    case 0x65f000: fn_0065f000(c); return true;
    case 0x65f008: fn_0065f008(c); return true;
    case 0x65f010: fn_0065f010(c); return true;
    case 0x65f016: fn_0065f016(c); return true;
    case 0x65f01a: fn_0065f01a(c); return true;
    case 0x65f01e: fn_0065f01e(c); return true;
    case 0x65f025: fn_0065f025(c); return true;
    case 0x65f02b: fn_0065f02b(c); return true;
    case 0x65f031: fn_0065f031(c); return true;
    case 0x65f040: fn_0065f040(c); return true;
    case 0x65f04f: fn_0065f04f(c); return true;
    case 0x65f050: fn_0065f050(c); return true;
    case 0x65f054: fn_0065f054(c); return true;
    case 0x65f05b: fn_0065f05b(c); return true;
    case 0x65f062: fn_0065f062(c); return true;
    case 0x65f069: fn_0065f069(c); return true;
    case 0x65f072: fn_0065f072(c); return true;
    case 0x65f080: fn_0065f080(c); return true;
    case 0x65f084: fn_0065f084(c); return true;
    case 0x65f088: fn_0065f088(c); return true;
    case 0x65f093: fn_0065f093(c); return true;
    case 0x65f097: fn_0065f097(c); return true;
    case 0x65f0a2: fn_0065f0a2(c); return true;
    case 0x65f0ad: fn_0065f0ad(c); return true;
    case 0x65f0b1: fn_0065f0b1(c); return true;
    case 0x65f0bd: fn_0065f0bd(c); return true;
    case 0x65f0c5: fn_0065f0c5(c); return true;
    case 0x65f0c7: fn_0065f0c7(c); return true;
    case 0x65f0d0: fn_0065f0d0(c); return true;
    case 0x65f0dc: fn_0065f0dc(c); return true;
    case 0x65f0e0: fn_0065f0e0(c); return true;
    case 0x65f0ea: fn_0065f0ea(c); return true;
    case 0x65f0f2: fn_0065f0f2(c); return true;
    case 0x65f0fa: fn_0065f0fa(c); return true;
    case 0x65f100: fn_0065f100(c); return true;
    case 0x65f107: fn_0065f107(c); return true;
    case 0x65f10f: fn_0065f10f(c); return true;
    case 0x65f113: fn_0065f113(c); return true;
    case 0x65f11a: fn_0065f11a(c); return true;
    case 0x65f127: fn_0065f127(c); return true;
    case 0x65f12d: fn_0065f12d(c); return true;
    case 0x65f133: fn_0065f133(c); return true;
    case 0x65f13a: fn_0065f13a(c); return true;
    case 0x65f13e: fn_0065f13e(c); return true;
    case 0x65f148: fn_0065f148(c); return true;
    case 0x65f14c: fn_0065f14c(c); return true;
    case 0x65f15b: fn_0065f15b(c); return true;
    case 0x65f15d: fn_0065f15d(c); return true;
    case 0x65f161: fn_0065f161(c); return true;
    case 0x65f16c: fn_0065f16c(c); return true;
    case 0x65f170: fn_0065f170(c); return true;
    case 0x65f179: fn_0065f179(c); return true;
    case 0x65f184: fn_0065f184(c); return true;
    case 0x65f187: fn_0065f187(c); return true;
    case 0x65f190: fn_0065f190(c); return true;
    case 0x65f1a1: fn_0065f1a1(c); return true;
    case 0x65f1a9: fn_0065f1a9(c); return true;
    case 0x65f1b8: fn_0065f1b8(c); return true;
    case 0x65f1c0: fn_0065f1c0(c); return true;
    case 0x65f1ca: fn_0065f1ca(c); return true;
    case 0x65f1dc: fn_0065f1dc(c); return true;
    case 0x65f1e0: fn_0065f1e0(c); return true;
    case 0x65f1ea: fn_0065f1ea(c); return true;
    case 0x65f1f0: fn_0065f1f0(c); return true;
    case 0x65f1f8: fn_0065f1f8(c); return true;
    case 0x65f202: fn_0065f202(c); return true;
    case 0x65f20c: fn_0065f20c(c); return true;
    case 0x65f20e: fn_0065f20e(c); return true;
    case 0x65f21c: fn_0065f21c(c); return true;
    case 0x65f226: fn_0065f226(c); return true;
    case 0x65f22d: fn_0065f22d(c); return true;
    case 0x65f237: fn_0065f237(c); return true;
    case 0x65f23b: fn_0065f23b(c); return true;
    case 0x65f242: fn_0065f242(c); return true;
    case 0x65f250: fn_0065f250(c); return true;
    case 0x65f255: fn_0065f255(c); return true;
    case 0x65f262: fn_0065f262(c); return true;
    case 0x65f269: fn_0065f269(c); return true;
    case 0x65f270: fn_0065f270(c); return true;
    case 0x65f275: fn_0065f275(c); return true;
    case 0x65f286: fn_0065f286(c); return true;
    case 0x65f291: fn_0065f291(c); return true;
    case 0x65f297: fn_0065f297(c); return true;
    case 0x65f29f: fn_0065f29f(c); return true;
    case 0x65f2a4: fn_0065f2a4(c); return true;
    case 0x65f2ac: fn_0065f2ac(c); return true;
    case 0x65f2b8: fn_0065f2b8(c); return true;
    case 0x65f2c0: fn_0065f2c0(c); return true;
    case 0x65f2c7: fn_0065f2c7(c); return true;
    case 0x65f2cf: fn_0065f2cf(c); return true;
    case 0x65f2d6: fn_0065f2d6(c); return true;
    case 0x65f2de: fn_0065f2de(c); return true;
    case 0x65f2e7: fn_0065f2e7(c); return true;
    case 0x65f2f3: fn_0065f2f3(c); return true;
    case 0x65f2fb: fn_0065f2fb(c); return true;
    case 0x65f306: fn_0065f306(c); return true;
    case 0x65f319: fn_0065f319(c); return true;
    case 0x65f32a: fn_0065f32a(c); return true;
    case 0x65f336: fn_0065f336(c); return true;
    case 0x65f33c: fn_0065f33c(c); return true;
    case 0x65f34c: fn_0065f34c(c); return true;
    case 0x65f358: fn_0065f358(c); return true;
    case 0x65f35e: fn_0065f35e(c); return true;
    case 0x65f372: fn_0065f372(c); return true;
    case 0x65f381: fn_0065f381(c); return true;
    case 0x65f391: fn_0065f391(c); return true;
    case 0x65f39b: fn_0065f39b(c); return true;
    case 0x65f3a1: fn_0065f3a1(c); return true;
    case 0x65f3a8: fn_0065f3a8(c); return true;
    case 0x65f3ac: fn_0065f3ac(c); return true;
    case 0x65f3b8: fn_0065f3b8(c); return true;
    case 0x65f3bf: fn_0065f3bf(c); return true;
    case 0x65f3c3: fn_0065f3c3(c); return true;
    case 0x65f3ca: fn_0065f3ca(c); return true;
    case 0x65f3d1: fn_0065f3d1(c); return true;
    case 0x65f3d3: fn_0065f3d3(c); return true;
    case 0x65f3da: fn_0065f3da(c); return true;
    case 0x65f3e7: fn_0065f3e7(c); return true;
    case 0x65f3ec: fn_0065f3ec(c); return true;
    case 0x65f3f2: fn_0065f3f2(c); return true;
    case 0x65f402: fn_0065f402(c); return true;
    case 0x65f40c: fn_0065f40c(c); return true;
    case 0x65f419: fn_0065f419(c); return true;
    case 0x65f42a: fn_0065f42a(c); return true;
    case 0x65f431: fn_0065f431(c); return true;
    case 0x65f43b: fn_0065f43b(c); return true;
    case 0x65f443: fn_0065f443(c); return true;
    case 0x65f44a: fn_0065f44a(c); return true;
    case 0x65f44f: fn_0065f44f(c); return true;
    case 0x65f460: fn_0065f460(c); return true;
    case 0x65f46b: fn_0065f46b(c); return true;
    case 0x65f472: fn_0065f472(c); return true;
    case 0x65f47c: fn_0065f47c(c); return true;
    case 0x65f480: fn_0065f480(c); return true;
    case 0x65f48f: fn_0065f48f(c); return true;
    case 0x65f49a: fn_0065f49a(c); return true;
    case 0x65f4a2: fn_0065f4a2(c); return true;
    case 0x65f4ac: fn_0065f4ac(c); return true;
    case 0x65f4bf: fn_0065f4bf(c); return true;
    case 0x65f4d0: fn_0065f4d0(c); return true;
    case 0x65f4d2: fn_0065f4d2(c); return true;
    case 0x65f4d8: fn_0065f4d8(c); return true;
    case 0x65f4e0: fn_0065f4e0(c); return true;
    case 0x65f4ea: fn_0065f4ea(c); return true;
    case 0x65f4ef: fn_0065f4ef(c); return true;
    case 0x65f4f9: fn_0065f4f9(c); return true;
    case 0x65f4fb: fn_0065f4fb(c); return true;
    case 0x65f502: fn_0065f502(c); return true;
    case 0x65f507: fn_0065f507(c); return true;
    case 0x65f519: fn_0065f519(c); return true;
    case 0x65f524: fn_0065f524(c); return true;
    case 0x65f526: fn_0065f526(c); return true;
    case 0x65f52e: fn_0065f52e(c); return true;
    case 0x65f52f: fn_0065f52f(c); return true;
    case 0x65f537: fn_0065f537(c); return true;
    case 0x65f53d: fn_0065f53d(c); return true;
    case 0x65f547: fn_0065f547(c); return true;
    case 0x65f54e: fn_0065f54e(c); return true;
    case 0x65f560: fn_0065f560(c); return true;
    case 0x65f56c: fn_0065f56c(c); return true;
    case 0x65f576: fn_0065f576(c); return true;
    case 0x65f590: fn_0065f590(c); return true;
    case 0x65f5a9: fn_0065f5a9(c); return true;
    case 0x65f5b0: fn_0065f5b0(c); return true;
    case 0x65f5b4: fn_0065f5b4(c); return true;
    case 0x65f5b9: fn_0065f5b9(c); return true;
    case 0x65f5be: fn_0065f5be(c); return true;
    case 0x65f5c2: fn_0065f5c2(c); return true;
    case 0x65f5ca: fn_0065f5ca(c); return true;
    case 0x65f5cd: fn_0065f5cd(c); return true;
    case 0x65f5d2: fn_0065f5d2(c); return true;
    case 0x65f5dc: fn_0065f5dc(c); return true;
    case 0x65f5e0: fn_0065f5e0(c); return true;
    case 0x65f5e5: fn_0065f5e5(c); return true;
    case 0x65f5ed: fn_0065f5ed(c); return true;
    case 0x65f5f7: fn_0065f5f7(c); return true;
    case 0x65f5ff: fn_0065f5ff(c); return true;
    case 0x65f605: fn_0065f605(c); return true;
    case 0x65f60c: fn_0065f60c(c); return true;
    case 0x65f619: fn_0065f619(c); return true;
    case 0x65f620: fn_0065f620(c); return true;
    case 0x65f624: fn_0065f624(c); return true;
    case 0x65f62b: fn_0065f62b(c); return true;
    case 0x65f634: fn_0065f634(c); return true;
    case 0x65f63a: fn_0065f63a(c); return true;
    case 0x65f63e: fn_0065f63e(c); return true;
    case 0x65f645: fn_0065f645(c); return true;
    case 0x65f64c: fn_0065f64c(c); return true;
    case 0x65f653: fn_0065f653(c); return true;
    case 0x65f655: fn_0065f655(c); return true;
    case 0x65f657: fn_0065f657(c); return true;
    case 0x65f65b: fn_0065f65b(c); return true;
    case 0x65f662: fn_0065f662(c); return true;
    case 0x65f669: fn_0065f669(c); return true;
    case 0x65f672: fn_0065f672(c); return true;
    case 0x65f674: fn_0065f674(c); return true;
    case 0x65f67d: fn_0065f67d(c); return true;
    case 0x65f67f: fn_0065f67f(c); return true;
    case 0x65f68e: fn_0065f68e(c); return true;
    case 0x65f6a0: fn_0065f6a0(c); return true;
    case 0x65f6b0: fn_0065f6b0(c); return true;
    case 0x65f6c2: fn_0065f6c2(c); return true;
    case 0x65f6d0: fn_0065f6d0(c); return true;
    case 0x65f6df: fn_0065f6df(c); return true;
    case 0x65f6e9: fn_0065f6e9(c); return true;
    case 0x65f6f0: fn_0065f6f0(c); return true;
    case 0x65f6f4: fn_0065f6f4(c); return true;
    case 0x65f6f9: fn_0065f6f9(c); return true;
    case 0x65f6fe: fn_0065f6fe(c); return true;
    case 0x65f700: fn_0065f700(c); return true;
    case 0x65f705: fn_0065f705(c); return true;
    case 0x65f70b: fn_0065f70b(c); return true;
    case 0x65f710: fn_0065f710(c); return true;
    case 0x65f717: fn_0065f717(c); return true;
    case 0x65f71c: fn_0065f71c(c); return true;
    case 0x65f726: fn_0065f726(c); return true;
    case 0x65f72a: fn_0065f72a(c); return true;
    case 0x65f730: fn_0065f730(c); return true;
    case 0x65f73b: fn_0065f73b(c); return true;
    case 0x65f73f: fn_0065f73f(c); return true;
    case 0x65f746: fn_0065f746(c); return true;
    case 0x65f751: fn_0065f751(c); return true;
    case 0x65f758: fn_0065f758(c); return true;
    case 0x65f75e: fn_0065f75e(c); return true;
    case 0x65f761: fn_0065f761(c); return true;
    case 0x65f762: fn_0065f762(c); return true;
    case 0x65f770: fn_0065f770(c); return true;
    case 0x65f783: fn_0065f783(c); return true;
    case 0x65f787: fn_0065f787(c); return true;
    case 0x65f78c: fn_0065f78c(c); return true;
    case 0x65f791: fn_0065f791(c); return true;
    case 0x65f795: fn_0065f795(c); return true;
    case 0x65f79d: fn_0065f79d(c); return true;
    case 0x65f7a0: fn_0065f7a0(c); return true;
    case 0x65f7a5: fn_0065f7a5(c); return true;
    case 0x65f7b1: fn_0065f7b1(c); return true;
    case 0x65f7bc: fn_0065f7bc(c); return true;
    case 0x65f7c5: fn_0065f7c5(c); return true;
    case 0x65f7d1: fn_0065f7d1(c); return true;
    case 0x65f7d5: fn_0065f7d5(c); return true;
    case 0x65f7d7: fn_0065f7d7(c); return true;
    case 0x65f7e1: fn_0065f7e1(c); return true;
    case 0x65f7ea: fn_0065f7ea(c); return true;
    case 0x65f7f2: fn_0065f7f2(c); return true;
    case 0x65f7f4: fn_0065f7f4(c); return true;
    case 0x65f7fb: fn_0065f7fb(c); return true;
    case 0x65f800: fn_0065f800(c); return true;
    case 0x65f807: fn_0065f807(c); return true;
    case 0x65f80b: fn_0065f80b(c); return true;
    case 0x65f810: fn_0065f810(c); return true;
    case 0x65f813: fn_0065f813(c); return true;
    case 0x65f81b: fn_0065f81b(c); return true;
    case 0x65f81f: fn_0065f81f(c); return true;
    case 0x65f82b: fn_0065f82b(c); return true;
    case 0x65f82f: fn_0065f82f(c); return true;
    case 0x65f836: fn_0065f836(c); return true;
    case 0x65f83b: fn_0065f83b(c); return true;
    case 0x65f847: fn_0065f847(c); return true;
    case 0x65f84b: fn_0065f84b(c); return true;
    case 0x65f857: fn_0065f857(c); return true;
    case 0x65f862: fn_0065f862(c); return true;
    case 0x65f866: fn_0065f866(c); return true;
    case 0x65f871: fn_0065f871(c); return true;
    case 0x65f87b: fn_0065f87b(c); return true;
    case 0x65f881: fn_0065f881(c); return true;
    case 0x65f892: fn_0065f892(c); return true;
    case 0x65f896: fn_0065f896(c); return true;
    case 0x65f89d: fn_0065f89d(c); return true;
    case 0x65f8a7: fn_0065f8a7(c); return true;
    case 0x65f8ab: fn_0065f8ab(c); return true;
    case 0x65f8ae: fn_0065f8ae(c); return true;
    case 0x65f8b9: fn_0065f8b9(c); return true;
    case 0x65f8c1: fn_0065f8c1(c); return true;
    case 0x65f8d4: fn_0065f8d4(c); return true;
    case 0x65f8e2: fn_0065f8e2(c); return true;
    case 0x65f8f0: fn_0065f8f0(c); return true;
    case 0x65f8fc: fn_0065f8fc(c); return true;
    case 0x65f902: fn_0065f902(c); return true;
    case 0x65f908: fn_0065f908(c); return true;
    case 0x65f90f: fn_0065f90f(c); return true;
    case 0x65f914: fn_0065f914(c); return true;
    case 0x65f918: fn_0065f918(c); return true;
    case 0x65f922: fn_0065f922(c); return true;
    case 0x65f926: fn_0065f926(c); return true;
    case 0x65f92c: fn_0065f92c(c); return true;
    case 0x65f933: fn_0065f933(c); return true;
    case 0x65f937: fn_0065f937(c); return true;
    case 0x65f941: fn_0065f941(c); return true;
    case 0x65f945: fn_0065f945(c); return true;
    case 0x65f949: fn_0065f949(c); return true;
    case 0x65f94b: fn_0065f94b(c); return true;
    case 0x65f952: fn_0065f952(c); return true;
    case 0x65f95b: fn_0065f95b(c); return true;
    case 0x65f970: fn_0065f970(c); return true;
    case 0x65f97c: fn_0065f97c(c); return true;
    case 0x65f982: fn_0065f982(c); return true;
    case 0x65f988: fn_0065f988(c); return true;
    case 0x65f98f: fn_0065f98f(c); return true;
    case 0x65f994: fn_0065f994(c); return true;
    case 0x65f998: fn_0065f998(c); return true;
    case 0x65f9a2: fn_0065f9a2(c); return true;
    case 0x65f9a6: fn_0065f9a6(c); return true;
    case 0x65f9ac: fn_0065f9ac(c); return true;
    case 0x65f9bf: fn_0065f9bf(c); return true;
    case 0x65f9c9: fn_0065f9c9(c); return true;
    case 0x65f9ce: fn_0065f9ce(c); return true;
    case 0x65f9d0: fn_0065f9d0(c); return true;
    case 0x65f9d7: fn_0065f9d7(c); return true;
    case 0x65f9e0: fn_0065f9e0(c); return true;
    case 0x65f9f0: fn_0065f9f0(c); return true;
    case 0x65f9fd: fn_0065f9fd(c); return true;
    case 0x65fa05: fn_0065fa05(c); return true;
    case 0x65fa06: fn_0065fa06(c); return true;
    case 0x65fa0d: fn_0065fa0d(c); return true;
    case 0x65fa12: fn_0065fa12(c); return true;
    case 0x65fa1c: fn_0065fa1c(c); return true;
    case 0x65fa20: fn_0065fa20(c); return true;
    case 0x65fa26: fn_0065fa26(c); return true;
    case 0x65fa30: fn_0065fa30(c); return true;
    case 0x65fa3e: fn_0065fa3e(c); return true;
    case 0x65fa48: fn_0065fa48(c); return true;
    case 0x65fa4c: fn_0065fa4c(c); return true;
    case 0x65fa58: fn_0065fa58(c); return true;
    case 0x65fa5c: fn_0065fa5c(c); return true;
    case 0x65fa63: fn_0065fa63(c); return true;
    case 0x65fa68: fn_0065fa68(c); return true;
    case 0x65fa6c: fn_0065fa6c(c); return true;
    case 0x65fa6d: fn_0065fa6d(c); return true;
    case 0x65fa71: fn_0065fa71(c); return true;
    case 0x65fa7b: fn_0065fa7b(c); return true;
    case 0x65fa85: fn_0065fa85(c); return true;
    case 0x65fa89: fn_0065fa89(c); return true;
    case 0x65fa95: fn_0065fa95(c); return true;
    case 0x65fa99: fn_0065fa99(c); return true;
    case 0x65faa2: fn_0065faa2(c); return true;
    case 0x65faa9: fn_0065faa9(c); return true;
    case 0x65fab2: fn_0065fab2(c); return true;
    case 0x65fab6: fn_0065fab6(c); return true;
    case 0x65fabb: fn_0065fabb(c); return true;
    case 0x65fac2: fn_0065fac2(c); return true;
    case 0x65fad0: fn_0065fad0(c); return true;
    case 0x65fae4: fn_0065fae4(c); return true;
    case 0x65faed: fn_0065faed(c); return true;
    case 0x65fafa: fn_0065fafa(c); return true;
    case 0x65fb00: fn_0065fb00(c); return true;
    case 0x65fb0b: fn_0065fb0b(c); return true;
    case 0x65fb16: fn_0065fb16(c); return true;
    case 0x65fb22: fn_0065fb22(c); return true;
    case 0x65fb32: fn_0065fb32(c); return true;
    case 0x65fb4b: fn_0065fb4b(c); return true;
    case 0x65fb53: fn_0065fb53(c); return true;
    case 0x65fb57: fn_0065fb57(c); return true;
    case 0x65fb5b: fn_0065fb5b(c); return true;
    case 0x65fb63: fn_0065fb63(c); return true;
    case 0x65fb67: fn_0065fb67(c); return true;
    case 0x65fb6c: fn_0065fb6c(c); return true;
    case 0x65fb70: fn_0065fb70(c); return true;
    case 0x65fb78: fn_0065fb78(c); return true;
    case 0x65fb7b: fn_0065fb7b(c); return true;
    case 0x65fb80: fn_0065fb80(c); return true;
    case 0x65fb86: fn_0065fb86(c); return true;
    case 0x65fb8e: fn_0065fb8e(c); return true;
    case 0x65fb90: fn_0065fb90(c); return true;
    case 0x65fb94: fn_0065fb94(c); return true;
    case 0x65fb9e: fn_0065fb9e(c); return true;
    case 0x65fba8: fn_0065fba8(c); return true;
    case 0x65fbac: fn_0065fbac(c); return true;
    case 0x65fbae: fn_0065fbae(c); return true;
    case 0x65fbc1: fn_0065fbc1(c); return true;
    case 0x65fbc8: fn_0065fbc8(c); return true;
    case 0x65fbd5: fn_0065fbd5(c); return true;
    case 0x65fbe3: fn_0065fbe3(c); return true;
    case 0x65fbeb: fn_0065fbeb(c); return true;
    case 0x65fbf2: fn_0065fbf2(c); return true;
    case 0x65fbfa: fn_0065fbfa(c); return true;
    case 0x65fbfe: fn_0065fbfe(c); return true;
    case 0x65fc05: fn_0065fc05(c); return true;
    case 0x65fc09: fn_0065fc09(c); return true;
    case 0x65fc0f: fn_0065fc0f(c); return true;
    case 0x65fc19: fn_0065fc19(c); return true;
    case 0x65fc1d: fn_0065fc1d(c); return true;
    case 0x65fc24: fn_0065fc24(c); return true;
    case 0x65fc28: fn_0065fc28(c); return true;
    case 0x65fc34: fn_0065fc34(c); return true;
    case 0x65fc39: fn_0065fc39(c); return true;
    case 0x65fc41: fn_0065fc41(c); return true;
    case 0x65fc4f: fn_0065fc4f(c); return true;
    case 0x65fc64: fn_0065fc64(c); return true;
    case 0x65fc81: fn_0065fc81(c); return true;
    case 0x65fc86: fn_0065fc86(c); return true;
    case 0x65fc8d: fn_0065fc8d(c); return true;
    case 0x65fc94: fn_0065fc94(c); return true;
    case 0x65fcaf: fn_0065fcaf(c); return true;
    case 0x65fcba: fn_0065fcba(c); return true;
    case 0x65fcc1: fn_0065fcc1(c); return true;
    case 0x65fccd: fn_0065fccd(c); return true;
    case 0x65fcd0: fn_0065fcd0(c); return true;
    case 0x65fcda: fn_0065fcda(c); return true;
    case 0x65fcdf: fn_0065fcdf(c); return true;
    case 0x65fce3: fn_0065fce3(c); return true;
    case 0x65fcea: fn_0065fcea(c); return true;
    case 0x65fcf3: fn_0065fcf3(c); return true;
    case 0x65fcf7: fn_0065fcf7(c); return true;
    case 0x65fcfe: fn_0065fcfe(c); return true;
    case 0x65fd02: fn_0065fd02(c); return true;
    case 0x65fd09: fn_0065fd09(c); return true;
    case 0x65fd12: fn_0065fd12(c); return true;
    case 0x65fd1a: fn_0065fd1a(c); return true;
    case 0x65fd24: fn_0065fd24(c); return true;
    case 0x65fd35: fn_0065fd35(c); return true;
    case 0x65fd3c: fn_0065fd3c(c); return true;
    case 0x65fd3e: fn_0065fd3e(c); return true;
    case 0x65fd5f: fn_0065fd5f(c); return true;
    case 0x65fd68: fn_0065fd68(c); return true;
    case 0x65fd6f: fn_0065fd6f(c); return true;
    case 0x65fd76: fn_0065fd76(c); return true;
    case 0x65fd83: fn_0065fd83(c); return true;
    case 0x65fd85: fn_0065fd85(c); return true;
    case 0x65fd8e: fn_0065fd8e(c); return true;
    case 0x65fd90: fn_0065fd90(c); return true;
    case 0x65fd94: fn_0065fd94(c); return true;
    case 0x65fd9c: fn_0065fd9c(c); return true;
    case 0x65fda2: fn_0065fda2(c); return true;
    case 0x65fdac: fn_0065fdac(c); return true;
    case 0x65fdb0: fn_0065fdb0(c); return true;
    case 0x65fdb2: fn_0065fdb2(c); return true;
    case 0x65fdc1: fn_0065fdc1(c); return true;
    case 0x65fdc3: fn_0065fdc3(c); return true;
    case 0x65fdd1: fn_0065fdd1(c); return true;
    case 0x65fddf: fn_0065fddf(c); return true;
    case 0x65fdf0: fn_0065fdf0(c); return true;
    case 0x65fe05: fn_0065fe05(c); return true;
    case 0x65fe09: fn_0065fe09(c); return true;
    case 0x65fe0e: fn_0065fe0e(c); return true;
    case 0x65fe13: fn_0065fe13(c); return true;
    case 0x65fe17: fn_0065fe17(c); return true;
    case 0x65fe1f: fn_0065fe1f(c); return true;
    case 0x65fe22: fn_0065fe22(c); return true;
    case 0x65fe27: fn_0065fe27(c); return true;
    case 0x65fe31: fn_0065fe31(c); return true;
    case 0x65fe3b: fn_0065fe3b(c); return true;
    case 0x65fe43: fn_0065fe43(c); return true;
    case 0x65fe4b: fn_0065fe4b(c); return true;
    case 0x65fe55: fn_0065fe55(c); return true;
    case 0x65fe5c: fn_0065fe5c(c); return true;
    case 0x65fe62: fn_0065fe62(c); return true;
    case 0x65fe68: fn_0065fe68(c); return true;
    case 0x65fe74: fn_0065fe74(c); return true;
    case 0x65fe78: fn_0065fe78(c); return true;
    case 0x65fe7c: fn_0065fe7c(c); return true;
    case 0x65fe83: fn_0065fe83(c); return true;
    case 0x65fe8a: fn_0065fe8a(c); return true;
    case 0x65fe91: fn_0065fe91(c); return true;
    case 0x65fe93: fn_0065fe93(c); return true;
    case 0x65fe95: fn_0065fe95(c); return true;
    case 0x65fe9d: fn_0065fe9d(c); return true;
    case 0x65feaa: fn_0065feaa(c); return true;
    case 0x65feac: fn_0065feac(c); return true;
    case 0x65feb1: fn_0065feb1(c); return true;
    case 0x65feb8: fn_0065feb8(c); return true;
    case 0x65febf: fn_0065febf(c); return true;
    case 0x65fecc: fn_0065fecc(c); return true;
    case 0x65fece: fn_0065fece(c); return true;
    case 0x65fed7: fn_0065fed7(c); return true;
    case 0x65fed9: fn_0065fed9(c); return true;
    case 0x65feec: fn_0065feec(c); return true;
    case 0x65fefa: fn_0065fefa(c); return true;
    case 0x65ff02: fn_0065ff02(c); return true;
    case 0x65ff08: fn_0065ff08(c); return true;
    case 0x65ff17: fn_0065ff17(c); return true;
    case 0x65ff80: fn_0065ff80(c); return true;
    case 0x65ff97: fn_0065ff97(c); return true;
    case 0x65ff9b: fn_0065ff9b(c); return true;
    case 0x65ffa0: fn_0065ffa0(c); return true;
    case 0x65ffa5: fn_0065ffa5(c); return true;
    case 0x65ffa9: fn_0065ffa9(c); return true;
    case 0x65ffae: fn_0065ffae(c); return true;
    case 0x65ffb3: fn_0065ffb3(c); return true;
    case 0x65ffbc: fn_0065ffbc(c); return true;
    case 0x65ffbf: fn_0065ffbf(c); return true;
    case 0x65ffc4: fn_0065ffc4(c); return true;
    case 0x65ffd0: fn_0065ffd0(c); return true;
    case 0x65ffde: fn_0065ffde(c); return true;
    case 0x65ffe4: fn_0065ffe4(c); return true;
    case 0x65ffec: fn_0065ffec(c); return true;
    case 0x65fff6: fn_0065fff6(c); return true;
    case 0x65fffe: fn_0065fffe(c); return true;
    default: return false;
    }
}
