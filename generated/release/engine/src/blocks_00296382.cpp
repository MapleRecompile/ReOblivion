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
__attribute__((noinline)) void fn_00696382(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00696382 MOV ECX,EAX */
    {   /* 00696384 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x696389u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x696384u; recomp_jump(c, 0x696389u); return;
}
__attribute__((noinline)) void fn_00696389(X86 *RECOMP_CTX c) {
    {   /* 00696389 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69638bu; recomp_jump(c, 0x696766u); return; }  /* 0069638b JNE 0x696766 */
    c->eip = 0x69638bu; recomp_jump(c, 0x696391u); return;
}
__attribute__((noinline)) void fn_00696391(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7ee8u);  /* 00696391 MOV EAX,dword ptr [0xad7ee8] */
    {   /* 00696396 SUB EAX,dword ptr [ESI + 0xc0] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[6] + 0xc0u));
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
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0069639c CDQ */
    {   /* 0069639d XOR EAX,EDX */
        uint32_t r_ = (c->r[0] ^ c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069639f SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    {   /* 006963a1 CMP EAX,0x1f4 */
        uint32_t a_ = c->r[0], b_ = 0x1f4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x6963a6u; recomp_jump(c, 0x696766u); return; }  /* 006963a6 JLE 0x696766 */
    c->eip = 0x6963a6u; recomp_jump(c, 0x6963acu); return;
}
__attribute__((noinline)) void fn_006963ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 006963ac MOV ECX,dword ptr [0xad51d4] */
    {   /* 006963b2 ADD ECX,0x6ec */
        uint32_t a_ = c->r[1], b_ = 0x6ecu;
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
    {   /* 006963b8 CALL 0x668f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6963bdu);
        recomp_call(c, 0x668f40u);
    }
    c->eip = 0x6963b8u; recomp_jump(c, 0x6963bdu); return;
}
__attribute__((noinline)) void fn_006963bd(X86 *RECOMP_CTX c) {
    {   /* 006963bd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6963bfu; recomp_jump(c, 0x696766u); return; }  /* 006963bf JNE 0x696766 */
    c->eip = 0x6963bfu; recomp_jump(c, 0x6963c5u); return;
}
__attribute__((noinline)) void fn_006963c5(X86 *RECOMP_CTX c) {
    {   /* 006963c5 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(0xad51b0u);  /* 006963c7 MOV ECX,dword ptr [0xad51b0] */
    c->r[2] = rd32((c->r[1] + 0x5cu));  /* 006963cd MOV EDX,dword ptr [ECX + 0x5c] */
    c->r[0] = rd32((c->r[2] + 0xd0u));  /* 006963d0 MOV EAX,dword ptr [EDX + 0xd0] */
    wr8((c->r[4] + 0x54u), (uint8_t)(0x1u));  /* 006963d6 MOV byte ptr [ESP + 0x54],0x1 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 006963db MOV dword ptr [ESP + 0x20],0x0 */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 006963e3 MOV dword ptr [ESP + 0x24],EDX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 006963e7 MOV dword ptr [ESP + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x6963ebu; recomp_jump(c, 0x696766u); return; }  /* 006963eb JE 0x696766 */
    c->eip = 0x6963ebu; recomp_jump(c, 0x6963f1u); return;
}
__attribute__((noinline)) void fn_006963f1(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[5]);  /* 006963f1 MOV EBX,dword ptr [EBP] */
    {   /* 006963f4 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6963f6u; recomp_jump(c, 0x696766u); return; }  /* 006963f6 JE 0x696766 */
    c->eip = 0x6963f6u; recomp_jump(c, 0x6963fcu); return;
}
__attribute__((noinline)) void fn_006963fc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[3]);  /* 006963fc MOV EDI,dword ptr [EBX] */
    c->r[1] = (uint32_t)(rd8((c->r[7] + 0x43u)));  /* 006963fe MOVZX ECX,byte ptr [EDI + 0x43] */
    c->r[0] = (uint32_t)(rd8((c->r[7] + 0x42u)));  /* 00696402 MOVZX EAX,byte ptr [EDI + 0x42] */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[1]));  /* 00696406 MOV dword ptr [ESP + 0x50],ECX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0069640a MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x50u)));  /* 0069640e FILD dword ptr [ESP + 0x50] */
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 00696412 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 00696415 TEST EAX,0xffff */
        uint32_t r_ = (c->r[0] & 0xffffu) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069641a FMUL float ptr [0xa33e68] */
        double v_ = (double)rdf32(0xa33e68u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00696420 FSTP float ptr [ESP + 0x50] */
        wrf32((c->r[4] + 0x50u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 00696424 FILD dword ptr [ESP + 0x14] */
    {   /* 00696428 FMUL float ptr [0xa33e68] */
        double v_ = (double)rdf32(0xa33e68u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0069642e FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x696432u; recomp_jump(c, 0x69644cu); return; }  /* 00696432 JE 0x69644c */
    c->eip = 0x696432u; recomp_jump(c, 0x696434u); return;
}
__attribute__((noinline)) void fn_00696434(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[2] + 0x10u));  /* 00696434 MOV ECX,dword ptr [EDX + 0x10] */
    {   /* 00696437 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x696439u; recomp_jump(c, 0x69644cu); return; }  /* 00696439 JE 0x69644c */
    c->eip = 0x696439u; recomp_jump(c, 0x69643bu); return;
}
__attribute__((noinline)) void fn_0069643b(X86 *RECOMP_CTX c) {
    {   /* 0069643b TEST byte ptr [ECX + 0x53],AL */
        uint32_t r_ = (rd8((c->r[1] + 0x53u)) & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69643eu; recomp_jump(c, 0x69644cu); return; }  /* 0069643e JNE 0x69644c */
    c->eip = 0x69643eu; recomp_jump(c, 0x696440u); return;
}
__attribute__((noinline)) void fn_00696440(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 00696440 MOV EBP,dword ptr [EBP + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 00696443 MOV dword ptr [ESP + 0x18],EBP */
    c->eip = 0x696447u; recomp_jump(c, 0x69675eu); return;  /* 00696447 JMP 0x69675e */
}
__attribute__((noinline)) void fn_0069644c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0069644c FLD float ptr [ESP + 0x14] */
    {   /* 00696450 FSUB float ptr [ESP + 0x50] */
        double v_ = (double)rdf32((c->r[4] + 0x50u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 00696454 FABS */
    {   /* 00696456 FCOMP float ptr [0xa33e68] */
        fcom(c, ST(c, 0), (double)rdf32(0xa33e68u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0069645c FNSTSW AX */
    {   /* 0069645e TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x696461u; recomp_jump(c, 0x6964c9u); return; }  /* 00696461 JNE 0x6964c9 */
    c->eip = 0x696461u; recomp_jump(c, 0x696463u); return;
}
__attribute__((noinline)) void fn_00696463(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 00696463 FLD float ptr [ESP + 0x50] */
    {   /* 00696467 FCOMP float ptr [ESP + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0069646b FNSTSW AX */
    {   /* 0069646d TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x696470u; recomp_jump(c, 0x696490u); return; }  /* 00696470 JP 0x696490 */
    c->eip = 0x696470u; recomp_jump(c, 0x696472u); return;
}
__attribute__((noinline)) void fn_00696472(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 00696472 FLD float ptr [ESP + 0x50] */
    {   /* 00696476 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0069647a FNSTSW AX */
    {   /* 0069647c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69647fu; recomp_jump(c, 0x6964bdu); return; }  /* 0069647f JE 0x6964bd */
    c->eip = 0x69647fu; recomp_jump(c, 0x696481u); return;
}
__attribute__((noinline)) void fn_00696481(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 00696481 FLD float ptr [ESP + 0x14] */
    {   /* 00696485 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00696489 FNSTSW AX */
    {   /* 0069648b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x69648eu; recomp_jump(c, 0x6964bdu); return; }  /* 0069648e JNP 0x6964bd */
    c->eip = 0x69648eu; recomp_jump(c, 0x696490u); return;
}
__attribute__((noinline)) void fn_00696490(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 00696490 FLD float ptr [ESP + 0x50] */
    {   /* 00696494 FCOMP float ptr [ESP + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00696498 FNSTSW AX */
    {   /* 0069649a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69649du; recomp_jump(c, 0x6964c9u); return; }  /* 0069649d JNE 0x6964c9 */
    c->eip = 0x69649du; recomp_jump(c, 0x69649fu); return;
}
__attribute__((noinline)) void fn_0069649f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 0069649f FLD float ptr [ESP + 0x50] */
    {   /* 006964a3 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006964a7 FNSTSW AX */
    {   /* 006964a9 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6964acu; recomp_jump(c, 0x6964c9u); return; }  /* 006964ac JNE 0x6964c9 */
    c->eip = 0x6964acu; recomp_jump(c, 0x6964aeu); return;
}
__attribute__((noinline)) void fn_006964ae(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 006964ae FLD float ptr [ESP + 0x14] */
    {   /* 006964b2 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006964b6 FNSTSW AX */
    {   /* 006964b8 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6964bbu; recomp_jump(c, 0x6964c9u); return; }  /* 006964bb JP 0x6964c9 */
    c->eip = 0x6964bbu; recomp_jump(c, 0x6964bdu); return;
}
__attribute__((noinline)) void fn_006964bd(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 006964bd MOV EBP,dword ptr [EBP + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 006964c0 MOV dword ptr [ESP + 0x18],EBP */
    c->eip = 0x6964c4u; recomp_jump(c, 0x69675eu); return;  /* 006964c4 JMP 0x69675e */
}
__attribute__((noinline)) void fn_006964c9(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[7] + 0x38u);  /* 006964c9 LEA EBP,dword ptr [EDI + 0x38] */
    c->r[1] = c->r[5];  /* 006964cc MOV ECX,EBP */
    c->r[2] = rd32(c->r[1]);  /* 006964ce MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 006964d0 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 006964d3 TEST AL,0x40 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x40u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 006964d5 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[2]));  /* 006964d8 MOV dword ptr [ESP + 0x40],EDX */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 006964dc MOV dword ptr [ESP + 0x48],ECX */
    if (c->eflags_zf) { c->eip = 0x6964e0u; recomp_jump(c, 0x69659eu); return; }  /* 006964e0 JE 0x69659e */
    c->eip = 0x6964e0u; recomp_jump(c, 0x6964e6u); return;
}
__attribute__((noinline)) void fn_006964e6(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[5];  /* 006964e6 MOV EDX,EBP */
    c->r[0] = rd32(c->r[2]);  /* 006964e8 MOV EAX,dword ptr [EDX] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 006964ea MOV dword ptr [ESP + 0x40],EAX */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 006964ee MOV EAX,dword ptr [EDX + 0x4] */
    {   /* 006964f1 TEST AL,0x10 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 006964f3 MOV ECX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 006964f6 MOV dword ptr [ESP + 0x48],ECX */
    if (c->eflags_zf) { c->eip = 0x6964fau; recomp_jump(c, 0x69659eu); return; }  /* 006964fa JE 0x69659e */
    c->eip = 0x6964fau; recomp_jump(c, 0x696500u); return;
}
__attribute__((noinline)) void fn_00696500(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 00696500 MOV EAX,dword ptr [EDI + 0xc] */
    {   /* 00696503 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00696504 MOV ECX,ESI */
    {   /* 00696506 CALL 0x694ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69650bu);
        recomp_call(c, 0x694ec0u);
    }
    c->eip = 0x696506u; recomp_jump(c, 0x69650bu); return;
}
__attribute__((noinline)) void fn_0069650b(X86 *RECOMP_CTX c) {
    {   /* 0069650b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69650du; recomp_jump(c, 0x69659eu); return; }  /* 0069650d JNE 0x69659e */
    c->eip = 0x69650du; recomp_jump(c, 0x696513u); return;
}
__attribute__((noinline)) void fn_00696513(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 00696513 MOV EAX,dword ptr [EDI + 0xc] */
    {   /* 00696516 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696518 PUSH 0x811 */
        uint32_t v_ = 0x811u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069651d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0069651e MOV ECX,ESI */
    {   /* 00696520 CALL 0x6953c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x696525u);
        recomp_call(c, 0x6953c0u);
    }
    c->eip = 0x696520u; recomp_jump(c, 0x696525u); return;
}
__attribute__((noinline)) void fn_00696525(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2f0u));  /* 00696525 MOV ECX,dword ptr [ESI + 0x2f0] */
    c->r[2] = (c->r[4] + 0x20u);  /* 0069652b LEA EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 0069652f MOV dword ptr [ESP + 0x50],EAX */
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 00696533 MOV EAX,dword ptr [EDI + 0xc] */
    {   /* 00696536 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696537 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696538 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x69653du);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x696538u; recomp_jump(c, 0x69653du); return;
}
__attribute__((noinline)) void fn_0069653d(X86 *RECOMP_CTX c) {
    {   /* 0069653d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69653fu; recomp_jump(c, 0x69658du); return; }  /* 0069653f JE 0x69658d */
    c->eip = 0x69653fu; recomp_jump(c, 0x696541u); return;
}
__attribute__((noinline)) void fn_00696541(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 00696541 MOV EAX,dword ptr [EBX + 0x4] */
    c->r[5] = rd32((c->r[4] + 0x20u));  /* 00696544 MOV EBP,dword ptr [ESP + 0x20] */
    {   /* 00696548 AND EAX,0xffff */
        uint32_t r_ = (c->r[0] & 0xffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[5];  /* 0069654d MOV ECX,EBP */
    wr32((c->r[5] + 0x34u), (uint32_t)(c->r[0]));  /* 0069654f MOV dword ptr [EBP + 0x34],EAX */
    {   /* 00696552 CALL 0x69dd40 */
        c->r[4] -= 4; wr32(c->r[4], 0x696557u);
        recomp_call(c, 0x69dd40u);
    }
    c->eip = 0x696552u; recomp_jump(c, 0x696557u); return;
}
__attribute__((noinline)) void fn_00696557(X86 *RECOMP_CTX c) {
    {   /* 00696557 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x696559u; recomp_jump(c, 0x696577u); return; }  /* 00696559 JNE 0x696577 */
    c->eip = 0x696559u; recomp_jump(c, 0x69655bu); return;
}
__attribute__((noinline)) void fn_0069655b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x3cu));  /* 0069655b MOV ECX,dword ptr [EBP + 0x3c] */
    {   /* 0069655e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0069655f MOV ECX,EBP */
    wr16((c->r[5] + 0x46u), (uint16_t)(0x2710u));  /* 00696561 MOV word ptr [EBP + 0x46],0x2710 */
    {   /* 00696567 CALL 0x69d9b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69656cu);
        recomp_call(c, 0x69d9b0u);
    }
    c->eip = 0x696567u; recomp_jump(c, 0x69656cu); return;
}
__attribute__((noinline)) void fn_0069656c(X86 *RECOMP_CTX c) {
    {   /* 0069656c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0069656e MOV ECX,EBP */
    {   /* 00696570 CALL 0x69d830 */
        c->r[4] -= 4; wr32(c->r[4], 0x696575u);
        recomp_call(c, 0x69d830u);
    }
    c->eip = 0x696570u; recomp_jump(c, 0x696575u); return;
}
__attribute__((noinline)) void fn_00696575(X86 *RECOMP_CTX c) {
    c->eip = 0x696575u; recomp_jump(c, 0x69658du); return;  /* 00696575 JMP 0x69658d */
}
__attribute__((noinline)) void fn_00696577(X86 *RECOMP_CTX c) {
    {   /* 00696577 PUSH 0x1388 */
        uint32_t v_ = 0x1388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0x4bu), (uint8_t)(0x1u));  /* 0069657c MOV byte ptr [EBP + 0x4b],0x1 */
    c->r[2] = rd32((c->r[7] + 0xcu));  /* 00696580 MOV EDX,dword ptr [EDI + 0xc] */
    {   /* 00696583 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696585 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00696586 MOV ECX,ESI */
    {   /* 00696588 CALL 0x694560 */
        c->r[4] -= 4; wr32(c->r[4], 0x69658du);
        recomp_call(c, 0x694560u);
    }
    c->eip = 0x696588u; recomp_jump(c, 0x69658du); return;
}
__attribute__((noinline)) void fn_0069658d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x50u));  /* 0069658d MOV EDI,dword ptr [ESP + 0x50] */
    {   /* 00696591 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x696593u; recomp_jump(c, 0x69674bu); return; }  /* 00696593 JE 0x69674b */
    c->eip = 0x696593u; recomp_jump(c, 0x696599u); return;
}
__attribute__((noinline)) void fn_00696599(X86 *RECOMP_CTX c) {
    c->eip = 0x696599u; recomp_jump(c, 0x69673bu); return;  /* 00696599 JMP 0x69673b */
}
__attribute__((noinline)) void fn_0069659e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0069659e MOV ECX,EBP */
    c->r[2] = rd32(c->r[1]);  /* 006965a0 MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 006965a2 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 006965a5 TEST AL,0x10 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 006965a7 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[2]));  /* 006965aa MOV dword ptr [ESP + 0x40],EDX */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 006965ae MOV dword ptr [ESP + 0x48],ECX */
    if (!c->eflags_zf) { c->eip = 0x6965b2u; recomp_jump(c, 0x69674bu); return; }  /* 006965b2 JNE 0x69674b */
    c->eip = 0x6965b2u; recomp_jump(c, 0x6965b8u); return;
}
__attribute__((noinline)) void fn_006965b8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x8u));  /* 006965b8 MOV EDX,dword ptr [EBX + 0x8] */
    fpush_int(c, (int32_t)rd32((c->r[3] + 0x8u)));  /* 006965bb FILD dword ptr [EBX + 0x8] */
    {   /* 006965be TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x6965c0u; recomp_jump(c, 0x6965c8u); return; }  /* 006965c0 JGE 0x6965c8 */
    c->eip = 0x6965c0u; recomp_jump(c, 0x6965c2u); return;
}
__attribute__((noinline)) void fn_006965c2(X86 *RECOMP_CTX c) {
    {   /* 006965c2 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x6965c2u; recomp_jump(c, 0x6965c8u); return;
}
__attribute__((noinline)) void fn_006965c8(X86 *RECOMP_CTX c) {
    {   /* 006965c8 FMUL float ptr [0xa33e7c] */
        double v_ = (double)rdf32(0xa33e7cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006965ce PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006965d0 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006965d6 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006965da CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6965dfu);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x6965dau; recomp_jump(c, 0x6965dfu); return;
}
__attribute__((noinline)) void fn_006965df(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[0]));  /* 006965df MOV dword ptr [ESP + 0x54],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x54u)));  /* 006965e3 FILD dword ptr [ESP + 0x54] */
    {   /* 006965e7 ADD ESP,0x4 */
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
    {   /* 006965ea FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006965f0 FCOMP float ptr [ESP + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006965f4 FNSTSW AX */
    {   /* 006965f6 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6965f9u; recomp_jump(c, 0x69674bu); return; }  /* 006965f9 JP 0x69674b */
    c->eip = 0x6965f9u; recomp_jump(c, 0x6965ffu); return;
}
__attribute__((noinline)) void fn_006965ff(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0xcu));  /* 006965ff MOV EDI,dword ptr [EDI + 0xc] */
    c->r[1] = c->r[5];  /* 00696602 MOV ECX,EBP */
    c->r[2] = rd32(c->r[1]);  /* 00696604 MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 00696606 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 00696609 TEST AL,0x40 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x40u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0069660b MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 0069660e MOV dword ptr [ESP + 0x48],ECX */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[2]));  /* 00696612 MOV dword ptr [ESP + 0x40],EDX */
    c->r[1] = c->r[6];  /* 00696616 MOV ECX,ESI */
    {   /* 00696618 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x69661au; recomp_jump(c, 0x696623u); return; }  /* 0069661a JE 0x696623 */
    c->eip = 0x69661au; recomp_jump(c, 0x69661cu); return;
}
__attribute__((noinline)) void fn_0069661c(X86 *RECOMP_CTX c) {
    {   /* 0069661c PUSH 0x901 */
        uint32_t v_ = 0x901u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696621u; recomp_jump(c, 0x696628u); return;  /* 00696621 JMP 0x696628 */
}
__attribute__((noinline)) void fn_00696623(X86 *RECOMP_CTX c) {
    {   /* 00696623 PUSH 0x902 */
        uint32_t v_ = 0x902u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696623u; recomp_jump(c, 0x696628u); return;
}
__attribute__((noinline)) void fn_00696628(X86 *RECOMP_CTX c) {
    {   /* 00696628 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696629 CALL 0x6953c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69662eu);
        recomp_call(c, 0x6953c0u);
    }
    c->eip = 0x696629u; recomp_jump(c, 0x69662eu); return;
}
__attribute__((noinline)) void fn_0069662e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0069662e MOV EDI,EAX */
    {   /* 00696630 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x696632u; recomp_jump(c, 0x69674bu); return; }  /* 00696632 JE 0x69674b */
    c->eip = 0x696632u; recomp_jump(c, 0x696638u); return;
}
__attribute__((noinline)) void fn_00696638(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 00696638 MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 0069663b TEST AL,0x40 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x40u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(c->r[5]);  /* 0069663d MOV EDX,dword ptr [EBP] */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 00696640 MOV ECX,dword ptr [EBP + 0x8] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[2]));  /* 00696643 MOV dword ptr [ESP + 0x40],EDX */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 00696647 MOV dword ptr [ESP + 0x48],ECX */
    if (!c->eflags_zf) { c->eip = 0x69664bu; recomp_jump(c, 0x696732u); return; }  /* 0069664b JNE 0x696732 */
    c->eip = 0x69664bu; recomp_jump(c, 0x696651u); return;
}
__attribute__((noinline)) void fn_00696651(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00696651 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 00696657 MOV EDX,dword ptr [ECX] */
    {   /* 00696659 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x69665fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x696659u; recomp_jump(c, 0x69665fu); return;
}
__attribute__((noinline)) void fn_0069665f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0069665f MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00696661 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00696664 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00696667 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 00696669 MOV dword ptr [ESP + 0x2c],ECX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 0069666d MOV dword ptr [ESP + 0x30],EDX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 00696671 MOV dword ptr [ESP + 0x34],EAX */
    {   /* 00696675 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69667au);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x696675u; recomp_jump(c, 0x69667au); return;
}
__attribute__((noinline)) void fn_0069667a(X86 *RECOMP_CTX c) {
    {   /* 0069667a AND EAX,0x80000001 */
        uint32_t r_ = (c->r[0] & 0x80000001u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x69667fu; recomp_jump(c, 0x696686u); return; }  /* 0069667f JNS 0x696686 */
    c->eip = 0x69667fu; recomp_jump(c, 0x696681u); return;
}
__attribute__((noinline)) void fn_00696681(X86 *RECOMP_CTX c) {
    {   /* 00696681 DEC EAX */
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
    {   /* 00696682 OR EAX,0xfffffffe */
        uint32_t r_ = (c->r[0] | 0xfffffffeu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00696685 INC EAX */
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
    c->eip = 0x696685u; recomp_jump(c, 0x696686u); return;
}
__attribute__((noinline)) void fn_00696686(X86 *RECOMP_CTX c) {
    {   /* 00696686 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696687 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696689 CALL 0x5037a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69668eu);
        recomp_call(c, 0x5037a0u);
    }
    c->eip = 0x696689u; recomp_jump(c, 0x69668eu); return;
}
__attribute__((noinline)) void fn_0069668e(X86 *RECOMP_CTX c) {
    {   /* 0069668e FMUL float ptr [0xa2aea0] */
        double v_ = (double)rdf32(0xa2aea0u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00696694 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696696 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0069669a CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69669fu);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x69669au; recomp_jump(c, 0x69669fu); return;
}
__attribute__((noinline)) void fn_0069669f(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[0]));  /* 0069669f MOV dword ptr [ESP + 0x60],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x60u)));  /* 006966a3 FILD dword ptr [ESP + 0x60] */
    {   /* 006966a7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006966a9 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006966af FMUL float ptr [0x9fb170] */
        double v_ = (double)rdf32(0x9fb170u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006966b5 FADD float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006966b9 FADD float ptr [ESP + 0x3c] */
        double v_ = (double)rdf32((c->r[4] + 0x3cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006966bd FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006966c1 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6966c6u);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x6966c1u; recomp_jump(c, 0x6966c6u); return;
}
__attribute__((noinline)) void fn_006966c6(X86 *RECOMP_CTX c) {
    {   /* 006966c6 AND EAX,0x80000001 */
        uint32_t r_ = (c->r[0] & 0x80000001u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x6966cbu; recomp_jump(c, 0x6966d2u); return; }  /* 006966cb JNS 0x6966d2 */
    c->eip = 0x6966cbu; recomp_jump(c, 0x6966cdu); return;
}
__attribute__((noinline)) void fn_006966cd(X86 *RECOMP_CTX c) {
    {   /* 006966cd DEC EAX */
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
    {   /* 006966ce OR EAX,0xfffffffe */
        uint32_t r_ = (c->r[0] | 0xfffffffeu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006966d1 INC EAX */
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
    c->eip = 0x6966d1u; recomp_jump(c, 0x6966d2u); return;
}
__attribute__((noinline)) void fn_006966d2(X86 *RECOMP_CTX c) {
    {   /* 006966d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006966d3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006966d5 CALL 0x5037a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6966dau);
        recomp_call(c, 0x5037a0u);
    }
    c->eip = 0x6966d5u; recomp_jump(c, 0x6966dau); return;
}
__attribute__((noinline)) void fn_006966da(X86 *RECOMP_CTX c) {
    {   /* 006966da FMUL float ptr [0xa2aea0] */
        double v_ = (double)rdf32(0xa2aea0u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006966e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006966e2 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006966e6 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6966ebu);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x6966e6u; recomp_jump(c, 0x6966ebu); return;
}
__attribute__((noinline)) void fn_006966eb(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[0]));  /* 006966eb MOV dword ptr [ESP + 0x70],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x70u)));  /* 006966ef FILD dword ptr [ESP + 0x70] */
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 006966f3 MOV EAX,dword ptr [ESP + 0x48] */
    {   /* 006966f7 ADD ESP,0x20 */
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
    {   /* 006966fa FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00696700 FMUL float ptr [0x9fb170] */
        double v_ = (double)rdf32(0x9fb170u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00696706 FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0069670a FADD float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0069670e FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00696712 MOV EDX,dword ptr [ESP + 0x2c] */
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f7048u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00696720 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00696724 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00696728 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696729 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069672a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0069672b MOV ECX,EDI */
    {   /* 0069672d CALL 0x69e050 */
        c->r[4] -= 4; wr32(c->r[4], 0x696732u);
        recomp_call(c, 0x69e050u);
    }
    c->eip = 0x69672du; recomp_jump(c, 0x696732u); return;
}
__attribute__((noinline)) void fn_00696732(X86 *RECOMP_CTX c) {
    {   /* 00696732 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00696734 MOV ECX,EDI */
    {   /* 00696736 CALL 0x69de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x69673bu);
        recomp_call(c, 0x69de90u);
    }
    c->eip = 0x696736u; recomp_jump(c, 0x69673bu); return;
}
__attribute__((noinline)) void fn_0069673b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0069673b MOV ECX,EDI */
    {   /* 0069673d CALL 0x69de60 */
        c->r[4] -= 4; wr32(c->r[4], 0x696742u);
        recomp_call(c, 0x69de60u);
    }
    c->eip = 0x69673du; recomp_jump(c, 0x696742u); return;
}
__attribute__((noinline)) void fn_00696742(X86 *RECOMP_CTX c) {
    {   /* 00696742 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696743 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x696748u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x696743u; recomp_jump(c, 0x696748u); return;
}
__attribute__((noinline)) void fn_00696748(X86 *RECOMP_CTX c) {
    {   /* 00696748 ADD ESP,0x4 */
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
    c->eip = 0x696748u; recomp_jump(c, 0x69674bu); return;
}
__attribute__((noinline)) void fn_0069674b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0069674b MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0069674f MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 00696752 MOV dword ptr [ESP + 0x18],EDX */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 00696756 MOV EDX,dword ptr [ESP + 0x24] */
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0069675a MOV EBP,dword ptr [ESP + 0x18] */
    c->eip = 0x69675au; recomp_jump(c, 0x69675eu); return;
}
__attribute__((noinline)) void fn_0069675e(X86 *RECOMP_CTX c) {
    {   /* 0069675e TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x696760u; recomp_jump(c, 0x6963f1u); return; }  /* 00696760 JNE 0x6963f1 */
    c->eip = 0x696760u; recomp_jump(c, 0x696766u); return;
}
__attribute__((noinline)) void fn_00696766(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00696766 MOV ECX,ESI */
    {   /* 00696768 CALL 0x6933e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69676du);
        recomp_call(c, 0x6933e0u);
    }
    c->eip = 0x696768u; recomp_jump(c, 0x69676du); return;
}
__attribute__((noinline)) void fn_0069676d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x6cu))) & 0xffu);  /* 0069676d MOV AL,byte ptr [ESI + 0x6c] */
    {   /* 00696770 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x696772u; recomp_jump(c, 0x6967fcu); return; }  /* 00696772 JNS 0x6967fc */
    c->eip = 0x696772u; recomp_jump(c, 0x696778u); return;
}
__attribute__((noinline)) void fn_00696778(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2f0u));  /* 00696778 MOV ECX,dword ptr [ESI + 0x2f0] */
    {   /* 0069677e CALL 0x72f910 */
        c->r[4] -= 4; wr32(c->r[4], 0x696783u);
        recomp_call(c, 0x72f910u);
    }
    c->eip = 0x69677eu; recomp_jump(c, 0x696783u); return;
}
__attribute__((noinline)) void fn_00696783(X86 *RECOMP_CTX c) {
    {   /* 00696783 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 00696785 MOV dword ptr [ESP + 0x50],EAX */
    if (c->eflags_zf) { c->eip = 0x696789u; recomp_jump(c, 0x6967fcu); return; }  /* 00696789 JE 0x6967fc */
    c->eip = 0x696789u; recomp_jump(c, 0x69678bu); return;
}
__attribute__((noinline)) void fn_0069678b(X86 *RECOMP_CTX c) {
    c->eip = 0x69678bu; recomp_jump(c, 0x696790u); return;  /* 0069678b JMP 0x696790 */
}
__attribute__((noinline)) void fn_00696790(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00696790 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00696794 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 00696795 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 00696799 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2f0u));  /* 0069679a MOV ECX,dword ptr [ESI + 0x2f0] */
    c->r[2] = (c->r[4] + 0x58u);  /* 006967a0 LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 006967a4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006967a5 CALL 0x6e0fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6967aau);
        recomp_call(c, 0x6e0fb0u);
    }
    c->eip = 0x6967a5u; recomp_jump(c, 0x6967aau); return;
}
__attribute__((noinline)) void fn_006967aa(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 006967aa MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 006967ae TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6967b0u; recomp_jump(c, 0x6967f4u); return; }  /* 006967b0 JE 0x6967f4 */
    c->eip = 0x6967b0u; recomp_jump(c, 0x6967b2u); return;
}
__attribute__((noinline)) void fn_006967b2(X86 *RECOMP_CTX c) {
    {   /* 006967b2 TEST byte ptr [EDI],0x2 */
        uint32_t r_ = (rd8(c->r[7]) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6967b5u; recomp_jump(c, 0x6967f4u); return; }  /* 006967b5 JE 0x6967f4 */
    c->eip = 0x6967b5u; recomp_jump(c, 0x6967b7u); return;
}
__attribute__((noinline)) void fn_006967b7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 006967b7 MOV ECX,EDI */
    {   /* 006967b9 CALL 0x69d990 */
        c->r[4] -= 4; wr32(c->r[4], 0x6967beu);
        recomp_call(c, 0x69d990u);
    }
    c->eip = 0x6967b9u; recomp_jump(c, 0x6967beu); return;
}
__attribute__((noinline)) void fn_006967be(X86 *RECOMP_CTX c) {
    {   /* 006967be TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6967c0u; recomp_jump(c, 0x6967f4u); return; }  /* 006967c0 JE 0x6967f4 */
    c->eip = 0x6967c0u; recomp_jump(c, 0x6967c2u); return;
}
__attribute__((noinline)) void fn_006967c2(X86 *RECOMP_CTX c) {
    {   /* 006967c2 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006967c7 MOV ECX,EDI */
    {   /* 006967c9 CALL 0x69d9b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6967ceu);
        recomp_call(c, 0x69d9b0u);
    }
    c->eip = 0x6967c9u; recomp_jump(c, 0x6967ceu); return;
}
__attribute__((noinline)) void fn_006967ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x98u));  /* 006967ce MOV EAX,dword ptr [ESI + 0x98] */
    {   /* 006967d4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006967d5 SUB ESP,0xc */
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
    c->r[0] = (c->r[6] + 0x74u);  /* 006967d8 LEA EAX,dword ptr [ESI + 0x74] */
    c->r[2] = rd32(c->r[0]);  /* 006967db MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[4];  /* 006967dd MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006967df MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006967e1 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006967e4 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006967e7 MOV dword ptr [ECX + 0x4],EDX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 006967ea MOV dword ptr [ECX + 0x8],EAX */
    c->r[1] = c->r[7];  /* 006967ed MOV ECX,EDI */
    {   /* 006967ef CALL 0x69dcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6967f4u);
        recomp_call(c, 0x69dcf0u);
    }
    c->eip = 0x6967efu; recomp_jump(c, 0x6967f4u); return;
}
__attribute__((noinline)) void fn_006967f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x50u));  /* 006967f4 MOV EAX,dword ptr [ESP + 0x50] */
    {   /* 006967f8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6967fau; recomp_jump(c, 0x696790u); return; }  /* 006967fa JNE 0x696790 */
    c->eip = 0x6967fau; recomp_jump(c, 0x6967fcu); return;
}
__attribute__((noinline)) void fn_006967fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2f0u));  /* 006967fc MOV ECX,dword ptr [ESI + 0x2f0] */
    {   /* 00696802 CALL 0x72f910 */
        c->r[4] -= 4; wr32(c->r[4], 0x696807u);
        recomp_call(c, 0x72f910u);
    }
    c->eip = 0x696802u; recomp_jump(c, 0x696807u); return;
}
__attribute__((noinline)) void fn_00696807(X86 *RECOMP_CTX c) {
    {   /* 00696807 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 00696809 MOV dword ptr [ESP + 0x50],EAX */
    if (c->eflags_zf) { c->eip = 0x69680du; recomp_jump(c, 0x696a7fu); return; }  /* 0069680d JE 0x696a7f */
    c->eip = 0x69680du; recomp_jump(c, 0x696813u); return;
}
__attribute__((noinline)) void fn_00696813(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00696813 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00696817 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2f0u));  /* 00696818 MOV ECX,dword ptr [ESI + 0x2f0] */
    c->r[2] = (c->r[4] + 0x20u);  /* 0069681e LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 00696822 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x58u);  /* 00696823 LEA EAX,dword ptr [ESP + 0x58] */
    {   /* 00696827 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696828 CALL 0x6e0fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69682du);
        recomp_call(c, 0x6e0fb0u);
    }
    c->eip = 0x696828u; recomp_jump(c, 0x69682du); return;
}
__attribute__((noinline)) void fn_0069682d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0069682d MOV EDI,dword ptr [ESP + 0x10] */
    c->r[0] = rd32(c->r[7]);  /* 00696831 MOV EAX,dword ptr [EDI] */
    {   /* 00696833 TEST AH,0x8 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x696836u; recomp_jump(c, 0x6968a6u); return; }  /* 00696836 JE 0x6968a6 */
    c->eip = 0x696836u; recomp_jump(c, 0x696838u); return;
}
__attribute__((noinline)) void fn_00696838(X86 *RECOMP_CTX c) {
    {   /* 00696838 TEST AL,0x10 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69683au; recomp_jump(c, 0x6968a6u); return; }  /* 0069683a JE 0x6968a6 */
    c->eip = 0x69683au; recomp_jump(c, 0x69683cu); return;
}
__attribute__((noinline)) void fn_0069683c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7ee8u);  /* 0069683c MOV EAX,dword ptr [0xad7ee8] */
    {   /* 00696841 SUB EAX,dword ptr [ESI + 0xc0] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[6] + 0xc0u));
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
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 00696847 CDQ */
    {   /* 00696848 XOR EAX,EDX */
        uint32_t r_ = (c->r[0] ^ c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069684a SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    {   /* 0069684c CMP EAX,0x1f4 */
        uint32_t a_ = c->r[0], b_ = 0x1f4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x696851u; recomp_jump(c, 0x6968a6u); return; }  /* 00696851 JLE 0x6968a6 */
    c->eip = 0x696851u; recomp_jump(c, 0x696853u); return;
}
__attribute__((noinline)) void fn_00696853(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 00696853 MOV EAX,dword ptr [0xad51d4] */
    {   /* 00696858 XOR DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] ^ (uint8_t)c->r[2]) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069685a ADD EAX,0x6ec */
        uint32_t a_ = c->r[0], b_ = 0x6ecu;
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
    wr8((c->r[4] + 0x54u), (uint8_t)(0x1u));  /* 0069685f MOV byte ptr [ESP + 0x54],0x1 */
    if (c->eflags_zf) { c->eip = 0x696864u; recomp_jump(c, 0x696883u); return; }  /* 00696864 JE 0x696883 */
    c->eip = 0x696864u; recomp_jump(c, 0x696866u); return;
}
__attribute__((noinline)) void fn_00696866(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 00696866 MOV ECX,dword ptr [EAX] */
    {   /* 00696868 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69686au; recomp_jump(c, 0x69687fu); return; }  /* 0069686a JE 0x69687f */
    c->eip = 0x69686au; recomp_jump(c, 0x69686cu); return;
}
__attribute__((noinline)) void fn_0069686c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[1]);  /* 0069686c MOV ECX,dword ptr [ECX] */
    c->r[1] = rd32((c->r[1] + 0xcu));  /* 0069686e MOV ECX,dword ptr [ECX + 0xc] */
    {   /* 00696871 CMP ECX,dword ptr [EDI + 0xc] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[7] + 0xcu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x696874u; recomp_jump(c, 0x696878u); return; }  /* 00696874 JNE 0x696878 */
    c->eip = 0x696874u; recomp_jump(c, 0x696876u); return;
}
__attribute__((noinline)) void fn_00696876(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00696876 MOV DL,0x1 */
    c->eip = 0x696876u; recomp_jump(c, 0x696878u); return;
}
__attribute__((noinline)) void fn_00696878(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00696878 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0069687b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69687du; recomp_jump(c, 0x696866u); return; }  /* 0069687d JNE 0x696866 */
    c->eip = 0x69687du; recomp_jump(c, 0x69687fu); return;
}
__attribute__((noinline)) void fn_0069687f(X86 *RECOMP_CTX c) {
    {   /* 0069687f TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x696881u; recomp_jump(c, 0x6968a6u); return; }  /* 00696881 JNE 0x6968a6 */
    c->eip = 0x696881u; recomp_jump(c, 0x696883u); return;
}
__attribute__((noinline)) void fn_00696883(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x4bu))) & 0xffu);  /* 00696883 MOV AL,byte ptr [EDI + 0x4b] */
    {   /* 00696886 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x696888u; recomp_jump(c, 0x6968a6u); return; }  /* 00696888 JNE 0x6968a6 */
    c->eip = 0x696888u; recomp_jump(c, 0x69688au); return;
}
__attribute__((noinline)) void fn_0069688a(X86 *RECOMP_CTX c) {
    {   /* 0069688a PUSH 0x1388 */
        uint32_t v_ = 0x1388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[7] + 0x4bu), (uint8_t)(0x1u));  /* 0069688f MOV byte ptr [EDI + 0x4b],0x1 */
    c->r[2] = rd32((c->r[7] + 0xcu));  /* 00696893 MOV EDX,dword ptr [EDI + 0xc] */
    {   /* 00696896 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696898 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00696899 MOV ECX,ESI */
    {   /* 0069689b CALL 0x694560 */
        c->r[4] -= 4; wr32(c->r[4], 0x6968a0u);
        recomp_call(c, 0x694560u);
    }
    c->eip = 0x69689bu; recomp_jump(c, 0x6968a0u); return;
}
__attribute__((noinline)) void fn_006968a0(X86 *RECOMP_CTX c) {
    {   /* 006968a0 OR dword ptr [EDI],0x100 */
        uint32_t ad_ = c->r[7];
        uint32_t r_ = (rd32(ad_) | 0x100u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6968a0u; recomp_jump(c, 0x6968a6u); return;
}
__attribute__((noinline)) void fn_006968a6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006968a6 MOV EAX,dword ptr [EDI] */
    {   /* 006968a8 TEST AL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6968aau; recomp_jump(c, 0x69697du); return; }  /* 006968aa JE 0x69697d */
    c->eip = 0x6968aau; recomp_jump(c, 0x6968b0u); return;
}
__attribute__((noinline)) void fn_006968b0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x20u);  /* 006968b0 LEA ECX,dword ptr [EDI + 0x20] */
    c->r[2] = rd32(c->r[1]);  /* 006968b3 MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 006968b5 MOV dword ptr [ESP + 0x28],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 006968b9 MOV EDX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 006968bc MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 006968bf MOV dword ptr [ESP + 0x2c],EDX */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 006968c3 MOV EDX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 006968c7 MOV dword ptr [ESP + 0x30],ECX */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 006968cb MOV ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 006968cf MOV dword ptr [ESP + 0x34],EDX */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 006968d3 MOV EDX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 006968d7 MOV dword ptr [ESP + 0x38],ECX */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 006968db MOV ECX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[2]));  /* 006968df MOV dword ptr [ESP + 0x3c],EDX */
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 006968e3 MOV EDX,dword ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[1]));  /* 006968e7 MOV dword ptr [ESP + 0x40],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 006968eb FLD float ptr [ESP + 0x40] */
    {   /* 006968ef FSUB float ptr [ESI + 0x74] */
        double v_ = (double)rdf32((c->r[6] + 0x74u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 006968f2 MOV ECX,dword ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[2]));  /* 006968f6 MOV dword ptr [ESP + 0x44],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 006968fa FLD float ptr [ESP + 0x44] */
    {   /* 006968fe FSUB float ptr [ESI + 0x78] */
        double v_ = (double)rdf32((c->r[6] + 0x78u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 00696901 MOV dword ptr [ESP + 0x48],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 00696905 FLD float ptr [ESP + 0x48] */
    c->r[2] = rd32((c->r[7] + 0x38u));  /* 00696909 MOV EDX,dword ptr [EDI + 0x38] */
    {   /* 0069690c TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069690e FSUB float ptr [ESI + 0x7c] */
        double v_ = (double)rdf32((c->r[6] + 0x7cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 2);  /* 00696911 FLD ST2 */
    {   /* 00696913 FMULP ST3 */
        fset(c, 3, fx87(c, ST(c, 3) * ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 00696915 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00696917 FMUL ST1 */
    {   /* 00696919 FADDP ST3 */
        fset(c, 3, fx87(c, ST(c, 3) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 1);  /* 0069691b FLD ST1 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0069691d FMUL ST2 */
    {   /* 0069691f FADDP ST3 */
        fset(c, 3, fx87(c, ST(c, 3) + ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 2);  /* 00696921 FXCH ST0,ST2 */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 00696923 FSQRT */
    {   /* 00696925 FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    fdrop(c);  /* 00696927 FSTP ST0 */
    fpush_int(c, (int32_t)rd32((c->r[7] + 0x38u)));  /* 00696929 FILD dword ptr [EDI + 0x38] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x69692cu; recomp_jump(c, 0x696934u); return; }  /* 0069692c JGE 0x696934 */
    c->eip = 0x69692cu; recomp_jump(c, 0x69692eu); return;
}
__attribute__((noinline)) void fn_0069692e(X86 *RECOMP_CTX c) {
    {   /* 0069692e FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x69692eu; recomp_jump(c, 0x696934u); return;
}
__attribute__((noinline)) void fn_00696934(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xad51cau)) & 0xffu);  /* 00696934 MOV CL,byte ptr [0xad51ca] */
    {   /* 0069693a TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69693cu; recomp_jump(c, 0x696948u); return; }  /* 0069693c JE 0x696948 */
    c->eip = 0x69693cu; recomp_jump(c, 0x69693eu); return;
}
__attribute__((noinline)) void fn_0069693e(X86 *RECOMP_CTX c) {
    {   /* 0069693e TEST AL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x696940u; recomp_jump(c, 0x696948u); return; }  /* 00696940 JNE 0x696948 */
    c->eip = 0x696940u; recomp_jump(c, 0x696942u); return;
}
__attribute__((noinline)) void fn_00696942(X86 *RECOMP_CTX c) {
    {   /* 00696942 FMUL float ptr [0x9f833c] */
        double v_ = (double)rdf32(0x9f833cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->eip = 0x696942u; recomp_jump(c, 0x696948u); return;
}
__attribute__((noinline)) void fn_00696948(X86 *RECOMP_CTX c) {
    fxch(c, 1);  /* 00696948 FXCH ST0,ST1 */
    {   /* 0069694a FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0069694c FNSTSW AX */
    fdrop(c);  /* 0069694e FSTP ST0 */
    {   /* 00696950 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x696953u; recomp_jump(c, 0x696959u); return; }  /* 00696953 JNE 0x696959 */
    c->eip = 0x696953u; recomp_jump(c, 0x696955u); return;
}
__attribute__((noinline)) void fn_00696955(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00696955 MOV BL,0x1 */
    c->eip = 0x696957u; recomp_jump(c, 0x69695bu); return;  /* 00696957 JMP 0x69695b */
}
__attribute__((noinline)) void fn_00696959(X86 *RECOMP_CTX c) {
    {   /* 00696959 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x696959u; recomp_jump(c, 0x69695bu); return;
}
__attribute__((noinline)) void fn_0069695b(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[3]));  /* 0069695b MOV byte ptr [ESP + 0x20],BL */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0069695f MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00696963 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00696964 MOV ECX,EDI */
    {   /* 00696966 CALL 0x69ddf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69696bu);
        recomp_call(c, 0x69ddf0u);
    }
    c->eip = 0x696966u; recomp_jump(c, 0x69696bu); return;
}
__attribute__((noinline)) void fn_0069696b(X86 *RECOMP_CTX c) {
    {   /* 0069696b TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69696du; recomp_jump(c, 0x69697du); return; }  /* 0069696d JE 0x69697d */
    c->eip = 0x69696du; recomp_jump(c, 0x69696fu); return;
}
__attribute__((noinline)) void fn_0069696f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0069696f MOV EAX,dword ptr [EDI] */
    {   /* 00696971 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x696974u; recomp_jump(c, 0x69697du); return; }  /* 00696974 JE 0x69697d */
    c->eip = 0x696974u; recomp_jump(c, 0x696976u); return;
}
__attribute__((noinline)) void fn_00696976(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00696976 MOV ECX,EDI */
    {   /* 00696978 CALL 0x69d960 */
        c->r[4] -= 4; wr32(c->r[4], 0x69697du);
        recomp_call(c, 0x69d960u);
    }
    c->eip = 0x696978u; recomp_jump(c, 0x69697du); return;
}
__attribute__((noinline)) void fn_0069697d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0069697d MOV ECX,EDI */
    {   /* 0069697f CALL 0x69d990 */
        c->r[4] -= 4; wr32(c->r[4], 0x696984u);
        recomp_call(c, 0x69d990u);
    }
    c->eip = 0x69697fu; recomp_jump(c, 0x696984u); return;
}
__attribute__((noinline)) void fn_00696984(X86 *RECOMP_CTX c) {
    {   /* 00696984 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x696986u; recomp_jump(c, 0x6969bfu); return; }  /* 00696986 JE 0x6969bf */
    c->eip = 0x696986u; recomp_jump(c, 0x696988u); return;
}
__attribute__((noinline)) void fn_00696988(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00696988 MOV ECX,EDI */
    {   /* 0069698a CALL 0x69dd40 */
        c->r[4] -= 4; wr32(c->r[4], 0x69698fu);
        recomp_call(c, 0x69dd40u);
    }
    c->eip = 0x69698au; recomp_jump(c, 0x69698fu); return;
}
__attribute__((noinline)) void fn_0069698f(X86 *RECOMP_CTX c) {
    {   /* 0069698f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x696991u; recomp_jump(c, 0x6969bfu); return; }  /* 00696991 JNE 0x6969bf */
    c->eip = 0x696991u; recomp_jump(c, 0x696993u); return;
}
__attribute__((noinline)) void fn_00696993(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x4bu))) & 0xffu);  /* 00696993 MOV AL,byte ptr [EDI + 0x4b] */
    {   /* 00696996 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x696998u; recomp_jump(c, 0x6969bfu); return; }  /* 00696998 JNE 0x6969bf */
    c->eip = 0x696998u; recomp_jump(c, 0x69699au); return;
}
__attribute__((noinline)) void fn_0069699a(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + 0x4bu), (uint8_t)(0x1u));  /* 0069699a MOV byte ptr [EDI + 0x4b],0x1 */
    c->r[0] = rd32(c->r[7]);  /* 0069699e MOV EAX,dword ptr [EDI] */
    {   /* 006969a0 TEST AL,0x20 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x20u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6969a2u; recomp_jump(c, 0x6969abu); return; }  /* 006969a2 JNE 0x6969ab */
    c->eip = 0x6969a2u; recomp_jump(c, 0x6969a4u); return;
}
__attribute__((noinline)) void fn_006969a4(X86 *RECOMP_CTX c) {
    {   /* 006969a4 OR EAX,0x100 */
        uint32_t r_ = (c->r[0] | 0x100u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 006969a9 MOV dword ptr [EDI],EAX */
    c->eip = 0x6969a9u; recomp_jump(c, 0x6969abu); return;
}
__attribute__((noinline)) void fn_006969ab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006969ab MOV EAX,dword ptr [EDI] */
    {   /* 006969ad TEST AH,0x8 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006969b0 PUSH 0x1388 */
        uint32_t v_ = 0x1388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006969b5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x6969b7u; recomp_jump(c, 0x696a0du); return; }  /* 006969b7 JNE 0x696a0d */
    c->eip = 0x6969b7u; recomp_jump(c, 0x6969b9u); return;
}
__attribute__((noinline)) void fn_006969b9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0xcu));  /* 006969b9 MOV EDX,dword ptr [EDI + 0xc] */
    {   /* 006969bc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x6969bdu; recomp_jump(c, 0x696a11u); return;  /* 006969bd JMP 0x696a11 */
}
__attribute__((noinline)) void fn_006969bf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 006969bf MOV ECX,EDI */
    {   /* 006969c1 CALL 0x69dd40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6969c6u);
        recomp_call(c, 0x69dd40u);
    }
    c->eip = 0x6969c1u; recomp_jump(c, 0x6969c6u); return;
}
__attribute__((noinline)) void fn_006969c6(X86 *RECOMP_CTX c) {
    {   /* 006969c6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6969c8u; recomp_jump(c, 0x696a18u); return; }  /* 006969c8 JE 0x696a18 */
    c->eip = 0x6969c8u; recomp_jump(c, 0x6969cau); return;
}
__attribute__((noinline)) void fn_006969ca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006969ca MOV EAX,dword ptr [EDI] */
    {   /* 006969cc TEST AL,0x10 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6969ceu; recomp_jump(c, 0x696a18u); return; }  /* 006969ce JE 0x696a18 */
    c->eip = 0x6969ceu; recomp_jump(c, 0x6969d0u); return;
}
__attribute__((noinline)) void fn_006969d0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x4bu))) & 0xffu);  /* 006969d0 MOV CL,byte ptr [EDI + 0x4b] */
    {   /* 006969d3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6969d5u; recomp_jump(c, 0x696a18u); return; }  /* 006969d5 JNE 0x696a18 */
    c->eip = 0x6969d5u; recomp_jump(c, 0x6969d7u); return;
}
__attribute__((noinline)) void fn_006969d7(X86 *RECOMP_CTX c) {
    {   /* 006969d7 CMP word ptr [EDI + 0x46],0x0 */
        uint32_t ad_ = (c->r[7] + 0x46u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6969dcu; recomp_jump(c, 0x696a18u); return; }  /* 006969dc JE 0x696a18 */
    c->eip = 0x6969dcu; recomp_jump(c, 0x6969deu); return;
}
__attribute__((noinline)) void fn_006969de(X86 *RECOMP_CTX c) {
    {   /* 006969de TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6969e1u; recomp_jump(c, 0x696a18u); return; }  /* 006969e1 JNE 0x696a18 */
    c->eip = 0x6969e1u; recomp_jump(c, 0x6969e3u); return;
}
__attribute__((noinline)) void fn_006969e3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad51cau)) & 0xffu);  /* 006969e3 MOV AL,byte ptr [0xad51ca] */
    {   /* 006969e8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6969eau; recomp_jump(c, 0x696a21u); return; }  /* 006969ea JNE 0x696a21 */
    c->eip = 0x6969eau; recomp_jump(c, 0x6969ecu); return;
}
__attribute__((noinline)) void fn_006969ec(X86 *RECOMP_CTX c) {
    {   /* 006969ec PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006969ee MOV ECX,EDI */
    {   /* 006969f0 CALL 0x69d830 */
        c->r[4] -= 4; wr32(c->r[4], 0x6969f5u);
        recomp_call(c, 0x69d830u);
    }
    c->eip = 0x6969f0u; recomp_jump(c, 0x6969f5u); return;
}
__attribute__((noinline)) void fn_006969f5(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + 0x4bu), (uint8_t)(0x1u));  /* 006969f5 MOV byte ptr [EDI + 0x4b],0x1 */
    c->r[0] = rd32(c->r[7]);  /* 006969f9 MOV EAX,dword ptr [EDI] */
    {   /* 006969fb TEST AH,0x8 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006969fe PUSH 0x1388 */
        uint32_t v_ = 0x1388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696a03 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x696a05u; recomp_jump(c, 0x696a0du); return; }  /* 00696a05 JE 0x696a0d */
    c->eip = 0x696a05u; recomp_jump(c, 0x696a07u); return;
}
__attribute__((noinline)) void fn_00696a07(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 00696a07 MOV EAX,dword ptr [EDI + 0xc] */
    {   /* 00696a0a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696a0bu; recomp_jump(c, 0x696a11u); return;  /* 00696a0b JMP 0x696a11 */
}
__attribute__((noinline)) void fn_00696a0d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 00696a0d MOV ECX,dword ptr [EDI + 0xc] */
    {   /* 00696a10 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696a10u; recomp_jump(c, 0x696a11u); return;
}
__attribute__((noinline)) void fn_00696a11(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00696a11 MOV ECX,ESI */
    {   /* 00696a13 CALL 0x694560 */
        c->r[4] -= 4; wr32(c->r[4], 0x696a18u);
        recomp_call(c, 0x694560u);
    }
    c->eip = 0x696a13u; recomp_jump(c, 0x696a18u); return;
}
__attribute__((noinline)) void fn_00696a18(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad51cau)) & 0xffu);  /* 00696a18 MOV AL,byte ptr [0xad51ca] */
    {   /* 00696a1d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x696a1fu; recomp_jump(c, 0x696a36u); return; }  /* 00696a1f JE 0x696a36 */
    c->eip = 0x696a1fu; recomp_jump(c, 0x696a21u); return;
}
__attribute__((noinline)) void fn_00696a21(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00696a21 MOV EAX,dword ptr [EDI] */
    {   /* 00696a23 TEST AH,0x8 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x696a26u; recomp_jump(c, 0x696a36u); return; }  /* 00696a26 JE 0x696a36 */
    c->eip = 0x696a26u; recomp_jump(c, 0x696a28u); return;
}
__attribute__((noinline)) void fn_00696a28(X86 *RECOMP_CTX c) {
    {   /* 00696a28 OR EAX,0x100 */
        uint32_t r_ = (c->r[0] | 0x100u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[7];  /* 00696a2d MOV ECX,EDI */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 00696a2f MOV dword ptr [EDI],EAX */
    {   /* 00696a31 CALL 0x69d960 */
        c->r[4] -= 4; wr32(c->r[4], 0x696a36u);
        recomp_call(c, 0x69d960u);
    }
    c->eip = 0x696a31u; recomp_jump(c, 0x696a36u); return;
}
__attribute__((noinline)) void fn_00696a36(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00696a36 MOV EAX,dword ptr [EDI] */
    {   /* 00696a38 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x696a3bu; recomp_jump(c, 0x696a73u); return; }  /* 00696a3b JE 0x696a73 */
    c->eip = 0x696a3bu; recomp_jump(c, 0x696a3du); return;
}
__attribute__((noinline)) void fn_00696a3d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00696a3d MOV ECX,EDI */
    {   /* 00696a3f CALL 0x69d990 */
        c->r[4] -= 4; wr32(c->r[4], 0x696a44u);
        recomp_call(c, 0x69d990u);
    }
    c->eip = 0x696a3fu; recomp_jump(c, 0x696a44u); return;
}
__attribute__((noinline)) void fn_00696a44(X86 *RECOMP_CTX c) {
    {   /* 00696a44 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x696a46u; recomp_jump(c, 0x696a73u); return; }  /* 00696a46 JNE 0x696a73 */
    c->eip = 0x696a46u; recomp_jump(c, 0x696a48u); return;
}
__attribute__((noinline)) void fn_00696a48(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00696a48 MOV EAX,dword ptr [EDI] */
    {   /* 00696a4a TEST AH,0x2 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x696a4du; recomp_jump(c, 0x696a73u); return; }  /* 00696a4d JNE 0x696a73 */
    c->eip = 0x696a4du; recomp_jump(c, 0x696a4fu); return;
}
__attribute__((noinline)) void fn_00696a4f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 00696a4f MOV EDI,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[6] + 0x2fcu));  /* 00696a53 MOV ECX,dword ptr [ESI + 0x2fc] */
    c->r[2] = (c->r[4] + 0x24u);  /* 00696a59 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 00696a5d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 00696a5e MOV dword ptr [ESP + 0x28],EDI */
    {   /* 00696a62 CALL 0x567b50 */
        c->r[4] -= 4; wr32(c->r[4], 0x696a67u);
        recomp_call(c, 0x567b50u);
    }
    c->eip = 0x696a62u; recomp_jump(c, 0x696a67u); return;
}
__attribute__((noinline)) void fn_00696a67(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2f4u));  /* 00696a67 MOV ECX,dword ptr [ESI + 0x2f4] */
    {   /* 00696a6d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696a6e CALL 0x6e2f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x696a73u);
        recomp_call(c, 0x6e2f60u);
    }
    c->eip = 0x696a6eu; recomp_jump(c, 0x696a73u); return;
}
__attribute__((noinline)) void fn_00696a73(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x50u));  /* 00696a73 MOV EAX,dword ptr [ESP + 0x50] */
    {   /* 00696a77 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x696a79u; recomp_jump(c, 0x696813u); return; }  /* 00696a79 JNE 0x696813 */
    c->eip = 0x696a79u; recomp_jump(c, 0x696a7fu); return;
}
__attribute__((noinline)) void fn_00696a7f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x300u));  /* 00696a7f MOV EAX,dword ptr [ESI + 0x300] */
    c->r[1] = rd32(c->r[0]);  /* 00696a85 MOV ECX,dword ptr [EAX] */
    {   /* 00696a87 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696a88 CALL dword ptr [ECX + 0x44] */
        uint32_t t_ = rd32((c->r[1] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x696a8bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x696a88u; recomp_jump(c, 0x696a8bu); return;
}
__attribute__((noinline)) void fn_00696a8b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x2fcu));  /* 00696a8b MOV EDX,dword ptr [ESI + 0x2fc] */
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 00696a91 MOV EAX,dword ptr [EDX + 0xc] */
    {   /* 00696a94 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x696a96u; recomp_jump(c, 0x696ae3u); return; }  /* 00696a96 JE 0x696ae3 */
    c->eip = 0x696a96u; recomp_jump(c, 0x696a98u); return;
}
__attribute__((noinline)) void fn_00696a98(X86 *RECOMP_CTX c) {
    c->eip = 0x696a98u; recomp_jump(c, 0x696aa0u); return;  /* 00696a98 JMP 0x696aa0 */
}
__attribute__((noinline)) void fn_00696aa0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x2fcu));  /* 00696aa0 MOV EDI,dword ptr [ESI + 0x2fc] */
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 00696aa6 MOV EAX,dword ptr [EDI + 0x4] */
    c->r[1] = rd32(c->r[0]);  /* 00696aa9 MOV ECX,dword ptr [EAX] */
    {   /* 00696aab XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00696aad CMP ECX,EDX */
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
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[1]));  /* 00696aaf MOV dword ptr [EDI + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x696ab2u; recomp_jump(c, 0x696ab9u); return; }  /* 00696ab2 JE 0x696ab9 */
    c->eip = 0x696ab2u; recomp_jump(c, 0x696ab4u); return;
}
__attribute__((noinline)) void fn_00696ab4(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 00696ab4 MOV dword ptr [ECX + 0x4],EDX */
    c->eip = 0x696ab7u; recomp_jump(c, 0x696abcu); return;  /* 00696ab7 JMP 0x696abc */
}
__attribute__((noinline)) void fn_00696ab9(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[2]));  /* 00696ab9 MOV dword ptr [EDI + 0x8],EDX */
    c->eip = 0x696ab9u; recomp_jump(c, 0x696abcu); return;
}
__attribute__((noinline)) void fn_00696abc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00696abc MOV EDX,dword ptr [EDI] */
    c->r[5] = rd32((c->r[0] + 0x8u));  /* 00696abe MOV EBP,dword ptr [EAX + 0x8] */
    {   /* 00696ac1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00696ac2 MOV ECX,EDI */
    {   /* 00696ac4 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x696ac7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x696ac4u; recomp_jump(c, 0x696ac7u); return;
}
__attribute__((noinline)) void fn_00696ac7(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0xcu));  /* 00696ac7 MOV EBX,dword ptr [EDI + 0xc] */
    {   /* 00696aca DEC EBX */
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
    {   /* 00696acb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00696acc MOV ECX,ESI */
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[3]));  /* 00696ace MOV dword ptr [EDI + 0xc],EBX */
    {   /* 00696ad1 CALL 0x694e50 */
        c->r[4] -= 4; wr32(c->r[4], 0x696ad6u);
        recomp_call(c, 0x694e50u);
    }
    c->eip = 0x696ad1u; recomp_jump(c, 0x696ad6u); return;
}
__attribute__((noinline)) void fn_00696ad6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2fcu));  /* 00696ad6 MOV EAX,dword ptr [ESI + 0x2fc] */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 00696adc MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 00696adf TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x696ae1u; recomp_jump(c, 0x696aa0u); return; }  /* 00696ae1 JNE 0x696aa0 */
    c->eip = 0x696ae1u; recomp_jump(c, 0x696ae3u); return;
}
__attribute__((noinline)) void fn_00696ae3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x54u))) & 0xffu);  /* 00696ae3 MOV AL,byte ptr [ESP + 0x54] */
    {   /* 00696ae7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x696ae9u; recomp_jump(c, 0x696af7u); return; }  /* 00696ae9 JE 0x696af7 */
    c->eip = 0x696ae9u; recomp_jump(c, 0x696aebu); return;
}
__attribute__((noinline)) void fn_00696aeb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7ee8u);  /* 00696aeb MOV ECX,dword ptr [0xad7ee8] */
    wr32((c->r[6] + 0xc0u), (uint32_t)(c->r[1]));  /* 00696af1 MOV dword ptr [ESI + 0xc0],ECX */
    c->eip = 0x696af1u; recomp_jump(c, 0x696af7u); return;
}
__attribute__((noinline)) void fn_00696af7(X86 *RECOMP_CTX c) {
    {   /* 00696af7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00696af8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00696af9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00696afa XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00696afc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00696afd ADD ESP,0x3c */
        uint32_t a_ = c->r[4], b_ = 0x3cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00696b00 RET 0x8 */
}
__attribute__((noinline)) void fn_00696b10(X86 *RECOMP_CTX c) {
    {   /* 00696b10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00696b11 MOV ESI,ECX */
    {   /* 00696b13 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696b14 PUSH 0x4000 */
        uint32_t v_ = 0x4000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = 0x1u;  /* 00696b19 MOV EDI,0x1 */
    wr32(c->r[6], (uint32_t)(0x0u));  /* 00696b1e MOV dword ptr [ESI],0x0 */
    wr32((c->r[6] + 0x4u), (uint32_t)(0x0u));  /* 00696b24 MOV dword ptr [ESI + 0x4],0x0 */
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 00696b2b MOV dword ptr [ESI + 0x8],0x0 */
    {   /* 00696b32 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x696b37u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x696b32u; recomp_jump(c, 0x696b37u); return;
}
__attribute__((noinline)) void fn_00696b37(X86 *RECOMP_CTX c) {
    {   /* 00696b37 PUSH 0x80 */
        uint32_t v_ = 0x80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 00696b3c MOV dword ptr [ESI + 0xc],EAX */
    wr32((c->r[6] + 0x10u), (uint32_t)(0x8u));  /* 00696b3f MOV dword ptr [ESI + 0x10],0x8 */
    {   /* 00696b46 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x696b4bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x696b46u; recomp_jump(c, 0x696b4bu); return;
}
__attribute__((noinline)) void fn_00696b4b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 00696b4b MOV dword ptr [ESI + 0x14],EAX */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 00696b4e MOV dword ptr [EAX],0x0 */
    {   /* 00696b54 ADD ESP,0x8 */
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
    c->r[0] = 0x4u;  /* 00696b57 MOV EAX,0x4 */
    c->r[4] = c->r[4];  /* 00696b5c LEA ESP,dword ptr [ESP] */
    c->eip = 0x696b5cu; recomp_jump(c, 0x696b60u); return;
}
__attribute__((noinline)) void fn_00696b60(X86 *RECOMP_CTX c) {
L_00696b60: ;
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 00696b60 MOV ECX,dword ptr [ESI + 0x14] */
    c->r[2] = rd32((c->r[1] + c->r[0] + 0xfffffffcu));  /* 00696b63 MOV EDX,dword ptr [ECX + EAX*0x1 + -0x4] */
    {   /* 00696b67 ADD ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    {   /* 00696b69 ADD EDX,EDI */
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
    {   /* 00696b6b ADD EAX,0x4 */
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
    c->r[7] = shl32_f(c, c->r[7], 0x1u);  /* 00696b6e SHL EDI,0x1 */
    {   /* 00696b70 CMP EAX,0x80 */
        uint32_t a_ = c->r[0], b_ = 0x80u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 00696b75 MOV dword ptr [ECX],EDX */
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x00696b60u); }  /* 00696b77 JL 0x696b60 */
    c->eip = 0x696b77u; recomp_jump(c, 0x696b79u); return;
}
__attribute__((noinline)) void fn_00696b79(X86 *RECOMP_CTX c) {
    {   /* 00696b79 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 00696b7a MOV EAX,ESI */
    {   /* 00696b7c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00696b7d RET */
}
__attribute__((noinline)) void fn_00696b80(X86 *RECOMP_CTX c) {
    {   /* 00696b80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00696b81 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 00696b83 MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 00696b86 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696b87 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x696b8cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x696b87u; recomp_jump(c, 0x696b8cu); return;
}
__attribute__((noinline)) void fn_00696b8c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 00696b8c MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 00696b8f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696b90 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x696b95u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x696b90u; recomp_jump(c, 0x696b95u); return;
}
__attribute__((noinline)) void fn_00696b95(X86 *RECOMP_CTX c) {
    {   /* 00696b95 ADD ESP,0x8 */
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
    {   /* 00696b98 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00696b99 RET */
}
__attribute__((noinline)) void fn_00696ba0(X86 *RECOMP_CTX c) {
    {   /* 00696ba0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00696ba1 MOV ESI,ECX */
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 00696ba3 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 00696ba6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00696ba7 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00696bab ADD EDX,EDI */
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
    {   /* 00696bad XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00696baf TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 00696bb1 MOV dword ptr [ESI + 0x4],EDX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x696bb4u; recomp_jump(c, 0x696c04u); return; }  /* 00696bb4 JBE 0x696c04 */
    c->eip = 0x696bb4u; recomp_jump(c, 0x696bb6u); return;
}
__attribute__((noinline)) void fn_00696bb6(X86 *RECOMP_CTX c) {
    {   /* 00696bb6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696bb7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696bb7u; recomp_jump(c, 0x696bb8u); return;
}
__attribute__((noinline)) void fn_00696bb8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 00696bb8 MOV ECX,dword ptr [ESI + 0x10] */
    {   /* 00696bbb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x696bbdu; recomp_jump(c, 0x696bcdu); return; }  /* 00696bbd JNE 0x696bcd */
    c->eip = 0x696bbdu; recomp_jump(c, 0x696bbfu); return;
}
__attribute__((noinline)) void fn_00696bbf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 00696bbf MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 00696bc2 INC ECX */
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
    wr32((c->r[6] + 0x10u), (uint32_t)(0x8u));  /* 00696bc3 MOV dword ptr [ESI + 0x10],0x8 */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 00696bca MOV dword ptr [ESI + 0x8],ECX */
    c->eip = 0x696bcau; recomp_jump(c, 0x696bcdu); return;
}
__attribute__((noinline)) void fn_00696bcd(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x10u));  /* 00696bcd MOV EBX,dword ptr [ESI + 0x10] */
    {   /* 00696bd0 CMP EDI,EBX */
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
    if (!c->eflags_cf) { c->eip = 0x696bd2u; recomp_jump(c, 0x696bd6u); return; }  /* 00696bd2 JAE 0x696bd6 */
    c->eip = 0x696bd2u; recomp_jump(c, 0x696bd4u); return;
}
__attribute__((noinline)) void fn_00696bd4(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 00696bd4 MOV EBX,EDI */
    c->eip = 0x696bd4u; recomp_jump(c, 0x696bd6u); return;
}
__attribute__((noinline)) void fn_00696bd6(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x8u));  /* 00696bd6 MOV EBP,dword ptr [ESI + 0x8] */
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 00696bd9 MOV EDX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 00696bdc MOV ECX,dword ptr [ESI + 0x10] */
    {   /* 00696bdf AND EBP,0xfff */
        uint32_t r_ = (c->r[5] & 0xfffu) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32((c->r[2] + c->r[5] * 4u));  /* 00696be5 MOV EDX,dword ptr [EDX + EBP*0x4] */
    c->r[5] = rd32((c->r[6] + 0x14u));  /* 00696be8 MOV EBP,dword ptr [ESI + 0x14] */
    {   /* 00696beb AND EDX,dword ptr [EBP + ECX*0x4] */
        uint32_t r_ = (c->r[2] & rd32((c->r[5] + c->r[1] * 4u))) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00696bef SUB ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    c->r[2] = sar32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 00696bf1 SAR EDX,CL */
    {   /* 00696bf3 SUB EDI,EBX */
        uint32_t a_ = c->r[7], b_ = c->r[3];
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
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[1]));  /* 00696bf5 MOV dword ptr [ESI + 0x10],ECX */
    c->r[1] = c->r[7];  /* 00696bf8 MOV ECX,EDI */
    c->r[2] = shl32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 00696bfa SHL EDX,CL */
    {   /* 00696bfc OR EAX,EDX */
        uint32_t r_ = (c->r[0] | c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00696bfe TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x696c00u; recomp_jump(c, 0x696bb8u); return; }  /* 00696c00 JA 0x696bb8 */
    c->eip = 0x696c00u; recomp_jump(c, 0x696c02u); return;
}
__attribute__((noinline)) void fn_00696c02(X86 *RECOMP_CTX c) {
    {   /* 00696c02 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00696c03 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x696c03u; recomp_jump(c, 0x696c04u); return;
}
__attribute__((noinline)) void fn_00696c04(X86 *RECOMP_CTX c) {
    {   /* 00696c04 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00696c05 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00696c06 RET 0x4 */
}
__attribute__((noinline)) void fn_00696c10(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 00696c10 MOV EDX,dword ptr [ECX + 0x4] */
    c->r[0] = rd32((c->r[1] + 0x10u));  /* 00696c13 MOV EAX,dword ptr [ECX + 0x10] */
    {   /* 00696c16 INC EDX */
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
    {   /* 00696c17 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 00696c19 MOV dword ptr [ECX + 0x4],EDX */
    if (!c->eflags_zf) { c->eip = 0x696c1cu; recomp_jump(c, 0x696c2cu); return; }  /* 00696c1c JNE 0x696c2c */
    c->eip = 0x696c1cu; recomp_jump(c, 0x696c1eu); return;
}
__attribute__((noinline)) void fn_00696c1e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 00696c1e MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 00696c21 INC EAX */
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
    wr32((c->r[1] + 0x10u), (uint32_t)(0x8u));  /* 00696c22 MOV dword ptr [ECX + 0x10],0x8 */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 00696c29 MOV dword ptr [ECX + 0x8],EAX */
    c->eip = 0x696c29u; recomp_jump(c, 0x696c2cu); return;
}
__attribute__((noinline)) void fn_00696c2c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 00696c2c MOV EAX,dword ptr [ECX + 0x8] */
    c->r[2] = rd32((c->r[1] + 0x10u));  /* 00696c2f MOV EDX,dword ptr [ECX + 0x10] */
    {   /* 00696c32 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0xcu));  /* 00696c33 MOV ESI,dword ptr [ECX + 0xc] */
    {   /* 00696c36 AND EAX,0xfff */
        uint32_t r_ = (c->r[0] & 0xfffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[6] + c->r[0] * 4u));  /* 00696c3b MOV EAX,dword ptr [ESI + EAX*0x4] */
    {   /* 00696c3e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[1] + 0x14u));  /* 00696c3f MOV EDI,dword ptr [ECX + 0x14] */
    {   /* 00696c42 AND EAX,dword ptr [EDI + EDX*0x4] */
        uint32_t r_ = (c->r[0] & rd32((c->r[7] + c->r[2] * 4u))) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00696c45 DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[2]));  /* 00696c46 MOV dword ptr [ECX + 0x10],EDX */
    c->r[1] = c->r[2];  /* 00696c49 MOV ECX,EDX */
    {   /* 00696c4b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = shr32_f(c, c->r[0], (uint32_t)(uint8_t)c->r[1]);  /* 00696c4c SHR EAX,CL */
    {   /* 00696c4e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00696c4f RET */
}
__attribute__((noinline)) void fn_00696c50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 00696c50 MOV EAX,dword ptr [ECX] */
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 00696c52 MOV EDX,dword ptr [ECX + 0xc] */
    {   /* 00696c55 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 00696c56 MOV ESI,dword ptr [ESP + 0x8] */
    wr32((c->r[2] + c->r[0] * 4u), (uint32_t)(c->r[6]));  /* 00696c5a MOV dword ptr [EDX + EAX*0x4],ESI */
    c->r[0] = rd32(c->r[1]);  /* 00696c5d MOV EAX,dword ptr [ECX] */
    {   /* 00696c5f INC EAX */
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
    {   /* 00696c60 AND EAX,0xfff */
        uint32_t r_ = (c->r[0] & 0xfffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 00696c65 MOV dword ptr [ECX],EAX */
    {   /* 00696c67 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00696c68 RET 0x4 */
}
__attribute__((noinline)) void fn_00696c70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00696c70 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 00696c74 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 00696c77 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[1] + 0x10u));  /* 00696c78 MOV EDI,dword ptr [ECX + 0x10] */
    {   /* 00696c7b SUB EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00696c7d ADD EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 00696c7f MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = c->r[7];  /* 00696c82 MOV EAX,EDI */
    c->r[2] = 0x8u;  /* 00696c84 MOV EDX,0x8 */
    {   /* 00696c89 CMP EAX,EDX */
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
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[7]));  /* 00696c8b MOV dword ptr [ECX + 0x10],EDI */
    if (c->eflags_cf) { c->eip = 0x696c8eu; recomp_jump(c, 0x696caeu); return; }  /* 00696c8e JB 0x696cae */
    c->eip = 0x696c8eu; recomp_jump(c, 0x696c90u); return;
}
__attribute__((noinline)) void fn_00696c90(X86 *RECOMP_CTX c) {
    {   /* 00696c90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[7];  /* 00696c91 MOV ESI,EDI */
    c->r[7] = rd32((c->r[1] + 0x8u));  /* 00696c93 MOV EDI,dword ptr [ECX + 0x8] */
    c->r[0] = 0xfffffff8u;  /* 00696c96 MOV EAX,0xfffffff8 */
    c->eip = 0x696c9bu; recomp_jump(c, 0x696ca0u); return;  /* 00696c9b JMP 0x696ca0 */
}
__attribute__((noinline)) void fn_00696ca0(X86 *RECOMP_CTX c) {
L_00696ca0: ;
    {   /* 00696ca0 ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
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
    {   /* 00696ca2 DEC EDI */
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
    {   /* 00696ca3 CMP ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { recomp_jump(c, 0x00696ca0u); }  /* 00696ca5 JAE 0x696ca0 */
    c->eip = 0x696ca5u; recomp_jump(c, 0x696ca7u); return;
}
__attribute__((noinline)) void fn_00696ca7(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[6]));  /* 00696ca7 MOV dword ptr [ECX + 0x10],ESI */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[7]));  /* 00696caa MOV dword ptr [ECX + 0x8],EDI */
    {   /* 00696cad POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x696cadu; recomp_jump(c, 0x696caeu); return;
}
__attribute__((noinline)) void fn_00696cae(X86 *RECOMP_CTX c) {
    {   /* 00696cae POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00696caf RET 0x4 */
}
__attribute__((noinline)) void fn_00696cc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00696cc0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00696cc4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 00696cc5 MOV ESI,dword ptr [ECX + 0x4] */
    c->r[2] = c->r[0] * 8u;  /* 00696cc8 LEA EDX,dword ptr [EAX*0x8] */
    {   /* 00696ccf SUB ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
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
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 00696cd1 MOV EDX,dword ptr [ECX + 0x8] */
    {   /* 00696cd4 SUB EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[6]));  /* 00696cd6 MOV dword ptr [ECX + 0x4],ESI */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 00696cd9 MOV dword ptr [ECX + 0x8],EDX */
    {   /* 00696cdc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00696cdd RET 0x4 */
}
__attribute__((noinline)) void fn_00696ce0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00696ce0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00696ce4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x696ce6u; recomp_jump(c, 0x696ceeu); return; }  /* 00696ce6 JE 0x696cee */
    c->eip = 0x696ce6u; recomp_jump(c, 0x696ce8u); return;
}
__attribute__((noinline)) void fn_00696ce8(X86 *RECOMP_CTX c) {
    wr32(0xae64bcu, (uint32_t)(c->r[0]));  /* 00696ce8 MOV dword ptr [0xae64bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00696ced RET */
}
__attribute__((noinline)) void fn_00696cee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 00696cee MOV EAX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 00696cf3 MOV ECX,dword ptr [EAX + 0x20] */
    wr32(0xae64bcu, (uint32_t)(c->r[1]));  /* 00696cf6 MOV dword ptr [0xae64bc],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00696cfc RET */
}
__attribute__((noinline)) void fn_00696d00(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae64bcu);  /* 00696d00 MOV ECX,dword ptr [0xae64bc] */
    {   /* 00696d06 SUB ESP,0xc */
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
    {   /* 00696d09 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696d0a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696d0b XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00696d0d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00696d0f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x696d11u; recomp_jump(c, 0x696fd7u); return; }  /* 00696d11 JE 0x696fd7 */
    c->eip = 0x696d11u; recomp_jump(c, 0x696d17u); return;
}
__attribute__((noinline)) void fn_00696d17(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae676cu);  /* 00696d17 MOV EAX,dword ptr [0xae676c] */
    {   /* 00696d1c CMP EAX,dword ptr [0xae65c8] */
        uint32_t a_ = c->r[0], b_ = rd32(0xae65c8u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x696d22u; recomp_jump(c, 0x696fd7u); return; }  /* 00696d22 JAE 0x696fd7 */
    c->eip = 0x696d22u; recomp_jump(c, 0x696d28u); return;
}
__attribute__((noinline)) void fn_00696d28(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00696d28 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00696d2c INC EAX */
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
    {   /* 00696d2d CMP EAX,0x6 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x696d30u; recomp_jump(c, 0x696da8u); return; }  /* 00696d30 JA 0x696da8 */
    c->eip = 0x696d30u; recomp_jump(c, 0x696d32u); return;
}
__attribute__((noinline)) void fn_00696d32(X86 *RECOMP_CTX c) {
    {   /* 00696d32 JMP dword ptr [EAX*0x4 + 0x696fe0] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x696fe0u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_00696d39(X86 *RECOMP_CTX c) {
    {   /* 00696d39 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696d3b PUSH 0x2102 */
        uint32_t v_ = 0x2102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696d40 PUSH 0xa340e0 */
        uint32_t v_ = 0xa340e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696d45u; recomp_jump(c, 0x696d9bu); return;  /* 00696d45 JMP 0x696d9b */
}
__attribute__((noinline)) void fn_00696d47(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 00696d47 MOV AL,byte ptr [ESP + 0x38] */
    {   /* 00696d4b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00696d4d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696d4f PUSH 0x2102 */
        uint32_t v_ = 0x2102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x696d54u; recomp_jump(c, 0x696d5du); return; }  /* 00696d54 JE 0x696d5d */
    c->eip = 0x696d54u; recomp_jump(c, 0x696d56u); return;
}
__attribute__((noinline)) void fn_00696d56(X86 *RECOMP_CTX c) {
    {   /* 00696d56 PUSH 0xa340c8 */
        uint32_t v_ = 0xa340c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696d5bu; recomp_jump(c, 0x696d9bu); return;  /* 00696d5b JMP 0x696d9b */
}
__attribute__((noinline)) void fn_00696d5d(X86 *RECOMP_CTX c) {
    {   /* 00696d5d PUSH 0xa340b8 */
        uint32_t v_ = 0xa340b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696d62u; recomp_jump(c, 0x696d9bu); return;  /* 00696d62 JMP 0x696d9b */
}
__attribute__((noinline)) void fn_00696d64(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 00696d64 MOV AL,byte ptr [ESP + 0x38] */
    {   /* 00696d68 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00696d6a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696d6c PUSH 0x2102 */
        uint32_t v_ = 0x2102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x696d71u; recomp_jump(c, 0x696d7au); return; }  /* 00696d71 JE 0x696d7a */
    c->eip = 0x696d71u; recomp_jump(c, 0x696d73u); return;
}
__attribute__((noinline)) void fn_00696d73(X86 *RECOMP_CTX c) {
    {   /* 00696d73 PUSH 0xa340a0 */
        uint32_t v_ = 0xa340a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696d78u; recomp_jump(c, 0x696d9bu); return;  /* 00696d78 JMP 0x696d9b */
}
__attribute__((noinline)) void fn_00696d7a(X86 *RECOMP_CTX c) {
    {   /* 00696d7a PUSH 0xa34090 */
        uint32_t v_ = 0xa34090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696d7fu; recomp_jump(c, 0x696d9bu); return;  /* 00696d7f JMP 0x696d9b */
}
__attribute__((noinline)) void fn_00696d81(X86 *RECOMP_CTX c) {
    {   /* 00696d81 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696d83 PUSH 0x2102 */
        uint32_t v_ = 0x2102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696d88 PUSH 0xa34080 */
        uint32_t v_ = 0xa34080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696d8du; recomp_jump(c, 0x696d9bu); return;  /* 00696d8d JMP 0x696d9b */
}
__attribute__((noinline)) void fn_00696d8f(X86 *RECOMP_CTX c) {
    {   /* 00696d8f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696d91 PUSH 0x2102 */
        uint32_t v_ = 0x2102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696d96 PUSH 0xa34074 */
        uint32_t v_ = 0xa34074u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696d96u; recomp_jump(c, 0x696d9bu); return;
}
__attribute__((noinline)) void fn_00696d9b(X86 *RECOMP_CTX c) {
    {   /* 00696d9b CALL 0x695190 */
        c->r[4] -= 4; wr32(c->r[4], 0x696da0u);
        recomp_call(c, 0x695190u);
    }
    c->eip = 0x696d9bu; recomp_jump(c, 0x696da0u); return;
}
__attribute__((noinline)) void fn_00696da0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae64bcu);  /* 00696da0 MOV ECX,dword ptr [0xae64bc] */
    c->r[6] = c->r[0];  /* 00696da6 MOV ESI,EAX */
    c->eip = 0x696da6u; recomp_jump(c, 0x696da8u); return;
}
__attribute__((noinline)) void fn_00696da8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00696da8 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00696dac INC EAX */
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
    {   /* 00696dad CMP EAX,0x6 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x696db0u; recomp_jump(c, 0x696e04u); return; }  /* 00696db0 JA 0x696e04 */
    c->eip = 0x696db0u; recomp_jump(c, 0x696db2u); return;
}
__attribute__((noinline)) void fn_00696db2(X86 *RECOMP_CTX c) {
    {   /* 00696db2 JMP dword ptr [EAX*0x4 + 0x696ffc] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x696ffcu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_00696db9(X86 *RECOMP_CTX c) {
    {   /* 00696db9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696dbb PUSH 0x2102 */
        uint32_t v_ = 0x2102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696dc0 PUSH 0xa340e0 */
        uint32_t v_ = 0xa340e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696dc5u; recomp_jump(c, 0x696dfdu); return;  /* 00696dc5 JMP 0x696dfd */
}
__attribute__((noinline)) void fn_00696dc7(X86 *RECOMP_CTX c) {
    {   /* 00696dc7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696dc9 PUSH 0x2102 */
        uint32_t v_ = 0x2102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696dce PUSH 0xa340b8 */
        uint32_t v_ = 0xa340b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696dd3u; recomp_jump(c, 0x696dfdu); return;  /* 00696dd3 JMP 0x696dfd */
}
__attribute__((noinline)) void fn_00696dd5(X86 *RECOMP_CTX c) {
    {   /* 00696dd5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696dd7 PUSH 0x2102 */
        uint32_t v_ = 0x2102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696ddc PUSH 0xa34090 */
        uint32_t v_ = 0xa34090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696de1u; recomp_jump(c, 0x696dfdu); return;  /* 00696de1 JMP 0x696dfd */
}
__attribute__((noinline)) void fn_00696de3(X86 *RECOMP_CTX c) {
    {   /* 00696de3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696de5 PUSH 0x2102 */
        uint32_t v_ = 0x2102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696dea PUSH 0xa34080 */
        uint32_t v_ = 0xa34080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696defu; recomp_jump(c, 0x696dfdu); return;  /* 00696def JMP 0x696dfd */
}
__attribute__((noinline)) void fn_00696df1(X86 *RECOMP_CTX c) {
    {   /* 00696df1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696df3 PUSH 0x2102 */
        uint32_t v_ = 0x2102u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00696df8 PUSH 0xa34074 */
        uint32_t v_ = 0xa34074u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x696df8u; recomp_jump(c, 0x696dfdu); return;
}
__attribute__((noinline)) void fn_00696dfd(X86 *RECOMP_CTX c) {
    {   /* 00696dfd CALL 0x695190 */
        c->r[4] -= 4; wr32(c->r[4], 0x696e02u);
        recomp_call(c, 0x695190u);
    }
    c->eip = 0x696dfdu; recomp_jump(c, 0x696e02u); return;
}
__attribute__((noinline)) void fn_00696e02(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00696e02 MOV EDI,EAX */
    c->eip = 0x696e02u; recomp_jump(c, 0x696e04u); return;
}
__attribute__((noinline)) void fn_00696e04(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 00696e04 FLD float ptr [ESP + 0x20] */
    {   /* 00696e08 FCOMP float ptr [ESP + 0x2c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x2cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00696e0c FNSTSW AX */
    {   /* 00696e0e TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x696e11u; recomp_jump(c, 0x696e19u); return; }  /* 00696e11 JP 0x696e19 */
    c->eip = 0x696e11u; recomp_jump(c, 0x696e13u); return;
}
bool unit_00696382(X86* c, uint32_t va) {
    switch (va) {
    case 0x696382: fn_00696382(c); return true;
    case 0x696389: fn_00696389(c); return true;
    case 0x696391: fn_00696391(c); return true;
    case 0x6963ac: fn_006963ac(c); return true;
    case 0x6963bd: fn_006963bd(c); return true;
    case 0x6963c5: fn_006963c5(c); return true;
    case 0x6963f1: fn_006963f1(c); return true;
    case 0x6963fc: fn_006963fc(c); return true;
    case 0x696434: fn_00696434(c); return true;
    case 0x69643b: fn_0069643b(c); return true;
    case 0x696440: fn_00696440(c); return true;
    case 0x69644c: fn_0069644c(c); return true;
    case 0x696463: fn_00696463(c); return true;
    case 0x696472: fn_00696472(c); return true;
    case 0x696481: fn_00696481(c); return true;
    case 0x696490: fn_00696490(c); return true;
    case 0x69649f: fn_0069649f(c); return true;
    case 0x6964ae: fn_006964ae(c); return true;
    case 0x6964bd: fn_006964bd(c); return true;
    case 0x6964c9: fn_006964c9(c); return true;
    case 0x6964e6: fn_006964e6(c); return true;
    case 0x696500: fn_00696500(c); return true;
    case 0x69650b: fn_0069650b(c); return true;
    case 0x696513: fn_00696513(c); return true;
    case 0x696525: fn_00696525(c); return true;
    case 0x69653d: fn_0069653d(c); return true;
    case 0x696541: fn_00696541(c); return true;
    case 0x696557: fn_00696557(c); return true;
    case 0x69655b: fn_0069655b(c); return true;
    case 0x69656c: fn_0069656c(c); return true;
    case 0x696575: fn_00696575(c); return true;
    case 0x696577: fn_00696577(c); return true;
    case 0x69658d: fn_0069658d(c); return true;
    case 0x696599: fn_00696599(c); return true;
    case 0x69659e: fn_0069659e(c); return true;
    case 0x6965b8: fn_006965b8(c); return true;
    case 0x6965c2: fn_006965c2(c); return true;
    case 0x6965c8: fn_006965c8(c); return true;
    case 0x6965df: fn_006965df(c); return true;
    case 0x6965ff: fn_006965ff(c); return true;
    case 0x69661c: fn_0069661c(c); return true;
    case 0x696623: fn_00696623(c); return true;
    case 0x696628: fn_00696628(c); return true;
    case 0x69662e: fn_0069662e(c); return true;
    case 0x696638: fn_00696638(c); return true;
    case 0x696651: fn_00696651(c); return true;
    case 0x69665f: fn_0069665f(c); return true;
    case 0x69667a: fn_0069667a(c); return true;
    case 0x696681: fn_00696681(c); return true;
    case 0x696686: fn_00696686(c); return true;
    case 0x69668e: fn_0069668e(c); return true;
    case 0x69669f: fn_0069669f(c); return true;
    case 0x6966c6: fn_006966c6(c); return true;
    case 0x6966cd: fn_006966cd(c); return true;
    case 0x6966d2: fn_006966d2(c); return true;
    case 0x6966da: fn_006966da(c); return true;
    case 0x6966eb: fn_006966eb(c); return true;
    case 0x696732: fn_00696732(c); return true;
    case 0x69673b: fn_0069673b(c); return true;
    case 0x696742: fn_00696742(c); return true;
    case 0x696748: fn_00696748(c); return true;
    case 0x69674b: fn_0069674b(c); return true;
    case 0x69675e: fn_0069675e(c); return true;
    case 0x696766: fn_00696766(c); return true;
    case 0x69676d: fn_0069676d(c); return true;
    case 0x696778: fn_00696778(c); return true;
    case 0x696783: fn_00696783(c); return true;
    case 0x69678b: fn_0069678b(c); return true;
    case 0x696790: fn_00696790(c); return true;
    case 0x6967aa: fn_006967aa(c); return true;
    case 0x6967b2: fn_006967b2(c); return true;
    case 0x6967b7: fn_006967b7(c); return true;
    case 0x6967be: fn_006967be(c); return true;
    case 0x6967c2: fn_006967c2(c); return true;
    case 0x6967ce: fn_006967ce(c); return true;
    case 0x6967f4: fn_006967f4(c); return true;
    case 0x6967fc: fn_006967fc(c); return true;
    case 0x696807: fn_00696807(c); return true;
    case 0x696813: fn_00696813(c); return true;
    case 0x69682d: fn_0069682d(c); return true;
    case 0x696838: fn_00696838(c); return true;
    case 0x69683c: fn_0069683c(c); return true;
    case 0x696853: fn_00696853(c); return true;
    case 0x696866: fn_00696866(c); return true;
    case 0x69686c: fn_0069686c(c); return true;
    case 0x696876: fn_00696876(c); return true;
    case 0x696878: fn_00696878(c); return true;
    case 0x69687f: fn_0069687f(c); return true;
    case 0x696883: fn_00696883(c); return true;
    case 0x69688a: fn_0069688a(c); return true;
    case 0x6968a0: fn_006968a0(c); return true;
    case 0x6968a6: fn_006968a6(c); return true;
    case 0x6968b0: fn_006968b0(c); return true;
    case 0x69692e: fn_0069692e(c); return true;
    case 0x696934: fn_00696934(c); return true;
    case 0x69693e: fn_0069693e(c); return true;
    case 0x696942: fn_00696942(c); return true;
    case 0x696948: fn_00696948(c); return true;
    case 0x696955: fn_00696955(c); return true;
    case 0x696959: fn_00696959(c); return true;
    case 0x69695b: fn_0069695b(c); return true;
    case 0x69696b: fn_0069696b(c); return true;
    case 0x69696f: fn_0069696f(c); return true;
    case 0x696976: fn_00696976(c); return true;
    case 0x69697d: fn_0069697d(c); return true;
    case 0x696984: fn_00696984(c); return true;
    case 0x696988: fn_00696988(c); return true;
    case 0x69698f: fn_0069698f(c); return true;
    case 0x696993: fn_00696993(c); return true;
    case 0x69699a: fn_0069699a(c); return true;
    case 0x6969a4: fn_006969a4(c); return true;
    case 0x6969ab: fn_006969ab(c); return true;
    case 0x6969b9: fn_006969b9(c); return true;
    case 0x6969bf: fn_006969bf(c); return true;
    case 0x6969c6: fn_006969c6(c); return true;
    case 0x6969ca: fn_006969ca(c); return true;
    case 0x6969d0: fn_006969d0(c); return true;
    case 0x6969d7: fn_006969d7(c); return true;
    case 0x6969de: fn_006969de(c); return true;
    case 0x6969e3: fn_006969e3(c); return true;
    case 0x6969ec: fn_006969ec(c); return true;
    case 0x6969f5: fn_006969f5(c); return true;
    case 0x696a07: fn_00696a07(c); return true;
    case 0x696a0d: fn_00696a0d(c); return true;
    case 0x696a11: fn_00696a11(c); return true;
    case 0x696a18: fn_00696a18(c); return true;
    case 0x696a21: fn_00696a21(c); return true;
    case 0x696a28: fn_00696a28(c); return true;
    case 0x696a36: fn_00696a36(c); return true;
    case 0x696a3d: fn_00696a3d(c); return true;
    case 0x696a44: fn_00696a44(c); return true;
    case 0x696a48: fn_00696a48(c); return true;
    case 0x696a4f: fn_00696a4f(c); return true;
    case 0x696a67: fn_00696a67(c); return true;
    case 0x696a73: fn_00696a73(c); return true;
    case 0x696a7f: fn_00696a7f(c); return true;
    case 0x696a8b: fn_00696a8b(c); return true;
    case 0x696a98: fn_00696a98(c); return true;
    case 0x696aa0: fn_00696aa0(c); return true;
    case 0x696ab4: fn_00696ab4(c); return true;
    case 0x696ab9: fn_00696ab9(c); return true;
    case 0x696abc: fn_00696abc(c); return true;
    case 0x696ac7: fn_00696ac7(c); return true;
    case 0x696ad6: fn_00696ad6(c); return true;
    case 0x696ae3: fn_00696ae3(c); return true;
    case 0x696aeb: fn_00696aeb(c); return true;
    case 0x696af7: fn_00696af7(c); return true;
    case 0x696b10: fn_00696b10(c); return true;
    case 0x696b37: fn_00696b37(c); return true;
    case 0x696b4b: fn_00696b4b(c); return true;
    case 0x696b60: fn_00696b60(c); return true;
    case 0x696b79: fn_00696b79(c); return true;
    case 0x696b80: fn_00696b80(c); return true;
    case 0x696b8c: fn_00696b8c(c); return true;
    case 0x696b95: fn_00696b95(c); return true;
    case 0x696ba0: fn_00696ba0(c); return true;
    case 0x696bb6: fn_00696bb6(c); return true;
    case 0x696bb8: fn_00696bb8(c); return true;
    case 0x696bbf: fn_00696bbf(c); return true;
    case 0x696bcd: fn_00696bcd(c); return true;
    case 0x696bd4: fn_00696bd4(c); return true;
    case 0x696bd6: fn_00696bd6(c); return true;
    case 0x696c02: fn_00696c02(c); return true;
    case 0x696c04: fn_00696c04(c); return true;
    case 0x696c10: fn_00696c10(c); return true;
    case 0x696c1e: fn_00696c1e(c); return true;
    case 0x696c2c: fn_00696c2c(c); return true;
    case 0x696c50: fn_00696c50(c); return true;
    case 0x696c70: fn_00696c70(c); return true;
    case 0x696c90: fn_00696c90(c); return true;
    case 0x696ca0: fn_00696ca0(c); return true;
    case 0x696ca7: fn_00696ca7(c); return true;
    case 0x696cae: fn_00696cae(c); return true;
    case 0x696cc0: fn_00696cc0(c); return true;
    case 0x696ce0: fn_00696ce0(c); return true;
    case 0x696ce8: fn_00696ce8(c); return true;
    case 0x696cee: fn_00696cee(c); return true;
    case 0x696d00: fn_00696d00(c); return true;
    case 0x696d17: fn_00696d17(c); return true;
    case 0x696d28: fn_00696d28(c); return true;
    case 0x696d32: fn_00696d32(c); return true;
    case 0x696d39: fn_00696d39(c); return true;
    case 0x696d47: fn_00696d47(c); return true;
    case 0x696d56: fn_00696d56(c); return true;
    case 0x696d5d: fn_00696d5d(c); return true;
    case 0x696d64: fn_00696d64(c); return true;
    case 0x696d73: fn_00696d73(c); return true;
    case 0x696d7a: fn_00696d7a(c); return true;
    case 0x696d81: fn_00696d81(c); return true;
    case 0x696d8f: fn_00696d8f(c); return true;
    case 0x696d9b: fn_00696d9b(c); return true;
    case 0x696da0: fn_00696da0(c); return true;
    case 0x696da8: fn_00696da8(c); return true;
    case 0x696db2: fn_00696db2(c); return true;
    case 0x696db9: fn_00696db9(c); return true;
    case 0x696dc7: fn_00696dc7(c); return true;
    case 0x696dd5: fn_00696dd5(c); return true;
    case 0x696de3: fn_00696de3(c); return true;
    case 0x696df1: fn_00696df1(c); return true;
    case 0x696dfd: fn_00696dfd(c); return true;
    case 0x696e02: fn_00696e02(c); return true;
    case 0x696e04: fn_00696e04(c); return true;
    default: return false;
    }
}
