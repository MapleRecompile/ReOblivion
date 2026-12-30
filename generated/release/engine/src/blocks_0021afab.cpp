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
__attribute__((noinline)) void fn_0061afab(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0061afab MOV ECX,dword ptr [0xad51d4] */
    {   /* 0061afb1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061afb3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061afb5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0xe4u), (uint32_t)(c->r[1]));  /* 0061afb7 MOV dword ptr [EDI + 0xe4],ECX */
    c->r[2] = rd32(c->r[6]);  /* 0061afbd MOV EDX,dword ptr [ESI] */
    {   /* 0061afbf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061afc0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0061afc1 MOV ECX,ESI */
    {   /* 0061afc3 CALL dword ptr [EDX + 0x1a0] */
        uint32_t t_ = rd32((c->r[2] + 0x1a0u));
        c->r[4] -= 4; wr32(c->r[4], 0x61afc9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x61afc3u; recomp_jump(c, 0x61afc9u); return;
}
__attribute__((noinline)) void fn_0061afc9(X86 *RECOMP_CTX c) {
    {   /* 0061afc9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x61afc9u; recomp_jump(c, 0x61afcau); return;
}
__attribute__((noinline)) void fn_0061afca(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0061afca MOV ECX,EDI */
    {   /* 0061afcc CALL 0x5d2360 */
        c->r[4] -= 4; wr32(c->r[4], 0x61afd1u);
        recomp_call(c, 0x5d2360u);
    }
    c->eip = 0x61afccu; recomp_jump(c, 0x61afd1u); return;
}
__attribute__((noinline)) void fn_0061afd1(X86 *RECOMP_CTX c) {
    {   /* 0061afd1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x61afd3u; recomp_jump(c, 0x61afebu); return; }  /* 0061afd3 JE 0x61afeb */
    c->eip = 0x61afd3u; recomp_jump(c, 0x61afd5u); return;
}
__attribute__((noinline)) void fn_0061afd5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0061afd5 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0061afd7 MOV ECX,EDI */
    {   /* 0061afd9 CALL dword ptr [EAX + 0x388] */
        uint32_t t_ = rd32((c->r[0] + 0x388u));
        c->r[4] -= 4; wr32(c->r[4], 0x61afdfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x61afd9u; recomp_jump(c, 0x61afdfu); return;
}
__attribute__((noinline)) void fn_0061afdf(X86 *RECOMP_CTX c) {
    {   /* 0061afdf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x61afe1u; recomp_jump(c, 0x61afebu); return; }  /* 0061afe1 JE 0x61afeb */
    c->eip = 0x61afe1u; recomp_jump(c, 0x61afe3u); return;
}
__attribute__((noinline)) void fn_0061afe3(X86 *RECOMP_CTX c) {
    {   /* 0061afe3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0061afe4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0061afe5 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0061afe7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 0061afe8 RET 0x28 */
}
__attribute__((noinline)) void fn_0061afeb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x290u))) & 0xffu);  /* 0061afeb MOV AL,byte ptr [ESI + 0x290] */
    {   /* 0061aff1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x61aff3u; recomp_jump(c, 0x61b016u); return; }  /* 0061aff3 JE 0x61b016 */
    c->eip = 0x61aff3u; recomp_jump(c, 0x61aff5u); return;
}
__attribute__((noinline)) void fn_0061aff5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0061aff5 MOV EDX,dword ptr [ESI] */
    {   /* 0061aff7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061aff9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061affb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0061affc MOV ECX,ESI */
    {   /* 0061affe CALL dword ptr [EDX + 0x584] */
        uint32_t t_ = rd32((c->r[2] + 0x584u));
        c->r[4] -= 4; wr32(c->r[4], 0x61b004u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x61affeu; recomp_jump(c, 0x61b004u); return;
}
__attribute__((noinline)) void fn_0061b004(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x290u), (uint8_t)(0x0u));  /* 0061b004 MOV byte ptr [ESI + 0x290],0x0 */
    c->r[0] = rd32(0xadcd40u);  /* 0061b00b MOV EAX,dword ptr [0xadcd40] */
    wr32((c->r[6] + 0x28cu), (uint32_t)(c->r[0]));  /* 0061b010 MOV dword ptr [ESI + 0x28c],EAX */
    c->eip = 0x61b010u; recomp_jump(c, 0x61b016u); return;
}
__attribute__((noinline)) void fn_0061b016(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0061b016 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0061b019 MOV EDX,dword ptr [ECX] */
    {   /* 0061b01b CALL dword ptr [EDX + 0x3cc] */
        uint32_t t_ = rd32((c->r[2] + 0x3ccu));
        c->r[4] -= 4; wr32(c->r[4], 0x61b021u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x61b01bu; recomp_jump(c, 0x61b021u); return;
}
__attribute__((noinline)) void fn_0061b021(X86 *RECOMP_CTX c) {
    {   /* 0061b021 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x61b023u; recomp_jump(c, 0x61b03eu); return; }  /* 0061b023 JNE 0x61b03e */
    c->eip = 0x61b023u; recomp_jump(c, 0x61b025u); return;
}
__attribute__((noinline)) void fn_0061b025(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0061b025 MOV ECX,EDI */
    {   /* 0061b027 CALL 0x4d1190 */
        c->r[4] -= 4; wr32(c->r[4], 0x61b02cu);
        recomp_call(c, 0x4d1190u);
    }
    c->eip = 0x61b027u; recomp_jump(c, 0x61b02cu); return;
}
__attribute__((noinline)) void fn_0061b02c(X86 *RECOMP_CTX c) {
    {   /* 0061b02c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x61b02eu; recomp_jump(c, 0x61b03eu); return; }  /* 0061b02e JE 0x61b03e */
    c->eip = 0x61b02eu; recomp_jump(c, 0x61b030u); return;
}
__attribute__((noinline)) void fn_0061b030(X86 *RECOMP_CTX c) {
    {   /* 0061b030 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061b032 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0061b033 MOV ECX,EDI */
    {   /* 0061b035 CALL 0x4d36a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x61b03au);
        recomp_call(c, 0x4d36a0u);
    }
    c->eip = 0x61b035u; recomp_jump(c, 0x61b03au); return;
}
__attribute__((noinline)) void fn_0061b03a(X86 *RECOMP_CTX c) {
    {   /* 0061b03a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x61b03cu; recomp_jump(c, 0x61afe3u); return; }  /* 0061b03c JNE 0x61afe3 */
    c->eip = 0x61b03cu; recomp_jump(c, 0x61b03eu); return;
}
__attribute__((noinline)) void fn_0061b03e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0061b03e MOV ECX,EBP */
    {   /* 0061b040 CALL 0x4d1190 */
        c->r[4] -= 4; wr32(c->r[4], 0x61b045u);
        recomp_call(c, 0x4d1190u);
    }
    c->eip = 0x61b040u; recomp_jump(c, 0x61b045u); return;
}
__attribute__((noinline)) void fn_0061b045(X86 *RECOMP_CTX c) {
    {   /* 0061b045 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x61b047u; recomp_jump(c, 0x61b057u); return; }  /* 0061b047 JE 0x61b057 */
    c->eip = 0x61b047u; recomp_jump(c, 0x61b049u); return;
}
__attribute__((noinline)) void fn_0061b049(X86 *RECOMP_CTX c) {
    {   /* 0061b049 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061b04b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0061b04c MOV ECX,EBP */
    {   /* 0061b04e CALL 0x4d36a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x61b053u);
        recomp_call(c, 0x4d36a0u);
    }
    c->eip = 0x61b04eu; recomp_jump(c, 0x61b053u); return;
}
__attribute__((noinline)) void fn_0061b053(X86 *RECOMP_CTX c) {
    {   /* 0061b053 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x61b055u; recomp_jump(c, 0x61afe3u); return; }  /* 0061b055 JNE 0x61afe3 */
    c->eip = 0x61b055u; recomp_jump(c, 0x61b057u); return;
}
__attribute__((noinline)) void fn_0061b057(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0061b057 MOV EAX,dword ptr [ESP + 0x34] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0061b05b MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0061b05f MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0061b063 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0061b064 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0061b068 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0061b069 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0061b06d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0061b06e MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0061b072 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0061b073 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0061b077 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0061b078 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0061b07c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061b07d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061b07e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061b07f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061b080 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0061b081 MOV ECX,ESI */
    {   /* 0061b083 CALL 0x63ace0 */
        c->r[4] -= 4; wr32(c->r[4], 0x61b088u);
        recomp_call(c, 0x63ace0u);
    }
    c->eip = 0x61b083u; recomp_jump(c, 0x61b088u); return;
}
__attribute__((noinline)) void fn_0061b088(X86 *RECOMP_CTX c) {
    {   /* 0061b088 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0061b089 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0061b08a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 0061b08b RET 0x28 */
}
__attribute__((noinline)) void fn_0061b090(X86 *RECOMP_CTX c) {
    {   /* 0061b090 SUB ESP,0x20 */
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
    {   /* 0061b093 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061b094 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 0061b095 MOV EDI,dword ptr [ESP + 0x2c] */
    c->r[6] = c->r[1];  /* 0061b099 MOV ESI,ECX */
    {   /* 0061b09b PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0061b09d MOV ECX,EDI */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0061b09f MOV dword ptr [ESP + 0xc],ESI */
    {   /* 0061b0a3 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x61b0a8u);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x61b0a3u; recomp_jump(c, 0x61b0a8u); return;
}
__attribute__((noinline)) void fn_0061b0a8(X86 *RECOMP_CTX c) {
    {   /* 0061b0a8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x61b0aau; recomp_jump(c, 0x61b173u); return; }  /* 0061b0aa JGE 0x61b173 */
    c->eip = 0x61b0aau; recomp_jump(c, 0x61b0b0u); return;
}
__attribute__((noinline)) void fn_0061b0b0(X86 *RECOMP_CTX c) {
    {   /* 0061b0b0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061b0b1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0061b0b2 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0061b0b4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0061b0b6 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xdu));  /* 0061b0b8 MOV dword ptr [ESP + 0x18],0xd */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x1u));  /* 0061b0c0 MOV dword ptr [ESP + 0x1c],0x1 */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0061b0c8 MOV dword ptr [ESP + 0x20],EBX */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x4u));  /* 0061b0cc MOV dword ptr [ESP + 0x24],0x4 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x2u));  /* 0061b0d4 MOV dword ptr [ESP + 0x28],0x2 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x5u));  /* 0061b0dc MOV dword ptr [ESP + 0x2c],0x5 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3u));  /* 0061b0e4 MOV dword ptr [ESP + 0x30],0x3 */
    {   /* 0061b0ec CALL 0x5d4070 */
        c->r[4] -= 4; wr32(c->r[4], 0x61b0f1u);
        recomp_call(c, 0x5d4070u);
    }
    c->eip = 0x61b0ecu; recomp_jump(c, 0x61b0f1u); return;
}
__attribute__((noinline)) void fn_0061b0f1(X86 *RECOMP_CTX c) {
    {   /* 0061b0f1 CMP EAX,dword ptr [0xadd8d0] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadd8d0u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x61b0f7u; recomp_jump(c, 0x61b15eu); return; }  /* 0061b0f7 JL 0x61b15e */
    c->eip = 0x61b0f7u; recomp_jump(c, 0x61b0f9u); return;
}
__attribute__((noinline)) void fn_0061b0f9(X86 *RECOMP_CTX c) {
    {   /* 0061b0f9 CMP EBX,0x7 */
        uint32_t a_ = c->r[3], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x61b0fcu; recomp_jump(c, 0x61b15eu); return; }  /* 0061b0fc JGE 0x61b15e */
    c->eip = 0x61b0fcu; recomp_jump(c, 0x61b0feu); return;
}
__attribute__((noinline)) void fn_0061b0fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + c->r[3] * 4u + 0x14u));  /* 0061b0fe MOV EAX,dword ptr [ESP + EBX*0x4 + 0x14] */
    {   /* 0061b102 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0061b103 MOV ECX,EDI */
    {   /* 0061b105 CALL 0x5d3380 */
        c->r[4] -= 4; wr32(c->r[4], 0x61b10au);
        recomp_call(c, 0x5d3380u);
    }
    c->eip = 0x61b105u; recomp_jump(c, 0x61b10au); return;
}
bool unit_0061afab(X86* c, uint32_t va) {
    switch (va) {
    case 0x61afab: fn_0061afab(c); return true;
    case 0x61afc9: fn_0061afc9(c); return true;
    case 0x61afca: fn_0061afca(c); return true;
    case 0x61afd1: fn_0061afd1(c); return true;
    case 0x61afd5: fn_0061afd5(c); return true;
    case 0x61afdf: fn_0061afdf(c); return true;
    case 0x61afe3: fn_0061afe3(c); return true;
    case 0x61afeb: fn_0061afeb(c); return true;
    case 0x61aff5: fn_0061aff5(c); return true;
    case 0x61b004: fn_0061b004(c); return true;
    case 0x61b016: fn_0061b016(c); return true;
    case 0x61b021: fn_0061b021(c); return true;
    case 0x61b025: fn_0061b025(c); return true;
    case 0x61b02c: fn_0061b02c(c); return true;
    case 0x61b030: fn_0061b030(c); return true;
    case 0x61b03a: fn_0061b03a(c); return true;
    case 0x61b03e: fn_0061b03e(c); return true;
    case 0x61b045: fn_0061b045(c); return true;
    case 0x61b049: fn_0061b049(c); return true;
    case 0x61b053: fn_0061b053(c); return true;
    case 0x61b057: fn_0061b057(c); return true;
    case 0x61b088: fn_0061b088(c); return true;
    case 0x61b090: fn_0061b090(c); return true;
    case 0x61b0a8: fn_0061b0a8(c); return true;
    case 0x61b0b0: fn_0061b0b0(c); return true;
    case 0x61b0f1: fn_0061b0f1(c); return true;
    case 0x61b0f9: fn_0061b0f9(c); return true;
    case 0x61b0fe: fn_0061b0fe(c); return true;
    default: return false;
    }
}
