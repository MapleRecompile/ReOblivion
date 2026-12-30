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
__attribute__((noinline)) void fn_00664910(X86 *RECOMP_CTX c) {
    {   /* 00664910 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664912u; recomp_jump(c, 0x66497bu); return; }  /* 00664912 JNE 0x66497b */
    c->eip = 0x664912u; recomp_jump(c, 0x664914u); return;
}
__attribute__((noinline)) void fn_00664914(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00664914 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 00664918 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0066491a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0066491b MOV ECX,ESI */
    {   /* 0066491d CALL 0x4d2150 */
        c->r[4] -= 4; wr32(c->r[4], 0x664922u);
        recomp_call(c, 0x4d2150u);
    }
    c->eip = 0x66491du; recomp_jump(c, 0x664922u); return;
}
__attribute__((noinline)) void fn_00664922(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32(0xadccb8u));  /* 00664922 FILD dword ptr [0xadccb8] */
    fxch(c, 1);  /* 00664928 FXCH ST0,ST1 */
    {   /* 0066492a FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0066492c FNSTSW AX */
    {   /* 0066492e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x664931u; recomp_jump(c, 0x664a34u); return; }  /* 00664931 JP 0x664a34 */
    c->eip = 0x664931u; recomp_jump(c, 0x664937u); return;
}
__attribute__((noinline)) void fn_00664937(X86 *RECOMP_CTX c) {
    {   /* 00664937 CMP dword ptr [EBP],0x0 */
        uint32_t ad_ = c->r[5];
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
    if (c->eflags_zf) { c->eip = 0x66493bu; recomp_jump(c, 0x664973u); return; }  /* 0066493b JE 0x664973 */
    c->eip = 0x66493bu; recomp_jump(c, 0x66493du); return;
}
__attribute__((noinline)) void fn_0066493d(X86 *RECOMP_CTX c) {
    {   /* 0066493d PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0066493f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x664944u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x66493fu; recomp_jump(c, 0x664944u); return;
}
__attribute__((noinline)) void fn_00664944(X86 *RECOMP_CTX c) {
    {   /* 00664944 ADD ESP,0x4 */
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
    {   /* 00664947 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664949u; recomp_jump(c, 0x664968u); return; }  /* 00664949 JE 0x664968 */
    c->eip = 0x664949u; recomp_jump(c, 0x66494bu); return;
}
__attribute__((noinline)) void fn_0066494b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0066494b MOV ECX,dword ptr [EBP] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0066494e MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 00664950 MOV dword ptr [EAX + 0x4],0x0 */
    c->r[2] = rd32((c->r[5] + 0x4u));  /* 00664957 MOV EDX,dword ptr [EBP + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0066495a MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 0066495d MOV dword ptr [EBP + 0x4],EAX */
    wr32(c->r[5], (uint32_t)(c->r[6]));  /* 00664960 MOV dword ptr [EBP],ESI */
    c->eip = 0x664963u; recomp_jump(c, 0x664a34u); return;  /* 00664963 JMP 0x664a34 */
}
__attribute__((noinline)) void fn_00664968(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x4u));  /* 00664968 MOV EDX,dword ptr [EBP + 0x4] */
    {   /* 0066496b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0066496d MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 00664970 MOV dword ptr [EBP + 0x4],EAX */
    c->eip = 0x664970u; recomp_jump(c, 0x664973u); return;
}
__attribute__((noinline)) void fn_00664973(X86 *RECOMP_CTX c) {
    wr32(c->r[5], (uint32_t)(c->r[6]));  /* 00664973 MOV dword ptr [EBP],ESI */
    c->eip = 0x664976u; recomp_jump(c, 0x664a34u); return;  /* 00664976 JMP 0x664a34 */
}
__attribute__((noinline)) void fn_0066497b(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x3cu));  /* 0066497b MOV EBP,dword ptr [ESP + 0x3c] */
    {   /* 0066497f TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664981u; recomp_jump(c, 0x664a30u); return; }  /* 00664981 JE 0x664a30 */
    c->eip = 0x664981u; recomp_jump(c, 0x664987u); return;
}
__attribute__((noinline)) void fn_00664987(X86 *RECOMP_CTX c) {
    c->eip = 0x664987u; recomp_jump(c, 0x664990u); return;  /* 00664987 JMP 0x664990 */
}
__attribute__((noinline)) void fn_00664990(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 00664990 MOV ECX,dword ptr [EBP] */
    {   /* 00664993 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664995u; recomp_jump(c, 0x664a30u); return; }  /* 00664995 JE 0x664a30 */
    c->eip = 0x664995u; recomp_jump(c, 0x66499bu); return;
}
__attribute__((noinline)) void fn_0066499b(X86 *RECOMP_CTX c) {
    {   /* 0066499b CALL 0x4cde00 */
        c->r[4] -= 4; wr32(c->r[4], 0x6649a0u);
        recomp_call(c, 0x4cde00u);
    }
    c->eip = 0x66499bu; recomp_jump(c, 0x6649a0u); return;
}
__attribute__((noinline)) void fn_006649a0(X86 *RECOMP_CTX c) {
    {   /* 006649a0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6649a2u; recomp_jump(c, 0x6649f6u); return; }  /* 006649a2 JE 0x6649f6 */
    c->eip = 0x6649a2u; recomp_jump(c, 0x6649a4u); return;
}
__attribute__((noinline)) void fn_006649a4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006649a4 MOV ECX,EAX */
    {   /* 006649a6 CALL 0x6756b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6649abu);
        recomp_call(c, 0x6756b0u);
    }
    c->eip = 0x6649a6u; recomp_jump(c, 0x6649abu); return;
}
__attribute__((noinline)) void fn_006649ab(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 006649ab MOV EDI,EAX */
    c->r[1] = c->r[7];  /* 006649ad MOV ECX,EDI */
    {   /* 006649af CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6649b4u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x6649afu; recomp_jump(c, 0x6649b4u); return;
}
__attribute__((noinline)) void fn_006649b4(X86 *RECOMP_CTX c) {
    {   /* 006649b4 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6649b6u; recomp_jump(c, 0x6649dbu); return; }  /* 006649b6 JE 0x6649db */
    c->eip = 0x6649b6u; recomp_jump(c, 0x6649b8u); return;
}
__attribute__((noinline)) void fn_006649b8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 006649b8 MOV ECX,EDI */
    {   /* 006649ba CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6649bfu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x6649bau; recomp_jump(c, 0x6649bfu); return;
}
__attribute__((noinline)) void fn_006649bf(X86 *RECOMP_CTX c) {
    {   /* 006649bf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6649c1u; recomp_jump(c, 0x6649f6u); return; }  /* 006649c1 JNE 0x6649f6 */
    c->eip = 0x6649c1u; recomp_jump(c, 0x6649c3u); return;
}
__attribute__((noinline)) void fn_006649c3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 006649c3 MOV ECX,EDI */
    {   /* 006649c5 CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6649cau);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x6649c5u; recomp_jump(c, 0x6649cau); return;
}
__attribute__((noinline)) void fn_006649ca(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006649ca MOV ECX,ESI */
    c->r[3] = c->r[0];  /* 006649cc MOV EBX,EAX */
    {   /* 006649ce CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6649d3u);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x6649ceu; recomp_jump(c, 0x6649d3u); return;
}
__attribute__((noinline)) void fn_006649d3(X86 *RECOMP_CTX c) {
    {   /* 006649d3 CMP EBX,EAX */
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
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006649d5 MOV EBX,dword ptr [ESP + 0x20] */
    if (!c->eflags_zf) { c->eip = 0x6649d9u; recomp_jump(c, 0x6649f6u); return; }  /* 006649d9 JNE 0x6649f6 */
    c->eip = 0x6649d9u; recomp_jump(c, 0x6649dbu); return;
}
__attribute__((noinline)) void fn_006649db(X86 *RECOMP_CTX c) {
    {   /* 006649db PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006649dd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006649de MOV ECX,ESI */
    {   /* 006649e0 CALL 0x4d2150 */
        c->r[4] -= 4; wr32(c->r[4], 0x6649e5u);
        recomp_call(c, 0x4d2150u);
    }
    c->eip = 0x6649e0u; recomp_jump(c, 0x6649e5u); return;
}
__attribute__((noinline)) void fn_006649e5(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32(0xadccb8u));  /* 006649e5 FILD dword ptr [0xadccb8] */
    fxch(c, 1);  /* 006649eb FXCH ST0,ST1 */
    {   /* 006649ed FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006649ef FNSTSW AX */
    {   /* 006649f1 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6649f4u; recomp_jump(c, 0x6649ffu); return; }  /* 006649f4 JNP 0x6649ff */
    c->eip = 0x6649f4u; recomp_jump(c, 0x6649f6u); return;
}
__attribute__((noinline)) void fn_006649f6(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 006649f6 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 006649f9 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6649fbu; recomp_jump(c, 0x664990u); return; }  /* 006649fb JNE 0x664990 */
    c->eip = 0x6649fbu; recomp_jump(c, 0x6649fdu); return;
}
__attribute__((noinline)) void fn_006649fd(X86 *RECOMP_CTX c) {
    c->eip = 0x6649fdu; recomp_jump(c, 0x664a30u); return;  /* 006649fd JMP 0x664a30 */
}
__attribute__((noinline)) void fn_006649ff(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 006649ff MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 00664a03 CMP dword ptr [EDI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x664a06u; recomp_jump(c, 0x664a2eu); return; }  /* 00664a06 JE 0x664a2e */
    c->eip = 0x664a06u; recomp_jump(c, 0x664a08u); return;
}
__attribute__((noinline)) void fn_00664a08(X86 *RECOMP_CTX c) {
    {   /* 00664a08 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664a0a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x664a0fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x664a0au; recomp_jump(c, 0x664a0fu); return;
}
__attribute__((noinline)) void fn_00664a0f(X86 *RECOMP_CTX c) {
    {   /* 00664a0f ADD ESP,0x4 */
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
    {   /* 00664a12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664a14u; recomp_jump(c, 0x664a23u); return; }  /* 00664a14 JE 0x664a23 */
    c->eip = 0x664a14u; recomp_jump(c, 0x664a16u); return;
}
__attribute__((noinline)) void fn_00664a16(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 00664a16 MOV ECX,dword ptr [EDI] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00664a18 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 00664a1a MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x664a21u; recomp_jump(c, 0x664a25u); return;  /* 00664a21 JMP 0x664a25 */
}
__attribute__((noinline)) void fn_00664a23(X86 *RECOMP_CTX c) {
    {   /* 00664a23 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x664a23u; recomp_jump(c, 0x664a25u); return;
}
__attribute__((noinline)) void fn_00664a25(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 00664a25 MOV EDX,dword ptr [EDI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00664a28 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 00664a2b MOV dword ptr [EDI + 0x4],EAX */
    c->eip = 0x664a2bu; recomp_jump(c, 0x664a2eu); return;
}
__attribute__((noinline)) void fn_00664a2e(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 00664a2e MOV dword ptr [EDI],ESI */
    c->eip = 0x664a2eu; recomp_jump(c, 0x664a30u); return;
}
__attribute__((noinline)) void fn_00664a30(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 00664a30 MOV EBP,dword ptr [ESP + 0x14] */
    c->eip = 0x664a30u; recomp_jump(c, 0x664a34u); return;
}
__attribute__((noinline)) void fn_00664a34(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 00664a34 MOV EDI,dword ptr [ESP + 0x24] */
    {   /* 00664a38 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664a3au; recomp_jump(c, 0x664a61u); return; }  /* 00664a3a JE 0x664a61 */
    c->eip = 0x664a3au; recomp_jump(c, 0x664a3cu); return;
}
__attribute__((noinline)) void fn_00664a3c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 00664a3c MOV ECX,dword ptr [EDI] */
    {   /* 00664a3e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664a40u; recomp_jump(c, 0x664a61u); return; }  /* 00664a40 JE 0x664a61 */
    c->eip = 0x664a40u; recomp_jump(c, 0x664a42u); return;
}
__attribute__((noinline)) void fn_00664a42(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 00664a42 MOV EAX,dword ptr [ECX] */
    {   /* 00664a44 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664a46 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x664a4cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664a46u; recomp_jump(c, 0x664a4cu); return;
}
__attribute__((noinline)) void fn_00664a4c(X86 *RECOMP_CTX c) {
    {   /* 00664a4c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664a4eu; recomp_jump(c, 0x664a52u); return; }  /* 00664a4e JE 0x664a52 */
    c->eip = 0x664a4eu; recomp_jump(c, 0x664a50u); return;
}
__attribute__((noinline)) void fn_00664a50(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 00664a50 MOV ESI,dword ptr [EDI] */
    c->eip = 0x664a50u; recomp_jump(c, 0x664a52u); return;
}
__attribute__((noinline)) void fn_00664a52(X86 *RECOMP_CTX c) {
    {   /* 00664a52 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 00664a54 MOV ECX,dword ptr [EDI + 0x4] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 00664a57 MOV dword ptr [ESP + 0x24],ECX */
    if (!c->eflags_zf) { c->eip = 0x664a5bu; recomp_jump(c, 0x664861u); return; }  /* 00664a5b JNE 0x664861 */
    c->eip = 0x664a5bu; recomp_jump(c, 0x664a61u); return;
}
__attribute__((noinline)) void fn_00664a61(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x30u));  /* 00664a61 MOV EBX,dword ptr [ESP + 0x30] */
    c->eip = 0x664a61u; recomp_jump(c, 0x664a65u); return;
}
__attribute__((noinline)) void fn_00664a65(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00664a65 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00664a69 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 00664a6b MOV ESI,dword ptr [ESP + 0x18] */
    if (!c->eflags_zf) { c->eip = 0x664a6fu; recomp_jump(c, 0x66482cu); return; }  /* 00664a6f JNE 0x66482c */
    c->eip = 0x664a6fu; recomp_jump(c, 0x664a75u); return;
}
__attribute__((noinline)) void fn_00664a75(X86 *RECOMP_CTX c) {
    {   /* 00664a75 INC ESI */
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
    {   /* 00664a76 CMP ESI,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 00664a79 MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x664a7du; recomp_jump(c, 0x6647f3u); return; }  /* 00664a7d JL 0x6647f3 */
    c->eip = 0x664a7du; recomp_jump(c, 0x664a83u); return;
}
__attribute__((noinline)) void fn_00664a83(X86 *RECOMP_CTX c) {
    {   /* 00664a83 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664a85u; recomp_jump(c, 0x664a93u); return; }  /* 00664a85 JE 0x664a93 */
    c->eip = 0x664a85u; recomp_jump(c, 0x664a87u); return;
}
__attribute__((noinline)) void fn_00664a87(X86 *RECOMP_CTX c) {
    {   /* 00664a87 PUSH 0x65e270 */
        uint32_t v_ = 0x65e270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00664a8c MOV ECX,EBP */
    {   /* 00664a8e CALL 0x4e4c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x664a93u);
        recomp_call(c, 0x4e4c90u);
    }
    c->eip = 0x664a8eu; recomp_jump(c, 0x664a93u); return;
}
__attribute__((noinline)) void fn_00664a93(X86 *RECOMP_CTX c) {
    {   /* 00664a93 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00664a94 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 00664a95 MOV EAX,EBP */
    {   /* 00664a97 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00664a98 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00664a99 ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00664a9c RET 0x8 */
}
__attribute__((noinline)) void fn_00664aa0(X86 *RECOMP_CTX c) {
    {   /* 00664aa0 SUB ESP,0x18 */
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
    c->r[0] = rd32((c->r[1] + 0x44u));  /* 00664aa3 MOV EAX,dword ptr [ECX + 0x44] */
    {   /* 00664aa6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664aa8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664aa9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664aaa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[1] + 0x40u);  /* 00664aab LEA ESI,dword ptr [ECX + 0x40] */
    {   /* 00664aae PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 00664aaf MOV dword ptr [ESP + 0x20],ECX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00664ab3 MOV dword ptr [ESP + 0x10],0x0 */
    if (!c->eflags_zf) { c->eip = 0x664abbu; recomp_jump(c, 0x664ad1u); return; }  /* 00664abb JNE 0x664ad1 */
    c->eip = 0x664abbu; recomp_jump(c, 0x664abdu); return;
}
__attribute__((noinline)) void fn_00664abd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00664abd MOV EAX,dword ptr [ESI] */
    {   /* 00664abf XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664ac1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x1u));  /* 00664ac3 MOV dword ptr [ESP + 0x10],0x1 */
    if (!c->eflags_zf) { c->eip = 0x664acbu; recomp_jump(c, 0x664ad5u); return; }  /* 00664acb JNE 0x664ad5 */
    c->eip = 0x664acbu; recomp_jump(c, 0x664acdu); return;
}
__attribute__((noinline)) void fn_00664acd(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00664acd MOV BL,0x1 */
    c->eip = 0x664acfu; recomp_jump(c, 0x664ad7u); return;  /* 00664acf JMP 0x664ad7 */
}
__attribute__((noinline)) void fn_00664ad1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 00664ad1 MOV EDI,dword ptr [ESP + 0x2c] */
    c->eip = 0x664ad1u; recomp_jump(c, 0x664ad5u); return;
}
__attribute__((noinline)) void fn_00664ad5(X86 *RECOMP_CTX c) {
    {   /* 00664ad5 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x664ad5u; recomp_jump(c, 0x664ad7u); return;
}
__attribute__((noinline)) void fn_00664ad7(X86 *RECOMP_CTX c) {
    {   /* 00664ad7 TEST byte ptr [ESP + 0x10],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x10u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664adcu; recomp_jump(c, 0x664b03u); return; }  /* 00664adc JE 0x664b03 */
    c->eip = 0x664adcu; recomp_jump(c, 0x664adeu); return;
}
__attribute__((noinline)) void fn_00664ade(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00664ade MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00664ae2 AND ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] & 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664ae5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00664ae7 MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x664aebu; recomp_jump(c, 0x664b03u); return; }  /* 00664aeb JE 0x664b03 */
    c->eip = 0x664aebu; recomp_jump(c, 0x664aedu); return;
}
__attribute__((noinline)) void fn_00664aed(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00664aed LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00664af0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664af1 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x664af7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664af1u; recomp_jump(c, 0x664af7u); return;
}
__attribute__((noinline)) void fn_00664af7(X86 *RECOMP_CTX c) {
    {   /* 00664af7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664af9u; recomp_jump(c, 0x664b03u); return; }  /* 00664af9 JNE 0x664b03 */
    c->eip = 0x664af9u; recomp_jump(c, 0x664afbu); return;
}
__attribute__((noinline)) void fn_00664afb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00664afb MOV EDX,dword ptr [EDI] */
    {   /* 00664afd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00664aff MOV ECX,EDI */
    {   /* 00664b01 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x664b03u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664b01u; recomp_jump(c, 0x664b03u); return;
}
__attribute__((noinline)) void fn_00664b03(X86 *RECOMP_CTX c) {
    {   /* 00664b03 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664b05u; recomp_jump(c, 0x664bf3u); return; }  /* 00664b05 JNE 0x664bf3 */
    c->eip = 0x664b05u; recomp_jump(c, 0x664b0bu); return;
}
__attribute__((noinline)) void fn_00664b0b(X86 *RECOMP_CTX c) {
    {   /* 00664b0b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 00664b0d MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x664b15u; recomp_jump(c, 0x664bf3u); return; }  /* 00664b15 JE 0x664bf3 */
    c->eip = 0x664b15u; recomp_jump(c, 0x664b1bu); return;
}
__attribute__((noinline)) void fn_00664b1b(X86 *RECOMP_CTX c) {
    c->eip = 0x664b1bu; recomp_jump(c, 0x664b20u); return;  /* 00664b1b JMP 0x664b20 */
}
__attribute__((noinline)) void fn_00664b20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00664b20 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 00664b23 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664b25u; recomp_jump(c, 0x664b42u); return; }  /* 00664b25 JNE 0x664b42 */
    c->eip = 0x664b25u; recomp_jump(c, 0x664b27u); return;
}
__attribute__((noinline)) void fn_00664b27(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00664b27 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32(c->r[6]);  /* 00664b2b MOV EAX,dword ptr [ESI] */
    {   /* 00664b2d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664b2f OR ECX,0x2 */
        uint32_t r_ = (c->r[1] | 0x2u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664b32 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 00664b34 MOV dword ptr [ESP + 0x18],EDI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00664b38 MOV dword ptr [ESP + 0x10],ECX */
    if (!c->eflags_zf) { c->eip = 0x664b3cu; recomp_jump(c, 0x664b46u); return; }  /* 00664b3c JNE 0x664b46 */
    c->eip = 0x664b3cu; recomp_jump(c, 0x664b3eu); return;
}
__attribute__((noinline)) void fn_00664b3e(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00664b3e MOV BL,0x1 */
    c->eip = 0x664b40u; recomp_jump(c, 0x664b48u); return;  /* 00664b40 JMP 0x664b48 */
}
__attribute__((noinline)) void fn_00664b42(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 00664b42 MOV EDI,dword ptr [ESP + 0x18] */
    c->eip = 0x664b42u; recomp_jump(c, 0x664b46u); return;
}
__attribute__((noinline)) void fn_00664b46(X86 *RECOMP_CTX c) {
    {   /* 00664b46 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x664b46u; recomp_jump(c, 0x664b48u); return;
}
__attribute__((noinline)) void fn_00664b48(X86 *RECOMP_CTX c) {
    {   /* 00664b48 TEST byte ptr [ESP + 0x10],0x2 */
        uint32_t r_ = (rd8((c->r[4] + 0x10u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664b4du; recomp_jump(c, 0x664b74u); return; }  /* 00664b4d JE 0x664b74 */
    c->eip = 0x664b4du; recomp_jump(c, 0x664b4fu); return;
}
__attribute__((noinline)) void fn_00664b4f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00664b4f MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00664b53 AND ECX,0xfffffffd */
        uint32_t r_ = (c->r[1] & 0xfffffffdu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664b56 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00664b58 MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x664b5cu; recomp_jump(c, 0x664b74u); return; }  /* 00664b5c JE 0x664b74 */
    c->eip = 0x664b5cu; recomp_jump(c, 0x664b5eu); return;
}
__attribute__((noinline)) void fn_00664b5e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00664b5e LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00664b61 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664b62 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x664b68u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664b62u; recomp_jump(c, 0x664b68u); return;
}
__attribute__((noinline)) void fn_00664b68(X86 *RECOMP_CTX c) {
    {   /* 00664b68 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664b6au; recomp_jump(c, 0x664b74u); return; }  /* 00664b6a JNE 0x664b74 */
    c->eip = 0x664b6au; recomp_jump(c, 0x664b6cu); return;
}
__attribute__((noinline)) void fn_00664b6c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00664b6c MOV EDX,dword ptr [EDI] */
    {   /* 00664b6e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00664b70 MOV ECX,EDI */
    {   /* 00664b72 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x664b74u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664b72u; recomp_jump(c, 0x664b74u); return;
}
__attribute__((noinline)) void fn_00664b74(X86 *RECOMP_CTX c) {
    {   /* 00664b74 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664b76u; recomp_jump(c, 0x664bf3u); return; }  /* 00664b76 JNE 0x664bf3 */
    c->eip = 0x664b76u; recomp_jump(c, 0x664b78u); return;
}
__attribute__((noinline)) void fn_00664b78(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 00664b78 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 00664b7c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00664b7d MOV ECX,ESI */
    {   /* 00664b7f CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x664b84u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x664b7fu; recomp_jump(c, 0x664b84u); return;
}
__attribute__((noinline)) void fn_00664b84(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 00664b84 MOV EDI,dword ptr [EAX] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00664b86 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00664b8a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664b8cu; recomp_jump(c, 0x664babu); return; }  /* 00664b8c JE 0x664bab */
    c->eip = 0x664b8cu; recomp_jump(c, 0x664b8eu); return;
}
__attribute__((noinline)) void fn_00664b8e(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 00664b8e MOV EBP,EAX */
    {   /* 00664b90 ADD EAX,0x4 */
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
    {   /* 00664b93 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664b94 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x664b9au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664b94u; recomp_jump(c, 0x664b9au); return;
}
__attribute__((noinline)) void fn_00664b9a(X86 *RECOMP_CTX c) {
    {   /* 00664b9a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664b9cu; recomp_jump(c, 0x664babu); return; }  /* 00664b9c JNE 0x664bab */
    c->eip = 0x664b9cu; recomp_jump(c, 0x664b9eu); return;
}
__attribute__((noinline)) void fn_00664b9e(X86 *RECOMP_CTX c) {
    {   /* 00664b9e TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664ba0u; recomp_jump(c, 0x664babu); return; }  /* 00664ba0 JE 0x664bab */
    c->eip = 0x664ba0u; recomp_jump(c, 0x664ba2u); return;
}
__attribute__((noinline)) void fn_00664ba2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00664ba2 MOV EDX,dword ptr [EBP] */
    {   /* 00664ba5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00664ba7 MOV ECX,EBP */
    {   /* 00664ba9 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x664babu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664ba9u; recomp_jump(c, 0x664babu); return;
}
__attribute__((noinline)) void fn_00664bab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00664bab MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 00664baf CMP dword ptr [EDI + 0xc],EAX */
        uint32_t ad_ = (c->r[7] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x664bb2u; recomp_jump(c, 0x664be4u); return; }  /* 00664bb2 JNE 0x664be4 */
    c->eip = 0x664bb2u; recomp_jump(c, 0x664bb4u); return;
}
__attribute__((noinline)) void fn_00664bb4(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 00664bb4 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 00664bb8 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664bbau; recomp_jump(c, 0x664bdbu); return; }  /* 00664bba JE 0x664bdb */
    c->eip = 0x664bbau; recomp_jump(c, 0x664bbcu); return;
}
__attribute__((noinline)) void fn_00664bbc(X86 *RECOMP_CTX c) {
    {   /* 00664bbc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[4];  /* 00664bbd MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 00664bbf MOV dword ptr [EAX],EDI */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 00664bc1 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 00664bc5 ADD EDI,0x4 */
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
    {   /* 00664bc8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664bc9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x664bcfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664bc9u; recomp_jump(c, 0x664bcfu); return;
}
__attribute__((noinline)) void fn_00664bcf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00664bcf MOV ECX,EBX */
    {   /* 00664bd1 CALL 0x664480 */
        c->r[4] -= 4; wr32(c->r[4], 0x664bd6u);
        recomp_call(c, 0x664480u);
    }
    c->eip = 0x664bd1u; recomp_jump(c, 0x664bd6u); return;
}
__attribute__((noinline)) void fn_00664bd6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 00664bd6 MOV ESI,dword ptr [EBX + 0x4] */
    c->eip = 0x664bd9u; recomp_jump(c, 0x664bebu); return;  /* 00664bd9 JMP 0x664beb */
}
__attribute__((noinline)) void fn_00664bdb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00664bdb MOV ECX,ESI */
    {   /* 00664bdd CALL 0x736e10 */
        c->r[4] -= 4; wr32(c->r[4], 0x664be2u);
        recomp_call(c, 0x736e10u);
    }
    c->eip = 0x664bddu; recomp_jump(c, 0x664be2u); return;
}
__attribute__((noinline)) void fn_00664be2(X86 *RECOMP_CTX c) {
    c->eip = 0x664be2u; recomp_jump(c, 0x664bebu); return;  /* 00664be2 JMP 0x664beb */
}
__attribute__((noinline)) void fn_00664be4(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 00664be4 MOV dword ptr [ESP + 0x14],ESI */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 00664be8 MOV ESI,dword ptr [ESI + 0x4] */
    c->eip = 0x664be8u; recomp_jump(c, 0x664bebu); return;
}
__attribute__((noinline)) void fn_00664beb(X86 *RECOMP_CTX c) {
    {   /* 00664beb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664bedu; recomp_jump(c, 0x664b20u); return; }  /* 00664bed JNE 0x664b20 */
    c->eip = 0x664bedu; recomp_jump(c, 0x664bf3u); return;
}
__attribute__((noinline)) void fn_00664bf3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 00664bf3 MOV ESI,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[6] + 0x4cu));  /* 00664bf7 MOV ECX,dword ptr [ESI + 0x4c] */
    {   /* 00664bfa ADD ESI,0x48 */
        uint32_t a_ = c->r[6], b_ = 0x48u;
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
    {   /* 00664bfd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x4u;  /* 00664bff MOV EAX,0x4 */
    if (!c->eflags_zf) { c->eip = 0x664c04u; recomp_jump(c, 0x664c1cu); return; }  /* 00664c04 JNE 0x664c1c */
    c->eip = 0x664c04u; recomp_jump(c, 0x664c06u); return;
}
__attribute__((noinline)) void fn_00664c06(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00664c06 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32(c->r[6]);  /* 00664c0a MOV ECX,dword ptr [ESI] */
    {   /* 00664c0c OR EDX,EAX */
        uint32_t r_ = (c->r[2] | c->r[0]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664c0e XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664c10 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 00664c12 MOV dword ptr [ESP + 0x10],EDX */
    if (!c->eflags_zf) { c->eip = 0x664c16u; recomp_jump(c, 0x664c20u); return; }  /* 00664c16 JNE 0x664c20 */
    c->eip = 0x664c16u; recomp_jump(c, 0x664c18u); return;
}
__attribute__((noinline)) void fn_00664c18(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00664c18 MOV BL,0x1 */
    c->eip = 0x664c1au; recomp_jump(c, 0x664c22u); return;  /* 00664c1a JMP 0x664c22 */
}
__attribute__((noinline)) void fn_00664c1c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 00664c1c MOV EDI,dword ptr [ESP + 0x2c] */
    c->eip = 0x664c1cu; recomp_jump(c, 0x664c20u); return;
}
__attribute__((noinline)) void fn_00664c20(X86 *RECOMP_CTX c) {
    {   /* 00664c20 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x664c20u; recomp_jump(c, 0x664c22u); return;
}
__attribute__((noinline)) void fn_00664c22(X86 *RECOMP_CTX c) {
    {   /* 00664c22 TEST byte ptr [ESP + 0x10],AL */
        uint32_t r_ = (rd8((c->r[4] + 0x10u)) & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664c26u; recomp_jump(c, 0x664c4du); return; }  /* 00664c26 JE 0x664c4d */
    c->eip = 0x664c26u; recomp_jump(c, 0x664c28u); return;
}
__attribute__((noinline)) void fn_00664c28(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00664c28 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00664c2c AND ECX,0xfffffffb */
        uint32_t r_ = (c->r[1] & 0xfffffffbu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664c2f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00664c31 MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x664c35u; recomp_jump(c, 0x664c4du); return; }  /* 00664c35 JE 0x664c4d */
    c->eip = 0x664c35u; recomp_jump(c, 0x664c37u); return;
}
__attribute__((noinline)) void fn_00664c37(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 00664c37 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 00664c3a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664c3b CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x664c41u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664c3bu; recomp_jump(c, 0x664c41u); return;
}
__attribute__((noinline)) void fn_00664c41(X86 *RECOMP_CTX c) {
    {   /* 00664c41 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664c43u; recomp_jump(c, 0x664c4du); return; }  /* 00664c43 JNE 0x664c4d */
    c->eip = 0x664c43u; recomp_jump(c, 0x664c45u); return;
}
__attribute__((noinline)) void fn_00664c45(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00664c45 MOV EDX,dword ptr [EDI] */
    {   /* 00664c47 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00664c49 MOV ECX,EDI */
    {   /* 00664c4b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x664c4du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664c4bu; recomp_jump(c, 0x664c4du); return;
}
__attribute__((noinline)) void fn_00664c4d(X86 *RECOMP_CTX c) {
    {   /* 00664c4d TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664c4fu; recomp_jump(c, 0x664d38u); return; }  /* 00664c4f JNE 0x664d38 */
    c->eip = 0x664c4fu; recomp_jump(c, 0x664c55u); return;
}
__attribute__((noinline)) void fn_00664c55(X86 *RECOMP_CTX c) {
    {   /* 00664c55 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 00664c57 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x664c5fu; recomp_jump(c, 0x664d38u); return; }  /* 00664c5f JE 0x664d38 */
    c->eip = 0x664c5fu; recomp_jump(c, 0x664c65u); return;
}
__attribute__((noinline)) void fn_00664c65(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00664c65 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 00664c68 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664c6au; recomp_jump(c, 0x664c87u); return; }  /* 00664c6a JNE 0x664c87 */
    c->eip = 0x664c6au; recomp_jump(c, 0x664c6cu); return;
}
__attribute__((noinline)) void fn_00664c6c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00664c6c MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32(c->r[6]);  /* 00664c70 MOV EAX,dword ptr [ESI] */
    {   /* 00664c72 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664c74 OR ECX,0x8 */
        uint32_t r_ = (c->r[1] | 0x8u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664c77 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 00664c79 MOV dword ptr [ESP + 0x20],EDI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00664c7d MOV dword ptr [ESP + 0x10],ECX */
    if (!c->eflags_zf) { c->eip = 0x664c81u; recomp_jump(c, 0x664c8bu); return; }  /* 00664c81 JNE 0x664c8b */
    c->eip = 0x664c81u; recomp_jump(c, 0x664c83u); return;
}
__attribute__((noinline)) void fn_00664c83(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00664c83 MOV BL,0x1 */
    c->eip = 0x664c85u; recomp_jump(c, 0x664c8du); return;  /* 00664c85 JMP 0x664c8d */
}
__attribute__((noinline)) void fn_00664c87(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 00664c87 MOV EDI,dword ptr [ESP + 0x20] */
    c->eip = 0x664c87u; recomp_jump(c, 0x664c8bu); return;
}
__attribute__((noinline)) void fn_00664c8b(X86 *RECOMP_CTX c) {
    {   /* 00664c8b XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x664c8bu; recomp_jump(c, 0x664c8du); return;
}
__attribute__((noinline)) void fn_00664c8d(X86 *RECOMP_CTX c) {
    {   /* 00664c8d TEST byte ptr [ESP + 0x10],0x8 */
        uint32_t r_ = (rd8((c->r[4] + 0x10u)) & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664c92u; recomp_jump(c, 0x664cb9u); return; }  /* 00664c92 JE 0x664cb9 */
    c->eip = 0x664c92u; recomp_jump(c, 0x664c94u); return;
}
__attribute__((noinline)) void fn_00664c94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00664c94 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00664c98 AND ECX,0xfffffff7 */
        uint32_t r_ = (c->r[1] & 0xfffffff7u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664c9b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00664c9d MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x664ca1u; recomp_jump(c, 0x664cb9u); return; }  /* 00664ca1 JE 0x664cb9 */
    c->eip = 0x664ca1u; recomp_jump(c, 0x664ca3u); return;
}
__attribute__((noinline)) void fn_00664ca3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00664ca3 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00664ca6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664ca7 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x664cadu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664ca7u; recomp_jump(c, 0x664cadu); return;
}
__attribute__((noinline)) void fn_00664cad(X86 *RECOMP_CTX c) {
    {   /* 00664cad TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664cafu; recomp_jump(c, 0x664cb9u); return; }  /* 00664caf JNE 0x664cb9 */
    c->eip = 0x664cafu; recomp_jump(c, 0x664cb1u); return;
}
__attribute__((noinline)) void fn_00664cb1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00664cb1 MOV EDX,dword ptr [EDI] */
    {   /* 00664cb3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00664cb5 MOV ECX,EDI */
    {   /* 00664cb7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x664cb9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664cb7u; recomp_jump(c, 0x664cb9u); return;
}
__attribute__((noinline)) void fn_00664cb9(X86 *RECOMP_CTX c) {
    {   /* 00664cb9 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664cbbu; recomp_jump(c, 0x664d38u); return; }  /* 00664cbb JNE 0x664d38 */
    c->eip = 0x664cbbu; recomp_jump(c, 0x664cbdu); return;
}
__attribute__((noinline)) void fn_00664cbd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 00664cbd LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 00664cc1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00664cc2 MOV ECX,ESI */
    {   /* 00664cc4 CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x664cc9u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x664cc4u; recomp_jump(c, 0x664cc9u); return;
}
__attribute__((noinline)) void fn_00664cc9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 00664cc9 MOV EDI,dword ptr [EAX] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00664ccb MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00664ccf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664cd1u; recomp_jump(c, 0x664cf0u); return; }  /* 00664cd1 JE 0x664cf0 */
    c->eip = 0x664cd1u; recomp_jump(c, 0x664cd3u); return;
}
__attribute__((noinline)) void fn_00664cd3(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 00664cd3 MOV EBP,EAX */
    {   /* 00664cd5 ADD EAX,0x4 */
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
    {   /* 00664cd8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664cd9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x664cdfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664cd9u; recomp_jump(c, 0x664cdfu); return;
}
__attribute__((noinline)) void fn_00664cdf(X86 *RECOMP_CTX c) {
    {   /* 00664cdf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664ce1u; recomp_jump(c, 0x664cf0u); return; }  /* 00664ce1 JNE 0x664cf0 */
    c->eip = 0x664ce1u; recomp_jump(c, 0x664ce3u); return;
}
__attribute__((noinline)) void fn_00664ce3(X86 *RECOMP_CTX c) {
    {   /* 00664ce3 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664ce5u; recomp_jump(c, 0x664cf0u); return; }  /* 00664ce5 JE 0x664cf0 */
    c->eip = 0x664ce5u; recomp_jump(c, 0x664ce7u); return;
}
__attribute__((noinline)) void fn_00664ce7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00664ce7 MOV EDX,dword ptr [EBP] */
    {   /* 00664cea PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00664cec MOV ECX,EBP */
    {   /* 00664cee CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x664cf0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664ceeu; recomp_jump(c, 0x664cf0u); return;
}
__attribute__((noinline)) void fn_00664cf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00664cf0 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 00664cf4 CMP dword ptr [EDI + 0xc],EAX */
        uint32_t ad_ = (c->r[7] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x664cf7u; recomp_jump(c, 0x664d29u); return; }  /* 00664cf7 JNE 0x664d29 */
    c->eip = 0x664cf7u; recomp_jump(c, 0x664cf9u); return;
}
__attribute__((noinline)) void fn_00664cf9(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 00664cf9 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 00664cfd TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664cffu; recomp_jump(c, 0x664d20u); return; }  /* 00664cff JE 0x664d20 */
    c->eip = 0x664cffu; recomp_jump(c, 0x664d01u); return;
}
__attribute__((noinline)) void fn_00664d01(X86 *RECOMP_CTX c) {
    {   /* 00664d01 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[4];  /* 00664d02 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 00664d04 MOV dword ptr [EAX],EDI */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 00664d06 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 00664d0a ADD EDI,0x4 */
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
    {   /* 00664d0d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664d0e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x664d14u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664d0eu; recomp_jump(c, 0x664d14u); return;
}
__attribute__((noinline)) void fn_00664d14(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00664d14 MOV ECX,EBX */
    {   /* 00664d16 CALL 0x664480 */
        c->r[4] -= 4; wr32(c->r[4], 0x664d1bu);
        recomp_call(c, 0x664480u);
    }
    c->eip = 0x664d16u; recomp_jump(c, 0x664d1bu); return;
}
__attribute__((noinline)) void fn_00664d1b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 00664d1b MOV ESI,dword ptr [EBX + 0x4] */
    c->eip = 0x664d1eu; recomp_jump(c, 0x664d30u); return;  /* 00664d1e JMP 0x664d30 */
}
__attribute__((noinline)) void fn_00664d20(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00664d20 MOV ECX,ESI */
    {   /* 00664d22 CALL 0x736e10 */
        c->r[4] -= 4; wr32(c->r[4], 0x664d27u);
        recomp_call(c, 0x736e10u);
    }
    c->eip = 0x664d22u; recomp_jump(c, 0x664d27u); return;
}
__attribute__((noinline)) void fn_00664d27(X86 *RECOMP_CTX c) {
    c->eip = 0x664d27u; recomp_jump(c, 0x664d30u); return;  /* 00664d27 JMP 0x664d30 */
}
__attribute__((noinline)) void fn_00664d29(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 00664d29 MOV dword ptr [ESP + 0x14],ESI */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 00664d2d MOV ESI,dword ptr [ESI + 0x4] */
    c->eip = 0x664d2du; recomp_jump(c, 0x664d30u); return;
}
__attribute__((noinline)) void fn_00664d30(X86 *RECOMP_CTX c) {
    {   /* 00664d30 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664d32u; recomp_jump(c, 0x664c65u); return; }  /* 00664d32 JNE 0x664c65 */
    c->eip = 0x664d32u; recomp_jump(c, 0x664d38u); return;
}
__attribute__((noinline)) void fn_00664d38(X86 *RECOMP_CTX c) {
    {   /* 00664d38 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00664d39 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00664d3a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00664d3b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00664d3c ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00664d3f RET 0x4 */
}
__attribute__((noinline)) void fn_00664d50(X86 *RECOMP_CTX c) {
    {   /* 00664d50 SUB ESP,0x14 */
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
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00664d53 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00664d57 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664d59 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664d5a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664d5b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664d5c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00664d5d MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x664d65u; recomp_jump(c, 0x664eaau); return; }  /* 00664d65 JE 0x664eaa */
    c->eip = 0x664d65u; recomp_jump(c, 0x664d6bu); return;
}
__attribute__((noinline)) void fn_00664d6b(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[1] + 0x40u);  /* 00664d6b LEA EBP,dword ptr [ECX + 0x40] */
    c->r[1] = c->r[5];  /* 00664d6e MOV ECX,EBP */
    {   /* 00664d70 CALL 0x662f10 */
        c->r[4] -= 4; wr32(c->r[4], 0x664d75u);
        recomp_call(c, 0x662f10u);
    }
    c->eip = 0x664d70u; recomp_jump(c, 0x664d75u); return;
}
__attribute__((noinline)) void fn_00664d75(X86 *RECOMP_CTX c) {
    {   /* 00664d75 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664d77u; recomp_jump(c, 0x664eaau); return; }  /* 00664d77 JNE 0x664eaa */
    c->eip = 0x664d77u; recomp_jump(c, 0x664d7du); return;
}
__attribute__((noinline)) void fn_00664d7d(X86 *RECOMP_CTX c) {
    {   /* 00664d7d TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 00664d7f MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x664d87u; recomp_jump(c, 0x664eaau); return; }  /* 00664d87 JE 0x664eaa */
    c->eip = 0x664d87u; recomp_jump(c, 0x664d8du); return;
}
__attribute__((noinline)) void fn_00664d8d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 00664d8d LEA ECX,dword ptr [ECX] */
    c->eip = 0x664d8du; recomp_jump(c, 0x664d90u); return;
}
__attribute__((noinline)) void fn_00664d90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 00664d90 MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 00664d93 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664d95u; recomp_jump(c, 0x664db3u); return; }  /* 00664d95 JNE 0x664db3 */
    c->eip = 0x664d95u; recomp_jump(c, 0x664d97u); return;
}
__attribute__((noinline)) void fn_00664d97(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00664d97 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32(c->r[5]);  /* 00664d9b MOV EAX,dword ptr [EBP] */
    {   /* 00664d9e XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664da0 OR ECX,0x1 */
        uint32_t r_ = (c->r[1] | 0x1u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664da3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 00664da5 MOV dword ptr [ESP + 0x18],ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00664da9 MOV dword ptr [ESP + 0x10],ECX */
    if (!c->eflags_zf) { c->eip = 0x664dadu; recomp_jump(c, 0x664db7u); return; }  /* 00664dad JNE 0x664db7 */
    c->eip = 0x664dadu; recomp_jump(c, 0x664dafu); return;
}
__attribute__((noinline)) void fn_00664daf(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00664daf MOV BL,0x1 */
    c->eip = 0x664db1u; recomp_jump(c, 0x664db9u); return;  /* 00664db1 JMP 0x664db9 */
}
__attribute__((noinline)) void fn_00664db3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 00664db3 MOV ESI,dword ptr [ESP + 0x18] */
    c->eip = 0x664db3u; recomp_jump(c, 0x664db7u); return;
}
__attribute__((noinline)) void fn_00664db7(X86 *RECOMP_CTX c) {
    {   /* 00664db7 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x664db7u; recomp_jump(c, 0x664db9u); return;
}
__attribute__((noinline)) void fn_00664db9(X86 *RECOMP_CTX c) {
    {   /* 00664db9 TEST byte ptr [ESP + 0x10],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x10u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664dbeu; recomp_jump(c, 0x664de5u); return; }  /* 00664dbe JE 0x664de5 */
    c->eip = 0x664dbeu; recomp_jump(c, 0x664dc0u); return;
}
__attribute__((noinline)) void fn_00664dc0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00664dc0 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00664dc4 AND ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] & 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664dc7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00664dc9 MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x664dcdu; recomp_jump(c, 0x664de5u); return; }  /* 00664dcd JE 0x664de5 */
    c->eip = 0x664dcdu; recomp_jump(c, 0x664dcfu); return;
}
__attribute__((noinline)) void fn_00664dcf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00664dcf LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00664dd2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664dd3 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x664dd9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664dd3u; recomp_jump(c, 0x664dd9u); return;
}
__attribute__((noinline)) void fn_00664dd9(X86 *RECOMP_CTX c) {
    {   /* 00664dd9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664ddbu; recomp_jump(c, 0x664de5u); return; }  /* 00664ddb JNE 0x664de5 */
    c->eip = 0x664ddbu; recomp_jump(c, 0x664dddu); return;
}
__attribute__((noinline)) void fn_00664ddd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00664ddd MOV EDX,dword ptr [ESI] */
    {   /* 00664ddf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00664de1 MOV ECX,ESI */
    {   /* 00664de3 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x664de5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664de3u; recomp_jump(c, 0x664de5u); return;
}
__attribute__((noinline)) void fn_00664de5(X86 *RECOMP_CTX c) {
    {   /* 00664de5 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664de7u; recomp_jump(c, 0x664eaau); return; }  /* 00664de7 JNE 0x664eaa */
    c->eip = 0x664de7u; recomp_jump(c, 0x664dedu); return;
}
__attribute__((noinline)) void fn_00664ded(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 00664ded LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 00664df1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00664df2 MOV ECX,EBP */
    {   /* 00664df4 CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x664df9u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x664df4u; recomp_jump(c, 0x664df9u); return;
}
__attribute__((noinline)) void fn_00664df9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 00664df9 MOV ESI,dword ptr [EAX] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00664dfb MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00664dff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664e01u; recomp_jump(c, 0x664e1fu); return; }  /* 00664e01 JE 0x664e1f */
    c->eip = 0x664e01u; recomp_jump(c, 0x664e03u); return;
}
__attribute__((noinline)) void fn_00664e03(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00664e03 MOV EDI,EAX */
    {   /* 00664e05 ADD EAX,0x4 */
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
    {   /* 00664e08 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664e09 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x664e0fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664e09u; recomp_jump(c, 0x664e0fu); return;
}
__attribute__((noinline)) void fn_00664e0f(X86 *RECOMP_CTX c) {
    {   /* 00664e0f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664e11u; recomp_jump(c, 0x664e1fu); return; }  /* 00664e11 JNE 0x664e1f */
    c->eip = 0x664e11u; recomp_jump(c, 0x664e13u); return;
}
__attribute__((noinline)) void fn_00664e13(X86 *RECOMP_CTX c) {
    {   /* 00664e13 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664e15u; recomp_jump(c, 0x664e1fu); return; }  /* 00664e15 JE 0x664e1f */
    c->eip = 0x664e15u; recomp_jump(c, 0x664e17u); return;
}
__attribute__((noinline)) void fn_00664e17(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00664e17 MOV EDX,dword ptr [EDI] */
    {   /* 00664e19 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00664e1b MOV ECX,EDI */
    {   /* 00664e1d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x664e1fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664e1du; recomp_jump(c, 0x664e1fu); return;
}
__attribute__((noinline)) void fn_00664e1f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00664e1f MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00664e21 MOV ECX,ESI */
    {   /* 00664e23 CALL dword ptr [EAX + 0x54] */
        uint32_t t_ = rd32((c->r[0] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x664e26u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664e23u; recomp_jump(c, 0x664e26u); return;
}
__attribute__((noinline)) void fn_00664e26(X86 *RECOMP_CTX c) {
    {   /* 00664e26 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664e28u; recomp_jump(c, 0x664e32u); return; }  /* 00664e28 JNE 0x664e32 */
    c->eip = 0x664e28u; recomp_jump(c, 0x664e2au); return;
}
__attribute__((noinline)) void fn_00664e2a(X86 *RECOMP_CTX c) {
    {   /* 00664e2a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664e2b PUSH 0xabe210 */
        uint32_t v_ = 0xabe210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x664e30u; recomp_jump(c, 0x664e45u); return;  /* 00664e30 JMP 0x664e45 */
}
__attribute__((noinline)) void fn_00664e32(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00664e32 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00664e34 MOV ECX,ESI */
    {   /* 00664e36 CALL dword ptr [EDX + 0x54] */
        uint32_t t_ = rd32((c->r[2] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x664e39u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664e36u; recomp_jump(c, 0x664e39u); return;
}
__attribute__((noinline)) void fn_00664e39(X86 *RECOMP_CTX c) {
    {   /* 00664e39 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x664e3cu; recomp_jump(c, 0x664e9bu); return; }  /* 00664e3c JNE 0x664e9b */
    c->eip = 0x664e3cu; recomp_jump(c, 0x664e3eu); return;
}
__attribute__((noinline)) void fn_00664e3e(X86 *RECOMP_CTX c) {
    {   /* 00664e3e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664e40 PUSH 0xabe250 */
        uint32_t v_ = 0xabe250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x664e40u; recomp_jump(c, 0x664e45u); return;
}
__attribute__((noinline)) void fn_00664e45(X86 *RECOMP_CTX c) {
    {   /* 00664e45 PUSH 0xabe1f4 */
        uint32_t v_ = 0xabe1f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664e4a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664e4c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664e4d CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x664e52u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x664e4du; recomp_jump(c, 0x664e52u); return;
}
__attribute__((noinline)) void fn_00664e52(X86 *RECOMP_CTX c) {
    {   /* 00664e52 ADD ESP,0x14 */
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
    {   /* 00664e55 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664e57u; recomp_jump(c, 0x664e9bu); return; }  /* 00664e57 JE 0x664e9b */
    c->eip = 0x664e57u; recomp_jump(c, 0x664e59u); return;
}
__attribute__((noinline)) void fn_00664e59(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x18u));  /* 00664e59 MOV EAX,dword ptr [EAX + 0x18] */
    {   /* 00664e5c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664e5eu; recomp_jump(c, 0x664e9bu); return; }  /* 00664e5e JE 0x664e9b */
    c->eip = 0x664e5eu; recomp_jump(c, 0x664e60u); return;
}
__attribute__((noinline)) void fn_00664e60(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x48u));  /* 00664e60 MOV EDX,dword ptr [EAX + 0x48] */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00664e63 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 00664e67 CMP EDX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x664e69u; recomp_jump(c, 0x664e9bu); return; }  /* 00664e69 JNE 0x664e9b */
    c->eip = 0x664e69u; recomp_jump(c, 0x664e6bu); return;
}
__attribute__((noinline)) void fn_00664e6b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 00664e6b MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 00664e6f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664e71u; recomp_jump(c, 0x664e92u); return; }  /* 00664e71 JE 0x664e92 */
    c->eip = 0x664e71u; recomp_jump(c, 0x664e73u); return;
}
__attribute__((noinline)) void fn_00664e73(X86 *RECOMP_CTX c) {
    {   /* 00664e73 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[4];  /* 00664e74 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 00664e76 MOV dword ptr [EAX],ESI */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 00664e78 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 00664e7c ADD ESI,0x4 */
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
    {   /* 00664e7f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664e80 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x664e86u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664e80u; recomp_jump(c, 0x664e86u); return;
}
__attribute__((noinline)) void fn_00664e86(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00664e86 MOV ECX,EDI */
    {   /* 00664e88 CALL 0x664480 */
        c->r[4] -= 4; wr32(c->r[4], 0x664e8du);
        recomp_call(c, 0x664480u);
    }
    c->eip = 0x664e88u; recomp_jump(c, 0x664e8du); return;
}
__attribute__((noinline)) void fn_00664e8d(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 00664e8d MOV EBP,dword ptr [EDI + 0x4] */
    c->eip = 0x664e90u; recomp_jump(c, 0x664ea2u); return;  /* 00664e90 JMP 0x664ea2 */
}
__attribute__((noinline)) void fn_00664e92(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00664e92 MOV ECX,EBP */
    {   /* 00664e94 CALL 0x736e10 */
        c->r[4] -= 4; wr32(c->r[4], 0x664e99u);
        recomp_call(c, 0x736e10u);
    }
    c->eip = 0x664e94u; recomp_jump(c, 0x664e99u); return;
}
__attribute__((noinline)) void fn_00664e99(X86 *RECOMP_CTX c) {
    c->eip = 0x664e99u; recomp_jump(c, 0x664ea2u); return;  /* 00664e99 JMP 0x664ea2 */
}
__attribute__((noinline)) void fn_00664e9b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 00664e9b MOV dword ptr [ESP + 0x14],EBP */
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 00664e9f MOV EBP,dword ptr [EBP + 0x4] */
    c->eip = 0x664e9fu; recomp_jump(c, 0x664ea2u); return;
}
__attribute__((noinline)) void fn_00664ea2(X86 *RECOMP_CTX c) {
    {   /* 00664ea2 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664ea4u; recomp_jump(c, 0x664d90u); return; }  /* 00664ea4 JNE 0x664d90 */
    c->eip = 0x664ea4u; recomp_jump(c, 0x664eaau); return;
}
__attribute__((noinline)) void fn_00664eaa(X86 *RECOMP_CTX c) {
    {   /* 00664eaa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00664eab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00664eac POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00664ead POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00664eae ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00664eb1 RET 0x4 */
}
__attribute__((noinline)) void fn_00664ec0(X86 *RECOMP_CTX c) {
    {   /* 00664ec0 SUB ESP,0x10 */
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
    {   /* 00664ec3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664ec4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664ec5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 00664ec6 MOV EBP,ECX */
    c->r[0] = rd32((c->r[5] + 0x44u));  /* 00664ec8 MOV EAX,dword ptr [EBP + 0x44] */
    {   /* 00664ecb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664ecd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[5] + 0x40u);  /* 00664ece LEA EDI,dword ptr [EBP + 0x40] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 00664ed1 MOV dword ptr [ESP + 0x14],EBP */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00664ed5 MOV dword ptr [ESP + 0x10],0x0 */
    if (!c->eflags_zf) { c->eip = 0x664eddu; recomp_jump(c, 0x664ef3u); return; }  /* 00664edd JNE 0x664ef3 */
    c->eip = 0x664eddu; recomp_jump(c, 0x664edfu); return;
}
__attribute__((noinline)) void fn_00664edf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00664edf MOV EAX,dword ptr [EDI] */
    {   /* 00664ee1 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664ee3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x1u));  /* 00664ee5 MOV dword ptr [ESP + 0x10],0x1 */
    if (!c->eflags_zf) { c->eip = 0x664eedu; recomp_jump(c, 0x664ef7u); return; }  /* 00664eed JNE 0x664ef7 */
    c->eip = 0x664eedu; recomp_jump(c, 0x664eefu); return;
}
__attribute__((noinline)) void fn_00664eef(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00664eef MOV BL,0x1 */
    c->eip = 0x664ef1u; recomp_jump(c, 0x664ef9u); return;  /* 00664ef1 JMP 0x664ef9 */
}
__attribute__((noinline)) void fn_00664ef3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 00664ef3 MOV ESI,dword ptr [ESP + 0x24] */
    c->eip = 0x664ef3u; recomp_jump(c, 0x664ef7u); return;
}
__attribute__((noinline)) void fn_00664ef7(X86 *RECOMP_CTX c) {
    {   /* 00664ef7 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x664ef7u; recomp_jump(c, 0x664ef9u); return;
}
__attribute__((noinline)) void fn_00664ef9(X86 *RECOMP_CTX c) {
    {   /* 00664ef9 TEST byte ptr [ESP + 0x10],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x10u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664efeu; recomp_jump(c, 0x664f25u); return; }  /* 00664efe JE 0x664f25 */
    c->eip = 0x664efeu; recomp_jump(c, 0x664f00u); return;
}
__attribute__((noinline)) void fn_00664f00(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00664f00 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00664f04 AND ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] & 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664f07 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00664f09 MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x664f0du; recomp_jump(c, 0x664f25u); return; }  /* 00664f0d JE 0x664f25 */
    c->eip = 0x664f0du; recomp_jump(c, 0x664f0fu); return;
}
__attribute__((noinline)) void fn_00664f0f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00664f0f LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00664f12 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664f13 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x664f19u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664f13u; recomp_jump(c, 0x664f19u); return;
}
__attribute__((noinline)) void fn_00664f19(X86 *RECOMP_CTX c) {
    {   /* 00664f19 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664f1bu; recomp_jump(c, 0x664f25u); return; }  /* 00664f1b JNE 0x664f25 */
    c->eip = 0x664f1bu; recomp_jump(c, 0x664f1du); return;
}
__attribute__((noinline)) void fn_00664f1d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00664f1d MOV EDX,dword ptr [ESI] */
    {   /* 00664f1f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00664f21 MOV ECX,ESI */
    {   /* 00664f23 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x664f25u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664f23u; recomp_jump(c, 0x664f25u); return;
}
__attribute__((noinline)) void fn_00664f25(X86 *RECOMP_CTX c) {
    {   /* 00664f25 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664f27u; recomp_jump(c, 0x664fb7u); return; }  /* 00664f27 JNE 0x664fb7 */
    c->eip = 0x664f27u; recomp_jump(c, 0x664f2du); return;
}
__attribute__((noinline)) void fn_00664f2d(X86 *RECOMP_CTX c) {
    {   /* 00664f2d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00664f2f MOV BL,0x1 */
    if (c->eflags_zf) { c->eip = 0x664f31u; recomp_jump(c, 0x664fb7u); return; }  /* 00664f31 JE 0x664fb7 */
    c->eip = 0x664f31u; recomp_jump(c, 0x664f37u); return;
}
__attribute__((noinline)) void fn_00664f37(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 00664f37 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 00664f3b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00664f3c MOV ECX,EDI */
    {   /* 00664f3e CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x664f43u);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x664f3eu; recomp_jump(c, 0x664f43u); return;
}
__attribute__((noinline)) void fn_00664f43(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 00664f43 MOV ESI,dword ptr [EAX] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00664f45 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00664f49 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664f4bu; recomp_jump(c, 0x664f6au); return; }  /* 00664f4b JE 0x664f6a */
    c->eip = 0x664f4bu; recomp_jump(c, 0x664f4du); return;
}
__attribute__((noinline)) void fn_00664f4d(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 00664f4d MOV EBP,EAX */
    {   /* 00664f4f ADD EAX,0x4 */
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
    {   /* 00664f52 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664f53 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x664f59u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664f53u; recomp_jump(c, 0x664f59u); return;
}
__attribute__((noinline)) void fn_00664f59(X86 *RECOMP_CTX c) {
    {   /* 00664f59 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664f5bu; recomp_jump(c, 0x664f6au); return; }  /* 00664f5b JNE 0x664f6a */
    c->eip = 0x664f5bu; recomp_jump(c, 0x664f5du); return;
}
__attribute__((noinline)) void fn_00664f5d(X86 *RECOMP_CTX c) {
    {   /* 00664f5d TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664f5fu; recomp_jump(c, 0x664f6au); return; }  /* 00664f5f JE 0x664f6a */
    c->eip = 0x664f5fu; recomp_jump(c, 0x664f61u); return;
}
__attribute__((noinline)) void fn_00664f61(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00664f61 MOV EDX,dword ptr [EBP] */
    {   /* 00664f64 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00664f66 MOV ECX,EBP */
    {   /* 00664f68 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x664f6au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664f68u; recomp_jump(c, 0x664f6au); return;
}
__attribute__((noinline)) void fn_00664f6a(X86 *RECOMP_CTX c) {
    {   /* 00664f6a TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664f6cu; recomp_jump(c, 0x664f71u); return; }  /* 00664f6c JNE 0x664f71 */
    c->eip = 0x664f6cu; recomp_jump(c, 0x664f6eu); return;
}
__attribute__((noinline)) void fn_00664f6e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 00664f6e MOV EDI,dword ptr [EDI + 0x4] */
    c->eip = 0x664f6eu; recomp_jump(c, 0x664f71u); return;
}
__attribute__((noinline)) void fn_00664f71(X86 *RECOMP_CTX c) {
    {   /* 00664f71 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664f73u; recomp_jump(c, 0x664fa6u); return; }  /* 00664f73 JE 0x664fa6 */
    c->eip = 0x664f73u; recomp_jump(c, 0x664f75u); return;
}
__attribute__((noinline)) void fn_00664f75(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00664f75 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32(c->r[6]);  /* 00664f79 MOV EAX,dword ptr [ESI] */
    {   /* 00664f7b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00664f7c MOV ECX,ESI */
    {   /* 00664f7e CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x664f81u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664f7eu; recomp_jump(c, 0x664f81u); return;
}
__attribute__((noinline)) void fn_00664f81(X86 *RECOMP_CTX c) {
    {   /* 00664f81 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664f83u; recomp_jump(c, 0x664fa6u); return; }  /* 00664f83 JNE 0x664fa6 */
    c->eip = 0x664f83u; recomp_jump(c, 0x664f85u); return;
}
__attribute__((noinline)) void fn_00664f85(X86 *RECOMP_CTX c) {
    {   /* 00664f85 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[4];  /* 00664f86 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 00664f88 MOV dword ptr [EAX],ESI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[4]));  /* 00664f8a MOV dword ptr [ESP + 0x20],ESP */
    {   /* 00664f8e ADD ESI,0x4 */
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
    {   /* 00664f91 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664f92 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x664f98u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664f92u; recomp_jump(c, 0x664f98u); return;
}
__attribute__((noinline)) void fn_00664f98(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00664f98 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00664f9c ADD ECX,0x40 */
        uint32_t a_ = c->r[1], b_ = 0x40u;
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
    {   /* 00664f9f CALL 0x664480 */
        c->r[4] -= 4; wr32(c->r[4], 0x664fa4u);
        recomp_call(c, 0x664480u);
    }
    c->eip = 0x664f9fu; recomp_jump(c, 0x664fa4u); return;
}
__attribute__((noinline)) void fn_00664fa4(X86 *RECOMP_CTX c) {
    c->eip = 0x664fa4u; recomp_jump(c, 0x664fafu); return;  /* 00664fa4 JMP 0x664faf */
}
__attribute__((noinline)) void fn_00664fa6(X86 *RECOMP_CTX c) {
    {   /* 00664fa6 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664fa8u; recomp_jump(c, 0x664fafu); return; }  /* 00664fa8 JE 0x664faf */
    c->eip = 0x664fa8u; recomp_jump(c, 0x664faau); return;
}
__attribute__((noinline)) void fn_00664faa(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 00664faa MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 00664fad XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x664fadu; recomp_jump(c, 0x664fafu); return;
}
__attribute__((noinline)) void fn_00664faf(X86 *RECOMP_CTX c) {
    {   /* 00664faf TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664fb1u; recomp_jump(c, 0x664f37u); return; }  /* 00664fb1 JNE 0x664f37 */
    c->eip = 0x664fb1u; recomp_jump(c, 0x664fb3u); return;
}
__attribute__((noinline)) void fn_00664fb3(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 00664fb3 MOV EBP,dword ptr [ESP + 0x14] */
    c->eip = 0x664fb3u; recomp_jump(c, 0x664fb7u); return;
}
__attribute__((noinline)) void fn_00664fb7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x4cu));  /* 00664fb7 MOV ECX,dword ptr [EBP + 0x4c] */
    {   /* 00664fba ADD EBP,0x48 */
        uint32_t a_ = c->r[5], b_ = 0x48u;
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
    {   /* 00664fbd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 00664fbf MOV dword ptr [ESP + 0x14],EBP */
    c->r[0] = 0x2u;  /* 00664fc3 MOV EAX,0x2 */
    if (!c->eflags_zf) { c->eip = 0x664fc8u; recomp_jump(c, 0x664fe1u); return; }  /* 00664fc8 JNE 0x664fe1 */
    c->eip = 0x664fc8u; recomp_jump(c, 0x664fcau); return;
}
__attribute__((noinline)) void fn_00664fca(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00664fca MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32(c->r[5]);  /* 00664fce MOV ECX,dword ptr [EBP] */
    {   /* 00664fd1 OR EDX,EAX */
        uint32_t r_ = (c->r[2] | c->r[0]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664fd3 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00664fd5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 00664fd7 MOV dword ptr [ESP + 0x10],EDX */
    if (!c->eflags_zf) { c->eip = 0x664fdbu; recomp_jump(c, 0x664fe5u); return; }  /* 00664fdb JNE 0x664fe5 */
    c->eip = 0x664fdbu; recomp_jump(c, 0x664fddu); return;
}
__attribute__((noinline)) void fn_00664fdd(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00664fdd MOV BL,0x1 */
    c->eip = 0x664fdfu; recomp_jump(c, 0x664fe7u); return;  /* 00664fdf JMP 0x664fe7 */
}
__attribute__((noinline)) void fn_00664fe1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 00664fe1 MOV ESI,dword ptr [ESP + 0x24] */
    c->eip = 0x664fe1u; recomp_jump(c, 0x664fe5u); return;
}
__attribute__((noinline)) void fn_00664fe5(X86 *RECOMP_CTX c) {
    {   /* 00664fe5 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x664fe5u; recomp_jump(c, 0x664fe7u); return;
}
__attribute__((noinline)) void fn_00664fe7(X86 *RECOMP_CTX c) {
    {   /* 00664fe7 TEST byte ptr [ESP + 0x10],AL */
        uint32_t r_ = (rd8((c->r[4] + 0x10u)) & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664febu; recomp_jump(c, 0x665007u); return; }  /* 00664feb JE 0x665007 */
    c->eip = 0x664febu; recomp_jump(c, 0x664fedu); return;
}
__attribute__((noinline)) void fn_00664fed(X86 *RECOMP_CTX c) {
    {   /* 00664fed TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x664fefu; recomp_jump(c, 0x665007u); return; }  /* 00664fef JE 0x665007 */
    c->eip = 0x664fefu; recomp_jump(c, 0x664ff1u); return;
}
__attribute__((noinline)) void fn_00664ff1(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 00664ff1 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 00664ff4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00664ff5 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x664ffbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x664ff5u; recomp_jump(c, 0x664ffbu); return;
}
__attribute__((noinline)) void fn_00664ffb(X86 *RECOMP_CTX c) {
    {   /* 00664ffb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x664ffdu; recomp_jump(c, 0x665007u); return; }  /* 00664ffd JNE 0x665007 */
    c->eip = 0x664ffdu; recomp_jump(c, 0x664fffu); return;
}
__attribute__((noinline)) void fn_00664fff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00664fff MOV EAX,dword ptr [ESI] */
    {   /* 00665001 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00665003 MOV ECX,ESI */
    {   /* 00665005 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x665007u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x665005u; recomp_jump(c, 0x665007u); return;
}
__attribute__((noinline)) void fn_00665007(X86 *RECOMP_CTX c) {
    {   /* 00665007 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x665009u; recomp_jump(c, 0x66509bu); return; }  /* 00665009 JNE 0x66509b */
    c->eip = 0x665009u; recomp_jump(c, 0x66500fu); return;
}
__attribute__((noinline)) void fn_0066500f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[5];  /* 0066500f MOV EDI,EBP */
    {   /* 00665011 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00665013 MOV BL,0x1 */
    if (c->eflags_zf) { c->eip = 0x665015u; recomp_jump(c, 0x66509bu); return; }  /* 00665015 JE 0x66509b */
    c->eip = 0x665015u; recomp_jump(c, 0x66501bu); return;
}
__attribute__((noinline)) void fn_0066501b(X86 *RECOMP_CTX c) {
    c->eip = 0x66501bu; recomp_jump(c, 0x665020u); return;  /* 0066501b JMP 0x665020 */
}
__attribute__((noinline)) void fn_00665020(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 00665020 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 00665024 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00665025 MOV ECX,EDI */
    {   /* 00665027 CALL 0x662ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x66502cu);
        recomp_call(c, 0x662ee0u);
    }
    c->eip = 0x665027u; recomp_jump(c, 0x66502cu); return;
}
__attribute__((noinline)) void fn_0066502c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0066502c MOV ESI,dword ptr [EAX] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0066502e MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00665032 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x665034u; recomp_jump(c, 0x665057u); return; }  /* 00665034 JE 0x665057 */
    c->eip = 0x665034u; recomp_jump(c, 0x665036u); return;
}
__attribute__((noinline)) void fn_00665036(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 00665036 MOV EBP,EAX */
    {   /* 00665038 ADD EAX,0x4 */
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
    {   /* 0066503b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0066503c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x665042u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x66503cu; recomp_jump(c, 0x665042u); return;
}
__attribute__((noinline)) void fn_00665042(X86 *RECOMP_CTX c) {
    {   /* 00665042 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x665044u; recomp_jump(c, 0x665053u); return; }  /* 00665044 JNE 0x665053 */
    c->eip = 0x665044u; recomp_jump(c, 0x665046u); return;
}
__attribute__((noinline)) void fn_00665046(X86 *RECOMP_CTX c) {
    {   /* 00665046 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x665048u; recomp_jump(c, 0x665053u); return; }  /* 00665048 JE 0x665053 */
    c->eip = 0x665048u; recomp_jump(c, 0x66504au); return;
}
__attribute__((noinline)) void fn_0066504a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0066504a MOV EDX,dword ptr [EBP] */
    {   /* 0066504d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0066504f MOV ECX,EBP */
    {   /* 00665051 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x665053u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x665051u; recomp_jump(c, 0x665053u); return;
}
__attribute__((noinline)) void fn_00665053(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 00665053 MOV EBP,dword ptr [ESP + 0x14] */
    c->eip = 0x665053u; recomp_jump(c, 0x665057u); return;
}
__attribute__((noinline)) void fn_00665057(X86 *RECOMP_CTX c) {
    {   /* 00665057 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x665059u; recomp_jump(c, 0x66505eu); return; }  /* 00665059 JNE 0x66505e */
    c->eip = 0x665059u; recomp_jump(c, 0x66505bu); return;
}
__attribute__((noinline)) void fn_0066505b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0066505b MOV EDI,dword ptr [EDI + 0x4] */
    c->eip = 0x66505bu; recomp_jump(c, 0x66505eu); return;
}
__attribute__((noinline)) void fn_0066505e(X86 *RECOMP_CTX c) {
    {   /* 0066505e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x665060u; recomp_jump(c, 0x66508eu); return; }  /* 00665060 JE 0x66508e */
    c->eip = 0x665060u; recomp_jump(c, 0x665062u); return;
}
__attribute__((noinline)) void fn_00665062(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00665062 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32(c->r[6]);  /* 00665066 MOV EAX,dword ptr [ESI] */
    {   /* 00665068 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00665069 MOV ECX,ESI */
    {   /* 0066506b CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x66506eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x66506bu; recomp_jump(c, 0x66506eu); return;
}
__attribute__((noinline)) void fn_0066506e(X86 *RECOMP_CTX c) {
    {   /* 0066506e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x665070u; recomp_jump(c, 0x66508eu); return; }  /* 00665070 JNE 0x66508e */
    c->eip = 0x665070u; recomp_jump(c, 0x665072u); return;
}
bool unit_00664910(X86* c, uint32_t va) {
    switch (va) {
    case 0x664910: fn_00664910(c); return true;
    case 0x664914: fn_00664914(c); return true;
    case 0x664922: fn_00664922(c); return true;
    case 0x664937: fn_00664937(c); return true;
    case 0x66493d: fn_0066493d(c); return true;
    case 0x664944: fn_00664944(c); return true;
    case 0x66494b: fn_0066494b(c); return true;
    case 0x664968: fn_00664968(c); return true;
    case 0x664973: fn_00664973(c); return true;
    case 0x66497b: fn_0066497b(c); return true;
    case 0x664987: fn_00664987(c); return true;
    case 0x664990: fn_00664990(c); return true;
    case 0x66499b: fn_0066499b(c); return true;
    case 0x6649a0: fn_006649a0(c); return true;
    case 0x6649a4: fn_006649a4(c); return true;
    case 0x6649ab: fn_006649ab(c); return true;
    case 0x6649b4: fn_006649b4(c); return true;
    case 0x6649b8: fn_006649b8(c); return true;
    case 0x6649bf: fn_006649bf(c); return true;
    case 0x6649c3: fn_006649c3(c); return true;
    case 0x6649ca: fn_006649ca(c); return true;
    case 0x6649d3: fn_006649d3(c); return true;
    case 0x6649db: fn_006649db(c); return true;
    case 0x6649e5: fn_006649e5(c); return true;
    case 0x6649f6: fn_006649f6(c); return true;
    case 0x6649fd: fn_006649fd(c); return true;
    case 0x6649ff: fn_006649ff(c); return true;
    case 0x664a08: fn_00664a08(c); return true;
    case 0x664a0f: fn_00664a0f(c); return true;
    case 0x664a16: fn_00664a16(c); return true;
    case 0x664a23: fn_00664a23(c); return true;
    case 0x664a25: fn_00664a25(c); return true;
    case 0x664a2e: fn_00664a2e(c); return true;
    case 0x664a30: fn_00664a30(c); return true;
    case 0x664a34: fn_00664a34(c); return true;
    case 0x664a3c: fn_00664a3c(c); return true;
    case 0x664a42: fn_00664a42(c); return true;
    case 0x664a4c: fn_00664a4c(c); return true;
    case 0x664a50: fn_00664a50(c); return true;
    case 0x664a52: fn_00664a52(c); return true;
    case 0x664a61: fn_00664a61(c); return true;
    case 0x664a65: fn_00664a65(c); return true;
    case 0x664a75: fn_00664a75(c); return true;
    case 0x664a83: fn_00664a83(c); return true;
    case 0x664a87: fn_00664a87(c); return true;
    case 0x664a93: fn_00664a93(c); return true;
    case 0x664aa0: fn_00664aa0(c); return true;
    case 0x664abd: fn_00664abd(c); return true;
    case 0x664acd: fn_00664acd(c); return true;
    case 0x664ad1: fn_00664ad1(c); return true;
    case 0x664ad5: fn_00664ad5(c); return true;
    case 0x664ad7: fn_00664ad7(c); return true;
    case 0x664ade: fn_00664ade(c); return true;
    case 0x664aed: fn_00664aed(c); return true;
    case 0x664af7: fn_00664af7(c); return true;
    case 0x664afb: fn_00664afb(c); return true;
    case 0x664b03: fn_00664b03(c); return true;
    case 0x664b0b: fn_00664b0b(c); return true;
    case 0x664b1b: fn_00664b1b(c); return true;
    case 0x664b20: fn_00664b20(c); return true;
    case 0x664b27: fn_00664b27(c); return true;
    case 0x664b3e: fn_00664b3e(c); return true;
    case 0x664b42: fn_00664b42(c); return true;
    case 0x664b46: fn_00664b46(c); return true;
    case 0x664b48: fn_00664b48(c); return true;
    case 0x664b4f: fn_00664b4f(c); return true;
    case 0x664b5e: fn_00664b5e(c); return true;
    case 0x664b68: fn_00664b68(c); return true;
    case 0x664b6c: fn_00664b6c(c); return true;
    case 0x664b74: fn_00664b74(c); return true;
    case 0x664b78: fn_00664b78(c); return true;
    case 0x664b84: fn_00664b84(c); return true;
    case 0x664b8e: fn_00664b8e(c); return true;
    case 0x664b9a: fn_00664b9a(c); return true;
    case 0x664b9e: fn_00664b9e(c); return true;
    case 0x664ba2: fn_00664ba2(c); return true;
    case 0x664bab: fn_00664bab(c); return true;
    case 0x664bb4: fn_00664bb4(c); return true;
    case 0x664bbc: fn_00664bbc(c); return true;
    case 0x664bcf: fn_00664bcf(c); return true;
    case 0x664bd6: fn_00664bd6(c); return true;
    case 0x664bdb: fn_00664bdb(c); return true;
    case 0x664be2: fn_00664be2(c); return true;
    case 0x664be4: fn_00664be4(c); return true;
    case 0x664beb: fn_00664beb(c); return true;
    case 0x664bf3: fn_00664bf3(c); return true;
    case 0x664c06: fn_00664c06(c); return true;
    case 0x664c18: fn_00664c18(c); return true;
    case 0x664c1c: fn_00664c1c(c); return true;
    case 0x664c20: fn_00664c20(c); return true;
    case 0x664c22: fn_00664c22(c); return true;
    case 0x664c28: fn_00664c28(c); return true;
    case 0x664c37: fn_00664c37(c); return true;
    case 0x664c41: fn_00664c41(c); return true;
    case 0x664c45: fn_00664c45(c); return true;
    case 0x664c4d: fn_00664c4d(c); return true;
    case 0x664c55: fn_00664c55(c); return true;
    case 0x664c65: fn_00664c65(c); return true;
    case 0x664c6c: fn_00664c6c(c); return true;
    case 0x664c83: fn_00664c83(c); return true;
    case 0x664c87: fn_00664c87(c); return true;
    case 0x664c8b: fn_00664c8b(c); return true;
    case 0x664c8d: fn_00664c8d(c); return true;
    case 0x664c94: fn_00664c94(c); return true;
    case 0x664ca3: fn_00664ca3(c); return true;
    case 0x664cad: fn_00664cad(c); return true;
    case 0x664cb1: fn_00664cb1(c); return true;
    case 0x664cb9: fn_00664cb9(c); return true;
    case 0x664cbd: fn_00664cbd(c); return true;
    case 0x664cc9: fn_00664cc9(c); return true;
    case 0x664cd3: fn_00664cd3(c); return true;
    case 0x664cdf: fn_00664cdf(c); return true;
    case 0x664ce3: fn_00664ce3(c); return true;
    case 0x664ce7: fn_00664ce7(c); return true;
    case 0x664cf0: fn_00664cf0(c); return true;
    case 0x664cf9: fn_00664cf9(c); return true;
    case 0x664d01: fn_00664d01(c); return true;
    case 0x664d14: fn_00664d14(c); return true;
    case 0x664d1b: fn_00664d1b(c); return true;
    case 0x664d20: fn_00664d20(c); return true;
    case 0x664d27: fn_00664d27(c); return true;
    case 0x664d29: fn_00664d29(c); return true;
    case 0x664d30: fn_00664d30(c); return true;
    case 0x664d38: fn_00664d38(c); return true;
    case 0x664d50: fn_00664d50(c); return true;
    case 0x664d6b: fn_00664d6b(c); return true;
    case 0x664d75: fn_00664d75(c); return true;
    case 0x664d7d: fn_00664d7d(c); return true;
    case 0x664d8d: fn_00664d8d(c); return true;
    case 0x664d90: fn_00664d90(c); return true;
    case 0x664d97: fn_00664d97(c); return true;
    case 0x664daf: fn_00664daf(c); return true;
    case 0x664db3: fn_00664db3(c); return true;
    case 0x664db7: fn_00664db7(c); return true;
    case 0x664db9: fn_00664db9(c); return true;
    case 0x664dc0: fn_00664dc0(c); return true;
    case 0x664dcf: fn_00664dcf(c); return true;
    case 0x664dd9: fn_00664dd9(c); return true;
    case 0x664ddd: fn_00664ddd(c); return true;
    case 0x664de5: fn_00664de5(c); return true;
    case 0x664ded: fn_00664ded(c); return true;
    case 0x664df9: fn_00664df9(c); return true;
    case 0x664e03: fn_00664e03(c); return true;
    case 0x664e0f: fn_00664e0f(c); return true;
    case 0x664e13: fn_00664e13(c); return true;
    case 0x664e17: fn_00664e17(c); return true;
    case 0x664e1f: fn_00664e1f(c); return true;
    case 0x664e26: fn_00664e26(c); return true;
    case 0x664e2a: fn_00664e2a(c); return true;
    case 0x664e32: fn_00664e32(c); return true;
    case 0x664e39: fn_00664e39(c); return true;
    case 0x664e3e: fn_00664e3e(c); return true;
    case 0x664e45: fn_00664e45(c); return true;
    case 0x664e52: fn_00664e52(c); return true;
    case 0x664e59: fn_00664e59(c); return true;
    case 0x664e60: fn_00664e60(c); return true;
    case 0x664e6b: fn_00664e6b(c); return true;
    case 0x664e73: fn_00664e73(c); return true;
    case 0x664e86: fn_00664e86(c); return true;
    case 0x664e8d: fn_00664e8d(c); return true;
    case 0x664e92: fn_00664e92(c); return true;
    case 0x664e99: fn_00664e99(c); return true;
    case 0x664e9b: fn_00664e9b(c); return true;
    case 0x664ea2: fn_00664ea2(c); return true;
    case 0x664eaa: fn_00664eaa(c); return true;
    case 0x664ec0: fn_00664ec0(c); return true;
    case 0x664edf: fn_00664edf(c); return true;
    case 0x664eef: fn_00664eef(c); return true;
    case 0x664ef3: fn_00664ef3(c); return true;
    case 0x664ef7: fn_00664ef7(c); return true;
    case 0x664ef9: fn_00664ef9(c); return true;
    case 0x664f00: fn_00664f00(c); return true;
    case 0x664f0f: fn_00664f0f(c); return true;
    case 0x664f19: fn_00664f19(c); return true;
    case 0x664f1d: fn_00664f1d(c); return true;
    case 0x664f25: fn_00664f25(c); return true;
    case 0x664f2d: fn_00664f2d(c); return true;
    case 0x664f37: fn_00664f37(c); return true;
    case 0x664f43: fn_00664f43(c); return true;
    case 0x664f4d: fn_00664f4d(c); return true;
    case 0x664f59: fn_00664f59(c); return true;
    case 0x664f5d: fn_00664f5d(c); return true;
    case 0x664f61: fn_00664f61(c); return true;
    case 0x664f6a: fn_00664f6a(c); return true;
    case 0x664f6e: fn_00664f6e(c); return true;
    case 0x664f71: fn_00664f71(c); return true;
    case 0x664f75: fn_00664f75(c); return true;
    case 0x664f81: fn_00664f81(c); return true;
    case 0x664f85: fn_00664f85(c); return true;
    case 0x664f98: fn_00664f98(c); return true;
    case 0x664fa4: fn_00664fa4(c); return true;
    case 0x664fa6: fn_00664fa6(c); return true;
    case 0x664faa: fn_00664faa(c); return true;
    case 0x664faf: fn_00664faf(c); return true;
    case 0x664fb3: fn_00664fb3(c); return true;
    case 0x664fb7: fn_00664fb7(c); return true;
    case 0x664fca: fn_00664fca(c); return true;
    case 0x664fdd: fn_00664fdd(c); return true;
    case 0x664fe1: fn_00664fe1(c); return true;
    case 0x664fe5: fn_00664fe5(c); return true;
    case 0x664fe7: fn_00664fe7(c); return true;
    case 0x664fed: fn_00664fed(c); return true;
    case 0x664ff1: fn_00664ff1(c); return true;
    case 0x664ffb: fn_00664ffb(c); return true;
    case 0x664fff: fn_00664fff(c); return true;
    case 0x665007: fn_00665007(c); return true;
    case 0x66500f: fn_0066500f(c); return true;
    case 0x66501b: fn_0066501b(c); return true;
    case 0x665020: fn_00665020(c); return true;
    case 0x66502c: fn_0066502c(c); return true;
    case 0x665036: fn_00665036(c); return true;
    case 0x665042: fn_00665042(c); return true;
    case 0x665046: fn_00665046(c); return true;
    case 0x66504a: fn_0066504a(c); return true;
    case 0x665053: fn_00665053(c); return true;
    case 0x665057: fn_00665057(c); return true;
    case 0x66505b: fn_0066505b(c); return true;
    case 0x66505e: fn_0066505e(c); return true;
    case 0x665062: fn_00665062(c); return true;
    case 0x66506e: fn_0066506e(c); return true;
    default: return false;
    }
}
