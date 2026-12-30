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
__attribute__((noinline)) void fn_0055c75b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0055c75b MOV dword ptr [ESP + 0x24],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 0055c75f FILD dword ptr [ESP + 0x24] */
    {   /* 0055c763 FADD float ptr [0xa08980] */
        double v_ = (double)rdf32(0xa08980u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0055c769 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c76eu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x55c769u; recomp_jump(c, 0x55c76eu); return;
}
__attribute__((noinline)) void fn_0055c76e(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0055c76e MOV EBP,EAX */
    c->eip = 0x55c770u; recomp_jump(c, 0x55c79eu); return;  /* 0055c770 JMP 0x55c79e */
}
__attribute__((noinline)) void fn_0055c772(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0055c772 MOV EDX,dword ptr [EDI] */
    {   /* 0055c774 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x55c77au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c774u; recomp_jump(c, 0x55c77au); return;
}
__attribute__((noinline)) void fn_0055c77a(X86 *RECOMP_CTX c) {
    {   /* 0055c77a CMP EAX,dword ptr [0xadb480] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadb480u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c780u; recomp_jump(c, 0x55c794u); return; }  /* 0055c780 JE 0x55c794 */
    c->eip = 0x55c780u; recomp_jump(c, 0x55c782u); return;
}
__attribute__((noinline)) void fn_0055c782(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0055c782 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0055c784 MOV ECX,EDI */
    {   /* 0055c786 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x55c78cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c786u; recomp_jump(c, 0x55c78cu); return;
}
__attribute__((noinline)) void fn_0055c78c(X86 *RECOMP_CTX c) {
    {   /* 0055c78c CMP EAX,dword ptr [0xadb47c] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadb47cu);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55c792u; recomp_jump(c, 0x55c7a2u); return; }  /* 0055c792 JNE 0x55c7a2 */
    c->eip = 0x55c792u; recomp_jump(c, 0x55c794u); return;
}
__attribute__((noinline)) void fn_0055c794(X86 *RECOMP_CTX c) {
    c->r[5] = 0x14u;  /* 0055c794 MOV EBP,0x14 */
    c->eip = 0x55c794u; recomp_jump(c, 0x55c799u); return;
}
__attribute__((noinline)) void fn_0055c799(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x12u), (uint8_t)(0x1u));  /* 0055c799 MOV byte ptr [ESP + 0x12],0x1 */
    c->eip = 0x55c799u; recomp_jump(c, 0x55c79eu); return;
}
__attribute__((noinline)) void fn_0055c79e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0055c79e MOV dword ptr [ESP + 0x14],EBP */
    c->eip = 0x55c79eu; recomp_jump(c, 0x55c7a2u); return;
}
__attribute__((noinline)) void fn_0055c7a2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0055c7a2 FLD float ptr [ESP + 0x30] */
    fset(c, 0, fabs(ST(c, 0)));  /* 0055c7a6 FABS */
    {   /* 0055c7a8 FCOMP float ptr [0xae1008] */
        fcom(c, ST(c, 0), (double)rdf32(0xae1008u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0055c7ae FNSTSW AX */
    {   /* 0055c7b0 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x55c7b3u; recomp_jump(c, 0x55c7bdu); return; }  /* 0055c7b3 JP 0x55c7bd */
    c->eip = 0x55c7b3u; recomp_jump(c, 0x55c7b5u); return;
}
__attribute__((noinline)) void fn_0055c7b5(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 0055c7b5 MOV dword ptr [ESP + 0x30],0x0 */
    c->eip = 0x55c7b5u; recomp_jump(c, 0x55c7bdu); return;
}
__attribute__((noinline)) void fn_0055c7bd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0055c7bd MOV EDX,dword ptr [ESI] */
    {   /* 0055c7bf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055c7c1 MOV ECX,ESI */
    {   /* 0055c7c3 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055c7c5 CALL dword ptr [EDX + 0x334] */
        uint32_t t_ = rd32((c->r[2] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x55c7cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c7c5u; recomp_jump(c, 0x55c7cbu); return;
}
__attribute__((noinline)) void fn_0055c7cb(X86 *RECOMP_CTX c) {
    {   /* 0055c7cb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c7cdu; recomp_jump(c, 0x55c7f0u); return; }  /* 0055c7cd JE 0x55c7f0 */
    c->eip = 0x55c7cdu; recomp_jump(c, 0x55c7cfu); return;
}
__attribute__((noinline)) void fn_0055c7cf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0055c7cf MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0055c7d1 MOV ECX,ESI */
    {   /* 0055c7d3 CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x55c7d9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c7d3u; recomp_jump(c, 0x55c7d9u); return;
}
__attribute__((noinline)) void fn_0055c7d9(X86 *RECOMP_CTX c) {
    {   /* 0055c7d9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c7dbu; recomp_jump(c, 0x55c7f0u); return; }  /* 0055c7db JE 0x55c7f0 */
    c->eip = 0x55c7dbu; recomp_jump(c, 0x55c7ddu); return;
}
__attribute__((noinline)) void fn_0055c7dd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0055c7dd MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0055c7df MOV ECX,ESI */
    {   /* 0055c7e1 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x55c7e7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c7e1u; recomp_jump(c, 0x55c7e7u); return;
}
__attribute__((noinline)) void fn_0055c7e7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0055c7e7 MOV ECX,EAX */
    {   /* 0055c7e9 CALL 0x606630 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c7eeu);
        recomp_call(c, 0x606630u);
    }
    c->eip = 0x55c7e9u; recomp_jump(c, 0x55c7eeu); return;
}
__attribute__((noinline)) void fn_0055c7ee(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0055c7ee MOV BL,AL */
    c->eip = 0x55c7eeu; recomp_jump(c, 0x55c7f0u); return;
}
__attribute__((noinline)) void fn_0055c7f0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0055c7f0 MOV DL,byte ptr [ESP + 0x12] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0055c7f4 FILD dword ptr [ESP + 0x14] */
    {   /* 0055c7f8 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0055c7fa SETE AL */
    {   /* 0055c7fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c7fe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0055c7ff LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0055c803 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0055c806 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c807 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c808 CALL 0x66e170 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c80du);
        recomp_call(c, 0x66e170u);
    }
    c->eip = 0x55c808u; recomp_jump(c, 0x55c80du); return;
}
__attribute__((noinline)) void fn_0055c80d(X86 *RECOMP_CTX c) {
    {   /* 0055c80d ADD ESP,0x10 */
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
    {   /* 0055c810 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c812u; recomp_jump(c, 0x55c818u); return; }  /* 0055c812 JE 0x55c818 */
    c->eip = 0x55c812u; recomp_jump(c, 0x55c814u); return;
}
__attribute__((noinline)) void fn_0055c814(X86 *RECOMP_CTX c) {
    {   /* 0055c814 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c816u; recomp_jump(c, 0x55c894u); return; }  /* 0055c816 JE 0x55c894 */
    c->eip = 0x55c816u; recomp_jump(c, 0x55c818u); return;
}
__attribute__((noinline)) void fn_0055c818(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055c818 MOV ECX,EDI */
    {   /* 0055c81a CALL 0x4cdc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c81fu);
        recomp_call(c, 0x4cdc70u);
    }
    c->eip = 0x55c81au; recomp_jump(c, 0x55c81fu); return;
}
__attribute__((noinline)) void fn_0055c81f(X86 *RECOMP_CTX c) {
    {   /* 0055c81f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c821u; recomp_jump(c, 0x55c899u); return; }  /* 0055c821 JE 0x55c899 */
    c->eip = 0x55c821u; recomp_jump(c, 0x55c823u); return;
}
__attribute__((noinline)) void fn_0055c823(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0055c823 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 0055c826 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c828u; recomp_jump(c, 0x55c899u); return; }  /* 0055c828 JE 0x55c899 */
    c->eip = 0x55c828u; recomp_jump(c, 0x55c82au); return;
}
__attribute__((noinline)) void fn_0055c82a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0055c82a MOV EDX,dword ptr [ECX] */
    {   /* 0055c82c CALL dword ptr [EDX + 0x37c] */
        uint32_t t_ = rd32((c->r[2] + 0x37cu));
        c->r[4] -= 4; wr32(c->r[4], 0x55c832u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c82cu; recomp_jump(c, 0x55c832u); return;
}
__attribute__((noinline)) void fn_0055c832(X86 *RECOMP_CTX c) {
    {   /* 0055c832 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c834u; recomp_jump(c, 0x55c899u); return; }  /* 0055c834 JE 0x55c899 */
    c->eip = 0x55c834u; recomp_jump(c, 0x55c836u); return;
}
__attribute__((noinline)) void fn_0055c836(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0055c836 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0055c838 MOV ECX,ESI */
    {   /* 0055c83a CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x55c840u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c83au; recomp_jump(c, 0x55c840u); return;
}
__attribute__((noinline)) void fn_0055c840(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0055c840 FLD float ptr [ESP + 0x18] */
    {   /* 0055c844 FSUB float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = (c->r[4] + 0x38u);  /* 0055c846 LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 0055c84a FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0055c84e FLD float ptr [ESP + 0x1c] */
    {   /* 0055c852 FSUB float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0055c855 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0055c859 FLD float ptr [ESP + 0x20] */
    {   /* 0055c85d FSUB float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0055c860 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0055c864 CALL 0x4043b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c869u);
        recomp_call(c, 0x4043b0u);
    }
    c->eip = 0x55c864u; recomp_jump(c, 0x55c869u); return;
}
__attribute__((noinline)) void fn_0055c869(X86 *RECOMP_CTX c) {
    {   /* 0055c869 FCOMP float ptr [0x9ec940] */
        fcom(c, ST(c, 0), (double)rdf32(0x9ec940u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0055c86f FNSTSW AX */
    {   /* 0055c871 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x55c874u; recomp_jump(c, 0x55c885u); return; }  /* 0055c874 JP 0x55c885 */
    c->eip = 0x55c874u; recomp_jump(c, 0x55c876u); return;
}
__attribute__((noinline)) void fn_0055c876(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0055c876 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0055c878 MOV ECX,ESI */
    {   /* 0055c87a CALL dword ptr [EDX + 0x18c] */
        uint32_t t_ = rd32((c->r[2] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x55c880u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c87au; recomp_jump(c, 0x55c880u); return;
}
__attribute__((noinline)) void fn_0055c880(X86 *RECOMP_CTX c) {
    {   /* 0055c880 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x55c883u; recomp_jump(c, 0x55c894u); return; }  /* 0055c883 JE 0x55c894 */
    c->eip = 0x55c883u; recomp_jump(c, 0x55c885u); return;
}
__attribute__((noinline)) void fn_0055c885(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0055c885 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0055c887 MOV ECX,ESI */
    {   /* 0055c889 CALL dword ptr [EAX + 0x18c] */
        uint32_t t_ = rd32((c->r[0] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x55c88fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c889u; recomp_jump(c, 0x55c88fu); return;
}
__attribute__((noinline)) void fn_0055c88f(X86 *RECOMP_CTX c) {
    {   /* 0055c88f CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55c892u; recomp_jump(c, 0x55c899u); return; }  /* 0055c892 JNE 0x55c899 */
    c->eip = 0x55c892u; recomp_jump(c, 0x55c894u); return;
}
__attribute__((noinline)) void fn_0055c894(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 0055c894 MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x55c894u; recomp_jump(c, 0x55c899u); return;
}
__attribute__((noinline)) void fn_0055c899(X86 *RECOMP_CTX c) {
    {   /* 0055c899 CALL 0x56c7e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c89eu);
        recomp_call(c, 0x56c7e0u);
    }
    c->eip = 0x55c899u; recomp_jump(c, 0x55c89eu); return;
}
__attribute__((noinline)) void fn_0055c89e(X86 *RECOMP_CTX c) {
    {   /* 0055c89e CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x55c8a0u; recomp_jump(c, 0x55c8e4u); return; }  /* 0055c8a0 JNE 0x55c8e4 */
    c->eip = 0x55c8a0u; recomp_jump(c, 0x55c8a2u); return;
}
__attribute__((noinline)) void fn_0055c8a2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0055c8a2 FLD float ptr [ESP + 0x2c] */
    {   /* 0055c8a6 SUB ESP,0x8 */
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
    {   /* 0055c8a9 FMUL float ptr [ESP + 0x34] */
        double v_ = (double)rdf32((c->r[4] + 0x34u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = (c->r[4] + 0x4cu);  /* 0055c8ad LEA ECX,dword ptr [ESP + 0x4c] */
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0055c8b9 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x38u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0055c8c3 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0055c8c5 FSQRT */
    {   /* 0055c8c7 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0055c8ca PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c8cb PUSH 0xa23900 */
        uint32_t v_ = 0xa23900u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c8d0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c8d1 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c8d6u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x55c8d1u; recomp_jump(c, 0x55c8d6u); return;
}
__attribute__((noinline)) void fn_0055c8d6(X86 *RECOMP_CTX c) {
    {   /* 0055c8d6 ADD ESP,0x14 */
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
    c->r[2] = (c->r[4] + 0x44u);  /* 0055c8d9 LEA EDX,dword ptr [ESP + 0x44] */
    {   /* 0055c8dd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c8de CALL dword ptr [0x9eb150] */
        uint32_t t_ = rd32(0x9eb150u);
        c->r[4] -= 4; wr32(c->r[4], 0x55c8e4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c8deu; recomp_jump(c, 0x55c8e4u); return;
}
__attribute__((noinline)) void fn_0055c8e4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0055c8e4 MOV AL,byte ptr [ESP + 0x13] */
    c->eip = 0x55c8e8u; recomp_jump(c, 0x55c6dfu); return;  /* 0055c8e8 JMP 0x55c6df */
}
__attribute__((noinline)) void fn_0055c8ed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x164u));  /* 0055c8ed MOV ECX,dword ptr [ESP + 0x164] */
    {   /* 0055c8f4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055c8f6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055c8f7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x55c8fcu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x55c8f7u; recomp_jump(c, 0x55c8fcu); return;
}
__attribute__((noinline)) void fn_0055c8fc(X86 *RECOMP_CTX c) {
    {   /* 0055c8fc ADD ESP,0x164 */
        uint32_t a_ = c->r[4], b_ = 0x164u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055c902 RET 0x4 */
}
__attribute__((noinline)) void fn_0055c910(X86 *RECOMP_CTX c) {
    {   /* 0055c910 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0055c911 MOV EBX,ECX */
    c->r[1] = rd32((c->r[3] + 0x28u));  /* 0055c913 MOV ECX,dword ptr [EBX + 0x28] */
    {   /* 0055c916 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c918u; recomp_jump(c, 0x55cafeu); return; }  /* 0055c918 JE 0x55cafe */
    c->eip = 0x55c918u; recomp_jump(c, 0x55c91eu); return;
}
__attribute__((noinline)) void fn_0055c91e(X86 *RECOMP_CTX c) {
    {   /* 0055c91e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c91f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c920 CALL 0x55dbf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c925u);
        recomp_call(c, 0x55dbf0u);
    }
    c->eip = 0x55c920u; recomp_jump(c, 0x55c925u); return;
}
__attribute__((noinline)) void fn_0055c925(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0055c925 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0055c929 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055c92b SUB EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x55c92du; recomp_jump(c, 0x55c9f3u); return; }  /* 0055c92d JE 0x55c9f3 */
    c->eip = 0x55c92du; recomp_jump(c, 0x55c933u); return;
}
__attribute__((noinline)) void fn_0055c933(X86 *RECOMP_CTX c) {
    {   /* 0055c933 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x55c934u; recomp_jump(c, 0x55c995u); return; }  /* 0055c934 JE 0x55c995 */
    c->eip = 0x55c934u; recomp_jump(c, 0x55c936u); return;
}
__attribute__((noinline)) void fn_0055c936(X86 *RECOMP_CTX c) {
    {   /* 0055c936 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x55c937u; recomp_jump(c, 0x55caf4u); return; }  /* 0055c937 JNE 0x55caf4 */
    c->eip = 0x55c937u; recomp_jump(c, 0x55c93du); return;
}
__attribute__((noinline)) void fn_0055c93d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x28u));  /* 0055c93d MOV ECX,dword ptr [EBX + 0x28] */
    {   /* 0055c940 CALL 0x55dc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c945u);
        recomp_call(c, 0x55dc20u);
    }
    c->eip = 0x55c940u; recomp_jump(c, 0x55c945u); return;
}
__attribute__((noinline)) void fn_0055c945(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae0ef8u);  /* 0055c945 MOV EAX,dword ptr [0xae0ef8] */
    {   /* 0055c94a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c94b PUSH 0x55b0c0 */
        uint32_t v_ = 0x55b0c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c950 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x55c950u; recomp_jump(c, 0x55c951u); return;
}
__attribute__((noinline)) void fn_0055c951(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0055c951 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0055c953 MOV ECX,ESI */
    {   /* 0055c955 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x55c95bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c955u; recomp_jump(c, 0x55c95bu); return;
}
__attribute__((noinline)) void fn_0055c95b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0055c95b MOV EDX,dword ptr [ESI] */
    {   /* 0055c95d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xae0ef8u);  /* 0055c95e MOV EAX,dword ptr [0xae0ef8] */
    {   /* 0055c963 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055c964 MOV ECX,ESI */
    {   /* 0055c966 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x55c96cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c966u; recomp_jump(c, 0x55c96cu); return;
}
__attribute__((noinline)) void fn_0055c96c(X86 *RECOMP_CTX c) {
    {   /* 0055c96c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055c96d MOV ECX,ESI */
    {   /* 0055c96f CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c974u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x55c96fu; recomp_jump(c, 0x55c974u); return;
}
__attribute__((noinline)) void fn_0055c974(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 0055c974 MOV ECX,dword ptr [0xad76b4] */
    {   /* 0055c97a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c97b CALL 0x4431e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c980u);
        recomp_call(c, 0x4431e0u);
    }
    c->eip = 0x55c97bu; recomp_jump(c, 0x55c980u); return;
}
__attribute__((noinline)) void fn_0055c980(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xae0e9cu);  /* 0055c980 MOV EDI,dword ptr [0xae0e9c] */
    wr32(0xae0e9cu, (uint32_t)(0x0u));  /* 0055c986 MOV dword ptr [0xae0e9c],0x0 */
    c->eip = 0x55c990u; recomp_jump(c, 0x55ca1du); return;  /* 0055c990 JMP 0x55ca1d */
}
__attribute__((noinline)) void fn_0055c995(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x28u));  /* 0055c995 MOV ECX,dword ptr [EBX + 0x28] */
    {   /* 0055c998 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055c99a CALL 0x55dc10 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c99fu);
        recomp_call(c, 0x55dc10u);
    }
    c->eip = 0x55c99au; recomp_jump(c, 0x55c99fu); return;
}
__attribute__((noinline)) void fn_0055c99f(X86 *RECOMP_CTX c) {
    {   /* 0055c99f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c9a1u; recomp_jump(c, 0x55c9c3u); return; }  /* 0055c9a1 JE 0x55c9c3 */
    c->eip = 0x55c9a1u; recomp_jump(c, 0x55c9a3u); return;
}
__attribute__((noinline)) void fn_0055c9a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x28u));  /* 0055c9a3 MOV ECX,dword ptr [EBX + 0x28] */
    {   /* 0055c9a6 CALL 0x55dc10 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c9abu);
        recomp_call(c, 0x55dc10u);
    }
    c->eip = 0x55c9a6u; recomp_jump(c, 0x55c9abu); return;
}
__attribute__((noinline)) void fn_0055c9ab(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0055c9ab MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0055c9ad MOV ECX,EAX */
    {   /* 0055c9af CALL dword ptr [EDX + 0xa4] */
        uint32_t t_ = rd32((c->r[2] + 0xa4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55c9b5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c9afu; recomp_jump(c, 0x55c9b5u); return;
}
__attribute__((noinline)) void fn_0055c9b5(X86 *RECOMP_CTX c) {
    {   /* 0055c9b5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c9b7u; recomp_jump(c, 0x55c9c3u); return; }  /* 0055c9b7 JE 0x55c9c3 */
    c->eip = 0x55c9b7u; recomp_jump(c, 0x55c9b9u); return;
}
__attribute__((noinline)) void fn_0055c9b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x28u));  /* 0055c9b9 MOV ECX,dword ptr [EBX + 0x28] */
    {   /* 0055c9bc CALL 0x55dc10 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c9c1u);
        recomp_call(c, 0x55dc10u);
    }
    c->eip = 0x55c9bcu; recomp_jump(c, 0x55c9c1u); return;
}
__attribute__((noinline)) void fn_0055c9c1(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0055c9c1 MOV EDI,EAX */
    c->eip = 0x55c9c1u; recomp_jump(c, 0x55c9c3u); return;
}
__attribute__((noinline)) void fn_0055c9c3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0055c9c3 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0055c9c9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c9cbu; recomp_jump(c, 0x55c9e1u); return; }  /* 0055c9cb JE 0x55c9e1 */
    c->eip = 0x55c9cbu; recomp_jump(c, 0x55c9cdu); return;
}
__attribute__((noinline)) void fn_0055c9cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0055c9cd MOV EAX,dword ptr [ECX] */
    {   /* 0055c9cf CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x55c9d5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55c9cfu; recomp_jump(c, 0x55c9d5u); return;
}
__attribute__((noinline)) void fn_0055c9d5(X86 *RECOMP_CTX c) {
    {   /* 0055c9d5 CMP EDI,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x55c9d7u; recomp_jump(c, 0x55c9e1u); return; }  /* 0055c9d7 JNE 0x55c9e1 */
    c->eip = 0x55c9d7u; recomp_jump(c, 0x55c9d9u); return;
}
__attribute__((noinline)) void fn_0055c9d9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xad51d4u);  /* 0055c9d9 MOV EDI,dword ptr [0xad51d4] */
    c->eip = 0x55c9dfu; recomp_jump(c, 0x55ca1du); return;  /* 0055c9df JMP 0x55ca1d */
}
__attribute__((noinline)) void fn_0055c9e1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae0ef8u);  /* 0055c9e1 MOV ECX,dword ptr [0xae0ef8] */
    {   /* 0055c9e7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c9e8 PUSH 0x55b0c0 */
        uint32_t v_ = 0x55b0c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055c9ed PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x55c9eeu; recomp_jump(c, 0x55c951u); return;  /* 0055c9ee JMP 0x55c951 */
}
__attribute__((noinline)) void fn_0055c9f3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x28u));  /* 0055c9f3 MOV ECX,dword ptr [EBX + 0x28] */
    {   /* 0055c9f6 CALL 0x55dc00 */
        c->r[4] -= 4; wr32(c->r[4], 0x55c9fbu);
        recomp_call(c, 0x55dc00u);
    }
    c->eip = 0x55c9f6u; recomp_jump(c, 0x55c9fbu); return;
}
__attribute__((noinline)) void fn_0055c9fb(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0055c9fb MOV EDI,EAX */
    {   /* 0055c9fd TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55c9ffu; recomp_jump(c, 0x55caf4u); return; }  /* 0055c9ff JE 0x55caf4 */
    c->eip = 0x55c9ffu; recomp_jump(c, 0x55ca05u); return;
}
__attribute__((noinline)) void fn_0055ca05(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0055ca05 MOV EAX,dword ptr [EDI + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 0055ca08 SHR EAX,0x5 */
    {   /* 0055ca0b TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55ca0du; recomp_jump(c, 0x55ca1du); return; }  /* 0055ca0d JE 0x55ca1d */
    c->eip = 0x55ca0du; recomp_jump(c, 0x55ca0fu); return;
}
__attribute__((noinline)) void fn_0055ca0f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x44u);  /* 0055ca0f LEA ECX,dword ptr [EDI + 0x44] */
    {   /* 0055ca12 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55ca14u; recomp_jump(c, 0x55ca1du); return; }  /* 0055ca14 JE 0x55ca1d */
    c->eip = 0x55ca14u; recomp_jump(c, 0x55ca16u); return;
}
__attribute__((noinline)) void fn_0055ca16(X86 *RECOMP_CTX c) {
    {   /* 0055ca16 CALL 0x41e360 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ca1bu);
        recomp_call(c, 0x41e360u);
    }
    c->eip = 0x55ca16u; recomp_jump(c, 0x55ca1bu); return;
}
__attribute__((noinline)) void fn_0055ca1b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0055ca1b MOV EDI,EAX */
    c->eip = 0x55ca1bu; recomp_jump(c, 0x55ca1du); return;
}
__attribute__((noinline)) void fn_0055ca1d(X86 *RECOMP_CTX c) {
    {   /* 0055ca1d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55ca1fu; recomp_jump(c, 0x55caf4u); return; }  /* 0055ca1f JE 0x55caf4 */
    c->eip = 0x55ca1fu; recomp_jump(c, 0x55ca25u); return;
}
__attribute__((noinline)) void fn_0055ca25(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0055ca25 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0055ca27 MOV ECX,EDI */
    {   /* 0055ca29 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x55ca2fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55ca29u; recomp_jump(c, 0x55ca2fu); return;
}
__attribute__((noinline)) void fn_0055ca2f(X86 *RECOMP_CTX c) {
    {   /* 0055ca2f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55ca31u; recomp_jump(c, 0x55caf4u); return; }  /* 0055ca31 JE 0x55caf4 */
    c->eip = 0x55ca31u; recomp_jump(c, 0x55ca37u); return;
}
__attribute__((noinline)) void fn_0055ca37(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x1cu));  /* 0055ca37 MOV EAX,dword ptr [EBX + 0x1c] */
    {   /* 0055ca3a TEST AH,0x8 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55ca3du; recomp_jump(c, 0x55caf4u); return; }  /* 0055ca3d JNE 0x55caf4 */
    c->eip = 0x55ca3du; recomp_jump(c, 0x55ca43u); return;
}
__attribute__((noinline)) void fn_0055ca43(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[3] + 0x20u))) & 0xffu);  /* 0055ca43 MOV BL,byte ptr [EBX + 0x20] */
    {   /* 0055ca46 CMP BL,0x1 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55ca49u; recomp_jump(c, 0x55ca70u); return; }  /* 0055ca49 JE 0x55ca70 */
    c->eip = 0x55ca49u; recomp_jump(c, 0x55ca4bu); return;
}
__attribute__((noinline)) void fn_0055ca4b(X86 *RECOMP_CTX c) {
    {   /* 0055ca4b CMP BL,0x7 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55ca4eu; recomp_jump(c, 0x55ca70u); return; }  /* 0055ca4e JE 0x55ca70 */
    c->eip = 0x55ca4eu; recomp_jump(c, 0x55ca50u); return;
}
__attribute__((noinline)) void fn_0055ca50(X86 *RECOMP_CTX c) {
    {   /* 0055ca50 CMP BL,0x2 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55ca53u; recomp_jump(c, 0x55caf4u); return; }  /* 0055ca53 JNE 0x55caf4 */
    c->eip = 0x55ca53u; recomp_jump(c, 0x55ca59u); return;
}
__attribute__((noinline)) void fn_0055ca59(X86 *RECOMP_CTX c) {
    {   /* 0055ca59 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 0055ca5a LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 0055ca5d CALL 0x424520 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ca62u);
        recomp_call(c, 0x424520u);
    }
    c->eip = 0x55ca5du; recomp_jump(c, 0x55ca62u); return;
}
__attribute__((noinline)) void fn_0055ca62(X86 *RECOMP_CTX c) {
    {   /* 0055ca62 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055ca63 MOV ECX,ESI */
    {   /* 0055ca65 CALL 0x5d2070 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ca6au);
        recomp_call(c, 0x5d2070u);
    }
    c->eip = 0x55ca65u; recomp_jump(c, 0x55ca6au); return;
}
__attribute__((noinline)) void fn_0055ca6a(X86 *RECOMP_CTX c) {
    {   /* 0055ca6a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055ca6b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055ca6c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055ca6d RET 0x4 */
}
__attribute__((noinline)) void fn_0055ca70(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0055ca70 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0055ca76 ADD ECX,0x44 */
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
    {   /* 0055ca79 CALL 0x41f5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ca7eu);
        recomp_call(c, 0x41f5f0u);
    }
    c->eip = 0x55ca79u; recomp_jump(c, 0x55ca7eu); return;
}
__attribute__((noinline)) void fn_0055ca7e(X86 *RECOMP_CTX c) {
    {   /* 0055ca7e CMP EDI,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[7], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55ca84u; recomp_jump(c, 0x55caebu); return; }  /* 0055ca84 JNE 0x55caeb */
    c->eip = 0x55ca84u; recomp_jump(c, 0x55ca86u); return;
}
__attribute__((noinline)) void fn_0055ca86(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0055ca86 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0055ca89 MOV EAX,dword ptr [ECX] */
    {   /* 0055ca8b CALL dword ptr [EAX + 0x3cc] */
        uint32_t t_ = rd32((c->r[0] + 0x3ccu));
        c->r[4] -= 4; wr32(c->r[4], 0x55ca91u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55ca8bu; recomp_jump(c, 0x55ca91u); return;
}
__attribute__((noinline)) void fn_0055ca91(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0055ca91 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0055ca97 CMP EAX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x55ca99u; recomp_jump(c, 0x55caebu); return; }  /* 0055ca99 JE 0x55caeb */
    c->eip = 0x55ca99u; recomp_jump(c, 0x55ca9bu); return;
}
__attribute__((noinline)) void fn_0055ca9b(X86 *RECOMP_CTX c) {
    {   /* 0055ca9b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ca9c CALL 0x6502e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55caa1u);
        recomp_call(c, 0x6502e0u);
    }
    c->eip = 0x55ca9cu; recomp_jump(c, 0x55caa1u); return;
}
__attribute__((noinline)) void fn_0055caa1(X86 *RECOMP_CTX c) {
    {   /* 0055caa1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55caa3u; recomp_jump(c, 0x55caebu); return; }  /* 0055caa3 JNE 0x55caeb */
    c->eip = 0x55caa3u; recomp_jump(c, 0x55caa5u); return;
}
__attribute__((noinline)) void fn_0055caa5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0055caa5 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0055caab CALL 0x650280 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cab0u);
        recomp_call(c, 0x650280u);
    }
    c->eip = 0x55caabu; recomp_jump(c, 0x55cab0u); return;
}
__attribute__((noinline)) void fn_0055cab0(X86 *RECOMP_CTX c) {
    {   /* 0055cab0 CMP EAX,dword ptr [0xadccd8] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadccd8u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x55cab6u; recomp_jump(c, 0x55caebu); return; }  /* 0055cab6 JLE 0x55caeb */
    c->eip = 0x55cab6u; recomp_jump(c, 0x55cab8u); return;
}
__attribute__((noinline)) void fn_0055cab8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0055cab8 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0055cabb MOV EDX,dword ptr [ECX] */
    {   /* 0055cabd PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cabf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cac0 CALL dword ptr [EDX + 0x184] */
        uint32_t t_ = rd32((c->r[2] + 0x184u));
        c->r[4] -= 4; wr32(c->r[4], 0x55cac6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55cac0u; recomp_jump(c, 0x55cac6u); return;
}
__attribute__((noinline)) void fn_0055cac6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf2c8u);  /* 0055cac6 MOV EAX,dword ptr [0xadf2c8] */
    {   /* 0055cacb PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cad0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cad2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cad4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cad5 CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cadau);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x55cad5u; recomp_jump(c, 0x55cadau); return;
}
__attribute__((noinline)) void fn_0055cada(X86 *RECOMP_CTX c) {
    {   /* 0055cada ADD ESP,0x10 */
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
    {   /* 0055cadd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055cade MOV ECX,ESI */
    {   /* 0055cae0 CALL 0x5d2070 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cae5u);
        recomp_call(c, 0x5d2070u);
    }
    c->eip = 0x55cae0u; recomp_jump(c, 0x55cae5u); return;
}
__attribute__((noinline)) void fn_0055cae5(X86 *RECOMP_CTX c) {
    {   /* 0055cae5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055cae6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055cae7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055cae8 RET 0x4 */
}
__attribute__((noinline)) void fn_0055caeb(X86 *RECOMP_CTX c) {
    {   /* 0055caeb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x44u);  /* 0055caec LEA ECX,dword ptr [EDI + 0x44] */
    {   /* 0055caef CALL 0x424520 */
        c->r[4] -= 4; wr32(c->r[4], 0x55caf4u);
        recomp_call(c, 0x424520u);
    }
    c->eip = 0x55caefu; recomp_jump(c, 0x55caf4u); return;
}
__attribute__((noinline)) void fn_0055caf4(X86 *RECOMP_CTX c) {
    {   /* 0055caf4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055caf5 MOV ECX,ESI */
    {   /* 0055caf7 CALL 0x5d2070 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cafcu);
        recomp_call(c, 0x5d2070u);
    }
    c->eip = 0x55caf7u; recomp_jump(c, 0x55cafcu); return;
}
__attribute__((noinline)) void fn_0055cafc(X86 *RECOMP_CTX c) {
    {   /* 0055cafc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055cafd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x55cafdu; recomp_jump(c, 0x55cafeu); return;
}
__attribute__((noinline)) void fn_0055cafe(X86 *RECOMP_CTX c) {
    {   /* 0055cafe POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055caff RET 0x4 */
}
__attribute__((noinline)) void fn_0055cb10(X86 *RECOMP_CTX c) {
    {   /* 0055cb10 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cb12 PUSH 0x9809b6 */
        uint32_t v_ = 0x9809b6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0055cb17 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0055cb1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0055cb1e MOV dword ptr FS:[0x0],ESP */
    {   /* 0055cb25 SUB ESP,0xc */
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
    {   /* 0055cb28 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cb29 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055cb2a MOV ESI,ECX */
    {   /* 0055cb2c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0055cb2d MOV dword ptr [ESP + 0xc],ESI */
    {   /* 0055cb31 CALL 0x466120 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cb36u);
        recomp_call(c, 0x466120u);
    }
    c->eip = 0x55cb31u; recomp_jump(c, 0x55cb36u); return;
}
__attribute__((noinline)) void fn_0055cb36(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x2cu);  /* 0055cb36 LEA EDI,dword ptr [ESI + 0x2c] */
    {   /* 0055cb39 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[7];  /* 0055cb3b MOV ECX,EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0055cb3d MOV dword ptr [ESP + 0x20],EBX */
    wr32(c->r[6], (uint32_t)(0xa23924u));  /* 0055cb41 MOV dword ptr [ESI],0xa23924 */
    {   /* 0055cb47 CALL 0x55db00 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cb4cu);
        recomp_call(c, 0x55db00u);
    }
    c->eip = 0x55cb47u; recomp_jump(c, 0x55cb4cu); return;
}
__attribute__((noinline)) void fn_0055cb4c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x34u);  /* 0055cb4c LEA ECX,dword ptr [ESI + 0x34] */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x1u));  /* 0055cb4f MOV byte ptr [ESP + 0x20],0x1 */
    {   /* 0055cb54 CALL 0x55cd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cb59u);
        recomp_call(c, 0x55cd30u);
    }
    c->eip = 0x55cb54u; recomp_jump(c, 0x55cb59u); return;
}
__attribute__((noinline)) void fn_0055cb59(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0055cb59 LEA ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x2u));  /* 0055cb5d MOV byte ptr [ESP + 0x20],0x2 */
    wr8((c->r[6] + 0x4u), (uint8_t)(0x3du));  /* 0055cb62 MOV byte ptr [ESI + 0x4],0x3d */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[3]));  /* 0055cb66 MOV dword ptr [ESI + 0x1c],EBX */
    wr8((c->r[6] + 0x20u), (uint8_t)((uint8_t)c->r[3]));  /* 0055cb69 MOV byte ptr [ESI + 0x20],BL */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[3]));  /* 0055cb6c MOV dword ptr [ESI + 0x24],EBX */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[3]));  /* 0055cb6f MOV dword ptr [ESI + 0x28],EBX */
    {   /* 0055cb72 CALL 0x55db00 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cb77u);
        recomp_call(c, 0x55db00u);
    }
    c->eip = 0x55cb72u; recomp_jump(c, 0x55cb77u); return;
}
__attribute__((noinline)) void fn_0055cb77(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0055cb77 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0055cb7b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055cb7c MOV ECX,EDI */
    wr8((c->r[4] + 0x24u), (uint8_t)(0x3u));  /* 0055cb7e MOV byte ptr [ESP + 0x24],0x3 */
    {   /* 0055cb83 CALL 0x55db50 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cb88u);
        recomp_call(c, 0x55db50u);
    }
    c->eip = 0x55cb83u; recomp_jump(c, 0x55cb88u); return;
}
__attribute__((noinline)) void fn_0055cb88(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0055cb88 LEA ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x2u));  /* 0055cb8c MOV byte ptr [ESP + 0x20],0x2 */
    {   /* 0055cb91 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cb96u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x55cb91u; recomp_jump(c, 0x55cb96u); return;
}
__attribute__((noinline)) void fn_0055cb96(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0055cb96 MOV EAX,dword ptr [ESI + 0xc] */
    wr32((c->r[6] + 0x18u), (uint32_t)(0xffffffffu));  /* 0055cb99 MOV dword ptr [ESI + 0x18],0xffffffff */
    c->r[1] = rd32(0xad76b4u);  /* 0055cba0 MOV ECX,dword ptr [0xad76b4] */
    {   /* 0055cba6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cba7 CALL 0x4430c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cbacu);
        recomp_call(c, 0x4430c0u);
    }
    c->eip = 0x55cba7u; recomp_jump(c, 0x55cbacu); return;
}
__attribute__((noinline)) void fn_0055cbac(X86 *RECOMP_CTX c) {
    {   /* 0055cbac TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cbaeu; recomp_jump(c, 0x55cbb7u); return; }  /* 0055cbae JE 0x55cbb7 */
    c->eip = 0x55cbaeu; recomp_jump(c, 0x55cbb0u); return;
}
__attribute__((noinline)) void fn_0055cbb0(X86 *RECOMP_CTX c) {
    {   /* 0055cbb0 AND dword ptr [ESI + 0x1c],0xfffff7ff */
        uint32_t ad_ = (c->r[6] + 0x1cu);
        uint32_t r_ = (rd32(ad_) & 0xfffff7ffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55cbb0u; recomp_jump(c, 0x55cbb7u); return;
}
__attribute__((noinline)) void fn_0055cbb7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0055cbb7 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0055cbbb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0055cbbc MOV EAX,ESI */
    {   /* 0055cbbe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055cbbf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0055cbc0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0055cbc7 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055cbca RET */
}
__attribute__((noinline)) void fn_0055cbd0(X86 *RECOMP_CTX c) {
    {   /* 0055cbd0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cbd2 PUSH 0x9809de */
        uint32_t v_ = 0x9809deu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0055cbd7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0055cbdd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0055cbde MOV dword ptr FS:[0x0],ESP */
    {   /* 0055cbe5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cbe6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055cbe7 MOV ESI,ECX */
    {   /* 0055cbe9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0055cbea MOV dword ptr [ESP + 0x8],ESI */
    wr32(c->r[6], (uint32_t)(0xa23924u));  /* 0055cbee MOV dword ptr [ESI],0xa23924 */
    c->r[0] = rd32(0xad76b4u);  /* 0055cbf4 MOV EAX,dword ptr [0xad76b4] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0xccdu))) & 0xffu);  /* 0055cbf9 MOV AL,byte ptr [EAX + 0xccd] */
    {   /* 0055cbff TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x2u));  /* 0055cc01 MOV dword ptr [ESP + 0x14],0x2 */
    if (!c->eflags_zf) { c->eip = 0x55cc09u; recomp_jump(c, 0x55cc16u); return; }  /* 0055cc09 JNE 0x55cc16 */
    c->eip = 0x55cc09u; recomp_jump(c, 0x55cc0bu); return;
}
__attribute__((noinline)) void fn_0055cc0b(X86 *RECOMP_CTX c) {
    {   /* 0055cc0b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 0055cc0c MOV ECX,0xae4c60 */
    {   /* 0055cc11 CALL 0x65f770 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cc16u);
        recomp_call(c, 0x65f770u);
    }
    c->eip = 0x55cc11u; recomp_jump(c, 0x55cc16u); return;
}
__attribute__((noinline)) void fn_0055cc16(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0055cc16 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32(0xad76b4u);  /* 0055cc19 MOV ECX,dword ptr [0xad76b4] */
    {   /* 0055cc1f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cc20 CALL 0x4430c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cc25u);
        recomp_call(c, 0x4430c0u);
    }
    c->eip = 0x55cc20u; recomp_jump(c, 0x55cc25u); return;
}
__attribute__((noinline)) void fn_0055cc25(X86 *RECOMP_CTX c) {
    {   /* 0055cc25 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cc27u; recomp_jump(c, 0x55cc30u); return; }  /* 0055cc27 JE 0x55cc30 */
    c->eip = 0x55cc27u; recomp_jump(c, 0x55cc29u); return;
}
__attribute__((noinline)) void fn_0055cc29(X86 *RECOMP_CTX c) {
    {   /* 0055cc29 AND dword ptr [ESI + 0x1c],0xfffff7ff */
        uint32_t ad_ = (c->r[6] + 0x1cu);
        uint32_t r_ = (rd32(ad_) & 0xfffff7ffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55cc29u; recomp_jump(c, 0x55cc30u); return;
}
__attribute__((noinline)) void fn_0055cc30(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x24u));  /* 0055cc30 MOV EDI,dword ptr [ESI + 0x24] */
    {   /* 0055cc33 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cc35u; recomp_jump(c, 0x55cc47u); return; }  /* 0055cc35 JE 0x55cc47 */
    c->eip = 0x55cc35u; recomp_jump(c, 0x55cc37u); return;
}
__attribute__((noinline)) void fn_0055cc37(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055cc37 MOV ECX,EDI */
    {   /* 0055cc39 CALL 0x55d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cc3eu);
        recomp_call(c, 0x55d4c0u);
    }
    c->eip = 0x55cc39u; recomp_jump(c, 0x55cc3eu); return;
}
__attribute__((noinline)) void fn_0055cc3e(X86 *RECOMP_CTX c) {
    {   /* 0055cc3e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cc3f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cc44u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x55cc3fu; recomp_jump(c, 0x55cc44u); return;
}
__attribute__((noinline)) void fn_0055cc44(X86 *RECOMP_CTX c) {
    {   /* 0055cc44 ADD ESP,0x4 */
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
    c->eip = 0x55cc44u; recomp_jump(c, 0x55cc47u); return;
}
__attribute__((noinline)) void fn_0055cc47(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x28u));  /* 0055cc47 MOV EDI,dword ptr [ESI + 0x28] */
    {   /* 0055cc4a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cc4cu; recomp_jump(c, 0x55cc5eu); return; }  /* 0055cc4c JE 0x55cc5e */
    c->eip = 0x55cc4cu; recomp_jump(c, 0x55cc4eu); return;
}
__attribute__((noinline)) void fn_0055cc4e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055cc4e MOV ECX,EDI */
    {   /* 0055cc50 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cc55u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x55cc50u; recomp_jump(c, 0x55cc55u); return;
}
__attribute__((noinline)) void fn_0055cc55(X86 *RECOMP_CTX c) {
    {   /* 0055cc55 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cc56 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cc5bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x55cc56u; recomp_jump(c, 0x55cc5bu); return;
}
__attribute__((noinline)) void fn_0055cc5b(X86 *RECOMP_CTX c) {
    {   /* 0055cc5b ADD ESP,0x4 */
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
    c->eip = 0x55cc5bu; recomp_jump(c, 0x55cc5eu); return;
}
__attribute__((noinline)) void fn_0055cc5e(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x34u);  /* 0055cc5e LEA EDI,dword ptr [ESI + 0x34] */
    c->r[1] = c->r[7];  /* 0055cc61 MOV ECX,EDI */
    {   /* 0055cc63 CALL 0x55e530 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cc68u);
        recomp_call(c, 0x55e530u);
    }
    c->eip = 0x55cc63u; recomp_jump(c, 0x55cc68u); return;
}
__attribute__((noinline)) void fn_0055cc68(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0055cc68 MOV ECX,ESI */
    {   /* 0055cc6a CALL 0x465820 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cc6fu);
        recomp_call(c, 0x465820u);
    }
    c->eip = 0x55cc6au; recomp_jump(c, 0x55cc6fu); return;
}
__attribute__((noinline)) void fn_0055cc6f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055cc6f MOV ECX,EDI */
    wr8((c->r[4] + 0x14u), (uint8_t)(0x1u));  /* 0055cc71 MOV byte ptr [ESP + 0x14],0x1 */
    {   /* 0055cc76 CALL 0x55e590 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cc7bu);
        recomp_call(c, 0x55e590u);
    }
    c->eip = 0x55cc76u; recomp_jump(c, 0x55cc7bu); return;
}
__attribute__((noinline)) void fn_0055cc7b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x2cu);  /* 0055cc7b LEA ECX,dword ptr [ESI + 0x2c] */
    wr8((c->r[4] + 0x14u), (uint8_t)(0x0u));  /* 0055cc7e MOV byte ptr [ESP + 0x14],0x0 */
    {   /* 0055cc83 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cc88u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x55cc83u; recomp_jump(c, 0x55cc88u); return;
}
__attribute__((noinline)) void fn_0055cc88(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0055cc88 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0055cc8a MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0055cc92 CALL 0x465dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cc97u);
        recomp_call(c, 0x465dd0u);
    }
    c->eip = 0x55cc92u; recomp_jump(c, 0x55cc97u); return;
}
__attribute__((noinline)) void fn_0055cc97(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0055cc97 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0055cc9b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055cc9c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0055cc9d MOV dword ptr FS:[0x0],ECX */
    {   /* 0055cca4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055cca7 RET */
}
__attribute__((noinline)) void fn_0055ccb0(X86 *RECOMP_CTX c) {
    {   /* 0055ccb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055ccb1 MOV ESI,ECX */
    {   /* 0055ccb3 CALL 0x55cbd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ccb8u);
        recomp_call(c, 0x55cbd0u);
    }
    c->eip = 0x55ccb3u; recomp_jump(c, 0x55ccb8u); return;
}
__attribute__((noinline)) void fn_0055ccb8(X86 *RECOMP_CTX c) {
    {   /* 0055ccb8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55ccbdu; recomp_jump(c, 0x55ccc8u); return; }  /* 0055ccbd JE 0x55ccc8 */
    c->eip = 0x55ccbdu; recomp_jump(c, 0x55ccbfu); return;
}
__attribute__((noinline)) void fn_0055ccbf(X86 *RECOMP_CTX c) {
    {   /* 0055ccbf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ccc0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ccc5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x55ccc0u; recomp_jump(c, 0x55ccc5u); return;
}
__attribute__((noinline)) void fn_0055ccc5(X86 *RECOMP_CTX c) {
    {   /* 0055ccc5 ADD ESP,0x4 */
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
    c->eip = 0x55ccc5u; recomp_jump(c, 0x55ccc8u); return;
}
__attribute__((noinline)) void fn_0055ccc8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0055ccc8 MOV EAX,ESI */
    {   /* 0055ccca POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055cccb RET 0x4 */
}
__attribute__((noinline)) void fn_0055ccd0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0055ccd0 FLD float ptr [ESP + 0xc] */
    {   /* 0055ccd4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ccd5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ccd6 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ccdbu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x55ccd6u; recomp_jump(c, 0x55ccdbu); return;
}
__attribute__((noinline)) void fn_0055ccdb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0055ccdb MOV ECX,dword ptr [ESP + 0xc] */
    c->r[6] = c->r[0];  /* 0055ccdf MOV ESI,EAX */
    {   /* 0055cce1 CMP ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0055cce3 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[7] = (c->r[1] + c->r[0]);  /* 0055cce7 LEA EDI,dword ptr [ECX + EAX*0x1] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0055ccea MOV dword ptr [ESP + 0x14],EDI */
    if (c->eflags_zf) { c->eip = 0x55cceeu; recomp_jump(c, 0x55cd20u); return; }  /* 0055ccee JE 0x55cd20 */
    c->eip = 0x55cceeu; recomp_jump(c, 0x55ccf0u); return;
}
__attribute__((noinline)) void fn_0055ccf0(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0055ccf0 FILD dword ptr [ESP + 0x14] */
    wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));  /* 0055ccf4 FST float ptr [ESP + 0x14] */
    {   /* 0055ccf8 FCOMP float ptr [0xa23ab8] */
        fcom(c, ST(c, 0), (double)rdf32(0xa23ab8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0055ccfe FNSTSW AX */
    {   /* 0055cd00 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55cd03u; recomp_jump(c, 0x55cd25u); return; }  /* 0055cd03 JNE 0x55cd25 */
    c->eip = 0x55cd03u; recomp_jump(c, 0x55cd05u); return;
}
__attribute__((noinline)) void fn_0055cd05(X86 *RECOMP_CTX c) {
    {   /* 0055cd05 CMP ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x55cd07u; recomp_jump(c, 0x55cd1cu); return; }  /* 0055cd07 JG 0x55cd1c */
    c->eip = 0x55cd07u; recomp_jump(c, 0x55cd09u); return;
}
__attribute__((noinline)) void fn_0055cd09(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0055cd09 FLD float ptr [ESP + 0x14] */
    {   /* 0055cd0d FSUB float ptr [0x9eb4e4] */
        double v_ = (double)rdf32(0x9eb4e4u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0055cd13 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cd18u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x55cd13u; recomp_jump(c, 0x55cd18u); return;
}
__attribute__((noinline)) void fn_0055cd18(X86 *RECOMP_CTX c) {
    {   /* 0055cd18 CMP ESI,EAX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x55cd1au; recomp_jump(c, 0x55cd29u); return; }  /* 0055cd1a JGE 0x55cd29 */
    c->eip = 0x55cd1au; recomp_jump(c, 0x55cd1cu); return;
}
__attribute__((noinline)) void fn_0055cd1c(X86 *RECOMP_CTX c) {
    {   /* 0055cd1c CMP ESI,EDI */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x55cd1eu; recomp_jump(c, 0x55cd29u); return; }  /* 0055cd1e JGE 0x55cd29 */
    c->eip = 0x55cd1eu; recomp_jump(c, 0x55cd20u); return;
}
__attribute__((noinline)) void fn_0055cd20(X86 *RECOMP_CTX c) {
    {   /* 0055cd20 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055cd21 MOV AL,0x1 */
    {   /* 0055cd23 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055cd24 RET */
}
__attribute__((noinline)) void fn_0055cd25(X86 *RECOMP_CTX c) {
    {   /* 0055cd25 CMP ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x55cd27u; recomp_jump(c, 0x55cd1cu); return; }  /* 0055cd27 JG 0x55cd1c */
    c->eip = 0x55cd27u; recomp_jump(c, 0x55cd29u); return;
}
__attribute__((noinline)) void fn_0055cd29(X86 *RECOMP_CTX c) {
    {   /* 0055cd29 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055cd2a XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055cd2c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055cd2d RET */
}
__attribute__((noinline)) void fn_0055cd30(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0055cd30 MOV EAX,ECX */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0055cd32 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0055cd38 MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055cd3f RET */
}
__attribute__((noinline)) void fn_0055cd40(X86 *RECOMP_CTX c) {
    c->eip = 0x55cd40u; recomp_jump(c, 0x50ee10u); return;  /* 0055cd40 JMP 0x50ee10 */
}
__attribute__((noinline)) void fn_0055cd50(X86 *RECOMP_CTX c) {
    {   /* 0055cd50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cd51 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0055cd52 MOV EDI,ECX */
    {   /* 0055cd54 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cd59u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x55cd54u; recomp_jump(c, 0x55cd59u); return;
}
__attribute__((noinline)) void fn_0055cd59(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0055cd59 MOV ESI,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055cd5d MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0055cd60 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55cd62u; recomp_jump(c, 0x55cd70u); return; }  /* 0055cd62 JNE 0x55cd70 */
    c->eip = 0x55cd62u; recomp_jump(c, 0x55cd64u); return;
}
__attribute__((noinline)) void fn_0055cd64(X86 *RECOMP_CTX c) {
    {   /* 0055cd64 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x55cd67u; recomp_jump(c, 0x55cd81u); return; }  /* 0055cd67 JE 0x55cd81 */
    c->eip = 0x55cd67u; recomp_jump(c, 0x55cd69u); return;
}
__attribute__((noinline)) void fn_0055cd69(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0055cd69 LEA ESP,dword ptr [ESP] */
    c->eip = 0x55cd69u; recomp_jump(c, 0x55cd70u); return;
}
__attribute__((noinline)) void fn_0055cd70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0055cd70 MOV EAX,dword ptr [ESI] */
    {   /* 0055cd72 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055cd73 MOV ECX,EDI */
    {   /* 0055cd75 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cd7au);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x55cd75u; recomp_jump(c, 0x55cd7au); return;
}
__attribute__((noinline)) void fn_0055cd7a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0055cd7a MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0055cd7d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55cd7fu; recomp_jump(c, 0x55cd70u); return; }  /* 0055cd7f JNE 0x55cd70 */
    c->eip = 0x55cd7fu; recomp_jump(c, 0x55cd81u); return;
}
__attribute__((noinline)) void fn_0055cd81(X86 *RECOMP_CTX c) {
    {   /* 0055cd81 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055cd82 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055cd83 RET 0x4 */
}
__attribute__((noinline)) void fn_0055cd90(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0055cd90 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0055cd93 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055cd95 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0055cd99 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x55cd9au; recomp_jump(c, 0x55cda1u); return; }  /* 0055cd9a JNE 0x55cda1 */
    c->eip = 0x55cd9au; recomp_jump(c, 0x55cd9cu); return;
}
__attribute__((noinline)) void fn_0055cd9c(X86 *RECOMP_CTX c) {
    {   /* 0055cd9c CMP dword ptr [ECX],0x0 */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x55cd9fu; recomp_jump(c, 0x55cdc9u); return; }  /* 0055cd9f JE 0x55cdc9 */
    c->eip = 0x55cd9fu; recomp_jump(c, 0x55cda1u); return;
}
__attribute__((noinline)) void fn_0055cda1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[1]);  /* 0055cda1 MOV ESI,dword ptr [ECX] */
    {   /* 0055cda3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cda5u; recomp_jump(c, 0x55cdc3u); return; }  /* 0055cda5 JE 0x55cdc3 */
    c->eip = 0x55cda5u; recomp_jump(c, 0x55cda7u); return;
}
__attribute__((noinline)) void fn_0055cda7(X86 *RECOMP_CTX c) {
    {   /* 0055cda7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cda9u; recomp_jump(c, 0x55cdc3u); return; }  /* 0055cda9 JE 0x55cdc3 */
    c->eip = 0x55cda9u; recomp_jump(c, 0x55cdabu); return;
}
__attribute__((noinline)) void fn_0055cdab(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0055cdab MOV EDX,dword ptr [EAX] */
    {   /* 0055cdad TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cdafu; recomp_jump(c, 0x55cdc3u); return; }  /* 0055cdaf JE 0x55cdc3 */
    c->eip = 0x55cdafu; recomp_jump(c, 0x55cdb1u); return;
}
__attribute__((noinline)) void fn_0055cdb1(X86 *RECOMP_CTX c) {
    {   /* 0055cdb1 CMP ESI,EDX */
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
    if (!c->eflags_zf) { c->eip = 0x55cdb3u; recomp_jump(c, 0x55cdd5u); return; }  /* 0055cdb3 JNE 0x55cdd5 */
    c->eip = 0x55cdb3u; recomp_jump(c, 0x55cdb5u); return;
}
__attribute__((noinline)) void fn_0055cdb5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0055cdb5 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0055cdb8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0055cdba MOV EAX,dword ptr [EAX + 0x4] */
    if (!c->eflags_zf) { c->eip = 0x55cdbdu; recomp_jump(c, 0x55cda1u); return; }  /* 0055cdbd JNE 0x55cda1 */
    c->eip = 0x55cdbdu; recomp_jump(c, 0x55cdbfu); return;
}
__attribute__((noinline)) void fn_0055cdbf(X86 *RECOMP_CTX c) {
    {   /* 0055cdbf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cdc1u; recomp_jump(c, 0x55cddbu); return; }  /* 0055cdc1 JE 0x55cddb */
    c->eip = 0x55cdc1u; recomp_jump(c, 0x55cdc3u); return;
}
__attribute__((noinline)) void fn_0055cdc3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055cdc3 MOV AL,0x1 */
    {   /* 0055cdc5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055cdc6 RET 0x4 */
}
__attribute__((noinline)) void fn_0055cdc9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0055cdc9 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0055cdcc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55cdceu; recomp_jump(c, 0x55cdd5u); return; }  /* 0055cdce JNE 0x55cdd5 */
    c->eip = 0x55cdceu; recomp_jump(c, 0x55cdd0u); return;
}
__attribute__((noinline)) void fn_0055cdd0(X86 *RECOMP_CTX c) {
    {   /* 0055cdd0 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x55cdd3u; recomp_jump(c, 0x55cddbu); return; }  /* 0055cdd3 JE 0x55cddb */
    c->eip = 0x55cdd3u; recomp_jump(c, 0x55cdd5u); return;
}
__attribute__((noinline)) void fn_0055cdd5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055cdd5 MOV AL,0x1 */
    {   /* 0055cdd7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055cdd8 RET 0x4 */
}
__attribute__((noinline)) void fn_0055cddb(X86 *RECOMP_CTX c) {
    {   /* 0055cddb XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055cddd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055cdde RET 0x4 */
}
__attribute__((noinline)) void fn_0055cdf0(X86 *RECOMP_CTX c) {
    {   /* 0055cdf0 SUB ESP,0x13c */
        uint32_t a_ = c->r[4], b_ = 0x13cu;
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
    c->r[0] = rd32(0xad3404u);  /* 0055cdf6 MOV EAX,dword ptr [0xad3404] */
    {   /* 0055cdfb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cdfc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x148u));  /* 0055cdfd MOV EBP,dword ptr [ESP + 0x148] */
    {   /* 0055ce04 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055ce06 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0055ce07 MOV EBX,ECX */
    wr32((c->r[4] + 0x144u), (uint32_t)(c->r[0]));  /* 0055ce09 MOV dword ptr [ESP + 0x144],EAX */
    {   /* 0055ce10 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0055ce11 MOV dword ptr [ESP + 0x18],EBX */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0055ce15 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x55ce1du; recomp_jump(c, 0x55ce2au); return; }  /* 0055ce1d JE 0x55ce2a */
    c->eip = 0x55ce1du; recomp_jump(c, 0x55ce1fu); return;
}
__attribute__((noinline)) void fn_0055ce1f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0055ce1f MOV ECX,EBP */
    {   /* 0055ce21 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ce26u);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x55ce21u; recomp_jump(c, 0x55ce26u); return;
}
__attribute__((noinline)) void fn_0055ce26(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0055ce26 MOV dword ptr [ESP + 0x14],EAX */
    c->eip = 0x55ce26u; recomp_jump(c, 0x55ce2au); return;
}
__attribute__((noinline)) void fn_0055ce2a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0055ce2a MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0055ce2d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55ce2fu; recomp_jump(c, 0x55ce57u); return; }  /* 0055ce2f JNE 0x55ce57 */
    c->eip = 0x55ce2fu; recomp_jump(c, 0x55ce31u); return;
}
__attribute__((noinline)) void fn_0055ce31(X86 *RECOMP_CTX c) {
    {   /* 0055ce31 CMP dword ptr [EBX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x55ce34u; recomp_jump(c, 0x55ce57u); return; }  /* 0055ce34 JNE 0x55ce57 */
    c->eip = 0x55ce34u; recomp_jump(c, 0x55ce36u); return;
}
__attribute__((noinline)) void fn_0055ce36(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0055ce36 MOV EAX,dword ptr [ESP + 0x14] */
    c->eip = 0x55ce36u; recomp_jump(c, 0x55ce3au); return;
}
__attribute__((noinline)) void fn_0055ce3a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x148u));  /* 0055ce3a MOV ECX,dword ptr [ESP + 0x148] */
    {   /* 0055ce41 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055ce42 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055ce43 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0055ce44 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055ce45 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x55ce4au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x55ce45u; recomp_jump(c, 0x55ce4au); return;
}
__attribute__((noinline)) void fn_0055ce4a(X86 *RECOMP_CTX c) {
    {   /* 0055ce4a ADD ESP,0x13c */
        uint32_t a_ = c->r[4], b_ = 0x13cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055ce50 RET 0x4 */
}
__attribute__((noinline)) void fn_0055ce53(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0055ce53 MOV EBX,dword ptr [ESP + 0x18] */
    c->eip = 0x55ce53u; recomp_jump(c, 0x55ce57u); return;
}
__attribute__((noinline)) void fn_0055ce57(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[3]);  /* 0055ce57 MOV EDI,dword ptr [EBX] */
    {   /* 0055ce59 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55ce5bu; recomp_jump(c, 0x55ce36u); return; }  /* 0055ce5b JE 0x55ce36 */
    c->eip = 0x55ce5bu; recomp_jump(c, 0x55ce5du); return;
}
__attribute__((noinline)) void fn_0055ce5d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055ce5d MOV ECX,EDI */
    {   /* 0055ce5f CALL 0x55a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ce64u);
        recomp_call(c, 0x55a250u);
    }
    c->eip = 0x55ce5fu; recomp_jump(c, 0x55ce64u); return;
}
__attribute__((noinline)) void fn_0055ce64(X86 *RECOMP_CTX c) {
    {   /* 0055ce64 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55ce66u; recomp_jump(c, 0x55ce73u); return; }  /* 0055ce66 JNE 0x55ce73 */
    c->eip = 0x55ce66u; recomp_jump(c, 0x55ce68u); return;
}
__attribute__((noinline)) void fn_0055ce68(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055ce68 MOV ECX,EDI */
    {   /* 0055ce6a CALL 0x559dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ce6fu);
        recomp_call(c, 0x559dd0u);
    }
    c->eip = 0x55ce6au; recomp_jump(c, 0x55ce6fu); return;
}
__attribute__((noinline)) void fn_0055ce6f(X86 *RECOMP_CTX c) {
    {   /* 0055ce6f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55ce71u; recomp_jump(c, 0x55ce93u); return; }  /* 0055ce71 JE 0x55ce93 */
    c->eip = 0x55ce71u; recomp_jump(c, 0x55ce73u); return;
}
__attribute__((noinline)) void fn_0055ce73(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055ce73 MOV ECX,EDI */
    {   /* 0055ce75 CALL 0x559dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ce7au);
        recomp_call(c, 0x559dd0u);
    }
    c->eip = 0x55ce75u; recomp_jump(c, 0x55ce7au); return;
}
__attribute__((noinline)) void fn_0055ce7a(X86 *RECOMP_CTX c) {
    {   /* 0055ce7a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55ce7cu; recomp_jump(c, 0x55cfbcu); return; }  /* 0055ce7c JE 0x55cfbc */
    c->eip = 0x55ce7cu; recomp_jump(c, 0x55ce82u); return;
}
__attribute__((noinline)) void fn_0055ce82(X86 *RECOMP_CTX c) {
    {   /* 0055ce82 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x44u);  /* 0055ce83 LEA ECX,dword ptr [EBP + 0x44] */
    {   /* 0055ce86 CALL 0x421880 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ce8bu);
        recomp_call(c, 0x421880u);
    }
    c->eip = 0x55ce86u; recomp_jump(c, 0x55ce8bu); return;
}
__attribute__((noinline)) void fn_0055ce8b(X86 *RECOMP_CTX c) {
    {   /* 0055ce8b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55ce8du; recomp_jump(c, 0x55cfbcu); return; }  /* 0055ce8d JNE 0x55cfbc */
    c->eip = 0x55ce8du; recomp_jump(c, 0x55ce93u); return;
}
__attribute__((noinline)) void fn_0055ce93(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x1cu));  /* 0055ce93 MOV EAX,dword ptr [EDI + 0x1c] */
    c->r[0] = shr32_f(c, c->r[0], 0x2u);  /* 0055ce96 SHR EAX,0x2 */
    {   /* 0055ce99 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55ce9bu; recomp_jump(c, 0x55ceb3u); return; }  /* 0055ce9b JE 0x55ceb3 */
    c->eip = 0x55ce9bu; recomp_jump(c, 0x55ce9du); return;
}
__attribute__((noinline)) void fn_0055ce9d(X86 *RECOMP_CTX c) {
    {   /* 0055ce9d CMP dword ptr [ESP + 0x14],EDI */
        uint32_t ad_ = (c->r[4] + 0x14u);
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
    if (!c->eflags_zf) { c->eip = 0x55cea1u; recomp_jump(c, 0x55ceb3u); return; }  /* 0055cea1 JNE 0x55ceb3 */
    c->eip = 0x55cea1u; recomp_jump(c, 0x55cea3u); return;
}
__attribute__((noinline)) void fn_0055cea3(X86 *RECOMP_CTX c) {
    {   /* 0055cea3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055cea4 MOV ECX,EDI */
    {   /* 0055cea6 CALL 0x55ac30 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ceabu);
        recomp_call(c, 0x55ac30u);
    }
    c->eip = 0x55cea6u; recomp_jump(c, 0x55ceabu); return;
}
__attribute__((noinline)) void fn_0055ceab(X86 *RECOMP_CTX c) {
    {   /* 0055ceab TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55ceadu; recomp_jump(c, 0x55cfbcu); return; }  /* 0055cead JNE 0x55cfbc */
    c->eip = 0x55ceadu; recomp_jump(c, 0x55ceb3u); return;
}
__attribute__((noinline)) void fn_0055ceb3(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x2cu);  /* 0055ceb3 LEA ESI,dword ptr [EDI + 0x2c] */
    {   /* 0055ceb6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55ceb8u; recomp_jump(c, 0x55cfbcu); return; }  /* 0055ceb8 JE 0x55cfbc */
    c->eip = 0x55ceb8u; recomp_jump(c, 0x55cebeu); return;
}
__attribute__((noinline)) void fn_0055cebe(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[6] + 0x3u)));  /* 0055cebe MOVSX ECX,byte ptr [ESI + 0x3] */
    {   /* 0055cec2 ADD ECX,dword ptr [ESI + 0x4] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[6] + 0x4u));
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
    {   /* 0055cec5 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055cec7 CMP ECX,0x18 */
        uint32_t a_ = c->r[1], b_ = 0x18u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 0055ceca MOV byte ptr [ESP + 0x13],0x0 */
    wr8((c->r[4] + 0x12u), (uint8_t)(0x0u));  /* 0055cecf MOV byte ptr [ESP + 0x12],0x0 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x55ced4u; recomp_jump(c, 0x55cf20u); return; }  /* 0055ced4 JLE 0x55cf20 */
    c->eip = 0x55ced4u; recomp_jump(c, 0x55ced6u); return;
}
__attribute__((noinline)) void fn_0055ced6(X86 *RECOMP_CTX c) {
    {   /* 0055ced6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055ced8 MOV ECX,EDI */
    {   /* 0055ceda CALL 0x55b550 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cedfu);
        recomp_call(c, 0x55b550u);
    }
    c->eip = 0x55cedau; recomp_jump(c, 0x55cedfu); return;
}
__attribute__((noinline)) void fn_0055cedf(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5064u;  /* 0055cedf MOV ECX,0xad5064 */
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[0]));  /* 0055cee4 MOV byte ptr [ESP + 0x13],AL */
    {   /* 0055cee8 CALL 0x4029c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ceedu);
        recomp_call(c, 0x4029c0u);
    }
    c->eip = 0x55cee8u; recomp_jump(c, 0x55ceedu); return;
}
__attribute__((noinline)) void fn_0055ceed(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0055ceed MOVSX EAX,AL */
    {   /* 0055cef0 DEC EAX */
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
    if (!c->eflags_sf) { c->eip = 0x55cef1u; recomp_jump(c, 0x55cef8u); return; }  /* 0055cef1 JNS 0x55cef8 */
    c->eip = 0x55cef1u; recomp_jump(c, 0x55cef3u); return;
}
__attribute__((noinline)) void fn_0055cef3(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1eu;  /* 0055cef3 MOV EAX,0x1e */
    c->eip = 0x55cef3u; recomp_jump(c, 0x55cef8u); return;
}
__attribute__((noinline)) void fn_0055cef8(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[6] + 0x2u)));  /* 0055cef8 MOVSX EDX,byte ptr [ESI + 0x2] */
    {   /* 0055cefc CMP EDX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x55cefeu; recomp_jump(c, 0x55cf05u); return; }  /* 0055cefe JNE 0x55cf05 */
    c->eip = 0x55cefeu; recomp_jump(c, 0x55cf00u); return;
}
__attribute__((noinline)) void fn_0055cf00(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x12u), (uint8_t)(0x1u));  /* 0055cf00 MOV byte ptr [ESP + 0x12],0x1 */
    c->eip = 0x55cf00u; recomp_jump(c, 0x55cf05u); return;
}
__attribute__((noinline)) void fn_0055cf05(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5064u;  /* 0055cf05 MOV ECX,0xad5064 */
    {   /* 0055cf0a CALL 0x4029a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cf0fu);
        recomp_call(c, 0x4029a0u);
    }
    c->eip = 0x55cf0au; recomp_jump(c, 0x55cf0fu); return;
}
__attribute__((noinline)) void fn_0055cf0f(X86 *RECOMP_CTX c) {
    {   /* 0055cf0f DEC EAX */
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
    if (!c->eflags_sf) { c->eip = 0x55cf10u; recomp_jump(c, 0x55cf17u); return; }  /* 0055cf10 JNS 0x55cf17 */
    c->eip = 0x55cf10u; recomp_jump(c, 0x55cf12u); return;
}
__attribute__((noinline)) void fn_0055cf12(X86 *RECOMP_CTX c) {
    c->r[0] = 0xcu;  /* 0055cf12 MOV EAX,0xc */
    c->eip = 0x55cf12u; recomp_jump(c, 0x55cf17u); return;
}
__attribute__((noinline)) void fn_0055cf17(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[6]));  /* 0055cf17 MOVSX ECX,byte ptr [ESI] */
    {   /* 0055cf1a CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x55cf1cu; recomp_jump(c, 0x55cf20u); return; }  /* 0055cf1c JNE 0x55cf20 */
    c->eip = 0x55cf1cu; recomp_jump(c, 0x55cf1eu); return;
}
__attribute__((noinline)) void fn_0055cf1e(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055cf1e MOV BL,0x1 */
    c->eip = 0x55cf1eu; recomp_jump(c, 0x55cf20u); return;
}
__attribute__((noinline)) void fn_0055cf20(X86 *RECOMP_CTX c) {
    {   /* 0055cf20 CMP byte ptr [ESI],0xff */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd8(ad_), b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cf23u; recomp_jump(c, 0x55cf3au); return; }  /* 0055cf23 JE 0x55cf3a */
    c->eip = 0x55cf23u; recomp_jump(c, 0x55cf25u); return;
}
__attribute__((noinline)) void fn_0055cf25(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5064u;  /* 0055cf25 MOV ECX,0xad5064 */
    {   /* 0055cf2a CALL 0x4029a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cf2fu);
        recomp_call(c, 0x4029a0u);
    }
    c->eip = 0x55cf2au; recomp_jump(c, 0x55cf2fu); return;
}
__attribute__((noinline)) void fn_0055cf2f(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[6]));  /* 0055cf2f MOVSX EDX,byte ptr [ESI] */
    {   /* 0055cf32 CMP EDX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x55cf34u; recomp_jump(c, 0x55cf3au); return; }  /* 0055cf34 JE 0x55cf3a */
    c->eip = 0x55cf34u; recomp_jump(c, 0x55cf36u); return;
}
__attribute__((noinline)) void fn_0055cf36(X86 *RECOMP_CTX c) {
    {   /* 0055cf36 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cf38u; recomp_jump(c, 0x55cfb8u); return; }  /* 0055cf38 JE 0x55cfb8 */
    c->eip = 0x55cf38u; recomp_jump(c, 0x55cf3au); return;
}
__attribute__((noinline)) void fn_0055cf3a(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[6] + 0x2u))) & 0xffu);  /* 0055cf3a MOV BL,byte ptr [ESI + 0x2] */
    {   /* 0055cf3d TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cf3fu; recomp_jump(c, 0x55cf57u); return; }  /* 0055cf3f JE 0x55cf57 */
    c->eip = 0x55cf3fu; recomp_jump(c, 0x55cf41u); return;
}
__attribute__((noinline)) void fn_0055cf41(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5064u;  /* 0055cf41 MOV ECX,0xad5064 */
    {   /* 0055cf46 CALL 0x4029c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cf4bu);
        recomp_call(c, 0x4029c0u);
    }
    c->eip = 0x55cf46u; recomp_jump(c, 0x55cf4bu); return;
}
__attribute__((noinline)) void fn_0055cf4b(X86 *RECOMP_CTX c) {
    {   /* 0055cf4b CMP BL,AL */
        uint32_t a_ = (uint8_t)c->r[3], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cf4du; recomp_jump(c, 0x55cf57u); return; }  /* 0055cf4d JE 0x55cf57 */
    c->eip = 0x55cf4du; recomp_jump(c, 0x55cf4fu); return;
}
__attribute__((noinline)) void fn_0055cf4f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0055cf4f MOV AL,byte ptr [ESP + 0x12] */
    {   /* 0055cf53 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cf55u; recomp_jump(c, 0x55cfb8u); return; }  /* 0055cf55 JE 0x55cfb8 */
    c->eip = 0x55cf55u; recomp_jump(c, 0x55cf57u); return;
}
__attribute__((noinline)) void fn_0055cf57(X86 *RECOMP_CTX c) {
    {   /* 0055cf57 CMP byte ptr [ESI + 0x1],0xff */
        uint32_t ad_ = (c->r[6] + 0x1u);
        uint32_t a_ = rd8(ad_), b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cf5bu; recomp_jump(c, 0x55cf72u); return; }  /* 0055cf5b JE 0x55cf72 */
    c->eip = 0x55cf5bu; recomp_jump(c, 0x55cf5du); return;
}
__attribute__((noinline)) void fn_0055cf5d(X86 *RECOMP_CTX c) {
    {   /* 0055cf5d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055cf5f MOV ECX,EDI */
    {   /* 0055cf61 CALL 0x55b550 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cf66u);
        recomp_call(c, 0x55b550u);
    }
    c->eip = 0x55cf61u; recomp_jump(c, 0x55cf66u); return;
}
__attribute__((noinline)) void fn_0055cf66(X86 *RECOMP_CTX c) {
    {   /* 0055cf66 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55cf68u; recomp_jump(c, 0x55cf72u); return; }  /* 0055cf68 JNE 0x55cf72 */
    c->eip = 0x55cf68u; recomp_jump(c, 0x55cf6au); return;
}
__attribute__((noinline)) void fn_0055cf6a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0055cf6a MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0055cf6e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cf70u; recomp_jump(c, 0x55cfb8u); return; }  /* 0055cf70 JE 0x55cfb8 */
    c->eip = 0x55cf70u; recomp_jump(c, 0x55cf72u); return;
}
__attribute__((noinline)) void fn_0055cf72(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[6] + 0x3u))) & 0xffu);  /* 0055cf72 MOV BL,byte ptr [ESI + 0x3] */
    {   /* 0055cf75 CMP BL,0xff */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cf78u; recomp_jump(c, 0x55cf9cu); return; }  /* 0055cf78 JE 0x55cf9c */
    c->eip = 0x55cf78u; recomp_jump(c, 0x55cf7au); return;
}
__attribute__((noinline)) void fn_0055cf7a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0055cf7a MOV ESI,dword ptr [ESI + 0x4] */
    c->r[1] = 0xad5064u;  /* 0055cf7d MOV ECX,0xad5064 */
    {   /* 0055cf82 CALL 0x4029e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cf87u);
        recomp_call(c, 0x4029e0u);
    }
    c->eip = 0x55cf82u; recomp_jump(c, 0x55cf87u); return;
}
__attribute__((noinline)) void fn_0055cf87(X86 *RECOMP_CTX c) {
    {   /* 0055cf87 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 0055cf88 MOVSX EAX,BL */
    {   /* 0055cf8b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0055cf8e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cf8f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cf90 CALL 0x55ccd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cf95u);
        recomp_call(c, 0x55ccd0u);
    }
    c->eip = 0x55cf90u; recomp_jump(c, 0x55cf95u); return;
}
__attribute__((noinline)) void fn_0055cf95(X86 *RECOMP_CTX c) {
    {   /* 0055cf95 ADD ESP,0xc */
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
    {   /* 0055cf98 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cf9au; recomp_jump(c, 0x55cfb8u); return; }  /* 0055cf9a JE 0x55cfb8 */
    c->eip = 0x55cf9au; recomp_jump(c, 0x55cf9cu); return;
}
__attribute__((noinline)) void fn_0055cf9c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 0055cf9c MOV ECX,dword ptr [EDI + 0x28] */
    {   /* 0055cf9f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055cfa1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55cfa3u; recomp_jump(c, 0x55cfaau); return; }  /* 0055cfa3 JE 0x55cfaa */
    c->eip = 0x55cfa3u; recomp_jump(c, 0x55cfa5u); return;
}
__attribute__((noinline)) void fn_0055cfa5(X86 *RECOMP_CTX c) {
    {   /* 0055cfa5 CALL 0x55dc00 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cfaau);
        recomp_call(c, 0x55dc00u);
    }
    c->eip = 0x55cfa5u; recomp_jump(c, 0x55cfaau); return;
}
__attribute__((noinline)) void fn_0055cfaa(X86 *RECOMP_CTX c) {
    {   /* 0055cfaa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cfab PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x34u);  /* 0055cfac LEA ECX,dword ptr [EDI + 0x34] */
    {   /* 0055cfaf CALL 0x55e720 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cfb4u);
        recomp_call(c, 0x55e720u);
    }
    c->eip = 0x55cfafu; recomp_jump(c, 0x55cfb4u); return;
}
__attribute__((noinline)) void fn_0055cfb4(X86 *RECOMP_CTX c) {
    {   /* 0055cfb4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55cfb6u; recomp_jump(c, 0x55cfd0u); return; }  /* 0055cfb6 JNE 0x55cfd0 */
    c->eip = 0x55cfb6u; recomp_jump(c, 0x55cfb8u); return;
}
__attribute__((noinline)) void fn_0055cfb8(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0055cfb8 MOV EBX,dword ptr [ESP + 0x18] */
    c->eip = 0x55cfb8u; recomp_jump(c, 0x55cfbcu); return;
}
__attribute__((noinline)) void fn_0055cfbc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0055cfbc MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0055cfbf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0055cfc1 MOV dword ptr [ESP + 0x18],EAX */
    if (!c->eflags_zf) { c->eip = 0x55cfc5u; recomp_jump(c, 0x55ce53u); return; }  /* 0055cfc5 JNE 0x55ce53 */
    c->eip = 0x55cfc5u; recomp_jump(c, 0x55cfcbu); return;
}
__attribute__((noinline)) void fn_0055cfcb(X86 *RECOMP_CTX c) {
    c->eip = 0x55cfcbu; recomp_jump(c, 0x55ce36u); return;  /* 0055cfcb JMP 0x55ce36 */
}
__attribute__((noinline)) void fn_0055cfd0(X86 *RECOMP_CTX c) {
    {   /* 0055cfd0 CALL 0x56c7e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cfd5u);
        recomp_call(c, 0x56c7e0u);
    }
    c->eip = 0x55cfd0u; recomp_jump(c, 0x55cfd5u); return;
}
__attribute__((noinline)) void fn_0055cfd5(X86 *RECOMP_CTX c) {
    {   /* 0055cfd5 CMP EAX,EBP */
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
    if (!c->eflags_zf) { c->eip = 0x55cfd7u; recomp_jump(c, 0x55d014u); return; }  /* 0055cfd7 JNE 0x55d014 */
    c->eip = 0x55cfd7u; recomp_jump(c, 0x55cfd9u); return;
}
__attribute__((noinline)) void fn_0055cfd9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0055cfd9 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0055cfdb MOV ECX,EDI */
    {   /* 0055cfdd CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55cfe3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55cfddu; recomp_jump(c, 0x55cfe3u); return;
}
__attribute__((noinline)) void fn_0055cfe3(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[7] + 0x20u)));  /* 0055cfe3 MOVSX ECX,byte ptr [EDI + 0x20] */
    c->r[1] = rd32((c->r[1] * 4u + 0xabdfe0u));  /* 0055cfe7 MOV ECX,dword ptr [ECX*0x4 + 0xabdfe0] */
    {   /* 0055cfee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055cfef PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0055cff0 MOV ECX,EBP */
    {   /* 0055cff2 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x55cff7u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x55cff2u; recomp_jump(c, 0x55cff7u); return;
}
__attribute__((noinline)) void fn_0055cff7(X86 *RECOMP_CTX c) {
    {   /* 0055cff7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x28u);  /* 0055cff8 LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 0055cffc PUSH 0xa23abc */
        uint32_t v_ = 0xa23abcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d001 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d002 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d007u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x55d002u; recomp_jump(c, 0x55d007u); return;
}
__attribute__((noinline)) void fn_0055d007(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x30u);  /* 0055d007 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 0055d00b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d00c CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d011u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x55d00cu; recomp_jump(c, 0x55d011u); return;
}
__attribute__((noinline)) void fn_0055d011(X86 *RECOMP_CTX c) {
    {   /* 0055d011 ADD ESP,0x18 */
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
    c->eip = 0x55d011u; recomp_jump(c, 0x55d014u); return;
}
__attribute__((noinline)) void fn_0055d014(X86 *RECOMP_CTX c) {
    {   /* 0055d014 CMP dword ptr [EDI + 0x18],-0x1 */
        uint32_t ad_ = (c->r[7] + 0x18u);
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
    if (!c->eflags_zf) { c->eip = 0x55d018u; recomp_jump(c, 0x55d021u); return; }  /* 0055d018 JNE 0x55d021 */
    c->eip = 0x55d018u; recomp_jump(c, 0x55d01au); return;
}
__attribute__((noinline)) void fn_0055d01a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055d01a MOV ECX,EDI */
    {   /* 0055d01c CALL 0x55ac50 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d021u);
        recomp_call(c, 0x55ac50u);
    }
    c->eip = 0x55d01cu; recomp_jump(c, 0x55d021u); return;
}
__attribute__((noinline)) void fn_0055d021(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0055d021 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0055d025 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d027u; recomp_jump(c, 0x55d074u); return; }  /* 0055d027 JE 0x55d074 */
    c->eip = 0x55d027u; recomp_jump(c, 0x55d029u); return;
}
__attribute__((noinline)) void fn_0055d029(X86 *RECOMP_CTX c) {
    {   /* 0055d029 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x55d02bu; recomp_jump(c, 0x55d08au); return; }  /* 0055d02b JE 0x55d08a */
    c->eip = 0x55d02bu; recomp_jump(c, 0x55d02du); return;
}
__attribute__((noinline)) void fn_0055d02d(X86 *RECOMP_CTX c) {
    {   /* 0055d02d CMP byte ptr [ESI + 0x20],0x1 */
        uint32_t ad_ = (c->r[6] + 0x20u);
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
    if (!c->eflags_zf) { c->eip = 0x55d031u; recomp_jump(c, 0x55d062u); return; }  /* 0055d031 JNE 0x55d062 */
    c->eip = 0x55d031u; recomp_jump(c, 0x55d033u); return;
}
__attribute__((noinline)) void fn_0055d033(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x58u));  /* 0055d033 MOV ECX,dword ptr [EBP + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0055d036 MOV EDX,dword ptr [ECX] */
    {   /* 0055d038 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d03a PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d03f PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d044 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d046 CALL dword ptr [EDX + 0xc8] */
        uint32_t t_ = rd32((c->r[2] + 0xc8u));
        c->r[4] -= 4; wr32(c->r[4], 0x55d04cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55d046u; recomp_jump(c, 0x55d04cu); return;
}
__attribute__((noinline)) void fn_0055d04c(X86 *RECOMP_CTX c) {
    {   /* 0055d04c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d04d CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x55d052u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x55d04du; recomp_jump(c, 0x55d052u); return;
}
__attribute__((noinline)) void fn_0055d052(X86 *RECOMP_CTX c) {
    {   /* 0055d052 ADD ESP,0x14 */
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
    {   /* 0055d055 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d057u; recomp_jump(c, 0x55d062u); return; }  /* 0055d057 JE 0x55d062 */
    c->eip = 0x55d057u; recomp_jump(c, 0x55d059u); return;
}
__attribute__((noinline)) void fn_0055d059(X86 *RECOMP_CTX c) {
    {   /* 0055d059 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x44u);  /* 0055d05a LEA ECX,dword ptr [EAX + 0x44] */
    {   /* 0055d05d CALL 0x421960 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d062u);
        recomp_call(c, 0x421960u);
    }
    c->eip = 0x55d05du; recomp_jump(c, 0x55d062u); return;
}
__attribute__((noinline)) void fn_0055d062(X86 *RECOMP_CTX c) {
    {   /* 0055d062 PUSH 0x800 */
        uint32_t v_ = 0x800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0x44u);  /* 0055d067 LEA EAX,dword ptr [EBP + 0x44] */
    {   /* 0055d06a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d06b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d06c CALL 0x4f1f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d071u);
        recomp_call(c, 0x4f1f80u);
    }
    c->eip = 0x55d06cu; recomp_jump(c, 0x55d071u); return;
}
__attribute__((noinline)) void fn_0055d071(X86 *RECOMP_CTX c) {
    {   /* 0055d071 ADD ESP,0xc */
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
    c->eip = 0x55d071u; recomp_jump(c, 0x55d074u); return;
}
__attribute__((noinline)) void fn_0055d074(X86 *RECOMP_CTX c) {
    {   /* 0055d074 CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d076u; recomp_jump(c, 0x55d08au); return; }  /* 0055d076 JE 0x55d08a */
    c->eip = 0x55d076u; recomp_jump(c, 0x55d078u); return;
}
__attribute__((noinline)) void fn_0055d078(X86 *RECOMP_CTX c) {
    {   /* 0055d078 PUSH 0x200 */
        uint32_t v_ = 0x200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d07d ADD EBP,0x44 */
        uint32_t a_ = c->r[5], b_ = 0x44u;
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
    {   /* 0055d080 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d081 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d082 CALL 0x4f1f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d087u);
        recomp_call(c, 0x4f1f80u);
    }
    c->eip = 0x55d082u; recomp_jump(c, 0x55d087u); return;
}
__attribute__((noinline)) void fn_0055d087(X86 *RECOMP_CTX c) {
    {   /* 0055d087 ADD ESP,0xc */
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
    c->eip = 0x55d087u; recomp_jump(c, 0x55d08au); return;
}
__attribute__((noinline)) void fn_0055d08a(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0055d08a MOV EAX,EDI */
    c->eip = 0x55d08cu; recomp_jump(c, 0x55ce3au); return;  /* 0055d08c JMP 0x55ce3a */
}
__attribute__((noinline)) void fn_0055d0a0(X86 *RECOMP_CTX c) {
    {   /* 0055d0a0 SUB ESP,0x18 */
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
    {   /* 0055d0a3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d0a4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d0a5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x28u));  /* 0055d0a6 MOV ESI,dword ptr [ESP + 0x28] */
    c->r[3] = c->r[1];  /* 0055d0aa MOV EBX,ECX */
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0055d0ac MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0055d0af MOV EAX,dword ptr [ECX] */
    {   /* 0055d0b1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0055d0b2 MOV dword ptr [ESP + 0x14],EBX */
    {   /* 0055d0b6 CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x55d0b9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55d0b6u; recomp_jump(c, 0x55d0b9u); return;
}
__attribute__((noinline)) void fn_0055d0b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0055d0b9 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0055d0bc MOV EDX,dword ptr [ECX] */
    c->r[5] = c->r[0];  /* 0055d0be MOV EBP,EAX */
    {   /* 0055d0c0 CALL dword ptr [EDX + 0x38] */
        uint32_t t_ = rd32((c->r[2] + 0x38u));
        c->r[4] -= 4; wr32(c->r[4], 0x55d0c3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55d0c0u; recomp_jump(c, 0x55d0c3u); return;
}
__attribute__((noinline)) void fn_0055d0c3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0055d0c3 MOV ECX,dword ptr [ESI + 0x58] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0055d0c6 MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = rd32(c->r[1]);  /* 0055d0ca MOV EAX,dword ptr [ECX] */
    {   /* 0055d0cc CALL dword ptr [EAX + 0x3c] */
        uint32_t t_ = rd32((c->r[0] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x55d0cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55d0ccu; recomp_jump(c, 0x55d0cfu); return;
}
__attribute__((noinline)) void fn_0055d0cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0055d0cf MOV ECX,dword ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 0055d0d3 MOV dword ptr [ESP + 0x38],ECX */
    c->r[1] = 0xad5064u;  /* 0055d0d7 MOV ECX,0xad5064 */
    {   /* 0055d0dc CALL 0x4029c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d0e1u);
        recomp_call(c, 0x4029c0u);
    }
    c->eip = 0x55d0dcu; recomp_jump(c, 0x55d0e1u); return;
}
__attribute__((noinline)) void fn_0055d0e1(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0055d0e1 MOVSX EDX,AL */
    c->r[1] = 0xad5064u;  /* 0055d0e4 MOV ECX,0xad5064 */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 0055d0e9 MOV dword ptr [ESP + 0x20],EDX */
    {   /* 0055d0ed CALL 0x4029a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d0f2u);
        recomp_call(c, 0x4029a0u);
    }
    c->eip = 0x55d0edu; recomp_jump(c, 0x55d0f2u); return;
}
__attribute__((noinline)) void fn_0055d0f2(X86 *RECOMP_CTX c) {
    {   /* 0055d0f2 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0055d0f4 MOV dword ptr [ESP + 0x24],EAX */
    if (c->eflags_zf) { c->eip = 0x55d0f8u; recomp_jump(c, 0x55d24bu); return; }  /* 0055d0f8 JE 0x55d24b */
    c->eip = 0x55d0f8u; recomp_jump(c, 0x55d0feu); return;
}
__attribute__((noinline)) void fn_0055d0fe(X86 *RECOMP_CTX c) {
    c->eip = 0x55d0feu; recomp_jump(c, 0x55d108u); return;  /* 0055d0fe JMP 0x55d108 */
}
__attribute__((noinline)) void fn_0055d100(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 0055d100 MOV ESI,dword ptr [ESP + 0x2c] */
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0055d104 MOV EBX,dword ptr [ESP + 0x14] */
    c->eip = 0x55d104u; recomp_jump(c, 0x55d108u); return;
}
__attribute__((noinline)) void fn_0055d108(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0055d108 MOV ECX,ESI */
    {   /* 0055d10a CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d10fu);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x55d10au; recomp_jump(c, 0x55d10fu); return;
}
__attribute__((noinline)) void fn_0055d10f(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0055d10f MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0055d113 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0055d116 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d118u; recomp_jump(c, 0x55d123u); return; }  /* 0055d118 JNE 0x55d123 */
    c->eip = 0x55d118u; recomp_jump(c, 0x55d11au); return;
}
__attribute__((noinline)) void fn_0055d11a(X86 *RECOMP_CTX c) {
    {   /* 0055d11a CMP dword ptr [EBX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x55d11du; recomp_jump(c, 0x55d24bu); return; }  /* 0055d11d JE 0x55d24b */
    c->eip = 0x55d11du; recomp_jump(c, 0x55d123u); return;
}
__attribute__((noinline)) void fn_0055d123(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[3]);  /* 0055d123 MOV EDI,dword ptr [EBX] */
    {   /* 0055d125 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d127u; recomp_jump(c, 0x55d1cbu); return; }  /* 0055d127 JE 0x55d1cb */
    c->eip = 0x55d127u; recomp_jump(c, 0x55d12du); return;
}
__attribute__((noinline)) void fn_0055d12d(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x2cu);  /* 0055d12d LEA ESI,dword ptr [EDI + 0x2c] */
    {   /* 0055d130 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d132u; recomp_jump(c, 0x55d1c0u); return; }  /* 0055d132 JE 0x55d1c0 */
    c->eip = 0x55d132u; recomp_jump(c, 0x55d138u); return;
}
__attribute__((noinline)) void fn_0055d138(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055d138 MOV AL,byte ptr [ESI] */
    {   /* 0055d13a CMP AL,0xff */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d13cu; recomp_jump(c, 0x55d149u); return; }  /* 0055d13c JE 0x55d149 */
    c->eip = 0x55d13cu; recomp_jump(c, 0x55d13eu); return;
}
__attribute__((noinline)) void fn_0055d13e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0055d13e MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0055d142 MOVSX EAX,AL */
    {   /* 0055d145 CMP EAX,ECX */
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
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x55d147u; recomp_jump(c, 0x55d1c0u); return; }  /* 0055d147 JG 0x55d1c0 */
    c->eip = 0x55d147u; recomp_jump(c, 0x55d149u); return;
}
__attribute__((noinline)) void fn_0055d149(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x2u))) & 0xffu);  /* 0055d149 MOV AL,byte ptr [ESI + 0x2] */
    {   /* 0055d14c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d14eu; recomp_jump(c, 0x55d157u); return; }  /* 0055d14e JE 0x55d157 */
    c->eip = 0x55d14eu; recomp_jump(c, 0x55d150u); return;
}
__attribute__((noinline)) void fn_0055d150(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0055d150 MOVSX ECX,AL */
    {   /* 0055d153 CMP ECX,EBP */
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
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x55d155u; recomp_jump(c, 0x55d1c0u); return; }  /* 0055d155 JG 0x55d1c0 */
    c->eip = 0x55d155u; recomp_jump(c, 0x55d157u); return;
}
__attribute__((noinline)) void fn_0055d157(X86 *RECOMP_CTX c) {
    {   /* 0055d157 CMP byte ptr [ESI + 0x1],0xff */
        uint32_t ad_ = (c->r[6] + 0x1u);
        uint32_t a_ = rd8(ad_), b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d15bu; recomp_jump(c, 0x55d16fu); return; }  /* 0055d15b JE 0x55d16f */
    c->eip = 0x55d15bu; recomp_jump(c, 0x55d15du); return;
}
__attribute__((noinline)) void fn_0055d15d(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5064u;  /* 0055d15d MOV ECX,0xad5064 */
    {   /* 0055d162 CALL 0x402a20 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d167u);
        recomp_call(c, 0x402a20u);
    }
    c->eip = 0x55d162u; recomp_jump(c, 0x55d167u); return;
}
__attribute__((noinline)) void fn_0055d167(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[6] + 0x1u)));  /* 0055d167 MOVSX EDX,byte ptr [ESI + 0x1] */
    {   /* 0055d16b CMP EDX,EAX */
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
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x55d16du; recomp_jump(c, 0x55d1c0u); return; }  /* 0055d16d JG 0x55d1c0 */
    c->eip = 0x55d16du; recomp_jump(c, 0x55d16fu); return;
}
__attribute__((noinline)) void fn_0055d16f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x3u))) & 0xffu);  /* 0055d16f MOV AL,byte ptr [ESI + 0x3] */
    {   /* 0055d172 CMP AL,0xff */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d174u; recomp_jump(c, 0x55d18cu); return; }  /* 0055d174 JE 0x55d18c */
    c->eip = 0x55d174u; recomp_jump(c, 0x55d176u); return;
}
__attribute__((noinline)) void fn_0055d176(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0055d176 MOVSX EAX,AL */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0055d179 MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0055d17d FILD dword ptr [ESP + 0x18] */
    {   /* 0055d181 FCOMP float ptr [ESP + 0x38] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x38u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0055d185 FNSTSW AX */
    {   /* 0055d187 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x55d18au; recomp_jump(c, 0x55d1c0u); return; }  /* 0055d18a JP 0x55d1c0 */
    c->eip = 0x55d18au; recomp_jump(c, 0x55d18cu); return;
}
__attribute__((noinline)) void fn_0055d18c(X86 *RECOMP_CTX c) {
    {   /* 0055d18c CMP EDI,dword ptr [ESP + 0x1c] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[4] + 0x1cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d190u; recomp_jump(c, 0x55d1c0u); return; }  /* 0055d190 JE 0x55d1c0 */
    c->eip = 0x55d190u; recomp_jump(c, 0x55d192u); return;
}
__attribute__((noinline)) void fn_0055d192(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x30u));  /* 0055d192 MOV ESI,dword ptr [ESP + 0x30] */
    {   /* 0055d196 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 0055d198 MOV EAX,ESI */
    if (c->eflags_zf) { c->eip = 0x55d19au; recomp_jump(c, 0x55d1abu); return; }  /* 0055d19a JE 0x55d1ab */
    c->eip = 0x55d19au; recomp_jump(c, 0x55d19cu); return;
}
__attribute__((noinline)) void fn_0055d19c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0055d19c LEA ESP,dword ptr [ESP] */
    c->eip = 0x55d19cu; recomp_jump(c, 0x55d1a0u); return;
}
__attribute__((noinline)) void fn_0055d1a0(X86 *RECOMP_CTX c) {
    {   /* 0055d1a0 CMP dword ptr [EAX],EDI */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x55d1a2u; recomp_jump(c, 0x55d1c0u); return; }  /* 0055d1a2 JE 0x55d1c0 */
    c->eip = 0x55d1a2u; recomp_jump(c, 0x55d1a4u); return;
}
__attribute__((noinline)) void fn_0055d1a4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0055d1a4 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0055d1a7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d1a9u; recomp_jump(c, 0x55d1a0u); return; }  /* 0055d1a9 JNE 0x55d1a0 */
    c->eip = 0x55d1a9u; recomp_jump(c, 0x55d1abu); return;
}
__attribute__((noinline)) void fn_0055d1ab(X86 *RECOMP_CTX c) {
    {   /* 0055d1ab CMP dword ptr [EDI + 0x18],-0x1 */
        uint32_t ad_ = (c->r[7] + 0x18u);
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
    if (!c->eflags_zf) { c->eip = 0x55d1afu; recomp_jump(c, 0x55d1b8u); return; }  /* 0055d1af JNE 0x55d1b8 */
    c->eip = 0x55d1afu; recomp_jump(c, 0x55d1b1u); return;
}
__attribute__((noinline)) void fn_0055d1b1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055d1b1 MOV ECX,EDI */
    {   /* 0055d1b3 CALL 0x55ac50 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d1b8u);
        recomp_call(c, 0x55ac50u);
    }
    c->eip = 0x55d1b3u; recomp_jump(c, 0x55d1b8u); return;
}
__attribute__((noinline)) void fn_0055d1b8(X86 *RECOMP_CTX c) {
    {   /* 0055d1b8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055d1b9 MOV ECX,ESI */
    {   /* 0055d1bb CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d1c0u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x55d1bbu; recomp_jump(c, 0x55d1c0u); return;
}
__attribute__((noinline)) void fn_0055d1c0(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0055d1c0 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0055d1c3 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d1c5u; recomp_jump(c, 0x55d123u); return; }  /* 0055d1c5 JNE 0x55d123 */
    c->eip = 0x55d1c5u; recomp_jump(c, 0x55d1cbu); return;
}
__attribute__((noinline)) void fn_0055d1cb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 0055d1cb FLD float ptr [ESP + 0x38] */
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0055d1cf MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 0055d1d3 FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));  /* 0055d1d9 FST float ptr [ESP + 0x38] */
    {   /* 0055d1dd FCOMP float ptr [0xa23ab8] */
        fcom(c, ST(c, 0), (double)rdf32(0xa23ab8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0055d1e3 FNSTSW AX */
    {   /* 0055d1e5 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d1e8u; recomp_jump(c, 0x55d219u); return; }  /* 0055d1e8 JNE 0x55d219 */
    c->eip = 0x55d1e8u; recomp_jump(c, 0x55d1eau); return;
}
__attribute__((noinline)) void fn_0055d1ea(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 0055d1ea MOVSX ECX,BL */
    {   /* 0055d1ed PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d1ee INC EBP */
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
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x0u));  /* 0055d1ef MOV dword ptr [ESP + 0x3c],0x0 */
    {   /* 0055d1f7 CALL 0x476050 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d1fcu);
        recomp_call(c, 0x476050u);
    }
    c->eip = 0x55d1f7u; recomp_jump(c, 0x55d1fcu); return;
}
__attribute__((noinline)) void fn_0055d1fc(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0055d1fc MOVZX EAX,AX */
    {   /* 0055d1ff ADD ESP,0x4 */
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
    {   /* 0055d202 CMP EBP,EAX */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x55d204u; recomp_jump(c, 0x55d219u); return; }  /* 0055d204 JLE 0x55d219 */
    c->eip = 0x55d204u; recomp_jump(c, 0x55d206u); return;
}
__attribute__((noinline)) void fn_0055d206(X86 *RECOMP_CTX c) {
    {   /* 0055d206 SUB EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055d208 INC EBX */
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
    {   /* 0055d209 CMP EBX,0xc */
        uint32_t a_ = c->r[3], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0055d20c MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x55d210u; recomp_jump(c, 0x55d219u); return; }  /* 0055d210 JL 0x55d219 */
    c->eip = 0x55d210u; recomp_jump(c, 0x55d212u); return;
}
__attribute__((noinline)) void fn_0055d212(X86 *RECOMP_CTX c) {
    {   /* 0055d212 SUB EBX,0xc */
        uint32_t a_ = c->r[3], b_ = 0xcu;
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0055d215 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x55d215u; recomp_jump(c, 0x55d219u); return;
}
__attribute__((noinline)) void fn_0055d219(X86 *RECOMP_CTX c) {
    {   /* 0055d219 CMP EBP,dword ptr [ESP + 0x20] */
        uint32_t a_ = c->r[5], b_ = rd32((c->r[4] + 0x20u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d21du; recomp_jump(c, 0x55d243u); return; }  /* 0055d21d JNE 0x55d243 */
    c->eip = 0x55d21du; recomp_jump(c, 0x55d21fu); return;
}
__attribute__((noinline)) void fn_0055d21f(X86 *RECOMP_CTX c) {
    {   /* 0055d21f CMP EBX,dword ptr [ESP + 0x24] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[4] + 0x24u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d223u; recomp_jump(c, 0x55d243u); return; }  /* 0055d223 JNE 0x55d243 */
    c->eip = 0x55d223u; recomp_jump(c, 0x55d225u); return;
}
__attribute__((noinline)) void fn_0055d225(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5064u;  /* 0055d225 MOV ECX,0xad5064 */
    {   /* 0055d22a CALL 0x4029e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d22fu);
        recomp_call(c, 0x4029e0u);
    }
    c->eip = 0x55d22au; recomp_jump(c, 0x55d22fu); return;
}
__attribute__((noinline)) void fn_0055d22f(X86 *RECOMP_CTX c) {
    {   /* 0055d22f CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d234u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x55d22fu; recomp_jump(c, 0x55d234u); return;
}
__attribute__((noinline)) void fn_0055d234(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 0055d234 FLD float ptr [ESP + 0x38] */
    c->r[6] = c->r[0];  /* 0055d238 MOV ESI,EAX */
    {   /* 0055d23a CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d23fu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x55d23au; recomp_jump(c, 0x55d23fu); return;
}
__attribute__((noinline)) void fn_0055d23f(X86 *RECOMP_CTX c) {
    {   /* 0055d23f CMP EAX,ESI */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x55d241u; recomp_jump(c, 0x55d24bu); return; }  /* 0055d241 JGE 0x55d24b */
    c->eip = 0x55d241u; recomp_jump(c, 0x55d243u); return;
}
__attribute__((noinline)) void fn_0055d243(X86 *RECOMP_CTX c) {
    {   /* 0055d243 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d245u; recomp_jump(c, 0x55d100u); return; }  /* 0055d245 JNE 0x55d100 */
    c->eip = 0x55d245u; recomp_jump(c, 0x55d24bu); return;
}
__attribute__((noinline)) void fn_0055d24b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0055d24b MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0055d24f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[0];  /* 0055d251 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x55d253u; recomp_jump(c, 0x55d2bfu); return; }  /* 0055d253 JE 0x55d2bf */
    c->eip = 0x55d253u; recomp_jump(c, 0x55d255u); return;
}
__attribute__((noinline)) void fn_0055d255(X86 *RECOMP_CTX c) {
    {   /* 0055d255 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d255u; recomp_jump(c, 0x55d257u); return;
}
__attribute__((noinline)) void fn_0055d257(X86 *RECOMP_CTX c) {
    {   /* 0055d257 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x55d25au; recomp_jump(c, 0x55d25du); return; }  /* 0055d25a JE 0x55d25d */
    c->eip = 0x55d25au; recomp_jump(c, 0x55d25cu); return;
}
__attribute__((noinline)) void fn_0055d25c(X86 *RECOMP_CTX c) {
    {   /* 0055d25c INC ECX */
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
    c->eip = 0x55d25cu; recomp_jump(c, 0x55d25du); return;
}
__attribute__((noinline)) void fn_0055d25d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0055d25d MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0055d260 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d262u; recomp_jump(c, 0x55d257u); return; }  /* 0055d262 JNE 0x55d257 */
    c->eip = 0x55d262u; recomp_jump(c, 0x55d264u); return;
}
__attribute__((noinline)) void fn_0055d264(X86 *RECOMP_CTX c) {
    {   /* 0055d264 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 0055d266 MOV dword ptr [ESP + 0x30],ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055d26a MOV AL,0x1 */
    if (c->eflags_zf) { c->eip = 0x55d26cu; recomp_jump(c, 0x55d2bfu); return; }  /* 0055d26c JE 0x55d2bf */
    c->eip = 0x55d26cu; recomp_jump(c, 0x55d26eu); return;
}
__attribute__((noinline)) void fn_0055d26e(X86 *RECOMP_CTX c) {
    c->eip = 0x55d26eu; recomp_jump(c, 0x55d274u); return;  /* 0055d26e JMP 0x55d274 */
}
__attribute__((noinline)) void fn_0055d270(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 0055d270 MOV AL,byte ptr [ESP + 0x2c] */
    c->eip = 0x55d270u; recomp_jump(c, 0x55d274u); return;
}
__attribute__((noinline)) void fn_0055d274(X86 *RECOMP_CTX c) {
    {   /* 0055d274 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d276u; recomp_jump(c, 0x55d2bfu); return; }  /* 0055d276 JE 0x55d2bf */
    c->eip = 0x55d276u; recomp_jump(c, 0x55d278u); return;
}
__attribute__((noinline)) void fn_0055d278(X86 *RECOMP_CTX c) {
    {   /* 0055d278 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x0u));  /* 0055d27a MOV byte ptr [ESP + 0x2c],0x0 */
    c->r[5] = c->r[3];  /* 0055d27f MOV EBP,EBX */
    if (c->eflags_zf) { c->eip = 0x55d281u; recomp_jump(c, 0x55d2b1u); return; }  /* 0055d281 JE 0x55d2b1 */
    c->eip = 0x55d281u; recomp_jump(c, 0x55d283u); return;
}
__attribute__((noinline)) void fn_0055d283(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[5]);  /* 0055d283 MOV ESI,dword ptr [EBP] */
    c->r[7] = rd32(c->r[3]);  /* 0055d286 MOV EDI,dword ptr [EBX] */
    c->r[2] = (c->r[6] + 0x2cu);  /* 0055d288 LEA EDX,dword ptr [ESI + 0x2c] */
    {   /* 0055d28b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055d28c MOV ECX,EDI */
    {   /* 0055d28e CALL 0x55b4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d293u);
        recomp_call(c, 0x55b4d0u);
    }
    c->eip = 0x55d28eu; recomp_jump(c, 0x55d293u); return;
}
__attribute__((noinline)) void fn_0055d293(X86 *RECOMP_CTX c) {
    {   /* 0055d293 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x55d296u; recomp_jump(c, 0x55d2aau); return; }  /* 0055d296 JNE 0x55d2aa */
    c->eip = 0x55d296u; recomp_jump(c, 0x55d298u); return;
}
__attribute__((noinline)) void fn_0055d298(X86 *RECOMP_CTX c) {
    {   /* 0055d298 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d29au; recomp_jump(c, 0x55d29eu); return; }  /* 0055d29a JE 0x55d29e */
    c->eip = 0x55d29au; recomp_jump(c, 0x55d29cu); return;
}
__attribute__((noinline)) void fn_0055d29c(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(c->r[6]));  /* 0055d29c MOV dword ptr [EBX],ESI */
    c->eip = 0x55d29cu; recomp_jump(c, 0x55d29eu); return;
}
__attribute__((noinline)) void fn_0055d29e(X86 *RECOMP_CTX c) {
    {   /* 0055d29e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d2a0u; recomp_jump(c, 0x55d2a5u); return; }  /* 0055d2a0 JE 0x55d2a5 */
    c->eip = 0x55d2a0u; recomp_jump(c, 0x55d2a2u); return;
}
__attribute__((noinline)) void fn_0055d2a2(X86 *RECOMP_CTX c) {
    wr32(c->r[5], (uint32_t)(c->r[7]));  /* 0055d2a2 MOV dword ptr [EBP],EDI */
    c->eip = 0x55d2a2u; recomp_jump(c, 0x55d2a5u); return;
}
__attribute__((noinline)) void fn_0055d2a5(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x1u));  /* 0055d2a5 MOV byte ptr [ESP + 0x2c],0x1 */
    c->eip = 0x55d2a5u; recomp_jump(c, 0x55d2aau); return;
}
__attribute__((noinline)) void fn_0055d2aa(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 0055d2aa MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 0055d2ad TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d2afu; recomp_jump(c, 0x55d283u); return; }  /* 0055d2af JNE 0x55d283 */
    c->eip = 0x55d2afu; recomp_jump(c, 0x55d2b1u); return;
}
__attribute__((noinline)) void fn_0055d2b1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0055d2b1 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0055d2b5 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0055d2b8 DEC EAX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0055d2b9 MOV dword ptr [ESP + 0x30],EAX */
    if (!c->eflags_zf) { c->eip = 0x55d2bdu; recomp_jump(c, 0x55d270u); return; }  /* 0055d2bd JNE 0x55d270 */
    c->eip = 0x55d2bdu; recomp_jump(c, 0x55d2bfu); return;
}
__attribute__((noinline)) void fn_0055d2bf(X86 *RECOMP_CTX c) {
    {   /* 0055d2bf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055d2c0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055d2c1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0055d2c2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055d2c3 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0055d2c6 RET 0x10 */
}
__attribute__((noinline)) void fn_0055d2d0(X86 *RECOMP_CTX c) {
    {   /* 0055d2d0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0055d2d1 MOV EBP,ESP */
    {   /* 0055d2d3 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055d2d6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d2d8 PUSH 0x9809f8 */
        uint32_t v_ = 0x9809f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0055d2dd MOV EAX,dword ptr FS:[0x0] */
    {   /* 0055d2e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0055d2e4 MOV dword ptr FS:[0x0],ESP */
    {   /* 0055d2eb SUB ESP,0x18 */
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
    {   /* 0055d2ee PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d2ef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d2f0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055d2f1 MOV ESI,ECX */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0055d2f3 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0055d2f6 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055d2f8 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055d2fa CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d2fcu; recomp_jump(c, 0x55d30bu); return; }  /* 0055d2fc JE 0x55d30b */
    c->eip = 0x55d2fcu; recomp_jump(c, 0x55d2feu); return;
}
__attribute__((noinline)) void fn_0055d2fe(X86 *RECOMP_CTX c) {
    {   /* 0055d2fe PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d300 CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d305u);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x55d300u; recomp_jump(c, 0x55d305u); return;
}
__attribute__((noinline)) void fn_0055d305(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0055d305 MOV dword ptr [ESP + 0x14],EAX */
    c->eip = 0x55d309u; recomp_jump(c, 0x55d30fu); return;  /* 0055d309 JMP 0x55d30f */
}
__attribute__((noinline)) void fn_0055d30b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0055d30b MOV dword ptr [ESP + 0x14],EDI */
    c->eip = 0x55d30bu; recomp_jump(c, 0x55d30fu); return;
}
__attribute__((noinline)) void fn_0055d30f(X86 *RECOMP_CTX c) {
    {   /* 0055d30f CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x55d311u; recomp_jump(c, 0x55d41du); return; }  /* 0055d311 JE 0x55d41d */
    c->eip = 0x55d311u; recomp_jump(c, 0x55d317u); return;
}
__attribute__((noinline)) void fn_0055d317(X86 *RECOMP_CTX c) {
    {   /* 0055d317 CMP dword ptr [ESI + 0x4],EDI */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x55d31au; recomp_jump(c, 0x55d324u); return; }  /* 0055d31a JNE 0x55d324 */
    c->eip = 0x55d31au; recomp_jump(c, 0x55d31cu); return;
}
__attribute__((noinline)) void fn_0055d31c(X86 *RECOMP_CTX c) {
    {   /* 0055d31c CMP dword ptr [ESI],EDI */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x55d31eu; recomp_jump(c, 0x55d41du); return; }  /* 0055d31e JE 0x55d41d */
    c->eip = 0x55d31eu; recomp_jump(c, 0x55d324u); return;
}
__attribute__((noinline)) void fn_0055d324(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0055d324 MOV EAX,dword ptr [ESI] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0055d326 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0055d32a CMP dword ptr [EBP + 0x8],EDI */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    if (c->eflags_zf) { c->eip = 0x55d32du; recomp_jump(c, 0x55d341u); return; }  /* 0055d32d JE 0x55d341 */
    c->eip = 0x55d32du; recomp_jump(c, 0x55d32fu); return;
}
__attribute__((noinline)) void fn_0055d32f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0055d32f MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0055d333 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0055d334 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0055d338 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d339 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d33eu);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x55d339u; recomp_jump(c, 0x55d33eu); return;
}
__attribute__((noinline)) void fn_0055d33e(X86 *RECOMP_CTX c) {
    {   /* 0055d33e ADD ESP,0x8 */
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
    c->eip = 0x55d33eu; recomp_jump(c, 0x55d341u); return;
}
__attribute__((noinline)) void fn_0055d341(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0055d341 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0055d345 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d346 PUSH 0xab0394 */
        uint32_t v_ = 0xab0394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d34b PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d350 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d351 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d352 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d357u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x55d352u; recomp_jump(c, 0x55d357u); return;
}
__attribute__((noinline)) void fn_0055d357(X86 *RECOMP_CTX c) {
    {   /* 0055d357 ADD ESP,0x4 */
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
    {   /* 0055d35a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d35b CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x55d360u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x55d35bu; recomp_jump(c, 0x55d360u); return;
}
__attribute__((noinline)) void fn_0055d360(X86 *RECOMP_CTX c) {
    {   /* 0055d360 ADD ESP,0x14 */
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
    {   /* 0055d363 CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x55d365u; recomp_jump(c, 0x55d40eu); return; }  /* 0055d365 JNE 0x55d40e */
    c->eip = 0x55d365u; recomp_jump(c, 0x55d36bu); return;
}
__attribute__((noinline)) void fn_0055d36b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0055d36b MOV dword ptr [ESP + 0x18],EDI */
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[7]));  /* 0055d36f MOV word ptr [ESP + 0x1c],DI */
    wr16((c->r[4] + 0x1eu), (uint16_t)((uint16_t)c->r[7]));  /* 0055d374 MOV word ptr [ESP + 0x1e],DI */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0055d379 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0055d37c CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0055d37e MOV dword ptr [ESP + 0x2c],EDI */
    if (c->eflags_zf) { c->eip = 0x55d382u; recomp_jump(c, 0x55d390u); return; }  /* 0055d382 JE 0x55d390 */
    c->eip = 0x55d382u; recomp_jump(c, 0x55d384u); return;
}
__attribute__((noinline)) void fn_0055d384(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0055d384 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[4] + 0x18u);  /* 0055d386 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0055d38a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d38b CALL dword ptr [EDX + 0x74] */
        uint32_t t_ = rd32((c->r[2] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x55d38eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55d38bu; recomp_jump(c, 0x55d38eu); return;
}
__attribute__((noinline)) void fn_0055d38e(X86 *RECOMP_CTX c) {
    c->eip = 0x55d38eu; recomp_jump(c, 0x55d39fu); return;  /* 0055d38e JMP 0x55d39f */
}
__attribute__((noinline)) void fn_0055d390(X86 *RECOMP_CTX c) {
    {   /* 0055d390 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d391 PUSH 0xa23b00 */
        uint32_t v_ = 0xa23b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0055d396 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0055d39a CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d39fu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x55d39au; recomp_jump(c, 0x55d39fu); return;
}
__attribute__((noinline)) void fn_0055d39f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0055d39f MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0055d3a3 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0055d3a7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d3a8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d3a9 PUSH 0xa23ad8 */
        uint32_t v_ = 0xa23ad8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d3ae CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d3b3u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55d3aeu; recomp_jump(c, 0x55d3b3u); return;
}
__attribute__((noinline)) void fn_0055d3b3(X86 *RECOMP_CTX c) {
    {   /* 0055d3b3 ADD ESP,0xc */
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
    {   /* 0055d3b6 CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d3b8u; recomp_jump(c, 0x55d3cbu); return; }  /* 0055d3b8 JE 0x55d3cb */
    c->eip = 0x55d3b8u; recomp_jump(c, 0x55d3bau); return;
}
__attribute__((noinline)) void fn_0055d3ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0055d3ba MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0055d3be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0055d3bf MOV ECX,EBX */
    {   /* 0055d3c1 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d3c6u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x55d3c1u; recomp_jump(c, 0x55d3c6u); return;
}
__attribute__((noinline)) void fn_0055d3c6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 0055d3c6 MOV ESI,dword ptr [EBX + 0x4] */
    c->eip = 0x55d3c9u; recomp_jump(c, 0x55d3e9u); return;  /* 0055d3c9 JMP 0x55d3e9 */
}
__attribute__((noinline)) void fn_0055d3cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055d3cb MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0055d3ce CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x55d3d0u; recomp_jump(c, 0x55d3e7u); return; }  /* 0055d3d0 JE 0x55d3e7 */
    c->eip = 0x55d3d0u; recomp_jump(c, 0x55d3d2u); return;
}
__attribute__((noinline)) void fn_0055d3d2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0055d3d2 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0055d3d5 MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32(c->r[0]);  /* 0055d3d8 MOV EDX,dword ptr [EAX] */
    {   /* 0055d3da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0055d3db MOV dword ptr [ESI],EDX */
    {   /* 0055d3dd CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d3e2u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x55d3ddu; recomp_jump(c, 0x55d3e2u); return;
}
__attribute__((noinline)) void fn_0055d3e2(X86 *RECOMP_CTX c) {
    {   /* 0055d3e2 ADD ESP,0x4 */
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
    c->eip = 0x55d3e5u; recomp_jump(c, 0x55d3e9u); return;  /* 0055d3e5 JMP 0x55d3e9 */
}
__attribute__((noinline)) void fn_0055d3e7(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0055d3e7 MOV dword ptr [ESI],EDI */
    c->eip = 0x55d3e7u; recomp_jump(c, 0x55d3e9u); return;
}
__attribute__((noinline)) void fn_0055d3e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0055d3e9 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0055d3ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(0xffffffffu));  /* 0055d3ee MOV dword ptr [ESP + 0x30],0xffffffff */
    {   /* 0055d3f6 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d3fbu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x55d3f6u; recomp_jump(c, 0x55d3fbu); return;
}
__attribute__((noinline)) void fn_0055d3fb(X86 *RECOMP_CTX c) {
    {   /* 0055d3fb ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0055d3fe MOV dword ptr [ESP + 0x18],EDI */
    wr16((c->r[4] + 0x1eu), (uint16_t)((uint16_t)c->r[7]));  /* 0055d402 MOV word ptr [ESP + 0x1e],DI */
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[7]));  /* 0055d407 MOV word ptr [ESP + 0x1c],DI */
    c->eip = 0x55d40cu; recomp_jump(c, 0x55d415u); return;  /* 0055d40c JMP 0x55d415 */
}
__attribute__((noinline)) void fn_0055d40e(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0055d40e MOV dword ptr [ESI],EAX */
    c->r[3] = c->r[6];  /* 0055d410 MOV EBX,ESI */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0055d412 MOV ESI,dword ptr [ESI + 0x4] */
    c->eip = 0x55d412u; recomp_jump(c, 0x55d415u); return;
}
__attribute__((noinline)) void fn_0055d415(X86 *RECOMP_CTX c) {
    {   /* 0055d415 CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x55d417u; recomp_jump(c, 0x55d317u); return; }  /* 0055d417 JNE 0x55d317 */
    c->eip = 0x55d417u; recomp_jump(c, 0x55d41du); return;
}
__attribute__((noinline)) void fn_0055d41d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0055d41d MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0055d421 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055d422 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0055d423 MOV dword ptr FS:[0x0],ECX */
    {   /* 0055d42a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0055d42b MOV ESP,EBP */
    {   /* 0055d42d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d42e RET 0x4 */
}
__attribute__((noinline)) void fn_0055d440(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0055d440 MOV EAX,ECX */
    {   /* 0055d442 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[0], (uint8_t)(0x3u));  /* 0055d444 MOV byte ptr [EAX],0x3 */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0055d447 MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0055d44a MOV dword ptr [EAX + 0x8],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d44d RET */
}
__attribute__((noinline)) void fn_0055d450(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0055d450 MOV EAX,ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0055d452 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0055d456 MOV DL,byte ptr [ECX] */
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[2]));  /* 0055d458 MOV byte ptr [EAX],DL */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0055d45a MOV EDX,dword ptr [ECX + 0x8] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0055d45d MOV dword ptr [EAX + 0x4],EDX */
    c->r[2] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[0]));  /* 0055d460 MOVSX EDX,byte ptr [EAX] */
    {   /* 0055d463 CMP EDX,0x5 */
        uint32_t a_ = c->r[2], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x55d466u; recomp_jump(c, 0x55d498u); return; }  /* 0055d466 JA 0x55d498 */
    c->eip = 0x55d466u; recomp_jump(c, 0x55d468u); return;
}
__attribute__((noinline)) void fn_0055d468(X86 *RECOMP_CTX c) {
    {   /* 0055d468 JMP dword ptr [EDX*0x4 + 0x55d49c] */
        uint32_t t_ = rd32((c->r[2] * 4u + 0x55d49cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0055d46f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0055d46f MOV ECX,dword ptr [ECX + 0x4] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0055d472 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0055d475 MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d47c RET 0x4 */
}
__attribute__((noinline)) void fn_0055d47f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0055d47f MOV ECX,dword ptr [ECX + 0x4] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0055d482 MOV dword ptr [EAX + 0x8],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d485 RET 0x4 */
}
__attribute__((noinline)) void fn_0055d488(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0055d488 MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0055d48b MOV dword ptr [EAX + 0x8],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d48e RET 0x4 */
}
__attribute__((noinline)) void fn_0055d491(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(0x0u));  /* 0055d491 MOV dword ptr [EAX + 0x8],0x0 */
    c->eip = 0x55d491u; recomp_jump(c, 0x55d498u); return;
}
__attribute__((noinline)) void fn_0055d498(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d498 RET 0x4 */
}
__attribute__((noinline)) void fn_0055d4c0(X86 *RECOMP_CTX c) {
    {   /* 0055d4c0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[1], (uint8_t)(0xffu));  /* 0055d4c2 MOV byte ptr [ECX],0xff */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0055d4c5 MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0055d4c8 MOV dword ptr [ECX + 0x8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d4cb RET */
}
__attribute__((noinline)) void fn_0055d4d0(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[1]));  /* 0055d4d0 MOVSX EAX,byte ptr [ECX] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d4d3 RET */
}
__attribute__((noinline)) void fn_0055d4e0(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[1]));  /* 0055d4e0 MOVSX EDX,byte ptr [ECX] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055d4e3 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0055d4e7 CMP EAX,EDX */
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
    if (c->eflags_zf) { c->eip = 0x55d4e9u; recomp_jump(c, 0x55d50eu); return; }  /* 0055d4e9 JE 0x55d50e */
    c->eip = 0x55d4e9u; recomp_jump(c, 0x55d4ebu); return;
}
__attribute__((noinline)) void fn_0055d4eb(X86 *RECOMP_CTX c) {
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[0]));  /* 0055d4eb MOV byte ptr [ECX],AL */
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0055d4ed MOVSX EAX,AL */
    {   /* 0055d4f0 CMP EAX,0x5 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x55d4f3u; recomp_jump(c, 0x55d50eu); return; }  /* 0055d4f3 JA 0x55d50e */
    c->eip = 0x55d4f3u; recomp_jump(c, 0x55d4f5u); return;
}
__attribute__((noinline)) void fn_0055d4f5(X86 *RECOMP_CTX c) {
    {   /* 0055d4f5 JMP dword ptr [EAX*0x4 + 0x55d514] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x55d514u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0055d4fc(X86 *RECOMP_CTX c) {
    {   /* 0055d4fc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0055d4fe MOV dword ptr [ECX + 0x8],EAX */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0055d501 MOV dword ptr [ECX + 0x4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d504 RET 0x4 */
}
__attribute__((noinline)) void fn_0055d507(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x8u), (uint32_t)(0x0u));  /* 0055d507 MOV dword ptr [ECX + 0x8],0x0 */
    c->eip = 0x55d507u; recomp_jump(c, 0x55d50eu); return;
}
__attribute__((noinline)) void fn_0055d50e(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d50e RET 0x4 */
}
__attribute__((noinline)) void fn_0055d530(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0055d530 MOV AL,byte ptr [ECX] */
    {   /* 0055d532 CMP AL,0xff */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d534u; recomp_jump(c, 0x55d53eu); return; }  /* 0055d534 JE 0x55d53e */
    c->eip = 0x55d534u; recomp_jump(c, 0x55d536u); return;
}
__attribute__((noinline)) void fn_0055d536(X86 *RECOMP_CTX c) {
    {   /* 0055d536 CMP AL,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x55d538u; recomp_jump(c, 0x55d53eu); return; }  /* 0055d538 JE 0x55d53e */
    c->eip = 0x55d538u; recomp_jump(c, 0x55d53au); return;
}
__attribute__((noinline)) void fn_0055d53a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0055d53a MOV EAX,dword ptr [ECX + 0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d53d RET */
}
__attribute__((noinline)) void fn_0055d53e(X86 *RECOMP_CTX c) {
    {   /* 0055d53e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d540 RET */
}
__attribute__((noinline)) void fn_0055d550(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0055d550 MOV AL,byte ptr [ECX] */
    {   /* 0055d552 CMP AL,0xff */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d554u; recomp_jump(c, 0x55d561u); return; }  /* 0055d554 JE 0x55d561 */
    c->eip = 0x55d554u; recomp_jump(c, 0x55d556u); return;
}
__attribute__((noinline)) void fn_0055d556(X86 *RECOMP_CTX c) {
    {   /* 0055d556 CMP AL,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x55d558u; recomp_jump(c, 0x55d561u); return; }  /* 0055d558 JE 0x55d561 */
    c->eip = 0x55d558u; recomp_jump(c, 0x55d55au); return;
}
__attribute__((noinline)) void fn_0055d55a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055d55a MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0055d55e MOV dword ptr [ECX + 0x4],EAX */
    c->eip = 0x55d55eu; recomp_jump(c, 0x55d561u); return;
}
__attribute__((noinline)) void fn_0055d561(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d561 RET 0x4 */
}
__attribute__((noinline)) void fn_0055d570(X86 *RECOMP_CTX c) {
    {   /* 0055d570 CMP byte ptr [ECX],0x0 */
        uint32_t ad_ = c->r[1];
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
    if (!c->eflags_zf) { c->eip = 0x55d573u; recomp_jump(c, 0x55d579u); return; }  /* 0055d573 JNE 0x55d579 */
    c->eip = 0x55d573u; recomp_jump(c, 0x55d575u); return;
}
__attribute__((noinline)) void fn_0055d575(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0055d575 MOV EAX,dword ptr [ECX + 0x8] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d578 RET */
}
__attribute__((noinline)) void fn_0055d579(X86 *RECOMP_CTX c) {
    {   /* 0055d579 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d57b RET */
}
__attribute__((noinline)) void fn_0055d580(X86 *RECOMP_CTX c) {
    {   /* 0055d580 CMP byte ptr [ECX],0x0 */
        uint32_t ad_ = c->r[1];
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
    if (!c->eflags_zf) { c->eip = 0x55d583u; recomp_jump(c, 0x55d58cu); return; }  /* 0055d583 JNE 0x55d58c */
    c->eip = 0x55d583u; recomp_jump(c, 0x55d585u); return;
}
__attribute__((noinline)) void fn_0055d585(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055d585 MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0055d589 MOV dword ptr [ECX + 0x8],EAX */
    c->eip = 0x55d589u; recomp_jump(c, 0x55d58cu); return;
}
__attribute__((noinline)) void fn_0055d58c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d58c RET 0x4 */
}
__attribute__((noinline)) void fn_0055d590(X86 *RECOMP_CTX c) {
    {   /* 0055d590 CMP byte ptr [ECX],0x1 */
        uint32_t ad_ = c->r[1];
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
    if (!c->eflags_zf) { c->eip = 0x55d593u; recomp_jump(c, 0x55d599u); return; }  /* 0055d593 JNE 0x55d599 */
    c->eip = 0x55d593u; recomp_jump(c, 0x55d595u); return;
}
__attribute__((noinline)) void fn_0055d595(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0055d595 MOV EAX,dword ptr [ECX + 0x8] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d598 RET */
}
__attribute__((noinline)) void fn_0055d599(X86 *RECOMP_CTX c) {
    {   /* 0055d599 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d59b RET */
}
__attribute__((noinline)) void fn_0055d5a0(X86 *RECOMP_CTX c) {
    {   /* 0055d5a0 CMP byte ptr [ECX],0x1 */
        uint32_t ad_ = c->r[1];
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
    if (!c->eflags_zf) { c->eip = 0x55d5a3u; recomp_jump(c, 0x55d5acu); return; }  /* 0055d5a3 JNE 0x55d5ac */
    c->eip = 0x55d5a3u; recomp_jump(c, 0x55d5a5u); return;
}
__attribute__((noinline)) void fn_0055d5a5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055d5a5 MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0055d5a9 MOV dword ptr [ECX + 0x8],EAX */
    c->eip = 0x55d5a9u; recomp_jump(c, 0x55d5acu); return;
}
__attribute__((noinline)) void fn_0055d5ac(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d5ac RET 0x4 */
}
__attribute__((noinline)) void fn_0055d5b0(X86 *RECOMP_CTX c) {
    {   /* 0055d5b0 CMP byte ptr [ECX],0x4 */
        uint32_t ad_ = c->r[1];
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
    if (!c->eflags_zf) { c->eip = 0x55d5b3u; recomp_jump(c, 0x55d5b9u); return; }  /* 0055d5b3 JNE 0x55d5b9 */
    c->eip = 0x55d5b3u; recomp_jump(c, 0x55d5b5u); return;
}
__attribute__((noinline)) void fn_0055d5b5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0055d5b5 MOV EAX,dword ptr [ECX + 0x8] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d5b8 RET */
}
__attribute__((noinline)) void fn_0055d5b9(X86 *RECOMP_CTX c) {
    {   /* 0055d5b9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d5bb RET */
}
__attribute__((noinline)) void fn_0055d5c0(X86 *RECOMP_CTX c) {
    {   /* 0055d5c0 CMP byte ptr [ECX],0x5 */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd8(ad_), b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d5c3u; recomp_jump(c, 0x55d5c9u); return; }  /* 0055d5c3 JNE 0x55d5c9 */
    c->eip = 0x55d5c3u; recomp_jump(c, 0x55d5c5u); return;
}
__attribute__((noinline)) void fn_0055d5c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0055d5c5 MOV EAX,dword ptr [ECX + 0x8] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d5c8 RET */
}
__attribute__((noinline)) void fn_0055d5c9(X86 *RECOMP_CTX c) {
    {   /* 0055d5c9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d5cb RET */
}
__attribute__((noinline)) void fn_0055d5d0(X86 *RECOMP_CTX c) {
    {   /* 0055d5d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0055d5d1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0055d5d5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055d5d7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0055d5d8 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x55d5dau; recomp_jump(c, 0x55d6b5u); return; }  /* 0055d5da JE 0x55d6b5 */
    c->eip = 0x55d5dau; recomp_jump(c, 0x55d5e0u); return;
}
__attribute__((noinline)) void fn_0055d5e0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 0055d5e0 MOV AL,byte ptr [ESP + 0x10] */
    {   /* 0055d5e4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d5e6u; recomp_jump(c, 0x55d5f1u); return; }  /* 0055d5e6 JNE 0x55d5f1 */
    c->eip = 0x55d5e6u; recomp_jump(c, 0x55d5e8u); return;
}
__attribute__((noinline)) void fn_0055d5e8(X86 *RECOMP_CTX c) {
    {   /* 0055d5e8 CMP byte ptr [ESI],0xff */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd8(ad_), b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d5ebu; recomp_jump(c, 0x55d6b5u); return; }  /* 0055d5eb JE 0x55d6b5 */
    c->eip = 0x55d5ebu; recomp_jump(c, 0x55d5f1u); return;
}
__attribute__((noinline)) void fn_0055d5f1(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[6]));  /* 0055d5f1 MOVSX EAX,byte ptr [ESI] */
    {   /* 0055d5f4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055d5f5 MOV ECX,EDI */
    {   /* 0055d5f7 CALL 0x55d4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d5fcu);
        recomp_call(c, 0x55d4e0u);
    }
    c->eip = 0x55d5f7u; recomp_jump(c, 0x55d5fcu); return;
}
__attribute__((noinline)) void fn_0055d5fc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0055d5fc MOV CL,byte ptr [EDI] */
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[1]);  /* 0055d5fe MOVSX EAX,CL */
    {   /* 0055d601 CMP EAX,0x5 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x55d604u; recomp_jump(c, 0x55d6b5u); return; }  /* 0055d604 JA 0x55d6b5 */
    c->eip = 0x55d604u; recomp_jump(c, 0x55d60au); return;
}
__attribute__((noinline)) void fn_0055d60a(X86 *RECOMP_CTX c) {
    {   /* 0055d60a JMP dword ptr [EAX*0x4 + 0x55d6bc] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x55d6bcu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0055d611(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0055d611 MOV ECX,ESI */
    {   /* 0055d613 CALL 0x55d530 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d618u);
        recomp_call(c, 0x55d530u);
    }
    c->eip = 0x55d613u; recomp_jump(c, 0x55d618u); return;
}
__attribute__((noinline)) void fn_0055d618(X86 *RECOMP_CTX c) {
    {   /* 0055d618 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055d619 MOV ECX,EDI */
    {   /* 0055d61b CALL 0x55d550 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d620u);
        recomp_call(c, 0x55d550u);
    }
    c->eip = 0x55d61bu; recomp_jump(c, 0x55d620u); return;
}
__attribute__((noinline)) void fn_0055d620(X86 *RECOMP_CTX c) {
    {   /* 0055d620 CMP byte ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x55d623u; recomp_jump(c, 0x55d62au); return; }  /* 0055d623 JNE 0x55d62a */
    c->eip = 0x55d623u; recomp_jump(c, 0x55d625u); return;
}
__attribute__((noinline)) void fn_0055d625(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0055d625 MOV ESI,dword ptr [ESI + 0x8] */
    c->eip = 0x55d628u; recomp_jump(c, 0x55d62cu); return;  /* 0055d628 JMP 0x55d62c */
}
__attribute__((noinline)) void fn_0055d62a(X86 *RECOMP_CTX c) {
    {   /* 0055d62a XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d62au; recomp_jump(c, 0x55d62cu); return;
}
__attribute__((noinline)) void fn_0055d62c(X86 *RECOMP_CTX c) {
    {   /* 0055d62c CMP byte ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (!c->eflags_zf) { c->eip = 0x55d62fu; recomp_jump(c, 0x55d6b5u); return; }  /* 0055d62f JNE 0x55d6b5 */
    c->eip = 0x55d62fu; recomp_jump(c, 0x55d635u); return;
}
__attribute__((noinline)) void fn_0055d635(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[6]));  /* 0055d635 MOV dword ptr [EDI + 0x8],ESI */
    {   /* 0055d638 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055d639 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0055d63a RET 0x8 */
}
__attribute__((noinline)) void fn_0055d63d(X86 *RECOMP_CTX c) {
    {   /* 0055d63d CMP byte ptr [ESI],0x1 */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x55d640u; recomp_jump(c, 0x55d647u); return; }  /* 0055d640 JNE 0x55d647 */
    c->eip = 0x55d640u; recomp_jump(c, 0x55d642u); return;
}
__attribute__((noinline)) void fn_0055d642(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0055d642 MOV ESI,dword ptr [ESI + 0x8] */
    c->eip = 0x55d645u; recomp_jump(c, 0x55d649u); return;  /* 0055d645 JMP 0x55d649 */
}
__attribute__((noinline)) void fn_0055d647(X86 *RECOMP_CTX c) {
    {   /* 0055d647 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d647u; recomp_jump(c, 0x55d649u); return;
}
__attribute__((noinline)) void fn_0055d649(X86 *RECOMP_CTX c) {
    {   /* 0055d649 CMP CL,0x1 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d64cu; recomp_jump(c, 0x55d6b5u); return; }  /* 0055d64c JNE 0x55d6b5 */
    c->eip = 0x55d64cu; recomp_jump(c, 0x55d64eu); return;
}
__attribute__((noinline)) void fn_0055d64e(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[6]));  /* 0055d64e MOV dword ptr [EDI + 0x8],ESI */
    {   /* 0055d651 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055d652 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0055d653 RET 0x8 */
}
__attribute__((noinline)) void fn_0055d656(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0055d656 MOV ECX,ESI */
    {   /* 0055d658 CALL 0x55d530 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d65du);
        recomp_call(c, 0x55d530u);
    }
    c->eip = 0x55d658u; recomp_jump(c, 0x55d65du); return;
}
__attribute__((noinline)) void fn_0055d65d(X86 *RECOMP_CTX c) {
    {   /* 0055d65d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055d65e MOV ECX,EDI */
    {   /* 0055d660 CALL 0x55d550 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d665u);
        recomp_call(c, 0x55d550u);
    }
    c->eip = 0x55d660u; recomp_jump(c, 0x55d665u); return;
}
__attribute__((noinline)) void fn_0055d665(X86 *RECOMP_CTX c) {
    {   /* 0055d665 CMP byte ptr [ESI],0x4 */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x55d668u; recomp_jump(c, 0x55d66fu); return; }  /* 0055d668 JNE 0x55d66f */
    c->eip = 0x55d668u; recomp_jump(c, 0x55d66au); return;
}
__attribute__((noinline)) void fn_0055d66a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0055d66a MOV ESI,dword ptr [ESI + 0x8] */
    c->eip = 0x55d66du; recomp_jump(c, 0x55d671u); return;  /* 0055d66d JMP 0x55d671 */
}
__attribute__((noinline)) void fn_0055d66f(X86 *RECOMP_CTX c) {
    {   /* 0055d66f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d66fu; recomp_jump(c, 0x55d671u); return;
}
__attribute__((noinline)) void fn_0055d671(X86 *RECOMP_CTX c) {
    {   /* 0055d671 CMP byte ptr [EDI],0x4 */
        uint32_t ad_ = c->r[7];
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
    if (!c->eflags_zf) { c->eip = 0x55d674u; recomp_jump(c, 0x55d6b5u); return; }  /* 0055d674 JNE 0x55d6b5 */
    c->eip = 0x55d674u; recomp_jump(c, 0x55d676u); return;
}
__attribute__((noinline)) void fn_0055d676(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[6]));  /* 0055d676 MOV dword ptr [EDI + 0x8],ESI */
    {   /* 0055d679 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055d67a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0055d67b RET 0x8 */
}
__attribute__((noinline)) void fn_0055d67e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0055d67e MOV ECX,ESI */
    {   /* 0055d680 CALL 0x55d530 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d685u);
        recomp_call(c, 0x55d530u);
    }
    c->eip = 0x55d680u; recomp_jump(c, 0x55d685u); return;
}
__attribute__((noinline)) void fn_0055d685(X86 *RECOMP_CTX c) {
    {   /* 0055d685 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055d686 MOV ECX,EDI */
    {   /* 0055d688 CALL 0x55d550 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d68du);
        recomp_call(c, 0x55d550u);
    }
    c->eip = 0x55d688u; recomp_jump(c, 0x55d68du); return;
}
__attribute__((noinline)) void fn_0055d68d(X86 *RECOMP_CTX c) {
    {   /* 0055d68d CMP byte ptr [ESI],0x5 */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd8(ad_), b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d690u; recomp_jump(c, 0x55d697u); return; }  /* 0055d690 JNE 0x55d697 */
    c->eip = 0x55d690u; recomp_jump(c, 0x55d692u); return;
}
__attribute__((noinline)) void fn_0055d692(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0055d692 MOV ESI,dword ptr [ESI + 0x8] */
    c->eip = 0x55d695u; recomp_jump(c, 0x55d699u); return;  /* 0055d695 JMP 0x55d699 */
}
__attribute__((noinline)) void fn_0055d697(X86 *RECOMP_CTX c) {
    {   /* 0055d697 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d697u; recomp_jump(c, 0x55d699u); return;
}
__attribute__((noinline)) void fn_0055d699(X86 *RECOMP_CTX c) {
    {   /* 0055d699 CMP byte ptr [EDI],0x5 */
        uint32_t ad_ = c->r[7];
        uint32_t a_ = rd8(ad_), b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d69cu; recomp_jump(c, 0x55d6b5u); return; }  /* 0055d69c JNE 0x55d6b5 */
    c->eip = 0x55d69cu; recomp_jump(c, 0x55d69eu); return;
}
__attribute__((noinline)) void fn_0055d69e(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[6]));  /* 0055d69e MOV dword ptr [EDI + 0x8],ESI */
    {   /* 0055d6a1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055d6a2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0055d6a3 RET 0x8 */
}
__attribute__((noinline)) void fn_0055d6a6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0055d6a6 MOV ECX,ESI */
    {   /* 0055d6a8 CALL 0x55d530 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d6adu);
        recomp_call(c, 0x55d530u);
    }
    c->eip = 0x55d6a8u; recomp_jump(c, 0x55d6adu); return;
}
__attribute__((noinline)) void fn_0055d6ad(X86 *RECOMP_CTX c) {
    {   /* 0055d6ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055d6ae MOV ECX,EDI */
    {   /* 0055d6b0 CALL 0x55d550 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d6b5u);
        recomp_call(c, 0x55d550u);
    }
    c->eip = 0x55d6b0u; recomp_jump(c, 0x55d6b5u); return;
}
__attribute__((noinline)) void fn_0055d6b5(X86 *RECOMP_CTX c) {
    {   /* 0055d6b5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055d6b6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0055d6b7 RET 0x8 */
}
__attribute__((noinline)) void fn_0055d6e0(X86 *RECOMP_CTX c) {
    {   /* 0055d6e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d6e1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0055d6e2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0055d6e6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0055d6e8 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x55d6eau; recomp_jump(c, 0x55d6f3u); return; }  /* 0055d6ea JNE 0x55d6f3 */
    c->eip = 0x55d6eau; recomp_jump(c, 0x55d6ecu); return;
}
__attribute__((noinline)) void fn_0055d6ec(X86 *RECOMP_CTX c) {
    {   /* 0055d6ec POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055d6ed MOV AL,0x1 */
    {   /* 0055d6ef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d6f0 RET 0x4 */
}
__attribute__((noinline)) void fn_0055d6f3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055d6f3 MOV CL,byte ptr [ESI] */
    {   /* 0055d6f5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0055d6f6 MOV BL,byte ptr [EDI] */
    {   /* 0055d6f8 CMP CL,BL */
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
    if (c->eflags_zf) { c->eip = 0x55d6fau; recomp_jump(c, 0x55d704u); return; }  /* 0055d6fa JE 0x55d704 */
    c->eip = 0x55d6fau; recomp_jump(c, 0x55d6fcu); return;
}
__attribute__((noinline)) void fn_0055d6fc(X86 *RECOMP_CTX c) {
    {   /* 0055d6fc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055d6fd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055d6fe MOV AL,0x1 */
    {   /* 0055d700 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d701 RET 0x4 */
}
__attribute__((noinline)) void fn_0055d704(X86 *RECOMP_CTX c) {
    {   /* 0055d704 CMP CL,0xff */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d707u; recomp_jump(c, 0x55d713u); return; }  /* 0055d707 JE 0x55d713 */
    c->eip = 0x55d707u; recomp_jump(c, 0x55d709u); return;
}
__attribute__((noinline)) void fn_0055d709(X86 *RECOMP_CTX c) {
    {   /* 0055d709 CMP CL,0x1 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d70cu; recomp_jump(c, 0x55d713u); return; }  /* 0055d70c JE 0x55d713 */
    c->eip = 0x55d70cu; recomp_jump(c, 0x55d70eu); return;
}
__attribute__((noinline)) void fn_0055d70e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0055d70e MOV EDX,dword ptr [ESI + 0x4] */
    c->eip = 0x55d711u; recomp_jump(c, 0x55d715u); return;  /* 0055d711 JMP 0x55d715 */
}
__attribute__((noinline)) void fn_0055d713(X86 *RECOMP_CTX c) {
    {   /* 0055d713 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d713u; recomp_jump(c, 0x55d715u); return;
}
__attribute__((noinline)) void fn_0055d715(X86 *RECOMP_CTX c) {
    {   /* 0055d715 CMP BL,0xff */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d718u; recomp_jump(c, 0x55d724u); return; }  /* 0055d718 JE 0x55d724 */
    c->eip = 0x55d718u; recomp_jump(c, 0x55d71au); return;
}
__attribute__((noinline)) void fn_0055d71a(X86 *RECOMP_CTX c) {
    {   /* 0055d71a CMP BL,0x1 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d71du; recomp_jump(c, 0x55d724u); return; }  /* 0055d71d JE 0x55d724 */
    c->eip = 0x55d71du; recomp_jump(c, 0x55d71fu); return;
}
__attribute__((noinline)) void fn_0055d71f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0055d71f MOV EAX,dword ptr [EDI + 0x4] */
    c->eip = 0x55d722u; recomp_jump(c, 0x55d726u); return;  /* 0055d722 JMP 0x55d726 */
}
__attribute__((noinline)) void fn_0055d724(X86 *RECOMP_CTX c) {
    {   /* 0055d724 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d724u; recomp_jump(c, 0x55d726u); return;
}
__attribute__((noinline)) void fn_0055d726(X86 *RECOMP_CTX c) {
    {   /* 0055d726 CMP EDX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x55d728u; recomp_jump(c, 0x55d6fcu); return; }  /* 0055d728 JNE 0x55d6fc */
    c->eip = 0x55d728u; recomp_jump(c, 0x55d72au); return;
}
__attribute__((noinline)) void fn_0055d72a(X86 *RECOMP_CTX c) {
    {   /* 0055d72a TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d72cu; recomp_jump(c, 0x55d733u); return; }  /* 0055d72c JNE 0x55d733 */
    c->eip = 0x55d72cu; recomp_jump(c, 0x55d72eu); return;
}
__attribute__((noinline)) void fn_0055d72e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0055d72e MOV EDX,dword ptr [ESI + 0x8] */
    c->eip = 0x55d731u; recomp_jump(c, 0x55d735u); return;  /* 0055d731 JMP 0x55d735 */
}
__attribute__((noinline)) void fn_0055d733(X86 *RECOMP_CTX c) {
    {   /* 0055d733 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d733u; recomp_jump(c, 0x55d735u); return;
}
__attribute__((noinline)) void fn_0055d735(X86 *RECOMP_CTX c) {
    {   /* 0055d735 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d737u; recomp_jump(c, 0x55d73eu); return; }  /* 0055d737 JNE 0x55d73e */
    c->eip = 0x55d737u; recomp_jump(c, 0x55d739u); return;
}
__attribute__((noinline)) void fn_0055d739(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0055d739 MOV EAX,dword ptr [EDI + 0x8] */
    c->eip = 0x55d73cu; recomp_jump(c, 0x55d740u); return;  /* 0055d73c JMP 0x55d740 */
}
__attribute__((noinline)) void fn_0055d73e(X86 *RECOMP_CTX c) {
    {   /* 0055d73e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d73eu; recomp_jump(c, 0x55d740u); return;
}
__attribute__((noinline)) void fn_0055d740(X86 *RECOMP_CTX c) {
    {   /* 0055d740 CMP EDX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x55d742u; recomp_jump(c, 0x55d6fcu); return; }  /* 0055d742 JNE 0x55d6fc */
    c->eip = 0x55d742u; recomp_jump(c, 0x55d744u); return;
}
__attribute__((noinline)) void fn_0055d744(X86 *RECOMP_CTX c) {
    {   /* 0055d744 CMP CL,0x1 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d747u; recomp_jump(c, 0x55d74eu); return; }  /* 0055d747 JNE 0x55d74e */
    c->eip = 0x55d747u; recomp_jump(c, 0x55d749u); return;
}
__attribute__((noinline)) void fn_0055d749(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0055d749 MOV EDX,dword ptr [ESI + 0x8] */
    c->eip = 0x55d74cu; recomp_jump(c, 0x55d750u); return;  /* 0055d74c JMP 0x55d750 */
}
__attribute__((noinline)) void fn_0055d74e(X86 *RECOMP_CTX c) {
    {   /* 0055d74e XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d74eu; recomp_jump(c, 0x55d750u); return;
}
__attribute__((noinline)) void fn_0055d750(X86 *RECOMP_CTX c) {
    {   /* 0055d750 CMP BL,0x1 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d753u; recomp_jump(c, 0x55d75au); return; }  /* 0055d753 JNE 0x55d75a */
    c->eip = 0x55d753u; recomp_jump(c, 0x55d755u); return;
}
__attribute__((noinline)) void fn_0055d755(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0055d755 MOV EAX,dword ptr [EDI + 0x8] */
    c->eip = 0x55d758u; recomp_jump(c, 0x55d75cu); return;  /* 0055d758 JMP 0x55d75c */
}
__attribute__((noinline)) void fn_0055d75a(X86 *RECOMP_CTX c) {
    {   /* 0055d75a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d75au; recomp_jump(c, 0x55d75cu); return;
}
__attribute__((noinline)) void fn_0055d75c(X86 *RECOMP_CTX c) {
    {   /* 0055d75c CMP EDX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x55d75eu; recomp_jump(c, 0x55d6fcu); return; }  /* 0055d75e JNE 0x55d6fc */
    c->eip = 0x55d75eu; recomp_jump(c, 0x55d760u); return;
}
__attribute__((noinline)) void fn_0055d760(X86 *RECOMP_CTX c) {
    {   /* 0055d760 CMP CL,0x4 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d763u; recomp_jump(c, 0x55d76au); return; }  /* 0055d763 JNE 0x55d76a */
    c->eip = 0x55d763u; recomp_jump(c, 0x55d765u); return;
}
__attribute__((noinline)) void fn_0055d765(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0055d765 MOV EDX,dword ptr [ESI + 0x8] */
    c->eip = 0x55d768u; recomp_jump(c, 0x55d76cu); return;  /* 0055d768 JMP 0x55d76c */
}
__attribute__((noinline)) void fn_0055d76a(X86 *RECOMP_CTX c) {
    {   /* 0055d76a XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d76au; recomp_jump(c, 0x55d76cu); return;
}
__attribute__((noinline)) void fn_0055d76c(X86 *RECOMP_CTX c) {
    {   /* 0055d76c CMP BL,0x4 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d76fu; recomp_jump(c, 0x55d776u); return; }  /* 0055d76f JNE 0x55d776 */
    c->eip = 0x55d76fu; recomp_jump(c, 0x55d771u); return;
}
__attribute__((noinline)) void fn_0055d771(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0055d771 MOV EAX,dword ptr [EDI + 0x8] */
    c->eip = 0x55d774u; recomp_jump(c, 0x55d778u); return;  /* 0055d774 JMP 0x55d778 */
}
__attribute__((noinline)) void fn_0055d776(X86 *RECOMP_CTX c) {
    {   /* 0055d776 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d776u; recomp_jump(c, 0x55d778u); return;
}
__attribute__((noinline)) void fn_0055d778(X86 *RECOMP_CTX c) {
    {   /* 0055d778 CMP EDX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x55d77au; recomp_jump(c, 0x55d6fcu); return; }  /* 0055d77a JNE 0x55d6fc */
    c->eip = 0x55d77au; recomp_jump(c, 0x55d77cu); return;
}
__attribute__((noinline)) void fn_0055d77c(X86 *RECOMP_CTX c) {
    {   /* 0055d77c CMP CL,0x5 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d77fu; recomp_jump(c, 0x55d786u); return; }  /* 0055d77f JNE 0x55d786 */
    c->eip = 0x55d77fu; recomp_jump(c, 0x55d781u); return;
}
__attribute__((noinline)) void fn_0055d781(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0055d781 MOV ECX,dword ptr [ESI + 0x8] */
    c->eip = 0x55d784u; recomp_jump(c, 0x55d788u); return;  /* 0055d784 JMP 0x55d788 */
}
__attribute__((noinline)) void fn_0055d786(X86 *RECOMP_CTX c) {
    {   /* 0055d786 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d786u; recomp_jump(c, 0x55d788u); return;
}
__attribute__((noinline)) void fn_0055d788(X86 *RECOMP_CTX c) {
    {   /* 0055d788 CMP BL,0x5 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d78bu; recomp_jump(c, 0x55d79bu); return; }  /* 0055d78b JNE 0x55d79b */
    c->eip = 0x55d78bu; recomp_jump(c, 0x55d78du); return;
}
__attribute__((noinline)) void fn_0055d78d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0055d78d MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0055d790 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055d791 CMP ECX,EAX */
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
    {   /* 0055d793 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0055d794 SETNE AL */
    {   /* 0055d797 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d798 RET 0x4 */
}
__attribute__((noinline)) void fn_0055d79b(X86 *RECOMP_CTX c) {
    {   /* 0055d79b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055d79d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055d79e CMP ECX,EAX */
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
    {   /* 0055d7a0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0055d7a1 SETNE AL */
    {   /* 0055d7a4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d7a5 RET 0x4 */
}
__attribute__((noinline)) void fn_0055d7b0(X86 *RECOMP_CTX c) {
    {   /* 0055d7b0 SUB ESP,0xc */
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
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0055d7b3 MOV EDX,dword ptr [ECX + 0x8] */
    {   /* 0055d7b6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 0055d7b8 MOV dword ptr [ESP],EAX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0055d7bb MOV dword ptr [ESP + 0x4],EAX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0055d7bf MOV dword ptr [ESP + 0x8],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0055d7c3 MOV AL,byte ptr [ECX] */
    {   /* 0055d7c5 CMP AL,0x5 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[4], (uint8_t)((uint8_t)c->r[0]));  /* 0055d7c7 MOV byte ptr [ESP],AL */
    if (c->eflags_zf) { c->eip = 0x55d7cau; recomp_jump(c, 0x55d7d3u); return; }  /* 0055d7ca JE 0x55d7d3 */
    c->eip = 0x55d7cau; recomp_jump(c, 0x55d7ccu); return;
}
__attribute__((noinline)) void fn_0055d7cc(X86 *RECOMP_CTX c) {
    {   /* 0055d7cc TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d7ceu; recomp_jump(c, 0x55d7d7u); return; }  /* 0055d7ce JE 0x55d7d7 */
    c->eip = 0x55d7ceu; recomp_jump(c, 0x55d7d0u); return;
}
__attribute__((noinline)) void fn_0055d7d0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[2] + 0xcu));  /* 0055d7d0 MOV EDX,dword ptr [EDX + 0xc] */
    c->eip = 0x55d7d0u; recomp_jump(c, 0x55d7d3u); return;
}
__attribute__((noinline)) void fn_0055d7d3(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 0055d7d3 MOV dword ptr [ESP + 0x4],EDX */
    c->eip = 0x55d7d3u; recomp_jump(c, 0x55d7d7u); return;
}
__attribute__((noinline)) void fn_0055d7d7(X86 *RECOMP_CTX c) {
    {   /* 0055d7d7 CMP AL,0xff */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d7d9u; recomp_jump(c, 0x55d7e4u); return; }  /* 0055d7d9 JE 0x55d7e4 */
    c->eip = 0x55d7d9u; recomp_jump(c, 0x55d7dbu); return;
}
__attribute__((noinline)) void fn_0055d7db(X86 *RECOMP_CTX c) {
    {   /* 0055d7db CMP AL,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x55d7ddu; recomp_jump(c, 0x55d7e4u); return; }  /* 0055d7dd JE 0x55d7e4 */
    c->eip = 0x55d7ddu; recomp_jump(c, 0x55d7dfu); return;
}
__attribute__((noinline)) void fn_0055d7df(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0055d7df MOV ECX,dword ptr [ECX + 0x4] */
    c->eip = 0x55d7e2u; recomp_jump(c, 0x55d7e6u); return;  /* 0055d7e2 JMP 0x55d7e6 */
}
__attribute__((noinline)) void fn_0055d7e4(X86 *RECOMP_CTX c) {
    {   /* 0055d7e4 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d7e4u; recomp_jump(c, 0x55d7e6u); return;
}
__attribute__((noinline)) void fn_0055d7e6(X86 *RECOMP_CTX c) {
    {   /* 0055d7e6 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x4u);  /* 0055d7e8 LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 0055d7ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d7ed PUSH 0x54444c50 */
        uint32_t v_ = 0x54444c50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 0055d7f2 MOV dword ptr [ESP + 0x14],ECX */
    {   /* 0055d7f6 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d7fbu);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x55d7f6u; recomp_jump(c, 0x55d7fbu); return;
}
__attribute__((noinline)) void fn_0055d7fb(X86 *RECOMP_CTX c) {
    {   /* 0055d7fb ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d7fe RET */
}
__attribute__((noinline)) void fn_0055d800(X86 *RECOMP_CTX c) {
    {   /* 0055d800 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d801 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055d802 MOV ESI,ECX */
    {   /* 0055d804 CMP byte ptr [ESI],0x5 */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd8(ad_), b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d807u; recomp_jump(c, 0x55d9beu); return; }  /* 0055d807 JE 0x55d9be */
    c->eip = 0x55d807u; recomp_jump(c, 0x55d80du); return;
}
__attribute__((noinline)) void fn_0055d80d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0055d80d MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0055d810 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0055d811 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0055d815 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055d817 MOV ECX,EDI */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0055d819 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0055d81d CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d822u);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x55d81du; recomp_jump(c, 0x55d822u); return;
}
__attribute__((noinline)) void fn_0055d822(X86 *RECOMP_CTX c) {
    {   /* 0055d822 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0055d823 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0055d827 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d828 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d82du);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x55d828u; recomp_jump(c, 0x55d82du); return;
}
__attribute__((noinline)) void fn_0055d82d(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[6]));  /* 0055d82d MOVSX EAX,byte ptr [ESI] */
    {   /* 0055d830 ADD ESP,0x8 */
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
    {   /* 0055d833 SUB EAX,0x0 */
        uint32_t a_ = c->r[0], b_ = 0x0u;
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
    if (c->eflags_zf) { c->eip = 0x55d836u; recomp_jump(c, 0x55d942u); return; }  /* 0055d836 JE 0x55d942 */
    c->eip = 0x55d836u; recomp_jump(c, 0x55d83cu); return;
}
__attribute__((noinline)) void fn_0055d83c(X86 *RECOMP_CTX c) {
    {   /* 0055d83c DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x55d83du; recomp_jump(c, 0x55d8bbu); return; }  /* 0055d83d JE 0x55d8bb */
    c->eip = 0x55d83du; recomp_jump(c, 0x55d83fu); return;
}
__attribute__((noinline)) void fn_0055d83f(X86 *RECOMP_CTX c) {
    {   /* 0055d83f SUB EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    if (!c->eflags_zf) { c->eip = 0x55d842u; recomp_jump(c, 0x55d9bdu); return; }  /* 0055d842 JNE 0x55d9bd */
    c->eip = 0x55d842u; recomp_jump(c, 0x55d848u); return;
}
__attribute__((noinline)) void fn_0055d848(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0055d848 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 0055d84c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d84d CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d852u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x55d84du; recomp_jump(c, 0x55d852u); return;
}
__attribute__((noinline)) void fn_0055d852(X86 *RECOMP_CTX c) {
    {   /* 0055d852 ADD ESP,0x4 */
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
    {   /* 0055d855 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d857u; recomp_jump(c, 0x55d86bu); return; }  /* 0055d857 JE 0x55d86b */
    c->eip = 0x55d857u; recomp_jump(c, 0x55d859u); return;
}
__attribute__((noinline)) void fn_0055d859(X86 *RECOMP_CTX c) {
    {   /* 0055d859 CMP byte ptr [ESI],0x4 */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x55d85cu; recomp_jump(c, 0x55d9bdu); return; }  /* 0055d85c JNE 0x55d9bd */
    c->eip = 0x55d85cu; recomp_jump(c, 0x55d862u); return;
}
__attribute__((noinline)) void fn_0055d862(X86 *RECOMP_CTX c) {
    {   /* 0055d862 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0055d863 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0055d866 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055d867 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d868 RET 0x4 */
}
__attribute__((noinline)) void fn_0055d86b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055d86b MOV ECX,EDI */
    {   /* 0055d86d CALL 0x404640 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d872u);
        recomp_call(c, 0x404640u);
    }
    c->eip = 0x55d86du; recomp_jump(c, 0x55d872u); return;
}
__attribute__((noinline)) void fn_0055d872(X86 *RECOMP_CTX c) {
    {   /* 0055d872 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d874u; recomp_jump(c, 0x55d89cu); return; }  /* 0055d874 JE 0x55d89c */
    c->eip = 0x55d874u; recomp_jump(c, 0x55d876u); return;
}
__attribute__((noinline)) void fn_0055d876(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0055d876 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0055d878 MOV ECX,EDI */
    {   /* 0055d87a CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55d880u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55d87au; recomp_jump(c, 0x55d880u); return;
}
__attribute__((noinline)) void fn_0055d880(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0055d880 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0055d884 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d885 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d886 PUSH 0xa23c90 */
        uint32_t v_ = 0xa23c90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d88b CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d890u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55d88bu; recomp_jump(c, 0x55d890u); return;
}
__attribute__((noinline)) void fn_0055d890(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055d890 MOV AL,byte ptr [ESI] */
    {   /* 0055d892 ADD ESP,0xc */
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
    {   /* 0055d895 CMP AL,0x4 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d897u; recomp_jump(c, 0x55d9b4u); return;  /* 0055d897 JMP 0x55d9b4 */
}
__attribute__((noinline)) void fn_0055d89c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0xcu));  /* 0055d89c MOV EDX,dword ptr [EDI + 0xc] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0055d89f MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0055d8a3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d8a4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d8a5 PUSH 0xa23c48 */
        uint32_t v_ = 0xa23c48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d8aa CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d8afu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55d8aau; recomp_jump(c, 0x55d8afu); return;
}
__attribute__((noinline)) void fn_0055d8af(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055d8af MOV AL,byte ptr [ESI] */
    {   /* 0055d8b1 ADD ESP,0xc */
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
    {   /* 0055d8b4 CMP AL,0x4 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d8b6u; recomp_jump(c, 0x55d9b4u); return;  /* 0055d8b6 JMP 0x55d9b4 */
}
__attribute__((noinline)) void fn_0055d8bb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0055d8bb MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0055d8bf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d8c1 PUSH 0xaaf724 */
        uint32_t v_ = 0xaaf724u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d8c6 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d8cb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d8cd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d8ce CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d8d3u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x55d8ceu; recomp_jump(c, 0x55d8d3u); return;
}
__attribute__((noinline)) void fn_0055d8d3(X86 *RECOMP_CTX c) {
    {   /* 0055d8d3 ADD ESP,0x4 */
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
    {   /* 0055d8d6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d8d7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x55d8dcu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x55d8d7u; recomp_jump(c, 0x55d8dcu); return;
}
__attribute__((noinline)) void fn_0055d8dc(X86 *RECOMP_CTX c) {
    {   /* 0055d8dc ADD ESP,0x14 */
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
    {   /* 0055d8df TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d8e1u; recomp_jump(c, 0x55d8f5u); return; }  /* 0055d8e1 JE 0x55d8f5 */
    c->eip = 0x55d8e1u; recomp_jump(c, 0x55d8e3u); return;
}
__attribute__((noinline)) void fn_0055d8e3(X86 *RECOMP_CTX c) {
    {   /* 0055d8e3 CMP byte ptr [ESI],0x1 */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x55d8e6u; recomp_jump(c, 0x55d9bdu); return; }  /* 0055d8e6 JNE 0x55d9bd */
    c->eip = 0x55d8e6u; recomp_jump(c, 0x55d8ecu); return;
}
__attribute__((noinline)) void fn_0055d8ec(X86 *RECOMP_CTX c) {
    {   /* 0055d8ec POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0055d8ed MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0055d8f0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055d8f1 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d8f2 RET 0x4 */
}
__attribute__((noinline)) void fn_0055d8f5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055d8f5 MOV ECX,EDI */
    {   /* 0055d8f7 CALL 0x404640 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d8fcu);
        recomp_call(c, 0x404640u);
    }
    c->eip = 0x55d8f7u; recomp_jump(c, 0x55d8fcu); return;
}
__attribute__((noinline)) void fn_0055d8fc(X86 *RECOMP_CTX c) {
    {   /* 0055d8fc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d8feu; recomp_jump(c, 0x55d926u); return; }  /* 0055d8fe JE 0x55d926 */
    c->eip = 0x55d8feu; recomp_jump(c, 0x55d900u); return;
}
__attribute__((noinline)) void fn_0055d900(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0055d900 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0055d902 MOV ECX,EDI */
    {   /* 0055d904 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55d90au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55d904u; recomp_jump(c, 0x55d90au); return;
}
__attribute__((noinline)) void fn_0055d90a(X86 *RECOMP_CTX c) {
    {   /* 0055d90a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0055d90b MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0055d90f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d910 PUSH 0xa23c00 */
        uint32_t v_ = 0xa23c00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d915 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d91au);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55d915u; recomp_jump(c, 0x55d91au); return;
}
__attribute__((noinline)) void fn_0055d91a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055d91a MOV AL,byte ptr [ESI] */
    {   /* 0055d91c ADD ESP,0xc */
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
    {   /* 0055d91f CMP AL,0x1 */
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
    c->eip = 0x55d921u; recomp_jump(c, 0x55d9b4u); return;  /* 0055d921 JMP 0x55d9b4 */
}
__attribute__((noinline)) void fn_0055d926(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 0055d926 MOV ECX,dword ptr [EDI + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0055d929 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 0055d92d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d92e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d92f PUSH 0xa23bb8 */
        uint32_t v_ = 0xa23bb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d934 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d939u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55d934u; recomp_jump(c, 0x55d939u); return;
}
__attribute__((noinline)) void fn_0055d939(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055d939 MOV AL,byte ptr [ESI] */
    {   /* 0055d93b ADD ESP,0xc */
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
    {   /* 0055d93e CMP AL,0x1 */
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
    c->eip = 0x55d940u; recomp_jump(c, 0x55d9b4u); return;  /* 0055d940 JMP 0x55d9b4 */
}
__attribute__((noinline)) void fn_0055d942(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0055d942 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0055d946 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d948 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d94d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d952 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d954 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d955 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d95au);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x55d955u; recomp_jump(c, 0x55d95au); return;
}
__attribute__((noinline)) void fn_0055d95a(X86 *RECOMP_CTX c) {
    {   /* 0055d95a ADD ESP,0x4 */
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
    {   /* 0055d95d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d95e CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x55d963u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x55d95eu; recomp_jump(c, 0x55d963u); return;
}
__attribute__((noinline)) void fn_0055d963(X86 *RECOMP_CTX c) {
    {   /* 0055d963 ADD ESP,0x14 */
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
    {   /* 0055d966 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d968u; recomp_jump(c, 0x55d978u); return; }  /* 0055d968 JE 0x55d978 */
    c->eip = 0x55d968u; recomp_jump(c, 0x55d96au); return;
}
__attribute__((noinline)) void fn_0055d96a(X86 *RECOMP_CTX c) {
    {   /* 0055d96a CMP byte ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x55d96du; recomp_jump(c, 0x55d9bdu); return; }  /* 0055d96d JNE 0x55d9bd */
    c->eip = 0x55d96du; recomp_jump(c, 0x55d96fu); return;
}
__attribute__((noinline)) void fn_0055d96f(X86 *RECOMP_CTX c) {
    {   /* 0055d96f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0055d970 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0055d973 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055d974 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d975 RET 0x4 */
}
__attribute__((noinline)) void fn_0055d978(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055d978 MOV ECX,EDI */
    {   /* 0055d97a CALL 0x404640 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d97fu);
        recomp_call(c, 0x404640u);
    }
    c->eip = 0x55d97au; recomp_jump(c, 0x55d97fu); return;
}
__attribute__((noinline)) void fn_0055d97f(X86 *RECOMP_CTX c) {
    {   /* 0055d97f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55d981u; recomp_jump(c, 0x55d99au); return; }  /* 0055d981 JE 0x55d99a */
    c->eip = 0x55d981u; recomp_jump(c, 0x55d983u); return;
}
__attribute__((noinline)) void fn_0055d983(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0055d983 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0055d985 MOV ECX,EDI */
    {   /* 0055d987 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55d98du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55d987u; recomp_jump(c, 0x55d98du); return;
}
__attribute__((noinline)) void fn_0055d98d(X86 *RECOMP_CTX c) {
    {   /* 0055d98d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0055d98e MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0055d992 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d993 PUSH 0xa23b70 */
        uint32_t v_ = 0xa23b70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x55d998u; recomp_jump(c, 0x55d9a8u); return;  /* 0055d998 JMP 0x55d9a8 */
}
__attribute__((noinline)) void fn_0055d99a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 0055d99a MOV ECX,dword ptr [EDI + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0055d99d MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 0055d9a1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d9a2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055d9a3 PUSH 0xa23b20 */
        uint32_t v_ = 0xa23b20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x55d9a3u; recomp_jump(c, 0x55d9a8u); return;
}
__attribute__((noinline)) void fn_0055d9a8(X86 *RECOMP_CTX c) {
    {   /* 0055d9a8 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55d9adu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55d9a8u; recomp_jump(c, 0x55d9adu); return;
}
__attribute__((noinline)) void fn_0055d9ad(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055d9ad MOV AL,byte ptr [ESI] */
    {   /* 0055d9af ADD ESP,0xc */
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
    {   /* 0055d9b2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55d9b2u; recomp_jump(c, 0x55d9b4u); return;
}
__attribute__((noinline)) void fn_0055d9b4(X86 *RECOMP_CTX c) {
    if (!c->eflags_zf) { c->eip = 0x55d9b4u; recomp_jump(c, 0x55d9bdu); return; }  /* 0055d9b4 JNE 0x55d9bd */
    c->eip = 0x55d9b4u; recomp_jump(c, 0x55d9b6u); return;
}
__attribute__((noinline)) void fn_0055d9b6(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 0055d9b6 MOV dword ptr [ESI + 0x8],0x0 */
    c->eip = 0x55d9b6u; recomp_jump(c, 0x55d9bdu); return;
}
__attribute__((noinline)) void fn_0055d9bd(X86 *RECOMP_CTX c) {
    {   /* 0055d9bd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x55d9bdu; recomp_jump(c, 0x55d9beu); return;
}
__attribute__((noinline)) void fn_0055d9be(X86 *RECOMP_CTX c) {
    {   /* 0055d9be POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055d9bf POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055d9c0 RET 0x4 */
}
__attribute__((noinline)) void fn_0055d9d0(X86 *RECOMP_CTX c) {
    {   /* 0055d9d0 CMP byte ptr [ECX],0x3 */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd8(ad_), b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((((!c->eflags_zf && c->eflags_sf == c->eflags_of)) ? 1u : 0u) & 0xffu);  /* 0055d9d3 SETG AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d9d6 RET */
}
__attribute__((noinline)) void fn_0055d9e0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0055d9e0 MOV CL,byte ptr [ECX] */
    {   /* 0055d9e2 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x5u;  /* 0055d9e4 MOV EAX,0x5 */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x55d9e9u; recomp_jump(c, 0x55d9f9u); return; }  /* 0055d9e9 JL 0x55d9f9 */
    c->eip = 0x55d9e9u; recomp_jump(c, 0x55d9ebu); return;
}
__attribute__((noinline)) void fn_0055d9eb(X86 *RECOMP_CTX c) {
    {   /* 0055d9eb CMP CL,0x4 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x55d9eeu; recomp_jump(c, 0x55d9f4u); return; }  /* 0055d9ee JLE 0x55d9f4 */
    c->eip = 0x55d9eeu; recomp_jump(c, 0x55d9f0u); return;
}
__attribute__((noinline)) void fn_0055d9f0(X86 *RECOMP_CTX c) {
    {   /* 0055d9f0 CMP CL,AL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55d9f2u; recomp_jump(c, 0x55d9f9u); return; }  /* 0055d9f2 JNE 0x55d9f9 */
    c->eip = 0x55d9f2u; recomp_jump(c, 0x55d9f4u); return;
}
__attribute__((noinline)) void fn_0055d9f4(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9u;  /* 0055d9f4 MOV EAX,0x9 */
    c->eip = 0x55d9f4u; recomp_jump(c, 0x55d9f9u); return;
}
__attribute__((noinline)) void fn_0055d9f9(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055d9f9 RET */
}
__attribute__((noinline)) void fn_0055da00(X86 *RECOMP_CTX c) {
    {   /* 0055da00 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055da01 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055da02 MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0055da04 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055da0a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055da0c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055da0d CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55da12u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55da0du; recomp_jump(c, 0x55da12u); return;
}
__attribute__((noinline)) void fn_0055da12(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055da12 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055da18 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x4u);  /* 0055da1a LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0055da1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055da1e CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55da23u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55da1eu; recomp_jump(c, 0x55da23u); return;
}
__attribute__((noinline)) void fn_0055da23(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055da23 MOV AL,byte ptr [ESI] */
    {   /* 0055da25 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x55da27u; recomp_jump(c, 0x55da6du); return; }  /* 0055da27 JL 0x55da6d */
    c->eip = 0x55da27u; recomp_jump(c, 0x55da29u); return;
}
__attribute__((noinline)) void fn_0055da29(X86 *RECOMP_CTX c) {
    {   /* 0055da29 CMP AL,0x4 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x55da2bu; recomp_jump(c, 0x55da45u); return; }  /* 0055da2b JLE 0x55da45 */
    c->eip = 0x55da2bu; recomp_jump(c, 0x55da2du); return;
}
__attribute__((noinline)) void fn_0055da2d(X86 *RECOMP_CTX c) {
    {   /* 0055da2d CMP AL,0x5 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55da2fu; recomp_jump(c, 0x55da6du); return; }  /* 0055da2f JNE 0x55da6d */
    c->eip = 0x55da2fu; recomp_jump(c, 0x55da31u); return;
}
__attribute__((noinline)) void fn_0055da31(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055da31 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055da37 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055da39 ADD ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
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
    {   /* 0055da3c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055da3d CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55da42u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55da3du; recomp_jump(c, 0x55da42u); return;
}
__attribute__((noinline)) void fn_0055da42(X86 *RECOMP_CTX c) {
    {   /* 0055da42 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055da43 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055da44 RET */
}
__attribute__((noinline)) void fn_0055da45(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0055da45 MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 0055da48 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(0x0u));  /* 0055da4a MOV dword ptr [ESP + 0x4],0x0 */
    if (c->eflags_zf) { c->eip = 0x55da52u; recomp_jump(c, 0x55da5bu); return; }  /* 0055da52 JE 0x55da5b */
    c->eip = 0x55da52u; recomp_jump(c, 0x55da54u); return;
}
__attribute__((noinline)) void fn_0055da54(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0055da54 MOV ECX,dword ptr [ESI + 0xc] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 0055da57 MOV dword ptr [ESP + 0x4],ECX */
    c->eip = 0x55da57u; recomp_jump(c, 0x55da5bu); return;
}
__attribute__((noinline)) void fn_0055da5b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055da5b MOV ECX,dword ptr [0xad7800] */
    {   /* 0055da61 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x8u);  /* 0055da63 LEA EDX,dword ptr [ESP + 0x8] */
    {   /* 0055da67 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055da68 CALL 0x45a020 */
        c->r[4] -= 4; wr32(c->r[4], 0x55da6du);
        recomp_call(c, 0x45a020u);
    }
    c->eip = 0x55da68u; recomp_jump(c, 0x55da6du); return;
}
__attribute__((noinline)) void fn_0055da6d(X86 *RECOMP_CTX c) {
    {   /* 0055da6d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055da6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055da6f RET */
}
__attribute__((noinline)) void fn_0055da70(X86 *RECOMP_CTX c) {
    {   /* 0055da70 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055da71 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055da72 MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0055da74 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055da7a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055da7c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055da7d CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x55da82u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x55da7du; recomp_jump(c, 0x55da82u); return;
}
__attribute__((noinline)) void fn_0055da82(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055da82 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055da88 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x4u);  /* 0055da8a LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0055da8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055da8e CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x55da93u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x55da8eu; recomp_jump(c, 0x55da93u); return;
}
__attribute__((noinline)) void fn_0055da93(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055da93 MOV AL,byte ptr [ESI] */
    {   /* 0055da95 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x55da97u; recomp_jump(c, 0x55daceu); return; }  /* 0055da97 JL 0x55dace */
    c->eip = 0x55da97u; recomp_jump(c, 0x55da99u); return;
}
__attribute__((noinline)) void fn_0055da99(X86 *RECOMP_CTX c) {
    {   /* 0055da99 CMP AL,0x4 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x55da9bu; recomp_jump(c, 0x55dab5u); return; }  /* 0055da9b JLE 0x55dab5 */
    c->eip = 0x55da9bu; recomp_jump(c, 0x55da9du); return;
}
__attribute__((noinline)) void fn_0055da9d(X86 *RECOMP_CTX c) {
    {   /* 0055da9d CMP AL,0x5 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55da9fu; recomp_jump(c, 0x55daceu); return; }  /* 0055da9f JNE 0x55dace */
    c->eip = 0x55da9fu; recomp_jump(c, 0x55daa1u); return;
}
__attribute__((noinline)) void fn_0055daa1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055daa1 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055daa7 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055daa9 ADD ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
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
    {   /* 0055daac PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055daad CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x55dab2u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x55daadu; recomp_jump(c, 0x55dab2u); return;
}
__attribute__((noinline)) void fn_0055dab2(X86 *RECOMP_CTX c) {
    {   /* 0055dab2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055dab3 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055dab4 RET */
}
__attribute__((noinline)) void fn_0055dab5(X86 *RECOMP_CTX c) {
    {   /* 0055dab5 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 0055dab7 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0055dabb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0055dabc MOV ECX,dword ptr [0xad7800] */
    {   /* 0055dac2 CALL 0x457560 */
        c->r[4] -= 4; wr32(c->r[4], 0x55dac7u);
        recomp_call(c, 0x457560u);
    }
    c->eip = 0x55dac2u; recomp_jump(c, 0x55dac7u); return;
}
__attribute__((noinline)) void fn_0055dac7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0055dac7 MOV EDX,dword ptr [ESP + 0x4] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 0055dacb MOV dword ptr [ESI + 0x8],EDX */
    c->eip = 0x55dacbu; recomp_jump(c, 0x55daceu); return;
}
__attribute__((noinline)) void fn_0055dace(X86 *RECOMP_CTX c) {
    {   /* 0055dace POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055dacf POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055dad0 RET */
}
__attribute__((noinline)) void fn_0055dae0(X86 *RECOMP_CTX c) {
    {   /* 0055dae0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055dae1 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055dae3 MOV AL,byte ptr [ESI] */
    {   /* 0055dae5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x55dae7u; recomp_jump(c, 0x55dafcu); return; }  /* 0055dae7 JL 0x55dafc */
    c->eip = 0x55dae7u; recomp_jump(c, 0x55dae9u); return;
}
__attribute__((noinline)) void fn_0055dae9(X86 *RECOMP_CTX c) {
    {   /* 0055dae9 CMP AL,0x4 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x55daebu; recomp_jump(c, 0x55dafcu); return; }  /* 0055daeb JG 0x55dafc */
    c->eip = 0x55daebu; recomp_jump(c, 0x55daedu); return;
}
__attribute__((noinline)) void fn_0055daed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0055daed MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0055daf0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055daf1 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x55daf6u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x55daf1u; recomp_jump(c, 0x55daf6u); return;
}
__attribute__((noinline)) void fn_0055daf6(X86 *RECOMP_CTX c) {
    {   /* 0055daf6 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0055daf9 MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x55daf9u; recomp_jump(c, 0x55dafcu); return;
}
__attribute__((noinline)) void fn_0055dafc(X86 *RECOMP_CTX c) {
    {   /* 0055dafc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055dafd RET */
}
__attribute__((noinline)) void fn_0055db00(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0055db00 MOV EAX,ECX */
    {   /* 0055db02 OR DL,0xff */
        uint32_t r_ = ((uint8_t)c->r[2] | 0xffu) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055db05 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[2]));  /* 0055db07 MOV byte ptr [EAX],DL */
    wr8((c->r[0] + 0x1u), (uint8_t)((uint8_t)c->r[2]));  /* 0055db09 MOV byte ptr [EAX + 0x1],DL */
    wr8((c->r[0] + 0x2u), (uint8_t)((uint8_t)c->r[1]));  /* 0055db0c MOV byte ptr [EAX + 0x2],CL */
    wr8((c->r[0] + 0x3u), (uint8_t)((uint8_t)c->r[2]));  /* 0055db0f MOV byte ptr [EAX + 0x3],DL */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0055db12 MOV dword ptr [EAX + 0x4],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055db15 RET */
}
__attribute__((noinline)) void fn_0055db20(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0055db20 MOV EAX,ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0055db22 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0055db26 MOV DL,byte ptr [ECX] */
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[2]));  /* 0055db28 MOV byte ptr [EAX],DL */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x1u))) & 0xffu);  /* 0055db2a MOV DL,byte ptr [ECX + 0x1] */
    wr8((c->r[0] + 0x1u), (uint8_t)((uint8_t)c->r[2]));  /* 0055db2d MOV byte ptr [EAX + 0x1],DL */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x2u))) & 0xffu);  /* 0055db30 MOV DL,byte ptr [ECX + 0x2] */
    wr8((c->r[0] + 0x2u), (uint8_t)((uint8_t)c->r[2]));  /* 0055db33 MOV byte ptr [EAX + 0x2],DL */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x3u))) & 0xffu);  /* 0055db36 MOV DL,byte ptr [ECX + 0x3] */
    wr8((c->r[0] + 0x3u), (uint8_t)((uint8_t)c->r[2]));  /* 0055db39 MOV byte ptr [EAX + 0x3],DL */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0055db3c MOV ECX,dword ptr [ECX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0055db3f MOV dword ptr [EAX + 0x4],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055db42 RET 0x4 */
}
__attribute__((noinline)) void fn_0055db50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055db50 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0055db54 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55db56u; recomp_jump(c, 0x55db74u); return; }  /* 0055db56 JE 0x55db74 */
    c->eip = 0x55db56u; recomp_jump(c, 0x55db58u); return;
}
__attribute__((noinline)) void fn_0055db58(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x1u))) & 0xffu);  /* 0055db58 MOV DL,byte ptr [EAX + 0x1] */
    wr8((c->r[1] + 0x1u), (uint8_t)((uint8_t)c->r[2]));  /* 0055db5b MOV byte ptr [ECX + 0x1],DL */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0055db5e MOV DL,byte ptr [EAX] */
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[2]));  /* 0055db60 MOV byte ptr [ECX],DL */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x2u))) & 0xffu);  /* 0055db62 MOV DL,byte ptr [EAX + 0x2] */
    wr8((c->r[1] + 0x2u), (uint8_t)((uint8_t)c->r[2]));  /* 0055db65 MOV byte ptr [ECX + 0x2],DL */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x3u))) & 0xffu);  /* 0055db68 MOV DL,byte ptr [EAX + 0x3] */
    wr8((c->r[1] + 0x3u), (uint8_t)((uint8_t)c->r[2]));  /* 0055db6b MOV byte ptr [ECX + 0x3],DL */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0055db6e MOV EAX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0055db71 MOV dword ptr [ECX + 0x4],EAX */
    c->eip = 0x55db71u; recomp_jump(c, 0x55db74u); return;
}
__attribute__((noinline)) void fn_0055db74(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055db74 RET 0x4 */
}
__attribute__((noinline)) void fn_0055db80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055db80 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0055db84 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55db86u; recomp_jump(c, 0x55db8du); return; }  /* 0055db86 JNE 0x55db8d */
    c->eip = 0x55db86u; recomp_jump(c, 0x55db88u); return;
}
__attribute__((noinline)) void fn_0055db88(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055db88 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055db8a RET 0x4 */
}
__attribute__((noinline)) void fn_0055db8d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x1u))) & 0xffu);  /* 0055db8d MOV DL,byte ptr [ECX + 0x1] */
    {   /* 0055db90 CMP DL,byte ptr [EAX + 0x1] */
        uint32_t a_ = (uint8_t)c->r[2], b_ = rd8((c->r[0] + 0x1u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55db93u; recomp_jump(c, 0x55db9au); return; }  /* 0055db93 JE 0x55db9a */
    c->eip = 0x55db93u; recomp_jump(c, 0x55db95u); return;
}
__attribute__((noinline)) void fn_0055db95(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055db95 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055db97 RET 0x4 */
}
__attribute__((noinline)) void fn_0055db9a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0055db9a MOV DL,byte ptr [ECX] */
    {   /* 0055db9c CMP DL,byte ptr [EAX] */
        uint32_t a_ = (uint8_t)c->r[2], b_ = rd8(c->r[0]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55db9eu; recomp_jump(c, 0x55db95u); return; }  /* 0055db9e JNE 0x55db95 */
    c->eip = 0x55db9eu; recomp_jump(c, 0x55dba0u); return;
}
__attribute__((noinline)) void fn_0055dba0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x2u))) & 0xffu);  /* 0055dba0 MOV DL,byte ptr [ECX + 0x2] */
    {   /* 0055dba3 CMP DL,byte ptr [EAX + 0x2] */
        uint32_t a_ = (uint8_t)c->r[2], b_ = rd8((c->r[0] + 0x2u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55dba6u; recomp_jump(c, 0x55db95u); return; }  /* 0055dba6 JNE 0x55db95 */
    c->eip = 0x55dba6u; recomp_jump(c, 0x55dba8u); return;
}
__attribute__((noinline)) void fn_0055dba8(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x3u))) & 0xffu);  /* 0055dba8 MOV DL,byte ptr [ECX + 0x3] */
    {   /* 0055dbab CMP DL,byte ptr [EAX + 0x3] */
        uint32_t a_ = (uint8_t)c->r[2], b_ = rd8((c->r[0] + 0x3u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55dbaeu; recomp_jump(c, 0x55db95u); return; }  /* 0055dbae JNE 0x55db95 */
    c->eip = 0x55dbaeu; recomp_jump(c, 0x55dbb0u); return;
}
__attribute__((noinline)) void fn_0055dbb0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0055dbb0 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0055dbb3 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0055dbb6 CMP ECX,EDX */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0055dbb8 SETNE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055dbbb RET 0x4 */
}
__attribute__((noinline)) void fn_0055dbc0(X86 *RECOMP_CTX c) {
    {   /* 0055dbc0 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055dbc2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055dbc3 PUSH 0x54445350 */
        uint32_t v_ = 0x54445350u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055dbc8 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55dbcdu);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x55dbc8u; recomp_jump(c, 0x55dbcdu); return;
}
__attribute__((noinline)) void fn_0055dbcd(X86 *RECOMP_CTX c) {
    {   /* 0055dbcd ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055dbd0 RET */
}
__attribute__((noinline)) void fn_0055dbe0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0055dbe0 MOV EAX,ECX */
    {   /* 0055dbe2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[0], (uint8_t)(0x2u));  /* 0055dbe4 MOV byte ptr [EAX],0x2 */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0055dbe7 MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0055dbea MOV dword ptr [EAX + 0x8],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055dbed RET */
}
__attribute__((noinline)) void fn_0055dbf0(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8(c->r[1]));  /* 0055dbf0 MOVZX EAX,byte ptr [ECX] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055dbf3 RET */
}
__attribute__((noinline)) void fn_0055dc00(X86 *RECOMP_CTX c) {
    {   /* 0055dc00 CMP byte ptr [ECX],0x0 */
        uint32_t ad_ = c->r[1];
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
    if (!c->eflags_zf) { c->eip = 0x55dc03u; recomp_jump(c, 0x55dc09u); return; }  /* 0055dc03 JNE 0x55dc09 */
    c->eip = 0x55dc03u; recomp_jump(c, 0x55dc05u); return;
}
__attribute__((noinline)) void fn_0055dc05(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0055dc05 MOV EAX,dword ptr [ECX + 0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055dc08 RET */
}
__attribute__((noinline)) void fn_0055dc09(X86 *RECOMP_CTX c) {
    {   /* 0055dc09 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055dc0b RET */
}
__attribute__((noinline)) void fn_0055dc10(X86 *RECOMP_CTX c) {
    {   /* 0055dc10 CMP byte ptr [ECX],0x1 */
        uint32_t ad_ = c->r[1];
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
    if (!c->eflags_zf) { c->eip = 0x55dc13u; recomp_jump(c, 0x55dc19u); return; }  /* 0055dc13 JNE 0x55dc19 */
    c->eip = 0x55dc13u; recomp_jump(c, 0x55dc15u); return;
}
__attribute__((noinline)) void fn_0055dc15(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0055dc15 MOV EAX,dword ptr [ECX + 0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055dc18 RET */
}
__attribute__((noinline)) void fn_0055dc19(X86 *RECOMP_CTX c) {
    {   /* 0055dc19 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055dc1b RET */
}
__attribute__((noinline)) void fn_0055dc20(X86 *RECOMP_CTX c) {
    {   /* 0055dc20 CMP byte ptr [ECX],0x2 */
        uint32_t ad_ = c->r[1];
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
    if (!c->eflags_zf) { c->eip = 0x55dc23u; recomp_jump(c, 0x55dc29u); return; }  /* 0055dc23 JNE 0x55dc29 */
    c->eip = 0x55dc23u; recomp_jump(c, 0x55dc25u); return;
}
__attribute__((noinline)) void fn_0055dc25(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0055dc25 MOV EAX,dword ptr [ECX + 0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055dc28 RET */
}
__attribute__((noinline)) void fn_0055dc29(X86 *RECOMP_CTX c) {
    {   /* 0055dc29 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055dc2b RET */
}
__attribute__((noinline)) void fn_0055dc30(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8(c->r[1]));  /* 0055dc30 MOVZX EDX,byte ptr [ECX] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055dc33 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0055dc37 CMP EDX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x55dc39u; recomp_jump(c, 0x55dc4fu); return; }  /* 0055dc39 JE 0x55dc4f */
    c->eip = 0x55dc39u; recomp_jump(c, 0x55dc3bu); return;
}
__attribute__((noinline)) void fn_0055dc3b(X86 *RECOMP_CTX c) {
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[0]));  /* 0055dc3b MOV byte ptr [ECX],AL */
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0055dc3d MOVZX EAX,AL */
    {   /* 0055dc40 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055dc42 SUB EAX,EDX */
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
    if (c->eflags_zf) { c->eip = 0x55dc44u; recomp_jump(c, 0x55dc4cu); return; }  /* 0055dc44 JE 0x55dc4c */
    c->eip = 0x55dc44u; recomp_jump(c, 0x55dc46u); return;
}
__attribute__((noinline)) void fn_0055dc46(X86 *RECOMP_CTX c) {
    {   /* 0055dc46 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x55dc47u; recomp_jump(c, 0x55dc4cu); return; }  /* 0055dc47 JE 0x55dc4c */
    c->eip = 0x55dc47u; recomp_jump(c, 0x55dc49u); return;
}
__attribute__((noinline)) void fn_0055dc49(X86 *RECOMP_CTX c) {
    {   /* 0055dc49 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x55dc4au; recomp_jump(c, 0x55dc4fu); return; }  /* 0055dc4a JNE 0x55dc4f */
    c->eip = 0x55dc4au; recomp_jump(c, 0x55dc4cu); return;
}
__attribute__((noinline)) void fn_0055dc4c(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0055dc4c MOV dword ptr [ECX + 0x4],EDX */
    c->eip = 0x55dc4cu; recomp_jump(c, 0x55dc4fu); return;
}
__attribute__((noinline)) void fn_0055dc4f(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055dc4f RET 0x4 */
}
__attribute__((noinline)) void fn_0055dc60(X86 *RECOMP_CTX c) {
    {   /* 0055dc60 CMP byte ptr [ECX],0x0 */
        uint32_t ad_ = c->r[1];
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
    if (!c->eflags_zf) { c->eip = 0x55dc63u; recomp_jump(c, 0x55dc6cu); return; }  /* 0055dc63 JNE 0x55dc6c */
    c->eip = 0x55dc63u; recomp_jump(c, 0x55dc65u); return;
}
__attribute__((noinline)) void fn_0055dc65(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055dc65 MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0055dc69 MOV dword ptr [ECX + 0x4],EAX */
    c->eip = 0x55dc69u; recomp_jump(c, 0x55dc6cu); return;
}
__attribute__((noinline)) void fn_0055dc6c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055dc6c RET 0x4 */
}
__attribute__((noinline)) void fn_0055dc70(X86 *RECOMP_CTX c) {
    {   /* 0055dc70 CMP byte ptr [ECX],0x1 */
        uint32_t ad_ = c->r[1];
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
    if (!c->eflags_zf) { c->eip = 0x55dc73u; recomp_jump(c, 0x55dc7cu); return; }  /* 0055dc73 JNE 0x55dc7c */
    c->eip = 0x55dc73u; recomp_jump(c, 0x55dc75u); return;
}
__attribute__((noinline)) void fn_0055dc75(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055dc75 MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0055dc79 MOV dword ptr [ECX + 0x4],EAX */
    c->eip = 0x55dc79u; recomp_jump(c, 0x55dc7cu); return;
}
__attribute__((noinline)) void fn_0055dc7c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055dc7c RET 0x4 */
}
__attribute__((noinline)) void fn_0055dc80(X86 *RECOMP_CTX c) {
    {   /* 0055dc80 CMP byte ptr [ECX],0x2 */
        uint32_t ad_ = c->r[1];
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
    if (!c->eflags_zf) { c->eip = 0x55dc83u; recomp_jump(c, 0x55dc8cu); return; }  /* 0055dc83 JNE 0x55dc8c */
    c->eip = 0x55dc83u; recomp_jump(c, 0x55dc85u); return;
}
__attribute__((noinline)) void fn_0055dc85(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055dc85 MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0055dc89 MOV dword ptr [ECX + 0x4],EAX */
    c->eip = 0x55dc89u; recomp_jump(c, 0x55dc8cu); return;
}
__attribute__((noinline)) void fn_0055dc8c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055dc8c RET 0x4 */
}
__attribute__((noinline)) void fn_0055dc90(X86 *RECOMP_CTX c) {
    {   /* 0055dc90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0055dc91 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0055dc95 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55dc97u; recomp_jump(c, 0x55dcfdu); return; }  /* 0055dc97 JE 0x55dcfd */
    c->eip = 0x55dc97u; recomp_jump(c, 0x55dc99u); return;
}
__attribute__((noinline)) void fn_0055dc99(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8(c->r[6]));  /* 0055dc99 MOVZX EAX,byte ptr [ESI] */
    c->r[2] = (uint32_t)(rd8(c->r[1]));  /* 0055dc9c MOVZX EDX,byte ptr [ECX] */
    {   /* 0055dc9f CMP EDX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x55dca1u; recomp_jump(c, 0x55dcbau); return; }  /* 0055dca1 JE 0x55dcba */
    c->eip = 0x55dca1u; recomp_jump(c, 0x55dca3u); return;
}
__attribute__((noinline)) void fn_0055dca3(X86 *RECOMP_CTX c) {
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[0]));  /* 0055dca3 MOV byte ptr [ECX],AL */
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0055dca5 MOVZX EAX,AL */
    {   /* 0055dca8 SUB EAX,0x0 */
        uint32_t a_ = c->r[0], b_ = 0x0u;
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
    if (c->eflags_zf) { c->eip = 0x55dcabu; recomp_jump(c, 0x55dcb3u); return; }  /* 0055dcab JE 0x55dcb3 */
    c->eip = 0x55dcabu; recomp_jump(c, 0x55dcadu); return;
}
__attribute__((noinline)) void fn_0055dcad(X86 *RECOMP_CTX c) {
    {   /* 0055dcad DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x55dcaeu; recomp_jump(c, 0x55dcb3u); return; }  /* 0055dcae JE 0x55dcb3 */
    c->eip = 0x55dcaeu; recomp_jump(c, 0x55dcb0u); return;
}
__attribute__((noinline)) void fn_0055dcb0(X86 *RECOMP_CTX c) {
    {   /* 0055dcb0 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x55dcb1u; recomp_jump(c, 0x55dcbau); return; }  /* 0055dcb1 JNE 0x55dcba */
    c->eip = 0x55dcb1u; recomp_jump(c, 0x55dcb3u); return;
}
__attribute__((noinline)) void fn_0055dcb3(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(0x0u));  /* 0055dcb3 MOV dword ptr [ECX + 0x4],0x0 */
    c->eip = 0x55dcb3u; recomp_jump(c, 0x55dcbau); return;
}
__attribute__((noinline)) void fn_0055dcba(X86 *RECOMP_CTX c) {
    {   /* 0055dcba CMP byte ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x55dcbdu; recomp_jump(c, 0x55dcc4u); return; }  /* 0055dcbd JNE 0x55dcc4 */
    c->eip = 0x55dcbdu; recomp_jump(c, 0x55dcbfu); return;
}
__attribute__((noinline)) void fn_0055dcbf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055dcbf MOV EAX,dword ptr [ESI + 0x4] */
    c->eip = 0x55dcc2u; recomp_jump(c, 0x55dcc6u); return;  /* 0055dcc2 JMP 0x55dcc6 */
}
__attribute__((noinline)) void fn_0055dcc4(X86 *RECOMP_CTX c) {
    {   /* 0055dcc4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55dcc4u; recomp_jump(c, 0x55dcc6u); return;
}
__attribute__((noinline)) void fn_0055dcc6(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0055dcc6 MOV DL,byte ptr [ECX] */
    {   /* 0055dcc8 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55dccau; recomp_jump(c, 0x55dccfu); return; }  /* 0055dcca JNE 0x55dccf */
    c->eip = 0x55dccau; recomp_jump(c, 0x55dcccu); return;
}
__attribute__((noinline)) void fn_0055dccc(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0055dccc MOV dword ptr [ECX + 0x4],EAX */
    c->eip = 0x55dcccu; recomp_jump(c, 0x55dccfu); return;
}
__attribute__((noinline)) void fn_0055dccf(X86 *RECOMP_CTX c) {
    {   /* 0055dccf CMP byte ptr [ESI],0x1 */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x55dcd2u; recomp_jump(c, 0x55dcd9u); return; }  /* 0055dcd2 JNE 0x55dcd9 */
    c->eip = 0x55dcd2u; recomp_jump(c, 0x55dcd4u); return;
}
__attribute__((noinline)) void fn_0055dcd4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055dcd4 MOV EAX,dword ptr [ESI + 0x4] */
    c->eip = 0x55dcd7u; recomp_jump(c, 0x55dcdbu); return;  /* 0055dcd7 JMP 0x55dcdb */
}
__attribute__((noinline)) void fn_0055dcd9(X86 *RECOMP_CTX c) {
    {   /* 0055dcd9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55dcd9u; recomp_jump(c, 0x55dcdbu); return;
}
__attribute__((noinline)) void fn_0055dcdb(X86 *RECOMP_CTX c) {
    {   /* 0055dcdb CMP DL,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x55dcdeu; recomp_jump(c, 0x55dce3u); return; }  /* 0055dcde JNE 0x55dce3 */
    c->eip = 0x55dcdeu; recomp_jump(c, 0x55dce0u); return;
}
__attribute__((noinline)) void fn_0055dce0(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0055dce0 MOV dword ptr [ECX + 0x4],EAX */
    c->eip = 0x55dce0u; recomp_jump(c, 0x55dce3u); return;
}
__attribute__((noinline)) void fn_0055dce3(X86 *RECOMP_CTX c) {
    {   /* 0055dce3 CMP byte ptr [ESI],0x2 */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x55dce6u; recomp_jump(c, 0x55dcedu); return; }  /* 0055dce6 JNE 0x55dced */
    c->eip = 0x55dce6u; recomp_jump(c, 0x55dce8u); return;
}
__attribute__((noinline)) void fn_0055dce8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055dce8 MOV EAX,dword ptr [ESI + 0x4] */
    c->eip = 0x55dcebu; recomp_jump(c, 0x55dcefu); return;  /* 0055dceb JMP 0x55dcef */
}
__attribute__((noinline)) void fn_0055dced(X86 *RECOMP_CTX c) {
    {   /* 0055dced XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55dcedu; recomp_jump(c, 0x55dcefu); return;
}
__attribute__((noinline)) void fn_0055dcef(X86 *RECOMP_CTX c) {
    {   /* 0055dcef CMP DL,0x2 */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55dcf2u; recomp_jump(c, 0x55dcf7u); return; }  /* 0055dcf2 JNE 0x55dcf7 */
    c->eip = 0x55dcf2u; recomp_jump(c, 0x55dcf4u); return;
}
__attribute__((noinline)) void fn_0055dcf4(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0055dcf4 MOV dword ptr [ECX + 0x4],EAX */
    c->eip = 0x55dcf4u; recomp_jump(c, 0x55dcf7u); return;
}
__attribute__((noinline)) void fn_0055dcf7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0055dcf7 MOV EAX,dword ptr [ESI + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0055dcfa MOV dword ptr [ECX + 0x8],EAX */
    c->eip = 0x55dcfau; recomp_jump(c, 0x55dcfdu); return;
}
__attribute__((noinline)) void fn_0055dcfd(X86 *RECOMP_CTX c) {
    {   /* 0055dcfd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055dcfe RET 0x4 */
}
__attribute__((noinline)) void fn_0055dd10(X86 *RECOMP_CTX c) {
    {   /* 0055dd10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055dd11 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0055dd12 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0055dd16 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0055dd18 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x55dd1au; recomp_jump(c, 0x55dd23u); return; }  /* 0055dd1a JNE 0x55dd23 */
    c->eip = 0x55dd1au; recomp_jump(c, 0x55dd1cu); return;
}
__attribute__((noinline)) void fn_0055dd1c(X86 *RECOMP_CTX c) {
    {   /* 0055dd1c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055dd1d MOV AL,0x1 */
    {   /* 0055dd1f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055dd20 RET 0x4 */
}
__attribute__((noinline)) void fn_0055dd23(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0055dd23 MOV CL,byte ptr [EDI] */
    {   /* 0055dd25 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055dd26 MOV BL,byte ptr [ESI] */
    {   /* 0055dd28 CMP BL,CL */
        uint32_t a_ = (uint8_t)c->r[3], b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55dd2au; recomp_jump(c, 0x55dd34u); return; }  /* 0055dd2a JE 0x55dd34 */
    c->eip = 0x55dd2au; recomp_jump(c, 0x55dd2cu); return;
}
__attribute__((noinline)) void fn_0055dd2c(X86 *RECOMP_CTX c) {
    {   /* 0055dd2c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055dd2d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055dd2e MOV AL,0x1 */
    {   /* 0055dd30 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055dd31 RET 0x4 */
}
__attribute__((noinline)) void fn_0055dd34(X86 *RECOMP_CTX c) {
    {   /* 0055dd34 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55dd36u; recomp_jump(c, 0x55dd3du); return; }  /* 0055dd36 JNE 0x55dd3d */
    c->eip = 0x55dd36u; recomp_jump(c, 0x55dd38u); return;
}
__attribute__((noinline)) void fn_0055dd38(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0055dd38 MOV EDX,dword ptr [ESI + 0x4] */
    c->eip = 0x55dd3bu; recomp_jump(c, 0x55dd3fu); return;  /* 0055dd3b JMP 0x55dd3f */
}
__attribute__((noinline)) void fn_0055dd3d(X86 *RECOMP_CTX c) {
    {   /* 0055dd3d XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55dd3du; recomp_jump(c, 0x55dd3fu); return;
}
__attribute__((noinline)) void fn_0055dd3f(X86 *RECOMP_CTX c) {
    {   /* 0055dd3f TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55dd41u; recomp_jump(c, 0x55dd48u); return; }  /* 0055dd41 JNE 0x55dd48 */
    c->eip = 0x55dd41u; recomp_jump(c, 0x55dd43u); return;
}
__attribute__((noinline)) void fn_0055dd43(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0055dd43 MOV EAX,dword ptr [EDI + 0x4] */
    c->eip = 0x55dd46u; recomp_jump(c, 0x55dd4au); return;  /* 0055dd46 JMP 0x55dd4a */
}
__attribute__((noinline)) void fn_0055dd48(X86 *RECOMP_CTX c) {
    {   /* 0055dd48 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55dd48u; recomp_jump(c, 0x55dd4au); return;
}
__attribute__((noinline)) void fn_0055dd4a(X86 *RECOMP_CTX c) {
    {   /* 0055dd4a CMP EDX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x55dd4cu; recomp_jump(c, 0x55dd2cu); return; }  /* 0055dd4c JNE 0x55dd2c */
    c->eip = 0x55dd4cu; recomp_jump(c, 0x55dd4eu); return;
}
__attribute__((noinline)) void fn_0055dd4e(X86 *RECOMP_CTX c) {
    {   /* 0055dd4e CMP BL,0x1 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55dd51u; recomp_jump(c, 0x55dd58u); return; }  /* 0055dd51 JNE 0x55dd58 */
    c->eip = 0x55dd51u; recomp_jump(c, 0x55dd53u); return;
}
__attribute__((noinline)) void fn_0055dd53(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0055dd53 MOV EDX,dword ptr [ESI + 0x4] */
    c->eip = 0x55dd56u; recomp_jump(c, 0x55dd5au); return;  /* 0055dd56 JMP 0x55dd5a */
}
__attribute__((noinline)) void fn_0055dd58(X86 *RECOMP_CTX c) {
    {   /* 0055dd58 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55dd58u; recomp_jump(c, 0x55dd5au); return;
}
__attribute__((noinline)) void fn_0055dd5a(X86 *RECOMP_CTX c) {
    {   /* 0055dd5a CMP CL,0x1 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55dd5du; recomp_jump(c, 0x55dd64u); return; }  /* 0055dd5d JNE 0x55dd64 */
    c->eip = 0x55dd5du; recomp_jump(c, 0x55dd5fu); return;
}
__attribute__((noinline)) void fn_0055dd5f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0055dd5f MOV EAX,dword ptr [EDI + 0x4] */
    c->eip = 0x55dd62u; recomp_jump(c, 0x55dd66u); return;  /* 0055dd62 JMP 0x55dd66 */
}
__attribute__((noinline)) void fn_0055dd64(X86 *RECOMP_CTX c) {
    {   /* 0055dd64 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55dd64u; recomp_jump(c, 0x55dd66u); return;
}
__attribute__((noinline)) void fn_0055dd66(X86 *RECOMP_CTX c) {
    {   /* 0055dd66 CMP EDX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x55dd68u; recomp_jump(c, 0x55dd2cu); return; }  /* 0055dd68 JNE 0x55dd2c */
    c->eip = 0x55dd68u; recomp_jump(c, 0x55dd6au); return;
}
__attribute__((noinline)) void fn_0055dd6a(X86 *RECOMP_CTX c) {
    {   /* 0055dd6a CMP BL,0x2 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55dd6du; recomp_jump(c, 0x55dd74u); return; }  /* 0055dd6d JNE 0x55dd74 */
    c->eip = 0x55dd6du; recomp_jump(c, 0x55dd6fu); return;
}
__attribute__((noinline)) void fn_0055dd6f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0055dd6f MOV EDX,dword ptr [ESI + 0x4] */
    c->eip = 0x55dd72u; recomp_jump(c, 0x55dd76u); return;  /* 0055dd72 JMP 0x55dd76 */
}
__attribute__((noinline)) void fn_0055dd74(X86 *RECOMP_CTX c) {
    {   /* 0055dd74 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55dd74u; recomp_jump(c, 0x55dd76u); return;
}
__attribute__((noinline)) void fn_0055dd76(X86 *RECOMP_CTX c) {
    {   /* 0055dd76 CMP CL,0x2 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55dd79u; recomp_jump(c, 0x55dd80u); return; }  /* 0055dd79 JNE 0x55dd80 */
    c->eip = 0x55dd79u; recomp_jump(c, 0x55dd7bu); return;
}
__attribute__((noinline)) void fn_0055dd7b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0055dd7b MOV EAX,dword ptr [EDI + 0x4] */
    c->eip = 0x55dd7eu; recomp_jump(c, 0x55dd82u); return;  /* 0055dd7e JMP 0x55dd82 */
}
__attribute__((noinline)) void fn_0055dd80(X86 *RECOMP_CTX c) {
    {   /* 0055dd80 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55dd80u; recomp_jump(c, 0x55dd82u); return;
}
__attribute__((noinline)) void fn_0055dd82(X86 *RECOMP_CTX c) {
    {   /* 0055dd82 CMP EDX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x55dd84u; recomp_jump(c, 0x55dd2cu); return; }  /* 0055dd84 JNE 0x55dd2c */
    c->eip = 0x55dd84u; recomp_jump(c, 0x55dd86u); return;
}
__attribute__((noinline)) void fn_0055dd86(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0055dd86 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0055dd89 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0055dd8c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055dd8d CMP EAX,ECX */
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
    {   /* 0055dd8f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0055dd90 SETNE AL */
    {   /* 0055dd93 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055dd94 RET 0x4 */
}
__attribute__((noinline)) void fn_0055dda0(X86 *RECOMP_CTX c) {
    {   /* 0055dda0 SUB ESP,0xc */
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
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0055dda3 MOV EDX,dword ptr [ECX + 0x8] */
    {   /* 0055dda6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 0055dda8 MOV dword ptr [ESP],EAX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0055ddab MOV dword ptr [ESP + 0x4],EAX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0055ddaf MOV dword ptr [ESP + 0x8],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0055ddb3 MOV AL,byte ptr [ECX] */
    {   /* 0055ddb5 CMP AL,0x1 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[2]));  /* 0055ddb7 MOV dword ptr [ESP + 0x8],EDX */
    wr8(c->r[4], (uint8_t)((uint8_t)c->r[0]));  /* 0055ddbb MOV byte ptr [ESP],AL */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x55ddbeu; recomp_jump(c, 0x55dde0u); return; }  /* 0055ddbe JBE 0x55dde0 */
    c->eip = 0x55ddbeu; recomp_jump(c, 0x55ddc0u); return;
}
__attribute__((noinline)) void fn_0055ddc0(X86 *RECOMP_CTX c) {
    {   /* 0055ddc0 CMP AL,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x55ddc2u; recomp_jump(c, 0x55ddeeu); return; }  /* 0055ddc2 JNE 0x55ddee */
    c->eip = 0x55ddc2u; recomp_jump(c, 0x55ddc4u); return;
}
__attribute__((noinline)) void fn_0055ddc4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0055ddc4 MOV ECX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 0055ddc7 MOV dword ptr [ESP + 0x4],ECX */
    {   /* 0055ddcb PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x4u);  /* 0055ddcd LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 0055ddd1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ddd2 PUSH 0x54445450 */
        uint32_t v_ = 0x54445450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ddd7 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55dddcu);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x55ddd7u; recomp_jump(c, 0x55dddcu); return;
}
__attribute__((noinline)) void fn_0055dddc(X86 *RECOMP_CTX c) {
    {   /* 0055dddc ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055dddf RET */
}
__attribute__((noinline)) void fn_0055dde0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0055dde0 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0055dde3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55dde5u; recomp_jump(c, 0x55ddeeu); return; }  /* 0055dde5 JE 0x55ddee */
    c->eip = 0x55dde5u; recomp_jump(c, 0x55dde7u); return;
}
__attribute__((noinline)) void fn_0055dde7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0055dde7 MOV EAX,dword ptr [ECX + 0xc] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0055ddea MOV dword ptr [ESP + 0x4],EAX */
    c->eip = 0x55ddeau; recomp_jump(c, 0x55ddeeu); return;
}
__attribute__((noinline)) void fn_0055ddee(X86 *RECOMP_CTX c) {
    {   /* 0055ddee PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x4u);  /* 0055ddf0 LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 0055ddf4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ddf5 PUSH 0x54445450 */
        uint32_t v_ = 0x54445450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ddfa CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ddffu);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x55ddfau; recomp_jump(c, 0x55ddffu); return;
}
__attribute__((noinline)) void fn_0055ddff(X86 *RECOMP_CTX c) {
    {   /* 0055ddff ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055de02 RET */
}
__attribute__((noinline)) void fn_0055de10(X86 *RECOMP_CTX c) {
    {   /* 0055de10 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055de11 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055de12 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0055de13 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[6] = c->r[1];  /* 0055de17 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055de19 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0055de1c PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055de1e MOV ECX,EDI */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0055de20 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0055de24 CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x55de29u);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x55de24u; recomp_jump(c, 0x55de29u); return;
}
__attribute__((noinline)) void fn_0055de29(X86 *RECOMP_CTX c) {
    {   /* 0055de29 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0055de2a LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0055de2e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055de2f CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x55de34u);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x55de2fu; recomp_jump(c, 0x55de34u); return;
}
__attribute__((noinline)) void fn_0055de34(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8(c->r[6]));  /* 0055de34 MOVZX EAX,byte ptr [ESI] */
    {   /* 0055de37 ADD ESP,0x8 */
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
    {   /* 0055de3a SUB EAX,0x0 */
        uint32_t a_ = c->r[0], b_ = 0x0u;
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
    if (c->eflags_zf) { c->eip = 0x55de3du; recomp_jump(c, 0x55dec8u); return; }  /* 0055de3d JE 0x55dec8 */
    c->eip = 0x55de3du; recomp_jump(c, 0x55de43u); return;
}
__attribute__((noinline)) void fn_0055de43(X86 *RECOMP_CTX c) {
    {   /* 0055de43 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x55de44u; recomp_jump(c, 0x55df53u); return; }  /* 0055de44 JNE 0x55df53 */
    c->eip = 0x55de44u; recomp_jump(c, 0x55de4au); return;
}
__attribute__((noinline)) void fn_0055de4a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0055de4a MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 0055de4e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055de4f CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x55de54u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x55de4fu; recomp_jump(c, 0x55de54u); return;
}
__attribute__((noinline)) void fn_0055de54(X86 *RECOMP_CTX c) {
    {   /* 0055de54 ADD ESP,0x4 */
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
    {   /* 0055de57 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0055de59 MOV dword ptr [ESI + 0x4],EAX */
    if (!c->eflags_zf) { c->eip = 0x55de5cu; recomp_jump(c, 0x55df53u); return; }  /* 0055de5c JNE 0x55df53 */
    c->eip = 0x55de5cu; recomp_jump(c, 0x55de62u); return;
}
__attribute__((noinline)) void fn_0055de62(X86 *RECOMP_CTX c) {
    {   /* 0055de62 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55de64u; recomp_jump(c, 0x55deb0u); return; }  /* 0055de64 JE 0x55deb0 */
    c->eip = 0x55de64u; recomp_jump(c, 0x55de66u); return;
}
__attribute__((noinline)) void fn_0055de66(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055de66 MOV ECX,EDI */
    {   /* 0055de68 CALL 0x404640 */
        c->r[4] -= 4; wr32(c->r[4], 0x55de6du);
        recomp_call(c, 0x404640u);
    }
    c->eip = 0x55de68u; recomp_jump(c, 0x55de6du); return;
}
__attribute__((noinline)) void fn_0055de6d(X86 *RECOMP_CTX c) {
    {   /* 0055de6d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55de6fu; recomp_jump(c, 0x55de94u); return; }  /* 0055de6f JE 0x55de94 */
    c->eip = 0x55de6fu; recomp_jump(c, 0x55de71u); return;
}
__attribute__((noinline)) void fn_0055de71(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0055de71 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0055de73 MOV ECX,EDI */
    {   /* 0055de75 CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55de7bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55de75u; recomp_jump(c, 0x55de7bu); return;
}
__attribute__((noinline)) void fn_0055de7b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0055de7b MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0055de7f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055de80 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055de81 PUSH 0xa23f40 */
        uint32_t v_ = 0xa23f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055de86 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55de8bu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55de86u; recomp_jump(c, 0x55de8bu); return;
}
__attribute__((noinline)) void fn_0055de8b(X86 *RECOMP_CTX c) {
    {   /* 0055de8b ADD ESP,0xc */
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
    {   /* 0055de8e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055de8f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055de90 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055de91 RET 0x4 */
}
__attribute__((noinline)) void fn_0055de94(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0xcu));  /* 0055de94 MOV EDX,dword ptr [EDI + 0xc] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0055de97 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0055de9b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055de9c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055de9d PUSH 0xa23ef8 */
        uint32_t v_ = 0xa23ef8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055dea2 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55dea7u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55dea2u; recomp_jump(c, 0x55dea7u); return;
}
__attribute__((noinline)) void fn_0055dea7(X86 *RECOMP_CTX c) {
    {   /* 0055dea7 ADD ESP,0xc */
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
    {   /* 0055deaa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055deab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055deac POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055dead RET 0x4 */
}
__attribute__((noinline)) void fn_0055deb0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0055deb0 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0055deb4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055deb5 PUSH 0xa23eb8 */
        uint32_t v_ = 0xa23eb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055deba CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55debfu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55debau; recomp_jump(c, 0x55debfu); return;
}
__attribute__((noinline)) void fn_0055debf(X86 *RECOMP_CTX c) {
    {   /* 0055debf ADD ESP,0x8 */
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
    {   /* 0055dec2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055dec3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055dec4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055dec5 RET 0x4 */
}
__attribute__((noinline)) void fn_0055dec8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0055dec8 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 0055decc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055dece PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ded3 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ded8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055deda PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055dedb CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x55dee0u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x55dedbu; recomp_jump(c, 0x55dee0u); return;
}
__attribute__((noinline)) void fn_0055dee0(X86 *RECOMP_CTX c) {
    {   /* 0055dee0 ADD ESP,0x4 */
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
    {   /* 0055dee3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055dee4 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x55dee9u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x55dee4u; recomp_jump(c, 0x55dee9u); return;
}
__attribute__((noinline)) void fn_0055dee9(X86 *RECOMP_CTX c) {
    {   /* 0055dee9 ADD ESP,0x14 */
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
    {   /* 0055deec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0055deee MOV dword ptr [ESI + 0x4],EAX */
    if (!c->eflags_zf) { c->eip = 0x55def1u; recomp_jump(c, 0x55df53u); return; }  /* 0055def1 JNE 0x55df53 */
    c->eip = 0x55def1u; recomp_jump(c, 0x55def3u); return;
}
__attribute__((noinline)) void fn_0055def3(X86 *RECOMP_CTX c) {
    {   /* 0055def3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55def5u; recomp_jump(c, 0x55df41u); return; }  /* 0055def5 JE 0x55df41 */
    c->eip = 0x55def5u; recomp_jump(c, 0x55def7u); return;
}
__attribute__((noinline)) void fn_0055def7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055def7 MOV ECX,EDI */
    {   /* 0055def9 CALL 0x404640 */
        c->r[4] -= 4; wr32(c->r[4], 0x55defeu);
        recomp_call(c, 0x404640u);
    }
    c->eip = 0x55def9u; recomp_jump(c, 0x55defeu); return;
}
__attribute__((noinline)) void fn_0055defe(X86 *RECOMP_CTX c) {
    {   /* 0055defe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55df00u; recomp_jump(c, 0x55df25u); return; }  /* 0055df00 JE 0x55df25 */
    c->eip = 0x55df00u; recomp_jump(c, 0x55df02u); return;
}
__attribute__((noinline)) void fn_0055df02(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0055df02 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0055df04 MOV ECX,EDI */
    {   /* 0055df06 CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55df0cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55df06u; recomp_jump(c, 0x55df0cu); return;
}
__attribute__((noinline)) void fn_0055df0c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0055df0c MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0055df10 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055df11 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055df12 PUSH 0xa23e70 */
        uint32_t v_ = 0xa23e70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055df17 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55df1cu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55df17u; recomp_jump(c, 0x55df1cu); return;
}
__attribute__((noinline)) void fn_0055df1c(X86 *RECOMP_CTX c) {
    {   /* 0055df1c ADD ESP,0xc */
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
    {   /* 0055df1f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055df20 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055df21 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055df22 RET 0x4 */
}
__attribute__((noinline)) void fn_0055df25(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0xcu));  /* 0055df25 MOV EDX,dword ptr [EDI + 0xc] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0055df28 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0055df2c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055df2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055df2e PUSH 0xa23e28 */
        uint32_t v_ = 0xa23e28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055df33 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55df38u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55df33u; recomp_jump(c, 0x55df38u); return;
}
__attribute__((noinline)) void fn_0055df38(X86 *RECOMP_CTX c) {
    {   /* 0055df38 ADD ESP,0xc */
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
    {   /* 0055df3b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055df3c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055df3d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055df3e RET 0x4 */
}
__attribute__((noinline)) void fn_0055df41(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0055df41 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0055df45 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055df46 PUSH 0xa23de0 */
        uint32_t v_ = 0xa23de0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055df4b CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55df50u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55df4bu; recomp_jump(c, 0x55df50u); return;
}
__attribute__((noinline)) void fn_0055df50(X86 *RECOMP_CTX c) {
    {   /* 0055df50 ADD ESP,0x8 */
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
    c->eip = 0x55df50u; recomp_jump(c, 0x55df53u); return;
}
__attribute__((noinline)) void fn_0055df53(X86 *RECOMP_CTX c) {
    {   /* 0055df53 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055df54 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055df55 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055df56 RET 0x4 */
}
__attribute__((noinline)) void fn_0055df60(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0055df60 MOV CL,byte ptr [ECX] */
    {   /* 0055df62 CMP CL,0x1 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x5u;  /* 0055df65 MOV EAX,0x5 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x55df6au; recomp_jump(c, 0x55df71u); return; }  /* 0055df6a JBE 0x55df71 */
    c->eip = 0x55df6au; recomp_jump(c, 0x55df6cu); return;
}
__attribute__((noinline)) void fn_0055df6c(X86 *RECOMP_CTX c) {
    {   /* 0055df6c CMP CL,0x2 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55df6fu; recomp_jump(c, 0x55df76u); return; }  /* 0055df6f JNE 0x55df76 */
    c->eip = 0x55df6fu; recomp_jump(c, 0x55df71u); return;
}
__attribute__((noinline)) void fn_0055df71(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9u;  /* 0055df71 MOV EAX,0x9 */
    c->eip = 0x55df71u; recomp_jump(c, 0x55df76u); return;
}
__attribute__((noinline)) void fn_0055df76(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055df76 RET */
}
__attribute__((noinline)) void fn_0055df80(X86 *RECOMP_CTX c) {
    {   /* 0055df80 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055df81 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055df82 MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0055df84 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055df8a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055df8c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055df8d CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55df92u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55df8du; recomp_jump(c, 0x55df92u); return;
}
__attribute__((noinline)) void fn_0055df92(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055df92 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055df98 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 0055df9a LEA EAX,dword ptr [ESI + 0x8] */
    {   /* 0055df9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055df9e CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55dfa3u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55df9eu; recomp_jump(c, 0x55dfa3u); return;
}
__attribute__((noinline)) void fn_0055dfa3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055dfa3 MOV AL,byte ptr [ESI] */
    {   /* 0055dfa5 CMP AL,0x1 */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x55dfa7u; recomp_jump(c, 0x55dfc1u); return; }  /* 0055dfa7 JBE 0x55dfc1 */
    c->eip = 0x55dfa7u; recomp_jump(c, 0x55dfa9u); return;
}
__attribute__((noinline)) void fn_0055dfa9(X86 *RECOMP_CTX c) {
    {   /* 0055dfa9 CMP AL,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x55dfabu; recomp_jump(c, 0x55dfe9u); return; }  /* 0055dfab JNE 0x55dfe9 */
    c->eip = 0x55dfabu; recomp_jump(c, 0x55dfadu); return;
}
__attribute__((noinline)) void fn_0055dfad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055dfad MOV ECX,dword ptr [0xad7800] */
    {   /* 0055dfb3 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055dfb5 ADD ESI,0x4 */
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
    {   /* 0055dfb8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055dfb9 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55dfbeu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55dfb9u; recomp_jump(c, 0x55dfbeu); return;
}
__attribute__((noinline)) void fn_0055dfbe(X86 *RECOMP_CTX c) {
    {   /* 0055dfbe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055dfbf POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055dfc0 RET */
}
__attribute__((noinline)) void fn_0055dfc1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0055dfc1 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0055dfc4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(0x0u));  /* 0055dfc6 MOV dword ptr [ESP + 0x4],0x0 */
    if (c->eflags_zf) { c->eip = 0x55dfceu; recomp_jump(c, 0x55dfd7u); return; }  /* 0055dfce JE 0x55dfd7 */
    c->eip = 0x55dfceu; recomp_jump(c, 0x55dfd0u); return;
}
__attribute__((noinline)) void fn_0055dfd0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0055dfd0 MOV ECX,dword ptr [ESI + 0xc] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 0055dfd3 MOV dword ptr [ESP + 0x4],ECX */
    c->eip = 0x55dfd3u; recomp_jump(c, 0x55dfd7u); return;
}
__attribute__((noinline)) void fn_0055dfd7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055dfd7 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055dfdd PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x8u);  /* 0055dfdf LEA EDX,dword ptr [ESP + 0x8] */
    {   /* 0055dfe3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055dfe4 CALL 0x45a020 */
        c->r[4] -= 4; wr32(c->r[4], 0x55dfe9u);
        recomp_call(c, 0x45a020u);
    }
    c->eip = 0x55dfe4u; recomp_jump(c, 0x55dfe9u); return;
}
__attribute__((noinline)) void fn_0055dfe9(X86 *RECOMP_CTX c) {
    {   /* 0055dfe9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055dfea POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055dfeb RET */
}
__attribute__((noinline)) void fn_0055dff0(X86 *RECOMP_CTX c) {
    {   /* 0055dff0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055dff1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055dff2 MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0055dff4 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055dffa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055dffc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055dffd CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e002u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x55dffdu; recomp_jump(c, 0x55e002u); return;
}
__attribute__((noinline)) void fn_0055e002(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055e002 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055e008 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 0055e00a LEA EAX,dword ptr [ESI + 0x8] */
    {   /* 0055e00d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e00e CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e013u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x55e00eu; recomp_jump(c, 0x55e013u); return;
}
__attribute__((noinline)) void fn_0055e013(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055e013 MOV AL,byte ptr [ESI] */
    {   /* 0055e015 CMP AL,0x1 */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x55e017u; recomp_jump(c, 0x55e031u); return; }  /* 0055e017 JBE 0x55e031 */
    c->eip = 0x55e017u; recomp_jump(c, 0x55e019u); return;
}
__attribute__((noinline)) void fn_0055e019(X86 *RECOMP_CTX c) {
    {   /* 0055e019 CMP AL,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x55e01bu; recomp_jump(c, 0x55e04au); return; }  /* 0055e01b JNE 0x55e04a */
    c->eip = 0x55e01bu; recomp_jump(c, 0x55e01du); return;
}
__attribute__((noinline)) void fn_0055e01d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055e01d MOV ECX,dword ptr [0xad7800] */
    {   /* 0055e023 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e025 ADD ESI,0x4 */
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
    {   /* 0055e028 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e029 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e02eu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x55e029u; recomp_jump(c, 0x55e02eu); return;
}
__attribute__((noinline)) void fn_0055e02e(X86 *RECOMP_CTX c) {
    {   /* 0055e02e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055e02f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e030 RET */
}
__attribute__((noinline)) void fn_0055e031(X86 *RECOMP_CTX c) {
    {   /* 0055e031 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 0055e033 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0055e037 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0055e038 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055e03e CALL 0x457560 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e043u);
        recomp_call(c, 0x457560u);
    }
    c->eip = 0x55e03eu; recomp_jump(c, 0x55e043u); return;
}
__attribute__((noinline)) void fn_0055e043(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0055e043 MOV EDX,dword ptr [ESP + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0055e047 MOV dword ptr [ESI + 0x4],EDX */
    c->eip = 0x55e047u; recomp_jump(c, 0x55e04au); return;
}
__attribute__((noinline)) void fn_0055e04a(X86 *RECOMP_CTX c) {
    {   /* 0055e04a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055e04b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e04c RET */
}
__attribute__((noinline)) void fn_0055e050(X86 *RECOMP_CTX c) {
    {   /* 0055e050 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055e051 MOV ESI,ECX */
    {   /* 0055e053 CMP byte ptr [ESI],0x1 */
        uint32_t ad_ = c->r[6];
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x55e056u; recomp_jump(c, 0x55e067u); return; }  /* 0055e056 JA 0x55e067 */
    c->eip = 0x55e056u; recomp_jump(c, 0x55e058u); return;
}
__attribute__((noinline)) void fn_0055e058(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055e058 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0055e05b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e05c CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e061u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x55e05cu; recomp_jump(c, 0x55e061u); return;
}
__attribute__((noinline)) void fn_0055e061(X86 *RECOMP_CTX c) {
    {   /* 0055e061 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0055e064 MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x55e064u; recomp_jump(c, 0x55e067u); return;
}
__attribute__((noinline)) void fn_0055e067(X86 *RECOMP_CTX c) {
    {   /* 0055e067 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e068 RET */
}
__attribute__((noinline)) void fn_0055e070(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0055e070 MOV EDX,dword ptr [ESP + 0x4] */
    c->r[0] = c->r[1];  /* 0055e074 MOV EAX,ECX */
    c->r[1] = (uint32_t)(rd8(c->r[2]));  /* 0055e076 MOVZX ECX,byte ptr [EDX] */
    {   /* 0055e079 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (uint32_t)(rd8(c->r[0]));  /* 0055e07a MOVZX ESI,byte ptr [EAX] */
    {   /* 0055e07d CMP ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e07fu; recomp_jump(c, 0x55e095u); return; }  /* 0055e07f JE 0x55e095 */
    c->eip = 0x55e07fu; recomp_jump(c, 0x55e081u); return;
}
__attribute__((noinline)) void fn_0055e081(X86 *RECOMP_CTX c) {
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[1]));  /* 0055e081 MOV byte ptr [EAX],CL */
    c->r[1] = (uint32_t)((uint8_t)c->r[1]);  /* 0055e083 MOVZX ECX,CL */
    {   /* 0055e086 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055e088 SUB ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x55e08au; recomp_jump(c, 0x55e092u); return; }  /* 0055e08a JE 0x55e092 */
    c->eip = 0x55e08au; recomp_jump(c, 0x55e08cu); return;
}
__attribute__((noinline)) void fn_0055e08c(X86 *RECOMP_CTX c) {
    {   /* 0055e08c DEC ECX */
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
    if (c->eflags_zf) { c->eip = 0x55e08du; recomp_jump(c, 0x55e092u); return; }  /* 0055e08d JE 0x55e092 */
    c->eip = 0x55e08du; recomp_jump(c, 0x55e08fu); return;
}
__attribute__((noinline)) void fn_0055e08f(X86 *RECOMP_CTX c) {
    {   /* 0055e08f DEC ECX */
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
    if (!c->eflags_zf) { c->eip = 0x55e090u; recomp_jump(c, 0x55e095u); return; }  /* 0055e090 JNE 0x55e095 */
    c->eip = 0x55e090u; recomp_jump(c, 0x55e092u); return;
}
__attribute__((noinline)) void fn_0055e092(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[6]));  /* 0055e092 MOV dword ptr [EAX + 0x4],ESI */
    c->eip = 0x55e092u; recomp_jump(c, 0x55e095u); return;
}
__attribute__((noinline)) void fn_0055e095(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 0055e095 MOV ECX,dword ptr [EDX + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0055e098 MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0055e09b MOV CL,byte ptr [EAX] */
    {   /* 0055e09d CMP CL,0x1 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055e0a0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x55e0a1u; recomp_jump(c, 0x55e0b1u); return; }  /* 0055e0a1 JBE 0x55e0b1 */
    c->eip = 0x55e0a1u; recomp_jump(c, 0x55e0a3u); return;
}
__attribute__((noinline)) void fn_0055e0a3(X86 *RECOMP_CTX c) {
    {   /* 0055e0a3 CMP CL,0x2 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e0a6u; recomp_jump(c, 0x55e0b7u); return; }  /* 0055e0a6 JNE 0x55e0b7 */
    c->eip = 0x55e0a6u; recomp_jump(c, 0x55e0a8u); return;
}
__attribute__((noinline)) void fn_0055e0a8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[2] + 0x4u));  /* 0055e0a8 MOV EDX,dword ptr [EDX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0055e0ab MOV dword ptr [EAX + 0x4],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055e0ae RET 0x4 */
}
__attribute__((noinline)) void fn_0055e0b1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 0055e0b1 MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0055e0b4 MOV dword ptr [EAX + 0x4],ECX */
    c->eip = 0x55e0b4u; recomp_jump(c, 0x55e0b7u); return;
}
__attribute__((noinline)) void fn_0055e0b7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055e0b7 RET 0x4 */
}
__attribute__((noinline)) void fn_0055e0c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055e0c0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0055e0c4 CMP EAX,dword ptr [0xae1058] */
        uint32_t a_ = c->r[0], b_ = rd32(0xae1058u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x55e0cau; recomp_jump(c, 0x55e0cfu); return; }  /* 0055e0ca JGE 0x55e0cf */
    c->eip = 0x55e0cau; recomp_jump(c, 0x55e0ccu); return;
}
__attribute__((noinline)) void fn_0055e0cc(X86 *RECOMP_CTX c) {
    {   /* 0055e0cc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e0ce RET */
}
__attribute__((noinline)) void fn_0055e0cf(X86 *RECOMP_CTX c) {
    {   /* 0055e0cf CMP EAX,dword ptr [0xae1098] */
        uint32_t a_ = c->r[0], b_ = rd32(0xae1098u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x55e0d5u; recomp_jump(c, 0x55e0ddu); return; }  /* 0055e0d5 JGE 0x55e0dd */
    c->eip = 0x55e0d5u; recomp_jump(c, 0x55e0d7u); return;
}
__attribute__((noinline)) void fn_0055e0d7(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0055e0d7 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e0dc RET */
}
__attribute__((noinline)) void fn_0055e0dd(X86 *RECOMP_CTX c) {
    {   /* 0055e0dd CMP EAX,dword ptr [0xae1078] */
        uint32_t a_ = c->r[0], b_ = rd32(0xae1078u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x55e0e3u; recomp_jump(c, 0x55e0ebu); return; }  /* 0055e0e3 JGE 0x55e0eb */
    c->eip = 0x55e0e3u; recomp_jump(c, 0x55e0e5u); return;
}
__attribute__((noinline)) void fn_0055e0e5(X86 *RECOMP_CTX c) {
    c->r[0] = 0x2u;  /* 0055e0e5 MOV EAX,0x2 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e0ea RET */
}
__attribute__((noinline)) void fn_0055e0eb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xae1090u);  /* 0055e0eb MOV EDX,dword ptr [0xae1090] */
    {   /* 0055e0f1 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055e0f3 CMP EAX,EDX */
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
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_sf == c->eflags_of) ? 1u : 0u) & 0xffu);  /* 0055e0f5 SETGE CL */
    {   /* 0055e0f8 ADD ECX,0x3 */
        uint32_t a_ = c->r[1], b_ = 0x3u;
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
    c->r[0] = c->r[1];  /* 0055e0fb MOV EAX,ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e0fd RET */
}
__attribute__((noinline)) void fn_0055e100(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055e100 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0055e104 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x55e106u; recomp_jump(c, 0x55e11bu); return; }  /* 0055e106 JL 0x55e11b */
    c->eip = 0x55e106u; recomp_jump(c, 0x55e108u); return;
}
__attribute__((noinline)) void fn_0055e108(X86 *RECOMP_CTX c) {
    {   /* 0055e108 CMP EAX,0x5 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x55e10bu; recomp_jump(c, 0x55e11bu); return; }  /* 0055e10b JGE 0x55e11b */
    c->eip = 0x55e10bu; recomp_jump(c, 0x55e10du); return;
}
__attribute__((noinline)) void fn_0055e10d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] * 4u + 0xabe190u));  /* 0055e10d MOV EAX,dword ptr [EAX*0x4 + 0xabe190] */
    {   /* 0055e114 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e116u; recomp_jump(c, 0x55e11bu); return; }  /* 0055e116 JE 0x55e11b */
    c->eip = 0x55e116u; recomp_jump(c, 0x55e118u); return;
}
__attribute__((noinline)) void fn_0055e118(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0055e118 MOV EAX,dword ptr [EAX] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e11a RET */
}
__attribute__((noinline)) void fn_0055e11b(X86 *RECOMP_CTX c) {
    {   /* 0055e11b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e11d RET */
}
__attribute__((noinline)) void fn_0055e120(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055e120 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0055e124 CMP EAX,0x4 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x55e127u; recomp_jump(c, 0x55e14bu); return; }  /* 0055e127 JA 0x55e14b */
    c->eip = 0x55e127u; recomp_jump(c, 0x55e129u); return;
}
__attribute__((noinline)) void fn_0055e129(X86 *RECOMP_CTX c) {
    {   /* 0055e129 JMP dword ptr [EAX*0x4 + 0x55e154] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x55e154u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0055e130(X86 *RECOMP_CTX c) {
    {   /* 0055e130 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e132 RET */
}
__attribute__((noinline)) void fn_0055e133(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae1058u);  /* 0055e133 MOV EAX,dword ptr [0xae1058] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e138 RET */
}
__attribute__((noinline)) void fn_0055e139(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae1098u);  /* 0055e139 MOV EAX,dword ptr [0xae1098] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e13e RET */
}
__attribute__((noinline)) void fn_0055e13f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae1078u);  /* 0055e13f MOV EAX,dword ptr [0xae1078] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e144 RET */
}
__attribute__((noinline)) void fn_0055e145(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae1090u);  /* 0055e145 MOV EAX,dword ptr [0xae1090] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e14a RET */
}
__attribute__((noinline)) void fn_0055e14b(X86 *RECOMP_CTX c) {
    c->r[0] = 0x64u;  /* 0055e14b MOV EAX,0x64 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e150 RET */
}
__attribute__((noinline)) void fn_0055e170(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055e170 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0055e174 CMP EAX,0x5 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x55e177u; recomp_jump(c, 0x55e1edu); return; }  /* 0055e177 JA 0x55e1ed */
    c->eip = 0x55e177u; recomp_jump(c, 0x55e179u); return;
}
__attribute__((noinline)) void fn_0055e179(X86 *RECOMP_CTX c) {
    {   /* 0055e179 JMP dword ptr [EAX*0x4 + 0x55e1f0] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x55e1f0u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0055e180(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0055e180 FLD float ptr [ESP + 0xc] */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0055e184 FLD float ptr [ESP + 0x8] */
    {   /* 0055e188 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0055e18a FNSTSW AX */
    {   /* 0055e18c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x55e18fu; recomp_jump(c, 0x55e1edu); return; }  /* 0055e18f JNP 0x55e1ed */
    c->eip = 0x55e18fu; recomp_jump(c, 0x55e191u); return;
}
__attribute__((noinline)) void fn_0055e191(X86 *RECOMP_CTX c) {
    {   /* 0055e191 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e193 RET */
}
__attribute__((noinline)) void fn_0055e194(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0055e194 FLD float ptr [ESP + 0xc] */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0055e198 FLD float ptr [ESP + 0x8] */
    {   /* 0055e19c FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0055e19e FNSTSW AX */
    {   /* 0055e1a0 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x55e1a3u; recomp_jump(c, 0x55e1edu); return; }  /* 0055e1a3 JP 0x55e1ed */
    c->eip = 0x55e1a3u; recomp_jump(c, 0x55e1a5u); return;
}
__attribute__((noinline)) void fn_0055e1a5(X86 *RECOMP_CTX c) {
    {   /* 0055e1a5 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e1a7 RET */
}
__attribute__((noinline)) void fn_0055e1a8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0055e1a8 FLD float ptr [ESP + 0x8] */
    {   /* 0055e1ac FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0055e1b0 FNSTSW AX */
    {   /* 0055e1b2 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x55e1b5u; recomp_jump(c, 0x55e1edu); return; }  /* 0055e1b5 JP 0x55e1ed */
    c->eip = 0x55e1b5u; recomp_jump(c, 0x55e1b7u); return;
}
__attribute__((noinline)) void fn_0055e1b7(X86 *RECOMP_CTX c) {
    {   /* 0055e1b7 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e1b9 RET */
}
__attribute__((noinline)) void fn_0055e1ba(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0055e1ba FLD float ptr [ESP + 0x8] */
    {   /* 0055e1be FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0055e1c2 FNSTSW AX */
    {   /* 0055e1c4 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x55e1c7u; recomp_jump(c, 0x55e1edu); return; }  /* 0055e1c7 JP 0x55e1ed */
    c->eip = 0x55e1c7u; recomp_jump(c, 0x55e1c9u); return;
}
__attribute__((noinline)) void fn_0055e1c9(X86 *RECOMP_CTX c) {
    {   /* 0055e1c9 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e1cb RET */
}
__attribute__((noinline)) void fn_0055e1cc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0055e1cc FLD float ptr [ESP + 0x8] */
    {   /* 0055e1d0 FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0055e1d4 FNSTSW AX */
    {   /* 0055e1d6 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e1d9u; recomp_jump(c, 0x55e1edu); return; }  /* 0055e1d9 JNE 0x55e1ed */
    c->eip = 0x55e1d9u; recomp_jump(c, 0x55e1dbu); return;
}
__attribute__((noinline)) void fn_0055e1db(X86 *RECOMP_CTX c) {
    {   /* 0055e1db XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e1dd RET */
}
__attribute__((noinline)) void fn_0055e1de(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0055e1de FLD float ptr [ESP + 0x8] */
    {   /* 0055e1e2 FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0055e1e6 FNSTSW AX */
    {   /* 0055e1e8 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e1ebu; recomp_jump(c, 0x55e1c9u); return; }  /* 0055e1eb JE 0x55e1c9 */
    c->eip = 0x55e1ebu; recomp_jump(c, 0x55e1edu); return;
}
__attribute__((noinline)) void fn_0055e1ed(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055e1ed MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e1ef RET */
}
__attribute__((noinline)) void fn_0055e210(X86 *RECOMP_CTX c) {
    {   /* 0055e210 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055e211 MOV ESI,ECX */
    {   /* 0055e213 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e215u; recomp_jump(c, 0x55e231u); return; }  /* 0055e215 JE 0x55e231 */
    c->eip = 0x55e215u; recomp_jump(c, 0x55e217u); return;
}
__attribute__((noinline)) void fn_0055e217(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055e217 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0055e21a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e21cu; recomp_jump(c, 0x55e223u); return; }  /* 0055e21c JNE 0x55e223 */
    c->eip = 0x55e21cu; recomp_jump(c, 0x55e21eu); return;
}
__attribute__((noinline)) void fn_0055e21e(X86 *RECOMP_CTX c) {
    {   /* 0055e21e CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x55e221u; recomp_jump(c, 0x55e231u); return; }  /* 0055e221 JE 0x55e231 */
    c->eip = 0x55e221u; recomp_jump(c, 0x55e223u); return;
}
__attribute__((noinline)) void fn_0055e223(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0055e223 MOV ECX,dword ptr [ESI] */
    {   /* 0055e225 CALL 0x55e890 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e22au);
        recomp_call(c, 0x55e890u);
    }
    c->eip = 0x55e225u; recomp_jump(c, 0x55e22au); return;
}
__attribute__((noinline)) void fn_0055e22a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0055e22a MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0055e22d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e22fu; recomp_jump(c, 0x55e217u); return; }  /* 0055e22f JNE 0x55e217 */
    c->eip = 0x55e22fu; recomp_jump(c, 0x55e231u); return;
}
__attribute__((noinline)) void fn_0055e231(X86 *RECOMP_CTX c) {
    {   /* 0055e231 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e232 RET */
}
__attribute__((noinline)) void fn_0055e240(X86 *RECOMP_CTX c) {
    {   /* 0055e240 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055e241 MOV ESI,ECX */
    {   /* 0055e243 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e245u; recomp_jump(c, 0x55e26cu); return; }  /* 0055e245 JE 0x55e26c */
    c->eip = 0x55e245u; recomp_jump(c, 0x55e247u); return;
}
__attribute__((noinline)) void fn_0055e247(X86 *RECOMP_CTX c) {
    {   /* 0055e247 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0055e248 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[4] = c->r[4];  /* 0055e24c LEA ESP,dword ptr [ESP] */
    c->eip = 0x55e24cu; recomp_jump(c, 0x55e250u); return;
}
__attribute__((noinline)) void fn_0055e250(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055e250 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0055e253 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e255u; recomp_jump(c, 0x55e25cu); return; }  /* 0055e255 JNE 0x55e25c */
    c->eip = 0x55e255u; recomp_jump(c, 0x55e257u); return;
}
__attribute__((noinline)) void fn_0055e257(X86 *RECOMP_CTX c) {
    {   /* 0055e257 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x55e25au; recomp_jump(c, 0x55e26bu); return; }  /* 0055e25a JE 0x55e26b */
    c->eip = 0x55e25au; recomp_jump(c, 0x55e25cu); return;
}
__attribute__((noinline)) void fn_0055e25c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0055e25c MOV ECX,dword ptr [ESI] */
    {   /* 0055e25e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e25f CALL 0x55ebe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e264u);
        recomp_call(c, 0x55ebe0u);
    }
    c->eip = 0x55e25fu; recomp_jump(c, 0x55e264u); return;
}
__attribute__((noinline)) void fn_0055e264(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0055e264 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0055e267 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e269u; recomp_jump(c, 0x55e250u); return; }  /* 0055e269 JNE 0x55e250 */
    c->eip = 0x55e269u; recomp_jump(c, 0x55e26bu); return;
}
__attribute__((noinline)) void fn_0055e26b(X86 *RECOMP_CTX c) {
    {   /* 0055e26b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x55e26bu; recomp_jump(c, 0x55e26cu); return;
}
__attribute__((noinline)) void fn_0055e26c(X86 *RECOMP_CTX c) {
    {   /* 0055e26c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055e26d RET 0x4 */
}
__attribute__((noinline)) void fn_0055e270(X86 *RECOMP_CTX c) {
    {   /* 0055e270 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e271 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0055e272 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0055e276 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0055e278 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x55e27au; recomp_jump(c, 0x55e2b4u); return; }  /* 0055e27a JE 0x55e2b4 */
    c->eip = 0x55e27au; recomp_jump(c, 0x55e27cu); return;
}
__attribute__((noinline)) void fn_0055e27c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0055e27c LEA ESP,dword ptr [ESP] */
    c->eip = 0x55e27cu; recomp_jump(c, 0x55e280u); return;
}
__attribute__((noinline)) void fn_0055e280(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0055e280 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0055e283 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e285u; recomp_jump(c, 0x55e28cu); return; }  /* 0055e285 JNE 0x55e28c */
    c->eip = 0x55e285u; recomp_jump(c, 0x55e287u); return;
}
__attribute__((noinline)) void fn_0055e287(X86 *RECOMP_CTX c) {
    {   /* 0055e287 CMP dword ptr [EDI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x55e28au; recomp_jump(c, 0x55e2b4u); return; }  /* 0055e28a JE 0x55e2b4 */
    c->eip = 0x55e28au; recomp_jump(c, 0x55e28cu); return;
}
__attribute__((noinline)) void fn_0055e28c(X86 *RECOMP_CTX c) {
    {   /* 0055e28c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e28eu; recomp_jump(c, 0x55e2c4u); return; }  /* 0055e28e JE 0x55e2c4 */
    c->eip = 0x55e28eu; recomp_jump(c, 0x55e290u); return;
}
__attribute__((noinline)) void fn_0055e290(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055e290 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0055e293 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e295u; recomp_jump(c, 0x55e29cu); return; }  /* 0055e295 JNE 0x55e29c */
    c->eip = 0x55e295u; recomp_jump(c, 0x55e297u); return;
}
__attribute__((noinline)) void fn_0055e297(X86 *RECOMP_CTX c) {
    {   /* 0055e297 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x55e29au; recomp_jump(c, 0x55e2c4u); return; }  /* 0055e29a JE 0x55e2c4 */
    c->eip = 0x55e29au; recomp_jump(c, 0x55e29cu); return;
}
__attribute__((noinline)) void fn_0055e29c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0055e29c MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32(c->r[6]);  /* 0055e29e MOV ECX,dword ptr [ESI] */
    {   /* 0055e2a0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e2a1 CALL 0x55e770 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e2a6u);
        recomp_call(c, 0x55e770u);
    }
    c->eip = 0x55e2a1u; recomp_jump(c, 0x55e2a6u); return;
}
__attribute__((noinline)) void fn_0055e2a6(X86 *RECOMP_CTX c) {
    {   /* 0055e2a6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e2a8u; recomp_jump(c, 0x55e2c4u); return; }  /* 0055e2a8 JNE 0x55e2c4 */
    c->eip = 0x55e2a8u; recomp_jump(c, 0x55e2aau); return;
}
__attribute__((noinline)) void fn_0055e2aa(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0055e2aa MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0055e2ad TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0055e2af MOV ESI,dword ptr [ESI + 0x4] */
    if (!c->eflags_zf) { c->eip = 0x55e2b2u; recomp_jump(c, 0x55e280u); return; }  /* 0055e2b2 JNE 0x55e280 */
    c->eip = 0x55e2b2u; recomp_jump(c, 0x55e2b4u); return;
}
__attribute__((noinline)) void fn_0055e2b4(X86 *RECOMP_CTX c) {
    {   /* 0055e2b4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e2b6u; recomp_jump(c, 0x55e2cbu); return; }  /* 0055e2b6 JE 0x55e2cb */
    c->eip = 0x55e2b6u; recomp_jump(c, 0x55e2b8u); return;
}
__attribute__((noinline)) void fn_0055e2b8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055e2b8 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0055e2bb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e2bdu; recomp_jump(c, 0x55e2c4u); return; }  /* 0055e2bd JNE 0x55e2c4 */
    c->eip = 0x55e2bdu; recomp_jump(c, 0x55e2bfu); return;
}
__attribute__((noinline)) void fn_0055e2bf(X86 *RECOMP_CTX c) {
    {   /* 0055e2bf CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x55e2c2u; recomp_jump(c, 0x55e2cbu); return; }  /* 0055e2c2 JE 0x55e2cb */
    c->eip = 0x55e2c2u; recomp_jump(c, 0x55e2c4u); return;
}
__attribute__((noinline)) void fn_0055e2c4(X86 *RECOMP_CTX c) {
    {   /* 0055e2c4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055e2c5 MOV AL,0x1 */
    {   /* 0055e2c7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055e2c8 RET 0x4 */
}
__attribute__((noinline)) void fn_0055e2cb(X86 *RECOMP_CTX c) {
    {   /* 0055e2cb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055e2cc XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055e2ce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055e2cf RET 0x4 */
}
__attribute__((noinline)) void fn_0055e2e0(X86 *RECOMP_CTX c) {
    {   /* 0055e2e0 SUB ESP,0x8 */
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
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0055e2e3 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0055e2e7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e2e8 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055e2ea PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0055e2eb MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 0055e2ef TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055e2f1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e2f2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0055e2f3 MOV EDI,ECX */
    wr8((c->r[4] + 0x12u), (uint8_t)(0x1u));  /* 0055e2f5 MOV byte ptr [ESP + 0x12],0x1 */
    wr8((c->r[4] + 0x14u), (uint8_t)((uint8_t)c->r[3]));  /* 0055e2fa MOV byte ptr [ESP + 0x14],BL */
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[3]));  /* 0055e2fe MOV byte ptr [ESP + 0x13],BL */
    wr8((c->r[4] + 0x15u), (uint8_t)((uint8_t)c->r[3]));  /* 0055e302 MOV byte ptr [ESP + 0x15],BL */
    wr8((c->r[4] + 0x17u), (uint8_t)((uint8_t)c->r[3]));  /* 0055e306 MOV byte ptr [ESP + 0x17],BL */
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[3]));  /* 0055e30a MOV byte ptr [EAX],BL */
    wr8((c->r[4] + 0x16u), (uint8_t)((uint8_t)c->r[3]));  /* 0055e30c MOV byte ptr [ESP + 0x16],BL */
    if (c->eflags_zf) { c->eip = 0x55e310u; recomp_jump(c, 0x55e31fu); return; }  /* 0055e310 JE 0x55e31f */
    c->eip = 0x55e310u; recomp_jump(c, 0x55e312u); return;
}
__attribute__((noinline)) void fn_0055e312(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0055e312 MOV ECX,EBP */
    {   /* 0055e314 CALL 0x4ce090 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e319u);
        recomp_call(c, 0x4ce090u);
    }
    c->eip = 0x55e314u; recomp_jump(c, 0x55e319u); return;
}
__attribute__((noinline)) void fn_0055e319(X86 *RECOMP_CTX c) {
    {   /* 0055e319 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e31bu; recomp_jump(c, 0x55e31fu); return; }  /* 0055e31b JE 0x55e31f */
    c->eip = 0x55e31bu; recomp_jump(c, 0x55e31du); return;
}
__attribute__((noinline)) void fn_0055e31d(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0055e31d MOV EBP,EAX */
    c->eip = 0x55e31du; recomp_jump(c, 0x55e31fu); return;
}
__attribute__((noinline)) void fn_0055e31f(X86 *RECOMP_CTX c) {
    {   /* 0055e31f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e321u; recomp_jump(c, 0x55e517u); return; }  /* 0055e321 JE 0x55e517 */
    c->eip = 0x55e321u; recomp_jump(c, 0x55e327u); return;
}
__attribute__((noinline)) void fn_0055e327(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0055e327 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0055e32a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e32cu; recomp_jump(c, 0x55e337u); return; }  /* 0055e32c JNE 0x55e337 */
    c->eip = 0x55e32cu; recomp_jump(c, 0x55e32eu); return;
}
__attribute__((noinline)) void fn_0055e32e(X86 *RECOMP_CTX c) {
    {   /* 0055e32e CMP dword ptr [EDI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x55e331u; recomp_jump(c, 0x55e3dfu); return; }  /* 0055e331 JE 0x55e3df */
    c->eip = 0x55e331u; recomp_jump(c, 0x55e337u); return;
}
__attribute__((noinline)) void fn_0055e337(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0055e337 MOV AL,byte ptr [ESP + 0x14] */
    {   /* 0055e33b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32(c->r[7]);  /* 0055e33d MOV ESI,dword ptr [EDI] */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x0u));  /* 0055e33f MOV byte ptr [ESP + 0x20],0x0 */
    if (!c->eflags_zf) { c->eip = 0x55e344u; recomp_jump(c, 0x55e45eu); return; }  /* 0055e344 JNE 0x55e45e */
    c->eip = 0x55e344u; recomp_jump(c, 0x55e34au); return;
}
__attribute__((noinline)) void fn_0055e34a(X86 *RECOMP_CTX c) {
    {   /* 0055e34a TEST byte ptr [ESI],0x1 */
        uint32_t r_ = (rd8(c->r[6]) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0055e34d MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[1] = (c->r[4] + 0x20u);  /* 0055e351 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0055e355 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e356 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055e357 MOV ECX,ESI */
    {   /* 0055e359 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e35au; recomp_jump(c, 0x55e42bu); return; }  /* 0055e35a JNE 0x55e42b */
    c->eip = 0x55e35au; recomp_jump(c, 0x55e360u); return;
}
__attribute__((noinline)) void fn_0055e360(X86 *RECOMP_CTX c) {
    {   /* 0055e360 CALL 0x55e790 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e365u);
        recomp_call(c, 0x55e790u);
    }
    c->eip = 0x55e360u; recomp_jump(c, 0x55e365u); return;
}
__attribute__((noinline)) void fn_0055e365(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0055e365 MOV BL,AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0055e367 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 0055e36b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e36du; recomp_jump(c, 0x55e378u); return; }  /* 0055e36d JE 0x55e378 */
    c->eip = 0x55e36du; recomp_jump(c, 0x55e36fu); return;
}
__attribute__((noinline)) void fn_0055e36f(X86 *RECOMP_CTX c) {
    {   /* 0055e36f TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x12u), (uint8_t)(0x1u));  /* 0055e371 MOV byte ptr [ESP + 0x12],0x1 */
    if (!c->eflags_zf) { c->eip = 0x55e376u; recomp_jump(c, 0x55e37du); return; }  /* 0055e376 JNE 0x55e37d */
    c->eip = 0x55e376u; recomp_jump(c, 0x55e378u); return;
}
__attribute__((noinline)) void fn_0055e378(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x12u), (uint8_t)(0x0u));  /* 0055e378 MOV byte ptr [ESP + 0x12],0x0 */
    c->eip = 0x55e378u; recomp_jump(c, 0x55e37du); return;
}
__attribute__((noinline)) void fn_0055e37d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x20u))) & 0xffu);  /* 0055e37d MOV AL,byte ptr [ESP + 0x20] */
    {   /* 0055e381 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e383u; recomp_jump(c, 0x55e419u); return; }  /* 0055e383 JE 0x55e419 */
    c->eip = 0x55e383u; recomp_jump(c, 0x55e389u); return;
}
__attribute__((noinline)) void fn_0055e389(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0055e389 MOV EAX,dword ptr [ESP + 0x24] */
    wr8(c->r[0], (uint8_t)(0x1u));  /* 0055e38d MOV byte ptr [EAX],0x1 */
    c->eip = 0x55e38du; recomp_jump(c, 0x55e390u); return;
}
__attribute__((noinline)) void fn_0055e390(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0055e390 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 0055e394 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e396u; recomp_jump(c, 0x55e3adu); return; }  /* 0055e396 JNE 0x55e3ad */
    c->eip = 0x55e396u; recomp_jump(c, 0x55e398u); return;
}
__attribute__((noinline)) void fn_0055e398(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0055e398 MOV AL,byte ptr [ESP + 0x14] */
    {   /* 0055e39c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e39eu; recomp_jump(c, 0x55e3adu); return; }  /* 0055e39e JNE 0x55e3ad */
    c->eip = 0x55e39eu; recomp_jump(c, 0x55e3a0u); return;
}
__attribute__((noinline)) void fn_0055e3a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0055e3a0 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0055e3a4 CMP byte ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x55e3a7u; recomp_jump(c, 0x55e50fu); return; }  /* 0055e3a7 JE 0x55e50f */
    c->eip = 0x55e3a7u; recomp_jump(c, 0x55e3adu); return;
}
__attribute__((noinline)) void fn_0055e3ad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0055e3ad MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0055e3b1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0055e3b3 MOV EDI,dword ptr [EDI + 0x4] */
    if (c->eflags_zf) { c->eip = 0x55e3b6u; recomp_jump(c, 0x55e3d7u); return; }  /* 0055e3b6 JE 0x55e3d7 */
    c->eip = 0x55e3b6u; recomp_jump(c, 0x55e3b8u); return;
}
__attribute__((noinline)) void fn_0055e3b8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x17u))) & 0xffu);  /* 0055e3b8 MOV CL,byte ptr [ESP + 0x17] */
    {   /* 0055e3bc TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e3beu; recomp_jump(c, 0x55e3d7u); return; }  /* 0055e3be JNE 0x55e3d7 */
    c->eip = 0x55e3beu; recomp_jump(c, 0x55e3c0u); return;
}
__attribute__((noinline)) void fn_0055e3c0(X86 *RECOMP_CTX c) {
    {   /* 0055e3c0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e3c2u; recomp_jump(c, 0x55e3d0u); return; }  /* 0055e3c2 JE 0x55e3d0 */
    c->eip = 0x55e3c2u; recomp_jump(c, 0x55e3c4u); return;
}
__attribute__((noinline)) void fn_0055e3c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0055e3c4 MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 0055e3c7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e3c9u; recomp_jump(c, 0x55e3d7u); return; }  /* 0055e3c9 JNE 0x55e3d7 */
    c->eip = 0x55e3c9u; recomp_jump(c, 0x55e3cbu); return;
}
__attribute__((noinline)) void fn_0055e3cb(X86 *RECOMP_CTX c) {
    {   /* 0055e3cb CMP dword ptr [EDI],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x55e3ceu; recomp_jump(c, 0x55e3d7u); return; }  /* 0055e3ce JNE 0x55e3d7 */
    c->eip = 0x55e3ceu; recomp_jump(c, 0x55e3d0u); return;
}
__attribute__((noinline)) void fn_0055e3d0(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0055e3d0 MOV EDI,EAX */
    wr8((c->r[4] + 0x17u), (uint8_t)(0x1u));  /* 0055e3d2 MOV byte ptr [ESP + 0x17],0x1 */
    c->eip = 0x55e3d2u; recomp_jump(c, 0x55e3d7u); return;
}
__attribute__((noinline)) void fn_0055e3d7(X86 *RECOMP_CTX c) {
    {   /* 0055e3d7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e3d9u; recomp_jump(c, 0x55e327u); return; }  /* 0055e3d9 JNE 0x55e327 */
    c->eip = 0x55e3d9u; recomp_jump(c, 0x55e3dfu); return;
}
__attribute__((noinline)) void fn_0055e3df(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0055e3df MOV AL,byte ptr [ESP + 0x14] */
    {   /* 0055e3e3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0055e3e5 MOV AL,byte ptr [ESP + 0x12] */
    if (c->eflags_zf) { c->eip = 0x55e3e9u; recomp_jump(c, 0x55e50bu); return; }  /* 0055e3e9 JE 0x55e50b */
    c->eip = 0x55e3e9u; recomp_jump(c, 0x55e3efu); return;
}
__attribute__((noinline)) void fn_0055e3ef(X86 *RECOMP_CTX c) {
    {   /* 0055e3ef TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e3f1u; recomp_jump(c, 0x55e4edu); return; }  /* 0055e3f1 JE 0x55e4ed */
    c->eip = 0x55e3f1u; recomp_jump(c, 0x55e3f7u); return;
}
__attribute__((noinline)) void fn_0055e3f7(X86 *RECOMP_CTX c) {
    {   /* 0055e3f7 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e3f9u; recomp_jump(c, 0x55e4edu); return; }  /* 0055e3f9 JE 0x55e4ed */
    c->eip = 0x55e3f9u; recomp_jump(c, 0x55e3ffu); return;
}
__attribute__((noinline)) void fn_0055e3ff(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0055e3ff MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0055e403 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055e404 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr8((c->r[4] + 0xau), (uint8_t)(0x1u));  /* 0055e405 MOV byte ptr [ESP + 0xa],0x1 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xau))) & 0xffu);  /* 0055e40a MOV AL,byte ptr [ESP + 0xa] */
    {   /* 0055e40e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr8(c->r[2], (uint8_t)(0x0u));  /* 0055e40f MOV byte ptr [EDX],0x0 */
    {   /* 0055e412 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055e413 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0055e416 RET 0x10 */
}
__attribute__((noinline)) void fn_0055e419(X86 *RECOMP_CTX c) {
    {   /* 0055e419 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e41bu; recomp_jump(c, 0x55e390u); return; }  /* 0055e41b JNE 0x55e390 */
    c->eip = 0x55e41bu; recomp_jump(c, 0x55e421u); return;
}
__attribute__((noinline)) void fn_0055e421(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x16u), (uint8_t)(0x1u));  /* 0055e421 MOV byte ptr [ESP + 0x16],0x1 */
    c->eip = 0x55e426u; recomp_jump(c, 0x55e390u); return;  /* 0055e426 JMP 0x55e390 */
}
__attribute__((noinline)) void fn_0055e42b(X86 *RECOMP_CTX c) {
    {   /* 0055e42b CALL 0x55e790 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e430u);
        recomp_call(c, 0x55e790u);
    }
    c->eip = 0x55e42bu; recomp_jump(c, 0x55e430u); return;
}
__attribute__((noinline)) void fn_0055e430(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0055e430 MOV BL,AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x20u))) & 0xffu);  /* 0055e432 MOV AL,byte ptr [ESP + 0x20] */
    {   /* 0055e436 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)(0x1u));  /* 0055e438 MOV byte ptr [ESP + 0x14],0x1 */
    wr8((c->r[4] + 0x15u), (uint8_t)(0x0u));  /* 0055e43d MOV byte ptr [ESP + 0x15],0x0 */
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[0]));  /* 0055e442 MOV byte ptr [ESP + 0x13],AL */
    if (!c->eflags_zf) { c->eip = 0x55e446u; recomp_jump(c, 0x55e390u); return; }  /* 0055e446 JNE 0x55e390 */
    c->eip = 0x55e446u; recomp_jump(c, 0x55e44cu); return;
}
__attribute__((noinline)) void fn_0055e44c(X86 *RECOMP_CTX c) {
    {   /* 0055e44c TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e44eu; recomp_jump(c, 0x55e390u); return; }  /* 0055e44e JNE 0x55e390 */
    c->eip = 0x55e44eu; recomp_jump(c, 0x55e454u); return;
}
__attribute__((noinline)) void fn_0055e454(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x15u), (uint8_t)(0x1u));  /* 0055e454 MOV byte ptr [ESP + 0x15],0x1 */
    c->eip = 0x55e459u; recomp_jump(c, 0x55e390u); return;  /* 0055e459 JMP 0x55e390 */
}
__attribute__((noinline)) void fn_0055e45e(X86 *RECOMP_CTX c) {
    {   /* 0055e45e TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e460u; recomp_jump(c, 0x55e49eu); return; }  /* 0055e460 JNE 0x55e49e */
    c->eip = 0x55e460u; recomp_jump(c, 0x55e462u); return;
}
__attribute__((noinline)) void fn_0055e462(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0055e462 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[0] = (c->r[4] + 0x20u);  /* 0055e466 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0055e46a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e46b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e46c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055e46d MOV ECX,ESI */
    {   /* 0055e46f CALL 0x55e790 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e474u);
        recomp_call(c, 0x55e790u);
    }
    c->eip = 0x55e46fu; recomp_jump(c, 0x55e474u); return;
}
__attribute__((noinline)) void fn_0055e474(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0055e474 MOV BL,AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0055e476 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0055e47a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x20u))) & 0xffu);  /* 0055e47c MOV AL,byte ptr [ESP + 0x20] */
    if (!c->eflags_zf) { c->eip = 0x55e480u; recomp_jump(c, 0x55e48cu); return; }  /* 0055e480 JNE 0x55e48c */
    c->eip = 0x55e480u; recomp_jump(c, 0x55e482u); return;
}
__attribute__((noinline)) void fn_0055e482(X86 *RECOMP_CTX c) {
    {   /* 0055e482 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e484u; recomp_jump(c, 0x55e48cu); return; }  /* 0055e484 JNE 0x55e48c */
    c->eip = 0x55e484u; recomp_jump(c, 0x55e486u); return;
}
__attribute__((noinline)) void fn_0055e486(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[0]));  /* 0055e486 MOV byte ptr [ESP + 0x13],AL */
    c->eip = 0x55e48au; recomp_jump(c, 0x55e495u); return;  /* 0055e48a JMP 0x55e495 */
}
__attribute__((noinline)) void fn_0055e48c(X86 *RECOMP_CTX c) {
    {   /* 0055e48c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 0055e48e MOV byte ptr [ESP + 0x13],0x1 */
    if (!c->eflags_zf) { c->eip = 0x55e493u; recomp_jump(c, 0x55e49eu); return; }  /* 0055e493 JNE 0x55e49e */
    c->eip = 0x55e493u; recomp_jump(c, 0x55e495u); return;
}
__attribute__((noinline)) void fn_0055e495(X86 *RECOMP_CTX c) {
    {   /* 0055e495 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e497u; recomp_jump(c, 0x55e49eu); return; }  /* 0055e497 JNE 0x55e49e */
    c->eip = 0x55e497u; recomp_jump(c, 0x55e499u); return;
}
__attribute__((noinline)) void fn_0055e499(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x15u), (uint8_t)(0x1u));  /* 0055e499 MOV byte ptr [ESP + 0x15],0x1 */
    c->eip = 0x55e499u; recomp_jump(c, 0x55e49eu); return;
}
__attribute__((noinline)) void fn_0055e49e(X86 *RECOMP_CTX c) {
    {   /* 0055e49e TEST byte ptr [ESI],0x1 */
        uint32_t r_ = (rd8(c->r[6]) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e4a1u; recomp_jump(c, 0x55e390u); return; }  /* 0055e4a1 JNE 0x55e390 */
    c->eip = 0x55e4a1u; recomp_jump(c, 0x55e4a7u); return;
}
__attribute__((noinline)) void fn_0055e4a7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0055e4a7 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 0055e4ab TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)(0x0u));  /* 0055e4ad MOV byte ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x55e4b2u; recomp_jump(c, 0x55e4c2u); return; }  /* 0055e4b2 JE 0x55e4c2 */
    c->eip = 0x55e4b2u; recomp_jump(c, 0x55e4b4u); return;
}
__attribute__((noinline)) void fn_0055e4b4(X86 *RECOMP_CTX c) {
    {   /* 0055e4b4 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e4b6u; recomp_jump(c, 0x55e4c2u); return; }  /* 0055e4b6 JE 0x55e4c2 */
    c->eip = 0x55e4b6u; recomp_jump(c, 0x55e4b8u); return;
}
__attribute__((noinline)) void fn_0055e4b8(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x12u), (uint8_t)(0x1u));  /* 0055e4b8 MOV byte ptr [ESP + 0x12],0x1 */
    c->eip = 0x55e4bdu; recomp_jump(c, 0x55e3adu); return;  /* 0055e4bd JMP 0x55e3ad */
}
__attribute__((noinline)) void fn_0055e4c2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0055e4c2 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0055e4c6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x12u), (uint8_t)(0x0u));  /* 0055e4c8 MOV byte ptr [ESP + 0x12],0x0 */
    if (c->eflags_zf) { c->eip = 0x55e4cdu; recomp_jump(c, 0x55e4e3u); return; }  /* 0055e4cd JE 0x55e4e3 */
    c->eip = 0x55e4cdu; recomp_jump(c, 0x55e4cfu); return;
}
__attribute__((noinline)) void fn_0055e4cf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x15u))) & 0xffu);  /* 0055e4cf MOV AL,byte ptr [ESP + 0x15] */
    {   /* 0055e4d3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e4d5u; recomp_jump(c, 0x55e4e3u); return; }  /* 0055e4d5 JNE 0x55e4e3 */
    c->eip = 0x55e4d5u; recomp_jump(c, 0x55e4d7u); return;
}
__attribute__((noinline)) void fn_0055e4d7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0055e4d7 MOV EDX,dword ptr [ESP + 0x24] */
    wr8(c->r[2], (uint8_t)(0x1u));  /* 0055e4db MOV byte ptr [EDX],0x1 */
    c->eip = 0x55e4deu; recomp_jump(c, 0x55e3adu); return;  /* 0055e4de JMP 0x55e3ad */
}
__attribute__((noinline)) void fn_0055e4e3(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x16u), (uint8_t)(0x1u));  /* 0055e4e3 MOV byte ptr [ESP + 0x16],0x1 */
    c->eip = 0x55e4e8u; recomp_jump(c, 0x55e3a0u); return;  /* 0055e4e8 JMP 0x55e3a0 */
}
__attribute__((noinline)) void fn_0055e4ed(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0055e4ed MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0055e4f1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x12u), (uint8_t)(0x0u));  /* 0055e4f3 MOV byte ptr [ESP + 0x12],0x0 */
    if (c->eflags_zf) { c->eip = 0x55e4f8u; recomp_jump(c, 0x55e517u); return; }  /* 0055e4f8 JE 0x55e517 */
    c->eip = 0x55e4f8u; recomp_jump(c, 0x55e4fau); return;
}
__attribute__((noinline)) void fn_0055e4fa(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x15u))) & 0xffu);  /* 0055e4fa MOV AL,byte ptr [ESP + 0x15] */
    {   /* 0055e4fe TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e500u; recomp_jump(c, 0x55e517u); return; }  /* 0055e500 JNE 0x55e517 */
    c->eip = 0x55e500u; recomp_jump(c, 0x55e502u); return;
}
__attribute__((noinline)) void fn_0055e502(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0055e502 MOV ECX,dword ptr [ESP + 0x24] */
    wr8(c->r[1], (uint8_t)(0x1u));  /* 0055e506 MOV byte ptr [ECX],0x1 */
    c->eip = 0x55e509u; recomp_jump(c, 0x55e50fu); return;  /* 0055e509 JMP 0x55e50f */
}
__attribute__((noinline)) void fn_0055e50b(X86 *RECOMP_CTX c) {
    {   /* 0055e50b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e50du; recomp_jump(c, 0x55e517u); return; }  /* 0055e50d JNE 0x55e517 */
    c->eip = 0x55e50du; recomp_jump(c, 0x55e50fu); return;
}
__attribute__((noinline)) void fn_0055e50f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x16u))) & 0xffu);  /* 0055e50f MOV AL,byte ptr [ESP + 0x16] */
    {   /* 0055e513 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e515u; recomp_jump(c, 0x55e51eu); return; }  /* 0055e515 JE 0x55e51e */
    c->eip = 0x55e515u; recomp_jump(c, 0x55e517u); return;
}
__attribute__((noinline)) void fn_0055e517(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0055e517 MOV EDX,dword ptr [ESP + 0x24] */
    wr8(c->r[2], (uint8_t)(0x0u));  /* 0055e51b MOV byte ptr [EDX],0x0 */
    c->eip = 0x55e51bu; recomp_jump(c, 0x55e51eu); return;
}
__attribute__((noinline)) void fn_0055e51e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0055e51e MOV AL,byte ptr [ESP + 0x12] */
    {   /* 0055e522 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055e523 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055e524 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0055e525 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055e526 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0055e529 RET 0x10 */
}
__attribute__((noinline)) void fn_0055e530(X86 *RECOMP_CTX c) {
    {   /* 0055e530 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055e531 MOV ESI,ECX */
    {   /* 0055e533 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e535u; recomp_jump(c, 0x55e57fu); return; }  /* 0055e535 JE 0x55e57f */
    c->eip = 0x55e535u; recomp_jump(c, 0x55e537u); return;
}
__attribute__((noinline)) void fn_0055e537(X86 *RECOMP_CTX c) {
    {   /* 0055e537 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x55e537u; recomp_jump(c, 0x55e538u); return;
}
__attribute__((noinline)) void fn_0055e538(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055e538 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0055e53b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e53du; recomp_jump(c, 0x55e544u); return; }  /* 0055e53d JNE 0x55e544 */
    c->eip = 0x55e53du; recomp_jump(c, 0x55e53fu); return;
}
__attribute__((noinline)) void fn_0055e53f(X86 *RECOMP_CTX c) {
    {   /* 0055e53f CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x55e542u; recomp_jump(c, 0x55e57eu); return; }  /* 0055e542 JE 0x55e57e */
    c->eip = 0x55e542u; recomp_jump(c, 0x55e544u); return;
}
__attribute__((noinline)) void fn_0055e544(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0055e544 MOV EDI,dword ptr [ESI] */
    {   /* 0055e546 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e548u; recomp_jump(c, 0x55e55au); return; }  /* 0055e548 JE 0x55e55a */
    c->eip = 0x55e548u; recomp_jump(c, 0x55e54au); return;
}
__attribute__((noinline)) void fn_0055e54a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055e54a MOV ECX,EDI */
    {   /* 0055e54c CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e551u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x55e54cu; recomp_jump(c, 0x55e551u); return;
}
__attribute__((noinline)) void fn_0055e551(X86 *RECOMP_CTX c) {
    {   /* 0055e551 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e552 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e557u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x55e552u; recomp_jump(c, 0x55e557u); return;
}
__attribute__((noinline)) void fn_0055e557(X86 *RECOMP_CTX c) {
    {   /* 0055e557 ADD ESP,0x4 */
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
    c->eip = 0x55e557u; recomp_jump(c, 0x55e55au); return;
}
__attribute__((noinline)) void fn_0055e55a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055e55a MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0055e55d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e55fu; recomp_jump(c, 0x55e576u); return; }  /* 0055e55f JE 0x55e576 */
    c->eip = 0x55e55fu; recomp_jump(c, 0x55e561u); return;
}
__attribute__((noinline)) void fn_0055e561(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0055e561 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0055e564 MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32(c->r[0]);  /* 0055e567 MOV EDX,dword ptr [EAX] */
    {   /* 0055e569 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0055e56a MOV dword ptr [ESI],EDX */
    {   /* 0055e56c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e571u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x55e56cu; recomp_jump(c, 0x55e571u); return;
}
__attribute__((noinline)) void fn_0055e571(X86 *RECOMP_CTX c) {
    {   /* 0055e571 ADD ESP,0x4 */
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
    c->eip = 0x55e574u; recomp_jump(c, 0x55e538u); return;  /* 0055e574 JMP 0x55e538 */
}
__attribute__((noinline)) void fn_0055e576(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 0055e576 MOV dword ptr [ESI],0x0 */
    c->eip = 0x55e57cu; recomp_jump(c, 0x55e538u); return;  /* 0055e57c JMP 0x55e538 */
}
__attribute__((noinline)) void fn_0055e57e(X86 *RECOMP_CTX c) {
    {   /* 0055e57e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x55e57eu; recomp_jump(c, 0x55e57fu); return;
}
__attribute__((noinline)) void fn_0055e57f(X86 *RECOMP_CTX c) {
    {   /* 0055e57f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e580 RET */
}
__attribute__((noinline)) void fn_0055e590(X86 *RECOMP_CTX c) {
    c->eip = 0x55e590u; recomp_jump(c, 0x55e530u); return;  /* 0055e590 JMP 0x55e530 */
}
__attribute__((noinline)) void fn_0055e5a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0055e5a0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0055e5a6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e5a8 PUSH 0x980a1b */
        uint32_t v_ = 0x980a1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e5ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0055e5ae MOV dword ptr FS:[0x0],ESP */
    {   /* 0055e5b5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e5b6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e5b7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0055e5b8 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 0055e5bc XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055e5be CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 0055e5c0 MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x55e5c2u; recomp_jump(c, 0x55e617u); return; }  /* 0055e5c2 JE 0x55e617 */
    c->eip = 0x55e5c2u; recomp_jump(c, 0x55e5c4u); return;
}
__attribute__((noinline)) void fn_0055e5c4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055e5c4 MOV ECX,EDI */
    {   /* 0055e5c6 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e5cbu);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x55e5c6u; recomp_jump(c, 0x55e5cbu); return;
}
__attribute__((noinline)) void fn_0055e5cb(X86 *RECOMP_CTX c) {
    {   /* 0055e5cb CMP EAX,0x54445443 */
        uint32_t a_ = c->r[0], b_ = 0x54445443u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e5d0u; recomp_jump(c, 0x55e5e0u); return; }  /* 0055e5d0 JE 0x55e5e0 */
    c->eip = 0x55e5d0u; recomp_jump(c, 0x55e5d2u); return;
}
__attribute__((noinline)) void fn_0055e5d2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055e5d2 MOV ECX,EDI */
    {   /* 0055e5d4 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e5d9u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x55e5d4u; recomp_jump(c, 0x55e5d9u); return;
}
__attribute__((noinline)) void fn_0055e5d9(X86 *RECOMP_CTX c) {
    {   /* 0055e5d9 CMP EAX,0x41445443 */
        uint32_t a_ = c->r[0], b_ = 0x41445443u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e5deu; recomp_jump(c, 0x55e617u); return; }  /* 0055e5de JNE 0x55e617 */
    c->eip = 0x55e5deu; recomp_jump(c, 0x55e5e0u); return;
}
__attribute__((noinline)) void fn_0055e5e0(X86 *RECOMP_CTX c) {
    {   /* 0055e5e0 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e5e2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e5e7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x55e5e2u; recomp_jump(c, 0x55e5e7u); return;
}
__attribute__((noinline)) void fn_0055e5e7(X86 *RECOMP_CTX c) {
    {   /* 0055e5e7 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0055e5ea MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0055e5ee CMP EAX,ESI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0055e5f0 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x55e5f4u; recomp_jump(c, 0x55e5ffu); return; }  /* 0055e5f4 JE 0x55e5ff */
    c->eip = 0x55e5f4u; recomp_jump(c, 0x55e5f6u); return;
}
__attribute__((noinline)) void fn_0055e5f6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0055e5f6 MOV ECX,EAX */
    {   /* 0055e5f8 CALL 0x55ebb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e5fdu);
        recomp_call(c, 0x55ebb0u);
    }
    c->eip = 0x55e5f8u; recomp_jump(c, 0x55e5fdu); return;
}
__attribute__((noinline)) void fn_0055e5fd(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0055e5fd MOV ESI,EAX */
    c->eip = 0x55e5fdu; recomp_jump(c, 0x55e5ffu); return;
}
__attribute__((noinline)) void fn_0055e5ff(X86 *RECOMP_CTX c) {
    {   /* 0055e5ff PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055e600 MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0055e602 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0055e60a CALL 0x55e930 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e60fu);
        recomp_call(c, 0x55e930u);
    }
    c->eip = 0x55e60au; recomp_jump(c, 0x55e60fu); return;
}
__attribute__((noinline)) void fn_0055e60f(X86 *RECOMP_CTX c) {
    {   /* 0055e60f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0055e610 MOV ECX,EBX */
    {   /* 0055e612 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e617u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x55e612u; recomp_jump(c, 0x55e617u); return;
}
__attribute__((noinline)) void fn_0055e617(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0055e617 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0055e61b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055e61c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0055e61d MOV dword ptr FS:[0x0],ECX */
    {   /* 0055e624 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055e625 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055e628 RET 0x4 */
}
__attribute__((noinline)) void fn_0055e630(X86 *RECOMP_CTX c) {
    {   /* 0055e630 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e632 PUSH 0x980a1b */
        uint32_t v_ = 0x980a1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0055e637 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0055e63d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0055e63e MOV dword ptr FS:[0x0],ESP */
    {   /* 0055e645 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e646 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e647 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e648 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055e649 MOV ESI,ECX */
    {   /* 0055e64b CALL 0x55e530 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e650u);
        recomp_call(c, 0x55e530u);
    }
    c->eip = 0x55e64bu; recomp_jump(c, 0x55e650u); return;
}
__attribute__((noinline)) void fn_0055e650(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0055e650 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0055e654 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055e656 CMP EAX,EBX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0055e658 MOV dword ptr [ESP + 0xc],ESI */
    c->r[5] = c->r[0];  /* 0055e65c MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x55e65eu; recomp_jump(c, 0x55e70cu); return; }  /* 0055e65e JE 0x55e70c */
    c->eip = 0x55e65eu; recomp_jump(c, 0x55e664u); return;
}
__attribute__((noinline)) void fn_0055e664(X86 *RECOMP_CTX c) {
    {   /* 0055e664 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x55e664u; recomp_jump(c, 0x55e665u); return;
}
__attribute__((noinline)) void fn_0055e665(X86 *RECOMP_CTX c) {
    {   /* 0055e665 CMP dword ptr [EBP + 0x4],EBX */
        uint32_t ad_ = (c->r[5] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x55e668u; recomp_jump(c, 0x55e673u); return; }  /* 0055e668 JNE 0x55e673 */
    c->eip = 0x55e668u; recomp_jump(c, 0x55e66au); return;
}
__attribute__((noinline)) void fn_0055e66a(X86 *RECOMP_CTX c) {
    {   /* 0055e66a CMP dword ptr [EBP],EBX */
        uint32_t ad_ = c->r[5];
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
    if (c->eflags_zf) { c->eip = 0x55e66du; recomp_jump(c, 0x55e70bu); return; }  /* 0055e66d JE 0x55e70b */
    c->eip = 0x55e66du; recomp_jump(c, 0x55e673u); return;
}
__attribute__((noinline)) void fn_0055e673(X86 *RECOMP_CTX c) {
    {   /* 0055e673 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e675 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e67au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x55e675u; recomp_jump(c, 0x55e67au); return;
}
__attribute__((noinline)) void fn_0055e67a(X86 *RECOMP_CTX c) {
    {   /* 0055e67a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0055e67d MOV dword ptr [ESP + 0x24],EAX */
    {   /* 0055e681 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0055e683 MOV dword ptr [ESP + 0x1c],EBX */
    if (c->eflags_zf) { c->eip = 0x55e687u; recomp_jump(c, 0x55e694u); return; }  /* 0055e687 JE 0x55e694 */
    c->eip = 0x55e687u; recomp_jump(c, 0x55e689u); return;
}
__attribute__((noinline)) void fn_0055e689(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0055e689 MOV ECX,EAX */
    {   /* 0055e68b CALL 0x55ebb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e690u);
        recomp_call(c, 0x55ebb0u);
    }
    c->eip = 0x55e68bu; recomp_jump(c, 0x55e690u); return;
}
__attribute__((noinline)) void fn_0055e690(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0055e690 MOV EDI,EAX */
    c->eip = 0x55e692u; recomp_jump(c, 0x55e696u); return;  /* 0055e692 JMP 0x55e696 */
}
__attribute__((noinline)) void fn_0055e694(X86 *RECOMP_CTX c) {
    {   /* 0055e694 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55e694u; recomp_jump(c, 0x55e696u); return;
}
__attribute__((noinline)) void fn_0055e696(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0055e696 MOV EAX,dword ptr [EBP] */
    {   /* 0055e699 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055e69a MOV ECX,EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 0055e69c MOV dword ptr [ESP + 0x20],0xffffffff */
    {   /* 0055e6a4 CALL 0x55e740 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e6a9u);
        recomp_call(c, 0x55e740u);
    }
    c->eip = 0x55e6a4u; recomp_jump(c, 0x55e6a9u); return;
}
__attribute__((noinline)) void fn_0055e6a9(X86 *RECOMP_CTX c) {
    {   /* 0055e6a9 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x55e6abu; recomp_jump(c, 0x55e6f1u); return; }  /* 0055e6ab JE 0x55e6f1 */
    c->eip = 0x55e6abu; recomp_jump(c, 0x55e6adu); return;
}
__attribute__((noinline)) void fn_0055e6ad(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0055e6ad MOV ESI,dword ptr [ESP + 0x10] */
    c->r[0] = c->r[6];  /* 0055e6b1 MOV EAX,ESI */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0055e6b3 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0055e6b6 ADD EAX,0x4 */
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
    {   /* 0055e6b9 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e6bbu; recomp_jump(c, 0x55e6ccu); return; }  /* 0055e6bb JE 0x55e6cc */
    c->eip = 0x55e6bbu; recomp_jump(c, 0x55e6bdu); return;
}
__attribute__((noinline)) void fn_0055e6bd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0055e6bd LEA ECX,dword ptr [ECX] */
    c->eip = 0x55e6bdu; recomp_jump(c, 0x55e6c0u); return;
}
__attribute__((noinline)) void fn_0055e6c0(X86 *RECOMP_CTX c) {
L_0055e6c0: ;
    c->r[6] = rd32(c->r[0]);  /* 0055e6c0 MOV ESI,dword ptr [EAX] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0055e6c2 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0055e6c5 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x4u);  /* 0055e6c7 LEA EAX,dword ptr [ESI + 0x4] */
    if (!c->eflags_zf) { recomp_jump(c, 0x0055e6c0u); }  /* 0055e6ca JNE 0x55e6c0 */
    c->eip = 0x55e6cau; recomp_jump(c, 0x55e6ccu); return;
}
__attribute__((noinline)) void fn_0055e6cc(X86 *RECOMP_CTX c) {
    {   /* 0055e6cc CMP dword ptr [ESI],EBX */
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
    if (c->eflags_zf) { c->eip = 0x55e6ceu; recomp_jump(c, 0x55e6efu); return; }  /* 0055e6ce JE 0x55e6ef */
    c->eip = 0x55e6ceu; recomp_jump(c, 0x55e6d0u); return;
}
__attribute__((noinline)) void fn_0055e6d0(X86 *RECOMP_CTX c) {
    {   /* 0055e6d0 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e6d2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e6d7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x55e6d2u; recomp_jump(c, 0x55e6d7u); return;
}
__attribute__((noinline)) void fn_0055e6d7(X86 *RECOMP_CTX c) {
    {   /* 0055e6d7 ADD ESP,0x4 */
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
    {   /* 0055e6da CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x55e6dcu; recomp_jump(c, 0x55e6e8u); return; }  /* 0055e6dc JE 0x55e6e8 */
    c->eip = 0x55e6dcu; recomp_jump(c, 0x55e6deu); return;
}
__attribute__((noinline)) void fn_0055e6de(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0055e6de MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0055e6e0 MOV dword ptr [EAX + 0x4],EBX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0055e6e3 MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x55e6e6u; recomp_jump(c, 0x55e6f1u); return;  /* 0055e6e6 JMP 0x55e6f1 */
}
__attribute__((noinline)) void fn_0055e6e8(X86 *RECOMP_CTX c) {
    {   /* 0055e6e8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0055e6ea MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x55e6edu; recomp_jump(c, 0x55e6f1u); return;  /* 0055e6ed JMP 0x55e6f1 */
}
__attribute__((noinline)) void fn_0055e6ef(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0055e6ef MOV dword ptr [ESI],EDI */
    c->eip = 0x55e6efu; recomp_jump(c, 0x55e6f1u); return;
}
__attribute__((noinline)) void fn_0055e6f1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0055e6f1 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0055e6f5 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 0055e6f8 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x55e6fau; recomp_jump(c, 0x55e700u); return; }  /* 0055e6fa JE 0x55e700 */
    c->eip = 0x55e6fau; recomp_jump(c, 0x55e6fcu); return;
}
__attribute__((noinline)) void fn_0055e6fc(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0055e6fc MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x55e6fcu; recomp_jump(c, 0x55e700u); return;
}
__attribute__((noinline)) void fn_0055e700(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 0055e700 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 0055e703 CMP EBP,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x55e705u; recomp_jump(c, 0x55e665u); return; }  /* 0055e705 JNE 0x55e665 */
    c->eip = 0x55e705u; recomp_jump(c, 0x55e70bu); return;
}
__attribute__((noinline)) void fn_0055e70b(X86 *RECOMP_CTX c) {
    {   /* 0055e70b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x55e70bu; recomp_jump(c, 0x55e70cu); return;
}
__attribute__((noinline)) void fn_0055e70c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0055e70c MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0055e710 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055e711 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0055e712 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0055e713 MOV dword ptr FS:[0x0],ECX */
    {   /* 0055e71a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055e71d RET 0x4 */
}
__attribute__((noinline)) void fn_0055e720(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0055e720 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 0055e724 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 0055e726 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0055e72a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0055e72b MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0055e72f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e730 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e731 CALL 0x55e2e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e736u);
        recomp_call(c, 0x55e2e0u);
    }
    c->eip = 0x55e731u; recomp_jump(c, 0x55e736u); return;
}
__attribute__((noinline)) void fn_0055e736(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0055e736 RET 0x8 */
}
__attribute__((noinline)) void fn_0055e740(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055e740 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32(c->r[0]);  /* 0055e744 MOV EDX,dword ptr [EAX] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0055e746 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0055e748 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0055e74b MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0055e74e MOV EDX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0055e751 MOV dword ptr [ECX + 0x8],EDX */
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 0055e754 MOV EDX,dword ptr [EAX + 0xc] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[2]));  /* 0055e757 MOV dword ptr [ECX + 0xc],EDX */
    c->r[2] = rd32((c->r[0] + 0x10u));  /* 0055e75a MOV EDX,dword ptr [EAX + 0x10] */
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[2]));  /* 0055e75d MOV dword ptr [ECX + 0x10],EDX */
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 0055e760 MOV EAX,dword ptr [EAX + 0x14] */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[0]));  /* 0055e763 MOV dword ptr [ECX + 0x14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055e766 RET 0x4 */
}
__attribute__((noinline)) void fn_0055e770(X86 *RECOMP_CTX c) {
    {   /* 0055e770 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0055e771 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0055e775 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0055e776 MOV EDI,ECX */
    {   /* 0055e778 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0x6u;  /* 0055e77a MOV ECX,0x6 */
    repe_cmpsd(c);  /* 0055e77f CMPSD.REPE */
    {   /* 0055e781 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0055e782 SETNE AL */
    {   /* 0055e785 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055e786 RET 0x4 */
}
__attribute__((noinline)) void fn_0055e790(X86 *RECOMP_CTX c) {
    {   /* 0055e790 SUB ESP,0x8 */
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
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0055e793 MOV EDX,dword ptr [ESP + 0x14] */
    fpush(c, rdf64(0x9fb158u));  /* 0055e797 FLD double ptr [0x9fb158] */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0055e79d MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0055e7a1 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0055e7a4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e7a5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e7a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(c->r[2], (uint8_t)(0x0u));  /* 0055e7a7 MOV byte ptr [EDX],0x0 */
    c->r[6] = c->r[1];  /* 0055e7aa MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0055e7ac MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0055e7b0 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055e7b2 MOV DL,byte ptr [ESI] */
    {   /* 0055e7b4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[0];  /* 0055e7b5 MOV EBP,EAX */
    c->r[7] = c->r[1];  /* 0055e7b7 MOV EDI,ECX */
    c->r[2] = shr32_f(c, c->r[2], 0x1u);  /* 0055e7b9 SHR EDX,0x1 */
    {   /* 0055e7bb TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e7beu; recomp_jump(c, 0x55e7c4u); return; }  /* 0055e7be JE 0x55e7c4 */
    c->eip = 0x55e7beu; recomp_jump(c, 0x55e7c0u); return;
}
__attribute__((noinline)) void fn_0055e7c0(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[1];  /* 0055e7c0 MOV EBP,ECX */
    c->r[7] = c->r[0];  /* 0055e7c2 MOV EDI,EAX */
    c->eip = 0x55e7c2u; recomp_jump(c, 0x55e7c4u); return;
}
__attribute__((noinline)) void fn_0055e7c4(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0xcu));  /* 0055e7c4 MOV EBX,dword ptr [ESI + 0xc] */
    {   /* 0055e7c7 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e7c9u; recomp_jump(c, 0x55e7dfu); return; }  /* 0055e7c9 JNE 0x55e7df */
    c->eip = 0x55e7c9u; recomp_jump(c, 0x55e7cbu); return;
}
__attribute__((noinline)) void fn_0055e7cb(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0055e7cb MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 0055e7cf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e7d0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e7d1 CALL 0x55ef70 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e7d6u);
        recomp_call(c, 0x55ef70u);
    }
    c->eip = 0x55e7d1u; recomp_jump(c, 0x55e7d6u); return;
}
__attribute__((noinline)) void fn_0055e7d6(X86 *RECOMP_CTX c) {
    {   /* 0055e7d6 ADD ESP,0x8 */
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
    {   /* 0055e7d9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e7dbu; recomp_jump(c, 0x55e7dfu); return; }  /* 0055e7db JE 0x55e7df */
    c->eip = 0x55e7dbu; recomp_jump(c, 0x55e7ddu); return;
}
__attribute__((noinline)) void fn_0055e7dd(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 0055e7dd MOV EBX,EDI */
    c->eip = 0x55e7ddu; recomp_jump(c, 0x55e7dfu); return;
}
__attribute__((noinline)) void fn_0055e7df(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0055e7df MOVZX EAX,word ptr [ESI + 0x8] */
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 0055e7e3 LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = shl32_f(c, c->r[0], 0x3u);  /* 0055e7e6 SHL EAX,0x3 */
    c->r[1] = rd32((c->r[0] + 0xab83a0u));  /* 0055e7e9 MOV ECX,dword ptr [EAX + 0xab83a0] */
    {   /* 0055e7ef TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e7f1u; recomp_jump(c, 0x55e87eu); return; }  /* 0055e7f1 JE 0x55e87e */
    c->eip = 0x55e7f1u; recomp_jump(c, 0x55e7f7u); return;
}
__attribute__((noinline)) void fn_0055e7f7(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0xab8390u))) & 0xffu);  /* 0055e7f7 MOV DL,byte ptr [EAX + 0xab8390] */
    {   /* 0055e7fd TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e7ffu; recomp_jump(c, 0x55e805u); return; }  /* 0055e7ff JE 0x55e805 */
    c->eip = 0x55e7ffu; recomp_jump(c, 0x55e801u); return;
}
__attribute__((noinline)) void fn_0055e801(X86 *RECOMP_CTX c) {
    {   /* 0055e801 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e803u; recomp_jump(c, 0x55e87eu); return; }  /* 0055e803 JE 0x55e87e */
    c->eip = 0x55e803u; recomp_jump(c, 0x55e805u); return;
}
__attribute__((noinline)) void fn_0055e805(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0055e805 MOV EAX,dword ptr [ESI + 0x10] */
    c->r[2] = (c->r[4] + 0x10u);  /* 0055e808 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0055e80c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e80d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e80e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e80f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e810 CALL ECX */
        uint32_t t_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], 0x55e812u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55e810u; recomp_jump(c, 0x55e812u); return;
}
__attribute__((noinline)) void fn_0055e812(X86 *RECOMP_CTX c) {
    {   /* 0055e812 ADD ESP,0x10 */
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
    {   /* 0055e815 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e817u; recomp_jump(c, 0x55e87eu); return; }  /* 0055e817 JE 0x55e87e */
    c->eip = 0x55e817u; recomp_jump(c, 0x55e819u); return;
}
__attribute__((noinline)) void fn_0055e819(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055e819 MOV CL,byte ptr [ESI] */
    {   /* 0055e81b TEST CL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e81eu; recomp_jump(c, 0x55e830u); return; }  /* 0055e81e JE 0x55e830 */
    c->eip = 0x55e81eu; recomp_jump(c, 0x55e820u); return;
}
__attribute__((noinline)) void fn_0055e820(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055e820 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0055e823 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e825u; recomp_jump(c, 0x55e830u); return; }  /* 0055e825 JE 0x55e830 */
    c->eip = 0x55e825u; recomp_jump(c, 0x55e827u); return;
}
__attribute__((noinline)) void fn_0055e827(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x24u));  /* 0055e827 MOV EDX,dword ptr [EAX + 0x24] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0055e82a MOV dword ptr [ESP + 0x1c],EDX */
    c->eip = 0x55e82eu; recomp_jump(c, 0x55e837u); return;  /* 0055e82e JMP 0x55e837 */
}
__attribute__((noinline)) void fn_0055e830(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055e830 MOV EAX,dword ptr [ESI + 0x4] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0055e833 MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x55e833u; recomp_jump(c, 0x55e837u); return;
}
__attribute__((noinline)) void fn_0055e837(X86 *RECOMP_CTX c) {
    fpush(c, rdf64((c->r[4] + 0x10u)));  /* 0055e837 FLD double ptr [ESP + 0x10] */
    c->r[0] = (uint32_t)((uint8_t)c->r[1]);  /* 0055e83b MOVZX EAX,CL */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0055e83e MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0055e842 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e843 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 0055e844 SHR EAX,0x5 */
    {   /* 0055e847 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0055e84a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e84b CALL 0x55e170 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e850u);
        recomp_call(c, 0x55e170u);
    }
    c->eip = 0x55e84bu; recomp_jump(c, 0x55e850u); return;
}
__attribute__((noinline)) void fn_0055e850(X86 *RECOMP_CTX c) {
    {   /* 0055e850 ADD ESP,0xc */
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
    {   /* 0055e853 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e855u; recomp_jump(c, 0x55e880u); return; }  /* 0055e855 JNE 0x55e880 */
    c->eip = 0x55e855u; recomp_jump(c, 0x55e857u); return;
}
__attribute__((noinline)) void fn_0055e857(X86 *RECOMP_CTX c) {
    {   /* 0055e857 CMP word ptr [ESI + 0x8],0x4c */
        uint32_t ad_ = (c->r[6] + 0x8u);
        uint32_t a_ = rd16(ad_), b_ = 0x4cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e85cu; recomp_jump(c, 0x55e880u); return; }  /* 0055e85c JNE 0x55e880 */
    c->eip = 0x55e85cu; recomp_jump(c, 0x55e85eu); return;
}
__attribute__((noinline)) void fn_0055e85e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0055e85e MOV CL,byte ptr [ESI] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[1], 0x5u)) & 0xffu);  /* 0055e860 SHR CL,0x5 */
    {   /* 0055e863 CMP CL,0x2 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e866u; recomp_jump(c, 0x55e86du); return; }  /* 0055e866 JE 0x55e86d */
    c->eip = 0x55e866u; recomp_jump(c, 0x55e868u); return;
}
__attribute__((noinline)) void fn_0055e868(X86 *RECOMP_CTX c) {
    {   /* 0055e868 CMP CL,0x3 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e86bu; recomp_jump(c, 0x55e880u); return; }  /* 0055e86b JNE 0x55e880 */
    c->eip = 0x55e86bu; recomp_jump(c, 0x55e86du); return;
}
__attribute__((noinline)) void fn_0055e86d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0055e86d MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0055e871 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055e872 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055e873 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr8(c->r[2], (uint8_t)(0x1u));  /* 0055e874 MOV byte ptr [EDX],0x1 */
    {   /* 0055e877 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055e878 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0055e87b RET 0xc */
}
__attribute__((noinline)) void fn_0055e87e(X86 *RECOMP_CTX c) {
    {   /* 0055e87e XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55e87eu; recomp_jump(c, 0x55e880u); return;
}
__attribute__((noinline)) void fn_0055e880(X86 *RECOMP_CTX c) {
    {   /* 0055e880 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055e881 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055e882 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0055e883 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055e884 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0055e887 RET 0xc */
}
__attribute__((noinline)) void fn_0055e890(X86 *RECOMP_CTX c) {
    {   /* 0055e890 SUB ESP,0x18 */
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
    {   /* 0055e893 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e894 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e895 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0055e896 MOV EDI,ECX */
    c->r[0] = c->r[7];  /* 0055e898 MOV EAX,EDI */
    c->r[1] = rd32(c->r[0]);  /* 0055e89a MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0055e89c MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0055e89f MOV dword ptr [ESP + 0xc],ECX */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0055e8a3 MOV ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0055e8a6 MOV dword ptr [ESP + 0x10],EDX */
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 0055e8aa MOV EDX,dword ptr [EAX + 0xc] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 0055e8ad MOV dword ptr [ESP + 0x14],ECX */
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0055e8b1 MOV ECX,dword ptr [EAX + 0x10] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0055e8b4 MOV dword ptr [ESP + 0x18],EDX */
    c->r[2] = rd32((c->r[0] + 0x14u));  /* 0055e8b8 MOV EDX,dword ptr [EAX + 0x14] */
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x8u)));  /* 0055e8bb MOVZX EAX,word ptr [EDI + 0x8] */
    {   /* 0055e8bf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0055e8c0 MOV dword ptr [ESP + 0x20],ECX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 0055e8c4 MOV dword ptr [ESP + 0x24],EDX */
    {   /* 0055e8c8 CALL 0x55ef10 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e8cdu);
        recomp_call(c, 0x55ef10u);
    }
    c->eip = 0x55e8c8u; recomp_jump(c, 0x55e8cdu); return;
}
__attribute__((noinline)) void fn_0055e8cd(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0055e8cd MOV EBX,EAX */
    {   /* 0055e8cf ADD ESP,0x4 */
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
    {   /* 0055e8d2 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055e8d4 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x55e8d6u; recomp_jump(c, 0x55e8feu); return; }  /* 0055e8d6 JLE 0x55e8fe */
    c->eip = 0x55e8d6u; recomp_jump(c, 0x55e8d8u); return;
}
__attribute__((noinline)) void fn_0055e8d8(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[7] + 0x8u)));  /* 0055e8d8 MOVZX ECX,word ptr [EDI + 0x8] */
    {   /* 0055e8dc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e8dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e8de CALL 0x55ef30 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e8e3u);
        recomp_call(c, 0x55ef30u);
    }
    c->eip = 0x55e8deu; recomp_jump(c, 0x55e8e3u); return;
}
__attribute__((noinline)) void fn_0055e8e3(X86 *RECOMP_CTX c) {
    {   /* 0055e8e3 ADD ESP,0x8 */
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
    {   /* 0055e8e6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e8e8u; recomp_jump(c, 0x55e8f9u); return; }  /* 0055e8e8 JE 0x55e8f9 */
    c->eip = 0x55e8e8u; recomp_jump(c, 0x55e8eau); return;
}
__attribute__((noinline)) void fn_0055e8ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + c->r[6] * 4u + 0x18u));  /* 0055e8ea MOV EAX,dword ptr [ESP + ESI*0x4 + 0x18] */
    {   /* 0055e8ee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e8f0u; recomp_jump(c, 0x55e8f9u); return; }  /* 0055e8f0 JE 0x55e8f9 */
    c->eip = 0x55e8f0u; recomp_jump(c, 0x55e8f2u); return;
}
__attribute__((noinline)) void fn_0055e8f2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 0055e8f2 MOV EDX,dword ptr [EAX + 0xc] */
    wr32((c->r[4] + c->r[6] * 4u + 0x18u), (uint32_t)(c->r[2]));  /* 0055e8f5 MOV dword ptr [ESP + ESI*0x4 + 0x18],EDX */
    c->eip = 0x55e8f5u; recomp_jump(c, 0x55e8f9u); return;
}
__attribute__((noinline)) void fn_0055e8f9(X86 *RECOMP_CTX c) {
    {   /* 0055e8f9 INC ESI */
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
    {   /* 0055e8fa CMP ESI,EBX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x55e8fcu; recomp_jump(c, 0x55e8d8u); return; }  /* 0055e8fc JL 0x55e8d8 */
    c->eip = 0x55e8fcu; recomp_jump(c, 0x55e8feu); return;
}
__attribute__((noinline)) void fn_0055e8fe(X86 *RECOMP_CTX c) {
    {   /* 0055e8fe TEST byte ptr [EDI],0x4 */
        uint32_t r_ = (rd8(c->r[7]) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e901u; recomp_jump(c, 0x55e911u); return; }  /* 0055e901 JE 0x55e911 */
    c->eip = 0x55e901u; recomp_jump(c, 0x55e903u); return;
}
__attribute__((noinline)) void fn_0055e903(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0055e903 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0055e906 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e908u; recomp_jump(c, 0x55e911u); return; }  /* 0055e908 JE 0x55e911 */
    c->eip = 0x55e908u; recomp_jump(c, 0x55e90au); return;
}
__attribute__((noinline)) void fn_0055e90a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 0055e90a MOV EAX,dword ptr [EDI + 0xc] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0055e90d MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x55e90du; recomp_jump(c, 0x55e911u); return;
}
__attribute__((noinline)) void fn_0055e911(X86 *RECOMP_CTX c) {
    {   /* 0055e911 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0055e913 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0055e917 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e918 PUSH 0x41445443 */
        uint32_t v_ = 0x41445443u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e91d CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e922u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x55e91du; recomp_jump(c, 0x55e922u); return;
}
__attribute__((noinline)) void fn_0055e922(X86 *RECOMP_CTX c) {
    {   /* 0055e922 ADD ESP,0xc */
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
    {   /* 0055e925 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055e926 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055e927 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055e928 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055e92b RET */
}
__attribute__((noinline)) void fn_0055e930(X86 *RECOMP_CTX c) {
    {   /* 0055e930 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0055e931 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0055e935 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055e937 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0055e938 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x55e93au; recomp_jump(c, 0x55e976u); return; }  /* 0055e93a JE 0x55e976 */
    c->eip = 0x55e93au; recomp_jump(c, 0x55e93cu); return;
}
__attribute__((noinline)) void fn_0055e93c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0055e93c MOV ECX,ESI */
    {   /* 0055e93e CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e943u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x55e93eu; recomp_jump(c, 0x55e943u); return;
}
__attribute__((noinline)) void fn_0055e943(X86 *RECOMP_CTX c) {
    {   /* 0055e943 CMP EAX,0x54445443 */
        uint32_t a_ = c->r[0], b_ = 0x54445443u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55e948u; recomp_jump(c, 0x55e958u); return; }  /* 0055e948 JE 0x55e958 */
    c->eip = 0x55e948u; recomp_jump(c, 0x55e94au); return;
}
__attribute__((noinline)) void fn_0055e94a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0055e94a MOV ECX,ESI */
    {   /* 0055e94c CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e951u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x55e94cu; recomp_jump(c, 0x55e951u); return;
}
__attribute__((noinline)) void fn_0055e951(X86 *RECOMP_CTX c) {
    {   /* 0055e951 CMP EAX,0x41445443 */
        uint32_t a_ = c->r[0], b_ = 0x41445443u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55e956u; recomp_jump(c, 0x55e976u); return; }  /* 0055e956 JNE 0x55e976 */
    c->eip = 0x55e956u; recomp_jump(c, 0x55e958u); return;
}
__attribute__((noinline)) void fn_0055e958(X86 *RECOMP_CTX c) {
    {   /* 0055e958 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055e959 MOV ECX,ESI */
    {   /* 0055e95b CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e960u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x55e95bu; recomp_jump(c, 0x55e960u); return;
}
__attribute__((noinline)) void fn_0055e960(X86 *RECOMP_CTX c) {
    {   /* 0055e960 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e962 CMP EAX,0x54445443 */
        uint32_t a_ = c->r[0], b_ = 0x54445443u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055e967 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055e968 MOV ECX,ESI */
    c->r[3] = (c->r[3] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0055e96a SETE BL */
    {   /* 0055e96d CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55e972u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x55e96du; recomp_jump(c, 0x55e972u); return;
}
__attribute__((noinline)) void fn_0055e972(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + 0x14u), (uint8_t)((uint8_t)c->r[3]));  /* 0055e972 MOV byte ptr [EDI + 0x14],BL */
    {   /* 0055e975 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x55e975u; recomp_jump(c, 0x55e976u); return;
}
__attribute__((noinline)) void fn_0055e976(X86 *RECOMP_CTX c) {
    {   /* 0055e976 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055e977 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055e978 RET 0x4 */
}
__attribute__((noinline)) void fn_0055e980(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055e980 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0055e984 CMP EAX,0x1000 */
        uint32_t a_ = c->r[0], b_ = 0x1000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[0];  /* 0055e989 MOV EDX,EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x55e98bu; recomp_jump(c, 0x55e99cu); return; }  /* 0055e98b JL 0x55e99c */
    c->eip = 0x55e98bu; recomp_jump(c, 0x55e98du); return;
}
__attribute__((noinline)) void fn_0055e98d(X86 *RECOMP_CTX c) {
    {   /* 0055e98d CMP EAX,0x116b */
        uint32_t a_ = c->r[0], b_ = 0x116bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x55e992u; recomp_jump(c, 0x55e99cu); return; }  /* 0055e992 JGE 0x55e99c */
    c->eip = 0x55e992u; recomp_jump(c, 0x55e994u); return;
}
__attribute__((noinline)) void fn_0055e994(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0xfffff000u);  /* 0055e994 LEA EDX,dword ptr [EAX + -0x1000] */
    c->eip = 0x55e99au; recomp_jump(c, 0x55e9b0u); return;  /* 0055e99a JMP 0x55e9b0 */
}
__attribute__((noinline)) void fn_0055e99c(X86 *RECOMP_CTX c) {
    {   /* 0055e99c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x55e99eu; recomp_jump(c, 0x55ea63u); return; }  /* 0055e99e JL 0x55ea63 */
    c->eip = 0x55e99eu; recomp_jump(c, 0x55e9a4u); return;
}
__attribute__((noinline)) void fn_0055e9a4(X86 *RECOMP_CTX c) {
    {   /* 0055e9a4 CMP EAX,0x16b */
        uint32_t a_ = c->r[0], b_ = 0x16bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x55e9a9u; recomp_jump(c, 0x55e9b0u); return; }  /* 0055e9a9 JGE 0x55e9b0 */
    c->eip = 0x55e9a9u; recomp_jump(c, 0x55e9abu); return;
}
__attribute__((noinline)) void fn_0055e9ab(X86 *RECOMP_CTX c) {
    {   /* 0055e9ab ADD EAX,0x1000 */
        uint32_t a_ = c->r[0], b_ = 0x1000u;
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
    c->eip = 0x55e9abu; recomp_jump(c, 0x55e9b0u); return;
}
__attribute__((noinline)) void fn_0055e9b0(X86 *RECOMP_CTX c) {
    {   /* 0055e9b0 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x55e9b2u; recomp_jump(c, 0x55ea63u); return; }  /* 0055e9b2 JL 0x55ea63 */
    c->eip = 0x55e9b2u; recomp_jump(c, 0x55e9b8u); return;
}
__attribute__((noinline)) void fn_0055e9b8(X86 *RECOMP_CTX c) {
    {   /* 0055e9b8 CMP EDX,0x16b */
        uint32_t a_ = c->r[2], b_ = 0x16bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x55e9beu; recomp_jump(c, 0x55ea63u); return; }  /* 0055e9be JGE 0x55ea63 */
    c->eip = 0x55e9beu; recomp_jump(c, 0x55e9c4u); return;
}
__attribute__((noinline)) void fn_0055e9c4(X86 *RECOMP_CTX c) {
    {   /* 0055e9c4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e9c5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055e9c6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[1] + 0x8u);  /* 0055e9c7 LEA ESI,dword ptr [ECX + 0x8] */
    {   /* 0055e9ca XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055e9cc CMP EAX,0x1068 */
        uint32_t a_ = c->r[0], b_ = 0x1068u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[6];  /* 0055e9d1 MOV EBX,ESI */
    wr32(c->r[3], (uint32_t)(c->r[7]));  /* 0055e9d3 MOV dword ptr [EBX],EDI */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[7]));  /* 0055e9d5 MOV dword ptr [EBX + 0x4],EDI */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[7]));  /* 0055e9d8 MOV dword ptr [EBX + 0x8],EDI */
    {   /* 0055e9db POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr16(c->r[6], (uint16_t)((uint16_t)c->r[2]));  /* 0055e9dc MOV word ptr [ESI],DX */
    {   /* 0055e9df POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055e9e0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x55e9e1u; recomp_jump(c, 0x55ea18u); return; }  /* 0055e9e1 JG 0x55ea18 */
    c->eip = 0x55e9e1u; recomp_jump(c, 0x55e9e3u); return;
}
__attribute__((noinline)) void fn_0055e9e3(X86 *RECOMP_CTX c) {
    {   /* 0055e9e3 CMP EAX,0x1065 */
        uint32_t a_ = c->r[0], b_ = 0x1065u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x55e9e8u; recomp_jump(c, 0x55ea4fu); return; }  /* 0055e9e8 JGE 0x55ea4f */
    c->eip = 0x55e9e8u; recomp_jump(c, 0x55e9eau); return;
}
__attribute__((noinline)) void fn_0055e9ea(X86 *RECOMP_CTX c) {
    {   /* 0055e9ea ADD EAX,0xffffefff */
        uint32_t a_ = c->r[0], b_ = 0xffffefffu;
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
    {   /* 0055e9ef CMP EAX,0x5a */
        uint32_t a_ = c->r[0], b_ = 0x5au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x55e9f2u; recomp_jump(c, 0x55ea63u); return; }  /* 0055e9f2 JA 0x55ea63 */
    c->eip = 0x55e9f2u; recomp_jump(c, 0x55e9f4u); return;
}
__attribute__((noinline)) void fn_0055e9f4(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x55ea74u)));  /* 0055e9f4 MOVZX EAX,byte ptr [EAX + 0x55ea74] */
    {   /* 0055e9fb JMP dword ptr [EAX*0x4 + 0x55ea68] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x55ea68u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0055ea02(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0055ea02 MOV AL,byte ptr [ECX] */
    {   /* 0055ea04 AND AL,0x1f */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1fu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055ea06 OR AL,0x80 */
        uint32_t r_ = ((uint8_t)c->r[0] | 0x80u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055ea08 TEST AL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[0]));  /* 0055ea0a MOV byte ptr [ECX],AL */
    if (!c->eflags_zf) { c->eip = 0x55ea0cu; recomp_jump(c, 0x55ea63u); return; }  /* 0055ea0c JNE 0x55ea63 */
    c->eip = 0x55ea0cu; recomp_jump(c, 0x55ea0eu); return;
}
__attribute__((noinline)) void fn_0055ea0e(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(0x42c80000u));  /* 0055ea0e MOV dword ptr [ECX + 0x4],0x42c80000 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055ea15 RET 0x4 */
}
__attribute__((noinline)) void fn_0055ea18(X86 *RECOMP_CTX c) {
    {   /* 0055ea18 ADD EAX,0xffffef96 */
        uint32_t a_ = c->r[0], b_ = 0xffffef96u;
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
    {   /* 0055ea1d CMP EAX,0xcc */
        uint32_t a_ = c->r[0], b_ = 0xccu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x55ea22u; recomp_jump(c, 0x55ea63u); return; }  /* 0055ea22 JA 0x55ea63 */
    c->eip = 0x55ea22u; recomp_jump(c, 0x55ea24u); return;
}
__attribute__((noinline)) void fn_0055ea24(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[0] + 0x55eae0u)));  /* 0055ea24 MOVZX EDX,byte ptr [EAX + 0x55eae0] */
    {   /* 0055ea2b JMP dword ptr [EDX*0x4 + 0x55ead0] */
        uint32_t t_ = rd32((c->r[2] * 4u + 0x55ead0u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0055ea32(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0055ea32 MOV AL,byte ptr [ECX] */
    {   /* 0055ea34 AND AL,0x1f */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1fu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055ea36 OR AL,0x20 */
        uint32_t r_ = ((uint8_t)c->r[0] | 0x20u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055ea38 TEST AL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[0]));  /* 0055ea3a MOV byte ptr [ECX],AL */
    if (!c->eflags_zf) { c->eip = 0x55ea3cu; recomp_jump(c, 0x55ea63u); return; }  /* 0055ea3c JNE 0x55ea63 */
    c->eip = 0x55ea3cu; recomp_jump(c, 0x55ea3eu); return;
}
__attribute__((noinline)) void fn_0055ea3e(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(0x0u));  /* 0055ea3e MOV dword ptr [ECX + 0x4],0x0 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055ea45 RET 0x4 */
}
__attribute__((noinline)) void fn_0055ea48(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0xcu), (uint32_t)(0x21u));  /* 0055ea48 MOV dword ptr [ECX + 0xc],0x21 */
    c->eip = 0x55ea48u; recomp_jump(c, 0x55ea4fu); return;
}
__attribute__((noinline)) void fn_0055ea4f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0055ea4f MOV DL,byte ptr [ECX] */
    {   /* 0055ea51 AND DL,0x1f */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1fu) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[2]) & 0xffu);  /* 0055ea54 MOV AL,DL */
    {   /* 0055ea56 TEST AL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[2]));  /* 0055ea58 MOV byte ptr [ECX],DL */
    if (!c->eflags_zf) { c->eip = 0x55ea5au; recomp_jump(c, 0x55ea63u); return; }  /* 0055ea5a JNE 0x55ea63 */
    c->eip = 0x55ea5au; recomp_jump(c, 0x55ea5cu); return;
}
__attribute__((noinline)) void fn_0055ea5c(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(0x3f800000u));  /* 0055ea5c MOV dword ptr [ECX + 0x4],0x3f800000 */
    c->eip = 0x55ea5cu; recomp_jump(c, 0x55ea63u); return;
}
__attribute__((noinline)) void fn_0055ea63(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055ea63 RET 0x4 */
}
__attribute__((noinline)) void fn_0055ebb0(X86 *RECOMP_CTX c) {
    {   /* 0055ebb0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[1];  /* 0055ebb2 MOV EDX,ECX */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0055ebb4 MOV dword ptr [EDX],EAX */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 0055ebb6 MOV dword ptr [EDX + 0x4],EAX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0055ebb9 MOV dword ptr [EDX + 0x8],EAX */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[0]));  /* 0055ebbc MOV dword ptr [EDX + 0xc],EAX */
    wr32((c->r[2] + 0x10u), (uint32_t)(c->r[0]));  /* 0055ebbf MOV dword ptr [EDX + 0x10],EAX */
    {   /* 0055ebc2 PUSH 0x104c */
        uint32_t v_ = 0x104cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[2] + 0x14u), (uint32_t)(c->r[0]));  /* 0055ebc7 MOV dword ptr [EDX + 0x14],EAX */
    {   /* 0055ebca CALL 0x55e980 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ebcfu);
        recomp_call(c, 0x55e980u);
    }
    c->eip = 0x55ebcau; recomp_jump(c, 0x55ebcfu); return;
}
__attribute__((noinline)) void fn_0055ebcf(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0055ebcf MOV EAX,ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055ebd1 RET */
}
__attribute__((noinline)) void fn_0055ebe0(X86 *RECOMP_CTX c) {
    {   /* 0055ebe0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ebe2 PUSH 0x980a46 */
        uint32_t v_ = 0x980a46u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0055ebe7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0055ebed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0055ebee MOV dword ptr FS:[0x0],ESP */
    {   /* 0055ebf5 SUB ESP,0x840 */
        uint32_t a_ = c->r[4], b_ = 0x840u;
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
    c->r[0] = rd32(0xad3404u);  /* 0055ebfb MOV EAX,dword ptr [0xad3404] */
    {   /* 0055ec00 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ec01 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ec02 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x85cu));  /* 0055ec03 MOV ESI,dword ptr [ESP + 0x85c] */
    {   /* 0055ec0a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0055ec0b MOV EDI,ECX */
    wr32((c->r[4] + 0x84cu), (uint32_t)(c->r[0]));  /* 0055ec0d MOV dword ptr [ESP + 0x84c],EAX */
    {   /* 0055ec14 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x14u))) & 0xffu);  /* 0055ec16 MOV AL,byte ptr [EDI + 0x14] */
    c->r[3] = (c->r[7] + 0x8u);  /* 0055ec19 LEA EBX,dword ptr [EDI + 0x8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 0055ec1c MOV dword ptr [ESP + 0x1c],EDI */
    {   /* 0055ec20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ec21 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ec22 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ec23 CALL 0x55f060 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ec28u);
        recomp_call(c, 0x55f060u);
    }
    c->eip = 0x55ec23u; recomp_jump(c, 0x55ec28u); return;
}
__attribute__((noinline)) void fn_0055ec28(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16(c->r[3]));  /* 0055ec28 MOVZX EAX,word ptr [EBX] */
    c->r[1] = (c->r[0] + c->r[0] * 4u);  /* 0055ec2b LEA ECX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = rd32((c->r[1] * 8u + 0xab83a0u));  /* 0055ec2e MOV EAX,dword ptr [ECX*0x8 + 0xab83a0] */
    {   /* 0055ec35 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055ec37 ADD ESP,0xc */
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
    {   /* 0055ec3a CMP EAX,EBP */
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
    if (!c->eflags_zf) { c->eip = 0x55ec3cu; recomp_jump(c, 0x55ed61u); return; }  /* 0055ec3c JNE 0x55ed61 */
    c->eip = 0x55ec3cu; recomp_jump(c, 0x55ec42u); return;
}
__attribute__((noinline)) void fn_0055ec42(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x4u))) & 0xffu);  /* 0055ec42 MOV AL,byte ptr [ESI + 0x4] */
    {   /* 0055ec45 CMP AL,0x3a */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x3au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55ec47u; recomp_jump(c, 0x55ed04u); return; }  /* 0055ec47 JNE 0x55ed04 */
    c->eip = 0x55ec47u; recomp_jump(c, 0x55ec4du); return;
}
__attribute__((noinline)) void fn_0055ec4d(X86 *RECOMP_CTX c) {
    {   /* 0055ec4d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ec4e PUSH 0xab1ae4 */
        uint32_t v_ = 0xab1ae4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ec53 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ec58 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ec59 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ec5a CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x55ec5fu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x55ec5au; recomp_jump(c, 0x55ec5fu); return;
}
__attribute__((noinline)) void fn_0055ec5f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0055ec5f MOV EDI,EAX */
    {   /* 0055ec61 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ec62 CALL 0x524670 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ec67u);
        recomp_call(c, 0x524670u);
    }
    c->eip = 0x55ec62u; recomp_jump(c, 0x55ec67u); return;
}
__attribute__((noinline)) void fn_0055ec67(X86 *RECOMP_CTX c) {
    {   /* 0055ec67 ADD ESP,0x18 */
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
    c->r[3] = c->r[0];  /* 0055ec6a MOV EBX,EAX */
    {   /* 0055ec6c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0055ec6d MOV ECX,EBX */
    {   /* 0055ec6f CALL 0x524560 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ec74u);
        recomp_call(c, 0x524560u);
    }
    c->eip = 0x55ec6fu; recomp_jump(c, 0x55ec74u); return;
}
__attribute__((noinline)) void fn_0055ec74(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0055ec74 MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[5]));  /* 0055ec78 MOV dword ptr [ESP + 0x24],EBP */
    wr16((c->r[4] + 0x28u), (uint16_t)((uint16_t)c->r[5]));  /* 0055ec7c MOV word ptr [ESP + 0x28],BP */
    wr16((c->r[4] + 0x2au), (uint16_t)((uint16_t)c->r[5]));  /* 0055ec81 MOV word ptr [ESP + 0x2a],BP */
    {   /* 0055ec86 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x28u);  /* 0055ec87 LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 0055ec8b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055ec8c MOV ECX,EDI */
    wr32((c->r[4] + 0x860u), (uint32_t)(c->r[5]));  /* 0055ec8e MOV dword ptr [ESP + 0x860],EBP */
    {   /* 0055ec95 CALL 0x5260c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ec9au);
        recomp_call(c, 0x5260c0u);
    }
    c->eip = 0x55ec95u; recomp_jump(c, 0x55ec9au); return;
}
__attribute__((noinline)) void fn_0055ec9a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0055ec9a MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 0055ec9e MOV EDX,dword ptr [ECX + 0xc] */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0055eca1 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[3] + 0xcu));  /* 0055eca5 MOV EAX,dword ptr [EBX + 0xc] */
    c->r[7] = rd32((c->r[7] + 0xcu));  /* 0055eca8 MOV EDI,dword ptr [EDI + 0xc] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0055ecab MOV dword ptr [ESP + 0x14],EDX */
    c->r[2] = rd32(c->r[3]);  /* 0055ecaf MOV EDX,dword ptr [EBX] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0055ecb1 MOV dword ptr [ESP + 0x20],ECX */
    {   /* 0055ecb5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0055ecb6 MOV ECX,EBX */
    {   /* 0055ecb8 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55ecbeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55ecb8u; recomp_jump(c, 0x55ecbeu); return;
}
__attribute__((noinline)) void fn_0055ecbe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0055ecbe MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32(c->r[1]);  /* 0055ecc2 MOV EDX,dword ptr [ECX] */
    {   /* 0055ecc4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0055ecc5 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0055ecc9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ecca CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55ecd0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55eccau; recomp_jump(c, 0x55ecd0u); return;
}
__attribute__((noinline)) void fn_0055ecd0(X86 *RECOMP_CTX c) {
    {   /* 0055ecd0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0055ecd1 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0055ecd5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ecd6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 0055ecd7 LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 0055ecdb PUSH 0xa1198c */
        uint32_t v_ = 0xa1198cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ece0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ece1 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ece6u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x55ece1u; recomp_jump(c, 0x55ece6u); return;
}
__attribute__((noinline)) void fn_0055ece6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 0055ece6 MOV EDX,dword ptr [ESP + 0x44] */
    {   /* 0055ecea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x87cu), (uint32_t)(0xffffffffu));  /* 0055eceb MOV dword ptr [ESP + 0x87c],0xffffffff */
    {   /* 0055ecf6 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ecfbu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x55ecf6u; recomp_jump(c, 0x55ecfbu); return;
}
__attribute__((noinline)) void fn_0055ecfb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x40u));  /* 0055ecfb MOV EDI,dword ptr [ESP + 0x40] */
    {   /* 0055ecff ADD ESP,0x24 */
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
    c->eip = 0x55ed02u; recomp_jump(c, 0x55ed33u); return;  /* 0055ed02 JMP 0x55ed33 */
}
__attribute__((noinline)) void fn_0055ed04(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0055ed04 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32(c->r[6]);  /* 0055ed07 MOV EDX,dword ptr [ESI] */
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0055ed09 MOVZX EAX,AL */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0055ed0c LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[3] = rd32((c->r[0] * 4u + 0xab23ecu));  /* 0055ed0f MOV EBX,dword ptr [EAX*0x4 + 0xab23ec] */
    {   /* 0055ed16 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055ed17 MOV ECX,ESI */
    {   /* 0055ed19 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55ed1fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55ed19u; recomp_jump(c, 0x55ed1fu); return;
}
__attribute__((noinline)) void fn_0055ed1f(X86 *RECOMP_CTX c) {
    {   /* 0055ed1f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ed20 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x38u);  /* 0055ed21 LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 0055ed25 PUSH 0xa24424 */
        uint32_t v_ = 0xa24424u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ed2a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ed2b CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ed30u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x55ed2bu; recomp_jump(c, 0x55ed30u); return;
}
__attribute__((noinline)) void fn_0055ed30(X86 *RECOMP_CTX c) {
    {   /* 0055ed30 ADD ESP,0x14 */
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
    c->eip = 0x55ed30u; recomp_jump(c, 0x55ed33u); return;
}
__attribute__((noinline)) void fn_0055ed33(X86 *RECOMP_CTX c) {
    {   /* 0055ed33 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055ed35 MOV ECX,ESI */
    {   /* 0055ed37 CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ed3cu);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x55ed37u; recomp_jump(c, 0x55ed3cu); return;
}
__attribute__((noinline)) void fn_0055ed3c(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[7] + 0x8u)));  /* 0055ed3c MOVZX ECX,word ptr [EDI + 0x8] */
    c->r[1] = (c->r[1] + c->r[1] * 4u);  /* 0055ed40 LEA ECX,dword ptr [ECX + ECX*0x4] */
    c->r[2] = rd32((c->r[1] * 8u + 0xab8380u));  /* 0055ed43 MOV EDX,dword ptr [ECX*0x8 + 0xab8380] */
    {   /* 0055ed4a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ed4b ADD EAX,0x1c */
        uint32_t a_ = c->r[0], b_ = 0x1cu;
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
    {   /* 0055ed4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x34u);  /* 0055ed4f LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 0055ed53 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ed54 PUSH 0xa243c8 */
        uint32_t v_ = 0xa243c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ed59 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ed5eu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55ed59u; recomp_jump(c, 0x55ed5eu); return;
}
__attribute__((noinline)) void fn_0055ed5e(X86 *RECOMP_CTX c) {
    {   /* 0055ed5e ADD ESP,0x10 */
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
    c->eip = 0x55ed5eu; recomp_jump(c, 0x55ed61u); return;
}
__attribute__((noinline)) void fn_0055ed61(X86 *RECOMP_CTX c) {
    {   /* 0055ed61 TEST byte ptr [EDI],0x4 */
        uint32_t r_ = (rd8(c->r[7]) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55ed64u; recomp_jump(c, 0x55eedeu); return; }  /* 0055ed64 JE 0x55eede */
    c->eip = 0x55ed64u; recomp_jump(c, 0x55ed6au); return;
}
__attribute__((noinline)) void fn_0055ed6a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0055ed6a MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0055ed6d CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x55ed6fu; recomp_jump(c, 0x55eedeu); return; }  /* 0055ed6f JE 0x55eede */
    c->eip = 0x55ed6fu; recomp_jump(c, 0x55ed75u); return;
}
__attribute__((noinline)) void fn_0055ed75(X86 *RECOMP_CTX c) {
    {   /* 0055ed75 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055ed77 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0055ed79 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0055ed7d CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ed82u);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x55ed7du; recomp_jump(c, 0x55ed82u); return;
}
__attribute__((noinline)) void fn_0055ed82(X86 *RECOMP_CTX c) {
    {   /* 0055ed82 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0055ed83 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0055ed87 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ed88 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ed8du);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x55ed88u; recomp_jump(c, 0x55ed8du); return;
}
__attribute__((noinline)) void fn_0055ed8d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0055ed8d MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0055ed91 ADD ESP,0x8 */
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
    {   /* 0055ed94 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ed95 PUSH 0xab03b0 */
        uint32_t v_ = 0xab03b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ed9a PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ed9f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055eda0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055eda1 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x55eda6u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x55eda1u; recomp_jump(c, 0x55eda6u); return;
}
__attribute__((noinline)) void fn_0055eda6(X86 *RECOMP_CTX c) {
    {   /* 0055eda6 ADD ESP,0x4 */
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
    {   /* 0055eda9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055edaa CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x55edafu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x55edaau; recomp_jump(c, 0x55edafu); return;
}
__attribute__((noinline)) void fn_0055edaf(X86 *RECOMP_CTX c) {
    {   /* 0055edaf ADD ESP,0x14 */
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
    {   /* 0055edb2 CMP EAX,EBP */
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
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 0055edb4 MOV dword ptr [EDI + 0x4],EAX */
    if (!c->eflags_zf) { c->eip = 0x55edb7u; recomp_jump(c, 0x55eedeu); return; }  /* 0055edb7 JNE 0x55eede */
    c->eip = 0x55edb7u; recomp_jump(c, 0x55edbdu); return;
}
__attribute__((noinline)) void fn_0055edbd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x4u))) & 0xffu);  /* 0055edbd MOV AL,byte ptr [ESI + 0x4] */
    {   /* 0055edc0 CMP AL,0x3a */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x3au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55edc2u; recomp_jump(c, 0x55ee8du); return; }  /* 0055edc2 JNE 0x55ee8d */
    c->eip = 0x55edc2u; recomp_jump(c, 0x55edc8u); return;
}
__attribute__((noinline)) void fn_0055edc8(X86 *RECOMP_CTX c) {
    {   /* 0055edc8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055edc9 PUSH 0xab1ae4 */
        uint32_t v_ = 0xab1ae4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055edce PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055edd3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055edd4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055edd5 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x55eddau);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x55edd5u; recomp_jump(c, 0x55eddau); return;
}
__attribute__((noinline)) void fn_0055edda(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0055edda MOV ESI,EAX */
    {   /* 0055eddc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055eddd CALL 0x524670 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ede2u);
        recomp_call(c, 0x524670u);
    }
    c->eip = 0x55edddu; recomp_jump(c, 0x55ede2u); return;
}
__attribute__((noinline)) void fn_0055ede2(X86 *RECOMP_CTX c) {
    {   /* 0055ede2 ADD ESP,0x18 */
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
    c->r[7] = c->r[0];  /* 0055ede5 MOV EDI,EAX */
    {   /* 0055ede7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0055ede8 MOV ECX,EDI */
    {   /* 0055edea CALL 0x524560 */
        c->r[4] -= 4; wr32(c->r[4], 0x55edefu);
        recomp_call(c, 0x524560u);
    }
    c->eip = 0x55edeau; recomp_jump(c, 0x55edefu); return;
}
__attribute__((noinline)) void fn_0055edef(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0055edef MOV EBX,EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0055edf1 MOV dword ptr [ESP + 0x14],EBP */
    wr16((c->r[4] + 0x18u), (uint16_t)((uint16_t)c->r[5]));  /* 0055edf5 MOV word ptr [ESP + 0x18],BP */
    wr16((c->r[4] + 0x1au), (uint16_t)((uint16_t)c->r[5]));  /* 0055edfa MOV word ptr [ESP + 0x1a],BP */
    {   /* 0055edff PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0055ee00 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0055ee04 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055ee05 MOV ECX,ESI */
    wr32((c->r[4] + 0x860u), (uint32_t)(0x1u));  /* 0055ee07 MOV dword ptr [ESP + 0x860],0x1 */
    {   /* 0055ee12 CALL 0x5260c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ee17u);
        recomp_call(c, 0x5260c0u);
    }
    c->eip = 0x55ee12u; recomp_jump(c, 0x55ee17u); return;
}
__attribute__((noinline)) void fn_0055ee17(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 0055ee17 MOV EAX,dword ptr [EDI + 0xc] */
    c->r[1] = rd32((c->r[3] + 0xcu));  /* 0055ee1a MOV ECX,dword ptr [EBX + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0055ee1d MOV EDX,dword ptr [ESP + 0x14] */
    c->r[6] = rd32((c->r[6] + 0xcu));  /* 0055ee21 MOV ESI,dword ptr [ESI + 0xc] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0055ee24 MOV dword ptr [ESP + 0x1c],ECX */
    {   /* 0055ee28 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 0055ee29 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0055ee2b MOV ECX,EDI */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 0055ee2d MOV dword ptr [ESP + 0x24],EDX */
    {   /* 0055ee31 CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55ee37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55ee31u; recomp_jump(c, 0x55ee37u); return;
}
__attribute__((noinline)) void fn_0055ee37(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0055ee37 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32(c->r[3]);  /* 0055ee3b MOV EDX,dword ptr [EBX] */
    {   /* 0055ee3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ee3e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0055ee3f MOV ECX,EBX */
    {   /* 0055ee41 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55ee47u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55ee41u; recomp_jump(c, 0x55ee47u); return;
}
__attribute__((noinline)) void fn_0055ee47(X86 *RECOMP_CTX c) {
    {   /* 0055ee47 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0055ee48 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0055ee4c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ee4d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ee4e PUSH 0xa1198c */
        uint32_t v_ = 0xa1198cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x458u);  /* 0055ee53 LEA ECX,dword ptr [ESP + 0x458] */
    {   /* 0055ee5a PUSH 0x410 */
        uint32_t v_ = 0x410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ee5f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ee60 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x55ee65u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x55ee60u; recomp_jump(c, 0x55ee65u); return;
}
__attribute__((noinline)) void fn_0055ee65(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 0055ee65 MOV EDX,dword ptr [ESP + 0x38] */
    {   /* 0055ee69 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x880u), (uint32_t)(0xffffffffu));  /* 0055ee6a MOV dword ptr [ESP + 0x880],0xffffffff */
    {   /* 0055ee75 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ee7au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x55ee75u; recomp_jump(c, 0x55ee7au); return;
}
__attribute__((noinline)) void fn_0055ee7a(X86 *RECOMP_CTX c) {
    {   /* 0055ee7a ADD ESP,0x28 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0055ee7d MOV dword ptr [ESP + 0x14],EBP */
    wr16((c->r[4] + 0x1au), (uint16_t)((uint16_t)c->r[5]));  /* 0055ee81 MOV word ptr [ESP + 0x1a],BP */
    wr16((c->r[4] + 0x18u), (uint16_t)((uint16_t)c->r[5]));  /* 0055ee86 MOV word ptr [ESP + 0x18],BP */
    c->eip = 0x55ee8bu; recomp_jump(c, 0x55eec4u); return;  /* 0055ee8b JMP 0x55eec4 */
}
__attribute__((noinline)) void fn_0055ee8d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0055ee8d MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32(c->r[6]);  /* 0055ee90 MOV EDX,dword ptr [ESI] */
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0055ee92 MOVZX EAX,AL */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0055ee95 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[7] = rd32((c->r[0] * 4u + 0xab23ecu));  /* 0055ee98 MOV EDI,dword ptr [EAX*0x4 + 0xab23ec] */
    {   /* 0055ee9f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055eea0 MOV ECX,ESI */
    {   /* 0055eea2 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55eea8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55eea2u; recomp_jump(c, 0x55eea8u); return;
}
__attribute__((noinline)) void fn_0055eea8(X86 *RECOMP_CTX c) {
    {   /* 0055eea8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055eea9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055eeaa PUSH 0xa24424 */
        uint32_t v_ = 0xa24424u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x44cu);  /* 0055eeaf LEA EAX,dword ptr [ESP + 0x44c] */
    {   /* 0055eeb6 PUSH 0x410 */
        uint32_t v_ = 0x410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055eebb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055eebc CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x55eec1u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x55eebcu; recomp_jump(c, 0x55eec1u); return;
}
__attribute__((noinline)) void fn_0055eec1(X86 *RECOMP_CTX c) {
    {   /* 0055eec1 ADD ESP,0x18 */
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
    c->eip = 0x55eec1u; recomp_jump(c, 0x55eec4u); return;
}
__attribute__((noinline)) void fn_0055eec4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0055eec4 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = (c->r[4] + 0x43cu);  /* 0055eec8 LEA ECX,dword ptr [ESP + 0x43c] */
    {   /* 0055eecf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055eed0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055eed1 PUSH 0xa24378 */
        uint32_t v_ = 0xa24378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055eed6 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55eedbu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55eed6u; recomp_jump(c, 0x55eedbu); return;
}
__attribute__((noinline)) void fn_0055eedb(X86 *RECOMP_CTX c) {
    {   /* 0055eedb ADD ESP,0xc */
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
    c->eip = 0x55eedbu; recomp_jump(c, 0x55eedeu); return;
}
__attribute__((noinline)) void fn_0055eede(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x850u));  /* 0055eede MOV ECX,dword ptr [ESP + 0x850] */
    {   /* 0055eee5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055eee6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055eee7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0055eee8 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x840u));  /* 0055eeef MOV ECX,dword ptr [ESP + 0x840] */
    {   /* 0055eef6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055eef7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x55eefcu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x55eef7u; recomp_jump(c, 0x55eefcu); return;
}
__attribute__((noinline)) void fn_0055eefc(X86 *RECOMP_CTX c) {
    {   /* 0055eefc ADD ESP,0x84c */
        uint32_t a_ = c->r[4], b_ = 0x84cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055ef02 RET 0x4 */
}
__attribute__((noinline)) void fn_0055ef10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0055ef10 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0055ef14 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055ef16 CMP ECX,0x16b */
        uint32_t a_ = c->r[1], b_ = 0x16bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x55ef1cu; recomp_jump(c, 0x55ef29u); return; }  /* 0055ef1c JAE 0x55ef29 */
    c->eip = 0x55ef1cu; recomp_jump(c, 0x55ef1eu); return;
}
__attribute__((noinline)) void fn_0055ef1e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + c->r[1] * 4u);  /* 0055ef1e LEA EAX,dword ptr [ECX + ECX*0x4] */
    c->r[0] = (uint32_t)(rd16((c->r[0] * 8u + 0xab8392u)));  /* 0055ef21 MOVZX EAX,word ptr [EAX*0x8 + 0xab8392] */
    c->eip = 0x55ef21u; recomp_jump(c, 0x55ef29u); return;
}
__attribute__((noinline)) void fn_0055ef29(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055ef29 RET */
}
__attribute__((noinline)) void fn_0055ef30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0055ef30 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0055ef34 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055ef36 CMP ECX,0x16b */
        uint32_t a_ = c->r[1], b_ = 0x16bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x55ef3cu; recomp_jump(c, 0x55ef69u); return; }  /* 0055ef3c JAE 0x55ef69 */
    c->eip = 0x55ef3cu; recomp_jump(c, 0x55ef3eu); return;
}
__attribute__((noinline)) void fn_0055ef3e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0055ef3e MOV EDX,dword ptr [ESP + 0x8] */
    c->r[1] = (c->r[1] + c->r[1] * 4u);  /* 0055ef42 LEA ECX,dword ptr [ECX + ECX*0x4] */
    c->r[1] = shl32_f(c, c->r[1], 0x3u);  /* 0055ef45 SHL ECX,0x3 */
    {   /* 0055ef48 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (uint32_t)(rd16((c->r[1] + 0xab8392u)));  /* 0055ef49 MOVZX ESI,word ptr [ECX + 0xab8392] */
    {   /* 0055ef50 CMP EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055ef52 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (!c->eflags_cf) { c->eip = 0x55ef53u; recomp_jump(c, 0x55ef69u); return; }  /* 0055ef53 JAE 0x55ef69 */
    c->eip = 0x55ef53u; recomp_jump(c, 0x55ef55u); return;
}
__attribute__((noinline)) void fn_0055ef55(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xab8394u));  /* 0055ef55 MOV ECX,dword ptr [ECX + 0xab8394] */
    c->r[0] = (c->r[2] + c->r[2] * 2u);  /* 0055ef5b LEA EAX,dword ptr [EDX + EDX*0x2] */
    c->r[2] = rd32((c->r[1] + c->r[0] * 4u + 0x4u));  /* 0055ef5e MOV EDX,dword ptr [ECX + EAX*0x4 + 0x4] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[2] * 8u + 0xab6015u))) & 0xffu);  /* 0055ef62 MOV AL,byte ptr [EDX*0x8 + 0xab6015] */
    c->eip = 0x55ef62u; recomp_jump(c, 0x55ef69u); return;
}
__attribute__((noinline)) void fn_0055ef69(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055ef69 RET */
}
__attribute__((noinline)) void fn_0055ef70(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0055ef70 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0055ef74 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055ef76 CMP ECX,0x16b */
        uint32_t a_ = c->r[1], b_ = 0x16bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x55ef7cu; recomp_jump(c, 0x55efaeu); return; }  /* 0055ef7c JAE 0x55efae */
    c->eip = 0x55ef7cu; recomp_jump(c, 0x55ef7eu); return;
}
__attribute__((noinline)) void fn_0055ef7e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0055ef7e MOV EDX,dword ptr [ESP + 0x8] */
    c->r[1] = (c->r[1] + c->r[1] * 4u);  /* 0055ef82 LEA ECX,dword ptr [ECX + ECX*0x4] */
    c->r[1] = shl32_f(c, c->r[1], 0x3u);  /* 0055ef85 SHL ECX,0x3 */
    {   /* 0055ef88 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (uint32_t)(rd16((c->r[1] + 0xab8392u)));  /* 0055ef89 MOVZX ESI,word ptr [ECX + 0xab8392] */
    {   /* 0055ef90 CMP EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055ef92 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (!c->eflags_cf) { c->eip = 0x55ef93u; recomp_jump(c, 0x55efaeu); return; }  /* 0055ef93 JAE 0x55efae */
    c->eip = 0x55ef93u; recomp_jump(c, 0x55ef95u); return;
}
__attribute__((noinline)) void fn_0055ef95(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xab8394u));  /* 0055ef95 MOV ECX,dword ptr [ECX + 0xab8394] */
    c->r[2] = (c->r[2] + c->r[2] * 2u);  /* 0055ef9b LEA EDX,dword ptr [EDX + EDX*0x2] */
    c->r[1] = rd32((c->r[1] + c->r[2] * 4u + 0x4u));  /* 0055ef9e MOV ECX,dword ptr [ECX + EDX*0x4 + 0x4] */
    {   /* 0055efa2 SUB ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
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
    if (c->eflags_zf) { c->eip = 0x55efa5u; recomp_jump(c, 0x55efacu); return; }  /* 0055efa5 JE 0x55efac */
    c->eip = 0x55efa5u; recomp_jump(c, 0x55efa7u); return;
}
__attribute__((noinline)) void fn_0055efa7(X86 *RECOMP_CTX c) {
    {   /* 0055efa7 SUB ECX,0x2 */
        uint32_t a_ = c->r[1], b_ = 0x2u;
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
    if (!c->eflags_zf) { c->eip = 0x55efaau; recomp_jump(c, 0x55efaeu); return; }  /* 0055efaa JNE 0x55efae */
    c->eip = 0x55efaau; recomp_jump(c, 0x55efacu); return;
}
__attribute__((noinline)) void fn_0055efac(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055efac MOV AL,0x1 */
    c->eip = 0x55efacu; recomp_jump(c, 0x55efaeu); return;
}
__attribute__((noinline)) void fn_0055efae(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055efae RET */
}
__attribute__((noinline)) void fn_0055efb0(X86 *RECOMP_CTX c) {
    {   /* 0055efb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0055efb1 MOV ESI,dword ptr [ESP + 0xc] */
    c->r[0] = (uint32_t)(rd16(c->r[6]));  /* 0055efb5 MOVZX EAX,word ptr [ESI] */
    {   /* 0055efb8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055efb9 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055efbb CMP EAX,0x16b */
        uint32_t a_ = c->r[0], b_ = 0x16bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x55efc0u; recomp_jump(c, 0x55f057u); return; }  /* 0055efc0 JAE 0x55f057 */
    c->eip = 0x55efc0u; recomp_jump(c, 0x55efc6u); return;
}
__attribute__((noinline)) void fn_0055efc6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0055efc6 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 0055efca LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = shl32_f(c, c->r[0], 0x3u);  /* 0055efcd SHL EAX,0x3 */
    c->r[2] = (uint32_t)(rd16((c->r[0] + 0xab8392u)));  /* 0055efd0 MOVZX EDX,word ptr [EAX + 0xab8392] */
    {   /* 0055efd7 CMP ECX,EDX */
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
    if (!c->eflags_cf) { c->eip = 0x55efd9u; recomp_jump(c, 0x55f057u); return; }  /* 0055efd9 JAE 0x55f057 */
    c->eip = 0x55efd9u; recomp_jump(c, 0x55efdbu); return;
}
__attribute__((noinline)) void fn_0055efdb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xab8394u));  /* 0055efdb MOV EAX,dword ptr [EAX + 0xab8394] */
    c->r[2] = (c->r[1] + c->r[1] * 2u);  /* 0055efe1 LEA EDX,dword ptr [ECX + ECX*0x2] */
    c->r[2] = rd32((c->r[0] + c->r[2] * 4u + 0x4u));  /* 0055efe4 MOV EDX,dword ptr [EAX + EDX*0x4 + 0x4] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[2] * 8u + 0xab6015u))) & 0xffu);  /* 0055efe8 MOV AL,byte ptr [EDX*0x8 + 0xab6015] */
    {   /* 0055efef TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55eff1u; recomp_jump(c, 0x55f057u); return; }  /* 0055eff1 JE 0x55f057 */
    c->eip = 0x55eff1u; recomp_jump(c, 0x55eff3u); return;
}
__attribute__((noinline)) void fn_0055eff3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + c->r[1] * 4u + 0x4u));  /* 0055eff3 MOV ESI,dword ptr [ESI + ECX*0x4 + 0x4] */
    {   /* 0055eff7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055eff8 PUSH 0xaaf8a0 */
        uint32_t v_ = 0xaaf8a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055effd PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f002 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f003 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f004 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x55f009u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x55f004u; recomp_jump(c, 0x55f009u); return;
}
__attribute__((noinline)) void fn_0055f009(X86 *RECOMP_CTX c) {
    {   /* 0055f009 ADD ESP,0x14 */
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
    {   /* 0055f00c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55f00eu; recomp_jump(c, 0x55f04cu); return; }  /* 0055f00e JNE 0x55f04c */
    c->eip = 0x55f00eu; recomp_jump(c, 0x55f010u); return;
}
__attribute__((noinline)) void fn_0055f010(X86 *RECOMP_CTX c) {
    {   /* 0055f010 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f011 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f016 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f01b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f01c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f01d CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x55f022u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x55f01du; recomp_jump(c, 0x55f022u); return;
}
__attribute__((noinline)) void fn_0055f022(X86 *RECOMP_CTX c) {
    {   /* 0055f022 ADD ESP,0x14 */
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
    {   /* 0055f025 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55f027u; recomp_jump(c, 0x55f057u); return; }  /* 0055f027 JE 0x55f057 */
    c->eip = 0x55f027u; recomp_jump(c, 0x55f029u); return;
}
__attribute__((noinline)) void fn_0055f029(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0055f029 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0055f02b MOV ECX,EAX */
    {   /* 0055f02d CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x55f033u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f02du; recomp_jump(c, 0x55f033u); return;
}
__attribute__((noinline)) void fn_0055f033(X86 *RECOMP_CTX c) {
    {   /* 0055f033 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f034 PUSH 0xaaf8a0 */
        uint32_t v_ = 0xaaf8a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f039 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f03e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f03f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f040 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x55f045u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x55f040u; recomp_jump(c, 0x55f045u); return;
}
__attribute__((noinline)) void fn_0055f045(X86 *RECOMP_CTX c) {
    {   /* 0055f045 ADD ESP,0x14 */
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
    {   /* 0055f048 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55f04au; recomp_jump(c, 0x55f052u); return; }  /* 0055f04a JE 0x55f052 */
    c->eip = 0x55f04au; recomp_jump(c, 0x55f04cu); return;
}
__attribute__((noinline)) void fn_0055f04c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0055f04c MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0055f04f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055f050 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f051 RET */
}
__attribute__((noinline)) void fn_0055f052(X86 *RECOMP_CTX c) {
    {   /* 0055f052 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055f053 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055f055 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f056 RET */
}
__attribute__((noinline)) void fn_0055f057(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0055f057 MOV EAX,EDI */
    {   /* 0055f059 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055f05a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f05b RET */
}
__attribute__((noinline)) void fn_0055f060(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0055f060 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0055f066 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f068 PUSH 0x980a68 */
        uint32_t v_ = 0x980a68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f06d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0055f06e MOV dword ptr FS:[0x0],ESP */
    {   /* 0055f075 SUB ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    {   /* 0055f078 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f079 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x40u));  /* 0055f07a MOV EBP,dword ptr [ESP + 0x40] */
    {   /* 0055f07e XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055f080 CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x55f082u; recomp_jump(c, 0x55f334u); return; }  /* 0055f082 JE 0x55f334 */
    c->eip = 0x55f082u; recomp_jump(c, 0x55f088u); return;
}
__attribute__((noinline)) void fn_0055f088(X86 *RECOMP_CTX c) {
    {   /* 0055f088 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x48u));  /* 0055f089 MOV ESI,dword ptr [ESP + 0x48] */
    {   /* 0055f08d CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x55f08fu; recomp_jump(c, 0x55f333u); return; }  /* 0055f08f JE 0x55f333 */
    c->eip = 0x55f08fu; recomp_jump(c, 0x55f095u); return;
}
__attribute__((noinline)) void fn_0055f095(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16(c->r[6]));  /* 0055f095 MOVZX EAX,word ptr [ESI] */
    {   /* 0055f098 CMP EAX,0x16b */
        uint32_t a_ = c->r[0], b_ = 0x16bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0055f09d MOV dword ptr [ESP + 0x14],EBX */
    if (!c->eflags_cf) { c->eip = 0x55f0a1u; recomp_jump(c, 0x55f0b2u); return; }  /* 0055f0a1 JAE 0x55f0b2 */
    c->eip = 0x55f0a1u; recomp_jump(c, 0x55f0a3u); return;
}
__attribute__((noinline)) void fn_0055f0a3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 0055f0a3 LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[1] = (uint32_t)(rd16((c->r[0] * 8u + 0xab8392u)));  /* 0055f0a6 MOVZX ECX,word ptr [EAX*0x8 + 0xab8392] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 0055f0ae MOV dword ptr [ESP + 0x14],ECX */
    c->eip = 0x55f0aeu; recomp_jump(c, 0x55f0b2u); return;
}
__attribute__((noinline)) void fn_0055f0b2(X86 *RECOMP_CTX c) {
    {   /* 0055f0b2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f0b3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0055f0b5 MOV ECX,EBP */
    {   /* 0055f0b7 CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f0bcu);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x55f0b7u; recomp_jump(c, 0x55f0bcu); return;
}
__attribute__((noinline)) void fn_0055f0bc(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0055f0bc MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0055f0c0 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0055f0c4 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055f0c6 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0055f0c8 MOV dword ptr [ESP + 0x14],EDI */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x55f0ccu; recomp_jump(c, 0x55f332u); return; }  /* 0055f0cc JBE 0x55f332 */
    c->eip = 0x55f0ccu; recomp_jump(c, 0x55f0d2u); return;
}
__attribute__((noinline)) void fn_0055f0d2(X86 *RECOMP_CTX c) {
    {   /* 0055f0d2 ADD ESI,0x4 */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[3]));  /* 0055f0d5 MOV dword ptr [ESP + 0x48],EBX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0055f0d9 MOV dword ptr [ESP + 0x10],ESI */
    c->r[1] = c->r[1];  /* 0055f0dd LEA ECX,dword ptr [ECX] */
    c->eip = 0x55f0ddu; recomp_jump(c, 0x55f0e0u); return;
}
__attribute__((noinline)) void fn_0055f0e0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4cu));  /* 0055f0e0 MOV EDX,dword ptr [ESP + 0x4c] */
    c->r[0] = (uint32_t)(rd16(c->r[2]));  /* 0055f0e4 MOVZX EAX,word ptr [EDX] */
    {   /* 0055f0e7 CMP EAX,0x16b */
        uint32_t a_ = c->r[0], b_ = 0x16bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x55f0ecu; recomp_jump(c, 0x55f30bu); return; }  /* 0055f0ec JAE 0x55f30b */
    c->eip = 0x55f0ecu; recomp_jump(c, 0x55f0f2u); return;
}
__attribute__((noinline)) void fn_0055f0f2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + c->r[0] * 4u);  /* 0055f0f2 LEA ECX,dword ptr [EAX + EAX*0x4] */
    c->r[1] = shl32_f(c, c->r[1], 0x3u);  /* 0055f0f5 SHL ECX,0x3 */
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0xab8392u)));  /* 0055f0f8 MOVZX EDX,word ptr [ECX + 0xab8392] */
    {   /* 0055f0ff CMP EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x55f101u; recomp_jump(c, 0x55f1b1u); return; }  /* 0055f101 JAE 0x55f1b1 */
    c->eip = 0x55f101u; recomp_jump(c, 0x55f107u); return;
}
__attribute__((noinline)) void fn_0055f107(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x48u));  /* 0055f107 MOV EDX,dword ptr [ESP + 0x48] */
    c->r[1] = rd32((c->r[1] + 0xab8394u));  /* 0055f10b MOV ECX,dword ptr [ECX + 0xab8394] */
    c->r[1] = rd32((c->r[1] + c->r[2] + 0x4u));  /* 0055f111 MOV ECX,dword ptr [ECX + EDX*0x1 + 0x4] */
    {   /* 0055f115 CMP byte ptr [ECX*0x8 + 0xab6015],BL */
        uint32_t ad_ = (c->r[1] * 8u + 0xab6015u);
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
    if (c->eflags_zf) { c->eip = 0x55f11cu; recomp_jump(c, 0x55f1b1u); return; }  /* 0055f11c JE 0x55f1b1 */
    c->eip = 0x55f11cu; recomp_jump(c, 0x55f122u); return;
}
__attribute__((noinline)) void fn_0055f122(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0055f122 MOV EAX,dword ptr [ESI] */
    {   /* 0055f124 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0055f126 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_zf) { c->eip = 0x55f12au; recomp_jump(c, 0x55f30bu); return; }  /* 0055f12a JE 0x55f30b */
    c->eip = 0x55f12au; recomp_jump(c, 0x55f130u); return;
}
__attribute__((noinline)) void fn_0055f130(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0055f130 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0055f134 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0055f135 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0055f139 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f13a CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f13fu);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x55f13au; recomp_jump(c, 0x55f13fu); return;
}
__attribute__((noinline)) void fn_0055f13f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0055f13f MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0055f143 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f144 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f149u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x55f144u; recomp_jump(c, 0x55f149u); return;
}
__attribute__((noinline)) void fn_0055f149(X86 *RECOMP_CTX c) {
    {   /* 0055f149 ADD ESP,0xc */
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
    {   /* 0055f14c CMP EAX,EBX */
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
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0055f14e MOV dword ptr [ESI],EAX */
    if (!c->eflags_zf) { c->eip = 0x55f150u; recomp_jump(c, 0x55f30bu); return; }  /* 0055f150 JNE 0x55f30b */
    c->eip = 0x55f150u; recomp_jump(c, 0x55f156u); return;
}
__attribute__((noinline)) void fn_0055f156(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0055f156 MOV dword ptr [ESP + 0x20],EBX */
    wr16((c->r[4] + 0x24u), (uint16_t)((uint16_t)c->r[3]));  /* 0055f15a MOV word ptr [ESP + 0x24],BX */
    wr16((c->r[4] + 0x26u), (uint16_t)((uint16_t)c->r[3]));  /* 0055f15f MOV word ptr [ESP + 0x26],BX */
    c->r[2] = rd32(c->r[5]);  /* 0055f164 MOV EDX,dword ptr [EBP] */
    c->r[0] = (c->r[4] + 0x20u);  /* 0055f167 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0055f16b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0055f16c MOV ECX,EBP */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[3]));  /* 0055f16e MOV dword ptr [ESP + 0x44],EBX */
    {   /* 0055f172 CALL dword ptr [EDX + 0x74] */
        uint32_t t_ = rd32((c->r[2] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x55f175u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f172u; recomp_jump(c, 0x55f175u); return;
}
__attribute__((noinline)) void fn_0055f175(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0055f175 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0055f179 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0055f17d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f17e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f17f PUSH 0xa24528 */
        uint32_t v_ = 0xa24528u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f184 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f189u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55f184u; recomp_jump(c, 0x55f189u); return;
}
__attribute__((noinline)) void fn_0055f189(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0055f189 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0055f18d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x50u), (uint32_t)(0xffffffffu));  /* 0055f18e MOV dword ptr [ESP + 0x50],0xffffffff */
    {   /* 0055f196 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f19bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x55f196u; recomp_jump(c, 0x55f19bu); return;
}
__attribute__((noinline)) void fn_0055f19b(X86 *RECOMP_CTX c) {
    {   /* 0055f19b ADD ESP,0x10 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0055f19e MOV dword ptr [ESP + 0x20],EBX */
    wr16((c->r[4] + 0x26u), (uint16_t)((uint16_t)c->r[3]));  /* 0055f1a2 MOV word ptr [ESP + 0x26],BX */
    wr16((c->r[4] + 0x24u), (uint16_t)((uint16_t)c->r[3]));  /* 0055f1a7 MOV word ptr [ESP + 0x24],BX */
    c->eip = 0x55f1acu; recomp_jump(c, 0x55f30bu); return;  /* 0055f1ac JMP 0x55f30b */
}
__attribute__((noinline)) void fn_0055f1b1(X86 *RECOMP_CTX c) {
    {   /* 0055f1b1 CMP EAX,0x16b */
        uint32_t a_ = c->r[0], b_ = 0x16bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x55f1b6u; recomp_jump(c, 0x55f30bu); return; }  /* 0055f1b6 JAE 0x55f30b */
    c->eip = 0x55f1b6u; recomp_jump(c, 0x55f1bcu); return;
}
__attribute__((noinline)) void fn_0055f1bc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 0055f1bc LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = shl32_f(c, c->r[0], 0x3u);  /* 0055f1bf SHL EAX,0x3 */
    c->r[1] = (uint32_t)(rd16((c->r[0] + 0xab8392u)));  /* 0055f1c2 MOVZX ECX,word ptr [EAX + 0xab8392] */
    {   /* 0055f1c9 CMP EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x55f1cbu; recomp_jump(c, 0x55f30bu); return; }  /* 0055f1cb JAE 0x55f30b */
    c->eip = 0x55f1cbu; recomp_jump(c, 0x55f1d1u); return;
}
__attribute__((noinline)) void fn_0055f1d1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xab8394u));  /* 0055f1d1 MOV ECX,dword ptr [EAX + 0xab8394] */
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 0055f1d7 MOV EAX,dword ptr [ESP + 0x48] */
    {   /* 0055f1db CMP dword ptr [ECX + EAX*0x1 + 0x4],0x16 */
        uint32_t ad_ = (c->r[1] + c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0x16u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55f1e0u; recomp_jump(c, 0x55f30bu); return; }  /* 0055f1e0 JNE 0x55f30b */
    c->eip = 0x55f1e0u; recomp_jump(c, 0x55f1e6u); return;
}
__attribute__((noinline)) void fn_0055f1e6(X86 *RECOMP_CTX c) {
    {   /* 0055f1e6 CMP byte ptr [ESP + 0x50],BL */
        uint32_t ad_ = (c->r[4] + 0x50u);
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
    if (c->eflags_zf) { c->eip = 0x55f1eau; recomp_jump(c, 0x55f276u); return; }  /* 0055f1ea JE 0x55f276 */
    c->eip = 0x55f1eau; recomp_jump(c, 0x55f1f0u); return;
}
__attribute__((noinline)) void fn_0055f1f0(X86 *RECOMP_CTX c) {
    {   /* 0055f1f0 CMP EAX,EBX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x55f1f2u; recomp_jump(c, 0x55f30bu); return; }  /* 0055f1f2 JBE 0x55f30b */
    c->eip = 0x55f1f2u; recomp_jump(c, 0x55f1f8u); return;
}
__attribute__((noinline)) void fn_0055f1f8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4cu));  /* 0055f1f8 MOV EDX,dword ptr [ESP + 0x4c] */
    {   /* 0055f1fc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[7] + 0xffffffffu);  /* 0055f1fd LEA EAX,dword ptr [EDI + -0x1] */
    {   /* 0055f200 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f201 CALL 0x55efb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f206u);
        recomp_call(c, 0x55efb0u);
    }
    c->eip = 0x55f201u; recomp_jump(c, 0x55f206u); return;
}
__attribute__((noinline)) void fn_0055f206(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0055f206 MOV ESI,EAX */
    {   /* 0055f208 ADD ESP,0x8 */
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
    {   /* 0055f20b CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x55f20du; recomp_jump(c, 0x55f276u); return; }  /* 0055f20d JE 0x55f276 */
    c->eip = 0x55f20du; recomp_jump(c, 0x55f20fu); return;
}
__attribute__((noinline)) void fn_0055f20f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0055f20f MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[1]);  /* 0055f213 MOV EDX,dword ptr [ECX] */
    {   /* 0055f215 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055f216 MOV ECX,ESI */
    {   /* 0055f218 CALL 0x4f0dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f21du);
        recomp_call(c, 0x4f0dc0u);
    }
    c->eip = 0x55f218u; recomp_jump(c, 0x55f21du); return;
}
__attribute__((noinline)) void fn_0055f21d(X86 *RECOMP_CTX c) {
    {   /* 0055f21d CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x55f21fu; recomp_jump(c, 0x55f276u); return; }  /* 0055f21f JNE 0x55f276 */
    c->eip = 0x55f21fu; recomp_jump(c, 0x55f221u); return;
}
__attribute__((noinline)) void fn_0055f221(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 0055f221 MOV dword ptr [ESP + 0x28],EBX */
    wr16((c->r[4] + 0x2cu), (uint16_t)((uint16_t)c->r[3]));  /* 0055f225 MOV word ptr [ESP + 0x2c],BX */
    wr16((c->r[4] + 0x2eu), (uint16_t)((uint16_t)c->r[3]));  /* 0055f22a MOV word ptr [ESP + 0x2e],BX */
    c->r[0] = rd32(c->r[5]);  /* 0055f22f MOV EAX,dword ptr [EBP] */
    c->r[1] = (c->r[4] + 0x28u);  /* 0055f232 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0055f236 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0055f237 MOV ECX,EBP */
    wr32((c->r[4] + 0x44u), (uint32_t)(0x1u));  /* 0055f239 MOV dword ptr [ESP + 0x44],0x1 */
    {   /* 0055f241 CALL dword ptr [EAX + 0x74] */
        uint32_t t_ = rd32((c->r[0] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x55f244u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f241u; recomp_jump(c, 0x55f244u); return;
}
__attribute__((noinline)) void fn_0055f244(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0055f244 MOV EDX,dword ptr [ESI] */
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0055f246 MOV EDI,dword ptr [ESP + 0x28] */
    c->r[1] = c->r[6];  /* 0055f24a MOV ECX,ESI */
    {   /* 0055f24c CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55f252u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f24cu; recomp_jump(c, 0x55f252u); return;
}
__attribute__((noinline)) void fn_0055f252(X86 *RECOMP_CTX c) {
    {   /* 0055f252 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f253 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f254 PUSH 0xa244a0 */
        uint32_t v_ = 0xa244a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f259 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f25eu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55f259u; recomp_jump(c, 0x55f25eu); return;
}
__attribute__((noinline)) void fn_0055f25e(X86 *RECOMP_CTX c) {
    {   /* 0055f25e ADD ESP,0xc */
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
    c->r[1] = (c->r[4] + 0x28u);  /* 0055f261 LEA ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x40u), (uint32_t)(0xffffffffu));  /* 0055f265 MOV dword ptr [ESP + 0x40],0xffffffff */
    {   /* 0055f26d CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f272u);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x55f26du; recomp_jump(c, 0x55f272u); return;
}
__attribute__((noinline)) void fn_0055f272(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0055f272 MOV EDI,dword ptr [ESP + 0x14] */
    c->eip = 0x55f272u; recomp_jump(c, 0x55f276u); return;
}
__attribute__((noinline)) void fn_0055f276(X86 *RECOMP_CTX c) {
    {   /* 0055f276 CMP dword ptr [ESP + 0x48],EBX */
        uint32_t ad_ = (c->r[4] + 0x48u);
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x55f27au; recomp_jump(c, 0x55f30bu); return; }  /* 0055f27a JBE 0x55f30b */
    c->eip = 0x55f27au; recomp_jump(c, 0x55f280u); return;
}
__attribute__((noinline)) void fn_0055f280(X86 *RECOMP_CTX c) {
    {   /* 0055f280 CMP byte ptr [ESP + 0x50],BL */
        uint32_t ad_ = (c->r[4] + 0x50u);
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
    if (!c->eflags_zf) { c->eip = 0x55f284u; recomp_jump(c, 0x55f30bu); return; }  /* 0055f284 JNE 0x55f30b */
    c->eip = 0x55f284u; recomp_jump(c, 0x55f28au); return;
}
__attribute__((noinline)) void fn_0055f28a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 0055f28a MOV EAX,dword ptr [ESP + 0x4c] */
    {   /* 0055f28e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0xffffffffu);  /* 0055f28f LEA ECX,dword ptr [EDI + -0x1] */
    {   /* 0055f292 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f293 CALL 0x55efb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f298u);
        recomp_call(c, 0x55efb0u);
    }
    c->eip = 0x55f293u; recomp_jump(c, 0x55f298u); return;
}
__attribute__((noinline)) void fn_0055f298(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0055f298 MOV ESI,EAX */
    {   /* 0055f29a ADD ESP,0x8 */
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
    {   /* 0055f29d CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x55f29fu; recomp_jump(c, 0x55f30bu); return; }  /* 0055f29f JE 0x55f30b */
    c->eip = 0x55f29fu; recomp_jump(c, 0x55f2a1u); return;
}
__attribute__((noinline)) void fn_0055f2a1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0055f2a1 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32(c->r[2]);  /* 0055f2a5 MOV EAX,dword ptr [EDX] */
    {   /* 0055f2a7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055f2a8 MOV ECX,ESI */
    {   /* 0055f2aa CALL 0x4f0d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f2afu);
        recomp_call(c, 0x4f0d70u);
    }
    c->eip = 0x55f2aau; recomp_jump(c, 0x55f2afu); return;
}
__attribute__((noinline)) void fn_0055f2af(X86 *RECOMP_CTX c) {
    {   /* 0055f2af TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55f2b1u; recomp_jump(c, 0x55f30bu); return; }  /* 0055f2b1 JNE 0x55f30b */
    c->eip = 0x55f2b1u; recomp_jump(c, 0x55f2b3u); return;
}
__attribute__((noinline)) void fn_0055f2b3(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 0055f2b3 MOV dword ptr [ESP + 0x30],EBX */
    wr16((c->r[4] + 0x34u), (uint16_t)((uint16_t)c->r[3]));  /* 0055f2b7 MOV word ptr [ESP + 0x34],BX */
    wr16((c->r[4] + 0x36u), (uint16_t)((uint16_t)c->r[3]));  /* 0055f2bc MOV word ptr [ESP + 0x36],BX */
    c->r[2] = rd32(c->r[5]);  /* 0055f2c1 MOV EDX,dword ptr [EBP] */
    c->r[0] = (c->r[4] + 0x30u);  /* 0055f2c4 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 0055f2c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0055f2c9 MOV ECX,EBP */
    wr32((c->r[4] + 0x44u), (uint32_t)(0x2u));  /* 0055f2cb MOV dword ptr [ESP + 0x44],0x2 */
    {   /* 0055f2d3 CALL dword ptr [EDX + 0x74] */
        uint32_t t_ = rd32((c->r[2] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x55f2d6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f2d3u; recomp_jump(c, 0x55f2d6u); return;
}
__attribute__((noinline)) void fn_0055f2d6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0055f2d6 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = rd32(c->r[6]);  /* 0055f2da MOV EDX,dword ptr [ESI] */
    {   /* 0055f2dc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055f2dd MOV ECX,ESI */
    {   /* 0055f2df CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55f2e5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f2dfu; recomp_jump(c, 0x55f2e5u); return;
}
__attribute__((noinline)) void fn_0055f2e5(X86 *RECOMP_CTX c) {
    {   /* 0055f2e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0055f2e6 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32(c->r[0]);  /* 0055f2ea MOV ECX,dword ptr [EAX] */
    {   /* 0055f2ec PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f2ed PUSH 0xa24448 */
        uint32_t v_ = 0xa24448u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f2f2 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f2f7u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55f2f2u; recomp_jump(c, 0x55f2f7u); return;
}
__attribute__((noinline)) void fn_0055f2f7(X86 *RECOMP_CTX c) {
    {   /* 0055f2f7 ADD ESP,0x10 */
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
    c->r[1] = (c->r[4] + 0x30u);  /* 0055f2fa LEA ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x40u), (uint32_t)(0xffffffffu));  /* 0055f2fe MOV dword ptr [ESP + 0x40],0xffffffff */
    {   /* 0055f306 CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f30bu);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x55f306u; recomp_jump(c, 0x55f30bu); return;
}
__attribute__((noinline)) void fn_0055f30b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x48u));  /* 0055f30b MOV EDX,dword ptr [ESP + 0x48] */
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0055f30f MOV ESI,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0055f313 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0055f317 INC EDI */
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
    {   /* 0055f318 ADD EDX,0xc */
        uint32_t a_ = c->r[2], b_ = 0xcu;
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
    {   /* 0055f31b ADD ESI,0x4 */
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
    {   /* 0055f31e CMP EDI,EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0055f320 MOV dword ptr [ESP + 0x14],EDI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[2]));  /* 0055f324 MOV dword ptr [ESP + 0x48],EDX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0055f328 MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_cf) { c->eip = 0x55f32cu; recomp_jump(c, 0x55f0e0u); return; }  /* 0055f32c JB 0x55f0e0 */
    c->eip = 0x55f32cu; recomp_jump(c, 0x55f332u); return;
}
__attribute__((noinline)) void fn_0055f332(X86 *RECOMP_CTX c) {
    {   /* 0055f332 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x55f332u; recomp_jump(c, 0x55f333u); return;
}
__attribute__((noinline)) void fn_0055f333(X86 *RECOMP_CTX c) {
    {   /* 0055f333 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x55f333u; recomp_jump(c, 0x55f334u); return;
}
__attribute__((noinline)) void fn_0055f334(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0055f334 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0055f338 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0055f339 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0055f33a MOV dword ptr FS:[0x0],ECX */
    {   /* 0055f341 ADD ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f344 RET */
}
__attribute__((noinline)) void fn_0055f350(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb49cdcu;  /* 0055f350 MOV EAX,0xb49cdc */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f355 RET */
}
__attribute__((noinline)) void fn_0055f360(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa24584u));  /* 0055f360 MOV dword ptr [ECX],0xa24584 */
    c->eip = 0x55f366u; recomp_jump(c, 0x54f970u); return;  /* 0055f366 JMP 0x54f970 */
}
__attribute__((noinline)) void fn_0055f370(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0055f370 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0055f373 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x55f376u; recomp_jump(c, 0x55f380u); return; }  /* 0055f376 JE 0x55f380 */
    c->eip = 0x55f376u; recomp_jump(c, 0x55f378u); return;
}
__attribute__((noinline)) void fn_0055f378(X86 *RECOMP_CTX c) {
    {   /* 0055f378 CMP EAX,0x3 */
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
    if (c->eflags_zf) { c->eip = 0x55f37bu; recomp_jump(c, 0x55f380u); return; }  /* 0055f37b JE 0x55f380 */
    c->eip = 0x55f37bu; recomp_jump(c, 0x55f37du); return;
}
__attribute__((noinline)) void fn_0055f37d(X86 *RECOMP_CTX c) {
    {   /* 0055f37d XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f37f RET */
}
__attribute__((noinline)) void fn_0055f380(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055f380 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f382 RET */
}
__attribute__((noinline)) void fn_0055f3f0(X86 *RECOMP_CTX c) {
    {   /* 0055f3f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055f3f1 MOV ESI,ECX */
    {   /* 0055f3f3 CALL 0x55f360 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f3f8u);
        recomp_call(c, 0x55f360u);
    }
    c->eip = 0x55f3f3u; recomp_jump(c, 0x55f3f8u); return;
}
__attribute__((noinline)) void fn_0055f3f8(X86 *RECOMP_CTX c) {
    {   /* 0055f3f8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55f3fdu; recomp_jump(c, 0x55f408u); return; }  /* 0055f3fd JE 0x55f408 */
    c->eip = 0x55f3fdu; recomp_jump(c, 0x55f3ffu); return;
}
__attribute__((noinline)) void fn_0055f3ff(X86 *RECOMP_CTX c) {
    {   /* 0055f3ff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f400 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f405u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x55f400u; recomp_jump(c, 0x55f405u); return;
}
__attribute__((noinline)) void fn_0055f405(X86 *RECOMP_CTX c) {
    {   /* 0055f405 ADD ESP,0x4 */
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
    c->eip = 0x55f405u; recomp_jump(c, 0x55f408u); return;
}
__attribute__((noinline)) void fn_0055f408(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0055f408 MOV EAX,ESI */
    {   /* 0055f40a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055f40b RET 0x4 */
}
__attribute__((noinline)) void fn_0055f410(X86 *RECOMP_CTX c) {
    {   /* 0055f410 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055f411 MOV ESI,ECX */
    {   /* 0055f413 CALL 0x6f10b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f418u);
        recomp_call(c, 0x6f10b0u);
    }
    c->eip = 0x55f413u; recomp_jump(c, 0x55f418u); return;
}
__attribute__((noinline)) void fn_0055f418(X86 *RECOMP_CTX c) {
    {   /* 0055f418 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0055f41a MOV dword ptr [ESI + 0x8],EAX */
    wr32(c->r[6], (uint32_t)(0xa245e4u));  /* 0055f41d MOV dword ptr [ESI],0xa245e4 */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0055f423 MOV dword ptr [ESI + 0xc],EAX */
    c->r[0] = c->r[6];  /* 0055f426 MOV EAX,ESI */
    {   /* 0055f428 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f429 RET */
}
__attribute__((noinline)) void fn_0055f430(X86 *RECOMP_CTX c) {
    c->r[0] = 0xae1200u;  /* 0055f430 MOV EAX,0xae1200 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f435 RET */
}
__attribute__((noinline)) void fn_0055f440(X86 *RECOMP_CTX c) {
    {   /* 0055f440 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f442 PUSH 0x980a93 */
        uint32_t v_ = 0x980a93u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0055f447 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0055f44d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0055f44e MOV dword ptr FS:[0x0],ESP */
    {   /* 0055f455 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f456 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f457 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f458 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0055f459 MOV EDI,ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0055f45b MOV dword ptr [ESP + 0xc],EDI */
    wr32(c->r[7], (uint32_t)(0xa245e4u));  /* 0055f45f MOV dword ptr [EDI],0xa245e4 */
    c->r[6] = rd32((c->r[7] + 0xcu));  /* 0055f465 MOV ESI,dword ptr [EDI + 0xc] */
    {   /* 0055f468 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32(0x9eb07cu);  /* 0055f46a MOV EBP,dword ptr [0x9eb07c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 0055f470 MOV dword ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x55f478u; recomp_jump(c, 0x55f497u); return; }  /* 0055f478 JE 0x55f497 */
    c->eip = 0x55f478u; recomp_jump(c, 0x55f47au); return;
}
__attribute__((noinline)) void fn_0055f47a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0055f47a LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0055f47d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f47e CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x55f480u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f47eu; recomp_jump(c, 0x55f480u); return;
}
__attribute__((noinline)) void fn_0055f480(X86 *RECOMP_CTX c) {
    {   /* 0055f480 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55f482u; recomp_jump(c, 0x55f490u); return; }  /* 0055f482 JNE 0x55f490 */
    c->eip = 0x55f482u; recomp_jump(c, 0x55f484u); return;
}
__attribute__((noinline)) void fn_0055f484(X86 *RECOMP_CTX c) {
    {   /* 0055f484 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55f486u; recomp_jump(c, 0x55f490u); return; }  /* 0055f486 JE 0x55f490 */
    c->eip = 0x55f486u; recomp_jump(c, 0x55f488u); return;
}
__attribute__((noinline)) void fn_0055f488(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0055f488 MOV EDX,dword ptr [ESI] */
    {   /* 0055f48a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055f48c MOV ECX,ESI */
    {   /* 0055f48e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x55f490u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f48eu; recomp_jump(c, 0x55f490u); return;
}
__attribute__((noinline)) void fn_0055f490(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0xcu), (uint32_t)(0x0u));  /* 0055f490 MOV dword ptr [EDI + 0xc],0x0 */
    c->eip = 0x55f490u; recomp_jump(c, 0x55f497u); return;
}
__attribute__((noinline)) void fn_0055f497(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0xcu));  /* 0055f497 MOV ESI,dword ptr [EDI + 0xc] */
    {   /* 0055f49a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x18u), (uint8_t)(0x0u));  /* 0055f49c MOV byte ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x55f4a1u; recomp_jump(c, 0x55f4b9u); return; }  /* 0055f4a1 JE 0x55f4b9 */
    c->eip = 0x55f4a1u; recomp_jump(c, 0x55f4a3u); return;
}
__attribute__((noinline)) void fn_0055f4a3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0055f4a3 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0055f4a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f4a7 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x55f4a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f4a7u; recomp_jump(c, 0x55f4a9u); return;
}
__attribute__((noinline)) void fn_0055f4a9(X86 *RECOMP_CTX c) {
    {   /* 0055f4a9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55f4abu; recomp_jump(c, 0x55f4b9u); return; }  /* 0055f4ab JNE 0x55f4b9 */
    c->eip = 0x55f4abu; recomp_jump(c, 0x55f4adu); return;
}
__attribute__((noinline)) void fn_0055f4ad(X86 *RECOMP_CTX c) {
    {   /* 0055f4ad TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55f4afu; recomp_jump(c, 0x55f4b9u); return; }  /* 0055f4af JE 0x55f4b9 */
    c->eip = 0x55f4afu; recomp_jump(c, 0x55f4b1u); return;
}
__attribute__((noinline)) void fn_0055f4b1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0055f4b1 MOV EDX,dword ptr [ESI] */
    {   /* 0055f4b3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055f4b5 MOV ECX,ESI */
    {   /* 0055f4b7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x55f4b9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f4b7u; recomp_jump(c, 0x55f4b9u); return;
}
__attribute__((noinline)) void fn_0055f4b9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0055f4b9 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0055f4bb MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32(c->r[7], (uint32_t)(0xa24584u));  /* 0055f4c3 MOV dword ptr [EDI],0xa24584 */
    {   /* 0055f4c9 CALL 0x54f970 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f4ceu);
        recomp_call(c, 0x54f970u);
    }
    c->eip = 0x55f4c9u; recomp_jump(c, 0x55f4ceu); return;
}
__attribute__((noinline)) void fn_0055f4ce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0055f4ce MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0055f4d2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055f4d3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055f4d4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0055f4d5 MOV dword ptr FS:[0x0],ECX */
    {   /* 0055f4dc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f4df RET */
}
__attribute__((noinline)) void fn_0055f4e0(X86 *RECOMP_CTX c) {
    {   /* 0055f4e0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0055f4e1 MOV EDI,ECX */
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 0055f4e3 MOV ECX,dword ptr [EDI + 0xc] */
    {   /* 0055f4e6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55f4e8u; recomp_jump(c, 0x55f522u); return; }  /* 0055f4e8 JE 0x55f522 */
    c->eip = 0x55f4e8u; recomp_jump(c, 0x55f4eau); return;
}
__attribute__((noinline)) void fn_0055f4ea(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae801cu)) & 0xffu);  /* 0055f4ea MOV AL,byte ptr [0xae801c] */
    {   /* 0055f4ef TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55f4f1u; recomp_jump(c, 0x55f522u); return; }  /* 0055f4f1 JNE 0x55f522 */
    c->eip = 0x55f4f1u; recomp_jump(c, 0x55f4f3u); return;
}
__attribute__((noinline)) void fn_0055f4f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0055f4f3 MOV EAX,dword ptr [ECX] */
    {   /* 0055f4f5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f4f6 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x55f4f9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f4f6u; recomp_jump(c, 0x55f4f9u); return;
}
__attribute__((noinline)) void fn_0055f4f9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0xcu));  /* 0055f4f9 MOV ESI,dword ptr [EDI + 0xc] */
    {   /* 0055f4fc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55f4feu; recomp_jump(c, 0x55f521u); return; }  /* 0055f4fe JE 0x55f521 */
    c->eip = 0x55f4feu; recomp_jump(c, 0x55f500u); return;
}
__attribute__((noinline)) void fn_0055f500(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0055f500 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0055f503 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f504 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x55f50au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f504u; recomp_jump(c, 0x55f50au); return;
}
__attribute__((noinline)) void fn_0055f50a(X86 *RECOMP_CTX c) {
    {   /* 0055f50a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55f50cu; recomp_jump(c, 0x55f51au); return; }  /* 0055f50c JNE 0x55f51a */
    c->eip = 0x55f50cu; recomp_jump(c, 0x55f50eu); return;
}
__attribute__((noinline)) void fn_0055f50e(X86 *RECOMP_CTX c) {
    {   /* 0055f50e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55f510u; recomp_jump(c, 0x55f51au); return; }  /* 0055f510 JE 0x55f51a */
    c->eip = 0x55f510u; recomp_jump(c, 0x55f512u); return;
}
__attribute__((noinline)) void fn_0055f512(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0055f512 MOV EDX,dword ptr [ESI] */
    {   /* 0055f514 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055f516 MOV ECX,ESI */
    {   /* 0055f518 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x55f51au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f518u; recomp_jump(c, 0x55f51au); return;
}
__attribute__((noinline)) void fn_0055f51a(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0xcu), (uint32_t)(0x0u));  /* 0055f51a MOV dword ptr [EDI + 0xc],0x0 */
    c->eip = 0x55f51au; recomp_jump(c, 0x55f521u); return;
}
__attribute__((noinline)) void fn_0055f521(X86 *RECOMP_CTX c) {
    {   /* 0055f521 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x55f521u; recomp_jump(c, 0x55f522u); return;
}
__attribute__((noinline)) void fn_0055f522(X86 *RECOMP_CTX c) {
L_0055f522: ;
    c->r[0] = rd32(c->r[7]);  /* 0055f522 MOV EAX,dword ptr [EDI] */
L_0055f524: ;
    c->r[1] = c->r[7];  /* 0055f524 MOV ECX,EDI */
L_0055f526: ;
    {   /* 0055f526 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
L_0055f527: ;
    {   /* 0055f527 JMP dword ptr [EAX + 0x54] */
        uint32_t t_ = rd32((c->r[0] + 0x54u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0055f530(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0055f530 MOV EAX,ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0055f532 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0055f536 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0055f538 MOV dword ptr [EAX],EDX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0055f53a MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0055f53d MOV dword ptr [EAX + 0x8],EDX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0055f540 MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 0055f543 MOV dword ptr [EAX + 0x10],ECX */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[2]));  /* 0055f546 MOV dword ptr [EAX + 0x14],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055f549 RET 0x4 */
}
__attribute__((noinline)) void fn_0055f5e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0055f5e0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0055f5e6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f5e8 PUSH 0x980acb */
        uint32_t v_ = 0x980acbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f5ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0055f5ee MOV dword ptr FS:[0x0],ESP */
    {   /* 0055f5f5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f5f6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0055f5f7 MOV ESI,dword ptr [ESP + 0x18] */
    {   /* 0055f5fb XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055f5fd CMP ESI,EBX */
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
    {   /* 0055f5ff PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0055f600 MOV EDI,ECX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[6]));  /* 0055f602 MOV dword ptr [EDI + 0x4],ESI */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[3]));  /* 0055f605 MOV dword ptr [EDI + 0x8],EBX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x55f608u; recomp_jump(c, 0x55f63fu); return; }  /* 0055f608 JBE 0x55f63f */
    c->eip = 0x55f608u; recomp_jump(c, 0x55f60au); return;
}
__attribute__((noinline)) void fn_0055f60a(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0055f60a MOV EAX,ESI */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0055f60c SHL EAX,0x4 */
    {   /* 0055f60f ADD EAX,0x4 */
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
    {   /* 0055f612 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f613 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f618u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x55f613u; recomp_jump(c, 0x55f618u); return;
}
__attribute__((noinline)) void fn_0055f618(X86 *RECOMP_CTX c) {
    {   /* 0055f618 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0055f61b MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0055f61f CMP EAX,EBX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0055f621 MOV dword ptr [ESP + 0x14],EBX */
    if (c->eflags_zf) { c->eip = 0x55f625u; recomp_jump(c, 0x55f63fu); return; }  /* 0055f625 JE 0x55f63f */
    c->eip = 0x55f625u; recomp_jump(c, 0x55f627u); return;
}
__attribute__((noinline)) void fn_0055f627(X86 *RECOMP_CTX c) {
    {   /* 0055f627 PUSH 0x55f440 */
        uint32_t v_ = 0x55f440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f62c PUSH 0x55f410 */
        uint32_t v_ = 0x55f410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f631 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[0] + 0x4u);  /* 0055f632 LEA EBX,dword ptr [EAX + 0x4] */
    {   /* 0055f635 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f637 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0055f638 MOV dword ptr [EAX],ESI */
    {   /* 0055f63a CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x55f63fu);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x55f63au; recomp_jump(c, 0x55f63fu); return;
}
__attribute__((noinline)) void fn_0055f63f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0055f63f MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->r[7], (uint32_t)(c->r[3]));  /* 0055f643 MOV dword ptr [EDI],EBX */
    c->r[0] = c->r[7];  /* 0055f645 MOV EAX,EDI */
    {   /* 0055f647 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055f648 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0055f649 MOV dword ptr FS:[0x0],ECX */
    {   /* 0055f650 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055f651 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055f654 RET 0x4 */
}
__attribute__((noinline)) void fn_0055f660(X86 *RECOMP_CTX c) {
    {   /* 0055f660 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x8u))) & 0xffu);  /* 0055f661 MOV BL,byte ptr [ESP + 0x8] */
    {   /* 0055f665 TEST BL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055f668 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055f669 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x55f66bu; recomp_jump(c, 0x55f698u); return; }  /* 0055f66b JE 0x55f698 */
    c->eip = 0x55f66bu; recomp_jump(c, 0x55f66du); return;
}
__attribute__((noinline)) void fn_0055f66d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xfffffffcu));  /* 0055f66d MOV EAX,dword ptr [ESI + -0x4] */
    {   /* 0055f670 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f671 PUSH 0x55f440 */
        uint32_t v_ = 0x55f440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0xfffffffcu);  /* 0055f676 LEA EDI,dword ptr [ESI + -0x4] */
    {   /* 0055f679 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f67a PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f67c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f67d CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x55f682u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x55f67du; recomp_jump(c, 0x55f682u); return;
}
__attribute__((noinline)) void fn_0055f682(X86 *RECOMP_CTX c) {
    {   /* 0055f682 TEST BL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55f685u; recomp_jump(c, 0x55f690u); return; }  /* 0055f685 JE 0x55f690 */
    c->eip = 0x55f685u; recomp_jump(c, 0x55f687u); return;
}
__attribute__((noinline)) void fn_0055f687(X86 *RECOMP_CTX c) {
    {   /* 0055f687 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f688 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f68du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x55f688u; recomp_jump(c, 0x55f68du); return;
}
__attribute__((noinline)) void fn_0055f68d(X86 *RECOMP_CTX c) {
    {   /* 0055f68d ADD ESP,0x4 */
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
    c->eip = 0x55f68du; recomp_jump(c, 0x55f690u); return;
}
__attribute__((noinline)) void fn_0055f690(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0055f690 MOV EAX,EDI */
    {   /* 0055f692 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055f693 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055f694 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055f695 RET 0x4 */
}
__attribute__((noinline)) void fn_0055f698(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0055f698 MOV ECX,ESI */
    {   /* 0055f69a CALL 0x55f440 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f69fu);
        recomp_call(c, 0x55f440u);
    }
    c->eip = 0x55f69au; recomp_jump(c, 0x55f69fu); return;
}
__attribute__((noinline)) void fn_0055f69f(X86 *RECOMP_CTX c) {
    {   /* 0055f69f TEST BL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55f6a2u; recomp_jump(c, 0x55f6adu); return; }  /* 0055f6a2 JE 0x55f6ad */
    c->eip = 0x55f6a2u; recomp_jump(c, 0x55f6a4u); return;
}
__attribute__((noinline)) void fn_0055f6a4(X86 *RECOMP_CTX c) {
    {   /* 0055f6a4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f6a5 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f6aau);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x55f6a5u; recomp_jump(c, 0x55f6aau); return;
}
__attribute__((noinline)) void fn_0055f6aa(X86 *RECOMP_CTX c) {
    {   /* 0055f6aa ADD ESP,0x4 */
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
    c->eip = 0x55f6aau; recomp_jump(c, 0x55f6adu); return;
}
__attribute__((noinline)) void fn_0055f6ad(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0055f6ad MOV EAX,ESI */
    {   /* 0055f6af POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055f6b0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055f6b1 RET 0x4 */
}
__attribute__((noinline)) void fn_0055f6c0(X86 *RECOMP_CTX c) {
    {   /* 0055f6c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f6c2 PUSH 0x980aeb */
        uint32_t v_ = 0x980aebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0055f6c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0055f6cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0055f6ce MOV dword ptr FS:[0x0],ESP */
    {   /* 0055f6d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f6d6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f6d7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f6d8 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055f6da MOV ESI,ECX */
    {   /* 0055f6dc CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f6e1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x55f6dcu; recomp_jump(c, 0x55f6e1u); return;
}
__attribute__((noinline)) void fn_0055f6e1(X86 *RECOMP_CTX c) {
    {   /* 0055f6e1 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0055f6e4 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0055f6e8 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055f6ea CMP EAX,EBX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0055f6ec MOV dword ptr [ESP + 0x14],EBX */
    if (c->eflags_zf) { c->eip = 0x55f6f0u; recomp_jump(c, 0x55f706u); return; }  /* 0055f6f0 JE 0x55f706 */
    c->eip = 0x55f6f0u; recomp_jump(c, 0x55f6f2u); return;
}
__attribute__((noinline)) void fn_0055f6f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0055f6f2 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0055f6f6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0055f6f7 MOV ECX,EAX */
    {   /* 0055f6f9 CALL 0x55f5e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f6feu);
        recomp_call(c, 0x55f5e0u);
    }
    c->eip = 0x55f6f9u; recomp_jump(c, 0x55f6feu); return;
}
__attribute__((noinline)) void fn_0055f6fe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0055f6fe MOV ECX,EAX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 0055f700 MOV dword ptr [ESP + 0x8],ECX */
    c->eip = 0x55f704u; recomp_jump(c, 0x55f70cu); return;  /* 0055f704 JMP 0x55f70c */
}
__attribute__((noinline)) void fn_0055f706(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[3]));  /* 0055f706 MOV dword ptr [ESP + 0x8],EBX */
    c->r[1] = c->r[3];  /* 0055f70a MOV ECX,EBX */
    c->eip = 0x55f70au; recomp_jump(c, 0x55f70cu); return;
}
__attribute__((noinline)) void fn_0055f70c(X86 *RECOMP_CTX c) {
    {   /* 0055f70c CMP dword ptr [ESP + 0x1c],EBX */
        uint32_t ad_ = (c->r[4] + 0x1cu);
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
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0055f710 MOV dword ptr [ESP + 0x14],0xffffffff */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x55f718u; recomp_jump(c, 0x55f767u); return; }  /* 0055f718 JBE 0x55f767 */
    c->eip = 0x55f718u; recomp_jump(c, 0x55f71au); return;
}
__attribute__((noinline)) void fn_0055f71a(X86 *RECOMP_CTX c) {
    {   /* 0055f71a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f71b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f71c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[7];  /* 0055f71e MOV EDI,EDI */
    c->eip = 0x55f71eu; recomp_jump(c, 0x55f720u); return;
}
__attribute__((noinline)) void fn_0055f720(X86 *RECOMP_CTX c) {
    {   /* 0055f720 CMP EBX,dword ptr [ECX + 0x4] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[1] + 0x4u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x55f723u; recomp_jump(c, 0x55f729u); return; }  /* 0055f723 JB 0x55f729 */
    c->eip = 0x55f723u; recomp_jump(c, 0x55f725u); return;
}
__attribute__((noinline)) void fn_0055f725(X86 *RECOMP_CTX c) {
    {   /* 0055f725 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55f727u; recomp_jump(c, 0x55f72du); return;  /* 0055f727 JMP 0x55f72d */
}
__attribute__((noinline)) void fn_0055f729(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[1]);  /* 0055f729 MOV EDI,dword ptr [ECX] */
    {   /* 0055f72b ADD EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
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
    c->eip = 0x55f72bu; recomp_jump(c, 0x55f72du); return;
}
__attribute__((noinline)) void fn_0055f72d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0055f72d MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0055f730 CMP dword ptr [ESI + 0x8],EAX */
        uint32_t ad_ = (c->r[6] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x55f733u; recomp_jump(c, 0x55f74eu); return; }  /* 0055f733 JNE 0x55f74e */
    c->eip = 0x55f733u; recomp_jump(c, 0x55f735u); return;
}
__attribute__((noinline)) void fn_0055f735(X86 *RECOMP_CTX c) {
    {   /* 0055f735 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x55f737u; recomp_jump(c, 0x55f73du); return; }  /* 0055f737 JBE 0x55f73d */
    c->eip = 0x55f737u; recomp_jump(c, 0x55f739u); return;
}
__attribute__((noinline)) void fn_0055f739(X86 *RECOMP_CTX c) {
    {   /* 0055f739 ADD EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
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
    c->eip = 0x55f73bu; recomp_jump(c, 0x55f742u); return;  /* 0055f73b JMP 0x55f742 */
}
__attribute__((noinline)) void fn_0055f73d(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0055f73d MOV EAX,0x1 */
    c->eip = 0x55f73du; recomp_jump(c, 0x55f742u); return;
}
__attribute__((noinline)) void fn_0055f742(X86 *RECOMP_CTX c) {
    {   /* 0055f742 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055f743 MOV ECX,ESI */
    {   /* 0055f745 CALL 0x6c43a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f74au);
        recomp_call(c, 0x6c43a0u);
    }
    c->eip = 0x55f745u; recomp_jump(c, 0x55f74au); return;
}
__attribute__((noinline)) void fn_0055f74a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0055f74a MOV ECX,dword ptr [ESP + 0x10] */
    c->eip = 0x55f74au; recomp_jump(c, 0x55f74eu); return;
}
__attribute__((noinline)) void fn_0055f74e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0055f74e MOV EDX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[6]);  /* 0055f751 MOV EAX,dword ptr [ESI] */
    wr32((c->r[0] + c->r[2] * 4u), (uint32_t)(c->r[7]));  /* 0055f753 MOV dword ptr [EAX + EDX*0x4],EDI */
    {   /* 0055f756 INC dword ptr [ESI + 0x8] */
        uint32_t ad_ = (c->r[6] + 0x8u);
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
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0055f759 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0055f75d INC EBX */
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
    {   /* 0055f75e ADD EBP,0x10 */
        uint32_t a_ = c->r[5], b_ = 0x10u;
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
    {   /* 0055f761 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x55f763u; recomp_jump(c, 0x55f720u); return; }  /* 0055f763 JB 0x55f720 */
    c->eip = 0x55f763u; recomp_jump(c, 0x55f765u); return;
}
__attribute__((noinline)) void fn_0055f765(X86 *RECOMP_CTX c) {
    {   /* 0055f765 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055f766 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x55f766u; recomp_jump(c, 0x55f767u); return;
}
__attribute__((noinline)) void fn_0055f767(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x14u));  /* 0055f767 MOV EDX,dword ptr [ESI + 0x14] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0055f76a MOV dword ptr [ECX + 0x8],EDX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[1]));  /* 0055f76d MOV dword ptr [ESI + 0x14],ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0055f770 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0055f774 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055f775 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0055f776 MOV dword ptr FS:[0x0],ECX */
    {   /* 0055f77d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055f780 RET 0x4 */
}
__attribute__((noinline)) void fn_0055f790(X86 *RECOMP_CTX c) {
    {   /* 0055f790 PUSH 0xae1180 */
        uint32_t v_ = 0xae1180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f795 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x55f79bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f795u; recomp_jump(c, 0x55f79bu); return;
}
__attribute__((noinline)) void fn_0055f79b(X86 *RECOMP_CTX c) {
    {   /* 0055f79b CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x55f7a1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f79bu; recomp_jump(c, 0x55f7a1u); return;
}
__attribute__((noinline)) void fn_0055f7a1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae11fcu);  /* 0055f7a1 MOV ECX,dword ptr [0xae11fc] */
    wr32(0xae11f8u, (uint32_t)(c->r[0]));  /* 0055f7a7 MOV dword ptr [0xae11f8],EAX */
    c->r[0] = rd32(0xae1108u);  /* 0055f7ac MOV EAX,dword ptr [0xae1108] */
    {   /* 0055f7b1 INC ECX */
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
    {   /* 0055f7b2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xae11fcu, (uint32_t)(c->r[1]));  /* 0055f7b4 MOV dword ptr [0xae11fc],ECX */
    if (!c->eflags_zf) { c->eip = 0x55f7bau; recomp_jump(c, 0x55f7dbu); return; }  /* 0055f7ba JNE 0x55f7db */
    c->eip = 0x55f7bau; recomp_jump(c, 0x55f7bcu); return;
}
__attribute__((noinline)) void fn_0055f7bc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae110cu);  /* 0055f7bc MOV EAX,dword ptr [0xae110c] */
    {   /* 0055f7c1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1100u;  /* 0055f7c2 MOV ECX,0xae1100 */
    {   /* 0055f7c7 CALL 0x55f6c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f7ccu);
        recomp_call(c, 0x55f6c0u);
    }
    c->eip = 0x55f7c7u; recomp_jump(c, 0x55f7ccu); return;
}
__attribute__((noinline)) void fn_0055f7cc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae110cu);  /* 0055f7cc MOV ECX,dword ptr [0xae110c] */
    c->r[2] = (c->r[1] + c->r[1]);  /* 0055f7d2 LEA EDX,dword ptr [ECX + ECX*0x1] */
    wr32(0xae110cu, (uint32_t)(c->r[2]));  /* 0055f7d5 MOV dword ptr [0xae110c],EDX */
    c->eip = 0x55f7d5u; recomp_jump(c, 0x55f7dbu); return;
}
__attribute__((noinline)) void fn_0055f7db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae1100u);  /* 0055f7db MOV EAX,dword ptr [0xae1100] */
    c->r[1] = rd32(0xae1108u);  /* 0055f7e0 MOV ECX,dword ptr [0xae1108] */
    {   /* 0055f7e6 DEC ECX */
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
    {   /* 0055f7e7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[0]);  /* 0055f7e8 MOV ESI,dword ptr [EAX] */
    wr32(0xae1108u, (uint32_t)(c->r[1]));  /* 0055f7ea MOV dword ptr [0xae1108],ECX */
    c->r[1] = rd32((c->r[0] + c->r[1] * 4u));  /* 0055f7f0 MOV ECX,dword ptr [EAX + ECX*0x4] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0055f7f3 MOV dword ptr [EAX],ECX */
    {   /* 0055f7f5 DEC dword ptr [0xae11fc] */
        uint32_t ad_ = 0xae11fcu;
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
    if (!c->eflags_zf) { c->eip = 0x55f7fbu; recomp_jump(c, 0x55f807u); return; }  /* 0055f7fb JNE 0x55f807 */
    c->eip = 0x55f7fbu; recomp_jump(c, 0x55f7fdu); return;
}
__attribute__((noinline)) void fn_0055f7fd(X86 *RECOMP_CTX c) {
    wr32(0xae11f8u, (uint32_t)(0x0u));  /* 0055f7fd MOV dword ptr [0xae11f8],0x0 */
    c->eip = 0x55f7fdu; recomp_jump(c, 0x55f807u); return;
}
__attribute__((noinline)) void fn_0055f807(X86 *RECOMP_CTX c) {
    {   /* 0055f807 PUSH 0xae1180 */
        uint32_t v_ = 0xae1180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f80c CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x55f812u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f80cu; recomp_jump(c, 0x55f812u); return;
}
__attribute__((noinline)) void fn_0055f812(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0055f812 MOV EAX,ESI */
    {   /* 0055f814 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f815 RET */
}
__attribute__((noinline)) void fn_0055f820(X86 *RECOMP_CTX c) {
    {   /* 0055f820 PUSH 0xae1180 */
        uint32_t v_ = 0xae1180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f825 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x55f82bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f825u; recomp_jump(c, 0x55f82bu); return;
}
__attribute__((noinline)) void fn_0055f82b(X86 *RECOMP_CTX c) {
    {   /* 0055f82b CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x55f831u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f82bu; recomp_jump(c, 0x55f831u); return;
}
__attribute__((noinline)) void fn_0055f831(X86 *RECOMP_CTX c) {
    wr32(0xae11f8u, (uint32_t)(c->r[0]));  /* 0055f831 MOV dword ptr [0xae11f8],EAX */
    c->r[0] = rd32(0xae11fcu);  /* 0055f836 MOV EAX,dword ptr [0xae11fc] */
    {   /* 0055f83b INC EAX */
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
    c->r[1] = (c->r[4] + 0x4u);  /* 0055f83c LEA ECX,dword ptr [ESP + 0x4] */
    wr32(0xae11fcu, (uint32_t)(c->r[0]));  /* 0055f840 MOV dword ptr [0xae11fc],EAX */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055f845 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0055f849 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1100u;  /* 0055f84a MOV ECX,0xae1100 */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0055f84f MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0055f853 CALL 0x714c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f858u);
        recomp_call(c, 0x714c20u);
    }
    c->eip = 0x55f853u; recomp_jump(c, 0x55f858u); return;
}
__attribute__((noinline)) void fn_0055f858(X86 *RECOMP_CTX c) {
    {   /* 0055f858 DEC dword ptr [0xae11fc] */
        uint32_t ad_ = 0xae11fcu;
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
    if (!c->eflags_zf) { c->eip = 0x55f85eu; recomp_jump(c, 0x55f86au); return; }  /* 0055f85e JNE 0x55f86a */
    c->eip = 0x55f85eu; recomp_jump(c, 0x55f860u); return;
}
__attribute__((noinline)) void fn_0055f860(X86 *RECOMP_CTX c) {
    wr32(0xae11f8u, (uint32_t)(0x0u));  /* 0055f860 MOV dword ptr [0xae11f8],0x0 */
    c->eip = 0x55f860u; recomp_jump(c, 0x55f86au); return;
}
__attribute__((noinline)) void fn_0055f86a(X86 *RECOMP_CTX c) {
    {   /* 0055f86a PUSH 0xae1180 */
        uint32_t v_ = 0xae1180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f86f CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x55f875u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f86fu; recomp_jump(c, 0x55f875u); return;
}
__attribute__((noinline)) void fn_0055f875(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f875 RET */
}
__attribute__((noinline)) void fn_0055f880(X86 *RECOMP_CTX c) {
    {   /* 0055f880 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f881 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0055f882 MOV EDI,ECX */
    c->r[6] = rd32((c->r[7] + 0xcu));  /* 0055f884 MOV ESI,dword ptr [EDI + 0xc] */
    {   /* 0055f887 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55f889u; recomp_jump(c, 0x55f8acu); return; }  /* 0055f889 JE 0x55f8ac */
    c->eip = 0x55f889u; recomp_jump(c, 0x55f88bu); return;
}
__attribute__((noinline)) void fn_0055f88b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0055f88b LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0055f88e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f88f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x55f895u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f88fu; recomp_jump(c, 0x55f895u); return;
}
__attribute__((noinline)) void fn_0055f895(X86 *RECOMP_CTX c) {
    {   /* 0055f895 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55f897u; recomp_jump(c, 0x55f8a5u); return; }  /* 0055f897 JNE 0x55f8a5 */
    c->eip = 0x55f897u; recomp_jump(c, 0x55f899u); return;
}
__attribute__((noinline)) void fn_0055f899(X86 *RECOMP_CTX c) {
    {   /* 0055f899 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55f89bu; recomp_jump(c, 0x55f8a5u); return; }  /* 0055f89b JE 0x55f8a5 */
    c->eip = 0x55f89bu; recomp_jump(c, 0x55f89du); return;
}
__attribute__((noinline)) void fn_0055f89d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0055f89d MOV EDX,dword ptr [ESI] */
    {   /* 0055f89f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055f8a1 MOV ECX,ESI */
    {   /* 0055f8a3 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x55f8a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55f8a3u; recomp_jump(c, 0x55f8a5u); return;
}
__attribute__((noinline)) void fn_0055f8a5(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0xcu), (uint32_t)(0x0u));  /* 0055f8a5 MOV dword ptr [EDI + 0xc],0x0 */
    c->eip = 0x55f8a5u; recomp_jump(c, 0x55f8acu); return;
}
__attribute__((noinline)) void fn_0055f8ac(X86 *RECOMP_CTX c) {
    {   /* 0055f8ac PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f8ad CALL 0x55f820 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f8b2u);
        recomp_call(c, 0x55f820u);
    }
    c->eip = 0x55f8adu; recomp_jump(c, 0x55f8b2u); return;
}
__attribute__((noinline)) void fn_0055f8b2(X86 *RECOMP_CTX c) {
    {   /* 0055f8b2 ADD ESP,0x4 */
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
    {   /* 0055f8b5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055f8b6 MOV AL,0x1 */
    {   /* 0055f8b8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f8b9 RET */
}
__attribute__((noinline)) void fn_0055f8c0(X86 *RECOMP_CTX c) {
    {   /* 0055f8c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055f8c1 MOV ESI,ECX */
    {   /* 0055f8c3 CALL 0x6f10b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f8c8u);
        recomp_call(c, 0x6f10b0u);
    }
    c->eip = 0x55f8c3u; recomp_jump(c, 0x55f8c8u); return;
}
__attribute__((noinline)) void fn_0055f8c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0055f8c8 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0055f8cc MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0055f8d0 MOV dword ptr [ESI + 0xc],EAX */
    {   /* 0055f8d3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0055f8d5 MOV dword ptr [ESI + 0x10],EAX */
    wr8((c->r[6] + 0x14u), (uint8_t)((uint8_t)c->r[0]));  /* 0055f8d8 MOV byte ptr [ESI + 0x14],AL */
    wr32(c->r[6], (uint32_t)(0xa2465cu));  /* 0055f8db MOV dword ptr [ESI],0xa2465c */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0055f8e1 MOV dword ptr [ESI + 0x8],ECX */
    c->r[0] = c->r[6];  /* 0055f8e4 MOV EAX,ESI */
    {   /* 0055f8e6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0055f8e7 RET 0x8 */
}
__attribute__((noinline)) void fn_0055f8f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xae1208u;  /* 0055f8f0 MOV EAX,0xae1208 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f8f5 RET */
}
__attribute__((noinline)) void fn_0055f900(X86 *RECOMP_CTX c) {
    wr8((c->r[1] + 0x14u), (uint8_t)(0x1u));  /* 0055f900 MOV byte ptr [ECX + 0x14],0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f904 RET */
}
__attribute__((noinline)) void fn_0055f910(X86 *RECOMP_CTX c) {
    {   /* 0055f910 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[1], (uint32_t)(0xa2465cu));  /* 0055f912 MOV dword ptr [ECX],0xa2465c */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 0055f918 MOV dword ptr [ECX + 0xc],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0055f91b MOV dword ptr [ECX + 0x8],EAX */
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[0]));  /* 0055f91e MOV dword ptr [ECX + 0x10],EAX */
    wr8((c->r[1] + 0x14u), (uint8_t)((uint8_t)c->r[0]));  /* 0055f921 MOV byte ptr [ECX + 0x14],AL */
    c->eip = 0x55f924u; recomp_jump(c, 0x54f970u); return;  /* 0055f924 JMP 0x54f970 */
}
__attribute__((noinline)) void fn_0055f930(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x10u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wrf32((c->r[1] + 0x10u), fto_float(c, ST(c, 0)));  /* 0055f937 FST float ptr [ECX + 0x10] */
    {   /* 0055f93a FCOMP float ptr [ECX + 0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[1] + 0x8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0055f93d FNSTSW AX */
    {   /* 0055f93f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55f942u; recomp_jump(c, 0x55f949u); return; }  /* 0055f942 JNE 0x55f949 */
    c->eip = 0x55f942u; recomp_jump(c, 0x55f944u); return;
}
__attribute__((noinline)) void fn_0055f944(X86 *RECOMP_CTX c) {
    {   /* 0055f944 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055f946 RET 0x4 */
}
__attribute__((noinline)) void fn_0055f949(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055f949 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055f94b RET 0x4 */
}
__attribute__((noinline)) void fn_0055f950(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((0xcu) & 0xffffu);  /* 0055f950 MOV AX,0xc */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f954 RET */
}
__attribute__((noinline)) void fn_0055f960(X86 *RECOMP_CTX c) {
    {   /* 0055f960 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f961 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055f962 MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0055f964 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055f96a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 0055f96c LEA EAX,dword ptr [ESI + 0x8] */
    {   /* 0055f96f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f970 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f975u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55f970u; recomp_jump(c, 0x55f975u); return;
}
__attribute__((noinline)) void fn_0055f975(X86 *RECOMP_CTX c) {
    {   /* 0055f975 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x10u);  /* 0055f977 LEA ECX,dword ptr [ESI + 0x10] */
    {   /* 0055f97a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0055f97b MOV ECX,dword ptr [0xad7800] */
    {   /* 0055f981 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f986u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55f981u; recomp_jump(c, 0x55f986u); return;
}
__attribute__((noinline)) void fn_0055f986(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0xcu));  /* 0055f986 MOV ESI,dword ptr [ESI + 0xc] */
    {   /* 0055f989 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(0x0u));  /* 0055f98b MOV dword ptr [ESP + 0x4],0x0 */
    if (c->eflags_zf) { c->eip = 0x55f993u; recomp_jump(c, 0x55f99cu); return; }  /* 0055f993 JE 0x55f99c */
    c->eip = 0x55f993u; recomp_jump(c, 0x55f995u); return;
}
__attribute__((noinline)) void fn_0055f995(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0055f995 MOV EDX,dword ptr [ESI + 0xc] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 0055f998 MOV dword ptr [ESP + 0x4],EDX */
    c->eip = 0x55f998u; recomp_jump(c, 0x55f99cu); return;
}
__attribute__((noinline)) void fn_0055f99c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055f99c MOV ECX,dword ptr [0xad7800] */
    {   /* 0055f9a2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x8u);  /* 0055f9a4 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0055f9a8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f9a9 CALL 0x45a020 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f9aeu);
        recomp_call(c, 0x45a020u);
    }
    c->eip = 0x55f9a9u; recomp_jump(c, 0x55f9aeu); return;
}
__attribute__((noinline)) void fn_0055f9ae(X86 *RECOMP_CTX c) {
    {   /* 0055f9ae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055f9af POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055f9b0 RET */
}
__attribute__((noinline)) void fn_0055f9c0(X86 *RECOMP_CTX c) {
    {   /* 0055f9c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f9c1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f9c2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055f9c3 MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0055f9c5 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055f9cb PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 0055f9cd LEA EAX,dword ptr [ESI + 0x8] */
    {   /* 0055f9d0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055f9d1 MOV BL,0x1 */
    {   /* 0055f9d3 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f9d8u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x55f9d3u; recomp_jump(c, 0x55f9d8u); return;
}
__attribute__((noinline)) void fn_0055f9d8(X86 *RECOMP_CTX c) {
    {   /* 0055f9d8 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x10u);  /* 0055f9da LEA ECX,dword ptr [ESI + 0x10] */
    {   /* 0055f9dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0055f9de MOV ECX,dword ptr [0xad7800] */
    {   /* 0055f9e4 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f9e9u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x55f9e4u; recomp_jump(c, 0x55f9e9u); return;
}
__attribute__((noinline)) void fn_0055f9e9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055f9e9 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055f9ef PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xcu);  /* 0055f9f1 LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0055f9f5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055f9f6 CALL 0x457560 */
        c->r[4] -= 4; wr32(c->r[4], 0x55f9fbu);
        recomp_call(c, 0x457560u);
    }
    c->eip = 0x55f9f6u; recomp_jump(c, 0x55f9fbu); return;
}
__attribute__((noinline)) void fn_0055f9fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0055f9fb MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0055f9ff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fa01 PUSH 0xaaf724 */
        uint32_t v_ = 0xaaf724u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fa06 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fa0b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fa0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fa0e CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fa13u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x55fa0eu; recomp_jump(c, 0x55fa13u); return;
}
__attribute__((noinline)) void fn_0055fa13(X86 *RECOMP_CTX c) {
    {   /* 0055fa13 ADD ESP,0x4 */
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
    {   /* 0055fa16 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fa17 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x55fa1cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x55fa17u; recomp_jump(c, 0x55fa1cu); return;
}
__attribute__((noinline)) void fn_0055fa1c(X86 *RECOMP_CTX c) {
    {   /* 0055fa1c ADD ESP,0x14 */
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
    {   /* 0055fa1f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0055fa21 MOV dword ptr [ESI + 0xc],EAX */
    if (c->eflags_zf) { c->eip = 0x55fa24u; recomp_jump(c, 0x55fa31u); return; }  /* 0055fa24 JE 0x55fa31 */
    c->eip = 0x55fa24u; recomp_jump(c, 0x55fa26u); return;
}
__attribute__((noinline)) void fn_0055fa26(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0055fa26 MOV ECX,EAX */
    {   /* 0055fa28 CALL 0x4e5490 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fa2du);
        recomp_call(c, 0x4e5490u);
    }
    c->eip = 0x55fa28u; recomp_jump(c, 0x55fa2du); return;
}
__attribute__((noinline)) void fn_0055fa2d(X86 *RECOMP_CTX c) {
    {   /* 0055fa2d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55fa2fu; recomp_jump(c, 0x55fa37u); return; }  /* 0055fa2f JNE 0x55fa37 */
    c->eip = 0x55fa2fu; recomp_jump(c, 0x55fa31u); return;
}
__attribute__((noinline)) void fn_0055fa31(X86 *RECOMP_CTX c) {
    {   /* 0055fa31 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055fa32 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055fa34 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055fa35 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055fa36 RET */
}
__attribute__((noinline)) void fn_0055fa37(X86 *RECOMP_CTX c) {
    {   /* 0055fa37 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0055fa38 MOV AL,BL */
    {   /* 0055fa3a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055fa3b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055fa3c RET */
}
__attribute__((noinline)) void fn_0055fa40(X86 *RECOMP_CTX c) {
    {   /* 0055fa40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055fa41 MOV ESI,ECX */
    {   /* 0055fa43 CALL 0x55f910 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fa48u);
        recomp_call(c, 0x55f910u);
    }
    c->eip = 0x55fa43u; recomp_jump(c, 0x55fa48u); return;
}
__attribute__((noinline)) void fn_0055fa48(X86 *RECOMP_CTX c) {
    {   /* 0055fa48 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55fa4du; recomp_jump(c, 0x55fa58u); return; }  /* 0055fa4d JE 0x55fa58 */
    c->eip = 0x55fa4du; recomp_jump(c, 0x55fa4fu); return;
}
__attribute__((noinline)) void fn_0055fa4f(X86 *RECOMP_CTX c) {
    {   /* 0055fa4f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fa50 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fa55u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x55fa50u; recomp_jump(c, 0x55fa55u); return;
}
__attribute__((noinline)) void fn_0055fa55(X86 *RECOMP_CTX c) {
    {   /* 0055fa55 ADD ESP,0x4 */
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
    c->eip = 0x55fa55u; recomp_jump(c, 0x55fa58u); return;
}
__attribute__((noinline)) void fn_0055fa58(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0055fa58 MOV EAX,ESI */
    {   /* 0055fa5a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055fa5b RET 0x4 */
}
__attribute__((noinline)) void fn_0055fa60(X86 *RECOMP_CTX c) {
    {   /* 0055fa60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fa61 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fa63 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055fa65 MOV ESI,ECX */
    {   /* 0055fa67 CALL 0x55f8c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fa6cu);
        recomp_call(c, 0x55f8c0u);
    }
    c->eip = 0x55fa67u; recomp_jump(c, 0x55fa6cu); return;
}
__attribute__((noinline)) void fn_0055fa6c(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa246e4u));  /* 0055fa6c MOV dword ptr [ESI],0xa246e4 */
    wr32((c->r[6] + 0x18u), (uint32_t)(0x0u));  /* 0055fa72 MOV dword ptr [ESI + 0x18],0x0 */
    c->r[0] = c->r[6];  /* 0055fa79 MOV EAX,ESI */
    {   /* 0055fa7b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055fa7c RET */
}
__attribute__((noinline)) void fn_0055fa80(X86 *RECOMP_CTX c) {
    c->r[0] = 0xae1238u;  /* 0055fa80 MOV EAX,0xae1238 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055fa85 RET */
}
__attribute__((noinline)) void fn_0055fa90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0055fa90 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0055fa94 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fa95 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055fa96 MOV ESI,ECX */
    {   /* 0055fa98 CALL 0x55f930 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fa9du);
        recomp_call(c, 0x55f930u);
    }
    c->eip = 0x55fa98u; recomp_jump(c, 0x55fa9du); return;
}
__attribute__((noinline)) void fn_0055fa9d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x10u)));  /* 0055fa9d FLD float ptr [ESI + 0x10] */
    {   /* 0055faa0 FDIV float ptr [ESI + 0x8] */
        double v_ = (double)rdf32((c->r[6] + 0x8u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 0055faa3 MOV ECX,dword ptr [ESI + 0x18] */
    {   /* 0055faa6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055faa7 FSTP float ptr [ECX + 0x40] */
        wrf32((c->r[1] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0055faaa RET 0x4 */
}
__attribute__((noinline)) void fn_0055fab0(X86 *RECOMP_CTX c) {
    {   /* 0055fab0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fab2 PUSH 0x980b0b */
        uint32_t v_ = 0x980b0bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0055fab7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0055fabd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0055fabe MOV dword ptr FS:[0x0],ESP */
    {   /* 0055fac5 SUB ESP,0xe8 */
        uint32_t a_ = c->r[4], b_ = 0xe8u;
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
    c->r[0] = rd32((c->r[4] + 0xfcu));  /* 0055facb MOV EAX,dword ptr [ESP + 0xfc] */
    {   /* 0055fad2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fad3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fad4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fad5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0055fad6 MOV EBX,ECX */
    c->r[1] = rd32((c->r[4] + 0x108u));  /* 0055fad8 MOV ECX,dword ptr [ESP + 0x108] */
    {   /* 0055fadf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fae0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0055fae1 MOV ECX,EBX */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[3]));  /* 0055fae3 MOV dword ptr [ESP + 0x48],EBX */
    {   /* 0055fae7 CALL 0x55f8c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55faecu);
        recomp_call(c, 0x55f8c0u);
    }
    c->eip = 0x55fae7u; recomp_jump(c, 0x55faecu); return;
}
__attribute__((noinline)) void fn_0055faec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x110u));  /* 0055faec MOV EAX,dword ptr [ESP + 0x110] */
    c->r[1] = (c->r[0] + 0x8u);  /* 0055faf3 LEA ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x100u), (uint32_t)(0x0u));  /* 0055faf6 MOV dword ptr [ESP + 0x100],0x0 */
    wr32(c->r[3], (uint32_t)(0xa246e4u));  /* 0055fb01 MOV dword ptr [EBX],0xa246e4 */
    wr32((c->r[3] + 0x18u), (uint32_t)(c->r[0]));  /* 0055fb07 MOV dword ptr [EBX + 0x18],EAX */
    {   /* 0055fb0a CALL 0x730590 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fb0fu);
        recomp_call(c, 0x730590u);
    }
    c->eip = 0x55fb0au; recomp_jump(c, 0x55fb0fu); return;
}
__attribute__((noinline)) void fn_0055fb0f(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x114u));  /* 0055fb0f MOV EBP,dword ptr [ESP + 0x114] */
    c->r[6] = (c->r[5] + 0x14cu);  /* 0055fb16 LEA ESI,dword ptr [EBP + 0x14c] */
    c->r[1] = 0x9u;  /* 0055fb1c MOV ECX,0x9 */
    c->r[7] = (c->r[4] + 0xb0u);  /* 0055fb21 LEA EDI,dword ptr [ESP + 0xb0] */
    c->r[2] = (c->r[4] + 0x44u);  /* 0055fb28 LEA EDX,dword ptr [ESP + 0x44] */
    rep_movsd(c);  /* 0055fb2c MOVSD.REP */
    {   /* 0055fb2e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xb4u);  /* 0055fb2f LEA ECX,dword ptr [ESP + 0xb4] */
    {   /* 0055fb36 CALL 0x717280 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fb3bu);
        recomp_call(c, 0x717280u);
    }
    c->eip = 0x55fb36u; recomp_jump(c, 0x55fb3bu); return;
}
__attribute__((noinline)) void fn_0055fb3b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x28u);  /* 0055fb3b LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0055fb3f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x128u);  /* 0055fb40 LEA ECX,dword ptr [ESP + 0x128] */
    {   /* 0055fb47 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x4cu);  /* 0055fb48 LEA EDX,dword ptr [ESP + 0x4c] */
    {   /* 0055fb4c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fb4e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fb4f CALL 0x7176b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fb54u);
        recomp_call(c, 0x7176b0u);
    }
    c->eip = 0x55fb4fu; recomp_jump(c, 0x55fb54u); return;
}
__attribute__((noinline)) void fn_0055fb54(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x128u)));  /* 0055fb54 FLD float ptr [ESP + 0x128] */
    c->r[0] = (c->r[4] + 0x2cu);  /* 0055fb5b LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 0055fb5f FSUB float ptr [EBP + 0x170] */
        double v_ = (double)rdf32((c->r[5] + 0x170u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0055fb65 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x48u);  /* 0055fb66 LEA ECX,dword ptr [ESP + 0x48] */
    {   /* 0055fb6a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fb6b FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0055fb6f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x138u)));  /* 0055fb71 FLD float ptr [ESP + 0x138] */
    c->r[2] = (c->r[4] + 0x60u);  /* 0055fb78 LEA EDX,dword ptr [ESP + 0x60] */
    {   /* 0055fb7c FSUB float ptr [EBP + 0x174] */
        double v_ = (double)rdf32((c->r[5] + 0x174u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0055fb82 PUSH 0xb482d0 */
        uint32_t v_ = 0xb482d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fb87 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fb88 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x144u)));  /* 0055fb8c FLD float ptr [ESP + 0x144] */
    {   /* 0055fb93 FSUB float ptr [EBP + 0x178] */
        double v_ = (double)rdf32((c->r[5] + 0x178u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0055fb99 FSTP float ptr [ESP + 0x60] */
        wrf32((c->r[4] + 0x60u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0055fb9d CALL 0x717490 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fba2u);
        recomp_call(c, 0x717490u);
    }
    c->eip = 0x55fb9du; recomp_jump(c, 0x55fba2u); return;
}
__attribute__((noinline)) void fn_0055fba2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 0055fba2 MOV ECX,dword ptr [ESP + 0x4c] */
    c->r[2] = rd32((c->r[4] + 0x50u));  /* 0055fba6 MOV EDX,dword ptr [ESP + 0x50] */
    {   /* 0055fbaa ADD ESP,0x18 */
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
    c->r[0] = c->r[4];  /* 0055fbad MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0055fbaf MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0055fbb1 MOV ECX,dword ptr [ESP + 0x3c] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0055fbb5 MOV dword ptr [EAX + 0x4],EDX */
    c->r[2] = (c->r[4] + 0xe0u);  /* 0055fbb8 LEA EDX,dword ptr [ESP + 0xe0] */
    {   /* 0055fbbf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0055fbc0 MOV dword ptr [EAX + 0x8],ECX */
    {   /* 0055fbc3 CALL 0x6f0c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fbc8u);
        recomp_call(c, 0x6f0c50u);
    }
    c->eip = 0x55fbc3u; recomp_jump(c, 0x55fbc8u); return;
}
__attribute__((noinline)) void fn_0055fbc8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0055fbc8 MOV ESI,EAX */
    c->r[0] = rd32((c->r[4] + 0x144u));  /* 0055fbca MOV EAX,dword ptr [ESP + 0x144] */
    {   /* 0055fbd1 ADD ESP,0x10 */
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
    c->r[1] = 0x9u;  /* 0055fbd4 MOV ECX,0x9 */
    c->r[7] = (c->r[4] + 0x68u);  /* 0055fbd9 LEA EDI,dword ptr [ESP + 0x68] */
    rep_movsd(c);  /* 0055fbdd MOVSD.REP */
    {   /* 0055fbdf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x90u);  /* 0055fbe0 LEA ECX,dword ptr [ESP + 0x90] */
    {   /* 0055fbe7 CALL 0x716c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fbecu);
        recomp_call(c, 0x716c30u);
    }
    c->eip = 0x55fbe7u; recomp_jump(c, 0x55fbecu); return;
}
__attribute__((noinline)) void fn_0055fbec(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x68u);  /* 0055fbec LEA ECX,dword ptr [ESP + 0x68] */
    {   /* 0055fbf0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xd8u);  /* 0055fbf1 LEA EDX,dword ptr [ESP + 0xd8] */
    {   /* 0055fbf8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x94u);  /* 0055fbf9 LEA ECX,dword ptr [ESP + 0x94] */
    {   /* 0055fc00 CALL 0x716f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fc05u);
        recomp_call(c, 0x716f30u);
    }
    c->eip = 0x55fc00u; recomp_jump(c, 0x55fc05u); return;
}
__attribute__((noinline)) void fn_0055fc05(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x18u));  /* 0055fc05 MOV EDI,dword ptr [EBX + 0x18] */
    c->r[6] = c->r[0];  /* 0055fc08 MOV ESI,EAX */
    {   /* 0055fc0a ADD EDI,0x8 */
        uint32_t a_ = c->r[7], b_ = 0x8u;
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
    c->r[1] = 0x9u;  /* 0055fc0d MOV ECX,0x9 */
    rep_movsd(c);  /* 0055fc12 MOVSD.REP */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0055fc14 FLD float ptr [ESP + 0x1c] */
    fset(c, 0, -(ST(c, 0)));  /* 0055fc18 FCHS */
    {   /* 0055fc1a FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0055fc1e FLD float ptr [ESP + 0x20] */
    fset(c, 0, -(ST(c, 0)));  /* 0055fc22 FCHS */
    {   /* 0055fc24 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 0055fc28 FLD float ptr [ESP + 0x24] */
    fset(c, 0, -(ST(c, 0)));  /* 0055fc2c FCHS */
    {   /* 0055fc2e FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[3] + 0x18u));  /* 0055fc32 MOV EAX,dword ptr [EBX + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0055fc35 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0055fc39 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0055fc3d ADD EAX,0x2c */
        uint32_t a_ = c->r[0], b_ = 0x2cu;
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
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0055fc40 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0055fc42 MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0055fc46 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0055fc49 MOV dword ptr [EAX + 0x8],ECX */
    c->r[0] = rd32((c->r[3] + 0x18u));  /* 0055fc4c MOV EAX,dword ptr [EBX + 0x18] */
    c->r[1] = rd32((c->r[0] + 0x48u));  /* 0055fc4f MOV ECX,dword ptr [EAX + 0x48] */
    {   /* 0055fc52 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fc53 CALL 0x8803b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fc58u);
        recomp_call(c, 0x8803b0u);
    }
    c->eip = 0x55fc53u; recomp_jump(c, 0x55fc58u); return;
}
__attribute__((noinline)) void fn_0055fc58(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xf8u));  /* 0055fc58 MOV ECX,dword ptr [ESP + 0xf8] */
    {   /* 0055fc5f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055fc60 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055fc61 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[3];  /* 0055fc62 MOV EAX,EBX */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0055fc64 MOV dword ptr FS:[0x0],ECX */
    {   /* 0055fc6b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0055fc6c ADD ESP,0xf4 */
        uint32_t a_ = c->r[4], b_ = 0xf4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 52u; recomp_return(c); return;  /* 0055fc72 RET 0x30 */
}
__attribute__((noinline)) void fn_0055fc80(X86 *RECOMP_CTX c) {
    {   /* 0055fc80 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fc82 PUSH 0x980b28 */
        uint32_t v_ = 0x980b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0055fc87 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0055fc8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0055fc8e MOV dword ptr FS:[0x0],ESP */
    {   /* 0055fc95 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fc96 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fc97 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fc98 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0055fc99 MOV EDI,ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0055fc9b MOV dword ptr [ESP + 0xc],EDI */
    c->r[6] = rd32((c->r[7] + 0x48u));  /* 0055fc9f MOV ESI,dword ptr [EDI + 0x48] */
    {   /* 0055fca2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32(0x9eb07cu);  /* 0055fca4 MOV EBX,dword ptr [0x9eb07c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0055fcaa MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x55fcb2u; recomp_jump(c, 0x55fccau); return; }  /* 0055fcb2 JE 0x55fcca */
    c->eip = 0x55fcb2u; recomp_jump(c, 0x55fcb4u); return;
}
__attribute__((noinline)) void fn_0055fcb4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0055fcb4 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0055fcb7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fcb8 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x55fcbau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55fcb8u; recomp_jump(c, 0x55fcbau); return;
}
__attribute__((noinline)) void fn_0055fcba(X86 *RECOMP_CTX c) {
    {   /* 0055fcba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55fcbcu; recomp_jump(c, 0x55fccau); return; }  /* 0055fcbc JNE 0x55fcca */
    c->eip = 0x55fcbcu; recomp_jump(c, 0x55fcbeu); return;
}
__attribute__((noinline)) void fn_0055fcbe(X86 *RECOMP_CTX c) {
    {   /* 0055fcbe TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55fcc0u; recomp_jump(c, 0x55fccau); return; }  /* 0055fcc0 JE 0x55fcca */
    c->eip = 0x55fcc0u; recomp_jump(c, 0x55fcc2u); return;
}
__attribute__((noinline)) void fn_0055fcc2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0055fcc2 MOV EDX,dword ptr [ESI] */
    {   /* 0055fcc4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055fcc6 MOV ECX,ESI */
    {   /* 0055fcc8 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x55fccau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55fcc8u; recomp_jump(c, 0x55fccau); return;
}
__attribute__((noinline)) void fn_0055fcca(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0055fcca MOV ESI,dword ptr [EDI] */
    {   /* 0055fccc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0055fcce MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x55fcd6u; recomp_jump(c, 0x55fceeu); return; }  /* 0055fcd6 JE 0x55fcee */
    c->eip = 0x55fcd6u; recomp_jump(c, 0x55fcd8u); return;
}
__attribute__((noinline)) void fn_0055fcd8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0055fcd8 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0055fcdb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fcdc CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x55fcdeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55fcdcu; recomp_jump(c, 0x55fcdeu); return;
}
__attribute__((noinline)) void fn_0055fcde(X86 *RECOMP_CTX c) {
    {   /* 0055fcde TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55fce0u; recomp_jump(c, 0x55fceeu); return; }  /* 0055fce0 JNE 0x55fcee */
    c->eip = 0x55fce0u; recomp_jump(c, 0x55fce2u); return;
}
__attribute__((noinline)) void fn_0055fce2(X86 *RECOMP_CTX c) {
    {   /* 0055fce2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55fce4u; recomp_jump(c, 0x55fceeu); return; }  /* 0055fce4 JE 0x55fcee */
    c->eip = 0x55fce4u; recomp_jump(c, 0x55fce6u); return;
}
__attribute__((noinline)) void fn_0055fce6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0055fce6 MOV EDX,dword ptr [ESI] */
    {   /* 0055fce8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0055fcea MOV ECX,ESI */
    {   /* 0055fcec CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x55fceeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55fcecu; recomp_jump(c, 0x55fceeu); return;
}
__attribute__((noinline)) void fn_0055fcee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0055fcee MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0055fcf2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055fcf3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0055fcf4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0055fcf5 MOV dword ptr FS:[0x0],ECX */
    {   /* 0055fcfc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055fcff RET */
}
__attribute__((noinline)) void fn_0055fd00(X86 *RECOMP_CTX c) {
    {   /* 0055fd00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055fd01 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0055fd03 MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 0055fd06 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55fd08u; recomp_jump(c, 0x55fd3bu); return; }  /* 0055fd08 JE 0x55fd3b */
    c->eip = 0x55fd08u; recomp_jump(c, 0x55fd0au); return;
}
__attribute__((noinline)) void fn_0055fd0a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x3cu));  /* 0055fd0a MOV EAX,dword ptr [EAX + 0x3c] */
    {   /* 0055fd0d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fd0f PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fd14 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fd19 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fd1b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fd1c CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fd21u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x55fd1cu; recomp_jump(c, 0x55fd21u); return;
}
__attribute__((noinline)) void fn_0055fd21(X86 *RECOMP_CTX c) {
    {   /* 0055fd21 ADD ESP,0x4 */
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
    {   /* 0055fd24 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fd25 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x55fd2au);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x55fd25u; recomp_jump(c, 0x55fd2au); return;
}
__attribute__((noinline)) void fn_0055fd2a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 0055fd2a MOV ECX,dword ptr [ESI + 0x18] */
    c->r[2] = rd32((c->r[1] + 0x3cu));  /* 0055fd2d MOV EDX,dword ptr [ECX + 0x3c] */
    {   /* 0055fd30 ADD ESP,0x14 */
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
    {   /* 0055fd33 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55fd35u; recomp_jump(c, 0x55fd3fu); return; }  /* 0055fd35 JE 0x55fd3f */
    c->eip = 0x55fd35u; recomp_jump(c, 0x55fd37u); return;
}
__attribute__((noinline)) void fn_0055fd37(X86 *RECOMP_CTX c) {
    {   /* 0055fd37 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55fd39u; recomp_jump(c, 0x55fd43u); return; }  /* 0055fd39 JNE 0x55fd43 */
    c->eip = 0x55fd39u; recomp_jump(c, 0x55fd3bu); return;
}
__attribute__((noinline)) void fn_0055fd3b(X86 *RECOMP_CTX c) {
    {   /* 0055fd3b XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055fd3d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055fd3e RET */
}
__attribute__((noinline)) void fn_0055fd3f(X86 *RECOMP_CTX c) {
    {   /* 0055fd3f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55fd41u; recomp_jump(c, 0x55fd4au); return; }  /* 0055fd41 JE 0x55fd4a */
    c->eip = 0x55fd41u; recomp_jump(c, 0x55fd43u); return;
}
__attribute__((noinline)) void fn_0055fd43(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x3cu));  /* 0055fd43 MOV ECX,dword ptr [EAX + 0x3c] */
    {   /* 0055fd46 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55fd48u; recomp_jump(c, 0x55fd3bu); return; }  /* 0055fd48 JE 0x55fd3b */
    c->eip = 0x55fd48u; recomp_jump(c, 0x55fd4au); return;
}
__attribute__((noinline)) void fn_0055fd4a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0055fd4a MOV AL,0x1 */
    {   /* 0055fd4c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055fd4d RET */
}
__attribute__((noinline)) void fn_0055fd50(X86 *RECOMP_CTX c) {
    {   /* 0055fd50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0055fd51 MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0055fd53 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055fd59 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fd5a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055fd5c CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fd61u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x55fd5cu; recomp_jump(c, 0x55fd61u); return;
}
__attribute__((noinline)) void fn_0055fd61(X86 *RECOMP_CTX c) {
    {   /* 0055fd61 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55fd63u; recomp_jump(c, 0x55fd6au); return; }  /* 0055fd63 JE 0x55fd6a */
    c->eip = 0x55fd63u; recomp_jump(c, 0x55fd65u); return;
}
__attribute__((noinline)) void fn_0055fd65(X86 *RECOMP_CTX c) {
    c->r[7] = 0x6u;  /* 0055fd65 MOV EDI,0x6 */
    c->eip = 0x55fd65u; recomp_jump(c, 0x55fd6au); return;
}
__attribute__((noinline)) void fn_0055fd6a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0055fd6a MOV ECX,ESI */
    {   /* 0055fd6c CALL 0x55f950 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fd71u);
        recomp_call(c, 0x55f950u);
    }
    c->eip = 0x55fd6cu; recomp_jump(c, 0x55fd71u); return;
}
__attribute__((noinline)) void fn_0055fd71(X86 *RECOMP_CTX c) {
    {   /* 0055fd71 ADD EDI,EAX */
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
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0055fd73 MOV EAX,dword ptr [ESI + 0x18] */
    c->r[0] = rd32(c->r[0]);  /* 0055fd76 MOV EAX,dword ptr [EAX] */
    {   /* 0055fd78 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55fd7au; recomp_jump(c, 0x55fd84u); return; }  /* 0055fd7a JE 0x55fd84 */
    c->eip = 0x55fd7au; recomp_jump(c, 0x55fd7cu); return;
}
__attribute__((noinline)) void fn_0055fd7c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x184u));  /* 0055fd7c MOV EAX,dword ptr [EAX + 0x184] */
    c->eip = 0x55fd82u; recomp_jump(c, 0x55fd86u); return;  /* 0055fd82 JMP 0x55fd86 */
}
__attribute__((noinline)) void fn_0055fd84(X86 *RECOMP_CTX c) {
    {   /* 0055fd84 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55fd84u; recomp_jump(c, 0x55fd86u); return;
}
__attribute__((noinline)) void fn_0055fd86(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055fd86 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055fd8c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fd8d CALL 0x452770 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fd92u);
        recomp_call(c, 0x452770u);
    }
    c->eip = 0x55fd8du; recomp_jump(c, 0x55fd92u); return;
}
__attribute__((noinline)) void fn_0055fd92(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[7] + c->r[0] + 0x35u);  /* 0055fd92 LEA EDI,dword ptr [EDI + EAX*0x1 + 0x35] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 0055fd96 MOV AL,byte ptr [0xad7838] */
    {   /* 0055fd9b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55fd9du; recomp_jump(c, 0x55fe08u); return; }  /* 0055fd9d JE 0x55fe08 */
    c->eip = 0x55fd9du; recomp_jump(c, 0x55fd9fu); return;
}
__attribute__((noinline)) void fn_0055fd9f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055fd9f MOV ECX,dword ptr [0xad7800] */
    c->r[6] = rd32((c->r[1] + 0x88u));  /* 0055fda5 MOV ESI,dword ptr [ECX + 0x88] */
    {   /* 0055fdab TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55fdadu; recomp_jump(c, 0x55fdedu); return; }  /* 0055fdad JE 0x55fded */
    c->eip = 0x55fdadu; recomp_jump(c, 0x55fdafu); return;
}
__attribute__((noinline)) void fn_0055fdaf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0055fdaf MOV EDX,dword ptr [ESI] */
    {   /* 0055fdb1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fdb2 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fdb7u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x55fdb2u; recomp_jump(c, 0x55fdb7u); return;
}
__attribute__((noinline)) void fn_0055fdb7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x5u));  /* 0055fdb7 MOV ECX,dword ptr [ESI + 0x5] */
    c->r[2] = rd32(c->r[0]);  /* 0055fdba MOV EDX,dword ptr [EAX] */
    {   /* 0055fdbc ADD ESP,0x4 */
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
    {   /* 0055fdbf PUSH 0xa2474c */
        uint32_t v_ = 0xa2474cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fdc4 PUSH 0x90 */
        uint32_t v_ = 0x90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fdc9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0055fdca MOV ECX,EAX */
    {   /* 0055fdcc CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55fdd2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55fdccu; recomp_jump(c, 0x55fdd2u); return;
}
__attribute__((noinline)) void fn_0055fdd2(X86 *RECOMP_CTX c) {
    {   /* 0055fdd2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 0055fdd3 MOV EAX,dword ptr [ESI] */
    c->r[1] = (uint32_t)((uint16_t)c->r[7]);  /* 0055fdd5 MOVZX ECX,DI */
    {   /* 0055fdd8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fdd9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fdda PUSH 0x9eec60 */
        uint32_t v_ = 0x9eec60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fddf CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fde4u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x55fddfu; recomp_jump(c, 0x55fde4u); return;
}
__attribute__((noinline)) void fn_0055fde4(X86 *RECOMP_CTX c) {
    {   /* 0055fde4 ADD ESP,0x1c */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[7]) & 0xffffu);  /* 0055fde7 MOV AX,DI */
    {   /* 0055fdea POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055fdeb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055fdec RET */
}
__attribute__((noinline)) void fn_0055fded(X86 *RECOMP_CTX c) {
    {   /* 0055fded PUSH 0xa2474c */
        uint32_t v_ = 0xa2474cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (uint32_t)((uint16_t)c->r[7]);  /* 0055fdf2 MOVZX EDX,DI */
    {   /* 0055fdf5 PUSH 0x90 */
        uint32_t v_ = 0x90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fdfa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fdfb PUSH 0x9eec2c */
        uint32_t v_ = 0x9eec2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fe00 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fe05u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x55fe00u; recomp_jump(c, 0x55fe05u); return;
}
__attribute__((noinline)) void fn_0055fe05(X86 *RECOMP_CTX c) {
    {   /* 0055fe05 ADD ESP,0x10 */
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
    c->eip = 0x55fe05u; recomp_jump(c, 0x55fe08u); return;
}
__attribute__((noinline)) void fn_0055fe08(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[7]) & 0xffffu);  /* 0055fe08 MOV AX,DI */
    {   /* 0055fe0b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0055fe0c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0055fe0d RET */
}
__attribute__((noinline)) void fn_0055fe10(X86 *RECOMP_CTX c) {
    {   /* 0055fe10 SUB ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 0055fe13 MOV DL,byte ptr [0xad7838] */
    {   /* 0055fe19 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fe1a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fe1b XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055fe1d TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0055fe1f MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0055fe21 MOV ECX,dword ptr [0xad7800] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0055fe27 MOV dword ptr [ESP + 0x18],EDI */
    c->r[0] = rd32((c->r[1] + 0x14u));  /* 0055fe2b MOV EAX,dword ptr [ECX + 0x14] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0055fe2e MOV dword ptr [ESP + 0x14],EDI */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0055fe32 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_zf) { c->eip = 0x55fe36u; recomp_jump(c, 0x55fe3cu); return; }  /* 0055fe36 JE 0x55fe3c */
    c->eip = 0x55fe36u; recomp_jump(c, 0x55fe38u); return;
}
__attribute__((noinline)) void fn_0055fe38(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0055fe38 MOV dword ptr [ESP + 0xc],EAX */
    c->eip = 0x55fe38u; recomp_jump(c, 0x55fe3cu); return;
}
__attribute__((noinline)) void fn_0055fe3c(X86 *RECOMP_CTX c) {
    {   /* 0055fe3c CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fe41u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x55fe3cu; recomp_jump(c, 0x55fe41u); return;
}
__attribute__((noinline)) void fn_0055fe41(X86 *RECOMP_CTX c) {
    {   /* 0055fe41 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55fe43u; recomp_jump(c, 0x55fe78u); return; }  /* 0055fe43 JE 0x55fe78 */
    c->eip = 0x55fe43u; recomp_jump(c, 0x55fe45u); return;
}
__attribute__((noinline)) void fn_0055fe45(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055fe45 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055fe4b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0055fe4d LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0055fe51 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x4b4f4c42u));  /* 0055fe52 MOV dword ptr [ESP + 0x18],0x4b4f4c42 */
    {   /* 0055fe5a CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fe5fu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55fe5au; recomp_jump(c, 0x55fe5fu); return;
}
__attribute__((noinline)) void fn_0055fe5f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055fe5f MOV ECX,dword ptr [0xad7800] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 0055fe65 MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 0055fe68 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0055fe6a LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0055fe6e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0055fe6f MOV dword ptr [ESP + 0x1c],EDX */
    {   /* 0055fe73 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fe78u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55fe73u; recomp_jump(c, 0x55fe78u); return;
}
__attribute__((noinline)) void fn_0055fe78(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0055fe78 MOV ECX,ESI */
    {   /* 0055fe7a CALL 0x55f960 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fe7fu);
        recomp_call(c, 0x55f960u);
    }
    c->eip = 0x55fe7au; recomp_jump(c, 0x55fe7fu); return;
}
__attribute__((noinline)) void fn_0055fe7f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 0055fe7f MOV ECX,dword ptr [ESI + 0x18] */
    c->r[0] = rd32(c->r[1]);  /* 0055fe82 MOV EAX,dword ptr [ECX] */
    {   /* 0055fe84 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x55fe86u; recomp_jump(c, 0x55fe90u); return; }  /* 0055fe86 JE 0x55fe90 */
    c->eip = 0x55fe86u; recomp_jump(c, 0x55fe88u); return;
}
__attribute__((noinline)) void fn_0055fe88(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x184u));  /* 0055fe88 MOV EAX,dword ptr [EAX + 0x184] */
    c->eip = 0x55fe8eu; recomp_jump(c, 0x55fe92u); return;  /* 0055fe8e JMP 0x55fe92 */
}
__attribute__((noinline)) void fn_0055fe90(X86 *RECOMP_CTX c) {
    {   /* 0055fe90 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x55fe90u; recomp_jump(c, 0x55fe92u); return;
}
__attribute__((noinline)) void fn_0055fe92(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0055fe92 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055fe98 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fe99 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fe9a CALL 0x456640 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fe9fu);
        recomp_call(c, 0x456640u);
    }
    c->eip = 0x55fe9au; recomp_jump(c, 0x55fe9fu); return;
}
__attribute__((noinline)) void fn_0055fe9f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x18u));  /* 0055fe9f MOV EDX,dword ptr [ESI + 0x18] */
    c->r[1] = rd32(0xad7800u);  /* 0055fea2 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055fea8 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055feaa ADD EDX,0x4 */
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
    {   /* 0055fead PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055feae CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55feb3u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55feaeu; recomp_jump(c, 0x55feb3u); return;
}
__attribute__((noinline)) void fn_0055feb3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0055feb3 MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 0055feb6 ADD EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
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
    {   /* 0055feb9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 0055feba LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0055febe CALL 0x7248c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fec3u);
        recomp_call(c, 0x7248c0u);
    }
    c->eip = 0x55febeu; recomp_jump(c, 0x55fec3u); return;
}
__attribute__((noinline)) void fn_0055fec3(X86 *RECOMP_CTX c) {
    {   /* 0055fec3 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 0055fec5 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0055fec9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0055feca MOV ECX,dword ptr [0xad7800] */
    {   /* 0055fed0 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fed5u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55fed0u; recomp_jump(c, 0x55fed5u); return;
}
__attribute__((noinline)) void fn_0055fed5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x18u));  /* 0055fed5 MOV EDX,dword ptr [ESI + 0x18] */
    c->r[1] = rd32(0xad7800u);  /* 0055fed8 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055fede PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fee0 ADD EDX,0x2c */
        uint32_t a_ = c->r[2], b_ = 0x2cu;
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
    {   /* 0055fee3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fee4 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fee9u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55fee4u; recomp_jump(c, 0x55fee9u); return;
}
__attribute__((noinline)) void fn_0055fee9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0055fee9 MOV EAX,dword ptr [ESI + 0x18] */
    c->r[1] = rd32(0xad7800u);  /* 0055feec MOV ECX,dword ptr [0xad7800] */
    {   /* 0055fef2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fef4 ADD EAX,0x38 */
        uint32_t a_ = c->r[0], b_ = 0x38u;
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
    {   /* 0055fef7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fef8 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55fefdu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55fef8u; recomp_jump(c, 0x55fefdu); return;
}
__attribute__((noinline)) void fn_0055fefd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 0055fefd MOV ECX,dword ptr [ESI + 0x18] */
    {   /* 0055ff00 ADD ECX,0x3c */
        uint32_t a_ = c->r[1], b_ = 0x3cu;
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
    {   /* 0055ff03 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ff05 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0055ff06 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055ff0c CALL 0x45a020 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ff11u);
        recomp_call(c, 0x45a020u);
    }
    c->eip = 0x55ff0cu; recomp_jump(c, 0x55ff11u); return;
}
__attribute__((noinline)) void fn_0055ff11(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x18u));  /* 0055ff11 MOV EDX,dword ptr [ESI + 0x18] */
    c->r[1] = rd32(0xad7800u);  /* 0055ff14 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055ff1a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ff1c ADD EDX,0x40 */
        uint32_t a_ = c->r[2], b_ = 0x40u;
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
    {   /* 0055ff1f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ff20 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ff25u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55ff20u; recomp_jump(c, 0x55ff25u); return;
}
__attribute__((noinline)) void fn_0055ff25(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0055ff25 MOV EAX,dword ptr [ESI + 0x18] */
    c->r[1] = rd32(0xad7800u);  /* 0055ff28 MOV ECX,dword ptr [0xad7800] */
    {   /* 0055ff2e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ff30 ADD EAX,0x44 */
        uint32_t a_ = c->r[0], b_ = 0x44u;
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
    {   /* 0055ff33 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ff34 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ff39u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x55ff34u; recomp_jump(c, 0x55ff39u); return;
}
__attribute__((noinline)) void fn_0055ff39(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 0055ff39 MOV ECX,dword ptr [ESI + 0x18] */
    c->r[0] = rd32((c->r[1] + 0x3cu));  /* 0055ff3c MOV EAX,dword ptr [ECX + 0x3c] */
    {   /* 0055ff3f XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055ff41 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x55ff43u; recomp_jump(c, 0x55ff65u); return; }  /* 0055ff43 JE 0x55ff65 */
    c->eip = 0x55ff43u; recomp_jump(c, 0x55ff45u); return;
}
__attribute__((noinline)) void fn_0055ff45(X86 *RECOMP_CTX c) {
    {   /* 0055ff45 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ff46 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ff4b PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ff50 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ff51 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ff52 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ff57u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x55ff52u; recomp_jump(c, 0x55ff57u); return;
}
__attribute__((noinline)) void fn_0055ff57(X86 *RECOMP_CTX c) {
    {   /* 0055ff57 ADD ESP,0x4 */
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
    {   /* 0055ff5a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ff5b CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x55ff60u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x55ff5bu; recomp_jump(c, 0x55ff60u); return;
}
__attribute__((noinline)) void fn_0055ff60(X86 *RECOMP_CTX c) {
    {   /* 0055ff60 ADD ESP,0x14 */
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
    c->r[3] = c->r[0];  /* 0055ff63 MOV EBX,EAX */
    c->eip = 0x55ff63u; recomp_jump(c, 0x55ff65u); return;
}
__attribute__((noinline)) void fn_0055ff65(X86 *RECOMP_CTX c) {
    {   /* 0055ff65 CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)(0x0u));  /* 0055ff67 MOV byte ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x55ff6cu; recomp_jump(c, 0x55ff73u); return; }  /* 0055ff6c JE 0x55ff73 */
    c->eip = 0x55ff6cu; recomp_jump(c, 0x55ff6eu); return;
}
__attribute__((noinline)) void fn_0055ff6e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x3cu));  /* 0055ff6e MOV EDI,dword ptr [EBX + 0x3c] */
    c->eip = 0x55ff71u; recomp_jump(c, 0x55ff82u); return;  /* 0055ff71 JMP 0x55ff82 */
}
__attribute__((noinline)) void fn_0055ff73(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0055ff73 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0055ff76 CALL 0x4e5490 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ff7bu);
        recomp_call(c, 0x4e5490u);
    }
    c->eip = 0x55ff76u; recomp_jump(c, 0x55ff7bu); return;
}
__attribute__((noinline)) void fn_0055ff7b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0055ff7b MOV EDI,EAX */
    wr8((c->r[4] + 0x14u), (uint8_t)(0x1u));  /* 0055ff7d MOV byte ptr [ESP + 0x14],0x1 */
    c->eip = 0x55ff7du; recomp_jump(c, 0x55ff82u); return;
}
__attribute__((noinline)) void fn_0055ff82(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x18u));  /* 0055ff82 MOV EDX,dword ptr [ESI + 0x18] */
    c->r[0] = rd32((c->r[2] + 0x48u));  /* 0055ff85 MOV EAX,dword ptr [EDX + 0x48] */
    {   /* 0055ff88 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0055ff89 MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 0055ff8d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ff8e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ff90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ff91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ff92 CALL 0x479f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ff97u);
        recomp_call(c, 0x479f60u);
    }
    c->eip = 0x55ff92u; recomp_jump(c, 0x55ff97u); return;
}
__attribute__((noinline)) void fn_0055ff97(X86 *RECOMP_CTX c) {
    {   /* 0055ff97 ADD ESP,0x10 */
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
    {   /* 0055ff9a CMP EAX,-0x1 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0055ff9d MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x55ffa1u; recomp_jump(c, 0x55ffcdu); return; }  /* 0055ffa1 JNE 0x55ffcd */
    c->eip = 0x55ffa1u; recomp_jump(c, 0x55ffa3u); return;
}
__attribute__((noinline)) void fn_0055ffa3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0055ffa3 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0055ffa9 CMP EBX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x55ffabu; recomp_jump(c, 0x55ffcdu); return; }  /* 0055ffab JNE 0x55ffcd */
    c->eip = 0x55ffabu; recomp_jump(c, 0x55ffadu); return;
}
__attribute__((noinline)) void fn_0055ffad(X86 *RECOMP_CTX c) {
    {   /* 0055ffad PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ffaf CALL 0x64cca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ffb4u);
        recomp_call(c, 0x64cca0u);
    }
    c->eip = 0x55ffafu; recomp_jump(c, 0x55ffb4u); return;
}
__attribute__((noinline)) void fn_0055ffb4(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0055ffb4 MOV EDI,EAX */
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0055ffb6 MOV EAX,dword ptr [ESI + 0x18] */
    c->r[0] = rd32((c->r[0] + 0x48u));  /* 0055ffb9 MOV EAX,dword ptr [EAX + 0x48] */
    {   /* 0055ffbc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ffbd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ffbf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ffc0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ffc1 CALL 0x479f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ffc6u);
        recomp_call(c, 0x479f60u);
    }
    c->eip = 0x55ffc1u; recomp_jump(c, 0x55ffc6u); return;
}
__attribute__((noinline)) void fn_0055ffc6(X86 *RECOMP_CTX c) {
    {   /* 0055ffc6 ADD ESP,0x10 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0055ffc9 MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x55ffc9u; recomp_jump(c, 0x55ffcdu); return;
}
__attribute__((noinline)) void fn_0055ffcd(X86 *RECOMP_CTX c) {
    {   /* 0055ffcd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ffce PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ffd0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ffd1 CALL 0x479c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x55ffd6u);
        recomp_call(c, 0x479c30u);
    }
    c->eip = 0x55ffd1u; recomp_jump(c, 0x55ffd6u); return;
}
__attribute__((noinline)) void fn_0055ffd6(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0055ffd6 MOV dword ptr [ESP + 0x30],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0055ffda MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0055ffde ADD ESP,0xc */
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
    {   /* 0055ffe1 CMP EAX,-0x1 */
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
    {   /* 0055ffe4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x55ffe5u; recomp_jump(c, 0x560016u); return; }  /* 0055ffe5 JNE 0x560016 */
    c->eip = 0x55ffe5u; recomp_jump(c, 0x55ffe7u); return;
}
__attribute__((noinline)) void fn_0055ffe7(X86 *RECOMP_CTX c) {
    {   /* 0055ffe7 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x55ffe9u; recomp_jump(c, 0x560009u); return; }  /* 0055ffe9 JE 0x560009 */
    c->eip = 0x55ffe9u; recomp_jump(c, 0x55ffebu); return;
}
__attribute__((noinline)) void fn_0055ffeb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0055ffeb MOV EDX,dword ptr [EBX] */
    c->r[6] = rd32((c->r[3] + 0xcu));  /* 0055ffed MOV ESI,dword ptr [EBX + 0xc] */
    c->r[1] = c->r[3];  /* 0055fff0 MOV ECX,EBX */
    {   /* 0055fff2 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x55fff8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x55fff2u; recomp_jump(c, 0x55fff8u); return;
}
__attribute__((noinline)) void fn_0055fff8(X86 *RECOMP_CTX c) {
    {   /* 0055fff8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fff9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055fffa PUSH 0xa247c0 */
        uint32_t v_ = 0xa247c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055ffff CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x560004u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x55ffffu; recomp_jump(c, 0x560004u); return;
}
bool unit_0055c75b(X86* c, uint32_t va) {
    switch (va) {
    case 0x55c75b: fn_0055c75b(c); return true;
    case 0x55c76e: fn_0055c76e(c); return true;
    case 0x55c772: fn_0055c772(c); return true;
    case 0x55c77a: fn_0055c77a(c); return true;
    case 0x55c782: fn_0055c782(c); return true;
    case 0x55c78c: fn_0055c78c(c); return true;
    case 0x55c794: fn_0055c794(c); return true;
    case 0x55c799: fn_0055c799(c); return true;
    case 0x55c79e: fn_0055c79e(c); return true;
    case 0x55c7a2: fn_0055c7a2(c); return true;
    case 0x55c7b5: fn_0055c7b5(c); return true;
    case 0x55c7bd: fn_0055c7bd(c); return true;
    case 0x55c7cb: fn_0055c7cb(c); return true;
    case 0x55c7cf: fn_0055c7cf(c); return true;
    case 0x55c7d9: fn_0055c7d9(c); return true;
    case 0x55c7dd: fn_0055c7dd(c); return true;
    case 0x55c7e7: fn_0055c7e7(c); return true;
    case 0x55c7ee: fn_0055c7ee(c); return true;
    case 0x55c7f0: fn_0055c7f0(c); return true;
    case 0x55c80d: fn_0055c80d(c); return true;
    case 0x55c814: fn_0055c814(c); return true;
    case 0x55c818: fn_0055c818(c); return true;
    case 0x55c81f: fn_0055c81f(c); return true;
    case 0x55c823: fn_0055c823(c); return true;
    case 0x55c82a: fn_0055c82a(c); return true;
    case 0x55c832: fn_0055c832(c); return true;
    case 0x55c836: fn_0055c836(c); return true;
    case 0x55c840: fn_0055c840(c); return true;
    case 0x55c869: fn_0055c869(c); return true;
    case 0x55c876: fn_0055c876(c); return true;
    case 0x55c880: fn_0055c880(c); return true;
    case 0x55c885: fn_0055c885(c); return true;
    case 0x55c88f: fn_0055c88f(c); return true;
    case 0x55c894: fn_0055c894(c); return true;
    case 0x55c899: fn_0055c899(c); return true;
    case 0x55c89e: fn_0055c89e(c); return true;
    case 0x55c8a2: fn_0055c8a2(c); return true;
    case 0x55c8d6: fn_0055c8d6(c); return true;
    case 0x55c8e4: fn_0055c8e4(c); return true;
    case 0x55c8ed: fn_0055c8ed(c); return true;
    case 0x55c8fc: fn_0055c8fc(c); return true;
    case 0x55c910: fn_0055c910(c); return true;
    case 0x55c91e: fn_0055c91e(c); return true;
    case 0x55c925: fn_0055c925(c); return true;
    case 0x55c933: fn_0055c933(c); return true;
    case 0x55c936: fn_0055c936(c); return true;
    case 0x55c93d: fn_0055c93d(c); return true;
    case 0x55c945: fn_0055c945(c); return true;
    case 0x55c951: fn_0055c951(c); return true;
    case 0x55c95b: fn_0055c95b(c); return true;
    case 0x55c96c: fn_0055c96c(c); return true;
    case 0x55c974: fn_0055c974(c); return true;
    case 0x55c980: fn_0055c980(c); return true;
    case 0x55c995: fn_0055c995(c); return true;
    case 0x55c99f: fn_0055c99f(c); return true;
    case 0x55c9a3: fn_0055c9a3(c); return true;
    case 0x55c9ab: fn_0055c9ab(c); return true;
    case 0x55c9b5: fn_0055c9b5(c); return true;
    case 0x55c9b9: fn_0055c9b9(c); return true;
    case 0x55c9c1: fn_0055c9c1(c); return true;
    case 0x55c9c3: fn_0055c9c3(c); return true;
    case 0x55c9cd: fn_0055c9cd(c); return true;
    case 0x55c9d5: fn_0055c9d5(c); return true;
    case 0x55c9d9: fn_0055c9d9(c); return true;
    case 0x55c9e1: fn_0055c9e1(c); return true;
    case 0x55c9f3: fn_0055c9f3(c); return true;
    case 0x55c9fb: fn_0055c9fb(c); return true;
    case 0x55ca05: fn_0055ca05(c); return true;
    case 0x55ca0f: fn_0055ca0f(c); return true;
    case 0x55ca16: fn_0055ca16(c); return true;
    case 0x55ca1b: fn_0055ca1b(c); return true;
    case 0x55ca1d: fn_0055ca1d(c); return true;
    case 0x55ca25: fn_0055ca25(c); return true;
    case 0x55ca2f: fn_0055ca2f(c); return true;
    case 0x55ca37: fn_0055ca37(c); return true;
    case 0x55ca43: fn_0055ca43(c); return true;
    case 0x55ca4b: fn_0055ca4b(c); return true;
    case 0x55ca50: fn_0055ca50(c); return true;
    case 0x55ca59: fn_0055ca59(c); return true;
    case 0x55ca62: fn_0055ca62(c); return true;
    case 0x55ca6a: fn_0055ca6a(c); return true;
    case 0x55ca70: fn_0055ca70(c); return true;
    case 0x55ca7e: fn_0055ca7e(c); return true;
    case 0x55ca86: fn_0055ca86(c); return true;
    case 0x55ca91: fn_0055ca91(c); return true;
    case 0x55ca9b: fn_0055ca9b(c); return true;
    case 0x55caa1: fn_0055caa1(c); return true;
    case 0x55caa5: fn_0055caa5(c); return true;
    case 0x55cab0: fn_0055cab0(c); return true;
    case 0x55cab8: fn_0055cab8(c); return true;
    case 0x55cac6: fn_0055cac6(c); return true;
    case 0x55cada: fn_0055cada(c); return true;
    case 0x55cae5: fn_0055cae5(c); return true;
    case 0x55caeb: fn_0055caeb(c); return true;
    case 0x55caf4: fn_0055caf4(c); return true;
    case 0x55cafc: fn_0055cafc(c); return true;
    case 0x55cafe: fn_0055cafe(c); return true;
    case 0x55cb10: fn_0055cb10(c); return true;
    case 0x55cb36: fn_0055cb36(c); return true;
    case 0x55cb4c: fn_0055cb4c(c); return true;
    case 0x55cb59: fn_0055cb59(c); return true;
    case 0x55cb77: fn_0055cb77(c); return true;
    case 0x55cb88: fn_0055cb88(c); return true;
    case 0x55cb96: fn_0055cb96(c); return true;
    case 0x55cbac: fn_0055cbac(c); return true;
    case 0x55cbb0: fn_0055cbb0(c); return true;
    case 0x55cbb7: fn_0055cbb7(c); return true;
    case 0x55cbd0: fn_0055cbd0(c); return true;
    case 0x55cc0b: fn_0055cc0b(c); return true;
    case 0x55cc16: fn_0055cc16(c); return true;
    case 0x55cc25: fn_0055cc25(c); return true;
    case 0x55cc29: fn_0055cc29(c); return true;
    case 0x55cc30: fn_0055cc30(c); return true;
    case 0x55cc37: fn_0055cc37(c); return true;
    case 0x55cc3e: fn_0055cc3e(c); return true;
    case 0x55cc44: fn_0055cc44(c); return true;
    case 0x55cc47: fn_0055cc47(c); return true;
    case 0x55cc4e: fn_0055cc4e(c); return true;
    case 0x55cc55: fn_0055cc55(c); return true;
    case 0x55cc5b: fn_0055cc5b(c); return true;
    case 0x55cc5e: fn_0055cc5e(c); return true;
    case 0x55cc68: fn_0055cc68(c); return true;
    case 0x55cc6f: fn_0055cc6f(c); return true;
    case 0x55cc7b: fn_0055cc7b(c); return true;
    case 0x55cc88: fn_0055cc88(c); return true;
    case 0x55cc97: fn_0055cc97(c); return true;
    case 0x55ccb0: fn_0055ccb0(c); return true;
    case 0x55ccb8: fn_0055ccb8(c); return true;
    case 0x55ccbf: fn_0055ccbf(c); return true;
    case 0x55ccc5: fn_0055ccc5(c); return true;
    case 0x55ccc8: fn_0055ccc8(c); return true;
    case 0x55ccd0: fn_0055ccd0(c); return true;
    case 0x55ccdb: fn_0055ccdb(c); return true;
    case 0x55ccf0: fn_0055ccf0(c); return true;
    case 0x55cd05: fn_0055cd05(c); return true;
    case 0x55cd09: fn_0055cd09(c); return true;
    case 0x55cd18: fn_0055cd18(c); return true;
    case 0x55cd1c: fn_0055cd1c(c); return true;
    case 0x55cd20: fn_0055cd20(c); return true;
    case 0x55cd25: fn_0055cd25(c); return true;
    case 0x55cd29: fn_0055cd29(c); return true;
    case 0x55cd30: fn_0055cd30(c); return true;
    case 0x55cd40: fn_0055cd40(c); return true;
    case 0x55cd50: fn_0055cd50(c); return true;
    case 0x55cd59: fn_0055cd59(c); return true;
    case 0x55cd64: fn_0055cd64(c); return true;
    case 0x55cd69: fn_0055cd69(c); return true;
    case 0x55cd70: fn_0055cd70(c); return true;
    case 0x55cd7a: fn_0055cd7a(c); return true;
    case 0x55cd81: fn_0055cd81(c); return true;
    case 0x55cd90: fn_0055cd90(c); return true;
    case 0x55cd9c: fn_0055cd9c(c); return true;
    case 0x55cda1: fn_0055cda1(c); return true;
    case 0x55cda7: fn_0055cda7(c); return true;
    case 0x55cdab: fn_0055cdab(c); return true;
    case 0x55cdb1: fn_0055cdb1(c); return true;
    case 0x55cdb5: fn_0055cdb5(c); return true;
    case 0x55cdbf: fn_0055cdbf(c); return true;
    case 0x55cdc3: fn_0055cdc3(c); return true;
    case 0x55cdc9: fn_0055cdc9(c); return true;
    case 0x55cdd0: fn_0055cdd0(c); return true;
    case 0x55cdd5: fn_0055cdd5(c); return true;
    case 0x55cddb: fn_0055cddb(c); return true;
    case 0x55cdf0: fn_0055cdf0(c); return true;
    case 0x55ce1f: fn_0055ce1f(c); return true;
    case 0x55ce26: fn_0055ce26(c); return true;
    case 0x55ce2a: fn_0055ce2a(c); return true;
    case 0x55ce31: fn_0055ce31(c); return true;
    case 0x55ce36: fn_0055ce36(c); return true;
    case 0x55ce3a: fn_0055ce3a(c); return true;
    case 0x55ce4a: fn_0055ce4a(c); return true;
    case 0x55ce53: fn_0055ce53(c); return true;
    case 0x55ce57: fn_0055ce57(c); return true;
    case 0x55ce5d: fn_0055ce5d(c); return true;
    case 0x55ce64: fn_0055ce64(c); return true;
    case 0x55ce68: fn_0055ce68(c); return true;
    case 0x55ce6f: fn_0055ce6f(c); return true;
    case 0x55ce73: fn_0055ce73(c); return true;
    case 0x55ce7a: fn_0055ce7a(c); return true;
    case 0x55ce82: fn_0055ce82(c); return true;
    case 0x55ce8b: fn_0055ce8b(c); return true;
    case 0x55ce93: fn_0055ce93(c); return true;
    case 0x55ce9d: fn_0055ce9d(c); return true;
    case 0x55cea3: fn_0055cea3(c); return true;
    case 0x55ceab: fn_0055ceab(c); return true;
    case 0x55ceb3: fn_0055ceb3(c); return true;
    case 0x55cebe: fn_0055cebe(c); return true;
    case 0x55ced6: fn_0055ced6(c); return true;
    case 0x55cedf: fn_0055cedf(c); return true;
    case 0x55ceed: fn_0055ceed(c); return true;
    case 0x55cef3: fn_0055cef3(c); return true;
    case 0x55cef8: fn_0055cef8(c); return true;
    case 0x55cf00: fn_0055cf00(c); return true;
    case 0x55cf05: fn_0055cf05(c); return true;
    case 0x55cf0f: fn_0055cf0f(c); return true;
    case 0x55cf12: fn_0055cf12(c); return true;
    case 0x55cf17: fn_0055cf17(c); return true;
    case 0x55cf1e: fn_0055cf1e(c); return true;
    case 0x55cf20: fn_0055cf20(c); return true;
    case 0x55cf25: fn_0055cf25(c); return true;
    case 0x55cf2f: fn_0055cf2f(c); return true;
    case 0x55cf36: fn_0055cf36(c); return true;
    case 0x55cf3a: fn_0055cf3a(c); return true;
    case 0x55cf41: fn_0055cf41(c); return true;
    case 0x55cf4b: fn_0055cf4b(c); return true;
    case 0x55cf4f: fn_0055cf4f(c); return true;
    case 0x55cf57: fn_0055cf57(c); return true;
    case 0x55cf5d: fn_0055cf5d(c); return true;
    case 0x55cf66: fn_0055cf66(c); return true;
    case 0x55cf6a: fn_0055cf6a(c); return true;
    case 0x55cf72: fn_0055cf72(c); return true;
    case 0x55cf7a: fn_0055cf7a(c); return true;
    case 0x55cf87: fn_0055cf87(c); return true;
    case 0x55cf95: fn_0055cf95(c); return true;
    case 0x55cf9c: fn_0055cf9c(c); return true;
    case 0x55cfa5: fn_0055cfa5(c); return true;
    case 0x55cfaa: fn_0055cfaa(c); return true;
    case 0x55cfb4: fn_0055cfb4(c); return true;
    case 0x55cfb8: fn_0055cfb8(c); return true;
    case 0x55cfbc: fn_0055cfbc(c); return true;
    case 0x55cfcb: fn_0055cfcb(c); return true;
    case 0x55cfd0: fn_0055cfd0(c); return true;
    case 0x55cfd5: fn_0055cfd5(c); return true;
    case 0x55cfd9: fn_0055cfd9(c); return true;
    case 0x55cfe3: fn_0055cfe3(c); return true;
    case 0x55cff7: fn_0055cff7(c); return true;
    case 0x55d007: fn_0055d007(c); return true;
    case 0x55d011: fn_0055d011(c); return true;
    case 0x55d014: fn_0055d014(c); return true;
    case 0x55d01a: fn_0055d01a(c); return true;
    case 0x55d021: fn_0055d021(c); return true;
    case 0x55d029: fn_0055d029(c); return true;
    case 0x55d02d: fn_0055d02d(c); return true;
    case 0x55d033: fn_0055d033(c); return true;
    case 0x55d04c: fn_0055d04c(c); return true;
    case 0x55d052: fn_0055d052(c); return true;
    case 0x55d059: fn_0055d059(c); return true;
    case 0x55d062: fn_0055d062(c); return true;
    case 0x55d071: fn_0055d071(c); return true;
    case 0x55d074: fn_0055d074(c); return true;
    case 0x55d078: fn_0055d078(c); return true;
    case 0x55d087: fn_0055d087(c); return true;
    case 0x55d08a: fn_0055d08a(c); return true;
    case 0x55d0a0: fn_0055d0a0(c); return true;
    case 0x55d0b9: fn_0055d0b9(c); return true;
    case 0x55d0c3: fn_0055d0c3(c); return true;
    case 0x55d0cf: fn_0055d0cf(c); return true;
    case 0x55d0e1: fn_0055d0e1(c); return true;
    case 0x55d0f2: fn_0055d0f2(c); return true;
    case 0x55d0fe: fn_0055d0fe(c); return true;
    case 0x55d100: fn_0055d100(c); return true;
    case 0x55d108: fn_0055d108(c); return true;
    case 0x55d10f: fn_0055d10f(c); return true;
    case 0x55d11a: fn_0055d11a(c); return true;
    case 0x55d123: fn_0055d123(c); return true;
    case 0x55d12d: fn_0055d12d(c); return true;
    case 0x55d138: fn_0055d138(c); return true;
    case 0x55d13e: fn_0055d13e(c); return true;
    case 0x55d149: fn_0055d149(c); return true;
    case 0x55d150: fn_0055d150(c); return true;
    case 0x55d157: fn_0055d157(c); return true;
    case 0x55d15d: fn_0055d15d(c); return true;
    case 0x55d167: fn_0055d167(c); return true;
    case 0x55d16f: fn_0055d16f(c); return true;
    case 0x55d176: fn_0055d176(c); return true;
    case 0x55d18c: fn_0055d18c(c); return true;
    case 0x55d192: fn_0055d192(c); return true;
    case 0x55d19c: fn_0055d19c(c); return true;
    case 0x55d1a0: fn_0055d1a0(c); return true;
    case 0x55d1a4: fn_0055d1a4(c); return true;
    case 0x55d1ab: fn_0055d1ab(c); return true;
    case 0x55d1b1: fn_0055d1b1(c); return true;
    case 0x55d1b8: fn_0055d1b8(c); return true;
    case 0x55d1c0: fn_0055d1c0(c); return true;
    case 0x55d1cb: fn_0055d1cb(c); return true;
    case 0x55d1ea: fn_0055d1ea(c); return true;
    case 0x55d1fc: fn_0055d1fc(c); return true;
    case 0x55d206: fn_0055d206(c); return true;
    case 0x55d212: fn_0055d212(c); return true;
    case 0x55d219: fn_0055d219(c); return true;
    case 0x55d21f: fn_0055d21f(c); return true;
    case 0x55d225: fn_0055d225(c); return true;
    case 0x55d22f: fn_0055d22f(c); return true;
    case 0x55d234: fn_0055d234(c); return true;
    case 0x55d23f: fn_0055d23f(c); return true;
    case 0x55d243: fn_0055d243(c); return true;
    case 0x55d24b: fn_0055d24b(c); return true;
    case 0x55d255: fn_0055d255(c); return true;
    case 0x55d257: fn_0055d257(c); return true;
    case 0x55d25c: fn_0055d25c(c); return true;
    case 0x55d25d: fn_0055d25d(c); return true;
    case 0x55d264: fn_0055d264(c); return true;
    case 0x55d26e: fn_0055d26e(c); return true;
    case 0x55d270: fn_0055d270(c); return true;
    case 0x55d274: fn_0055d274(c); return true;
    case 0x55d278: fn_0055d278(c); return true;
    case 0x55d283: fn_0055d283(c); return true;
    case 0x55d293: fn_0055d293(c); return true;
    case 0x55d298: fn_0055d298(c); return true;
    case 0x55d29c: fn_0055d29c(c); return true;
    case 0x55d29e: fn_0055d29e(c); return true;
    case 0x55d2a2: fn_0055d2a2(c); return true;
    case 0x55d2a5: fn_0055d2a5(c); return true;
    case 0x55d2aa: fn_0055d2aa(c); return true;
    case 0x55d2b1: fn_0055d2b1(c); return true;
    case 0x55d2bf: fn_0055d2bf(c); return true;
    case 0x55d2d0: fn_0055d2d0(c); return true;
    case 0x55d2fe: fn_0055d2fe(c); return true;
    case 0x55d305: fn_0055d305(c); return true;
    case 0x55d30b: fn_0055d30b(c); return true;
    case 0x55d30f: fn_0055d30f(c); return true;
    case 0x55d317: fn_0055d317(c); return true;
    case 0x55d31c: fn_0055d31c(c); return true;
    case 0x55d324: fn_0055d324(c); return true;
    case 0x55d32f: fn_0055d32f(c); return true;
    case 0x55d33e: fn_0055d33e(c); return true;
    case 0x55d341: fn_0055d341(c); return true;
    case 0x55d357: fn_0055d357(c); return true;
    case 0x55d360: fn_0055d360(c); return true;
    case 0x55d36b: fn_0055d36b(c); return true;
    case 0x55d384: fn_0055d384(c); return true;
    case 0x55d38e: fn_0055d38e(c); return true;
    case 0x55d390: fn_0055d390(c); return true;
    case 0x55d39f: fn_0055d39f(c); return true;
    case 0x55d3b3: fn_0055d3b3(c); return true;
    case 0x55d3ba: fn_0055d3ba(c); return true;
    case 0x55d3c6: fn_0055d3c6(c); return true;
    case 0x55d3cb: fn_0055d3cb(c); return true;
    case 0x55d3d2: fn_0055d3d2(c); return true;
    case 0x55d3e2: fn_0055d3e2(c); return true;
    case 0x55d3e7: fn_0055d3e7(c); return true;
    case 0x55d3e9: fn_0055d3e9(c); return true;
    case 0x55d3fb: fn_0055d3fb(c); return true;
    case 0x55d40e: fn_0055d40e(c); return true;
    case 0x55d415: fn_0055d415(c); return true;
    case 0x55d41d: fn_0055d41d(c); return true;
    case 0x55d440: fn_0055d440(c); return true;
    case 0x55d450: fn_0055d450(c); return true;
    case 0x55d468: fn_0055d468(c); return true;
    case 0x55d46f: fn_0055d46f(c); return true;
    case 0x55d47f: fn_0055d47f(c); return true;
    case 0x55d488: fn_0055d488(c); return true;
    case 0x55d491: fn_0055d491(c); return true;
    case 0x55d498: fn_0055d498(c); return true;
    case 0x55d4c0: fn_0055d4c0(c); return true;
    case 0x55d4d0: fn_0055d4d0(c); return true;
    case 0x55d4e0: fn_0055d4e0(c); return true;
    case 0x55d4eb: fn_0055d4eb(c); return true;
    case 0x55d4f5: fn_0055d4f5(c); return true;
    case 0x55d4fc: fn_0055d4fc(c); return true;
    case 0x55d507: fn_0055d507(c); return true;
    case 0x55d50e: fn_0055d50e(c); return true;
    case 0x55d530: fn_0055d530(c); return true;
    case 0x55d536: fn_0055d536(c); return true;
    case 0x55d53a: fn_0055d53a(c); return true;
    case 0x55d53e: fn_0055d53e(c); return true;
    case 0x55d550: fn_0055d550(c); return true;
    case 0x55d556: fn_0055d556(c); return true;
    case 0x55d55a: fn_0055d55a(c); return true;
    case 0x55d561: fn_0055d561(c); return true;
    case 0x55d570: fn_0055d570(c); return true;
    case 0x55d575: fn_0055d575(c); return true;
    case 0x55d579: fn_0055d579(c); return true;
    case 0x55d580: fn_0055d580(c); return true;
    case 0x55d585: fn_0055d585(c); return true;
    case 0x55d58c: fn_0055d58c(c); return true;
    case 0x55d590: fn_0055d590(c); return true;
    case 0x55d595: fn_0055d595(c); return true;
    case 0x55d599: fn_0055d599(c); return true;
    case 0x55d5a0: fn_0055d5a0(c); return true;
    case 0x55d5a5: fn_0055d5a5(c); return true;
    case 0x55d5ac: fn_0055d5ac(c); return true;
    case 0x55d5b0: fn_0055d5b0(c); return true;
    case 0x55d5b5: fn_0055d5b5(c); return true;
    case 0x55d5b9: fn_0055d5b9(c); return true;
    case 0x55d5c0: fn_0055d5c0(c); return true;
    case 0x55d5c5: fn_0055d5c5(c); return true;
    case 0x55d5c9: fn_0055d5c9(c); return true;
    case 0x55d5d0: fn_0055d5d0(c); return true;
    case 0x55d5e0: fn_0055d5e0(c); return true;
    case 0x55d5e8: fn_0055d5e8(c); return true;
    case 0x55d5f1: fn_0055d5f1(c); return true;
    case 0x55d5fc: fn_0055d5fc(c); return true;
    case 0x55d60a: fn_0055d60a(c); return true;
    case 0x55d611: fn_0055d611(c); return true;
    case 0x55d618: fn_0055d618(c); return true;
    case 0x55d620: fn_0055d620(c); return true;
    case 0x55d625: fn_0055d625(c); return true;
    case 0x55d62a: fn_0055d62a(c); return true;
    case 0x55d62c: fn_0055d62c(c); return true;
    case 0x55d635: fn_0055d635(c); return true;
    case 0x55d63d: fn_0055d63d(c); return true;
    case 0x55d642: fn_0055d642(c); return true;
    case 0x55d647: fn_0055d647(c); return true;
    case 0x55d649: fn_0055d649(c); return true;
    case 0x55d64e: fn_0055d64e(c); return true;
    case 0x55d656: fn_0055d656(c); return true;
    case 0x55d65d: fn_0055d65d(c); return true;
    case 0x55d665: fn_0055d665(c); return true;
    case 0x55d66a: fn_0055d66a(c); return true;
    case 0x55d66f: fn_0055d66f(c); return true;
    case 0x55d671: fn_0055d671(c); return true;
    case 0x55d676: fn_0055d676(c); return true;
    case 0x55d67e: fn_0055d67e(c); return true;
    case 0x55d685: fn_0055d685(c); return true;
    case 0x55d68d: fn_0055d68d(c); return true;
    case 0x55d692: fn_0055d692(c); return true;
    case 0x55d697: fn_0055d697(c); return true;
    case 0x55d699: fn_0055d699(c); return true;
    case 0x55d69e: fn_0055d69e(c); return true;
    case 0x55d6a6: fn_0055d6a6(c); return true;
    case 0x55d6ad: fn_0055d6ad(c); return true;
    case 0x55d6b5: fn_0055d6b5(c); return true;
    case 0x55d6e0: fn_0055d6e0(c); return true;
    case 0x55d6ec: fn_0055d6ec(c); return true;
    case 0x55d6f3: fn_0055d6f3(c); return true;
    case 0x55d6fc: fn_0055d6fc(c); return true;
    case 0x55d704: fn_0055d704(c); return true;
    case 0x55d709: fn_0055d709(c); return true;
    case 0x55d70e: fn_0055d70e(c); return true;
    case 0x55d713: fn_0055d713(c); return true;
    case 0x55d715: fn_0055d715(c); return true;
    case 0x55d71a: fn_0055d71a(c); return true;
    case 0x55d71f: fn_0055d71f(c); return true;
    case 0x55d724: fn_0055d724(c); return true;
    case 0x55d726: fn_0055d726(c); return true;
    case 0x55d72a: fn_0055d72a(c); return true;
    case 0x55d72e: fn_0055d72e(c); return true;
    case 0x55d733: fn_0055d733(c); return true;
    case 0x55d735: fn_0055d735(c); return true;
    case 0x55d739: fn_0055d739(c); return true;
    case 0x55d73e: fn_0055d73e(c); return true;
    case 0x55d740: fn_0055d740(c); return true;
    case 0x55d744: fn_0055d744(c); return true;
    case 0x55d749: fn_0055d749(c); return true;
    case 0x55d74e: fn_0055d74e(c); return true;
    case 0x55d750: fn_0055d750(c); return true;
    case 0x55d755: fn_0055d755(c); return true;
    case 0x55d75a: fn_0055d75a(c); return true;
    case 0x55d75c: fn_0055d75c(c); return true;
    case 0x55d760: fn_0055d760(c); return true;
    case 0x55d765: fn_0055d765(c); return true;
    case 0x55d76a: fn_0055d76a(c); return true;
    case 0x55d76c: fn_0055d76c(c); return true;
    case 0x55d771: fn_0055d771(c); return true;
    case 0x55d776: fn_0055d776(c); return true;
    case 0x55d778: fn_0055d778(c); return true;
    case 0x55d77c: fn_0055d77c(c); return true;
    case 0x55d781: fn_0055d781(c); return true;
    case 0x55d786: fn_0055d786(c); return true;
    case 0x55d788: fn_0055d788(c); return true;
    case 0x55d78d: fn_0055d78d(c); return true;
    case 0x55d79b: fn_0055d79b(c); return true;
    case 0x55d7b0: fn_0055d7b0(c); return true;
    case 0x55d7cc: fn_0055d7cc(c); return true;
    case 0x55d7d0: fn_0055d7d0(c); return true;
    case 0x55d7d3: fn_0055d7d3(c); return true;
    case 0x55d7d7: fn_0055d7d7(c); return true;
    case 0x55d7db: fn_0055d7db(c); return true;
    case 0x55d7df: fn_0055d7df(c); return true;
    case 0x55d7e4: fn_0055d7e4(c); return true;
    case 0x55d7e6: fn_0055d7e6(c); return true;
    case 0x55d7fb: fn_0055d7fb(c); return true;
    case 0x55d800: fn_0055d800(c); return true;
    case 0x55d80d: fn_0055d80d(c); return true;
    case 0x55d822: fn_0055d822(c); return true;
    case 0x55d82d: fn_0055d82d(c); return true;
    case 0x55d83c: fn_0055d83c(c); return true;
    case 0x55d83f: fn_0055d83f(c); return true;
    case 0x55d848: fn_0055d848(c); return true;
    case 0x55d852: fn_0055d852(c); return true;
    case 0x55d859: fn_0055d859(c); return true;
    case 0x55d862: fn_0055d862(c); return true;
    case 0x55d86b: fn_0055d86b(c); return true;
    case 0x55d872: fn_0055d872(c); return true;
    case 0x55d876: fn_0055d876(c); return true;
    case 0x55d880: fn_0055d880(c); return true;
    case 0x55d890: fn_0055d890(c); return true;
    case 0x55d89c: fn_0055d89c(c); return true;
    case 0x55d8af: fn_0055d8af(c); return true;
    case 0x55d8bb: fn_0055d8bb(c); return true;
    case 0x55d8d3: fn_0055d8d3(c); return true;
    case 0x55d8dc: fn_0055d8dc(c); return true;
    case 0x55d8e3: fn_0055d8e3(c); return true;
    case 0x55d8ec: fn_0055d8ec(c); return true;
    case 0x55d8f5: fn_0055d8f5(c); return true;
    case 0x55d8fc: fn_0055d8fc(c); return true;
    case 0x55d900: fn_0055d900(c); return true;
    case 0x55d90a: fn_0055d90a(c); return true;
    case 0x55d91a: fn_0055d91a(c); return true;
    case 0x55d926: fn_0055d926(c); return true;
    case 0x55d939: fn_0055d939(c); return true;
    case 0x55d942: fn_0055d942(c); return true;
    case 0x55d95a: fn_0055d95a(c); return true;
    case 0x55d963: fn_0055d963(c); return true;
    case 0x55d96a: fn_0055d96a(c); return true;
    case 0x55d96f: fn_0055d96f(c); return true;
    case 0x55d978: fn_0055d978(c); return true;
    case 0x55d97f: fn_0055d97f(c); return true;
    case 0x55d983: fn_0055d983(c); return true;
    case 0x55d98d: fn_0055d98d(c); return true;
    case 0x55d99a: fn_0055d99a(c); return true;
    case 0x55d9a8: fn_0055d9a8(c); return true;
    case 0x55d9ad: fn_0055d9ad(c); return true;
    case 0x55d9b4: fn_0055d9b4(c); return true;
    case 0x55d9b6: fn_0055d9b6(c); return true;
    case 0x55d9bd: fn_0055d9bd(c); return true;
    case 0x55d9be: fn_0055d9be(c); return true;
    case 0x55d9d0: fn_0055d9d0(c); return true;
    case 0x55d9e0: fn_0055d9e0(c); return true;
    case 0x55d9eb: fn_0055d9eb(c); return true;
    case 0x55d9f0: fn_0055d9f0(c); return true;
    case 0x55d9f4: fn_0055d9f4(c); return true;
    case 0x55d9f9: fn_0055d9f9(c); return true;
    case 0x55da00: fn_0055da00(c); return true;
    case 0x55da12: fn_0055da12(c); return true;
    case 0x55da23: fn_0055da23(c); return true;
    case 0x55da29: fn_0055da29(c); return true;
    case 0x55da2d: fn_0055da2d(c); return true;
    case 0x55da31: fn_0055da31(c); return true;
    case 0x55da42: fn_0055da42(c); return true;
    case 0x55da45: fn_0055da45(c); return true;
    case 0x55da54: fn_0055da54(c); return true;
    case 0x55da5b: fn_0055da5b(c); return true;
    case 0x55da6d: fn_0055da6d(c); return true;
    case 0x55da70: fn_0055da70(c); return true;
    case 0x55da82: fn_0055da82(c); return true;
    case 0x55da93: fn_0055da93(c); return true;
    case 0x55da99: fn_0055da99(c); return true;
    case 0x55da9d: fn_0055da9d(c); return true;
    case 0x55daa1: fn_0055daa1(c); return true;
    case 0x55dab2: fn_0055dab2(c); return true;
    case 0x55dab5: fn_0055dab5(c); return true;
    case 0x55dac7: fn_0055dac7(c); return true;
    case 0x55dace: fn_0055dace(c); return true;
    case 0x55dae0: fn_0055dae0(c); return true;
    case 0x55dae9: fn_0055dae9(c); return true;
    case 0x55daed: fn_0055daed(c); return true;
    case 0x55daf6: fn_0055daf6(c); return true;
    case 0x55dafc: fn_0055dafc(c); return true;
    case 0x55db00: fn_0055db00(c); return true;
    case 0x55db20: fn_0055db20(c); return true;
    case 0x55db50: fn_0055db50(c); return true;
    case 0x55db58: fn_0055db58(c); return true;
    case 0x55db74: fn_0055db74(c); return true;
    case 0x55db80: fn_0055db80(c); return true;
    case 0x55db88: fn_0055db88(c); return true;
    case 0x55db8d: fn_0055db8d(c); return true;
    case 0x55db95: fn_0055db95(c); return true;
    case 0x55db9a: fn_0055db9a(c); return true;
    case 0x55dba0: fn_0055dba0(c); return true;
    case 0x55dba8: fn_0055dba8(c); return true;
    case 0x55dbb0: fn_0055dbb0(c); return true;
    case 0x55dbc0: fn_0055dbc0(c); return true;
    case 0x55dbcd: fn_0055dbcd(c); return true;
    case 0x55dbe0: fn_0055dbe0(c); return true;
    case 0x55dbf0: fn_0055dbf0(c); return true;
    case 0x55dc00: fn_0055dc00(c); return true;
    case 0x55dc05: fn_0055dc05(c); return true;
    case 0x55dc09: fn_0055dc09(c); return true;
    case 0x55dc10: fn_0055dc10(c); return true;
    case 0x55dc15: fn_0055dc15(c); return true;
    case 0x55dc19: fn_0055dc19(c); return true;
    case 0x55dc20: fn_0055dc20(c); return true;
    case 0x55dc25: fn_0055dc25(c); return true;
    case 0x55dc29: fn_0055dc29(c); return true;
    case 0x55dc30: fn_0055dc30(c); return true;
    case 0x55dc3b: fn_0055dc3b(c); return true;
    case 0x55dc46: fn_0055dc46(c); return true;
    case 0x55dc49: fn_0055dc49(c); return true;
    case 0x55dc4c: fn_0055dc4c(c); return true;
    case 0x55dc4f: fn_0055dc4f(c); return true;
    case 0x55dc60: fn_0055dc60(c); return true;
    case 0x55dc65: fn_0055dc65(c); return true;
    case 0x55dc6c: fn_0055dc6c(c); return true;
    case 0x55dc70: fn_0055dc70(c); return true;
    case 0x55dc75: fn_0055dc75(c); return true;
    case 0x55dc7c: fn_0055dc7c(c); return true;
    case 0x55dc80: fn_0055dc80(c); return true;
    case 0x55dc85: fn_0055dc85(c); return true;
    case 0x55dc8c: fn_0055dc8c(c); return true;
    case 0x55dc90: fn_0055dc90(c); return true;
    case 0x55dc99: fn_0055dc99(c); return true;
    case 0x55dca3: fn_0055dca3(c); return true;
    case 0x55dcad: fn_0055dcad(c); return true;
    case 0x55dcb0: fn_0055dcb0(c); return true;
    case 0x55dcb3: fn_0055dcb3(c); return true;
    case 0x55dcba: fn_0055dcba(c); return true;
    case 0x55dcbf: fn_0055dcbf(c); return true;
    case 0x55dcc4: fn_0055dcc4(c); return true;
    case 0x55dcc6: fn_0055dcc6(c); return true;
    case 0x55dccc: fn_0055dccc(c); return true;
    case 0x55dccf: fn_0055dccf(c); return true;
    case 0x55dcd4: fn_0055dcd4(c); return true;
    case 0x55dcd9: fn_0055dcd9(c); return true;
    case 0x55dcdb: fn_0055dcdb(c); return true;
    case 0x55dce0: fn_0055dce0(c); return true;
    case 0x55dce3: fn_0055dce3(c); return true;
    case 0x55dce8: fn_0055dce8(c); return true;
    case 0x55dced: fn_0055dced(c); return true;
    case 0x55dcef: fn_0055dcef(c); return true;
    case 0x55dcf4: fn_0055dcf4(c); return true;
    case 0x55dcf7: fn_0055dcf7(c); return true;
    case 0x55dcfd: fn_0055dcfd(c); return true;
    case 0x55dd10: fn_0055dd10(c); return true;
    case 0x55dd1c: fn_0055dd1c(c); return true;
    case 0x55dd23: fn_0055dd23(c); return true;
    case 0x55dd2c: fn_0055dd2c(c); return true;
    case 0x55dd34: fn_0055dd34(c); return true;
    case 0x55dd38: fn_0055dd38(c); return true;
    case 0x55dd3d: fn_0055dd3d(c); return true;
    case 0x55dd3f: fn_0055dd3f(c); return true;
    case 0x55dd43: fn_0055dd43(c); return true;
    case 0x55dd48: fn_0055dd48(c); return true;
    case 0x55dd4a: fn_0055dd4a(c); return true;
    case 0x55dd4e: fn_0055dd4e(c); return true;
    case 0x55dd53: fn_0055dd53(c); return true;
    case 0x55dd58: fn_0055dd58(c); return true;
    case 0x55dd5a: fn_0055dd5a(c); return true;
    case 0x55dd5f: fn_0055dd5f(c); return true;
    case 0x55dd64: fn_0055dd64(c); return true;
    case 0x55dd66: fn_0055dd66(c); return true;
    case 0x55dd6a: fn_0055dd6a(c); return true;
    case 0x55dd6f: fn_0055dd6f(c); return true;
    case 0x55dd74: fn_0055dd74(c); return true;
    case 0x55dd76: fn_0055dd76(c); return true;
    case 0x55dd7b: fn_0055dd7b(c); return true;
    case 0x55dd80: fn_0055dd80(c); return true;
    case 0x55dd82: fn_0055dd82(c); return true;
    case 0x55dd86: fn_0055dd86(c); return true;
    case 0x55dda0: fn_0055dda0(c); return true;
    case 0x55ddc0: fn_0055ddc0(c); return true;
    case 0x55ddc4: fn_0055ddc4(c); return true;
    case 0x55dddc: fn_0055dddc(c); return true;
    case 0x55dde0: fn_0055dde0(c); return true;
    case 0x55dde7: fn_0055dde7(c); return true;
    case 0x55ddee: fn_0055ddee(c); return true;
    case 0x55ddff: fn_0055ddff(c); return true;
    case 0x55de10: fn_0055de10(c); return true;
    case 0x55de29: fn_0055de29(c); return true;
    case 0x55de34: fn_0055de34(c); return true;
    case 0x55de43: fn_0055de43(c); return true;
    case 0x55de4a: fn_0055de4a(c); return true;
    case 0x55de54: fn_0055de54(c); return true;
    case 0x55de62: fn_0055de62(c); return true;
    case 0x55de66: fn_0055de66(c); return true;
    case 0x55de6d: fn_0055de6d(c); return true;
    case 0x55de71: fn_0055de71(c); return true;
    case 0x55de7b: fn_0055de7b(c); return true;
    case 0x55de8b: fn_0055de8b(c); return true;
    case 0x55de94: fn_0055de94(c); return true;
    case 0x55dea7: fn_0055dea7(c); return true;
    case 0x55deb0: fn_0055deb0(c); return true;
    case 0x55debf: fn_0055debf(c); return true;
    case 0x55dec8: fn_0055dec8(c); return true;
    case 0x55dee0: fn_0055dee0(c); return true;
    case 0x55dee9: fn_0055dee9(c); return true;
    case 0x55def3: fn_0055def3(c); return true;
    case 0x55def7: fn_0055def7(c); return true;
    case 0x55defe: fn_0055defe(c); return true;
    case 0x55df02: fn_0055df02(c); return true;
    case 0x55df0c: fn_0055df0c(c); return true;
    case 0x55df1c: fn_0055df1c(c); return true;
    case 0x55df25: fn_0055df25(c); return true;
    case 0x55df38: fn_0055df38(c); return true;
    case 0x55df41: fn_0055df41(c); return true;
    case 0x55df50: fn_0055df50(c); return true;
    case 0x55df53: fn_0055df53(c); return true;
    case 0x55df60: fn_0055df60(c); return true;
    case 0x55df6c: fn_0055df6c(c); return true;
    case 0x55df71: fn_0055df71(c); return true;
    case 0x55df76: fn_0055df76(c); return true;
    case 0x55df80: fn_0055df80(c); return true;
    case 0x55df92: fn_0055df92(c); return true;
    case 0x55dfa3: fn_0055dfa3(c); return true;
    case 0x55dfa9: fn_0055dfa9(c); return true;
    case 0x55dfad: fn_0055dfad(c); return true;
    case 0x55dfbe: fn_0055dfbe(c); return true;
    case 0x55dfc1: fn_0055dfc1(c); return true;
    case 0x55dfd0: fn_0055dfd0(c); return true;
    case 0x55dfd7: fn_0055dfd7(c); return true;
    case 0x55dfe9: fn_0055dfe9(c); return true;
    case 0x55dff0: fn_0055dff0(c); return true;
    case 0x55e002: fn_0055e002(c); return true;
    case 0x55e013: fn_0055e013(c); return true;
    case 0x55e019: fn_0055e019(c); return true;
    case 0x55e01d: fn_0055e01d(c); return true;
    case 0x55e02e: fn_0055e02e(c); return true;
    case 0x55e031: fn_0055e031(c); return true;
    case 0x55e043: fn_0055e043(c); return true;
    case 0x55e04a: fn_0055e04a(c); return true;
    case 0x55e050: fn_0055e050(c); return true;
    case 0x55e058: fn_0055e058(c); return true;
    case 0x55e061: fn_0055e061(c); return true;
    case 0x55e067: fn_0055e067(c); return true;
    case 0x55e070: fn_0055e070(c); return true;
    case 0x55e081: fn_0055e081(c); return true;
    case 0x55e08c: fn_0055e08c(c); return true;
    case 0x55e08f: fn_0055e08f(c); return true;
    case 0x55e092: fn_0055e092(c); return true;
    case 0x55e095: fn_0055e095(c); return true;
    case 0x55e0a3: fn_0055e0a3(c); return true;
    case 0x55e0a8: fn_0055e0a8(c); return true;
    case 0x55e0b1: fn_0055e0b1(c); return true;
    case 0x55e0b7: fn_0055e0b7(c); return true;
    case 0x55e0c0: fn_0055e0c0(c); return true;
    case 0x55e0cc: fn_0055e0cc(c); return true;
    case 0x55e0cf: fn_0055e0cf(c); return true;
    case 0x55e0d7: fn_0055e0d7(c); return true;
    case 0x55e0dd: fn_0055e0dd(c); return true;
    case 0x55e0e5: fn_0055e0e5(c); return true;
    case 0x55e0eb: fn_0055e0eb(c); return true;
    case 0x55e100: fn_0055e100(c); return true;
    case 0x55e108: fn_0055e108(c); return true;
    case 0x55e10d: fn_0055e10d(c); return true;
    case 0x55e118: fn_0055e118(c); return true;
    case 0x55e11b: fn_0055e11b(c); return true;
    case 0x55e120: fn_0055e120(c); return true;
    case 0x55e129: fn_0055e129(c); return true;
    case 0x55e130: fn_0055e130(c); return true;
    case 0x55e133: fn_0055e133(c); return true;
    case 0x55e139: fn_0055e139(c); return true;
    case 0x55e13f: fn_0055e13f(c); return true;
    case 0x55e145: fn_0055e145(c); return true;
    case 0x55e14b: fn_0055e14b(c); return true;
    case 0x55e170: fn_0055e170(c); return true;
    case 0x55e179: fn_0055e179(c); return true;
    case 0x55e180: fn_0055e180(c); return true;
    case 0x55e191: fn_0055e191(c); return true;
    case 0x55e194: fn_0055e194(c); return true;
    case 0x55e1a5: fn_0055e1a5(c); return true;
    case 0x55e1a8: fn_0055e1a8(c); return true;
    case 0x55e1b7: fn_0055e1b7(c); return true;
    case 0x55e1ba: fn_0055e1ba(c); return true;
    case 0x55e1c9: fn_0055e1c9(c); return true;
    case 0x55e1cc: fn_0055e1cc(c); return true;
    case 0x55e1db: fn_0055e1db(c); return true;
    case 0x55e1de: fn_0055e1de(c); return true;
    case 0x55e1ed: fn_0055e1ed(c); return true;
    case 0x55e210: fn_0055e210(c); return true;
    case 0x55e217: fn_0055e217(c); return true;
    case 0x55e21e: fn_0055e21e(c); return true;
    case 0x55e223: fn_0055e223(c); return true;
    case 0x55e22a: fn_0055e22a(c); return true;
    case 0x55e231: fn_0055e231(c); return true;
    case 0x55e240: fn_0055e240(c); return true;
    case 0x55e247: fn_0055e247(c); return true;
    case 0x55e250: fn_0055e250(c); return true;
    case 0x55e257: fn_0055e257(c); return true;
    case 0x55e25c: fn_0055e25c(c); return true;
    case 0x55e264: fn_0055e264(c); return true;
    case 0x55e26b: fn_0055e26b(c); return true;
    case 0x55e26c: fn_0055e26c(c); return true;
    case 0x55e270: fn_0055e270(c); return true;
    case 0x55e27c: fn_0055e27c(c); return true;
    case 0x55e280: fn_0055e280(c); return true;
    case 0x55e287: fn_0055e287(c); return true;
    case 0x55e28c: fn_0055e28c(c); return true;
    case 0x55e290: fn_0055e290(c); return true;
    case 0x55e297: fn_0055e297(c); return true;
    case 0x55e29c: fn_0055e29c(c); return true;
    case 0x55e2a6: fn_0055e2a6(c); return true;
    case 0x55e2aa: fn_0055e2aa(c); return true;
    case 0x55e2b4: fn_0055e2b4(c); return true;
    case 0x55e2b8: fn_0055e2b8(c); return true;
    case 0x55e2bf: fn_0055e2bf(c); return true;
    case 0x55e2c4: fn_0055e2c4(c); return true;
    case 0x55e2cb: fn_0055e2cb(c); return true;
    case 0x55e2e0: fn_0055e2e0(c); return true;
    case 0x55e312: fn_0055e312(c); return true;
    case 0x55e319: fn_0055e319(c); return true;
    case 0x55e31d: fn_0055e31d(c); return true;
    case 0x55e31f: fn_0055e31f(c); return true;
    case 0x55e327: fn_0055e327(c); return true;
    case 0x55e32e: fn_0055e32e(c); return true;
    case 0x55e337: fn_0055e337(c); return true;
    case 0x55e34a: fn_0055e34a(c); return true;
    case 0x55e360: fn_0055e360(c); return true;
    case 0x55e365: fn_0055e365(c); return true;
    case 0x55e36f: fn_0055e36f(c); return true;
    case 0x55e378: fn_0055e378(c); return true;
    case 0x55e37d: fn_0055e37d(c); return true;
    case 0x55e389: fn_0055e389(c); return true;
    case 0x55e390: fn_0055e390(c); return true;
    case 0x55e398: fn_0055e398(c); return true;
    case 0x55e3a0: fn_0055e3a0(c); return true;
    case 0x55e3ad: fn_0055e3ad(c); return true;
    case 0x55e3b8: fn_0055e3b8(c); return true;
    case 0x55e3c0: fn_0055e3c0(c); return true;
    case 0x55e3c4: fn_0055e3c4(c); return true;
    case 0x55e3cb: fn_0055e3cb(c); return true;
    case 0x55e3d0: fn_0055e3d0(c); return true;
    case 0x55e3d7: fn_0055e3d7(c); return true;
    case 0x55e3df: fn_0055e3df(c); return true;
    case 0x55e3ef: fn_0055e3ef(c); return true;
    case 0x55e3f7: fn_0055e3f7(c); return true;
    case 0x55e3ff: fn_0055e3ff(c); return true;
    case 0x55e419: fn_0055e419(c); return true;
    case 0x55e421: fn_0055e421(c); return true;
    case 0x55e42b: fn_0055e42b(c); return true;
    case 0x55e430: fn_0055e430(c); return true;
    case 0x55e44c: fn_0055e44c(c); return true;
    case 0x55e454: fn_0055e454(c); return true;
    case 0x55e45e: fn_0055e45e(c); return true;
    case 0x55e462: fn_0055e462(c); return true;
    case 0x55e474: fn_0055e474(c); return true;
    case 0x55e482: fn_0055e482(c); return true;
    case 0x55e486: fn_0055e486(c); return true;
    case 0x55e48c: fn_0055e48c(c); return true;
    case 0x55e495: fn_0055e495(c); return true;
    case 0x55e499: fn_0055e499(c); return true;
    case 0x55e49e: fn_0055e49e(c); return true;
    case 0x55e4a7: fn_0055e4a7(c); return true;
    case 0x55e4b4: fn_0055e4b4(c); return true;
    case 0x55e4b8: fn_0055e4b8(c); return true;
    case 0x55e4c2: fn_0055e4c2(c); return true;
    case 0x55e4cf: fn_0055e4cf(c); return true;
    case 0x55e4d7: fn_0055e4d7(c); return true;
    case 0x55e4e3: fn_0055e4e3(c); return true;
    case 0x55e4ed: fn_0055e4ed(c); return true;
    case 0x55e4fa: fn_0055e4fa(c); return true;
    case 0x55e502: fn_0055e502(c); return true;
    case 0x55e50b: fn_0055e50b(c); return true;
    case 0x55e50f: fn_0055e50f(c); return true;
    case 0x55e517: fn_0055e517(c); return true;
    case 0x55e51e: fn_0055e51e(c); return true;
    case 0x55e530: fn_0055e530(c); return true;
    case 0x55e537: fn_0055e537(c); return true;
    case 0x55e538: fn_0055e538(c); return true;
    case 0x55e53f: fn_0055e53f(c); return true;
    case 0x55e544: fn_0055e544(c); return true;
    case 0x55e54a: fn_0055e54a(c); return true;
    case 0x55e551: fn_0055e551(c); return true;
    case 0x55e557: fn_0055e557(c); return true;
    case 0x55e55a: fn_0055e55a(c); return true;
    case 0x55e561: fn_0055e561(c); return true;
    case 0x55e571: fn_0055e571(c); return true;
    case 0x55e576: fn_0055e576(c); return true;
    case 0x55e57e: fn_0055e57e(c); return true;
    case 0x55e57f: fn_0055e57f(c); return true;
    case 0x55e590: fn_0055e590(c); return true;
    case 0x55e5a0: fn_0055e5a0(c); return true;
    case 0x55e5c4: fn_0055e5c4(c); return true;
    case 0x55e5cb: fn_0055e5cb(c); return true;
    case 0x55e5d2: fn_0055e5d2(c); return true;
    case 0x55e5d9: fn_0055e5d9(c); return true;
    case 0x55e5e0: fn_0055e5e0(c); return true;
    case 0x55e5e7: fn_0055e5e7(c); return true;
    case 0x55e5f6: fn_0055e5f6(c); return true;
    case 0x55e5fd: fn_0055e5fd(c); return true;
    case 0x55e5ff: fn_0055e5ff(c); return true;
    case 0x55e60f: fn_0055e60f(c); return true;
    case 0x55e617: fn_0055e617(c); return true;
    case 0x55e630: fn_0055e630(c); return true;
    case 0x55e650: fn_0055e650(c); return true;
    case 0x55e664: fn_0055e664(c); return true;
    case 0x55e665: fn_0055e665(c); return true;
    case 0x55e66a: fn_0055e66a(c); return true;
    case 0x55e673: fn_0055e673(c); return true;
    case 0x55e67a: fn_0055e67a(c); return true;
    case 0x55e689: fn_0055e689(c); return true;
    case 0x55e690: fn_0055e690(c); return true;
    case 0x55e694: fn_0055e694(c); return true;
    case 0x55e696: fn_0055e696(c); return true;
    case 0x55e6a9: fn_0055e6a9(c); return true;
    case 0x55e6ad: fn_0055e6ad(c); return true;
    case 0x55e6bd: fn_0055e6bd(c); return true;
    case 0x55e6c0: fn_0055e6c0(c); return true;
    case 0x55e6cc: fn_0055e6cc(c); return true;
    case 0x55e6d0: fn_0055e6d0(c); return true;
    case 0x55e6d7: fn_0055e6d7(c); return true;
    case 0x55e6de: fn_0055e6de(c); return true;
    case 0x55e6e8: fn_0055e6e8(c); return true;
    case 0x55e6ef: fn_0055e6ef(c); return true;
    case 0x55e6f1: fn_0055e6f1(c); return true;
    case 0x55e6fc: fn_0055e6fc(c); return true;
    case 0x55e700: fn_0055e700(c); return true;
    case 0x55e70b: fn_0055e70b(c); return true;
    case 0x55e70c: fn_0055e70c(c); return true;
    case 0x55e720: fn_0055e720(c); return true;
    case 0x55e736: fn_0055e736(c); return true;
    case 0x55e740: fn_0055e740(c); return true;
    case 0x55e770: fn_0055e770(c); return true;
    case 0x55e790: fn_0055e790(c); return true;
    case 0x55e7c0: fn_0055e7c0(c); return true;
    case 0x55e7c4: fn_0055e7c4(c); return true;
    case 0x55e7cb: fn_0055e7cb(c); return true;
    case 0x55e7d6: fn_0055e7d6(c); return true;
    case 0x55e7dd: fn_0055e7dd(c); return true;
    case 0x55e7df: fn_0055e7df(c); return true;
    case 0x55e7f7: fn_0055e7f7(c); return true;
    case 0x55e801: fn_0055e801(c); return true;
    case 0x55e805: fn_0055e805(c); return true;
    case 0x55e812: fn_0055e812(c); return true;
    case 0x55e819: fn_0055e819(c); return true;
    case 0x55e820: fn_0055e820(c); return true;
    case 0x55e827: fn_0055e827(c); return true;
    case 0x55e830: fn_0055e830(c); return true;
    case 0x55e837: fn_0055e837(c); return true;
    case 0x55e850: fn_0055e850(c); return true;
    case 0x55e857: fn_0055e857(c); return true;
    case 0x55e85e: fn_0055e85e(c); return true;
    case 0x55e868: fn_0055e868(c); return true;
    case 0x55e86d: fn_0055e86d(c); return true;
    case 0x55e87e: fn_0055e87e(c); return true;
    case 0x55e880: fn_0055e880(c); return true;
    case 0x55e890: fn_0055e890(c); return true;
    case 0x55e8cd: fn_0055e8cd(c); return true;
    case 0x55e8d8: fn_0055e8d8(c); return true;
    case 0x55e8e3: fn_0055e8e3(c); return true;
    case 0x55e8ea: fn_0055e8ea(c); return true;
    case 0x55e8f2: fn_0055e8f2(c); return true;
    case 0x55e8f9: fn_0055e8f9(c); return true;
    case 0x55e8fe: fn_0055e8fe(c); return true;
    case 0x55e903: fn_0055e903(c); return true;
    case 0x55e90a: fn_0055e90a(c); return true;
    case 0x55e911: fn_0055e911(c); return true;
    case 0x55e922: fn_0055e922(c); return true;
    case 0x55e930: fn_0055e930(c); return true;
    case 0x55e93c: fn_0055e93c(c); return true;
    case 0x55e943: fn_0055e943(c); return true;
    case 0x55e94a: fn_0055e94a(c); return true;
    case 0x55e951: fn_0055e951(c); return true;
    case 0x55e958: fn_0055e958(c); return true;
    case 0x55e960: fn_0055e960(c); return true;
    case 0x55e972: fn_0055e972(c); return true;
    case 0x55e976: fn_0055e976(c); return true;
    case 0x55e980: fn_0055e980(c); return true;
    case 0x55e98d: fn_0055e98d(c); return true;
    case 0x55e994: fn_0055e994(c); return true;
    case 0x55e99c: fn_0055e99c(c); return true;
    case 0x55e9a4: fn_0055e9a4(c); return true;
    case 0x55e9ab: fn_0055e9ab(c); return true;
    case 0x55e9b0: fn_0055e9b0(c); return true;
    case 0x55e9b8: fn_0055e9b8(c); return true;
    case 0x55e9c4: fn_0055e9c4(c); return true;
    case 0x55e9e3: fn_0055e9e3(c); return true;
    case 0x55e9ea: fn_0055e9ea(c); return true;
    case 0x55e9f4: fn_0055e9f4(c); return true;
    case 0x55ea02: fn_0055ea02(c); return true;
    case 0x55ea0e: fn_0055ea0e(c); return true;
    case 0x55ea18: fn_0055ea18(c); return true;
    case 0x55ea24: fn_0055ea24(c); return true;
    case 0x55ea32: fn_0055ea32(c); return true;
    case 0x55ea3e: fn_0055ea3e(c); return true;
    case 0x55ea48: fn_0055ea48(c); return true;
    case 0x55ea4f: fn_0055ea4f(c); return true;
    case 0x55ea5c: fn_0055ea5c(c); return true;
    case 0x55ea63: fn_0055ea63(c); return true;
    case 0x55ebb0: fn_0055ebb0(c); return true;
    case 0x55ebcf: fn_0055ebcf(c); return true;
    case 0x55ebe0: fn_0055ebe0(c); return true;
    case 0x55ec28: fn_0055ec28(c); return true;
    case 0x55ec42: fn_0055ec42(c); return true;
    case 0x55ec4d: fn_0055ec4d(c); return true;
    case 0x55ec5f: fn_0055ec5f(c); return true;
    case 0x55ec67: fn_0055ec67(c); return true;
    case 0x55ec74: fn_0055ec74(c); return true;
    case 0x55ec9a: fn_0055ec9a(c); return true;
    case 0x55ecbe: fn_0055ecbe(c); return true;
    case 0x55ecd0: fn_0055ecd0(c); return true;
    case 0x55ece6: fn_0055ece6(c); return true;
    case 0x55ecfb: fn_0055ecfb(c); return true;
    case 0x55ed04: fn_0055ed04(c); return true;
    case 0x55ed1f: fn_0055ed1f(c); return true;
    case 0x55ed30: fn_0055ed30(c); return true;
    case 0x55ed33: fn_0055ed33(c); return true;
    case 0x55ed3c: fn_0055ed3c(c); return true;
    case 0x55ed5e: fn_0055ed5e(c); return true;
    case 0x55ed61: fn_0055ed61(c); return true;
    case 0x55ed6a: fn_0055ed6a(c); return true;
    case 0x55ed75: fn_0055ed75(c); return true;
    case 0x55ed82: fn_0055ed82(c); return true;
    case 0x55ed8d: fn_0055ed8d(c); return true;
    case 0x55eda6: fn_0055eda6(c); return true;
    case 0x55edaf: fn_0055edaf(c); return true;
    case 0x55edbd: fn_0055edbd(c); return true;
    case 0x55edc8: fn_0055edc8(c); return true;
    case 0x55edda: fn_0055edda(c); return true;
    case 0x55ede2: fn_0055ede2(c); return true;
    case 0x55edef: fn_0055edef(c); return true;
    case 0x55ee17: fn_0055ee17(c); return true;
    case 0x55ee37: fn_0055ee37(c); return true;
    case 0x55ee47: fn_0055ee47(c); return true;
    case 0x55ee65: fn_0055ee65(c); return true;
    case 0x55ee7a: fn_0055ee7a(c); return true;
    case 0x55ee8d: fn_0055ee8d(c); return true;
    case 0x55eea8: fn_0055eea8(c); return true;
    case 0x55eec1: fn_0055eec1(c); return true;
    case 0x55eec4: fn_0055eec4(c); return true;
    case 0x55eedb: fn_0055eedb(c); return true;
    case 0x55eede: fn_0055eede(c); return true;
    case 0x55eefc: fn_0055eefc(c); return true;
    case 0x55ef10: fn_0055ef10(c); return true;
    case 0x55ef1e: fn_0055ef1e(c); return true;
    case 0x55ef29: fn_0055ef29(c); return true;
    case 0x55ef30: fn_0055ef30(c); return true;
    case 0x55ef3e: fn_0055ef3e(c); return true;
    case 0x55ef55: fn_0055ef55(c); return true;
    case 0x55ef69: fn_0055ef69(c); return true;
    case 0x55ef70: fn_0055ef70(c); return true;
    case 0x55ef7e: fn_0055ef7e(c); return true;
    case 0x55ef95: fn_0055ef95(c); return true;
    case 0x55efa7: fn_0055efa7(c); return true;
    case 0x55efac: fn_0055efac(c); return true;
    case 0x55efae: fn_0055efae(c); return true;
    case 0x55efb0: fn_0055efb0(c); return true;
    case 0x55efc6: fn_0055efc6(c); return true;
    case 0x55efdb: fn_0055efdb(c); return true;
    case 0x55eff3: fn_0055eff3(c); return true;
    case 0x55f009: fn_0055f009(c); return true;
    case 0x55f010: fn_0055f010(c); return true;
    case 0x55f022: fn_0055f022(c); return true;
    case 0x55f029: fn_0055f029(c); return true;
    case 0x55f033: fn_0055f033(c); return true;
    case 0x55f045: fn_0055f045(c); return true;
    case 0x55f04c: fn_0055f04c(c); return true;
    case 0x55f052: fn_0055f052(c); return true;
    case 0x55f057: fn_0055f057(c); return true;
    case 0x55f060: fn_0055f060(c); return true;
    case 0x55f088: fn_0055f088(c); return true;
    case 0x55f095: fn_0055f095(c); return true;
    case 0x55f0a3: fn_0055f0a3(c); return true;
    case 0x55f0b2: fn_0055f0b2(c); return true;
    case 0x55f0bc: fn_0055f0bc(c); return true;
    case 0x55f0d2: fn_0055f0d2(c); return true;
    case 0x55f0e0: fn_0055f0e0(c); return true;
    case 0x55f0f2: fn_0055f0f2(c); return true;
    case 0x55f107: fn_0055f107(c); return true;
    case 0x55f122: fn_0055f122(c); return true;
    case 0x55f130: fn_0055f130(c); return true;
    case 0x55f13f: fn_0055f13f(c); return true;
    case 0x55f149: fn_0055f149(c); return true;
    case 0x55f156: fn_0055f156(c); return true;
    case 0x55f175: fn_0055f175(c); return true;
    case 0x55f189: fn_0055f189(c); return true;
    case 0x55f19b: fn_0055f19b(c); return true;
    case 0x55f1b1: fn_0055f1b1(c); return true;
    case 0x55f1bc: fn_0055f1bc(c); return true;
    case 0x55f1d1: fn_0055f1d1(c); return true;
    case 0x55f1e6: fn_0055f1e6(c); return true;
    case 0x55f1f0: fn_0055f1f0(c); return true;
    case 0x55f1f8: fn_0055f1f8(c); return true;
    case 0x55f206: fn_0055f206(c); return true;
    case 0x55f20f: fn_0055f20f(c); return true;
    case 0x55f21d: fn_0055f21d(c); return true;
    case 0x55f221: fn_0055f221(c); return true;
    case 0x55f244: fn_0055f244(c); return true;
    case 0x55f252: fn_0055f252(c); return true;
    case 0x55f25e: fn_0055f25e(c); return true;
    case 0x55f272: fn_0055f272(c); return true;
    case 0x55f276: fn_0055f276(c); return true;
    case 0x55f280: fn_0055f280(c); return true;
    case 0x55f28a: fn_0055f28a(c); return true;
    case 0x55f298: fn_0055f298(c); return true;
    case 0x55f2a1: fn_0055f2a1(c); return true;
    case 0x55f2af: fn_0055f2af(c); return true;
    case 0x55f2b3: fn_0055f2b3(c); return true;
    case 0x55f2d6: fn_0055f2d6(c); return true;
    case 0x55f2e5: fn_0055f2e5(c); return true;
    case 0x55f2f7: fn_0055f2f7(c); return true;
    case 0x55f30b: fn_0055f30b(c); return true;
    case 0x55f332: fn_0055f332(c); return true;
    case 0x55f333: fn_0055f333(c); return true;
    case 0x55f334: fn_0055f334(c); return true;
    case 0x55f350: fn_0055f350(c); return true;
    case 0x55f360: fn_0055f360(c); return true;
    case 0x55f370: fn_0055f370(c); return true;
    case 0x55f378: fn_0055f378(c); return true;
    case 0x55f37d: fn_0055f37d(c); return true;
    case 0x55f380: fn_0055f380(c); return true;
    case 0x55f3f0: fn_0055f3f0(c); return true;
    case 0x55f3f8: fn_0055f3f8(c); return true;
    case 0x55f3ff: fn_0055f3ff(c); return true;
    case 0x55f405: fn_0055f405(c); return true;
    case 0x55f408: fn_0055f408(c); return true;
    case 0x55f410: fn_0055f410(c); return true;
    case 0x55f418: fn_0055f418(c); return true;
    case 0x55f430: fn_0055f430(c); return true;
    case 0x55f440: fn_0055f440(c); return true;
    case 0x55f47a: fn_0055f47a(c); return true;
    case 0x55f480: fn_0055f480(c); return true;
    case 0x55f484: fn_0055f484(c); return true;
    case 0x55f488: fn_0055f488(c); return true;
    case 0x55f490: fn_0055f490(c); return true;
    case 0x55f497: fn_0055f497(c); return true;
    case 0x55f4a3: fn_0055f4a3(c); return true;
    case 0x55f4a9: fn_0055f4a9(c); return true;
    case 0x55f4ad: fn_0055f4ad(c); return true;
    case 0x55f4b1: fn_0055f4b1(c); return true;
    case 0x55f4b9: fn_0055f4b9(c); return true;
    case 0x55f4ce: fn_0055f4ce(c); return true;
    case 0x55f4e0: fn_0055f4e0(c); return true;
    case 0x55f4ea: fn_0055f4ea(c); return true;
    case 0x55f4f3: fn_0055f4f3(c); return true;
    case 0x55f4f9: fn_0055f4f9(c); return true;
    case 0x55f500: fn_0055f500(c); return true;
    case 0x55f50a: fn_0055f50a(c); return true;
    case 0x55f50e: fn_0055f50e(c); return true;
    case 0x55f512: fn_0055f512(c); return true;
    case 0x55f51a: fn_0055f51a(c); return true;
    case 0x55f521: fn_0055f521(c); return true;
    case 0x55f522: fn_0055f522(c); return true;
    case 0x55f530: fn_0055f530(c); return true;
    case 0x55f5e0: fn_0055f5e0(c); return true;
    case 0x55f60a: fn_0055f60a(c); return true;
    case 0x55f618: fn_0055f618(c); return true;
    case 0x55f627: fn_0055f627(c); return true;
    case 0x55f63f: fn_0055f63f(c); return true;
    case 0x55f660: fn_0055f660(c); return true;
    case 0x55f66d: fn_0055f66d(c); return true;
    case 0x55f682: fn_0055f682(c); return true;
    case 0x55f687: fn_0055f687(c); return true;
    case 0x55f68d: fn_0055f68d(c); return true;
    case 0x55f690: fn_0055f690(c); return true;
    case 0x55f698: fn_0055f698(c); return true;
    case 0x55f69f: fn_0055f69f(c); return true;
    case 0x55f6a4: fn_0055f6a4(c); return true;
    case 0x55f6aa: fn_0055f6aa(c); return true;
    case 0x55f6ad: fn_0055f6ad(c); return true;
    case 0x55f6c0: fn_0055f6c0(c); return true;
    case 0x55f6e1: fn_0055f6e1(c); return true;
    case 0x55f6f2: fn_0055f6f2(c); return true;
    case 0x55f6fe: fn_0055f6fe(c); return true;
    case 0x55f706: fn_0055f706(c); return true;
    case 0x55f70c: fn_0055f70c(c); return true;
    case 0x55f71a: fn_0055f71a(c); return true;
    case 0x55f720: fn_0055f720(c); return true;
    case 0x55f725: fn_0055f725(c); return true;
    case 0x55f729: fn_0055f729(c); return true;
    case 0x55f72d: fn_0055f72d(c); return true;
    case 0x55f735: fn_0055f735(c); return true;
    case 0x55f739: fn_0055f739(c); return true;
    case 0x55f73d: fn_0055f73d(c); return true;
    case 0x55f742: fn_0055f742(c); return true;
    case 0x55f74a: fn_0055f74a(c); return true;
    case 0x55f74e: fn_0055f74e(c); return true;
    case 0x55f765: fn_0055f765(c); return true;
    case 0x55f767: fn_0055f767(c); return true;
    case 0x55f790: fn_0055f790(c); return true;
    case 0x55f79b: fn_0055f79b(c); return true;
    case 0x55f7a1: fn_0055f7a1(c); return true;
    case 0x55f7bc: fn_0055f7bc(c); return true;
    case 0x55f7cc: fn_0055f7cc(c); return true;
    case 0x55f7db: fn_0055f7db(c); return true;
    case 0x55f7fd: fn_0055f7fd(c); return true;
    case 0x55f807: fn_0055f807(c); return true;
    case 0x55f812: fn_0055f812(c); return true;
    case 0x55f820: fn_0055f820(c); return true;
    case 0x55f82b: fn_0055f82b(c); return true;
    case 0x55f831: fn_0055f831(c); return true;
    case 0x55f858: fn_0055f858(c); return true;
    case 0x55f860: fn_0055f860(c); return true;
    case 0x55f86a: fn_0055f86a(c); return true;
    case 0x55f875: fn_0055f875(c); return true;
    case 0x55f880: fn_0055f880(c); return true;
    case 0x55f88b: fn_0055f88b(c); return true;
    case 0x55f895: fn_0055f895(c); return true;
    case 0x55f899: fn_0055f899(c); return true;
    case 0x55f89d: fn_0055f89d(c); return true;
    case 0x55f8a5: fn_0055f8a5(c); return true;
    case 0x55f8ac: fn_0055f8ac(c); return true;
    case 0x55f8b2: fn_0055f8b2(c); return true;
    case 0x55f8c0: fn_0055f8c0(c); return true;
    case 0x55f8c8: fn_0055f8c8(c); return true;
    case 0x55f8f0: fn_0055f8f0(c); return true;
    case 0x55f900: fn_0055f900(c); return true;
    case 0x55f910: fn_0055f910(c); return true;
    case 0x55f930: fn_0055f930(c); return true;
    case 0x55f944: fn_0055f944(c); return true;
    case 0x55f949: fn_0055f949(c); return true;
    case 0x55f950: fn_0055f950(c); return true;
    case 0x55f960: fn_0055f960(c); return true;
    case 0x55f975: fn_0055f975(c); return true;
    case 0x55f986: fn_0055f986(c); return true;
    case 0x55f995: fn_0055f995(c); return true;
    case 0x55f99c: fn_0055f99c(c); return true;
    case 0x55f9ae: fn_0055f9ae(c); return true;
    case 0x55f9c0: fn_0055f9c0(c); return true;
    case 0x55f9d8: fn_0055f9d8(c); return true;
    case 0x55f9e9: fn_0055f9e9(c); return true;
    case 0x55f9fb: fn_0055f9fb(c); return true;
    case 0x55fa13: fn_0055fa13(c); return true;
    case 0x55fa1c: fn_0055fa1c(c); return true;
    case 0x55fa26: fn_0055fa26(c); return true;
    case 0x55fa2d: fn_0055fa2d(c); return true;
    case 0x55fa31: fn_0055fa31(c); return true;
    case 0x55fa37: fn_0055fa37(c); return true;
    case 0x55fa40: fn_0055fa40(c); return true;
    case 0x55fa48: fn_0055fa48(c); return true;
    case 0x55fa4f: fn_0055fa4f(c); return true;
    case 0x55fa55: fn_0055fa55(c); return true;
    case 0x55fa58: fn_0055fa58(c); return true;
    case 0x55fa60: fn_0055fa60(c); return true;
    case 0x55fa6c: fn_0055fa6c(c); return true;
    case 0x55fa80: fn_0055fa80(c); return true;
    case 0x55fa90: fn_0055fa90(c); return true;
    case 0x55fa9d: fn_0055fa9d(c); return true;
    case 0x55fab0: fn_0055fab0(c); return true;
    case 0x55faec: fn_0055faec(c); return true;
    case 0x55fb0f: fn_0055fb0f(c); return true;
    case 0x55fb3b: fn_0055fb3b(c); return true;
    case 0x55fb54: fn_0055fb54(c); return true;
    case 0x55fba2: fn_0055fba2(c); return true;
    case 0x55fbc8: fn_0055fbc8(c); return true;
    case 0x55fbec: fn_0055fbec(c); return true;
    case 0x55fc05: fn_0055fc05(c); return true;
    case 0x55fc58: fn_0055fc58(c); return true;
    case 0x55fc80: fn_0055fc80(c); return true;
    case 0x55fcb4: fn_0055fcb4(c); return true;
    case 0x55fcba: fn_0055fcba(c); return true;
    case 0x55fcbe: fn_0055fcbe(c); return true;
    case 0x55fcc2: fn_0055fcc2(c); return true;
    case 0x55fcca: fn_0055fcca(c); return true;
    case 0x55fcd8: fn_0055fcd8(c); return true;
    case 0x55fcde: fn_0055fcde(c); return true;
    case 0x55fce2: fn_0055fce2(c); return true;
    case 0x55fce6: fn_0055fce6(c); return true;
    case 0x55fcee: fn_0055fcee(c); return true;
    case 0x55fd00: fn_0055fd00(c); return true;
    case 0x55fd0a: fn_0055fd0a(c); return true;
    case 0x55fd21: fn_0055fd21(c); return true;
    case 0x55fd2a: fn_0055fd2a(c); return true;
    case 0x55fd37: fn_0055fd37(c); return true;
    case 0x55fd3b: fn_0055fd3b(c); return true;
    case 0x55fd3f: fn_0055fd3f(c); return true;
    case 0x55fd43: fn_0055fd43(c); return true;
    case 0x55fd4a: fn_0055fd4a(c); return true;
    case 0x55fd50: fn_0055fd50(c); return true;
    case 0x55fd61: fn_0055fd61(c); return true;
    case 0x55fd65: fn_0055fd65(c); return true;
    case 0x55fd6a: fn_0055fd6a(c); return true;
    case 0x55fd71: fn_0055fd71(c); return true;
    case 0x55fd7c: fn_0055fd7c(c); return true;
    case 0x55fd84: fn_0055fd84(c); return true;
    case 0x55fd86: fn_0055fd86(c); return true;
    case 0x55fd92: fn_0055fd92(c); return true;
    case 0x55fd9f: fn_0055fd9f(c); return true;
    case 0x55fdaf: fn_0055fdaf(c); return true;
    case 0x55fdb7: fn_0055fdb7(c); return true;
    case 0x55fdd2: fn_0055fdd2(c); return true;
    case 0x55fde4: fn_0055fde4(c); return true;
    case 0x55fded: fn_0055fded(c); return true;
    case 0x55fe05: fn_0055fe05(c); return true;
    case 0x55fe08: fn_0055fe08(c); return true;
    case 0x55fe10: fn_0055fe10(c); return true;
    case 0x55fe38: fn_0055fe38(c); return true;
    case 0x55fe3c: fn_0055fe3c(c); return true;
    case 0x55fe41: fn_0055fe41(c); return true;
    case 0x55fe45: fn_0055fe45(c); return true;
    case 0x55fe5f: fn_0055fe5f(c); return true;
    case 0x55fe78: fn_0055fe78(c); return true;
    case 0x55fe7f: fn_0055fe7f(c); return true;
    case 0x55fe88: fn_0055fe88(c); return true;
    case 0x55fe90: fn_0055fe90(c); return true;
    case 0x55fe92: fn_0055fe92(c); return true;
    case 0x55fe9f: fn_0055fe9f(c); return true;
    case 0x55feb3: fn_0055feb3(c); return true;
    case 0x55fec3: fn_0055fec3(c); return true;
    case 0x55fed5: fn_0055fed5(c); return true;
    case 0x55fee9: fn_0055fee9(c); return true;
    case 0x55fefd: fn_0055fefd(c); return true;
    case 0x55ff11: fn_0055ff11(c); return true;
    case 0x55ff25: fn_0055ff25(c); return true;
    case 0x55ff39: fn_0055ff39(c); return true;
    case 0x55ff45: fn_0055ff45(c); return true;
    case 0x55ff57: fn_0055ff57(c); return true;
    case 0x55ff60: fn_0055ff60(c); return true;
    case 0x55ff65: fn_0055ff65(c); return true;
    case 0x55ff6e: fn_0055ff6e(c); return true;
    case 0x55ff73: fn_0055ff73(c); return true;
    case 0x55ff7b: fn_0055ff7b(c); return true;
    case 0x55ff82: fn_0055ff82(c); return true;
    case 0x55ff97: fn_0055ff97(c); return true;
    case 0x55ffa3: fn_0055ffa3(c); return true;
    case 0x55ffad: fn_0055ffad(c); return true;
    case 0x55ffb4: fn_0055ffb4(c); return true;
    case 0x55ffc6: fn_0055ffc6(c); return true;
    case 0x55ffcd: fn_0055ffcd(c); return true;
    case 0x55ffd6: fn_0055ffd6(c); return true;
    case 0x55ffe7: fn_0055ffe7(c); return true;
    case 0x55ffeb: fn_0055ffeb(c); return true;
    case 0x55fff8: fn_0055fff8(c); return true;
    default: return false;
    }
}
