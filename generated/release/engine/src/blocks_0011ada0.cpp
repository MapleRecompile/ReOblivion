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
__attribute__((noinline)) void fn_0051ada0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1d4u));  /* 0051ada0 MOV EAX,dword ptr [ESI + 0x1d4] */
    c->r[1] = (uint32_t)(rd16((c->r[0] + 0x20au)));  /* 0051ada6 MOVZX ECX,word ptr [EAX + 0x20a] */
    {   /* 0051adad CMP ECX,EBX */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x51adafu; recomp_jump(c, 0x51adb5u); return; }  /* 0051adaf JA 0x51adb5 */
    c->eip = 0x51adafu; recomp_jump(c, 0x51adb1u); return;
}
__attribute__((noinline)) void fn_0051adb1(X86 *RECOMP_CTX c) {
    {   /* 0051adb1 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x51adb3u; recomp_jump(c, 0x51adbeu); return;  /* 0051adb3 JMP 0x51adbe */
}
__attribute__((noinline)) void fn_0051adb5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x204u));  /* 0051adb5 MOV EDX,dword ptr [EAX + 0x204] */
    c->r[5] = rd32((c->r[2] + c->r[3] * 4u));  /* 0051adbb MOV EBP,dword ptr [EDX + EBX*0x4] */
    c->eip = 0x51adbbu; recomp_jump(c, 0x51adbeu); return;
}
__attribute__((noinline)) void fn_0051adbe(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0051adbe MOV ESI,dword ptr [EBP + 0x8] */
    c->r[7] = 0xa0fc68u;  /* 0051adc1 MOV EDI,0xa0fc68 */
    c->r[1] = 0xfu;  /* 0051adc6 MOV ECX,0xf */
    {   /* 0051adcb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    repe_cmpsb(c);  /* 0051adcd CMPSB.REPE */
    if (!c->eflags_zf) { c->eip = 0x51adcfu; recomp_jump(c, 0x51ae11u); return; }  /* 0051adcf JNE 0x51ae11 */
    c->eip = 0x51adcfu; recomp_jump(c, 0x51add1u); return;
}
__attribute__((noinline)) void fn_0051add1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0051add1 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0051add4 MOV ECX,EBP */
    {   /* 0051add6 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x51add9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x51add6u; recomp_jump(c, 0x51add9u); return;
}
__attribute__((noinline)) void fn_0051add9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0051add9 MOV ESI,EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0051addb MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0051addf CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x51ade1u; recomp_jump(c, 0x51ae11u); return; }  /* 0051ade1 JE 0x51ae11 */
    c->eip = 0x51ade1u; recomp_jump(c, 0x51ade3u); return;
}
__attribute__((noinline)) void fn_0051ade3(X86 *RECOMP_CTX c) {
    {   /* 0051ade3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x51ade5u; recomp_jump(c, 0x51adffu); return; }  /* 0051ade5 JE 0x51adff */
    c->eip = 0x51ade5u; recomp_jump(c, 0x51ade7u); return;
}
__attribute__((noinline)) void fn_0051ade7(X86 *RECOMP_CTX c) {
    {   /* 0051ade7 ADD EAX,0x4 */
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
    {   /* 0051adea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0051adeb CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x51adf1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x51adebu; recomp_jump(c, 0x51adf1u); return;
}
__attribute__((noinline)) void fn_0051adf1(X86 *RECOMP_CTX c) {
    {   /* 0051adf1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x51adf3u; recomp_jump(c, 0x51adffu); return; }  /* 0051adf3 JNE 0x51adff */
    c->eip = 0x51adf3u; recomp_jump(c, 0x51adf5u); return;
}
__attribute__((noinline)) void fn_0051adf5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0051adf5 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32(c->r[1]);  /* 0051adf9 MOV EAX,dword ptr [ECX] */
    {   /* 0051adfb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0051adfd CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x51adffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x51adfdu; recomp_jump(c, 0x51adffu); return;
}
__attribute__((noinline)) void fn_0051adff(X86 *RECOMP_CTX c) {
    {   /* 0051adff TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0051ae01 MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x51ae05u; recomp_jump(c, 0x51ae11u); return; }  /* 0051ae05 JE 0x51ae11 */
    c->eip = 0x51ae05u; recomp_jump(c, 0x51ae07u); return;
}
__attribute__((noinline)) void fn_0051ae07(X86 *RECOMP_CTX c) {
    {   /* 0051ae07 ADD ESI,0x4 */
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
    {   /* 0051ae0a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0051ae0b CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x51ae11u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x51ae0bu; recomp_jump(c, 0x51ae11u); return;
}
__attribute__((noinline)) void fn_0051ae11(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0051ae11 MOV ESI,dword ptr [EBP + 0x8] */
    c->r[7] = 0xa0fc58u;  /* 0051ae14 MOV EDI,0xa0fc58 */
    c->r[1] = 0x10u;  /* 0051ae19 MOV ECX,0x10 */
    {   /* 0051ae1e XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    repe_cmpsb(c);  /* 0051ae20 CMPSB.REPE */
    if (!c->eflags_zf) { c->eip = 0x51ae22u; recomp_jump(c, 0x51ae62u); return; }  /* 0051ae22 JNE 0x51ae62 */
    c->eip = 0x51ae22u; recomp_jump(c, 0x51ae24u); return;
}
__attribute__((noinline)) void fn_0051ae24(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0051ae24 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0051ae27 MOV ECX,EBP */
    {   /* 0051ae29 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x51ae2cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x51ae29u; recomp_jump(c, 0x51ae2cu); return;
}
__attribute__((noinline)) void fn_0051ae2c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0051ae2c MOV EDI,dword ptr [ESP + 0x14] */
    c->r[6] = c->r[0];  /* 0051ae30 MOV ESI,EAX */
    {   /* 0051ae32 CMP EDI,ESI */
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
    if (c->eflags_zf) { c->eip = 0x51ae34u; recomp_jump(c, 0x51ae62u); return; }  /* 0051ae34 JE 0x51ae62 */
    c->eip = 0x51ae34u; recomp_jump(c, 0x51ae36u); return;
}
__attribute__((noinline)) void fn_0051ae36(X86 *RECOMP_CTX c) {
    {   /* 0051ae36 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x51ae38u; recomp_jump(c, 0x51ae50u); return; }  /* 0051ae38 JE 0x51ae50 */
    c->eip = 0x51ae38u; recomp_jump(c, 0x51ae3au); return;
}
__attribute__((noinline)) void fn_0051ae3a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0051ae3a LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0051ae3d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0051ae3e CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x51ae44u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x51ae3eu; recomp_jump(c, 0x51ae44u); return;
}
__attribute__((noinline)) void fn_0051ae44(X86 *RECOMP_CTX c) {
    {   /* 0051ae44 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x51ae46u; recomp_jump(c, 0x51ae50u); return; }  /* 0051ae46 JNE 0x51ae50 */
    c->eip = 0x51ae46u; recomp_jump(c, 0x51ae48u); return;
}
__attribute__((noinline)) void fn_0051ae48(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0051ae48 MOV EDX,dword ptr [EDI] */
    {   /* 0051ae4a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0051ae4c MOV ECX,EDI */
    {   /* 0051ae4e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x51ae50u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x51ae4eu; recomp_jump(c, 0x51ae50u); return;
}
__attribute__((noinline)) void fn_0051ae50(X86 *RECOMP_CTX c) {
    {   /* 0051ae50 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0051ae52 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x51ae56u; recomp_jump(c, 0x51ae62u); return; }  /* 0051ae56 JE 0x51ae62 */
    c->eip = 0x51ae56u; recomp_jump(c, 0x51ae58u); return;
}
__attribute__((noinline)) void fn_0051ae58(X86 *RECOMP_CTX c) {
    {   /* 0051ae58 ADD ESI,0x4 */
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
    {   /* 0051ae5b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0051ae5c CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x51ae62u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x51ae5cu; recomp_jump(c, 0x51ae62u); return;
}
__attribute__((noinline)) void fn_0051ae62(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0051ae62 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0051ae66 INC EBX */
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
    {   /* 0051ae67 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x51ae69u; recomp_jump(c, 0x51ad9cu); return; }  /* 0051ae69 JB 0x51ad9c */
    c->eip = 0x51ae69u; recomp_jump(c, 0x51ae6fu); return;
}
__attribute__((noinline)) void fn_0051ae6f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0051ae6f MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0051ae73 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x51ae75u; recomp_jump(c, 0x51b17fu); return; }  /* 0051ae75 JE 0x51b17f */
    c->eip = 0x51ae75u; recomp_jump(c, 0x51ae7bu); return;
}
__attribute__((noinline)) void fn_0051ae7b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0051ae7b MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0051ae7f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x51ae81u; recomp_jump(c, 0x51b17fu); return; }  /* 0051ae81 JE 0x51b17f */
    c->eip = 0x51ae81u; recomp_jump(c, 0x51ae87u); return;
}
__attribute__((noinline)) void fn_0051ae87(X86 *RECOMP_CTX c) {
    {   /* 0051ae87 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[5]));  /* 0051ae89 MOV dword ptr [ESP + 0x24],EBP */
    wr16((c->r[4] + 0x28u), (uint16_t)((uint16_t)c->r[5]));  /* 0051ae8d MOV word ptr [ESP + 0x28],BP */
    wr16((c->r[4] + 0x2au), (uint16_t)((uint16_t)c->r[5]));  /* 0051ae92 MOV word ptr [ESP + 0x2a],BP */
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0051ae97 MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 0051ae9b CMP EAX,EBP */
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
    wr8((c->r[4] + 0x34u), (uint8_t)(0x2u));  /* 0051ae9d MOV byte ptr [ESP + 0x34],0x2 */
    if (c->eflags_zf) { c->eip = 0x51aea2u; recomp_jump(c, 0x51aec5u); return; }  /* 0051aea2 JE 0x51aec5 */
    c->eip = 0x51aea2u; recomp_jump(c, 0x51aea4u); return;
}
__attribute__((noinline)) void fn_0051aea4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x28u));  /* 0051aea4 MOV EAX,dword ptr [EAX + 0x28] */
    {   /* 0051aea7 CMP EAX,EBP */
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
    if (!c->eflags_zf) { c->eip = 0x51aea9u; recomp_jump(c, 0x51aeb0u); return; }  /* 0051aea9 JNE 0x51aeb0 */
    c->eip = 0x51aea9u; recomp_jump(c, 0x51aeabu); return;
}
__attribute__((noinline)) void fn_0051aeab(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 0051aeab MOV EAX,0x9eb416 */
    c->eip = 0x51aeabu; recomp_jump(c, 0x51aeb0u); return;
}
__attribute__((noinline)) void fn_0051aeb0(X86 *RECOMP_CTX c) {
    {   /* 0051aeb0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 0051aeb1 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0051aeb5 PUSH 0xa0fc44 */
        uint32_t v_ = 0xa0fc44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0051aeba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0051aebb CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x51aec0u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x51aebbu; recomp_jump(c, 0x51aec0u); return;
}
bool unit_0051ada0(X86* c, uint32_t va) {
    switch (va) {
    case 0x51ada0: fn_0051ada0(c); return true;
    case 0x51adb1: fn_0051adb1(c); return true;
    case 0x51adb5: fn_0051adb5(c); return true;
    case 0x51adbe: fn_0051adbe(c); return true;
    case 0x51add1: fn_0051add1(c); return true;
    case 0x51add9: fn_0051add9(c); return true;
    case 0x51ade3: fn_0051ade3(c); return true;
    case 0x51ade7: fn_0051ade7(c); return true;
    case 0x51adf1: fn_0051adf1(c); return true;
    case 0x51adf5: fn_0051adf5(c); return true;
    case 0x51adff: fn_0051adff(c); return true;
    case 0x51ae07: fn_0051ae07(c); return true;
    case 0x51ae11: fn_0051ae11(c); return true;
    case 0x51ae24: fn_0051ae24(c); return true;
    case 0x51ae2c: fn_0051ae2c(c); return true;
    case 0x51ae36: fn_0051ae36(c); return true;
    case 0x51ae3a: fn_0051ae3a(c); return true;
    case 0x51ae44: fn_0051ae44(c); return true;
    case 0x51ae48: fn_0051ae48(c); return true;
    case 0x51ae50: fn_0051ae50(c); return true;
    case 0x51ae58: fn_0051ae58(c); return true;
    case 0x51ae62: fn_0051ae62(c); return true;
    case 0x51ae6f: fn_0051ae6f(c); return true;
    case 0x51ae7b: fn_0051ae7b(c); return true;
    case 0x51ae87: fn_0051ae87(c); return true;
    case 0x51aea4: fn_0051aea4(c); return true;
    case 0x51aeab: fn_0051aeab(c); return true;
    case 0x51aeb0: fn_0051aeb0(c); return true;
    default: return false;
    }
}
