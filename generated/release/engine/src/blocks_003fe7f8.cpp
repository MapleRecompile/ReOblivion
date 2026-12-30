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
__attribute__((noinline)) void fn_007fe7f8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x20u));  /* 007fe7f8 MOV EAX,dword ptr [ESI + 0x20] */
    {   /* 007fe7fb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x7fe7fdu; recomp_jump(c, 0x7fe826u); return; }  /* 007fe7fd JS 0x7fe826 */
    c->eip = 0x7fe7fdu; recomp_jump(c, 0x7fe7ffu); return;
}
__attribute__((noinline)) void fn_007fe7ff(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + c->r[7] * 4u));  /* 007fe7ff MOV ECX,dword ptr [EBX + EDI*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 007fe802 MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 007fe808 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7fe80au; recomp_jump(c, 0x7fe812u); return; }  /* 007fe80a JNE 0x7fe812 */
    c->eip = 0x7fe80au; recomp_jump(c, 0x7fe80cu); return;
}
__attribute__((noinline)) void fn_007fe80c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 007fe80c MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x7fe80cu; recomp_jump(c, 0x7fe812u); return;
}
__attribute__((noinline)) void fn_007fe812(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x18u));  /* 007fe812 MOV EDX,dword ptr [ESI + 0x18] */
    {   /* 007fe815 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007fe81a PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 007fe81c SHL EAX,0x2 */
    {   /* 007fe81f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007fe820 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007fe821 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x7fe826u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x7fe821u; recomp_jump(c, 0x7fe826u); return;
}
__attribute__((noinline)) void fn_007fe826(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 007fe826 MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 007fe829 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x7fe82bu; recomp_jump(c, 0x7fe853u); return; }  /* 007fe82b JS 0x7fe853 */
    c->eip = 0x7fe82bu; recomp_jump(c, 0x7fe82du); return;
}
__attribute__((noinline)) void fn_007fe82d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + c->r[7] * 4u));  /* 007fe82d MOV ECX,dword ptr [EBX + EDI*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 007fe830 MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 007fe836 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7fe838u; recomp_jump(c, 0x7fe840u); return; }  /* 007fe838 JNE 0x7fe840 */
    c->eip = 0x7fe838u; recomp_jump(c, 0x7fe83au); return;
}
__attribute__((noinline)) void fn_007fe83a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 007fe83a MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x7fe83au; recomp_jump(c, 0x7fe840u); return;
}
__attribute__((noinline)) void fn_007fe840(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 007fe840 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 007fe843 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007fe848 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x1u);  /* 007fe84a SHL EAX,0x1 */
    {   /* 007fe84c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007fe84d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007fe84e CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x7fe853u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x7fe84eu; recomp_jump(c, 0x7fe853u); return;
}
__attribute__((noinline)) void fn_007fe853(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 007fe853 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 007fe856 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x7fe858u; recomp_jump(c, 0x7fe880u); return; }  /* 007fe858 JS 0x7fe880 */
    c->eip = 0x7fe858u; recomp_jump(c, 0x7fe85au); return;
}
__attribute__((noinline)) void fn_007fe85a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + c->r[7] * 4u));  /* 007fe85a MOV ECX,dword ptr [EBX + EDI*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 007fe85d MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 007fe863 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7fe865u; recomp_jump(c, 0x7fe86du); return; }  /* 007fe865 JNE 0x7fe86d */
    c->eip = 0x7fe865u; recomp_jump(c, 0x7fe867u); return;
}
__attribute__((noinline)) void fn_007fe867(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 007fe867 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x7fe867u; recomp_jump(c, 0x7fe86du); return;
}
__attribute__((noinline)) void fn_007fe86d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007fe86d MOV EDX,dword ptr [ESI] */
    {   /* 007fe86f AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007fe874 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 007fe876 SHL EAX,0x2 */
    {   /* 007fe879 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007fe87a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007fe87b CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x7fe880u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x7fe87bu; recomp_jump(c, 0x7fe880u); return;
}
__attribute__((noinline)) void fn_007fe880(X86 *RECOMP_CTX c) {
    {   /* 007fe880 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007fe881 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007fe882 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007fe883 RET */
}
__attribute__((noinline)) void fn_007fe8b0(X86 *RECOMP_CTX c) {
    {   /* 007fe8b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007fe8b1 MOV EBP,ESP */
    {   /* 007fe8b3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007fe8b6 SUB ESP,0x70 */
        uint32_t a_ = c->r[4], b_ = 0x70u;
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
    c->r[0] = rd32(0xad3404u);  /* 007fe8b9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[0]));  /* 007fe8be MOV dword ptr [ESP + 0x6c],EAX */
    {   /* 007fe8c2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007fe8c4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 007fe8c5 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 007fe8c9 CALL 0x7fe6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7fe8ceu);
        recomp_call(c, 0x7fe6f0u);
    }
    c->eip = 0x7fe8c9u; recomp_jump(c, 0x7fe8ceu); return;
}
__attribute__((noinline)) void fn_007fe8ce(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 007fe8ce MOV AL,byte ptr [ESP + 0x10] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x11u))) & 0xffu);  /* 007fe8d2 MOV CL,byte ptr [ESP + 0x11] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 007fe8d6 MOV DL,byte ptr [ESP + 0x12] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 007fe8da MOV byte ptr [ESP + 0xc],AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 007fe8de MOV AL,byte ptr [ESP + 0x13] */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)c->r[1]));  /* 007fe8e2 MOV byte ptr [ESP + 0xd],CL */
    c->r[1] = rd32((c->r[4] + 0x6cu));  /* 007fe8e6 MOV ECX,dword ptr [ESP + 0x6c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[2]));  /* 007fe8ea MOV byte ptr [ESP + 0xe],DL */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[0]));  /* 007fe8ee MOV byte ptr [ESP + 0xf],AL */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007fe8f2 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 007fe8f6 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x7fe8fbu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x7fe8f6u; recomp_jump(c, 0x7fe8fbu); return;
}
__attribute__((noinline)) void fn_007fe8fb(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 007fe8fb MOV ESP,EBP */
    {   /* 007fe8fd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007fe8fe RET */
}
__attribute__((noinline)) void fn_007fee40(X86 *RECOMP_CTX c) {
    {   /* 007fee40 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007fee41 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007fee42 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 007fee44 MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 007fee47 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007fee49 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007fee4b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0xa4e5b4u));  /* 007fee4c MOV dword ptr [ESI],0xa4e5b4 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7fee52u; recomp_jump(c, 0x7fee7du); return; }  /* 007fee52 JLE 0x7fee7d */
    c->eip = 0x7fee52u; recomp_jump(c, 0x7fee54u); return;
}
__attribute__((noinline)) void fn_007fee54(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 007fee54 MOV EAX,dword ptr [ESI + 0x40] */
    c->r[7] = rd32((c->r[0] + c->r[3] * 4u));  /* 007fee57 MOV EDI,dword ptr [EAX + EBX*0x4] */
    {   /* 007fee5a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7fee5cu; recomp_jump(c, 0x7fee75u); return; }  /* 007fee5c JE 0x7fee75 */
    c->eip = 0x7fee5cu; recomp_jump(c, 0x7fee5eu); return;
}
__attribute__((noinline)) void fn_007fee5e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 007fee5e MOV ECX,EDI */
    {   /* 007fee60 CALL 0x7fe760 */
        c->r[4] -= 4; wr32(c->r[4], 0x7fee65u);
        recomp_call(c, 0x7fe760u);
    }
    c->eip = 0x7fee60u; recomp_jump(c, 0x7fee65u); return;
}
__attribute__((noinline)) void fn_007fee65(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 007fee65 MOV ECX,dword ptr [0xb49468] */
    c->r[2] = rd32(c->r[1]);  /* 007fee6b MOV EDX,dword ptr [ECX] */
    {   /* 007fee6d PUSH 0x22 */
        uint32_t v_ = 0x22u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007fee6f PUSH 0x48 */
        uint32_t v_ = 0x48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007fee71 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007fee72 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x7fee75u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7fee72u; recomp_jump(c, 0x7fee75u); return;
}
__attribute__((noinline)) void fn_007fee75(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 007fee75 MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 007fee78 INC EBX */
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
    {   /* 007fee79 CMP EBX,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7fee7bu; recomp_jump(c, 0x7fee54u); return; }  /* 007fee7b JL 0x7fee54 */
    c->eip = 0x7fee7bu; recomp_jump(c, 0x7fee7du); return;
}
__attribute__((noinline)) void fn_007fee7d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 007fee7d MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 007fee80 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32(0xb54440u);  /* 007fee82 MOV EDI,dword ptr [0xb54440] */
    c->r[3] = rd32((c->fs_base + 0x2cu));  /* 007fee88 MOV EBX,dword ptr FS:[0x2c] */
    if (c->eflags_sf) { c->eip = 0x7fee8fu; recomp_jump(c, 0x7feeb8u); return; }  /* 007fee8f JS 0x7feeb8 */
    c->eip = 0x7fee8fu; recomp_jump(c, 0x7fee91u); return;
}
__attribute__((noinline)) void fn_007fee91(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + c->r[7] * 4u));  /* 007fee91 MOV ECX,dword ptr [EBX + EDI*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 007fee94 MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 007fee9a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7fee9cu; recomp_jump(c, 0x7feea4u); return; }  /* 007fee9c JNE 0x7feea4 */
    c->eip = 0x7fee9cu; recomp_jump(c, 0x7fee9eu); return;
}
__attribute__((noinline)) void fn_007fee9e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 007fee9e MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x7fee9eu; recomp_jump(c, 0x7feea4u); return;
}
__attribute__((noinline)) void fn_007feea4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x40u));  /* 007feea4 MOV EDX,dword ptr [ESI + 0x40] */
    {   /* 007feea7 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007feeac PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 007feeae SHL EAX,0x2 */
    {   /* 007feeb1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007feeb2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007feeb3 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x7feeb8u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x7feeb3u; recomp_jump(c, 0x7feeb8u); return;
}
__attribute__((noinline)) void fn_007feeb8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 007feeb8 MOV EAX,dword ptr [ESI + 0x2c] */
    {   /* 007feebb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x7feebdu; recomp_jump(c, 0x7feee9u); return; }  /* 007feebd JS 0x7feee9 */
    c->eip = 0x7feebdu; recomp_jump(c, 0x7feebfu); return;
}
__attribute__((noinline)) void fn_007feebf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + c->r[7] * 4u));  /* 007feebf MOV ECX,dword ptr [EBX + EDI*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 007feec2 MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 007feec8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7feecau; recomp_jump(c, 0x7feed2u); return; }  /* 007feeca JNE 0x7feed2 */
    c->eip = 0x7feecau; recomp_jump(c, 0x7feeccu); return;
}
__attribute__((noinline)) void fn_007feecc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 007feecc MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x7feeccu; recomp_jump(c, 0x7feed2u); return;
}
__attribute__((noinline)) void fn_007feed2(X86 *RECOMP_CTX c) {
    {   /* 007feed2 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[0] + c->r[0] * 2u);  /* 007feed7 LEA EDX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 007feeda MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 007feedd PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = shl32_f(c, c->r[2], 0x4u);  /* 007feedf SHL EDX,0x4 */
    {   /* 007feee2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007feee3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007feee4 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x7feee9u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x7feee4u; recomp_jump(c, 0x7feee9u); return;
}
__attribute__((noinline)) void fn_007feee9(X86 *RECOMP_CTX c) {
    {   /* 007feee9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[6], (uint32_t)(0xa01ce4u));  /* 007feeea MOV dword ptr [ESI],0xa01ce4 */
    {   /* 007feef0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007feef1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007feef2 RET */
}
__attribute__((noinline)) void fn_007fef80(X86 *RECOMP_CTX c) {
    {   /* 007fef80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007fef81 MOV ESI,ECX */
    {   /* 007fef83 CALL 0x7fee40 */
        c->r[4] -= 4; wr32(c->r[4], 0x7fef88u);
        recomp_call(c, 0x7fee40u);
    }
    c->eip = 0x7fef83u; recomp_jump(c, 0x7fef88u); return;
}
__attribute__((noinline)) void fn_007fef88(X86 *RECOMP_CTX c) {
    {   /* 007fef88 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7fef8du; recomp_jump(c, 0x7fefa2u); return; }  /* 007fef8d JE 0x7fefa2 */
    c->eip = 0x7fef8du; recomp_jump(c, 0x7fef8fu); return;
}
__attribute__((noinline)) void fn_007fef8f(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x4u)));  /* 007fef8f MOVZX EDX,word ptr [ESI + 0x4] */
    c->r[1] = rd32(0xb49468u);  /* 007fef93 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 007fef99 MOV EAX,dword ptr [ECX] */
    {   /* 007fef9b PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007fef9d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007fef9e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007fef9f CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x7fefa2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7fef9fu; recomp_jump(c, 0x7fefa2u); return;
}
__attribute__((noinline)) void fn_007fefa2(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007fefa2 MOV EAX,ESI */
    {   /* 007fefa4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007fefa5 RET 0x4 */
}
__attribute__((noinline)) void fn_007fefb0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 007fefb0 MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[1];  /* 007fefb4 MOV EAX,ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 007fefb6 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 007fefba MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 007fefbc MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 007fefc0 MOV dword ptr [EAX + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 007fefc3 MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 007fefc7 MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007fefca MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 007fefce MOV dword ptr [EAX + 0xc],EDX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 007fefd1 MOV EDX,dword ptr [ESP + 0x1c] */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 007fefd5 MOV dword ptr [EAX + 0x10],ECX */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 007fefd8 MOV ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[2]));  /* 007fefdc MOV dword ptr [EAX + 0x14],EDX */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 007fefdf MOV EDX,dword ptr [ESP + 0x24] */
    wr32((c->r[0] + 0x18u), (uint32_t)(c->r[1]));  /* 007fefe3 MOV dword ptr [EAX + 0x18],ECX */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 007fefe6 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x1cu), (uint32_t)(c->r[2]));  /* 007fefea MOV dword ptr [EAX + 0x1c],EDX */
    wr32((c->r[0] + 0x20u), (uint32_t)(c->r[1]));  /* 007fefed MOV dword ptr [EAX + 0x20],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 007feff0 RET 0x28 */
}
__attribute__((noinline)) void fn_007ff000(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 007ff000 MOV EAX,dword ptr [ECX + 0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ff003 RET */
}
__attribute__((noinline)) void fn_007ff050(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 007ff050 MOV EAX,dword ptr [ECX + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ff053 RET */
}
__attribute__((noinline)) void fn_007ff0e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 007ff0e0 MOV EAX,dword ptr [ECX + 0x1c] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ff0e3 RET */
}
__attribute__((noinline)) void fn_007ff190(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 007ff190 MOV EAX,dword ptr [ECX + 0x8] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ff193 RET */
}
bool unit_007fe7f8(X86* c, uint32_t va) {
    switch (va) {
    case 0x7fe7f8: fn_007fe7f8(c); return true;
    case 0x7fe7ff: fn_007fe7ff(c); return true;
    case 0x7fe80c: fn_007fe80c(c); return true;
    case 0x7fe812: fn_007fe812(c); return true;
    case 0x7fe826: fn_007fe826(c); return true;
    case 0x7fe82d: fn_007fe82d(c); return true;
    case 0x7fe83a: fn_007fe83a(c); return true;
    case 0x7fe840: fn_007fe840(c); return true;
    case 0x7fe853: fn_007fe853(c); return true;
    case 0x7fe85a: fn_007fe85a(c); return true;
    case 0x7fe867: fn_007fe867(c); return true;
    case 0x7fe86d: fn_007fe86d(c); return true;
    case 0x7fe880: fn_007fe880(c); return true;
    case 0x7fe8b0: fn_007fe8b0(c); return true;
    case 0x7fe8ce: fn_007fe8ce(c); return true;
    case 0x7fe8fb: fn_007fe8fb(c); return true;
    case 0x7fee40: fn_007fee40(c); return true;
    case 0x7fee54: fn_007fee54(c); return true;
    case 0x7fee5e: fn_007fee5e(c); return true;
    case 0x7fee65: fn_007fee65(c); return true;
    case 0x7fee75: fn_007fee75(c); return true;
    case 0x7fee7d: fn_007fee7d(c); return true;
    case 0x7fee91: fn_007fee91(c); return true;
    case 0x7fee9e: fn_007fee9e(c); return true;
    case 0x7feea4: fn_007feea4(c); return true;
    case 0x7feeb8: fn_007feeb8(c); return true;
    case 0x7feebf: fn_007feebf(c); return true;
    case 0x7feecc: fn_007feecc(c); return true;
    case 0x7feed2: fn_007feed2(c); return true;
    case 0x7feee9: fn_007feee9(c); return true;
    case 0x7fef80: fn_007fef80(c); return true;
    case 0x7fef88: fn_007fef88(c); return true;
    case 0x7fef8f: fn_007fef8f(c); return true;
    case 0x7fefa2: fn_007fefa2(c); return true;
    case 0x7fefb0: fn_007fefb0(c); return true;
    case 0x7ff000: fn_007ff000(c); return true;
    case 0x7ff050: fn_007ff050(c); return true;
    case 0x7ff0e0: fn_007ff0e0(c); return true;
    case 0x7ff190: fn_007ff190(c); return true;
    default: return false;
    }
}
