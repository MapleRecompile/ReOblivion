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
__attribute__((noinline)) void fn_0063ad45(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x7cu));  /* 0063ad45 MOV ECX,dword ptr [ESP + 0x7c] */
    c->r[2] = rd32((c->r[4] + 0x74u));  /* 0063ad49 MOV EDX,dword ptr [ESP + 0x74] */
    {   /* 0063ad4d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063ad4f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x78u));  /* 0063ad50 MOV EAX,dword ptr [ESP + 0x78] */
    {   /* 0063ad54 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x78u));  /* 0063ad55 MOV ECX,dword ptr [ESP + 0x78] */
    {   /* 0063ad59 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x78u));  /* 0063ad5a MOV EDX,dword ptr [ESP + 0x78] */
    {   /* 0063ad5e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x78u));  /* 0063ad5f MOV EAX,dword ptr [ESP + 0x78] */
    {   /* 0063ad63 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063ad64 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063ad65 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063ad66 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063ad67 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063ad68 MOV ECX,EDI */
    {   /* 0063ad6a CALL 0x635110 */
        c->r[4] -= 4; wr32(c->r[4], 0x63ad6fu);
        recomp_call(c, 0x635110u);
    }
    c->eip = 0x63ad6au; recomp_jump(c, 0x63ad6fu); return;
}
__attribute__((noinline)) void fn_0063ad6f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x70u))) & 0xffu);  /* 0063ad6f MOV CL,byte ptr [ESP + 0x70] */
    c->r[2] = rd32(c->r[7]);  /* 0063ad73 MOV EDX,dword ptr [EDI] */
    wr8((c->r[4] + 0x74u), (uint8_t)((uint8_t)c->r[1]));  /* 0063ad75 MOV byte ptr [ESP + 0x74],CL */
    c->r[1] = c->r[7];  /* 0063ad79 MOV ECX,EDI */
    {   /* 0063ad7b CALL dword ptr [EDX + 0x180] */
        uint32_t t_ = rd32((c->r[2] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x63ad81u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63ad7bu; recomp_jump(c, 0x63ad81u); return;
}
__attribute__((noinline)) void fn_0063ad81(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[0]));  /* 0063ad81 MOV dword ptr [ESP + 0x60],EAX */
    c->r[0] = rd32(c->r[7]);  /* 0063ad85 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0063ad87 MOV ECX,EDI */
    {   /* 0063ad89 CALL dword ptr [EAX + 0x34c] */
        uint32_t t_ = rd32((c->r[0] + 0x34cu));
        c->r[4] -= 4; wr32(c->r[4], 0x63ad8fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63ad89u; recomp_jump(c, 0x63ad8fu); return;
}
__attribute__((noinline)) void fn_0063ad8f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0063ad8f MOV ECX,ESI */
    {   /* 0063ad91 CALL 0x5d47e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63ad96u);
        recomp_call(c, 0x5d47e0u);
    }
    c->eip = 0x63ad91u; recomp_jump(c, 0x63ad96u); return;
}
__attribute__((noinline)) void fn_0063ad96(X86 *RECOMP_CTX c) {
    {   /* 0063ad96 CMP EAX,0x5 */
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
    if (c->eflags_zf) { c->eip = 0x63ad99u; recomp_jump(c, 0x63afbbu); return; }  /* 0063ad99 JE 0x63afbb */
    c->eip = 0x63ad99u; recomp_jump(c, 0x63ad9fu); return;
}
__attribute__((noinline)) void fn_0063ad9f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0063ad9f MOV ECX,ESI */
    {   /* 0063ada1 CALL 0x5d47e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63ada6u);
        recomp_call(c, 0x5d47e0u);
    }
    c->eip = 0x63ada1u; recomp_jump(c, 0x63ada6u); return;
}
__attribute__((noinline)) void fn_0063ada6(X86 *RECOMP_CTX c) {
    {   /* 0063ada6 CMP EAX,0x3 */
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
    if (c->eflags_zf) { c->eip = 0x63ada9u; recomp_jump(c, 0x63afbbu); return; }  /* 0063ada9 JE 0x63afbb */
    c->eip = 0x63ada9u; recomp_jump(c, 0x63adafu); return;
}
__attribute__((noinline)) void fn_0063adaf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0063adaf MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0063adb1 MOV ECX,ESI */
    {   /* 0063adb3 CALL dword ptr [EDX + 0x388] */
        uint32_t t_ = rd32((c->r[2] + 0x388u));
        c->r[4] -= 4; wr32(c->r[4], 0x63adb9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63adb3u; recomp_jump(c, 0x63adb9u); return;
}
__attribute__((noinline)) void fn_0063adb9(X86 *RECOMP_CTX c) {
    {   /* 0063adb9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63adbbu; recomp_jump(c, 0x63afbbu); return; }  /* 0063adbb JNE 0x63afbb */
    c->eip = 0x63adbbu; recomp_jump(c, 0x63adc1u); return;
}
__attribute__((noinline)) void fn_0063adc1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0063adc1 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0063adc3 MOV ECX,ESI */
    {   /* 0063adc5 CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x63adcbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63adc5u; recomp_jump(c, 0x63adcbu); return;
}
__attribute__((noinline)) void fn_0063adcb(X86 *RECOMP_CTX c) {
    {   /* 0063adcb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63adcdu; recomp_jump(c, 0x63ade9u); return; }  /* 0063adcd JE 0x63ade9 */
    c->eip = 0x63adcdu; recomp_jump(c, 0x63adcfu); return;
}
__attribute__((noinline)) void fn_0063adcf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0063adcf MOV EDX,dword ptr [ESI] */
    {   /* 0063add1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0063add2 MOV ECX,ESI */
    {   /* 0063add4 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x63addau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63add4u; recomp_jump(c, 0x63addau); return;
}
__attribute__((noinline)) void fn_0063adda(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0063adda MOV ECX,EAX */
    {   /* 0063addc CALL 0x604290 */
        c->r[4] -= 4; wr32(c->r[4], 0x63ade1u);
        recomp_call(c, 0x604290u);
    }
    c->eip = 0x63addcu; recomp_jump(c, 0x63ade1u); return;
}
__attribute__((noinline)) void fn_0063ade1(X86 *RECOMP_CTX c) {
    {   /* 0063ade1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63ade3u; recomp_jump(c, 0x63afbbu); return; }  /* 0063ade3 JNE 0x63afbb */
    c->eip = 0x63ade3u; recomp_jump(c, 0x63ade9u); return;
}
__attribute__((noinline)) void fn_0063ade9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0063ade9 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0063adeb MOV ECX,ESI */
    {   /* 0063aded CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x63adf3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63adedu; recomp_jump(c, 0x63adf3u); return;
}
__attribute__((noinline)) void fn_0063adf3(X86 *RECOMP_CTX c) {
    {   /* 0063adf3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63adf5u; recomp_jump(c, 0x63aed0u); return; }  /* 0063adf5 JNE 0x63aed0 */
    c->eip = 0x63adf5u; recomp_jump(c, 0x63adfbu); return;
}
__attribute__((noinline)) void fn_0063adfb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x78u))) & 0xffu);  /* 0063adfb MOV AL,byte ptr [ESP + 0x78] */
    {   /* 0063adff TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63ae01u; recomp_jump(c, 0x63aed0u); return; }  /* 0063ae01 JNE 0x63aed0 */
    c->eip = 0x63ae01u; recomp_jump(c, 0x63ae07u); return;
}
__attribute__((noinline)) void fn_0063ae07(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0063ae07 MOV EDX,dword ptr [EDI] */
    {   /* 0063ae09 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063ae0b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x64u);  /* 0063ae0d LEA ECX,dword ptr [ESP + 0x64] */
    {   /* 0063ae11 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063ae12 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063ae13 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063ae15 MOV ECX,EDI */
    wr32((c->r[4] + 0x70u), (uint32_t)(0x0u));  /* 0063ae17 MOV dword ptr [ESP + 0x70],0x0 */
    {   /* 0063ae1f CALL dword ptr [EDX + 0xe8] */
        uint32_t t_ = rd32((c->r[2] + 0xe8u));
        c->r[4] -= 4; wr32(c->r[4], 0x63ae25u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63ae1fu; recomp_jump(c, 0x63ae25u); return;
}
__attribute__((noinline)) void fn_0063ae25(X86 *RECOMP_CTX c) {
    {   /* 0063ae25 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063ae26 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063ae27 CALL 0x6109f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63ae2cu);
        recomp_call(c, 0x6109f0u);
    }
    c->eip = 0x63ae27u; recomp_jump(c, 0x63ae2cu); return;
}
__attribute__((noinline)) void fn_0063ae2c(X86 *RECOMP_CTX c) {
    {   /* 0063ae2c ADD ESP,0x18 */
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
    {   /* 0063ae2f CMP EAX,0x7 */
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
    if (!c->eflags_zf) { c->eip = 0x63ae32u; recomp_jump(c, 0x63aed0u); return; }  /* 0063ae32 JNE 0x63aed0 */
    c->eip = 0x63ae32u; recomp_jump(c, 0x63ae38u); return;
}
__attribute__((noinline)) void fn_0063ae38(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 0063ae38 FLD float ptr [ESP + 0x5c] */
    {   /* 0063ae3c FCOMP float ptr [0xadd608] */
        fcom(c, ST(c, 0), (double)rdf32(0xadd608u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0063ae42 FNSTSW AX */
    {   /* 0063ae44 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63ae47u; recomp_jump(c, 0x63aed0u); return; }  /* 0063ae47 JNE 0x63aed0 */
    c->eip = 0x63ae47u; recomp_jump(c, 0x63ae4du); return;
}
__attribute__((noinline)) void fn_0063ae4d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0063ae4d MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0063ae4f MOV ECX,ESI */
    {   /* 0063ae51 CALL dword ptr [EAX + 0x380] */
        uint32_t t_ = rd32((c->r[0] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x63ae57u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63ae51u; recomp_jump(c, 0x63ae57u); return;
}
__attribute__((noinline)) void fn_0063ae57(X86 *RECOMP_CTX c) {
    {   /* 0063ae57 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63ae59u; recomp_jump(c, 0x63ae69u); return; }  /* 0063ae59 JNE 0x63ae69 */
    c->eip = 0x63ae59u; recomp_jump(c, 0x63ae5bu); return;
}
__attribute__((noinline)) void fn_0063ae5b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0063ae5b MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0063ae5d MOV ECX,ESI */
    {   /* 0063ae5f CALL dword ptr [EDX + 0x388] */
        uint32_t t_ = rd32((c->r[2] + 0x388u));
        c->r[4] -= 4; wr32(c->r[4], 0x63ae65u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63ae5fu; recomp_jump(c, 0x63ae65u); return;
}
__attribute__((noinline)) void fn_0063ae65(X86 *RECOMP_CTX c) {
    {   /* 0063ae65 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63ae67u; recomp_jump(c, 0x63ae96u); return; }  /* 0063ae67 JE 0x63ae96 */
    c->eip = 0x63ae67u; recomp_jump(c, 0x63ae69u); return;
}
__attribute__((noinline)) void fn_0063ae69(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0063ae69 MOV ECX,ESI */
    {   /* 0063ae6b CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x63ae70u);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x63ae6bu; recomp_jump(c, 0x63ae70u); return;
}
__attribute__((noinline)) void fn_0063ae70(X86 *RECOMP_CTX c) {
    {   /* 0063ae70 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63ae72u; recomp_jump(c, 0x63ae96u); return; }  /* 0063ae72 JE 0x63ae96 */
    c->eip = 0x63ae72u; recomp_jump(c, 0x63ae74u); return;
}
__attribute__((noinline)) void fn_0063ae74(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x60u));  /* 0063ae74 MOV EAX,dword ptr [ESP + 0x60] */
    c->r[2] = rd32(c->r[7]);  /* 0063ae78 MOV EDX,dword ptr [EDI] */
    c->r[3] = rd32((c->r[0] + 0x18u));  /* 0063ae7a MOV EBX,dword ptr [EAX + 0x18] */
    c->r[1] = c->r[7];  /* 0063ae7d MOV ECX,EDI */
    {   /* 0063ae7f CALL dword ptr [EDX + 0x17c] */
        uint32_t t_ = rd32((c->r[2] + 0x17cu));
        c->r[4] -= 4; wr32(c->r[4], 0x63ae85u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63ae7fu; recomp_jump(c, 0x63ae85u); return;
}
__attribute__((noinline)) void fn_0063ae85(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] * 4u + 0xac03f8u));  /* 0063ae85 MOV ECX,dword ptr [EBX*0x4 + 0xac03f8] */
    {   /* 0063ae8c CMP dword ptr [ECX + EAX*0x4],0x0 */
        uint32_t ad_ = (c->r[1] + c->r[0] * 4u);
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
    if (c->eflags_zf) { c->eip = 0x63ae90u; recomp_jump(c, 0x63afbbu); return; }  /* 0063ae90 JE 0x63afbb */
    c->eip = 0x63ae90u; recomp_jump(c, 0x63ae96u); return;
}
__attribute__((noinline)) void fn_0063ae96(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0063ae96 MOV EDX,dword ptr [ESI] */
    {   /* 0063ae98 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063ae9a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063ae9c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063ae9e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063aea0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0063aea1 MOV ECX,ESI */
    {   /* 0063aea3 CALL dword ptr [EDX + 0x318] */
        uint32_t t_ = rd32((c->r[2] + 0x318u));
        c->r[4] -= 4; wr32(c->r[4], 0x63aea9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63aea3u; recomp_jump(c, 0x63aea9u); return;
}
__attribute__((noinline)) void fn_0063aea9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0063aea9 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0063aeaf CMP EBP,ECX */
        uint32_t a_ = c->r[5], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63aeb1u; recomp_jump(c, 0x63aeb9u); return; }  /* 0063aeb1 JNE 0x63aeb9 */
    c->eip = 0x63aeb1u; recomp_jump(c, 0x63aeb3u); return;
}
__attribute__((noinline)) void fn_0063aeb3(X86 *RECOMP_CTX c) {
    {   /* 0063aeb3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063aeb4 CALL 0x64b240 */
        c->r[4] -= 4; wr32(c->r[4], 0x63aeb9u);
        recomp_call(c, 0x64b240u);
    }
    c->eip = 0x63aeb4u; recomp_jump(c, 0x63aeb9u); return;
}
__attribute__((noinline)) void fn_0063aeb9(X86 *RECOMP_CTX c) {
    {   /* 0063aeb9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0063aeba POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0063aebb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0063aebc MOV AL,0x1 */
    {   /* 0063aebe POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0063aebf MOV ECX,dword ptr [ESP + 0x3c] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0063aec3 MOV dword ptr FS:[0x0],ECX */
    {   /* 0063aeca ADD ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 0063aecd RET 0x28 */
}
__attribute__((noinline)) void fn_0063aed0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0063aed0 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0063aed6 CMP EBP,ECX */
        uint32_t a_ = c->r[5], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63aed8u; recomp_jump(c, 0x63aefeu); return; }  /* 0063aed8 JNE 0x63aefe */
    c->eip = 0x63aed8u; recomp_jump(c, 0x63aedau); return;
}
__attribute__((noinline)) void fn_0063aeda(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x78u))) & 0xffu);  /* 0063aeda MOV AL,byte ptr [ESP + 0x78] */
    {   /* 0063aede TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63aee0u; recomp_jump(c, 0x63aefeu); return; }  /* 0063aee0 JNE 0x63aefe */
    c->eip = 0x63aee0u; recomp_jump(c, 0x63aee2u); return;
}
__attribute__((noinline)) void fn_0063aee2(X86 *RECOMP_CTX c) {
    {   /* 0063aee2 CALL 0x64d430 */
        c->r[4] -= 4; wr32(c->r[4], 0x63aee7u);
        recomp_call(c, 0x64d430u);
    }
    c->eip = 0x63aee2u; recomp_jump(c, 0x63aee7u); return;
}
__attribute__((noinline)) void fn_0063aee7(X86 *RECOMP_CTX c) {
    {   /* 0063aee7 CMP EAX,dword ptr [0xadcfc0] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadcfc0u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x63aeedu; recomp_jump(c, 0x63afbbu); return; }  /* 0063aeed JGE 0x63afbb */
    c->eip = 0x63aeedu; recomp_jump(c, 0x63aef3u); return;
}
__attribute__((noinline)) void fn_0063aef3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0063aef3 MOV EAX,dword ptr [0xad51d4] */
    {   /* 0063aef8 INC dword ptr [EAX + 0x79c] */
        uint32_t ad_ = (c->r[0] + 0x79cu);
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
    c->eip = 0x63aef8u; recomp_jump(c, 0x63aefeu); return;
}
__attribute__((noinline)) void fn_0063aefe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0063aefe MOV ECX,EBP */
    {   /* 0063af00 CALL 0x5d2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x63af05u);
        recomp_call(c, 0x5d2450u);
    }
    c->eip = 0x63af00u; recomp_jump(c, 0x63af05u); return;
}
__attribute__((noinline)) void fn_0063af05(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0063af05 MOV ECX,ESI */
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0063af07 MOV BL,AL */
    {   /* 0063af09 CALL 0x5d6780 */
        c->r[4] -= 4; wr32(c->r[4], 0x63af0eu);
        recomp_call(c, 0x5d6780u);
    }
    c->eip = 0x63af09u; recomp_jump(c, 0x63af0eu); return;
}
__attribute__((noinline)) void fn_0063af0e(X86 *RECOMP_CTX c) {
    {   /* 0063af0e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63af10u; recomp_jump(c, 0x63af1au); return; }  /* 0063af10 JNE 0x63af1a */
    c->eip = 0x63af10u; recomp_jump(c, 0x63af12u); return;
}
__attribute__((noinline)) void fn_0063af12(X86 *RECOMP_CTX c) {
    {   /* 0063af12 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63af14u; recomp_jump(c, 0x63afbbu); return; }  /* 0063af14 JNE 0x63afbb */
    c->eip = 0x63af14u; recomp_jump(c, 0x63af1au); return;
}
__attribute__((noinline)) void fn_0063af1a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0063af1a MOV ECX,ESI */
    {   /* 0063af1c CALL 0x5d6920 */
        c->r[4] -= 4; wr32(c->r[4], 0x63af21u);
        recomp_call(c, 0x5d6920u);
    }
    c->eip = 0x63af1cu; recomp_jump(c, 0x63af21u); return;
}
__attribute__((noinline)) void fn_0063af21(X86 *RECOMP_CTX c) {
    {   /* 0063af21 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63af23u; recomp_jump(c, 0x63afe3u); return; }  /* 0063af23 JE 0x63afe3 */
    c->eip = 0x63af23u; recomp_jump(c, 0x63af29u); return;
}
__attribute__((noinline)) void fn_0063af29(X86 *RECOMP_CTX c) {
    {   /* 0063af29 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63af2bu; recomp_jump(c, 0x63afbbu); return; }  /* 0063af2b JE 0x63afbb */
    c->eip = 0x63af2bu; recomp_jump(c, 0x63af31u); return;
}
__attribute__((noinline)) void fn_0063af31(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0063af31 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0063af33 MOV ECX,EDI */
    {   /* 0063af35 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x63af38u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63af35u; recomp_jump(c, 0x63af38u); return;
}
__attribute__((noinline)) void fn_0063af38(X86 *RECOMP_CTX c) {
    {   /* 0063af38 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63af3au; recomp_jump(c, 0x63afe3u); return; }  /* 0063af3a JNE 0x63afe3 */
    c->eip = 0x63af3au; recomp_jump(c, 0x63af40u); return;
}
__attribute__((noinline)) void fn_0063af40(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0063af40 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0063af43 MOV ECX,EBP */
    {   /* 0063af45 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x63af4bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63af45u; recomp_jump(c, 0x63af4bu); return;
}
__attribute__((noinline)) void fn_0063af4b(X86 *RECOMP_CTX c) {
    {   /* 0063af4b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 0063af4c MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0063af4e MOV ECX,ESI */
    {   /* 0063af50 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x63af56u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63af50u; recomp_jump(c, 0x63af56u); return;
}
__attribute__((noinline)) void fn_0063af56(X86 *RECOMP_CTX c) {
    {   /* 0063af56 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063af57 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063af58 CALL 0x672cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63af5du);
        recomp_call(c, 0x672cb0u);
    }
    c->eip = 0x63af58u; recomp_jump(c, 0x63af5du); return;
}
__attribute__((noinline)) void fn_0063af5d(X86 *RECOMP_CTX c) {
    {   /* 0063af5d ADD ESP,0xc */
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
    {   /* 0063af60 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63af62u; recomp_jump(c, 0x63afe3u); return; }  /* 0063af62 JNE 0x63afe3 */
    c->eip = 0x63af62u; recomp_jump(c, 0x63af64u); return;
}
__attribute__((noinline)) void fn_0063af64(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 0063af64 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0063af68 CALL 0x667fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63af6du);
        recomp_call(c, 0x667fc0u);
    }
    c->eip = 0x63af68u; recomp_jump(c, 0x63af6du); return;
}
__attribute__((noinline)) void fn_0063af6d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0063af6d MOV EDX,dword ptr [EBP] */
    {   /* 0063af70 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063af72 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0063af73 MOV ECX,EBP */
    wr32((c->r[4] + 0x5cu), (uint32_t)(0x0u));  /* 0063af75 MOV dword ptr [ESP + 0x5c],0x0 */
    {   /* 0063af7d CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x63af83u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63af7du; recomp_jump(c, 0x63af83u); return;
}
__attribute__((noinline)) void fn_0063af83(X86 *RECOMP_CTX c) {
    {   /* 0063af83 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 0063af84 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0063af86 MOV ECX,ESI */
    {   /* 0063af88 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x63af8eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63af88u; recomp_jump(c, 0x63af8eu); return;
}
__attribute__((noinline)) void fn_0063af8e(X86 *RECOMP_CTX c) {
    {   /* 0063af8e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0063af8f LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0063af93 CALL 0x668a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x63af98u);
        recomp_call(c, 0x668a00u);
    }
    c->eip = 0x63af93u; recomp_jump(c, 0x63af98u); return;
}
__attribute__((noinline)) void fn_0063af98(X86 *RECOMP_CTX c) {
    {   /* 0063af98 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63af9au; recomp_jump(c, 0x63afd2u); return; }  /* 0063af9a JE 0x63afd2 */
    c->eip = 0x63af9au; recomp_jump(c, 0x63af9cu); return;
}
__attribute__((noinline)) void fn_0063af9c(X86 *RECOMP_CTX c) {
    {   /* 0063af9c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0063af9d LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0063afa1 CALL 0x667ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63afa6u);
        recomp_call(c, 0x667ec0u);
    }
    c->eip = 0x63afa1u; recomp_jump(c, 0x63afa6u); return;
}
__attribute__((noinline)) void fn_0063afa6(X86 *RECOMP_CTX c) {
    {   /* 0063afa6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63afa8u; recomp_jump(c, 0x63afd2u); return; }  /* 0063afa8 JNE 0x63afd2 */
    c->eip = 0x63afa8u; recomp_jump(c, 0x63afaau); return;
}
__attribute__((noinline)) void fn_0063afaa(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 0063afaa LEA ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x54u), (uint32_t)(0xffffffffu));  /* 0063afae MOV dword ptr [ESP + 0x54],0xffffffff */
    {   /* 0063afb6 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x63afbbu);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x63afb6u; recomp_jump(c, 0x63afbbu); return;
}
__attribute__((noinline)) void fn_0063afbb(X86 *RECOMP_CTX c) {
    {   /* 0063afbb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0063afbc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0063afbd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0063afbe XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0063afc0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0063afc1 MOV ECX,dword ptr [ESP + 0x3c] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0063afc5 MOV dword ptr FS:[0x0],ECX */
    {   /* 0063afcc ADD ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 0063afcf RET 0x28 */
}
__attribute__((noinline)) void fn_0063afd2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 0063afd2 LEA ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x54u), (uint32_t)(0xffffffffu));  /* 0063afd6 MOV dword ptr [ESP + 0x54],0xffffffff */
    {   /* 0063afde CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x63afe3u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x63afdeu; recomp_jump(c, 0x63afe3u); return;
}
__attribute__((noinline)) void fn_0063afe3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0063afe3 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0063afe6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63afe8u; recomp_jump(c, 0x63b003u); return; }  /* 0063afe8 JE 0x63b003 */
    c->eip = 0x63afe8u; recomp_jump(c, 0x63afeau); return;
}
__attribute__((noinline)) void fn_0063afea(X86 *RECOMP_CTX c) {
    {   /* 0063afea CALL 0x55b100 */
        c->r[4] -= 4; wr32(c->r[4], 0x63afefu);
        recomp_call(c, 0x55b100u);
    }
    c->eip = 0x63afeau; recomp_jump(c, 0x63afefu); return;
}
__attribute__((noinline)) void fn_0063afef(X86 *RECOMP_CTX c) {
    {   /* 0063afef TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63aff1u; recomp_jump(c, 0x63b003u); return; }  /* 0063aff1 JE 0x63b003 */
    c->eip = 0x63aff1u; recomp_jump(c, 0x63aff3u); return;
}
__attribute__((noinline)) void fn_0063aff3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x44u);  /* 0063aff3 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 0063aff6 CALL 0x41e380 */
        c->r[4] -= 4; wr32(c->r[4], 0x63affbu);
        recomp_call(c, 0x41e380u);
    }
    c->eip = 0x63aff6u; recomp_jump(c, 0x63affbu); return;
}
__attribute__((noinline)) void fn_0063affb(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0063affb MOV EBX,EAX */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[3]));  /* 0063affd MOV dword ptr [ESP + 0x60],EBX */
    c->eip = 0x63b001u; recomp_jump(c, 0x63b007u); return;  /* 0063b001 JMP 0x63b007 */
}
__attribute__((noinline)) void fn_0063b003(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x60u));  /* 0063b003 MOV EBX,dword ptr [ESP + 0x60] */
    c->eip = 0x63b003u; recomp_jump(c, 0x63b007u); return;
}
__attribute__((noinline)) void fn_0063b007(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0063b007 MOV EDX,dword ptr [EDI] */
    {   /* 0063b009 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b00b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0063b00c LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0063b010 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063b011 MOV ECX,EDI */
    {   /* 0063b013 CALL dword ptr [EDX + 0x70] */
        uint32_t t_ = rd32((c->r[2] + 0x70u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b016u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b013u; recomp_jump(c, 0x63b016u); return;
}
__attribute__((noinline)) void fn_0063b016(X86 *RECOMP_CTX c) {
    {   /* 0063b016 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b018u; recomp_jump(c, 0x63b175u); return; }  /* 0063b018 JE 0x63b175 */
    c->eip = 0x63b018u; recomp_jump(c, 0x63b01eu); return;
}
__attribute__((noinline)) void fn_0063b01e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x1cu));  /* 0063b01e MOV ECX,dword ptr [EBX + 0x1c] */
    c->r[1] = shr32_f(c, c->r[1], 0x16u);  /* 0063b021 SHR ECX,0x16 */
    {   /* 0063b024 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b027u; recomp_jump(c, 0x63b175u); return; }  /* 0063b027 JE 0x63b175 */
    c->eip = 0x63b027u; recomp_jump(c, 0x63b02du); return;
}
__attribute__((noinline)) void fn_0063b02d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x78u))) & 0xffu);  /* 0063b02d MOV AL,byte ptr [ESP + 0x78] */
    {   /* 0063b031 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b033u; recomp_jump(c, 0x63b175u); return; }  /* 0063b033 JNE 0x63b175 */
    c->eip = 0x63b033u; recomp_jump(c, 0x63b039u); return;
}
__attribute__((noinline)) void fn_0063b039(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x7cu))) & 0xffu);  /* 0063b039 MOV AL,byte ptr [ESP + 0x7c] */
    {   /* 0063b03d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b03fu; recomp_jump(c, 0x63b175u); return; }  /* 0063b03f JNE 0x63b175 */
    c->eip = 0x63b03fu; recomp_jump(c, 0x63b045u); return;
}
__attribute__((noinline)) void fn_0063b045(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0063b045 MOV ECX,EBX */
    {   /* 0063b047 CALL 0x55a7b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b04cu);
        recomp_call(c, 0x55a7b0u);
    }
    c->eip = 0x63b047u; recomp_jump(c, 0x63b04cu); return;
}
__attribute__((noinline)) void fn_0063b04c(X86 *RECOMP_CTX c) {
    {   /* 0063b04c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[0]));  /* 0063b04e MOV dword ptr [ESP + 0x7c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0063b052 FILD dword ptr [ESP + 0x7c] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x63b056u; recomp_jump(c, 0x63b05eu); return; }  /* 0063b056 JGE 0x63b05e */
    c->eip = 0x63b056u; recomp_jump(c, 0x63b058u); return;
}
__attribute__((noinline)) void fn_0063b058(X86 *RECOMP_CTX c) {
    {   /* 0063b058 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x63b058u; recomp_jump(c, 0x63b05eu); return;
}
__attribute__((noinline)) void fn_0063b05e(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x7cu), fto_float(c, ST(c, 0)));  /* 0063b05e FST float ptr [ESP + 0x7c] */
    {   /* 0063b062 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0063b068 FNSTSW AX */
    {   /* 0063b06a TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x63b06du; recomp_jump(c, 0x63b077u); return; }  /* 0063b06d JP 0x63b077 */
    c->eip = 0x63b06du; recomp_jump(c, 0x63b06fu); return;
}
__attribute__((noinline)) void fn_0063b06f(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x7cu), (uint32_t)(0x44160000u));  /* 0063b06f MOV dword ptr [ESP + 0x7c],0x44160000 */
    c->eip = 0x63b06fu; recomp_jump(c, 0x63b077u); return;
}
__attribute__((noinline)) void fn_0063b077(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x2cu));  /* 0063b077 MOV EDX,dword ptr [EDI + 0x2c] */
    {   /* 0063b07a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b07c PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b081 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b086 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b088 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b089 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x63b08eu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x63b089u; recomp_jump(c, 0x63b08eu); return;
}
__attribute__((noinline)) void fn_0063b08e(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0063b08e MOV EBX,EAX */
    c->r[0] = rd32((c->r[4] + 0x74u));  /* 0063b090 MOV EAX,dword ptr [ESP + 0x74] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0x20u))) & 0xffu);  /* 0063b094 MOV AL,byte ptr [EAX + 0x20] */
    {   /* 0063b097 ADD ESP,0x14 */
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
    {   /* 0063b09a CMP AL,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x63b09cu; recomp_jump(c, 0x63b0a2u); return; }  /* 0063b09c JE 0x63b0a2 */
    c->eip = 0x63b09cu; recomp_jump(c, 0x63b09eu); return;
}
__attribute__((noinline)) void fn_0063b09e(X86 *RECOMP_CTX c) {
    {   /* 0063b09e CMP AL,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x63b0a0u; recomp_jump(c, 0x63b0cau); return; }  /* 0063b0a0 JNE 0x63b0ca */
    c->eip = 0x63b0a0u; recomp_jump(c, 0x63b0a2u); return;
}
__attribute__((noinline)) void fn_0063b0a2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0xd0u))) & 0xffu);  /* 0063b0a2 MOV AL,byte ptr [EDI + 0xd0] */
    {   /* 0063b0a8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b0aau; recomp_jump(c, 0x63b0cau); return; }  /* 0063b0aa JE 0x63b0ca */
    c->eip = 0x63b0aau; recomp_jump(c, 0x63b0acu); return;
}
__attribute__((noinline)) void fn_0063b0ac(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0063b0ac MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0063b0ae MOV ECX,ESI */
    {   /* 0063b0b0 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b0b6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b0b0u; recomp_jump(c, 0x63b0b6u); return;
}
__attribute__((noinline)) void fn_0063b0b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0063b0b6 MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 0063b0b8 MOV dword ptr [ESP + 0x14],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0063b0bc MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0063b0bf MOV dword ptr [ESP + 0x18],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0063b0c3 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0063b0c6 MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x63b0c6u; recomp_jump(c, 0x63b0cau); return;
}
__attribute__((noinline)) void fn_0063b0ca(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 0063b0ca LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0063b0ce PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0063b0cf MOV ECX,EBP */
    {   /* 0063b0d1 CALL 0x4ce510 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b0d6u);
        recomp_call(c, 0x4ce510u);
    }
    c->eip = 0x63b0d1u; recomp_jump(c, 0x63b0d6u); return;
}
__attribute__((noinline)) void fn_0063b0d6(X86 *RECOMP_CTX c) {
    {   /* 0063b0d6 FCOMP float ptr [ESP + 0x7c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x7cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0063b0da FNSTSW AX */
    {   /* 0063b0dc TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x63b0dfu; recomp_jump(c, 0x63b14du); return; }  /* 0063b0df JNP 0x63b14d */
    c->eip = 0x63b0dfu; recomp_jump(c, 0x63b0e1u); return;
}
__attribute__((noinline)) void fn_0063b0e1(X86 *RECOMP_CTX c) {
    {   /* 0063b0e1 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b0e3u; recomp_jump(c, 0x63b109u); return; }  /* 0063b0e3 JE 0x63b109 */
    c->eip = 0x63b0e3u; recomp_jump(c, 0x63b0e5u); return;
}
__attribute__((noinline)) void fn_0063b0e5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0063b0e5 MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0063b0e7 MOV ECX,EBX */
    {   /* 0063b0e9 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b0efu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b0e9u; recomp_jump(c, 0x63b0efu); return;
}
__attribute__((noinline)) void fn_0063b0ef(X86 *RECOMP_CTX c) {
    {   /* 0063b0ef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b0f1u; recomp_jump(c, 0x63b109u); return; }  /* 0063b0f1 JE 0x63b109 */
    c->eip = 0x63b0f1u; recomp_jump(c, 0x63b0f3u); return;
}
__attribute__((noinline)) void fn_0063b0f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0063b0f3 MOV EAX,dword ptr [EBX] */
    {   /* 0063b0f5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0063b0f6 MOV ECX,EBX */
    {   /* 0063b0f8 CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b0feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b0f8u; recomp_jump(c, 0x63b0feu); return;
}
__attribute__((noinline)) void fn_0063b0fe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0063b0fe MOV ECX,EAX */
    {   /* 0063b100 CALL 0x604290 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b105u);
        recomp_call(c, 0x604290u);
    }
    c->eip = 0x63b100u; recomp_jump(c, 0x63b105u); return;
}
__attribute__((noinline)) void fn_0063b105(X86 *RECOMP_CTX c) {
    {   /* 0063b105 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b107u; recomp_jump(c, 0x63b14du); return; }  /* 0063b107 JNE 0x63b14d */
    c->eip = 0x63b107u; recomp_jump(c, 0x63b109u); return;
}
__attribute__((noinline)) void fn_0063b109(X86 *RECOMP_CTX c) {
    {   /* 0063b109 CMP EBX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[3], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b10fu; recomp_jump(c, 0x63b13cu); return; }  /* 0063b10f JNE 0x63b13c */
    c->eip = 0x63b10fu; recomp_jump(c, 0x63b111u); return;
}
__attribute__((noinline)) void fn_0063b111(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0063b111 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0063b114 MOV ECX,EBP */
    {   /* 0063b116 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b11cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b116u; recomp_jump(c, 0x63b11cu); return;
}
__attribute__((noinline)) void fn_0063b11c(X86 *RECOMP_CTX c) {
    {   /* 0063b11c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b11eu; recomp_jump(c, 0x63b13cu); return; }  /* 0063b11e JE 0x63b13c */
    c->eip = 0x63b11eu; recomp_jump(c, 0x63b120u); return;
}
__attribute__((noinline)) void fn_0063b120(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0063b120 MOV EAX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[5]);  /* 0063b125 MOV EDX,dword ptr [EBP] */
    {   /* 0063b128 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0063b129 MOV ECX,EBP */
    {   /* 0063b12b CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b131u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b12bu; recomp_jump(c, 0x63b131u); return;
}
__attribute__((noinline)) void fn_0063b131(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0063b131 MOV ECX,EAX */
    {   /* 0063b133 CALL 0x604290 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b138u);
        recomp_call(c, 0x604290u);
    }
    c->eip = 0x63b133u; recomp_jump(c, 0x63b138u); return;
}
__attribute__((noinline)) void fn_0063b138(X86 *RECOMP_CTX c) {
    {   /* 0063b138 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b13au; recomp_jump(c, 0x63b14du); return; }  /* 0063b13a JNE 0x63b14d */
    c->eip = 0x63b13au; recomp_jump(c, 0x63b13cu); return;
}
__attribute__((noinline)) void fn_0063b13c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0063b13c MOV EAX,dword ptr [EDI] */
    {   /* 0063b13e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063b140 MOV ECX,EDI */
    {   /* 0063b142 CALL dword ptr [EAX + 0x8c] */
        uint32_t t_ = rd32((c->r[0] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x63b148u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b142u; recomp_jump(c, 0x63b148u); return;
}
__attribute__((noinline)) void fn_0063b148(X86 *RECOMP_CTX c) {
    c->eip = 0x63b148u; recomp_jump(c, 0x63afbbu); return;  /* 0063b148 JMP 0x63afbb */
}
__attribute__((noinline)) void fn_0063b14d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0063b14d MOV EDX,dword ptr [EDI] */
    {   /* 0063b14f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063b151 MOV ECX,EDI */
    {   /* 0063b153 CALL dword ptr [EDX + 0x8c] */
        uint32_t t_ = rd32((c->r[2] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x63b159u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b153u; recomp_jump(c, 0x63b159u); return;
}
__attribute__((noinline)) void fn_0063b159(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0063b159 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0063b15b MOV ECX,ESI */
    {   /* 0063b15d CALL dword ptr [EAX + 0x30c] */
        uint32_t t_ = rd32((c->r[0] + 0x30cu));
        c->r[4] -= 4; wr32(c->r[4], 0x63b163u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b15du; recomp_jump(c, 0x63b163u); return;
}
__attribute__((noinline)) void fn_0063b163(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x44u));  /* 0063b163 MOV ECX,dword ptr [EDI + 0x44] */
    wr32((c->r[7] + 0x48u), (uint32_t)(c->r[1]));  /* 0063b166 MOV dword ptr [EDI + 0x48],ECX */
    wr32((c->r[7] + 0x44u), (uint32_t)(0x0u));  /* 0063b169 MOV dword ptr [EDI + 0x44],0x0 */
    c->eip = 0x63b170u; recomp_jump(c, 0x63b1f9u); return;  /* 0063b170 JMP 0x63b1f9 */
}
__attribute__((noinline)) void fn_0063b175(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0063b175 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0063b177 MOV ECX,ESI */
    {   /* 0063b179 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b17fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b179u; recomp_jump(c, 0x63b17fu); return;
}
__attribute__((noinline)) void fn_0063b17f(X86 *RECOMP_CTX c) {
    {   /* 0063b17f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[6]);  /* 0063b181 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0063b183 MOV ECX,ESI */
    if (!c->eflags_zf) { c->eip = 0x63b185u; recomp_jump(c, 0x63b1e3u); return; }  /* 0063b185 JNE 0x63b1e3 */
    c->eip = 0x63b185u; recomp_jump(c, 0x63b187u); return;
}
__attribute__((noinline)) void fn_0063b187(X86 *RECOMP_CTX c) {
    {   /* 0063b187 CALL dword ptr [EAX + 0x30c] */
        uint32_t t_ = rd32((c->r[0] + 0x30cu));
        c->r[4] -= 4; wr32(c->r[4], 0x63b18du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b187u; recomp_jump(c, 0x63b18du); return;
}
__attribute__((noinline)) void fn_0063b18d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x44u));  /* 0063b18d MOV ECX,dword ptr [EDI + 0x44] */
    wr32((c->r[7] + 0x48u), (uint32_t)(c->r[1]));  /* 0063b190 MOV dword ptr [EDI + 0x48],ECX */
    c->r[1] = c->r[6];  /* 0063b193 MOV ECX,ESI */
    wr32((c->r[7] + 0x44u), (uint32_t)(0x0u));  /* 0063b195 MOV dword ptr [EDI + 0x44],0x0 */
    {   /* 0063b19c CALL 0x5d4ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b1a1u);
        recomp_call(c, 0x5d4ba0u);
    }
    c->eip = 0x63b19cu; recomp_jump(c, 0x63b1a1u); return;
}
__attribute__((noinline)) void fn_0063b1a1(X86 *RECOMP_CTX c) {
    {   /* 0063b1a1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b1a3u; recomp_jump(c, 0x63b1dcu); return; }  /* 0063b1a3 JNE 0x63b1dc */
    c->eip = 0x63b1a3u; recomp_jump(c, 0x63b1a5u); return;
}
__attribute__((noinline)) void fn_0063b1a5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0063b1a5 MOV EDX,dword ptr [EBP] */
    {   /* 0063b1a8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0063b1aa MOV ECX,EBP */
    {   /* 0063b1ac CALL dword ptr [EDX + 0x334] */
        uint32_t t_ = rd32((c->r[2] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b1b2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b1acu; recomp_jump(c, 0x63b1b2u); return;
}
__attribute__((noinline)) void fn_0063b1b2(X86 *RECOMP_CTX c) {
    {   /* 0063b1b2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b1b4u; recomp_jump(c, 0x63b1f9u); return; }  /* 0063b1b4 JE 0x63b1f9 */
    c->eip = 0x63b1b4u; recomp_jump(c, 0x63b1b6u); return;
}
__attribute__((noinline)) void fn_0063b1b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0063b1b6 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0063b1b9 MOV ECX,EBP */
    {   /* 0063b1bb CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b1c1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b1bbu; recomp_jump(c, 0x63b1c1u); return;
}
__attribute__((noinline)) void fn_0063b1c1(X86 *RECOMP_CTX c) {
    {   /* 0063b1c1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b1c3u; recomp_jump(c, 0x63b1f9u); return; }  /* 0063b1c3 JE 0x63b1f9 */
    c->eip = 0x63b1c3u; recomp_jump(c, 0x63b1c5u); return;
}
__attribute__((noinline)) void fn_0063b1c5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0063b1c5 MOV EDX,dword ptr [EBP] */
    {   /* 0063b1c8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0063b1c9 MOV ECX,EBP */
    {   /* 0063b1cb CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b1d1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b1cbu; recomp_jump(c, 0x63b1d1u); return;
}
__attribute__((noinline)) void fn_0063b1d1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0063b1d1 MOV ECX,EAX */
    {   /* 0063b1d3 CALL 0x604290 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b1d8u);
        recomp_call(c, 0x604290u);
    }
    c->eip = 0x63b1d3u; recomp_jump(c, 0x63b1d8u); return;
}
__attribute__((noinline)) void fn_0063b1d8(X86 *RECOMP_CTX c) {
    {   /* 0063b1d8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b1dau; recomp_jump(c, 0x63b1f9u); return; }  /* 0063b1da JE 0x63b1f9 */
    c->eip = 0x63b1dau; recomp_jump(c, 0x63b1dcu); return;
}
__attribute__((noinline)) void fn_0063b1dc(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x74u), (uint8_t)(0x0u));  /* 0063b1dc MOV byte ptr [ESP + 0x74],0x0 */
    c->eip = 0x63b1e1u; recomp_jump(c, 0x63b1f9u); return;  /* 0063b1e1 JMP 0x63b1f9 */
}
__attribute__((noinline)) void fn_0063b1e3(X86 *RECOMP_CTX c) {
    {   /* 0063b1e3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b1e4 CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b1eau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b1e4u; recomp_jump(c, 0x63b1eau); return;
}
__attribute__((noinline)) void fn_0063b1ea(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0063b1ea MOV ECX,EAX */
    {   /* 0063b1ec CALL 0x604290 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b1f1u);
        recomp_call(c, 0x604290u);
    }
    c->eip = 0x63b1ecu; recomp_jump(c, 0x63b1f1u); return;
}
__attribute__((noinline)) void fn_0063b1f1(X86 *RECOMP_CTX c) {
    {   /* 0063b1f1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b1f3u; recomp_jump(c, 0x63b405u); return; }  /* 0063b1f3 JNE 0x63b405 */
    c->eip = 0x63b1f3u; recomp_jump(c, 0x63b1f9u); return;
}
__attribute__((noinline)) void fn_0063b1f9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x70u));  /* 0063b1f9 MOV EAX,dword ptr [ESP + 0x70] */
    c->r[2] = rd32(c->r[7]);  /* 0063b1fd MOV EDX,dword ptr [EDI] */
    {   /* 0063b1ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063b200 MOV ECX,EDI */
    {   /* 0063b202 CALL dword ptr [EDX + 0x148] */
        uint32_t t_ = rd32((c->r[2] + 0x148u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b208u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b202u; recomp_jump(c, 0x63b208u); return;
}
__attribute__((noinline)) void fn_0063b208(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad51cau)) & 0xffu);  /* 0063b208 MOV AL,byte ptr [0xad51ca] */
    {   /* 0063b20d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b20fu; recomp_jump(c, 0x63b382u); return; }  /* 0063b20f JNE 0x63b382 */
    c->eip = 0x63b20fu; recomp_jump(c, 0x63b215u); return;
}
__attribute__((noinline)) void fn_0063b215(X86 *RECOMP_CTX c) {
    {   /* 0063b215 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b216 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4dc4u;  /* 0063b218 MOV ECX,0xae4dc4 */
    {   /* 0063b21d CALL 0x6671a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b222u);
        recomp_call(c, 0x6671a0u);
    }
    c->eip = 0x63b21du; recomp_jump(c, 0x63b222u); return;
}
__attribute__((noinline)) void fn_0063b222(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0063b222 MOV EBX,EAX */
    {   /* 0063b224 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0063b226 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[3]));  /* 0063b228 MOV dword ptr [ESP + 0x60],EBX */
    if (c->eflags_zf) { c->eip = 0x63b22cu; recomp_jump(c, 0x63b30au); return; }  /* 0063b22c JE 0x63b30a */
    c->eip = 0x63b22cu; recomp_jump(c, 0x63b232u); return;
}
__attribute__((noinline)) void fn_0063b232(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0063b232 MOV EAX,dword ptr [EBX] */
    {   /* 0063b234 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b236u; recomp_jump(c, 0x63b306u); return; }  /* 0063b236 JE 0x63b306 */
    c->eip = 0x63b236u; recomp_jump(c, 0x63b23cu); return;
}
__attribute__((noinline)) void fn_0063b23c(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0063b23c MOV EBX,dword ptr [EBX + 0x4] */
    c->r[7] = c->r[0];  /* 0063b23f MOV EDI,EAX */
    {   /* 0063b241 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0063b243 MOV dword ptr [ESP + 0x7c],EBX */
    if (c->eflags_zf) { c->eip = 0x63b247u; recomp_jump(c, 0x63b2a8u); return; }  /* 0063b247 JE 0x63b2a8 */
    c->eip = 0x63b247u; recomp_jump(c, 0x63b249u); return;
}
__attribute__((noinline)) void fn_0063b249(X86 *RECOMP_CTX c) {
    {   /* 0063b249 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b24b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063b24c MOV ECX,EDI */
    {   /* 0063b24e CALL 0x665bf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b253u);
        recomp_call(c, 0x665bf0u);
    }
    c->eip = 0x63b24eu; recomp_jump(c, 0x63b253u); return;
}
__attribute__((noinline)) void fn_0063b253(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x4u))) & 0xffu);  /* 0063b253 MOV CL,byte ptr [EAX + 0x4] */
    {   /* 0063b256 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b258u; recomp_jump(c, 0x63b2efu); return; }  /* 0063b258 JNE 0x63b2ef */
    c->eip = 0x63b258u; recomp_jump(c, 0x63b25eu); return;
}
__attribute__((noinline)) void fn_0063b25e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x70u))) & 0xffu);  /* 0063b25e MOV AL,byte ptr [ESP + 0x70] */
    {   /* 0063b262 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b264u; recomp_jump(c, 0x63b2efu); return; }  /* 0063b264 JNE 0x63b2ef */
    c->eip = 0x63b264u; recomp_jump(c, 0x63b26au); return;
}
__attribute__((noinline)) void fn_0063b26a(X86 *RECOMP_CTX c) {
    {   /* 0063b26a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b26b PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4dc4u;  /* 0063b26d MOV ECX,0xae4dc4 */
    {   /* 0063b272 CALL 0x6671a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b277u);
        recomp_call(c, 0x6671a0u);
    }
    c->eip = 0x63b272u; recomp_jump(c, 0x63b277u); return;
}
__attribute__((noinline)) void fn_0063b277(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0063b277 MOV EBX,EAX */
    c->r[7] = rd32(c->r[3]);  /* 0063b279 MOV EDI,dword ptr [EBX] */
    {   /* 0063b27b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b27du; recomp_jump(c, 0x63b28du); return; }  /* 0063b27d JE 0x63b28d */
    c->eip = 0x63b27du; recomp_jump(c, 0x63b27fu); return;
}
__attribute__((noinline)) void fn_0063b27f(X86 *RECOMP_CTX c) {
    {   /* 0063b27f PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b281 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b283 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063b284 MOV ECX,EDI */
    {   /* 0063b286 CALL 0x666ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b28bu);
        recomp_call(c, 0x666ff0u);
    }
    c->eip = 0x63b286u; recomp_jump(c, 0x63b28bu); return;
}
__attribute__((noinline)) void fn_0063b28b(X86 *RECOMP_CTX c) {
    c->eip = 0x63b28bu; recomp_jump(c, 0x63b28fu); return;  /* 0063b28b JMP 0x63b28f */
}
__attribute__((noinline)) void fn_0063b28d(X86 *RECOMP_CTX c) {
    {   /* 0063b28d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x63b28du; recomp_jump(c, 0x63b28fu); return;
}
__attribute__((noinline)) void fn_0063b28f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0063b28f MOV ECX,EBX */
    {   /* 0063b291 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b296u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x63b291u; recomp_jump(c, 0x63b296u); return;
}
__attribute__((noinline)) void fn_0063b296(X86 *RECOMP_CTX c) {
    {   /* 0063b296 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b297 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b29cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x63b297u; recomp_jump(c, 0x63b29cu); return;
}
__attribute__((noinline)) void fn_0063b29c(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x80u));  /* 0063b29c MOV EBX,dword ptr [ESP + 0x80] */
    {   /* 0063b2a3 ADD ESP,0x4 */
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
    c->eip = 0x63b2a6u; recomp_jump(c, 0x63b2feu); return;  /* 0063b2a6 JMP 0x63b2fe */
}
__attribute__((noinline)) void fn_0063b2a8(X86 *RECOMP_CTX c) {
    {   /* 0063b2a8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b2a9 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4dc4u;  /* 0063b2ab MOV ECX,0xae4dc4 */
    {   /* 0063b2b0 CALL 0x6671a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b2b5u);
        recomp_call(c, 0x6671a0u);
    }
    c->eip = 0x63b2b0u; recomp_jump(c, 0x63b2b5u); return;
}
__attribute__((noinline)) void fn_0063b2b5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 0063b2b5 MOV EDI,dword ptr [EAX] */
    {   /* 0063b2b7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[0]));  /* 0063b2b9 MOV dword ptr [ESP + 0x7c],EAX */
    if (c->eflags_zf) { c->eip = 0x63b2bdu; recomp_jump(c, 0x63b2d5u); return; }  /* 0063b2bd JE 0x63b2d5 */
    c->eip = 0x63b2bdu; recomp_jump(c, 0x63b2bfu); return;
}
__attribute__((noinline)) void fn_0063b2bf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x70u))) & 0xffu);  /* 0063b2bf MOV AL,byte ptr [ESP + 0x70] */
    {   /* 0063b2c3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0063b2c5 SETE CL */
    {   /* 0063b2c8 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b2ca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b2cb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063b2cc MOV ECX,EDI */
    {   /* 0063b2ce CALL 0x666ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b2d3u);
        recomp_call(c, 0x666ff0u);
    }
    c->eip = 0x63b2ceu; recomp_jump(c, 0x63b2d3u); return;
}
__attribute__((noinline)) void fn_0063b2d3(X86 *RECOMP_CTX c) {
    c->eip = 0x63b2d3u; recomp_jump(c, 0x63b2d7u); return;  /* 0063b2d3 JMP 0x63b2d7 */
}
__attribute__((noinline)) void fn_0063b2d5(X86 *RECOMP_CTX c) {
    {   /* 0063b2d5 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x63b2d5u; recomp_jump(c, 0x63b2d7u); return;
}
__attribute__((noinline)) void fn_0063b2d7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x7cu));  /* 0063b2d7 MOV ECX,dword ptr [ESP + 0x7c] */
    {   /* 0063b2db CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b2e0u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x63b2dbu; recomp_jump(c, 0x63b2e0u); return;
}
__attribute__((noinline)) void fn_0063b2e0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x7cu));  /* 0063b2e0 MOV EDX,dword ptr [ESP + 0x7c] */
    {   /* 0063b2e4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b2e5 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b2eau);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x63b2e5u; recomp_jump(c, 0x63b2eau); return;
}
__attribute__((noinline)) void fn_0063b2ea(X86 *RECOMP_CTX c) {
    {   /* 0063b2ea ADD ESP,0x4 */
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
    c->eip = 0x63b2edu; recomp_jump(c, 0x63b2feu); return;  /* 0063b2ed JMP 0x63b2fe */
}
__attribute__((noinline)) void fn_0063b2ef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x70u));  /* 0063b2ef MOV EAX,dword ptr [ESP + 0x70] */
    {   /* 0063b2f3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b2f5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b2f6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063b2f7 MOV ECX,EDI */
    {   /* 0063b2f9 CALL 0x666ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b2feu);
        recomp_call(c, 0x666ff0u);
    }
    c->eip = 0x63b2f9u; recomp_jump(c, 0x63b2feu); return;
}
__attribute__((noinline)) void fn_0063b2fe(X86 *RECOMP_CTX c) {
    {   /* 0063b2fe TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b300u; recomp_jump(c, 0x63b232u); return; }  /* 0063b300 JNE 0x63b232 */
    c->eip = 0x63b300u; recomp_jump(c, 0x63b306u); return;
}
__attribute__((noinline)) void fn_0063b306(X86 *RECOMP_CTX c) {
    {   /* 0063b306 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b308u; recomp_jump(c, 0x63b36au); return; }  /* 0063b308 JNE 0x63b36a */
    c->eip = 0x63b308u; recomp_jump(c, 0x63b30au); return;
}
__attribute__((noinline)) void fn_0063b30a(X86 *RECOMP_CTX c) {
    {   /* 0063b30a PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b30c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b311u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x63b30cu; recomp_jump(c, 0x63b311u); return;
}
__attribute__((noinline)) void fn_0063b311(X86 *RECOMP_CTX c) {
    {   /* 0063b311 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[0]));  /* 0063b314 MOV dword ptr [ESP + 0x7c],EAX */
    {   /* 0063b318 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(0x1u));  /* 0063b31a MOV dword ptr [ESP + 0x54],0x1 */
    if (c->eflags_zf) { c->eip = 0x63b322u; recomp_jump(c, 0x63b32fu); return; }  /* 0063b322 JE 0x63b32f */
    c->eip = 0x63b322u; recomp_jump(c, 0x63b324u); return;
}
__attribute__((noinline)) void fn_0063b324(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0063b324 MOV ECX,EAX */
    {   /* 0063b326 CALL 0x665ab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b32bu);
        recomp_call(c, 0x665ab0u);
    }
    c->eip = 0x63b326u; recomp_jump(c, 0x63b32bu); return;
}
__attribute__((noinline)) void fn_0063b32b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0063b32b MOV EDI,EAX */
    c->eip = 0x63b32du; recomp_jump(c, 0x63b331u); return;  /* 0063b32d JMP 0x63b331 */
}
__attribute__((noinline)) void fn_0063b32f(X86 *RECOMP_CTX c) {
    {   /* 0063b32f XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x63b32fu; recomp_jump(c, 0x63b331u); return;
}
__attribute__((noinline)) void fn_0063b331(X86 *RECOMP_CTX c) {
    {   /* 0063b331 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4dc4u;  /* 0063b332 MOV ECX,0xae4dc4 */
    wr32((c->r[4] + 0x58u), (uint32_t)(0xffffffffu));  /* 0063b337 MOV dword ptr [ESP + 0x58],0xffffffff */
    wr32((c->r[7] + 0xcu), (uint32_t)(0xcu));  /* 0063b33f MOV dword ptr [EDI + 0xc],0xc */
    {   /* 0063b346 CALL 0x666450 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b34bu);
        recomp_call(c, 0x666450u);
    }
    c->eip = 0x63b346u; recomp_jump(c, 0x63b34bu); return;
}
__attribute__((noinline)) void fn_0063b34b(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x70u));  /* 0063b34b MOV EBX,dword ptr [ESP + 0x70] */
    {   /* 0063b34f PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b351 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b352 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063b353 MOV ECX,EDI */
    {   /* 0063b355 CALL 0x666ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b35au);
        recomp_call(c, 0x666ff0u);
    }
    c->eip = 0x63b355u; recomp_jump(c, 0x63b35au); return;
}
__attribute__((noinline)) void fn_0063b35a(X86 *RECOMP_CTX c) {
    {   /* 0063b35a TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0063b35c SETE CL */
    {   /* 0063b35f PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b361 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b362 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063b363 MOV ECX,EDI */
    {   /* 0063b365 CALL 0x666ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b36au);
        recomp_call(c, 0x666ff0u);
    }
    c->eip = 0x63b365u; recomp_jump(c, 0x63b36au); return;
}
__attribute__((noinline)) void fn_0063b36a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x60u));  /* 0063b36a MOV EDI,dword ptr [ESP + 0x60] */
    c->r[1] = c->r[7];  /* 0063b36e MOV ECX,EDI */
    {   /* 0063b370 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b375u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x63b370u; recomp_jump(c, 0x63b375u); return;
}
__attribute__((noinline)) void fn_0063b375(X86 *RECOMP_CTX c) {
    {   /* 0063b375 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b376 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b37bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x63b376u; recomp_jump(c, 0x63b37bu); return;
}
__attribute__((noinline)) void fn_0063b37b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0063b37b MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0063b37f ADD ESP,0x4 */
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
    c->eip = 0x63b37fu; recomp_jump(c, 0x63b382u); return;
}
__attribute__((noinline)) void fn_0063b382(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x78u));  /* 0063b382 MOV EDX,dword ptr [ESP + 0x78] */
    {   /* 0063b386 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0063b388 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b38au; recomp_jump(c, 0x63b391u); return; }  /* 0063b38a JE 0x63b391 */
    c->eip = 0x63b38au; recomp_jump(c, 0x63b38cu); return;
}
__attribute__((noinline)) void fn_0063b38c(X86 *RECOMP_CTX c) {
    c->r[1] = 0xc8u;  /* 0063b38c MOV ECX,0xc8 */
    c->eip = 0x63b38cu; recomp_jump(c, 0x63b391u); return;
}
__attribute__((noinline)) void fn_0063b391(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0063b391 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0063b394 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x70u), (uint8_t)(0x0u));  /* 0063b396 MOV byte ptr [ESP + 0x70],0x0 */
    if (c->eflags_zf) { c->eip = 0x63b39bu; recomp_jump(c, 0x63b3bcu); return; }  /* 0063b39b JE 0x63b3bc */
    c->eip = 0x63b39bu; recomp_jump(c, 0x63b39du); return;
}
__attribute__((noinline)) void fn_0063b39d(X86 *RECOMP_CTX c) {
    {   /* 0063b39d CMP byte ptr [EAX + 0x20],0x4 */
        uint32_t ad_ = (c->r[0] + 0x20u);
        uint32_t a_ = rd8(ad_), b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b3a1u; recomp_jump(c, 0x63b3b7u); return; }  /* 0063b3a1 JE 0x63b3b7 */
    c->eip = 0x63b3a1u; recomp_jump(c, 0x63b3a3u); return;
}
__attribute__((noinline)) void fn_0063b3a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0063b3a3 MOV EAX,dword ptr [EAX + 0x1c] */
    c->r[3] = c->r[0];  /* 0063b3a6 MOV EBX,EAX */
    c->r[3] = shr32_f(c, c->r[3], 0x15u);  /* 0063b3a8 SHR EBX,0x15 */
    {   /* 0063b3ab TEST BL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b3aeu; recomp_jump(c, 0x63b3b7u); return; }  /* 0063b3ae JNE 0x63b3b7 */
    c->eip = 0x63b3aeu; recomp_jump(c, 0x63b3b0u); return;
}
__attribute__((noinline)) void fn_0063b3b0(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0x14u);  /* 0063b3b0 SHR EAX,0x14 */
    {   /* 0063b3b3 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b3b5u; recomp_jump(c, 0x63b3bcu); return; }  /* 0063b3b5 JE 0x63b3bc */
    c->eip = 0x63b3b5u; recomp_jump(c, 0x63b3b7u); return;
}
__attribute__((noinline)) void fn_0063b3b7(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x70u), (uint8_t)(0x1u));  /* 0063b3b7 MOV byte ptr [ESP + 0x70],0x1 */
    c->eip = 0x63b3b7u; recomp_jump(c, 0x63b3bcu); return;
}
__attribute__((noinline)) void fn_0063b3bc(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x80u));  /* 0063b3bc MOV EBX,dword ptr [ESP + 0x80] */
    c->r[0] = rd32(c->r[6]);  /* 0063b3c3 MOV EAX,dword ptr [ESI] */
    {   /* 0063b3c5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b3c6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x70u));  /* 0063b3c7 MOV ECX,dword ptr [ESP + 0x70] */
    {   /* 0063b3cb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x80u));  /* 0063b3cc MOV ECX,dword ptr [ESP + 0x80] */
    {   /* 0063b3d3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b3d4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b3d5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0063b3d6 MOV ECX,ESI */
    {   /* 0063b3d8 CALL dword ptr [EAX + 0x32c] */
        uint32_t t_ = rd32((c->r[0] + 0x32cu));
        c->r[4] -= 4; wr32(c->r[4], 0x63b3deu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b3d8u; recomp_jump(c, 0x63b3deu); return;
}
__attribute__((noinline)) void fn_0063b3de(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0063b3de MOV ECX,dword ptr [0xad51d4] */
    {   /* 0063b3e4 CMP EBP,ECX */
        uint32_t a_ = c->r[5], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b3e6u; recomp_jump(c, 0x63b3eeu); return; }  /* 0063b3e6 JNE 0x63b3ee */
    c->eip = 0x63b3e6u; recomp_jump(c, 0x63b3e8u); return;
}
__attribute__((noinline)) void fn_0063b3e8(X86 *RECOMP_CTX c) {
    {   /* 0063b3e8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b3e9 CALL 0x64b240 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b3eeu);
        recomp_call(c, 0x64b240u);
    }
    c->eip = 0x63b3e9u; recomp_jump(c, 0x63b3eeu); return;
}
__attribute__((noinline)) void fn_0063b3ee(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x70u))) & 0xffu);  /* 0063b3ee MOV AL,byte ptr [ESP + 0x70] */
    {   /* 0063b3f2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b3f4u; recomp_jump(c, 0x63b405u); return; }  /* 0063b3f4 JE 0x63b405 */
    c->eip = 0x63b3f4u; recomp_jump(c, 0x63b3f6u); return;
}
__attribute__((noinline)) void fn_0063b3f6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0063b3f6 MOV EDX,dword ptr [EDI] */
    {   /* 0063b3f8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b3fa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b3fc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063b3fd MOV ECX,EDI */
    {   /* 0063b3ff CALL dword ptr [EDX + 0x584] */
        uint32_t t_ = rd32((c->r[2] + 0x584u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b405u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b3ffu; recomp_jump(c, 0x63b405u); return;
}
__attribute__((noinline)) void fn_0063b405(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 0063b405 MOV ECX,dword ptr [ESP + 0x4c] */
    {   /* 0063b409 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0063b40a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0063b40b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0063b40c MOV AL,0x1 */
    {   /* 0063b40e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0063b40f MOV dword ptr FS:[0x0],ECX */
    {   /* 0063b416 ADD ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 0063b419 RET 0x28 */
}
__attribute__((noinline)) void fn_0063b420(X86 *RECOMP_CTX c) {
    {   /* 0063b420 SUB ESP,0x38 */
        uint32_t a_ = c->r[4], b_ = 0x38u;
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
    {   /* 0063b423 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b424 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b425 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b426 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0063b427 MOV EDI,ECX */
    c->r[0] = rd32(c->r[7]);  /* 0063b429 MOV EAX,dword ptr [EDI] */
    {   /* 0063b42b CALL dword ptr [EAX + 0x180] */
        uint32_t t_ = rd32((c->r[0] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b431u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b42bu; recomp_jump(c, 0x63b431u); return;
}
__attribute__((noinline)) void fn_0063b431(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x4cu));  /* 0063b431 MOV ESI,dword ptr [ESP + 0x4c] */
    c->r[3] = c->r[0];  /* 0063b435 MOV EBX,EAX */
    c->r[0] = rd32((c->r[7] + 0x2cu));  /* 0063b437 MOV EAX,dword ptr [EDI + 0x2c] */
    {   /* 0063b43a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b43cu; recomp_jump(c, 0x63b449u); return; }  /* 0063b43c JNE 0x63b449 */
    c->eip = 0x63b43cu; recomp_jump(c, 0x63b43eu); return;
}
__attribute__((noinline)) void fn_0063b43e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0063b43e MOV EDX,dword ptr [EDI] */
    {   /* 0063b440 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063b441 MOV ECX,EDI */
    {   /* 0063b443 CALL dword ptr [EDX + 0x554] */
        uint32_t t_ = rd32((c->r[2] + 0x554u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b449u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b443u; recomp_jump(c, 0x63b449u); return;
}
__attribute__((noinline)) void fn_0063b449(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0063b449 MOV ECX,ESI */
    {   /* 0063b44b CALL 0x5d47f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b450u);
        recomp_call(c, 0x5d47f0u);
    }
    c->eip = 0x63b44bu; recomp_jump(c, 0x63b450u); return;
}
__attribute__((noinline)) void fn_0063b450(X86 *RECOMP_CTX c) {
    {   /* 0063b450 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b452u; recomp_jump(c, 0x63b4abu); return; }  /* 0063b452 JNE 0x63b4ab */
    c->eip = 0x63b452u; recomp_jump(c, 0x63b454u); return;
}
__attribute__((noinline)) void fn_0063b454(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x2cu));  /* 0063b454 MOV EAX,dword ptr [EDI + 0x2c] */
    {   /* 0063b457 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b459u; recomp_jump(c, 0x63b47bu); return; }  /* 0063b459 JE 0x63b47b */
    c->eip = 0x63b459u; recomp_jump(c, 0x63b45bu); return;
}
__attribute__((noinline)) void fn_0063b45b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0063b45b MOV ECX,EAX */
    c->r[0] = rd32(c->r[1]);  /* 0063b45d MOV EAX,dword ptr [ECX] */
    {   /* 0063b45f CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b465u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b45fu; recomp_jump(c, 0x63b465u); return;
}
__attribute__((noinline)) void fn_0063b465(X86 *RECOMP_CTX c) {
    {   /* 0063b465 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b467u; recomp_jump(c, 0x63b4abu); return; }  /* 0063b467 JNE 0x63b4ab */
    c->eip = 0x63b467u; recomp_jump(c, 0x63b469u); return;
}
__attribute__((noinline)) void fn_0063b469(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x2cu));  /* 0063b469 MOV ECX,dword ptr [EDI + 0x2c] */
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0063b46c MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 0063b46f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0063b470 MOV ECX,ESI */
    {   /* 0063b472 CALL 0x4cec90 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b477u);
        recomp_call(c, 0x4cec90u);
    }
    c->eip = 0x63b472u; recomp_jump(c, 0x63b477u); return;
}
__attribute__((noinline)) void fn_0063b477(X86 *RECOMP_CTX c) {
    {   /* 0063b477 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b479u; recomp_jump(c, 0x63b4abu); return; }  /* 0063b479 JNE 0x63b4ab */
    c->eip = 0x63b479u; recomp_jump(c, 0x63b47bu); return;
}
__attribute__((noinline)) void fn_0063b47b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0063b47b MOV EDX,dword ptr [EDI] */
    {   /* 0063b47d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b47f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063b480 MOV ECX,EDI */
    {   /* 0063b482 CALL dword ptr [EDX + 0x184] */
        uint32_t t_ = rd32((c->r[2] + 0x184u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b488u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b482u; recomp_jump(c, 0x63b488u); return;
}
__attribute__((noinline)) void fn_0063b488(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0xd0u))) & 0xffu);  /* 0063b488 MOV AL,byte ptr [EDI + 0xd0] */
    {   /* 0063b48e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b490u; recomp_jump(c, 0x63bb5fu); return; }  /* 0063b490 JNE 0x63bb5f */
    c->eip = 0x63b490u; recomp_jump(c, 0x63b496u); return;
}
__attribute__((noinline)) void fn_0063b496(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0063b496 MOV EAX,dword ptr [EDI] */
    {   /* 0063b498 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063b499 MOV ECX,EDI */
    {   /* 0063b49b CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b4a1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b49bu; recomp_jump(c, 0x63b4a1u); return;
}
__attribute__((noinline)) void fn_0063b4a1(X86 *RECOMP_CTX c) {
    {   /* 0063b4a1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0063b4a2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0063b4a3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0063b4a4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0063b4a5 ADD ESP,0x38 */
        uint32_t a_ = c->r[4], b_ = 0x38u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0063b4a8 RET 0x4 */
}
__attribute__((noinline)) void fn_0063b4ab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x2cu));  /* 0063b4ab MOV EAX,dword ptr [EDI + 0x2c] */
    {   /* 0063b4ae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x4cu), (uint8_t)(0x0u));  /* 0063b4b0 MOV byte ptr [ESP + 0x4c],0x0 */
    if (c->eflags_zf) { c->eip = 0x63b4b5u; recomp_jump(c, 0x63b523u); return; }  /* 0063b4b5 JE 0x63b523 */
    c->eip = 0x63b4b5u; recomp_jump(c, 0x63b4b7u); return;
}
__attribute__((noinline)) void fn_0063b4b7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0063b4b7 MOV ECX,EAX */
    c->r[2] = rd32(c->r[1]);  /* 0063b4b9 MOV EDX,dword ptr [ECX] */
    {   /* 0063b4bb CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b4c1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b4bbu; recomp_jump(c, 0x63b4c1u); return;
}
__attribute__((noinline)) void fn_0063b4c1(X86 *RECOMP_CTX c) {
    {   /* 0063b4c1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b4c3u; recomp_jump(c, 0x63b523u); return; }  /* 0063b4c3 JE 0x63b523 */
    c->eip = 0x63b4c3u; recomp_jump(c, 0x63b4c5u); return;
}
__attribute__((noinline)) void fn_0063b4c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x2cu));  /* 0063b4c5 MOV EAX,dword ptr [EDI + 0x2c] */
    {   /* 0063b4c8 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x63b4cau; recomp_jump(c, 0x63b523u); return; }  /* 0063b4ca JE 0x63b523 */
    c->eip = 0x63b4cau; recomp_jump(c, 0x63b4ccu); return;
}
__attribute__((noinline)) void fn_0063b4cc(X86 *RECOMP_CTX c) {
    {   /* 0063b4cc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b4ce PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b4d3 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b4d8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b4da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x60u), (uint8_t)(0x1u));  /* 0063b4db MOV byte ptr [ESP + 0x60],0x1 */
    {   /* 0063b4e0 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x63b4e5u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x63b4e0u; recomp_jump(c, 0x63b4e5u); return;
}
__attribute__((noinline)) void fn_0063b4e5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x58u));  /* 0063b4e5 MOV EAX,dword ptr [EAX + 0x58] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0063b4e8 MOV ECX,dword ptr [EAX + 0x8] */
    c->r[2] = rd32((c->r[7] + 0x2cu));  /* 0063b4eb MOV EDX,dword ptr [EDI + 0x2c] */
    c->r[0] = rd32(0xad51d4u);  /* 0063b4ee MOV EAX,dword ptr [0xad51d4] */
    {   /* 0063b4f3 ADD ESP,0x14 */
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
    {   /* 0063b4f6 CMP EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b4f8u; recomp_jump(c, 0x63b523u); return; }  /* 0063b4f8 JE 0x63b523 */
    c->eip = 0x63b4f8u; recomp_jump(c, 0x63b4fau); return;
}
__attribute__((noinline)) void fn_0063b4fa(X86 *RECOMP_CTX c) {
    {   /* 0063b4fa TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b4fcu; recomp_jump(c, 0x63b50du); return; }  /* 0063b4fc JE 0x63b50d */
    c->eip = 0x63b4fcu; recomp_jump(c, 0x63b4feu); return;
}
__attribute__((noinline)) void fn_0063b4fe(X86 *RECOMP_CTX c) {
    {   /* 0063b4fe CMP byte ptr [ECX + 0x20],0x1 */
        uint32_t ad_ = (c->r[1] + 0x20u);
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
    if (c->eflags_zf) { c->eip = 0x63b502u; recomp_jump(c, 0x63b523u); return; }  /* 0063b502 JE 0x63b523 */
    c->eip = 0x63b502u; recomp_jump(c, 0x63b504u); return;
}
__attribute__((noinline)) void fn_0063b504(X86 *RECOMP_CTX c) {
    {   /* 0063b504 CALL 0x55a1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b509u);
        recomp_call(c, 0x55a1c0u);
    }
    c->eip = 0x63b504u; recomp_jump(c, 0x63b509u); return;
}
__attribute__((noinline)) void fn_0063b509(X86 *RECOMP_CTX c) {
    {   /* 0063b509 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b50bu; recomp_jump(c, 0x63b523u); return; }  /* 0063b50b JNE 0x63b523 */
    c->eip = 0x63b50bu; recomp_jump(c, 0x63b50du); return;
}
__attribute__((noinline)) void fn_0063b50d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0063b50d MOV EAX,dword ptr [EDI] */
    {   /* 0063b50f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0063b511 MOV ECX,EDI */
    {   /* 0063b513 CALL dword ptr [EAX + 0x178] */
        uint32_t t_ = rd32((c->r[0] + 0x178u));
        c->r[4] -= 4; wr32(c->r[4], 0x63b519u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x63b513u; recomp_jump(c, 0x63b519u); return;
}
bool unit_0063ad45(X86* c, uint32_t va) {
    switch (va) {
    case 0x63ad45: fn_0063ad45(c); return true;
    case 0x63ad6f: fn_0063ad6f(c); return true;
    case 0x63ad81: fn_0063ad81(c); return true;
    case 0x63ad8f: fn_0063ad8f(c); return true;
    case 0x63ad96: fn_0063ad96(c); return true;
    case 0x63ad9f: fn_0063ad9f(c); return true;
    case 0x63ada6: fn_0063ada6(c); return true;
    case 0x63adaf: fn_0063adaf(c); return true;
    case 0x63adb9: fn_0063adb9(c); return true;
    case 0x63adc1: fn_0063adc1(c); return true;
    case 0x63adcb: fn_0063adcb(c); return true;
    case 0x63adcf: fn_0063adcf(c); return true;
    case 0x63adda: fn_0063adda(c); return true;
    case 0x63ade1: fn_0063ade1(c); return true;
    case 0x63ade9: fn_0063ade9(c); return true;
    case 0x63adf3: fn_0063adf3(c); return true;
    case 0x63adfb: fn_0063adfb(c); return true;
    case 0x63ae07: fn_0063ae07(c); return true;
    case 0x63ae25: fn_0063ae25(c); return true;
    case 0x63ae2c: fn_0063ae2c(c); return true;
    case 0x63ae38: fn_0063ae38(c); return true;
    case 0x63ae4d: fn_0063ae4d(c); return true;
    case 0x63ae57: fn_0063ae57(c); return true;
    case 0x63ae5b: fn_0063ae5b(c); return true;
    case 0x63ae65: fn_0063ae65(c); return true;
    case 0x63ae69: fn_0063ae69(c); return true;
    case 0x63ae70: fn_0063ae70(c); return true;
    case 0x63ae74: fn_0063ae74(c); return true;
    case 0x63ae85: fn_0063ae85(c); return true;
    case 0x63ae96: fn_0063ae96(c); return true;
    case 0x63aea9: fn_0063aea9(c); return true;
    case 0x63aeb3: fn_0063aeb3(c); return true;
    case 0x63aeb9: fn_0063aeb9(c); return true;
    case 0x63aed0: fn_0063aed0(c); return true;
    case 0x63aeda: fn_0063aeda(c); return true;
    case 0x63aee2: fn_0063aee2(c); return true;
    case 0x63aee7: fn_0063aee7(c); return true;
    case 0x63aef3: fn_0063aef3(c); return true;
    case 0x63aefe: fn_0063aefe(c); return true;
    case 0x63af05: fn_0063af05(c); return true;
    case 0x63af0e: fn_0063af0e(c); return true;
    case 0x63af12: fn_0063af12(c); return true;
    case 0x63af1a: fn_0063af1a(c); return true;
    case 0x63af21: fn_0063af21(c); return true;
    case 0x63af29: fn_0063af29(c); return true;
    case 0x63af31: fn_0063af31(c); return true;
    case 0x63af38: fn_0063af38(c); return true;
    case 0x63af40: fn_0063af40(c); return true;
    case 0x63af4b: fn_0063af4b(c); return true;
    case 0x63af56: fn_0063af56(c); return true;
    case 0x63af5d: fn_0063af5d(c); return true;
    case 0x63af64: fn_0063af64(c); return true;
    case 0x63af6d: fn_0063af6d(c); return true;
    case 0x63af83: fn_0063af83(c); return true;
    case 0x63af8e: fn_0063af8e(c); return true;
    case 0x63af98: fn_0063af98(c); return true;
    case 0x63af9c: fn_0063af9c(c); return true;
    case 0x63afa6: fn_0063afa6(c); return true;
    case 0x63afaa: fn_0063afaa(c); return true;
    case 0x63afbb: fn_0063afbb(c); return true;
    case 0x63afd2: fn_0063afd2(c); return true;
    case 0x63afe3: fn_0063afe3(c); return true;
    case 0x63afea: fn_0063afea(c); return true;
    case 0x63afef: fn_0063afef(c); return true;
    case 0x63aff3: fn_0063aff3(c); return true;
    case 0x63affb: fn_0063affb(c); return true;
    case 0x63b003: fn_0063b003(c); return true;
    case 0x63b007: fn_0063b007(c); return true;
    case 0x63b016: fn_0063b016(c); return true;
    case 0x63b01e: fn_0063b01e(c); return true;
    case 0x63b02d: fn_0063b02d(c); return true;
    case 0x63b039: fn_0063b039(c); return true;
    case 0x63b045: fn_0063b045(c); return true;
    case 0x63b04c: fn_0063b04c(c); return true;
    case 0x63b058: fn_0063b058(c); return true;
    case 0x63b05e: fn_0063b05e(c); return true;
    case 0x63b06f: fn_0063b06f(c); return true;
    case 0x63b077: fn_0063b077(c); return true;
    case 0x63b08e: fn_0063b08e(c); return true;
    case 0x63b09e: fn_0063b09e(c); return true;
    case 0x63b0a2: fn_0063b0a2(c); return true;
    case 0x63b0ac: fn_0063b0ac(c); return true;
    case 0x63b0b6: fn_0063b0b6(c); return true;
    case 0x63b0ca: fn_0063b0ca(c); return true;
    case 0x63b0d6: fn_0063b0d6(c); return true;
    case 0x63b0e1: fn_0063b0e1(c); return true;
    case 0x63b0e5: fn_0063b0e5(c); return true;
    case 0x63b0ef: fn_0063b0ef(c); return true;
    case 0x63b0f3: fn_0063b0f3(c); return true;
    case 0x63b0fe: fn_0063b0fe(c); return true;
    case 0x63b105: fn_0063b105(c); return true;
    case 0x63b109: fn_0063b109(c); return true;
    case 0x63b111: fn_0063b111(c); return true;
    case 0x63b11c: fn_0063b11c(c); return true;
    case 0x63b120: fn_0063b120(c); return true;
    case 0x63b131: fn_0063b131(c); return true;
    case 0x63b138: fn_0063b138(c); return true;
    case 0x63b13c: fn_0063b13c(c); return true;
    case 0x63b148: fn_0063b148(c); return true;
    case 0x63b14d: fn_0063b14d(c); return true;
    case 0x63b159: fn_0063b159(c); return true;
    case 0x63b163: fn_0063b163(c); return true;
    case 0x63b175: fn_0063b175(c); return true;
    case 0x63b17f: fn_0063b17f(c); return true;
    case 0x63b187: fn_0063b187(c); return true;
    case 0x63b18d: fn_0063b18d(c); return true;
    case 0x63b1a1: fn_0063b1a1(c); return true;
    case 0x63b1a5: fn_0063b1a5(c); return true;
    case 0x63b1b2: fn_0063b1b2(c); return true;
    case 0x63b1b6: fn_0063b1b6(c); return true;
    case 0x63b1c1: fn_0063b1c1(c); return true;
    case 0x63b1c5: fn_0063b1c5(c); return true;
    case 0x63b1d1: fn_0063b1d1(c); return true;
    case 0x63b1d8: fn_0063b1d8(c); return true;
    case 0x63b1dc: fn_0063b1dc(c); return true;
    case 0x63b1e3: fn_0063b1e3(c); return true;
    case 0x63b1ea: fn_0063b1ea(c); return true;
    case 0x63b1f1: fn_0063b1f1(c); return true;
    case 0x63b1f9: fn_0063b1f9(c); return true;
    case 0x63b208: fn_0063b208(c); return true;
    case 0x63b215: fn_0063b215(c); return true;
    case 0x63b222: fn_0063b222(c); return true;
    case 0x63b232: fn_0063b232(c); return true;
    case 0x63b23c: fn_0063b23c(c); return true;
    case 0x63b249: fn_0063b249(c); return true;
    case 0x63b253: fn_0063b253(c); return true;
    case 0x63b25e: fn_0063b25e(c); return true;
    case 0x63b26a: fn_0063b26a(c); return true;
    case 0x63b277: fn_0063b277(c); return true;
    case 0x63b27f: fn_0063b27f(c); return true;
    case 0x63b28b: fn_0063b28b(c); return true;
    case 0x63b28d: fn_0063b28d(c); return true;
    case 0x63b28f: fn_0063b28f(c); return true;
    case 0x63b296: fn_0063b296(c); return true;
    case 0x63b29c: fn_0063b29c(c); return true;
    case 0x63b2a8: fn_0063b2a8(c); return true;
    case 0x63b2b5: fn_0063b2b5(c); return true;
    case 0x63b2bf: fn_0063b2bf(c); return true;
    case 0x63b2d3: fn_0063b2d3(c); return true;
    case 0x63b2d5: fn_0063b2d5(c); return true;
    case 0x63b2d7: fn_0063b2d7(c); return true;
    case 0x63b2e0: fn_0063b2e0(c); return true;
    case 0x63b2ea: fn_0063b2ea(c); return true;
    case 0x63b2ef: fn_0063b2ef(c); return true;
    case 0x63b2fe: fn_0063b2fe(c); return true;
    case 0x63b306: fn_0063b306(c); return true;
    case 0x63b30a: fn_0063b30a(c); return true;
    case 0x63b311: fn_0063b311(c); return true;
    case 0x63b324: fn_0063b324(c); return true;
    case 0x63b32b: fn_0063b32b(c); return true;
    case 0x63b32f: fn_0063b32f(c); return true;
    case 0x63b331: fn_0063b331(c); return true;
    case 0x63b34b: fn_0063b34b(c); return true;
    case 0x63b35a: fn_0063b35a(c); return true;
    case 0x63b36a: fn_0063b36a(c); return true;
    case 0x63b375: fn_0063b375(c); return true;
    case 0x63b37b: fn_0063b37b(c); return true;
    case 0x63b382: fn_0063b382(c); return true;
    case 0x63b38c: fn_0063b38c(c); return true;
    case 0x63b391: fn_0063b391(c); return true;
    case 0x63b39d: fn_0063b39d(c); return true;
    case 0x63b3a3: fn_0063b3a3(c); return true;
    case 0x63b3b0: fn_0063b3b0(c); return true;
    case 0x63b3b7: fn_0063b3b7(c); return true;
    case 0x63b3bc: fn_0063b3bc(c); return true;
    case 0x63b3de: fn_0063b3de(c); return true;
    case 0x63b3e8: fn_0063b3e8(c); return true;
    case 0x63b3ee: fn_0063b3ee(c); return true;
    case 0x63b3f6: fn_0063b3f6(c); return true;
    case 0x63b405: fn_0063b405(c); return true;
    case 0x63b420: fn_0063b420(c); return true;
    case 0x63b431: fn_0063b431(c); return true;
    case 0x63b43e: fn_0063b43e(c); return true;
    case 0x63b449: fn_0063b449(c); return true;
    case 0x63b450: fn_0063b450(c); return true;
    case 0x63b454: fn_0063b454(c); return true;
    case 0x63b45b: fn_0063b45b(c); return true;
    case 0x63b465: fn_0063b465(c); return true;
    case 0x63b469: fn_0063b469(c); return true;
    case 0x63b477: fn_0063b477(c); return true;
    case 0x63b47b: fn_0063b47b(c); return true;
    case 0x63b488: fn_0063b488(c); return true;
    case 0x63b496: fn_0063b496(c); return true;
    case 0x63b4a1: fn_0063b4a1(c); return true;
    case 0x63b4ab: fn_0063b4ab(c); return true;
    case 0x63b4b7: fn_0063b4b7(c); return true;
    case 0x63b4c1: fn_0063b4c1(c); return true;
    case 0x63b4c5: fn_0063b4c5(c); return true;
    case 0x63b4cc: fn_0063b4cc(c); return true;
    case 0x63b4e5: fn_0063b4e5(c); return true;
    case 0x63b4fa: fn_0063b4fa(c); return true;
    case 0x63b4fe: fn_0063b4fe(c); return true;
    case 0x63b504: fn_0063b504(c); return true;
    case 0x63b509: fn_0063b509(c); return true;
    case 0x63b50d: fn_0063b50d(c); return true;
    default: return false;
    }
}
