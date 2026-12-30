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
__attribute__((noinline)) void fn_008b000a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[7]));  /* 008b000a MOV dword ptr [ESP + 0x58],EDI */
    c->r[0] = rd32((c->r[3] + 0x7cu));  /* 008b000e MOV EAX,dword ptr [EBX + 0x7c] */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 008b0011 MOV ECX,dword ptr [EAX + 0x24] */
    c->r[0] = rd32(c->r[1]);  /* 008b0014 MOV EAX,dword ptr [ECX] */
    {   /* 008b0016 CMP EAX,EDI */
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
    c->r[6] = (c->r[3] + 0x7cu);  /* 008b0018 LEA ESI,dword ptr [EBX + 0x7c] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 008b001b MOV dword ptr [ESP + 0x44],EDI */
    if (c->eflags_zf) { c->eip = 0x8b001fu; recomp_jump(c, 0x8b002cu); return; }  /* 008b001f JE 0x8b002c */
    c->eip = 0x8b001fu; recomp_jump(c, 0x8b0021u); return;
}
__attribute__((noinline)) void fn_008b0021(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x5cu));  /* 008b0021 MOV ECX,dword ptr [EAX + 0x5c] */
    {   /* 008b0024 INC ECX */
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
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[0]));  /* 008b0025 MOV dword ptr [ESP + 0x58],EAX */
    wr32((c->r[0] + 0x5cu), (uint32_t)(c->r[1]));  /* 008b0029 MOV dword ptr [EAX + 0x5c],ECX */
    c->eip = 0x8b0029u; recomp_jump(c, 0x8b002cu); return;
}
__attribute__((noinline)) void fn_008b002c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x58u));  /* 008b002c MOV EDX,dword ptr [ESP + 0x58] */
    c->r[7] = rd32((c->r[2] + 0x4u));  /* 008b0030 MOV EDI,dword ptr [EDX + 0x4] */
    {   /* 008b0033 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x8b0035u; recomp_jump(c, 0x8b006au); return; }  /* 008b0035 JE 0x8b006a */
    c->eip = 0x8b0035u; recomp_jump(c, 0x8b0037u); return;
}
__attribute__((noinline)) void fn_008b0037(X86 *RECOMP_CTX c) {
    {   /* 008b0037 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8b0039u; recomp_jump(c, 0x8b0055u); return; }  /* 008b0039 JE 0x8b0055 */
    c->eip = 0x8b0039u; recomp_jump(c, 0x8b003bu); return;
}
__attribute__((noinline)) void fn_008b003b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008b003b LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008b003e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b003f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8b0045u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8b003fu; recomp_jump(c, 0x8b0045u); return;
}
__attribute__((noinline)) void fn_008b0045(X86 *RECOMP_CTX c) {
    {   /* 008b0045 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8b0047u; recomp_jump(c, 0x8b0055u); return; }  /* 008b0047 JNE 0x8b0055 */
    c->eip = 0x8b0047u; recomp_jump(c, 0x8b0049u); return;
}
__attribute__((noinline)) void fn_008b0049(X86 *RECOMP_CTX c) {
    {   /* 008b0049 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8b004bu; recomp_jump(c, 0x8b0055u); return; }  /* 008b004b JE 0x8b0055 */
    c->eip = 0x8b004bu; recomp_jump(c, 0x8b004du); return;
}
__attribute__((noinline)) void fn_008b004d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008b004d MOV EDX,dword ptr [EDI] */
    {   /* 008b004f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008b0051 MOV ECX,EDI */
    {   /* 008b0053 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8b0055u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8b0053u; recomp_jump(c, 0x8b0055u); return;
}
__attribute__((noinline)) void fn_008b0055(X86 *RECOMP_CTX c) {
    {   /* 008b0055 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x58u));  /* 008b0057 MOV EAX,dword ptr [ESP + 0x58] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 008b005b MOV dword ptr [EAX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x8b005eu; recomp_jump(c, 0x8b006au); return; }  /* 008b005e JE 0x8b006a */
    c->eip = 0x8b005eu; recomp_jump(c, 0x8b0060u); return;
}
__attribute__((noinline)) void fn_008b0060(X86 *RECOMP_CTX c) {
    {   /* 008b0060 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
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
    {   /* 008b0063 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b0064 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8b006au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8b0064u; recomp_jump(c, 0x8b006au); return;
}
__attribute__((noinline)) void fn_008b006a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008b006a MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008b006e TEST dword ptr [ECX + 0x180],0x2000 */
        uint32_t r_ = (rd32((c->r[1] + 0x180u)) & 0x2000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(c->r[6]);  /* 008b0078 MOV ECX,dword ptr [ESI] */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x8b007au; recomp_jump(c, 0x8b008au); return; }  /* 008b007a JBE 0x8b008a */
    c->eip = 0x8b007au; recomp_jump(c, 0x8b007cu); return;
}
__attribute__((noinline)) void fn_008b007c(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x10u)));  /* 008b007c MOVZX EDX,word ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[3] + c->r[2] * 4u + 0x90u));  /* 008b0081 MOV EAX,dword ptr [EBX + EDX*0x4 + 0x90] */
    c->eip = 0x8b0088u; recomp_jump(c, 0x8b0096u); return;  /* 008b0088 JMP 0x8b0096 */
}
__attribute__((noinline)) void fn_008b008a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x10u)));  /* 008b008a MOVZX EAX,word ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[3] + c->r[0] * 4u + 0x8cu));  /* 008b008f MOV EAX,dword ptr [EBX + EAX*0x4 + 0x8c] */
    c->eip = 0x8b008fu; recomp_jump(c, 0x8b0096u); return;
}
__attribute__((noinline)) void fn_008b0096(X86 *RECOMP_CTX c) {
    {   /* 008b0096 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b0097 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8b009cu);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8b0097u; recomp_jump(c, 0x8b009cu); return;
}
__attribute__((noinline)) void fn_008b009c(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0x14u)));  /* 008b009c MOVZX ECX,word ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[6]);  /* 008b00a1 MOV EAX,dword ptr [ESI] */
    c->r[5] = rd32((c->r[3] + c->r[1] * 4u + 0x9cu));  /* 008b00a3 MOV EBP,dword ptr [EBX + ECX*0x4 + 0x9c] */
    c->r[7] = rd32((c->r[0] + 0x44u));  /* 008b00aa MOV EDI,dword ptr [EAX + 0x44] */
    {   /* 008b00ad CMP EDI,EBP */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 008b00af MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_zf) { c->eip = 0x8b00b3u; recomp_jump(c, 0x8b00e8u); return; }  /* 008b00b3 JE 0x8b00e8 */
    c->eip = 0x8b00b3u; recomp_jump(c, 0x8b00b5u); return;
}
__attribute__((noinline)) void fn_008b00b5(X86 *RECOMP_CTX c) {
    {   /* 008b00b5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8b00b7u; recomp_jump(c, 0x8b00d3u); return; }  /* 008b00b7 JE 0x8b00d3 */
    c->eip = 0x8b00b7u; recomp_jump(c, 0x8b00b9u); return;
}
__attribute__((noinline)) void fn_008b00b9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 008b00b9 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 008b00bc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b00bd CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8b00c3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8b00bdu; recomp_jump(c, 0x8b00c3u); return;
}
__attribute__((noinline)) void fn_008b00c3(X86 *RECOMP_CTX c) {
    {   /* 008b00c3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8b00c5u; recomp_jump(c, 0x8b00d3u); return; }  /* 008b00c5 JNE 0x8b00d3 */
    c->eip = 0x8b00c5u; recomp_jump(c, 0x8b00c7u); return;
}
__attribute__((noinline)) void fn_008b00c7(X86 *RECOMP_CTX c) {
    {   /* 008b00c7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8b00c9u; recomp_jump(c, 0x8b00d3u); return; }  /* 008b00c9 JE 0x8b00d3 */
    c->eip = 0x8b00c9u; recomp_jump(c, 0x8b00cbu); return;
}
__attribute__((noinline)) void fn_008b00cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008b00cb MOV EAX,dword ptr [EDI] */
    {   /* 008b00cd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008b00cf MOV ECX,EDI */
    {   /* 008b00d1 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8b00d3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8b00d1u; recomp_jump(c, 0x8b00d3u); return;
}
__attribute__((noinline)) void fn_008b00d3(X86 *RECOMP_CTX c) {
    {   /* 008b00d3 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008b00d5 MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x44u), (uint32_t)(c->r[5]));  /* 008b00d9 MOV dword ptr [ECX + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8b00dcu; recomp_jump(c, 0x8b00e8u); return; }  /* 008b00dc JE 0x8b00e8 */
    c->eip = 0x8b00dcu; recomp_jump(c, 0x8b00deu); return;
}
__attribute__((noinline)) void fn_008b00de(X86 *RECOMP_CTX c) {
    {   /* 008b00de ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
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
    {   /* 008b00e1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b00e2 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8b00e8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8b00e2u; recomp_jump(c, 0x8b00e8u); return;
}
__attribute__((noinline)) void fn_008b00e8(X86 *RECOMP_CTX c) {
    {   /* 008b00e8 CMP word ptr [0xb4f194],0x4 */
        uint32_t ad_ = 0xb4f194u;
        uint32_t a_ = rd16(ad_), b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32(c->r[6]);  /* 008b00f0 MOV EDI,dword ptr [ESI] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008b00f2 MOV EAX,dword ptr [EDI + 0x30] */
    if (!c->eflags_zf) { c->eip = 0x8b00f5u; recomp_jump(c, 0x8b018bu); return; }  /* 008b00f5 JNE 0x8b018b */
    c->eip = 0x8b00f5u; recomp_jump(c, 0x8b00fbu); return;
}
__attribute__((noinline)) void fn_008b00fb(X86 *RECOMP_CTX c) {
    {   /* 008b00fb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8b00fdu; recomp_jump(c, 0x8b0107u); return; }  /* 008b00fd JNE 0x8b0107 */
    c->eip = 0x8b00fdu; recomp_jump(c, 0x8b00ffu); return;
}
__attribute__((noinline)) void fn_008b00ff(X86 *RECOMP_CTX c) {
    {   /* 008b00ff CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8b0104u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8b00ffu; recomp_jump(c, 0x8b0104u); return;
}
__attribute__((noinline)) void fn_008b0104(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008b0104 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8b0104u; recomp_jump(c, 0x8b0107u); return;
}
__attribute__((noinline)) void fn_008b0107(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008b0107 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008b010a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b010c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b010e PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b0110 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8b0115u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8b0110u; recomp_jump(c, 0x8b0115u); return;
}
__attribute__((noinline)) void fn_008b0115(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 008b0115 MOV EDI,dword ptr [ESI] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008b0117 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008b011a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8b011cu; recomp_jump(c, 0x8b0126u); return; }  /* 008b011c JNE 0x8b0126 */
    c->eip = 0x8b011cu; recomp_jump(c, 0x8b011eu); return;
}
__attribute__((noinline)) void fn_008b011e(X86 *RECOMP_CTX c) {
    {   /* 008b011e CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8b0123u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8b011eu; recomp_jump(c, 0x8b0123u); return;
}
__attribute__((noinline)) void fn_008b0123(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008b0123 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8b0123u; recomp_jump(c, 0x8b0126u); return;
}
__attribute__((noinline)) void fn_008b0126(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008b0126 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008b0129 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b012b PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b012d PUSH 0x38 */
        uint32_t v_ = 0x38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b012f CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8b0134u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8b012fu; recomp_jump(c, 0x8b0134u); return;
}
__attribute__((noinline)) void fn_008b0134(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 008b0134 MOV EDI,dword ptr [ESI] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008b0136 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008b0139 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8b013bu; recomp_jump(c, 0x8b0145u); return; }  /* 008b013b JNE 0x8b0145 */
    c->eip = 0x8b013bu; recomp_jump(c, 0x8b013du); return;
}
__attribute__((noinline)) void fn_008b013d(X86 *RECOMP_CTX c) {
    {   /* 008b013d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8b0142u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8b013du; recomp_jump(c, 0x8b0142u); return;
}
__attribute__((noinline)) void fn_008b0142(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008b0142 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8b0142u; recomp_jump(c, 0x8b0145u); return;
}
__attribute__((noinline)) void fn_008b0145(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008b0145 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008b0148 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b014a PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b014c PUSH 0x37 */
        uint32_t v_ = 0x37u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b014e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8b0153u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8b014eu; recomp_jump(c, 0x8b0153u); return;
}
__attribute__((noinline)) void fn_008b0153(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 008b0153 MOV EDI,dword ptr [ESI] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008b0155 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008b0158 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8b015au; recomp_jump(c, 0x8b0164u); return; }  /* 008b015a JNE 0x8b0164 */
    c->eip = 0x8b015au; recomp_jump(c, 0x8b015cu); return;
}
__attribute__((noinline)) void fn_008b015c(X86 *RECOMP_CTX c) {
    {   /* 008b015c CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8b0161u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8b015cu; recomp_jump(c, 0x8b0161u); return;
}
__attribute__((noinline)) void fn_008b0161(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008b0161 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8b0161u; recomp_jump(c, 0x8b0164u); return;
}
__attribute__((noinline)) void fn_008b0164(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008b0164 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008b0167 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b0169 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b016b PUSH 0x35 */
        uint32_t v_ = 0x35u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b016d CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8b0172u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8b016du; recomp_jump(c, 0x8b0172u); return;
}
__attribute__((noinline)) void fn_008b0172(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 008b0172 MOV EDI,dword ptr [ESI] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008b0174 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008b0177 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8b0179u; recomp_jump(c, 0x8b0183u); return; }  /* 008b0179 JNE 0x8b0183 */
    c->eip = 0x8b0179u; recomp_jump(c, 0x8b017bu); return;
}
__attribute__((noinline)) void fn_008b017b(X86 *RECOMP_CTX c) {
    {   /* 008b017b CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8b0180u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8b017bu; recomp_jump(c, 0x8b0180u); return;
}
__attribute__((noinline)) void fn_008b0180(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008b0180 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8b0180u; recomp_jump(c, 0x8b0183u); return;
}
__attribute__((noinline)) void fn_008b0183(X86 *RECOMP_CTX c) {
    {   /* 008b0183 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b0185 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b0187 PUSH 0x36 */
        uint32_t v_ = 0x36u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8b0189u; recomp_jump(c, 0x8b019du); return;  /* 008b0189 JMP 0x8b019d */
}
__attribute__((noinline)) void fn_008b018b(X86 *RECOMP_CTX c) {
    {   /* 008b018b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8b018du; recomp_jump(c, 0x8b0197u); return; }  /* 008b018d JNE 0x8b0197 */
    c->eip = 0x8b018du; recomp_jump(c, 0x8b018fu); return;
}
__attribute__((noinline)) void fn_008b018f(X86 *RECOMP_CTX c) {
    {   /* 008b018f CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8b0194u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8b018fu; recomp_jump(c, 0x8b0194u); return;
}
__attribute__((noinline)) void fn_008b0194(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008b0194 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8b0194u; recomp_jump(c, 0x8b0197u); return;
}
__attribute__((noinline)) void fn_008b0197(X86 *RECOMP_CTX c) {
    {   /* 008b0197 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b0199 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b019b PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8b019bu; recomp_jump(c, 0x8b019du); return;
}
__attribute__((noinline)) void fn_008b019d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008b019d MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008b01a0 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8b01a5u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8b01a0u; recomp_jump(c, 0x8b01a5u); return;
}
__attribute__((noinline)) void fn_008b01a5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x38u));  /* 008b01a5 MOV EDX,dword ptr [EBX + 0x38] */
    {   /* 008b01a8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008b01a9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x40u);  /* 008b01aa LEA ECX,dword ptr [EBX + 0x40] */
    {   /* 008b01ad CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8b01b2u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8b01adu; recomp_jump(c, 0x8b01b2u); return;
}
__attribute__((noinline)) void fn_008b01b2(X86 *RECOMP_CTX c) {
    {   /* 008b01b2 INC dword ptr [EBX + 0x38] */
        uint32_t ad_ = (c->r[3] + 0x38u);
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
    c->r[1] = rd32((c->r[4] + 0x58u));  /* 008b01b5 MOV ECX,dword ptr [ESP + 0x58] */
    {   /* 008b01b9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0xffffffffu));  /* 008b01bb MOV dword ptr [ESP + 0x44],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x8b01c3u; recomp_jump(c, 0x8b01cfu); return; }  /* 008b01c3 JE 0x8b01cf */
    c->eip = 0x8b01c3u; recomp_jump(c, 0x8b01c5u); return;
}
__attribute__((noinline)) void fn_008b01c5(X86 *RECOMP_CTX c) {
    {   /* 008b01c5 DEC dword ptr [ECX + 0x5c] */
        uint32_t ad_ = (c->r[1] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8b01c8u; recomp_jump(c, 0x8b01cfu); return; }  /* 008b01c8 JNE 0x8b01cf */
    c->eip = 0x8b01c8u; recomp_jump(c, 0x8b01cau); return;
}
__attribute__((noinline)) void fn_008b01ca(X86 *RECOMP_CTX c) {
    {   /* 008b01ca CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8b01cfu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8b01cau; recomp_jump(c, 0x8b01cfu); return;
}
__attribute__((noinline)) void fn_008b01cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 008b01cf MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 008b01d3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008b01d4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008b01d5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008b01d6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008b01d8 MOV dword ptr FS:[0x0],ECX */
    {   /* 008b01df POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 008b01e0 ADD ESP,0x38 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 008b01e3 RET 0x1c */
}
bool unit_008b000a(X86* c, uint32_t va) {
    switch (va) {
    case 0x8b000a: fn_008b000a(c); return true;
    case 0x8b0021: fn_008b0021(c); return true;
    case 0x8b002c: fn_008b002c(c); return true;
    case 0x8b0037: fn_008b0037(c); return true;
    case 0x8b003b: fn_008b003b(c); return true;
    case 0x8b0045: fn_008b0045(c); return true;
    case 0x8b0049: fn_008b0049(c); return true;
    case 0x8b004d: fn_008b004d(c); return true;
    case 0x8b0055: fn_008b0055(c); return true;
    case 0x8b0060: fn_008b0060(c); return true;
    case 0x8b006a: fn_008b006a(c); return true;
    case 0x8b007c: fn_008b007c(c); return true;
    case 0x8b008a: fn_008b008a(c); return true;
    case 0x8b0096: fn_008b0096(c); return true;
    case 0x8b009c: fn_008b009c(c); return true;
    case 0x8b00b5: fn_008b00b5(c); return true;
    case 0x8b00b9: fn_008b00b9(c); return true;
    case 0x8b00c3: fn_008b00c3(c); return true;
    case 0x8b00c7: fn_008b00c7(c); return true;
    case 0x8b00cb: fn_008b00cb(c); return true;
    case 0x8b00d3: fn_008b00d3(c); return true;
    case 0x8b00de: fn_008b00de(c); return true;
    case 0x8b00e8: fn_008b00e8(c); return true;
    case 0x8b00fb: fn_008b00fb(c); return true;
    case 0x8b00ff: fn_008b00ff(c); return true;
    case 0x8b0104: fn_008b0104(c); return true;
    case 0x8b0107: fn_008b0107(c); return true;
    case 0x8b0115: fn_008b0115(c); return true;
    case 0x8b011e: fn_008b011e(c); return true;
    case 0x8b0123: fn_008b0123(c); return true;
    case 0x8b0126: fn_008b0126(c); return true;
    case 0x8b0134: fn_008b0134(c); return true;
    case 0x8b013d: fn_008b013d(c); return true;
    case 0x8b0142: fn_008b0142(c); return true;
    case 0x8b0145: fn_008b0145(c); return true;
    case 0x8b0153: fn_008b0153(c); return true;
    case 0x8b015c: fn_008b015c(c); return true;
    case 0x8b0161: fn_008b0161(c); return true;
    case 0x8b0164: fn_008b0164(c); return true;
    case 0x8b0172: fn_008b0172(c); return true;
    case 0x8b017b: fn_008b017b(c); return true;
    case 0x8b0180: fn_008b0180(c); return true;
    case 0x8b0183: fn_008b0183(c); return true;
    case 0x8b018b: fn_008b018b(c); return true;
    case 0x8b018f: fn_008b018f(c); return true;
    case 0x8b0194: fn_008b0194(c); return true;
    case 0x8b0197: fn_008b0197(c); return true;
    case 0x8b019d: fn_008b019d(c); return true;
    case 0x8b01a5: fn_008b01a5(c); return true;
    case 0x8b01b2: fn_008b01b2(c); return true;
    case 0x8b01c5: fn_008b01c5(c); return true;
    case 0x8b01ca: fn_008b01ca(c); return true;
    case 0x8b01cf: fn_008b01cf(c); return true;
    default: return false;
    }
}
