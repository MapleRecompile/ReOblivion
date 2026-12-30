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
__attribute__((noinline)) void fn_0049d01a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0049d01a MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0049d01d MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32(c->r[0]);  /* 0049d020 MOV EDX,dword ptr [EAX] */
    {   /* 0049d022 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0049d023 MOV dword ptr [ESI],EDX */
    {   /* 0049d025 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d02au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49d025u; recomp_jump(c, 0x49d02au); return;
}
__attribute__((noinline)) void fn_0049d02a(X86 *RECOMP_CTX c) {
    {   /* 0049d02a ADD ESP,0x4 */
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
    c->eip = 0x49d02du; recomp_jump(c, 0x49d035u); return;  /* 0049d02d JMP 0x49d035 */
}
__attribute__((noinline)) void fn_0049d02f(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 0049d02f MOV dword ptr [ESI],0x0 */
    c->eip = 0x49d02fu; recomp_jump(c, 0x49d035u); return;
}
__attribute__((noinline)) void fn_0049d035(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x8u))) & 0xffu);  /* 0049d035 MOV AL,byte ptr [ESI + 0x8] */
    {   /* 0049d038 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d03au; recomp_jump(c, 0x49cff4u); return; }  /* 0049d03a JE 0x49cff4 */
    c->eip = 0x49d03au; recomp_jump(c, 0x49d03cu); return;
}
__attribute__((noinline)) void fn_0049d03c(X86 *RECOMP_CTX c) {
    {   /* 0049d03c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d03eu; recomp_jump(c, 0x49cff4u); return; }  /* 0049d03e JE 0x49cff4 */
    c->eip = 0x49d03eu; recomp_jump(c, 0x49d040u); return;
}
__attribute__((noinline)) void fn_0049d040(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0049d040 MOV EAX,dword ptr [EDI] */
    {   /* 0049d042 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049d044 MOV ECX,EDI */
    {   /* 0049d046 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x49d048u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d046u; recomp_jump(c, 0x49d048u); return;
}
__attribute__((noinline)) void fn_0049d048(X86 *RECOMP_CTX c) {
    c->eip = 0x49d048u; recomp_jump(c, 0x49cff4u); return;  /* 0049d048 JMP 0x49cff4 */
}
__attribute__((noinline)) void fn_0049d04a(X86 *RECOMP_CTX c) {
    {   /* 0049d04a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049d04b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049d04c RET */
}
__attribute__((noinline)) void fn_0049d050(X86 *RECOMP_CTX c) {
    {   /* 0049d050 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d051 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d052 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0049d053 MOV EDI,ECX */
    {   /* 0049d055 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d057u; recomp_jump(c, 0x49d078u); return; }  /* 0049d057 JE 0x49d078 */
    c->eip = 0x49d057u; recomp_jump(c, 0x49d059u); return;
}
__attribute__((noinline)) void fn_0049d059(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0049d059 MOV EBX,dword ptr [ESP + 0x10] */
    c->r[1] = c->r[1];  /* 0049d05d LEA ECX,dword ptr [ECX] */
    c->eip = 0x49d05du; recomp_jump(c, 0x49d060u); return;
}
__attribute__((noinline)) void fn_0049d060(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0049d060 MOV ESI,dword ptr [EDI] */
    {   /* 0049d062 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d064u; recomp_jump(c, 0x49d071u); return; }  /* 0049d064 JE 0x49d071 */
    c->eip = 0x49d064u; recomp_jump(c, 0x49d066u); return;
}
__attribute__((noinline)) void fn_0049d066(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0049d066 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0049d068 MOV ECX,ESI */
    {   /* 0049d06a CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d06du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d06au; recomp_jump(c, 0x49d06du); return;
}
__attribute__((noinline)) void fn_0049d06d(X86 *RECOMP_CTX c) {
    {   /* 0049d06d CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49d06fu; recomp_jump(c, 0x49d080u); return; }  /* 0049d06f JE 0x49d080 */
    c->eip = 0x49d06fu; recomp_jump(c, 0x49d071u); return;
}
__attribute__((noinline)) void fn_0049d071(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0049d071 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0049d074 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49d076u; recomp_jump(c, 0x49d060u); return; }  /* 0049d076 JNE 0x49d060 */
    c->eip = 0x49d076u; recomp_jump(c, 0x49d078u); return;
}
__attribute__((noinline)) void fn_0049d078(X86 *RECOMP_CTX c) {
    {   /* 0049d078 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049d079 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049d07a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d07c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d07d RET 0x4 */
}
__attribute__((noinline)) void fn_0049d080(X86 *RECOMP_CTX c) {
    {   /* 0049d080 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0049d081 MOV EAX,ESI */
    {   /* 0049d083 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049d084 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d085 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d090(X86 *RECOMP_CTX c) {
    {   /* 0049d090 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049d091 MOV ESI,ECX */
    {   /* 0049d093 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d095u; recomp_jump(c, 0x49d0a8u); return; }  /* 0049d095 JE 0x49d0a8 */
    c->eip = 0x49d095u; recomp_jump(c, 0x49d097u); return;
}
__attribute__((noinline)) void fn_0049d097(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0049d097 MOV ECX,dword ptr [ESI] */
    {   /* 0049d099 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d09bu; recomp_jump(c, 0x49d0a8u); return; }  /* 0049d09b JE 0x49d0a8 */
    c->eip = 0x49d09bu; recomp_jump(c, 0x49d09du); return;
}
__attribute__((noinline)) void fn_0049d09d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0049d09d MOV EAX,dword ptr [ECX] */
    {   /* 0049d09f CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d0a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d09fu; recomp_jump(c, 0x49d0a2u); return;
}
__attribute__((noinline)) void fn_0049d0a2(X86 *RECOMP_CTX c) {
    {   /* 0049d0a2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49d0a4u; recomp_jump(c, 0x49d097u); return; }  /* 0049d0a4 JNE 0x49d097 */
    c->eip = 0x49d0a4u; recomp_jump(c, 0x49d0a6u); return;
}
__attribute__((noinline)) void fn_0049d0a6(X86 *RECOMP_CTX c) {
    {   /* 0049d0a6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049d0a7 RET */
}
__attribute__((noinline)) void fn_0049d0a8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049d0a8 MOV AL,0x1 */
    {   /* 0049d0aa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049d0ab RET */
}
__attribute__((noinline)) void fn_0049d0b0(X86 *RECOMP_CTX c) {
    c->eip = 0x49d0b0u; recomp_jump(c, 0x49cff0u); return;  /* 0049d0b0 JMP 0x49cff0 */
}
__attribute__((noinline)) void fn_0049d0c0(X86 *RECOMP_CTX c) {
    {   /* 0049d0c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d0c1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0049d0c2 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0049d0c6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d0c8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0049d0c9 MOV EDI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 0049d0cb MOV dword ptr [ESP + 0x8],EDI */
    if (!c->eflags_zf) { c->eip = 0x49d0cfu; recomp_jump(c, 0x49d0f0u); return; }  /* 0049d0cf JNE 0x49d0f0 */
    c->eip = 0x49d0cfu; recomp_jump(c, 0x49d0d1u); return;
}
__attribute__((noinline)) void fn_0049d0d1(X86 *RECOMP_CTX c) {
    {   /* 0049d0d1 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d0d3 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d0d8u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49d0d3u; recomp_jump(c, 0x49d0d8u); return;
}
__attribute__((noinline)) void fn_0049d0d8(X86 *RECOMP_CTX c) {
    {   /* 0049d0d8 ADD ESP,0x4 */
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
    {   /* 0049d0db TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d0ddu; recomp_jump(c, 0x49d0ecu); return; }  /* 0049d0dd JE 0x49d0ec */
    c->eip = 0x49d0ddu; recomp_jump(c, 0x49d0dfu); return;
}
__attribute__((noinline)) void fn_0049d0df(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x8u))) & 0xffu);  /* 0049d0df MOV CL,byte ptr [EDI + 0x8] */
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0049d0e2 MOV dword ptr [EAX],ESI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[6]));  /* 0049d0e4 MOV dword ptr [EAX + 0x4],ESI */
    wr8((c->r[0] + 0x8u), (uint8_t)((uint8_t)c->r[1]));  /* 0049d0e7 MOV byte ptr [EAX + 0x8],CL */
    c->eip = 0x49d0eau; recomp_jump(c, 0x49d0eeu); return;  /* 0049d0ea JMP 0x49d0ee */
}
__attribute__((noinline)) void fn_0049d0ec(X86 *RECOMP_CTX c) {
    {   /* 0049d0ec XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49d0ecu; recomp_jump(c, 0x49d0eeu); return;
}
__attribute__((noinline)) void fn_0049d0ee(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0049d0ee MOV ESI,EAX */
    c->eip = 0x49d0eeu; recomp_jump(c, 0x49d0f0u); return;
}
__attribute__((noinline)) void fn_0049d0f0(X86 *RECOMP_CTX c) {
    {   /* 0049d0f0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d0f2u; recomp_jump(c, 0x49d1d4u); return; }  /* 0049d0f2 JE 0x49d1d4 */
    c->eip = 0x49d0f2u; recomp_jump(c, 0x49d0f8u); return;
}
__attribute__((noinline)) void fn_0049d0f8(X86 *RECOMP_CTX c) {
    {   /* 0049d0f8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d0f9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[3];  /* 0049d0fa LEA EBX,dword ptr [EBX] */
    c->eip = 0x49d0fau; recomp_jump(c, 0x49d100u); return;
}
__attribute__((noinline)) void fn_0049d100(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x8u))) & 0xffu);  /* 0049d100 MOV AL,byte ptr [ESI + 0x8] */
    {   /* 0049d103 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d105u; recomp_jump(c, 0x49d165u); return; }  /* 0049d105 JE 0x49d165 */
    c->eip = 0x49d105u; recomp_jump(c, 0x49d107u); return;
}
__attribute__((noinline)) void fn_0049d107(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0049d107 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32(c->r[0]);  /* 0049d10b MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32(c->r[1]);  /* 0049d10d MOV EDX,dword ptr [ECX] */
    {   /* 0049d10f CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x49d112u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d10fu; recomp_jump(c, 0x49d112u); return;
}
__attribute__((noinline)) void fn_0049d112(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0049d112 MOV EBP,EAX */
    {   /* 0049d114 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d116u; recomp_jump(c, 0x49d1bfu); return; }  /* 0049d116 JE 0x49d1bf */
    c->eip = 0x49d116u; recomp_jump(c, 0x49d11cu); return;
}
__attribute__((noinline)) void fn_0049d11c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0049d11c MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0049d11f MOV ECX,EBP */
    {   /* 0049d121 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d124u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d121u; recomp_jump(c, 0x49d124u); return;
}
__attribute__((noinline)) void fn_0049d124(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0049d124 MOV EBX,EAX */
    c->r[7] = c->r[6];  /* 0049d126 MOV EDI,ESI */
    c->eip = 0x49d126u; recomp_jump(c, 0x49d128u); return;
}
__attribute__((noinline)) void fn_0049d128(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0049d128 MOV ECX,dword ptr [EDI] */
    {   /* 0049d12a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d12cu; recomp_jump(c, 0x49d137u); return; }  /* 0049d12c JE 0x49d137 */
    c->eip = 0x49d12cu; recomp_jump(c, 0x49d12eu); return;
}
__attribute__((noinline)) void fn_0049d12e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0049d12e MOV EDX,dword ptr [ECX] */
    {   /* 0049d130 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d133u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d130u; recomp_jump(c, 0x49d133u); return;
}
__attribute__((noinline)) void fn_0049d133(X86 *RECOMP_CTX c) {
    {   /* 0049d133 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49d135u; recomp_jump(c, 0x49d15au); return; }  /* 0049d135 JE 0x49d15a */
    c->eip = 0x49d135u; recomp_jump(c, 0x49d137u); return;
}
__attribute__((noinline)) void fn_0049d137(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0049d137 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0049d13a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49d13cu; recomp_jump(c, 0x49d128u); return; }  /* 0049d13c JNE 0x49d128 */
    c->eip = 0x49d13cu; recomp_jump(c, 0x49d13eu); return;
}
__attribute__((noinline)) void fn_0049d13e(X86 *RECOMP_CTX c) {
    {   /* 0049d13e CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x49d141u; recomp_jump(c, 0x49d1bdu); return; }  /* 0049d141 JE 0x49d1bd */
    c->eip = 0x49d141u; recomp_jump(c, 0x49d143u); return;
}
__attribute__((noinline)) void fn_0049d143(X86 *RECOMP_CTX c) {
    {   /* 0049d143 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d145 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d14au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49d145u; recomp_jump(c, 0x49d14au); return;
}
__attribute__((noinline)) void fn_0049d14a(X86 *RECOMP_CTX c) {
    {   /* 0049d14a ADD ESP,0x4 */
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
    {   /* 0049d14d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d14fu; recomp_jump(c, 0x49d1b2u); return; }  /* 0049d14f JE 0x49d1b2 */
    c->eip = 0x49d14fu; recomp_jump(c, 0x49d151u); return;
}
__attribute__((noinline)) void fn_0049d151(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0049d151 MOV ECX,dword ptr [ESI] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0049d153 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 0049d155 MOV dword ptr [EAX + 0x4],EDI */
    c->eip = 0x49d158u; recomp_jump(c, 0x49d1b4u); return;  /* 0049d158 JMP 0x49d1b4 */
}
__attribute__((noinline)) void fn_0049d15a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0049d15a MOV EAX,dword ptr [EBP] */
    {   /* 0049d15d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0049d15f MOV ECX,EBP */
    {   /* 0049d161 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x49d163u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d161u; recomp_jump(c, 0x49d163u); return;
}
__attribute__((noinline)) void fn_0049d163(X86 *RECOMP_CTX c) {
    c->eip = 0x49d163u; recomp_jump(c, 0x49d1bfu); return;  /* 0049d163 JMP 0x49d1bf */
}
__attribute__((noinline)) void fn_0049d165(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0049d165 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[5] = rd32(c->r[1]);  /* 0049d169 MOV EBP,dword ptr [ECX] */
    {   /* 0049d16b TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d16du; recomp_jump(c, 0x49d1bfu); return; }  /* 0049d16d JE 0x49d1bf */
    c->eip = 0x49d16du; recomp_jump(c, 0x49d16fu); return;
}
__attribute__((noinline)) void fn_0049d16f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0049d16f MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0049d172 MOV ECX,EBP */
    {   /* 0049d174 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d177u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d174u; recomp_jump(c, 0x49d177u); return;
}
__attribute__((noinline)) void fn_0049d177(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0049d177 MOV EBX,EAX */
    c->r[7] = c->r[6];  /* 0049d179 MOV EDI,ESI */
    c->eip = 0x49d17bu; recomp_jump(c, 0x49d180u); return;  /* 0049d17b JMP 0x49d180 */
}
__attribute__((noinline)) void fn_0049d180(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0049d180 MOV ECX,dword ptr [EDI] */
    {   /* 0049d182 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d184u; recomp_jump(c, 0x49d18fu); return; }  /* 0049d184 JE 0x49d18f */
    c->eip = 0x49d184u; recomp_jump(c, 0x49d186u); return;
}
__attribute__((noinline)) void fn_0049d186(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0049d186 MOV EAX,dword ptr [ECX] */
    {   /* 0049d188 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d18bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d188u; recomp_jump(c, 0x49d18bu); return;
}
__attribute__((noinline)) void fn_0049d18b(X86 *RECOMP_CTX c) {
    {   /* 0049d18b CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49d18du; recomp_jump(c, 0x49d1bfu); return; }  /* 0049d18d JE 0x49d1bf */
    c->eip = 0x49d18du; recomp_jump(c, 0x49d18fu); return;
}
__attribute__((noinline)) void fn_0049d18f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0049d18f MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0049d192 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49d194u; recomp_jump(c, 0x49d180u); return; }  /* 0049d194 JNE 0x49d180 */
    c->eip = 0x49d194u; recomp_jump(c, 0x49d196u); return;
}
__attribute__((noinline)) void fn_0049d196(X86 *RECOMP_CTX c) {
    {   /* 0049d196 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x49d199u; recomp_jump(c, 0x49d1bdu); return; }  /* 0049d199 JE 0x49d1bd */
    c->eip = 0x49d199u; recomp_jump(c, 0x49d19bu); return;
}
__attribute__((noinline)) void fn_0049d19b(X86 *RECOMP_CTX c) {
    {   /* 0049d19b PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d19d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d1a2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49d19du; recomp_jump(c, 0x49d1a2u); return;
}
__attribute__((noinline)) void fn_0049d1a2(X86 *RECOMP_CTX c) {
    {   /* 0049d1a2 ADD ESP,0x4 */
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
    {   /* 0049d1a5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d1a7u; recomp_jump(c, 0x49d1b2u); return; }  /* 0049d1a7 JE 0x49d1b2 */
    c->eip = 0x49d1a7u; recomp_jump(c, 0x49d1a9u); return;
}
__attribute__((noinline)) void fn_0049d1a9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0049d1a9 MOV ECX,dword ptr [ESI] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0049d1ab MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 0049d1ad MOV dword ptr [EAX + 0x4],EDI */
    c->eip = 0x49d1b0u; recomp_jump(c, 0x49d1b4u); return;  /* 0049d1b0 JMP 0x49d1b4 */
}
__attribute__((noinline)) void fn_0049d1b2(X86 *RECOMP_CTX c) {
    {   /* 0049d1b2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49d1b2u; recomp_jump(c, 0x49d1b4u); return;
}
__attribute__((noinline)) void fn_0049d1b4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0049d1b4 MOV EDX,dword ptr [ESI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0049d1b7 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0049d1ba MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x49d1bau; recomp_jump(c, 0x49d1bdu); return;
}
__attribute__((noinline)) void fn_0049d1bd(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[5]));  /* 0049d1bd MOV dword ptr [ESI],EBP */
    c->eip = 0x49d1bdu; recomp_jump(c, 0x49d1bfu); return;
}
__attribute__((noinline)) void fn_0049d1bf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0049d1bf MOV EAX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0049d1c3 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0049d1c6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0049d1c8 MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x49d1ccu; recomp_jump(c, 0x49d100u); return; }  /* 0049d1cc JNE 0x49d100 */
    c->eip = 0x49d1ccu; recomp_jump(c, 0x49d1d2u); return;
}
__attribute__((noinline)) void fn_0049d1d2(X86 *RECOMP_CTX c) {
    {   /* 0049d1d2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0049d1d3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x49d1d3u; recomp_jump(c, 0x49d1d4u); return;
}
__attribute__((noinline)) void fn_0049d1d4(X86 *RECOMP_CTX c) {
    {   /* 0049d1d4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0049d1d5 MOV EAX,ESI */
    {   /* 0049d1d7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049d1d8 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d1d9 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d1e0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0049d1e0 MOV EAX,ECX */
    wr32(c->r[0], (uint32_t)(0x9fbef4u));  /* 0049d1e2 MOV dword ptr [EAX],0x9fbef4 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0049d1e8 MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049d1ef RET */
}
__attribute__((noinline)) void fn_0049d1f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0049d1f0 MOV EAX,dword ptr FS:[0x0] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0049d1f6 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0049d1fa PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d1fc PUSH 0x978d37 */
        uint32_t v_ = 0x978d37u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d201 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d202 ADD ECX,-0x3 */
        uint32_t a_ = c->r[1], b_ = 0xfffffffdu;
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
    {   /* 0049d205 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d207 CMP ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049d20a MOV dword ptr FS:[0x0],ESP */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x49d211u; recomp_jump(c, 0x49d31du); return; }  /* 0049d211 JA 0x49d31d */
    c->eip = 0x49d211u; recomp_jump(c, 0x49d217u); return;
}
__attribute__((noinline)) void fn_0049d217(X86 *RECOMP_CTX c) {
    {   /* 0049d217 JMP dword ptr [ECX*0x4 + 0x49d330] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x49d330u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0049d21e(X86 *RECOMP_CTX c) {
    {   /* 0049d21e PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d220 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d225u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49d220u; recomp_jump(c, 0x49d225u); return;
}
__attribute__((noinline)) void fn_0049d225(X86 *RECOMP_CTX c) {
    {   /* 0049d225 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0049d228 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0049d22c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0049d22e MOV dword ptr [ESP + 0x8],0x0 */
    if (c->eflags_zf) { c->eip = 0x49d236u; recomp_jump(c, 0x49d31bu); return; }  /* 0049d236 JE 0x49d31b */
    c->eip = 0x49d236u; recomp_jump(c, 0x49d23cu); return;
}
__attribute__((noinline)) void fn_0049d23c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0049d23c MOV ECX,EAX */
    {   /* 0049d23e CALL 0x49e130 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d243u);
        recomp_call(c, 0x49e130u);
    }
    c->eip = 0x49d23eu; recomp_jump(c, 0x49d243u); return;
}
__attribute__((noinline)) void fn_0049d243(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[4]);  /* 0049d243 MOV ECX,dword ptr [ESP] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049d246 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049d24d ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d250 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d253(X86 *RECOMP_CTX c) {
    {   /* 0049d253 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d255 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d25au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49d255u; recomp_jump(c, 0x49d25au); return;
}
__attribute__((noinline)) void fn_0049d25a(X86 *RECOMP_CTX c) {
    {   /* 0049d25a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0049d25d MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0049d261 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(0x1u));  /* 0049d263 MOV dword ptr [ESP + 0x8],0x1 */
    if (c->eflags_zf) { c->eip = 0x49d26bu; recomp_jump(c, 0x49d31bu); return; }  /* 0049d26b JE 0x49d31b */
    c->eip = 0x49d26bu; recomp_jump(c, 0x49d271u); return;
}
__attribute__((noinline)) void fn_0049d271(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0049d271 MOV ECX,EAX */
    {   /* 0049d273 CALL 0x49d6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d278u);
        recomp_call(c, 0x49d6f0u);
    }
    c->eip = 0x49d273u; recomp_jump(c, 0x49d278u); return;
}
__attribute__((noinline)) void fn_0049d278(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[4]);  /* 0049d278 MOV ECX,dword ptr [ESP] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049d27b MOV dword ptr FS:[0x0],ECX */
    {   /* 0049d282 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d285 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d288(X86 *RECOMP_CTX c) {
    {   /* 0049d288 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d28a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d28fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49d28au; recomp_jump(c, 0x49d28fu); return;
}
__attribute__((noinline)) void fn_0049d28f(X86 *RECOMP_CTX c) {
    {   /* 0049d28f ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0049d292 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0049d296 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(0x2u));  /* 0049d298 MOV dword ptr [ESP + 0x8],0x2 */
    if (c->eflags_zf) { c->eip = 0x49d2a0u; recomp_jump(c, 0x49d31bu); return; }  /* 0049d2a0 JE 0x49d31b */
    c->eip = 0x49d2a0u; recomp_jump(c, 0x49d2a2u); return;
}
__attribute__((noinline)) void fn_0049d2a2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0049d2a2 MOV ECX,EAX */
    {   /* 0049d2a4 CALL 0x49cbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d2a9u);
        recomp_call(c, 0x49cbc0u);
    }
    c->eip = 0x49d2a4u; recomp_jump(c, 0x49d2a9u); return;
}
__attribute__((noinline)) void fn_0049d2a9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[4]);  /* 0049d2a9 MOV ECX,dword ptr [ESP] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049d2ac MOV dword ptr FS:[0x0],ECX */
    {   /* 0049d2b3 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d2b6 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d2b9(X86 *RECOMP_CTX c) {
    {   /* 0049d2b9 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d2bb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d2c0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49d2bbu; recomp_jump(c, 0x49d2c0u); return;
}
__attribute__((noinline)) void fn_0049d2c0(X86 *RECOMP_CTX c) {
    {   /* 0049d2c0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0049d2c3 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0049d2c7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3u));  /* 0049d2c9 MOV dword ptr [ESP + 0x8],0x3 */
    if (c->eflags_zf) { c->eip = 0x49d2d1u; recomp_jump(c, 0x49d31bu); return; }  /* 0049d2d1 JE 0x49d31b */
    c->eip = 0x49d2d1u; recomp_jump(c, 0x49d2d3u); return;
}
__attribute__((noinline)) void fn_0049d2d3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0049d2d3 MOV ECX,EAX */
    {   /* 0049d2d5 CALL 0x49c380 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d2dau);
        recomp_call(c, 0x49c380u);
    }
    c->eip = 0x49d2d5u; recomp_jump(c, 0x49d2dau); return;
}
__attribute__((noinline)) void fn_0049d2da(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[4]);  /* 0049d2da MOV ECX,dword ptr [ESP] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049d2dd MOV dword ptr FS:[0x0],ECX */
    {   /* 0049d2e4 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d2e7 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d2ea(X86 *RECOMP_CTX c) {
    {   /* 0049d2ea PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d2ec CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d2f1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49d2ecu; recomp_jump(c, 0x49d2f1u); return;
}
__attribute__((noinline)) void fn_0049d2f1(X86 *RECOMP_CTX c) {
    {   /* 0049d2f1 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0049d2f4 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0049d2f8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(0x4u));  /* 0049d2fa MOV dword ptr [ESP + 0x8],0x4 */
    if (c->eflags_zf) { c->eip = 0x49d302u; recomp_jump(c, 0x49d31bu); return; }  /* 0049d302 JE 0x49d31b */
    c->eip = 0x49d302u; recomp_jump(c, 0x49d304u); return;
}
__attribute__((noinline)) void fn_0049d304(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0049d304 MOV ECX,EAX */
    {   /* 0049d306 CALL 0x49e0d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d30bu);
        recomp_call(c, 0x49e0d0u);
    }
    c->eip = 0x49d306u; recomp_jump(c, 0x49d30bu); return;
}
__attribute__((noinline)) void fn_0049d30b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[4]);  /* 0049d30b MOV ECX,dword ptr [ESP] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049d30e MOV dword ptr FS:[0x0],ECX */
    {   /* 0049d315 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d318 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d31b(X86 *RECOMP_CTX c) {
    {   /* 0049d31b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49d31bu; recomp_jump(c, 0x49d31du); return;
}
__attribute__((noinline)) void fn_0049d31d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[4]);  /* 0049d31d MOV ECX,dword ptr [ESP] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049d320 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049d327 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d32a RET 0x4 */
}
__attribute__((noinline)) void fn_0049d350(X86 *RECOMP_CTX c) {
    {   /* 0049d350 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0049d351 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0049d355 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d357u; recomp_jump(c, 0x49d36bu); return; }  /* 0049d357 JE 0x49d36b */
    c->eip = 0x49d357u; recomp_jump(c, 0x49d359u); return;
}
__attribute__((noinline)) void fn_0049d359(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0049d359 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0049d35b MOV ECX,ESI */
    {   /* 0049d35d CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d360u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d35du; recomp_jump(c, 0x49d360u); return;
}
__attribute__((noinline)) void fn_0049d360(X86 *RECOMP_CTX c) {
    {   /* 0049d360 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x49d363u; recomp_jump(c, 0x49d36bu); return; }  /* 0049d363 JNE 0x49d36b */
    c->eip = 0x49d363u; recomp_jump(c, 0x49d365u); return;
}
__attribute__((noinline)) void fn_0049d365(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0049d365 MOV EAX,ESI */
    {   /* 0049d367 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d368 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d36b(X86 *RECOMP_CTX c) {
    {   /* 0049d36b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d36d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d36e RET 0x4 */
}
__attribute__((noinline)) void fn_0049d380(X86 *RECOMP_CTX c) {
    {   /* 0049d380 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0049d381 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0049d385 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d387u; recomp_jump(c, 0x49d39bu); return; }  /* 0049d387 JE 0x49d39b */
    c->eip = 0x49d387u; recomp_jump(c, 0x49d389u); return;
}
__attribute__((noinline)) void fn_0049d389(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0049d389 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0049d38b MOV ECX,ESI */
    {   /* 0049d38d CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d390u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d38du; recomp_jump(c, 0x49d390u); return;
}
__attribute__((noinline)) void fn_0049d390(X86 *RECOMP_CTX c) {
    {   /* 0049d390 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x49d393u; recomp_jump(c, 0x49d39bu); return; }  /* 0049d393 JNE 0x49d39b */
    c->eip = 0x49d393u; recomp_jump(c, 0x49d395u); return;
}
__attribute__((noinline)) void fn_0049d395(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0049d395 MOV EAX,ESI */
    {   /* 0049d397 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d398 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d39b(X86 *RECOMP_CTX c) {
    {   /* 0049d39b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d39d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d39e RET 0x4 */
}
__attribute__((noinline)) void fn_0049d3b0(X86 *RECOMP_CTX c) {
    {   /* 0049d3b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0049d3b1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0049d3b5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d3b7u; recomp_jump(c, 0x49d3cbu); return; }  /* 0049d3b7 JE 0x49d3cb */
    c->eip = 0x49d3b7u; recomp_jump(c, 0x49d3b9u); return;
}
__attribute__((noinline)) void fn_0049d3b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0049d3b9 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0049d3bb MOV ECX,ESI */
    {   /* 0049d3bd CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d3c0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d3bdu; recomp_jump(c, 0x49d3c0u); return;
}
__attribute__((noinline)) void fn_0049d3c0(X86 *RECOMP_CTX c) {
    {   /* 0049d3c0 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x49d3c3u; recomp_jump(c, 0x49d3cbu); return; }  /* 0049d3c3 JNE 0x49d3cb */
    c->eip = 0x49d3c3u; recomp_jump(c, 0x49d3c5u); return;
}
__attribute__((noinline)) void fn_0049d3c5(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0049d3c5 MOV EAX,ESI */
    {   /* 0049d3c7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d3c8 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d3cb(X86 *RECOMP_CTX c) {
    {   /* 0049d3cb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d3cd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d3ce RET 0x4 */
}
__attribute__((noinline)) void fn_0049d3e0(X86 *RECOMP_CTX c) {
    {   /* 0049d3e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0049d3e1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0049d3e5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d3e7u; recomp_jump(c, 0x49d3fbu); return; }  /* 0049d3e7 JE 0x49d3fb */
    c->eip = 0x49d3e7u; recomp_jump(c, 0x49d3e9u); return;
}
__attribute__((noinline)) void fn_0049d3e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0049d3e9 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0049d3eb MOV ECX,ESI */
    {   /* 0049d3ed CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d3f0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d3edu; recomp_jump(c, 0x49d3f0u); return;
}
__attribute__((noinline)) void fn_0049d3f0(X86 *RECOMP_CTX c) {
    {   /* 0049d3f0 CMP EAX,0x5 */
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
    if (!c->eflags_zf) { c->eip = 0x49d3f3u; recomp_jump(c, 0x49d3fbu); return; }  /* 0049d3f3 JNE 0x49d3fb */
    c->eip = 0x49d3f3u; recomp_jump(c, 0x49d3f5u); return;
}
__attribute__((noinline)) void fn_0049d3f5(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0049d3f5 MOV EAX,ESI */
    {   /* 0049d3f7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d3f8 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d3fb(X86 *RECOMP_CTX c) {
    {   /* 0049d3fb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d3fd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d3fe RET 0x4 */
}
__attribute__((noinline)) void fn_0049d410(X86 *RECOMP_CTX c) {
    {   /* 0049d410 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0049d411 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0049d415 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d417u; recomp_jump(c, 0x49d42bu); return; }  /* 0049d417 JE 0x49d42b */
    c->eip = 0x49d417u; recomp_jump(c, 0x49d419u); return;
}
__attribute__((noinline)) void fn_0049d419(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0049d419 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0049d41b MOV ECX,ESI */
    {   /* 0049d41d CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d420u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d41du; recomp_jump(c, 0x49d420u); return;
}
__attribute__((noinline)) void fn_0049d420(X86 *RECOMP_CTX c) {
    {   /* 0049d420 CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x49d423u; recomp_jump(c, 0x49d42bu); return; }  /* 0049d423 JNE 0x49d42b */
    c->eip = 0x49d423u; recomp_jump(c, 0x49d425u); return;
}
__attribute__((noinline)) void fn_0049d425(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0049d425 MOV EAX,ESI */
    {   /* 0049d427 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d428 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d42b(X86 *RECOMP_CTX c) {
    {   /* 0049d42b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d42d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d42e RET 0x4 */
}
__attribute__((noinline)) void fn_0049d440(X86 *RECOMP_CTX c) {
    {   /* 0049d440 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0049d441 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0049d445 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d447u; recomp_jump(c, 0x49d45bu); return; }  /* 0049d447 JE 0x49d45b */
    c->eip = 0x49d447u; recomp_jump(c, 0x49d449u); return;
}
__attribute__((noinline)) void fn_0049d449(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0049d449 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0049d44b MOV ECX,ESI */
    {   /* 0049d44d CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d450u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d44du; recomp_jump(c, 0x49d450u); return;
}
__attribute__((noinline)) void fn_0049d450(X86 *RECOMP_CTX c) {
    {   /* 0049d450 CMP EAX,0x7 */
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
    if (!c->eflags_zf) { c->eip = 0x49d453u; recomp_jump(c, 0x49d45bu); return; }  /* 0049d453 JNE 0x49d45b */
    c->eip = 0x49d453u; recomp_jump(c, 0x49d455u); return;
}
__attribute__((noinline)) void fn_0049d455(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0049d455 MOV EAX,ESI */
    {   /* 0049d457 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d458 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d45b(X86 *RECOMP_CTX c) {
    {   /* 0049d45b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d45d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d45e RET 0x4 */
}
__attribute__((noinline)) void fn_0049d470(X86 *RECOMP_CTX c) {
    {   /* 0049d470 SUB ESP,0x8 */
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
    {   /* 0049d473 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d474 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d475 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0049d476 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0049d47a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0049d47c MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x49d47eu; recomp_jump(c, 0x49d5c1u); return; }  /* 0049d47e JE 0x49d5c1 */
    c->eip = 0x49d47eu; recomp_jump(c, 0x49d484u); return;
}
__attribute__((noinline)) void fn_0049d484(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0049d484 MOV EBX,dword ptr [ESP + 0x1c] */
    {   /* 0049d488 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d48au; recomp_jump(c, 0x49d5c1u); return; }  /* 0049d48a JE 0x49d5c1 */
    c->eip = 0x49d48au; recomp_jump(c, 0x49d490u); return;
}
__attribute__((noinline)) void fn_0049d490(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0049d490 MOV ECX,EDI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0049d492 MOV dword ptr [ESI + 0x4],EBX */
    {   /* 0049d495 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d49au);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x49d495u; recomp_jump(c, 0x49d49au); return;
}
__attribute__((noinline)) void fn_0049d49a(X86 *RECOMP_CTX c) {
    {   /* 0049d49a CMP EAX,0x504d4452 */
        uint32_t a_ = c->r[0], b_ = 0x504d4452u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x49d49fu; recomp_jump(c, 0x49d502u); return; }  /* 0049d49f JG 0x49d502 */
    c->eip = 0x49d49fu; recomp_jump(c, 0x49d4a1u); return;
}
__attribute__((noinline)) void fn_0049d4a1(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x49d4a1u; recomp_jump(c, 0x49d4efu); return; }  /* 0049d4a1 JE 0x49d4ef */
    c->eip = 0x49d4a1u; recomp_jump(c, 0x49d4a3u); return;
}
__attribute__((noinline)) void fn_0049d4a3(X86 *RECOMP_CTX c) {
    {   /* 0049d4a3 CMP EAX,0x4e4c4452 */
        uint32_t a_ = c->r[0], b_ = 0x4e4c4452u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x49d4a8u; recomp_jump(c, 0x49d4d1u); return; }  /* 0049d4a8 JG 0x49d4d1 */
    c->eip = 0x49d4a8u; recomp_jump(c, 0x49d4aau); return;
}
__attribute__((noinline)) void fn_0049d4aa(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x49d4aau; recomp_jump(c, 0x49d4dcu); return; }  /* 0049d4aa JE 0x49d4dc */
    c->eip = 0x49d4aau; recomp_jump(c, 0x49d4acu); return;
}
__attribute__((noinline)) void fn_0049d4ac(X86 *RECOMP_CTX c) {
    {   /* 0049d4ac CMP EAX,0x444d4452 */
        uint32_t a_ = c->r[0], b_ = 0x444d4452u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d4b1u; recomp_jump(c, 0x49d4beu); return; }  /* 0049d4b1 JE 0x49d4be */
    c->eip = 0x49d4b1u; recomp_jump(c, 0x49d4b3u); return;
}
__attribute__((noinline)) void fn_0049d4b3(X86 *RECOMP_CTX c) {
    {   /* 0049d4b3 CMP EAX,0x44534452 */
        uint32_t a_ = c->r[0], b_ = 0x44534452u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49d4b8u; recomp_jump(c, 0x49d5b6u); return; }  /* 0049d4b8 JNE 0x49d5b6 */
    c->eip = 0x49d4b8u; recomp_jump(c, 0x49d4beu); return;
}
__attribute__((noinline)) void fn_0049d4be(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad9c54u);  /* 0049d4be MOV ECX,dword ptr [0xad9c54] */
    c->r[0] = rd32(c->r[6]);  /* 0049d4c4 MOV EAX,dword ptr [ESI] */
    {   /* 0049d4c6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049d4c7 MOV ECX,ESI */
    {   /* 0049d4c9 CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d4ccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d4c9u; recomp_jump(c, 0x49d4ccu); return;
}
__attribute__((noinline)) void fn_0049d4cc(X86 *RECOMP_CTX c) {
    c->eip = 0x49d4ccu; recomp_jump(c, 0x49d5aau); return;  /* 0049d4cc JMP 0x49d5aa */
}
__attribute__((noinline)) void fn_0049d4d1(X86 *RECOMP_CTX c) {
    {   /* 0049d4d1 CMP EAX,0x4e4f4349 */
        uint32_t a_ = c->r[0], b_ = 0x4e4f4349u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49d4d6u; recomp_jump(c, 0x49d5b6u); return; }  /* 0049d4d6 JNE 0x49d5b6 */
    c->eip = 0x49d4d6u; recomp_jump(c, 0x49d4dcu); return;
}
__attribute__((noinline)) void fn_0049d4dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad9c54u);  /* 0049d4dc MOV ECX,dword ptr [0xad9c54] */
    c->r[0] = rd32(c->r[6]);  /* 0049d4e2 MOV EAX,dword ptr [ESI] */
    {   /* 0049d4e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049d4e5 MOV ECX,ESI */
    {   /* 0049d4e7 CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x49d4eau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d4e7u; recomp_jump(c, 0x49d4eau); return;
}
__attribute__((noinline)) void fn_0049d4ea(X86 *RECOMP_CTX c) {
    c->eip = 0x49d4eau; recomp_jump(c, 0x49d5aau); return;  /* 0049d4ea JMP 0x49d5aa */
}
__attribute__((noinline)) void fn_0049d4ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad9c54u);  /* 0049d4ef MOV ECX,dword ptr [0xad9c54] */
    c->r[0] = rd32(c->r[6]);  /* 0049d4f5 MOV EAX,dword ptr [ESI] */
    {   /* 0049d4f7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049d4f8 MOV ECX,ESI */
    {   /* 0049d4fa CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x49d4fdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d4fau; recomp_jump(c, 0x49d4fdu); return;
}
__attribute__((noinline)) void fn_0049d4fd(X86 *RECOMP_CTX c) {
    c->eip = 0x49d4fdu; recomp_jump(c, 0x49d5aau); return;  /* 0049d4fd JMP 0x49d5aa */
}
__attribute__((noinline)) void fn_0049d502(X86 *RECOMP_CTX c) {
    {   /* 0049d502 CMP EAX,0x53474452 */
        uint32_t a_ = c->r[0], b_ = 0x53474452u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d507u; recomp_jump(c, 0x49d59cu); return; }  /* 0049d507 JE 0x49d59c */
    c->eip = 0x49d507u; recomp_jump(c, 0x49d50du); return;
}
__attribute__((noinline)) void fn_0049d50d(X86 *RECOMP_CTX c) {
    {   /* 0049d50d CMP EAX,0x54414452 */
        uint32_t a_ = c->r[0], b_ = 0x54414452u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d512u; recomp_jump(c, 0x49d549u); return; }  /* 0049d512 JE 0x49d549 */
    c->eip = 0x49d512u; recomp_jump(c, 0x49d514u); return;
}
__attribute__((noinline)) void fn_0049d514(X86 *RECOMP_CTX c) {
    {   /* 0049d514 CMP EAX,0x54574452 */
        uint32_t a_ = c->r[0], b_ = 0x54574452u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49d519u; recomp_jump(c, 0x49d5b6u); return; }  /* 0049d519 JNE 0x49d5b6 */
    c->eip = 0x49d519u; recomp_jump(c, 0x49d51fu); return;
}
__attribute__((noinline)) void fn_0049d51f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad9c54u);  /* 0049d51f MOV ECX,dword ptr [0xad9c54] */
    c->r[0] = rd32(c->r[6]);  /* 0049d525 MOV EAX,dword ptr [ESI] */
    {   /* 0049d527 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049d528 MOV ECX,ESI */
    {   /* 0049d52a CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d52du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d52au; recomp_jump(c, 0x49d52du); return;
}
__attribute__((noinline)) void fn_0049d52d(X86 *RECOMP_CTX c) {
    {   /* 0049d52d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d52fu; recomp_jump(c, 0x49d5b6u); return; }  /* 0049d52f JE 0x49d5b6 */
    c->eip = 0x49d52fu; recomp_jump(c, 0x49d535u); return;
}
__attribute__((noinline)) void fn_0049d535(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0049d535 MOV EDX,dword ptr [EAX] */
    {   /* 0049d537 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d538 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0049d539 MOV ECX,EAX */
    {   /* 0049d53b CALL dword ptr [EDX + 0x20] */
        uint32_t t_ = rd32((c->r[2] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x49d53eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d53bu; recomp_jump(c, 0x49d53eu); return;
}
__attribute__((noinline)) void fn_0049d53e(X86 *RECOMP_CTX c) {
    {   /* 0049d53e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049d53f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049d540 MOV AL,0x1 */
    {   /* 0049d542 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049d543 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049d546 RET 0x8 */
}
__attribute__((noinline)) void fn_0049d549(X86 *RECOMP_CTX c) {
    {   /* 0049d549 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d54b PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0049d54d LEA ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0049d551 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0049d555 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049d556 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0049d558 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0049d55c CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d561u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x49d55cu; recomp_jump(c, 0x49d561u); return;
}
__attribute__((noinline)) void fn_0049d561(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0049d561 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32(c->r[6]);  /* 0049d565 MOV EDX,dword ptr [ESI] */
    {   /* 0049d567 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049d568 MOV ECX,ESI */
    {   /* 0049d56a CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x49d56du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d56au; recomp_jump(c, 0x49d56du); return;
}
__attribute__((noinline)) void fn_0049d56d(X86 *RECOMP_CTX c) {
    {   /* 0049d56d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xad9c54u, (uint32_t)(c->r[0]));  /* 0049d56f MOV dword ptr [0xad9c54],EAX */
    if (c->eflags_zf) { c->eip = 0x49d574u; recomp_jump(c, 0x49d5b6u); return; }  /* 0049d574 JE 0x49d5b6 */
    c->eip = 0x49d574u; recomp_jump(c, 0x49d576u); return;
}
__attribute__((noinline)) void fn_0049d576(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0049d576 MOV EDX,dword ptr [EAX] */
    c->r[1] = (c->r[4] + 0xcu);  /* 0049d578 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0049d57c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0049d57d MOV ECX,EAX */
    {   /* 0049d57f CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x49d582u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d57fu; recomp_jump(c, 0x49d582u); return;
}
__attribute__((noinline)) void fn_0049d582(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad9c54u);  /* 0049d582 MOV EDX,dword ptr [0xad9c54] */
    c->r[1] = rd32((c->r[3] + 0x18u));  /* 0049d588 MOV ECX,dword ptr [EBX + 0x18] */
    {   /* 0049d58b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d58c CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d591u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x49d58cu; recomp_jump(c, 0x49d591u); return;
}
__attribute__((noinline)) void fn_0049d591(X86 *RECOMP_CTX c) {
    {   /* 0049d591 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049d592 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049d593 MOV AL,0x1 */
    {   /* 0049d595 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049d596 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049d599 RET 0x8 */
}
__attribute__((noinline)) void fn_0049d59c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad9c54u);  /* 0049d59c MOV ECX,dword ptr [0xad9c54] */
    c->r[0] = rd32(c->r[6]);  /* 0049d5a2 MOV EAX,dword ptr [ESI] */
    {   /* 0049d5a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049d5a5 MOV ECX,ESI */
    {   /* 0049d5a7 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x49d5aau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d5a7u; recomp_jump(c, 0x49d5aau); return;
}
__attribute__((noinline)) void fn_0049d5aa(X86 *RECOMP_CTX c) {
    {   /* 0049d5aa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d5acu; recomp_jump(c, 0x49d5b6u); return; }  /* 0049d5ac JE 0x49d5b6 */
    c->eip = 0x49d5acu; recomp_jump(c, 0x49d5aeu); return;
}
__attribute__((noinline)) void fn_0049d5ae(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0049d5ae MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0049d5b0 MOV ECX,EAX */
    {   /* 0049d5b2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d5b3 CALL dword ptr [EDX + 0x20] */
        uint32_t t_ = rd32((c->r[2] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x49d5b6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d5b3u; recomp_jump(c, 0x49d5b6u); return;
}
__attribute__((noinline)) void fn_0049d5b6(X86 *RECOMP_CTX c) {
    {   /* 0049d5b6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049d5b7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049d5b8 MOV AL,0x1 */
    {   /* 0049d5ba POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049d5bb ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049d5be RET 0x8 */
}
__attribute__((noinline)) void fn_0049d5c1(X86 *RECOMP_CTX c) {
    {   /* 0049d5c1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049d5c2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049d5c3 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d5c5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049d5c6 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049d5c9 RET 0x8 */
}
__attribute__((noinline)) void fn_0049d5d0(X86 *RECOMP_CTX c) {
    {   /* 0049d5d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049d5d1 MOV ESI,ECX */
    {   /* 0049d5d3 CALL 0x49c2d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d5d8u);
        recomp_call(c, 0x49c2d0u);
    }
    c->eip = 0x49d5d3u; recomp_jump(c, 0x49d5d8u); return;
}
__attribute__((noinline)) void fn_0049d5d8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0xcu))) & 0xffffu);  /* 0049d5d8 MOV AX,word ptr [ESI + 0xc] */
    {   /* 0049d5dc CMP AX,0xffff */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49d5e0u; recomp_jump(c, 0x49d5f3u); return; }  /* 0049d5e0 JNE 0x49d5f3 */
    c->eip = 0x49d5e0u; recomp_jump(c, 0x49d5e2u); return;
}
__attribute__((noinline)) void fn_0049d5e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0049d5e2 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[2] = (c->r[0] + 0x1u);  /* 0049d5e5 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x49d5e5u; recomp_jump(c, 0x49d5e8u); return;
}
__attribute__((noinline)) void fn_0049d5e8(X86 *RECOMP_CTX c) {
L_0049d5e8: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0049d5e8 MOV CL,byte ptr [EAX] */
    {   /* 0049d5ea INC EAX */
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
    {   /* 0049d5eb TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0049d5e8u); }  /* 0049d5ed JNE 0x49d5e8 */
    c->eip = 0x49d5edu; recomp_jump(c, 0x49d5efu); return;
}
__attribute__((noinline)) void fn_0049d5ef(X86 *RECOMP_CTX c) {
    {   /* 0049d5ef SUB EAX,EDX */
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
    c->eip = 0x49d5f1u; recomp_jump(c, 0x49d5f6u); return;  /* 0049d5f1 JMP 0x49d5f6 */
}
__attribute__((noinline)) void fn_0049d5f3(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0049d5f3 MOVZX EAX,AX */
    c->eip = 0x49d5f3u; recomp_jump(c, 0x49d5f6u); return;
}
__attribute__((noinline)) void fn_0049d5f6(X86 *RECOMP_CTX c) {
    {   /* 0049d5f6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d5f8u; recomp_jump(c, 0x49d61bu); return; }  /* 0049d5f8 JE 0x49d61b */
    c->eip = 0x49d5f8u; recomp_jump(c, 0x49d5fau); return;
}
__attribute__((noinline)) void fn_0049d5fa(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0049d5fa MOV ESI,dword ptr [ESI + 0x8] */
    c->r[0] = c->r[6];  /* 0049d5fd MOV EAX,ESI */
    c->r[2] = (c->r[0] + 0x1u);  /* 0049d5ff LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x49d5ffu; recomp_jump(c, 0x49d602u); return;
}
__attribute__((noinline)) void fn_0049d602(X86 *RECOMP_CTX c) {
L_0049d602: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0049d602 MOV CL,byte ptr [EAX] */
    {   /* 0049d604 INC EAX */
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
    {   /* 0049d605 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0049d602u); }  /* 0049d607 JNE 0x49d602 */
    c->eip = 0x49d607u; recomp_jump(c, 0x49d609u); return;
}
__attribute__((noinline)) void fn_0049d609(X86 *RECOMP_CTX c) {
    {   /* 0049d609 SUB EAX,EDX */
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
    {   /* 0049d60b INC EAX */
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
    {   /* 0049d60c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d60d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d60e PUSH 0x504d4452 */
        uint32_t v_ = 0x504d4452u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d613 CALL 0x465bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d618u);
        recomp_call(c, 0x465bc0u);
    }
    c->eip = 0x49d613u; recomp_jump(c, 0x49d618u); return;
}
__attribute__((noinline)) void fn_0049d618(X86 *RECOMP_CTX c) {
    {   /* 0049d618 ADD ESP,0xc */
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
    c->eip = 0x49d618u; recomp_jump(c, 0x49d61bu); return;
}
__attribute__((noinline)) void fn_0049d61b(X86 *RECOMP_CTX c) {
    {   /* 0049d61b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049d61c RET */
}
__attribute__((noinline)) void fn_0049d620(X86 *RECOMP_CTX c) {
    {   /* 0049d620 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0049d621 MOV EBP,ESP */
    {   /* 0049d623 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d624 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d625 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0049d626 MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 0049d629 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 0049d62b MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x49d62du; recomp_jump(c, 0x49d671u); return; }  /* 0049d62d JE 0x49d671 */
    c->eip = 0x49d62du; recomp_jump(c, 0x49d62fu); return;
}
__attribute__((noinline)) void fn_0049d62f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0049d62f MOV ECX,EDI */
    {   /* 0049d631 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d636u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x49d631u; recomp_jump(c, 0x49d636u); return;
}
__attribute__((noinline)) void fn_0049d636(X86 *RECOMP_CTX c) {
    {   /* 0049d636 CMP EAX,0x504d4452 */
        uint32_t a_ = c->r[0], b_ = 0x504d4452u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49d63bu; recomp_jump(c, 0x49d671u); return; }  /* 0049d63b JNE 0x49d671 */
    c->eip = 0x49d63bu; recomp_jump(c, 0x49d63du); return;
}
__attribute__((noinline)) void fn_0049d63d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x254u));  /* 0049d63d MOV EAX,dword ptr [EDI + 0x254] */
    {   /* 0049d643 ADD EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    {   /* 0049d646 AND EAX,0xfffffffc */
        uint32_t r_ = (c->r[0] & 0xfffffffcu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d649 CALL 0x9620e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d64eu);
        recomp_call(c, 0x9620e0u);
    }
    c->eip = 0x49d649u; recomp_jump(c, 0x49d64eu); return;
}
__attribute__((noinline)) void fn_0049d64e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[4];  /* 0049d64e MOV ESI,ESP */
    {   /* 0049d650 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d652 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049d653 MOV ECX,EDI */
    {   /* 0049d655 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d65au);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x49d655u; recomp_jump(c, 0x49d65au); return;
}
__attribute__((noinline)) void fn_0049d65a(X86 *RECOMP_CTX c) {
    {   /* 0049d65a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d65c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x8u);  /* 0049d65d LEA ECX,dword ptr [EBX + 0x8] */
    {   /* 0049d660 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d665u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x49d660u; recomp_jump(c, 0x49d665u); return;
}
__attribute__((noinline)) void fn_0049d665(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049d665 MOV AL,0x1 */
    c->r[4] = (c->r[5] + 0xfffffff4u);  /* 0049d667 LEA ESP,dword ptr [EBP + -0xc] */
    {   /* 0049d66a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049d66b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049d66c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049d66d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d66e RET 0x4 */
}
__attribute__((noinline)) void fn_0049d671(X86 *RECOMP_CTX c) {
    {   /* 0049d671 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = (c->r[5] + 0xfffffff4u);  /* 0049d673 LEA ESP,dword ptr [EBP + -0xc] */
    {   /* 0049d676 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049d677 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049d678 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049d679 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d67a RET 0x4 */
}
__attribute__((noinline)) void fn_0049d680(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0049d680 MOV EAX,dword ptr [ECX + 0x8] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0049d683 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0049d687 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d689 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d68a CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d68fu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x49d68au; recomp_jump(c, 0x49d68fu); return;
}
__attribute__((noinline)) void fn_0049d68f(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d68f RET 0x4 */
}
__attribute__((noinline)) void fn_0049d6a0(X86 *RECOMP_CTX c) {
    {   /* 0049d6a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d6a1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0049d6a2 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = rd32(c->r[7]);  /* 0049d6a6 MOV EAX,dword ptr [EDI] */
    {   /* 0049d6a8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = (c->r[1] + 0x8u);  /* 0049d6aa LEA ESI,dword ptr [ECX + 0x8] */
    if (c->eflags_zf) { c->eip = 0x49d6adu; recomp_jump(c, 0x49d6c1u); return; }  /* 0049d6ad JE 0x49d6c1 */
    c->eip = 0x49d6adu; recomp_jump(c, 0x49d6afu); return;
}
__attribute__((noinline)) void fn_0049d6af(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0049d6af MOV ECX,dword ptr [ESI] */
    {   /* 0049d6b1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d6b3u; recomp_jump(c, 0x49d6c1u); return; }  /* 0049d6b3 JE 0x49d6c1 */
    c->eip = 0x49d6b3u; recomp_jump(c, 0x49d6b5u); return;
}
__attribute__((noinline)) void fn_0049d6b5(X86 *RECOMP_CTX c) {
    {   /* 0049d6b5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d6b6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d6b7 CALL 0x960e7f */
        c->r[4] -= 4; wr32(c->r[4], 0x49d6bcu);
        recomp_call(c, 0x960e7fu);
    }
    c->eip = 0x49d6b7u; recomp_jump(c, 0x49d6bcu); return;
}
__attribute__((noinline)) void fn_0049d6bc(X86 *RECOMP_CTX c) {
    {   /* 0049d6bc ADD ESP,0x8 */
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
    c->eip = 0x49d6bfu; recomp_jump(c, 0x49d6ceu); return;  /* 0049d6bf JMP 0x49d6ce */
}
__attribute__((noinline)) void fn_0049d6c1(X86 *RECOMP_CTX c) {
    {   /* 0049d6c1 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d6c3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0049d6c5 SETE CL */
    c->r[1] = (c->r[1] + c->r[1] + 0xffffffffu);  /* 0049d6c8 LEA ECX,dword ptr [ECX + ECX*0x1 + -0x1] */
    c->r[0] = c->r[1];  /* 0049d6cc MOV EAX,ECX */
    c->eip = 0x49d6ccu; recomp_jump(c, 0x49d6ceu); return;
}
__attribute__((noinline)) void fn_0049d6ce(X86 *RECOMP_CTX c) {
    {   /* 0049d6ce TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d6d0u; recomp_jump(c, 0x49d6e5u); return; }  /* 0049d6d0 JE 0x49d6e5 */
    c->eip = 0x49d6d0u; recomp_jump(c, 0x49d6d2u); return;
}
__attribute__((noinline)) void fn_0049d6d2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0049d6d2 MOV EDX,dword ptr [EDI] */
    {   /* 0049d6d4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d6d6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049d6d7 MOV ECX,ESI */
    {   /* 0049d6d9 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d6deu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x49d6d9u; recomp_jump(c, 0x49d6deu); return;
}
__attribute__((noinline)) void fn_0049d6de(X86 *RECOMP_CTX c) {
    {   /* 0049d6de POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049d6df MOV AL,0x1 */
    {   /* 0049d6e1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d6e2 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d6e5(X86 *RECOMP_CTX c) {
    {   /* 0049d6e5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049d6e6 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d6e8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d6e9 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d6f0(X86 *RECOMP_CTX c) {
    {   /* 0049d6f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d6f2 PUSH 0x978d63 */
        uint32_t v_ = 0x978d63u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0049d6f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049d6fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049d6fe MOV dword ptr FS:[0x0],ESP */
    {   /* 0049d705 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d706 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049d707 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0049d709 MOV dword ptr [ESP + 0x4],ESI */
    {   /* 0049d70d CALL 0x49c270 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d712u);
        recomp_call(c, 0x49c270u);
    }
    c->eip = 0x49d70du; recomp_jump(c, 0x49d712u); return;
}
__attribute__((noinline)) void fn_0049d712(X86 *RECOMP_CTX c) {
    {   /* 0049d712 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 0049d714 LEA ECX,dword ptr [ESI + 0x8] */
    wr32(c->r[6], (uint32_t)(0x9fbf30u));  /* 0049d717 MOV dword ptr [ESI],0x9fbf30 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0049d71d MOV dword ptr [ESP + 0x10],EAX */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0049d721 MOV dword ptr [ECX],EAX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[0]));  /* 0049d723 MOV word ptr [ECX + 0x4],AX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[0]));  /* 0049d727 MOV word ptr [ECX + 0x6],AX */
    {   /* 0049d72b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d72c PUSH 0x9fbf18 */
        uint32_t v_ = 0x9fbf18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x18u), (uint8_t)(0x1u));  /* 0049d731 MOV byte ptr [ESP + 0x18],0x1 */
    {   /* 0049d736 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d73bu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x49d736u; recomp_jump(c, 0x49d73bu); return;
}
__attribute__((noinline)) void fn_0049d73b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0049d73b MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[6];  /* 0049d73f MOV EAX,ESI */
    {   /* 0049d741 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049d742 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049d749 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049d74c RET */
}
__attribute__((noinline)) void fn_0049d750(X86 *RECOMP_CTX c) {
    {   /* 0049d750 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d752 PUSH 0x978d8b */
        uint32_t v_ = 0x978d8bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0049d757 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049d75d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049d75e MOV dword ptr FS:[0x0],ESP */
    {   /* 0049d765 SUB ESP,0xc */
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
    {   /* 0049d768 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d769 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d76a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0049d76b MOV EDI,dword ptr [ESP + 0x28] */
    c->r[3] = c->r[1];  /* 0049d76f MOV EBX,ECX */
    {   /* 0049d771 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0049d772 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 0049d776 CALL 0x49c290 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d77bu);
        recomp_call(c, 0x49c290u);
    }
    c->eip = 0x49d776u; recomp_jump(c, 0x49d77bu); return;
}
__attribute__((noinline)) void fn_0049d77b(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0x8u);  /* 0049d77b LEA ESI,dword ptr [EBX + 0x8] */
    wr32(c->r[3], (uint32_t)(0x9fbf30u));  /* 0049d77e MOV dword ptr [EBX],0x9fbf30 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0049d784 MOV dword ptr [ESP + 0x20],0x0 */
    wr32(c->r[6], (uint32_t)(0x0u));  /* 0049d78c MOV dword ptr [ESI],0x0 */
    wr16((c->r[6] + 0x4u), (uint16_t)(0x0u));  /* 0049d792 MOV word ptr [ESI + 0x4],0x0 */
    wr16((c->r[6] + 0x6u), (uint16_t)(0x0u));  /* 0049d798 MOV word ptr [ESI + 0x6],0x0 */
    c->r[0] = rd32(c->r[7]);  /* 0049d79e MOV EAX,dword ptr [EDI] */
    c->r[1] = (c->r[4] + 0x10u);  /* 0049d7a0 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0049d7a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049d7a5 MOV ECX,EDI */
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 0049d7a7 MOV byte ptr [ESP + 0x24],0x1 */
    {   /* 0049d7ac CALL dword ptr [EAX + 0x28] */
        uint32_t t_ = rd32((c->r[0] + 0x28u));
        c->r[4] -= 4; wr32(c->r[4], 0x49d7afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d7acu; recomp_jump(c, 0x49d7afu); return;
}
__attribute__((noinline)) void fn_0049d7af(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0049d7af MOV EDI,EAX */
    c->r[0] = rd32(c->r[7]);  /* 0049d7b1 MOV EAX,dword ptr [EDI] */
    {   /* 0049d7b3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)(0x2u));  /* 0049d7b5 MOV byte ptr [ESP + 0x20],0x2 */
    if (c->eflags_zf) { c->eip = 0x49d7bau; recomp_jump(c, 0x49d7ceu); return; }  /* 0049d7ba JE 0x49d7ce */
    c->eip = 0x49d7bau; recomp_jump(c, 0x49d7bcu); return;
}
__attribute__((noinline)) void fn_0049d7bc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0049d7bc MOV ECX,dword ptr [ESI] */
    {   /* 0049d7be TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d7c0u; recomp_jump(c, 0x49d7ceu); return; }  /* 0049d7c0 JE 0x49d7ce */
    c->eip = 0x49d7c0u; recomp_jump(c, 0x49d7c2u); return;
}
__attribute__((noinline)) void fn_0049d7c2(X86 *RECOMP_CTX c) {
    {   /* 0049d7c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d7c3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d7c4 CALL 0x960e7f */
        c->r[4] -= 4; wr32(c->r[4], 0x49d7c9u);
        recomp_call(c, 0x960e7fu);
    }
    c->eip = 0x49d7c4u; recomp_jump(c, 0x49d7c9u); return;
}
__attribute__((noinline)) void fn_0049d7c9(X86 *RECOMP_CTX c) {
    {   /* 0049d7c9 ADD ESP,0x8 */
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
    c->eip = 0x49d7ccu; recomp_jump(c, 0x49d7dbu); return;  /* 0049d7cc JMP 0x49d7db */
}
__attribute__((noinline)) void fn_0049d7ce(X86 *RECOMP_CTX c) {
    {   /* 0049d7ce XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d7d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0049d7d2 SETE DL */
    c->r[2] = (c->r[2] + c->r[2] + 0xffffffffu);  /* 0049d7d5 LEA EDX,dword ptr [EDX + EDX*0x1 + -0x1] */
    c->r[0] = c->r[2];  /* 0049d7d9 MOV EAX,EDX */
    c->eip = 0x49d7d9u; recomp_jump(c, 0x49d7dbu); return;
}
__attribute__((noinline)) void fn_0049d7db(X86 *RECOMP_CTX c) {
    {   /* 0049d7db TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d7ddu; recomp_jump(c, 0x49d7ebu); return; }  /* 0049d7dd JE 0x49d7eb */
    c->eip = 0x49d7ddu; recomp_jump(c, 0x49d7dfu); return;
}
__attribute__((noinline)) void fn_0049d7df(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 0049d7df MOV EDI,dword ptr [EDI] */
    {   /* 0049d7e1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d7e3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049d7e4 MOV ECX,ESI */
    {   /* 0049d7e6 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d7ebu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x49d7e6u; recomp_jump(c, 0x49d7ebu); return;
}
__attribute__((noinline)) void fn_0049d7eb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0049d7eb MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0049d7ef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d7f0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d7f5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49d7f0u; recomp_jump(c, 0x49d7f5u); return;
}
__attribute__((noinline)) void fn_0049d7f5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0049d7f5 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0049d7f9 ADD ESP,0x4 */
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
    {   /* 0049d7fc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049d7fd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0049d7fe MOV EAX,EBX */
    {   /* 0049d800 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049d801 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049d808 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d80b RET 0x4 */
}
__attribute__((noinline)) void fn_0049d810(X86 *RECOMP_CTX c) {
    {   /* 0049d810 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d812 PUSH 0x978da8 */
        uint32_t v_ = 0x978da8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0049d817 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049d81d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049d81e MOV dword ptr FS:[0x0],ESP */
    {   /* 0049d825 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d826 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049d827 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0x9fbf30u));  /* 0049d829 MOV dword ptr [ESI],0x9fbf30 */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0049d82f MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0049d832 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d833 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d838u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49d833u; recomp_jump(c, 0x49d838u); return;
}
__attribute__((noinline)) void fn_0049d838(X86 *RECOMP_CTX c) {
    {   /* 0049d838 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d83a ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 0049d83d MOV ECX,ESI */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0049d83f MOV dword ptr [ESI + 0x8],EAX */
    wr16((c->r[6] + 0xeu), (uint16_t)((uint16_t)c->r[0]));  /* 0049d842 MOV word ptr [ESI + 0xe],AX */
    wr16((c->r[6] + 0xcu), (uint16_t)((uint16_t)c->r[0]));  /* 0049d846 MOV word ptr [ESI + 0xc],AX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0049d84a MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 0049d852 CALL 0x49c2c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d857u);
        recomp_call(c, 0x49c2c0u);
    }
    c->eip = 0x49d852u; recomp_jump(c, 0x49d857u); return;
}
__attribute__((noinline)) void fn_0049d857(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0049d857 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0049d85b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049d85c MOV dword ptr FS:[0x0],ECX */
    {   /* 0049d863 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049d866 RET */
}
__attribute__((noinline)) void fn_0049d870(X86 *RECOMP_CTX c) {
    {   /* 0049d870 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d871 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d873 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0049d874 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0049d878 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0049d879 MOV dword ptr [ESP + 0x8],EAX */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0049d87d MOV dword ptr [ESI],EAX */
    wr16((c->r[6] + 0x4u), (uint16_t)((uint16_t)c->r[0]));  /* 0049d87f MOV word ptr [ESI + 0x4],AX */
    wr16((c->r[6] + 0x6u), (uint16_t)((uint16_t)c->r[0]));  /* 0049d883 MOV word ptr [ESI + 0x6],AX */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0049d887 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0049d88a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049d88b MOV ECX,ESI */
    {   /* 0049d88d CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d892u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x49d88du; recomp_jump(c, 0x49d892u); return;
}
__attribute__((noinline)) void fn_0049d892(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0049d892 MOV EAX,ESI */
    {   /* 0049d894 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049d895 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049d896 RET 0x4 */
}
__attribute__((noinline)) void fn_0049d8a0(X86 *RECOMP_CTX c) {
    {   /* 0049d8a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d8a2 PUSH 0x978dcb */
        uint32_t v_ = 0x978dcbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0049d8a7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049d8ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049d8ae MOV dword ptr FS:[0x0],ESP */
    {   /* 0049d8b5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d8b6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d8b7 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049d8b9 MOV ESI,ECX */
    {   /* 0049d8bb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d8c0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49d8bbu; recomp_jump(c, 0x49d8c0u); return;
}
__attribute__((noinline)) void fn_0049d8c0(X86 *RECOMP_CTX c) {
    {   /* 0049d8c0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0049d8c3 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0049d8c7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0049d8c9 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x49d8d1u; recomp_jump(c, 0x49d8ebu); return; }  /* 0049d8d1 JE 0x49d8eb */
    c->eip = 0x49d8d1u; recomp_jump(c, 0x49d8d3u); return;
}
__attribute__((noinline)) void fn_0049d8d3(X86 *RECOMP_CTX c) {
    {   /* 0049d8d3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0049d8d4 MOV ECX,EAX */
    {   /* 0049d8d6 CALL 0x49d750 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d8dbu);
        recomp_call(c, 0x49d750u);
    }
    c->eip = 0x49d8d6u; recomp_jump(c, 0x49d8dbu); return;
}
__attribute__((noinline)) void fn_0049d8db(X86 *RECOMP_CTX c) {
    {   /* 0049d8db POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0049d8dc MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049d8e0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049d8e7 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049d8ea RET */
}
__attribute__((noinline)) void fn_0049d8eb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0049d8eb MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0049d8ef XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049d8f1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049d8f2 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049d8f9 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049d8fc RET */
}
__attribute__((noinline)) void fn_0049d900(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0049d900 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049d906 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d908 PUSH 0x978e00 */
        uint32_t v_ = 0x978e00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d90d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049d90e MOV dword ptr FS:[0x0],ESP */
    {   /* 0049d915 SUB ESP,0x10 */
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
    {   /* 0049d918 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d919 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0049d91a MOV EDI,dword ptr [ESP + 0x28] */
    {   /* 0049d91e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0049d920 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x49d922u; recomp_jump(c, 0x49daf4u); return; }  /* 0049d922 JE 0x49daf4 */
    c->eip = 0x49d922u; recomp_jump(c, 0x49d928u); return;
}
__attribute__((noinline)) void fn_0049d928(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0049d928 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0049d92a MOV ECX,EDI */
    {   /* 0049d92c CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d92fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d92cu; recomp_jump(c, 0x49d92fu); return;
}
__attribute__((noinline)) void fn_0049d92f(X86 *RECOMP_CTX c) {
    {   /* 0049d92f CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x49d932u; recomp_jump(c, 0x49daf4u); return; }  /* 0049d932 JNE 0x49daf4 */
    c->eip = 0x49d932u; recomp_jump(c, 0x49d938u); return;
}
__attribute__((noinline)) void fn_0049d938(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0049d938 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0049d93c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d93eu; recomp_jump(c, 0x49daf4u); return; }  /* 0049d93e JE 0x49daf4 */
    c->eip = 0x49d93eu; recomp_jump(c, 0x49d944u); return;
}
__attribute__((noinline)) void fn_0049d944(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x5u))) & 0xffu);  /* 0049d944 MOV AL,byte ptr [ESI + 0x5] */
    {   /* 0049d947 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d949u; recomp_jump(c, 0x49d9a0u); return; }  /* 0049d949 JE 0x49d9a0 */
    c->eip = 0x49d949u; recomp_jump(c, 0x49d94bu); return;
}
__attribute__((noinline)) void fn_0049d94b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x4u))) & 0xffu);  /* 0049d94b MOV AL,byte ptr [EDI + 0x4] */
    wr8((c->r[6] + 0x4u), (uint8_t)((uint8_t)c->r[0]));  /* 0049d94e MOV byte ptr [ESI + 0x4],AL */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x6u))) & 0xffu);  /* 0049d951 MOV CL,byte ptr [EDI + 0x6] */
    wr8((c->r[4] + 0x28u), (uint8_t)((uint8_t)c->r[1]));  /* 0049d954 MOV byte ptr [ESP + 0x28],CL */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0049d958 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0049d95c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049d95d MOV ECX,ESI */
    {   /* 0049d95f CALL 0x49c310 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d964u);
        recomp_call(c, 0x49c310u);
    }
    c->eip = 0x49d95fu; recomp_jump(c, 0x49d964u); return;
}
__attribute__((noinline)) void fn_0049d964(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0049d964 MOV EAX,dword ptr [EDI] */
    c->r[1] = (c->r[4] + 0x8u);  /* 0049d966 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0049d96a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049d96b MOV ECX,EDI */
    {   /* 0049d96d CALL dword ptr [EAX + 0x28] */
        uint32_t t_ = rd32((c->r[0] + 0x28u));
        c->r[4] -= 4; wr32(c->r[4], 0x49d970u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d96du; recomp_jump(c, 0x49d970u); return;
}
__attribute__((noinline)) void fn_0049d970(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0049d970 MOV EDX,dword ptr [ESI] */
    {   /* 0049d972 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049d973 MOV ECX,ESI */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0049d975 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 0049d97d CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d980u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d97du; recomp_jump(c, 0x49d980u); return;
}
__attribute__((noinline)) void fn_0049d980(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0049d980 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0049d984 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049d985 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d98au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49d985u; recomp_jump(c, 0x49d98au); return;
}
__attribute__((noinline)) void fn_0049d98a(X86 *RECOMP_CTX c) {
    {   /* 0049d98a ADD ESP,0x4 */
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
    {   /* 0049d98d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049d98e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0049d98f MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049d993 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049d99a ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049d99d RET 0x8 */
}
__attribute__((noinline)) void fn_0049d9a0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x5u))) & 0xffu);  /* 0049d9a0 MOV AL,byte ptr [EDI + 0x5] */
    {   /* 0049d9a3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49d9a5u; recomp_jump(c, 0x49daf4u); return; }  /* 0049d9a5 JNE 0x49daf4 */
    c->eip = 0x49d9a5u; recomp_jump(c, 0x49d9abu); return;
}
__attribute__((noinline)) void fn_0049d9ab(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x4u))) & 0xffu);  /* 0049d9ab MOV AL,byte ptr [ESI + 0x4] */
    {   /* 0049d9ae TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d9b0u; recomp_jump(c, 0x49da1fu); return; }  /* 0049d9b0 JE 0x49da1f */
    c->eip = 0x49d9b0u; recomp_jump(c, 0x49d9b2u); return;
}
__attribute__((noinline)) void fn_0049d9b2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x4u))) & 0xffu);  /* 0049d9b2 MOV CL,byte ptr [EDI + 0x4] */
    {   /* 0049d9b5 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49d9b7u; recomp_jump(c, 0x49daf4u); return; }  /* 0049d9b7 JE 0x49daf4 */
    c->eip = 0x49d9b7u; recomp_jump(c, 0x49d9bdu); return;
}
__attribute__((noinline)) void fn_0049d9bd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x6u))) & 0xffu);  /* 0049d9bd MOV AL,byte ptr [EDI + 0x6] */
    {   /* 0049d9c0 CMP AL,byte ptr [ESI + 0x6] */
        uint32_t a_ = (uint8_t)c->r[0], b_ = rd8((c->r[6] + 0x6u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x49d9c3u; recomp_jump(c, 0x49daf4u); return; }  /* 0049d9c3 JBE 0x49daf4 */
    c->eip = 0x49d9c3u; recomp_jump(c, 0x49d9c9u); return;
}
__attribute__((noinline)) void fn_0049d9c9(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x4u), (uint8_t)((uint8_t)c->r[1]));  /* 0049d9c9 MOV byte ptr [ESI + 0x4],CL */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x6u))) & 0xffu);  /* 0049d9cc MOV CL,byte ptr [EDI + 0x6] */
    wr8((c->r[4] + 0x28u), (uint8_t)((uint8_t)c->r[1]));  /* 0049d9cf MOV byte ptr [ESP + 0x28],CL */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0049d9d3 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0049d9d7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049d9d8 MOV ECX,ESI */
    {   /* 0049d9da CALL 0x49c310 */
        c->r[4] -= 4; wr32(c->r[4], 0x49d9dfu);
        recomp_call(c, 0x49c310u);
    }
    c->eip = 0x49d9dau; recomp_jump(c, 0x49d9dfu); return;
}
__attribute__((noinline)) void fn_0049d9df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0049d9df MOV EAX,dword ptr [EDI] */
    c->r[1] = (c->r[4] + 0x8u);  /* 0049d9e1 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0049d9e5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049d9e6 MOV ECX,EDI */
    {   /* 0049d9e8 CALL dword ptr [EAX + 0x28] */
        uint32_t t_ = rd32((c->r[0] + 0x28u));
        c->r[4] -= 4; wr32(c->r[4], 0x49d9ebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d9e8u; recomp_jump(c, 0x49d9ebu); return;
}
__attribute__((noinline)) void fn_0049d9eb(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(0x1u));  /* 0049d9eb MOV dword ptr [ESP + 0x20],0x1 */
    c->eip = 0x49d9ebu; recomp_jump(c, 0x49d9f3u); return;
}
__attribute__((noinline)) void fn_0049d9f3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0049d9f3 MOV EDX,dword ptr [ESI] */
    {   /* 0049d9f5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049d9f6 MOV ECX,ESI */
    {   /* 0049d9f8 CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x49d9fbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49d9f8u; recomp_jump(c, 0x49d9fbu); return;
}
__attribute__((noinline)) void fn_0049d9fb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x8u);  /* 0049d9fb LEA ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 0049d9ff MOV dword ptr [ESP + 0x20],0xffffffff */
    {   /* 0049da07 CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49da0cu);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x49da07u; recomp_jump(c, 0x49da0cu); return;
}
__attribute__((noinline)) void fn_0049da0c(X86 *RECOMP_CTX c) {
    {   /* 0049da0c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049da0d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0049da0e MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049da12 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049da19 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049da1c RET 0x8 */
}
__attribute__((noinline)) void fn_0049da1f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x4u))) & 0xffu);  /* 0049da1f MOV AL,byte ptr [EDI + 0x4] */
    {   /* 0049da22 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49da24u; recomp_jump(c, 0x49da52u); return; }  /* 0049da24 JE 0x49da52 */
    c->eip = 0x49da24u; recomp_jump(c, 0x49da26u); return;
}
__attribute__((noinline)) void fn_0049da26(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x4u), (uint8_t)((uint8_t)c->r[0]));  /* 0049da26 MOV byte ptr [ESI + 0x4],AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x6u))) & 0xffu);  /* 0049da29 MOV AL,byte ptr [EDI + 0x6] */
    wr8((c->r[4] + 0x28u), (uint8_t)((uint8_t)c->r[0]));  /* 0049da2c MOV byte ptr [ESP + 0x28],AL */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0049da30 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0049da34 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049da35 MOV ECX,ESI */
    {   /* 0049da37 CALL 0x49c310 */
        c->r[4] -= 4; wr32(c->r[4], 0x49da3cu);
        recomp_call(c, 0x49c310u);
    }
    c->eip = 0x49da37u; recomp_jump(c, 0x49da3cu); return;
}
__attribute__((noinline)) void fn_0049da3c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0049da3c MOV EDX,dword ptr [EDI] */
    c->r[0] = (c->r[4] + 0x8u);  /* 0049da3e LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0049da42 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049da43 MOV ECX,EDI */
    {   /* 0049da45 CALL dword ptr [EDX + 0x28] */
        uint32_t t_ = rd32((c->r[2] + 0x28u));
        c->r[4] -= 4; wr32(c->r[4], 0x49da48u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49da45u; recomp_jump(c, 0x49da48u); return;
}
__attribute__((noinline)) void fn_0049da48(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(0x2u));  /* 0049da48 MOV dword ptr [ESP + 0x20],0x2 */
    c->eip = 0x49da50u; recomp_jump(c, 0x49d9f3u); return;  /* 0049da50 JMP 0x49d9f3 */
}
__attribute__((noinline)) void fn_0049da52(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x6u))) & 0xffu);  /* 0049da52 MOV AL,byte ptr [EDI + 0x6] */
    {   /* 0049da55 CMP AL,byte ptr [ESI + 0x6] */
        uint32_t a_ = (uint8_t)c->r[0], b_ = rd8((c->r[6] + 0x6u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x49da58u; recomp_jump(c, 0x49da87u); return; }  /* 0049da58 JBE 0x49da87 */
    c->eip = 0x49da58u; recomp_jump(c, 0x49da5au); return;
}
__attribute__((noinline)) void fn_0049da5a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0049da5a MOV EAX,dword ptr [EDI] */
    c->r[1] = (c->r[4] + 0x10u);  /* 0049da5c LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0049da60 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049da61 MOV ECX,EDI */
    {   /* 0049da63 CALL dword ptr [EAX + 0x28] */
        uint32_t t_ = rd32((c->r[0] + 0x28u));
        c->r[4] -= 4; wr32(c->r[4], 0x49da66u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49da63u; recomp_jump(c, 0x49da66u); return;
}
__attribute__((noinline)) void fn_0049da66(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0049da66 MOV EDX,dword ptr [ESI] */
    {   /* 0049da68 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049da69 MOV ECX,ESI */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3u));  /* 0049da6b MOV dword ptr [ESP + 0x24],0x3 */
    {   /* 0049da73 CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x49da76u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49da73u; recomp_jump(c, 0x49da76u); return;
}
__attribute__((noinline)) void fn_0049da76(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0049da76 LEA ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 0049da7a MOV dword ptr [ESP + 0x20],0xffffffff */
    {   /* 0049da82 CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49da87u);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x49da82u; recomp_jump(c, 0x49da87u); return;
}
__attribute__((noinline)) void fn_0049da87(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x6u))) & 0xffu);  /* 0049da87 MOV CL,byte ptr [EDI + 0x6] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x6u))) & 0xffu);  /* 0049da8a MOV AL,byte ptr [ESI + 0x6] */
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 0049da8d MOVZX EDX,AL */
    c->r[7] = 0x64u;  /* 0049da90 MOV EDI,0x64 */
    {   /* 0049da95 SUB EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    c->r[2] = (uint32_t)((uint8_t)c->r[1]);  /* 0049da97 MOVZX EDX,CL */
    c->r[7] = imul2_32_f(c, c->r[7], c->r[2]);  /* 0049da9a IMUL EDI,EDX */
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 0049da9d MOVZX EDX,AL */
    {   /* 0049daa0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (uint32_t)((uint8_t)c->r[0]);  /* 0049daa1 MOVZX EBX,AL */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[3]);  /* 0049daa4 IMUL EDX,EBX */
    {   /* 0049daa7 ADD EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0049daa9 MOV dword ptr [ESP + 0x2c],EDI */
    c->r[2] = (uint32_t)((uint8_t)c->r[1]);  /* 0049daad MOVZX EDX,CL */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x2cu)));  /* 0049dab0 FILD dword ptr [ESP + 0x2c] */
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0049dab4 MOVZX EAX,AL */
    c->r[7] = 0x64u;  /* 0049dab7 MOV EDI,0x64 */
    {   /* 0049dabc SUB EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    c->r[7] = imul2_32_f(c, c->r[7], c->r[0]);  /* 0049dabe IMUL EDI,EAX */
    c->r[2] = (uint32_t)((uint8_t)c->r[1]);  /* 0049dac1 MOVZX EDX,CL */
    c->r[0] = (uint32_t)((uint8_t)c->r[1]);  /* 0049dac4 MOVZX EAX,CL */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[0]);  /* 0049dac7 IMUL EDX,EAX */
    {   /* 0049daca ADD EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0049dacc MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 0049dad0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049dad1 FIADD dword ptr [ESP + 0x30] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0049dad5 FMUL float ptr [0x9fbe98] */
        double v_ = (double)rdf32(0x9fbe98u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0049dadb FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0049dade CALL 0x47d2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49dae3u);
        recomp_call(c, 0x47d2a0u);
    }
    c->eip = 0x49dadeu; recomp_jump(c, 0x49dae3u); return;
}
__attribute__((noinline)) void fn_0049dae3(X86 *RECOMP_CTX c) {
    {   /* 0049dae3 ADD ESP,0x4 */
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
    {   /* 0049dae6 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x49daebu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x49dae6u; recomp_jump(c, 0x49daebu); return;
}
__attribute__((noinline)) void fn_0049daeb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0049daeb MOV ECX,ESI */
    {   /* 0049daed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049daee CALL 0x49c310 */
        c->r[4] -= 4; wr32(c->r[4], 0x49daf3u);
        recomp_call(c, 0x49c310u);
    }
    c->eip = 0x49daeeu; recomp_jump(c, 0x49daf3u); return;
}
__attribute__((noinline)) void fn_0049daf3(X86 *RECOMP_CTX c) {
    {   /* 0049daf3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x49daf3u; recomp_jump(c, 0x49daf4u); return;
}
__attribute__((noinline)) void fn_0049daf4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0049daf4 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0049daf8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049daf9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049dafa MOV dword ptr FS:[0x0],ECX */
    {   /* 0049db01 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049db04 RET 0x8 */
}
__attribute__((noinline)) void fn_0049db10(X86 *RECOMP_CTX c) {
    {   /* 0049db10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049db11 MOV ESI,ECX */
    {   /* 0049db13 CALL 0x49d810 */
        c->r[4] -= 4; wr32(c->r[4], 0x49db18u);
        recomp_call(c, 0x49d810u);
    }
    c->eip = 0x49db13u; recomp_jump(c, 0x49db18u); return;
}
__attribute__((noinline)) void fn_0049db18(X86 *RECOMP_CTX c) {
    {   /* 0049db18 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49db1du; recomp_jump(c, 0x49db28u); return; }  /* 0049db1d JE 0x49db28 */
    c->eip = 0x49db1du; recomp_jump(c, 0x49db1fu); return;
}
__attribute__((noinline)) void fn_0049db1f(X86 *RECOMP_CTX c) {
    {   /* 0049db1f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049db20 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49db25u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49db20u; recomp_jump(c, 0x49db25u); return;
}
__attribute__((noinline)) void fn_0049db25(X86 *RECOMP_CTX c) {
    {   /* 0049db25 ADD ESP,0x4 */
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
    c->eip = 0x49db25u; recomp_jump(c, 0x49db28u); return;
}
__attribute__((noinline)) void fn_0049db28(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0049db28 MOV EAX,ESI */
    {   /* 0049db2a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049db2b RET 0x4 */
}
__attribute__((noinline)) void fn_0049db30(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0049db30 MOV EAX,ECX */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0049db32 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0xfu));  /* 0049db38 MOV dword ptr [EAX + 0x4],0xf */
    wr32((c->r[0] + 0x8u), (uint32_t)(0x0u));  /* 0049db3f MOV dword ptr [EAX + 0x8],0x0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049db46 RET */
}
__attribute__((noinline)) void fn_0049db50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0049db50 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0049db54 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x49db56u; recomp_jump(c, 0x49db6au); return; }  /* 0049db56 JL 0x49db6a */
    c->eip = 0x49db56u; recomp_jump(c, 0x49db58u); return;
}
__attribute__((noinline)) void fn_0049db58(X86 *RECOMP_CTX c) {
    {   /* 0049db58 CMP EAX,0x3 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x49db5bu; recomp_jump(c, 0x49db6au); return; }  /* 0049db5b JGE 0x49db6a */
    c->eip = 0x49db5bu; recomp_jump(c, 0x49db5du); return;
}
__attribute__((noinline)) void fn_0049db5d(X86 *RECOMP_CTX c) {
    {   /* 0049db5d CMP EAX,dword ptr [ECX + 0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[1] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49db60u; recomp_jump(c, 0x49db6au); return; }  /* 0049db60 JE 0x49db6a */
    c->eip = 0x49db60u; recomp_jump(c, 0x49db62u); return;
}
__attribute__((noinline)) void fn_0049db62(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0049db62 MOV dword ptr [ECX + 0x8],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049db65 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049db67 RET 0x4 */
}
__attribute__((noinline)) void fn_0049db6a(X86 *RECOMP_CTX c) {
    {   /* 0049db6a XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049db6c RET 0x4 */
}
__attribute__((noinline)) void fn_0049db70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0049db70 MOV EAX,dword ptr [ECX] */
    {   /* 0049db72 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049db73 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x49db76u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49db73u; recomp_jump(c, 0x49db76u); return;
}
__attribute__((noinline)) void fn_0049db76(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0049db76 MOV ESI,EAX */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0049db78 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32(c->r[6]);  /* 0049db7c MOV EDX,dword ptr [ESI] */
    {   /* 0049db7e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049db80 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049db81 MOV ECX,ESI */
    {   /* 0049db83 CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x49db86u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49db83u; recomp_jump(c, 0x49db86u); return;
}
__attribute__((noinline)) void fn_0049db86(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0049db86 MOV EAX,ESI */
    {   /* 0049db88 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049db89 RET 0x4 */
}
__attribute__((noinline)) void fn_0049db90(X86 *RECOMP_CTX c) {
    {   /* 0049db90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049db91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0049db92 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0049db96 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0049db98 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x49db9au; recomp_jump(c, 0x49dcc6u); return; }  /* 0049db9a JE 0x49dcc6 */
    c->eip = 0x49db9au; recomp_jump(c, 0x49dba0u); return;
}
__attribute__((noinline)) void fn_0049dba0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0049dba0 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0049dba2 MOV ECX,EDI */
    {   /* 0049dba4 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49dba7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49dba4u; recomp_jump(c, 0x49dba7u); return;
}
__attribute__((noinline)) void fn_0049dba7(X86 *RECOMP_CTX c) {
    {   /* 0049dba7 CMP EAX,0x7 */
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
    if (!c->eflags_zf) { c->eip = 0x49dbaau; recomp_jump(c, 0x49dcc6u); return; }  /* 0049dbaa JNE 0x49dcc6 */
    c->eip = 0x49dbaau; recomp_jump(c, 0x49dbb0u); return;
}
__attribute__((noinline)) void fn_0049dbb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0049dbb0 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0049dbb4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49dbb6u; recomp_jump(c, 0x49dcc6u); return; }  /* 0049dbb6 JE 0x49dcc6 */
    c->eip = 0x49dbb6u; recomp_jump(c, 0x49dbbcu); return;
}
__attribute__((noinline)) void fn_0049dbbc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x5u))) & 0xffu);  /* 0049dbbc MOV AL,byte ptr [ESI + 0x5] */
    {   /* 0049dbbf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049dbc1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x49dbc2u; recomp_jump(c, 0x49dbecu); return; }  /* 0049dbc2 JE 0x49dbec */
    c->eip = 0x49dbc2u; recomp_jump(c, 0x49dbc4u); return;
}
__attribute__((noinline)) void fn_0049dbc4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x4u))) & 0xffu);  /* 0049dbc4 MOV CL,byte ptr [EDI + 0x4] */
    wr8((c->r[6] + 0x4u), (uint8_t)((uint8_t)c->r[1]));  /* 0049dbc7 MOV byte ptr [ESI + 0x4],CL */
    c->eip = 0x49dbc7u; recomp_jump(c, 0x49dbcau); return;
}
__attribute__((noinline)) void fn_0049dbca(X86 *RECOMP_CTX c) {
    {   /* 0049dbca XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[7] + 0x6u))) & 0xffu);  /* 0049dbcc MOV DL,byte ptr [EDI + 0x6] */
    c->r[1] = c->r[6];  /* 0049dbcf MOV ECX,ESI */
    {   /* 0049dbd1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049dbd2 CALL 0x49c310 */
        c->r[4] -= 4; wr32(c->r[4], 0x49dbd7u);
        recomp_call(c, 0x49c310u);
    }
    c->eip = 0x49dbd2u; recomp_jump(c, 0x49dbd7u); return;
}
__attribute__((noinline)) void fn_0049dbd7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0049dbd7 MOV EAX,dword ptr [EDI] */
    c->r[3] = rd32(c->r[6]);  /* 0049dbd9 MOV EBX,dword ptr [ESI] */
    c->r[1] = c->r[7];  /* 0049dbdb MOV ECX,EDI */
    {   /* 0049dbdd CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x49dbe0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49dbddu; recomp_jump(c, 0x49dbe0u); return;
}
__attribute__((noinline)) void fn_0049dbe0(X86 *RECOMP_CTX c) {
    {   /* 0049dbe0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049dbe1 MOV ECX,ESI */
    {   /* 0049dbe3 CALL dword ptr [EBX + 0x28] */
        uint32_t t_ = rd32((c->r[3] + 0x28u));
        c->r[4] -= 4; wr32(c->r[4], 0x49dbe6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49dbe3u; recomp_jump(c, 0x49dbe6u); return;
}
__attribute__((noinline)) void fn_0049dbe6(X86 *RECOMP_CTX c) {
    {   /* 0049dbe6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049dbe7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049dbe8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049dbe9 RET 0x8 */
}
__attribute__((noinline)) void fn_0049dbec(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x5u))) & 0xffu);  /* 0049dbec MOV AL,byte ptr [EDI + 0x5] */
    {   /* 0049dbef TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49dbf1u; recomp_jump(c, 0x49dcc5u); return; }  /* 0049dbf1 JNE 0x49dcc5 */
    c->eip = 0x49dbf1u; recomp_jump(c, 0x49dbf7u); return;
}
__attribute__((noinline)) void fn_0049dbf7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x4u))) & 0xffu);  /* 0049dbf7 MOV AL,byte ptr [ESI + 0x4] */
    {   /* 0049dbfa TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x4u))) & 0xffu);  /* 0049dbfc MOV AL,byte ptr [EDI + 0x4] */
    if (c->eflags_zf) { c->eip = 0x49dbffu; recomp_jump(c, 0x49dc1au); return; }  /* 0049dbff JE 0x49dc1a */
    c->eip = 0x49dbffu; recomp_jump(c, 0x49dc01u); return;
}
__attribute__((noinline)) void fn_0049dc01(X86 *RECOMP_CTX c) {
    {   /* 0049dc01 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49dc03u; recomp_jump(c, 0x49dcc5u); return; }  /* 0049dc03 JE 0x49dcc5 */
    c->eip = 0x49dc03u; recomp_jump(c, 0x49dc09u); return;
}
__attribute__((noinline)) void fn_0049dc09(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x6u))) & 0xffu);  /* 0049dc09 MOV CL,byte ptr [EDI + 0x6] */
    {   /* 0049dc0c CMP CL,byte ptr [ESI + 0x6] */
        uint32_t a_ = (uint8_t)c->r[1], b_ = rd8((c->r[6] + 0x6u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x49dc0fu; recomp_jump(c, 0x49dcc5u); return; }  /* 0049dc0f JBE 0x49dcc5 */
    c->eip = 0x49dc0fu; recomp_jump(c, 0x49dc15u); return;
}
__attribute__((noinline)) void fn_0049dc15(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x4u), (uint8_t)((uint8_t)c->r[0]));  /* 0049dc15 MOV byte ptr [ESI + 0x4],AL */
    c->eip = 0x49dc18u; recomp_jump(c, 0x49dbcau); return;  /* 0049dc18 JMP 0x49dbca */
}
__attribute__((noinline)) void fn_0049dc1a(X86 *RECOMP_CTX c) {
    {   /* 0049dc1a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49dc1cu; recomp_jump(c, 0x49dc43u); return; }  /* 0049dc1c JE 0x49dc43 */
    c->eip = 0x49dc1cu; recomp_jump(c, 0x49dc1eu); return;
}
__attribute__((noinline)) void fn_0049dc1e(X86 *RECOMP_CTX c) {
    {   /* 0049dc1e XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[6] + 0x4u), (uint8_t)((uint8_t)c->r[0]));  /* 0049dc20 MOV byte ptr [ESI + 0x4],AL */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x6u))) & 0xffu);  /* 0049dc23 MOV CL,byte ptr [EDI + 0x6] */
    {   /* 0049dc26 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049dc27 MOV ECX,ESI */
    {   /* 0049dc29 CALL 0x49c310 */
        c->r[4] -= 4; wr32(c->r[4], 0x49dc2eu);
        recomp_call(c, 0x49c310u);
    }
    c->eip = 0x49dc29u; recomp_jump(c, 0x49dc2eu); return;
}
__attribute__((noinline)) void fn_0049dc2e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0049dc2e MOV EDX,dword ptr [EDI] */
    c->r[3] = rd32(c->r[6]);  /* 0049dc30 MOV EBX,dword ptr [ESI] */
    c->r[1] = c->r[7];  /* 0049dc32 MOV ECX,EDI */
    {   /* 0049dc34 CALL dword ptr [EDX + 0x24] */
        uint32_t t_ = rd32((c->r[2] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x49dc37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49dc34u; recomp_jump(c, 0x49dc37u); return;
}
__attribute__((noinline)) void fn_0049dc37(X86 *RECOMP_CTX c) {
    {   /* 0049dc37 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049dc38 MOV ECX,ESI */
    {   /* 0049dc3a CALL dword ptr [EBX + 0x28] */
        uint32_t t_ = rd32((c->r[3] + 0x28u));
        c->r[4] -= 4; wr32(c->r[4], 0x49dc3du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49dc3au; recomp_jump(c, 0x49dc3du); return;
}
__attribute__((noinline)) void fn_0049dc3d(X86 *RECOMP_CTX c) {
    {   /* 0049dc3d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049dc3e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049dc3f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049dc40 RET 0x8 */
}
__attribute__((noinline)) void fn_0049dc43(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x6u))) & 0xffu);  /* 0049dc43 MOV AL,byte ptr [EDI + 0x6] */
    {   /* 0049dc46 CMP AL,byte ptr [ESI + 0x6] */
        uint32_t a_ = (uint8_t)c->r[0], b_ = rd8((c->r[6] + 0x6u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x49dc49u; recomp_jump(c, 0x49dc5au); return; }  /* 0049dc49 JBE 0x49dc5a */
    c->eip = 0x49dc49u; recomp_jump(c, 0x49dc4bu); return;
}
__attribute__((noinline)) void fn_0049dc4b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0049dc4b MOV EDX,dword ptr [EDI] */
    c->r[3] = rd32(c->r[6]);  /* 0049dc4d MOV EBX,dword ptr [ESI] */
    c->r[1] = c->r[7];  /* 0049dc4f MOV ECX,EDI */
    {   /* 0049dc51 CALL dword ptr [EDX + 0x24] */
        uint32_t t_ = rd32((c->r[2] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x49dc54u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49dc51u; recomp_jump(c, 0x49dc54u); return;
}
__attribute__((noinline)) void fn_0049dc54(X86 *RECOMP_CTX c) {
    {   /* 0049dc54 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049dc55 MOV ECX,ESI */
    {   /* 0049dc57 CALL dword ptr [EBX + 0x28] */
        uint32_t t_ = rd32((c->r[3] + 0x28u));
        c->r[4] -= 4; wr32(c->r[4], 0x49dc5au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49dc57u; recomp_jump(c, 0x49dc5au); return;
}
__attribute__((noinline)) void fn_0049dc5a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x6u))) & 0xffu);  /* 0049dc5a MOV CL,byte ptr [EDI + 0x6] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x6u))) & 0xffu);  /* 0049dc5d MOV AL,byte ptr [ESI + 0x6] */
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 0049dc60 MOVZX EDX,AL */
    c->r[7] = 0x64u;  /* 0049dc63 MOV EDI,0x64 */
    {   /* 0049dc68 SUB EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    c->r[2] = (uint32_t)((uint8_t)c->r[1]);  /* 0049dc6a MOVZX EDX,CL */
    c->r[7] = imul2_32_f(c, c->r[7], c->r[2]);  /* 0049dc6d IMUL EDI,EDX */
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 0049dc70 MOVZX EDX,AL */
    c->r[3] = (uint32_t)((uint8_t)c->r[0]);  /* 0049dc73 MOVZX EBX,AL */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[3]);  /* 0049dc76 IMUL EDX,EBX */
    {   /* 0049dc79 ADD EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0049dc7b MOV dword ptr [ESP + 0x10],EDI */
    c->r[2] = (uint32_t)((uint8_t)c->r[1]);  /* 0049dc7f MOVZX EDX,CL */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0049dc82 FILD dword ptr [ESP + 0x10] */
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0049dc86 MOVZX EAX,AL */
    c->r[7] = 0x64u;  /* 0049dc89 MOV EDI,0x64 */
    {   /* 0049dc8e SUB EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    c->r[7] = imul2_32_f(c, c->r[7], c->r[0]);  /* 0049dc90 IMUL EDI,EAX */
    c->r[2] = (uint32_t)((uint8_t)c->r[1]);  /* 0049dc93 MOVZX EDX,CL */
    c->r[0] = (uint32_t)((uint8_t)c->r[1]);  /* 0049dc96 MOVZX EAX,CL */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[0]);  /* 0049dc99 IMUL EDX,EAX */
    {   /* 0049dc9c ADD EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0049dc9e MOV dword ptr [ESP + 0x10],EDI */
    {   /* 0049dca2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049dca3 FIADD dword ptr [ESP + 0x14] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0049dca7 FMUL float ptr [0x9fbe98] */
        double v_ = (double)rdf32(0x9fbe98u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0049dcad FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0049dcb0 CALL 0x47d2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49dcb5u);
        recomp_call(c, 0x47d2a0u);
    }
    c->eip = 0x49dcb0u; recomp_jump(c, 0x49dcb5u); return;
}
__attribute__((noinline)) void fn_0049dcb5(X86 *RECOMP_CTX c) {
    {   /* 0049dcb5 ADD ESP,0x4 */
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
    {   /* 0049dcb8 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x49dcbdu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x49dcb8u; recomp_jump(c, 0x49dcbdu); return;
}
__attribute__((noinline)) void fn_0049dcbd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0049dcbd MOV ECX,ESI */
    {   /* 0049dcbf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049dcc0 CALL 0x49c310 */
        c->r[4] -= 4; wr32(c->r[4], 0x49dcc5u);
        recomp_call(c, 0x49c310u);
    }
    c->eip = 0x49dcc0u; recomp_jump(c, 0x49dcc5u); return;
}
__attribute__((noinline)) void fn_0049dcc5(X86 *RECOMP_CTX c) {
    {   /* 0049dcc5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x49dcc5u; recomp_jump(c, 0x49dcc6u); return;
}
__attribute__((noinline)) void fn_0049dcc6(X86 *RECOMP_CTX c) {
    {   /* 0049dcc6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049dcc7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049dcc8 RET 0x8 */
}
__attribute__((noinline)) void fn_0049dcd0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0049dcd0 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0049dcd3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x49dcd5u; recomp_jump(c, 0x49dcdfu); return; }  /* 0049dcd5 JL 0x49dcdf */
    c->eip = 0x49dcd5u; recomp_jump(c, 0x49dcd7u); return;
}
__attribute__((noinline)) void fn_0049dcd7(X86 *RECOMP_CTX c) {
    {   /* 0049dcd7 CMP EAX,0x3 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x49dcdau; recomp_jump(c, 0x49dcdfu); return; }  /* 0049dcda JGE 0x49dcdf */
    c->eip = 0x49dcdau; recomp_jump(c, 0x49dcdcu); return;
}
__attribute__((noinline)) void fn_0049dcdc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049dcdc MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049dcde RET */
}
__attribute__((noinline)) void fn_0049dcdf(X86 *RECOMP_CTX c) {
    {   /* 0049dcdf XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049dce1 RET */
}
__attribute__((noinline)) void fn_0049dcf0(X86 *RECOMP_CTX c) {
    {   /* 0049dcf0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049dcf2 PUSH 0x978e18 */
        uint32_t v_ = 0x978e18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0049dcf7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049dcfd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049dcfe MOV dword ptr FS:[0x0],ESP */
    {   /* 0049dd05 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049dd06 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049dd07 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0049dd08 MOV EDI,dword ptr [ESP + 0x1c] */
    c->r[6] = c->r[1];  /* 0049dd0c MOV ESI,ECX */
    {   /* 0049dd0e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0049dd0f MOV dword ptr [ESP + 0xc],ESI */
    {   /* 0049dd13 CALL 0x49c290 */
        c->r[4] -= 4; wr32(c->r[4], 0x49dd18u);
        recomp_call(c, 0x49c290u);
    }
    c->eip = 0x49dd13u; recomp_jump(c, 0x49dd18u); return;
}
__attribute__((noinline)) void fn_0049dd18(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x9fbf64u));  /* 0049dd18 MOV dword ptr [ESI],0x9fbf64 */
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 0049dd1e MOV dword ptr [ESI + 0xc],0x0 */
    wr32((c->r[6] + 0x10u), (uint32_t)(0x0u));  /* 0049dd25 MOV dword ptr [ESI + 0x10],0x0 */
    c->r[0] = rd32(c->r[7]);  /* 0049dd2c MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0049dd2e MOV ECX,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0049dd30 MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 0049dd38 CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x49dd3bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49dd38u; recomp_jump(c, 0x49dd3bu); return;
}
__attribute__((noinline)) void fn_0049dd3b(X86 *RECOMP_CTX c) {
    {   /* 0049dd3b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x49dd3du; recomp_jump(c, 0x49dd4cu); return; }  /* 0049dd3d JL 0x49dd4c */
    c->eip = 0x49dd3du; recomp_jump(c, 0x49dd3fu); return;
}
__attribute__((noinline)) void fn_0049dd3f(X86 *RECOMP_CTX c) {
    {   /* 0049dd3f CMP EAX,0x3 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x49dd42u; recomp_jump(c, 0x49dd4cu); return; }  /* 0049dd42 JGE 0x49dd4c */
    c->eip = 0x49dd42u; recomp_jump(c, 0x49dd44u); return;
}
__attribute__((noinline)) void fn_0049dd44(X86 *RECOMP_CTX c) {
    {   /* 0049dd44 CMP EAX,dword ptr [ESI + 0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[6] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49dd47u; recomp_jump(c, 0x49dd4cu); return; }  /* 0049dd47 JE 0x49dd4c */
    c->eip = 0x49dd47u; recomp_jump(c, 0x49dd49u); return;
}
__attribute__((noinline)) void fn_0049dd49(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0049dd49 MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x49dd49u; recomp_jump(c, 0x49dd4cu); return;
}
__attribute__((noinline)) void fn_0049dd4c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0049dd4c MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0049dd50 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0049dd51 MOV EAX,ESI */
    {   /* 0049dd53 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049dd54 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049dd5b ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049dd5e RET 0x4 */
}
__attribute__((noinline)) void fn_0049dd70(X86 *RECOMP_CTX c) {
    {   /* 0049dd70 SUB ESP,0x8 */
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
    {   /* 0049dd73 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049dd74 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049dd75 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049dd76 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049dd77 MOV ESI,ECX */
    {   /* 0049dd79 CALL 0x49c2d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49dd7eu);
        recomp_call(c, 0x49c2d0u);
    }
    c->eip = 0x49dd79u; recomp_jump(c, 0x49dd7eu); return;
}
__attribute__((noinline)) void fn_0049dd7e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0049dd7e MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0049dd80 MOV ECX,ESI */
    {   /* 0049dd82 CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x49dd85u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49dd82u; recomp_jump(c, 0x49dd85u); return;
}
__attribute__((noinline)) void fn_0049dd85(X86 *RECOMP_CTX c) {
    {   /* 0049dd85 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049dd86 PUSH 0x444d4452 */
        uint32_t v_ = 0x444d4452u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049dd8b CALL 0x465bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49dd90u);
        recomp_call(c, 0x465bd0u);
    }
    c->eip = 0x49dd8bu; recomp_jump(c, 0x49dd90u); return;
}
__attribute__((noinline)) void fn_0049dd90(X86 *RECOMP_CTX c) {
    {   /* 0049dd90 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049dd92 ADD ESP,0x8 */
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
    {   /* 0049dd95 ADD ESI,0xc */
        uint32_t a_ = c->r[6], b_ = 0xcu;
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0049dd98 MOV dword ptr [ESP + 0x10],EBX */
    c->r[0] = c->r[6];  /* 0049dd9c MOV EAX,ESI */
    if (c->eflags_zf) { c->eip = 0x49dd9eu; recomp_jump(c, 0x49ddb1u); return; }  /* 0049dd9e JE 0x49ddb1 */
    c->eip = 0x49dd9eu; recomp_jump(c, 0x49dda0u); return;
}
__attribute__((noinline)) void fn_0049dda0(X86 *RECOMP_CTX c) {
    {   /* 0049dda0 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x49dda3u; recomp_jump(c, 0x49dda6u); return; }  /* 0049dda3 JE 0x49dda6 */
    c->eip = 0x49dda3u; recomp_jump(c, 0x49dda5u); return;
}
__attribute__((noinline)) void fn_0049dda5(X86 *RECOMP_CTX c) {
    {   /* 0049dda5 INC EBX */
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
    c->eip = 0x49dda5u; recomp_jump(c, 0x49dda6u); return;
}
__attribute__((noinline)) void fn_0049dda6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0049dda6 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0049dda9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49ddabu; recomp_jump(c, 0x49dda0u); return; }  /* 0049ddab JNE 0x49dda0 */
    c->eip = 0x49ddabu; recomp_jump(c, 0x49ddadu); return;
}
__attribute__((noinline)) void fn_0049ddad(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0049ddad MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x49ddadu; recomp_jump(c, 0x49ddb1u); return;
}
__attribute__((noinline)) void fn_0049ddb1(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[3] + c->r[3] * 2u);  /* 0049ddb1 LEA EDI,dword ptr [EBX + EBX*0x2] */
    c->r[7] = shl32_f(c, c->r[7], 0x2u);  /* 0049ddb4 SHL EDI,0x2 */
    {   /* 0049ddb7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049ddb8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49ddbdu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49ddb8u; recomp_jump(c, 0x49ddbdu); return;
}
__attribute__((noinline)) void fn_0049ddbd(X86 *RECOMP_CTX c) {
    {   /* 0049ddbd ADD ESP,0x4 */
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
    {   /* 0049ddc0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ddc2u; recomp_jump(c, 0x49ddf8u); return; }  /* 0049ddc2 JE 0x49ddf8 */
    c->eip = 0x49ddc2u; recomp_jump(c, 0x49ddc4u); return;
}
__attribute__((noinline)) void fn_0049ddc4(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0xffffffffu);  /* 0049ddc4 LEA EDX,dword ptr [EBX + -0x1] */
    {   /* 0049ddc7 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x49ddc9u; recomp_jump(c, 0x49ddfau); return; }  /* 0049ddc9 JL 0x49ddfa */
    c->eip = 0x49ddc9u; recomp_jump(c, 0x49ddcbu); return;
}
__attribute__((noinline)) void fn_0049ddcb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0x8u);  /* 0049ddcb LEA ECX,dword ptr [EAX + 0x8] */
    {   /* 0049ddce INC EDX */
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
    c->r[5] = 0xfu;  /* 0049ddcf MOV EBP,0xf */
    c->eip = 0x49ddd4u; recomp_jump(c, 0x49dde0u); return;  /* 0049ddd4 JMP 0x49dde0 */
}
__attribute__((noinline)) void fn_0049dde0(X86 *RECOMP_CTX c) {
L_0049dde0: ;
    wr32((c->r[1] + 0xfffffff8u), (uint32_t)(0x0u));  /* 0049dde0 MOV dword ptr [ECX + -0x8],0x0 */
    wr32((c->r[1] + 0xfffffffcu), (uint32_t)(c->r[5]));  /* 0049dde7 MOV dword ptr [ECX + -0x4],EBP */
    wr32(c->r[1], (uint32_t)(0x0u));  /* 0049ddea MOV dword ptr [ECX],0x0 */
    {   /* 0049ddf0 ADD ECX,0xc */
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
    {   /* 0049ddf3 DEC EDX */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x0049dde0u); }  /* 0049ddf4 JNE 0x49dde0 */
    c->eip = 0x49ddf4u; recomp_jump(c, 0x49ddf6u); return;
}
__attribute__((noinline)) void fn_0049ddf6(X86 *RECOMP_CTX c) {
    c->eip = 0x49ddf6u; recomp_jump(c, 0x49ddfau); return;  /* 0049ddf6 JMP 0x49ddfa */
}
__attribute__((noinline)) void fn_0049ddf8(X86 *RECOMP_CTX c) {
    {   /* 0049ddf8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49ddf8u; recomp_jump(c, 0x49ddfau); return;
}
__attribute__((noinline)) void fn_0049ddfa(X86 *RECOMP_CTX c) {
    {   /* 0049ddfa XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049ddfc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0049ddfe MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_zf) { c->eip = 0x49de02u; recomp_jump(c, 0x49de37u); return; }  /* 0049de02 JE 0x49de37 */
    c->eip = 0x49de02u; recomp_jump(c, 0x49de04u); return;
}
__attribute__((noinline)) void fn_0049de04(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0049de04 MOV ECX,EAX */
    c->eip = 0x49de06u; recomp_jump(c, 0x49de10u); return;  /* 0049de06 JMP 0x49de10 */
}
__attribute__((noinline)) void fn_0049de08(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0049de08 MOV EBX,dword ptr [ESP + 0x10] */
    c->r[4] = c->r[4];  /* 0049de0c LEA ESP,dword ptr [ESP] */
    c->eip = 0x49de0cu; recomp_jump(c, 0x49de10u); return;
}
__attribute__((noinline)) void fn_0049de10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0049de10 MOV EAX,dword ptr [ESI] */
    {   /* 0049de12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49de14u; recomp_jump(c, 0x49de37u); return; }  /* 0049de14 JE 0x49de37 */
    c->eip = 0x49de14u; recomp_jump(c, 0x49de16u); return;
}
__attribute__((noinline)) void fn_0049de16(X86 *RECOMP_CTX c) {
    {   /* 0049de16 CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x49de18u; recomp_jump(c, 0x49de37u); return; }  /* 0049de18 JAE 0x49de37 */
    c->eip = 0x49de18u; recomp_jump(c, 0x49de1au); return;
}
__attribute__((noinline)) void fn_0049de1a(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[0]);  /* 0049de1a MOV EBP,dword ptr [EAX] */
    c->r[3] = c->r[1];  /* 0049de1c MOV EBX,ECX */
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0049de1e MOV dword ptr [EBX],EBP */
    c->r[5] = rd32((c->r[0] + 0x4u));  /* 0049de20 MOV EBP,dword ptr [EAX + 0x4] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0049de23 MOV dword ptr [EBX + 0x4],EBP */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0049de26 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[0]));  /* 0049de29 MOV dword ptr [EBX + 0x8],EAX */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0049de2c MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0049de2f INC EDX */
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
    {   /* 0049de30 ADD ECX,0xc */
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
    {   /* 0049de33 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49de35u; recomp_jump(c, 0x49de08u); return; }  /* 0049de35 JNE 0x49de08 */
    c->eip = 0x49de35u; recomp_jump(c, 0x49de37u); return;
}
__attribute__((noinline)) void fn_0049de37(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0049de37 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0049de3b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049de3c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049de3d PUSH 0x44534452 */
        uint32_t v_ = 0x44534452u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049de42 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49de47u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x49de42u; recomp_jump(c, 0x49de47u); return;
}
__attribute__((noinline)) void fn_0049de47(X86 *RECOMP_CTX c) {
    {   /* 0049de47 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049de48 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49de4du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49de48u; recomp_jump(c, 0x49de4du); return;
}
__attribute__((noinline)) void fn_0049de4d(X86 *RECOMP_CTX c) {
    {   /* 0049de4d ADD ESP,0x10 */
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
    {   /* 0049de50 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049de51 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049de52 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0049de53 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049de54 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049de57 RET */
}
__attribute__((noinline)) void fn_0049de60(X86 *RECOMP_CTX c) {
    {   /* 0049de60 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049de62 PUSH 0x978e3b */
        uint32_t v_ = 0x978e3bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0049de67 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049de6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049de6e MOV dword ptr FS:[0x0],ESP */
    {   /* 0049de75 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049de76 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0049de77 MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 0049de7b TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049de7d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049de7e MOV ESI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0049de80 MOV dword ptr [ESP + 0x8],ESI */
    if (c->eflags_zf) { c->eip = 0x49de84u; recomp_jump(c, 0x49dff0u); return; }  /* 0049de84 JE 0x49dff0 */
    c->eip = 0x49de84u; recomp_jump(c, 0x49de8au); return;
}
__attribute__((noinline)) void fn_0049de8a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0049de8a MOV ECX,EBP */
    {   /* 0049de8c CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49de91u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x49de8cu; recomp_jump(c, 0x49de91u); return;
}
__attribute__((noinline)) void fn_0049de91(X86 *RECOMP_CTX c) {
    {   /* 0049de91 CMP EAX,0x444d4452 */
        uint32_t a_ = c->r[0], b_ = 0x444d4452u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49de96u; recomp_jump(c, 0x49deaau); return; }  /* 0049de96 JE 0x49deaa */
    c->eip = 0x49de96u; recomp_jump(c, 0x49de98u); return;
}
__attribute__((noinline)) void fn_0049de98(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0049de98 MOV ECX,EBP */
    {   /* 0049de9a CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49de9fu);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x49de9au; recomp_jump(c, 0x49de9fu); return;
}
__attribute__((noinline)) void fn_0049de9f(X86 *RECOMP_CTX c) {
    {   /* 0049de9f CMP EAX,0x44534452 */
        uint32_t a_ = c->r[0], b_ = 0x44534452u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49dea4u; recomp_jump(c, 0x49dff0u); return; }  /* 0049dea4 JNE 0x49dff0 */
    c->eip = 0x49dea4u; recomp_jump(c, 0x49deaau); return;
}
__attribute__((noinline)) void fn_0049deaa(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0049deaa MOV ECX,EBP */
    {   /* 0049deac CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49deb1u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x49deacu; recomp_jump(c, 0x49deb1u); return;
}
__attribute__((noinline)) void fn_0049deb1(X86 *RECOMP_CTX c) {
    {   /* 0049deb1 CMP EAX,0x444d4452 */
        uint32_t a_ = c->r[0], b_ = 0x444d4452u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49deb6u; recomp_jump(c, 0x49ded8u); return; }  /* 0049deb6 JNE 0x49ded8 */
    c->eip = 0x49deb6u; recomp_jump(c, 0x49deb8u); return;
}
__attribute__((noinline)) void fn_0049deb8(X86 *RECOMP_CTX c) {
    {   /* 0049deb8 ADD ESI,0x8 */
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
    {   /* 0049debb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0049debc MOV ECX,EBP */
    {   /* 0049debe CALL 0x44bcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49dec3u);
        recomp_call(c, 0x44bcf0u);
    }
    c->eip = 0x49debeu; recomp_jump(c, 0x49dec3u); return;
}
__attribute__((noinline)) void fn_0049dec3(X86 *RECOMP_CTX c) {
    {   /* 0049dec3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049dec4 MOV AL,0x1 */
    {   /* 0049dec6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0049dec7 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049decb MOV dword ptr FS:[0x0],ECX */
    {   /* 0049ded2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049ded5 RET 0x4 */
}
__attribute__((noinline)) void fn_0049ded8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x254u));  /* 0049ded8 MOV ECX,dword ptr [EBP + 0x254] */
    c->r[0] = 0xaaaaaaabu;  /* 0049dede MOV EAX,0xaaaaaaab */
    mul32(c, (uint32_t)(c->r[1]));  /* 0049dee3 MUL ECX */
    c->r[6] = c->r[2];  /* 0049dee5 MOV ESI,EDX */
    c->r[6] = shr32_f(c, c->r[6], 0x3u);  /* 0049dee7 SHR ESI,0x3 */
    {   /* 0049deea CMP ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49deedu; recomp_jump(c, 0x49dff0u); return; }  /* 0049deed JE 0x49dff0 */
    c->eip = 0x49deedu; recomp_jump(c, 0x49def3u); return;
}
__attribute__((noinline)) void fn_0049def3(X86 *RECOMP_CTX c) {
    {   /* 0049def3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049def4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + c->r[6] * 2u);  /* 0049def5 LEA EDI,dword ptr [ESI + ESI*0x2] */
    c->r[7] = shl32_f(c, c->r[7], 0x2u);  /* 0049def8 SHL EDI,0x2 */
    {   /* 0049defb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049defc CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49df01u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49defcu; recomp_jump(c, 0x49df01u); return;
}
__attribute__((noinline)) void fn_0049df01(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0049df01 MOV EBX,EAX */
    {   /* 0049df03 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 0049df06 MOV dword ptr [ESP + 0x24],EBX */
    {   /* 0049df0a TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0049df0c MOV dword ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x49df14u; recomp_jump(c, 0x49df26u); return; }  /* 0049df14 JE 0x49df26 */
    c->eip = 0x49df14u; recomp_jump(c, 0x49df16u); return;
}
__attribute__((noinline)) void fn_0049df16(X86 *RECOMP_CTX c) {
    {   /* 0049df16 PUSH 0x49db30 */
        uint32_t v_ = 0x49db30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049df1b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049df1c PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049df1e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049df1f CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x49df24u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x49df1fu; recomp_jump(c, 0x49df24u); return;
}
__attribute__((noinline)) void fn_0049df24(X86 *RECOMP_CTX c) {
    c->eip = 0x49df24u; recomp_jump(c, 0x49df28u); return;  /* 0049df24 JMP 0x49df28 */
}
__attribute__((noinline)) void fn_0049df26(X86 *RECOMP_CTX c) {
    {   /* 0049df26 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49df26u; recomp_jump(c, 0x49df28u); return;
}
__attribute__((noinline)) void fn_0049df28(X86 *RECOMP_CTX c) {
    {   /* 0049df28 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049df29 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0049df2a MOV ECX,EBP */
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 0049df2c MOV dword ptr [ESP + 0x24],0xffffffff */
    {   /* 0049df34 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49df39u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x49df34u; recomp_jump(c, 0x49df39u); return;
}
__attribute__((noinline)) void fn_0049df39(X86 *RECOMP_CTX c) {
    {   /* 0049df39 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049df3b CMP ESI,EBP */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x49df3du; recomp_jump(c, 0x49dfd0u); return; }  /* 0049df3d JBE 0x49dfd0 */
    c->eip = 0x49df3du; recomp_jump(c, 0x49df43u); return;
}
__attribute__((noinline)) void fn_0049df43(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[3];  /* 0049df43 MOV EDI,EBX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[6]));  /* 0049df45 MOV dword ptr [ESP + 0x24],ESI */
    c->r[4] = c->r[4];  /* 0049df49 LEA ESP,dword ptr [ESP] */
    c->eip = 0x49df49u; recomp_jump(c, 0x49df50u); return;
}
__attribute__((noinline)) void fn_0049df50(X86 *RECOMP_CTX c) {
    {   /* 0049df50 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049df52 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49df57u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49df52u; recomp_jump(c, 0x49df57u); return;
}
__attribute__((noinline)) void fn_0049df57(X86 *RECOMP_CTX c) {
    {   /* 0049df57 ADD ESP,0x4 */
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
    {   /* 0049df5a CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x49df5cu; recomp_jump(c, 0x49df6eu); return; }  /* 0049df5c JE 0x49df6e */
    c->eip = 0x49df5cu; recomp_jump(c, 0x49df5eu); return;
}
__attribute__((noinline)) void fn_0049df5e(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 0049df5e MOV dword ptr [EAX],EBP */
    wr32((c->r[0] + 0x4u), (uint32_t)(0xfu));  /* 0049df60 MOV dword ptr [EAX + 0x4],0xf */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[5]));  /* 0049df67 MOV dword ptr [EAX + 0x8],EBP */
    c->r[6] = c->r[0];  /* 0049df6a MOV ESI,EAX */
    c->eip = 0x49df6cu; recomp_jump(c, 0x49df70u); return;  /* 0049df6c JMP 0x49df70 */
}
__attribute__((noinline)) void fn_0049df6e(X86 *RECOMP_CTX c) {
    {   /* 0049df6e XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49df6eu; recomp_jump(c, 0x49df70u); return;
}
__attribute__((noinline)) void fn_0049df70(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0049df70 MOV EAX,EDI */
    c->r[2] = rd32(c->r[0]);  /* 0049df72 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[6];  /* 0049df74 MOV ECX,ESI */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0049df76 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0049df78 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0049df7b MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0049df7e MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0049df81 MOV dword ptr [ECX + 0x8],EAX */
    c->r[0] = rd32(c->r[6]);  /* 0049df84 MOV EAX,dword ptr [ESI] */
    {   /* 0049df86 CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x49df88u; recomp_jump(c, 0x49dfb9u); return; }  /* 0049df88 JE 0x49dfb9 */
    c->eip = 0x49df88u; recomp_jump(c, 0x49df8au); return;
}
__attribute__((noinline)) void fn_0049df8a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 0049df8a MOV ECX,dword ptr [0xad76b4] */
    {   /* 0049df90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049df91 CALL 0x443910 */
        c->r[4] -= 4; wr32(c->r[4], 0x49df96u);
        recomp_call(c, 0x443910u);
    }
    c->eip = 0x49df91u; recomp_jump(c, 0x49df96u); return;
}
__attribute__((noinline)) void fn_0049df96(X86 *RECOMP_CTX c) {
    {   /* 0049df96 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49df98u; recomp_jump(c, 0x49dfb9u); return; }  /* 0049df98 JE 0x49dfb9 */
    c->eip = 0x49df98u; recomp_jump(c, 0x49df9au); return;
}
__attribute__((noinline)) void fn_0049df9a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0049df9a MOV ECX,dword ptr [ESI] */
    {   /* 0049df9c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad76b4u);  /* 0049df9d MOV ECX,dword ptr [0xad76b4] */
    {   /* 0049dfa3 CALL 0x443910 */
        c->r[4] -= 4; wr32(c->r[4], 0x49dfa8u);
        recomp_call(c, 0x443910u);
    }
    c->eip = 0x49dfa3u; recomp_jump(c, 0x49dfa8u); return;
}
__attribute__((noinline)) void fn_0049dfa8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0049dfa8 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0049dfac PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049dfad ADD ECX,0xc */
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
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0049dfb0 MOV dword ptr [ESI],EAX */
    {   /* 0049dfb2 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x49dfb7u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x49dfb2u; recomp_jump(c, 0x49dfb7u); return;
}
__attribute__((noinline)) void fn_0049dfb7(X86 *RECOMP_CTX c) {
    c->eip = 0x49dfb7u; recomp_jump(c, 0x49dfc2u); return;  /* 0049dfb7 JMP 0x49dfc2 */
}
__attribute__((noinline)) void fn_0049dfb9(X86 *RECOMP_CTX c) {
    {   /* 0049dfb9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049dfba CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49dfbfu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49dfbau; recomp_jump(c, 0x49dfbfu); return;
}
__attribute__((noinline)) void fn_0049dfbf(X86 *RECOMP_CTX c) {
    {   /* 0049dfbf ADD ESP,0x4 */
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
    c->eip = 0x49dfbfu; recomp_jump(c, 0x49dfc2u); return;
}
__attribute__((noinline)) void fn_0049dfc2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0049dfc2 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0049dfc6 ADD EDI,0xc */
        uint32_t a_ = c->r[7], b_ = 0xcu;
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
    {   /* 0049dfc9 DEC EAX */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0049dfca MOV dword ptr [ESP + 0x24],EAX */
    if (!c->eflags_zf) { c->eip = 0x49dfceu; recomp_jump(c, 0x49df50u); return; }  /* 0049dfce JNE 0x49df50 */
    c->eip = 0x49dfceu; recomp_jump(c, 0x49dfd0u); return;
}
__attribute__((noinline)) void fn_0049dfd0(X86 *RECOMP_CTX c) {
    {   /* 0049dfd0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049dfd1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49dfd6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49dfd1u; recomp_jump(c, 0x49dfd6u); return;
}
__attribute__((noinline)) void fn_0049dfd6(X86 *RECOMP_CTX c) {
    {   /* 0049dfd6 ADD ESP,0x4 */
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
    {   /* 0049dfd9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049dfda POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049dfdb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049dfdc MOV AL,0x1 */
    {   /* 0049dfde POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0049dfdf MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049dfe3 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049dfea ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049dfed RET 0x4 */
}
__attribute__((noinline)) void fn_0049dff0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0049dff0 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0049dff4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049dff5 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049dff7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049dff8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049dfff ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049e002 RET 0x4 */
}
__attribute__((noinline)) void fn_0049e010(X86 *RECOMP_CTX c) {
    {   /* 0049e010 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[1] + 0xcu);  /* 0049e011 LEA EDI,dword ptr [ECX + 0xc] */
    c->r[0] = c->r[7];  /* 0049e014 MOV EAX,EDI */
    {   /* 0049e016 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e018u; recomp_jump(c, 0x49e058u); return; }  /* 0049e018 JE 0x49e058 */
    c->eip = 0x49e018u; recomp_jump(c, 0x49e01au); return;
}
__attribute__((noinline)) void fn_0049e01a(X86 *RECOMP_CTX c) {
    {   /* 0049e01a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x49e01bu; recomp_jump(c, 0x49e020u); return;  /* 0049e01b JMP 0x49e020 */
}
__attribute__((noinline)) void fn_0049e020(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0049e020 MOV ESI,dword ptr [EAX] */
    {   /* 0049e022 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e024u; recomp_jump(c, 0x49e057u); return; }  /* 0049e024 JE 0x49e057 */
    c->eip = 0x49e024u; recomp_jump(c, 0x49e026u); return;
}
__attribute__((noinline)) void fn_0049e026(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0049e026 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0049e029 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e02bu; recomp_jump(c, 0x49e042u); return; }  /* 0049e02b JE 0x49e042 */
    c->eip = 0x49e02bu; recomp_jump(c, 0x49e02du); return;
}
__attribute__((noinline)) void fn_0049e02d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0049e02d MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0049e030 MOV dword ptr [EAX + 0x4],EDX */
    c->r[2] = rd32(c->r[1]);  /* 0049e033 MOV EDX,dword ptr [ECX] */
    {   /* 0049e035 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0049e036 MOV dword ptr [EAX],EDX */
    {   /* 0049e038 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e03du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49e038u; recomp_jump(c, 0x49e03du); return;
}
__attribute__((noinline)) void fn_0049e03d(X86 *RECOMP_CTX c) {
    {   /* 0049e03d ADD ESP,0x4 */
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
    c->eip = 0x49e040u; recomp_jump(c, 0x49e048u); return;  /* 0049e040 JMP 0x49e048 */
}
__attribute__((noinline)) void fn_0049e042(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0049e042 MOV dword ptr [EAX],0x0 */
    c->eip = 0x49e042u; recomp_jump(c, 0x49e048u); return;
}
__attribute__((noinline)) void fn_0049e048(X86 *RECOMP_CTX c) {
    {   /* 0049e048 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e049 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e04eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49e049u; recomp_jump(c, 0x49e04eu); return;
}
__attribute__((noinline)) void fn_0049e04e(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0049e04e MOV EAX,EDI */
    {   /* 0049e050 ADD ESP,0x4 */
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
    {   /* 0049e053 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49e055u; recomp_jump(c, 0x49e020u); return; }  /* 0049e055 JNE 0x49e020 */
    c->eip = 0x49e055u; recomp_jump(c, 0x49e057u); return;
}
__attribute__((noinline)) void fn_0049e057(X86 *RECOMP_CTX c) {
    {   /* 0049e057 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x49e057u; recomp_jump(c, 0x49e058u); return;
}
__attribute__((noinline)) void fn_0049e058(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0049e058 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0049e05b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49e05du; recomp_jump(c, 0x49e06bu); return; }  /* 0049e05d JNE 0x49e06b */
    c->eip = 0x49e05du; recomp_jump(c, 0x49e05fu); return;
}
__attribute__((noinline)) void fn_0049e05f(X86 *RECOMP_CTX c) {
    {   /* 0049e05f CMP dword ptr [EDI],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x49e062u; recomp_jump(c, 0x49e06bu); return; }  /* 0049e062 JNE 0x49e06b */
    c->eip = 0x49e062u; recomp_jump(c, 0x49e064u); return;
}
__attribute__((noinline)) void fn_0049e064(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0049e064 MOV EAX,0x1 */
    {   /* 0049e069 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049e06a RET */
}
__attribute__((noinline)) void fn_0049e06b(X86 *RECOMP_CTX c) {
    {   /* 0049e06b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049e06d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049e06e RET */
}
__attribute__((noinline)) void fn_0049e070(X86 *RECOMP_CTX c) {
    {   /* 0049e070 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e072 PUSH 0x978e5b */
        uint32_t v_ = 0x978e5bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0049e077 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049e07d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049e07e MOV dword ptr FS:[0x0],ESP */
    {   /* 0049e085 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e086 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e087 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049e089 MOV ESI,ECX */
    {   /* 0049e08b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e090u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49e08bu; recomp_jump(c, 0x49e090u); return;
}
__attribute__((noinline)) void fn_0049e090(X86 *RECOMP_CTX c) {
    {   /* 0049e090 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0049e093 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0049e097 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0049e099 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x49e0a1u; recomp_jump(c, 0x49e0bbu); return; }  /* 0049e0a1 JE 0x49e0bb */
    c->eip = 0x49e0a1u; recomp_jump(c, 0x49e0a3u); return;
}
__attribute__((noinline)) void fn_0049e0a3(X86 *RECOMP_CTX c) {
    {   /* 0049e0a3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0049e0a4 MOV ECX,EAX */
    {   /* 0049e0a6 CALL 0x49dcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e0abu);
        recomp_call(c, 0x49dcf0u);
    }
    c->eip = 0x49e0a6u; recomp_jump(c, 0x49e0abu); return;
}
__attribute__((noinline)) void fn_0049e0ab(X86 *RECOMP_CTX c) {
    {   /* 0049e0ab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0049e0ac MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049e0b0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049e0b7 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049e0ba RET */
}
__attribute__((noinline)) void fn_0049e0bb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0049e0bb MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0049e0bf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049e0c1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049e0c2 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049e0c9 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049e0cc RET */
}
__attribute__((noinline)) void fn_0049e0d0(X86 *RECOMP_CTX c) {
    {   /* 0049e0d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049e0d1 MOV ESI,ECX */
    {   /* 0049e0d3 CALL 0x49c270 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e0d8u);
        recomp_call(c, 0x49c270u);
    }
    c->eip = 0x49e0d3u; recomp_jump(c, 0x49e0d8u); return;
}
__attribute__((noinline)) void fn_0049e0d8(X86 *RECOMP_CTX c) {
    {   /* 0049e0d8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0x9fbf64u));  /* 0049e0da MOV dword ptr [ESI],0x9fbf64 */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0049e0e0 MOV dword ptr [ESI + 0xc],EAX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0049e0e3 MOV dword ptr [ESI + 0x10],EAX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0049e0e6 MOV dword ptr [ESI + 0x8],EAX */
    c->r[0] = c->r[6];  /* 0049e0e9 MOV EAX,ESI */
    {   /* 0049e0eb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049e0ec RET */
}
__attribute__((noinline)) void fn_0049e0f0(X86 *RECOMP_CTX c) {
    {   /* 0049e0f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049e0f1 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0x9fbf64u));  /* 0049e0f3 MOV dword ptr [ESI],0x9fbf64 */
    {   /* 0049e0f9 CALL 0x49e010 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e0feu);
        recomp_call(c, 0x49e010u);
    }
    c->eip = 0x49e0f9u; recomp_jump(c, 0x49e0feu); return;
}
__attribute__((noinline)) void fn_0049e0fe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0049e0fe MOV ECX,ESI */
    {   /* 0049e100 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x49e101u; recomp_jump(c, 0x49c2c0u); return;  /* 0049e101 JMP 0x49c2c0 */
}
__attribute__((noinline)) void fn_0049e110(X86 *RECOMP_CTX c) {
    {   /* 0049e110 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049e111 MOV ESI,ECX */
    {   /* 0049e113 CALL 0x49e0f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e118u);
        recomp_call(c, 0x49e0f0u);
    }
    c->eip = 0x49e113u; recomp_jump(c, 0x49e118u); return;
}
__attribute__((noinline)) void fn_0049e118(X86 *RECOMP_CTX c) {
    {   /* 0049e118 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e11du; recomp_jump(c, 0x49e128u); return; }  /* 0049e11d JE 0x49e128 */
    c->eip = 0x49e11du; recomp_jump(c, 0x49e11fu); return;
}
__attribute__((noinline)) void fn_0049e11f(X86 *RECOMP_CTX c) {
    {   /* 0049e11f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e120 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e125u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49e120u; recomp_jump(c, 0x49e125u); return;
}
__attribute__((noinline)) void fn_0049e125(X86 *RECOMP_CTX c) {
    {   /* 0049e125 ADD ESP,0x4 */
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
    c->eip = 0x49e125u; recomp_jump(c, 0x49e128u); return;
}
__attribute__((noinline)) void fn_0049e128(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0049e128 MOV EAX,ESI */
    {   /* 0049e12a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049e12b RET 0x4 */
}
__attribute__((noinline)) void fn_0049e130(X86 *RECOMP_CTX c) {
    {   /* 0049e130 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e132 PUSH 0x978e78 */
        uint32_t v_ = 0x978e78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0049e137 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049e13d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049e13e MOV dword ptr FS:[0x0],ESP */
    {   /* 0049e145 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e146 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049e147 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0049e149 MOV dword ptr [ESP + 0x4],ESI */
    {   /* 0049e14d CALL 0x49c270 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e152u);
        recomp_call(c, 0x49c270u);
    }
    c->eip = 0x49e14du; recomp_jump(c, 0x49e152u); return;
}
__attribute__((noinline)) void fn_0049e152(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x8u);  /* 0049e152 LEA ECX,dword ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0049e155 MOV dword ptr [ESP + 0x10],0x0 */
    wr32(c->r[6], (uint32_t)(0x9fbf94u));  /* 0049e15d MOV dword ptr [ESI],0x9fbf94 */
    {   /* 0049e163 CALL 0x4e4bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e168u);
        recomp_call(c, 0x4e4bd0u);
    }
    c->eip = 0x49e163u; recomp_jump(c, 0x49e168u); return;
}
__attribute__((noinline)) void fn_0049e168(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0049e168 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[6];  /* 0049e16c MOV EAX,ESI */
    {   /* 0049e16e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049e16f MOV dword ptr FS:[0x0],ECX */
    {   /* 0049e176 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049e179 RET */
}
__attribute__((noinline)) void fn_0049e180(X86 *RECOMP_CTX c) {
    {   /* 0049e180 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049e181 MOV ESI,ECX */
    {   /* 0049e183 CALL 0x49e1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e188u);
        recomp_call(c, 0x49e1a0u);
    }
    c->eip = 0x49e183u; recomp_jump(c, 0x49e188u); return;
}
__attribute__((noinline)) void fn_0049e188(X86 *RECOMP_CTX c) {
    {   /* 0049e188 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e18du; recomp_jump(c, 0x49e198u); return; }  /* 0049e18d JE 0x49e198 */
    c->eip = 0x49e18du; recomp_jump(c, 0x49e18fu); return;
}
__attribute__((noinline)) void fn_0049e18f(X86 *RECOMP_CTX c) {
    {   /* 0049e18f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e190 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e195u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49e190u; recomp_jump(c, 0x49e195u); return;
}
__attribute__((noinline)) void fn_0049e195(X86 *RECOMP_CTX c) {
    {   /* 0049e195 ADD ESP,0x4 */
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
    c->eip = 0x49e195u; recomp_jump(c, 0x49e198u); return;
}
__attribute__((noinline)) void fn_0049e198(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0049e198 MOV EAX,ESI */
    {   /* 0049e19a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049e19b RET 0x4 */
}
__attribute__((noinline)) void fn_0049e1a0(X86 *RECOMP_CTX c) {
    {   /* 0049e1a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e1a2 PUSH 0x978e78 */
        uint32_t v_ = 0x978e78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0049e1a7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049e1ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049e1ae MOV dword ptr FS:[0x0],ESP */
    {   /* 0049e1b5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e1b6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049e1b7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0049e1b9 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0x9fbf94u));  /* 0049e1bd MOV dword ptr [ESI],0x9fbf94 */
    c->r[1] = (c->r[6] + 0x8u);  /* 0049e1c3 LEA ECX,dword ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0049e1c6 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0049e1ce CALL 0x4e4c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e1d3u);
        recomp_call(c, 0x4e4c10u);
    }
    c->eip = 0x49e1ceu; recomp_jump(c, 0x49e1d3u); return;
}
__attribute__((noinline)) void fn_0049e1d3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0049e1d3 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0049e1d5 MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 0049e1dd CALL 0x49c2c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e1e2u);
        recomp_call(c, 0x49c2c0u);
    }
    c->eip = 0x49e1ddu; recomp_jump(c, 0x49e1e2u); return;
}
__attribute__((noinline)) void fn_0049e1e2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0049e1e2 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0049e1e6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049e1e7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049e1ee ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049e1f1 RET */
}
__attribute__((noinline)) void fn_0049e200(X86 *RECOMP_CTX c) {
    {   /* 0049e200 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e202 PUSH 0x978ea3 */
        uint32_t v_ = 0x978ea3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0049e207 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049e20d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049e20e MOV dword ptr FS:[0x0],ESP */
    {   /* 0049e215 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e216 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0049e217 MOV EBX,dword ptr [ESP + 0x18] */
    {   /* 0049e21b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e21c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049e21d MOV ESI,ECX */
    {   /* 0049e21f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0049e220 MOV dword ptr [ESP + 0x10],ESI */
    {   /* 0049e224 CALL 0x49c290 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e229u);
        recomp_call(c, 0x49c290u);
    }
    c->eip = 0x49e224u; recomp_jump(c, 0x49e229u); return;
}
__attribute__((noinline)) void fn_0049e229(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x8u);  /* 0049e229 LEA EDI,dword ptr [ESI + 0x8] */
    c->r[1] = c->r[7];  /* 0049e22c MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0049e22e MOV dword ptr [ESP + 0x18],0x0 */
    wr32(c->r[6], (uint32_t)(0x9fbf94u));  /* 0049e236 MOV dword ptr [ESI],0x9fbf94 */
    {   /* 0049e23c CALL 0x4e4bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e241u);
        recomp_call(c, 0x4e4bd0u);
    }
    c->eip = 0x49e23cu; recomp_jump(c, 0x49e241u); return;
}
__attribute__((noinline)) void fn_0049e241(X86 *RECOMP_CTX c) {
    {   /* 0049e241 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e243 ADD EBX,0x8 */
        uint32_t a_ = c->r[3], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049e246 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049e247 MOV ECX,EDI */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x1u));  /* 0049e249 MOV byte ptr [ESP + 0x20],0x1 */
    {   /* 0049e24e CALL 0x4e4c40 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e253u);
        recomp_call(c, 0x4e4c40u);
    }
    c->eip = 0x49e24eu; recomp_jump(c, 0x49e253u); return;
}
__attribute__((noinline)) void fn_0049e253(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0049e253 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0049e257 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0049e258 MOV EAX,ESI */
    {   /* 0049e25a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049e25b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049e25c MOV dword ptr FS:[0x0],ECX */
    {   /* 0049e263 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049e266 RET 0x4 */
}
__attribute__((noinline)) void fn_0049e270(X86 *RECOMP_CTX c) {
    {   /* 0049e270 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049e271 MOV ESI,ECX */
    {   /* 0049e273 CALL 0x49c2d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e278u);
        recomp_call(c, 0x49c2d0u);
    }
    c->eip = 0x49e273u; recomp_jump(c, 0x49e278u); return;
}
__attribute__((noinline)) void fn_0049e278(X86 *RECOMP_CTX c) {
    {   /* 0049e278 PUSH 0x54574452 */
        uint32_t v_ = 0x54574452u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 0049e27d LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0049e280 CALL 0x4e4a40 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e285u);
        recomp_call(c, 0x4e4a40u);
    }
    c->eip = 0x49e280u; recomp_jump(c, 0x49e285u); return;
}
__attribute__((noinline)) void fn_0049e285(X86 *RECOMP_CTX c) {
    {   /* 0049e285 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049e286 RET */
}
__attribute__((noinline)) void fn_0049e290(X86 *RECOMP_CTX c) {
    {   /* 0049e290 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e292 PUSH 0x978ebb */
        uint32_t v_ = 0x978ebbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0049e297 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049e29d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049e29e MOV dword ptr FS:[0x0],ESP */
    {   /* 0049e2a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e2a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e2a7 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049e2a9 MOV ESI,ECX */
    {   /* 0049e2ab CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e2b0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49e2abu; recomp_jump(c, 0x49e2b0u); return;
}
__attribute__((noinline)) void fn_0049e2b0(X86 *RECOMP_CTX c) {
    {   /* 0049e2b0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0049e2b3 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0049e2b7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0049e2b9 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x49e2c1u; recomp_jump(c, 0x49e2dbu); return; }  /* 0049e2c1 JE 0x49e2db */
    c->eip = 0x49e2c1u; recomp_jump(c, 0x49e2c3u); return;
}
__attribute__((noinline)) void fn_0049e2c3(X86 *RECOMP_CTX c) {
    {   /* 0049e2c3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0049e2c4 MOV ECX,EAX */
    {   /* 0049e2c6 CALL 0x49e200 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e2cbu);
        recomp_call(c, 0x49e200u);
    }
    c->eip = 0x49e2c6u; recomp_jump(c, 0x49e2cbu); return;
}
__attribute__((noinline)) void fn_0049e2cb(X86 *RECOMP_CTX c) {
    {   /* 0049e2cb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0049e2cc MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049e2d0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049e2d7 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049e2da RET */
}
__attribute__((noinline)) void fn_0049e2db(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0049e2db MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0049e2df XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049e2e1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049e2e2 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049e2e9 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049e2ec RET */
}
__attribute__((noinline)) void fn_0049e2f0(X86 *RECOMP_CTX c) {
    {   /* 0049e2f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e2f1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0049e2f2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0049e2f6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0049e2f8 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x49e2fau; recomp_jump(c, 0x49e401u); return; }  /* 0049e2fa JE 0x49e401 */
    c->eip = 0x49e2fau; recomp_jump(c, 0x49e300u); return;
}
__attribute__((noinline)) void fn_0049e300(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0049e300 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0049e302 MOV ECX,EDI */
    {   /* 0049e304 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49e307u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e304u; recomp_jump(c, 0x49e307u); return;
}
__attribute__((noinline)) void fn_0049e307(X86 *RECOMP_CTX c) {
    {   /* 0049e307 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x49e30au; recomp_jump(c, 0x49e401u); return; }  /* 0049e30a JNE 0x49e401 */
    c->eip = 0x49e30au; recomp_jump(c, 0x49e310u); return;
}
__attribute__((noinline)) void fn_0049e310(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0049e310 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0049e314 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e316u; recomp_jump(c, 0x49e401u); return; }  /* 0049e316 JE 0x49e401 */
    c->eip = 0x49e316u; recomp_jump(c, 0x49e31cu); return;
}
__attribute__((noinline)) void fn_0049e31c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x5u))) & 0xffu);  /* 0049e31c MOV AL,byte ptr [ESI + 0x5] */
    {   /* 0049e31f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e321u; recomp_jump(c, 0x49e32bu); return; }  /* 0049e321 JE 0x49e32b */
    c->eip = 0x49e321u; recomp_jump(c, 0x49e323u); return;
}
__attribute__((noinline)) void fn_0049e323(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x4u))) & 0xffu);  /* 0049e323 MOV CL,byte ptr [EDI + 0x4] */
    wr8((c->r[6] + 0x4u), (uint8_t)((uint8_t)c->r[1]));  /* 0049e326 MOV byte ptr [ESI + 0x4],CL */
    c->eip = 0x49e329u; recomp_jump(c, 0x49e357u); return;  /* 0049e329 JMP 0x49e357 */
}
__attribute__((noinline)) void fn_0049e32b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x5u))) & 0xffu);  /* 0049e32b MOV AL,byte ptr [EDI + 0x5] */
    {   /* 0049e32e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49e330u; recomp_jump(c, 0x49e401u); return; }  /* 0049e330 JNE 0x49e401 */
    c->eip = 0x49e330u; recomp_jump(c, 0x49e336u); return;
}
__attribute__((noinline)) void fn_0049e336(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x4u))) & 0xffu);  /* 0049e336 MOV AL,byte ptr [ESI + 0x4] */
    {   /* 0049e339 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x4u))) & 0xffu);  /* 0049e33b MOV AL,byte ptr [EDI + 0x4] */
    if (c->eflags_zf) { c->eip = 0x49e33eu; recomp_jump(c, 0x49e377u); return; }  /* 0049e33e JE 0x49e377 */
    c->eip = 0x49e33eu; recomp_jump(c, 0x49e340u); return;
}
__attribute__((noinline)) void fn_0049e340(X86 *RECOMP_CTX c) {
    {   /* 0049e340 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e342u; recomp_jump(c, 0x49e401u); return; }  /* 0049e342 JE 0x49e401 */
    c->eip = 0x49e342u; recomp_jump(c, 0x49e348u); return;
}
__attribute__((noinline)) void fn_0049e348(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x6u))) & 0xffu);  /* 0049e348 MOV CL,byte ptr [EDI + 0x6] */
    {   /* 0049e34b CMP CL,byte ptr [ESI + 0x6] */
        uint32_t a_ = (uint8_t)c->r[1], b_ = rd8((c->r[6] + 0x6u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x49e34eu; recomp_jump(c, 0x49e401u); return; }  /* 0049e34e JBE 0x49e401 */
    c->eip = 0x49e34eu; recomp_jump(c, 0x49e354u); return;
}
__attribute__((noinline)) void fn_0049e354(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x4u), (uint8_t)((uint8_t)c->r[0]));  /* 0049e354 MOV byte ptr [ESI + 0x4],AL */
    c->eip = 0x49e354u; recomp_jump(c, 0x49e357u); return;
}
__attribute__((noinline)) void fn_0049e357(X86 *RECOMP_CTX c) {
    {   /* 0049e357 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[7] + 0x6u))) & 0xffu);  /* 0049e359 MOV DL,byte ptr [EDI + 0x6] */
    {   /* 0049e35c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x49e35cu; recomp_jump(c, 0x49e35du); return;
}
__attribute__((noinline)) void fn_0049e35d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0049e35d MOV ECX,ESI */
    {   /* 0049e35f CALL 0x49c310 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e364u);
        recomp_call(c, 0x49c310u);
    }
    c->eip = 0x49e35fu; recomp_jump(c, 0x49e364u); return;
}
__attribute__((noinline)) void fn_0049e364(X86 *RECOMP_CTX c) {
    {   /* 0049e364 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e366 ADD EDI,0x8 */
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
    {   /* 0049e369 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 0049e36a LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0049e36d CALL 0x4e4c40 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e372u);
        recomp_call(c, 0x4e4c40u);
    }
    c->eip = 0x49e36du; recomp_jump(c, 0x49e372u); return;
}
__attribute__((noinline)) void fn_0049e372(X86 *RECOMP_CTX c) {
    {   /* 0049e372 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049e373 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049e374 RET 0x8 */
}
__attribute__((noinline)) void fn_0049e377(X86 *RECOMP_CTX c) {
    {   /* 0049e377 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e379u; recomp_jump(c, 0x49e386u); return; }  /* 0049e379 JE 0x49e386 */
    c->eip = 0x49e379u; recomp_jump(c, 0x49e37bu); return;
}
__attribute__((noinline)) void fn_0049e37b(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x4u), (uint8_t)((uint8_t)c->r[0]));  /* 0049e37b MOV byte ptr [ESI + 0x4],AL */
    {   /* 0049e37e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x6u))) & 0xffu);  /* 0049e380 MOV AL,byte ptr [EDI + 0x6] */
    {   /* 0049e383 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x49e384u; recomp_jump(c, 0x49e35du); return;  /* 0049e384 JMP 0x49e35d */
}
__attribute__((noinline)) void fn_0049e386(X86 *RECOMP_CTX c) {
    {   /* 0049e386 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e387 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x8u);  /* 0049e389 LEA ECX,dword ptr [EDI + 0x8] */
    {   /* 0049e38c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 0049e38d LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0049e390 CALL 0x4e4c40 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e395u);
        recomp_call(c, 0x4e4c40u);
    }
    c->eip = 0x49e390u; recomp_jump(c, 0x49e395u); return;
}
__attribute__((noinline)) void fn_0049e395(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x6u))) & 0xffu);  /* 0049e395 MOV CL,byte ptr [EDI + 0x6] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x6u))) & 0xffu);  /* 0049e398 MOV AL,byte ptr [ESI + 0x6] */
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 0049e39b MOVZX EDX,AL */
    c->r[7] = 0x64u;  /* 0049e39e MOV EDI,0x64 */
    {   /* 0049e3a3 SUB EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    c->r[2] = (uint32_t)((uint8_t)c->r[1]);  /* 0049e3a5 MOVZX EDX,CL */
    c->r[7] = imul2_32_f(c, c->r[7], c->r[2]);  /* 0049e3a8 IMUL EDI,EDX */
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 0049e3ab MOVZX EDX,AL */
    c->r[3] = (uint32_t)((uint8_t)c->r[0]);  /* 0049e3ae MOVZX EBX,AL */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[3]);  /* 0049e3b1 IMUL EDX,EBX */
    {   /* 0049e3b4 ADD EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0049e3b6 MOV dword ptr [ESP + 0x10],EDI */
    c->r[2] = (uint32_t)((uint8_t)c->r[1]);  /* 0049e3ba MOVZX EDX,CL */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0049e3bd FILD dword ptr [ESP + 0x10] */
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0049e3c1 MOVZX EAX,AL */
    c->r[7] = 0x64u;  /* 0049e3c4 MOV EDI,0x64 */
    {   /* 0049e3c9 SUB EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    c->r[7] = imul2_32_f(c, c->r[7], c->r[0]);  /* 0049e3cb IMUL EDI,EAX */
    c->r[2] = (uint32_t)((uint8_t)c->r[1]);  /* 0049e3ce MOVZX EDX,CL */
    c->r[0] = (uint32_t)((uint8_t)c->r[1]);  /* 0049e3d1 MOVZX EAX,CL */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[0]);  /* 0049e3d4 IMUL EDX,EAX */
    {   /* 0049e3d7 ADD EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0049e3d9 MOV dword ptr [ESP + 0x10],EDI */
    {   /* 0049e3dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e3de FIADD dword ptr [ESP + 0x14] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0049e3e2 FMUL float ptr [0x9fbe98] */
        double v_ = (double)rdf32(0x9fbe98u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0049e3e8 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0049e3eb CALL 0x47d2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e3f0u);
        recomp_call(c, 0x47d2a0u);
    }
    c->eip = 0x49e3ebu; recomp_jump(c, 0x49e3f0u); return;
}
__attribute__((noinline)) void fn_0049e3f0(X86 *RECOMP_CTX c) {
    {   /* 0049e3f0 ADD ESP,0x4 */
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
    {   /* 0049e3f3 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e3f8u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x49e3f3u; recomp_jump(c, 0x49e3f8u); return;
}
__attribute__((noinline)) void fn_0049e3f8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0049e3f8 MOV ECX,ESI */
    {   /* 0049e3fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e3fb CALL 0x49c310 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e400u);
        recomp_call(c, 0x49c310u);
    }
    c->eip = 0x49e3fbu; recomp_jump(c, 0x49e400u); return;
}
__attribute__((noinline)) void fn_0049e400(X86 *RECOMP_CTX c) {
    {   /* 0049e400 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x49e400u; recomp_jump(c, 0x49e401u); return;
}
__attribute__((noinline)) void fn_0049e401(X86 *RECOMP_CTX c) {
    {   /* 0049e401 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049e402 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049e403 RET 0x8 */
}
__attribute__((noinline)) void fn_0049e410(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0049e410 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0049e414 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(0xad8fa0u)) & 0xffu);  /* 0049e415 MOV BL,byte ptr [0xad8fa0] */
    {   /* 0049e41b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xad8f08u);  /* 0049e41c MOV ESI,dword ptr [0xad8f08] */
    {   /* 0049e422 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0049e423 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0049e427 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e428 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e429 ADD ECX,0x8 */
        uint32_t a_ = c->r[1], b_ = 0x8u;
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
    {   /* 0049e42c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(0xad8fa0u, (uint8_t)(0x1u));  /* 0049e42d MOV byte ptr [0xad8fa0],0x1 */
    {   /* 0049e434 CALL 0x4e4d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e439u);
        recomp_call(c, 0x4e4d90u);
    }
    c->eip = 0x49e434u; recomp_jump(c, 0x49e439u); return;
}
__attribute__((noinline)) void fn_0049e439(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad8f08u);  /* 0049e439 MOV EAX,dword ptr [0xad8f08] */
    {   /* 0049e43e ADD ESP,0xc */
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
    {   /* 0049e441 CMP EAX,ESI */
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
    wr8(0xad8fa0u, (uint8_t)((uint8_t)c->r[3]));  /* 0049e443 MOV byte ptr [0xad8fa0],BL */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x49e449u; recomp_jump(c, 0x49e467u); return; }  /* 0049e449 JLE 0x49e467 */
    c->eip = 0x49e449u; recomp_jump(c, 0x49e44bu); return;
}
__attribute__((noinline)) void fn_0049e44b(X86 *RECOMP_CTX c) {
    {   /* 0049e44b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e44du; recomp_jump(c, 0x49e467u); return; }  /* 0049e44d JE 0x49e467 */
    c->eip = 0x49e44du; recomp_jump(c, 0x49e44fu); return;
}
__attribute__((noinline)) void fn_0049e44f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0049e44f MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0049e451 MOV ECX,EDI */
    {   /* 0049e453 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x49e459u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e453u; recomp_jump(c, 0x49e459u); return;
}
__attribute__((noinline)) void fn_0049e459(X86 *RECOMP_CTX c) {
    {   /* 0049e459 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e45a PUSH 0x9fbfb8 */
        uint32_t v_ = 0x9fbfb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e45f CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e464u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x49e45fu; recomp_jump(c, 0x49e464u); return;
}
__attribute__((noinline)) void fn_0049e464(X86 *RECOMP_CTX c) {
    {   /* 0049e464 ADD ESP,0x8 */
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
    c->eip = 0x49e464u; recomp_jump(c, 0x49e467u); return;
}
__attribute__((noinline)) void fn_0049e467(X86 *RECOMP_CTX c) {
    {   /* 0049e467 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049e468 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049e469 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049e46a RET 0x8 */
}
__attribute__((noinline)) void fn_0049e470(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0049e470 MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 0049e473 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49e475u; recomp_jump(c, 0x49e48du); return; }  /* 0049e475 JNE 0x49e48d */
    c->eip = 0x49e475u; recomp_jump(c, 0x49e477u); return;
}
__attribute__((noinline)) void fn_0049e477(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0049e477 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0049e47a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49e47cu; recomp_jump(c, 0x49e48du); return; }  /* 0049e47c JNE 0x49e48d */
    c->eip = 0x49e47cu; recomp_jump(c, 0x49e47eu); return;
}
__attribute__((noinline)) void fn_0049e47e(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0049e47e MOV EAX,0x1 */
    {   /* 0049e483 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049e485 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0049e487 SETE CL */
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[1]) & 0xffu);  /* 0049e48a MOV AL,CL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049e48c RET */
}
__attribute__((noinline)) void fn_0049e48d(X86 *RECOMP_CTX c) {
    {   /* 0049e48d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049e48f XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049e491 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0049e493 SETE CL */
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[1]) & 0xffu);  /* 0049e496 MOV AL,CL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049e498 RET */
}
__attribute__((noinline)) void fn_0049e4a0(X86 *RECOMP_CTX c) {
    {   /* 0049e4a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e4a1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0049e4a2 MOV EBX,ECX */
    {   /* 0049e4a4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[3], (uint32_t)(0x9fc17cu));  /* 0049e4a5 MOV dword ptr [EBX],0x9fc17c */
    c->r[0] = rd32(0xad76b4u);  /* 0049e4ab MOV EAX,dword ptr [0xad76b4] */
    {   /* 0049e4b0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049e4b2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e4b3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x49e4b4u; recomp_jump(c, 0x49e526u); return; }  /* 0049e4b4 JE 0x49e526 */
    c->eip = 0x49e4b4u; recomp_jump(c, 0x49e4b6u); return;
}
__attribute__((noinline)) void fn_0049e4b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xcd4u));  /* 0049e4b6 MOV ECX,dword ptr [EAX + 0xcd4] */
    {   /* 0049e4bc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e4beu; recomp_jump(c, 0x49e526u); return; }  /* 0049e4be JE 0x49e526 */
    c->eip = 0x49e4beu; recomp_jump(c, 0x49e4c0u); return;
}
__attribute__((noinline)) void fn_0049e4c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0049e4c0 MOV EAX,dword ptr [ECX] */
    {   /* 0049e4c2 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x49e4c4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e4c2u; recomp_jump(c, 0x49e4c4u); return;
}
__attribute__((noinline)) void fn_0049e4c4(X86 *RECOMP_CTX c) {
    {   /* 0049e4c4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e4c6u; recomp_jump(c, 0x49e526u); return; }  /* 0049e4c6 JE 0x49e526 */
    c->eip = 0x49e4c6u; recomp_jump(c, 0x49e4c8u); return;
}
__attribute__((noinline)) void fn_0049e4c8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 0049e4c8 MOV ECX,dword ptr [0xad76b4] */
    c->r[1] = rd32((c->r[1] + 0xcd4u));  /* 0049e4ce MOV ECX,dword ptr [ECX + 0xcd4] */
    c->r[2] = rd32(c->r[1]);  /* 0049e4d4 MOV EDX,dword ptr [ECX] */
    {   /* 0049e4d6 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x49e4d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e4d6u; recomp_jump(c, 0x49e4d8u); return;
}
__attribute__((noinline)) void fn_0049e4d8(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0049e4d8 MOV EBP,dword ptr [ESP + 0x18] */
    c->r[1] = rd32(c->r[5]);  /* 0049e4dc MOV ECX,dword ptr [EBP] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0049e4df MOV dword ptr [ESP + 0x10],ECX */
    {   /* 0049e4e3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0049e4e5 MOV ECX,EAX */
    {   /* 0049e4e7 CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e4ecu);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x49e4e7u; recomp_jump(c, 0x49e4ecu); return;
}
__attribute__((noinline)) void fn_0049e4ec(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0049e4ec MOV ESI,EAX */
    c->r[2] = (c->r[4] + 0x10u);  /* 0049e4ee LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0049e4f2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e4f3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e4f4 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e4f9u);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x49e4f4u; recomp_jump(c, 0x49e4f9u); return;
}
__attribute__((noinline)) void fn_0049e4f9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0049e4f9 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0049e4fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e4fe CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e503u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x49e4feu; recomp_jump(c, 0x49e503u); return;
}
__attribute__((noinline)) void fn_0049e503(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 0049e503 MOV ECX,dword ptr [EBP + 0x4] */
    c->r[2] = (c->r[4] + 0x1cu);  /* 0049e506 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0049e50a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e50b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0049e50c MOV EDI,EAX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 0049e50e MOV dword ptr [ESP + 0x24],ECX */
    {   /* 0049e512 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e517u);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x49e512u; recomp_jump(c, 0x49e517u); return;
}
__attribute__((noinline)) void fn_0049e517(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0049e517 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0049e51b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e51c CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e521u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x49e51cu; recomp_jump(c, 0x49e521u); return;
}
__attribute__((noinline)) void fn_0049e521(X86 *RECOMP_CTX c) {
    {   /* 0049e521 ADD ESP,0x18 */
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
    c->eip = 0x49e524u; recomp_jump(c, 0x49e540u); return;  /* 0049e524 JMP 0x49e540 */
}
__attribute__((noinline)) void fn_0049e526(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0049e526 MOV ESI,dword ptr [ESP + 0x18] */
    c->r[1] = rd32(c->r[6]);  /* 0049e52a MOV ECX,dword ptr [ESI] */
    {   /* 0049e52c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e52d CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e532u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x49e52du; recomp_jump(c, 0x49e532u); return;
}
__attribute__((noinline)) void fn_0049e532(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0049e532 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 0049e535 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0049e536 MOV EDI,EAX */
    {   /* 0049e538 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e53du);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x49e538u; recomp_jump(c, 0x49e53du); return;
}
__attribute__((noinline)) void fn_0049e53d(X86 *RECOMP_CTX c) {
    {   /* 0049e53d ADD ESP,0x8 */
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
    c->eip = 0x49e53du; recomp_jump(c, 0x49e540u); return;
}
__attribute__((noinline)) void fn_0049e540(X86 *RECOMP_CTX c) {
    {   /* 0049e540 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = c->r[0];  /* 0049e542 MOV EBP,EAX */
    wr32((c->r[3] + 0x4u), (uint32_t)(0x0u));  /* 0049e544 MOV dword ptr [EBX + 0x4],0x0 */
    if (c->eflags_zf) { c->eip = 0x49e54bu; recomp_jump(c, 0x49e5deu); return; }  /* 0049e54b JE 0x49e5de */
    c->eip = 0x49e54bu; recomp_jump(c, 0x49e551u); return;
}
__attribute__((noinline)) void fn_0049e551(X86 *RECOMP_CTX c) {
    {   /* 0049e551 CMP byte ptr [EDI + 0x4],0x1d */
        uint32_t ad_ = (c->r[7] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x1du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49e555u; recomp_jump(c, 0x49e55fu); return; }  /* 0049e555 JNE 0x49e55f */
    c->eip = 0x49e555u; recomp_jump(c, 0x49e557u); return;
}
__attribute__((noinline)) void fn_0049e557(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[7]));  /* 0049e557 MOV dword ptr [EBX + 0x4],EDI */
    c->eip = 0x49e55au; recomp_jump(c, 0x49e68fu); return;  /* 0049e55a JMP 0x49e68f */
}
__attribute__((noinline)) void fn_0049e55f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad76b4u);  /* 0049e55f MOV EAX,dword ptr [0xad76b4] */
    c->r[1] = rd32((c->r[0] + 0xcd4u));  /* 0049e564 MOV ECX,dword ptr [EAX + 0xcd4] */
    c->r[2] = rd32(c->r[1]);  /* 0049e56a MOV EDX,dword ptr [ECX] */
    {   /* 0049e56c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x49e56eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e56cu; recomp_jump(c, 0x49e56eu); return;
}
__attribute__((noinline)) void fn_0049e56e(X86 *RECOMP_CTX c) {
    {   /* 0049e56e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e570u; recomp_jump(c, 0x49e5d4u); return; }  /* 0049e570 JE 0x49e5d4 */
    c->eip = 0x49e570u; recomp_jump(c, 0x49e572u); return;
}
__attribute__((noinline)) void fn_0049e572(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad76b4u);  /* 0049e572 MOV EAX,dword ptr [0xad76b4] */
    c->r[1] = rd32((c->r[0] + 0xcd4u));  /* 0049e577 MOV ECX,dword ptr [EAX + 0xcd4] */
    c->r[2] = rd32(c->r[1]);  /* 0049e57d MOV EDX,dword ptr [ECX] */
    {   /* 0049e57f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x49e581u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e57fu; recomp_jump(c, 0x49e581u); return;
}
__attribute__((noinline)) void fn_0049e581(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0049e581 MOV ECX,EAX */
    {   /* 0049e583 CALL 0x404640 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e588u);
        recomp_call(c, 0x404640u);
    }
    c->eip = 0x49e583u; recomp_jump(c, 0x49e588u); return;
}
__attribute__((noinline)) void fn_0049e588(X86 *RECOMP_CTX c) {
    {   /* 0049e588 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e58au; recomp_jump(c, 0x49e5a9u); return; }  /* 0049e58a JE 0x49e5a9 */
    c->eip = 0x49e58au; recomp_jump(c, 0x49e58cu); return;
}
__attribute__((noinline)) void fn_0049e58c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad76b4u);  /* 0049e58c MOV EAX,dword ptr [0xad76b4] */
    c->r[1] = rd32((c->r[0] + 0xcd4u));  /* 0049e591 MOV ECX,dword ptr [EAX + 0xcd4] */
    c->r[2] = rd32(c->r[1]);  /* 0049e597 MOV EDX,dword ptr [ECX] */
    {   /* 0049e599 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x49e59bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e599u; recomp_jump(c, 0x49e59bu); return;
}
__attribute__((noinline)) void fn_0049e59b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0049e59b MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0049e59d MOV ECX,EAX */
    {   /* 0049e59f CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x49e5a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e59fu; recomp_jump(c, 0x49e5a5u); return;
}
__attribute__((noinline)) void fn_0049e5a5(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0049e5a5 MOV ESI,EAX */
    c->eip = 0x49e5a7u; recomp_jump(c, 0x49e5aeu); return;  /* 0049e5a7 JMP 0x49e5ae */
}
__attribute__((noinline)) void fn_0049e5a9(X86 *RECOMP_CTX c) {
    c->r[6] = 0x9eb416u;  /* 0049e5a9 MOV ESI,0x9eb416 */
    c->eip = 0x49e5a9u; recomp_jump(c, 0x49e5aeu); return;
}
__attribute__((noinline)) void fn_0049e5ae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad76b4u);  /* 0049e5ae MOV EAX,dword ptr [0xad76b4] */
    c->r[1] = rd32((c->r[0] + 0xcd4u));  /* 0049e5b3 MOV ECX,dword ptr [EAX + 0xcd4] */
    c->r[2] = rd32(c->r[1]);  /* 0049e5b9 MOV EDX,dword ptr [ECX] */
    {   /* 0049e5bb CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x49e5bdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e5bbu; recomp_jump(c, 0x49e5bdu); return;
}
__attribute__((noinline)) void fn_0049e5bd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0049e5bd MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 0049e5c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e5c1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e5c2 PUSH 0x9fc128 */
        uint32_t v_ = 0x9fc128u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e5c7 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e5ccu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x49e5c7u; recomp_jump(c, 0x49e5ccu); return;
}
__attribute__((noinline)) void fn_0049e5cc(X86 *RECOMP_CTX c) {
    {   /* 0049e5cc ADD ESP,0xc */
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
    c->eip = 0x49e5cfu; recomp_jump(c, 0x49e68fu); return;  /* 0049e5cf JMP 0x49e68f */
}
__attribute__((noinline)) void fn_0049e5d4(X86 *RECOMP_CTX c) {
    {   /* 0049e5d4 PUSH 0x9fc0e4 */
        uint32_t v_ = 0x9fc0e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x49e5d9u; recomp_jump(c, 0x49e687u); return;  /* 0049e5d9 JMP 0x49e687 */
}
__attribute__((noinline)) void fn_0049e5de(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 0049e5de MOV ECX,dword ptr [0xad76b4] */
    c->r[1] = rd32((c->r[1] + 0xcd4u));  /* 0049e5e4 MOV ECX,dword ptr [ECX + 0xcd4] */
    c->r[2] = rd32(c->r[1]);  /* 0049e5ea MOV EDX,dword ptr [ECX] */
    {   /* 0049e5ec CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x49e5eeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e5ecu; recomp_jump(c, 0x49e5eeu); return;
}
__attribute__((noinline)) void fn_0049e5ee(X86 *RECOMP_CTX c) {
    {   /* 0049e5ee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e5f0u; recomp_jump(c, 0x49e682u); return; }  /* 0049e5f0 JE 0x49e682 */
    c->eip = 0x49e5f0u; recomp_jump(c, 0x49e5f6u); return;
}
__attribute__((noinline)) void fn_0049e5f6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad76b4u);  /* 0049e5f6 MOV EAX,dword ptr [0xad76b4] */
    c->r[1] = rd32((c->r[0] + 0xcd4u));  /* 0049e5fb MOV ECX,dword ptr [EAX + 0xcd4] */
    c->r[2] = rd32(c->r[1]);  /* 0049e601 MOV EDX,dword ptr [ECX] */
    {   /* 0049e603 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x49e605u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e603u; recomp_jump(c, 0x49e605u); return;
}
__attribute__((noinline)) void fn_0049e605(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xad53fcu)) & 0xffu);  /* 0049e605 MOV CL,byte ptr [0xad53fc] */
    {   /* 0049e60b TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49e60du; recomp_jump(c, 0x49e65au); return; }  /* 0049e60d JNE 0x49e65a */
    c->eip = 0x49e60du; recomp_jump(c, 0x49e60fu); return;
}
__attribute__((noinline)) void fn_0049e60f(X86 *RECOMP_CTX c) {
    wr8(0xad53fcu, (uint8_t)(0x1u));  /* 0049e60f MOV byte ptr [0xad53fc],0x1 */
    c->r[2] = rd32(c->r[0]);  /* 0049e616 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0049e618 MOV ECX,EAX */
    {   /* 0049e61a CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x49e620u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e61au; recomp_jump(c, 0x49e620u); return;
}
__attribute__((noinline)) void fn_0049e620(X86 *RECOMP_CTX c) {
    {   /* 0049e620 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(0xad53fcu, (uint8_t)(0x0u));  /* 0049e622 MOV byte ptr [0xad53fc],0x0 */
    if (c->eflags_zf) { c->eip = 0x49e629u; recomp_jump(c, 0x49e65au); return; }  /* 0049e629 JE 0x49e65a */
    c->eip = 0x49e629u; recomp_jump(c, 0x49e62bu); return;
}
__attribute__((noinline)) void fn_0049e62b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x1u);  /* 0049e62b LEA EDX,dword ptr [EAX + 0x1] */
    c->r[7] = c->r[7];  /* 0049e62e MOV EDI,EDI */
    c->eip = 0x49e62eu; recomp_jump(c, 0x49e630u); return;
}
__attribute__((noinline)) void fn_0049e630(X86 *RECOMP_CTX c) {
L_0049e630: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0049e630 MOV CL,byte ptr [EAX] */
    {   /* 0049e632 INC EAX */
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
    {   /* 0049e633 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0049e630u); }  /* 0049e635 JNE 0x49e630 */
    c->eip = 0x49e635u; recomp_jump(c, 0x49e637u); return;
}
__attribute__((noinline)) void fn_0049e637(X86 *RECOMP_CTX c) {
    {   /* 0049e637 SUB EAX,EDX */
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
    {   /* 0049e639 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e63bu; recomp_jump(c, 0x49e65au); return; }  /* 0049e63b JE 0x49e65a */
    c->eip = 0x49e63bu; recomp_jump(c, 0x49e63du); return;
}
__attribute__((noinline)) void fn_0049e63d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad76b4u);  /* 0049e63d MOV EAX,dword ptr [0xad76b4] */
    c->r[1] = rd32((c->r[0] + 0xcd4u));  /* 0049e642 MOV ECX,dword ptr [EAX + 0xcd4] */
    c->r[2] = rd32(c->r[1]);  /* 0049e648 MOV EDX,dword ptr [ECX] */
    {   /* 0049e64a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x49e64cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e64au; recomp_jump(c, 0x49e64cu); return;
}
__attribute__((noinline)) void fn_0049e64c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0049e64c MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0049e64e MOV ECX,EAX */
    {   /* 0049e650 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x49e656u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e650u; recomp_jump(c, 0x49e656u); return;
}
__attribute__((noinline)) void fn_0049e656(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0049e656 MOV ESI,EAX */
    c->eip = 0x49e658u; recomp_jump(c, 0x49e65fu); return;  /* 0049e658 JMP 0x49e65f */
}
__attribute__((noinline)) void fn_0049e65a(X86 *RECOMP_CTX c) {
    c->r[6] = 0x9eb416u;  /* 0049e65a MOV ESI,0x9eb416 */
    c->eip = 0x49e65au; recomp_jump(c, 0x49e65fu); return;
}
__attribute__((noinline)) void fn_0049e65f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad76b4u);  /* 0049e65f MOV EAX,dword ptr [0xad76b4] */
    c->r[1] = rd32((c->r[0] + 0xcd4u));  /* 0049e664 MOV ECX,dword ptr [EAX + 0xcd4] */
    c->r[2] = rd32(c->r[1]);  /* 0049e66a MOV EDX,dword ptr [ECX] */
    {   /* 0049e66c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x49e66eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e66cu; recomp_jump(c, 0x49e66eu); return;
}
__attribute__((noinline)) void fn_0049e66e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0049e66e MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 0049e671 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e672 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e673 PUSH 0x9fc098 */
        uint32_t v_ = 0x9fc098u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e678 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e67du);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x49e678u; recomp_jump(c, 0x49e67du); return;
}
__attribute__((noinline)) void fn_0049e67d(X86 *RECOMP_CTX c) {
    {   /* 0049e67d ADD ESP,0xc */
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
    c->eip = 0x49e680u; recomp_jump(c, 0x49e68fu); return;  /* 0049e680 JMP 0x49e68f */
}
__attribute__((noinline)) void fn_0049e682(X86 *RECOMP_CTX c) {
    {   /* 0049e682 PUSH 0x9fc060 */
        uint32_t v_ = 0x9fc060u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x49e682u; recomp_jump(c, 0x49e687u); return;
}
__attribute__((noinline)) void fn_0049e687(X86 *RECOMP_CTX c) {
    {   /* 0049e687 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e68cu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x49e687u; recomp_jump(c, 0x49e68cu); return;
}
__attribute__((noinline)) void fn_0049e68c(X86 *RECOMP_CTX c) {
    {   /* 0049e68c ADD ESP,0x4 */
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
    c->eip = 0x49e68cu; recomp_jump(c, 0x49e68fu); return;
}
__attribute__((noinline)) void fn_0049e68f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0049e68f MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0049e692 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x8u), (uint32_t)(0x0u));  /* 0049e694 MOV dword ptr [EBX + 0x8],0x0 */
    if (c->eflags_zf) { c->eip = 0x49e69bu; recomp_jump(c, 0x49e6c1u); return; }  /* 0049e69b JE 0x49e6c1 */
    c->eip = 0x49e69bu; recomp_jump(c, 0x49e69du); return;
}
__attribute__((noinline)) void fn_0049e69d(X86 *RECOMP_CTX c) {
    {   /* 0049e69d TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e69fu; recomp_jump(c, 0x49e6c1u); return; }  /* 0049e69f JE 0x49e6c1 */
    c->eip = 0x49e69fu; recomp_jump(c, 0x49e6a1u); return;
}
__attribute__((noinline)) void fn_0049e6a1(X86 *RECOMP_CTX c) {
    {   /* 0049e6a1 CMP byte ptr [EBP + 0x4],0xe */
        uint32_t ad_ = (c->r[5] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0xeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49e6a5u; recomp_jump(c, 0x49e6b4u); return; }  /* 0049e6a5 JNE 0x49e6b4 */
    c->eip = 0x49e6a5u; recomp_jump(c, 0x49e6a7u); return;
}
__attribute__((noinline)) void fn_0049e6a7(X86 *RECOMP_CTX c) {
    {   /* 0049e6a7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049e6a8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[5]));  /* 0049e6a9 MOV dword ptr [EBX + 0x8],EBP */
    {   /* 0049e6ac POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[3];  /* 0049e6ad MOV EAX,EBX */
    {   /* 0049e6af POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049e6b0 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049e6b1 RET 0x4 */
}
__attribute__((noinline)) void fn_0049e6b4(X86 *RECOMP_CTX c) {
    {   /* 0049e6b4 PUSH 0x9fc010 */
        uint32_t v_ = 0x9fc010u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e6b9 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e6beu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x49e6b9u; recomp_jump(c, 0x49e6beu); return;
}
__attribute__((noinline)) void fn_0049e6be(X86 *RECOMP_CTX c) {
    {   /* 0049e6be ADD ESP,0x4 */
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
    c->eip = 0x49e6beu; recomp_jump(c, 0x49e6c1u); return;
}
__attribute__((noinline)) void fn_0049e6c1(X86 *RECOMP_CTX c) {
    {   /* 0049e6c1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049e6c2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049e6c3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[3];  /* 0049e6c4 MOV EAX,EBX */
    {   /* 0049e6c6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049e6c7 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049e6c8 RET 0x4 */
}
__attribute__((noinline)) void fn_0049e6d0(X86 *RECOMP_CTX c) {
    {   /* 0049e6d0 SUB ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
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
    {   /* 0049e6d3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e6d4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049e6d5 MOV ESI,ECX */
    {   /* 0049e6d7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0049e6d8 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0049e6dc CALL 0x55cd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e6e1u);
        recomp_call(c, 0x55cd30u);
    }
    c->eip = 0x49e6dcu; recomp_jump(c, 0x49e6e1u); return;
}
__attribute__((noinline)) void fn_0049e6e1(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 0049e6e1 MOV EBX,dword ptr [ESI + 0x4] */
    {   /* 0049e6e4 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e6e6u; recomp_jump(c, 0x49e7ecu); return; }  /* 0049e6e6 JE 0x49e7ec */
    c->eip = 0x49e6e6u; recomp_jump(c, 0x49e6ecu); return;
}
__attribute__((noinline)) void fn_0049e6ec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 0049e6ec MOV EAX,dword ptr [ESP + 0x48] */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0049e6f0 MOV ECX,dword ptr [ESP + 0x40] */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0049e6f4 MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 0049e6f8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e6fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e6fb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad76b4u);  /* 0049e6fc MOV ECX,dword ptr [0xad76b4] */
    {   /* 0049e702 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e703 CALL 0x445d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e708u);
        recomp_call(c, 0x445d80u);
    }
    c->eip = 0x49e703u; recomp_jump(c, 0x49e708u); return;
}
__attribute__((noinline)) void fn_0049e708(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0049e708 MOV EDI,EAX */
    {   /* 0049e70a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e70cu; recomp_jump(c, 0x49e7ecu); return; }  /* 0049e70c JE 0x49e7ec */
    c->eip = 0x49e70cu; recomp_jump(c, 0x49e712u); return;
}
__attribute__((noinline)) void fn_0049e712(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0049e712 MOV ECX,EDI */
    {   /* 0049e714 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e719u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x49e714u; recomp_jump(c, 0x49e719u); return;
}
__attribute__((noinline)) void fn_0049e719(X86 *RECOMP_CTX c) {
    {   /* 0049e719 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49e71bu; recomp_jump(c, 0x49e7ecu); return; }  /* 0049e71b JNE 0x49e7ec */
    c->eip = 0x49e71bu; recomp_jump(c, 0x49e721u); return;
}
__attribute__((noinline)) void fn_0049e721(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0049e721 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0049e723 MOV ECX,EBX */
    {   /* 0049e725 CALL dword ptr [EAX + 0x120] */
        uint32_t t_ = rd32((c->r[0] + 0x120u));
        c->r[4] -= 4; wr32(c->r[4], 0x49e72bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e725u; recomp_jump(c, 0x49e72bu); return;
}
__attribute__((noinline)) void fn_0049e72b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0049e72b MOV EDX,dword ptr [ESP + 0x3c] */
    c->r[1] = (uint32_t)((uint8_t)c->r[0]);  /* 0049e72f MOVZX ECX,AL */
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0049e732 MOV EAX,dword ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 0049e736 MOV dword ptr [ESP + 0x48],ECX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0049e73a MOV dword ptr [ESP + 0x18],EDX */
    c->r[2] = rd32(c->r[6]);  /* 0049e73e MOV EDX,dword ptr [ESI] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x48u)));  /* 0049e740 FILD dword ptr [ESP + 0x48] */
    c->r[1] = c->r[6];  /* 0049e744 MOV ECX,ESI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0049e746 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0049e74a FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0049e750 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0049e754 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49e757u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e754u; recomp_jump(c, 0x49e757u); return;
}
__attribute__((noinline)) void fn_0049e757(X86 *RECOMP_CTX c) {
    {   /* 0049e757 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e759u; recomp_jump(c, 0x49e781u); return; }  /* 0049e759 JE 0x49e781 */
    c->eip = 0x49e759u; recomp_jump(c, 0x49e75bu); return;
}
__attribute__((noinline)) void fn_0049e75b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x3cu);  /* 0049e75b LEA EAX,dword ptr [ESP + 0x3c] */
    {   /* 0049e75f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049e760 MOV ECX,EDI */
    {   /* 0049e762 CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e767u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x49e762u; recomp_jump(c, 0x49e767u); return;
}
__attribute__((noinline)) void fn_0049e767(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0049e767 MOV ECX,EAX */
    {   /* 0049e769 CALL 0x4bbed0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e76eu);
        recomp_call(c, 0x4bbed0u);
    }
    c->eip = 0x49e769u; recomp_jump(c, 0x49e76eu); return;
}
__attribute__((noinline)) void fn_0049e76e(X86 *RECOMP_CTX c) {
    {   /* 0049e76e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e770u; recomp_jump(c, 0x49e7ecu); return; }  /* 0049e770 JE 0x49e7ec */
    c->eip = 0x49e770u; recomp_jump(c, 0x49e772u); return;
}
__attribute__((noinline)) void fn_0049e772(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0049e772 MOV EDX,dword ptr [ESI] */
    c->r[3] = rd32((c->r[0] + 0xcu));  /* 0049e774 MOV EBX,dword ptr [EAX + 0xc] */
    c->r[1] = c->r[6];  /* 0049e777 MOV ECX,ESI */
    {   /* 0049e779 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49e77cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e779u; recomp_jump(c, 0x49e77cu); return;
}
__attribute__((noinline)) void fn_0049e77c(X86 *RECOMP_CTX c) {
    {   /* 0049e77c CMP EBX,dword ptr [EAX + 0xc] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[0] + 0xcu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49e77fu; recomp_jump(c, 0x49e7ecu); return; }  /* 0049e77f JNE 0x49e7ec */
    c->eip = 0x49e77fu; recomp_jump(c, 0x49e781u); return;
}
__attribute__((noinline)) void fn_0049e781(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0049e781 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0049e784 MOV EAX,dword ptr [ECX] */
    {   /* 0049e786 CALL dword ptr [EAX + 0x140] */
        uint32_t t_ = rd32((c->r[0] + 0x140u));
        c->r[4] -= 4; wr32(c->r[4], 0x49e78cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e786u; recomp_jump(c, 0x49e78cu); return;
}
__attribute__((noinline)) void fn_0049e78c(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 0049e78c MOVZX ECX,AX */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 0049e78f MOV dword ptr [ESP + 0x48],ECX */
    c->r[1] = c->r[7];  /* 0049e793 MOV ECX,EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x48u)));  /* 0049e795 FILD dword ptr [ESP + 0x48] */
    {   /* 0049e799 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0049e79d CALL 0x4c1020 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e7a2u);
        recomp_call(c, 0x4c1020u);
    }
    c->eip = 0x49e79du; recomp_jump(c, 0x49e7a2u); return;
}
__attribute__((noinline)) void fn_0049e7a2(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xcu);  /* 0049e7a2 LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0049e7a6 FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0049e7aa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x40u);  /* 0049e7ab LEA EAX,dword ptr [ESP + 0x40] */
    {   /* 0049e7af PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049e7b0 MOV ECX,EDI */
    {   /* 0049e7b2 CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e7b7u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x49e7b2u; recomp_jump(c, 0x49e7b7u); return;
}
__attribute__((noinline)) void fn_0049e7b7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0049e7b7 MOV ECX,EAX */
    {   /* 0049e7b9 CALL 0x4bbf80 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e7beu);
        recomp_call(c, 0x4bbf80u);
    }
    c->eip = 0x49e7b9u; recomp_jump(c, 0x49e7beu); return;
}
__attribute__((noinline)) void fn_0049e7be(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0049e7be MOV ECX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32(c->r[1]);  /* 0049e7c1 MOV EDX,dword ptr [ECX] */
    {   /* 0049e7c3 CALL dword ptr [EDX + 0x148] */
        uint32_t t_ = rd32((c->r[2] + 0x148u));
        c->r[4] -= 4; wr32(c->r[4], 0x49e7c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e7c3u; recomp_jump(c, 0x49e7c9u); return;
}
__attribute__((noinline)) void fn_0049e7c9(X86 *RECOMP_CTX c) {
    {   /* 0049e7c9 CMP EAX,0x7 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x49e7ccu; recomp_jump(c, 0x49e7ecu); return; }  /* 0049e7cc JA 0x49e7ec */
    c->eip = 0x49e7ccu; recomp_jump(c, 0x49e7ceu); return;
}
__attribute__((noinline)) void fn_0049e7ce(X86 *RECOMP_CTX c) {
    {   /* 0049e7ce JMP dword ptr [EAX*0x4 + 0x49e968] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x49e968u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0049e7d5(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x48u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->eip = 0x49e7d9u; recomp_jump(c, 0x49e7ddu); return;
}
__attribute__((noinline)) void fn_0049e7dd(X86 *RECOMP_CTX c) {
    {   /* 0049e7dd FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->eip = 0x49e7ddu; recomp_jump(c, 0x49e7e1u); return;
}
__attribute__((noinline)) void fn_0049e7e1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049e7e1 FNSTSW AX */
    {   /* 0049e7e3 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49e7e6u; recomp_jump(c, 0x49e8bcu); return; }  /* 0049e7e6 JNE 0x49e8bc */
    c->eip = 0x49e7e6u; recomp_jump(c, 0x49e7ecu); return;
}
__attribute__((noinline)) void fn_0049e7ec(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0049e7ec FLD float ptr [0xa60f94] */
    {   /* 0049e7f2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049e7f3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049e7f4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049e7f5 ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0049e7f8 RET 0x14 */
}
__attribute__((noinline)) void fn_0049e7fb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0049e7fb FLD float ptr [ESP + 0xc] */
    {   /* 0049e7ff FCOMP float ptr [ESP + 0x48] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x48u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049e803 FNSTSW AX */
    {   /* 0049e805 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49e808u; recomp_jump(c, 0x49e7ecu); return; }  /* 0049e808 JNP 0x49e7ec */
    c->eip = 0x49e808u; recomp_jump(c, 0x49e80au); return;
}
__attribute__((noinline)) void fn_0049e80a(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x48u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0049e812 FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049e816 FNSTSW AX */
    {   /* 0049e818 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49e81bu; recomp_jump(c, 0x49e8bcu); return; }  /* 0049e81b JP 0x49e8bc */
    c->eip = 0x49e81bu; recomp_jump(c, 0x49e821u); return;
}
__attribute__((noinline)) void fn_0049e821(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0049e821 FLD float ptr [0xa60f94] */
    {   /* 0049e827 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049e828 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049e829 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049e82a ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0049e82d RET 0x14 */
}
__attribute__((noinline)) void fn_0049e830(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 0049e830 FLD float ptr [ESP + 0x48] */
    {   /* 0049e834 FSUB float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0049e838 FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049e83c FNSTSW AX */
    {   /* 0049e83e TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49e841u; recomp_jump(c, 0x49e8bcu); return; }  /* 0049e841 JP 0x49e8bc */
    c->eip = 0x49e841u; recomp_jump(c, 0x49e843u); return;
}
__attribute__((noinline)) void fn_0049e843(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0049e843 FLD float ptr [0xa60f94] */
    {   /* 0049e849 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049e84a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049e84b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049e84c ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0049e84f RET 0x14 */
}
__attribute__((noinline)) void fn_0049e852(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0049e852 FLD float ptr [ESP + 0xc] */
    {   /* 0049e856 FCOMP float ptr [ESP + 0x48] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x48u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049e85a FNSTSW AX */
    {   /* 0049e85c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e85fu; recomp_jump(c, 0x49e7ecu); return; }  /* 0049e85f JE 0x49e7ec */
    c->eip = 0x49e85fu; recomp_jump(c, 0x49e861u); return;
}
__attribute__((noinline)) void fn_0049e861(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 0049e861 FLD float ptr [ESP + 0x48] */
    {   /* 0049e865 FSUB float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->eip = 0x49e869u; recomp_jump(c, 0x49e7ddu); return;  /* 0049e869 JMP 0x49e7dd */
}
__attribute__((noinline)) void fn_0049e86e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 0049e86e FLD float ptr [ESP + 0x48] */
    {   /* 0049e872 FSUB float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 0049e876 FABS */
    {   /* 0049e878 FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049e87c FNSTSW AX */
    {   /* 0049e87e TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x49e881u; recomp_jump(c, 0x49e8bcu); return; }  /* 0049e881 JP 0x49e8bc */
    c->eip = 0x49e881u; recomp_jump(c, 0x49e883u); return;
}
__attribute__((noinline)) void fn_0049e883(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0049e883 FLD float ptr [0xa60f94] */
    {   /* 0049e889 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049e88a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049e88b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049e88c ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0049e88f RET 0x14 */
}
__attribute__((noinline)) void fn_0049e892(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 0049e892 FLD float ptr [ESP + 0x48] */
    {   /* 0049e896 FSUB float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 0049e89a FABS */
    {   /* 0049e89c FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->eip = 0x49e8a0u; recomp_jump(c, 0x49e7e1u); return;  /* 0049e8a0 JMP 0x49e7e1 */
}
__attribute__((noinline)) void fn_0049e8a5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 0049e8a5 FLD float ptr [ESP + 0x48] */
    {   /* 0049e8a9 FSUB float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0049e8ad FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049e8b1 FNSTSW AX */
    {   /* 0049e8b3 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e8b6u; recomp_jump(c, 0x49e7ecu); return; }  /* 0049e8b6 JE 0x49e7ec */
    c->eip = 0x49e8b6u; recomp_jump(c, 0x49e8bcu); return;
}
__attribute__((noinline)) void fn_0049e8bc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x2cu);  /* 0049e8bc LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 0049e8c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0049e8c1 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0049e8c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x44u);  /* 0049e8c6 LEA EDX,dword ptr [ESP + 0x44] */
    {   /* 0049e8ca PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049e8cb MOV ECX,EDI */
    {   /* 0049e8cd CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e8d2u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x49e8cdu; recomp_jump(c, 0x49e8d2u); return;
}
__attribute__((noinline)) void fn_0049e8d2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0049e8d2 MOV ECX,EAX */
    {   /* 0049e8d4 CALL 0x4ba370 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e8d9u);
        recomp_call(c, 0x4ba370u);
    }
    c->eip = 0x49e8d4u; recomp_jump(c, 0x49e8d9u); return;
}
__attribute__((noinline)) void fn_0049e8d9(X86 *RECOMP_CTX c) {
    {   /* 0049e8d9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e8dbu; recomp_jump(c, 0x49e936u); return; }  /* 0049e8db JE 0x49e936 */
    c->eip = 0x49e8dbu; recomp_jump(c, 0x49e8ddu); return;
}
__attribute__((noinline)) void fn_0049e8dd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0049e8dd MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0049e8e1 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0049e8e5 SUB ESP,0xc */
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
    c->r[0] = c->r[4];  /* 0049e8e8 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0049e8ea MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0049e8ec MOV ECX,dword ptr [ESP + 0x34] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0049e8f0 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0049e8f3 MOV dword ptr [EAX + 0x8],ECX */
    {   /* 0049e8f6 CALL 0x49f270 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e8fbu);
        recomp_call(c, 0x49f270u);
    }
    c->eip = 0x49e8f6u; recomp_jump(c, 0x49e8fbu); return;
}
__attribute__((noinline)) void fn_0049e8fb(X86 *RECOMP_CTX c) {
    {   /* 0049e8fb FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0049e8ff MOV ECX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32(c->r[1]);  /* 0049e902 MOV EDX,dword ptr [ECX] */
    {   /* 0049e904 ADD ESP,0xc */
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
    {   /* 0049e907 CALL dword ptr [EDX + 0x13c] */
        uint32_t t_ = rd32((c->r[2] + 0x13cu));
        c->r[4] -= 4; wr32(c->r[4], 0x49e90du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e907u; recomp_jump(c, 0x49e90du); return;
}
__attribute__((noinline)) void fn_0049e90d(X86 *RECOMP_CTX c) {
    {   /* 0049e90d FCOMP float ptr [ESP + 0x48] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x48u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049e911 FNSTSW AX */
    {   /* 0049e913 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49e916u; recomp_jump(c, 0x49e7ecu); return; }  /* 0049e916 JNP 0x49e7ec */
    c->eip = 0x49e916u; recomp_jump(c, 0x49e91cu); return;
}
__attribute__((noinline)) void fn_0049e91c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0049e91c MOV ECX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0049e91f MOV EAX,dword ptr [ECX] */
    {   /* 0049e921 CALL dword ptr [EAX + 0x138] */
        uint32_t t_ = rd32((c->r[0] + 0x138u));
        c->r[4] -= 4; wr32(c->r[4], 0x49e927u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e921u; recomp_jump(c, 0x49e927u); return;
}
__attribute__((noinline)) void fn_0049e927(X86 *RECOMP_CTX c) {
    {   /* 0049e927 FCOMP float ptr [ESP + 0x48] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x48u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049e92b FNSTSW AX */
    {   /* 0049e92d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e930u; recomp_jump(c, 0x49e7ecu); return; }  /* 0049e930 JE 0x49e7ec */
    c->eip = 0x49e930u; recomp_jump(c, 0x49e936u); return;
}
__attribute__((noinline)) void fn_0049e936(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4cu))) & 0xffu);  /* 0049e936 MOV AL,byte ptr [ESP + 0x4c] */
    {   /* 0049e93a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49e93cu; recomp_jump(c, 0x49e95au); return; }  /* 0049e93c JE 0x49e95a */
    c->eip = 0x49e93cu; recomp_jump(c, 0x49e93eu); return;
}
__attribute__((noinline)) void fn_0049e93e(X86 *RECOMP_CTX c) {
    {   /* 0049e93e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e93f PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0049e941 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0049e945 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049e946 MOV ECX,EDI */
    {   /* 0049e948 CALL 0x4c4b00 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e94du);
        recomp_call(c, 0x4c4b00u);
    }
    c->eip = 0x49e948u; recomp_jump(c, 0x49e94du); return;
}
__attribute__((noinline)) void fn_0049e94d(X86 *RECOMP_CTX c) {
    {   /* 0049e94d FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0049e951 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049e952 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049e953 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049e954 ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0049e957 RET 0x14 */
}
__attribute__((noinline)) void fn_0049e95a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0049e95a FLD float ptr [ESP + 0x14] */
    {   /* 0049e95e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049e95f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049e960 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049e961 ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0049e964 RET 0x14 */
}
__attribute__((noinline)) void fn_0049e990(X86 *RECOMP_CTX c) {
    {   /* 0049e990 TEST byte ptr [ESP + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049e995 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049e996 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0x9fc17cu));  /* 0049e998 MOV dword ptr [ESI],0x9fc17c */
    if (c->eflags_zf) { c->eip = 0x49e99eu; recomp_jump(c, 0x49e9a9u); return; }  /* 0049e99e JE 0x49e9a9 */
    c->eip = 0x49e99eu; recomp_jump(c, 0x49e9a0u); return;
}
__attribute__((noinline)) void fn_0049e9a0(X86 *RECOMP_CTX c) {
    {   /* 0049e9a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e9a1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e9a6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49e9a1u; recomp_jump(c, 0x49e9a6u); return;
}
__attribute__((noinline)) void fn_0049e9a6(X86 *RECOMP_CTX c) {
    {   /* 0049e9a6 ADD ESP,0x4 */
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
    c->eip = 0x49e9a6u; recomp_jump(c, 0x49e9a9u); return;
}
__attribute__((noinline)) void fn_0049e9a9(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0049e9a9 MOV EAX,ESI */
    {   /* 0049e9ab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049e9ac RET 0x4 */
}
__attribute__((noinline)) void fn_0049e9b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0049e9b0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049e9b6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e9b8 PUSH 0x978edb */
        uint32_t v_ = 0x978edbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e9bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0049e9be MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0049e9c2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049e9c4 MOV dword ptr FS:[0x0],ESP */
    {   /* 0049e9cb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e9cc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e9cd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0049e9ce MOV EDI,ECX */
    if (!c->eflags_zf) { c->eip = 0x49e9d0u; recomp_jump(c, 0x49ea22u); return; }  /* 0049e9d0 JNE 0x49ea22 */
    c->eip = 0x49e9d0u; recomp_jump(c, 0x49e9d2u); return;
}
__attribute__((noinline)) void fn_0049e9d2(X86 *RECOMP_CTX c) {
    {   /* 0049e9d2 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049e9d4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49e9d9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49e9d4u; recomp_jump(c, 0x49e9d9u); return;
}
__attribute__((noinline)) void fn_0049e9d9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0049e9d9 MOV ESI,EAX */
    {   /* 0049e9db ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 0049e9de MOV dword ptr [ESP + 0x1c],ESI */
    {   /* 0049e9e2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0049e9e4 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x49e9ecu; recomp_jump(c, 0x49ea20u); return; }  /* 0049e9ec JE 0x49ea20 */
    c->eip = 0x49e9ecu; recomp_jump(c, 0x49e9eeu); return;
}
__attribute__((noinline)) void fn_0049e9ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0049e9ee MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0049e9f0 MOV ECX,EDI */
    {   /* 0049e9f2 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49e9f5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e9f2u; recomp_jump(c, 0x49e9f5u); return;
}
__attribute__((noinline)) void fn_0049e9f5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0049e9f5 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0049e9f7 MOV ECX,EDI */
    c->r[3] = c->r[0];  /* 0049e9f9 MOV EBX,EAX */
    {   /* 0049e9fb CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x49e9feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49e9fbu; recomp_jump(c, 0x49e9feu); return;
}
__attribute__((noinline)) void fn_0049e9fe(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0049e9fe MOV dword ptr [ESI + 0x4],EAX */
    wr32(c->r[6], (uint32_t)(0x9fc17cu));  /* 0049ea01 MOV dword ptr [ESI],0x9fc17c */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 0049ea07 MOV dword ptr [ESI + 0x8],EBX */
    c->r[0] = c->r[6];  /* 0049ea0a MOV EAX,ESI */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0049ea0c MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049ea10 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049ea17 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049ea18 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049ea19 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049ea1a ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049ea1d RET 0x4 */
}
__attribute__((noinline)) void fn_0049ea20(X86 *RECOMP_CTX c) {
    {   /* 0049ea20 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49ea20u; recomp_jump(c, 0x49ea22u); return;
}
__attribute__((noinline)) void fn_0049ea22(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0049ea22 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0049ea26 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049ea27 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049ea28 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049ea2f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049ea30 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049ea33 RET 0x4 */
}
__attribute__((noinline)) void fn_0049ea40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x10u));  /* 0049ea40 MOV EAX,dword ptr [ECX + 0x10] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049ea43 RET */
}
__attribute__((noinline)) void fn_0049ea50(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0049ea50 MOV DL,byte ptr [ESP + 0x4] */
    c->r[0] = c->r[1];  /* 0049ea54 MOV EAX,ECX */
    {   /* 0049ea56 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0049ea58 MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0049ea5b MOV dword ptr [EAX + 0x8],ECX */
    wr32(c->r[0], (uint32_t)(0x9fc19cu));  /* 0049ea5e MOV dword ptr [EAX],0x9fc19c */
    wr8((c->r[0] + 0xcu), (uint8_t)((uint8_t)c->r[2]));  /* 0049ea64 MOV byte ptr [EAX + 0xc],DL */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 0049ea67 MOV dword ptr [EAX + 0x10],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049ea6a RET 0x4 */
}
__attribute__((noinline)) void fn_0049ea70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0049ea70 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0049ea74 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049ea75 MOV ESI,ECX */
    {   /* 0049ea77 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 0049ea78 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0049ea7b CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x49ea80u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x49ea7bu; recomp_jump(c, 0x49ea80u); return;
}
__attribute__((noinline)) void fn_0049ea80(X86 *RECOMP_CTX c) {
    {   /* 0049ea80 INC dword ptr [ESI + 0x10] */
        uint32_t ad_ = (c->r[6] + 0x10u);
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
    {   /* 0049ea83 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049ea84 RET 0x4 */
}
__attribute__((noinline)) void fn_0049ea90(X86 *RECOMP_CTX c) {
    {   /* 0049ea90 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049ea91 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049ea92 MOV ESI,ECX */
    {   /* 0049ea94 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0049ea95 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0049ea98 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049ea9a CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49ea9cu; recomp_jump(c, 0x49ead9u); return; }  /* 0049ea9c JE 0x49ead9 */
    c->eip = 0x49ea9cu; recomp_jump(c, 0x49ea9eu); return;
}
__attribute__((noinline)) void fn_0049ea9e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0049ea9e MOV EDI,EDI */
    c->eip = 0x49ea9eu; recomp_jump(c, 0x49eaa0u); return;
}
__attribute__((noinline)) void fn_0049eaa0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0049eaa0 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0049eaa3 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49eaa5u; recomp_jump(c, 0x49eabdu); return; }  /* 0049eaa5 JE 0x49eabd */
    c->eip = 0x49eaa5u; recomp_jump(c, 0x49eaa7u); return;
}
__attribute__((noinline)) void fn_0049eaa7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0049eaa7 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0049eaaa MOV dword ptr [ESI + 0x8],ECX */
    c->r[2] = rd32(c->r[0]);  /* 0049eaad MOV EDX,dword ptr [EAX] */
    {   /* 0049eaaf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0049eab0 MOV dword ptr [ESI + 0x4],EDX */
    {   /* 0049eab3 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49eab8u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49eab3u; recomp_jump(c, 0x49eab8u); return;
}
__attribute__((noinline)) void fn_0049eab8(X86 *RECOMP_CTX c) {
    {   /* 0049eab8 ADD ESP,0x4 */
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
    c->eip = 0x49eabbu; recomp_jump(c, 0x49eac0u); return;  /* 0049eabb JMP 0x49eac0 */
}
__attribute__((noinline)) void fn_0049eabd(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0049eabd MOV dword ptr [ESI + 0x4],EBX */
    c->eip = 0x49eabdu; recomp_jump(c, 0x49eac0u); return;
}
__attribute__((noinline)) void fn_0049eac0(X86 *RECOMP_CTX c) {
    {   /* 0049eac0 CMP byte ptr [ESI + 0xc],BL */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    if (c->eflags_zf) { c->eip = 0x49eac3u; recomp_jump(c, 0x49ead2u); return; }  /* 0049eac3 JE 0x49ead2 */
    c->eip = 0x49eac3u; recomp_jump(c, 0x49eac5u); return;
}
__attribute__((noinline)) void fn_0049eac5(X86 *RECOMP_CTX c) {
    {   /* 0049eac5 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49eac7u; recomp_jump(c, 0x49ead2u); return; }  /* 0049eac7 JE 0x49ead2 */
    c->eip = 0x49eac7u; recomp_jump(c, 0x49eac9u); return;
}
__attribute__((noinline)) void fn_0049eac9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0049eac9 MOV EAX,dword ptr [EDI] */
    {   /* 0049eacb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049eacd MOV ECX,EDI */
    {   /* 0049eacf CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x49ead2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49eacfu; recomp_jump(c, 0x49ead2u); return;
}
__attribute__((noinline)) void fn_0049ead2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0049ead2 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0049ead5 CMP EDI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x49ead7u; recomp_jump(c, 0x49eaa0u); return; }  /* 0049ead7 JNE 0x49eaa0 */
    c->eip = 0x49ead7u; recomp_jump(c, 0x49ead9u); return;
}
__attribute__((noinline)) void fn_0049ead9(X86 *RECOMP_CTX c) {
    {   /* 0049ead9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[3]));  /* 0049eada MOV dword ptr [ESI + 0x10],EBX */
    {   /* 0049eadd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049eade POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049eadf RET */
}
__attribute__((noinline)) void fn_0049eae0(X86 *RECOMP_CTX c) {
    {   /* 0049eae0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049eae2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x49eae3u; recomp_jump(c, 0x49eaeau); return; }  /* 0049eae3 JE 0x49eaea */
    c->eip = 0x49eae3u; recomp_jump(c, 0x49eae5u); return;
}
__attribute__((noinline)) void fn_0049eae5(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[1] + 0x4u);  /* 0049eae5 LEA EDI,dword ptr [ECX + 0x4] */
    c->eip = 0x49eae8u; recomp_jump(c, 0x49eaecu); return;  /* 0049eae8 JMP 0x49eaec */
}
__attribute__((noinline)) void fn_0049eaea(X86 *RECOMP_CTX c) {
    {   /* 0049eaea XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49eaeau; recomp_jump(c, 0x49eaecu); return;
}
__attribute__((noinline)) void fn_0049eaec(X86 *RECOMP_CTX c) {
    {   /* 0049eaec XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049eaee TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49eaf0u; recomp_jump(c, 0x49eb3du); return; }  /* 0049eaf0 JE 0x49eb3d */
    c->eip = 0x49eaf0u; recomp_jump(c, 0x49eaf2u); return;
}
__attribute__((noinline)) void fn_0049eaf2(X86 *RECOMP_CTX c) {
    {   /* 0049eaf2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0049eaf3 MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 0049eaf7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0049eaf8 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0049eafc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[1];  /* 0049eafd LEA ECX,dword ptr [ECX] */
    c->eip = 0x49eafdu; recomp_jump(c, 0x49eb00u); return;
}
__attribute__((noinline)) void fn_0049eb00(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0049eb00 MOV ESI,dword ptr [EDI] */
    {   /* 0049eb02 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49eb04u; recomp_jump(c, 0x49eb38u); return; }  /* 0049eb04 JE 0x49eb38 */
    c->eip = 0x49eb04u; recomp_jump(c, 0x49eb06u); return;
}
__attribute__((noinline)) void fn_0049eb06(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0049eb06 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0049eb08 MOV ECX,ESI */
    {   /* 0049eb0a CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x49eb0du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49eb0au; recomp_jump(c, 0x49eb0du); return;
}
__attribute__((noinline)) void fn_0049eb0d(X86 *RECOMP_CTX c) {
    {   /* 0049eb0d CMP dword ptr [EAX + 0xc],EBP */
        uint32_t ad_ = (c->r[0] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x49eb10u; recomp_jump(c, 0x49eb31u); return; }  /* 0049eb10 JNE 0x49eb31 */
    c->eip = 0x49eb10u; recomp_jump(c, 0x49eb12u); return;
}
__attribute__((noinline)) void fn_0049eb12(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0049eb12 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0049eb14 MOV ECX,ESI */
    {   /* 0049eb16 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49eb19u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49eb16u; recomp_jump(c, 0x49eb19u); return;
}
__attribute__((noinline)) void fn_0049eb19(X86 *RECOMP_CTX c) {
    {   /* 0049eb19 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x49eb1bu; recomp_jump(c, 0x49eb2du); return; }  /* 0049eb1b JL 0x49eb2d */
    c->eip = 0x49eb1bu; recomp_jump(c, 0x49eb1du); return;
}
__attribute__((noinline)) void fn_0049eb1d(X86 *RECOMP_CTX c) {
    {   /* 0049eb1d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49eb1fu; recomp_jump(c, 0x49eb31u); return; }  /* 0049eb1f JE 0x49eb31 */
    c->eip = 0x49eb1fu; recomp_jump(c, 0x49eb21u); return;
}
__attribute__((noinline)) void fn_0049eb21(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0049eb21 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0049eb23 MOV ECX,ESI */
    {   /* 0049eb25 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x49eb28u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49eb25u; recomp_jump(c, 0x49eb28u); return;
}
__attribute__((noinline)) void fn_0049eb28(X86 *RECOMP_CTX c) {
    {   /* 0049eb28 CMP dword ptr [EAX + 0xc],EBX */
        uint32_t ad_ = (c->r[0] + 0xcu);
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
    c->eip = 0x49eb2bu; recomp_jump(c, 0x49eb2fu); return;  /* 0049eb2b JMP 0x49eb2f */
}
__attribute__((noinline)) void fn_0049eb2d(X86 *RECOMP_CTX c) {
    {   /* 0049eb2d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49eb2du; recomp_jump(c, 0x49eb2fu); return;
}
__attribute__((noinline)) void fn_0049eb2f(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x49eb2fu; recomp_jump(c, 0x49eb41u); return; }  /* 0049eb2f JE 0x49eb41 */
    c->eip = 0x49eb2fu; recomp_jump(c, 0x49eb31u); return;
}
__attribute__((noinline)) void fn_0049eb31(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0049eb31 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0049eb34 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49eb36u; recomp_jump(c, 0x49eb00u); return; }  /* 0049eb36 JNE 0x49eb00 */
    c->eip = 0x49eb36u; recomp_jump(c, 0x49eb38u); return;
}
__attribute__((noinline)) void fn_0049eb38(X86 *RECOMP_CTX c) {
    {   /* 0049eb38 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049eb39 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0049eb3a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049eb3c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x49eb3cu; recomp_jump(c, 0x49eb3du); return;
}
__attribute__((noinline)) void fn_0049eb3d(X86 *RECOMP_CTX c) {
    {   /* 0049eb3d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049eb3e RET 0x8 */
}
__attribute__((noinline)) void fn_0049eb41(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0049eb41 MOV EAX,ESI */
    {   /* 0049eb43 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049eb44 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0049eb45 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0049eb46 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0049eb47 RET 0x8 */
}
__attribute__((noinline)) void fn_0049eb50(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0049eb50 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 0049eb54 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049eb56 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049eb57 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x49eb59u; recomp_jump(c, 0x49eb7eu); return; }  /* 0049eb59 JE 0x49eb7e */
    c->eip = 0x49eb59u; recomp_jump(c, 0x49eb5bu); return;
}
__attribute__((noinline)) void fn_0049eb5b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0049eb5b LEA ECX,dword ptr [ESI + 0x4] */
    c->r[0] = c->r[1];  /* 0049eb5e MOV EAX,ECX */
    {   /* 0049eb60 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49eb62u; recomp_jump(c, 0x49eb6fu); return; }  /* 0049eb62 JE 0x49eb6f */
    c->eip = 0x49eb62u; recomp_jump(c, 0x49eb64u); return;
}
__attribute__((noinline)) void fn_0049eb64(X86 *RECOMP_CTX c) {
    {   /* 0049eb64 CMP dword ptr [EAX],EDX */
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
    if (c->eflags_zf) { c->eip = 0x49eb66u; recomp_jump(c, 0x49eb7eu); return; }  /* 0049eb66 JE 0x49eb7e */
    c->eip = 0x49eb66u; recomp_jump(c, 0x49eb68u); return;
}
__attribute__((noinline)) void fn_0049eb68(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0049eb68 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0049eb6b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49eb6du; recomp_jump(c, 0x49eb64u); return; }  /* 0049eb6d JNE 0x49eb64 */
    c->eip = 0x49eb6du; recomp_jump(c, 0x49eb6fu); return;
}
__attribute__((noinline)) void fn_0049eb6f(X86 *RECOMP_CTX c) {
    {   /* 0049eb6f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049eb70 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x49eb75u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x49eb70u; recomp_jump(c, 0x49eb75u); return;
}
__attribute__((noinline)) void fn_0049eb75(X86 *RECOMP_CTX c) {
    {   /* 0049eb75 INC dword ptr [ESI + 0x10] */
        uint32_t ad_ = (c->r[6] + 0x10u);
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049eb78 MOV AL,0x1 */
    {   /* 0049eb7a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049eb7b RET 0x4 */
}
__attribute__((noinline)) void fn_0049eb7e(X86 *RECOMP_CTX c) {
    {   /* 0049eb7e XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049eb80 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049eb81 RET 0x4 */
}
__attribute__((noinline)) void fn_0049eb90(X86 *RECOMP_CTX c) {
    {   /* 0049eb90 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049eb91 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049eb92 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0049eb93 MOV EDI,ECX */
    {   /* 0049eb95 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49eb97u; recomp_jump(c, 0x49eb9eu); return; }  /* 0049eb97 JE 0x49eb9e */
    c->eip = 0x49eb97u; recomp_jump(c, 0x49eb99u); return;
}
__attribute__((noinline)) void fn_0049eb99(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[7] + 0x4u);  /* 0049eb99 LEA EBP,dword ptr [EDI + 0x4] */
    c->eip = 0x49eb9cu; recomp_jump(c, 0x49eba0u); return;  /* 0049eb9c JMP 0x49eba0 */
}
__attribute__((noinline)) void fn_0049eb9e(X86 *RECOMP_CTX c) {
    {   /* 0049eb9e XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49eb9eu; recomp_jump(c, 0x49eba0u); return;
}
__attribute__((noinline)) void fn_0049eba0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0049eba0 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0049eba4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49eba6u; recomp_jump(c, 0x49ebd1u); return; }  /* 0049eba6 JNE 0x49ebd1 */
    c->eip = 0x49eba6u; recomp_jump(c, 0x49eba8u); return;
}
__attribute__((noinline)) void fn_0049eba8(X86 *RECOMP_CTX c) {
    {   /* 0049eba8 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049ebaa CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49ebafu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49ebaau; recomp_jump(c, 0x49ebafu); return;
}
__attribute__((noinline)) void fn_0049ebaf(X86 *RECOMP_CTX c) {
    {   /* 0049ebaf ADD ESP,0x4 */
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
    {   /* 0049ebb2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ebb4u; recomp_jump(c, 0x49ebcdu); return; }  /* 0049ebb4 JE 0x49ebcd */
    c->eip = 0x49ebb4u; recomp_jump(c, 0x49ebb6u); return;
}
__attribute__((noinline)) void fn_0049ebb6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0xcu))) & 0xffu);  /* 0049ebb6 MOV CL,byte ptr [EDI + 0xc] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[6]));  /* 0049ebb9 MOV dword ptr [EAX + 0x4],ESI */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[6]));  /* 0049ebbc MOV dword ptr [EAX + 0x8],ESI */
    wr32(c->r[0], (uint32_t)(0x9fc19cu));  /* 0049ebbf MOV dword ptr [EAX],0x9fc19c */
    wr8((c->r[0] + 0xcu), (uint8_t)((uint8_t)c->r[1]));  /* 0049ebc5 MOV byte ptr [EAX + 0xc],CL */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[6]));  /* 0049ebc8 MOV dword ptr [EAX + 0x10],ESI */
    c->eip = 0x49ebcbu; recomp_jump(c, 0x49ebcfu); return;  /* 0049ebcb JMP 0x49ebcf */
}
__attribute__((noinline)) void fn_0049ebcd(X86 *RECOMP_CTX c) {
    {   /* 0049ebcd XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49ebcdu; recomp_jump(c, 0x49ebcfu); return;
}
__attribute__((noinline)) void fn_0049ebcf(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0049ebcf MOV ESI,EAX */
    c->eip = 0x49ebcfu; recomp_jump(c, 0x49ebd1u); return;
}
__attribute__((noinline)) void fn_0049ebd1(X86 *RECOMP_CTX c) {
    {   /* 0049ebd1 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ebd3u; recomp_jump(c, 0x49ec3du); return; }  /* 0049ebd3 JE 0x49ec3d */
    c->eip = 0x49ebd3u; recomp_jump(c, 0x49ebd5u); return;
}
__attribute__((noinline)) void fn_0049ebd5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0049ebd5 MOV ECX,dword ptr [EBP] */
    {   /* 0049ebd8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ebdau; recomp_jump(c, 0x49ec3du); return; }  /* 0049ebda JE 0x49ec3d */
    c->eip = 0x49ebdau; recomp_jump(c, 0x49ebdcu); return;
}
__attribute__((noinline)) void fn_0049ebdc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0xcu))) & 0xffu);  /* 0049ebdc MOV AL,byte ptr [ESI + 0xc] */
    {   /* 0049ebdf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ebe1u; recomp_jump(c, 0x49ec10u); return; }  /* 0049ebe1 JE 0x49ec10 */
    c->eip = 0x49ebe1u; recomp_jump(c, 0x49ebe3u); return;
}
__attribute__((noinline)) void fn_0049ebe3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0049ebe3 MOV EAX,dword ptr [ECX] */
    {   /* 0049ebe5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049ebe7 CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x49ebeau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49ebe7u; recomp_jump(c, 0x49ebeau); return;
}
__attribute__((noinline)) void fn_0049ebea(X86 *RECOMP_CTX c) {
    {   /* 0049ebea TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ebecu; recomp_jump(c, 0x49ec36u); return; }  /* 0049ebec JE 0x49ec36 */
    c->eip = 0x49ebecu; recomp_jump(c, 0x49ebeeu); return;
}
__attribute__((noinline)) void fn_0049ebee(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0049ebee LEA ECX,dword ptr [ESI + 0x4] */
    c->r[2] = c->r[1];  /* 0049ebf1 MOV EDX,ECX */
    {   /* 0049ebf3 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ebf5u; recomp_jump(c, 0x49ec02u); return; }  /* 0049ebf5 JE 0x49ec02 */
    c->eip = 0x49ebf5u; recomp_jump(c, 0x49ebf7u); return;
}
__attribute__((noinline)) void fn_0049ebf7(X86 *RECOMP_CTX c) {
    {   /* 0049ebf7 CMP dword ptr [EDX],EAX */
        uint32_t ad_ = c->r[2];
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
    if (c->eflags_zf) { c->eip = 0x49ebf9u; recomp_jump(c, 0x49ec05u); return; }  /* 0049ebf9 JE 0x49ec05 */
    c->eip = 0x49ebf9u; recomp_jump(c, 0x49ebfbu); return;
}
__attribute__((noinline)) void fn_0049ebfb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[2] + 0x4u));  /* 0049ebfb MOV EDX,dword ptr [EDX + 0x4] */
    {   /* 0049ebfe TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49ec00u; recomp_jump(c, 0x49ebf7u); return; }  /* 0049ec00 JNE 0x49ebf7 */
    c->eip = 0x49ec00u; recomp_jump(c, 0x49ec02u); return;
}
__attribute__((noinline)) void fn_0049ec02(X86 *RECOMP_CTX c) {
    {   /* 0049ec02 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x49ec03u; recomp_jump(c, 0x49ec2eu); return;  /* 0049ec03 JMP 0x49ec2e */
}
__attribute__((noinline)) void fn_0049ec05(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0049ec05 MOV EDX,dword ptr [EAX] */
    {   /* 0049ec07 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0049ec09 MOV ECX,EAX */
    {   /* 0049ec0b CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x49ec0eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49ec0bu; recomp_jump(c, 0x49ec0eu); return;
}
__attribute__((noinline)) void fn_0049ec0e(X86 *RECOMP_CTX c) {
    c->eip = 0x49ec0eu; recomp_jump(c, 0x49ec36u); return;  /* 0049ec0e JMP 0x49ec36 */
}
__attribute__((noinline)) void fn_0049ec10(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0049ec10 LEA EDX,dword ptr [ESI + 0x4] */
    c->r[0] = c->r[2];  /* 0049ec13 MOV EAX,EDX */
    {   /* 0049ec15 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ec17u; recomp_jump(c, 0x49ec2bu); return; }  /* 0049ec17 JE 0x49ec2b */
    c->eip = 0x49ec17u; recomp_jump(c, 0x49ec19u); return;
}
__attribute__((noinline)) void fn_0049ec19(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0049ec19 LEA ESP,dword ptr [ESP] */
    c->eip = 0x49ec19u; recomp_jump(c, 0x49ec20u); return;
}
__attribute__((noinline)) void fn_0049ec20(X86 *RECOMP_CTX c) {
    {   /* 0049ec20 CMP dword ptr [EAX],ECX */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x49ec22u; recomp_jump(c, 0x49ec36u); return; }  /* 0049ec22 JE 0x49ec36 */
    c->eip = 0x49ec22u; recomp_jump(c, 0x49ec24u); return;
}
__attribute__((noinline)) void fn_0049ec24(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0049ec24 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0049ec27 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49ec29u; recomp_jump(c, 0x49ec20u); return; }  /* 0049ec29 JNE 0x49ec20 */
    c->eip = 0x49ec29u; recomp_jump(c, 0x49ec2bu); return;
}
__attribute__((noinline)) void fn_0049ec2b(X86 *RECOMP_CTX c) {
    {   /* 0049ec2b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[2];  /* 0049ec2c MOV ECX,EDX */
    c->eip = 0x49ec2cu; recomp_jump(c, 0x49ec2eu); return;
}
__attribute__((noinline)) void fn_0049ec2e(X86 *RECOMP_CTX c) {
    {   /* 0049ec2e CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x49ec33u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x49ec2eu; recomp_jump(c, 0x49ec33u); return;
}
__attribute__((noinline)) void fn_0049ec33(X86 *RECOMP_CTX c) {
    {   /* 0049ec33 INC dword ptr [ESI + 0x10] */
        uint32_t ad_ = (c->r[6] + 0x10u);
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
    c->eip = 0x49ec33u; recomp_jump(c, 0x49ec36u); return;
}
__attribute__((noinline)) void fn_0049ec36(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 0049ec36 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 0049ec39 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49ec3bu; recomp_jump(c, 0x49ebd5u); return; }  /* 0049ec3b JNE 0x49ebd5 */
    c->eip = 0x49ec3bu; recomp_jump(c, 0x49ec3du); return;
}
__attribute__((noinline)) void fn_0049ec3d(X86 *RECOMP_CTX c) {
    {   /* 0049ec3d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0049ec3e MOV EAX,ESI */
    {   /* 0049ec40 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049ec41 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049ec42 RET 0x4 */
}
__attribute__((noinline)) void fn_0049ec50(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0049ec50 FLD float ptr [ESP + 0x4] */
    {   /* 0049ec54 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049ec55 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[7] = c->r[1];  /* 0049ec5b MOV EDI,ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0049ec5d FLD float ptr [ESP + 0x8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049ec61 FNSTSW AX */
    {   /* 0049ec63 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49ec66u; recomp_jump(c, 0x49ec6eu); return; }  /* 0049ec66 JNE 0x49ec6e */
    c->eip = 0x49ec66u; recomp_jump(c, 0x49ec68u); return;
}
__attribute__((noinline)) void fn_0049ec68(X86 *RECOMP_CTX c) {
    {   /* 0049ec68 FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->eip = 0x49ec68u; recomp_jump(c, 0x49ec6eu); return;
}
__attribute__((noinline)) void fn_0049ec6e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0049ec6e FLD float ptr [ESP + 0x10] */
    {   /* 0049ec72 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049ec78 FNSTSW AX */
    {   /* 0049ec7a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49ec7du; recomp_jump(c, 0x49ec8fu); return; }  /* 0049ec7d JNE 0x49ec8f */
    c->eip = 0x49ec7du; recomp_jump(c, 0x49ec7fu); return;
}
__attribute__((noinline)) void fn_0049ec7f(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f2a94u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0049ec89 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x49ec8du; recomp_jump(c, 0x49ec97u); return;  /* 0049ec8d JMP 0x49ec97 */
}
__attribute__((noinline)) void fn_0049ec8f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0049ec8f MOV EAX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0049ec93 MOV dword ptr [ESP + 0x8],EAX */
    c->eip = 0x49ec93u; recomp_jump(c, 0x49ec97u); return;
}
__attribute__((noinline)) void fn_0049ec97(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0049ec97 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0049ec9b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ec9du; recomp_jump(c, 0x49ed0fu); return; }  /* 0049ec9d JE 0x49ed0f */
    c->eip = 0x49ec9du; recomp_jump(c, 0x49ec9fu); return;
}
__attribute__((noinline)) void fn_0049ec9f(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0049ec9f FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049eca5 FNSTSW AX */
    {   /* 0049eca7 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49ecaau; recomp_jump(c, 0x49ed0fu); return; }  /* 0049ecaa JNP 0x49ed0f */
    c->eip = 0x49ecaau; recomp_jump(c, 0x49ecacu); return;
}
__attribute__((noinline)) void fn_0049ecac(X86 *RECOMP_CTX c) {
    {   /* 0049ecac FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049ecb2 FNSTSW AX */
    {   /* 0049ecb4 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ecb7u; recomp_jump(c, 0x49ed0bu); return; }  /* 0049ecb7 JE 0x49ed0b */
    c->eip = 0x49ecb7u; recomp_jump(c, 0x49ecb9u); return;
}
__attribute__((noinline)) void fn_0049ecb9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0049ecb9 FLD float ptr [ESP + 0x8] */
    {   /* 0049ecbd FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049ecc3 FNSTSW AX */
    {   /* 0049ecc5 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x49ecc8u; recomp_jump(c, 0x49ed0bu); return; }  /* 0049ecc8 JNP 0x49ed0b */
    c->eip = 0x49ecc8u; recomp_jump(c, 0x49eccau); return;
}
__attribute__((noinline)) void fn_0049ecca(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0049ecca FLD float ptr [ESP + 0x8] */
    {   /* 0049ecce FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049ecd4 FNSTSW AX */
    {   /* 0049ecd6 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ecd9u; recomp_jump(c, 0x49ed0bu); return; }  /* 0049ecd9 JE 0x49ed0b */
    c->eip = 0x49ecd9u; recomp_jump(c, 0x49ecdbu); return;
}
__attribute__((noinline)) void fn_0049ecdb(X86 *RECOMP_CTX c) {
    {   /* 0049ecdb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[1] + 0x4u);  /* 0049ecdc LEA ESI,dword ptr [ECX + 0x4] */
    {   /* 0049ecdf TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ece1u; recomp_jump(c, 0x49ed0au); return; }  /* 0049ece1 JE 0x49ed0a */
    c->eip = 0x49ece1u; recomp_jump(c, 0x49ece3u); return;
}
__attribute__((noinline)) void fn_0049ece3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0049ece3 MOV ECX,dword ptr [ESI] */
    {   /* 0049ece5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ece7u; recomp_jump(c, 0x49ed0au); return; }  /* 0049ece7 JE 0x49ed0a */
    c->eip = 0x49ece7u; recomp_jump(c, 0x49ece9u); return;
}
__attribute__((noinline)) void fn_0049ece9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0049ece9 MOV EDX,dword ptr [ECX] */
    {   /* 0049eceb CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x49eceeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49ecebu; recomp_jump(c, 0x49eceeu); return;
}
__attribute__((noinline)) void fn_0049ecee(X86 *RECOMP_CTX c) {
    {   /* 0049ecee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ecf0u; recomp_jump(c, 0x49ed03u); return; }  /* 0049ecf0 JE 0x49ed03 */
    c->eip = 0x49ecf0u; recomp_jump(c, 0x49ecf2u); return;
}
__attribute__((noinline)) void fn_0049ecf2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0049ecf2 MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32(c->r[1]);  /* 0049ecf4 MOV EAX,dword ptr [ECX] */
    {   /* 0049ecf6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049ecf8 CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x49ecfbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49ecf8u; recomp_jump(c, 0x49ecfbu); return;
}
__attribute__((noinline)) void fn_0049ecfb(X86 *RECOMP_CTX c) {
    {   /* 0049ecfb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049ecfc MOV ECX,EDI */
    {   /* 0049ecfe CALL 0x49eb50 */
        c->r[4] -= 4; wr32(c->r[4], 0x49ed03u);
        recomp_call(c, 0x49eb50u);
    }
    c->eip = 0x49ecfeu; recomp_jump(c, 0x49ed03u); return;
}
__attribute__((noinline)) void fn_0049ed03(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0049ed03 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0049ed06 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49ed08u; recomp_jump(c, 0x49ece3u); return; }  /* 0049ed08 JNE 0x49ece3 */
    c->eip = 0x49ed08u; recomp_jump(c, 0x49ed0au); return;
}
__attribute__((noinline)) void fn_0049ed0a(X86 *RECOMP_CTX c) {
    {   /* 0049ed0a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x49ed0au; recomp_jump(c, 0x49ed0bu); return;
}
__attribute__((noinline)) void fn_0049ed0b(X86 *RECOMP_CTX c) {
    {   /* 0049ed0b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0049ed0c RET 0xc */
}
__attribute__((noinline)) void fn_0049ed0f(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0049ed0f FSTP ST0 */
    {   /* 0049ed11 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0049ed12 RET 0xc */
}
__attribute__((noinline)) void fn_0049ed20(X86 *RECOMP_CTX c) {
    {   /* 0049ed20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049ed21 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0x9fc19cu));  /* 0049ed23 MOV dword ptr [ESI],0x9fc19c */
    {   /* 0049ed29 CALL 0x49ea90 */
        c->r[4] -= 4; wr32(c->r[4], 0x49ed2eu);
        recomp_call(c, 0x49ea90u);
    }
    c->eip = 0x49ed29u; recomp_jump(c, 0x49ed2eu); return;
}
__attribute__((noinline)) void fn_0049ed2e(X86 *RECOMP_CTX c) {
    {   /* 0049ed2e TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ed33u; recomp_jump(c, 0x49ed3eu); return; }  /* 0049ed33 JE 0x49ed3e */
    c->eip = 0x49ed33u; recomp_jump(c, 0x49ed35u); return;
}
__attribute__((noinline)) void fn_0049ed35(X86 *RECOMP_CTX c) {
    {   /* 0049ed35 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049ed36 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49ed3bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49ed36u; recomp_jump(c, 0x49ed3bu); return;
}
__attribute__((noinline)) void fn_0049ed3b(X86 *RECOMP_CTX c) {
    {   /* 0049ed3b ADD ESP,0x4 */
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
    c->eip = 0x49ed3bu; recomp_jump(c, 0x49ed3eu); return;
}
__attribute__((noinline)) void fn_0049ed3e(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0049ed3e MOV EAX,ESI */
    {   /* 0049ed40 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049ed41 RET 0x4 */
}
__attribute__((noinline)) void fn_0049ed50(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0049ed50 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 0049ed54 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049ed55 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049ed57 CMP AL,BL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049ed59 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0049ed5a MOV EDI,ECX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[3]));  /* 0049ed5c MOV dword ptr [EDI + 0x4],EBX */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[3]));  /* 0049ed5f MOV dword ptr [EDI + 0x8],EBX */
    wr32(c->r[7], (uint32_t)(0x9fc1a4u));  /* 0049ed62 MOV dword ptr [EDI],0x9fc1a4 */
    wr8((c->r[7] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 0049ed68 MOV byte ptr [EDI + 0xc],AL */
    if (c->eflags_zf) { c->eip = 0x49ed6bu; recomp_jump(c, 0x49edbbu); return; }  /* 0049ed6b JE 0x49edbb */
    c->eip = 0x49ed6bu; recomp_jump(c, 0x49ed6du); return;
}
__attribute__((noinline)) void fn_0049ed6d(X86 *RECOMP_CTX c) {
    {   /* 0049ed6d CMP dword ptr [0xad9c98],EBX */
        uint32_t ad_ = 0xad9c98u;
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
    if (!c->eflags_zf) { c->eip = 0x49ed73u; recomp_jump(c, 0x49edb5u); return; }  /* 0049ed73 JNE 0x49edb5 */
    c->eip = 0x49ed73u; recomp_jump(c, 0x49ed75u); return;
}
__attribute__((noinline)) void fn_0049ed75(X86 *RECOMP_CTX c) {
    {   /* 0049ed75 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049ed76 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49ed78u; recomp_jump(c, 0x49ed80u); return;  /* 0049ed78 JMP 0x49ed80 */
}
__attribute__((noinline)) void fn_0049ed80(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xad9c58u));  /* 0049ed80 MOV ECX,dword ptr [ESI + 0xad9c58] */
    {   /* 0049ed86 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49ed88u; recomp_jump(c, 0x49ed96u); return; }  /* 0049ed88 JE 0x49ed96 */
    c->eip = 0x49ed88u; recomp_jump(c, 0x49ed8au); return;
}
__attribute__((noinline)) void fn_0049ed8a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xad9c58u), (uint32_t)(c->r[3]));  /* 0049ed8a MOV dword ptr [ESI + 0xad9c58],EBX */
    c->r[0] = rd32(c->r[1]);  /* 0049ed90 MOV EAX,dword ptr [ECX] */
    {   /* 0049ed92 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049ed94 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x49ed96u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49ed94u; recomp_jump(c, 0x49ed96u); return;
}
__attribute__((noinline)) void fn_0049ed96(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xad9c5cu));  /* 0049ed96 MOV ECX,dword ptr [ESI + 0xad9c5c] */
    {   /* 0049ed9c CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49ed9eu; recomp_jump(c, 0x49edacu); return; }  /* 0049ed9e JE 0x49edac */
    c->eip = 0x49ed9eu; recomp_jump(c, 0x49eda0u); return;
}
__attribute__((noinline)) void fn_0049eda0(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xad9c5cu), (uint32_t)(c->r[3]));  /* 0049eda0 MOV dword ptr [ESI + 0xad9c5c],EBX */
    c->r[2] = rd32(c->r[1]);  /* 0049eda6 MOV EDX,dword ptr [ECX] */
    {   /* 0049eda8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049edaa CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x49edacu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49edaau; recomp_jump(c, 0x49edacu); return;
}
__attribute__((noinline)) void fn_0049edac(X86 *RECOMP_CTX c) {
    {   /* 0049edac ADD ESI,0x8 */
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
    {   /* 0049edaf CMP ESI,0x40 */
        uint32_t a_ = c->r[6], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x49edb2u; recomp_jump(c, 0x49ed80u); return; }  /* 0049edb2 JB 0x49ed80 */
    c->eip = 0x49edb2u; recomp_jump(c, 0x49edb4u); return;
}
__attribute__((noinline)) void fn_0049edb4(X86 *RECOMP_CTX c) {
    {   /* 0049edb4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x49edb4u; recomp_jump(c, 0x49edb5u); return;
}
__attribute__((noinline)) void fn_0049edb5(X86 *RECOMP_CTX c) {
    {   /* 0049edb5 INC dword ptr [0xad9c98] */
        uint32_t ad_ = 0xad9c98u;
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
    c->eip = 0x49edb5u; recomp_jump(c, 0x49edbbu); return;
}
__attribute__((noinline)) void fn_0049edbb(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0049edbb MOV EAX,EDI */
    {   /* 0049edbd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049edbe POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049edbf RET 0x4 */
}
__attribute__((noinline)) void fn_0049edd0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0049edd0 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 0049edd4 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49edd6u; recomp_jump(c, 0x49edddu); return; }  /* 0049edd6 JNE 0x49eddd */
    c->eip = 0x49edd6u; recomp_jump(c, 0x49edd8u); return;
}
__attribute__((noinline)) void fn_0049edd8(X86 *RECOMP_CTX c) {
    {   /* 0049edd8 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049edda RET 0x4 */
}
__attribute__((noinline)) void fn_0049eddd(X86 *RECOMP_CTX c) {
    {   /* 0049eddd ADD ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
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
    c->r[0] = c->r[1];  /* 0049ede0 MOV EAX,ECX */
    if (c->eflags_zf) { c->eip = 0x49ede2u; recomp_jump(c, 0x49edefu); return; }  /* 0049ede2 JE 0x49edef */
    c->eip = 0x49ede2u; recomp_jump(c, 0x49ede4u); return;
}
__attribute__((noinline)) void fn_0049ede4(X86 *RECOMP_CTX c) {
    {   /* 0049ede4 CMP dword ptr [EAX],EDX */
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
    if (c->eflags_zf) { c->eip = 0x49ede6u; recomp_jump(c, 0x49edf5u); return; }  /* 0049ede6 JE 0x49edf5 */
    c->eip = 0x49ede6u; recomp_jump(c, 0x49ede8u); return;
}
__attribute__((noinline)) void fn_0049ede8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0049ede8 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0049edeb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49ededu; recomp_jump(c, 0x49ede4u); return; }  /* 0049eded JNE 0x49ede4 */
    c->eip = 0x49ededu; recomp_jump(c, 0x49edefu); return;
}
__attribute__((noinline)) void fn_0049edef(X86 *RECOMP_CTX c) {
    {   /* 0049edef PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049edf0 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x49edf5u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x49edf0u; recomp_jump(c, 0x49edf5u); return;
}
__attribute__((noinline)) void fn_0049edf5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049edf5 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049edf7 RET 0x4 */
}
__attribute__((noinline)) void fn_0049ee00(X86 *RECOMP_CTX c) {
    {   /* 0049ee00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0049ee01 MOV ESI,ECX */
    {   /* 0049ee03 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0049ee04 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0049ee07 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ee09u; recomp_jump(c, 0x49ee4fu); return; }  /* 0049ee09 JE 0x49ee4f */
    c->eip = 0x49ee09u; recomp_jump(c, 0x49ee0bu); return;
}
__attribute__((noinline)) void fn_0049ee0b(X86 *RECOMP_CTX c) {
    c->eip = 0x49ee0bu; recomp_jump(c, 0x49ee10u); return;  /* 0049ee0b JMP 0x49ee10 */
}
__attribute__((noinline)) void fn_0049ee10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0049ee10 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0049ee13 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ee15u; recomp_jump(c, 0x49ee2du); return; }  /* 0049ee15 JE 0x49ee2d */
    c->eip = 0x49ee15u; recomp_jump(c, 0x49ee17u); return;
}
__attribute__((noinline)) void fn_0049ee17(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0049ee17 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0049ee1a MOV dword ptr [ESI + 0x8],ECX */
    c->r[2] = rd32(c->r[0]);  /* 0049ee1d MOV EDX,dword ptr [EAX] */
    {   /* 0049ee1f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0049ee20 MOV dword ptr [ESI + 0x4],EDX */
    {   /* 0049ee23 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49ee28u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x49ee23u; recomp_jump(c, 0x49ee28u); return;
}
__attribute__((noinline)) void fn_0049ee28(X86 *RECOMP_CTX c) {
    {   /* 0049ee28 ADD ESP,0x4 */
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
    c->eip = 0x49ee2bu; recomp_jump(c, 0x49ee34u); return;  /* 0049ee2b JMP 0x49ee34 */
}
__attribute__((noinline)) void fn_0049ee2d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(0x0u));  /* 0049ee2d MOV dword ptr [ESI + 0x4],0x0 */
    c->eip = 0x49ee2du; recomp_jump(c, 0x49ee34u); return;
}
__attribute__((noinline)) void fn_0049ee34(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0xcu))) & 0xffu);  /* 0049ee34 MOV AL,byte ptr [ESI + 0xc] */
    {   /* 0049ee37 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ee39u; recomp_jump(c, 0x49ee48u); return; }  /* 0049ee39 JE 0x49ee48 */
    c->eip = 0x49ee39u; recomp_jump(c, 0x49ee3bu); return;
}
__attribute__((noinline)) void fn_0049ee3b(X86 *RECOMP_CTX c) {
    {   /* 0049ee3b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ee3du; recomp_jump(c, 0x49ee48u); return; }  /* 0049ee3d JE 0x49ee48 */
    c->eip = 0x49ee3du; recomp_jump(c, 0x49ee3fu); return;
}
__attribute__((noinline)) void fn_0049ee3f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0049ee3f MOV EAX,dword ptr [EDI] */
    {   /* 0049ee41 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0049ee43 MOV ECX,EDI */
    {   /* 0049ee45 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x49ee48u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49ee45u; recomp_jump(c, 0x49ee48u); return;
}
__attribute__((noinline)) void fn_0049ee48(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0049ee48 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0049ee4b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49ee4du; recomp_jump(c, 0x49ee10u); return; }  /* 0049ee4d JNE 0x49ee10 */
    c->eip = 0x49ee4du; recomp_jump(c, 0x49ee4fu); return;
}
__attribute__((noinline)) void fn_0049ee4f(X86 *RECOMP_CTX c) {
    {   /* 0049ee4f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049ee50 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049ee51 RET */
}
__attribute__((noinline)) void fn_0049ee60(X86 *RECOMP_CTX c) {
    {   /* 0049ee60 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ee62u; recomp_jump(c, 0x49ee82u); return; }  /* 0049ee62 JE 0x49ee82 */
    c->eip = 0x49ee62u; recomp_jump(c, 0x49ee64u); return;
}
__attribute__((noinline)) void fn_0049ee64(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0x4u);  /* 0049ee64 LEA EAX,dword ptr [ECX + 0x4] */
    {   /* 0049ee67 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ee69u; recomp_jump(c, 0x49ee82u); return; }  /* 0049ee69 JE 0x49ee82 */
    c->eip = 0x49ee69u; recomp_jump(c, 0x49ee6bu); return;
}
__attribute__((noinline)) void fn_0049ee6b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0049ee6b MOV EDX,dword ptr [ESP + 0x4] */
    ;  /* 0049ee6f NOP */
    c->eip = 0x49ee6fu; recomp_jump(c, 0x49ee70u); return;
}
__attribute__((noinline)) void fn_0049ee70(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0049ee70 MOV ECX,dword ptr [EAX] */
    {   /* 0049ee72 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ee74u; recomp_jump(c, 0x49ee7bu); return; }  /* 0049ee74 JE 0x49ee7b */
    c->eip = 0x49ee74u; recomp_jump(c, 0x49ee76u); return;
}
__attribute__((noinline)) void fn_0049ee76(X86 *RECOMP_CTX c) {
    {   /* 0049ee76 CMP dword ptr [ECX + 0xc],EDX */
        uint32_t ad_ = (c->r[1] + 0xcu);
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
    if (c->eflags_zf) { c->eip = 0x49ee79u; recomp_jump(c, 0x49ee87u); return; }  /* 0049ee79 JE 0x49ee87 */
    c->eip = 0x49ee79u; recomp_jump(c, 0x49ee7bu); return;
}
__attribute__((noinline)) void fn_0049ee7b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0049ee7b MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0049ee7e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49ee80u; recomp_jump(c, 0x49ee70u); return; }  /* 0049ee80 JNE 0x49ee70 */
    c->eip = 0x49ee80u; recomp_jump(c, 0x49ee82u); return;
}
__attribute__((noinline)) void fn_0049ee82(X86 *RECOMP_CTX c) {
    {   /* 0049ee82 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049ee84 RET 0x4 */
}
__attribute__((noinline)) void fn_0049ee87(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0049ee87 MOV EAX,dword ptr [EAX] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049ee89 RET 0x4 */
}
__attribute__((noinline)) void fn_0049ee90(X86 *RECOMP_CTX c) {
    {   /* 0049ee90 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49ee92u; recomp_jump(c, 0x49ee99u); return; }  /* 0049ee92 JE 0x49ee99 */
    c->eip = 0x49ee92u; recomp_jump(c, 0x49ee94u); return;
}
__attribute__((noinline)) void fn_0049ee94(X86 *RECOMP_CTX c) {
    {   /* 0049ee94 ADD ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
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
    c->eip = 0x49ee97u; recomp_jump(c, 0x49ee9bu); return;  /* 0049ee97 JMP 0x49ee9b */
}
__attribute__((noinline)) void fn_0049ee99(X86 *RECOMP_CTX c) {
    {   /* 0049ee99 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49ee99u; recomp_jump(c, 0x49ee9bu); return;
}
__attribute__((noinline)) void fn_0049ee9b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0049ee9b MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0049ee9f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49eea1u; recomp_jump(c, 0x49eea8u); return; }  /* 0049eea1 JE 0x49eea8 */
    c->eip = 0x49eea1u; recomp_jump(c, 0x49eea3u); return;
}
__attribute__((noinline)) void fn_0049eea3(X86 *RECOMP_CTX c) {
    {   /* 0049eea3 ADD EAX,0x4 */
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
    c->eip = 0x49eea6u; recomp_jump(c, 0x49eeaau); return;  /* 0049eea6 JMP 0x49eeaa */
}
__attribute__((noinline)) void fn_0049eea8(X86 *RECOMP_CTX c) {
    {   /* 0049eea8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49eea8u; recomp_jump(c, 0x49eeaau); return;
}
__attribute__((noinline)) void fn_0049eeaa(X86 *RECOMP_CTX c) {
    {   /* 0049eeaa TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49eeacu; recomp_jump(c, 0x49eed9u); return; }  /* 0049eeac JE 0x49eed9 */
    c->eip = 0x49eeacu; recomp_jump(c, 0x49eeaeu); return;
}
__attribute__((noinline)) void fn_0049eeae(X86 *RECOMP_CTX c) {
    {   /* 0049eeae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49eeb0u; recomp_jump(c, 0x49eed9u); return; }  /* 0049eeb0 JE 0x49eed9 */
    c->eip = 0x49eeb0u; recomp_jump(c, 0x49eeb2u); return;
}
__attribute__((noinline)) void fn_0049eeb2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0049eeb2 MOV EDX,dword ptr [ECX] */
    {   /* 0049eeb4 CMP EDX,dword ptr [EAX] */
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
    if (!c->eflags_zf) { c->eip = 0x49eeb6u; recomp_jump(c, 0x49eecfu); return; }  /* 0049eeb6 JNE 0x49eecf */
    c->eip = 0x49eeb6u; recomp_jump(c, 0x49eeb8u); return;
}
__attribute__((noinline)) void fn_0049eeb8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0049eeb8 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0049eebb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0049eebd MOV EAX,dword ptr [EAX + 0x4] */
    if (c->eflags_zf) { c->eip = 0x49eec0u; recomp_jump(c, 0x49eecbu); return; }  /* 0049eec0 JE 0x49eecb */
    c->eip = 0x49eec0u; recomp_jump(c, 0x49eec2u); return;
}
__attribute__((noinline)) void fn_0049eec2(X86 *RECOMP_CTX c) {
    {   /* 0049eec2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49eec4u; recomp_jump(c, 0x49eeb2u); return; }  /* 0049eec4 JNE 0x49eeb2 */
    c->eip = 0x49eec4u; recomp_jump(c, 0x49eec6u); return;
}
__attribute__((noinline)) void fn_0049eec6(X86 *RECOMP_CTX c) {
    {   /* 0049eec6 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049eec8 RET 0x4 */
}
__attribute__((noinline)) void fn_0049eecb(X86 *RECOMP_CTX c) {
    {   /* 0049eecb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49eecdu; recomp_jump(c, 0x49eed4u); return; }  /* 0049eecd JE 0x49eed4 */
    c->eip = 0x49eecdu; recomp_jump(c, 0x49eecfu); return;
}
__attribute__((noinline)) void fn_0049eecf(X86 *RECOMP_CTX c) {
    {   /* 0049eecf XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049eed1 RET 0x4 */
}
__attribute__((noinline)) void fn_0049eed4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0049eed4 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049eed6 RET 0x4 */
}
__attribute__((noinline)) void fn_0049eed9(X86 *RECOMP_CTX c) {
    {   /* 0049eed9 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0049eedb RET 0x4 */
}
__attribute__((noinline)) void fn_0049eee0(X86 *RECOMP_CTX c) {
    {   /* 0049eee0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049eee2 PUSH 0x978efb */
        uint32_t v_ = 0x978efbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0049eee7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0049eeed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0049eeee MOV dword ptr FS:[0x0],ESP */
    {   /* 0049eef5 SUB ESP,0x18 */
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
    {   /* 0049eef8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049eef9 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049eefb CMP ECX,EBX */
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
    {   /* 0049eefd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049eefe PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049eeff PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x17u), (uint8_t)((uint8_t)c->r[3]));  /* 0049ef00 MOV byte ptr [ESP + 0x17],BL */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0049ef04 MOV dword ptr [ESP + 0x20],EBX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 0049ef08 MOV dword ptr [ESP + 0x24],EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0049ef0c MOV dword ptr [ESP + 0x1c],EBX */
    if (c->eflags_zf) { c->eip = 0x49ef10u; recomp_jump(c, 0x49ef17u); return; }  /* 0049ef10 JE 0x49ef17 */
    c->eip = 0x49ef10u; recomp_jump(c, 0x49ef12u); return;
}
__attribute__((noinline)) void fn_0049ef12(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[1] + 0x4u);  /* 0049ef12 LEA EBP,dword ptr [ECX + 0x4] */
    c->eip = 0x49ef15u; recomp_jump(c, 0x49ef19u); return;  /* 0049ef15 JMP 0x49ef19 */
}
__attribute__((noinline)) void fn_0049ef17(X86 *RECOMP_CTX c) {
    {   /* 0049ef17 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x49ef17u; recomp_jump(c, 0x49ef19u); return;
}
__attribute__((noinline)) void fn_0049ef19(X86 *RECOMP_CTX c) {
    {   /* 0049ef19 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049ef1b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49ef20u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x49ef1bu; recomp_jump(c, 0x49ef20u); return;
}
__attribute__((noinline)) void fn_0049ef20(X86 *RECOMP_CTX c) {
    {   /* 0049ef20 ADD ESP,0x4 */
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
    {   /* 0049ef23 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49ef25u; recomp_jump(c, 0x49ef3cu); return; }  /* 0049ef25 JE 0x49ef3c */
    c->eip = 0x49ef25u; recomp_jump(c, 0x49ef27u); return;
}
__attribute__((noinline)) void fn_0049ef27(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0049ef27 MOV dword ptr [EAX + 0x4],EBX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[3]));  /* 0049ef2a MOV dword ptr [EAX + 0x8],EBX */
    wr32(c->r[0], (uint32_t)(0x9fc1a4u));  /* 0049ef2d MOV dword ptr [EAX],0x9fc1a4 */
    wr8((c->r[0] + 0xcu), (uint8_t)((uint8_t)c->r[3]));  /* 0049ef33 MOV byte ptr [EAX + 0xc],BL */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0049ef36 MOV dword ptr [ESP + 0x18],EAX */
    c->eip = 0x49ef3au; recomp_jump(c, 0x49ef40u); return;  /* 0049ef3a JMP 0x49ef40 */
}
__attribute__((noinline)) void fn_0049ef3c(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0049ef3c MOV dword ptr [ESP + 0x18],EBX */
    c->eip = 0x49ef3cu; recomp_jump(c, 0x49ef40u); return;
}
__attribute__((noinline)) void fn_0049ef40(X86 *RECOMP_CTX c) {
    {   /* 0049ef40 CMP EBP,EBX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(0xffffffffu));  /* 0049ef42 MOV dword ptr [ESP + 0x30],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x49ef4au; recomp_jump(c, 0x49efecu); return; }  /* 0049ef4a JE 0x49efec */
    c->eip = 0x49ef4au; recomp_jump(c, 0x49ef50u); return;
}
__attribute__((noinline)) void fn_0049ef50(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[5]);  /* 0049ef50 MOV EDI,dword ptr [EBP] */
    {   /* 0049ef53 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49ef55u; recomp_jump(c, 0x49efecu); return; }  /* 0049ef55 JE 0x49efec */
    c->eip = 0x49ef55u; recomp_jump(c, 0x49ef5bu); return;
}
__attribute__((noinline)) void fn_0049ef5b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0049ef5b MOV EAX,dword ptr [EDI + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 0049ef5e SHR EAX,0x5 */
    {   /* 0049ef61 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49ef63u; recomp_jump(c, 0x49efe1u); return; }  /* 0049ef63 JNE 0x49efe1 */
    c->eip = 0x49ef63u; recomp_jump(c, 0x49ef65u); return;
}
__attribute__((noinline)) void fn_0049ef65(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0049ef65 MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 0049ef69 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49ef6bu; recomp_jump(c, 0x49ef72u); return; }  /* 0049ef6b JE 0x49ef72 */
    c->eip = 0x49ef6bu; recomp_jump(c, 0x49ef6du); return;
}
__attribute__((noinline)) void fn_0049ef6d(X86 *RECOMP_CTX c) {
    {   /* 0049ef6d CMP EAX,dword ptr [EDI + 0x20] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[7] + 0x20u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49ef70u; recomp_jump(c, 0x49efe1u); return; }  /* 0049ef70 JNE 0x49efe1 */
    c->eip = 0x49ef70u; recomp_jump(c, 0x49ef72u); return;
}
__attribute__((noinline)) void fn_0049ef72(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 0049ef72 MOV EDX,dword ptr [ESP + 0x38] */
    c->r[1] = rd32((c->r[7] + 0x18u));  /* 0049ef76 MOV ECX,dword ptr [EDI + 0x18] */
    {   /* 0049ef79 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049ef7a CALL 0x49d050 */
        c->r[4] -= 4; wr32(c->r[4], 0x49ef7fu);
        recomp_call(c, 0x49d050u);
    }
    c->eip = 0x49ef7au; recomp_jump(c, 0x49ef7fu); return;
}
__attribute__((noinline)) void fn_0049ef7f(X86 *RECOMP_CTX c) {
    {   /* 0049ef7f CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49ef81u; recomp_jump(c, 0x49efe1u); return; }  /* 0049ef81 JE 0x49efe1 */
    c->eip = 0x49ef81u; recomp_jump(c, 0x49ef83u); return;
}
__attribute__((noinline)) void fn_0049ef83(X86 *RECOMP_CTX c) {
    {   /* 0049ef83 CMP byte ptr [EAX + 0x5],BL */
        uint32_t ad_ = (c->r[0] + 0x5u);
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
    if (!c->eflags_zf) { c->eip = 0x49ef86u; recomp_jump(c, 0x49efe1u); return; }  /* 0049ef86 JNE 0x49efe1 */
    c->eip = 0x49ef86u; recomp_jump(c, 0x49ef88u); return;
}
__attribute__((noinline)) void fn_0049ef88(X86 *RECOMP_CTX c) {
    {   /* 0049ef88 CMP dword ptr [ESP + 0x3c],EBX */
        uint32_t ad_ = (c->r[4] + 0x3cu);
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
    if (c->eflags_zf) { c->eip = 0x49ef8cu; recomp_jump(c, 0x49efbeu); return; }  /* 0049ef8c JE 0x49efbe */
    c->eip = 0x49ef8cu; recomp_jump(c, 0x49ef8eu); return;
}
__attribute__((noinline)) void fn_0049ef8e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x1cu));  /* 0049ef8e MOV ESI,dword ptr [EDI + 0x1c] */
    {   /* 0049ef91 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49ef93u; recomp_jump(c, 0x49efe1u); return; }  /* 0049ef93 JE 0x49efe1 */
    c->eip = 0x49ef93u; recomp_jump(c, 0x49ef95u); return;
}
__attribute__((noinline)) void fn_0049ef95(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0049ef95 MOV ECX,dword ptr [ESI] */
    {   /* 0049ef97 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49ef99u; recomp_jump(c, 0x49efe1u); return; }  /* 0049ef99 JE 0x49efe1 */
    c->eip = 0x49ef99u; recomp_jump(c, 0x49ef9bu); return;
}
__attribute__((noinline)) void fn_0049ef9b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0049ef9b MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 0049ef9f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049efa0 CALL 0x49fd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x49efa5u);
        recomp_call(c, 0x49fd20u);
    }
    c->eip = 0x49efa0u; recomp_jump(c, 0x49efa5u); return;
}
__attribute__((noinline)) void fn_0049efa5(X86 *RECOMP_CTX c) {
    {   /* 0049efa5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49efa7u; recomp_jump(c, 0x49efb2u); return; }  /* 0049efa7 JNE 0x49efb2 */
    c->eip = 0x49efa7u; recomp_jump(c, 0x49efa9u); return;
}
__attribute__((noinline)) void fn_0049efa9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0049efa9 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0049efac CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x49efaeu; recomp_jump(c, 0x49ef95u); return; }  /* 0049efae JNE 0x49ef95 */
    c->eip = 0x49efaeu; recomp_jump(c, 0x49efb0u); return;
}
__attribute__((noinline)) void fn_0049efb0(X86 *RECOMP_CTX c) {
    c->eip = 0x49efb0u; recomp_jump(c, 0x49efe1u); return;  /* 0049efb0 JMP 0x49efe1 */
}
__attribute__((noinline)) void fn_0049efb2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0049efb2 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0049efb6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049efb7 CALL 0x49edd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49efbcu);
        recomp_call(c, 0x49edd0u);
    }
    c->eip = 0x49efb7u; recomp_jump(c, 0x49efbcu); return;
}
__attribute__((noinline)) void fn_0049efbc(X86 *RECOMP_CTX c) {
    c->eip = 0x49efbcu; recomp_jump(c, 0x49efe1u); return;  /* 0049efbc JMP 0x49efe1 */
}
__attribute__((noinline)) void fn_0049efbe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0049efbe MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0049efc2 ADD ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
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
    c->r[0] = c->r[1];  /* 0049efc5 MOV EAX,ECX */
    {   /* 0049efc7 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49efc9u; recomp_jump(c, 0x49efdbu); return; }  /* 0049efc9 JE 0x49efdb */
    c->eip = 0x49efc9u; recomp_jump(c, 0x49efcbu); return;
}
__attribute__((noinline)) void fn_0049efcb(X86 *RECOMP_CTX c) {
    c->eip = 0x49efcbu; recomp_jump(c, 0x49efd0u); return;  /* 0049efcb JMP 0x49efd0 */
}
__attribute__((noinline)) void fn_0049efd0(X86 *RECOMP_CTX c) {
    {   /* 0049efd0 CMP dword ptr [EAX],EDI */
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
    if (c->eflags_zf) { c->eip = 0x49efd2u; recomp_jump(c, 0x49efe1u); return; }  /* 0049efd2 JE 0x49efe1 */
    c->eip = 0x49efd2u; recomp_jump(c, 0x49efd4u); return;
}
__attribute__((noinline)) void fn_0049efd4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0049efd4 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0049efd7 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x49efd9u; recomp_jump(c, 0x49efd0u); return; }  /* 0049efd9 JNE 0x49efd0 */
    c->eip = 0x49efd9u; recomp_jump(c, 0x49efdbu); return;
}
__attribute__((noinline)) void fn_0049efdb(X86 *RECOMP_CTX c) {
    {   /* 0049efdb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049efdc CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x49efe1u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x49efdcu; recomp_jump(c, 0x49efe1u); return;
}
__attribute__((noinline)) void fn_0049efe1(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 0049efe1 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 0049efe4 CMP EBP,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x49efe6u; recomp_jump(c, 0x49ef50u); return; }  /* 0049efe6 JNE 0x49ef50 */
    c->eip = 0x49efe6u; recomp_jump(c, 0x49efecu); return;
}
__attribute__((noinline)) void fn_0049efec(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x38u));  /* 0049efec MOV EBP,dword ptr [ESP + 0x38] */
    c->r[6] = rd32((c->r[5] * 8u + 0xad9c58u));  /* 0049eff0 MOV ESI,dword ptr [EBP*0x8 + 0xad9c58] */
    {   /* 0049eff7 CMP ESI,EBX */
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
    c->r[7] = (c->r[5] * 8u + 0xad9c58u);  /* 0049eff9 LEA EDI,dword ptr [EBP*0x8 + 0xad9c58] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[7]));  /* 0049f000 MOV dword ptr [ESP + 0x40],EDI */
    if (c->eflags_zf) { c->eip = 0x49f004u; recomp_jump(c, 0x49f05cu); return; }  /* 0049f004 JE 0x49f05c */
    c->eip = 0x49f004u; recomp_jump(c, 0x49f006u); return;
}
__attribute__((noinline)) void fn_0049f006(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] * 8u + 0xad9c5cu));  /* 0049f006 MOV ECX,dword ptr [EBP*0x8 + 0xad9c5c] */
    {   /* 0049f00d CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49f00fu; recomp_jump(c, 0x49f04eu); return; }  /* 0049f00f JE 0x49f04e */
    c->eip = 0x49f00fu; recomp_jump(c, 0x49f011u); return;
}
__attribute__((noinline)) void fn_0049f011(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0049f011 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0049f015 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f016 CALL 0x49ee90 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f01bu);
        recomp_call(c, 0x49ee90u);
    }
    c->eip = 0x49f016u; recomp_jump(c, 0x49f01bu); return;
}
__attribute__((noinline)) void fn_0049f01b(X86 *RECOMP_CTX c) {
    {   /* 0049f01b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f01du; recomp_jump(c, 0x49f04eu); return; }  /* 0049f01d JE 0x49f04e */
    c->eip = 0x49f01du; recomp_jump(c, 0x49f01fu); return;
}
__attribute__((noinline)) void fn_0049f01f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0049f01f MOV ESI,dword ptr [ESP + 0x18] */
    c->r[1] = (c->r[6] + 0x4u);  /* 0049f023 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0049f026 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f02bu);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x49f026u; recomp_jump(c, 0x49f02bu); return;
}
__attribute__((noinline)) void fn_0049f02b(X86 *RECOMP_CTX c) {
    {   /* 0049f02b CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49f02du; recomp_jump(c, 0x49f037u); return; }  /* 0049f02d JE 0x49f037 */
    c->eip = 0x49f02du; recomp_jump(c, 0x49f02fu); return;
}
__attribute__((noinline)) void fn_0049f02f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0049f02f MOV EAX,dword ptr [ESI] */
    {   /* 0049f031 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049f033 MOV ECX,ESI */
    {   /* 0049f035 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x49f037u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49f035u; recomp_jump(c, 0x49f037u); return;
}
__attribute__((noinline)) void fn_0049f037(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0049f037 MOV EAX,dword ptr [EDI] */
    {   /* 0049f039 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049f03a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049f03b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0049f03c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0049f03d MOV ECX,dword ptr [ESP + 0x18] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0049f041 MOV dword ptr FS:[0x0],ECX */
    {   /* 0049f048 ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0049f04b RET 0xc */
}
__attribute__((noinline)) void fn_0049f04e(X86 *RECOMP_CTX c) {
    {   /* 0049f04e CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49f050u; recomp_jump(c, 0x49f05cu); return; }  /* 0049f050 JE 0x49f05c */
    c->eip = 0x49f050u; recomp_jump(c, 0x49f052u); return;
}
__attribute__((noinline)) void fn_0049f052(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[3]));  /* 0049f052 MOV dword ptr [EDI],EBX */
    c->r[2] = rd32(c->r[6]);  /* 0049f054 MOV EDX,dword ptr [ESI] */
    {   /* 0049f056 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0049f058 MOV ECX,ESI */
    {   /* 0049f05a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x49f05cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49f05au; recomp_jump(c, 0x49f05cu); return;
}
__attribute__((noinline)) void fn_0049f05c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] * 8u + 0xad9c5cu));  /* 0049f05c MOV ECX,dword ptr [EBP*0x8 + 0xad9c5c] */
    {   /* 0049f063 CMP ECX,EBX */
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
    c->r[6] = (c->r[5] * 8u + 0xad9c5cu);  /* 0049f065 LEA ESI,dword ptr [EBP*0x8 + 0xad9c5c] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[6]));  /* 0049f06c MOV dword ptr [ESP + 0x3c],ESI */
    if (c->eflags_zf) { c->eip = 0x49f070u; recomp_jump(c, 0x49f07au); return; }  /* 0049f070 JE 0x49f07a */
    c->eip = 0x49f070u; recomp_jump(c, 0x49f072u); return;
}
__attribute__((noinline)) void fn_0049f072(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 0049f072 MOV dword ptr [ESI],EBX */
    c->r[0] = rd32(c->r[1]);  /* 0049f074 MOV EAX,dword ptr [ECX] */
    {   /* 0049f076 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f078 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x49f07au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49f078u; recomp_jump(c, 0x49f07au); return;
}
__attribute__((noinline)) void fn_0049f07a(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0049f07a MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 0049f07e CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49f080u; recomp_jump(c, 0x49f197u); return; }  /* 0049f080 JE 0x49f197 */
    c->eip = 0x49f080u; recomp_jump(c, 0x49f086u); return;
}
__attribute__((noinline)) void fn_0049f086(X86 *RECOMP_CTX c) {
    {   /* 0049f086 ADD EBP,0x4 */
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
    c->r[7] = c->r[5];  /* 0049f089 MOV EDI,EBP */
    {   /* 0049f08b CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49f08du; recomp_jump(c, 0x49f186u); return; }  /* 0049f08d JE 0x49f186 */
    c->eip = 0x49f08du; recomp_jump(c, 0x49f093u); return;
}
__attribute__((noinline)) void fn_0049f093(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0049f093 MOV EAX,dword ptr [EDI] */
    {   /* 0049f095 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49f097u; recomp_jump(c, 0x49f131u); return; }  /* 0049f097 JE 0x49f131 */
    c->eip = 0x49f097u; recomp_jump(c, 0x49f09du); return;
}
__attribute__((noinline)) void fn_0049f09d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0049f09d MOV ECX,dword ptr [ESP + 0x38] */
    c->r[0] = rd32((c->r[0] + 0x18u));  /* 0049f0a1 MOV EAX,dword ptr [EAX + 0x18] */
    {   /* 0049f0a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0049f0a5 MOV ECX,EAX */
    {   /* 0049f0a7 CALL 0x49d050 */
        c->r[4] -= 4; wr32(c->r[4], 0x49f0acu);
        recomp_call(c, 0x49d050u);
    }
    c->eip = 0x49f0a7u; recomp_jump(c, 0x49f0acu); return;
}
__attribute__((noinline)) void fn_0049f0ac(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0049f0ac MOV ESI,EAX */
    {   /* 0049f0ae CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49f0b0u; recomp_jump(c, 0x49f122u); return; }  /* 0049f0b0 JE 0x49f122 */
    c->eip = 0x49f0b0u; recomp_jump(c, 0x49f0b2u); return;
}
__attribute__((noinline)) void fn_0049f0b2(X86 *RECOMP_CTX c) {
    {   /* 0049f0b2 CMP byte ptr [ESI + 0x4],BL */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x49f0b5u; recomp_jump(c, 0x49f0e4u); return; }  /* 0049f0b5 JE 0x49f0e4 */
    c->eip = 0x49f0b5u; recomp_jump(c, 0x49f0b7u); return;
}
__attribute__((noinline)) void fn_0049f0b7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0049f0b7 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0049f0bb CMP ECX,EBX */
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
    wr8((c->r[4] + 0x17u), (uint8_t)(0x1u));  /* 0049f0bd MOV byte ptr [ESP + 0x17],0x1 */
    if (c->eflags_zf) { c->eip = 0x49f0c2u; recomp_jump(c, 0x49f0ceu); return; }  /* 0049f0c2 JE 0x49f0ce */
    c->eip = 0x49f0c2u; recomp_jump(c, 0x49f0c4u); return;
}
__attribute__((noinline)) void fn_0049f0c4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0049f0c4 MOV EDX,dword ptr [ECX] */
    {   /* 0049f0c6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f0c8 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x49f0cau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49f0c8u; recomp_jump(c, 0x49f0cau); return;
}
__attribute__((noinline)) void fn_0049f0ca(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0049f0ca MOV dword ptr [ESP + 0x1c],EBX */
    c->eip = 0x49f0cau; recomp_jump(c, 0x49f0ceu); return;
}
__attribute__((noinline)) void fn_0049f0ce(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint32_t)(rd8((c->r[6] + 0x6u)))) & 0xffffu);  /* 0049f0ce MOVZX AX,byte ptr [ESI + 0x6] */
    {   /* 0049f0d3 CMP AX,word ptr [ESP + 0x20] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[4] + 0x20u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x49f0d8u; recomp_jump(c, 0x49f122u); return; }  /* 0049f0d8 JBE 0x49f122 */
    c->eip = 0x49f0d8u; recomp_jump(c, 0x49f0dau); return;
}
__attribute__((noinline)) void fn_0049f0da(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[6]));  /* 0049f0da MOV dword ptr [ESP + 0x24],ESI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0049f0de MOV dword ptr [ESP + 0x20],EAX */
    c->eip = 0x49f0e2u; recomp_jump(c, 0x49f122u); return;  /* 0049f0e2 JMP 0x49f122 */
}
__attribute__((noinline)) void fn_0049f0e4(X86 *RECOMP_CTX c) {
    {   /* 0049f0e4 CMP byte ptr [ESP + 0x17],BL */
        uint32_t ad_ = (c->r[4] + 0x17u);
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
    if (!c->eflags_zf) { c->eip = 0x49f0e8u; recomp_jump(c, 0x49f122u); return; }  /* 0049f0e8 JNE 0x49f122 */
    c->eip = 0x49f0e8u; recomp_jump(c, 0x49f0eau); return;
}
__attribute__((noinline)) void fn_0049f0ea(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0049f0ea MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0049f0ee CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49f0f0u; recomp_jump(c, 0x49f117u); return; }  /* 0049f0f0 JE 0x49f117 */
    c->eip = 0x49f0f0u; recomp_jump(c, 0x49f0f2u); return;
}
__attribute__((noinline)) void fn_0049f0f2(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[5];  /* 0049f0f2 MOV EAX,EBP */
    {   /* 0049f0f4 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049f0f6 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x49f0f8u; recomp_jump(c, 0x49f10cu); return; }  /* 0049f0f8 JE 0x49f10c */
    c->eip = 0x49f0f8u; recomp_jump(c, 0x49f0fau); return;
}
__attribute__((noinline)) void fn_0049f0fa(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0049f0fa LEA EBX,dword ptr [EBX] */
    c->eip = 0x49f0fau; recomp_jump(c, 0x49f100u); return;
}
__attribute__((noinline)) void fn_0049f100(X86 *RECOMP_CTX c) {
    {   /* 0049f100 CMP dword ptr [EAX],EBX */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x49f102u; recomp_jump(c, 0x49f105u); return; }  /* 0049f102 JE 0x49f105 */
    c->eip = 0x49f102u; recomp_jump(c, 0x49f104u); return;
}
__attribute__((noinline)) void fn_0049f104(X86 *RECOMP_CTX c) {
    {   /* 0049f104 INC ECX */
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
    c->eip = 0x49f104u; recomp_jump(c, 0x49f105u); return;
}
__attribute__((noinline)) void fn_0049f105(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0049f105 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0049f108 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x49f10au; recomp_jump(c, 0x49f100u); return; }  /* 0049f10a JNE 0x49f100 */
    c->eip = 0x49f10au; recomp_jump(c, 0x49f10cu); return;
}
__attribute__((noinline)) void fn_0049f10c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[2]);  /* 0049f10c MOV EAX,dword ptr [EDX] */
    {   /* 0049f10e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049f10f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[2];  /* 0049f110 MOV ECX,EDX */
    {   /* 0049f112 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x49f115u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x49f112u; recomp_jump(c, 0x49f115u); return;
}
__attribute__((noinline)) void fn_0049f115(X86 *RECOMP_CTX c) {
    c->eip = 0x49f115u; recomp_jump(c, 0x49f122u); return;  /* 0049f115 JMP 0x49f122 */
}
bool unit_0049d01a(X86* c, uint32_t va) {
    switch (va) {
    case 0x49d01a: fn_0049d01a(c); return true;
    case 0x49d02a: fn_0049d02a(c); return true;
    case 0x49d02f: fn_0049d02f(c); return true;
    case 0x49d035: fn_0049d035(c); return true;
    case 0x49d03c: fn_0049d03c(c); return true;
    case 0x49d040: fn_0049d040(c); return true;
    case 0x49d048: fn_0049d048(c); return true;
    case 0x49d04a: fn_0049d04a(c); return true;
    case 0x49d050: fn_0049d050(c); return true;
    case 0x49d059: fn_0049d059(c); return true;
    case 0x49d060: fn_0049d060(c); return true;
    case 0x49d066: fn_0049d066(c); return true;
    case 0x49d06d: fn_0049d06d(c); return true;
    case 0x49d071: fn_0049d071(c); return true;
    case 0x49d078: fn_0049d078(c); return true;
    case 0x49d080: fn_0049d080(c); return true;
    case 0x49d090: fn_0049d090(c); return true;
    case 0x49d097: fn_0049d097(c); return true;
    case 0x49d09d: fn_0049d09d(c); return true;
    case 0x49d0a2: fn_0049d0a2(c); return true;
    case 0x49d0a6: fn_0049d0a6(c); return true;
    case 0x49d0a8: fn_0049d0a8(c); return true;
    case 0x49d0b0: fn_0049d0b0(c); return true;
    case 0x49d0c0: fn_0049d0c0(c); return true;
    case 0x49d0d1: fn_0049d0d1(c); return true;
    case 0x49d0d8: fn_0049d0d8(c); return true;
    case 0x49d0df: fn_0049d0df(c); return true;
    case 0x49d0ec: fn_0049d0ec(c); return true;
    case 0x49d0ee: fn_0049d0ee(c); return true;
    case 0x49d0f0: fn_0049d0f0(c); return true;
    case 0x49d0f8: fn_0049d0f8(c); return true;
    case 0x49d100: fn_0049d100(c); return true;
    case 0x49d107: fn_0049d107(c); return true;
    case 0x49d112: fn_0049d112(c); return true;
    case 0x49d11c: fn_0049d11c(c); return true;
    case 0x49d124: fn_0049d124(c); return true;
    case 0x49d128: fn_0049d128(c); return true;
    case 0x49d12e: fn_0049d12e(c); return true;
    case 0x49d133: fn_0049d133(c); return true;
    case 0x49d137: fn_0049d137(c); return true;
    case 0x49d13e: fn_0049d13e(c); return true;
    case 0x49d143: fn_0049d143(c); return true;
    case 0x49d14a: fn_0049d14a(c); return true;
    case 0x49d151: fn_0049d151(c); return true;
    case 0x49d15a: fn_0049d15a(c); return true;
    case 0x49d163: fn_0049d163(c); return true;
    case 0x49d165: fn_0049d165(c); return true;
    case 0x49d16f: fn_0049d16f(c); return true;
    case 0x49d177: fn_0049d177(c); return true;
    case 0x49d180: fn_0049d180(c); return true;
    case 0x49d186: fn_0049d186(c); return true;
    case 0x49d18b: fn_0049d18b(c); return true;
    case 0x49d18f: fn_0049d18f(c); return true;
    case 0x49d196: fn_0049d196(c); return true;
    case 0x49d19b: fn_0049d19b(c); return true;
    case 0x49d1a2: fn_0049d1a2(c); return true;
    case 0x49d1a9: fn_0049d1a9(c); return true;
    case 0x49d1b2: fn_0049d1b2(c); return true;
    case 0x49d1b4: fn_0049d1b4(c); return true;
    case 0x49d1bd: fn_0049d1bd(c); return true;
    case 0x49d1bf: fn_0049d1bf(c); return true;
    case 0x49d1d2: fn_0049d1d2(c); return true;
    case 0x49d1d4: fn_0049d1d4(c); return true;
    case 0x49d1e0: fn_0049d1e0(c); return true;
    case 0x49d1f0: fn_0049d1f0(c); return true;
    case 0x49d217: fn_0049d217(c); return true;
    case 0x49d21e: fn_0049d21e(c); return true;
    case 0x49d225: fn_0049d225(c); return true;
    case 0x49d23c: fn_0049d23c(c); return true;
    case 0x49d243: fn_0049d243(c); return true;
    case 0x49d253: fn_0049d253(c); return true;
    case 0x49d25a: fn_0049d25a(c); return true;
    case 0x49d271: fn_0049d271(c); return true;
    case 0x49d278: fn_0049d278(c); return true;
    case 0x49d288: fn_0049d288(c); return true;
    case 0x49d28f: fn_0049d28f(c); return true;
    case 0x49d2a2: fn_0049d2a2(c); return true;
    case 0x49d2a9: fn_0049d2a9(c); return true;
    case 0x49d2b9: fn_0049d2b9(c); return true;
    case 0x49d2c0: fn_0049d2c0(c); return true;
    case 0x49d2d3: fn_0049d2d3(c); return true;
    case 0x49d2da: fn_0049d2da(c); return true;
    case 0x49d2ea: fn_0049d2ea(c); return true;
    case 0x49d2f1: fn_0049d2f1(c); return true;
    case 0x49d304: fn_0049d304(c); return true;
    case 0x49d30b: fn_0049d30b(c); return true;
    case 0x49d31b: fn_0049d31b(c); return true;
    case 0x49d31d: fn_0049d31d(c); return true;
    case 0x49d350: fn_0049d350(c); return true;
    case 0x49d359: fn_0049d359(c); return true;
    case 0x49d360: fn_0049d360(c); return true;
    case 0x49d365: fn_0049d365(c); return true;
    case 0x49d36b: fn_0049d36b(c); return true;
    case 0x49d380: fn_0049d380(c); return true;
    case 0x49d389: fn_0049d389(c); return true;
    case 0x49d390: fn_0049d390(c); return true;
    case 0x49d395: fn_0049d395(c); return true;
    case 0x49d39b: fn_0049d39b(c); return true;
    case 0x49d3b0: fn_0049d3b0(c); return true;
    case 0x49d3b9: fn_0049d3b9(c); return true;
    case 0x49d3c0: fn_0049d3c0(c); return true;
    case 0x49d3c5: fn_0049d3c5(c); return true;
    case 0x49d3cb: fn_0049d3cb(c); return true;
    case 0x49d3e0: fn_0049d3e0(c); return true;
    case 0x49d3e9: fn_0049d3e9(c); return true;
    case 0x49d3f0: fn_0049d3f0(c); return true;
    case 0x49d3f5: fn_0049d3f5(c); return true;
    case 0x49d3fb: fn_0049d3fb(c); return true;
    case 0x49d410: fn_0049d410(c); return true;
    case 0x49d419: fn_0049d419(c); return true;
    case 0x49d420: fn_0049d420(c); return true;
    case 0x49d425: fn_0049d425(c); return true;
    case 0x49d42b: fn_0049d42b(c); return true;
    case 0x49d440: fn_0049d440(c); return true;
    case 0x49d449: fn_0049d449(c); return true;
    case 0x49d450: fn_0049d450(c); return true;
    case 0x49d455: fn_0049d455(c); return true;
    case 0x49d45b: fn_0049d45b(c); return true;
    case 0x49d470: fn_0049d470(c); return true;
    case 0x49d484: fn_0049d484(c); return true;
    case 0x49d490: fn_0049d490(c); return true;
    case 0x49d49a: fn_0049d49a(c); return true;
    case 0x49d4a1: fn_0049d4a1(c); return true;
    case 0x49d4a3: fn_0049d4a3(c); return true;
    case 0x49d4aa: fn_0049d4aa(c); return true;
    case 0x49d4ac: fn_0049d4ac(c); return true;
    case 0x49d4b3: fn_0049d4b3(c); return true;
    case 0x49d4be: fn_0049d4be(c); return true;
    case 0x49d4cc: fn_0049d4cc(c); return true;
    case 0x49d4d1: fn_0049d4d1(c); return true;
    case 0x49d4dc: fn_0049d4dc(c); return true;
    case 0x49d4ea: fn_0049d4ea(c); return true;
    case 0x49d4ef: fn_0049d4ef(c); return true;
    case 0x49d4fd: fn_0049d4fd(c); return true;
    case 0x49d502: fn_0049d502(c); return true;
    case 0x49d50d: fn_0049d50d(c); return true;
    case 0x49d514: fn_0049d514(c); return true;
    case 0x49d51f: fn_0049d51f(c); return true;
    case 0x49d52d: fn_0049d52d(c); return true;
    case 0x49d535: fn_0049d535(c); return true;
    case 0x49d53e: fn_0049d53e(c); return true;
    case 0x49d549: fn_0049d549(c); return true;
    case 0x49d561: fn_0049d561(c); return true;
    case 0x49d56d: fn_0049d56d(c); return true;
    case 0x49d576: fn_0049d576(c); return true;
    case 0x49d582: fn_0049d582(c); return true;
    case 0x49d591: fn_0049d591(c); return true;
    case 0x49d59c: fn_0049d59c(c); return true;
    case 0x49d5aa: fn_0049d5aa(c); return true;
    case 0x49d5ae: fn_0049d5ae(c); return true;
    case 0x49d5b6: fn_0049d5b6(c); return true;
    case 0x49d5c1: fn_0049d5c1(c); return true;
    case 0x49d5d0: fn_0049d5d0(c); return true;
    case 0x49d5d8: fn_0049d5d8(c); return true;
    case 0x49d5e2: fn_0049d5e2(c); return true;
    case 0x49d5e8: fn_0049d5e8(c); return true;
    case 0x49d5ef: fn_0049d5ef(c); return true;
    case 0x49d5f3: fn_0049d5f3(c); return true;
    case 0x49d5f6: fn_0049d5f6(c); return true;
    case 0x49d5fa: fn_0049d5fa(c); return true;
    case 0x49d602: fn_0049d602(c); return true;
    case 0x49d609: fn_0049d609(c); return true;
    case 0x49d618: fn_0049d618(c); return true;
    case 0x49d61b: fn_0049d61b(c); return true;
    case 0x49d620: fn_0049d620(c); return true;
    case 0x49d62f: fn_0049d62f(c); return true;
    case 0x49d636: fn_0049d636(c); return true;
    case 0x49d63d: fn_0049d63d(c); return true;
    case 0x49d64e: fn_0049d64e(c); return true;
    case 0x49d65a: fn_0049d65a(c); return true;
    case 0x49d665: fn_0049d665(c); return true;
    case 0x49d671: fn_0049d671(c); return true;
    case 0x49d680: fn_0049d680(c); return true;
    case 0x49d68f: fn_0049d68f(c); return true;
    case 0x49d6a0: fn_0049d6a0(c); return true;
    case 0x49d6af: fn_0049d6af(c); return true;
    case 0x49d6b5: fn_0049d6b5(c); return true;
    case 0x49d6bc: fn_0049d6bc(c); return true;
    case 0x49d6c1: fn_0049d6c1(c); return true;
    case 0x49d6ce: fn_0049d6ce(c); return true;
    case 0x49d6d2: fn_0049d6d2(c); return true;
    case 0x49d6de: fn_0049d6de(c); return true;
    case 0x49d6e5: fn_0049d6e5(c); return true;
    case 0x49d6f0: fn_0049d6f0(c); return true;
    case 0x49d712: fn_0049d712(c); return true;
    case 0x49d73b: fn_0049d73b(c); return true;
    case 0x49d750: fn_0049d750(c); return true;
    case 0x49d77b: fn_0049d77b(c); return true;
    case 0x49d7af: fn_0049d7af(c); return true;
    case 0x49d7bc: fn_0049d7bc(c); return true;
    case 0x49d7c2: fn_0049d7c2(c); return true;
    case 0x49d7c9: fn_0049d7c9(c); return true;
    case 0x49d7ce: fn_0049d7ce(c); return true;
    case 0x49d7db: fn_0049d7db(c); return true;
    case 0x49d7df: fn_0049d7df(c); return true;
    case 0x49d7eb: fn_0049d7eb(c); return true;
    case 0x49d7f5: fn_0049d7f5(c); return true;
    case 0x49d810: fn_0049d810(c); return true;
    case 0x49d838: fn_0049d838(c); return true;
    case 0x49d857: fn_0049d857(c); return true;
    case 0x49d870: fn_0049d870(c); return true;
    case 0x49d892: fn_0049d892(c); return true;
    case 0x49d8a0: fn_0049d8a0(c); return true;
    case 0x49d8c0: fn_0049d8c0(c); return true;
    case 0x49d8d3: fn_0049d8d3(c); return true;
    case 0x49d8db: fn_0049d8db(c); return true;
    case 0x49d8eb: fn_0049d8eb(c); return true;
    case 0x49d900: fn_0049d900(c); return true;
    case 0x49d928: fn_0049d928(c); return true;
    case 0x49d92f: fn_0049d92f(c); return true;
    case 0x49d938: fn_0049d938(c); return true;
    case 0x49d944: fn_0049d944(c); return true;
    case 0x49d94b: fn_0049d94b(c); return true;
    case 0x49d964: fn_0049d964(c); return true;
    case 0x49d970: fn_0049d970(c); return true;
    case 0x49d980: fn_0049d980(c); return true;
    case 0x49d98a: fn_0049d98a(c); return true;
    case 0x49d9a0: fn_0049d9a0(c); return true;
    case 0x49d9ab: fn_0049d9ab(c); return true;
    case 0x49d9b2: fn_0049d9b2(c); return true;
    case 0x49d9bd: fn_0049d9bd(c); return true;
    case 0x49d9c9: fn_0049d9c9(c); return true;
    case 0x49d9df: fn_0049d9df(c); return true;
    case 0x49d9eb: fn_0049d9eb(c); return true;
    case 0x49d9f3: fn_0049d9f3(c); return true;
    case 0x49d9fb: fn_0049d9fb(c); return true;
    case 0x49da0c: fn_0049da0c(c); return true;
    case 0x49da1f: fn_0049da1f(c); return true;
    case 0x49da26: fn_0049da26(c); return true;
    case 0x49da3c: fn_0049da3c(c); return true;
    case 0x49da48: fn_0049da48(c); return true;
    case 0x49da52: fn_0049da52(c); return true;
    case 0x49da5a: fn_0049da5a(c); return true;
    case 0x49da66: fn_0049da66(c); return true;
    case 0x49da76: fn_0049da76(c); return true;
    case 0x49da87: fn_0049da87(c); return true;
    case 0x49dae3: fn_0049dae3(c); return true;
    case 0x49daeb: fn_0049daeb(c); return true;
    case 0x49daf3: fn_0049daf3(c); return true;
    case 0x49daf4: fn_0049daf4(c); return true;
    case 0x49db10: fn_0049db10(c); return true;
    case 0x49db18: fn_0049db18(c); return true;
    case 0x49db1f: fn_0049db1f(c); return true;
    case 0x49db25: fn_0049db25(c); return true;
    case 0x49db28: fn_0049db28(c); return true;
    case 0x49db30: fn_0049db30(c); return true;
    case 0x49db50: fn_0049db50(c); return true;
    case 0x49db58: fn_0049db58(c); return true;
    case 0x49db5d: fn_0049db5d(c); return true;
    case 0x49db62: fn_0049db62(c); return true;
    case 0x49db6a: fn_0049db6a(c); return true;
    case 0x49db70: fn_0049db70(c); return true;
    case 0x49db76: fn_0049db76(c); return true;
    case 0x49db86: fn_0049db86(c); return true;
    case 0x49db90: fn_0049db90(c); return true;
    case 0x49dba0: fn_0049dba0(c); return true;
    case 0x49dba7: fn_0049dba7(c); return true;
    case 0x49dbb0: fn_0049dbb0(c); return true;
    case 0x49dbbc: fn_0049dbbc(c); return true;
    case 0x49dbc4: fn_0049dbc4(c); return true;
    case 0x49dbca: fn_0049dbca(c); return true;
    case 0x49dbd7: fn_0049dbd7(c); return true;
    case 0x49dbe0: fn_0049dbe0(c); return true;
    case 0x49dbe6: fn_0049dbe6(c); return true;
    case 0x49dbec: fn_0049dbec(c); return true;
    case 0x49dbf7: fn_0049dbf7(c); return true;
    case 0x49dc01: fn_0049dc01(c); return true;
    case 0x49dc09: fn_0049dc09(c); return true;
    case 0x49dc15: fn_0049dc15(c); return true;
    case 0x49dc1a: fn_0049dc1a(c); return true;
    case 0x49dc1e: fn_0049dc1e(c); return true;
    case 0x49dc2e: fn_0049dc2e(c); return true;
    case 0x49dc37: fn_0049dc37(c); return true;
    case 0x49dc3d: fn_0049dc3d(c); return true;
    case 0x49dc43: fn_0049dc43(c); return true;
    case 0x49dc4b: fn_0049dc4b(c); return true;
    case 0x49dc54: fn_0049dc54(c); return true;
    case 0x49dc5a: fn_0049dc5a(c); return true;
    case 0x49dcb5: fn_0049dcb5(c); return true;
    case 0x49dcbd: fn_0049dcbd(c); return true;
    case 0x49dcc5: fn_0049dcc5(c); return true;
    case 0x49dcc6: fn_0049dcc6(c); return true;
    case 0x49dcd0: fn_0049dcd0(c); return true;
    case 0x49dcd7: fn_0049dcd7(c); return true;
    case 0x49dcdc: fn_0049dcdc(c); return true;
    case 0x49dcdf: fn_0049dcdf(c); return true;
    case 0x49dcf0: fn_0049dcf0(c); return true;
    case 0x49dd18: fn_0049dd18(c); return true;
    case 0x49dd3b: fn_0049dd3b(c); return true;
    case 0x49dd3f: fn_0049dd3f(c); return true;
    case 0x49dd44: fn_0049dd44(c); return true;
    case 0x49dd49: fn_0049dd49(c); return true;
    case 0x49dd4c: fn_0049dd4c(c); return true;
    case 0x49dd70: fn_0049dd70(c); return true;
    case 0x49dd7e: fn_0049dd7e(c); return true;
    case 0x49dd85: fn_0049dd85(c); return true;
    case 0x49dd90: fn_0049dd90(c); return true;
    case 0x49dda0: fn_0049dda0(c); return true;
    case 0x49dda5: fn_0049dda5(c); return true;
    case 0x49dda6: fn_0049dda6(c); return true;
    case 0x49ddad: fn_0049ddad(c); return true;
    case 0x49ddb1: fn_0049ddb1(c); return true;
    case 0x49ddbd: fn_0049ddbd(c); return true;
    case 0x49ddc4: fn_0049ddc4(c); return true;
    case 0x49ddcb: fn_0049ddcb(c); return true;
    case 0x49dde0: fn_0049dde0(c); return true;
    case 0x49ddf6: fn_0049ddf6(c); return true;
    case 0x49ddf8: fn_0049ddf8(c); return true;
    case 0x49ddfa: fn_0049ddfa(c); return true;
    case 0x49de04: fn_0049de04(c); return true;
    case 0x49de08: fn_0049de08(c); return true;
    case 0x49de10: fn_0049de10(c); return true;
    case 0x49de16: fn_0049de16(c); return true;
    case 0x49de1a: fn_0049de1a(c); return true;
    case 0x49de37: fn_0049de37(c); return true;
    case 0x49de47: fn_0049de47(c); return true;
    case 0x49de4d: fn_0049de4d(c); return true;
    case 0x49de60: fn_0049de60(c); return true;
    case 0x49de8a: fn_0049de8a(c); return true;
    case 0x49de91: fn_0049de91(c); return true;
    case 0x49de98: fn_0049de98(c); return true;
    case 0x49de9f: fn_0049de9f(c); return true;
    case 0x49deaa: fn_0049deaa(c); return true;
    case 0x49deb1: fn_0049deb1(c); return true;
    case 0x49deb8: fn_0049deb8(c); return true;
    case 0x49dec3: fn_0049dec3(c); return true;
    case 0x49ded8: fn_0049ded8(c); return true;
    case 0x49def3: fn_0049def3(c); return true;
    case 0x49df01: fn_0049df01(c); return true;
    case 0x49df16: fn_0049df16(c); return true;
    case 0x49df24: fn_0049df24(c); return true;
    case 0x49df26: fn_0049df26(c); return true;
    case 0x49df28: fn_0049df28(c); return true;
    case 0x49df39: fn_0049df39(c); return true;
    case 0x49df43: fn_0049df43(c); return true;
    case 0x49df50: fn_0049df50(c); return true;
    case 0x49df57: fn_0049df57(c); return true;
    case 0x49df5e: fn_0049df5e(c); return true;
    case 0x49df6e: fn_0049df6e(c); return true;
    case 0x49df70: fn_0049df70(c); return true;
    case 0x49df8a: fn_0049df8a(c); return true;
    case 0x49df96: fn_0049df96(c); return true;
    case 0x49df9a: fn_0049df9a(c); return true;
    case 0x49dfa8: fn_0049dfa8(c); return true;
    case 0x49dfb7: fn_0049dfb7(c); return true;
    case 0x49dfb9: fn_0049dfb9(c); return true;
    case 0x49dfbf: fn_0049dfbf(c); return true;
    case 0x49dfc2: fn_0049dfc2(c); return true;
    case 0x49dfd0: fn_0049dfd0(c); return true;
    case 0x49dfd6: fn_0049dfd6(c); return true;
    case 0x49dff0: fn_0049dff0(c); return true;
    case 0x49e010: fn_0049e010(c); return true;
    case 0x49e01a: fn_0049e01a(c); return true;
    case 0x49e020: fn_0049e020(c); return true;
    case 0x49e026: fn_0049e026(c); return true;
    case 0x49e02d: fn_0049e02d(c); return true;
    case 0x49e03d: fn_0049e03d(c); return true;
    case 0x49e042: fn_0049e042(c); return true;
    case 0x49e048: fn_0049e048(c); return true;
    case 0x49e04e: fn_0049e04e(c); return true;
    case 0x49e057: fn_0049e057(c); return true;
    case 0x49e058: fn_0049e058(c); return true;
    case 0x49e05f: fn_0049e05f(c); return true;
    case 0x49e064: fn_0049e064(c); return true;
    case 0x49e06b: fn_0049e06b(c); return true;
    case 0x49e070: fn_0049e070(c); return true;
    case 0x49e090: fn_0049e090(c); return true;
    case 0x49e0a3: fn_0049e0a3(c); return true;
    case 0x49e0ab: fn_0049e0ab(c); return true;
    case 0x49e0bb: fn_0049e0bb(c); return true;
    case 0x49e0d0: fn_0049e0d0(c); return true;
    case 0x49e0d8: fn_0049e0d8(c); return true;
    case 0x49e0f0: fn_0049e0f0(c); return true;
    case 0x49e0fe: fn_0049e0fe(c); return true;
    case 0x49e110: fn_0049e110(c); return true;
    case 0x49e118: fn_0049e118(c); return true;
    case 0x49e11f: fn_0049e11f(c); return true;
    case 0x49e125: fn_0049e125(c); return true;
    case 0x49e128: fn_0049e128(c); return true;
    case 0x49e130: fn_0049e130(c); return true;
    case 0x49e152: fn_0049e152(c); return true;
    case 0x49e168: fn_0049e168(c); return true;
    case 0x49e180: fn_0049e180(c); return true;
    case 0x49e188: fn_0049e188(c); return true;
    case 0x49e18f: fn_0049e18f(c); return true;
    case 0x49e195: fn_0049e195(c); return true;
    case 0x49e198: fn_0049e198(c); return true;
    case 0x49e1a0: fn_0049e1a0(c); return true;
    case 0x49e1d3: fn_0049e1d3(c); return true;
    case 0x49e1e2: fn_0049e1e2(c); return true;
    case 0x49e200: fn_0049e200(c); return true;
    case 0x49e229: fn_0049e229(c); return true;
    case 0x49e241: fn_0049e241(c); return true;
    case 0x49e253: fn_0049e253(c); return true;
    case 0x49e270: fn_0049e270(c); return true;
    case 0x49e278: fn_0049e278(c); return true;
    case 0x49e285: fn_0049e285(c); return true;
    case 0x49e290: fn_0049e290(c); return true;
    case 0x49e2b0: fn_0049e2b0(c); return true;
    case 0x49e2c3: fn_0049e2c3(c); return true;
    case 0x49e2cb: fn_0049e2cb(c); return true;
    case 0x49e2db: fn_0049e2db(c); return true;
    case 0x49e2f0: fn_0049e2f0(c); return true;
    case 0x49e300: fn_0049e300(c); return true;
    case 0x49e307: fn_0049e307(c); return true;
    case 0x49e310: fn_0049e310(c); return true;
    case 0x49e31c: fn_0049e31c(c); return true;
    case 0x49e323: fn_0049e323(c); return true;
    case 0x49e32b: fn_0049e32b(c); return true;
    case 0x49e336: fn_0049e336(c); return true;
    case 0x49e340: fn_0049e340(c); return true;
    case 0x49e348: fn_0049e348(c); return true;
    case 0x49e354: fn_0049e354(c); return true;
    case 0x49e357: fn_0049e357(c); return true;
    case 0x49e35d: fn_0049e35d(c); return true;
    case 0x49e364: fn_0049e364(c); return true;
    case 0x49e372: fn_0049e372(c); return true;
    case 0x49e377: fn_0049e377(c); return true;
    case 0x49e37b: fn_0049e37b(c); return true;
    case 0x49e386: fn_0049e386(c); return true;
    case 0x49e395: fn_0049e395(c); return true;
    case 0x49e3f0: fn_0049e3f0(c); return true;
    case 0x49e3f8: fn_0049e3f8(c); return true;
    case 0x49e400: fn_0049e400(c); return true;
    case 0x49e401: fn_0049e401(c); return true;
    case 0x49e410: fn_0049e410(c); return true;
    case 0x49e439: fn_0049e439(c); return true;
    case 0x49e44b: fn_0049e44b(c); return true;
    case 0x49e44f: fn_0049e44f(c); return true;
    case 0x49e459: fn_0049e459(c); return true;
    case 0x49e464: fn_0049e464(c); return true;
    case 0x49e467: fn_0049e467(c); return true;
    case 0x49e470: fn_0049e470(c); return true;
    case 0x49e477: fn_0049e477(c); return true;
    case 0x49e47e: fn_0049e47e(c); return true;
    case 0x49e48d: fn_0049e48d(c); return true;
    case 0x49e4a0: fn_0049e4a0(c); return true;
    case 0x49e4b6: fn_0049e4b6(c); return true;
    case 0x49e4c0: fn_0049e4c0(c); return true;
    case 0x49e4c4: fn_0049e4c4(c); return true;
    case 0x49e4c8: fn_0049e4c8(c); return true;
    case 0x49e4d8: fn_0049e4d8(c); return true;
    case 0x49e4ec: fn_0049e4ec(c); return true;
    case 0x49e4f9: fn_0049e4f9(c); return true;
    case 0x49e503: fn_0049e503(c); return true;
    case 0x49e517: fn_0049e517(c); return true;
    case 0x49e521: fn_0049e521(c); return true;
    case 0x49e526: fn_0049e526(c); return true;
    case 0x49e532: fn_0049e532(c); return true;
    case 0x49e53d: fn_0049e53d(c); return true;
    case 0x49e540: fn_0049e540(c); return true;
    case 0x49e551: fn_0049e551(c); return true;
    case 0x49e557: fn_0049e557(c); return true;
    case 0x49e55f: fn_0049e55f(c); return true;
    case 0x49e56e: fn_0049e56e(c); return true;
    case 0x49e572: fn_0049e572(c); return true;
    case 0x49e581: fn_0049e581(c); return true;
    case 0x49e588: fn_0049e588(c); return true;
    case 0x49e58c: fn_0049e58c(c); return true;
    case 0x49e59b: fn_0049e59b(c); return true;
    case 0x49e5a5: fn_0049e5a5(c); return true;
    case 0x49e5a9: fn_0049e5a9(c); return true;
    case 0x49e5ae: fn_0049e5ae(c); return true;
    case 0x49e5bd: fn_0049e5bd(c); return true;
    case 0x49e5cc: fn_0049e5cc(c); return true;
    case 0x49e5d4: fn_0049e5d4(c); return true;
    case 0x49e5de: fn_0049e5de(c); return true;
    case 0x49e5ee: fn_0049e5ee(c); return true;
    case 0x49e5f6: fn_0049e5f6(c); return true;
    case 0x49e605: fn_0049e605(c); return true;
    case 0x49e60f: fn_0049e60f(c); return true;
    case 0x49e620: fn_0049e620(c); return true;
    case 0x49e62b: fn_0049e62b(c); return true;
    case 0x49e630: fn_0049e630(c); return true;
    case 0x49e637: fn_0049e637(c); return true;
    case 0x49e63d: fn_0049e63d(c); return true;
    case 0x49e64c: fn_0049e64c(c); return true;
    case 0x49e656: fn_0049e656(c); return true;
    case 0x49e65a: fn_0049e65a(c); return true;
    case 0x49e65f: fn_0049e65f(c); return true;
    case 0x49e66e: fn_0049e66e(c); return true;
    case 0x49e67d: fn_0049e67d(c); return true;
    case 0x49e682: fn_0049e682(c); return true;
    case 0x49e687: fn_0049e687(c); return true;
    case 0x49e68c: fn_0049e68c(c); return true;
    case 0x49e68f: fn_0049e68f(c); return true;
    case 0x49e69d: fn_0049e69d(c); return true;
    case 0x49e6a1: fn_0049e6a1(c); return true;
    case 0x49e6a7: fn_0049e6a7(c); return true;
    case 0x49e6b4: fn_0049e6b4(c); return true;
    case 0x49e6be: fn_0049e6be(c); return true;
    case 0x49e6c1: fn_0049e6c1(c); return true;
    case 0x49e6d0: fn_0049e6d0(c); return true;
    case 0x49e6e1: fn_0049e6e1(c); return true;
    case 0x49e6ec: fn_0049e6ec(c); return true;
    case 0x49e708: fn_0049e708(c); return true;
    case 0x49e712: fn_0049e712(c); return true;
    case 0x49e719: fn_0049e719(c); return true;
    case 0x49e721: fn_0049e721(c); return true;
    case 0x49e72b: fn_0049e72b(c); return true;
    case 0x49e757: fn_0049e757(c); return true;
    case 0x49e75b: fn_0049e75b(c); return true;
    case 0x49e767: fn_0049e767(c); return true;
    case 0x49e76e: fn_0049e76e(c); return true;
    case 0x49e772: fn_0049e772(c); return true;
    case 0x49e77c: fn_0049e77c(c); return true;
    case 0x49e781: fn_0049e781(c); return true;
    case 0x49e78c: fn_0049e78c(c); return true;
    case 0x49e7a2: fn_0049e7a2(c); return true;
    case 0x49e7b7: fn_0049e7b7(c); return true;
    case 0x49e7be: fn_0049e7be(c); return true;
    case 0x49e7c9: fn_0049e7c9(c); return true;
    case 0x49e7ce: fn_0049e7ce(c); return true;
    case 0x49e7d5: fn_0049e7d5(c); return true;
    case 0x49e7dd: fn_0049e7dd(c); return true;
    case 0x49e7e1: fn_0049e7e1(c); return true;
    case 0x49e7ec: fn_0049e7ec(c); return true;
    case 0x49e7fb: fn_0049e7fb(c); return true;
    case 0x49e80a: fn_0049e80a(c); return true;
    case 0x49e821: fn_0049e821(c); return true;
    case 0x49e830: fn_0049e830(c); return true;
    case 0x49e843: fn_0049e843(c); return true;
    case 0x49e852: fn_0049e852(c); return true;
    case 0x49e861: fn_0049e861(c); return true;
    case 0x49e86e: fn_0049e86e(c); return true;
    case 0x49e883: fn_0049e883(c); return true;
    case 0x49e892: fn_0049e892(c); return true;
    case 0x49e8a5: fn_0049e8a5(c); return true;
    case 0x49e8bc: fn_0049e8bc(c); return true;
    case 0x49e8d2: fn_0049e8d2(c); return true;
    case 0x49e8d9: fn_0049e8d9(c); return true;
    case 0x49e8dd: fn_0049e8dd(c); return true;
    case 0x49e8fb: fn_0049e8fb(c); return true;
    case 0x49e90d: fn_0049e90d(c); return true;
    case 0x49e91c: fn_0049e91c(c); return true;
    case 0x49e927: fn_0049e927(c); return true;
    case 0x49e936: fn_0049e936(c); return true;
    case 0x49e93e: fn_0049e93e(c); return true;
    case 0x49e94d: fn_0049e94d(c); return true;
    case 0x49e95a: fn_0049e95a(c); return true;
    case 0x49e990: fn_0049e990(c); return true;
    case 0x49e9a0: fn_0049e9a0(c); return true;
    case 0x49e9a6: fn_0049e9a6(c); return true;
    case 0x49e9a9: fn_0049e9a9(c); return true;
    case 0x49e9b0: fn_0049e9b0(c); return true;
    case 0x49e9d2: fn_0049e9d2(c); return true;
    case 0x49e9d9: fn_0049e9d9(c); return true;
    case 0x49e9ee: fn_0049e9ee(c); return true;
    case 0x49e9f5: fn_0049e9f5(c); return true;
    case 0x49e9fe: fn_0049e9fe(c); return true;
    case 0x49ea20: fn_0049ea20(c); return true;
    case 0x49ea22: fn_0049ea22(c); return true;
    case 0x49ea40: fn_0049ea40(c); return true;
    case 0x49ea50: fn_0049ea50(c); return true;
    case 0x49ea70: fn_0049ea70(c); return true;
    case 0x49ea80: fn_0049ea80(c); return true;
    case 0x49ea90: fn_0049ea90(c); return true;
    case 0x49ea9e: fn_0049ea9e(c); return true;
    case 0x49eaa0: fn_0049eaa0(c); return true;
    case 0x49eaa7: fn_0049eaa7(c); return true;
    case 0x49eab8: fn_0049eab8(c); return true;
    case 0x49eabd: fn_0049eabd(c); return true;
    case 0x49eac0: fn_0049eac0(c); return true;
    case 0x49eac5: fn_0049eac5(c); return true;
    case 0x49eac9: fn_0049eac9(c); return true;
    case 0x49ead2: fn_0049ead2(c); return true;
    case 0x49ead9: fn_0049ead9(c); return true;
    case 0x49eae0: fn_0049eae0(c); return true;
    case 0x49eae5: fn_0049eae5(c); return true;
    case 0x49eaea: fn_0049eaea(c); return true;
    case 0x49eaec: fn_0049eaec(c); return true;
    case 0x49eaf2: fn_0049eaf2(c); return true;
    case 0x49eb00: fn_0049eb00(c); return true;
    case 0x49eb06: fn_0049eb06(c); return true;
    case 0x49eb0d: fn_0049eb0d(c); return true;
    case 0x49eb12: fn_0049eb12(c); return true;
    case 0x49eb19: fn_0049eb19(c); return true;
    case 0x49eb1d: fn_0049eb1d(c); return true;
    case 0x49eb21: fn_0049eb21(c); return true;
    case 0x49eb28: fn_0049eb28(c); return true;
    case 0x49eb2d: fn_0049eb2d(c); return true;
    case 0x49eb2f: fn_0049eb2f(c); return true;
    case 0x49eb31: fn_0049eb31(c); return true;
    case 0x49eb38: fn_0049eb38(c); return true;
    case 0x49eb3d: fn_0049eb3d(c); return true;
    case 0x49eb41: fn_0049eb41(c); return true;
    case 0x49eb50: fn_0049eb50(c); return true;
    case 0x49eb5b: fn_0049eb5b(c); return true;
    case 0x49eb64: fn_0049eb64(c); return true;
    case 0x49eb68: fn_0049eb68(c); return true;
    case 0x49eb6f: fn_0049eb6f(c); return true;
    case 0x49eb75: fn_0049eb75(c); return true;
    case 0x49eb7e: fn_0049eb7e(c); return true;
    case 0x49eb90: fn_0049eb90(c); return true;
    case 0x49eb99: fn_0049eb99(c); return true;
    case 0x49eb9e: fn_0049eb9e(c); return true;
    case 0x49eba0: fn_0049eba0(c); return true;
    case 0x49eba8: fn_0049eba8(c); return true;
    case 0x49ebaf: fn_0049ebaf(c); return true;
    case 0x49ebb6: fn_0049ebb6(c); return true;
    case 0x49ebcd: fn_0049ebcd(c); return true;
    case 0x49ebcf: fn_0049ebcf(c); return true;
    case 0x49ebd1: fn_0049ebd1(c); return true;
    case 0x49ebd5: fn_0049ebd5(c); return true;
    case 0x49ebdc: fn_0049ebdc(c); return true;
    case 0x49ebe3: fn_0049ebe3(c); return true;
    case 0x49ebea: fn_0049ebea(c); return true;
    case 0x49ebee: fn_0049ebee(c); return true;
    case 0x49ebf7: fn_0049ebf7(c); return true;
    case 0x49ebfb: fn_0049ebfb(c); return true;
    case 0x49ec02: fn_0049ec02(c); return true;
    case 0x49ec05: fn_0049ec05(c); return true;
    case 0x49ec0e: fn_0049ec0e(c); return true;
    case 0x49ec10: fn_0049ec10(c); return true;
    case 0x49ec19: fn_0049ec19(c); return true;
    case 0x49ec20: fn_0049ec20(c); return true;
    case 0x49ec24: fn_0049ec24(c); return true;
    case 0x49ec2b: fn_0049ec2b(c); return true;
    case 0x49ec2e: fn_0049ec2e(c); return true;
    case 0x49ec33: fn_0049ec33(c); return true;
    case 0x49ec36: fn_0049ec36(c); return true;
    case 0x49ec3d: fn_0049ec3d(c); return true;
    case 0x49ec50: fn_0049ec50(c); return true;
    case 0x49ec68: fn_0049ec68(c); return true;
    case 0x49ec6e: fn_0049ec6e(c); return true;
    case 0x49ec7f: fn_0049ec7f(c); return true;
    case 0x49ec8f: fn_0049ec8f(c); return true;
    case 0x49ec97: fn_0049ec97(c); return true;
    case 0x49ec9f: fn_0049ec9f(c); return true;
    case 0x49ecac: fn_0049ecac(c); return true;
    case 0x49ecb9: fn_0049ecb9(c); return true;
    case 0x49ecca: fn_0049ecca(c); return true;
    case 0x49ecdb: fn_0049ecdb(c); return true;
    case 0x49ece3: fn_0049ece3(c); return true;
    case 0x49ece9: fn_0049ece9(c); return true;
    case 0x49ecee: fn_0049ecee(c); return true;
    case 0x49ecf2: fn_0049ecf2(c); return true;
    case 0x49ecfb: fn_0049ecfb(c); return true;
    case 0x49ed03: fn_0049ed03(c); return true;
    case 0x49ed0a: fn_0049ed0a(c); return true;
    case 0x49ed0b: fn_0049ed0b(c); return true;
    case 0x49ed0f: fn_0049ed0f(c); return true;
    case 0x49ed20: fn_0049ed20(c); return true;
    case 0x49ed2e: fn_0049ed2e(c); return true;
    case 0x49ed35: fn_0049ed35(c); return true;
    case 0x49ed3b: fn_0049ed3b(c); return true;
    case 0x49ed3e: fn_0049ed3e(c); return true;
    case 0x49ed50: fn_0049ed50(c); return true;
    case 0x49ed6d: fn_0049ed6d(c); return true;
    case 0x49ed75: fn_0049ed75(c); return true;
    case 0x49ed80: fn_0049ed80(c); return true;
    case 0x49ed8a: fn_0049ed8a(c); return true;
    case 0x49ed96: fn_0049ed96(c); return true;
    case 0x49eda0: fn_0049eda0(c); return true;
    case 0x49edac: fn_0049edac(c); return true;
    case 0x49edb4: fn_0049edb4(c); return true;
    case 0x49edb5: fn_0049edb5(c); return true;
    case 0x49edbb: fn_0049edbb(c); return true;
    case 0x49edd0: fn_0049edd0(c); return true;
    case 0x49edd8: fn_0049edd8(c); return true;
    case 0x49eddd: fn_0049eddd(c); return true;
    case 0x49ede4: fn_0049ede4(c); return true;
    case 0x49ede8: fn_0049ede8(c); return true;
    case 0x49edef: fn_0049edef(c); return true;
    case 0x49edf5: fn_0049edf5(c); return true;
    case 0x49ee00: fn_0049ee00(c); return true;
    case 0x49ee0b: fn_0049ee0b(c); return true;
    case 0x49ee10: fn_0049ee10(c); return true;
    case 0x49ee17: fn_0049ee17(c); return true;
    case 0x49ee28: fn_0049ee28(c); return true;
    case 0x49ee2d: fn_0049ee2d(c); return true;
    case 0x49ee34: fn_0049ee34(c); return true;
    case 0x49ee3b: fn_0049ee3b(c); return true;
    case 0x49ee3f: fn_0049ee3f(c); return true;
    case 0x49ee48: fn_0049ee48(c); return true;
    case 0x49ee4f: fn_0049ee4f(c); return true;
    case 0x49ee60: fn_0049ee60(c); return true;
    case 0x49ee64: fn_0049ee64(c); return true;
    case 0x49ee6b: fn_0049ee6b(c); return true;
    case 0x49ee70: fn_0049ee70(c); return true;
    case 0x49ee76: fn_0049ee76(c); return true;
    case 0x49ee7b: fn_0049ee7b(c); return true;
    case 0x49ee82: fn_0049ee82(c); return true;
    case 0x49ee87: fn_0049ee87(c); return true;
    case 0x49ee90: fn_0049ee90(c); return true;
    case 0x49ee94: fn_0049ee94(c); return true;
    case 0x49ee99: fn_0049ee99(c); return true;
    case 0x49ee9b: fn_0049ee9b(c); return true;
    case 0x49eea3: fn_0049eea3(c); return true;
    case 0x49eea8: fn_0049eea8(c); return true;
    case 0x49eeaa: fn_0049eeaa(c); return true;
    case 0x49eeae: fn_0049eeae(c); return true;
    case 0x49eeb2: fn_0049eeb2(c); return true;
    case 0x49eeb8: fn_0049eeb8(c); return true;
    case 0x49eec2: fn_0049eec2(c); return true;
    case 0x49eec6: fn_0049eec6(c); return true;
    case 0x49eecb: fn_0049eecb(c); return true;
    case 0x49eecf: fn_0049eecf(c); return true;
    case 0x49eed4: fn_0049eed4(c); return true;
    case 0x49eed9: fn_0049eed9(c); return true;
    case 0x49eee0: fn_0049eee0(c); return true;
    case 0x49ef12: fn_0049ef12(c); return true;
    case 0x49ef17: fn_0049ef17(c); return true;
    case 0x49ef19: fn_0049ef19(c); return true;
    case 0x49ef20: fn_0049ef20(c); return true;
    case 0x49ef27: fn_0049ef27(c); return true;
    case 0x49ef3c: fn_0049ef3c(c); return true;
    case 0x49ef40: fn_0049ef40(c); return true;
    case 0x49ef50: fn_0049ef50(c); return true;
    case 0x49ef5b: fn_0049ef5b(c); return true;
    case 0x49ef65: fn_0049ef65(c); return true;
    case 0x49ef6d: fn_0049ef6d(c); return true;
    case 0x49ef72: fn_0049ef72(c); return true;
    case 0x49ef7f: fn_0049ef7f(c); return true;
    case 0x49ef83: fn_0049ef83(c); return true;
    case 0x49ef88: fn_0049ef88(c); return true;
    case 0x49ef8e: fn_0049ef8e(c); return true;
    case 0x49ef95: fn_0049ef95(c); return true;
    case 0x49ef9b: fn_0049ef9b(c); return true;
    case 0x49efa5: fn_0049efa5(c); return true;
    case 0x49efa9: fn_0049efa9(c); return true;
    case 0x49efb0: fn_0049efb0(c); return true;
    case 0x49efb2: fn_0049efb2(c); return true;
    case 0x49efbc: fn_0049efbc(c); return true;
    case 0x49efbe: fn_0049efbe(c); return true;
    case 0x49efcb: fn_0049efcb(c); return true;
    case 0x49efd0: fn_0049efd0(c); return true;
    case 0x49efd4: fn_0049efd4(c); return true;
    case 0x49efdb: fn_0049efdb(c); return true;
    case 0x49efe1: fn_0049efe1(c); return true;
    case 0x49efec: fn_0049efec(c); return true;
    case 0x49f006: fn_0049f006(c); return true;
    case 0x49f011: fn_0049f011(c); return true;
    case 0x49f01b: fn_0049f01b(c); return true;
    case 0x49f01f: fn_0049f01f(c); return true;
    case 0x49f02b: fn_0049f02b(c); return true;
    case 0x49f02f: fn_0049f02f(c); return true;
    case 0x49f037: fn_0049f037(c); return true;
    case 0x49f04e: fn_0049f04e(c); return true;
    case 0x49f052: fn_0049f052(c); return true;
    case 0x49f05c: fn_0049f05c(c); return true;
    case 0x49f072: fn_0049f072(c); return true;
    case 0x49f07a: fn_0049f07a(c); return true;
    case 0x49f086: fn_0049f086(c); return true;
    case 0x49f093: fn_0049f093(c); return true;
    case 0x49f09d: fn_0049f09d(c); return true;
    case 0x49f0ac: fn_0049f0ac(c); return true;
    case 0x49f0b2: fn_0049f0b2(c); return true;
    case 0x49f0b7: fn_0049f0b7(c); return true;
    case 0x49f0c4: fn_0049f0c4(c); return true;
    case 0x49f0ca: fn_0049f0ca(c); return true;
    case 0x49f0ce: fn_0049f0ce(c); return true;
    case 0x49f0da: fn_0049f0da(c); return true;
    case 0x49f0e4: fn_0049f0e4(c); return true;
    case 0x49f0ea: fn_0049f0ea(c); return true;
    case 0x49f0f2: fn_0049f0f2(c); return true;
    case 0x49f0fa: fn_0049f0fa(c); return true;
    case 0x49f100: fn_0049f100(c); return true;
    case 0x49f104: fn_0049f104(c); return true;
    case 0x49f105: fn_0049f105(c); return true;
    case 0x49f10c: fn_0049f10c(c); return true;
    case 0x49f115: fn_0049f115(c); return true;
    default: return false;
    }
}
