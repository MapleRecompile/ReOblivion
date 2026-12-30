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
__attribute__((noinline)) void fn_007157f0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x14u));  /* 007157f0 MOV EDI,dword ptr [EBX + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 007157f3 MOV ECX,dword ptr [ESP + 0x3c] */
    c->r[0] = rd32((c->r[7] + c->r[1]));  /* 007157f7 MOV EAX,dword ptr [EDI + ECX*0x1] */
    c->r[6] = rd32((c->r[7] + c->r[1] + 0x4u));  /* 007157fa MOV ESI,dword ptr [EDI + ECX*0x1 + 0x4] */
    {   /* 007157fe ADD EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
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
    {   /* 00715800 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x715802u; recomp_jump(c, 0x7158deu); return; }  /* 00715802 JE 0x7158de */
    c->eip = 0x715802u; recomp_jump(c, 0x715808u); return;
}
__attribute__((noinline)) void fn_00715808(X86 *RECOMP_CTX c) {
    {   /* 00715808 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x71580au; recomp_jump(c, 0x7158deu); return; }  /* 0071580a JE 0x7158de */
    c->eip = 0x71580au; recomp_jump(c, 0x715810u); return;
}
__attribute__((noinline)) void fn_00715810(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 00715810 MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 00715814 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x715816u; recomp_jump(c, 0x715841u); return; }  /* 00715816 JE 0x715841 */
    c->eip = 0x715816u; recomp_jump(c, 0x715818u); return;
}
__attribute__((noinline)) void fn_00715818(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 00715818 MOV EDX,dword ptr [EAX + 0xc] */
    {   /* 0071581b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071581d TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x71581fu; recomp_jump(c, 0x7158deu); return; }  /* 0071581f JBE 0x7158de */
    c->eip = 0x71581fu; recomp_jump(c, 0x715825u); return;
}
__attribute__((noinline)) void fn_00715825(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 00715825 MOV EAX,dword ptr [EAX + 0x14] */
    {   /* 00715828 ADD EAX,0x4 */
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
    c->eip = 0x71582bu; recomp_jump(c, 0x715830u); return;  /* 0071582b JMP 0x715830 */
}
__attribute__((noinline)) void fn_00715830(X86 *RECOMP_CTX c) {
    {   /* 00715830 CMP ESI,dword ptr [EAX] */
        uint32_t a_ = c->r[6], b_ = rd32(c->r[0]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x715832u; recomp_jump(c, 0x715841u); return; }  /* 00715832 JE 0x715841 */
    c->eip = 0x715832u; recomp_jump(c, 0x715834u); return;
}
__attribute__((noinline)) void fn_00715834(X86 *RECOMP_CTX c) {
    {   /* 00715834 INC ECX */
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
    {   /* 00715835 ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 00715838 CMP ECX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x71583au; recomp_jump(c, 0x715830u); return; }  /* 0071583a JB 0x715830 */
    c->eip = 0x71583au; recomp_jump(c, 0x71583cu); return;
}
__attribute__((noinline)) void fn_0071583c(X86 *RECOMP_CTX c) {
    c->eip = 0x71583cu; recomp_jump(c, 0x7158deu); return;  /* 0071583c JMP 0x7158de */
}
__attribute__((noinline)) void fn_00715841(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00715841 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00715843 MOV ECX,ESI */
    {   /* 00715845 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00715847 CALL dword ptr [EDX + 0x74] */
        uint32_t t_ = rd32((c->r[2] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x71584au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715847u; recomp_jump(c, 0x71584au); return;
}
__attribute__((noinline)) void fn_0071584a(X86 *RECOMP_CTX c) {
    {   /* 0071584a TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x71584du; recomp_jump(c, 0x7158dau); return; }  /* 0071584d JBE 0x7158da */
    c->eip = 0x71584du; recomp_jump(c, 0x715853u); return;
}
__attribute__((noinline)) void fn_00715853(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00715853 MOV EAX,dword ptr [ESI] */
    {   /* 00715855 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715856 MOV ECX,ESI */
    {   /* 00715858 CALL dword ptr [EAX + 0x80] */
        uint32_t t_ = rd32((c->r[0] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x71585eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715858u; recomp_jump(c, 0x71585eu); return;
}
__attribute__((noinline)) void fn_0071585e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0071585e MOV ECX,dword ptr [EDI + 0x8] */
    c->r[2] = rd32(c->r[6]);  /* 00715861 MOV EDX,dword ptr [ESI] */
    {   /* 00715863 CMP EAX,ECX */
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
    c->r[1] = c->r[6];  /* 00715865 MOV ECX,ESI */
    if (c->eflags_zf) { c->eip = 0x715867u; recomp_jump(c, 0x715876u); return; }  /* 00715867 JE 0x715876 */
    c->eip = 0x715867u; recomp_jump(c, 0x715869u); return;
}
__attribute__((noinline)) void fn_00715869(X86 *RECOMP_CTX c) {
    {   /* 00715869 INC EBX */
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
    {   /* 0071586a CALL dword ptr [EDX + 0x74] */
        uint32_t t_ = rd32((c->r[2] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x71586du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71586au; recomp_jump(c, 0x71586du); return;
}
__attribute__((noinline)) void fn_0071586d(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0071586d MOVZX EAX,AX */
    {   /* 00715870 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x715872u; recomp_jump(c, 0x715853u); return; }  /* 00715872 JB 0x715853 */
    c->eip = 0x715872u; recomp_jump(c, 0x715874u); return;
}
__attribute__((noinline)) void fn_00715874(X86 *RECOMP_CTX c) {
    c->eip = 0x715874u; recomp_jump(c, 0x7158dau); return;  /* 00715874 JMP 0x7158da */
}
__attribute__((noinline)) void fn_00715876(X86 *RECOMP_CTX c) {
    {   /* 00715876 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715877 CALL dword ptr [EDX + 0x90] */
        uint32_t t_ = rd32((c->r[2] + 0x90u));
        c->r[4] -= 4; wr32(c->r[4], 0x71587du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715877u; recomp_jump(c, 0x71587du); return;
}
__attribute__((noinline)) void fn_0071587d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0071587d LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00715881 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715882 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00715883 MOV ECX,EBP */
    {   /* 00715885 CALL 0x714c80 */
        c->r[4] -= 4; wr32(c->r[4], 0x71588au);
        recomp_call(c, 0x714c80u);
    }
    c->eip = 0x715885u; recomp_jump(c, 0x71588au); return;
}
__attribute__((noinline)) void fn_0071588a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 0071588a MOV ECX,dword ptr [EBP + 0x14] */
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 0071588d MOV EDX,dword ptr [EDI + 0x8] */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 00715890 SHL EAX,0x4 */
    {   /* 00715893 ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[3] = c->r[0];  /* 00715895 MOV EBX,EAX */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[2]));  /* 00715897 MOV dword ptr [EBX + 0x8],EDX */
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 0071589a MOV ESI,dword ptr [EBX + 0x4] */
    {   /* 0071589d CMP ESI,dword ptr [EDI + 0x4] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[7] + 0x4u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7158a0u; recomp_jump(c, 0x7158d4u); return; }  /* 007158a0 JE 0x7158d4 */
    c->eip = 0x7158a0u; recomp_jump(c, 0x7158a2u); return;
}
__attribute__((noinline)) void fn_007158a2(X86 *RECOMP_CTX c) {
    {   /* 007158a2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7158a4u; recomp_jump(c, 0x7158c0u); return; }  /* 007158a4 JE 0x7158c0 */
    c->eip = 0x7158a4u; recomp_jump(c, 0x7158a6u); return;
}
__attribute__((noinline)) void fn_007158a6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 007158a6 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 007158a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007158aa CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7158b0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7158aau; recomp_jump(c, 0x7158b0u); return;
}
__attribute__((noinline)) void fn_007158b0(X86 *RECOMP_CTX c) {
    {   /* 007158b0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7158b2u; recomp_jump(c, 0x7158c0u); return; }  /* 007158b2 JNE 0x7158c0 */
    c->eip = 0x7158b2u; recomp_jump(c, 0x7158b4u); return;
}
__attribute__((noinline)) void fn_007158b4(X86 *RECOMP_CTX c) {
    {   /* 007158b4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7158b6u; recomp_jump(c, 0x7158c0u); return; }  /* 007158b6 JE 0x7158c0 */
    c->eip = 0x7158b6u; recomp_jump(c, 0x7158b8u); return;
}
__attribute__((noinline)) void fn_007158b8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007158b8 MOV EDX,dword ptr [ESI] */
    {   /* 007158ba PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007158bc MOV ECX,ESI */
    {   /* 007158be CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7158c0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7158beu; recomp_jump(c, 0x7158c0u); return;
}
__attribute__((noinline)) void fn_007158c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 007158c0 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 007158c3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[0]));  /* 007158c5 MOV dword ptr [EBX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x7158c8u; recomp_jump(c, 0x7158d4u); return; }  /* 007158c8 JE 0x7158d4 */
    c->eip = 0x7158c8u; recomp_jump(c, 0x7158cau); return;
}
__attribute__((noinline)) void fn_007158ca(X86 *RECOMP_CTX c) {
    {   /* 007158ca ADD EAX,0x4 */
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
    {   /* 007158cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007158ce CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x7158d4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7158ceu; recomp_jump(c, 0x7158d4u); return;
}
__attribute__((noinline)) void fn_007158d4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0xdu))) & 0xffu);  /* 007158d4 MOV AL,byte ptr [EDI + 0xd] */
    wr8((c->r[3] + 0xdu), (uint8_t)((uint8_t)c->r[0]));  /* 007158d7 MOV byte ptr [EBX + 0xd],AL */
    c->eip = 0x7158d7u; recomp_jump(c, 0x7158dau); return;
}
__attribute__((noinline)) void fn_007158da(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 007158da MOV EBX,dword ptr [ESP + 0x10] */
    c->eip = 0x7158dau; recomp_jump(c, 0x7158deu); return;
}
__attribute__((noinline)) void fn_007158de(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007158de MOV EAX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 007158e2 MOV EDX,dword ptr [ESP + 0x3c] */
    c->r[1] = rd32((c->r[3] + 0xcu));  /* 007158e6 MOV ECX,dword ptr [EBX + 0xc] */
    {   /* 007158e9 INC EAX */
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
    {   /* 007158ea ADD EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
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
    {   /* 007158ed CMP EAX,ECX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 007158ef MOV dword ptr [ESP + 0x14],EAX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[2]));  /* 007158f3 MOV dword ptr [ESP + 0x3c],EDX */
    if (c->eflags_cf) { c->eip = 0x7158f7u; recomp_jump(c, 0x7157f0u); return; }  /* 007158f7 JB 0x7157f0 */
    c->eip = 0x7158f7u; recomp_jump(c, 0x7158fdu); return;
}
__attribute__((noinline)) void fn_007158fd(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 007158fd MOV ESI,dword ptr [ESP + 0x1c] */
    c->eip = 0x7158fdu; recomp_jump(c, 0x715901u); return;
}
__attribute__((noinline)) void fn_00715901(X86 *RECOMP_CTX c) {
    {   /* 00715901 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 00715903 MOV dword ptr [ESP + 0x34],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x71590bu; recomp_jump(c, 0x715923u); return; }  /* 0071590b JE 0x715923 */
    c->eip = 0x71590bu; recomp_jump(c, 0x71590du); return;
}
__attribute__((noinline)) void fn_0071590d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0071590d LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 00715910 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715911 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x715917u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715911u; recomp_jump(c, 0x715917u); return;
}
__attribute__((noinline)) void fn_00715917(X86 *RECOMP_CTX c) {
    {   /* 00715917 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x715919u; recomp_jump(c, 0x715923u); return; }  /* 00715919 JNE 0x715923 */
    c->eip = 0x715919u; recomp_jump(c, 0x71591bu); return;
}
__attribute__((noinline)) void fn_0071591b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0071591b MOV EDX,dword ptr [ESI] */
    {   /* 0071591d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071591f MOV ECX,ESI */
    {   /* 00715921 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x715923u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715921u; recomp_jump(c, 0x715923u); return;
}
__attribute__((noinline)) void fn_00715923(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 00715923 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 00715927 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00715928 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00715929 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0071592a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0071592b MOV dword ptr FS:[0x0],ECX */
    {   /* 00715932 ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00715935 RET 0xc */
}
__attribute__((noinline)) void fn_00715940(X86 *RECOMP_CTX c) {
    {   /* 00715940 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715942 PUSH 0x9887b6 */
        uint32_t v_ = 0x9887b6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00715947 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0071594d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0071594e MOV dword ptr FS:[0x0],ESP */
    {   /* 00715955 SUB ESP,0x324 */
        uint32_t a_ = c->r[4], b_ = 0x324u;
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
    {   /* 0071595b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071595c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071595d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x340u));  /* 0071595e MOV ESI,dword ptr [ESP + 0x340] */
    c->r[0] = c->r[6];  /* 00715965 MOV EAX,ESI */
    {   /* 00715967 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 00715968 MOV dword ptr [ESP + 0x24],ECX */
    c->r[2] = (c->r[0] + 0x1u);  /* 0071596c LEA EDX,dword ptr [EAX + 0x1] */
    ;  /* 0071596f NOP */
    c->eip = 0x71596fu; recomp_jump(c, 0x715970u); return;
}
__attribute__((noinline)) void fn_00715970(X86 *RECOMP_CTX c) {
L_00715970: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 00715970 MOV CL,byte ptr [EAX] */
    {   /* 00715972 INC EAX */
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
    {   /* 00715973 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x00715970u); }  /* 00715975 JNE 0x715970 */
    c->eip = 0x715975u; recomp_jump(c, 0x715977u); return;
}
__attribute__((noinline)) void fn_00715977(X86 *RECOMP_CTX c) {
    {   /* 00715977 SUB EAX,EDX */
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
    {   /* 00715979 CMP EAX,0x104 */
        uint32_t a_ = c->r[0], b_ = 0x104u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x71597eu; recomp_jump(c, 0x715987u); return; }  /* 0071597e JB 0x715987 */
    c->eip = 0x71597eu; recomp_jump(c, 0x715980u); return;
}
__attribute__((noinline)) void fn_00715980(X86 *RECOMP_CTX c) {
    c->r[0] = 0x104u;  /* 00715980 MOV EAX,0x104 */
    c->eip = 0x715985u; recomp_jump(c, 0x715988u); return;  /* 00715985 JMP 0x715988 */
}
__attribute__((noinline)) void fn_00715987(X86 *RECOMP_CTX c) {
    {   /* 00715987 INC EAX */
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
    c->eip = 0x715987u; recomp_jump(c, 0x715988u); return;
}
__attribute__((noinline)) void fn_00715988(X86 *RECOMP_CTX c) {
    {   /* 00715988 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x130u);  /* 00715989 LEA EAX,dword ptr [ESP + 0x130] */
    {   /* 00715990 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715991 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715992 CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715997u);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x715992u; recomp_jump(c, 0x715997u); return;
}
__attribute__((noinline)) void fn_00715997(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x138u);  /* 00715997 LEA ECX,dword ptr [ESP + 0x138] */
    wr8((c->r[0] + 0x103u), (uint8_t)(0x0u));  /* 0071599e MOV byte ptr [EAX + 0x103],0x0 */
    {   /* 007159a5 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007159a7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x3cu), (uint8_t)(0x0u));  /* 007159a8 MOV byte ptr [ESP + 0x3c],0x0 */
    wr8((c->r[4] + 0x244u), (uint8_t)(0x0u));  /* 007159ad MOV byte ptr [ESP + 0x244],0x0 */
    {   /* 007159b5 CALL 0x961460 */
        c->r[4] -= 4; wr32(c->r[4], 0x7159bau);
        recomp_call(c, 0x961460u);
    }
    c->eip = 0x7159b5u; recomp_jump(c, 0x7159bau); return;
}
__attribute__((noinline)) void fn_007159ba(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007159ba MOV ESI,EAX */
    {   /* 007159bc ADD ESP,0x14 */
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
    {   /* 007159bf TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7159c1u; recomp_jump(c, 0x715a4bu); return; }  /* 007159c1 JE 0x715a4b */
    c->eip = 0x7159c1u; recomp_jump(c, 0x7159c7u); return;
}
__attribute__((noinline)) void fn_007159c7(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x1u);  /* 007159c7 LEA EDX,dword ptr [ESI + 0x1] */
    c->r[0] = c->r[2];  /* 007159ca MOV EAX,EDX */
    c->r[7] = (c->r[0] + 0x1u);  /* 007159cc LEA EDI,dword ptr [EAX + 0x1] */
    ;  /* 007159cf NOP */
    c->eip = 0x7159cfu; recomp_jump(c, 0x7159d0u); return;
}
__attribute__((noinline)) void fn_007159d0(X86 *RECOMP_CTX c) {
L_007159d0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 007159d0 MOV CL,byte ptr [EAX] */
    {   /* 007159d2 INC EAX */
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
    {   /* 007159d3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x007159d0u); }  /* 007159d5 JNE 0x7159d0 */
    c->eip = 0x7159d5u; recomp_jump(c, 0x7159d7u); return;
}
__attribute__((noinline)) void fn_007159d7(X86 *RECOMP_CTX c) {
    {   /* 007159d7 SUB EAX,EDI */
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
    {   /* 007159d9 CMP EAX,0x104 */
        uint32_t a_ = c->r[0], b_ = 0x104u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x7159deu; recomp_jump(c, 0x7159e7u); return; }  /* 007159de JB 0x7159e7 */
    c->eip = 0x7159deu; recomp_jump(c, 0x7159e0u); return;
}
__attribute__((noinline)) void fn_007159e0(X86 *RECOMP_CTX c) {
    c->r[0] = 0x104u;  /* 007159e0 MOV EAX,0x104 */
    c->eip = 0x7159e5u; recomp_jump(c, 0x7159e8u); return;  /* 007159e5 JMP 0x7159e8 */
}
__attribute__((noinline)) void fn_007159e7(X86 *RECOMP_CTX c) {
    {   /* 007159e7 INC EAX */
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
    c->eip = 0x7159e7u; recomp_jump(c, 0x7159e8u); return;
}
__attribute__((noinline)) void fn_007159e8(X86 *RECOMP_CTX c) {
    {   /* 007159e8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007159e9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x30u);  /* 007159ea LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 007159ee PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007159ef CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7159f4u);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x7159efu; recomp_jump(c, 0x7159f4u); return;
}
__attribute__((noinline)) void fn_007159f4(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0x103u), (uint8_t)(0x0u));  /* 007159f4 MOV byte ptr [EAX + 0x103],0x0 */
    c->r[0] = (c->r[4] + 0x34u);  /* 007159fb LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 007159ff PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715a01 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(c->r[6], (uint8_t)(0x0u));  /* 00715a02 MOV byte ptr [ESI],0x0 */
    {   /* 00715a05 CALL 0x961460 */
        c->r[4] -= 4; wr32(c->r[4], 0x715a0au);
        recomp_call(c, 0x961460u);
    }
    c->eip = 0x715a05u; recomp_jump(c, 0x715a0au); return;
}
__attribute__((noinline)) void fn_00715a0a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00715a0a MOV ESI,EAX */
    c->r[1] = (c->r[6] + 0x1u);  /* 00715a0c LEA ECX,dword ptr [ESI + 0x1] */
    c->r[0] = c->r[1];  /* 00715a0f MOV EAX,ECX */
    {   /* 00715a11 ADD ESP,0x14 */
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
    c->r[7] = (c->r[0] + 0x1u);  /* 00715a14 LEA EDI,dword ptr [EAX + 0x1] */
    c->eip = 0x715a14u; recomp_jump(c, 0x715a17u); return;
}
__attribute__((noinline)) void fn_00715a17(X86 *RECOMP_CTX c) {
L_00715a17: ;
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 00715a17 MOV DL,byte ptr [EAX] */
    {   /* 00715a19 INC EAX */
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
    {   /* 00715a1a TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x00715a17u); }  /* 00715a1c JNE 0x715a17 */
    c->eip = 0x715a1cu; recomp_jump(c, 0x715a1eu); return;
}
__attribute__((noinline)) void fn_00715a1e(X86 *RECOMP_CTX c) {
    {   /* 00715a1e SUB EAX,EDI */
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
    {   /* 00715a20 CMP EAX,0x104 */
        uint32_t a_ = c->r[0], b_ = 0x104u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x715a25u; recomp_jump(c, 0x715a2eu); return; }  /* 00715a25 JB 0x715a2e */
    c->eip = 0x715a25u; recomp_jump(c, 0x715a27u); return;
}
__attribute__((noinline)) void fn_00715a27(X86 *RECOMP_CTX c) {
    c->r[0] = 0x104u;  /* 00715a27 MOV EAX,0x104 */
    c->eip = 0x715a2cu; recomp_jump(c, 0x715a2fu); return;  /* 00715a2c JMP 0x715a2f */
}
__attribute__((noinline)) void fn_00715a2e(X86 *RECOMP_CTX c) {
    {   /* 00715a2e INC EAX */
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
    c->eip = 0x715a2eu; recomp_jump(c, 0x715a2fu); return;
}
__attribute__((noinline)) void fn_00715a2f(X86 *RECOMP_CTX c) {
    {   /* 00715a2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715a30 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x238u);  /* 00715a31 LEA ECX,dword ptr [ESP + 0x238] */
    {   /* 00715a38 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715a39 CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715a3eu);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x715a39u; recomp_jump(c, 0x715a3eu); return;
}
__attribute__((noinline)) void fn_00715a3e(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0x103u), (uint8_t)(0x0u));  /* 00715a3e MOV byte ptr [EAX + 0x103],0x0 */
    {   /* 00715a45 ADD ESP,0xc */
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
    wr8(c->r[6], (uint8_t)(0x0u));  /* 00715a48 MOV byte ptr [ESI],0x0 */
    c->eip = 0x715a48u; recomp_jump(c, 0x715a4bu); return;
}
__attribute__((noinline)) void fn_00715a4b(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x348u));  /* 00715a4b MOV EBP,dword ptr [ESP + 0x348] */
    c->r[2] = rd32(c->r[5]);  /* 00715a52 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 00715a55 MOV ECX,EBP */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00715a57 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 00715a5f CALL dword ptr [EDX + 0x74] */
        uint32_t t_ = rd32((c->r[2] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x715a62u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715a5fu; recomp_jump(c, 0x715a62u); return;
}
__attribute__((noinline)) void fn_00715a62(X86 *RECOMP_CTX c) {
    {   /* 00715a62 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x715a65u; recomp_jump(c, 0x715c03u); return; }  /* 00715a65 JBE 0x715c03 */
    c->eip = 0x715a65u; recomp_jump(c, 0x715a6bu); return;
}
__attribute__((noinline)) void fn_00715a6b(X86 *RECOMP_CTX c) {
    c->eip = 0x715a6bu; recomp_jump(c, 0x715a70u); return;  /* 00715a6b JMP 0x715a70 */
}
__attribute__((noinline)) void fn_00715a70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00715a70 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[3] = rd32((c->r[0] + 0x64u));  /* 00715a74 MOV EBX,dword ptr [EAX + 0x64] */
    {   /* 00715a77 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 00715a79 MOV dword ptr [ESP + 0x14],EBX */
    if (c->eflags_zf) { c->eip = 0x715a7du; recomp_jump(c, 0x715a89u); return; }  /* 00715a7d JE 0x715a89 */
    c->eip = 0x715a7du; recomp_jump(c, 0x715a7fu); return;
}
__attribute__((noinline)) void fn_00715a7f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x4u);  /* 00715a7f LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 00715a82 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715a83 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x715a89u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715a83u; recomp_jump(c, 0x715a89u); return;
}
__attribute__((noinline)) void fn_00715a89(X86 *RECOMP_CTX c) {
    c->r[0] = 0xffffu;  /* 00715a89 MOV EAX,0xffff */
    wr16((c->r[4] + 0x18u), (uint16_t)((uint16_t)c->r[0]));  /* 00715a8e MOV word ptr [ESP + 0x18],AX */
    wr16((c->r[4] + 0x1au), (uint16_t)((uint16_t)c->r[0]));  /* 00715a93 MOV word ptr [ESP + 0x1a],AX */
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[0]));  /* 00715a98 MOV word ptr [ESP + 0x1c],AX */
    wr16((c->r[4] + 0x1eu), (uint16_t)((uint16_t)c->r[0]));  /* 00715a9d MOV word ptr [ESP + 0x1e],AX */
    wr16((c->r[4] + 0x20u), (uint16_t)((uint16_t)c->r[0]));  /* 00715aa2 MOV word ptr [ESP + 0x20],AX */
    c->r[2] = (c->r[4] + 0x12cu);  /* 00715aa7 LEA EDX,dword ptr [ESP + 0x12c] */
    {   /* 00715aae PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00715aaf MOV ECX,EBX */
    wr32((c->r[4] + 0x340u), (uint32_t)(0x1u));  /* 00715ab1 MOV dword ptr [ESP + 0x340],0x1 */
    {   /* 00715abc CALL 0x711ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715ac1u);
        recomp_call(c, 0x711ba0u);
    }
    c->eip = 0x715abcu; recomp_jump(c, 0x715ac1u); return;
}
__attribute__((noinline)) void fn_00715ac1(X86 *RECOMP_CTX c) {
    wr16((c->r[4] + 0x18u), (uint16_t)((uint16_t)c->r[0]));  /* 00715ac1 MOV word ptr [ESP + 0x18],AX */
    c->r[7] = 0xa3cc3cu;  /* 00715ac6 MOV EDI,0xa3cc3c */
    c->r[6] = (c->r[4] + 0x28u);  /* 00715acb LEA ESI,dword ptr [ESP + 0x28] */
    c->r[1] = 0x5u;  /* 00715acf MOV ECX,0x5 */
    {   /* 00715ad4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    repe_cmpsb(c);  /* 00715ad6 CMPSB.REPE */
    if (!c->eflags_zf) { c->eip = 0x715ad8u; recomp_jump(c, 0x715aeeu); return; }  /* 00715ad8 JNE 0x715aee */
    c->eip = 0x715ad8u; recomp_jump(c, 0x715adau); return;
}
__attribute__((noinline)) void fn_00715ada(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x230u);  /* 00715ada LEA ECX,dword ptr [ESP + 0x230] */
    {   /* 00715ae1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00715ae2 MOV ECX,EBX */
    {   /* 00715ae4 CALL 0x711ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715ae9u);
        recomp_call(c, 0x711ba0u);
    }
    c->eip = 0x715ae4u; recomp_jump(c, 0x715ae9u); return;
}
__attribute__((noinline)) void fn_00715ae9(X86 *RECOMP_CTX c) {
    wr16((c->r[4] + 0x1au), (uint16_t)((uint16_t)c->r[0]));  /* 00715ae9 MOV word ptr [ESP + 0x1a],AX */
    c->eip = 0x715ae9u; recomp_jump(c, 0x715aeeu); return;
}
__attribute__((noinline)) void fn_00715aee(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00715aee MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 00715af1 MOV ECX,EBP */
    {   /* 00715af3 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x715af6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715af3u; recomp_jump(c, 0x715af6u); return;
}
__attribute__((noinline)) void fn_00715af6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 00715af6 MOV EAX,dword ptr [EAX] */
    {   /* 00715af8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x715afau; recomp_jump(c, 0x715b08u); return; }  /* 00715afa JNE 0x715b08 */
    c->eip = 0x715afau; recomp_jump(c, 0x715afcu); return;
}
__attribute__((noinline)) void fn_00715afc(X86 *RECOMP_CTX c) {
    c->r[7] = 0xffffu;  /* 00715afc MOV EDI,0xffff */
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[7]));  /* 00715b01 MOV word ptr [ESP + 0x1c],DI */
    c->eip = 0x715b06u; recomp_jump(c, 0x715b1au); return;  /* 00715b06 JMP 0x715b1a */
}
__attribute__((noinline)) void fn_00715b08(X86 *RECOMP_CTX c) {
    {   /* 00715b08 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00715b09 MOV ECX,EBX */
    {   /* 00715b0b CALL 0x711ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715b10u);
        recomp_call(c, 0x711ba0u);
    }
    c->eip = 0x715b0bu; recomp_jump(c, 0x715b10u); return;
}
__attribute__((noinline)) void fn_00715b10(X86 *RECOMP_CTX c) {
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[0]));  /* 00715b10 MOV word ptr [ESP + 0x1c],AX */
    c->r[7] = 0xffffu;  /* 00715b15 MOV EDI,0xffff */
    c->eip = 0x715b15u; recomp_jump(c, 0x715b1au); return;
}
__attribute__((noinline)) void fn_00715b1a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 00715b1a MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 00715b1d MOV ECX,EBP */
    {   /* 00715b1f CALL dword ptr [EAX + 0x8c] */
        uint32_t t_ = rd32((c->r[0] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x715b25u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715b1fu; recomp_jump(c, 0x715b25u); return;
}
__attribute__((noinline)) void fn_00715b25(X86 *RECOMP_CTX c) {
    {   /* 00715b25 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x715b27u; recomp_jump(c, 0x715b30u); return; }  /* 00715b27 JNE 0x715b30 */
    c->eip = 0x715b27u; recomp_jump(c, 0x715b29u); return;
}
__attribute__((noinline)) void fn_00715b29(X86 *RECOMP_CTX c) {
    wr16((c->r[4] + 0x1eu), (uint16_t)((uint16_t)c->r[7]));  /* 00715b29 MOV word ptr [ESP + 0x1e],DI */
    c->eip = 0x715b2eu; recomp_jump(c, 0x715b3du); return;  /* 00715b2e JMP 0x715b3d */
}
__attribute__((noinline)) void fn_00715b30(X86 *RECOMP_CTX c) {
    {   /* 00715b30 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00715b31 MOV ECX,EBX */
    {   /* 00715b33 CALL 0x711ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715b38u);
        recomp_call(c, 0x711ba0u);
    }
    c->eip = 0x715b33u; recomp_jump(c, 0x715b38u); return;
}
__attribute__((noinline)) void fn_00715b38(X86 *RECOMP_CTX c) {
    wr16((c->r[4] + 0x1eu), (uint16_t)((uint16_t)c->r[0]));  /* 00715b38 MOV word ptr [ESP + 0x1e],AX */
    c->eip = 0x715b38u; recomp_jump(c, 0x715b3du); return;
}
__attribute__((noinline)) void fn_00715b3d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 00715b3d MOV ESI,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[5]);  /* 00715b41 MOV EDX,dword ptr [EBP] */
    {   /* 00715b44 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00715b45 MOV ECX,EBP */
    {   /* 00715b47 CALL dword ptr [EDX + 0x78] */
        uint32_t t_ = rd32((c->r[2] + 0x78u));
        c->r[4] -= 4; wr32(c->r[4], 0x715b4au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715b47u; recomp_jump(c, 0x715b4au); return;
}
__attribute__((noinline)) void fn_00715b4a(X86 *RECOMP_CTX c) {
    {   /* 00715b4a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x715b4cu; recomp_jump(c, 0x715b55u); return; }  /* 00715b4c JNE 0x715b55 */
    c->eip = 0x715b4cu; recomp_jump(c, 0x715b4eu); return;
}
__attribute__((noinline)) void fn_00715b4e(X86 *RECOMP_CTX c) {
    wr16((c->r[4] + 0x20u), (uint16_t)((uint16_t)c->r[7]));  /* 00715b4e MOV word ptr [ESP + 0x20],DI */
    c->eip = 0x715b53u; recomp_jump(c, 0x715b62u); return;  /* 00715b53 JMP 0x715b62 */
}
__attribute__((noinline)) void fn_00715b55(X86 *RECOMP_CTX c) {
    {   /* 00715b55 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00715b56 MOV ECX,EBX */
    {   /* 00715b58 CALL 0x711ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715b5du);
        recomp_call(c, 0x711ba0u);
    }
    c->eip = 0x715b58u; recomp_jump(c, 0x715b5du); return;
}
__attribute__((noinline)) void fn_00715b5d(X86 *RECOMP_CTX c) {
    wr16((c->r[4] + 0x20u), (uint16_t)((uint16_t)c->r[0]));  /* 00715b5d MOV word ptr [ESP + 0x20],AX */
    c->eip = 0x715b5du; recomp_jump(c, 0x715b62u); return;
}
__attribute__((noinline)) void fn_00715b62(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 00715b62 MOV EAX,dword ptr [EBP] */
    {   /* 00715b65 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00715b66 MOV ECX,EBP */
    {   /* 00715b68 CALL dword ptr [EAX + 0x80] */
        uint32_t t_ = rd32((c->r[0] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x715b6eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715b68u; recomp_jump(c, 0x715b6eu); return;
}
__attribute__((noinline)) void fn_00715b6e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 00715b6e MOV ESI,dword ptr [ESP + 0x24] */
    c->r[1] = (c->r[4] + 0x14u);  /* 00715b72 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 00715b76 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715b77 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715b78 MOV ECX,ESI */
    {   /* 00715b7a CALL 0x714c80 */
        c->r[4] -= 4; wr32(c->r[4], 0x715b7fu);
        recomp_call(c, 0x714c80u);
    }
    c->eip = 0x715b7au; recomp_jump(c, 0x715b7fu); return;
}
__attribute__((noinline)) void fn_00715b7f(X86 *RECOMP_CTX c) {
    {   /* 00715b7f CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x715b82u; recomp_jump(c, 0x715c20u); return; }  /* 00715b82 JE 0x715c20 */
    c->eip = 0x715b82u; recomp_jump(c, 0x715b88u); return;
}
__attribute__((noinline)) void fn_00715b88(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x14u));  /* 00715b88 MOV EDX,dword ptr [ESI + 0x14] */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 00715b8b SHL EAX,0x4 */
    c->r[6] = rd32((c->r[0] + c->r[2] + 0x4u));  /* 00715b8e MOV ESI,dword ptr [EAX + EDX*0x1 + 0x4] */
    {   /* 00715b92 CMP ESI,EBP */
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
    c->r[7] = (c->r[0] + c->r[2] + 0x4u);  /* 00715b94 LEA EDI,dword ptr [EAX + EDX*0x1 + 0x4] */
    if (c->eflags_zf) { c->eip = 0x715b98u; recomp_jump(c, 0x715bc4u); return; }  /* 00715b98 JE 0x715bc4 */
    c->eip = 0x715b98u; recomp_jump(c, 0x715b9au); return;
}
__attribute__((noinline)) void fn_00715b9a(X86 *RECOMP_CTX c) {
    {   /* 00715b9a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x715b9cu; recomp_jump(c, 0x715bb8u); return; }  /* 00715b9c JE 0x715bb8 */
    c->eip = 0x715b9cu; recomp_jump(c, 0x715b9eu); return;
}
__attribute__((noinline)) void fn_00715b9e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00715b9e LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00715ba1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715ba2 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x715ba8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715ba2u; recomp_jump(c, 0x715ba8u); return;
}
__attribute__((noinline)) void fn_00715ba8(X86 *RECOMP_CTX c) {
    {   /* 00715ba8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x715baau; recomp_jump(c, 0x715bb8u); return; }  /* 00715baa JNE 0x715bb8 */
    c->eip = 0x715baau; recomp_jump(c, 0x715bacu); return;
}
__attribute__((noinline)) void fn_00715bac(X86 *RECOMP_CTX c) {
    {   /* 00715bac TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x715baeu; recomp_jump(c, 0x715bb8u); return; }  /* 00715bae JE 0x715bb8 */
    c->eip = 0x715baeu; recomp_jump(c, 0x715bb0u); return;
}
__attribute__((noinline)) void fn_00715bb0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00715bb0 MOV EDX,dword ptr [ESI] */
    {   /* 00715bb2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715bb4 MOV ECX,ESI */
    {   /* 00715bb6 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x715bb8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715bb6u; recomp_jump(c, 0x715bb8u); return;
}
__attribute__((noinline)) void fn_00715bb8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x4u);  /* 00715bb8 LEA EAX,dword ptr [EBP + 0x4] */
    {   /* 00715bbb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[7], (uint32_t)(c->r[5]));  /* 00715bbc MOV dword ptr [EDI],EBP */
    {   /* 00715bbe CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x715bc4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715bbeu; recomp_jump(c, 0x715bc4u); return;
}
__attribute__((noinline)) void fn_00715bc4(X86 *RECOMP_CTX c) {
    {   /* 00715bc4 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x33cu), (uint32_t)(0xffffffffu));  /* 00715bc6 MOV dword ptr [ESP + 0x33c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x715bd1u; recomp_jump(c, 0x715be9u); return; }  /* 00715bd1 JE 0x715be9 */
    c->eip = 0x715bd1u; recomp_jump(c, 0x715bd3u); return;
}
__attribute__((noinline)) void fn_00715bd3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x4u);  /* 00715bd3 LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 00715bd6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715bd7 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x715bddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715bd7u; recomp_jump(c, 0x715bddu); return;
}
__attribute__((noinline)) void fn_00715bdd(X86 *RECOMP_CTX c) {
    {   /* 00715bdd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x715bdfu; recomp_jump(c, 0x715be9u); return; }  /* 00715bdf JNE 0x715be9 */
    c->eip = 0x715bdfu; recomp_jump(c, 0x715be1u); return;
}
__attribute__((noinline)) void fn_00715be1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 00715be1 MOV EDX,dword ptr [EBX] */
    {   /* 00715be3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00715be5 MOV ECX,EBX */
    {   /* 00715be7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x715be9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715be7u; recomp_jump(c, 0x715be9u); return;
}
__attribute__((noinline)) void fn_00715be9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 00715be9 MOV ESI,dword ptr [ESP + 0x10] */
    c->r[0] = rd32(c->r[5]);  /* 00715bed MOV EAX,dword ptr [EBP] */
    {   /* 00715bf0 INC ESI */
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
    c->r[1] = c->r[5];  /* 00715bf1 MOV ECX,EBP */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 00715bf3 MOV dword ptr [ESP + 0x10],ESI */
    {   /* 00715bf7 CALL dword ptr [EAX + 0x74] */
        uint32_t t_ = rd32((c->r[0] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x715bfau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715bf7u; recomp_jump(c, 0x715bfau); return;
}
__attribute__((noinline)) void fn_00715bfa(X86 *RECOMP_CTX c) {
    {   /* 00715bfa CMP SI,AX */
        uint32_t a_ = (uint16_t)c->r[6], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x715bfdu; recomp_jump(c, 0x715a70u); return; }  /* 00715bfd JB 0x715a70 */
    c->eip = 0x715bfdu; recomp_jump(c, 0x715c03u); return;
}
__attribute__((noinline)) void fn_00715c03(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00715c03 MOV AL,0x1 */
    c->eip = 0x715c03u; recomp_jump(c, 0x715c05u); return;
}
__attribute__((noinline)) void fn_00715c05(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x334u));  /* 00715c05 MOV ECX,dword ptr [ESP + 0x334] */
    {   /* 00715c0c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00715c0d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00715c0e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00715c0f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00715c10 MOV dword ptr FS:[0x0],ECX */
    {   /* 00715c17 ADD ESP,0x330 */
        uint32_t a_ = c->r[4], b_ = 0x330u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00715c1d RET 0x8 */
}
__attribute__((noinline)) void fn_00715c20(X86 *RECOMP_CTX c) {
    {   /* 00715c20 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x33cu), (uint32_t)(0xffffffffu));  /* 00715c22 MOV dword ptr [ESP + 0x33c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x715c2du; recomp_jump(c, 0x715c45u); return; }  /* 00715c2d JE 0x715c45 */
    c->eip = 0x715c2du; recomp_jump(c, 0x715c2fu); return;
}
__attribute__((noinline)) void fn_00715c2f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x4u);  /* 00715c2f LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 00715c32 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715c33 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x715c39u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715c33u; recomp_jump(c, 0x715c39u); return;
}
__attribute__((noinline)) void fn_00715c39(X86 *RECOMP_CTX c) {
    {   /* 00715c39 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x715c3bu; recomp_jump(c, 0x715c45u); return; }  /* 00715c3b JNE 0x715c45 */
    c->eip = 0x715c3bu; recomp_jump(c, 0x715c3du); return;
}
__attribute__((noinline)) void fn_00715c3d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 00715c3d MOV EDX,dword ptr [EBX] */
    {   /* 00715c3f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00715c41 MOV ECX,EBX */
    {   /* 00715c43 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x715c45u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x715c43u; recomp_jump(c, 0x715c45u); return;
}
__attribute__((noinline)) void fn_00715c45(X86 *RECOMP_CTX c) {
    {   /* 00715c45 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x715c47u; recomp_jump(c, 0x715c05u); return;  /* 00715c47 JMP 0x715c05 */
}
__attribute__((noinline)) void fn_00715c50(X86 *RECOMP_CTX c) {
    {   /* 00715c50 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715c51 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00715c52 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 00715c56 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715c57 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00715c58 MOV EDI,ECX */
    {   /* 00715c5a CALL 0x6f1410 */
        c->r[4] -= 4; wr32(c->r[4], 0x715c5fu);
        recomp_call(c, 0x6f1410u);
    }
    c->eip = 0x715c5au; recomp_jump(c, 0x715c5fu); return;
}
__attribute__((noinline)) void fn_00715c5f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb486c4u);  /* 00715c5f MOV EAX,dword ptr [0xb486c4] */
    {   /* 00715c64 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715c65 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x715c6au);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x715c65u; recomp_jump(c, 0x715c6au); return;
}
__attribute__((noinline)) void fn_00715c6a(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00715c6a MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00715c6e MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00715c72 ADD ESP,0x4 */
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
    {   /* 00715c75 CMP EBX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00715c77 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x715c7bu; recomp_jump(c, 0x715c8bu); return; }  /* 00715c7b JB 0x715c8b */
    c->eip = 0x715c7bu; recomp_jump(c, 0x715c7du); return;
}
__attribute__((noinline)) void fn_00715c7d(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00715c7d MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00715c81 ADD EDX,EBX */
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
    {   /* 00715c83 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715c84 MOV ECX,ESI */
    {   /* 00715c86 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x715c8bu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x715c86u; recomp_jump(c, 0x715c8bu); return;
}
__attribute__((noinline)) void fn_00715c8b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00715c8b LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00715c8f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715c90 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715c91 MOV ECX,ESI */
    {   /* 00715c93 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715c98u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x715c93u; recomp_jump(c, 0x715c98u); return;
}
__attribute__((noinline)) void fn_00715c98(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x44u));  /* 00715c98 MOV ECX,dword ptr [EDI + 0x44] */
    {   /* 00715c9b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715c9c PUSH 0xa3cc8c */
        uint32_t v_ = 0xa3cc8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715ca1 CALL 0x711ac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715ca6u);
        recomp_call(c, 0x711ac0u);
    }
    c->eip = 0x715ca1u; recomp_jump(c, 0x715ca6u); return;
}
__attribute__((noinline)) void fn_00715ca6(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00715ca6 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00715caa MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00715cae ADD ESP,0x8 */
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
    {   /* 00715cb1 CMP EBX,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00715cb3 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x715cb7u; recomp_jump(c, 0x715cc7u); return; }  /* 00715cb7 JB 0x715cc7 */
    c->eip = 0x715cb7u; recomp_jump(c, 0x715cb9u); return;
}
__attribute__((noinline)) void fn_00715cb9(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00715cb9 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00715cbd ADD EAX,EBX */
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
    {   /* 00715cbf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715cc0 MOV ECX,ESI */
    {   /* 00715cc2 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x715cc7u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x715cc2u; recomp_jump(c, 0x715cc7u); return;
}
__attribute__((noinline)) void fn_00715cc7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00715cc7 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00715ccb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715ccc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715ccd MOV ECX,ESI */
    {   /* 00715ccf CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715cd4u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x715ccfu; recomp_jump(c, 0x715cd4u); return;
}
__attribute__((noinline)) void fn_00715cd4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0xcu));  /* 00715cd4 MOV EDX,dword ptr [EDI + 0xc] */
    {   /* 00715cd7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715cd8 PUSH 0xa3cc80 */
        uint32_t v_ = 0xa3cc80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715cdd CALL 0x70c260 */
        c->r[4] -= 4; wr32(c->r[4], 0x715ce2u);
        recomp_call(c, 0x70c260u);
    }
    c->eip = 0x715cddu; recomp_jump(c, 0x715ce2u); return;
}
__attribute__((noinline)) void fn_00715ce2(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00715ce2 MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00715ce6 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00715cea MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 00715cee ADD ESP,0x8 */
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
    {   /* 00715cf1 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x715cf3u; recomp_jump(c, 0x715d03u); return; }  /* 00715cf3 JB 0x715d03 */
    c->eip = 0x715cf3u; recomp_jump(c, 0x715cf5u); return;
}
__attribute__((noinline)) void fn_00715cf5(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00715cf5 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 00715cf9 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 00715cfb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715cfc MOV ECX,ESI */
    {   /* 00715cfe CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x715d03u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x715cfeu; recomp_jump(c, 0x715d03u); return;
}
__attribute__((noinline)) void fn_00715d03(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 00715d03 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00715d07 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715d08 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715d09 MOV ECX,ESI */
    {   /* 00715d0b CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715d10u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x715d0bu; recomp_jump(c, 0x715d10u); return;
}
__attribute__((noinline)) void fn_00715d10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x1cu));  /* 00715d10 MOV EAX,dword ptr [EDI + 0x1c] */
    {   /* 00715d13 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715d14 PUSH 0xa3cc78 */
        uint32_t v_ = 0xa3cc78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715d19 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715d1eu);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x715d19u; recomp_jump(c, 0x715d1eu); return;
}
__attribute__((noinline)) void fn_00715d1e(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00715d1e MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00715d22 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00715d26 ADD ESP,0x8 */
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
    {   /* 00715d29 CMP EBX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00715d2b MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x715d2fu; recomp_jump(c, 0x715d3fu); return; }  /* 00715d2f JB 0x715d3f */
    c->eip = 0x715d2fu; recomp_jump(c, 0x715d31u); return;
}
__attribute__((noinline)) void fn_00715d31(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00715d31 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00715d35 ADD EDX,EBX */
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
    {   /* 00715d37 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715d38 MOV ECX,ESI */
    {   /* 00715d3a CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x715d3fu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x715d3au; recomp_jump(c, 0x715d3fu); return;
}
__attribute__((noinline)) void fn_00715d3f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00715d3f LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00715d43 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715d44 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715d45 MOV ECX,ESI */
    {   /* 00715d47 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715d4cu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x715d47u; recomp_jump(c, 0x715d4cu); return;
}
__attribute__((noinline)) void fn_00715d4c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 00715d4c MOV ECX,dword ptr [EDI + 0x24] */
    {   /* 00715d4f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715d50 PUSH 0xa3cc6c */
        uint32_t v_ = 0xa3cc6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715d55 CALL 0x725030 */
        c->r[4] -= 4; wr32(c->r[4], 0x715d5au);
        recomp_call(c, 0x725030u);
    }
    c->eip = 0x715d55u; recomp_jump(c, 0x715d5au); return;
}
__attribute__((noinline)) void fn_00715d5a(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00715d5a MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00715d5e MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00715d62 ADD ESP,0x8 */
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
    {   /* 00715d65 CMP EBX,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00715d67 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x715d6bu; recomp_jump(c, 0x715d7bu); return; }  /* 00715d6b JB 0x715d7b */
    c->eip = 0x715d6bu; recomp_jump(c, 0x715d6du); return;
}
__attribute__((noinline)) void fn_00715d6d(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00715d6d MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00715d71 ADD EAX,EBX */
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
    {   /* 00715d73 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715d74 MOV ECX,ESI */
    {   /* 00715d76 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x715d7bu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x715d76u; recomp_jump(c, 0x715d7bu); return;
}
__attribute__((noinline)) void fn_00715d7b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00715d7b LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00715d7f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715d80 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715d81 MOV ECX,ESI */
    {   /* 00715d83 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715d88u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x715d83u; recomp_jump(c, 0x715d88u); return;
}
__attribute__((noinline)) void fn_00715d88(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x28u));  /* 00715d88 MOV EDX,dword ptr [EDI + 0x28] */
    {   /* 00715d8b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715d8c PUSH 0xa3cc64 */
        uint32_t v_ = 0xa3cc64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715d91 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715d96u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x715d91u; recomp_jump(c, 0x715d96u); return;
}
__attribute__((noinline)) void fn_00715d96(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00715d96 MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00715d9a MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00715d9e MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 00715da2 ADD ESP,0x8 */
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
    {   /* 00715da5 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x715da7u; recomp_jump(c, 0x715db7u); return; }  /* 00715da7 JB 0x715db7 */
    c->eip = 0x715da7u; recomp_jump(c, 0x715da9u); return;
}
__attribute__((noinline)) void fn_00715da9(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00715da9 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 00715dad ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 00715daf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715db0 MOV ECX,ESI */
    {   /* 00715db2 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x715db7u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x715db2u; recomp_jump(c, 0x715db7u); return;
}
__attribute__((noinline)) void fn_00715db7(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 00715db7 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00715dbb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715dbc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715dbd MOV ECX,ESI */
    {   /* 00715dbf CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715dc4u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x715dbfu; recomp_jump(c, 0x715dc4u); return;
}
__attribute__((noinline)) void fn_00715dc4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x2cu));  /* 00715dc4 MOV EAX,dword ptr [EDI + 0x2c] */
    {   /* 00715dc7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715dc8 PUSH 0xa0db50 */
        uint32_t v_ = 0xa0db50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715dcd CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715dd2u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x715dcdu; recomp_jump(c, 0x715dd2u); return;
}
__attribute__((noinline)) void fn_00715dd2(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00715dd2 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00715dd6 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00715dda ADD ESP,0x8 */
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
    {   /* 00715ddd CMP EBX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00715ddf MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x715de3u; recomp_jump(c, 0x715df3u); return; }  /* 00715de3 JB 0x715df3 */
    c->eip = 0x715de3u; recomp_jump(c, 0x715de5u); return;
}
__attribute__((noinline)) void fn_00715de5(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00715de5 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00715de9 ADD EDX,EBX */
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
    {   /* 00715deb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715dec MOV ECX,ESI */
    {   /* 00715dee CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x715df3u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x715deeu; recomp_jump(c, 0x715df3u); return;
}
__attribute__((noinline)) void fn_00715df3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00715df3 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00715df7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715df8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715df9 MOV ECX,ESI */
    {   /* 00715dfb CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715e00u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x715dfbu; recomp_jump(c, 0x715e00u); return;
}
__attribute__((noinline)) void fn_00715e00(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 00715e00 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 00715e03 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715e04 PUSH 0xa0db4c */
        uint32_t v_ = 0xa0db4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715e09 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715e0eu);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x715e09u; recomp_jump(c, 0x715e0eu); return;
}
__attribute__((noinline)) void fn_00715e0e(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00715e0e MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00715e12 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00715e16 ADD ESP,0x8 */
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
    {   /* 00715e19 CMP EBX,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00715e1b MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x715e1fu; recomp_jump(c, 0x715e2fu); return; }  /* 00715e1f JB 0x715e2f */
    c->eip = 0x715e1fu; recomp_jump(c, 0x715e21u); return;
}
__attribute__((noinline)) void fn_00715e21(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00715e21 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00715e25 ADD EAX,EBX */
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
    {   /* 00715e27 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715e28 MOV ECX,ESI */
    {   /* 00715e2a CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x715e2fu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x715e2au; recomp_jump(c, 0x715e2fu); return;
}
__attribute__((noinline)) void fn_00715e2f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00715e2f LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00715e33 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715e34 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715e35 MOV ECX,ESI */
    {   /* 00715e37 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715e3cu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x715e37u; recomp_jump(c, 0x715e3cu); return;
}
__attribute__((noinline)) void fn_00715e3c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x34u));  /* 00715e3c MOV EDX,dword ptr [EDI + 0x34] */
    {   /* 00715e3f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715e40 PUSH 0xa3cc5c */
        uint32_t v_ = 0xa3cc5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715e45 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715e4au);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x715e45u; recomp_jump(c, 0x715e4au); return;
}
__attribute__((noinline)) void fn_00715e4a(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00715e4a MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00715e4e MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00715e52 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 00715e56 ADD ESP,0x8 */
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
    {   /* 00715e59 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x715e5bu; recomp_jump(c, 0x715e6bu); return; }  /* 00715e5b JB 0x715e6b */
    c->eip = 0x715e5bu; recomp_jump(c, 0x715e5du); return;
}
__attribute__((noinline)) void fn_00715e5d(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00715e5d MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 00715e61 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 00715e63 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715e64 MOV ECX,ESI */
    {   /* 00715e66 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x715e6bu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x715e66u; recomp_jump(c, 0x715e6bu); return;
}
__attribute__((noinline)) void fn_00715e6b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 00715e6b LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00715e6f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715e70 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715e71 MOV ECX,ESI */
    {   /* 00715e73 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715e78u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x715e73u; recomp_jump(c, 0x715e78u); return;
}
__attribute__((noinline)) void fn_00715e78(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x48u));  /* 00715e78 MOV EAX,dword ptr [EDI + 0x48] */
    {   /* 00715e7b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715e7c PUSH 0x9f1ebc */
        uint32_t v_ = 0x9f1ebcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715e81 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715e86u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x715e81u; recomp_jump(c, 0x715e86u); return;
}
__attribute__((noinline)) void fn_00715e86(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00715e86 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00715e8a MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00715e8e ADD ESP,0x8 */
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
    {   /* 00715e91 CMP EBX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00715e93 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x715e97u; recomp_jump(c, 0x715ea7u); return; }  /* 00715e97 JB 0x715ea7 */
    c->eip = 0x715e97u; recomp_jump(c, 0x715e99u); return;
}
__attribute__((noinline)) void fn_00715e99(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00715e99 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00715e9d ADD EDX,EBX */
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
    {   /* 00715e9f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715ea0 MOV ECX,ESI */
    {   /* 00715ea2 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x715ea7u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x715ea2u; recomp_jump(c, 0x715ea7u); return;
}
__attribute__((noinline)) void fn_00715ea7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00715ea7 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00715eab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715eac PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715ead MOV ECX,ESI */
    {   /* 00715eaf CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715eb4u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x715eafu; recomp_jump(c, 0x715eb4u); return;
}
__attribute__((noinline)) void fn_00715eb4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4cu));  /* 00715eb4 MOV ECX,dword ptr [EDI + 0x4c] */
    {   /* 00715eb7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715eb8 PUSH 0xa0e74c */
        uint32_t v_ = 0xa0e74cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715ebd CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715ec2u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x715ebdu; recomp_jump(c, 0x715ec2u); return;
}
__attribute__((noinline)) void fn_00715ec2(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00715ec2 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00715ec6 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00715eca ADD ESP,0x8 */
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
    {   /* 00715ecd CMP EBX,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00715ecf MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x715ed3u; recomp_jump(c, 0x715ee3u); return; }  /* 00715ed3 JB 0x715ee3 */
    c->eip = 0x715ed3u; recomp_jump(c, 0x715ed5u); return;
}
__attribute__((noinline)) void fn_00715ed5(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00715ed5 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00715ed9 ADD EAX,EBX */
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
    {   /* 00715edb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715edc MOV ECX,ESI */
    {   /* 00715ede CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x715ee3u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x715edeu; recomp_jump(c, 0x715ee3u); return;
}
__attribute__((noinline)) void fn_00715ee3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00715ee3 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00715ee7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715ee8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715ee9 MOV ECX,ESI */
    {   /* 00715eeb CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715ef0u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x715eebu; recomp_jump(c, 0x715ef0u); return;
}
__attribute__((noinline)) void fn_00715ef0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x50u));  /* 00715ef0 MOV EDX,dword ptr [EDI + 0x50] */
    {   /* 00715ef3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715ef4 PUSH 0xa0db4c */
        uint32_t v_ = 0xa0db4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715ef9 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715efeu);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x715ef9u; recomp_jump(c, 0x715efeu); return;
}
__attribute__((noinline)) void fn_00715efe(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00715efe MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00715f02 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00715f06 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 00715f0a ADD ESP,0x8 */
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
    {   /* 00715f0d CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x715f0fu; recomp_jump(c, 0x715f1fu); return; }  /* 00715f0f JB 0x715f1f */
    c->eip = 0x715f0fu; recomp_jump(c, 0x715f11u); return;
}
__attribute__((noinline)) void fn_00715f11(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00715f11 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 00715f15 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 00715f17 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715f18 MOV ECX,ESI */
    {   /* 00715f1a CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x715f1fu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x715f1au; recomp_jump(c, 0x715f1fu); return;
}
__attribute__((noinline)) void fn_00715f1f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 00715f1f LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00715f23 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715f24 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715f25 MOV ECX,ESI */
    {   /* 00715f27 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715f2cu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x715f27u; recomp_jump(c, 0x715f2cu); return;
}
__attribute__((noinline)) void fn_00715f2c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 00715f2c MOV EAX,dword ptr [EDI + 0x38] */
    {   /* 00715f2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715f30 PUSH 0xa3cc50 */
        uint32_t v_ = 0xa3cc50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00715f35 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x715f3au);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x715f35u; recomp_jump(c, 0x715f3au); return;
}
__attribute__((noinline)) void fn_00715f3a(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00715f3a MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00715f3e MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00715f42 ADD ESP,0x8 */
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
    {   /* 00715f45 CMP EBX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00715f47 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x715f4bu; recomp_jump(c, 0x715f5bu); return; }  /* 00715f4b JB 0x715f5b */
    c->eip = 0x715f4bu; recomp_jump(c, 0x715f4du); return;
}
__attribute__((noinline)) void fn_00715f4d(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00715f4d MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00715f51 ADD EDX,EBX */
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
    {   /* 00715f53 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00715f54 MOV ECX,ESI */
    {   /* 00715f56 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x715f5bu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x715f56u; recomp_jump(c, 0x715f5bu); return;
}
bool unit_007157f0(X86* c, uint32_t va) {
    switch (va) {
    case 0x7157f0: fn_007157f0(c); return true;
    case 0x715808: fn_00715808(c); return true;
    case 0x715810: fn_00715810(c); return true;
    case 0x715818: fn_00715818(c); return true;
    case 0x715825: fn_00715825(c); return true;
    case 0x715830: fn_00715830(c); return true;
    case 0x715834: fn_00715834(c); return true;
    case 0x71583c: fn_0071583c(c); return true;
    case 0x715841: fn_00715841(c); return true;
    case 0x71584a: fn_0071584a(c); return true;
    case 0x715853: fn_00715853(c); return true;
    case 0x71585e: fn_0071585e(c); return true;
    case 0x715869: fn_00715869(c); return true;
    case 0x71586d: fn_0071586d(c); return true;
    case 0x715874: fn_00715874(c); return true;
    case 0x715876: fn_00715876(c); return true;
    case 0x71587d: fn_0071587d(c); return true;
    case 0x71588a: fn_0071588a(c); return true;
    case 0x7158a2: fn_007158a2(c); return true;
    case 0x7158a6: fn_007158a6(c); return true;
    case 0x7158b0: fn_007158b0(c); return true;
    case 0x7158b4: fn_007158b4(c); return true;
    case 0x7158b8: fn_007158b8(c); return true;
    case 0x7158c0: fn_007158c0(c); return true;
    case 0x7158ca: fn_007158ca(c); return true;
    case 0x7158d4: fn_007158d4(c); return true;
    case 0x7158da: fn_007158da(c); return true;
    case 0x7158de: fn_007158de(c); return true;
    case 0x7158fd: fn_007158fd(c); return true;
    case 0x715901: fn_00715901(c); return true;
    case 0x71590d: fn_0071590d(c); return true;
    case 0x715917: fn_00715917(c); return true;
    case 0x71591b: fn_0071591b(c); return true;
    case 0x715923: fn_00715923(c); return true;
    case 0x715940: fn_00715940(c); return true;
    case 0x715970: fn_00715970(c); return true;
    case 0x715977: fn_00715977(c); return true;
    case 0x715980: fn_00715980(c); return true;
    case 0x715987: fn_00715987(c); return true;
    case 0x715988: fn_00715988(c); return true;
    case 0x715997: fn_00715997(c); return true;
    case 0x7159ba: fn_007159ba(c); return true;
    case 0x7159c7: fn_007159c7(c); return true;
    case 0x7159d0: fn_007159d0(c); return true;
    case 0x7159d7: fn_007159d7(c); return true;
    case 0x7159e0: fn_007159e0(c); return true;
    case 0x7159e7: fn_007159e7(c); return true;
    case 0x7159e8: fn_007159e8(c); return true;
    case 0x7159f4: fn_007159f4(c); return true;
    case 0x715a0a: fn_00715a0a(c); return true;
    case 0x715a17: fn_00715a17(c); return true;
    case 0x715a1e: fn_00715a1e(c); return true;
    case 0x715a27: fn_00715a27(c); return true;
    case 0x715a2e: fn_00715a2e(c); return true;
    case 0x715a2f: fn_00715a2f(c); return true;
    case 0x715a3e: fn_00715a3e(c); return true;
    case 0x715a4b: fn_00715a4b(c); return true;
    case 0x715a62: fn_00715a62(c); return true;
    case 0x715a6b: fn_00715a6b(c); return true;
    case 0x715a70: fn_00715a70(c); return true;
    case 0x715a7f: fn_00715a7f(c); return true;
    case 0x715a89: fn_00715a89(c); return true;
    case 0x715ac1: fn_00715ac1(c); return true;
    case 0x715ada: fn_00715ada(c); return true;
    case 0x715ae9: fn_00715ae9(c); return true;
    case 0x715aee: fn_00715aee(c); return true;
    case 0x715af6: fn_00715af6(c); return true;
    case 0x715afc: fn_00715afc(c); return true;
    case 0x715b08: fn_00715b08(c); return true;
    case 0x715b10: fn_00715b10(c); return true;
    case 0x715b1a: fn_00715b1a(c); return true;
    case 0x715b25: fn_00715b25(c); return true;
    case 0x715b29: fn_00715b29(c); return true;
    case 0x715b30: fn_00715b30(c); return true;
    case 0x715b38: fn_00715b38(c); return true;
    case 0x715b3d: fn_00715b3d(c); return true;
    case 0x715b4a: fn_00715b4a(c); return true;
    case 0x715b4e: fn_00715b4e(c); return true;
    case 0x715b55: fn_00715b55(c); return true;
    case 0x715b5d: fn_00715b5d(c); return true;
    case 0x715b62: fn_00715b62(c); return true;
    case 0x715b6e: fn_00715b6e(c); return true;
    case 0x715b7f: fn_00715b7f(c); return true;
    case 0x715b88: fn_00715b88(c); return true;
    case 0x715b9a: fn_00715b9a(c); return true;
    case 0x715b9e: fn_00715b9e(c); return true;
    case 0x715ba8: fn_00715ba8(c); return true;
    case 0x715bac: fn_00715bac(c); return true;
    case 0x715bb0: fn_00715bb0(c); return true;
    case 0x715bb8: fn_00715bb8(c); return true;
    case 0x715bc4: fn_00715bc4(c); return true;
    case 0x715bd3: fn_00715bd3(c); return true;
    case 0x715bdd: fn_00715bdd(c); return true;
    case 0x715be1: fn_00715be1(c); return true;
    case 0x715be9: fn_00715be9(c); return true;
    case 0x715bfa: fn_00715bfa(c); return true;
    case 0x715c03: fn_00715c03(c); return true;
    case 0x715c05: fn_00715c05(c); return true;
    case 0x715c20: fn_00715c20(c); return true;
    case 0x715c2f: fn_00715c2f(c); return true;
    case 0x715c39: fn_00715c39(c); return true;
    case 0x715c3d: fn_00715c3d(c); return true;
    case 0x715c45: fn_00715c45(c); return true;
    case 0x715c50: fn_00715c50(c); return true;
    case 0x715c5f: fn_00715c5f(c); return true;
    case 0x715c6a: fn_00715c6a(c); return true;
    case 0x715c7d: fn_00715c7d(c); return true;
    case 0x715c8b: fn_00715c8b(c); return true;
    case 0x715c98: fn_00715c98(c); return true;
    case 0x715ca6: fn_00715ca6(c); return true;
    case 0x715cb9: fn_00715cb9(c); return true;
    case 0x715cc7: fn_00715cc7(c); return true;
    case 0x715cd4: fn_00715cd4(c); return true;
    case 0x715ce2: fn_00715ce2(c); return true;
    case 0x715cf5: fn_00715cf5(c); return true;
    case 0x715d03: fn_00715d03(c); return true;
    case 0x715d10: fn_00715d10(c); return true;
    case 0x715d1e: fn_00715d1e(c); return true;
    case 0x715d31: fn_00715d31(c); return true;
    case 0x715d3f: fn_00715d3f(c); return true;
    case 0x715d4c: fn_00715d4c(c); return true;
    case 0x715d5a: fn_00715d5a(c); return true;
    case 0x715d6d: fn_00715d6d(c); return true;
    case 0x715d7b: fn_00715d7b(c); return true;
    case 0x715d88: fn_00715d88(c); return true;
    case 0x715d96: fn_00715d96(c); return true;
    case 0x715da9: fn_00715da9(c); return true;
    case 0x715db7: fn_00715db7(c); return true;
    case 0x715dc4: fn_00715dc4(c); return true;
    case 0x715dd2: fn_00715dd2(c); return true;
    case 0x715de5: fn_00715de5(c); return true;
    case 0x715df3: fn_00715df3(c); return true;
    case 0x715e00: fn_00715e00(c); return true;
    case 0x715e0e: fn_00715e0e(c); return true;
    case 0x715e21: fn_00715e21(c); return true;
    case 0x715e2f: fn_00715e2f(c); return true;
    case 0x715e3c: fn_00715e3c(c); return true;
    case 0x715e4a: fn_00715e4a(c); return true;
    case 0x715e5d: fn_00715e5d(c); return true;
    case 0x715e6b: fn_00715e6b(c); return true;
    case 0x715e78: fn_00715e78(c); return true;
    case 0x715e86: fn_00715e86(c); return true;
    case 0x715e99: fn_00715e99(c); return true;
    case 0x715ea7: fn_00715ea7(c); return true;
    case 0x715eb4: fn_00715eb4(c); return true;
    case 0x715ec2: fn_00715ec2(c); return true;
    case 0x715ed5: fn_00715ed5(c); return true;
    case 0x715ee3: fn_00715ee3(c); return true;
    case 0x715ef0: fn_00715ef0(c); return true;
    case 0x715efe: fn_00715efe(c); return true;
    case 0x715f11: fn_00715f11(c); return true;
    case 0x715f1f: fn_00715f1f(c); return true;
    case 0x715f2c: fn_00715f2c(c); return true;
    case 0x715f3a: fn_00715f3a(c); return true;
    case 0x715f4d: fn_00715f4d(c); return true;
    default: return false;
    }
}
