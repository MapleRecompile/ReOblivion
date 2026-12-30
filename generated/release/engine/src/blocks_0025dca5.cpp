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
__attribute__((noinline)) void fn_0065dca5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae4730u));  /* 0065dca5 FLD float ptr [0xae4730] */
    {   /* 0065dcab FCOMP float ptr [0x9edc00] */
        fcom(c, ST(c, 0), (double)rdf32(0x9edc00u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065dcb1 FNSTSW AX */
    {   /* 0065dcb3 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65dcb6u; recomp_jump(c, 0x65ddb5u); return; }  /* 0065dcb6 JNE 0x65ddb5 */
    c->eip = 0x65dcb6u; recomp_jump(c, 0x65dcbcu); return;
}
__attribute__((noinline)) void fn_0065dcbc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x719u))) & 0xffu);  /* 0065dcbc MOV AL,byte ptr [EBX + 0x719] */
    {   /* 0065dcc2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65dcc4u; recomp_jump(c, 0x65dd41u); return; }  /* 0065dcc4 JE 0x65dd41 */
    c->eip = 0x65dcc4u; recomp_jump(c, 0x65dcc6u); return;
}
__attribute__((noinline)) void fn_0065dcc6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 0065dcc6 MOV ECX,dword ptr [EBX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0065dcc9 MOV EDX,dword ptr [ECX] */
    {   /* 0065dccb CALL dword ptr [EDX + 0x368] */
        uint32_t t_ = rd32((c->r[2] + 0x368u));
        c->r[4] -= 4; wr32(c->r[4], 0x65dcd1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65dccbu; recomp_jump(c, 0x65dcd1u); return;
}
__attribute__((noinline)) void fn_0065dcd1(X86 *RECOMP_CTX c) {
    {   /* 0065dcd1 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x65dcd4u; recomp_jump(c, 0x65dd41u); return; }  /* 0065dcd4 JNE 0x65dd41 */
    c->eip = 0x65dcd4u; recomp_jump(c, 0x65dcd6u); return;
}
__attribute__((noinline)) void fn_0065dcd6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x718u))) & 0xffu);  /* 0065dcd6 MOV AL,byte ptr [EBX + 0x718] */
    {   /* 0065dcdc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[3] + 0x719u), (uint8_t)(0x0u));  /* 0065dcde MOV byte ptr [EBX + 0x719],0x0 */
    c->r[1] = c->r[3];  /* 0065dce5 MOV ECX,EBX */
    if (c->eflags_zf) { c->eip = 0x65dce7u; recomp_jump(c, 0x65dd15u); return; }  /* 0065dce7 JE 0x65dd15 */
    c->eip = 0x65dce7u; recomp_jump(c, 0x65dce9u); return;
}
__attribute__((noinline)) void fn_0065dce9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0065dce9 MOV EAX,dword ptr [EBX] */
    {   /* 0065dceb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065dced CALL dword ptr [EAX + 0x1bc] */
        uint32_t t_ = rd32((c->r[0] + 0x1bcu));
        c->r[4] -= 4; wr32(c->r[4], 0x65dcf3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65dcedu; recomp_jump(c, 0x65dcf3u); return;
}
__attribute__((noinline)) void fn_0065dcf3(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x58u));  /* 0065dcf3 MOV EBX,dword ptr [EBX + 0x58] */
    c->r[0] = rd32(c->r[3]);  /* 0065dcf6 MOV EAX,dword ptr [EBX] */
    {   /* 0065dcf8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0065dcfa MOV ECX,EBX */
    {   /* 0065dcfc CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x65dd02u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65dcfcu; recomp_jump(c, 0x65dd02u); return;
}
__attribute__((noinline)) void fn_0065dd02(X86 *RECOMP_CTX c) {
    wr32(0xae4730u, (uint32_t)(0x0u));  /* 0065dd02 MOV dword ptr [0xae4730],0x0 */
    {   /* 0065dd0c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065dd0d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065dd0e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0065dd0f MOV ESP,EBP */
    {   /* 0065dd11 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065dd12 RET 0x4 */
}
__attribute__((noinline)) void fn_0065dd15(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0065dd15 MOV EDX,dword ptr [EBX] */
    {   /* 0065dd17 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065dd19 CALL dword ptr [EDX + 0x1bc] */
        uint32_t t_ = rd32((c->r[2] + 0x1bcu));
        c->r[4] -= 4; wr32(c->r[4], 0x65dd1fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65dd19u; recomp_jump(c, 0x65dd1fu); return;
}
__attribute__((noinline)) void fn_0065dd1f(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x58u));  /* 0065dd1f MOV EBX,dword ptr [EBX + 0x58] */
    c->r[0] = rd32(c->r[3]);  /* 0065dd22 MOV EAX,dword ptr [EBX] */
    {   /* 0065dd24 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0065dd26 MOV ECX,EBX */
    {   /* 0065dd28 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x65dd2eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65dd28u; recomp_jump(c, 0x65dd2eu); return;
}
__attribute__((noinline)) void fn_0065dd2e(X86 *RECOMP_CTX c) {
    wr32(0xae4730u, (uint32_t)(0x0u));  /* 0065dd2e MOV dword ptr [0xae4730],0x0 */
    {   /* 0065dd38 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065dd39 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065dd3a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0065dd3b MOV ESP,EBP */
    {   /* 0065dd3d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065dd3e RET 0x4 */
}
__attribute__((noinline)) void fn_0065dd41(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0065dd41 MOV EDX,dword ptr [EBX] */
    {   /* 0065dd43 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0065dd45 MOV ECX,EBX */
    {   /* 0065dd47 CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x65dd4du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65dd47u; recomp_jump(c, 0x65dd4du); return;
}
__attribute__((noinline)) void fn_0065dd4d(X86 *RECOMP_CTX c) {
    {   /* 0065dd4d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65dd4fu; recomp_jump(c, 0x65dd60u); return; }  /* 0065dd4f JNE 0x65dd60 */
    c->eip = 0x65dd4fu; recomp_jump(c, 0x65dd51u); return;
}
__attribute__((noinline)) void fn_0065dd51(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 0065dd51 MOV ECX,dword ptr [EBX + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0065dd54 MOV EAX,dword ptr [ECX] */
    {   /* 0065dd56 CALL dword ptr [EAX + 0x368] */
        uint32_t t_ = rd32((c->r[0] + 0x368u));
        c->r[4] -= 4; wr32(c->r[4], 0x65dd5cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65dd56u; recomp_jump(c, 0x65dd5cu); return;
}
__attribute__((noinline)) void fn_0065dd5c(X86 *RECOMP_CTX c) {
    {   /* 0065dd5c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65dd5eu; recomp_jump(c, 0x65dda2u); return; }  /* 0065dd5e JNE 0x65dda2 */
    c->eip = 0x65dd5eu; recomp_jump(c, 0x65dd60u); return;
}
__attribute__((noinline)) void fn_0065dd60(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0065dd60 MOV ECX,EBX */
    {   /* 0065dd62 CALL 0x5d7d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x65dd67u);
        recomp_call(c, 0x5d7d00u);
    }
    c->eip = 0x65dd62u; recomp_jump(c, 0x65dd67u); return;
}
__attribute__((noinline)) void fn_0065dd67(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x719u))) & 0xffu);  /* 0065dd67 MOV AL,byte ptr [EBX + 0x719] */
    {   /* 0065dd6d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[3] + 0x718u), (uint8_t)(0x0u));  /* 0065dd6f MOV byte ptr [EBX + 0x718],0x0 */
    c->r[1] = c->r[3];  /* 0065dd76 MOV ECX,EBX */
    if (c->eflags_zf) { c->eip = 0x65dd78u; recomp_jump(c, 0x65dd86u); return; }  /* 0065dd78 JE 0x65dd86 */
    c->eip = 0x65dd78u; recomp_jump(c, 0x65dd7au); return;
}
__attribute__((noinline)) void fn_0065dd7a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0065dd7a MOV EDX,dword ptr [EBX] */
    {   /* 0065dd7c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065dd7e CALL dword ptr [EDX + 0x1bc] */
        uint32_t t_ = rd32((c->r[2] + 0x1bcu));
        c->r[4] -= 4; wr32(c->r[4], 0x65dd84u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65dd7eu; recomp_jump(c, 0x65dd84u); return;
}
__attribute__((noinline)) void fn_0065dd84(X86 *RECOMP_CTX c) {
    c->eip = 0x65dd84u; recomp_jump(c, 0x65dd90u); return;  /* 0065dd84 JMP 0x65dd90 */
}
__attribute__((noinline)) void fn_0065dd86(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0065dd86 MOV EAX,dword ptr [EBX] */
    {   /* 0065dd88 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065dd8a CALL dword ptr [EAX + 0x1bc] */
        uint32_t t_ = rd32((c->r[0] + 0x1bcu));
        c->r[4] -= 4; wr32(c->r[4], 0x65dd90u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65dd8au; recomp_jump(c, 0x65dd90u); return;
}
__attribute__((noinline)) void fn_0065dd90(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 0065dd90 MOV ECX,dword ptr [EBX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0065dd93 MOV EDX,dword ptr [ECX] */
    {   /* 0065dd95 PUSH 0x7f */
        uint32_t v_ = 0x7fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065dd97 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065dd99 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065dd9b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065dd9c CALL dword ptr [EDX + 0x36c] */
        uint32_t t_ = rd32((c->r[2] + 0x36cu));
        c->r[4] -= 4; wr32(c->r[4], 0x65dda2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65dd9cu; recomp_jump(c, 0x65dda2u); return;
}
__attribute__((noinline)) void fn_0065dda2(X86 *RECOMP_CTX c) {
    wr32(0xae4730u, (uint32_t)(0x0u));  /* 0065dda2 MOV dword ptr [0xae4730],0x0 */
    {   /* 0065ddac POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065ddad POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065ddae POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0065ddaf MOV ESP,EBP */
    {   /* 0065ddb1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065ddb2 RET 0x4 */
}
__attribute__((noinline)) void fn_0065ddb5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x718u))) & 0xffu);  /* 0065ddb5 MOV AL,byte ptr [EBX + 0x718] */
    {   /* 0065ddbb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ddbdu; recomp_jump(c, 0x65de53u); return; }  /* 0065ddbd JE 0x65de53 */
    c->eip = 0x65ddbdu; recomp_jump(c, 0x65ddc3u); return;
}
__attribute__((noinline)) void fn_0065ddc3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae4730u));  /* 0065ddc3 FLD float ptr [0xae4730] */
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 0065ddc9 MOV ECX,dword ptr [EBX + 0x58] */
    {   /* 0065ddcc FADD float ptr [0xad7ee4] */
        double v_ = (double)rdf32(0xad7ee4u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[0] = rd32(c->r[1]);  /* 0065ddd2 MOV EAX,dword ptr [ECX] */
    {   /* 0065ddd4 FSTP float ptr [0xae4730] */
        wrf32(0xae4730u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0065ddda CALL dword ptr [EAX + 0x368] */
        uint32_t t_ = rd32((c->r[0] + 0x368u));
        c->r[4] -= 4; wr32(c->r[4], 0x65dde0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65dddau; recomp_jump(c, 0x65dde0u); return;
}
__attribute__((noinline)) void fn_0065dde0(X86 *RECOMP_CTX c) {
    {   /* 0065dde0 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x65dde3u; recomp_jump(c, 0x65de08u); return; }  /* 0065dde3 JE 0x65de08 */
    c->eip = 0x65dde3u; recomp_jump(c, 0x65dde5u); return;
}
__attribute__((noinline)) void fn_0065dde5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 0065dde5 MOV ECX,dword ptr [EBX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0065dde8 MOV EDX,dword ptr [ECX] */
    {   /* 0065ddea CALL dword ptr [EDX + 0x368] */
        uint32_t t_ = rd32((c->r[2] + 0x368u));
        c->r[4] -= 4; wr32(c->r[4], 0x65ddf0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65ddeau; recomp_jump(c, 0x65ddf0u); return;
}
__attribute__((noinline)) void fn_0065ddf0(X86 *RECOMP_CTX c) {
    {   /* 0065ddf0 CMP EAX,0x9 */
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
    if (c->eflags_zf) { c->eip = 0x65ddf3u; recomp_jump(c, 0x65de08u); return; }  /* 0065ddf3 JE 0x65de08 */
    c->eip = 0x65ddf3u; recomp_jump(c, 0x65ddf5u); return;
}
__attribute__((noinline)) void fn_0065ddf5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 0065ddf5 MOV ECX,dword ptr [EBX + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0065ddf8 MOV EAX,dword ptr [ECX] */
    {   /* 0065ddfa CALL dword ptr [EAX + 0x180] */
        uint32_t t_ = rd32((c->r[0] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x65de00u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65ddfau; recomp_jump(c, 0x65de00u); return;
}
__attribute__((noinline)) void fn_0065de00(X86 *RECOMP_CTX c) {
    {   /* 0065de00 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65de02u; recomp_jump(c, 0x65debdu); return; }  /* 0065de02 JNE 0x65debd */
    c->eip = 0x65de02u; recomp_jump(c, 0x65de08u); return;
}
__attribute__((noinline)) void fn_0065de08(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x719u))) & 0xffu);  /* 0065de08 MOV AL,byte ptr [EBX + 0x719] */
    {   /* 0065de0e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[3] + 0x718u), (uint8_t)(0x0u));  /* 0065de10 MOV byte ptr [EBX + 0x718],0x0 */
    c->r[1] = c->r[3];  /* 0065de17 MOV ECX,EBX */
    if (c->eflags_zf) { c->eip = 0x65de19u; recomp_jump(c, 0x65de27u); return; }  /* 0065de19 JE 0x65de27 */
    c->eip = 0x65de19u; recomp_jump(c, 0x65de1bu); return;
}
__attribute__((noinline)) void fn_0065de1b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0065de1b MOV EDX,dword ptr [EBX] */
    {   /* 0065de1d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065de1f CALL dword ptr [EDX + 0x1bc] */
        uint32_t t_ = rd32((c->r[2] + 0x1bcu));
        c->r[4] -= 4; wr32(c->r[4], 0x65de25u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65de1fu; recomp_jump(c, 0x65de25u); return;
}
__attribute__((noinline)) void fn_0065de25(X86 *RECOMP_CTX c) {
    c->eip = 0x65de25u; recomp_jump(c, 0x65de31u); return;  /* 0065de25 JMP 0x65de31 */
}
__attribute__((noinline)) void fn_0065de27(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0065de27 MOV EAX,dword ptr [EBX] */
    {   /* 0065de29 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065de2b CALL dword ptr [EAX + 0x1bc] */
        uint32_t t_ = rd32((c->r[0] + 0x1bcu));
        c->r[4] -= 4; wr32(c->r[4], 0x65de31u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65de2bu; recomp_jump(c, 0x65de31u); return;
}
__attribute__((noinline)) void fn_0065de31(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x58u));  /* 0065de31 MOV EBX,dword ptr [EBX + 0x58] */
    c->r[2] = rd32(c->r[3]);  /* 0065de34 MOV EDX,dword ptr [EBX] */
    {   /* 0065de36 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0065de38 MOV ECX,EBX */
    {   /* 0065de3a CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x65de40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65de3au; recomp_jump(c, 0x65de40u); return;
}
__attribute__((noinline)) void fn_0065de40(X86 *RECOMP_CTX c) {
    wr32(0xae4730u, (uint32_t)(0x0u));  /* 0065de40 MOV dword ptr [0xae4730],0x0 */
    {   /* 0065de4a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065de4b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065de4c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0065de4d MOV ESP,EBP */
    {   /* 0065de4f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065de50 RET 0x4 */
}
__attribute__((noinline)) void fn_0065de53(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x719u))) & 0xffu);  /* 0065de53 MOV AL,byte ptr [EBX + 0x719] */
    {   /* 0065de59 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65de5bu; recomp_jump(c, 0x65debdu); return; }  /* 0065de5b JE 0x65debd */
    c->eip = 0x65de5bu; recomp_jump(c, 0x65de5du); return;
}
__attribute__((noinline)) void fn_0065de5d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae4730u));  /* 0065de5d FLD float ptr [0xae4730] */
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 0065de63 MOV ECX,dword ptr [EBX + 0x58] */
    {   /* 0065de66 FADD float ptr [0xad7ee4] */
        double v_ = (double)rdf32(0xad7ee4u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[0] = rd32(c->r[1]);  /* 0065de6c MOV EAX,dword ptr [ECX] */
    {   /* 0065de6e FSTP float ptr [0xae4730] */
        wrf32(0xae4730u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0065de74 CALL dword ptr [EAX + 0x368] */
        uint32_t t_ = rd32((c->r[0] + 0x368u));
        c->r[4] -= 4; wr32(c->r[4], 0x65de7au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65de74u; recomp_jump(c, 0x65de7au); return;
}
__attribute__((noinline)) void fn_0065de7a(X86 *RECOMP_CTX c) {
    {   /* 0065de7a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65de7cu; recomp_jump(c, 0x65debdu); return; }  /* 0065de7c JNE 0x65debd */
    c->eip = 0x65de7cu; recomp_jump(c, 0x65de7eu); return;
}
__attribute__((noinline)) void fn_0065de7e(X86 *RECOMP_CTX c) {
    wr8((c->r[3] + 0x719u), (uint8_t)((uint8_t)c->r[0]));  /* 0065de7e MOV byte ptr [EBX + 0x719],AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x718u))) & 0xffu);  /* 0065de84 MOV AL,byte ptr [EBX + 0x718] */
    {   /* 0065de8a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[3];  /* 0065de8c MOV ECX,EBX */
    if (c->eflags_zf) { c->eip = 0x65de8eu; recomp_jump(c, 0x65de9cu); return; }  /* 0065de8e JE 0x65de9c */
    c->eip = 0x65de8eu; recomp_jump(c, 0x65de90u); return;
}
__attribute__((noinline)) void fn_0065de90(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0065de90 MOV EDX,dword ptr [EBX] */
    {   /* 0065de92 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065de94 CALL dword ptr [EDX + 0x1bc] */
        uint32_t t_ = rd32((c->r[2] + 0x1bcu));
        c->r[4] -= 4; wr32(c->r[4], 0x65de9au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65de94u; recomp_jump(c, 0x65de9au); return;
}
__attribute__((noinline)) void fn_0065de9a(X86 *RECOMP_CTX c) {
    c->eip = 0x65de9au; recomp_jump(c, 0x65dea6u); return;  /* 0065de9a JMP 0x65dea6 */
}
__attribute__((noinline)) void fn_0065de9c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0065de9c MOV EAX,dword ptr [EBX] */
    {   /* 0065de9e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065dea0 CALL dword ptr [EAX + 0x1bc] */
        uint32_t t_ = rd32((c->r[0] + 0x1bcu));
        c->r[4] -= 4; wr32(c->r[4], 0x65dea6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65dea0u; recomp_jump(c, 0x65dea6u); return;
}
__attribute__((noinline)) void fn_0065dea6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 0065dea6 MOV ECX,dword ptr [EBX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0065dea9 MOV EDX,dword ptr [ECX] */
    {   /* 0065deab PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065dead CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x65deb3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65deadu; recomp_jump(c, 0x65deb3u); return;
}
__attribute__((noinline)) void fn_0065deb3(X86 *RECOMP_CTX c) {
    wr32(0xae4730u, (uint32_t)(0x0u));  /* 0065deb3 MOV dword ptr [0xae4730],0x0 */
    c->eip = 0x65deb3u; recomp_jump(c, 0x65debdu); return;
}
__attribute__((noinline)) void fn_0065debd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0065debd MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0065dec0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0065dec1 MOV ECX,EBX */
    {   /* 0065dec3 CALL 0x5f5e20 */
        c->r[4] -= 4; wr32(c->r[4], 0x65dec8u);
        recomp_call(c, 0x5f5e20u);
    }
    c->eip = 0x65dec3u; recomp_jump(c, 0x65dec8u); return;
}
__attribute__((noinline)) void fn_0065dec8(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb482d0u);  /* 0065dec8 MOV ESI,dword ptr [0xb482d0] */
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 0065dece MOV ECX,dword ptr [EBX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0065ded1 MOV EDX,dword ptr [ECX] */
    {   /* 0065ded3 SUB ESP,0xc */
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
    c->r[0] = c->r[4];  /* 0065ded6 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0065ded8 MOV dword ptr [EAX],ESI */
    c->r[6] = rd32(0xb482d4u);  /* 0065deda MOV ESI,dword ptr [0xb482d4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[6]));  /* 0065dee0 MOV dword ptr [EAX + 0x4],ESI */
    c->r[6] = rd32(0xb482d8u);  /* 0065dee3 MOV ESI,dword ptr [0xb482d8] */
    {   /* 0065dee9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[6]));  /* 0065deea MOV dword ptr [EAX + 0x8],ESI */
    {   /* 0065deed CALL dword ptr [EDX + 0x2c8] */
        uint32_t t_ = rd32((c->r[2] + 0x2c8u));
        c->r[4] -= 4; wr32(c->r[4], 0x65def3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65deedu; recomp_jump(c, 0x65def3u); return;
}
__attribute__((noinline)) void fn_0065def3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadd128u));  /* 0065def3 FLD float ptr [0xadd128] */
    {   /* 0065def9 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[1] = c->r[3];  /* 0065deff MOV ECX,EBX */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065df01 FNSTSW AX */
    {   /* 0065df03 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65df06u; recomp_jump(c, 0x65dfcdu); return; }  /* 0065df06 JNE 0x65dfcd */
    c->eip = 0x65df06u; recomp_jump(c, 0x65df0cu); return;
}
__attribute__((noinline)) void fn_0065df0c(X86 *RECOMP_CTX c) {
    {   /* 0065df0c CALL 0x5d47e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65df11u);
        recomp_call(c, 0x5d47e0u);
    }
    c->eip = 0x65df0cu; recomp_jump(c, 0x65df11u); return;
}
__attribute__((noinline)) void fn_0065df11(X86 *RECOMP_CTX c) {
    {   /* 0065df11 CMP EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x65df14u; recomp_jump(c, 0x65df31u); return; }  /* 0065df14 JE 0x65df31 */
    c->eip = 0x65df14u; recomp_jump(c, 0x65df16u); return;
}
__attribute__((noinline)) void fn_0065df16(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0065df16 MOV ECX,EBX */
    {   /* 0065df18 CALL 0x5d47e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65df1du);
        recomp_call(c, 0x5d47e0u);
    }
    c->eip = 0x65df18u; recomp_jump(c, 0x65df1du); return;
}
__attribute__((noinline)) void fn_0065df1d(X86 *RECOMP_CTX c) {
    {   /* 0065df1d CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x65df20u; recomp_jump(c, 0x65df31u); return; }  /* 0065df20 JE 0x65df31 */
    c->eip = 0x65df20u; recomp_jump(c, 0x65df22u); return;
}
__attribute__((noinline)) void fn_0065df22(X86 *RECOMP_CTX c) {
    wr32(0xac015cu, (uint32_t)(0xbf800000u));  /* 0065df22 MOV dword ptr [0xac015c],0xbf800000 */
    c->eip = 0x65df2cu; recomp_jump(c, 0x65e032u); return;  /* 0065df2c JMP 0x65e032 */
}
__attribute__((noinline)) void fn_0065df31(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xac015cu));  /* 0065df31 FLD float ptr [0xac015c] */
    {   /* 0065df37 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065df3d FNSTSW AX */
    {   /* 0065df3f TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xad7ee8u);  /* 0065df42 MOV EAX,dword ptr [0xad7ee8] */
    if (c->eflags_pf) { c->eip = 0x65df47u; recomp_jump(c, 0x65df6du); return; }  /* 0065df47 JP 0x65df6d */
    c->eip = 0x65df47u; recomp_jump(c, 0x65df49u); return;
}
__attribute__((noinline)) void fn_0065df49(X86 *RECOMP_CTX c) {
    {   /* 0065df49 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0065df4b MOV dword ptr [ESP + 0x20],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0065df4f FILD dword ptr [ESP + 0x20] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x65df53u; recomp_jump(c, 0x65df5bu); return; }  /* 0065df53 JGE 0x65df5b */
    c->eip = 0x65df53u; recomp_jump(c, 0x65df55u); return;
}
__attribute__((noinline)) void fn_0065df55(X86 *RECOMP_CTX c) {
    {   /* 0065df55 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x65df55u; recomp_jump(c, 0x65df5bu); return;
}
__attribute__((noinline)) void fn_0065df5b(X86 *RECOMP_CTX c) {
    {   /* 0065df5b FMUL float ptr [0x9ebf1c] */
        double v_ = (double)rdf32(0x9ebf1cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0065df61 FADD float ptr [0xadd128] */
        double v_ = (double)rdf32(0xadd128u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0065df67 FSTP float ptr [0xac015c] */
        wrf32(0xac015cu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x65df67u; recomp_jump(c, 0x65df6du); return;
}
__attribute__((noinline)) void fn_0065df6d(X86 *RECOMP_CTX c) {
    {   /* 0065df6d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0065df6f MOV dword ptr [ESP + 0x20],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0065df73 FILD dword ptr [ESP + 0x20] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x65df77u; recomp_jump(c, 0x65df7fu); return; }  /* 0065df77 JGE 0x65df7f */
    c->eip = 0x65df77u; recomp_jump(c, 0x65df79u); return;
}
__attribute__((noinline)) void fn_0065df79(X86 *RECOMP_CTX c) {
    {   /* 0065df79 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x65df79u; recomp_jump(c, 0x65df7fu); return;
}
__attribute__((noinline)) void fn_0065df7f(X86 *RECOMP_CTX c) {
    {   /* 0065df7f FMUL float ptr [0x9ebf1c] */
        double v_ = (double)rdf32(0x9ebf1cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0065df85 FCOMP float ptr [0xac015c] */
        fcom(c, ST(c, 0), (double)rdf32(0xac015cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065df8b FNSTSW AX */
    {   /* 0065df8d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65df90u; recomp_jump(c, 0x65e032u); return; }  /* 0065df90 JNE 0x65e032 */
    c->eip = 0x65df90u; recomp_jump(c, 0x65df96u); return;
}
__attribute__((noinline)) void fn_0065df96(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0065df96 MOV ECX,dword ptr [0xad7800] */
    c->r[0] = rd32((c->r[1] + 0x1c4u));  /* 0065df9c MOV EAX,dword ptr [ECX + 0x1c4] */
    {   /* 0065dfa2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xac015cu, (uint32_t)(0xbf800000u));  /* 0065dfa4 MOV dword ptr [0xac015c],0xbf800000 */
    if (c->eflags_zf) { c->eip = 0x65dfaeu; recomp_jump(c, 0x65dfc1u); return; }  /* 0065dfae JE 0x65dfc1 */
    c->eip = 0x65dfaeu; recomp_jump(c, 0x65dfb0u); return;
}
__attribute__((noinline)) void fn_0065dfb0(X86 *RECOMP_CTX c) {
    {   /* 0065dfb0 CALL 0x5af400 */
        c->r[4] -= 4; wr32(c->r[4], 0x65dfb5u);
        recomp_call(c, 0x5af400u);
    }
    c->eip = 0x65dfb0u; recomp_jump(c, 0x65dfb5u); return;
}
__attribute__((noinline)) void fn_0065dfb5(X86 *RECOMP_CTX c) {
    {   /* 0065dfb5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065dfb7 CALL 0x5a0bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65dfbcu);
        recomp_call(c, 0x5a0bb0u);
    }
    c->eip = 0x65dfb7u; recomp_jump(c, 0x65dfbcu); return;
}
__attribute__((noinline)) void fn_0065dfbc(X86 *RECOMP_CTX c) {
    {   /* 0065dfbc ADD ESP,0x4 */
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
    c->eip = 0x65dfbfu; recomp_jump(c, 0x65e032u); return;  /* 0065dfbf JMP 0x65e032 */
}
__attribute__((noinline)) void fn_0065dfc1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51a8u);  /* 0065dfc1 MOV EDX,dword ptr [0xad51a8] */
    wr8((c->r[2] + 0x1u), (uint8_t)(0x1u));  /* 0065dfc7 MOV byte ptr [EDX + 0x1],0x1 */
    c->eip = 0x65dfcbu; recomp_jump(c, 0x65e032u); return;  /* 0065dfcb JMP 0x65e032 */
}
__attribute__((noinline)) void fn_0065dfcd(X86 *RECOMP_CTX c) {
    {   /* 0065dfcd CALL 0x5d47e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65dfd2u);
        recomp_call(c, 0x5d47e0u);
    }
    c->eip = 0x65dfcdu; recomp_jump(c, 0x65dfd2u); return;
}
__attribute__((noinline)) void fn_0065dfd2(X86 *RECOMP_CTX c) {
    {   /* 0065dfd2 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x65dfd5u; recomp_jump(c, 0x65e032u); return; }  /* 0065dfd5 JNE 0x65e032 */
    c->eip = 0x65dfd5u; recomp_jump(c, 0x65dfd7u); return;
}
__attribute__((noinline)) void fn_0065dfd7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae4760u)) & 0xffu);  /* 0065dfd7 MOV AL,byte ptr [0xae4760] */
    {   /* 0065dfdc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65dfdeu; recomp_jump(c, 0x65e032u); return; }  /* 0065dfde JNE 0x65e032 */
    c->eip = 0x65dfdeu; recomp_jump(c, 0x65dfe0u); return;
}
__attribute__((noinline)) void fn_0065dfe0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0065dfe0 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0065dfe2 MOV ECX,EBX */
    {   /* 0065dfe4 CALL dword ptr [EAX + 0x1c8] */
        uint32_t t_ = rd32((c->r[0] + 0x1c8u));
        c->r[4] -= 4; wr32(c->r[4], 0x65dfeau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65dfe4u; recomp_jump(c, 0x65dfeau); return;
}
__attribute__((noinline)) void fn_0065dfea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0065dfea MOV ECX,dword ptr [0xad7800] */
    c->r[0] = rd32((c->r[1] + 0x1c4u));  /* 0065dff0 MOV EAX,dword ptr [ECX + 0x1c4] */
    {   /* 0065dff6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65dff8u; recomp_jump(c, 0x65e021u); return; }  /* 0065dff8 JE 0x65e021 */
    c->eip = 0x65dff8u; recomp_jump(c, 0x65dffau); return;
}
__attribute__((noinline)) void fn_0065dffa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf4f8u);  /* 0065dffa MOV EDX,dword ptr [0xadf4f8] */
    c->r[0] = rd32(0xadea28u);  /* 0065e000 MOV EAX,dword ptr [0xadea28] */
    c->r[1] = rd32(0xade848u);  /* 0065e005 MOV ECX,dword ptr [0xade848] */
    {   /* 0065e00b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e00d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e00e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e00f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e011 PUSH 0x64a9a0 */
        uint32_t v_ = 0x64a9a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e016 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e017 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e01cu);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x65e017u; recomp_jump(c, 0x65e01cu); return;
}
__attribute__((noinline)) void fn_0065e01c(X86 *RECOMP_CTX c) {
    {   /* 0065e01c ADD ESP,0x18 */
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
    c->eip = 0x65e01fu; recomp_jump(c, 0x65e02bu); return;  /* 0065e01f JMP 0x65e02b */
}
__attribute__((noinline)) void fn_0065e021(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51a8u);  /* 0065e021 MOV EDX,dword ptr [0xad51a8] */
    wr8((c->r[2] + 0x1u), (uint8_t)(0x1u));  /* 0065e027 MOV byte ptr [EDX + 0x1],0x1 */
    c->eip = 0x65e027u; recomp_jump(c, 0x65e02bu); return;
}
__attribute__((noinline)) void fn_0065e02b(X86 *RECOMP_CTX c) {
    wr8(0xae4760u, (uint8_t)(0x1u));  /* 0065e02b MOV byte ptr [0xae4760],0x1 */
    c->eip = 0x65e02bu; recomp_jump(c, 0x65e032u); return;
}
__attribute__((noinline)) void fn_0065e032(X86 *RECOMP_CTX c) {
    {   /* 0065e032 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0065e034 MOV ECX,EBX */
    {   /* 0065e036 CALL 0x6545d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e03bu);
        recomp_call(c, 0x6545d0u);
    }
    c->eip = 0x65e036u; recomp_jump(c, 0x65e03bu); return;
}
__attribute__((noinline)) void fn_0065e03b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0065e03b MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0065e03f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e041 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e043 CALL 0x4034d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e048u);
        recomp_call(c, 0x4034d0u);
    }
    c->eip = 0x65e043u; recomp_jump(c, 0x65e048u); return;
}
__attribute__((noinline)) void fn_0065e048(X86 *RECOMP_CTX c) {
    {   /* 0065e048 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e04au; recomp_jump(c, 0x65e065u); return; }  /* 0065e04a JE 0x65e065 */
    c->eip = 0x65e04au; recomp_jump(c, 0x65e04cu); return;
}
__attribute__((noinline)) void fn_0065e04c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0065e04c MOV ECX,dword ptr [0xad7800] */
    {   /* 0065e052 CALL 0x45fb40 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e057u);
        recomp_call(c, 0x45fb40u);
    }
    c->eip = 0x65e052u; recomp_jump(c, 0x65e057u); return;
}
__attribute__((noinline)) void fn_0065e057(X86 *RECOMP_CTX c) {
    {   /* 0065e057 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e059u; recomp_jump(c, 0x65e065u); return; }  /* 0065e059 JE 0x65e065 */
    c->eip = 0x65e059u; recomp_jump(c, 0x65e05bu); return;
}
__attribute__((noinline)) void fn_0065e05b(X86 *RECOMP_CTX c) {
    wr32(0xac015cu, (uint32_t)(0xbf800000u));  /* 0065e05b MOV dword ptr [0xac015c],0xbf800000 */
    c->eip = 0x65e05bu; recomp_jump(c, 0x65e065u); return;
}
__attribute__((noinline)) void fn_0065e065(X86 *RECOMP_CTX c) {
    {   /* 0065e065 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065e066 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065e067 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0065e068 MOV ESP,EBP */
    {   /* 0065e06a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065e06b RET 0x4 */
}
__attribute__((noinline)) void fn_0065e070(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0065e070 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0065e074 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065e077 CMP ECX,0x27 */
        uint32_t a_ = c->r[1], b_ = 0x27u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x65e07au; recomp_jump(c, 0x65e09au); return; }  /* 0065e07a JA 0x65e09a */
    c->eip = 0x65e07au; recomp_jump(c, 0x65e07cu); return;
}
__attribute__((noinline)) void fn_0065e07c(X86 *RECOMP_CTX c) {
    {   /* 0065e07c JMP dword ptr [ECX*0x4 + 0x65e09c] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x65e09cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0065e083(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3u;  /* 0065e083 MOV EAX,0x3 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0065e088 RET */
}
__attribute__((noinline)) void fn_0065e089(X86 *RECOMP_CTX c) {
    c->r[0] = 0x5u;  /* 0065e089 MOV EAX,0x5 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0065e08e RET */
}
__attribute__((noinline)) void fn_0065e08f(X86 *RECOMP_CTX c) {
    c->r[0] = 0x4u;  /* 0065e08f MOV EAX,0x4 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0065e094 RET */
}
__attribute__((noinline)) void fn_0065e095(X86 *RECOMP_CTX c) {
    c->r[0] = 0x2u;  /* 0065e095 MOV EAX,0x2 */
    c->eip = 0x65e095u; recomp_jump(c, 0x65e09au); return;
}
__attribute__((noinline)) void fn_0065e09a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0065e09a RET */
}
__attribute__((noinline)) void fn_0065e140(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0065e140 MOV EAX,ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0065e142 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0065e146 CMP ECX,0x3 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x65e149u; recomp_jump(c, 0x65e164u); return; }  /* 0065e149 JA 0x65e164 */
    c->eip = 0x65e149u; recomp_jump(c, 0x65e14bu); return;
}
__attribute__((noinline)) void fn_0065e14b(X86 *RECOMP_CTX c) {
    {   /* 0065e14b JMP dword ptr [ECX*0x4 + 0x65e16c] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x65e16cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0065e152(X86 *RECOMP_CTX c) {
    {   /* 0065e152 ADD EAX,0x68 */
        uint32_t a_ = c->r[0], b_ = 0x68u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065e155 RET 0x4 */
}
__attribute__((noinline)) void fn_0065e158(X86 *RECOMP_CTX c) {
    {   /* 0065e158 ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065e15b RET 0x4 */
}
__attribute__((noinline)) void fn_0065e15e(X86 *RECOMP_CTX c) {
    {   /* 0065e15e ADD EAX,0x18 */
        uint32_t a_ = c->r[0], b_ = 0x18u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065e161 RET 0x4 */
}
__attribute__((noinline)) void fn_0065e164(X86 *RECOMP_CTX c) {
    {   /* 0065e164 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65e164u; recomp_jump(c, 0x65e166u); return;
}
__attribute__((noinline)) void fn_0065e166(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065e166 RET 0x4 */
}
__attribute__((noinline)) void fn_0065e180(X86 *RECOMP_CTX c) {
    {   /* 0065e180 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0065e181 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0065e185 CMP EBX,0x3 */
        uint32_t a_ = c->r[3], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065e188 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e189 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x65e18au; recomp_jump(c, 0x65e1a6u); return; }  /* 0065e18a JA 0x65e1a6 */
    c->eip = 0x65e18au; recomp_jump(c, 0x65e18cu); return;
}
__attribute__((noinline)) void fn_0065e18c(X86 *RECOMP_CTX c) {
    {   /* 0065e18c JMP dword ptr [EBX*0x4 + 0x65e1d8] */
        uint32_t t_ = rd32((c->r[3] * 4u + 0x65e1d8u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0065e193(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[1] + 0x68u);  /* 0065e193 LEA ESI,dword ptr [ECX + 0x68] */
    c->eip = 0x65e196u; recomp_jump(c, 0x65e1a8u); return;  /* 0065e196 JMP 0x65e1a8 */
}
__attribute__((noinline)) void fn_0065e198(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[1];  /* 0065e198 MOV ESI,ECX */
    c->eip = 0x65e19au; recomp_jump(c, 0x65e1a8u); return;  /* 0065e19a JMP 0x65e1a8 */
}
__attribute__((noinline)) void fn_0065e19c(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[1] + 0xcu);  /* 0065e19c LEA ESI,dword ptr [ECX + 0xc] */
    c->eip = 0x65e19fu; recomp_jump(c, 0x65e1a8u); return;  /* 0065e19f JMP 0x65e1a8 */
}
__attribute__((noinline)) void fn_0065e1a1(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[1] + 0x18u);  /* 0065e1a1 LEA ESI,dword ptr [ECX + 0x18] */
    c->eip = 0x65e1a4u; recomp_jump(c, 0x65e1a8u); return;  /* 0065e1a4 JMP 0x65e1a8 */
}
__attribute__((noinline)) void fn_0065e1a6(X86 *RECOMP_CTX c) {
    {   /* 0065e1a6 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65e1a6u; recomp_jump(c, 0x65e1a8u); return;
}
__attribute__((noinline)) void fn_0065e1a8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0065e1a8 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[1] = c->r[7];  /* 0065e1ac MOV ECX,EDI */
    {   /* 0065e1ae CALL 0x6454b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e1b3u);
        recomp_call(c, 0x6454b0u);
    }
    c->eip = 0x65e1aeu; recomp_jump(c, 0x65e1b3u); return;
}
__attribute__((noinline)) void fn_0065e1b3(X86 *RECOMP_CTX c) {
    {   /* 0065e1b3 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x65e1b5u; recomp_jump(c, 0x65e1d2u); return; }  /* 0065e1b5 JNE 0x65e1d2 */
    c->eip = 0x65e1b5u; recomp_jump(c, 0x65e1b7u); return;
}
__attribute__((noinline)) void fn_0065e1b7(X86 *RECOMP_CTX c) {
    {   /* 0065e1b7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e1b9u; recomp_jump(c, 0x65e1d2u); return; }  /* 0065e1b9 JE 0x65e1d2 */
    c->eip = 0x65e1b9u; recomp_jump(c, 0x65e1bbu); return;
}
__attribute__((noinline)) void fn_0065e1bb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0065e1bb MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0065e1bf MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0065e1c3 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0065e1c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e1c8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e1c9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e1ca PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065e1cb MOV ECX,ESI */
    {   /* 0065e1cd CALL 0x665370 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e1d2u);
        recomp_call(c, 0x665370u);
    }
    c->eip = 0x65e1cdu; recomp_jump(c, 0x65e1d2u); return;
}
__attribute__((noinline)) void fn_0065e1d2(X86 *RECOMP_CTX c) {
    {   /* 0065e1d2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065e1d3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065e1d4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0065e1d5 RET 0x14 */
}
__attribute__((noinline)) void fn_0065e1f0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae4c28u));  /* 0065e1f0 FLD float ptr [0xae4c28] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0065e1f6 RET */
}
__attribute__((noinline)) void fn_0065e200(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0065e200 FLD float ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0065e204 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0065e208 FCOMP float ptr [0x9fb0f8] */
        fcom(c, ST(c, 0), (double)rdf32(0x9fb0f8u));
        fdrop(c);
    }
    wr32(0xae4c28u, (uint32_t)(c->r[0]));  /* 0065e20e MOV dword ptr [0xae4c28],EAX */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e213 FNSTSW AX */
    {   /* 0065e215 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e218u; recomp_jump(c, 0x65e224u); return; }  /* 0065e218 JNE 0x65e224 */
    c->eip = 0x65e218u; recomp_jump(c, 0x65e21au); return;
}
__attribute__((noinline)) void fn_0065e21a(X86 *RECOMP_CTX c) {
    wr32(0xae4c28u, (uint32_t)(0x0u));  /* 0065e21a MOV dword ptr [0xae4c28],0x0 */
    c->eip = 0x65e21au; recomp_jump(c, 0x65e224u); return;
}
__attribute__((noinline)) void fn_0065e224(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae4c28u));  /* 0065e224 FLD float ptr [0xae4c28] */
    {   /* 0065e22a SUB ESP,0x8 */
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
    {   /* 0065e22d FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0065e230 CALL 0x962695 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e235u);
        recomp_call(c, 0x962695u);
    }
    c->eip = 0x65e230u; recomp_jump(c, 0x65e235u); return;
}
__attribute__((noinline)) void fn_0065e235(X86 *RECOMP_CTX c) {
    {   /* 0065e235 ADD ESP,0x8 */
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
    {   /* 0065e238 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e23au; recomp_jump(c, 0x65e254u); return; }  /* 0065e23a JNE 0x65e254 */
    c->eip = 0x65e23au; recomp_jump(c, 0x65e23cu); return;
}
__attribute__((noinline)) void fn_0065e23c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae4c28u));  /* 0065e23c FLD float ptr [0xae4c28] */
    {   /* 0065e242 SUB ESP,0x8 */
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
    {   /* 0065e245 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0065e248 CALL 0x962680 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e24du);
        recomp_call(c, 0x962680u);
    }
    c->eip = 0x65e248u; recomp_jump(c, 0x65e24du); return;
}
__attribute__((noinline)) void fn_0065e24d(X86 *RECOMP_CTX c) {
    {   /* 0065e24d ADD ESP,0x8 */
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
    {   /* 0065e250 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e252u; recomp_jump(c, 0x65e25eu); return; }  /* 0065e252 JNE 0x65e25e */
    c->eip = 0x65e252u; recomp_jump(c, 0x65e254u); return;
}
__attribute__((noinline)) void fn_0065e254(X86 *RECOMP_CTX c) {
    wr32(0xae4c28u, (uint32_t)(0x0u));  /* 0065e254 MOV dword ptr [0xae4c28],0x0 */
    c->eip = 0x65e254u; recomp_jump(c, 0x65e25eu); return;
}
__attribute__((noinline)) void fn_0065e25e(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065e25e RET 0x4 */
}
__attribute__((noinline)) void fn_0065e270(X86 *RECOMP_CTX c) {
    {   /* 0065e270 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xad51d4u);  /* 0065e271 MOV EAX,dword ptr [0xad51d4] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0065e276 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0065e27a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e27c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e27d CALL 0x4d2150 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e282u);
        recomp_call(c, 0x4d2150u);
    }
    c->eip = 0x65e27du; recomp_jump(c, 0x65e282u); return;
}
__attribute__((noinline)) void fn_0065e282(X86 *RECOMP_CTX c) {
    {   /* 0065e282 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 0065e285 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0065e28b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e28d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0065e28e MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0065e292 CALL 0x4d2150 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e297u);
        recomp_call(c, 0x4d2150u);
    }
    c->eip = 0x65e292u; recomp_jump(c, 0x65e297u); return;
}
__attribute__((noinline)) void fn_0065e297(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[4]));  /* 0065e297 FLD float ptr [ESP] */
    {   /* 0065e29a FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e29c FNSTSW AX */
    {   /* 0065e29e TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x65e2a1u; recomp_jump(c, 0x65e2acu); return; }  /* 0065e2a1 JP 0x65e2ac */
    c->eip = 0x65e2a1u; recomp_jump(c, 0x65e2a3u); return;
}
__attribute__((noinline)) void fn_0065e2a3(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0065e2a3 FSTP ST0 */
    c->r[0] = 0xffffffffu;  /* 0065e2a5 MOV EAX,0xffffffff */
    {   /* 0065e2aa POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0065e2ab RET */
}
__attribute__((noinline)) void fn_0065e2ac(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[4]));  /* 0065e2ac FLD float ptr [ESP] */
    {   /* 0065e2af FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e2b1 FNSTSW AX */
    fdrop(c);  /* 0065e2b3 FSTP ST0 */
    {   /* 0065e2b5 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e2b8u; recomp_jump(c, 0x65e2c1u); return; }  /* 0065e2b8 JNE 0x65e2c1 */
    c->eip = 0x65e2b8u; recomp_jump(c, 0x65e2bau); return;
}
__attribute__((noinline)) void fn_0065e2ba(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0065e2ba MOV EAX,0x1 */
    {   /* 0065e2bf POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0065e2c0 RET */
}
__attribute__((noinline)) void fn_0065e2c1(X86 *RECOMP_CTX c) {
    {   /* 0065e2c1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065e2c3 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0065e2c4 RET */
}
__attribute__((noinline)) void fn_0065e2d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0065e2d0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0065e2d4 CMP EAX,0x3 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x65e2d7u; recomp_jump(c, 0x65e2f6u); return; }  /* 0065e2d7 JA 0x65e2f6 */
    c->eip = 0x65e2d7u; recomp_jump(c, 0x65e2d9u); return;
}
__attribute__((noinline)) void fn_0065e2d9(X86 *RECOMP_CTX c) {
    {   /* 0065e2d9 JMP dword ptr [EAX*0x4 + 0x65e2fc] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x65e2fcu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0065e2e0(X86 *RECOMP_CTX c) {
    {   /* 0065e2e0 ADD ECX,0x68 */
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
    c->eip = 0x65e2e3u; recomp_jump(c, 0x65e2edu); return;  /* 0065e2e3 JMP 0x65e2ed */
}
__attribute__((noinline)) void fn_0065e2e5(X86 *RECOMP_CTX c) {
    {   /* 0065e2e5 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    c->eip = 0x65e2e8u; recomp_jump(c, 0x65e2edu); return;  /* 0065e2e8 JMP 0x65e2ed */
}
__attribute__((noinline)) void fn_0065e2ea(X86 *RECOMP_CTX c) {
    {   /* 0065e2ea ADD ECX,0x18 */
        uint32_t a_ = c->r[1], b_ = 0x18u;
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
    c->eip = 0x65e2eau; recomp_jump(c, 0x65e2edu); return;
}
__attribute__((noinline)) void fn_0065e2ed(X86 *RECOMP_CTX c) {
    {   /* 0065e2ed TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e2efu; recomp_jump(c, 0x65e2f6u); return; }  /* 0065e2ef JE 0x65e2f6 */
    c->eip = 0x65e2efu; recomp_jump(c, 0x65e2f1u); return;
}
__attribute__((noinline)) void fn_0065e2f1(X86 *RECOMP_CTX c) {
    {   /* 0065e2f1 CALL 0x665550 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e2f6u);
        recomp_call(c, 0x665550u);
    }
    c->eip = 0x65e2f1u; recomp_jump(c, 0x65e2f6u); return;
}
__attribute__((noinline)) void fn_0065e2f6(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0065e2f6 RET 0x4 */
}
__attribute__((noinline)) void fn_0065e310(X86 *RECOMP_CTX c) {
    {   /* 0065e310 SUB ESP,0xc */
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
    {   /* 0065e313 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e314 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e315 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[1] + 0x18u);  /* 0065e316 LEA EBP,dword ptr [ECX + 0x18] */
    {   /* 0065e319 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065e31a MOV ECX,EBP */
    {   /* 0065e31c CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e321u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65e31cu; recomp_jump(c, 0x65e321u); return;
}
__attribute__((noinline)) void fn_0065e321(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0065e321 MOV EDI,EAX */
    c->r[6] = rd32(c->r[7]);  /* 0065e323 MOV ESI,dword ptr [EDI] */
    {   /* 0065e325 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e327 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e32cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x65e327u; recomp_jump(c, 0x65e32cu); return;
}
__attribute__((noinline)) void fn_0065e32c(X86 *RECOMP_CTX c) {
    {   /* 0065e32c ADD ESP,0x4 */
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
    {   /* 0065e32f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e331u; recomp_jump(c, 0x65e344u); return; }  /* 0065e331 JE 0x65e344 */
    c->eip = 0x65e331u; recomp_jump(c, 0x65e333u); return;
}
__attribute__((noinline)) void fn_0065e333(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0065e333 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0065e339 MOV dword ptr [EAX + 0x4],0x0 */
    c->r[3] = c->r[0];  /* 0065e340 MOV EBX,EAX */
    c->eip = 0x65e342u; recomp_jump(c, 0x65e346u); return;  /* 0065e342 JMP 0x65e346 */
}
__attribute__((noinline)) void fn_0065e344(X86 *RECOMP_CTX c) {
    {   /* 0065e344 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65e344u; recomp_jump(c, 0x65e346u); return;
}
__attribute__((noinline)) void fn_0065e346(X86 *RECOMP_CTX c) {
    {   /* 0065e346 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e348u; recomp_jump(c, 0x65e557u); return; }  /* 0065e348 JE 0x65e557 */
    c->eip = 0x65e348u; recomp_jump(c, 0x65e34eu); return;
}
__attribute__((noinline)) void fn_0065e34e(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 0065e34e MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x65e34eu; recomp_jump(c, 0x65e353u); return;
}
__attribute__((noinline)) void fn_0065e353(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0065e353 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0065e356 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e358u; recomp_jump(c, 0x65e363u); return; }  /* 0065e358 JNE 0x65e363 */
    c->eip = 0x65e358u; recomp_jump(c, 0x65e35au); return;
}
__attribute__((noinline)) void fn_0065e35a(X86 *RECOMP_CTX c) {
    {   /* 0065e35a CMP dword ptr [EDI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65e35du; recomp_jump(c, 0x65e521u); return; }  /* 0065e35d JE 0x65e521 */
    c->eip = 0x65e35du; recomp_jump(c, 0x65e363u); return;
}
__attribute__((noinline)) void fn_0065e363(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0065e363 MOV ESI,dword ptr [EDI] */
    {   /* 0065e365 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 0065e367 MOV EDI,EAX */
    if (c->eflags_zf) { c->eip = 0x65e369u; recomp_jump(c, 0x65e519u); return; }  /* 0065e369 JE 0x65e519 */
    c->eip = 0x65e369u; recomp_jump(c, 0x65e36fu); return;
}
__attribute__((noinline)) void fn_0065e36f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0065e36f MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = c->r[0];  /* 0065e372 MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x15u);  /* 0065e374 SHR ECX,0x15 */
    {   /* 0065e377 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e37au; recomp_jump(c, 0x65e519u); return; }  /* 0065e37a JNE 0x65e519 */
    c->eip = 0x65e37au; recomp_jump(c, 0x65e380u); return;
}
__attribute__((noinline)) void fn_0065e380(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[0];  /* 0065e380 MOV EDX,EAX */
    c->r[2] = shr32_f(c, c->r[2], 0xbu);  /* 0065e382 SHR EDX,0xb */
    {   /* 0065e385 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e388u; recomp_jump(c, 0x65e49fu); return; }  /* 0065e388 JNE 0x65e49f */
    c->eip = 0x65e388u; recomp_jump(c, 0x65e38eu); return;
}
__attribute__((noinline)) void fn_0065e38e(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 0065e38e SHR EAX,0x5 */
    {   /* 0065e391 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e393u; recomp_jump(c, 0x65e49fu); return; }  /* 0065e393 JNE 0x65e49f */
    c->eip = 0x65e393u; recomp_jump(c, 0x65e399u); return;
}
__attribute__((noinline)) void fn_0065e399(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065e399 MOV ECX,ESI */
    {   /* 0065e39b CALL 0x6454b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e3a0u);
        recomp_call(c, 0x6454b0u);
    }
    c->eip = 0x65e39bu; recomp_jump(c, 0x65e3a0u); return;
}
__attribute__((noinline)) void fn_0065e3a0(X86 *RECOMP_CTX c) {
    {   /* 0065e3a0 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x65e3a3u; recomp_jump(c, 0x65e49fu); return; }  /* 0065e3a3 JNE 0x65e49f */
    c->eip = 0x65e3a3u; recomp_jump(c, 0x65e3a9u); return;
}
__attribute__((noinline)) void fn_0065e3a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0065e3a9 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0065e3ab MOV ECX,ESI */
    {   /* 0065e3ad CALL dword ptr [EAX + 0x1f0] */
        uint32_t t_ = rd32((c->r[0] + 0x1f0u));
        c->r[4] -= 4; wr32(c->r[4], 0x65e3b3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65e3adu; recomp_jump(c, 0x65e3b3u); return;
}
__attribute__((noinline)) void fn_0065e3b3(X86 *RECOMP_CTX c) {
    {   /* 0065e3b3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e3b5u; recomp_jump(c, 0x65e3c4u); return; }  /* 0065e3b5 JNE 0x65e3c4 */
    c->eip = 0x65e3b5u; recomp_jump(c, 0x65e3b7u); return;
}
__attribute__((noinline)) void fn_0065e3b7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065e3b7 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0065e3ba MOV EDX,dword ptr [ECX] */
    {   /* 0065e3bc CALL dword ptr [EDX + 0x20] */
        uint32_t t_ = rd32((c->r[2] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x65e3bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65e3bcu; recomp_jump(c, 0x65e3bfu); return;
}
__attribute__((noinline)) void fn_0065e3bf(X86 *RECOMP_CTX c) {
    c->eip = 0x65e3bfu; recomp_jump(c, 0x65e4ccu); return;  /* 0065e3bf JMP 0x65e4cc */
}
__attribute__((noinline)) void fn_0065e3c4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065e3c4 MOV ECX,ESI */
    {   /* 0065e3c6 CALL 0x645460 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e3cbu);
        recomp_call(c, 0x645460u);
    }
    c->eip = 0x65e3c6u; recomp_jump(c, 0x65e3cbu); return;
}
__attribute__((noinline)) void fn_0065e3cb(X86 *RECOMP_CTX c) {
    {   /* 0065e3cb FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = 0xad5064u;  /* 0065e3cf MOV ECX,0xad5064 */
    {   /* 0065e3d4 CALL 0x4029e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e3d9u);
        recomp_call(c, 0x4029e0u);
    }
    c->eip = 0x65e3d4u; recomp_jump(c, 0x65e3d9u); return;
}
__attribute__((noinline)) void fn_0065e3d9(X86 *RECOMP_CTX c) {
    {   /* 0065e3d9 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0065e3dd FLD float ptr [0x9f0cd8] */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0065e3e3 FLD float ptr [ESP + 0x14] */
    {   /* 0065e3e7 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e3e9 FNSTSW AX */
    {   /* 0065e3eb TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x65e3eeu; recomp_jump(c, 0x65e3fcu); return; }  /* 0065e3ee JP 0x65e3fc */
    c->eip = 0x65e3eeu; recomp_jump(c, 0x65e3f0u); return;
}
__attribute__((noinline)) void fn_0065e3f0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065e3f0 MOV ECX,ESI */
    {   /* 0065e3f2 CALL 0x6454d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e3f7u);
        recomp_call(c, 0x6454d0u);
    }
    c->eip = 0x65e3f2u; recomp_jump(c, 0x65e3f7u); return;
}
__attribute__((noinline)) void fn_0065e3f7(X86 *RECOMP_CTX c) {
    c->eip = 0x65e3f7u; recomp_jump(c, 0x65e4ccu); return;  /* 0065e3f7 JMP 0x65e4cc */
}
__attribute__((noinline)) void fn_0065e3fc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0065e3fc FLD float ptr [ESP + 0x18] */
    {   /* 0065e400 FSUB float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0065e404 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e40a FNSTSW AX */
    {   /* 0065e40c TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e40fu; recomp_jump(c, 0x65e437u); return; }  /* 0065e40f JE 0x65e437 */
    c->eip = 0x65e40fu; recomp_jump(c, 0x65e411u); return;
}
__attribute__((noinline)) void fn_0065e411(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0065e411 FLD float ptr [ESP + 0x14] */
    {   /* 0065e415 FCOMP float ptr [ESP + 0x18] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x18u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e419 FNSTSW AX */
    {   /* 0065e41b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e41eu; recomp_jump(c, 0x65e437u); return; }  /* 0065e41e JE 0x65e437 */
    c->eip = 0x65e41eu; recomp_jump(c, 0x65e420u); return;
}
__attribute__((noinline)) void fn_0065e420(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0065e420 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0065e426 FLD float ptr [ESP + 0x20] */
    {   /* 0065e42a FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e42c FNSTSW AX */
    {   /* 0065e42e TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x65e431u; recomp_jump(c, 0x65e4ccu); return; }  /* 0065e431 JNP 0x65e4cc */
    c->eip = 0x65e431u; recomp_jump(c, 0x65e437u); return;
}
__attribute__((noinline)) void fn_0065e437(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0065e437 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 0065e43b MOV EAX,dword ptr [ESI] */
    {   /* 0065e43d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065e43e MOV ECX,ESI */
    {   /* 0065e440 CALL dword ptr [EAX + 0x1c0] */
        uint32_t t_ = rd32((c->r[0] + 0x1c0u));
        c->r[4] -= 4; wr32(c->r[4], 0x65e446u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65e440u; recomp_jump(c, 0x65e446u); return;
}
__attribute__((noinline)) void fn_0065e446(X86 *RECOMP_CTX c) {
    {   /* 0065e446 CALL 0x4f00a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e44bu);
        recomp_call(c, 0x4f00a0u);
    }
    c->eip = 0x65e446u; recomp_jump(c, 0x65e44bu); return;
}
__attribute__((noinline)) void fn_0065e44b(X86 *RECOMP_CTX c) {
    {   /* 0065e44b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e44du; recomp_jump(c, 0x65e456u); return; }  /* 0065e44d JE 0x65e456 */
    c->eip = 0x65e44du; recomp_jump(c, 0x65e44fu); return;
}
__attribute__((noinline)) void fn_0065e44f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065e44f MOV ECX,ESI */
    {   /* 0065e451 CALL 0x4cd960 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e456u);
        recomp_call(c, 0x4cd960u);
    }
    c->eip = 0x65e451u; recomp_jump(c, 0x65e456u); return;
}
__attribute__((noinline)) void fn_0065e456(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0065e456 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0065e458 MOV ECX,ESI */
    {   /* 0065e45a CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65e460u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65e45au; recomp_jump(c, 0x65e460u); return;
}
__attribute__((noinline)) void fn_0065e460(X86 *RECOMP_CTX c) {
    {   /* 0065e460 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e462u; recomp_jump(c, 0x65e48fu); return; }  /* 0065e462 JE 0x65e48f */
    c->eip = 0x65e462u; recomp_jump(c, 0x65e464u); return;
}
__attribute__((noinline)) void fn_0065e464(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065e464 MOV ECX,ESI */
    {   /* 0065e466 CALL 0x5d47e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e46bu);
        recomp_call(c, 0x5d47e0u);
    }
    c->eip = 0x65e466u; recomp_jump(c, 0x65e46bu); return;
}
__attribute__((noinline)) void fn_0065e46b(X86 *RECOMP_CTX c) {
    {   /* 0065e46b CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x65e46eu; recomp_jump(c, 0x65e48fu); return; }  /* 0065e46e JNE 0x65e48f */
    c->eip = 0x65e46eu; recomp_jump(c, 0x65e470u); return;
}
__attribute__((noinline)) void fn_0065e470(X86 *RECOMP_CTX c) {
    {   /* 0065e470 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e472 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065e473 MOV ECX,EBP */
    {   /* 0065e475 CALL 0x665430 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e47au);
        recomp_call(c, 0x665430u);
    }
    c->eip = 0x65e475u; recomp_jump(c, 0x65e47au); return;
}
__attribute__((noinline)) void fn_0065e47a(X86 *RECOMP_CTX c) {
    {   /* 0065e47a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e47c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e47e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e480 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065e481 MOV ECX,EBP */
    {   /* 0065e483 CALL 0x665370 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e488u);
        recomp_call(c, 0x665370u);
    }
    c->eip = 0x65e483u; recomp_jump(c, 0x65e488u); return;
}
__attribute__((noinline)) void fn_0065e488(X86 *RECOMP_CTX c) {
    {   /* 0065e488 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 0065e48a MOV byte ptr [ESP + 0x13],0x0 */
    c->eip = 0x65e48au; recomp_jump(c, 0x65e48fu); return;
}
__attribute__((noinline)) void fn_0065e48f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065e48f MOV ECX,ESI */
    {   /* 0065e491 CALL 0x6454b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e496u);
        recomp_call(c, 0x6454b0u);
    }
    c->eip = 0x65e491u; recomp_jump(c, 0x65e496u); return;
}
__attribute__((noinline)) void fn_0065e496(X86 *RECOMP_CTX c) {
    {   /* 0065e496 CMP EAX,0x3 */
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
    if (c->eflags_zf) { c->eip = 0x65e499u; recomp_jump(c, 0x65e4ccu); return; }  /* 0065e499 JE 0x65e4cc */
    c->eip = 0x65e499u; recomp_jump(c, 0x65e49bu); return;
}
__attribute__((noinline)) void fn_0065e49b(X86 *RECOMP_CTX c) {
    {   /* 0065e49b XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65e49du; recomp_jump(c, 0x65e4ccu); return;  /* 0065e49d JMP 0x65e4cc */
}
__attribute__((noinline)) void fn_0065e49f(X86 *RECOMP_CTX c) {
    {   /* 0065e49f CMP dword ptr [EBX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65e4a2u; recomp_jump(c, 0x65e4cau); return; }  /* 0065e4a2 JE 0x65e4ca */
    c->eip = 0x65e4a2u; recomp_jump(c, 0x65e4a4u); return;
}
__attribute__((noinline)) void fn_0065e4a4(X86 *RECOMP_CTX c) {
    {   /* 0065e4a4 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e4a6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e4abu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x65e4a6u; recomp_jump(c, 0x65e4abu); return;
}
__attribute__((noinline)) void fn_0065e4ab(X86 *RECOMP_CTX c) {
    {   /* 0065e4ab ADD ESP,0x4 */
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
    {   /* 0065e4ae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e4b0u; recomp_jump(c, 0x65e4bfu); return; }  /* 0065e4b0 JE 0x65e4bf */
    c->eip = 0x65e4b0u; recomp_jump(c, 0x65e4b2u); return;
}
__attribute__((noinline)) void fn_0065e4b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0065e4b2 MOV ECX,dword ptr [EBX] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0065e4b4 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0065e4b6 MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x65e4bdu; recomp_jump(c, 0x65e4c1u); return;  /* 0065e4bd JMP 0x65e4c1 */
}
__attribute__((noinline)) void fn_0065e4bf(X86 *RECOMP_CTX c) {
    {   /* 0065e4bf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65e4bfu; recomp_jump(c, 0x65e4c1u); return;
}
__attribute__((noinline)) void fn_0065e4c1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x4u));  /* 0065e4c1 MOV EDX,dword ptr [EBX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0065e4c4 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[0]));  /* 0065e4c7 MOV dword ptr [EBX + 0x4],EAX */
    c->eip = 0x65e4c7u; recomp_jump(c, 0x65e4cau); return;
}
__attribute__((noinline)) void fn_0065e4ca(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(c->r[6]));  /* 0065e4ca MOV dword ptr [EBX],ESI */
    c->eip = 0x65e4cau; recomp_jump(c, 0x65e4ccu); return;
}
__attribute__((noinline)) void fn_0065e4cc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0065e4cc MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0065e4d0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e4d2u; recomp_jump(c, 0x65e519u); return; }  /* 0065e4d2 JE 0x65e519 */
    c->eip = 0x65e4d2u; recomp_jump(c, 0x65e4d4u); return;
}
__attribute__((noinline)) void fn_0065e4d4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065e4d4 MOV ECX,EBP */
    {   /* 0065e4d6 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e4dbu);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65e4d6u; recomp_jump(c, 0x65e4dbu); return;
}
__attribute__((noinline)) void fn_0065e4db(X86 *RECOMP_CTX c) {
    {   /* 0065e4db TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e4ddu; recomp_jump(c, 0x65e514u); return; }  /* 0065e4dd JE 0x65e514 */
    c->eip = 0x65e4ddu; recomp_jump(c, 0x65e4dfu); return;
}
__attribute__((noinline)) void fn_0065e4df(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065e4df MOV ECX,EBP */
    {   /* 0065e4e1 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e4e6u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65e4e1u; recomp_jump(c, 0x65e4e6u); return;
}
__attribute__((noinline)) void fn_0065e4e6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0065e4e6 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0065e4e9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e4ebu; recomp_jump(c, 0x65e4f2u); return; }  /* 0065e4eb JNE 0x65e4f2 */
    c->eip = 0x65e4ebu; recomp_jump(c, 0x65e4edu); return;
}
__attribute__((noinline)) void fn_0065e4ed(X86 *RECOMP_CTX c) {
    {   /* 0065e4ed CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65e4f0u; recomp_jump(c, 0x65e509u); return; }  /* 0065e4f0 JE 0x65e509 */
    c->eip = 0x65e4f0u; recomp_jump(c, 0x65e4f2u); return;
}
__attribute__((noinline)) void fn_0065e4f2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065e4f2 MOV ECX,EBP */
    {   /* 0065e4f4 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e4f9u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65e4f4u; recomp_jump(c, 0x65e4f9u); return;
}
__attribute__((noinline)) void fn_0065e4f9(X86 *RECOMP_CTX c) {
    {   /* 0065e4f9 CMP dword ptr [EAX],ESI */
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
    if (!c->eflags_zf) { c->eip = 0x65e4fbu; recomp_jump(c, 0x65e509u); return; }  /* 0065e4fb JNE 0x65e509 */
    c->eip = 0x65e4fbu; recomp_jump(c, 0x65e4fdu); return;
}
__attribute__((noinline)) void fn_0065e4fd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065e4fd MOV ECX,EBP */
    {   /* 0065e4ff CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e504u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65e4ffu; recomp_jump(c, 0x65e504u); return;
}
__attribute__((noinline)) void fn_0065e504(X86 *RECOMP_CTX c) {
    {   /* 0065e504 CMP dword ptr [EAX + 0x4],EDI */
        uint32_t ad_ = (c->r[0] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x65e507u; recomp_jump(c, 0x65e514u); return; }  /* 0065e507 JE 0x65e514 */
    c->eip = 0x65e507u; recomp_jump(c, 0x65e509u); return;
}
__attribute__((noinline)) void fn_0065e509(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065e509 MOV ECX,EBP */
    {   /* 0065e50b CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e510u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65e50bu; recomp_jump(c, 0x65e510u); return;
}
__attribute__((noinline)) void fn_0065e510(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0065e510 MOV EDI,EAX */
    c->eip = 0x65e512u; recomp_jump(c, 0x65e519u); return;  /* 0065e512 JMP 0x65e519 */
}
__attribute__((noinline)) void fn_0065e514(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 0065e514 MOV byte ptr [ESP + 0x13],0x0 */
    c->eip = 0x65e514u; recomp_jump(c, 0x65e519u); return;
}
__attribute__((noinline)) void fn_0065e519(X86 *RECOMP_CTX c) {
    {   /* 0065e519 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e51bu; recomp_jump(c, 0x65e353u); return; }  /* 0065e51b JNE 0x65e353 */
    c->eip = 0x65e51bu; recomp_jump(c, 0x65e521u); return;
}
__attribute__((noinline)) void fn_0065e521(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065e521 MOV ECX,EBP */
    {   /* 0065e523 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e528u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65e523u; recomp_jump(c, 0x65e528u); return;
}
__attribute__((noinline)) void fn_0065e528(X86 *RECOMP_CTX c) {
    {   /* 0065e528 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[3];  /* 0065e52a MOV ESI,EBX */
    if (c->eflags_zf) { c->eip = 0x65e52cu; recomp_jump(c, 0x65e547u); return; }  /* 0065e52c JE 0x65e547 */
    c->eip = 0x65e52cu; recomp_jump(c, 0x65e52eu); return;
}
__attribute__((noinline)) void fn_0065e52e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0065e52e MOV EDI,EDI */
    c->eip = 0x65e52eu; recomp_jump(c, 0x65e530u); return;
}
__attribute__((noinline)) void fn_0065e530(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0065e530 MOV EAX,dword ptr [ESI] */
    {   /* 0065e532 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e534u; recomp_jump(c, 0x65e547u); return; }  /* 0065e534 JE 0x65e547 */
    c->eip = 0x65e534u; recomp_jump(c, 0x65e536u); return;
}
__attribute__((noinline)) void fn_0065e536(X86 *RECOMP_CTX c) {
    {   /* 0065e536 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e538 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065e539 MOV ECX,EBP */
    {   /* 0065e53b CALL 0x665430 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e540u);
        recomp_call(c, 0x665430u);
    }
    c->eip = 0x65e53bu; recomp_jump(c, 0x65e540u); return;
}
__attribute__((noinline)) void fn_0065e540(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0065e540 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0065e543 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e545u; recomp_jump(c, 0x65e530u); return; }  /* 0065e545 JNE 0x65e530 */
    c->eip = 0x65e545u; recomp_jump(c, 0x65e547u); return;
}
__attribute__((noinline)) void fn_0065e547(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0065e547 MOV ECX,EBX */
    {   /* 0065e549 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e54eu);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x65e549u; recomp_jump(c, 0x65e54eu); return;
}
__attribute__((noinline)) void fn_0065e54e(X86 *RECOMP_CTX c) {
    {   /* 0065e54e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e54f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e554u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x65e54fu; recomp_jump(c, 0x65e554u); return;
}
__attribute__((noinline)) void fn_0065e554(X86 *RECOMP_CTX c) {
    {   /* 0065e554 ADD ESP,0x4 */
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
    c->eip = 0x65e554u; recomp_jump(c, 0x65e557u); return;
}
__attribute__((noinline)) void fn_0065e557(X86 *RECOMP_CTX c) {
    {   /* 0065e557 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065e558 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065e559 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065e55a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0065e55b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0065e55e RET 0x8 */
}
__attribute__((noinline)) void fn_0065e570(X86 *RECOMP_CTX c) {
    {   /* 0065e570 SUB ESP,0x14 */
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
    {   /* 0065e573 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e574 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[1] + 0xcu);  /* 0065e575 LEA EBX,dword ptr [ECX + 0xc] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0065e578 MOV dword ptr [ESP + 0x18],ECX */
    {   /* 0065e57c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0065e57d MOV ECX,EBX */
    {   /* 0065e57f CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e584u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65e57fu; recomp_jump(c, 0x65e584u); return;
}
__attribute__((noinline)) void fn_0065e584(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0065e584 MOV EBP,EAX */
    c->r[6] = rd32(c->r[5]);  /* 0065e586 MOV ESI,dword ptr [EBP] */
    {   /* 0065e589 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e58b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e590u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x65e58bu; recomp_jump(c, 0x65e590u); return;
}
__attribute__((noinline)) void fn_0065e590(X86 *RECOMP_CTX c) {
    {   /* 0065e590 ADD ESP,0x4 */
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
    {   /* 0065e593 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e595u; recomp_jump(c, 0x65e5aau); return; }  /* 0065e595 JE 0x65e5aa */
    c->eip = 0x65e595u; recomp_jump(c, 0x65e597u); return;
}
__attribute__((noinline)) void fn_0065e597(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0065e597 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0065e59d MOV dword ptr [EAX + 0x4],0x0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0065e5a4 MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x65e5a8u; recomp_jump(c, 0x65e5b2u); return;  /* 0065e5a8 JMP 0x65e5b2 */
}
__attribute__((noinline)) void fn_0065e5aa(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0065e5aa MOV dword ptr [ESP + 0x10],0x0 */
    c->eip = 0x65e5aau; recomp_jump(c, 0x65e5b2u); return;
}
__attribute__((noinline)) void fn_0065e5b2(X86 *RECOMP_CTX c) {
    {   /* 0065e5b2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e5b4u; recomp_jump(c, 0x65e5ccu); return; }  /* 0065e5b4 JNE 0x65e5cc */
    c->eip = 0x65e5b4u; recomp_jump(c, 0x65e5b6u); return;
}
__attribute__((noinline)) void fn_0065e5b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0065e5b6 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0065e5ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e5bb CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e5c0u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x65e5bbu; recomp_jump(c, 0x65e5c0u); return;
}
__attribute__((noinline)) void fn_0065e5c0(X86 *RECOMP_CTX c) {
    {   /* 0065e5c0 ADD ESP,0x4 */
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
    {   /* 0065e5c3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065e5c4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065e5c5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0065e5c6 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0065e5c9 RET 0x8 */
}
__attribute__((noinline)) void fn_0065e5cc(X86 *RECOMP_CTX c) {
    wr32(0xae4c2cu, (uint32_t)(0x83u));  /* 0065e5cc MOV dword ptr [0xae4c2c],0x83 */
    wr8((c->r[4] + 0xfu), (uint8_t)(0x1u));  /* 0065e5d6 MOV byte ptr [ESP + 0xf],0x1 */
    {   /* 0065e5db PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[4] = c->r[4];  /* 0065e5dc LEA ESP,dword ptr [ESP] */
    c->eip = 0x65e5dcu; recomp_jump(c, 0x65e5e0u); return;
}
__attribute__((noinline)) void fn_0065e5e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 0065e5e0 MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 0065e5e3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e5e5u; recomp_jump(c, 0x65e5f1u); return; }  /* 0065e5e5 JNE 0x65e5f1 */
    c->eip = 0x65e5e5u; recomp_jump(c, 0x65e5e7u); return;
}
__attribute__((noinline)) void fn_0065e5e7(X86 *RECOMP_CTX c) {
    {   /* 0065e5e7 CMP dword ptr [EBP],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65e5ebu; recomp_jump(c, 0x65e869u); return; }  /* 0065e5eb JE 0x65e869 */
    c->eip = 0x65e5ebu; recomp_jump(c, 0x65e5f1u); return;
}
__attribute__((noinline)) void fn_0065e5f1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[5]);  /* 0065e5f1 MOV ESI,dword ptr [EBP] */
    {   /* 0065e5f4 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065e5f6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = c->r[0];  /* 0065e5f8 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x65e5fau; recomp_jump(c, 0x65e861u); return; }  /* 0065e5fa JE 0x65e861 */
    c->eip = 0x65e5fau; recomp_jump(c, 0x65e600u); return;
}
__attribute__((noinline)) void fn_0065e600(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0065e600 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[1] = shr32_f(c, c->r[1], 0x15u);  /* 0065e603 SHR ECX,0x15 */
    {   /* 0065e606 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e609u; recomp_jump(c, 0x65e861u); return; }  /* 0065e609 JNE 0x65e861 */
    c->eip = 0x65e609u; recomp_jump(c, 0x65e60fu); return;
}
__attribute__((noinline)) void fn_0065e60f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0065e60f MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0065e611 MOV ECX,ESI */
    {   /* 0065e613 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65e619u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65e613u; recomp_jump(c, 0x65e619u); return;
}
__attribute__((noinline)) void fn_0065e619(X86 *RECOMP_CTX c) {
    {   /* 0065e619 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e61bu; recomp_jump(c, 0x65e61fu); return; }  /* 0065e61b JE 0x65e61f */
    c->eip = 0x65e61bu; recomp_jump(c, 0x65e61du); return;
}
__attribute__((noinline)) void fn_0065e61d(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[6];  /* 0065e61d MOV EDI,ESI */
    c->eip = 0x65e61du; recomp_jump(c, 0x65e61fu); return;
}
__attribute__((noinline)) void fn_0065e61f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0065e61f MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = c->r[0];  /* 0065e622 MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0xbu);  /* 0065e624 SHR ECX,0xb */
    {   /* 0065e627 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e62au; recomp_jump(c, 0x65e7d9u); return; }  /* 0065e62a JNE 0x65e7d9 */
    c->eip = 0x65e62au; recomp_jump(c, 0x65e630u); return;
}
__attribute__((noinline)) void fn_0065e630(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 0065e630 SHR EAX,0x5 */
    {   /* 0065e633 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e635u; recomp_jump(c, 0x65e7d9u); return; }  /* 0065e635 JNE 0x65e7d9 */
    c->eip = 0x65e635u; recomp_jump(c, 0x65e63bu); return;
}
__attribute__((noinline)) void fn_0065e63b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065e63b MOV ECX,ESI */
    {   /* 0065e63d CALL 0x6454b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e642u);
        recomp_call(c, 0x6454b0u);
    }
    c->eip = 0x65e63du; recomp_jump(c, 0x65e642u); return;
}
__attribute__((noinline)) void fn_0065e642(X86 *RECOMP_CTX c) {
    {   /* 0065e642 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x65e645u; recomp_jump(c, 0x65e7d9u); return; }  /* 0065e645 JNE 0x65e7d9 */
    c->eip = 0x65e645u; recomp_jump(c, 0x65e64bu); return;
}
__attribute__((noinline)) void fn_0065e64b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0065e64b MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0065e64d MOV ECX,ESI */
    {   /* 0065e64f CALL dword ptr [EDX + 0x1f0] */
        uint32_t t_ = rd32((c->r[2] + 0x1f0u));
        c->r[4] -= 4; wr32(c->r[4], 0x65e655u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65e64fu; recomp_jump(c, 0x65e655u); return;
}
__attribute__((noinline)) void fn_0065e655(X86 *RECOMP_CTX c) {
    {   /* 0065e655 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e657u; recomp_jump(c, 0x65e684u); return; }  /* 0065e657 JNE 0x65e684 */
    c->eip = 0x65e657u; recomp_jump(c, 0x65e659u); return;
}
__attribute__((noinline)) void fn_0065e659(X86 *RECOMP_CTX c) {
    {   /* 0065e659 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e65bu; recomp_jump(c, 0x65e684u); return; }  /* 0065e65b JE 0x65e684 */
    c->eip = 0x65e65bu; recomp_jump(c, 0x65e65du); return;
}
__attribute__((noinline)) void fn_0065e65d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0065e65d MOV EAX,dword ptr [EDI] */
    {   /* 0065e65f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0065e661 MOV ECX,EDI */
    {   /* 0065e663 CALL dword ptr [EAX + 0x334] */
        uint32_t t_ = rd32((c->r[0] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x65e669u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65e663u; recomp_jump(c, 0x65e669u); return;
}
__attribute__((noinline)) void fn_0065e669(X86 *RECOMP_CTX c) {
    {   /* 0065e669 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e66bu; recomp_jump(c, 0x65e684u); return; }  /* 0065e66b JNE 0x65e684 */
    c->eip = 0x65e66bu; recomp_jump(c, 0x65e66du); return;
}
__attribute__((noinline)) void fn_0065e66d(X86 *RECOMP_CTX c) {
    wr32(0xae4c2cu, (uint32_t)(0x85u));  /* 0065e66d MOV dword ptr [0xae4c2c],0x85 */
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065e677 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0065e67a MOV EDX,dword ptr [ECX] */
    {   /* 0065e67c CALL dword ptr [EDX + 0x20] */
        uint32_t t_ = rd32((c->r[2] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x65e67fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65e67cu; recomp_jump(c, 0x65e67fu); return;
}
__attribute__((noinline)) void fn_0065e67f(X86 *RECOMP_CTX c) {
    c->eip = 0x65e67fu; recomp_jump(c, 0x65e814u); return;  /* 0065e67f JMP 0x65e814 */
}
__attribute__((noinline)) void fn_0065e684(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065e684 MOV ECX,ESI */
    wr32(0xae4c2cu, (uint32_t)(0x86u));  /* 0065e686 MOV dword ptr [0xae4c2c],0x86 */
    {   /* 0065e690 CALL 0x645460 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e695u);
        recomp_call(c, 0x645460u);
    }
    c->eip = 0x65e690u; recomp_jump(c, 0x65e695u); return;
}
__attribute__((noinline)) void fn_0065e695(X86 *RECOMP_CTX c) {
    {   /* 0065e695 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = 0xad5064u;  /* 0065e699 MOV ECX,0xad5064 */
    {   /* 0065e69e CALL 0x4029e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e6a3u);
        recomp_call(c, 0x4029e0u);
    }
    c->eip = 0x65e69eu; recomp_jump(c, 0x65e6a3u); return;
}
__attribute__((noinline)) void fn_0065e6a3(X86 *RECOMP_CTX c) {
    {   /* 0065e6a3 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0065e6a7 FLD float ptr [0x9f0cd8] */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0065e6ad FLD float ptr [ESP + 0x18] */
    {   /* 0065e6b1 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e6b3 FNSTSW AX */
    {   /* 0065e6b5 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x65e6b8u; recomp_jump(c, 0x65e6c6u); return; }  /* 0065e6b8 JP 0x65e6c6 */
    c->eip = 0x65e6b8u; recomp_jump(c, 0x65e6bau); return;
}
__attribute__((noinline)) void fn_0065e6ba(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065e6ba MOV ECX,ESI */
    {   /* 0065e6bc CALL 0x6454d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e6c1u);
        recomp_call(c, 0x6454d0u);
    }
    c->eip = 0x65e6bcu; recomp_jump(c, 0x65e6c1u); return;
}
__attribute__((noinline)) void fn_0065e6c1(X86 *RECOMP_CTX c) {
    c->eip = 0x65e6c1u; recomp_jump(c, 0x65e814u); return;  /* 0065e6c1 JMP 0x65e814 */
}
__attribute__((noinline)) void fn_0065e6c6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0065e6c6 FLD float ptr [ESP + 0x1c] */
    {   /* 0065e6ca FSUB float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0065e6ce FCOMP float ptr [0x9ff030] */
        fcom(c, ST(c, 0), (double)rdf32(0x9ff030u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e6d4 FNSTSW AX */
    {   /* 0065e6d6 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e6d9u; recomp_jump(c, 0x65e701u); return; }  /* 0065e6d9 JE 0x65e701 */
    c->eip = 0x65e6d9u; recomp_jump(c, 0x65e6dbu); return;
}
__attribute__((noinline)) void fn_0065e6db(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0065e6db FLD float ptr [ESP + 0x18] */
    {   /* 0065e6df FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e6e3 FNSTSW AX */
    {   /* 0065e6e5 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e6e8u; recomp_jump(c, 0x65e701u); return; }  /* 0065e6e8 JE 0x65e701 */
    c->eip = 0x65e6e8u; recomp_jump(c, 0x65e6eau); return;
}
__attribute__((noinline)) void fn_0065e6ea(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0065e6ea FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0065e6f0 FLD float ptr [ESP + 0x28] */
    {   /* 0065e6f4 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e6f6 FNSTSW AX */
    {   /* 0065e6f8 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x65e6fbu; recomp_jump(c, 0x65e7cdu); return; }  /* 0065e6fb JNP 0x65e7cd */
    c->eip = 0x65e6fbu; recomp_jump(c, 0x65e701u); return;
}
__attribute__((noinline)) void fn_0065e701(X86 *RECOMP_CTX c) {
    wr32(0xae4c2cu, (uint32_t)(0x87u));  /* 0065e701 MOV dword ptr [0xae4c2c],0x87 */
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065e70b MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0065e70e MOV EAX,dword ptr [ECX] */
    {   /* 0065e710 CALL dword ptr [EAX + 0x164] */
        uint32_t t_ = rd32((c->r[0] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x65e716u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65e710u; recomp_jump(c, 0x65e716u); return;
}
__attribute__((noinline)) void fn_0065e716(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0065e716 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e71c FNSTSW AX */
    {   /* 0065e71e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e721u; recomp_jump(c, 0x65e747u); return; }  /* 0065e721 JNE 0x65e747 */
    c->eip = 0x65e721u; recomp_jump(c, 0x65e723u); return;
}
__attribute__((noinline)) void fn_0065e723(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065e723 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 0065e726 FSUB float ptr [0xad7ee4] */
        double v_ = (double)rdf32(0xad7ee4u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = rd32(c->r[1]);  /* 0065e72c MOV EDX,dword ptr [ECX] */
    {   /* 0065e72e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e72f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0065e732 CALL dword ptr [EDX + 0x160] */
        uint32_t t_ = rd32((c->r[2] + 0x160u));
        c->r[4] -= 4; wr32(c->r[4], 0x65e738u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65e732u; recomp_jump(c, 0x65e738u); return;
}
__attribute__((noinline)) void fn_0065e738(X86 *RECOMP_CTX c) {
    wr32(0xae4c2cu, (uint32_t)(0x1f9u));  /* 0065e738 MOV dword ptr [0xae4c2c],0x1f9 */
    c->eip = 0x65e742u; recomp_jump(c, 0x65e814u); return;  /* 0065e742 JMP 0x65e814 */
}
__attribute__((noinline)) void fn_0065e747(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0065e747 MOV ECX,dword ptr [ESP + 0x28] */
    fdrop(c);  /* 0065e74b FSTP ST0 */
    c->r[0] = rd32(c->r[6]);  /* 0065e74d MOV EAX,dword ptr [ESI] */
    {   /* 0065e74f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065e750 MOV ECX,ESI */
    {   /* 0065e752 CALL dword ptr [EAX + 0x1c0] */
        uint32_t t_ = rd32((c->r[0] + 0x1c0u));
        c->r[4] -= 4; wr32(c->r[4], 0x65e758u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65e752u; recomp_jump(c, 0x65e758u); return;
}
__attribute__((noinline)) void fn_0065e758(X86 *RECOMP_CTX c) {
    wr32(0xae4c2cu, (uint32_t)(0x88u));  /* 0065e758 MOV dword ptr [0xae4c2c],0x88 */
    {   /* 0065e762 CALL 0x4f00a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e767u);
        recomp_call(c, 0x4f00a0u);
    }
    c->eip = 0x65e762u; recomp_jump(c, 0x65e767u); return;
}
__attribute__((noinline)) void fn_0065e767(X86 *RECOMP_CTX c) {
    {   /* 0065e767 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e769u; recomp_jump(c, 0x65e772u); return; }  /* 0065e769 JE 0x65e772 */
    c->eip = 0x65e769u; recomp_jump(c, 0x65e76bu); return;
}
__attribute__((noinline)) void fn_0065e76b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065e76b MOV ECX,ESI */
    {   /* 0065e76d CALL 0x4cd960 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e772u);
        recomp_call(c, 0x4cd960u);
    }
    c->eip = 0x65e76du; recomp_jump(c, 0x65e772u); return;
}
__attribute__((noinline)) void fn_0065e772(X86 *RECOMP_CTX c) {
    wr32(0xae4c2cu, (uint32_t)(0x89u));  /* 0065e772 MOV dword ptr [0xae4c2c],0x89 */
    c->r[2] = rd32(c->r[6]);  /* 0065e77c MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0065e77e MOV ECX,ESI */
    {   /* 0065e780 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65e786u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65e780u; recomp_jump(c, 0x65e786u); return;
}
__attribute__((noinline)) void fn_0065e786(X86 *RECOMP_CTX c) {
    {   /* 0065e786 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e788u; recomp_jump(c, 0x65e7bfu); return; }  /* 0065e788 JE 0x65e7bf */
    c->eip = 0x65e788u; recomp_jump(c, 0x65e78au); return;
}
__attribute__((noinline)) void fn_0065e78a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065e78a MOV ECX,ESI */
    {   /* 0065e78c CALL 0x5d47e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e791u);
        recomp_call(c, 0x5d47e0u);
    }
    c->eip = 0x65e78cu; recomp_jump(c, 0x65e791u); return;
}
__attribute__((noinline)) void fn_0065e791(X86 *RECOMP_CTX c) {
    {   /* 0065e791 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x65e794u; recomp_jump(c, 0x65e7bfu); return; }  /* 0065e794 JNE 0x65e7bf */
    c->eip = 0x65e794u; recomp_jump(c, 0x65e796u); return;
}
__attribute__((noinline)) void fn_0065e796(X86 *RECOMP_CTX c) {
    {   /* 0065e796 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e798 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0065e799 MOV ECX,EBX */
    wr32(0xae4c2cu, (uint32_t)(0x8au));  /* 0065e79b MOV dword ptr [0xae4c2c],0x8a */
    {   /* 0065e7a5 CALL 0x665430 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e7aau);
        recomp_call(c, 0x665430u);
    }
    c->eip = 0x65e7a5u; recomp_jump(c, 0x65e7aau); return;
}
__attribute__((noinline)) void fn_0065e7aa(X86 *RECOMP_CTX c) {
    {   /* 0065e7aa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e7ac PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e7ae PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e7b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0065e7b1 MOV ECX,EBX */
    {   /* 0065e7b3 CALL 0x665370 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e7b8u);
        recomp_call(c, 0x665370u);
    }
    c->eip = 0x65e7b3u; recomp_jump(c, 0x65e7b8u); return;
}
__attribute__((noinline)) void fn_0065e7b8(X86 *RECOMP_CTX c) {
    {   /* 0065e7b8 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 0065e7ba MOV byte ptr [ESP + 0x13],0x0 */
    c->eip = 0x65e7bau; recomp_jump(c, 0x65e7bfu); return;
}
__attribute__((noinline)) void fn_0065e7bf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065e7bf MOV ECX,ESI */
    {   /* 0065e7c1 CALL 0x6454b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e7c6u);
        recomp_call(c, 0x6454b0u);
    }
    c->eip = 0x65e7c1u; recomp_jump(c, 0x65e7c6u); return;
}
__attribute__((noinline)) void fn_0065e7c6(X86 *RECOMP_CTX c) {
    {   /* 0065e7c6 CMP EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x65e7c9u; recomp_jump(c, 0x65e7cdu); return; }  /* 0065e7c9 JE 0x65e7cd */
    c->eip = 0x65e7c9u; recomp_jump(c, 0x65e7cbu); return;
}
__attribute__((noinline)) void fn_0065e7cb(X86 *RECOMP_CTX c) {
    {   /* 0065e7cb XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65e7cbu; recomp_jump(c, 0x65e7cdu); return;
}
__attribute__((noinline)) void fn_0065e7cd(X86 *RECOMP_CTX c) {
    wr32(0xae4c2cu, (uint32_t)(0x1f9u));  /* 0065e7cd MOV dword ptr [0xae4c2c],0x1f9 */
    c->eip = 0x65e7d7u; recomp_jump(c, 0x65e814u); return;  /* 0065e7d7 JMP 0x65e814 */
}
__attribute__((noinline)) void fn_0065e7d9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0065e7d9 MOV EDI,dword ptr [ESP + 0x14] */
    wr32(0xae4c2cu, (uint32_t)(0x84u));  /* 0065e7dd MOV dword ptr [0xae4c2c],0x84 */
    {   /* 0065e7e7 CMP dword ptr [EDI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65e7eau; recomp_jump(c, 0x65e812u); return; }  /* 0065e7ea JE 0x65e812 */
    c->eip = 0x65e7eau; recomp_jump(c, 0x65e7ecu); return;
}
__attribute__((noinline)) void fn_0065e7ec(X86 *RECOMP_CTX c) {
    {   /* 0065e7ec PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e7ee CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e7f3u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x65e7eeu; recomp_jump(c, 0x65e7f3u); return;
}
__attribute__((noinline)) void fn_0065e7f3(X86 *RECOMP_CTX c) {
    {   /* 0065e7f3 ADD ESP,0x4 */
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
    {   /* 0065e7f6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e7f8u; recomp_jump(c, 0x65e807u); return; }  /* 0065e7f8 JE 0x65e807 */
    c->eip = 0x65e7f8u; recomp_jump(c, 0x65e7fau); return;
}
__attribute__((noinline)) void fn_0065e7fa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0065e7fa MOV ECX,dword ptr [EDI] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0065e7fc MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0065e7fe MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x65e805u; recomp_jump(c, 0x65e809u); return;  /* 0065e805 JMP 0x65e809 */
}
__attribute__((noinline)) void fn_0065e807(X86 *RECOMP_CTX c) {
    {   /* 0065e807 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65e807u; recomp_jump(c, 0x65e809u); return;
}
__attribute__((noinline)) void fn_0065e809(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0065e809 MOV EDX,dword ptr [EDI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0065e80c MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 0065e80f MOV dword ptr [EDI + 0x4],EAX */
    c->eip = 0x65e80fu; recomp_jump(c, 0x65e812u); return;
}
__attribute__((noinline)) void fn_0065e812(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 0065e812 MOV dword ptr [EDI],ESI */
    c->eip = 0x65e812u; recomp_jump(c, 0x65e814u); return;
}
__attribute__((noinline)) void fn_0065e814(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0065e814 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0065e818 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e81au; recomp_jump(c, 0x65e861u); return; }  /* 0065e81a JE 0x65e861 */
    c->eip = 0x65e81au; recomp_jump(c, 0x65e81cu); return;
}
__attribute__((noinline)) void fn_0065e81c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0065e81c MOV ECX,EBX */
    {   /* 0065e81e CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e823u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65e81eu; recomp_jump(c, 0x65e823u); return;
}
__attribute__((noinline)) void fn_0065e823(X86 *RECOMP_CTX c) {
    {   /* 0065e823 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e825u; recomp_jump(c, 0x65e85cu); return; }  /* 0065e825 JE 0x65e85c */
    c->eip = 0x65e825u; recomp_jump(c, 0x65e827u); return;
}
__attribute__((noinline)) void fn_0065e827(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0065e827 MOV ECX,EBX */
    {   /* 0065e829 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e82eu);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65e829u; recomp_jump(c, 0x65e82eu); return;
}
__attribute__((noinline)) void fn_0065e82e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0065e82e MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0065e831 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e833u; recomp_jump(c, 0x65e83au); return; }  /* 0065e833 JNE 0x65e83a */
    c->eip = 0x65e833u; recomp_jump(c, 0x65e835u); return;
}
__attribute__((noinline)) void fn_0065e835(X86 *RECOMP_CTX c) {
    {   /* 0065e835 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65e838u; recomp_jump(c, 0x65e851u); return; }  /* 0065e838 JE 0x65e851 */
    c->eip = 0x65e838u; recomp_jump(c, 0x65e83au); return;
}
__attribute__((noinline)) void fn_0065e83a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0065e83a MOV ECX,EBX */
    {   /* 0065e83c CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e841u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65e83cu; recomp_jump(c, 0x65e841u); return;
}
__attribute__((noinline)) void fn_0065e841(X86 *RECOMP_CTX c) {
    {   /* 0065e841 CMP dword ptr [EAX],ESI */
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
    if (!c->eflags_zf) { c->eip = 0x65e843u; recomp_jump(c, 0x65e851u); return; }  /* 0065e843 JNE 0x65e851 */
    c->eip = 0x65e843u; recomp_jump(c, 0x65e845u); return;
}
__attribute__((noinline)) void fn_0065e845(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0065e845 MOV ECX,EBX */
    {   /* 0065e847 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e84cu);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65e847u; recomp_jump(c, 0x65e84cu); return;
}
__attribute__((noinline)) void fn_0065e84c(X86 *RECOMP_CTX c) {
    {   /* 0065e84c CMP dword ptr [EAX + 0x4],EBP */
        uint32_t ad_ = (c->r[0] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x65e84fu; recomp_jump(c, 0x65e85cu); return; }  /* 0065e84f JE 0x65e85c */
    c->eip = 0x65e84fu; recomp_jump(c, 0x65e851u); return;
}
__attribute__((noinline)) void fn_0065e851(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0065e851 MOV ECX,EBX */
    {   /* 0065e853 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e858u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65e853u; recomp_jump(c, 0x65e858u); return;
}
__attribute__((noinline)) void fn_0065e858(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0065e858 MOV EBP,EAX */
    c->eip = 0x65e85au; recomp_jump(c, 0x65e861u); return;  /* 0065e85a JMP 0x65e861 */
}
__attribute__((noinline)) void fn_0065e85c(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 0065e85c MOV byte ptr [ESP + 0x13],0x0 */
    c->eip = 0x65e85cu; recomp_jump(c, 0x65e861u); return;
}
__attribute__((noinline)) void fn_0065e861(X86 *RECOMP_CTX c) {
    {   /* 0065e861 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e863u; recomp_jump(c, 0x65e5e0u); return; }  /* 0065e863 JNE 0x65e5e0 */
    c->eip = 0x65e863u; recomp_jump(c, 0x65e869u); return;
}
__attribute__((noinline)) void fn_0065e869(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0065e869 MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 0065e86d ADD EDI,0x18 */
        uint32_t a_ = c->r[7], b_ = 0x18u;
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
    c->r[1] = c->r[7];  /* 0065e870 MOV ECX,EDI */
    {   /* 0065e872 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e877u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65e872u; recomp_jump(c, 0x65e877u); return;
}
__attribute__((noinline)) void fn_0065e877(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0065e877 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0065e87b TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[3];  /* 0065e87d MOV ESI,EBX */
    if (c->eflags_zf) { c->eip = 0x65e87fu; recomp_jump(c, 0x65e898u); return; }  /* 0065e87f JE 0x65e898 */
    c->eip = 0x65e87fu; recomp_jump(c, 0x65e881u); return;
}
__attribute__((noinline)) void fn_0065e881(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0065e881 MOV EAX,dword ptr [ESI] */
    {   /* 0065e883 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e885u; recomp_jump(c, 0x65e898u); return; }  /* 0065e885 JE 0x65e898 */
    c->eip = 0x65e885u; recomp_jump(c, 0x65e887u); return;
}
__attribute__((noinline)) void fn_0065e887(X86 *RECOMP_CTX c) {
    {   /* 0065e887 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e889 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0065e88a MOV ECX,EDI */
    {   /* 0065e88c CALL 0x665430 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e891u);
        recomp_call(c, 0x665430u);
    }
    c->eip = 0x65e88cu; recomp_jump(c, 0x65e891u); return;
}
__attribute__((noinline)) void fn_0065e891(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0065e891 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0065e894 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e896u; recomp_jump(c, 0x65e881u); return; }  /* 0065e896 JNE 0x65e881 */
    c->eip = 0x65e896u; recomp_jump(c, 0x65e898u); return;
}
__attribute__((noinline)) void fn_0065e898(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0065e898 MOV ECX,EBX */
    {   /* 0065e89a CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e89fu);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x65e89au; recomp_jump(c, 0x65e89fu); return;
}
__attribute__((noinline)) void fn_0065e89f(X86 *RECOMP_CTX c) {
    {   /* 0065e89f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e8a0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e8a5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x65e8a0u; recomp_jump(c, 0x65e8a5u); return;
}
__attribute__((noinline)) void fn_0065e8a5(X86 *RECOMP_CTX c) {
    {   /* 0065e8a5 ADD ESP,0x4 */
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
    {   /* 0065e8a8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065e8a9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065e8aa POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065e8ab POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0065e8ac ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0065e8af RET 0x8 */
}
__attribute__((noinline)) void fn_0065e8c0(X86 *RECOMP_CTX c) {
    {   /* 0065e8c0 SUB ESP,0xc */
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
    {   /* 0065e8c3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e8c4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e8c5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0065e8c6 MOV EBP,ECX */
    {   /* 0065e8c8 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e8cdu);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65e8c8u; recomp_jump(c, 0x65e8cdu); return;
}
__attribute__((noinline)) void fn_0065e8cd(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0065e8cd MOV EDI,EAX */
    c->r[0] = rd32(c->r[7]);  /* 0065e8cf MOV EAX,dword ptr [EDI] */
    {   /* 0065e8d1 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065e8d3 CMP EAX,EBX */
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
    wr8((c->r[4] + 0xfu), (uint8_t)(0x1u));  /* 0065e8d5 MOV byte ptr [ESP + 0xf],0x1 */
    if (c->eflags_zf) { c->eip = 0x65e8dau; recomp_jump(c, 0x65eb2fu); return; }  /* 0065e8da JE 0x65eb2f */
    c->eip = 0x65e8dau; recomp_jump(c, 0x65e8e0u); return;
}
__attribute__((noinline)) void fn_0065e8e0(X86 *RECOMP_CTX c) {
    {   /* 0065e8e0 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e8e2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e8e7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x65e8e2u; recomp_jump(c, 0x65e8e7u); return;
}
__attribute__((noinline)) void fn_0065e8e7(X86 *RECOMP_CTX c) {
    {   /* 0065e8e7 ADD ESP,0x4 */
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
    {   /* 0065e8ea CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x65e8ecu; recomp_jump(c, 0x65e8f5u); return; }  /* 0065e8ec JE 0x65e8f5 */
    c->eip = 0x65e8ecu; recomp_jump(c, 0x65e8eeu); return;
}
__attribute__((noinline)) void fn_0065e8ee(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0065e8ee MOV dword ptr [EAX],EBX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0065e8f0 MOV dword ptr [EAX + 0x4],EBX */
    c->r[3] = c->r[0];  /* 0065e8f3 MOV EBX,EAX */
    c->eip = 0x65e8f3u; recomp_jump(c, 0x65e8f5u); return;
}
__attribute__((noinline)) void fn_0065e8f5(X86 *RECOMP_CTX c) {
    {   /* 0065e8f5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x65e8f5u; recomp_jump(c, 0x65e8f6u); return;
}
__attribute__((noinline)) void fn_0065e8f6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0065e8f6 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0065e8f9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e8fbu; recomp_jump(c, 0x65e906u); return; }  /* 0065e8fb JNE 0x65e906 */
    c->eip = 0x65e8fbu; recomp_jump(c, 0x65e8fdu); return;
}
__attribute__((noinline)) void fn_0065e8fd(X86 *RECOMP_CTX c) {
    {   /* 0065e8fd CMP dword ptr [EDI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65e900u; recomp_jump(c, 0x65eaddu); return; }  /* 0065e900 JE 0x65eadd */
    c->eip = 0x65e900u; recomp_jump(c, 0x65e906u); return;
}
__attribute__((noinline)) void fn_0065e906(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0065e906 MOV ESI,dword ptr [EDI] */
    {   /* 0065e908 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 0065e90a MOV EDI,EAX */
    if (c->eflags_zf) { c->eip = 0x65e90cu; recomp_jump(c, 0x65ead5u); return; }  /* 0065e90c JE 0x65ead5 */
    c->eip = 0x65e90cu; recomp_jump(c, 0x65e912u); return;
}
__attribute__((noinline)) void fn_0065e912(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0065e912 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = c->r[0];  /* 0065e915 MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x15u);  /* 0065e917 SHR ECX,0x15 */
    {   /* 0065e91a TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e91du; recomp_jump(c, 0x65ead5u); return; }  /* 0065e91d JNE 0x65ead5 */
    c->eip = 0x65e91du; recomp_jump(c, 0x65e923u); return;
}
__attribute__((noinline)) void fn_0065e923(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[0];  /* 0065e923 MOV EDX,EAX */
    c->r[2] = shr32_f(c, c->r[2], 0xbu);  /* 0065e925 SHR EDX,0xb */
    {   /* 0065e928 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e92bu; recomp_jump(c, 0x65ea5bu); return; }  /* 0065e92b JNE 0x65ea5b */
    c->eip = 0x65e92bu; recomp_jump(c, 0x65e931u); return;
}
__attribute__((noinline)) void fn_0065e931(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 0065e931 SHR EAX,0x5 */
    {   /* 0065e934 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e936u; recomp_jump(c, 0x65ea5bu); return; }  /* 0065e936 JNE 0x65ea5b */
    c->eip = 0x65e936u; recomp_jump(c, 0x65e93cu); return;
}
__attribute__((noinline)) void fn_0065e93c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065e93c MOV ECX,ESI */
    {   /* 0065e93e CALL 0x6454b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e943u);
        recomp_call(c, 0x6454b0u);
    }
    c->eip = 0x65e93eu; recomp_jump(c, 0x65e943u); return;
}
__attribute__((noinline)) void fn_0065e943(X86 *RECOMP_CTX c) {
    {   /* 0065e943 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x65e946u; recomp_jump(c, 0x65ea5bu); return; }  /* 0065e946 JNE 0x65ea5b */
    c->eip = 0x65e946u; recomp_jump(c, 0x65e94cu); return;
}
__attribute__((noinline)) void fn_0065e94c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065e94c MOV ECX,ESI */
    {   /* 0065e94e CALL 0x645460 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e953u);
        recomp_call(c, 0x645460u);
    }
    c->eip = 0x65e94eu; recomp_jump(c, 0x65e953u); return;
}
__attribute__((noinline)) void fn_0065e953(X86 *RECOMP_CTX c) {
    {   /* 0065e953 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = 0xad5064u;  /* 0065e957 MOV ECX,0xad5064 */
    {   /* 0065e95c CALL 0x4029e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e961u);
        recomp_call(c, 0x4029e0u);
    }
    c->eip = 0x65e95cu; recomp_jump(c, 0x65e961u); return;
}
__attribute__((noinline)) void fn_0065e961(X86 *RECOMP_CTX c) {
    {   /* 0065e961 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0065e965 FLD float ptr [0x9f0cd8] */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0065e96b FLD float ptr [ESP + 0x14] */
    {   /* 0065e96f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e971 FNSTSW AX */
    {   /* 0065e973 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x65e976u; recomp_jump(c, 0x65e984u); return; }  /* 0065e976 JP 0x65e984 */
    c->eip = 0x65e976u; recomp_jump(c, 0x65e978u); return;
}
__attribute__((noinline)) void fn_0065e978(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065e978 MOV ECX,ESI */
    {   /* 0065e97a CALL 0x6454d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65e97fu);
        recomp_call(c, 0x6454d0u);
    }
    c->eip = 0x65e97au; recomp_jump(c, 0x65e97fu); return;
}
__attribute__((noinline)) void fn_0065e97f(X86 *RECOMP_CTX c) {
    c->eip = 0x65e97fu; recomp_jump(c, 0x65ea88u); return;  /* 0065e97f JMP 0x65ea88 */
}
__attribute__((noinline)) void fn_0065e984(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0065e984 FLD float ptr [ESP + 0x18] */
    {   /* 0065e988 FSUB float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0065e98c FCOMP float ptr [0xa30e8c] */
        fcom(c, ST(c, 0), (double)rdf32(0xa30e8cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e992 FNSTSW AX */
    {   /* 0065e994 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e997u; recomp_jump(c, 0x65e9bfu); return; }  /* 0065e997 JE 0x65e9bf */
    c->eip = 0x65e997u; recomp_jump(c, 0x65e999u); return;
}
__attribute__((noinline)) void fn_0065e999(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0065e999 FLD float ptr [ESP + 0x14] */
    {   /* 0065e99d FCOMP float ptr [ESP + 0x18] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x18u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e9a1 FNSTSW AX */
    {   /* 0065e9a3 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65e9a6u; recomp_jump(c, 0x65e9bfu); return; }  /* 0065e9a6 JE 0x65e9bf */
    c->eip = 0x65e9a6u; recomp_jump(c, 0x65e9a8u); return;
}
__attribute__((noinline)) void fn_0065e9a8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0065e9a8 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0065e9ae FLD float ptr [ESP + 0x20] */
    {   /* 0065e9b2 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e9b4 FNSTSW AX */
    {   /* 0065e9b6 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x65e9b9u; recomp_jump(c, 0x65ea88u); return; }  /* 0065e9b9 JNP 0x65ea88 */
    c->eip = 0x65e9b9u; recomp_jump(c, 0x65e9bfu); return;
}
__attribute__((noinline)) void fn_0065e9bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065e9bf MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0065e9c2 MOV EAX,dword ptr [ECX] */
    {   /* 0065e9c4 CALL dword ptr [EAX + 0x164] */
        uint32_t t_ = rd32((c->r[0] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x65e9cau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65e9c4u; recomp_jump(c, 0x65e9cau); return;
}
__attribute__((noinline)) void fn_0065e9ca(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0065e9ca FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0065e9d0 FNSTSW AX */
    {   /* 0065e9d2 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65e9d5u; recomp_jump(c, 0x65e9f1u); return; }  /* 0065e9d5 JNE 0x65e9f1 */
    c->eip = 0x65e9d5u; recomp_jump(c, 0x65e9d7u); return;
}
__attribute__((noinline)) void fn_0065e9d7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0065e9d7 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 0065e9da FSUB float ptr [0xad7ee4] */
        double v_ = (double)rdf32(0xad7ee4u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = rd32(c->r[1]);  /* 0065e9e0 MOV EDX,dword ptr [ECX] */
    {   /* 0065e9e2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065e9e3 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0065e9e6 CALL dword ptr [EDX + 0x160] */
        uint32_t t_ = rd32((c->r[2] + 0x160u));
        c->r[4] -= 4; wr32(c->r[4], 0x65e9ecu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65e9e6u; recomp_jump(c, 0x65e9ecu); return;
}
__attribute__((noinline)) void fn_0065e9ec(X86 *RECOMP_CTX c) {
    c->eip = 0x65e9ecu; recomp_jump(c, 0x65ea88u); return;  /* 0065e9ec JMP 0x65ea88 */
}
__attribute__((noinline)) void fn_0065e9f1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0065e9f1 MOV ECX,dword ptr [ESP + 0x20] */
    fdrop(c);  /* 0065e9f5 FSTP ST0 */
    c->r[0] = rd32(c->r[6]);  /* 0065e9f7 MOV EAX,dword ptr [ESI] */
    {   /* 0065e9f9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065e9fa MOV ECX,ESI */
    {   /* 0065e9fc CALL dword ptr [EAX + 0x1c0] */
        uint32_t t_ = rd32((c->r[0] + 0x1c0u));
        c->r[4] -= 4; wr32(c->r[4], 0x65ea02u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65e9fcu; recomp_jump(c, 0x65ea02u); return;
}
__attribute__((noinline)) void fn_0065ea02(X86 *RECOMP_CTX c) {
    {   /* 0065ea02 CALL 0x4f00a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ea07u);
        recomp_call(c, 0x4f00a0u);
    }
    c->eip = 0x65ea02u; recomp_jump(c, 0x65ea07u); return;
}
__attribute__((noinline)) void fn_0065ea07(X86 *RECOMP_CTX c) {
    {   /* 0065ea07 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ea09u; recomp_jump(c, 0x65ea12u); return; }  /* 0065ea09 JE 0x65ea12 */
    c->eip = 0x65ea09u; recomp_jump(c, 0x65ea0bu); return;
}
__attribute__((noinline)) void fn_0065ea0b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065ea0b MOV ECX,ESI */
    {   /* 0065ea0d CALL 0x4cd960 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ea12u);
        recomp_call(c, 0x4cd960u);
    }
    c->eip = 0x65ea0du; recomp_jump(c, 0x65ea12u); return;
}
__attribute__((noinline)) void fn_0065ea12(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0065ea12 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0065ea14 MOV ECX,ESI */
    {   /* 0065ea16 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65ea1cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65ea16u; recomp_jump(c, 0x65ea1cu); return;
}
__attribute__((noinline)) void fn_0065ea1c(X86 *RECOMP_CTX c) {
    {   /* 0065ea1c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ea1eu; recomp_jump(c, 0x65ea4bu); return; }  /* 0065ea1e JE 0x65ea4b */
    c->eip = 0x65ea1eu; recomp_jump(c, 0x65ea20u); return;
}
__attribute__((noinline)) void fn_0065ea20(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065ea20 MOV ECX,ESI */
    {   /* 0065ea22 CALL 0x5d47e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ea27u);
        recomp_call(c, 0x5d47e0u);
    }
    c->eip = 0x65ea22u; recomp_jump(c, 0x65ea27u); return;
}
__attribute__((noinline)) void fn_0065ea27(X86 *RECOMP_CTX c) {
    {   /* 0065ea27 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x65ea2au; recomp_jump(c, 0x65ea4bu); return; }  /* 0065ea2a JNE 0x65ea4b */
    c->eip = 0x65ea2au; recomp_jump(c, 0x65ea2cu); return;
}
__attribute__((noinline)) void fn_0065ea2c(X86 *RECOMP_CTX c) {
    {   /* 0065ea2c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065ea2e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065ea2f MOV ECX,EBP */
    {   /* 0065ea31 CALL 0x665430 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ea36u);
        recomp_call(c, 0x665430u);
    }
    c->eip = 0x65ea31u; recomp_jump(c, 0x65ea36u); return;
}
__attribute__((noinline)) void fn_0065ea36(X86 *RECOMP_CTX c) {
    {   /* 0065ea36 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065ea38 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065ea3a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065ea3c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065ea3d MOV ECX,EBP */
    {   /* 0065ea3f CALL 0x665370 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ea44u);
        recomp_call(c, 0x665370u);
    }
    c->eip = 0x65ea3fu; recomp_jump(c, 0x65ea44u); return;
}
__attribute__((noinline)) void fn_0065ea44(X86 *RECOMP_CTX c) {
    {   /* 0065ea44 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 0065ea46 MOV byte ptr [ESP + 0x13],0x0 */
    c->eip = 0x65ea46u; recomp_jump(c, 0x65ea4bu); return;
}
__attribute__((noinline)) void fn_0065ea4b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065ea4b MOV ECX,ESI */
    {   /* 0065ea4d CALL 0x6454b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ea52u);
        recomp_call(c, 0x6454b0u);
    }
    c->eip = 0x65ea4du; recomp_jump(c, 0x65ea52u); return;
}
__attribute__((noinline)) void fn_0065ea52(X86 *RECOMP_CTX c) {
    {   /* 0065ea52 CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x65ea55u; recomp_jump(c, 0x65ea88u); return; }  /* 0065ea55 JE 0x65ea88 */
    c->eip = 0x65ea55u; recomp_jump(c, 0x65ea57u); return;
}
__attribute__((noinline)) void fn_0065ea57(X86 *RECOMP_CTX c) {
    {   /* 0065ea57 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65ea59u; recomp_jump(c, 0x65ea88u); return;  /* 0065ea59 JMP 0x65ea88 */
}
__attribute__((noinline)) void fn_0065ea5b(X86 *RECOMP_CTX c) {
    {   /* 0065ea5b CMP dword ptr [EBX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65ea5eu; recomp_jump(c, 0x65ea86u); return; }  /* 0065ea5e JE 0x65ea86 */
    c->eip = 0x65ea5eu; recomp_jump(c, 0x65ea60u); return;
}
__attribute__((noinline)) void fn_0065ea60(X86 *RECOMP_CTX c) {
    {   /* 0065ea60 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065ea62 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ea67u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x65ea62u; recomp_jump(c, 0x65ea67u); return;
}
__attribute__((noinline)) void fn_0065ea67(X86 *RECOMP_CTX c) {
    {   /* 0065ea67 ADD ESP,0x4 */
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
    {   /* 0065ea6a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ea6cu; recomp_jump(c, 0x65ea7bu); return; }  /* 0065ea6c JE 0x65ea7b */
    c->eip = 0x65ea6cu; recomp_jump(c, 0x65ea6eu); return;
}
__attribute__((noinline)) void fn_0065ea6e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0065ea6e MOV ECX,dword ptr [EBX] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0065ea70 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0065ea72 MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x65ea79u; recomp_jump(c, 0x65ea7du); return;  /* 0065ea79 JMP 0x65ea7d */
}
__attribute__((noinline)) void fn_0065ea7b(X86 *RECOMP_CTX c) {
    {   /* 0065ea7b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65ea7bu; recomp_jump(c, 0x65ea7du); return;
}
__attribute__((noinline)) void fn_0065ea7d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x4u));  /* 0065ea7d MOV EDX,dword ptr [EBX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0065ea80 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[0]));  /* 0065ea83 MOV dword ptr [EBX + 0x4],EAX */
    c->eip = 0x65ea83u; recomp_jump(c, 0x65ea86u); return;
}
__attribute__((noinline)) void fn_0065ea86(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(c->r[6]));  /* 0065ea86 MOV dword ptr [EBX],ESI */
    c->eip = 0x65ea86u; recomp_jump(c, 0x65ea88u); return;
}
__attribute__((noinline)) void fn_0065ea88(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0065ea88 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0065ea8c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ea8eu; recomp_jump(c, 0x65ead5u); return; }  /* 0065ea8e JE 0x65ead5 */
    c->eip = 0x65ea8eu; recomp_jump(c, 0x65ea90u); return;
}
__attribute__((noinline)) void fn_0065ea90(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065ea90 MOV ECX,EBP */
    {   /* 0065ea92 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ea97u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65ea92u; recomp_jump(c, 0x65ea97u); return;
}
__attribute__((noinline)) void fn_0065ea97(X86 *RECOMP_CTX c) {
    {   /* 0065ea97 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ea99u; recomp_jump(c, 0x65ead0u); return; }  /* 0065ea99 JE 0x65ead0 */
    c->eip = 0x65ea99u; recomp_jump(c, 0x65ea9bu); return;
}
__attribute__((noinline)) void fn_0065ea9b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065ea9b MOV ECX,EBP */
    {   /* 0065ea9d CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65eaa2u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65ea9du; recomp_jump(c, 0x65eaa2u); return;
}
__attribute__((noinline)) void fn_0065eaa2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0065eaa2 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0065eaa5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65eaa7u; recomp_jump(c, 0x65eaaeu); return; }  /* 0065eaa7 JNE 0x65eaae */
    c->eip = 0x65eaa7u; recomp_jump(c, 0x65eaa9u); return;
}
__attribute__((noinline)) void fn_0065eaa9(X86 *RECOMP_CTX c) {
    {   /* 0065eaa9 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65eaacu; recomp_jump(c, 0x65eac5u); return; }  /* 0065eaac JE 0x65eac5 */
    c->eip = 0x65eaacu; recomp_jump(c, 0x65eaaeu); return;
}
__attribute__((noinline)) void fn_0065eaae(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065eaae MOV ECX,EBP */
    {   /* 0065eab0 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65eab5u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65eab0u; recomp_jump(c, 0x65eab5u); return;
}
__attribute__((noinline)) void fn_0065eab5(X86 *RECOMP_CTX c) {
    {   /* 0065eab5 CMP dword ptr [EAX],ESI */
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
    if (!c->eflags_zf) { c->eip = 0x65eab7u; recomp_jump(c, 0x65eac5u); return; }  /* 0065eab7 JNE 0x65eac5 */
    c->eip = 0x65eab7u; recomp_jump(c, 0x65eab9u); return;
}
__attribute__((noinline)) void fn_0065eab9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065eab9 MOV ECX,EBP */
    {   /* 0065eabb CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65eac0u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65eabbu; recomp_jump(c, 0x65eac0u); return;
}
__attribute__((noinline)) void fn_0065eac0(X86 *RECOMP_CTX c) {
    {   /* 0065eac0 CMP dword ptr [EAX + 0x4],EDI */
        uint32_t ad_ = (c->r[0] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x65eac3u; recomp_jump(c, 0x65ead0u); return; }  /* 0065eac3 JE 0x65ead0 */
    c->eip = 0x65eac3u; recomp_jump(c, 0x65eac5u); return;
}
__attribute__((noinline)) void fn_0065eac5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065eac5 MOV ECX,EBP */
    {   /* 0065eac7 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65eaccu);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65eac7u; recomp_jump(c, 0x65eaccu); return;
}
__attribute__((noinline)) void fn_0065eacc(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0065eacc MOV EDI,EAX */
    c->eip = 0x65eaceu; recomp_jump(c, 0x65ead5u); return;  /* 0065eace JMP 0x65ead5 */
}
__attribute__((noinline)) void fn_0065ead0(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 0065ead0 MOV byte ptr [ESP + 0x13],0x0 */
    c->eip = 0x65ead0u; recomp_jump(c, 0x65ead5u); return;
}
__attribute__((noinline)) void fn_0065ead5(X86 *RECOMP_CTX c) {
    {   /* 0065ead5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65ead7u; recomp_jump(c, 0x65e8f6u); return; }  /* 0065ead7 JNE 0x65e8f6 */
    c->eip = 0x65ead7u; recomp_jump(c, 0x65eaddu); return;
}
__attribute__((noinline)) void fn_0065eadd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0065eadd MOV ECX,EBP */
    {   /* 0065eadf CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65eae4u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65eadfu; recomp_jump(c, 0x65eae4u); return;
}
__attribute__((noinline)) void fn_0065eae4(X86 *RECOMP_CTX c) {
    {   /* 0065eae4 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[3];  /* 0065eae6 MOV EDI,EBX */
    if (c->eflags_zf) { c->eip = 0x65eae8u; recomp_jump(c, 0x65eb1eu); return; }  /* 0065eae8 JE 0x65eb1e */
    c->eip = 0x65eae8u; recomp_jump(c, 0x65eaeau); return;
}
__attribute__((noinline)) void fn_0065eaea(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0065eaea LEA EBX,dword ptr [EBX] */
    c->eip = 0x65eaeau; recomp_jump(c, 0x65eaf0u); return;
}
__attribute__((noinline)) void fn_0065eaf0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0065eaf0 MOV ESI,dword ptr [EDI] */
    {   /* 0065eaf2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65eaf4u; recomp_jump(c, 0x65eb1eu); return; }  /* 0065eaf4 JE 0x65eb1e */
    c->eip = 0x65eaf4u; recomp_jump(c, 0x65eaf6u); return;
}
__attribute__((noinline)) void fn_0065eaf6(X86 *RECOMP_CTX c) {
    {   /* 0065eaf6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065eaf8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0065eaf9 MOV ECX,EBP */
    {   /* 0065eafb CALL 0x665430 */
        c->r[4] -= 4; wr32(c->r[4], 0x65eb00u);
        recomp_call(c, 0x665430u);
    }
    c->eip = 0x65eafbu; recomp_jump(c, 0x65eb00u); return;
}
__attribute__((noinline)) void fn_0065eb00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0065eb00 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0065eb02 MOV ECX,ESI */
    {   /* 0065eb04 CALL dword ptr [EAX + 0x1fc] */
        uint32_t t_ = rd32((c->r[0] + 0x1fcu));
        c->r[4] -= 4; wr32(c->r[4], 0x65eb0au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65eb04u; recomp_jump(c, 0x65eb0au); return;
}
__attribute__((noinline)) void fn_0065eb0a(X86 *RECOMP_CTX c) {
    {   /* 0065eb0a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65eb0cu; recomp_jump(c, 0x65eb17u); return; }  /* 0065eb0c JE 0x65eb17 */
    c->eip = 0x65eb0cu; recomp_jump(c, 0x65eb0eu); return;
}
__attribute__((noinline)) void fn_0065eb0e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0065eb0e MOV EDX,dword ptr [ESI] */
    {   /* 0065eb10 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0065eb12 MOV ECX,ESI */
    {   /* 0065eb14 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x65eb17u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65eb14u; recomp_jump(c, 0x65eb17u); return;
}
__attribute__((noinline)) void fn_0065eb17(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0065eb17 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0065eb1a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65eb1cu; recomp_jump(c, 0x65eaf0u); return; }  /* 0065eb1c JNE 0x65eaf0 */
    c->eip = 0x65eb1cu; recomp_jump(c, 0x65eb1eu); return;
}
__attribute__((noinline)) void fn_0065eb1e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0065eb1e MOV ECX,EBX */
    {   /* 0065eb20 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x65eb25u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x65eb20u; recomp_jump(c, 0x65eb25u); return;
}
__attribute__((noinline)) void fn_0065eb25(X86 *RECOMP_CTX c) {
    {   /* 0065eb25 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065eb26 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65eb2bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x65eb26u; recomp_jump(c, 0x65eb2bu); return;
}
__attribute__((noinline)) void fn_0065eb2b(X86 *RECOMP_CTX c) {
    {   /* 0065eb2b ADD ESP,0x4 */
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
    {   /* 0065eb2e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x65eb2eu; recomp_jump(c, 0x65eb2fu); return;
}
__attribute__((noinline)) void fn_0065eb2f(X86 *RECOMP_CTX c) {
    {   /* 0065eb2f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065eb30 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065eb31 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0065eb32 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0065eb35 RET 0x8 */
}
__attribute__((noinline)) void fn_0065eb40(X86 *RECOMP_CTX c) {
    {   /* 0065eb40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0065eb41 MOV ESI,ECX */
    c->r[1] = (c->r[6] + 0x68u);  /* 0065eb43 LEA ECX,dword ptr [ESI + 0x68] */
    {   /* 0065eb46 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x65eb4bu);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x65eb46u; recomp_jump(c, 0x65eb4bu); return;
}
__attribute__((noinline)) void fn_0065eb4b(X86 *RECOMP_CTX c) {
    {   /* 0065eb4b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0065eb4d MOV dword ptr [ESI + 0x78],EAX */
    if (c->eflags_zf) { c->eip = 0x65eb50u; recomp_jump(c, 0x65eb8bu); return; }  /* 0065eb50 JE 0x65eb8b */
    c->eip = 0x65eb50u; recomp_jump(c, 0x65eb52u); return;
}
__attribute__((noinline)) void fn_0065eb52(X86 *RECOMP_CTX c) {
    {   /* 0065eb52 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x65eb52u; recomp_jump(c, 0x65eb53u); return;
}
__attribute__((noinline)) void fn_0065eb53(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 0065eb53 MOV EAX,dword ptr [ESI + 0x78] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0065eb56 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0065eb59 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65eb5bu; recomp_jump(c, 0x65eb62u); return; }  /* 0065eb5b JNE 0x65eb62 */
    c->eip = 0x65eb5bu; recomp_jump(c, 0x65eb5du); return;
}
__attribute__((noinline)) void fn_0065eb5d(X86 *RECOMP_CTX c) {
    {   /* 0065eb5d CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65eb60u; recomp_jump(c, 0x65eb8au); return; }  /* 0065eb60 JE 0x65eb8a */
    c->eip = 0x65eb60u; recomp_jump(c, 0x65eb62u); return;
}
__attribute__((noinline)) void fn_0065eb62(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 0065eb62 MOV EDI,dword ptr [EAX] */
    c->r[0] = rd32(c->r[7]);  /* 0065eb64 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0065eb66 MOV ECX,EDI */
    {   /* 0065eb68 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65eb6eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65eb68u; recomp_jump(c, 0x65eb6eu); return;
}
__attribute__((noinline)) void fn_0065eb6e(X86 *RECOMP_CTX c) {
    {   /* 0065eb6e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65eb70u; recomp_jump(c, 0x65eb7bu); return; }  /* 0065eb70 JE 0x65eb7b */
    c->eip = 0x65eb70u; recomp_jump(c, 0x65eb72u); return;
}
__attribute__((noinline)) void fn_0065eb72(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0065eb72 MOV ECX,dword ptr [EDI + 0x58] */
    {   /* 0065eb75 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065eb76 CALL 0x61a6e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65eb7bu);
        recomp_call(c, 0x61a6e0u);
    }
    c->eip = 0x65eb76u; recomp_jump(c, 0x65eb7bu); return;
}
__attribute__((noinline)) void fn_0065eb7b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x78u));  /* 0065eb7b MOV ECX,dword ptr [ESI + 0x78] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0065eb7e MOV EDX,dword ptr [ECX + 0x4] */
    c->r[0] = c->r[2];  /* 0065eb81 MOV EAX,EDX */
    {   /* 0065eb83 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[2]));  /* 0065eb85 MOV dword ptr [ESI + 0x78],EDX */
    if (!c->eflags_zf) { c->eip = 0x65eb88u; recomp_jump(c, 0x65eb53u); return; }  /* 0065eb88 JNE 0x65eb53 */
    c->eip = 0x65eb88u; recomp_jump(c, 0x65eb8au); return;
}
__attribute__((noinline)) void fn_0065eb8a(X86 *RECOMP_CTX c) {
    {   /* 0065eb8a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x65eb8au; recomp_jump(c, 0x65eb8bu); return;
}
__attribute__((noinline)) void fn_0065eb8b(X86 *RECOMP_CTX c) {
    {   /* 0065eb8b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0065eb8c RET */
}
__attribute__((noinline)) void fn_0065ed20(X86 *RECOMP_CTX c) {
    {   /* 0065ed20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0065ed21 MOV ESI,ECX */
    {   /* 0065ed23 CALL 0x56c7e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65ed28u);
        recomp_call(c, 0x56c7e0u);
    }
    c->eip = 0x65ed23u; recomp_jump(c, 0x65ed28u); return;
}
__attribute__((noinline)) void fn_0065ed28(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0065ed28 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0065ed2c CMP EAX,0x3 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x65ed2fu; recomp_jump(c, 0x65ed4bu); return; }  /* 0065ed2f JA 0x65ed4b */
    c->eip = 0x65ed2fu; recomp_jump(c, 0x65ed31u); return;
}
__attribute__((noinline)) void fn_0065ed31(X86 *RECOMP_CTX c) {
    {   /* 0065ed31 JMP dword ptr [EAX*0x4 + 0x65ed90] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x65ed90u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0065ed38(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x68u);  /* 0065ed38 LEA ECX,dword ptr [ESI + 0x68] */
    c->eip = 0x65ed3bu; recomp_jump(c, 0x65ed4du); return;  /* 0065ed3b JMP 0x65ed4d */
}
__attribute__((noinline)) void fn_0065ed3d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0065ed3d MOV ECX,ESI */
    c->eip = 0x65ed3fu; recomp_jump(c, 0x65ed4du); return;  /* 0065ed3f JMP 0x65ed4d */
}
__attribute__((noinline)) void fn_0065ed41(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0xcu);  /* 0065ed41 LEA ECX,dword ptr [ESI + 0xc] */
    c->eip = 0x65ed44u; recomp_jump(c, 0x65ed4du); return;  /* 0065ed44 JMP 0x65ed4d */
}
__attribute__((noinline)) void fn_0065ed46(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x18u);  /* 0065ed46 LEA ECX,dword ptr [ESI + 0x18] */
    c->eip = 0x65ed49u; recomp_jump(c, 0x65ed4du); return;  /* 0065ed49 JMP 0x65ed4d */
}
__attribute__((noinline)) void fn_0065ed4b(X86 *RECOMP_CTX c) {
    {   /* 0065ed4b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65ed4bu; recomp_jump(c, 0x65ed4du); return;
}
__attribute__((noinline)) void fn_0065ed4d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 0065ed4d MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 0065ed50 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0065ed52 MOV EDX,dword ptr [ESP + 0x8] */
    if (c->eflags_zf) { c->eip = 0x65ed56u; recomp_jump(c, 0x65ed63u); return; }  /* 0065ed56 JE 0x65ed63 */
    c->eip = 0x65ed56u; recomp_jump(c, 0x65ed58u); return;
}
__attribute__((noinline)) void fn_0065ed58(X86 *RECOMP_CTX c) {
    {   /* 0065ed58 CMP EDX,dword ptr [EAX] */
        uint32_t a_ = c->r[2], b_ = rd32(c->r[0]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65ed5au; recomp_jump(c, 0x65ed63u); return; }  /* 0065ed5a JNE 0x65ed63 */
    c->eip = 0x65ed5au; recomp_jump(c, 0x65ed5cu); return;
}
__attribute__((noinline)) void fn_0065ed5c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x74u), (uint32_t)(0x0u));  /* 0065ed5c MOV dword ptr [ESI + 0x74],0x0 */
    c->eip = 0x65ed5cu; recomp_jump(c, 0x65ed63u); return;
}
__attribute__((noinline)) void fn_0065ed63(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 0065ed63 MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 0065ed66 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ed68u; recomp_jump(c, 0x65ed75u); return; }  /* 0065ed68 JE 0x65ed75 */
    c->eip = 0x65ed68u; recomp_jump(c, 0x65ed6au); return;
}
__attribute__((noinline)) void fn_0065ed6a(X86 *RECOMP_CTX c) {
    {   /* 0065ed6a CMP EDX,dword ptr [EAX] */
        uint32_t a_ = c->r[2], b_ = rd32(c->r[0]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65ed6cu; recomp_jump(c, 0x65ed75u); return; }  /* 0065ed6c JNE 0x65ed75 */
    c->eip = 0x65ed6cu; recomp_jump(c, 0x65ed6eu); return;
}
__attribute__((noinline)) void fn_0065ed6e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(0x0u));  /* 0065ed6e MOV dword ptr [ESI + 0x78],0x0 */
    c->eip = 0x65ed6eu; recomp_jump(c, 0x65ed75u); return;
}
__attribute__((noinline)) void fn_0065ed75(X86 *RECOMP_CTX c) {
    {   /* 0065ed75 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065ed77 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x65ed78u; recomp_jump(c, 0x65ed8bu); return; }  /* 0065ed78 JE 0x65ed8b */
    c->eip = 0x65ed78u; recomp_jump(c, 0x65ed7au); return;
}
__attribute__((noinline)) void fn_0065ed7a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0065ed7a MOV dword ptr [ESP + 0x8],0x0 */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 0065ed82 MOV dword ptr [ESP + 0x4],EDX */
    c->eip = 0x65ed86u; recomp_jump(c, 0x665430u); return;  /* 0065ed86 JMP 0x665430 */
}
__attribute__((noinline)) void fn_0065ed8b(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0065ed8b RET 0x8 */
}
__attribute__((noinline)) void fn_0065eda0(X86 *RECOMP_CTX c) {
    {   /* 0065eda0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065eda1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065eda2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065eda3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065eda4 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065eda6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x65edabu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x65eda6u; recomp_jump(c, 0x65edabu); return;
}
__attribute__((noinline)) void fn_0065edab(X86 *RECOMP_CTX c) {
    {   /* 0065edab ADD ESP,0x4 */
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
    {   /* 0065edae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65edb0u; recomp_jump(c, 0x65edc3u); return; }  /* 0065edb0 JE 0x65edc3 */
    c->eip = 0x65edb0u; recomp_jump(c, 0x65edb2u); return;
}
__attribute__((noinline)) void fn_0065edb2(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0065edb2 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0065edb8 MOV dword ptr [EAX + 0x4],0x0 */
    c->r[7] = c->r[0];  /* 0065edbf MOV EDI,EAX */
    c->eip = 0x65edc1u; recomp_jump(c, 0x65edc5u); return;  /* 0065edc1 JMP 0x65edc5 */
}
__attribute__((noinline)) void fn_0065edc3(X86 *RECOMP_CTX c) {
    {   /* 0065edc3 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x65edc3u; recomp_jump(c, 0x65edc5u); return;
}
__attribute__((noinline)) void fn_0065edc5(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0065edc5 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0065edc9 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65edcbu; recomp_jump(c, 0x65ee1cu); return; }  /* 0065edcb JE 0x65ee1c */
    c->eip = 0x65edcbu; recomp_jump(c, 0x65edcdu); return;
}
__attribute__((noinline)) void fn_0065edcd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0065edcd LEA ECX,dword ptr [ECX] */
    c->eip = 0x65edcdu; recomp_jump(c, 0x65edd0u); return;
}
__attribute__((noinline)) void fn_0065edd0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0065edd0 MOV ECX,dword ptr [EBX] */
    {   /* 0065edd2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65edd4u; recomp_jump(c, 0x65ee1cu); return; }  /* 0065edd4 JE 0x65ee1c */
    c->eip = 0x65edd4u; recomp_jump(c, 0x65edd6u); return;
}
__attribute__((noinline)) void fn_0065edd6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0065edd6 MOV EAX,dword ptr [ECX] */
    {   /* 0065edd8 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x65eddeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x65edd8u; recomp_jump(c, 0x65eddeu); return;
}
__attribute__((noinline)) void fn_0065edde(X86 *RECOMP_CTX c) {
    {   /* 0065edde TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ede0u; recomp_jump(c, 0x65ee15u); return; }  /* 0065ede0 JE 0x65ee15 */
    c->eip = 0x65ede0u; recomp_jump(c, 0x65ede2u); return;
}
__attribute__((noinline)) void fn_0065ede2(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[3]);  /* 0065ede2 MOV ESI,dword ptr [EBX] */
    {   /* 0065ede4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x65ede6u; recomp_jump(c, 0x65ee15u); return; }  /* 0065ede6 JE 0x65ee15 */
    c->eip = 0x65ede6u; recomp_jump(c, 0x65ede8u); return;
}
__attribute__((noinline)) void fn_0065ede8(X86 *RECOMP_CTX c) {
    {   /* 0065ede8 CMP dword ptr [EDI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x65edebu; recomp_jump(c, 0x65ee13u); return; }  /* 0065edeb JE 0x65ee13 */
    c->eip = 0x65edebu; recomp_jump(c, 0x65ededu); return;
}
bool unit_0065dca5(X86* c, uint32_t va) {
    switch (va) {
    case 0x65dca5: fn_0065dca5(c); return true;
    case 0x65dcbc: fn_0065dcbc(c); return true;
    case 0x65dcc6: fn_0065dcc6(c); return true;
    case 0x65dcd1: fn_0065dcd1(c); return true;
    case 0x65dcd6: fn_0065dcd6(c); return true;
    case 0x65dce9: fn_0065dce9(c); return true;
    case 0x65dcf3: fn_0065dcf3(c); return true;
    case 0x65dd02: fn_0065dd02(c); return true;
    case 0x65dd15: fn_0065dd15(c); return true;
    case 0x65dd1f: fn_0065dd1f(c); return true;
    case 0x65dd2e: fn_0065dd2e(c); return true;
    case 0x65dd41: fn_0065dd41(c); return true;
    case 0x65dd4d: fn_0065dd4d(c); return true;
    case 0x65dd51: fn_0065dd51(c); return true;
    case 0x65dd5c: fn_0065dd5c(c); return true;
    case 0x65dd60: fn_0065dd60(c); return true;
    case 0x65dd67: fn_0065dd67(c); return true;
    case 0x65dd7a: fn_0065dd7a(c); return true;
    case 0x65dd84: fn_0065dd84(c); return true;
    case 0x65dd86: fn_0065dd86(c); return true;
    case 0x65dd90: fn_0065dd90(c); return true;
    case 0x65dda2: fn_0065dda2(c); return true;
    case 0x65ddb5: fn_0065ddb5(c); return true;
    case 0x65ddc3: fn_0065ddc3(c); return true;
    case 0x65dde0: fn_0065dde0(c); return true;
    case 0x65dde5: fn_0065dde5(c); return true;
    case 0x65ddf0: fn_0065ddf0(c); return true;
    case 0x65ddf5: fn_0065ddf5(c); return true;
    case 0x65de00: fn_0065de00(c); return true;
    case 0x65de08: fn_0065de08(c); return true;
    case 0x65de1b: fn_0065de1b(c); return true;
    case 0x65de25: fn_0065de25(c); return true;
    case 0x65de27: fn_0065de27(c); return true;
    case 0x65de31: fn_0065de31(c); return true;
    case 0x65de40: fn_0065de40(c); return true;
    case 0x65de53: fn_0065de53(c); return true;
    case 0x65de5d: fn_0065de5d(c); return true;
    case 0x65de7a: fn_0065de7a(c); return true;
    case 0x65de7e: fn_0065de7e(c); return true;
    case 0x65de90: fn_0065de90(c); return true;
    case 0x65de9a: fn_0065de9a(c); return true;
    case 0x65de9c: fn_0065de9c(c); return true;
    case 0x65dea6: fn_0065dea6(c); return true;
    case 0x65deb3: fn_0065deb3(c); return true;
    case 0x65debd: fn_0065debd(c); return true;
    case 0x65dec8: fn_0065dec8(c); return true;
    case 0x65def3: fn_0065def3(c); return true;
    case 0x65df0c: fn_0065df0c(c); return true;
    case 0x65df11: fn_0065df11(c); return true;
    case 0x65df16: fn_0065df16(c); return true;
    case 0x65df1d: fn_0065df1d(c); return true;
    case 0x65df22: fn_0065df22(c); return true;
    case 0x65df31: fn_0065df31(c); return true;
    case 0x65df49: fn_0065df49(c); return true;
    case 0x65df55: fn_0065df55(c); return true;
    case 0x65df5b: fn_0065df5b(c); return true;
    case 0x65df6d: fn_0065df6d(c); return true;
    case 0x65df79: fn_0065df79(c); return true;
    case 0x65df7f: fn_0065df7f(c); return true;
    case 0x65df96: fn_0065df96(c); return true;
    case 0x65dfb0: fn_0065dfb0(c); return true;
    case 0x65dfb5: fn_0065dfb5(c); return true;
    case 0x65dfbc: fn_0065dfbc(c); return true;
    case 0x65dfc1: fn_0065dfc1(c); return true;
    case 0x65dfcd: fn_0065dfcd(c); return true;
    case 0x65dfd2: fn_0065dfd2(c); return true;
    case 0x65dfd7: fn_0065dfd7(c); return true;
    case 0x65dfe0: fn_0065dfe0(c); return true;
    case 0x65dfea: fn_0065dfea(c); return true;
    case 0x65dffa: fn_0065dffa(c); return true;
    case 0x65e01c: fn_0065e01c(c); return true;
    case 0x65e021: fn_0065e021(c); return true;
    case 0x65e02b: fn_0065e02b(c); return true;
    case 0x65e032: fn_0065e032(c); return true;
    case 0x65e03b: fn_0065e03b(c); return true;
    case 0x65e048: fn_0065e048(c); return true;
    case 0x65e04c: fn_0065e04c(c); return true;
    case 0x65e057: fn_0065e057(c); return true;
    case 0x65e05b: fn_0065e05b(c); return true;
    case 0x65e065: fn_0065e065(c); return true;
    case 0x65e070: fn_0065e070(c); return true;
    case 0x65e07c: fn_0065e07c(c); return true;
    case 0x65e083: fn_0065e083(c); return true;
    case 0x65e089: fn_0065e089(c); return true;
    case 0x65e08f: fn_0065e08f(c); return true;
    case 0x65e095: fn_0065e095(c); return true;
    case 0x65e09a: fn_0065e09a(c); return true;
    case 0x65e140: fn_0065e140(c); return true;
    case 0x65e14b: fn_0065e14b(c); return true;
    case 0x65e152: fn_0065e152(c); return true;
    case 0x65e158: fn_0065e158(c); return true;
    case 0x65e15e: fn_0065e15e(c); return true;
    case 0x65e164: fn_0065e164(c); return true;
    case 0x65e166: fn_0065e166(c); return true;
    case 0x65e180: fn_0065e180(c); return true;
    case 0x65e18c: fn_0065e18c(c); return true;
    case 0x65e193: fn_0065e193(c); return true;
    case 0x65e198: fn_0065e198(c); return true;
    case 0x65e19c: fn_0065e19c(c); return true;
    case 0x65e1a1: fn_0065e1a1(c); return true;
    case 0x65e1a6: fn_0065e1a6(c); return true;
    case 0x65e1a8: fn_0065e1a8(c); return true;
    case 0x65e1b3: fn_0065e1b3(c); return true;
    case 0x65e1b7: fn_0065e1b7(c); return true;
    case 0x65e1bb: fn_0065e1bb(c); return true;
    case 0x65e1d2: fn_0065e1d2(c); return true;
    case 0x65e1f0: fn_0065e1f0(c); return true;
    case 0x65e200: fn_0065e200(c); return true;
    case 0x65e21a: fn_0065e21a(c); return true;
    case 0x65e224: fn_0065e224(c); return true;
    case 0x65e235: fn_0065e235(c); return true;
    case 0x65e23c: fn_0065e23c(c); return true;
    case 0x65e24d: fn_0065e24d(c); return true;
    case 0x65e254: fn_0065e254(c); return true;
    case 0x65e25e: fn_0065e25e(c); return true;
    case 0x65e270: fn_0065e270(c); return true;
    case 0x65e282: fn_0065e282(c); return true;
    case 0x65e297: fn_0065e297(c); return true;
    case 0x65e2a3: fn_0065e2a3(c); return true;
    case 0x65e2ac: fn_0065e2ac(c); return true;
    case 0x65e2ba: fn_0065e2ba(c); return true;
    case 0x65e2c1: fn_0065e2c1(c); return true;
    case 0x65e2d0: fn_0065e2d0(c); return true;
    case 0x65e2d9: fn_0065e2d9(c); return true;
    case 0x65e2e0: fn_0065e2e0(c); return true;
    case 0x65e2e5: fn_0065e2e5(c); return true;
    case 0x65e2ea: fn_0065e2ea(c); return true;
    case 0x65e2ed: fn_0065e2ed(c); return true;
    case 0x65e2f1: fn_0065e2f1(c); return true;
    case 0x65e2f6: fn_0065e2f6(c); return true;
    case 0x65e310: fn_0065e310(c); return true;
    case 0x65e321: fn_0065e321(c); return true;
    case 0x65e32c: fn_0065e32c(c); return true;
    case 0x65e333: fn_0065e333(c); return true;
    case 0x65e344: fn_0065e344(c); return true;
    case 0x65e346: fn_0065e346(c); return true;
    case 0x65e34e: fn_0065e34e(c); return true;
    case 0x65e353: fn_0065e353(c); return true;
    case 0x65e35a: fn_0065e35a(c); return true;
    case 0x65e363: fn_0065e363(c); return true;
    case 0x65e36f: fn_0065e36f(c); return true;
    case 0x65e380: fn_0065e380(c); return true;
    case 0x65e38e: fn_0065e38e(c); return true;
    case 0x65e399: fn_0065e399(c); return true;
    case 0x65e3a0: fn_0065e3a0(c); return true;
    case 0x65e3a9: fn_0065e3a9(c); return true;
    case 0x65e3b3: fn_0065e3b3(c); return true;
    case 0x65e3b7: fn_0065e3b7(c); return true;
    case 0x65e3bf: fn_0065e3bf(c); return true;
    case 0x65e3c4: fn_0065e3c4(c); return true;
    case 0x65e3cb: fn_0065e3cb(c); return true;
    case 0x65e3d9: fn_0065e3d9(c); return true;
    case 0x65e3f0: fn_0065e3f0(c); return true;
    case 0x65e3f7: fn_0065e3f7(c); return true;
    case 0x65e3fc: fn_0065e3fc(c); return true;
    case 0x65e411: fn_0065e411(c); return true;
    case 0x65e420: fn_0065e420(c); return true;
    case 0x65e437: fn_0065e437(c); return true;
    case 0x65e446: fn_0065e446(c); return true;
    case 0x65e44b: fn_0065e44b(c); return true;
    case 0x65e44f: fn_0065e44f(c); return true;
    case 0x65e456: fn_0065e456(c); return true;
    case 0x65e460: fn_0065e460(c); return true;
    case 0x65e464: fn_0065e464(c); return true;
    case 0x65e46b: fn_0065e46b(c); return true;
    case 0x65e470: fn_0065e470(c); return true;
    case 0x65e47a: fn_0065e47a(c); return true;
    case 0x65e488: fn_0065e488(c); return true;
    case 0x65e48f: fn_0065e48f(c); return true;
    case 0x65e496: fn_0065e496(c); return true;
    case 0x65e49b: fn_0065e49b(c); return true;
    case 0x65e49f: fn_0065e49f(c); return true;
    case 0x65e4a4: fn_0065e4a4(c); return true;
    case 0x65e4ab: fn_0065e4ab(c); return true;
    case 0x65e4b2: fn_0065e4b2(c); return true;
    case 0x65e4bf: fn_0065e4bf(c); return true;
    case 0x65e4c1: fn_0065e4c1(c); return true;
    case 0x65e4ca: fn_0065e4ca(c); return true;
    case 0x65e4cc: fn_0065e4cc(c); return true;
    case 0x65e4d4: fn_0065e4d4(c); return true;
    case 0x65e4db: fn_0065e4db(c); return true;
    case 0x65e4df: fn_0065e4df(c); return true;
    case 0x65e4e6: fn_0065e4e6(c); return true;
    case 0x65e4ed: fn_0065e4ed(c); return true;
    case 0x65e4f2: fn_0065e4f2(c); return true;
    case 0x65e4f9: fn_0065e4f9(c); return true;
    case 0x65e4fd: fn_0065e4fd(c); return true;
    case 0x65e504: fn_0065e504(c); return true;
    case 0x65e509: fn_0065e509(c); return true;
    case 0x65e510: fn_0065e510(c); return true;
    case 0x65e514: fn_0065e514(c); return true;
    case 0x65e519: fn_0065e519(c); return true;
    case 0x65e521: fn_0065e521(c); return true;
    case 0x65e528: fn_0065e528(c); return true;
    case 0x65e52e: fn_0065e52e(c); return true;
    case 0x65e530: fn_0065e530(c); return true;
    case 0x65e536: fn_0065e536(c); return true;
    case 0x65e540: fn_0065e540(c); return true;
    case 0x65e547: fn_0065e547(c); return true;
    case 0x65e54e: fn_0065e54e(c); return true;
    case 0x65e554: fn_0065e554(c); return true;
    case 0x65e557: fn_0065e557(c); return true;
    case 0x65e570: fn_0065e570(c); return true;
    case 0x65e584: fn_0065e584(c); return true;
    case 0x65e590: fn_0065e590(c); return true;
    case 0x65e597: fn_0065e597(c); return true;
    case 0x65e5aa: fn_0065e5aa(c); return true;
    case 0x65e5b2: fn_0065e5b2(c); return true;
    case 0x65e5b6: fn_0065e5b6(c); return true;
    case 0x65e5c0: fn_0065e5c0(c); return true;
    case 0x65e5cc: fn_0065e5cc(c); return true;
    case 0x65e5e0: fn_0065e5e0(c); return true;
    case 0x65e5e7: fn_0065e5e7(c); return true;
    case 0x65e5f1: fn_0065e5f1(c); return true;
    case 0x65e600: fn_0065e600(c); return true;
    case 0x65e60f: fn_0065e60f(c); return true;
    case 0x65e619: fn_0065e619(c); return true;
    case 0x65e61d: fn_0065e61d(c); return true;
    case 0x65e61f: fn_0065e61f(c); return true;
    case 0x65e630: fn_0065e630(c); return true;
    case 0x65e63b: fn_0065e63b(c); return true;
    case 0x65e642: fn_0065e642(c); return true;
    case 0x65e64b: fn_0065e64b(c); return true;
    case 0x65e655: fn_0065e655(c); return true;
    case 0x65e659: fn_0065e659(c); return true;
    case 0x65e65d: fn_0065e65d(c); return true;
    case 0x65e669: fn_0065e669(c); return true;
    case 0x65e66d: fn_0065e66d(c); return true;
    case 0x65e67f: fn_0065e67f(c); return true;
    case 0x65e684: fn_0065e684(c); return true;
    case 0x65e695: fn_0065e695(c); return true;
    case 0x65e6a3: fn_0065e6a3(c); return true;
    case 0x65e6ba: fn_0065e6ba(c); return true;
    case 0x65e6c1: fn_0065e6c1(c); return true;
    case 0x65e6c6: fn_0065e6c6(c); return true;
    case 0x65e6db: fn_0065e6db(c); return true;
    case 0x65e6ea: fn_0065e6ea(c); return true;
    case 0x65e701: fn_0065e701(c); return true;
    case 0x65e716: fn_0065e716(c); return true;
    case 0x65e723: fn_0065e723(c); return true;
    case 0x65e738: fn_0065e738(c); return true;
    case 0x65e747: fn_0065e747(c); return true;
    case 0x65e758: fn_0065e758(c); return true;
    case 0x65e767: fn_0065e767(c); return true;
    case 0x65e76b: fn_0065e76b(c); return true;
    case 0x65e772: fn_0065e772(c); return true;
    case 0x65e786: fn_0065e786(c); return true;
    case 0x65e78a: fn_0065e78a(c); return true;
    case 0x65e791: fn_0065e791(c); return true;
    case 0x65e796: fn_0065e796(c); return true;
    case 0x65e7aa: fn_0065e7aa(c); return true;
    case 0x65e7b8: fn_0065e7b8(c); return true;
    case 0x65e7bf: fn_0065e7bf(c); return true;
    case 0x65e7c6: fn_0065e7c6(c); return true;
    case 0x65e7cb: fn_0065e7cb(c); return true;
    case 0x65e7cd: fn_0065e7cd(c); return true;
    case 0x65e7d9: fn_0065e7d9(c); return true;
    case 0x65e7ec: fn_0065e7ec(c); return true;
    case 0x65e7f3: fn_0065e7f3(c); return true;
    case 0x65e7fa: fn_0065e7fa(c); return true;
    case 0x65e807: fn_0065e807(c); return true;
    case 0x65e809: fn_0065e809(c); return true;
    case 0x65e812: fn_0065e812(c); return true;
    case 0x65e814: fn_0065e814(c); return true;
    case 0x65e81c: fn_0065e81c(c); return true;
    case 0x65e823: fn_0065e823(c); return true;
    case 0x65e827: fn_0065e827(c); return true;
    case 0x65e82e: fn_0065e82e(c); return true;
    case 0x65e835: fn_0065e835(c); return true;
    case 0x65e83a: fn_0065e83a(c); return true;
    case 0x65e841: fn_0065e841(c); return true;
    case 0x65e845: fn_0065e845(c); return true;
    case 0x65e84c: fn_0065e84c(c); return true;
    case 0x65e851: fn_0065e851(c); return true;
    case 0x65e858: fn_0065e858(c); return true;
    case 0x65e85c: fn_0065e85c(c); return true;
    case 0x65e861: fn_0065e861(c); return true;
    case 0x65e869: fn_0065e869(c); return true;
    case 0x65e877: fn_0065e877(c); return true;
    case 0x65e881: fn_0065e881(c); return true;
    case 0x65e887: fn_0065e887(c); return true;
    case 0x65e891: fn_0065e891(c); return true;
    case 0x65e898: fn_0065e898(c); return true;
    case 0x65e89f: fn_0065e89f(c); return true;
    case 0x65e8a5: fn_0065e8a5(c); return true;
    case 0x65e8c0: fn_0065e8c0(c); return true;
    case 0x65e8cd: fn_0065e8cd(c); return true;
    case 0x65e8e0: fn_0065e8e0(c); return true;
    case 0x65e8e7: fn_0065e8e7(c); return true;
    case 0x65e8ee: fn_0065e8ee(c); return true;
    case 0x65e8f5: fn_0065e8f5(c); return true;
    case 0x65e8f6: fn_0065e8f6(c); return true;
    case 0x65e8fd: fn_0065e8fd(c); return true;
    case 0x65e906: fn_0065e906(c); return true;
    case 0x65e912: fn_0065e912(c); return true;
    case 0x65e923: fn_0065e923(c); return true;
    case 0x65e931: fn_0065e931(c); return true;
    case 0x65e93c: fn_0065e93c(c); return true;
    case 0x65e943: fn_0065e943(c); return true;
    case 0x65e94c: fn_0065e94c(c); return true;
    case 0x65e953: fn_0065e953(c); return true;
    case 0x65e961: fn_0065e961(c); return true;
    case 0x65e978: fn_0065e978(c); return true;
    case 0x65e97f: fn_0065e97f(c); return true;
    case 0x65e984: fn_0065e984(c); return true;
    case 0x65e999: fn_0065e999(c); return true;
    case 0x65e9a8: fn_0065e9a8(c); return true;
    case 0x65e9bf: fn_0065e9bf(c); return true;
    case 0x65e9ca: fn_0065e9ca(c); return true;
    case 0x65e9d7: fn_0065e9d7(c); return true;
    case 0x65e9ec: fn_0065e9ec(c); return true;
    case 0x65e9f1: fn_0065e9f1(c); return true;
    case 0x65ea02: fn_0065ea02(c); return true;
    case 0x65ea07: fn_0065ea07(c); return true;
    case 0x65ea0b: fn_0065ea0b(c); return true;
    case 0x65ea12: fn_0065ea12(c); return true;
    case 0x65ea1c: fn_0065ea1c(c); return true;
    case 0x65ea20: fn_0065ea20(c); return true;
    case 0x65ea27: fn_0065ea27(c); return true;
    case 0x65ea2c: fn_0065ea2c(c); return true;
    case 0x65ea36: fn_0065ea36(c); return true;
    case 0x65ea44: fn_0065ea44(c); return true;
    case 0x65ea4b: fn_0065ea4b(c); return true;
    case 0x65ea52: fn_0065ea52(c); return true;
    case 0x65ea57: fn_0065ea57(c); return true;
    case 0x65ea5b: fn_0065ea5b(c); return true;
    case 0x65ea60: fn_0065ea60(c); return true;
    case 0x65ea67: fn_0065ea67(c); return true;
    case 0x65ea6e: fn_0065ea6e(c); return true;
    case 0x65ea7b: fn_0065ea7b(c); return true;
    case 0x65ea7d: fn_0065ea7d(c); return true;
    case 0x65ea86: fn_0065ea86(c); return true;
    case 0x65ea88: fn_0065ea88(c); return true;
    case 0x65ea90: fn_0065ea90(c); return true;
    case 0x65ea97: fn_0065ea97(c); return true;
    case 0x65ea9b: fn_0065ea9b(c); return true;
    case 0x65eaa2: fn_0065eaa2(c); return true;
    case 0x65eaa9: fn_0065eaa9(c); return true;
    case 0x65eaae: fn_0065eaae(c); return true;
    case 0x65eab5: fn_0065eab5(c); return true;
    case 0x65eab9: fn_0065eab9(c); return true;
    case 0x65eac0: fn_0065eac0(c); return true;
    case 0x65eac5: fn_0065eac5(c); return true;
    case 0x65eacc: fn_0065eacc(c); return true;
    case 0x65ead0: fn_0065ead0(c); return true;
    case 0x65ead5: fn_0065ead5(c); return true;
    case 0x65eadd: fn_0065eadd(c); return true;
    case 0x65eae4: fn_0065eae4(c); return true;
    case 0x65eaea: fn_0065eaea(c); return true;
    case 0x65eaf0: fn_0065eaf0(c); return true;
    case 0x65eaf6: fn_0065eaf6(c); return true;
    case 0x65eb00: fn_0065eb00(c); return true;
    case 0x65eb0a: fn_0065eb0a(c); return true;
    case 0x65eb0e: fn_0065eb0e(c); return true;
    case 0x65eb17: fn_0065eb17(c); return true;
    case 0x65eb1e: fn_0065eb1e(c); return true;
    case 0x65eb25: fn_0065eb25(c); return true;
    case 0x65eb2b: fn_0065eb2b(c); return true;
    case 0x65eb2f: fn_0065eb2f(c); return true;
    case 0x65eb40: fn_0065eb40(c); return true;
    case 0x65eb4b: fn_0065eb4b(c); return true;
    case 0x65eb52: fn_0065eb52(c); return true;
    case 0x65eb53: fn_0065eb53(c); return true;
    case 0x65eb5d: fn_0065eb5d(c); return true;
    case 0x65eb62: fn_0065eb62(c); return true;
    case 0x65eb6e: fn_0065eb6e(c); return true;
    case 0x65eb72: fn_0065eb72(c); return true;
    case 0x65eb7b: fn_0065eb7b(c); return true;
    case 0x65eb8a: fn_0065eb8a(c); return true;
    case 0x65eb8b: fn_0065eb8b(c); return true;
    case 0x65ed20: fn_0065ed20(c); return true;
    case 0x65ed28: fn_0065ed28(c); return true;
    case 0x65ed31: fn_0065ed31(c); return true;
    case 0x65ed38: fn_0065ed38(c); return true;
    case 0x65ed3d: fn_0065ed3d(c); return true;
    case 0x65ed41: fn_0065ed41(c); return true;
    case 0x65ed46: fn_0065ed46(c); return true;
    case 0x65ed4b: fn_0065ed4b(c); return true;
    case 0x65ed4d: fn_0065ed4d(c); return true;
    case 0x65ed58: fn_0065ed58(c); return true;
    case 0x65ed5c: fn_0065ed5c(c); return true;
    case 0x65ed63: fn_0065ed63(c); return true;
    case 0x65ed6a: fn_0065ed6a(c); return true;
    case 0x65ed6e: fn_0065ed6e(c); return true;
    case 0x65ed75: fn_0065ed75(c); return true;
    case 0x65ed7a: fn_0065ed7a(c); return true;
    case 0x65ed8b: fn_0065ed8b(c); return true;
    case 0x65eda0: fn_0065eda0(c); return true;
    case 0x65edab: fn_0065edab(c); return true;
    case 0x65edb2: fn_0065edb2(c); return true;
    case 0x65edc3: fn_0065edc3(c); return true;
    case 0x65edc5: fn_0065edc5(c); return true;
    case 0x65edcd: fn_0065edcd(c); return true;
    case 0x65edd0: fn_0065edd0(c); return true;
    case 0x65edd6: fn_0065edd6(c); return true;
    case 0x65edde: fn_0065edde(c); return true;
    case 0x65ede2: fn_0065ede2(c); return true;
    case 0x65ede8: fn_0065ede8(c); return true;
    default: return false;
    }
}
