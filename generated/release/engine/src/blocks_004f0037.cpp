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
__attribute__((noinline)) void fn_008f0037(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x50u), (uint32_t)(0x3f000000u));  /* 008f0037 MOV dword ptr [ESP + 0x50],0x3f000000 */
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 008f003f MOV ECX,dword ptr [ESP + 0x50] */
    c->r[0] = (c->r[5] + 0xb521f8u);  /* 008f0043 LEA EAX,dword ptr [EBP + 0xb521f8] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 008f0049 MOV dword ptr [EAX],ECX */
    wr32((c->r[4] + 0x54u), (uint32_t)(0x3f000000u));  /* 008f004b MOV dword ptr [ESP + 0x54],0x3f000000 */
    c->r[2] = rd32((c->r[4] + 0x54u));  /* 008f0053 MOV EDX,dword ptr [ESP + 0x54] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 008f0057 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[4] + 0x58u), (uint32_t)(0x0u));  /* 008f005a MOV dword ptr [ESP + 0x58],0x0 */
    c->r[1] = rd32((c->r[4] + 0x58u));  /* 008f0062 MOV ECX,dword ptr [ESP + 0x58] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(0x3f000000u));  /* 008f0066 MOV dword ptr [ESP + 0x5c],0x3f000000 */
    c->r[2] = rd32((c->r[4] + 0x5cu));  /* 008f006e MOV EDX,dword ptr [ESP + 0x5c] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 008f0072 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 008f0075 MOV dword ptr [EAX + 0xc],EDX */
    c->eip = 0x8f0078u; recomp_jump(c, 0x8f0118u); return;  /* 008f0078 JMP 0x8f0118 */
}
__attribute__((noinline)) void fn_008f007d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 008f007d MOV dword ptr [ESP + 0x30],0x0 */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008f0085 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[0] = (c->r[5] + 0xb521f8u);  /* 008f0089 LEA EAX,dword ptr [EBP + 0xb521f8] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 008f008f MOV dword ptr [EAX],ECX */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f000000u));  /* 008f0091 MOV dword ptr [ESP + 0x34],0x3f000000 */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008f0099 MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 008f009d MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x3f000000u));  /* 008f00a0 MOV dword ptr [ESP + 0x38],0x3f000000 */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 008f00a8 MOV ECX,dword ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x3f000000u));  /* 008f00ac MOV dword ptr [ESP + 0x3c],0x3f000000 */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 008f00b4 MOV EDX,dword ptr [ESP + 0x3c] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 008f00b8 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 008f00bb MOV dword ptr [EAX + 0xc],EDX */
    c->eip = 0x8f00beu; recomp_jump(c, 0x8f0118u); return;  /* 008f00be JMP 0x8f0118 */
}
__attribute__((noinline)) void fn_008f00c0(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x40u), (uint32_t)(0x3f000000u));  /* 008f00c0 MOV dword ptr [ESP + 0x40],0x3f000000 */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 008f00c8 MOV ECX,dword ptr [ESP + 0x40] */
    c->r[0] = (c->r[5] + 0xb521f8u);  /* 008f00cc LEA EAX,dword ptr [EBP + 0xb521f8] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 008f00d2 MOV dword ptr [EAX],ECX */
    wr32((c->r[4] + 0x44u), (uint32_t)(0x3f000000u));  /* 008f00d4 MOV dword ptr [ESP + 0x44],0x3f000000 */
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 008f00dc MOV EDX,dword ptr [ESP + 0x44] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 008f00e0 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[4] + 0x48u), (uint32_t)(0x3f000000u));  /* 008f00e3 MOV dword ptr [ESP + 0x48],0x3f000000 */
    c->r[1] = rd32((c->r[4] + 0x48u));  /* 008f00eb MOV ECX,dword ptr [ESP + 0x48] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x3f000000u));  /* 008f00ef MOV dword ptr [ESP + 0x4c],0x3f000000 */
    c->r[2] = rd32((c->r[4] + 0x4cu));  /* 008f00f7 MOV EDX,dword ptr [ESP + 0x4c] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 008f00fb MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 008f00fe MOV dword ptr [EAX + 0xc],EDX */
    c->eip = 0x8f0101u; recomp_jump(c, 0x8f0118u); return;  /* 008f0101 JMP 0x8f0118 */
}
__attribute__((noinline)) void fn_008f0103(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f170u);  /* 008f0103 MOV EAX,dword ptr [0xb4f170] */
    {   /* 008f0108 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f010au; recomp_jump(c, 0x8f0118u); return; }  /* 008f010a JE 0x8f0118 */
    c->eip = 0x8f010au; recomp_jump(c, 0x8f010cu); return;
}
__attribute__((noinline)) void fn_008f010c(X86 *RECOMP_CTX c) {
    {   /* 008f010c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f010e PUSH 0xa5cbe0 */
        uint32_t v_ = 0xa5cbe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0113 CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x8f0115u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0113u; recomp_jump(c, 0x8f0115u); return;
}
__attribute__((noinline)) void fn_008f0115(X86 *RECOMP_CTX c) {
    {   /* 008f0115 ADD ESP,0x8 */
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
    c->eip = 0x8f0115u; recomp_jump(c, 0x8f0118u); return;
}
__attribute__((noinline)) void fn_008f0118(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008f0118 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 008f011c MOV ESI,dword ptr [ESP + 0x14] */
    c->r[1] = rd32(0xb4f16cu);  /* 008f0120 MOV ECX,dword ptr [0xb4f16c] */
    {   /* 008f0126 INC EAX */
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
    {   /* 008f0127 ADD ESI,0x40 */
        uint32_t a_ = c->r[6], b_ = 0x40u;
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
    {   /* 008f012a ADD EBP,0x10 */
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
    {   /* 008f012d CMP EAX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008f012f MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008f0133 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x8f0137u; recomp_jump(c, 0x8f0147u); return; }  /* 008f0137 JGE 0x8f0147 */
    c->eip = 0x8f0137u; recomp_jump(c, 0x8f0139u); return;
}
__attribute__((noinline)) void fn_008f0139(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xf4u));  /* 008f0139 MOV ECX,dword ptr [ESP + 0xf4] */
    {   /* 008f0140 CALL 0x8802c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0145u);
        recomp_call(c, 0x8802c0u);
    }
    c->eip = 0x8f0140u; recomp_jump(c, 0x8f0145u); return;
}
__attribute__((noinline)) void fn_008f0145(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 008f0145 MOV EBX,EAX */
    c->eip = 0x8f0145u; recomp_jump(c, 0x8f0147u); return;
}
__attribute__((noinline)) void fn_008f0147(X86 *RECOMP_CTX c) {
    {   /* 008f0147 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0149u; recomp_jump(c, 0x8efeb0u); return; }  /* 008f0149 JNE 0x8efeb0 */
    c->eip = 0x8f0149u; recomp_jump(c, 0x8f014fu); return;
}
__attribute__((noinline)) void fn_008f014f(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 008f014f MOV EBP,dword ptr [ESP + 0x18] */
    c->eip = 0x8f014fu; recomp_jump(c, 0x8f0153u); return;
}
__attribute__((noinline)) void fn_008f0153(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 008f0153 FILD dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 008f0157 MOV ESI,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 008f015b MOV dword ptr [ESP + 0x18],ESI */
    {   /* 008f015f FSTP float ptr [0xb52158] */
        wrf32(0xb52158u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[6] + 0x60u));  /* 008f0165 MOV EBX,dword ptr [ESI + 0x60] */
    {   /* 008f0168 INC EBX */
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
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 008f0169 MOV dword ptr [ESI + 0x60],EBX */
    c->r[1] = rd32((c->r[5] + 0x38u));  /* 008f016c MOV ECX,dword ptr [EBP + 0x38] */
    c->r[0] = (c->r[4] + 0x18u);  /* 008f016f LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008f0173 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0174 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x40u);  /* 008f0175 LEA ECX,dword ptr [EBP + 0x40] */
    wr32((c->r[4] + 0xe8u), (uint32_t)(0x0u));  /* 008f0178 MOV dword ptr [ESP + 0xe8],0x0 */
    {   /* 008f0183 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0188u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f0183u; recomp_jump(c, 0x8f0188u); return;
}
__attribute__((noinline)) void fn_008f0188(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008f0188 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008f018b DEC EAX */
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
    wr32((c->r[4] + 0xe0u), (uint32_t)(0xffffffffu));  /* 008f018c MOV dword ptr [ESP + 0xe0],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008f0197 MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f019au; recomp_jump(c, 0x8f01a3u); return; }  /* 008f019a JNE 0x8f01a3 */
    c->eip = 0x8f019au; recomp_jump(c, 0x8f019cu); return;
}
__attribute__((noinline)) void fn_008f019c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008f019c MOV ECX,ESI */
    {   /* 008f019e CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f01a3u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f019eu; recomp_jump(c, 0x8f01a3u); return;
}
__attribute__((noinline)) void fn_008f01a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x38u));  /* 008f01a3 MOV EAX,dword ptr [EBP + 0x38] */
    c->r[1] = rd32((c->r[4] + 0xd8u));  /* 008f01a6 MOV ECX,dword ptr [ESP + 0xd8] */
    {   /* 008f01ad POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f01ae INC EAX */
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
    {   /* 008f01af POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[5] + 0x38u), (uint32_t)(c->r[0]));  /* 008f01b0 MOV dword ptr [EBP + 0x38],EAX */
    {   /* 008f01b3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008f01b4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f01b5 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f01bc ADD ESP,0xd4 */
        uint32_t a_ = c->r[4], b_ = 0xd4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f01c2 RET 0x10 */
}
__attribute__((noinline)) void fn_008f01e0(X86 *RECOMP_CTX c) {
    {   /* 008f01e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f01e2 PUSH 0x993728 */
        uint32_t v_ = 0x993728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f01e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f01ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f01ee MOV dword ptr FS:[0x0],ESP */
    {   /* 008f01f5 SUB ESP,0xc */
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
    c->r[0] = rd32(0xb4f1a8u);  /* 008f01f8 MOV EAX,dword ptr [0xb4f1a8] */
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 008f01fd MOV EDX,dword ptr [EAX + 0xc] */
    c->r[0] = rd32(c->r[2]);  /* 008f0200 MOV EAX,dword ptr [EDX] */
    {   /* 008f0202 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0203 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0204 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb52050u);  /* 008f0205 MOV ESI,dword ptr [0xb52050] */
    {   /* 008f020b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 008f020c MOV EDI,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 008f0210 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 008f0214 MOV EAX,dword ptr [EDI + 0xc] */
    {   /* 008f0217 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 008f0218 MOV dword ptr [ESP + 0x14],ECX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 008f021c MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 008f0224 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0229u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x8f0224u; recomp_jump(c, 0x8f0229u); return;
}
__attribute__((noinline)) void fn_008f0229(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 008f0229 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 008f022c TEST byte ptr [EAX + 0x100],0x1 */
        uint32_t r_ = (rd8((c->r[0] + 0x100u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0233u; recomp_jump(c, 0x8f025du); return; }  /* 008f0233 JNE 0x8f025d */
    c->eip = 0x8f0233u; recomp_jump(c, 0x8f0235u); return;
}
__attribute__((noinline)) void fn_008f0235(X86 *RECOMP_CTX c) {
    {   /* 008f0235 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[0] + 0x100u))) & 0xffffu);  /* 008f0237 MOV CX,word ptr [EAX + 0x100] */
    c->r[1] = shr32_f(c, c->r[1], 0x9u);  /* 008f023e SHR ECX,0x9 */
    {   /* 008f0241 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0244u; recomp_jump(c, 0x8f025du); return; }  /* 008f0244 JNE 0x8f025d */
    c->eip = 0x8f0244u; recomp_jump(c, 0x8f0246u); return;
}
__attribute__((noinline)) void fn_008f0246(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f3a0u);  /* 008f0246 MOV EDX,dword ptr [0xb4f3a0] */
    c->r[0] = rd32((c->r[2] * 8u + 0xb519a0u));  /* 008f024c MOV EAX,dword ptr [EDX*0x8 + 0xb519a0] */
    {   /* 008f0253 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f0254 MOV ECX,ESI */
    {   /* 008f0256 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f025bu);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8f0256u; recomp_jump(c, 0x8f025bu); return;
}
__attribute__((noinline)) void fn_008f025b(X86 *RECOMP_CTX c) {
    c->eip = 0x8f025bu; recomp_jump(c, 0x8f029fu); return;  /* 008f025b JMP 0x8f029f */
}
__attribute__((noinline)) void fn_008f025d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f3a0u);  /* 008f025d MOV EAX,dword ptr [0xb4f3a0] */
    c->r[3] = rd32((c->r[0] * 8u + 0xb519a4u));  /* 008f0262 MOV EBX,dword ptr [EAX*0x8 + 0xb519a4] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008f0269 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008f026c CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8f026eu; recomp_jump(c, 0x8f029fu); return; }  /* 008f026e JE 0x8f029f */
    c->eip = 0x8f026eu; recomp_jump(c, 0x8f0270u); return;
}
__attribute__((noinline)) void fn_008f0270(X86 *RECOMP_CTX c) {
    {   /* 008f0270 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0272u; recomp_jump(c, 0x8f028eu); return; }  /* 008f0272 JE 0x8f028e */
    c->eip = 0x8f0272u; recomp_jump(c, 0x8f0274u); return;
}
__attribute__((noinline)) void fn_008f0274(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008f0274 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008f0277 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0278 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f027eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0278u; recomp_jump(c, 0x8f027eu); return;
}
__attribute__((noinline)) void fn_008f027e(X86 *RECOMP_CTX c) {
    {   /* 008f027e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0280u; recomp_jump(c, 0x8f028eu); return; }  /* 008f0280 JNE 0x8f028e */
    c->eip = 0x8f0280u; recomp_jump(c, 0x8f0282u); return;
}
__attribute__((noinline)) void fn_008f0282(X86 *RECOMP_CTX c) {
    {   /* 008f0282 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0284u; recomp_jump(c, 0x8f028eu); return; }  /* 008f0284 JE 0x8f028e */
    c->eip = 0x8f0284u; recomp_jump(c, 0x8f0286u); return;
}
__attribute__((noinline)) void fn_008f0286(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f0286 MOV EDX,dword ptr [EDI] */
    {   /* 008f0288 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f028a MOV ECX,EDI */
    {   /* 008f028c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f028eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f028cu; recomp_jump(c, 0x8f028eu); return;
}
__attribute__((noinline)) void fn_008f028e(X86 *RECOMP_CTX c) {
    {   /* 008f028e TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 008f0290 MOV dword ptr [ESI + 0x44],EBX */
    if (c->eflags_zf) { c->eip = 0x8f0293u; recomp_jump(c, 0x8f029fu); return; }  /* 008f0293 JE 0x8f029f */
    c->eip = 0x8f0293u; recomp_jump(c, 0x8f0295u); return;
}
__attribute__((noinline)) void fn_008f0295(X86 *RECOMP_CTX c) {
    {   /* 008f0295 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f0298 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0299 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f029fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0299u; recomp_jump(c, 0x8f029fu); return;
}
__attribute__((noinline)) void fn_008f029f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 008f029f MOV ECX,dword ptr [ESP + 0x38] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 008f02a3 MOV EAX,dword ptr [ESI + 0x24] */
    c->r[2] = rd32(c->r[1]);  /* 008f02a6 MOV EDX,dword ptr [ECX] */
    c->r[5] = rd32(c->r[0]);  /* 008f02a8 MOV EBP,dword ptr [EAX] */
    {   /* 008f02aa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f02ac CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f02b2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f02acu; recomp_jump(c, 0x8f02b2u); return;
}
__attribute__((noinline)) void fn_008f02b2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 008f02b2 MOV EDI,dword ptr [EBP + 0x4] */
    c->r[3] = c->r[0];  /* 008f02b5 MOV EBX,EAX */
    {   /* 008f02b7 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8f02b9u; recomp_jump(c, 0x8f02eau); return; }  /* 008f02b9 JE 0x8f02ea */
    c->eip = 0x8f02b9u; recomp_jump(c, 0x8f02bbu); return;
}
__attribute__((noinline)) void fn_008f02bb(X86 *RECOMP_CTX c) {
    {   /* 008f02bb TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f02bdu; recomp_jump(c, 0x8f02d9u); return; }  /* 008f02bd JE 0x8f02d9 */
    c->eip = 0x8f02bdu; recomp_jump(c, 0x8f02bfu); return;
}
__attribute__((noinline)) void fn_008f02bf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f02bf LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f02c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f02c3 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f02c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f02c3u; recomp_jump(c, 0x8f02c9u); return;
}
__attribute__((noinline)) void fn_008f02c9(X86 *RECOMP_CTX c) {
    {   /* 008f02c9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f02cbu; recomp_jump(c, 0x8f02d9u); return; }  /* 008f02cb JNE 0x8f02d9 */
    c->eip = 0x8f02cbu; recomp_jump(c, 0x8f02cdu); return;
}
__attribute__((noinline)) void fn_008f02cd(X86 *RECOMP_CTX c) {
    {   /* 008f02cd TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f02cfu; recomp_jump(c, 0x8f02d9u); return; }  /* 008f02cf JE 0x8f02d9 */
    c->eip = 0x8f02cfu; recomp_jump(c, 0x8f02d1u); return;
}
__attribute__((noinline)) void fn_008f02d1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f02d1 MOV EDX,dword ptr [EDI] */
    {   /* 008f02d3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f02d5 MOV ECX,EDI */
    {   /* 008f02d7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f02d9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f02d7u; recomp_jump(c, 0x8f02d9u); return;
}
__attribute__((noinline)) void fn_008f02d9(X86 *RECOMP_CTX c) {
    {   /* 008f02d9 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[3]));  /* 008f02db MOV dword ptr [EBP + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x8f02deu; recomp_jump(c, 0x8f02eau); return; }  /* 008f02de JE 0x8f02ea */
    c->eip = 0x8f02deu; recomp_jump(c, 0x8f02e0u); return;
}
__attribute__((noinline)) void fn_008f02e0(X86 *RECOMP_CTX c) {
    {   /* 008f02e0 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f02e3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f02e4 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f02eau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f02e4u; recomp_jump(c, 0x8f02eau); return;
}
__attribute__((noinline)) void fn_008f02ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 008f02ea MOV EAX,dword ptr [ESP + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008f02ee MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008f02f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f02f3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f02f4 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f02f9u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f02f4u; recomp_jump(c, 0x8f02f9u); return;
}
__attribute__((noinline)) void fn_008f02f9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 008f02f9 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[2] + 0x114u));  /* 008f02fd MOV EAX,dword ptr [EDX + 0x114] */
    {   /* 008f0303 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 008f0305 MOV ECX,dword ptr [ESI + 0x24] */
    c->r[5] = rd32((c->r[1] + 0x18u));  /* 008f0308 MOV EBP,dword ptr [ECX + 0x18] */
    if (c->eflags_zf) { c->eip = 0x8f030bu; recomp_jump(c, 0x8f031au); return; }  /* 008f030b JE 0x8f031a */
    c->eip = 0x8f030bu; recomp_jump(c, 0x8f030du); return;
}
__attribute__((noinline)) void fn_008f030d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x38u));  /* 008f030d MOV EDI,dword ptr [ESP + 0x38] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 008f0311 MOV CL,byte ptr [ESP + 0x18] */
    {   /* 008f0315 ADD EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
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
    c->eip = 0x8f0318u; recomp_jump(c, 0x8f0329u); return;  /* 008f0318 JMP 0x8f0329 */
}
__attribute__((noinline)) void fn_008f031a(X86 *RECOMP_CTX c) {
    {   /* 008f031a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 008f031c MOV dword ptr [ESP + 0x38],EDI */
    c->r[0] = (c->r[4] + 0x38u);  /* 008f0320 LEA EAX,dword ptr [ESP + 0x38] */
    c->r[1] = 0x1u;  /* 008f0324 MOV ECX,0x1 */
    c->eip = 0x8f0324u; recomp_jump(c, 0x8f0329u); return;
}
__attribute__((noinline)) void fn_008f0329(X86 *RECOMP_CTX c) {
    {   /* 008f0329 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32(c->r[0]);  /* 008f032c MOV EBX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x8f032eu; recomp_jump(c, 0x8f034au); return; }  /* 008f032e JE 0x8f034a */
    c->eip = 0x8f032eu; recomp_jump(c, 0x8f0330u); return;
}
__attribute__((noinline)) void fn_008f0330(X86 *RECOMP_CTX c) {
    {   /* 008f0330 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0332u; recomp_jump(c, 0x8f034au); return; }  /* 008f0332 JE 0x8f034a */
    c->eip = 0x8f0332u; recomp_jump(c, 0x8f0334u); return;
}
__attribute__((noinline)) void fn_008f0334(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f0334 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f0337 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0338 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f033eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0338u; recomp_jump(c, 0x8f033eu); return;
}
__attribute__((noinline)) void fn_008f033e(X86 *RECOMP_CTX c) {
    {   /* 008f033e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0340u; recomp_jump(c, 0x8f034au); return; }  /* 008f0340 JNE 0x8f034a */
    c->eip = 0x8f0340u; recomp_jump(c, 0x8f0342u); return;
}
__attribute__((noinline)) void fn_008f0342(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f0342 MOV EDX,dword ptr [EDI] */
    {   /* 008f0344 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f0346 MOV ECX,EDI */
    {   /* 008f0348 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f034au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0348u; recomp_jump(c, 0x8f034au); return;
}
__attribute__((noinline)) void fn_008f034a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 008f034a MOV EDI,dword ptr [EBP + 0x4] */
    {   /* 008f034d CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8f034fu; recomp_jump(c, 0x8f0380u); return; }  /* 008f034f JE 0x8f0380 */
    c->eip = 0x8f034fu; recomp_jump(c, 0x8f0351u); return;
}
__attribute__((noinline)) void fn_008f0351(X86 *RECOMP_CTX c) {
    {   /* 008f0351 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0353u; recomp_jump(c, 0x8f036fu); return; }  /* 008f0353 JE 0x8f036f */
    c->eip = 0x8f0353u; recomp_jump(c, 0x8f0355u); return;
}
__attribute__((noinline)) void fn_008f0355(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f0355 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f0358 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0359 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f035fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0359u; recomp_jump(c, 0x8f035fu); return;
}
__attribute__((noinline)) void fn_008f035f(X86 *RECOMP_CTX c) {
    {   /* 008f035f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0361u; recomp_jump(c, 0x8f036fu); return; }  /* 008f0361 JNE 0x8f036f */
    c->eip = 0x8f0361u; recomp_jump(c, 0x8f0363u); return;
}
__attribute__((noinline)) void fn_008f0363(X86 *RECOMP_CTX c) {
    {   /* 008f0363 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0365u; recomp_jump(c, 0x8f036fu); return; }  /* 008f0365 JE 0x8f036f */
    c->eip = 0x8f0365u; recomp_jump(c, 0x8f0367u); return;
}
__attribute__((noinline)) void fn_008f0367(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f0367 MOV EDX,dword ptr [EDI] */
    {   /* 008f0369 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f036b MOV ECX,EDI */
    {   /* 008f036d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f036fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f036du; recomp_jump(c, 0x8f036fu); return;
}
__attribute__((noinline)) void fn_008f036f(X86 *RECOMP_CTX c) {
    {   /* 008f036f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[3]));  /* 008f0371 MOV dword ptr [EBP + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x8f0374u; recomp_jump(c, 0x8f0380u); return; }  /* 008f0374 JE 0x8f0380 */
    c->eip = 0x8f0374u; recomp_jump(c, 0x8f0376u); return;
}
__attribute__((noinline)) void fn_008f0376(X86 *RECOMP_CTX c) {
    {   /* 008f0376 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f0379 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f037a CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0380u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f037au; recomp_jump(c, 0x8f0380u); return;
}
__attribute__((noinline)) void fn_008f0380(X86 *RECOMP_CTX c) {
    {   /* 008f0380 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 008f0382 MOV ECX,EBP */
    {   /* 008f0384 CALL 0x6d6370 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0389u);
        recomp_call(c, 0x6d6370u);
    }
    c->eip = 0x8f0384u; recomp_jump(c, 0x8f0389u); return;
}
__attribute__((noinline)) void fn_008f0389(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x60u));  /* 008f0389 MOV EBX,dword ptr [ESI + 0x60] */
    {   /* 008f038c INC EBX */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[6]));  /* 008f038d MOV dword ptr [ESP + 0x38],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 008f0391 MOV dword ptr [ESI + 0x60],EBX */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008f0394 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[7] + 0x38u));  /* 008f0398 MOV ECX,dword ptr [EDI + 0x38] */
    c->r[0] = (c->r[4] + 0x38u);  /* 008f039b LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 008f039f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f03a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 008f03a1 LEA ECX,dword ptr [EDI + 0x40] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 008f03a4 MOV dword ptr [ESP + 0x2c],0x0 */
    {   /* 008f03ac CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f03b1u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f03acu; recomp_jump(c, 0x8f03b1u); return;
}
__attribute__((noinline)) void fn_008f03b1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008f03b1 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008f03b4 DEC EAX */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 008f03b5 MOV dword ptr [ESP + 0x24],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008f03bd MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f03c0u; recomp_jump(c, 0x8f03c9u); return; }  /* 008f03c0 JNE 0x8f03c9 */
    c->eip = 0x8f03c0u; recomp_jump(c, 0x8f03c2u); return;
}
__attribute__((noinline)) void fn_008f03c2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008f03c2 MOV ECX,ESI */
    {   /* 008f03c4 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f03c9u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f03c4u; recomp_jump(c, 0x8f03c9u); return;
}
__attribute__((noinline)) void fn_008f03c9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 008f03c9 MOV EAX,dword ptr [EDI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008f03cc MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 008f03d0 INC EAX */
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
    wr32((c->r[7] + 0x38u), (uint32_t)(c->r[0]));  /* 008f03d1 MOV dword ptr [EDI + 0x38],EAX */
    {   /* 008f03d4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f03d5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f03d6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008f03d7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f03d8 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f03df ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f03e2 RET 0x10 */
}
__attribute__((noinline)) void fn_008f03f0(X86 *RECOMP_CTX c) {
    {   /* 008f03f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f03f2 PUSH 0x993728 */
        uint32_t v_ = 0x993728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f03f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f03fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f03fe MOV dword ptr FS:[0x0],ESP */
    {   /* 008f0405 SUB ESP,0xc */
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
    c->r[0] = rd32(0xb4f1a8u);  /* 008f0408 MOV EAX,dword ptr [0xb4f1a8] */
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 008f040d MOV EDX,dword ptr [EAX + 0xc] */
    c->r[0] = rd32(c->r[2]);  /* 008f0410 MOV EAX,dword ptr [EDX] */
    {   /* 008f0412 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0413 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0414 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb52054u);  /* 008f0415 MOV ESI,dword ptr [0xb52054] */
    {   /* 008f041b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 008f041c MOV EDI,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 008f0420 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 008f0424 MOV EAX,dword ptr [EDI + 0xc] */
    {   /* 008f0427 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 008f0428 MOV dword ptr [ESP + 0x14],ECX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 008f042c MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 008f0434 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0439u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x8f0434u; recomp_jump(c, 0x8f0439u); return;
}
__attribute__((noinline)) void fn_008f0439(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 008f0439 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 008f043c TEST byte ptr [EAX + 0x100],0x1 */
        uint32_t r_ = (rd8((c->r[0] + 0x100u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0443u; recomp_jump(c, 0x8f046du); return; }  /* 008f0443 JNE 0x8f046d */
    c->eip = 0x8f0443u; recomp_jump(c, 0x8f0445u); return;
}
__attribute__((noinline)) void fn_008f0445(X86 *RECOMP_CTX c) {
    {   /* 008f0445 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[0] + 0x100u))) & 0xffffu);  /* 008f0447 MOV CX,word ptr [EAX + 0x100] */
    c->r[1] = shr32_f(c, c->r[1], 0x9u);  /* 008f044e SHR ECX,0x9 */
    {   /* 008f0451 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0454u; recomp_jump(c, 0x8f046du); return; }  /* 008f0454 JNE 0x8f046d */
    c->eip = 0x8f0454u; recomp_jump(c, 0x8f0456u); return;
}
__attribute__((noinline)) void fn_008f0456(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f3a0u);  /* 008f0456 MOV EDX,dword ptr [0xb4f3a0] */
    c->r[0] = rd32((c->r[2] * 8u + 0xb519a0u));  /* 008f045c MOV EAX,dword ptr [EDX*0x8 + 0xb519a0] */
    {   /* 008f0463 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f0464 MOV ECX,ESI */
    {   /* 008f0466 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f046bu);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8f0466u; recomp_jump(c, 0x8f046bu); return;
}
__attribute__((noinline)) void fn_008f046b(X86 *RECOMP_CTX c) {
    c->eip = 0x8f046bu; recomp_jump(c, 0x8f04afu); return;  /* 008f046b JMP 0x8f04af */
}
__attribute__((noinline)) void fn_008f046d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f3a0u);  /* 008f046d MOV EAX,dword ptr [0xb4f3a0] */
    c->r[3] = rd32((c->r[0] * 8u + 0xb519a4u));  /* 008f0472 MOV EBX,dword ptr [EAX*0x8 + 0xb519a4] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008f0479 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008f047c CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8f047eu; recomp_jump(c, 0x8f04afu); return; }  /* 008f047e JE 0x8f04af */
    c->eip = 0x8f047eu; recomp_jump(c, 0x8f0480u); return;
}
__attribute__((noinline)) void fn_008f0480(X86 *RECOMP_CTX c) {
    {   /* 008f0480 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0482u; recomp_jump(c, 0x8f049eu); return; }  /* 008f0482 JE 0x8f049e */
    c->eip = 0x8f0482u; recomp_jump(c, 0x8f0484u); return;
}
__attribute__((noinline)) void fn_008f0484(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008f0484 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008f0487 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0488 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f048eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0488u; recomp_jump(c, 0x8f048eu); return;
}
__attribute__((noinline)) void fn_008f048e(X86 *RECOMP_CTX c) {
    {   /* 008f048e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0490u; recomp_jump(c, 0x8f049eu); return; }  /* 008f0490 JNE 0x8f049e */
    c->eip = 0x8f0490u; recomp_jump(c, 0x8f0492u); return;
}
__attribute__((noinline)) void fn_008f0492(X86 *RECOMP_CTX c) {
    {   /* 008f0492 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0494u; recomp_jump(c, 0x8f049eu); return; }  /* 008f0494 JE 0x8f049e */
    c->eip = 0x8f0494u; recomp_jump(c, 0x8f0496u); return;
}
__attribute__((noinline)) void fn_008f0496(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f0496 MOV EDX,dword ptr [EDI] */
    {   /* 008f0498 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f049a MOV ECX,EDI */
    {   /* 008f049c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f049eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f049cu; recomp_jump(c, 0x8f049eu); return;
}
__attribute__((noinline)) void fn_008f049e(X86 *RECOMP_CTX c) {
    {   /* 008f049e TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 008f04a0 MOV dword ptr [ESI + 0x44],EBX */
    if (c->eflags_zf) { c->eip = 0x8f04a3u; recomp_jump(c, 0x8f04afu); return; }  /* 008f04a3 JE 0x8f04af */
    c->eip = 0x8f04a3u; recomp_jump(c, 0x8f04a5u); return;
}
__attribute__((noinline)) void fn_008f04a5(X86 *RECOMP_CTX c) {
    {   /* 008f04a5 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f04a8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f04a9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f04afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f04a9u; recomp_jump(c, 0x8f04afu); return;
}
__attribute__((noinline)) void fn_008f04af(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 008f04af MOV ECX,dword ptr [ESP + 0x38] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 008f04b3 MOV EAX,dword ptr [ESI + 0x24] */
    c->r[2] = rd32(c->r[1]);  /* 008f04b6 MOV EDX,dword ptr [ECX] */
    c->r[5] = rd32(c->r[0]);  /* 008f04b8 MOV EBP,dword ptr [EAX] */
    {   /* 008f04ba PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f04bc CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f04c2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f04bcu; recomp_jump(c, 0x8f04c2u); return;
}
__attribute__((noinline)) void fn_008f04c2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 008f04c2 MOV EDI,dword ptr [EBP + 0x4] */
    c->r[3] = c->r[0];  /* 008f04c5 MOV EBX,EAX */
    {   /* 008f04c7 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8f04c9u; recomp_jump(c, 0x8f04fau); return; }  /* 008f04c9 JE 0x8f04fa */
    c->eip = 0x8f04c9u; recomp_jump(c, 0x8f04cbu); return;
}
__attribute__((noinline)) void fn_008f04cb(X86 *RECOMP_CTX c) {
    {   /* 008f04cb TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f04cdu; recomp_jump(c, 0x8f04e9u); return; }  /* 008f04cd JE 0x8f04e9 */
    c->eip = 0x8f04cdu; recomp_jump(c, 0x8f04cfu); return;
}
__attribute__((noinline)) void fn_008f04cf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f04cf LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f04d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f04d3 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f04d9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f04d3u; recomp_jump(c, 0x8f04d9u); return;
}
__attribute__((noinline)) void fn_008f04d9(X86 *RECOMP_CTX c) {
    {   /* 008f04d9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f04dbu; recomp_jump(c, 0x8f04e9u); return; }  /* 008f04db JNE 0x8f04e9 */
    c->eip = 0x8f04dbu; recomp_jump(c, 0x8f04ddu); return;
}
__attribute__((noinline)) void fn_008f04dd(X86 *RECOMP_CTX c) {
    {   /* 008f04dd TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f04dfu; recomp_jump(c, 0x8f04e9u); return; }  /* 008f04df JE 0x8f04e9 */
    c->eip = 0x8f04dfu; recomp_jump(c, 0x8f04e1u); return;
}
__attribute__((noinline)) void fn_008f04e1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f04e1 MOV EDX,dword ptr [EDI] */
    {   /* 008f04e3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f04e5 MOV ECX,EDI */
    {   /* 008f04e7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f04e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f04e7u; recomp_jump(c, 0x8f04e9u); return;
}
__attribute__((noinline)) void fn_008f04e9(X86 *RECOMP_CTX c) {
    {   /* 008f04e9 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[3]));  /* 008f04eb MOV dword ptr [EBP + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x8f04eeu; recomp_jump(c, 0x8f04fau); return; }  /* 008f04ee JE 0x8f04fa */
    c->eip = 0x8f04eeu; recomp_jump(c, 0x8f04f0u); return;
}
__attribute__((noinline)) void fn_008f04f0(X86 *RECOMP_CTX c) {
    {   /* 008f04f0 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f04f3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f04f4 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f04fau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f04f4u; recomp_jump(c, 0x8f04fau); return;
}
__attribute__((noinline)) void fn_008f04fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 008f04fa MOV EAX,dword ptr [ESP + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008f04fe MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008f0502 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0503 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0504 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0509u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f0504u; recomp_jump(c, 0x8f0509u); return;
}
__attribute__((noinline)) void fn_008f0509(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 008f0509 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[2] + 0x114u));  /* 008f050d MOV EAX,dword ptr [EDX + 0x114] */
    {   /* 008f0513 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 008f0515 MOV ECX,dword ptr [ESI + 0x24] */
    c->r[5] = rd32((c->r[1] + 0x18u));  /* 008f0518 MOV EBP,dword ptr [ECX + 0x18] */
    if (c->eflags_zf) { c->eip = 0x8f051bu; recomp_jump(c, 0x8f052au); return; }  /* 008f051b JE 0x8f052a */
    c->eip = 0x8f051bu; recomp_jump(c, 0x8f051du); return;
}
__attribute__((noinline)) void fn_008f051d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x38u));  /* 008f051d MOV EDI,dword ptr [ESP + 0x38] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 008f0521 MOV CL,byte ptr [ESP + 0x18] */
    {   /* 008f0525 ADD EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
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
    c->eip = 0x8f0528u; recomp_jump(c, 0x8f0539u); return;  /* 008f0528 JMP 0x8f0539 */
}
__attribute__((noinline)) void fn_008f052a(X86 *RECOMP_CTX c) {
    {   /* 008f052a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 008f052c MOV dword ptr [ESP + 0x38],EDI */
    c->r[0] = (c->r[4] + 0x38u);  /* 008f0530 LEA EAX,dword ptr [ESP + 0x38] */
    c->r[1] = 0x1u;  /* 008f0534 MOV ECX,0x1 */
    c->eip = 0x8f0534u; recomp_jump(c, 0x8f0539u); return;
}
__attribute__((noinline)) void fn_008f0539(X86 *RECOMP_CTX c) {
    {   /* 008f0539 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32(c->r[0]);  /* 008f053c MOV EBX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x8f053eu; recomp_jump(c, 0x8f055au); return; }  /* 008f053e JE 0x8f055a */
    c->eip = 0x8f053eu; recomp_jump(c, 0x8f0540u); return;
}
__attribute__((noinline)) void fn_008f0540(X86 *RECOMP_CTX c) {
    {   /* 008f0540 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0542u; recomp_jump(c, 0x8f055au); return; }  /* 008f0542 JE 0x8f055a */
    c->eip = 0x8f0542u; recomp_jump(c, 0x8f0544u); return;
}
__attribute__((noinline)) void fn_008f0544(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f0544 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f0547 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0548 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f054eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0548u; recomp_jump(c, 0x8f054eu); return;
}
__attribute__((noinline)) void fn_008f054e(X86 *RECOMP_CTX c) {
    {   /* 008f054e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0550u; recomp_jump(c, 0x8f055au); return; }  /* 008f0550 JNE 0x8f055a */
    c->eip = 0x8f0550u; recomp_jump(c, 0x8f0552u); return;
}
__attribute__((noinline)) void fn_008f0552(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f0552 MOV EDX,dword ptr [EDI] */
    {   /* 008f0554 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f0556 MOV ECX,EDI */
    {   /* 008f0558 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f055au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0558u; recomp_jump(c, 0x8f055au); return;
}
__attribute__((noinline)) void fn_008f055a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 008f055a MOV EDI,dword ptr [EBP + 0x4] */
    {   /* 008f055d CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8f055fu; recomp_jump(c, 0x8f0590u); return; }  /* 008f055f JE 0x8f0590 */
    c->eip = 0x8f055fu; recomp_jump(c, 0x8f0561u); return;
}
__attribute__((noinline)) void fn_008f0561(X86 *RECOMP_CTX c) {
    {   /* 008f0561 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0563u; recomp_jump(c, 0x8f057fu); return; }  /* 008f0563 JE 0x8f057f */
    c->eip = 0x8f0563u; recomp_jump(c, 0x8f0565u); return;
}
__attribute__((noinline)) void fn_008f0565(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f0565 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f0568 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0569 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f056fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0569u; recomp_jump(c, 0x8f056fu); return;
}
__attribute__((noinline)) void fn_008f056f(X86 *RECOMP_CTX c) {
    {   /* 008f056f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0571u; recomp_jump(c, 0x8f057fu); return; }  /* 008f0571 JNE 0x8f057f */
    c->eip = 0x8f0571u; recomp_jump(c, 0x8f0573u); return;
}
__attribute__((noinline)) void fn_008f0573(X86 *RECOMP_CTX c) {
    {   /* 008f0573 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0575u; recomp_jump(c, 0x8f057fu); return; }  /* 008f0575 JE 0x8f057f */
    c->eip = 0x8f0575u; recomp_jump(c, 0x8f0577u); return;
}
__attribute__((noinline)) void fn_008f0577(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f0577 MOV EDX,dword ptr [EDI] */
    {   /* 008f0579 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f057b MOV ECX,EDI */
    {   /* 008f057d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f057fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f057du; recomp_jump(c, 0x8f057fu); return;
}
__attribute__((noinline)) void fn_008f057f(X86 *RECOMP_CTX c) {
    {   /* 008f057f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[3]));  /* 008f0581 MOV dword ptr [EBP + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x8f0584u; recomp_jump(c, 0x8f0590u); return; }  /* 008f0584 JE 0x8f0590 */
    c->eip = 0x8f0584u; recomp_jump(c, 0x8f0586u); return;
}
__attribute__((noinline)) void fn_008f0586(X86 *RECOMP_CTX c) {
    {   /* 008f0586 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f0589 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f058a CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0590u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f058au; recomp_jump(c, 0x8f0590u); return;
}
__attribute__((noinline)) void fn_008f0590(X86 *RECOMP_CTX c) {
    {   /* 008f0590 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 008f0592 MOV ECX,EBP */
    {   /* 008f0594 CALL 0x6d6370 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0599u);
        recomp_call(c, 0x6d6370u);
    }
    c->eip = 0x8f0594u; recomp_jump(c, 0x8f0599u); return;
}
__attribute__((noinline)) void fn_008f0599(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x60u));  /* 008f0599 MOV EBX,dword ptr [ESI + 0x60] */
    {   /* 008f059c INC EBX */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[6]));  /* 008f059d MOV dword ptr [ESP + 0x38],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 008f05a1 MOV dword ptr [ESI + 0x60],EBX */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008f05a4 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[7] + 0x38u));  /* 008f05a8 MOV ECX,dword ptr [EDI + 0x38] */
    c->r[0] = (c->r[4] + 0x38u);  /* 008f05ab LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 008f05af PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f05b0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 008f05b1 LEA ECX,dword ptr [EDI + 0x40] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 008f05b4 MOV dword ptr [ESP + 0x2c],0x0 */
    {   /* 008f05bc CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f05c1u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f05bcu; recomp_jump(c, 0x8f05c1u); return;
}
__attribute__((noinline)) void fn_008f05c1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008f05c1 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008f05c4 DEC EAX */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 008f05c5 MOV dword ptr [ESP + 0x24],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008f05cd MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f05d0u; recomp_jump(c, 0x8f05d9u); return; }  /* 008f05d0 JNE 0x8f05d9 */
    c->eip = 0x8f05d0u; recomp_jump(c, 0x8f05d2u); return;
}
__attribute__((noinline)) void fn_008f05d2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008f05d2 MOV ECX,ESI */
    {   /* 008f05d4 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f05d9u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f05d4u; recomp_jump(c, 0x8f05d9u); return;
}
__attribute__((noinline)) void fn_008f05d9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 008f05d9 MOV EAX,dword ptr [EDI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008f05dc MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 008f05e0 INC EAX */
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
    wr32((c->r[7] + 0x38u), (uint32_t)(c->r[0]));  /* 008f05e1 MOV dword ptr [EDI + 0x38],EAX */
    {   /* 008f05e4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f05e5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f05e6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008f05e7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f05e8 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f05ef ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f05f2 RET 0x10 */
}
__attribute__((noinline)) void fn_008f0600(X86 *RECOMP_CTX c) {
    {   /* 008f0600 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0602 PUSH 0x993728 */
        uint32_t v_ = 0x993728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f0607 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f060d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f060e MOV dword ptr FS:[0x0],ESP */
    {   /* 008f0615 SUB ESP,0x8 */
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
    c->r[0] = rd32(0xb4f1a8u);  /* 008f0618 MOV EAX,dword ptr [0xb4f1a8] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008f061d MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 008f0621 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (uint32_t)(rd8((c->r[0] + 0x9u)));  /* 008f0622 MOVZX EBX,byte ptr [EAX + 0x9] */
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 008f0626 MOV EAX,dword ptr [EDX + 0xc] */
    {   /* 008f0629 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f062a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb52058u);  /* 008f062b MOV ESI,dword ptr [0xb52058] */
    {   /* 008f0631 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0632 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 008f0633 MOV dword ptr [ESP + 0x14],ECX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 008f0637 MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 008f063f CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0644u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x8f063fu; recomp_jump(c, 0x8f0644u); return;
}
__attribute__((noinline)) void fn_008f0644(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f3a0u);  /* 008f0644 MOV EAX,dword ptr [0xb4f3a0] */
    c->r[5] = rd32((c->r[0] * 8u + 0xb519a0u));  /* 008f0649 MOV EBP,dword ptr [EAX*0x8 + 0xb519a0] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008f0650 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008f0653 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x8f0655u; recomp_jump(c, 0x8f0686u); return; }  /* 008f0655 JE 0x8f0686 */
    c->eip = 0x8f0655u; recomp_jump(c, 0x8f0657u); return;
}
__attribute__((noinline)) void fn_008f0657(X86 *RECOMP_CTX c) {
    {   /* 008f0657 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0659u; recomp_jump(c, 0x8f0675u); return; }  /* 008f0659 JE 0x8f0675 */
    c->eip = 0x8f0659u; recomp_jump(c, 0x8f065bu); return;
}
__attribute__((noinline)) void fn_008f065b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008f065b LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008f065e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f065f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0665u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f065fu; recomp_jump(c, 0x8f0665u); return;
}
__attribute__((noinline)) void fn_008f0665(X86 *RECOMP_CTX c) {
    {   /* 008f0665 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0667u; recomp_jump(c, 0x8f0675u); return; }  /* 008f0667 JNE 0x8f0675 */
    c->eip = 0x8f0667u; recomp_jump(c, 0x8f0669u); return;
}
__attribute__((noinline)) void fn_008f0669(X86 *RECOMP_CTX c) {
    {   /* 008f0669 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f066bu; recomp_jump(c, 0x8f0675u); return; }  /* 008f066b JE 0x8f0675 */
    c->eip = 0x8f066bu; recomp_jump(c, 0x8f066du); return;
}
__attribute__((noinline)) void fn_008f066d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f066d MOV EDX,dword ptr [EDI] */
    {   /* 008f066f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f0671 MOV ECX,EDI */
    {   /* 008f0673 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0675u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0673u; recomp_jump(c, 0x8f0675u); return;
}
__attribute__((noinline)) void fn_008f0675(X86 *RECOMP_CTX c) {
    {   /* 008f0675 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[5]));  /* 008f0677 MOV dword ptr [ESI + 0x44],EBP */
    if (c->eflags_zf) { c->eip = 0x8f067au; recomp_jump(c, 0x8f0686u); return; }  /* 008f067a JE 0x8f0686 */
    c->eip = 0x8f067au; recomp_jump(c, 0x8f067cu); return;
}
__attribute__((noinline)) void fn_008f067c(X86 *RECOMP_CTX c) {
    {   /* 008f067c ADD EBP,0x4 */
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
    {   /* 008f067f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0680 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0686u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0680u; recomp_jump(c, 0x8f0686u); return;
}
__attribute__((noinline)) void fn_008f0686(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f1a8u);  /* 008f0686 MOV EAX,dword ptr [0xb4f1a8] */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 008f068b MOV ECX,dword ptr [EAX + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 008f068e MOV EDX,dword ptr [ECX] */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 008f0690 MOV ECX,dword ptr [ESP + 0x34] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 008f0694 MOV EAX,dword ptr [ESI + 0x24] */
    c->r[5] = rd32(c->r[0]);  /* 008f0697 MOV EBP,dword ptr [EAX] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 008f0699 MOV dword ptr [ESP + 0x30],EDX */
    c->r[2] = rd32(c->r[1]);  /* 008f069d MOV EDX,dword ptr [ECX] */
    {   /* 008f069f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f06a0 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f06a6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f06a0u; recomp_jump(c, 0x8f06a6u); return;
}
__attribute__((noinline)) void fn_008f06a6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 008f06a6 MOV EDI,dword ptr [EBP + 0x4] */
    c->r[3] = c->r[0];  /* 008f06a9 MOV EBX,EAX */
    {   /* 008f06ab CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8f06adu; recomp_jump(c, 0x8f06deu); return; }  /* 008f06ad JE 0x8f06de */
    c->eip = 0x8f06adu; recomp_jump(c, 0x8f06afu); return;
}
__attribute__((noinline)) void fn_008f06af(X86 *RECOMP_CTX c) {
    {   /* 008f06af TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f06b1u; recomp_jump(c, 0x8f06cdu); return; }  /* 008f06b1 JE 0x8f06cd */
    c->eip = 0x8f06b1u; recomp_jump(c, 0x8f06b3u); return;
}
__attribute__((noinline)) void fn_008f06b3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f06b3 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f06b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f06b7 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f06bdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f06b7u; recomp_jump(c, 0x8f06bdu); return;
}
__attribute__((noinline)) void fn_008f06bd(X86 *RECOMP_CTX c) {
    {   /* 008f06bd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f06bfu; recomp_jump(c, 0x8f06cdu); return; }  /* 008f06bf JNE 0x8f06cd */
    c->eip = 0x8f06bfu; recomp_jump(c, 0x8f06c1u); return;
}
__attribute__((noinline)) void fn_008f06c1(X86 *RECOMP_CTX c) {
    {   /* 008f06c1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f06c3u; recomp_jump(c, 0x8f06cdu); return; }  /* 008f06c3 JE 0x8f06cd */
    c->eip = 0x8f06c3u; recomp_jump(c, 0x8f06c5u); return;
}
__attribute__((noinline)) void fn_008f06c5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f06c5 MOV EDX,dword ptr [EDI] */
    {   /* 008f06c7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f06c9 MOV ECX,EDI */
    {   /* 008f06cb CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f06cdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f06cbu; recomp_jump(c, 0x8f06cdu); return;
}
__attribute__((noinline)) void fn_008f06cd(X86 *RECOMP_CTX c) {
    {   /* 008f06cd TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[3]));  /* 008f06cf MOV dword ptr [EBP + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x8f06d2u; recomp_jump(c, 0x8f06deu); return; }  /* 008f06d2 JE 0x8f06de */
    c->eip = 0x8f06d2u; recomp_jump(c, 0x8f06d4u); return;
}
__attribute__((noinline)) void fn_008f06d4(X86 *RECOMP_CTX c) {
    {   /* 008f06d4 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f06d7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f06d8 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f06deu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f06d8u; recomp_jump(c, 0x8f06deu); return;
}
__attribute__((noinline)) void fn_008f06de(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008f06de MOV EAX,dword ptr [ESP + 0x34] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008f06e2 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008f06e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f06e7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f06e8 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f06edu);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f06e8u; recomp_jump(c, 0x8f06edu); return;
}
__attribute__((noinline)) void fn_008f06ed(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 008f06ed MOV EDX,dword ptr [ESP + 0x30] */
    c->r[0] = rd32((c->r[2] + 0x114u));  /* 008f06f1 MOV EAX,dword ptr [EDX + 0x114] */
    {   /* 008f06f7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 008f06f9 MOV ECX,dword ptr [ESI + 0x24] */
    c->r[5] = rd32((c->r[1] + 0x18u));  /* 008f06fc MOV EBP,dword ptr [ECX + 0x18] */
    if (c->eflags_zf) { c->eip = 0x8f06ffu; recomp_jump(c, 0x8f070eu); return; }  /* 008f06ff JE 0x8f070e */
    c->eip = 0x8f06ffu; recomp_jump(c, 0x8f0701u); return;
}
__attribute__((noinline)) void fn_008f0701(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 008f0701 MOV EDI,dword ptr [ESP + 0x34] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 008f0705 MOV CL,byte ptr [ESP + 0x14] */
    {   /* 008f0709 ADD EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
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
    c->eip = 0x8f070cu; recomp_jump(c, 0x8f071du); return;  /* 008f070c JMP 0x8f071d */
}
__attribute__((noinline)) void fn_008f070e(X86 *RECOMP_CTX c) {
    {   /* 008f070e XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[7]));  /* 008f0710 MOV dword ptr [ESP + 0x34],EDI */
    c->r[0] = (c->r[4] + 0x34u);  /* 008f0714 LEA EAX,dword ptr [ESP + 0x34] */
    c->r[1] = 0x1u;  /* 008f0718 MOV ECX,0x1 */
    c->eip = 0x8f0718u; recomp_jump(c, 0x8f071du); return;
}
__attribute__((noinline)) void fn_008f071d(X86 *RECOMP_CTX c) {
    {   /* 008f071d TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32(c->r[0]);  /* 008f0720 MOV EBX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x8f0722u; recomp_jump(c, 0x8f073eu); return; }  /* 008f0722 JE 0x8f073e */
    c->eip = 0x8f0722u; recomp_jump(c, 0x8f0724u); return;
}
__attribute__((noinline)) void fn_008f0724(X86 *RECOMP_CTX c) {
    {   /* 008f0724 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0726u; recomp_jump(c, 0x8f073eu); return; }  /* 008f0726 JE 0x8f073e */
    c->eip = 0x8f0726u; recomp_jump(c, 0x8f0728u); return;
}
__attribute__((noinline)) void fn_008f0728(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f0728 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f072b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f072c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0732u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f072cu; recomp_jump(c, 0x8f0732u); return;
}
__attribute__((noinline)) void fn_008f0732(X86 *RECOMP_CTX c) {
    {   /* 008f0732 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0734u; recomp_jump(c, 0x8f073eu); return; }  /* 008f0734 JNE 0x8f073e */
    c->eip = 0x8f0734u; recomp_jump(c, 0x8f0736u); return;
}
__attribute__((noinline)) void fn_008f0736(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f0736 MOV EDX,dword ptr [EDI] */
    {   /* 008f0738 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f073a MOV ECX,EDI */
    {   /* 008f073c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f073eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f073cu; recomp_jump(c, 0x8f073eu); return;
}
__attribute__((noinline)) void fn_008f073e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 008f073e MOV EDI,dword ptr [EBP + 0x4] */
    {   /* 008f0741 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8f0743u; recomp_jump(c, 0x8f0774u); return; }  /* 008f0743 JE 0x8f0774 */
    c->eip = 0x8f0743u; recomp_jump(c, 0x8f0745u); return;
}
__attribute__((noinline)) void fn_008f0745(X86 *RECOMP_CTX c) {
    {   /* 008f0745 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0747u; recomp_jump(c, 0x8f0763u); return; }  /* 008f0747 JE 0x8f0763 */
    c->eip = 0x8f0747u; recomp_jump(c, 0x8f0749u); return;
}
__attribute__((noinline)) void fn_008f0749(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f0749 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f074c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f074d CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0753u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f074du; recomp_jump(c, 0x8f0753u); return;
}
__attribute__((noinline)) void fn_008f0753(X86 *RECOMP_CTX c) {
    {   /* 008f0753 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0755u; recomp_jump(c, 0x8f0763u); return; }  /* 008f0755 JNE 0x8f0763 */
    c->eip = 0x8f0755u; recomp_jump(c, 0x8f0757u); return;
}
__attribute__((noinline)) void fn_008f0757(X86 *RECOMP_CTX c) {
    {   /* 008f0757 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0759u; recomp_jump(c, 0x8f0763u); return; }  /* 008f0759 JE 0x8f0763 */
    c->eip = 0x8f0759u; recomp_jump(c, 0x8f075bu); return;
}
__attribute__((noinline)) void fn_008f075b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f075b MOV EDX,dword ptr [EDI] */
    {   /* 008f075d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f075f MOV ECX,EDI */
    {   /* 008f0761 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0763u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0761u; recomp_jump(c, 0x8f0763u); return;
}
__attribute__((noinline)) void fn_008f0763(X86 *RECOMP_CTX c) {
    {   /* 008f0763 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[3]));  /* 008f0765 MOV dword ptr [EBP + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x8f0768u; recomp_jump(c, 0x8f0774u); return; }  /* 008f0768 JE 0x8f0774 */
    c->eip = 0x8f0768u; recomp_jump(c, 0x8f076au); return;
}
__attribute__((noinline)) void fn_008f076a(X86 *RECOMP_CTX c) {
    {   /* 008f076a ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f076d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f076e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0774u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f076eu; recomp_jump(c, 0x8f0774u); return;
}
__attribute__((noinline)) void fn_008f0774(X86 *RECOMP_CTX c) {
    {   /* 008f0774 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 008f0776 MOV ECX,EBP */
    {   /* 008f0778 CALL 0x6d6370 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f077du);
        recomp_call(c, 0x6d6370u);
    }
    c->eip = 0x8f0778u; recomp_jump(c, 0x8f077du); return;
}
__attribute__((noinline)) void fn_008f077d(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x60u));  /* 008f077d MOV EBX,dword ptr [ESI + 0x60] */
    {   /* 008f0780 INC EBX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 008f0781 MOV dword ptr [ESP + 0x34],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 008f0785 MOV dword ptr [ESI + 0x60],EBX */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008f0788 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[7] + 0x38u));  /* 008f078c MOV ECX,dword ptr [EDI + 0x38] */
    c->r[0] = (c->r[4] + 0x34u);  /* 008f078f LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 008f0793 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0794 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 008f0795 LEA ECX,dword ptr [EDI + 0x40] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 008f0798 MOV dword ptr [ESP + 0x28],0x0 */
    {   /* 008f07a0 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f07a5u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f07a0u; recomp_jump(c, 0x8f07a5u); return;
}
__attribute__((noinline)) void fn_008f07a5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008f07a5 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008f07a8 DEC EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 008f07a9 MOV dword ptr [ESP + 0x20],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008f07b1 MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f07b4u; recomp_jump(c, 0x8f07bdu); return; }  /* 008f07b4 JNE 0x8f07bd */
    c->eip = 0x8f07b4u; recomp_jump(c, 0x8f07b6u); return;
}
__attribute__((noinline)) void fn_008f07b6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008f07b6 MOV ECX,ESI */
    {   /* 008f07b8 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f07bdu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f07b8u; recomp_jump(c, 0x8f07bdu); return;
}
__attribute__((noinline)) void fn_008f07bd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 008f07bd MOV EAX,dword ptr [EDI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008f07c0 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008f07c4 INC EAX */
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
    wr32((c->r[7] + 0x38u), (uint32_t)(c->r[0]));  /* 008f07c5 MOV dword ptr [EDI + 0x38],EAX */
    {   /* 008f07c8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f07c9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f07ca POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008f07cb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f07cc MOV dword ptr FS:[0x0],ECX */
    {   /* 008f07d3 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f07d6 RET 0x10 */
}
__attribute__((noinline)) void fn_008f07e0(X86 *RECOMP_CTX c) {
    {   /* 008f07e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f07e2 PUSH 0x993768 */
        uint32_t v_ = 0x993768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f07e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f07ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f07ee MOV dword ptr FS:[0x0],ESP */
    {   /* 008f07f5 SUB ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    c->r[0] = rd32(0xb51b9cu);  /* 008f07f8 MOV EAX,dword ptr [0xb51b9c] */
    c->r[2] = rd32((c->r[0] + 0x24u));  /* 008f07fd MOV EDX,dword ptr [EAX + 0x24] */
    {   /* 008f0800 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(c->r[2]);  /* 008f0801 MOV EBX,dword ptr [EDX] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 008f0803 MOV dword ptr [ESP + 0x4],ECX */
    c->r[1] = rd32(0xb4f1a8u);  /* 008f0807 MOV ECX,dword ptr [0xb4f1a8] */
    c->r[1] = (uint32_t)(rd8((c->r[1] + 0x9u)));  /* 008f080d MOVZX ECX,byte ptr [ECX + 0x9] */
    {   /* 008f0811 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0812 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x44u));  /* 008f0813 MOV ESI,dword ptr [ESP + 0x44] */
    {   /* 008f0817 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 008f0818 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32(c->r[6]);  /* 008f081c MOV EAX,dword ptr [ESI] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 008f081e MOV dword ptr [ESP + 0x18],ECX */
    {   /* 008f0822 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f0823 MOV ECX,ESI */
    {   /* 008f0825 CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f082bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0825u; recomp_jump(c, 0x8f082bu); return;
}
__attribute__((noinline)) void fn_008f082b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 008f082b MOV EDI,dword ptr [EBX + 0x4] */
    c->r[5] = c->r[0];  /* 008f082e MOV EBP,EAX */
    {   /* 008f0830 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x8f0832u; recomp_jump(c, 0x8f0863u); return; }  /* 008f0832 JE 0x8f0863 */
    c->eip = 0x8f0832u; recomp_jump(c, 0x8f0834u); return;
}
__attribute__((noinline)) void fn_008f0834(X86 *RECOMP_CTX c) {
    {   /* 008f0834 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0836u; recomp_jump(c, 0x8f0852u); return; }  /* 008f0836 JE 0x8f0852 */
    c->eip = 0x8f0836u; recomp_jump(c, 0x8f0838u); return;
}
__attribute__((noinline)) void fn_008f0838(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008f0838 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008f083b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f083c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0842u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f083cu; recomp_jump(c, 0x8f0842u); return;
}
__attribute__((noinline)) void fn_008f0842(X86 *RECOMP_CTX c) {
    {   /* 008f0842 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0844u; recomp_jump(c, 0x8f0852u); return; }  /* 008f0844 JNE 0x8f0852 */
    c->eip = 0x8f0844u; recomp_jump(c, 0x8f0846u); return;
}
__attribute__((noinline)) void fn_008f0846(X86 *RECOMP_CTX c) {
    {   /* 008f0846 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0848u; recomp_jump(c, 0x8f0852u); return; }  /* 008f0848 JE 0x8f0852 */
    c->eip = 0x8f0848u; recomp_jump(c, 0x8f084au); return;
}
__attribute__((noinline)) void fn_008f084a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f084a MOV EDX,dword ptr [EDI] */
    {   /* 008f084c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f084e MOV ECX,EDI */
    {   /* 008f0850 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0852u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0850u; recomp_jump(c, 0x8f0852u); return;
}
__attribute__((noinline)) void fn_008f0852(X86 *RECOMP_CTX c) {
    {   /* 008f0852 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 008f0854 MOV dword ptr [EBX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x8f0857u; recomp_jump(c, 0x8f0863u); return; }  /* 008f0857 JE 0x8f0863 */
    c->eip = 0x8f0857u; recomp_jump(c, 0x8f0859u); return;
}
__attribute__((noinline)) void fn_008f0859(X86 *RECOMP_CTX c) {
    {   /* 008f0859 ADD EBP,0x4 */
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
    {   /* 008f085c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f085d CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0863u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f085du; recomp_jump(c, 0x8f0863u); return;
}
__attribute__((noinline)) void fn_008f0863(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008f0863 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008f0867 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0868 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f0869 MOV ECX,EDI */
    {   /* 008f086b CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0870u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f086bu; recomp_jump(c, 0x8f0870u); return;
}
__attribute__((noinline)) void fn_008f0870(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 008f0870 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 008f0874 MOV ECX,dword ptr [EAX + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008f0877 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[3] = rd32((c->r[1] + 0x4u));  /* 008f087b MOV EBX,dword ptr [ECX + 0x4] */
    {   /* 008f087e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f087f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f0880 MOV ECX,EDI */
    {   /* 008f0882 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0887u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x8f0882u; recomp_jump(c, 0x8f0887u); return;
}
__attribute__((noinline)) void fn_008f0887(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 008f0887 MOV EDI,dword ptr [EBX + 0x4] */
    c->r[5] = c->r[0];  /* 008f088a MOV EBP,EAX */
    {   /* 008f088c CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x8f088eu; recomp_jump(c, 0x8f08bfu); return; }  /* 008f088e JE 0x8f08bf */
    c->eip = 0x8f088eu; recomp_jump(c, 0x8f0890u); return;
}
__attribute__((noinline)) void fn_008f0890(X86 *RECOMP_CTX c) {
    {   /* 008f0890 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0892u; recomp_jump(c, 0x8f08aeu); return; }  /* 008f0892 JE 0x8f08ae */
    c->eip = 0x8f0892u; recomp_jump(c, 0x8f0894u); return;
}
__attribute__((noinline)) void fn_008f0894(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f0894 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f0897 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0898 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f089eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0898u; recomp_jump(c, 0x8f089eu); return;
}
__attribute__((noinline)) void fn_008f089e(X86 *RECOMP_CTX c) {
    {   /* 008f089e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f08a0u; recomp_jump(c, 0x8f08aeu); return; }  /* 008f08a0 JNE 0x8f08ae */
    c->eip = 0x8f08a0u; recomp_jump(c, 0x8f08a2u); return;
}
__attribute__((noinline)) void fn_008f08a2(X86 *RECOMP_CTX c) {
    {   /* 008f08a2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f08a4u; recomp_jump(c, 0x8f08aeu); return; }  /* 008f08a4 JE 0x8f08ae */
    c->eip = 0x8f08a4u; recomp_jump(c, 0x8f08a6u); return;
}
__attribute__((noinline)) void fn_008f08a6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f08a6 MOV EDX,dword ptr [EDI] */
    {   /* 008f08a8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f08aa MOV ECX,EDI */
    {   /* 008f08ac CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f08aeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f08acu; recomp_jump(c, 0x8f08aeu); return;
}
__attribute__((noinline)) void fn_008f08ae(X86 *RECOMP_CTX c) {
    {   /* 008f08ae TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 008f08b0 MOV dword ptr [EBX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x8f08b3u; recomp_jump(c, 0x8f08bfu); return; }  /* 008f08b3 JE 0x8f08bf */
    c->eip = 0x8f08b3u; recomp_jump(c, 0x8f08b5u); return;
}
__attribute__((noinline)) void fn_008f08b5(X86 *RECOMP_CTX c) {
    {   /* 008f08b5 ADD EBP,0x4 */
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
    {   /* 008f08b8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f08b9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f08bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f08b9u; recomp_jump(c, 0x8f08bfu); return;
}
__attribute__((noinline)) void fn_008f08bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008f08bf MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008f08c3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f08c4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f08c5 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f08cau);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f08c5u; recomp_jump(c, 0x8f08cau); return;
}
__attribute__((noinline)) void fn_008f08ca(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 008f08ca MOV EBP,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 008f08ce MOV ECX,dword ptr [EBP + 0x24] */
    c->r[6] = rd32((c->r[1] + 0x8u));  /* 008f08d1 MOV ESI,dword ptr [ECX + 0x8] */
    c->r[0] = rd32(0xb4f414u);  /* 008f08d4 MOV EAX,dword ptr [0xb4f414] */
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 008f08d9 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 008f08dc ADD ESI,0x4 */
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
    {   /* 008f08df CMP EDI,EAX */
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
    c->r[3] = c->r[0];  /* 008f08e1 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8f08e3u; recomp_jump(c, 0x8f0913u); return; }  /* 008f08e3 JE 0x8f0913 */
    c->eip = 0x8f08e3u; recomp_jump(c, 0x8f08e5u); return;
}
__attribute__((noinline)) void fn_008f08e5(X86 *RECOMP_CTX c) {
    {   /* 008f08e5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f08e7u; recomp_jump(c, 0x8f0903u); return; }  /* 008f08e7 JE 0x8f0903 */
    c->eip = 0x8f08e7u; recomp_jump(c, 0x8f08e9u); return;
}
__attribute__((noinline)) void fn_008f08e9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 008f08e9 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 008f08ec PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f08ed CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f08f3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f08edu; recomp_jump(c, 0x8f08f3u); return;
}
__attribute__((noinline)) void fn_008f08f3(X86 *RECOMP_CTX c) {
    {   /* 008f08f3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f08f5u; recomp_jump(c, 0x8f0903u); return; }  /* 008f08f5 JNE 0x8f0903 */
    c->eip = 0x8f08f5u; recomp_jump(c, 0x8f08f7u); return;
}
__attribute__((noinline)) void fn_008f08f7(X86 *RECOMP_CTX c) {
    {   /* 008f08f7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f08f9u; recomp_jump(c, 0x8f0903u); return; }  /* 008f08f9 JE 0x8f0903 */
    c->eip = 0x8f08f9u; recomp_jump(c, 0x8f08fbu); return;
}
__attribute__((noinline)) void fn_008f08fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008f08fb MOV EAX,dword ptr [EDI] */
    {   /* 008f08fd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f08ff MOV ECX,EDI */
    {   /* 008f0901 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0903u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0901u; recomp_jump(c, 0x8f0903u); return;
}
__attribute__((noinline)) void fn_008f0903(X86 *RECOMP_CTX c) {
    {   /* 008f0903 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 008f0905 MOV dword ptr [ESI],EBX */
    if (c->eflags_zf) { c->eip = 0x8f0907u; recomp_jump(c, 0x8f0913u); return; }  /* 008f0907 JE 0x8f0913 */
    c->eip = 0x8f0907u; recomp_jump(c, 0x8f0909u); return;
}
__attribute__((noinline)) void fn_008f0909(X86 *RECOMP_CTX c) {
    {   /* 008f0909 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f090c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f090d CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0913u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f090du; recomp_jump(c, 0x8f0913u); return;
}
__attribute__((noinline)) void fn_008f0913(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 008f0913 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[1] + 0xcu));  /* 008f0916 MOV EDI,dword ptr [ECX + 0xc] */
    c->r[0] = rd32(0xb4f3c8u);  /* 008f0919 MOV EAX,dword ptr [0xb4f3c8] */
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 008f091e MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 008f0921 CMP ESI,EAX */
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
    c->r[3] = c->r[0];  /* 008f0923 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8f0925u; recomp_jump(c, 0x8f0956u); return; }  /* 008f0925 JE 0x8f0956 */
    c->eip = 0x8f0925u; recomp_jump(c, 0x8f0927u); return;
}
__attribute__((noinline)) void fn_008f0927(X86 *RECOMP_CTX c) {
    {   /* 008f0927 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0929u; recomp_jump(c, 0x8f0945u); return; }  /* 008f0929 JE 0x8f0945 */
    c->eip = 0x8f0929u; recomp_jump(c, 0x8f092bu); return;
}
__attribute__((noinline)) void fn_008f092b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 008f092b LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 008f092e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f092f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0935u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f092fu; recomp_jump(c, 0x8f0935u); return;
}
__attribute__((noinline)) void fn_008f0935(X86 *RECOMP_CTX c) {
    {   /* 008f0935 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0937u; recomp_jump(c, 0x8f0945u); return; }  /* 008f0937 JNE 0x8f0945 */
    c->eip = 0x8f0937u; recomp_jump(c, 0x8f0939u); return;
}
__attribute__((noinline)) void fn_008f0939(X86 *RECOMP_CTX c) {
    {   /* 008f0939 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f093bu; recomp_jump(c, 0x8f0945u); return; }  /* 008f093b JE 0x8f0945 */
    c->eip = 0x8f093bu; recomp_jump(c, 0x8f093du); return;
}
__attribute__((noinline)) void fn_008f093d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 008f093d MOV EAX,dword ptr [ESI] */
    {   /* 008f093f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f0941 MOV ECX,ESI */
    {   /* 008f0943 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0945u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0943u; recomp_jump(c, 0x8f0945u); return;
}
__attribute__((noinline)) void fn_008f0945(X86 *RECOMP_CTX c) {
    {   /* 008f0945 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[3]));  /* 008f0947 MOV dword ptr [EDI + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x8f094au; recomp_jump(c, 0x8f0956u); return; }  /* 008f094a JE 0x8f0956 */
    c->eip = 0x8f094au; recomp_jump(c, 0x8f094cu); return;
}
__attribute__((noinline)) void fn_008f094c(X86 *RECOMP_CTX c) {
    {   /* 008f094c ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f094f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0950 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0956u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0950u; recomp_jump(c, 0x8f0956u); return;
}
__attribute__((noinline)) void fn_008f0956(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 008f0956 MOV ESI,dword ptr [ESP + 0x18] */
    {   /* 008f095a CMP ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f095du; recomp_jump(c, 0x8f0a82u); return; }  /* 008f095d JNE 0x8f0a82 */
    c->eip = 0x8f095du; recomp_jump(c, 0x8f0963u); return;
}
__attribute__((noinline)) void fn_008f0963(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f0963 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f0963u; recomp_jump(c, 0x8f0969u); return;
}
__attribute__((noinline)) void fn_008f0969(X86 *RECOMP_CTX c) {
    {   /* 008f0969 CMP ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f096c FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f0972u; recomp_jump(c, 0x8f0a97u); return; }  /* 008f0972 JNE 0x8f0a97 */
    c->eip = 0x8f0972u; recomp_jump(c, 0x8f0978u); return;
}
__attribute__((noinline)) void fn_008f0978(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f0978 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f0978u; recomp_jump(c, 0x8f097eu); return;
}
__attribute__((noinline)) void fn_008f097e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f097e FLD float ptr [0xa60f94] */
    c->eip = 0x8f097eu; recomp_jump(c, 0x8f0984u); return;
}
__attribute__((noinline)) void fn_008f0984(X86 *RECOMP_CTX c) {
    {   /* 008f0984 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008f0988 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008f098c SUB ESP,0x10 */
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
    {   /* 008f098f FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008f0993 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = c->r[4];  /* 008f0997 MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 008f0999 MOV dword ptr [ECX],EDX */
    {   /* 008f099b FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008f099f MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f09a3 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 008f09a6 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 008f09aa MOV EAX,dword ptr [ESP + 0x38] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 008f09ae MOV dword ptr [ECX + 0x8],EDX */
    {   /* 008f09b1 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 008f09b3 MOV dword ptr [ECX + 0xc],EAX */
    {   /* 008f09b6 CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f09bbu);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f09b6u; recomp_jump(c, 0x8f09bbu); return;
}
__attribute__((noinline)) void fn_008f09bb(X86 *RECOMP_CTX c) {
    {   /* 008f09bb ADD ESP,0x14 */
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
    {   /* 008f09be CMP ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f09c1u; recomp_jump(c, 0x8f0ab1u); return; }  /* 008f09c1 JNE 0x8f0ab1 */
    c->eip = 0x8f09c1u; recomp_jump(c, 0x8f09c7u); return;
}
__attribute__((noinline)) void fn_008f09c7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f09c7 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f09c7u; recomp_jump(c, 0x8f09cdu); return;
}
__attribute__((noinline)) void fn_008f09cd(X86 *RECOMP_CTX c) {
    {   /* 008f09cd CMP ESI,0x6 */
        uint32_t a_ = c->r[6], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f09d0 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f09d6u; recomp_jump(c, 0x8f0ac6u); return; }  /* 008f09d6 JNE 0x8f0ac6 */
    c->eip = 0x8f09d6u; recomp_jump(c, 0x8f09dcu); return;
}
__attribute__((noinline)) void fn_008f09dc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f09dc FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f09dcu; recomp_jump(c, 0x8f09e2u); return;
}
__attribute__((noinline)) void fn_008f09e2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f09e2 FLD float ptr [0xa60f94] */
    c->eip = 0x8f09e2u; recomp_jump(c, 0x8f09e8u); return;
}
__attribute__((noinline)) void fn_008f09e8(X86 *RECOMP_CTX c) {
    {   /* 008f09e8 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008f09ec MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008f09f0 SUB ESP,0x10 */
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
    {   /* 008f09f3 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008f09f7 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = c->r[4];  /* 008f09fb MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 008f09fd MOV dword ptr [ECX],EDX */
    {   /* 008f09ff FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008f0a03 MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f0a07 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 008f0a0a FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 008f0a0e MOV EAX,dword ptr [ESP + 0x38] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 008f0a12 MOV dword ptr [ECX + 0x8],EDX */
    {   /* 008f0a15 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 008f0a17 MOV dword ptr [ECX + 0xc],EAX */
    {   /* 008f0a1a CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0a1fu);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f0a1au; recomp_jump(c, 0x8f0a1fu); return;
}
__attribute__((noinline)) void fn_008f0a1f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x60u))) & 0xffu);  /* 008f0a1f MOV AL,byte ptr [ESP + 0x60] */
    {   /* 008f0a23 ADD ESP,0x14 */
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
    {   /* 008f0a26 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0a28u; recomp_jump(c, 0x8f0a6du); return; }  /* 008f0a28 JE 0x8f0a6d */
    c->eip = 0x8f0a28u; recomp_jump(c, 0x8f0a2au); return;
}
__attribute__((noinline)) void fn_008f0a2a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x60u));  /* 008f0a2a MOV ESI,dword ptr [EBP + 0x60] */
    {   /* 008f0a2d INC ESI */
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[5]));  /* 008f0a2e MOV dword ptr [ESP + 0x4c],EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[6]));  /* 008f0a32 MOV dword ptr [EBP + 0x60],ESI */
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 008f0a35 MOV ESI,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 008f0a39 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x4cu);  /* 008f0a3c LEA ECX,dword ptr [ESP + 0x4c] */
    {   /* 008f0a40 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0a41 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 008f0a42 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x0u));  /* 008f0a45 MOV dword ptr [ESP + 0x3c],0x0 */
    {   /* 008f0a4d CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0a52u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f0a4du; recomp_jump(c, 0x8f0a52u); return;
}
__attribute__((noinline)) void fn_008f0a52(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 008f0a52 MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 008f0a55 DEC EAX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 008f0a56 MOV dword ptr [ESP + 0x34],0xffffffff */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[0]));  /* 008f0a5e MOV dword ptr [EBP + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f0a61u; recomp_jump(c, 0x8f0a6au); return; }  /* 008f0a61 JNE 0x8f0a6a */
    c->eip = 0x8f0a61u; recomp_jump(c, 0x8f0a63u); return;
}
__attribute__((noinline)) void fn_008f0a63(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 008f0a63 MOV ECX,EBP */
    {   /* 008f0a65 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0a6au);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f0a65u; recomp_jump(c, 0x8f0a6au); return;
}
__attribute__((noinline)) void fn_008f0a6a(X86 *RECOMP_CTX c) {
    {   /* 008f0a6a INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x8f0a6au; recomp_jump(c, 0x8f0a6du); return;
}
__attribute__((noinline)) void fn_008f0a6d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 008f0a6d MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 008f0a71 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f0a72 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f0a73 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f0a74 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f0a7b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 008f0a7c ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 008f0a7f RET 0x14 */
}
__attribute__((noinline)) void fn_008f0a82(X86 *RECOMP_CTX c) {
    {   /* 008f0a82 CMP ESI,0x3 */
        uint32_t a_ = c->r[6], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f0a85 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f0a8bu; recomp_jump(c, 0x8f0969u); return; }  /* 008f0a8b JNE 0x8f0969 */
    c->eip = 0x8f0a8bu; recomp_jump(c, 0x8f0a91u); return;
}
__attribute__((noinline)) void fn_008f0a91(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f0a91 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f0a91u; recomp_jump(c, 0x8f0a97u); return;
}
__attribute__((noinline)) void fn_008f0a97(X86 *RECOMP_CTX c) {
    {   /* 008f0a97 CMP ESI,0x1 */
        uint32_t a_ = c->r[6], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f0a9a FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f0aa0u; recomp_jump(c, 0x8f097eu); return; }  /* 008f0aa0 JNE 0x8f097e */
    c->eip = 0x8f0aa0u; recomp_jump(c, 0x8f0aa6u); return;
}
__attribute__((noinline)) void fn_008f0aa6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f0aa6 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f0aacu; recomp_jump(c, 0x8f0984u); return;  /* 008f0aac JMP 0x8f0984 */
}
__attribute__((noinline)) void fn_008f0ab1(X86 *RECOMP_CTX c) {
    {   /* 008f0ab1 CMP ESI,0x7 */
        uint32_t a_ = c->r[6], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f0ab4 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f0abau; recomp_jump(c, 0x8f09cdu); return; }  /* 008f0aba JNE 0x8f09cd */
    c->eip = 0x8f0abau; recomp_jump(c, 0x8f0ac0u); return;
}
__attribute__((noinline)) void fn_008f0ac0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f0ac0 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f0ac0u; recomp_jump(c, 0x8f0ac6u); return;
}
__attribute__((noinline)) void fn_008f0ac6(X86 *RECOMP_CTX c) {
    {   /* 008f0ac6 CMP ESI,0x5 */
        uint32_t a_ = c->r[6], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f0ac9 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f0acfu; recomp_jump(c, 0x8f09e2u); return; }  /* 008f0acf JNE 0x8f09e2 */
    c->eip = 0x8f0acfu; recomp_jump(c, 0x8f0ad5u); return;
}
__attribute__((noinline)) void fn_008f0ad5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f0ad5 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f0adbu; recomp_jump(c, 0x8f09e8u); return;  /* 008f0adb JMP 0x8f09e8 */
}
__attribute__((noinline)) void fn_008f0ae0(X86 *RECOMP_CTX c) {
    {   /* 008f0ae0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0ae2 PUSH 0x993768 */
        uint32_t v_ = 0x993768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f0ae7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f0aed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f0aee MOV dword ptr FS:[0x0],ESP */
    {   /* 008f0af5 SUB ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    c->r[0] = rd32(0xb52034u);  /* 008f0af8 MOV EAX,dword ptr [0xb52034] */
    c->r[2] = rd32((c->r[0] + 0x24u));  /* 008f0afd MOV EDX,dword ptr [EAX + 0x24] */
    {   /* 008f0b00 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(c->r[2]);  /* 008f0b01 MOV EBX,dword ptr [EDX] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 008f0b03 MOV dword ptr [ESP + 0x4],ECX */
    c->r[1] = rd32(0xb4f1a8u);  /* 008f0b07 MOV ECX,dword ptr [0xb4f1a8] */
    c->r[1] = (uint32_t)(rd8((c->r[1] + 0x9u)));  /* 008f0b0d MOVZX ECX,byte ptr [ECX + 0x9] */
    {   /* 008f0b11 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0b12 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x44u));  /* 008f0b13 MOV ESI,dword ptr [ESP + 0x44] */
    {   /* 008f0b17 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 008f0b18 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32(c->r[6]);  /* 008f0b1c MOV EAX,dword ptr [ESI] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 008f0b1e MOV dword ptr [ESP + 0x18],ECX */
    {   /* 008f0b22 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f0b23 MOV ECX,ESI */
    {   /* 008f0b25 CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f0b2bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0b25u; recomp_jump(c, 0x8f0b2bu); return;
}
__attribute__((noinline)) void fn_008f0b2b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 008f0b2b MOV EDI,dword ptr [EBX + 0x4] */
    c->r[5] = c->r[0];  /* 008f0b2e MOV EBP,EAX */
    {   /* 008f0b30 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x8f0b32u; recomp_jump(c, 0x8f0b63u); return; }  /* 008f0b32 JE 0x8f0b63 */
    c->eip = 0x8f0b32u; recomp_jump(c, 0x8f0b34u); return;
}
__attribute__((noinline)) void fn_008f0b34(X86 *RECOMP_CTX c) {
    {   /* 008f0b34 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0b36u; recomp_jump(c, 0x8f0b52u); return; }  /* 008f0b36 JE 0x8f0b52 */
    c->eip = 0x8f0b36u; recomp_jump(c, 0x8f0b38u); return;
}
__attribute__((noinline)) void fn_008f0b38(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008f0b38 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008f0b3b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0b3c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0b42u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0b3cu; recomp_jump(c, 0x8f0b42u); return;
}
__attribute__((noinline)) void fn_008f0b42(X86 *RECOMP_CTX c) {
    {   /* 008f0b42 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0b44u; recomp_jump(c, 0x8f0b52u); return; }  /* 008f0b44 JNE 0x8f0b52 */
    c->eip = 0x8f0b44u; recomp_jump(c, 0x8f0b46u); return;
}
__attribute__((noinline)) void fn_008f0b46(X86 *RECOMP_CTX c) {
    {   /* 008f0b46 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0b48u; recomp_jump(c, 0x8f0b52u); return; }  /* 008f0b48 JE 0x8f0b52 */
    c->eip = 0x8f0b48u; recomp_jump(c, 0x8f0b4au); return;
}
__attribute__((noinline)) void fn_008f0b4a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f0b4a MOV EDX,dword ptr [EDI] */
    {   /* 008f0b4c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f0b4e MOV ECX,EDI */
    {   /* 008f0b50 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0b52u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0b50u; recomp_jump(c, 0x8f0b52u); return;
}
__attribute__((noinline)) void fn_008f0b52(X86 *RECOMP_CTX c) {
    {   /* 008f0b52 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 008f0b54 MOV dword ptr [EBX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x8f0b57u; recomp_jump(c, 0x8f0b63u); return; }  /* 008f0b57 JE 0x8f0b63 */
    c->eip = 0x8f0b57u; recomp_jump(c, 0x8f0b59u); return;
}
__attribute__((noinline)) void fn_008f0b59(X86 *RECOMP_CTX c) {
    {   /* 008f0b59 ADD EBP,0x4 */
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
    {   /* 008f0b5c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0b5d CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0b63u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0b5du; recomp_jump(c, 0x8f0b63u); return;
}
__attribute__((noinline)) void fn_008f0b63(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008f0b63 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008f0b67 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0b68 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f0b69 MOV ECX,EDI */
    {   /* 008f0b6b CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0b70u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f0b6bu; recomp_jump(c, 0x8f0b70u); return;
}
__attribute__((noinline)) void fn_008f0b70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 008f0b70 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 008f0b74 MOV ECX,dword ptr [EAX + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008f0b77 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[3] = rd32((c->r[1] + 0x4u));  /* 008f0b7b MOV EBX,dword ptr [ECX + 0x4] */
    {   /* 008f0b7e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0b7f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f0b80 MOV ECX,EDI */
    {   /* 008f0b82 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0b87u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x8f0b82u; recomp_jump(c, 0x8f0b87u); return;
}
__attribute__((noinline)) void fn_008f0b87(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 008f0b87 MOV EDI,dword ptr [EBX + 0x4] */
    c->r[5] = c->r[0];  /* 008f0b8a MOV EBP,EAX */
    {   /* 008f0b8c CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x8f0b8eu; recomp_jump(c, 0x8f0bbfu); return; }  /* 008f0b8e JE 0x8f0bbf */
    c->eip = 0x8f0b8eu; recomp_jump(c, 0x8f0b90u); return;
}
__attribute__((noinline)) void fn_008f0b90(X86 *RECOMP_CTX c) {
    {   /* 008f0b90 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0b92u; recomp_jump(c, 0x8f0baeu); return; }  /* 008f0b92 JE 0x8f0bae */
    c->eip = 0x8f0b92u; recomp_jump(c, 0x8f0b94u); return;
}
__attribute__((noinline)) void fn_008f0b94(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f0b94 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f0b97 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0b98 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0b9eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0b98u; recomp_jump(c, 0x8f0b9eu); return;
}
__attribute__((noinline)) void fn_008f0b9e(X86 *RECOMP_CTX c) {
    {   /* 008f0b9e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0ba0u; recomp_jump(c, 0x8f0baeu); return; }  /* 008f0ba0 JNE 0x8f0bae */
    c->eip = 0x8f0ba0u; recomp_jump(c, 0x8f0ba2u); return;
}
__attribute__((noinline)) void fn_008f0ba2(X86 *RECOMP_CTX c) {
    {   /* 008f0ba2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0ba4u; recomp_jump(c, 0x8f0baeu); return; }  /* 008f0ba4 JE 0x8f0bae */
    c->eip = 0x8f0ba4u; recomp_jump(c, 0x8f0ba6u); return;
}
__attribute__((noinline)) void fn_008f0ba6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f0ba6 MOV EDX,dword ptr [EDI] */
    {   /* 008f0ba8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f0baa MOV ECX,EDI */
    {   /* 008f0bac CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0baeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0bacu; recomp_jump(c, 0x8f0baeu); return;
}
__attribute__((noinline)) void fn_008f0bae(X86 *RECOMP_CTX c) {
    {   /* 008f0bae TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 008f0bb0 MOV dword ptr [EBX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x8f0bb3u; recomp_jump(c, 0x8f0bbfu); return; }  /* 008f0bb3 JE 0x8f0bbf */
    c->eip = 0x8f0bb3u; recomp_jump(c, 0x8f0bb5u); return;
}
__attribute__((noinline)) void fn_008f0bb5(X86 *RECOMP_CTX c) {
    {   /* 008f0bb5 ADD EBP,0x4 */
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
    {   /* 008f0bb8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0bb9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0bbfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0bb9u; recomp_jump(c, 0x8f0bbfu); return;
}
__attribute__((noinline)) void fn_008f0bbf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008f0bbf MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008f0bc3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0bc4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0bc5 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0bcau);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f0bc5u; recomp_jump(c, 0x8f0bcau); return;
}
__attribute__((noinline)) void fn_008f0bca(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 008f0bca MOV EBP,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 008f0bce MOV ECX,dword ptr [EBP + 0x24] */
    c->r[6] = rd32((c->r[1] + 0x8u));  /* 008f0bd1 MOV ESI,dword ptr [ECX + 0x8] */
    c->r[0] = rd32(0xb4f414u);  /* 008f0bd4 MOV EAX,dword ptr [0xb4f414] */
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 008f0bd9 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 008f0bdc ADD ESI,0x4 */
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
    {   /* 008f0bdf CMP EDI,EAX */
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
    c->r[3] = c->r[0];  /* 008f0be1 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8f0be3u; recomp_jump(c, 0x8f0c13u); return; }  /* 008f0be3 JE 0x8f0c13 */
    c->eip = 0x8f0be3u; recomp_jump(c, 0x8f0be5u); return;
}
__attribute__((noinline)) void fn_008f0be5(X86 *RECOMP_CTX c) {
    {   /* 008f0be5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0be7u; recomp_jump(c, 0x8f0c03u); return; }  /* 008f0be7 JE 0x8f0c03 */
    c->eip = 0x8f0be7u; recomp_jump(c, 0x8f0be9u); return;
}
__attribute__((noinline)) void fn_008f0be9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 008f0be9 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 008f0bec PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0bed CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0bf3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0bedu; recomp_jump(c, 0x8f0bf3u); return;
}
__attribute__((noinline)) void fn_008f0bf3(X86 *RECOMP_CTX c) {
    {   /* 008f0bf3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0bf5u; recomp_jump(c, 0x8f0c03u); return; }  /* 008f0bf5 JNE 0x8f0c03 */
    c->eip = 0x8f0bf5u; recomp_jump(c, 0x8f0bf7u); return;
}
__attribute__((noinline)) void fn_008f0bf7(X86 *RECOMP_CTX c) {
    {   /* 008f0bf7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0bf9u; recomp_jump(c, 0x8f0c03u); return; }  /* 008f0bf9 JE 0x8f0c03 */
    c->eip = 0x8f0bf9u; recomp_jump(c, 0x8f0bfbu); return;
}
__attribute__((noinline)) void fn_008f0bfb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008f0bfb MOV EAX,dword ptr [EDI] */
    {   /* 008f0bfd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f0bff MOV ECX,EDI */
    {   /* 008f0c01 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0c03u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0c01u; recomp_jump(c, 0x8f0c03u); return;
}
__attribute__((noinline)) void fn_008f0c03(X86 *RECOMP_CTX c) {
    {   /* 008f0c03 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 008f0c05 MOV dword ptr [ESI],EBX */
    if (c->eflags_zf) { c->eip = 0x8f0c07u; recomp_jump(c, 0x8f0c13u); return; }  /* 008f0c07 JE 0x8f0c13 */
    c->eip = 0x8f0c07u; recomp_jump(c, 0x8f0c09u); return;
}
__attribute__((noinline)) void fn_008f0c09(X86 *RECOMP_CTX c) {
    {   /* 008f0c09 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f0c0c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0c0d CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0c13u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0c0du; recomp_jump(c, 0x8f0c13u); return;
}
__attribute__((noinline)) void fn_008f0c13(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 008f0c13 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[1] + 0xcu));  /* 008f0c16 MOV EDI,dword ptr [ECX + 0xc] */
    c->r[0] = rd32(0xb4f3c8u);  /* 008f0c19 MOV EAX,dword ptr [0xb4f3c8] */
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 008f0c1e MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 008f0c21 CMP ESI,EAX */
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
    c->r[3] = c->r[0];  /* 008f0c23 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8f0c25u; recomp_jump(c, 0x8f0c56u); return; }  /* 008f0c25 JE 0x8f0c56 */
    c->eip = 0x8f0c25u; recomp_jump(c, 0x8f0c27u); return;
}
__attribute__((noinline)) void fn_008f0c27(X86 *RECOMP_CTX c) {
    {   /* 008f0c27 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0c29u; recomp_jump(c, 0x8f0c45u); return; }  /* 008f0c29 JE 0x8f0c45 */
    c->eip = 0x8f0c29u; recomp_jump(c, 0x8f0c2bu); return;
}
__attribute__((noinline)) void fn_008f0c2b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 008f0c2b LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 008f0c2e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0c2f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0c35u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0c2fu; recomp_jump(c, 0x8f0c35u); return;
}
__attribute__((noinline)) void fn_008f0c35(X86 *RECOMP_CTX c) {
    {   /* 008f0c35 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0c37u; recomp_jump(c, 0x8f0c45u); return; }  /* 008f0c37 JNE 0x8f0c45 */
    c->eip = 0x8f0c37u; recomp_jump(c, 0x8f0c39u); return;
}
__attribute__((noinline)) void fn_008f0c39(X86 *RECOMP_CTX c) {
    {   /* 008f0c39 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0c3bu; recomp_jump(c, 0x8f0c45u); return; }  /* 008f0c3b JE 0x8f0c45 */
    c->eip = 0x8f0c3bu; recomp_jump(c, 0x8f0c3du); return;
}
__attribute__((noinline)) void fn_008f0c3d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 008f0c3d MOV EAX,dword ptr [ESI] */
    {   /* 008f0c3f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f0c41 MOV ECX,ESI */
    {   /* 008f0c43 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0c45u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0c43u; recomp_jump(c, 0x8f0c45u); return;
}
__attribute__((noinline)) void fn_008f0c45(X86 *RECOMP_CTX c) {
    {   /* 008f0c45 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[3]));  /* 008f0c47 MOV dword ptr [EDI + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x8f0c4au; recomp_jump(c, 0x8f0c56u); return; }  /* 008f0c4a JE 0x8f0c56 */
    c->eip = 0x8f0c4au; recomp_jump(c, 0x8f0c4cu); return;
}
__attribute__((noinline)) void fn_008f0c4c(X86 *RECOMP_CTX c) {
    {   /* 008f0c4c ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f0c4f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0c50 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0c56u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0c50u; recomp_jump(c, 0x8f0c56u); return;
}
__attribute__((noinline)) void fn_008f0c56(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 008f0c56 MOV ESI,dword ptr [ESP + 0x18] */
    {   /* 008f0c5a CMP ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0c5du; recomp_jump(c, 0x8f0d82u); return; }  /* 008f0c5d JNE 0x8f0d82 */
    c->eip = 0x8f0c5du; recomp_jump(c, 0x8f0c63u); return;
}
__attribute__((noinline)) void fn_008f0c63(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f0c63 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f0c63u; recomp_jump(c, 0x8f0c69u); return;
}
__attribute__((noinline)) void fn_008f0c69(X86 *RECOMP_CTX c) {
    {   /* 008f0c69 CMP ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f0c6c FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f0c72u; recomp_jump(c, 0x8f0d97u); return; }  /* 008f0c72 JNE 0x8f0d97 */
    c->eip = 0x8f0c72u; recomp_jump(c, 0x8f0c78u); return;
}
__attribute__((noinline)) void fn_008f0c78(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f0c78 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f0c78u; recomp_jump(c, 0x8f0c7eu); return;
}
__attribute__((noinline)) void fn_008f0c7e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f0c7e FLD float ptr [0xa60f94] */
    c->eip = 0x8f0c7eu; recomp_jump(c, 0x8f0c84u); return;
}
__attribute__((noinline)) void fn_008f0c84(X86 *RECOMP_CTX c) {
    {   /* 008f0c84 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008f0c88 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008f0c8c SUB ESP,0x10 */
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
    {   /* 008f0c8f FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008f0c93 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = c->r[4];  /* 008f0c97 MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 008f0c99 MOV dword ptr [ECX],EDX */
    {   /* 008f0c9b FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008f0c9f MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f0ca3 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 008f0ca6 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 008f0caa MOV EAX,dword ptr [ESP + 0x38] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 008f0cae MOV dword ptr [ECX + 0x8],EDX */
    {   /* 008f0cb1 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 008f0cb3 MOV dword ptr [ECX + 0xc],EAX */
    {   /* 008f0cb6 CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0cbbu);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f0cb6u; recomp_jump(c, 0x8f0cbbu); return;
}
__attribute__((noinline)) void fn_008f0cbb(X86 *RECOMP_CTX c) {
    {   /* 008f0cbb ADD ESP,0x14 */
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
    {   /* 008f0cbe CMP ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0cc1u; recomp_jump(c, 0x8f0db1u); return; }  /* 008f0cc1 JNE 0x8f0db1 */
    c->eip = 0x8f0cc1u; recomp_jump(c, 0x8f0cc7u); return;
}
__attribute__((noinline)) void fn_008f0cc7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f0cc7 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f0cc7u; recomp_jump(c, 0x8f0ccdu); return;
}
__attribute__((noinline)) void fn_008f0ccd(X86 *RECOMP_CTX c) {
    {   /* 008f0ccd CMP ESI,0x6 */
        uint32_t a_ = c->r[6], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f0cd0 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f0cd6u; recomp_jump(c, 0x8f0dc6u); return; }  /* 008f0cd6 JNE 0x8f0dc6 */
    c->eip = 0x8f0cd6u; recomp_jump(c, 0x8f0cdcu); return;
}
__attribute__((noinline)) void fn_008f0cdc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f0cdc FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f0cdcu; recomp_jump(c, 0x8f0ce2u); return;
}
__attribute__((noinline)) void fn_008f0ce2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f0ce2 FLD float ptr [0xa60f94] */
    c->eip = 0x8f0ce2u; recomp_jump(c, 0x8f0ce8u); return;
}
__attribute__((noinline)) void fn_008f0ce8(X86 *RECOMP_CTX c) {
    {   /* 008f0ce8 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008f0cec MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008f0cf0 SUB ESP,0x10 */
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
    {   /* 008f0cf3 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008f0cf7 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = c->r[4];  /* 008f0cfb MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 008f0cfd MOV dword ptr [ECX],EDX */
    {   /* 008f0cff FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008f0d03 MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f0d07 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 008f0d0a FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 008f0d0e MOV EAX,dword ptr [ESP + 0x38] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 008f0d12 MOV dword ptr [ECX + 0x8],EDX */
    {   /* 008f0d15 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 008f0d17 MOV dword ptr [ECX + 0xc],EAX */
    {   /* 008f0d1a CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0d1fu);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f0d1au; recomp_jump(c, 0x8f0d1fu); return;
}
__attribute__((noinline)) void fn_008f0d1f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x60u))) & 0xffu);  /* 008f0d1f MOV AL,byte ptr [ESP + 0x60] */
    {   /* 008f0d23 ADD ESP,0x14 */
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
    {   /* 008f0d26 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0d28u; recomp_jump(c, 0x8f0d6du); return; }  /* 008f0d28 JE 0x8f0d6d */
    c->eip = 0x8f0d28u; recomp_jump(c, 0x8f0d2au); return;
}
__attribute__((noinline)) void fn_008f0d2a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x60u));  /* 008f0d2a MOV ESI,dword ptr [EBP + 0x60] */
    {   /* 008f0d2d INC ESI */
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[5]));  /* 008f0d2e MOV dword ptr [ESP + 0x4c],EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[6]));  /* 008f0d32 MOV dword ptr [EBP + 0x60],ESI */
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 008f0d35 MOV ESI,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 008f0d39 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x4cu);  /* 008f0d3c LEA ECX,dword ptr [ESP + 0x4c] */
    {   /* 008f0d40 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0d41 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 008f0d42 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x0u));  /* 008f0d45 MOV dword ptr [ESP + 0x3c],0x0 */
    {   /* 008f0d4d CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0d52u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f0d4du; recomp_jump(c, 0x8f0d52u); return;
}
__attribute__((noinline)) void fn_008f0d52(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 008f0d52 MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 008f0d55 DEC EAX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 008f0d56 MOV dword ptr [ESP + 0x34],0xffffffff */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[0]));  /* 008f0d5e MOV dword ptr [EBP + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f0d61u; recomp_jump(c, 0x8f0d6au); return; }  /* 008f0d61 JNE 0x8f0d6a */
    c->eip = 0x8f0d61u; recomp_jump(c, 0x8f0d63u); return;
}
__attribute__((noinline)) void fn_008f0d63(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 008f0d63 MOV ECX,EBP */
    {   /* 008f0d65 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0d6au);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f0d65u; recomp_jump(c, 0x8f0d6au); return;
}
__attribute__((noinline)) void fn_008f0d6a(X86 *RECOMP_CTX c) {
    {   /* 008f0d6a INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x8f0d6au; recomp_jump(c, 0x8f0d6du); return;
}
__attribute__((noinline)) void fn_008f0d6d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 008f0d6d MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 008f0d71 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f0d72 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f0d73 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f0d74 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f0d7b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 008f0d7c ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 008f0d7f RET 0x14 */
}
__attribute__((noinline)) void fn_008f0d82(X86 *RECOMP_CTX c) {
    {   /* 008f0d82 CMP ESI,0x3 */
        uint32_t a_ = c->r[6], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f0d85 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f0d8bu; recomp_jump(c, 0x8f0c69u); return; }  /* 008f0d8b JNE 0x8f0c69 */
    c->eip = 0x8f0d8bu; recomp_jump(c, 0x8f0d91u); return;
}
__attribute__((noinline)) void fn_008f0d91(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f0d91 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f0d91u; recomp_jump(c, 0x8f0d97u); return;
}
__attribute__((noinline)) void fn_008f0d97(X86 *RECOMP_CTX c) {
    {   /* 008f0d97 CMP ESI,0x1 */
        uint32_t a_ = c->r[6], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f0d9a FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f0da0u; recomp_jump(c, 0x8f0c7eu); return; }  /* 008f0da0 JNE 0x8f0c7e */
    c->eip = 0x8f0da0u; recomp_jump(c, 0x8f0da6u); return;
}
__attribute__((noinline)) void fn_008f0da6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f0da6 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f0dacu; recomp_jump(c, 0x8f0c84u); return;  /* 008f0dac JMP 0x8f0c84 */
}
__attribute__((noinline)) void fn_008f0db1(X86 *RECOMP_CTX c) {
    {   /* 008f0db1 CMP ESI,0x7 */
        uint32_t a_ = c->r[6], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f0db4 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f0dbau; recomp_jump(c, 0x8f0ccdu); return; }  /* 008f0dba JNE 0x8f0ccd */
    c->eip = 0x8f0dbau; recomp_jump(c, 0x8f0dc0u); return;
}
__attribute__((noinline)) void fn_008f0dc0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f0dc0 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f0dc0u; recomp_jump(c, 0x8f0dc6u); return;
}
__attribute__((noinline)) void fn_008f0dc6(X86 *RECOMP_CTX c) {
    {   /* 008f0dc6 CMP ESI,0x5 */
        uint32_t a_ = c->r[6], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f0dc9 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f0dcfu; recomp_jump(c, 0x8f0ce2u); return; }  /* 008f0dcf JNE 0x8f0ce2 */
    c->eip = 0x8f0dcfu; recomp_jump(c, 0x8f0dd5u); return;
}
__attribute__((noinline)) void fn_008f0dd5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f0dd5 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f0ddbu; recomp_jump(c, 0x8f0ce8u); return;  /* 008f0ddb JMP 0x8f0ce8 */
}
__attribute__((noinline)) void fn_008f0de0(X86 *RECOMP_CTX c) {
    {   /* 008f0de0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0de2 PUSH 0x993768 */
        uint32_t v_ = 0x993768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f0de7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f0ded PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f0dee MOV dword ptr FS:[0x0],ESP */
    {   /* 008f0df5 SUB ESP,0x8 */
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
    c->r[0] = rd32(0xb4f1a8u);  /* 008f0df8 MOV EAX,dword ptr [0xb4f1a8] */
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x9u)));  /* 008f0dfd MOVZX EAX,byte ptr [EAX + 0x9] */
    {   /* 008f0e01 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x28u));  /* 008f0e02 MOV EBX,dword ptr [ESP + 0x28] */
    c->r[2] = rd32(c->r[3]);  /* 008f0e06 MOV EDX,dword ptr [EBX] */
    {   /* 008f0e08 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0e09 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0e0a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb5201cu);  /* 008f0e0b MOV EDI,dword ptr [0xb5201c] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 008f0e11 MOV dword ptr [ESP + 0x10],ECX */
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 008f0e15 MOV ECX,dword ptr [EDI + 0x24] */
    c->r[5] = rd32(c->r[1]);  /* 008f0e18 MOV EBP,dword ptr [ECX] */
    {   /* 008f0e1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f0e1b MOV ECX,EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 008f0e1d MOV dword ptr [ESP + 0x18],EAX */
    {   /* 008f0e21 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f0e27u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0e21u; recomp_jump(c, 0x8f0e27u); return;
}
__attribute__((noinline)) void fn_008f0e27(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x4u));  /* 008f0e27 MOV ESI,dword ptr [EBP + 0x4] */
    {   /* 008f0e2a CMP ESI,EAX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 008f0e2c MOV dword ptr [ESP + 0x34],EAX */
    if (c->eflags_zf) { c->eip = 0x8f0e30u; recomp_jump(c, 0x8f0e65u); return; }  /* 008f0e30 JE 0x8f0e65 */
    c->eip = 0x8f0e30u; recomp_jump(c, 0x8f0e32u); return;
}
__attribute__((noinline)) void fn_008f0e32(X86 *RECOMP_CTX c) {
    {   /* 008f0e32 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0e34u; recomp_jump(c, 0x8f0e54u); return; }  /* 008f0e34 JE 0x8f0e54 */
    c->eip = 0x8f0e34u; recomp_jump(c, 0x8f0e36u); return;
}
__attribute__((noinline)) void fn_008f0e36(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 008f0e36 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 008f0e39 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0e3a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0e40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0e3au; recomp_jump(c, 0x8f0e40u); return;
}
__attribute__((noinline)) void fn_008f0e40(X86 *RECOMP_CTX c) {
    {   /* 008f0e40 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0e42u; recomp_jump(c, 0x8f0e50u); return; }  /* 008f0e42 JNE 0x8f0e50 */
    c->eip = 0x8f0e42u; recomp_jump(c, 0x8f0e44u); return;
}
__attribute__((noinline)) void fn_008f0e44(X86 *RECOMP_CTX c) {
    {   /* 008f0e44 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0e46u; recomp_jump(c, 0x8f0e50u); return; }  /* 008f0e46 JE 0x8f0e50 */
    c->eip = 0x8f0e46u; recomp_jump(c, 0x8f0e48u); return;
}
__attribute__((noinline)) void fn_008f0e48(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008f0e48 MOV EDX,dword ptr [ESI] */
    {   /* 008f0e4a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f0e4c MOV ECX,ESI */
    {   /* 008f0e4e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0e50u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0e4eu; recomp_jump(c, 0x8f0e50u); return;
}
__attribute__((noinline)) void fn_008f0e50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008f0e50 MOV EAX,dword ptr [ESP + 0x34] */
    c->eip = 0x8f0e50u; recomp_jump(c, 0x8f0e54u); return;
}
__attribute__((noinline)) void fn_008f0e54(X86 *RECOMP_CTX c) {
    {   /* 008f0e54 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 008f0e56 MOV dword ptr [EBP + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f0e59u; recomp_jump(c, 0x8f0e65u); return; }  /* 008f0e59 JE 0x8f0e65 */
    c->eip = 0x8f0e59u; recomp_jump(c, 0x8f0e5bu); return;
}
__attribute__((noinline)) void fn_008f0e5b(X86 *RECOMP_CTX c) {
    {   /* 008f0e5b ADD EAX,0x4 */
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
    {   /* 008f0e5e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0e5f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0e65u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0e5fu; recomp_jump(c, 0x8f0e65u); return;
}
__attribute__((noinline)) void fn_008f0e65(X86 *RECOMP_CTX c) {
    {   /* 008f0e65 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0e66 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 008f0e67 MOV EBP,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[5];  /* 008f0e6b MOV ECX,EBP */
    {   /* 008f0e6d CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0e72u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f0e6du; recomp_jump(c, 0x8f0e72u); return;
}
__attribute__((noinline)) void fn_008f0e72(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008f0e72 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[7] + 0x24u));  /* 008f0e76 MOV EAX,dword ptr [EDI + 0x24] */
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 008f0e79 MOV ESI,dword ptr [EAX + 0x4] */
    {   /* 008f0e7c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0e7d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 008f0e7e MOV ECX,EBP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[6]));  /* 008f0e80 MOV dword ptr [ESP + 0x3c],ESI */
    {   /* 008f0e84 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0e89u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x8f0e84u; recomp_jump(c, 0x8f0e89u); return;
}
__attribute__((noinline)) void fn_008f0e89(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 008f0e89 MOV ESI,dword ptr [ESI + 0x4] */
    c->r[5] = c->r[0];  /* 008f0e8c MOV EBP,EAX */
    {   /* 008f0e8e CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x8f0e90u; recomp_jump(c, 0x8f0ec5u); return; }  /* 008f0e90 JE 0x8f0ec5 */
    c->eip = 0x8f0e90u; recomp_jump(c, 0x8f0e92u); return;
}
__attribute__((noinline)) void fn_008f0e92(X86 *RECOMP_CTX c) {
    {   /* 008f0e92 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0e94u; recomp_jump(c, 0x8f0eb0u); return; }  /* 008f0e94 JE 0x8f0eb0 */
    c->eip = 0x8f0e94u; recomp_jump(c, 0x8f0e96u); return;
}
__attribute__((noinline)) void fn_008f0e96(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 008f0e96 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 008f0e99 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0e9a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0ea0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0e9au; recomp_jump(c, 0x8f0ea0u); return;
}
__attribute__((noinline)) void fn_008f0ea0(X86 *RECOMP_CTX c) {
    {   /* 008f0ea0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f0ea2u; recomp_jump(c, 0x8f0eb0u); return; }  /* 008f0ea2 JNE 0x8f0eb0 */
    c->eip = 0x8f0ea2u; recomp_jump(c, 0x8f0ea4u); return;
}
__attribute__((noinline)) void fn_008f0ea4(X86 *RECOMP_CTX c) {
    {   /* 008f0ea4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0ea6u; recomp_jump(c, 0x8f0eb0u); return; }  /* 008f0ea6 JE 0x8f0eb0 */
    c->eip = 0x8f0ea6u; recomp_jump(c, 0x8f0ea8u); return;
}
__attribute__((noinline)) void fn_008f0ea8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 008f0ea8 MOV EAX,dword ptr [ESI] */
    {   /* 008f0eaa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f0eac MOV ECX,ESI */
    {   /* 008f0eae CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0eb0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0eaeu; recomp_jump(c, 0x8f0eb0u); return;
}
__attribute__((noinline)) void fn_008f0eb0(X86 *RECOMP_CTX c) {
    {   /* 008f0eb0 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 008f0eb2 MOV ECX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[5]));  /* 008f0eb6 MOV dword ptr [ECX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x8f0eb9u; recomp_jump(c, 0x8f0ec5u); return; }  /* 008f0eb9 JE 0x8f0ec5 */
    c->eip = 0x8f0eb9u; recomp_jump(c, 0x8f0ebbu); return;
}
__attribute__((noinline)) void fn_008f0ebb(X86 *RECOMP_CTX c) {
    {   /* 008f0ebb ADD EBP,0x4 */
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
    {   /* 008f0ebe PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0ebf CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0ec5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0ebfu; recomp_jump(c, 0x8f0ec5u); return;
}
__attribute__((noinline)) void fn_008f0ec5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008f0ec5 MOV EDX,dword ptr [ESP + 0x34] */
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 008f0ec9 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 008f0ecd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0ece PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f0ecf MOV ECX,ESI */
    {   /* 008f0ed1 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0ed6u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f0ed1u; recomp_jump(c, 0x8f0ed6u); return;
}
__attribute__((noinline)) void fn_008f0ed6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 008f0ed6 MOV AL,byte ptr [ESP + 0x38] */
    {   /* 008f0eda TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0edcu; recomp_jump(c, 0x8f0f1du); return; }  /* 008f0edc JE 0x8f0f1d */
    c->eip = 0x8f0edcu; recomp_jump(c, 0x8f0edeu); return;
}
__attribute__((noinline)) void fn_008f0ede(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x60u));  /* 008f0ede MOV EBP,dword ptr [EDI + 0x60] */
    {   /* 008f0ee1 INC EBP */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 008f0ee2 MOV dword ptr [ESP + 0x38],EDI */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[5]));  /* 008f0ee6 MOV dword ptr [EDI + 0x60],EBP */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 008f0ee9 MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x38u);  /* 008f0eec LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 008f0ef0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0ef1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 008f0ef2 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 008f0ef5 MOV dword ptr [ESP + 0x28],0x0 */
    {   /* 008f0efd CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0f02u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f0efdu; recomp_jump(c, 0x8f0f02u); return;
}
__attribute__((noinline)) void fn_008f0f02(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x60u));  /* 008f0f02 MOV EAX,dword ptr [EDI + 0x60] */
    {   /* 008f0f05 DEC EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 008f0f06 MOV dword ptr [ESP + 0x20],0xffffffff */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[0]));  /* 008f0f0e MOV dword ptr [EDI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f0f11u; recomp_jump(c, 0x8f0f1au); return; }  /* 008f0f11 JNE 0x8f0f1a */
    c->eip = 0x8f0f11u; recomp_jump(c, 0x8f0f13u); return;
}
__attribute__((noinline)) void fn_008f0f13(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 008f0f13 MOV ECX,EDI */
    {   /* 008f0f15 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0f1au);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f0f15u; recomp_jump(c, 0x8f0f1au); return;
}
__attribute__((noinline)) void fn_008f0f1a(X86 *RECOMP_CTX c) {
    {   /* 008f0f1a INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x8f0f1au; recomp_jump(c, 0x8f0f1du); return;
}
__attribute__((noinline)) void fn_008f0f1d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008f0f1d MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008f0f21 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f0f22 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f0f23 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008f0f24 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f0f25 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f0f2c ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 008f0f2f RET 0x14 */
}
__attribute__((noinline)) void fn_008f0f40(X86 *RECOMP_CTX c) {
    {   /* 008f0f40 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0f42 PUSH 0x993768 */
        uint32_t v_ = 0x993768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f0f47 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f0f4d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f0f4e MOV dword ptr FS:[0x0],ESP */
    {   /* 008f0f55 SUB ESP,0x18 */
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
    c->r[0] = rd32(0xb4f1a8u);  /* 008f0f58 MOV EAX,dword ptr [0xb4f1a8] */
    c->r[2] = rd32(0xacf828u);  /* 008f0f5d MOV EDX,dword ptr [0xacf828] */
    {   /* 008f0f63 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0f64 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(0xb52020u);  /* 008f0f65 MOV EBP,dword ptr [0xb52020] */
    {   /* 008f0f6b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x40u));  /* 008f0f6c MOV ESI,dword ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 008f0f70 MOV dword ptr [ESP + 0x1c],EDX */
    c->r[2] = rd32((c->r[6] + 0x2acu));  /* 008f0f74 MOV EDX,dword ptr [ESI + 0x2ac] */
    {   /* 008f0f7a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (uint32_t)(rd8((c->r[0] + 0x9u)));  /* 008f0f7b MOVZX EDI,byte ptr [EAX + 0x9] */
    c->r[2] = (uint32_t)(rd8((c->r[2] + c->r[7])));  /* 008f0f7f MOVZX EDX,byte ptr [EDX + EDI*0x1] */
    c->r[0] = rd32(0xacf824u);  /* 008f0f83 MOV EAX,dword ptr [0xacf824] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 008f0f88 MOV dword ptr [ESP + 0x14],ECX */
    c->r[1] = rd32(0xacf820u);  /* 008f0f8c MOV ECX,dword ptr [0xacf820] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[2]));  /* 008f0f92 MOV dword ptr [ESP + 0x44],EDX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 008f0f96 MOV dword ptr [ESP + 0x18],ECX */
    c->r[1] = rd32(0xacf82cu);  /* 008f0f9a MOV ECX,dword ptr [0xacf82c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x44u)));  /* 008f0fa0 FILD dword ptr [ESP + 0x44] */
    {   /* 008f0fa4 SUB ESP,0x10 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3f800000u));  /* 008f0fa7 MOV dword ptr [ESP + 0x28],0x3f800000 */
    c->r[3] = rd32((c->r[4] + 0x28u));  /* 008f0faf MOV EBX,dword ptr [ESP + 0x28] */
    c->r[2] = c->r[4];  /* 008f0fb3 MOV EDX,ESP */
    {   /* 008f0fb5 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(c->r[2], (uint32_t)(c->r[3]));  /* 008f0fb9 MOV dword ptr [EDX],EBX */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 008f0fbb MOV dword ptr [EDX + 0x4],EAX */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008f0fbe MOV EAX,dword ptr [ESP + 0x30] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 008f0fc2 MOV dword ptr [EDX + 0x8],EAX */
    {   /* 008f0fc5 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 008f0fc7 MOV dword ptr [EDX + 0xc],ECX */
    {   /* 008f0fca CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f0fcfu);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f0fcau; recomp_jump(c, 0x8f0fcfu); return;
}
__attribute__((noinline)) void fn_008f0fcf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 008f0fcf MOV ECX,dword ptr [EBP + 0x24] */
    c->r[3] = rd32(c->r[1]);  /* 008f0fd2 MOV EBX,dword ptr [ECX] */
    c->r[2] = rd32(c->r[6]);  /* 008f0fd4 MOV EDX,dword ptr [ESI] */
    {   /* 008f0fd6 ADD ESP,0x14 */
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
    {   /* 008f0fd9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f0fda MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[3]));  /* 008f0fdc MOV dword ptr [ESP + 0x48],EBX */
    {   /* 008f0fe0 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f0fe6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0fe0u; recomp_jump(c, 0x8f0fe6u); return;
}
__attribute__((noinline)) void fn_008f0fe6(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 008f0fe6 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 008f0fe9 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008f0feb MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x8f0fefu; recomp_jump(c, 0x8f1028u); return; }  /* 008f0fef JE 0x8f1028 */
    c->eip = 0x8f0fefu; recomp_jump(c, 0x8f0ff1u); return;
}
__attribute__((noinline)) void fn_008f0ff1(X86 *RECOMP_CTX c) {
    {   /* 008f0ff1 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f0ff3u; recomp_jump(c, 0x8f1013u); return; }  /* 008f0ff3 JE 0x8f1013 */
    c->eip = 0x8f0ff3u; recomp_jump(c, 0x8f0ff5u); return;
}
__attribute__((noinline)) void fn_008f0ff5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 008f0ff5 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 008f0ff8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f0ff9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f0fffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f0ff9u; recomp_jump(c, 0x8f0fffu); return;
}
__attribute__((noinline)) void fn_008f0fff(X86 *RECOMP_CTX c) {
    {   /* 008f0fff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f1001u; recomp_jump(c, 0x8f100fu); return; }  /* 008f1001 JNE 0x8f100f */
    c->eip = 0x8f1001u; recomp_jump(c, 0x8f1003u); return;
}
__attribute__((noinline)) void fn_008f1003(X86 *RECOMP_CTX c) {
    {   /* 008f1003 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1005u; recomp_jump(c, 0x8f100fu); return; }  /* 008f1005 JE 0x8f100f */
    c->eip = 0x8f1005u; recomp_jump(c, 0x8f1007u); return;
}
__attribute__((noinline)) void fn_008f1007(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 008f1007 MOV EDX,dword ptr [EBX] */
    {   /* 008f1009 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f100b MOV ECX,EBX */
    {   /* 008f100d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f100fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f100du; recomp_jump(c, 0x8f100fu); return;
}
__attribute__((noinline)) void fn_008f100f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008f100f MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x8f100fu; recomp_jump(c, 0x8f1013u); return;
}
__attribute__((noinline)) void fn_008f1013(X86 *RECOMP_CTX c) {
    {   /* 008f1013 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 008f1015 MOV ECX,dword ptr [ESP + 0x44] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f1019 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f101cu; recomp_jump(c, 0x8f1028u); return; }  /* 008f101c JE 0x8f1028 */
    c->eip = 0x8f101cu; recomp_jump(c, 0x8f101eu); return;
}
__attribute__((noinline)) void fn_008f101e(X86 *RECOMP_CTX c) {
    {   /* 008f101e ADD EAX,0x4 */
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
    {   /* 008f1021 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1022 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1028u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1022u; recomp_jump(c, 0x8f1028u); return;
}
__attribute__((noinline)) void fn_008f1028(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 008f1028 MOV EDX,dword ptr [ESP + 0x44] */
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 008f102c MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 008f1030 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1031 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f1032 MOV ECX,EBX */
    {   /* 008f1034 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1039u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f1034u; recomp_jump(c, 0x8f1039u); return;
}
__attribute__((noinline)) void fn_008f1039(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 008f1039 MOV EAX,dword ptr [EBP + 0x24] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 008f103c MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 008f103f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 008f1040 MOV dword ptr [ESP + 0x48],ECX */
    {   /* 008f1044 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f1045 MOV ECX,EBX */
    {   /* 008f1047 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f104cu);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x8f1047u; recomp_jump(c, 0x8f104cu); return;
}
__attribute__((noinline)) void fn_008f104c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 008f104c MOV EDX,dword ptr [ESP + 0x44] */
    c->r[7] = rd32((c->r[2] + 0x4u));  /* 008f1050 MOV EDI,dword ptr [EDX + 0x4] */
    {   /* 008f1053 CMP EDI,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008f1055 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x8f1059u; recomp_jump(c, 0x8f1092u); return; }  /* 008f1059 JE 0x8f1092 */
    c->eip = 0x8f1059u; recomp_jump(c, 0x8f105bu); return;
}
__attribute__((noinline)) void fn_008f105b(X86 *RECOMP_CTX c) {
    {   /* 008f105b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f105du; recomp_jump(c, 0x8f107du); return; }  /* 008f105d JE 0x8f107d */
    c->eip = 0x8f105du; recomp_jump(c, 0x8f105fu); return;
}
__attribute__((noinline)) void fn_008f105f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f105f LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f1062 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1063 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1069u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1063u; recomp_jump(c, 0x8f1069u); return;
}
__attribute__((noinline)) void fn_008f1069(X86 *RECOMP_CTX c) {
    {   /* 008f1069 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f106bu; recomp_jump(c, 0x8f1079u); return; }  /* 008f106b JNE 0x8f1079 */
    c->eip = 0x8f106bu; recomp_jump(c, 0x8f106du); return;
}
__attribute__((noinline)) void fn_008f106d(X86 *RECOMP_CTX c) {
    {   /* 008f106d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f106fu; recomp_jump(c, 0x8f1079u); return; }  /* 008f106f JE 0x8f1079 */
    c->eip = 0x8f106fu; recomp_jump(c, 0x8f1071u); return;
}
__attribute__((noinline)) void fn_008f1071(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f1071 MOV EDX,dword ptr [EDI] */
    {   /* 008f1073 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f1075 MOV ECX,EDI */
    {   /* 008f1077 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1079u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1077u; recomp_jump(c, 0x8f1079u); return;
}
__attribute__((noinline)) void fn_008f1079(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008f1079 MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x8f1079u; recomp_jump(c, 0x8f107du); return;
}
__attribute__((noinline)) void fn_008f107d(X86 *RECOMP_CTX c) {
    {   /* 008f107d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 008f107f MOV ECX,dword ptr [ESP + 0x44] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f1083 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f1086u; recomp_jump(c, 0x8f1092u); return; }  /* 008f1086 JE 0x8f1092 */
    c->eip = 0x8f1086u; recomp_jump(c, 0x8f1088u); return;
}
__attribute__((noinline)) void fn_008f1088(X86 *RECOMP_CTX c) {
    {   /* 008f1088 ADD EAX,0x4 */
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
    {   /* 008f108b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f108c CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1092u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f108cu; recomp_jump(c, 0x8f1092u); return;
}
__attribute__((noinline)) void fn_008f1092(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 008f1092 MOV EDX,dword ptr [ESP + 0x44] */
    {   /* 008f1096 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1097 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f1098 MOV ECX,EBX */
    {   /* 008f109a CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f109fu);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f109au; recomp_jump(c, 0x8f109fu); return;
}
__attribute__((noinline)) void fn_008f109f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x48u))) & 0xffu);  /* 008f109f MOV AL,byte ptr [ESP + 0x48] */
    {   /* 008f10a3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f10a5u; recomp_jump(c, 0x8f10e6u); return; }  /* 008f10a5 JE 0x8f10e6 */
    c->eip = 0x8f10a5u; recomp_jump(c, 0x8f10a7u); return;
}
__attribute__((noinline)) void fn_008f10a7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x60u));  /* 008f10a7 MOV EDI,dword ptr [EBP + 0x60] */
    {   /* 008f10aa INC EDI */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[5]));  /* 008f10ab MOV dword ptr [ESP + 0x48],EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[7]));  /* 008f10af MOV dword ptr [EBP + 0x60],EDI */
    c->r[1] = rd32((c->r[3] + 0x38u));  /* 008f10b2 MOV ECX,dword ptr [EBX + 0x38] */
    c->r[0] = (c->r[4] + 0x48u);  /* 008f10b5 LEA EAX,dword ptr [ESP + 0x48] */
    {   /* 008f10b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f10ba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x40u);  /* 008f10bb LEA ECX,dword ptr [EBX + 0x40] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 008f10be MOV dword ptr [ESP + 0x38],0x0 */
    {   /* 008f10c6 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f10cbu);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f10c6u; recomp_jump(c, 0x8f10cbu); return;
}
__attribute__((noinline)) void fn_008f10cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 008f10cb MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 008f10ce DEC EAX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(0xffffffffu));  /* 008f10cf MOV dword ptr [ESP + 0x30],0xffffffff */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[0]));  /* 008f10d7 MOV dword ptr [EBP + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f10dau; recomp_jump(c, 0x8f10e3u); return; }  /* 008f10da JNE 0x8f10e3 */
    c->eip = 0x8f10dau; recomp_jump(c, 0x8f10dcu); return;
}
__attribute__((noinline)) void fn_008f10dc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 008f10dc MOV ECX,EBP */
    {   /* 008f10de CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f10e3u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f10deu; recomp_jump(c, 0x8f10e3u); return;
}
__attribute__((noinline)) void fn_008f10e3(X86 *RECOMP_CTX c) {
    {   /* 008f10e3 INC dword ptr [EBX + 0x38] */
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
    c->eip = 0x8f10e3u; recomp_jump(c, 0x8f10e6u); return;
}
__attribute__((noinline)) void fn_008f10e6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 008f10e6 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 008f10ea POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f10eb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f10ec POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f10ed MOV dword ptr FS:[0x0],ECX */
    {   /* 008f10f4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 008f10f5 ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 008f10f8 RET 0x14 */
}
__attribute__((noinline)) void fn_008f1100(X86 *RECOMP_CTX c) {
    {   /* 008f1100 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1102 PUSH 0x993768 */
        uint32_t v_ = 0x993768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f1107 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f110d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f110e MOV dword ptr FS:[0x0],ESP */
    {   /* 008f1115 SUB ESP,0x18 */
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
    c->r[0] = rd32(0xb4f1a8u);  /* 008f1118 MOV EAX,dword ptr [0xb4f1a8] */
    c->r[2] = rd32(0xacf828u);  /* 008f111d MOV EDX,dword ptr [0xacf828] */
    {   /* 008f1123 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1124 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(0xb52028u);  /* 008f1125 MOV EBP,dword ptr [0xb52028] */
    {   /* 008f112b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x40u));  /* 008f112c MOV ESI,dword ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 008f1130 MOV dword ptr [ESP + 0x1c],EDX */
    c->r[2] = rd32((c->r[6] + 0x2acu));  /* 008f1134 MOV EDX,dword ptr [ESI + 0x2ac] */
    {   /* 008f113a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (uint32_t)(rd8((c->r[0] + 0x9u)));  /* 008f113b MOVZX EDI,byte ptr [EAX + 0x9] */
    c->r[2] = (uint32_t)(rd8((c->r[2] + c->r[7])));  /* 008f113f MOVZX EDX,byte ptr [EDX + EDI*0x1] */
    c->r[0] = rd32(0xacf824u);  /* 008f1143 MOV EAX,dword ptr [0xacf824] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 008f1148 MOV dword ptr [ESP + 0x14],ECX */
    c->r[1] = rd32(0xacf820u);  /* 008f114c MOV ECX,dword ptr [0xacf820] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[2]));  /* 008f1152 MOV dword ptr [ESP + 0x44],EDX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 008f1156 MOV dword ptr [ESP + 0x18],ECX */
    c->r[1] = rd32(0xacf82cu);  /* 008f115a MOV ECX,dword ptr [0xacf82c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x44u)));  /* 008f1160 FILD dword ptr [ESP + 0x44] */
    {   /* 008f1164 SUB ESP,0x10 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3f800000u));  /* 008f1167 MOV dword ptr [ESP + 0x28],0x3f800000 */
    c->r[3] = rd32((c->r[4] + 0x28u));  /* 008f116f MOV EBX,dword ptr [ESP + 0x28] */
    c->r[2] = c->r[4];  /* 008f1173 MOV EDX,ESP */
    {   /* 008f1175 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(c->r[2], (uint32_t)(c->r[3]));  /* 008f1179 MOV dword ptr [EDX],EBX */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 008f117b MOV dword ptr [EDX + 0x4],EAX */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008f117e MOV EAX,dword ptr [ESP + 0x30] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 008f1182 MOV dword ptr [EDX + 0x8],EAX */
    {   /* 008f1185 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 008f1187 MOV dword ptr [EDX + 0xc],ECX */
    {   /* 008f118a CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f118fu);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f118au; recomp_jump(c, 0x8f118fu); return;
}
__attribute__((noinline)) void fn_008f118f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 008f118f MOV ECX,dword ptr [EBP + 0x24] */
    c->r[3] = rd32(c->r[1]);  /* 008f1192 MOV EBX,dword ptr [ECX] */
    c->r[2] = rd32(c->r[6]);  /* 008f1194 MOV EDX,dword ptr [ESI] */
    {   /* 008f1196 ADD ESP,0x14 */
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
    {   /* 008f1199 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f119a MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[3]));  /* 008f119c MOV dword ptr [ESP + 0x48],EBX */
    {   /* 008f11a0 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f11a6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f11a0u; recomp_jump(c, 0x8f11a6u); return;
}
__attribute__((noinline)) void fn_008f11a6(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 008f11a6 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 008f11a9 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008f11ab MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x8f11afu; recomp_jump(c, 0x8f11e8u); return; }  /* 008f11af JE 0x8f11e8 */
    c->eip = 0x8f11afu; recomp_jump(c, 0x8f11b1u); return;
}
__attribute__((noinline)) void fn_008f11b1(X86 *RECOMP_CTX c) {
    {   /* 008f11b1 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f11b3u; recomp_jump(c, 0x8f11d3u); return; }  /* 008f11b3 JE 0x8f11d3 */
    c->eip = 0x8f11b3u; recomp_jump(c, 0x8f11b5u); return;
}
__attribute__((noinline)) void fn_008f11b5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 008f11b5 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 008f11b8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f11b9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f11bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f11b9u; recomp_jump(c, 0x8f11bfu); return;
}
__attribute__((noinline)) void fn_008f11bf(X86 *RECOMP_CTX c) {
    {   /* 008f11bf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f11c1u; recomp_jump(c, 0x8f11cfu); return; }  /* 008f11c1 JNE 0x8f11cf */
    c->eip = 0x8f11c1u; recomp_jump(c, 0x8f11c3u); return;
}
__attribute__((noinline)) void fn_008f11c3(X86 *RECOMP_CTX c) {
    {   /* 008f11c3 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f11c5u; recomp_jump(c, 0x8f11cfu); return; }  /* 008f11c5 JE 0x8f11cf */
    c->eip = 0x8f11c5u; recomp_jump(c, 0x8f11c7u); return;
}
__attribute__((noinline)) void fn_008f11c7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 008f11c7 MOV EDX,dword ptr [EBX] */
    {   /* 008f11c9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f11cb MOV ECX,EBX */
    {   /* 008f11cd CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f11cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f11cdu; recomp_jump(c, 0x8f11cfu); return;
}
__attribute__((noinline)) void fn_008f11cf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008f11cf MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x8f11cfu; recomp_jump(c, 0x8f11d3u); return;
}
__attribute__((noinline)) void fn_008f11d3(X86 *RECOMP_CTX c) {
    {   /* 008f11d3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 008f11d5 MOV ECX,dword ptr [ESP + 0x44] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f11d9 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f11dcu; recomp_jump(c, 0x8f11e8u); return; }  /* 008f11dc JE 0x8f11e8 */
    c->eip = 0x8f11dcu; recomp_jump(c, 0x8f11deu); return;
}
__attribute__((noinline)) void fn_008f11de(X86 *RECOMP_CTX c) {
    {   /* 008f11de ADD EAX,0x4 */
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
    {   /* 008f11e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f11e2 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f11e8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f11e2u; recomp_jump(c, 0x8f11e8u); return;
}
__attribute__((noinline)) void fn_008f11e8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 008f11e8 MOV EDX,dword ptr [ESP + 0x44] */
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 008f11ec MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 008f11f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f11f1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f11f2 MOV ECX,EBX */
    {   /* 008f11f4 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f11f9u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f11f4u; recomp_jump(c, 0x8f11f9u); return;
}
__attribute__((noinline)) void fn_008f11f9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 008f11f9 MOV EAX,dword ptr [EBP + 0x24] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 008f11fc MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 008f11ff PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 008f1200 MOV dword ptr [ESP + 0x48],ECX */
    {   /* 008f1204 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f1205 MOV ECX,EBX */
    {   /* 008f1207 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f120cu);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x8f1207u; recomp_jump(c, 0x8f120cu); return;
}
__attribute__((noinline)) void fn_008f120c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 008f120c MOV EDX,dword ptr [ESP + 0x44] */
    c->r[7] = rd32((c->r[2] + 0x4u));  /* 008f1210 MOV EDI,dword ptr [EDX + 0x4] */
    {   /* 008f1213 CMP EDI,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008f1215 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x8f1219u; recomp_jump(c, 0x8f1252u); return; }  /* 008f1219 JE 0x8f1252 */
    c->eip = 0x8f1219u; recomp_jump(c, 0x8f121bu); return;
}
__attribute__((noinline)) void fn_008f121b(X86 *RECOMP_CTX c) {
    {   /* 008f121b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f121du; recomp_jump(c, 0x8f123du); return; }  /* 008f121d JE 0x8f123d */
    c->eip = 0x8f121du; recomp_jump(c, 0x8f121fu); return;
}
__attribute__((noinline)) void fn_008f121f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f121f LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f1222 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1223 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1229u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1223u; recomp_jump(c, 0x8f1229u); return;
}
__attribute__((noinline)) void fn_008f1229(X86 *RECOMP_CTX c) {
    {   /* 008f1229 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f122bu; recomp_jump(c, 0x8f1239u); return; }  /* 008f122b JNE 0x8f1239 */
    c->eip = 0x8f122bu; recomp_jump(c, 0x8f122du); return;
}
__attribute__((noinline)) void fn_008f122d(X86 *RECOMP_CTX c) {
    {   /* 008f122d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f122fu; recomp_jump(c, 0x8f1239u); return; }  /* 008f122f JE 0x8f1239 */
    c->eip = 0x8f122fu; recomp_jump(c, 0x8f1231u); return;
}
__attribute__((noinline)) void fn_008f1231(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f1231 MOV EDX,dword ptr [EDI] */
    {   /* 008f1233 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f1235 MOV ECX,EDI */
    {   /* 008f1237 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1239u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1237u; recomp_jump(c, 0x8f1239u); return;
}
__attribute__((noinline)) void fn_008f1239(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008f1239 MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x8f1239u; recomp_jump(c, 0x8f123du); return;
}
__attribute__((noinline)) void fn_008f123d(X86 *RECOMP_CTX c) {
    {   /* 008f123d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 008f123f MOV ECX,dword ptr [ESP + 0x44] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f1243 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f1246u; recomp_jump(c, 0x8f1252u); return; }  /* 008f1246 JE 0x8f1252 */
    c->eip = 0x8f1246u; recomp_jump(c, 0x8f1248u); return;
}
__attribute__((noinline)) void fn_008f1248(X86 *RECOMP_CTX c) {
    {   /* 008f1248 ADD EAX,0x4 */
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
    {   /* 008f124b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f124c CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1252u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f124cu; recomp_jump(c, 0x8f1252u); return;
}
__attribute__((noinline)) void fn_008f1252(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 008f1252 MOV EDX,dword ptr [ESP + 0x44] */
    {   /* 008f1256 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1257 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f1258 MOV ECX,EBX */
    {   /* 008f125a CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f125fu);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f125au; recomp_jump(c, 0x8f125fu); return;
}
__attribute__((noinline)) void fn_008f125f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x48u))) & 0xffu);  /* 008f125f MOV AL,byte ptr [ESP + 0x48] */
    {   /* 008f1263 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1265u; recomp_jump(c, 0x8f12a6u); return; }  /* 008f1265 JE 0x8f12a6 */
    c->eip = 0x8f1265u; recomp_jump(c, 0x8f1267u); return;
}
__attribute__((noinline)) void fn_008f1267(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x60u));  /* 008f1267 MOV EDI,dword ptr [EBP + 0x60] */
    {   /* 008f126a INC EDI */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[5]));  /* 008f126b MOV dword ptr [ESP + 0x48],EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[7]));  /* 008f126f MOV dword ptr [EBP + 0x60],EDI */
    c->r[1] = rd32((c->r[3] + 0x38u));  /* 008f1272 MOV ECX,dword ptr [EBX + 0x38] */
    c->r[0] = (c->r[4] + 0x48u);  /* 008f1275 LEA EAX,dword ptr [ESP + 0x48] */
    {   /* 008f1279 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f127a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x40u);  /* 008f127b LEA ECX,dword ptr [EBX + 0x40] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 008f127e MOV dword ptr [ESP + 0x38],0x0 */
    {   /* 008f1286 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f128bu);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f1286u; recomp_jump(c, 0x8f128bu); return;
}
__attribute__((noinline)) void fn_008f128b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 008f128b MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 008f128e DEC EAX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(0xffffffffu));  /* 008f128f MOV dword ptr [ESP + 0x30],0xffffffff */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[0]));  /* 008f1297 MOV dword ptr [EBP + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f129au; recomp_jump(c, 0x8f12a3u); return; }  /* 008f129a JNE 0x8f12a3 */
    c->eip = 0x8f129au; recomp_jump(c, 0x8f129cu); return;
}
__attribute__((noinline)) void fn_008f129c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 008f129c MOV ECX,EBP */
    {   /* 008f129e CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f12a3u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f129eu; recomp_jump(c, 0x8f12a3u); return;
}
__attribute__((noinline)) void fn_008f12a3(X86 *RECOMP_CTX c) {
    {   /* 008f12a3 INC dword ptr [EBX + 0x38] */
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
    c->eip = 0x8f12a3u; recomp_jump(c, 0x8f12a6u); return;
}
__attribute__((noinline)) void fn_008f12a6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 008f12a6 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 008f12aa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f12ab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f12ac POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f12ad MOV dword ptr FS:[0x0],ECX */
    {   /* 008f12b4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 008f12b5 ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 008f12b8 RET 0x14 */
}
__attribute__((noinline)) void fn_008f12c0(X86 *RECOMP_CTX c) {
    {   /* 008f12c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f12c2 PUSH 0x993768 */
        uint32_t v_ = 0x993768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f12c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f12cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f12ce MOV dword ptr FS:[0x0],ESP */
    {   /* 008f12d5 SUB ESP,0x18 */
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
    c->r[0] = rd32(0xb52040u);  /* 008f12d8 MOV EAX,dword ptr [0xb52040] */
    c->r[2] = rd32((c->r[0] + 0x24u));  /* 008f12dd MOV EDX,dword ptr [EAX + 0x24] */
    {   /* 008f12e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x38u));  /* 008f12e1 MOV EBX,dword ptr [ESP + 0x38] */
    {   /* 008f12e5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(c->r[2]);  /* 008f12e6 MOV EBP,dword ptr [EDX] */
    {   /* 008f12e8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 008f12e9 MOV dword ptr [ESP + 0xc],ECX */
    c->r[1] = rd32(0xb4f1a8u);  /* 008f12ed MOV ECX,dword ptr [0xb4f1a8] */
    {   /* 008f12f3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (uint32_t)(rd8((c->r[1] + 0x9u)));  /* 008f12f4 MOVZX EDI,byte ptr [ECX + 0x9] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 008f12f8 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32(c->r[3]);  /* 008f12fc MOV EAX,dword ptr [EBX] */
    {   /* 008f12fe PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f12ff MOV ECX,EBX */
    {   /* 008f1301 CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f1307u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1301u; recomp_jump(c, 0x8f1307u); return;
}
__attribute__((noinline)) void fn_008f1307(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x4u));  /* 008f1307 MOV ESI,dword ptr [EBP + 0x4] */
    {   /* 008f130a CMP ESI,EAX */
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
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 008f130c MOV dword ptr [ESP + 0x44],EAX */
    if (c->eflags_zf) { c->eip = 0x8f1310u; recomp_jump(c, 0x8f1345u); return; }  /* 008f1310 JE 0x8f1345 */
    c->eip = 0x8f1310u; recomp_jump(c, 0x8f1312u); return;
}
__attribute__((noinline)) void fn_008f1312(X86 *RECOMP_CTX c) {
    {   /* 008f1312 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1314u; recomp_jump(c, 0x8f1334u); return; }  /* 008f1314 JE 0x8f1334 */
    c->eip = 0x8f1314u; recomp_jump(c, 0x8f1316u); return;
}
__attribute__((noinline)) void fn_008f1316(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 008f1316 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 008f1319 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f131a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1320u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f131au; recomp_jump(c, 0x8f1320u); return;
}
__attribute__((noinline)) void fn_008f1320(X86 *RECOMP_CTX c) {
    {   /* 008f1320 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f1322u; recomp_jump(c, 0x8f1330u); return; }  /* 008f1322 JNE 0x8f1330 */
    c->eip = 0x8f1322u; recomp_jump(c, 0x8f1324u); return;
}
__attribute__((noinline)) void fn_008f1324(X86 *RECOMP_CTX c) {
    {   /* 008f1324 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1326u; recomp_jump(c, 0x8f1330u); return; }  /* 008f1326 JE 0x8f1330 */
    c->eip = 0x8f1326u; recomp_jump(c, 0x8f1328u); return;
}
__attribute__((noinline)) void fn_008f1328(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008f1328 MOV EDX,dword ptr [ESI] */
    {   /* 008f132a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f132c MOV ECX,ESI */
    {   /* 008f132e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1330u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f132eu; recomp_jump(c, 0x8f1330u); return;
}
__attribute__((noinline)) void fn_008f1330(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 008f1330 MOV EAX,dword ptr [ESP + 0x44] */
    c->eip = 0x8f1330u; recomp_jump(c, 0x8f1334u); return;
}
__attribute__((noinline)) void fn_008f1334(X86 *RECOMP_CTX c) {
    {   /* 008f1334 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 008f1336 MOV dword ptr [EBP + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f1339u; recomp_jump(c, 0x8f1345u); return; }  /* 008f1339 JE 0x8f1345 */
    c->eip = 0x8f1339u; recomp_jump(c, 0x8f133bu); return;
}
__attribute__((noinline)) void fn_008f133b(X86 *RECOMP_CTX c) {
    {   /* 008f133b ADD EAX,0x4 */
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
    {   /* 008f133e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f133f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1345u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f133fu; recomp_jump(c, 0x8f1345u); return;
}
__attribute__((noinline)) void fn_008f1345(X86 *RECOMP_CTX c) {
    {   /* 008f1345 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1346 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 008f1347 MOV EBP,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[5];  /* 008f134b MOV ECX,EBP */
    {   /* 008f134d CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1352u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f134du; recomp_jump(c, 0x8f1352u); return;
}
__attribute__((noinline)) void fn_008f1352(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 008f1352 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 008f1356 MOV ECX,dword ptr [EAX + 0x24] */
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 008f1359 MOV ESI,dword ptr [ECX + 0x4] */
    {   /* 008f135c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f135d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 008f135e MOV ECX,EBP */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[6]));  /* 008f1360 MOV dword ptr [ESP + 0x4c],ESI */
    {   /* 008f1364 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1369u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x8f1364u; recomp_jump(c, 0x8f1369u); return;
}
__attribute__((noinline)) void fn_008f1369(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 008f1369 MOV ESI,dword ptr [ESI + 0x4] */
    c->r[5] = c->r[0];  /* 008f136c MOV EBP,EAX */
    {   /* 008f136e CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x8f1370u; recomp_jump(c, 0x8f13a5u); return; }  /* 008f1370 JE 0x8f13a5 */
    c->eip = 0x8f1370u; recomp_jump(c, 0x8f1372u); return;
}
__attribute__((noinline)) void fn_008f1372(X86 *RECOMP_CTX c) {
    {   /* 008f1372 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1374u; recomp_jump(c, 0x8f1390u); return; }  /* 008f1374 JE 0x8f1390 */
    c->eip = 0x8f1374u; recomp_jump(c, 0x8f1376u); return;
}
__attribute__((noinline)) void fn_008f1376(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 008f1376 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 008f1379 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f137a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1380u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f137au; recomp_jump(c, 0x8f1380u); return;
}
__attribute__((noinline)) void fn_008f1380(X86 *RECOMP_CTX c) {
    {   /* 008f1380 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f1382u; recomp_jump(c, 0x8f1390u); return; }  /* 008f1382 JNE 0x8f1390 */
    c->eip = 0x8f1382u; recomp_jump(c, 0x8f1384u); return;
}
__attribute__((noinline)) void fn_008f1384(X86 *RECOMP_CTX c) {
    {   /* 008f1384 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1386u; recomp_jump(c, 0x8f1390u); return; }  /* 008f1386 JE 0x8f1390 */
    c->eip = 0x8f1386u; recomp_jump(c, 0x8f1388u); return;
}
__attribute__((noinline)) void fn_008f1388(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 008f1388 MOV EAX,dword ptr [ESI] */
    {   /* 008f138a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f138c MOV ECX,ESI */
    {   /* 008f138e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1390u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f138eu; recomp_jump(c, 0x8f1390u); return;
}
__attribute__((noinline)) void fn_008f1390(X86 *RECOMP_CTX c) {
    {   /* 008f1390 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 008f1392 MOV ECX,dword ptr [ESP + 0x44] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[5]));  /* 008f1396 MOV dword ptr [ECX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x8f1399u; recomp_jump(c, 0x8f13a5u); return; }  /* 008f1399 JE 0x8f13a5 */
    c->eip = 0x8f1399u; recomp_jump(c, 0x8f139bu); return;
}
__attribute__((noinline)) void fn_008f139b(X86 *RECOMP_CTX c) {
    {   /* 008f139b ADD EBP,0x4 */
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
    {   /* 008f139e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f139f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f13a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f139fu; recomp_jump(c, 0x8f13a5u); return;
}
__attribute__((noinline)) void fn_008f13a5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 008f13a5 MOV EDX,dword ptr [ESP + 0x44] */
    {   /* 008f13a9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 008f13aa MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 008f13ae PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f13af MOV ECX,EBX */
    {   /* 008f13b1 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f13b6u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f13b1u; recomp_jump(c, 0x8f13b6u); return;
}
__attribute__((noinline)) void fn_008f13b6(X86 *RECOMP_CTX c) {
    {   /* 008f13b6 CMP EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f13b9u; recomp_jump(c, 0x8f14deu); return; }  /* 008f13b9 JNE 0x8f14de */
    c->eip = 0x8f13b9u; recomp_jump(c, 0x8f13bfu); return;
}
__attribute__((noinline)) void fn_008f13bf(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f13bf FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f13bfu; recomp_jump(c, 0x8f13c5u); return;
}
__attribute__((noinline)) void fn_008f13c5(X86 *RECOMP_CTX c) {
    {   /* 008f13c5 CMP EDI,0x2 */
        uint32_t a_ = c->r[7], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f13c8 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f13ceu; recomp_jump(c, 0x8f14f3u); return; }  /* 008f13ce JNE 0x8f14f3 */
    c->eip = 0x8f13ceu; recomp_jump(c, 0x8f13d4u); return;
}
__attribute__((noinline)) void fn_008f13d4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f13d4 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f13d4u; recomp_jump(c, 0x8f13dau); return;
}
__attribute__((noinline)) void fn_008f13da(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f13da FLD float ptr [0xa60f94] */
    c->eip = 0x8f13dau; recomp_jump(c, 0x8f13e0u); return;
}
__attribute__((noinline)) void fn_008f13e0(X86 *RECOMP_CTX c) {
    {   /* 008f13e0 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008f13e4 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008f13e8 SUB ESP,0x10 */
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
    {   /* 008f13eb FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 008f13ef MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[0] = c->r[4];  /* 008f13f3 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 008f13f5 MOV dword ptr [EAX],ECX */
    {   /* 008f13f7 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008f13fb MOV ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 008f13ff MOV dword ptr [EAX + 0x4],EDX */
    {   /* 008f1402 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008f1406 MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 008f140a MOV dword ptr [EAX + 0x8],ECX */
    {   /* 008f140d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 008f140f MOV dword ptr [EAX + 0xc],EDX */
    {   /* 008f1412 CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1417u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f1412u; recomp_jump(c, 0x8f1417u); return;
}
__attribute__((noinline)) void fn_008f1417(X86 *RECOMP_CTX c) {
    {   /* 008f1417 ADD ESP,0x14 */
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
    {   /* 008f141a CMP EDI,0x8 */
        uint32_t a_ = c->r[7], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f141du; recomp_jump(c, 0x8f150du); return; }  /* 008f141d JNE 0x8f150d */
    c->eip = 0x8f141du; recomp_jump(c, 0x8f1423u); return;
}
__attribute__((noinline)) void fn_008f1423(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1423 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1423u; recomp_jump(c, 0x8f1429u); return;
}
__attribute__((noinline)) void fn_008f1429(X86 *RECOMP_CTX c) {
    {   /* 008f1429 CMP EDI,0x6 */
        uint32_t a_ = c->r[7], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f142c FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f1432u; recomp_jump(c, 0x8f1522u); return; }  /* 008f1432 JNE 0x8f1522 */
    c->eip = 0x8f1432u; recomp_jump(c, 0x8f1438u); return;
}
__attribute__((noinline)) void fn_008f1438(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1438 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1438u; recomp_jump(c, 0x8f143eu); return;
}
__attribute__((noinline)) void fn_008f143e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f143e FLD float ptr [0xa60f94] */
    c->eip = 0x8f143eu; recomp_jump(c, 0x8f1444u); return;
}
__attribute__((noinline)) void fn_008f1444(X86 *RECOMP_CTX c) {
    {   /* 008f1444 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008f1448 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008f144c SUB ESP,0x10 */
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
    {   /* 008f144f FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 008f1453 MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[0] = c->r[4];  /* 008f1457 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 008f1459 MOV dword ptr [EAX],ECX */
    {   /* 008f145b FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008f145f MOV ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 008f1463 MOV dword ptr [EAX + 0x4],EDX */
    {   /* 008f1466 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008f146a MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 008f146e MOV dword ptr [EAX + 0x8],ECX */
    {   /* 008f1471 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 008f1473 MOV dword ptr [EAX + 0xc],EDX */
    {   /* 008f1476 CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f147bu);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f1476u; recomp_jump(c, 0x8f147bu); return;
}
__attribute__((noinline)) void fn_008f147b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x5cu))) & 0xffu);  /* 008f147b MOV AL,byte ptr [ESP + 0x5c] */
    {   /* 008f147f ADD ESP,0x14 */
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
    {   /* 008f1482 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1484u; recomp_jump(c, 0x8f14c9u); return; }  /* 008f1484 JE 0x8f14c9 */
    c->eip = 0x8f1484u; recomp_jump(c, 0x8f1486u); return;
}
__attribute__((noinline)) void fn_008f1486(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 008f1486 MOV ESI,dword ptr [ESP + 0x14] */
    c->r[5] = rd32((c->r[6] + 0x60u));  /* 008f148a MOV EBP,dword ptr [ESI + 0x60] */
    {   /* 008f148d INC EBP */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[6]));  /* 008f148e MOV dword ptr [ESP + 0x48],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[5]));  /* 008f1492 MOV dword ptr [ESI + 0x60],EBP */
    c->r[1] = rd32((c->r[3] + 0x38u));  /* 008f1495 MOV ECX,dword ptr [EBX + 0x38] */
    c->r[0] = (c->r[4] + 0x48u);  /* 008f1498 LEA EAX,dword ptr [ESP + 0x48] */
    {   /* 008f149c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f149d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x40u);  /* 008f149e LEA ECX,dword ptr [EBX + 0x40] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 008f14a1 MOV dword ptr [ESP + 0x38],0x0 */
    {   /* 008f14a9 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f14aeu);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f14a9u; recomp_jump(c, 0x8f14aeu); return;
}
__attribute__((noinline)) void fn_008f14ae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008f14ae MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008f14b1 DEC EAX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(0xffffffffu));  /* 008f14b2 MOV dword ptr [ESP + 0x30],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008f14ba MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f14bdu; recomp_jump(c, 0x8f14c6u); return; }  /* 008f14bd JNE 0x8f14c6 */
    c->eip = 0x8f14bdu; recomp_jump(c, 0x8f14bfu); return;
}
__attribute__((noinline)) void fn_008f14bf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008f14bf MOV ECX,ESI */
    {   /* 008f14c1 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f14c6u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f14c1u; recomp_jump(c, 0x8f14c6u); return;
}
__attribute__((noinline)) void fn_008f14c6(X86 *RECOMP_CTX c) {
    {   /* 008f14c6 INC dword ptr [EBX + 0x38] */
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
    c->eip = 0x8f14c6u; recomp_jump(c, 0x8f14c9u); return;
}
__attribute__((noinline)) void fn_008f14c9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 008f14c9 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 008f14cd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f14ce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f14cf POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f14d0 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f14d7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 008f14d8 ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 008f14db RET 0x14 */
}
__attribute__((noinline)) void fn_008f14de(X86 *RECOMP_CTX c) {
    {   /* 008f14de CMP EDI,0x3 */
        uint32_t a_ = c->r[7], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f14e1 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f14e7u; recomp_jump(c, 0x8f13c5u); return; }  /* 008f14e7 JNE 0x8f13c5 */
    c->eip = 0x8f14e7u; recomp_jump(c, 0x8f14edu); return;
}
__attribute__((noinline)) void fn_008f14ed(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f14ed FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f14edu; recomp_jump(c, 0x8f14f3u); return;
}
__attribute__((noinline)) void fn_008f14f3(X86 *RECOMP_CTX c) {
    {   /* 008f14f3 CMP EDI,0x1 */
        uint32_t a_ = c->r[7], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f14f6 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f14fcu; recomp_jump(c, 0x8f13dau); return; }  /* 008f14fc JNE 0x8f13da */
    c->eip = 0x8f14fcu; recomp_jump(c, 0x8f1502u); return;
}
__attribute__((noinline)) void fn_008f1502(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1502 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1508u; recomp_jump(c, 0x8f13e0u); return;  /* 008f1508 JMP 0x8f13e0 */
}
__attribute__((noinline)) void fn_008f150d(X86 *RECOMP_CTX c) {
    {   /* 008f150d CMP EDI,0x7 */
        uint32_t a_ = c->r[7], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1510 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f1516u; recomp_jump(c, 0x8f1429u); return; }  /* 008f1516 JNE 0x8f1429 */
    c->eip = 0x8f1516u; recomp_jump(c, 0x8f151cu); return;
}
__attribute__((noinline)) void fn_008f151c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f151c FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f151cu; recomp_jump(c, 0x8f1522u); return;
}
__attribute__((noinline)) void fn_008f1522(X86 *RECOMP_CTX c) {
    {   /* 008f1522 CMP EDI,0x5 */
        uint32_t a_ = c->r[7], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1525 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f152bu; recomp_jump(c, 0x8f143eu); return; }  /* 008f152b JNE 0x8f143e */
    c->eip = 0x8f152bu; recomp_jump(c, 0x8f1531u); return;
}
__attribute__((noinline)) void fn_008f1531(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1531 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1537u; recomp_jump(c, 0x8f1444u); return;  /* 008f1537 JMP 0x8f1444 */
}
__attribute__((noinline)) void fn_008f1540(X86 *RECOMP_CTX c) {
    {   /* 008f1540 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1542 PUSH 0x993768 */
        uint32_t v_ = 0x993768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f1547 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f154d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f154e MOV dword ptr FS:[0x0],ESP */
    {   /* 008f1555 SUB ESP,0x18 */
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
    c->r[0] = rd32(0xb4f1a8u);  /* 008f1558 MOV EAX,dword ptr [0xb4f1a8] */
    c->r[2] = rd32(0xacf828u);  /* 008f155d MOV EDX,dword ptr [0xacf828] */
    {   /* 008f1563 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb52044u);  /* 008f1564 MOV EBX,dword ptr [0xb52044] */
    {   /* 008f156a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f156b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (uint32_t)(rd8((c->r[0] + 0x9u)));  /* 008f156c MOVZX ESI,byte ptr [EAX + 0x9] */
    c->r[0] = rd32(0xacf824u);  /* 008f1570 MOV EAX,dword ptr [0xacf824] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 008f1575 MOV dword ptr [ESP + 0x1c],EDX */
    {   /* 008f1579 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x44u));  /* 008f157a MOV EDI,dword ptr [ESP + 0x44] */
    c->r[2] = rd32((c->r[7] + 0x2acu));  /* 008f157e MOV EDX,dword ptr [EDI + 0x2ac] */
    c->r[2] = (uint32_t)(rd8((c->r[2] + c->r[6])));  /* 008f1584 MOVZX EDX,byte ptr [EDX + ESI*0x1] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 008f1588 MOV dword ptr [ESP + 0x10],ECX */
    c->r[1] = rd32(0xacf820u);  /* 008f158c MOV ECX,dword ptr [0xacf820] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[2]));  /* 008f1592 MOV dword ptr [ESP + 0x44],EDX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 008f1596 MOV dword ptr [ESP + 0x18],ECX */
    c->r[1] = rd32(0xacf82cu);  /* 008f159a MOV ECX,dword ptr [0xacf82c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x44u)));  /* 008f15a0 FILD dword ptr [ESP + 0x44] */
    {   /* 008f15a4 SUB ESP,0x10 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3f800000u));  /* 008f15a7 MOV dword ptr [ESP + 0x28],0x3f800000 */
    c->r[5] = rd32((c->r[4] + 0x28u));  /* 008f15af MOV EBP,dword ptr [ESP + 0x28] */
    c->r[2] = c->r[4];  /* 008f15b3 MOV EDX,ESP */
    {   /* 008f15b5 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(c->r[2], (uint32_t)(c->r[5]));  /* 008f15b9 MOV dword ptr [EDX],EBP */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 008f15bb MOV dword ptr [EDX + 0x4],EAX */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008f15be MOV EAX,dword ptr [ESP + 0x30] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 008f15c2 MOV dword ptr [EDX + 0x8],EAX */
    {   /* 008f15c5 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 008f15c7 MOV dword ptr [ESP + 0x28],EBX */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 008f15cb MOV dword ptr [EDX + 0xc],ECX */
    {   /* 008f15ce CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f15d3u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f15ceu; recomp_jump(c, 0x8f15d3u); return;
}
__attribute__((noinline)) void fn_008f15d3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 008f15d3 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32(c->r[1]);  /* 008f15d6 MOV EBP,dword ptr [ECX] */
    c->r[2] = rd32(c->r[7]);  /* 008f15d8 MOV EDX,dword ptr [EDI] */
    {   /* 008f15da ADD ESP,0x14 */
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
    {   /* 008f15dd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f15de MOV ECX,EDI */
    {   /* 008f15e0 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f15e6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f15e0u; recomp_jump(c, 0x8f15e6u); return;
}
__attribute__((noinline)) void fn_008f15e6(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x4u));  /* 008f15e6 MOV EBX,dword ptr [EBP + 0x4] */
    {   /* 008f15e9 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 008f15eb MOV dword ptr [ESP + 0x44],EAX */
    if (c->eflags_zf) { c->eip = 0x8f15efu; recomp_jump(c, 0x8f1624u); return; }  /* 008f15ef JE 0x8f1624 */
    c->eip = 0x8f15efu; recomp_jump(c, 0x8f15f1u); return;
}
__attribute__((noinline)) void fn_008f15f1(X86 *RECOMP_CTX c) {
    {   /* 008f15f1 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f15f3u; recomp_jump(c, 0x8f1613u); return; }  /* 008f15f3 JE 0x8f1613 */
    c->eip = 0x8f15f3u; recomp_jump(c, 0x8f15f5u); return;
}
__attribute__((noinline)) void fn_008f15f5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 008f15f5 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 008f15f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f15f9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f15ffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f15f9u; recomp_jump(c, 0x8f15ffu); return;
}
__attribute__((noinline)) void fn_008f15ff(X86 *RECOMP_CTX c) {
    {   /* 008f15ff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f1601u; recomp_jump(c, 0x8f160fu); return; }  /* 008f1601 JNE 0x8f160f */
    c->eip = 0x8f1601u; recomp_jump(c, 0x8f1603u); return;
}
__attribute__((noinline)) void fn_008f1603(X86 *RECOMP_CTX c) {
    {   /* 008f1603 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1605u; recomp_jump(c, 0x8f160fu); return; }  /* 008f1605 JE 0x8f160f */
    c->eip = 0x8f1605u; recomp_jump(c, 0x8f1607u); return;
}
__attribute__((noinline)) void fn_008f1607(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 008f1607 MOV EDX,dword ptr [EBX] */
    {   /* 008f1609 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f160b MOV ECX,EBX */
    {   /* 008f160d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f160fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f160du; recomp_jump(c, 0x8f160fu); return;
}
__attribute__((noinline)) void fn_008f160f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 008f160f MOV EAX,dword ptr [ESP + 0x44] */
    c->eip = 0x8f160fu; recomp_jump(c, 0x8f1613u); return;
}
__attribute__((noinline)) void fn_008f1613(X86 *RECOMP_CTX c) {
    {   /* 008f1613 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 008f1615 MOV dword ptr [EBP + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f1618u; recomp_jump(c, 0x8f1624u); return; }  /* 008f1618 JE 0x8f1624 */
    c->eip = 0x8f1618u; recomp_jump(c, 0x8f161au); return;
}
__attribute__((noinline)) void fn_008f161a(X86 *RECOMP_CTX c) {
    {   /* 008f161a ADD EAX,0x4 */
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
    {   /* 008f161d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f161e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1624u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f161eu; recomp_jump(c, 0x8f1624u); return;
}
__attribute__((noinline)) void fn_008f1624(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 008f1624 MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 008f1628 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1629 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f162a MOV ECX,EBX */
    {   /* 008f162c CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1631u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f162cu; recomp_jump(c, 0x8f1631u); return;
}
__attribute__((noinline)) void fn_008f1631(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 008f1631 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 008f1635 MOV ECX,dword ptr [EAX + 0x24] */
    c->r[5] = rd32((c->r[1] + 0x4u));  /* 008f1638 MOV EBP,dword ptr [ECX + 0x4] */
    {   /* 008f163b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f163c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f163d MOV ECX,EBX */
    {   /* 008f163f CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1644u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x8f163fu; recomp_jump(c, 0x8f1644u); return;
}
__attribute__((noinline)) void fn_008f1644(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x4u));  /* 008f1644 MOV EBX,dword ptr [EBP + 0x4] */
    {   /* 008f1647 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 008f1649 MOV dword ptr [ESP + 0x44],EAX */
    if (c->eflags_zf) { c->eip = 0x8f164du; recomp_jump(c, 0x8f1682u); return; }  /* 008f164d JE 0x8f1682 */
    c->eip = 0x8f164du; recomp_jump(c, 0x8f164fu); return;
}
__attribute__((noinline)) void fn_008f164f(X86 *RECOMP_CTX c) {
    {   /* 008f164f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1651u; recomp_jump(c, 0x8f1671u); return; }  /* 008f1651 JE 0x8f1671 */
    c->eip = 0x8f1651u; recomp_jump(c, 0x8f1653u); return;
}
__attribute__((noinline)) void fn_008f1653(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 008f1653 LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 008f1656 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1657 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f165du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1657u; recomp_jump(c, 0x8f165du); return;
}
__attribute__((noinline)) void fn_008f165d(X86 *RECOMP_CTX c) {
    {   /* 008f165d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f165fu; recomp_jump(c, 0x8f166du); return; }  /* 008f165f JNE 0x8f166d */
    c->eip = 0x8f165fu; recomp_jump(c, 0x8f1661u); return;
}
__attribute__((noinline)) void fn_008f1661(X86 *RECOMP_CTX c) {
    {   /* 008f1661 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1663u; recomp_jump(c, 0x8f166du); return; }  /* 008f1663 JE 0x8f166d */
    c->eip = 0x8f1663u; recomp_jump(c, 0x8f1665u); return;
}
__attribute__((noinline)) void fn_008f1665(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 008f1665 MOV EAX,dword ptr [EBX] */
    {   /* 008f1667 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f1669 MOV ECX,EBX */
    {   /* 008f166b CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f166du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f166bu; recomp_jump(c, 0x8f166du); return;
}
__attribute__((noinline)) void fn_008f166d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 008f166d MOV EAX,dword ptr [ESP + 0x44] */
    c->eip = 0x8f166du; recomp_jump(c, 0x8f1671u); return;
}
__attribute__((noinline)) void fn_008f1671(X86 *RECOMP_CTX c) {
    {   /* 008f1671 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 008f1673 MOV dword ptr [EBP + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f1676u; recomp_jump(c, 0x8f1682u); return; }  /* 008f1676 JE 0x8f1682 */
    c->eip = 0x8f1676u; recomp_jump(c, 0x8f1678u); return;
}
__attribute__((noinline)) void fn_008f1678(X86 *RECOMP_CTX c) {
    {   /* 008f1678 ADD EAX,0x4 */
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
    {   /* 008f167b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f167c CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1682u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f167cu; recomp_jump(c, 0x8f1682u); return;
}
__attribute__((noinline)) void fn_008f1682(X86 *RECOMP_CTX c) {
    {   /* 008f1682 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 008f1683 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 008f1687 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f1688 MOV ECX,EDI */
    {   /* 008f168a CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f168fu);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f168au; recomp_jump(c, 0x8f168fu); return;
}
__attribute__((noinline)) void fn_008f168f(X86 *RECOMP_CTX c) {
    {   /* 008f168f CMP ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f1692u; recomp_jump(c, 0x8f17b7u); return; }  /* 008f1692 JNE 0x8f17b7 */
    c->eip = 0x8f1692u; recomp_jump(c, 0x8f1698u); return;
}
__attribute__((noinline)) void fn_008f1698(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1698 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1698u; recomp_jump(c, 0x8f169eu); return;
}
__attribute__((noinline)) void fn_008f169e(X86 *RECOMP_CTX c) {
    {   /* 008f169e CMP ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f16a1 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f16a7u; recomp_jump(c, 0x8f17ccu); return; }  /* 008f16a7 JNE 0x8f17cc */
    c->eip = 0x8f16a7u; recomp_jump(c, 0x8f16adu); return;
}
__attribute__((noinline)) void fn_008f16ad(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f16ad FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f16adu; recomp_jump(c, 0x8f16b3u); return;
}
__attribute__((noinline)) void fn_008f16b3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f16b3 FLD float ptr [0xa60f94] */
    c->eip = 0x8f16b3u; recomp_jump(c, 0x8f16b9u); return;
}
__attribute__((noinline)) void fn_008f16b9(X86 *RECOMP_CTX c) {
    {   /* 008f16b9 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008f16bd MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008f16c1 SUB ESP,0x10 */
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
    {   /* 008f16c4 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 008f16c8 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[1] = c->r[4];  /* 008f16cc MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 008f16ce MOV dword ptr [ECX],EDX */
    {   /* 008f16d0 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 008f16d4 MOV EDX,dword ptr [ESP + 0x30] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f16d8 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 008f16db FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008f16df MOV EAX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 008f16e3 MOV dword ptr [ECX + 0x8],EDX */
    {   /* 008f16e6 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 008f16e8 MOV dword ptr [ECX + 0xc],EAX */
    {   /* 008f16eb CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f16f0u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f16ebu; recomp_jump(c, 0x8f16f0u); return;
}
__attribute__((noinline)) void fn_008f16f0(X86 *RECOMP_CTX c) {
    {   /* 008f16f0 ADD ESP,0x14 */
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
    {   /* 008f16f3 CMP ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f16f6u; recomp_jump(c, 0x8f17e6u); return; }  /* 008f16f6 JNE 0x8f17e6 */
    c->eip = 0x8f16f6u; recomp_jump(c, 0x8f16fcu); return;
}
__attribute__((noinline)) void fn_008f16fc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f16fc FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f16fcu; recomp_jump(c, 0x8f1702u); return;
}
__attribute__((noinline)) void fn_008f1702(X86 *RECOMP_CTX c) {
    {   /* 008f1702 CMP ESI,0x6 */
        uint32_t a_ = c->r[6], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1705 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f170bu; recomp_jump(c, 0x8f17fbu); return; }  /* 008f170b JNE 0x8f17fb */
    c->eip = 0x8f170bu; recomp_jump(c, 0x8f1711u); return;
}
__attribute__((noinline)) void fn_008f1711(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1711 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1711u; recomp_jump(c, 0x8f1717u); return;
}
__attribute__((noinline)) void fn_008f1717(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1717 FLD float ptr [0xa60f94] */
    c->eip = 0x8f1717u; recomp_jump(c, 0x8f171du); return;
}
__attribute__((noinline)) void fn_008f171d(X86 *RECOMP_CTX c) {
    {   /* 008f171d FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008f1721 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008f1725 SUB ESP,0x10 */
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
    {   /* 008f1728 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 008f172c MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[1] = c->r[4];  /* 008f1730 MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 008f1732 MOV dword ptr [ECX],EDX */
    {   /* 008f1734 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 008f1738 MOV EDX,dword ptr [ESP + 0x30] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f173c MOV dword ptr [ECX + 0x4],EAX */
    {   /* 008f173f FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008f1743 MOV EAX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 008f1747 MOV dword ptr [ECX + 0x8],EDX */
    {   /* 008f174a PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 008f174c MOV dword ptr [ECX + 0xc],EAX */
    {   /* 008f174f CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1754u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f174fu; recomp_jump(c, 0x8f1754u); return;
}
__attribute__((noinline)) void fn_008f1754(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x5cu))) & 0xffu);  /* 008f1754 MOV AL,byte ptr [ESP + 0x5c] */
    {   /* 008f1758 ADD ESP,0x14 */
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
    {   /* 008f175b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f175du; recomp_jump(c, 0x8f17a2u); return; }  /* 008f175d JE 0x8f17a2 */
    c->eip = 0x8f175du; recomp_jump(c, 0x8f175fu); return;
}
__attribute__((noinline)) void fn_008f175f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 008f175f MOV ESI,dword ptr [ESP + 0x14] */
    c->r[3] = rd32((c->r[6] + 0x60u));  /* 008f1763 MOV EBX,dword ptr [ESI + 0x60] */
    {   /* 008f1766 INC EBX */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[6]));  /* 008f1767 MOV dword ptr [ESP + 0x48],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 008f176b MOV dword ptr [ESI + 0x60],EBX */
    c->r[2] = rd32((c->r[7] + 0x38u));  /* 008f176e MOV EDX,dword ptr [EDI + 0x38] */
    c->r[1] = (c->r[4] + 0x48u);  /* 008f1771 LEA ECX,dword ptr [ESP + 0x48] */
    {   /* 008f1775 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1776 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 008f1777 LEA ECX,dword ptr [EDI + 0x40] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 008f177a MOV dword ptr [ESP + 0x38],0x0 */
    {   /* 008f1782 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1787u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f1782u; recomp_jump(c, 0x8f1787u); return;
}
__attribute__((noinline)) void fn_008f1787(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008f1787 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008f178a DEC EAX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(0xffffffffu));  /* 008f178b MOV dword ptr [ESP + 0x30],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008f1793 MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f1796u; recomp_jump(c, 0x8f179fu); return; }  /* 008f1796 JNE 0x8f179f */
    c->eip = 0x8f1796u; recomp_jump(c, 0x8f1798u); return;
}
__attribute__((noinline)) void fn_008f1798(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008f1798 MOV ECX,ESI */
    {   /* 008f179a CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f179fu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f179au; recomp_jump(c, 0x8f179fu); return;
}
__attribute__((noinline)) void fn_008f179f(X86 *RECOMP_CTX c) {
    {   /* 008f179f INC dword ptr [EDI + 0x38] */
        uint32_t ad_ = (c->r[7] + 0x38u);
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
    c->eip = 0x8f179fu; recomp_jump(c, 0x8f17a2u); return;
}
__attribute__((noinline)) void fn_008f17a2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 008f17a2 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 008f17a6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f17a7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f17a8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f17a9 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f17b0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 008f17b1 ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 008f17b4 RET 0x14 */
}
__attribute__((noinline)) void fn_008f17b7(X86 *RECOMP_CTX c) {
    {   /* 008f17b7 CMP ESI,0x3 */
        uint32_t a_ = c->r[6], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f17ba FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f17c0u; recomp_jump(c, 0x8f169eu); return; }  /* 008f17c0 JNE 0x8f169e */
    c->eip = 0x8f17c0u; recomp_jump(c, 0x8f17c6u); return;
}
__attribute__((noinline)) void fn_008f17c6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f17c6 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f17c6u; recomp_jump(c, 0x8f17ccu); return;
}
__attribute__((noinline)) void fn_008f17cc(X86 *RECOMP_CTX c) {
    {   /* 008f17cc CMP ESI,0x1 */
        uint32_t a_ = c->r[6], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f17cf FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f17d5u; recomp_jump(c, 0x8f16b3u); return; }  /* 008f17d5 JNE 0x8f16b3 */
    c->eip = 0x8f17d5u; recomp_jump(c, 0x8f17dbu); return;
}
__attribute__((noinline)) void fn_008f17db(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f17db FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f17e1u; recomp_jump(c, 0x8f16b9u); return;  /* 008f17e1 JMP 0x8f16b9 */
}
__attribute__((noinline)) void fn_008f17e6(X86 *RECOMP_CTX c) {
    {   /* 008f17e6 CMP ESI,0x7 */
        uint32_t a_ = c->r[6], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f17e9 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f17efu; recomp_jump(c, 0x8f1702u); return; }  /* 008f17ef JNE 0x8f1702 */
    c->eip = 0x8f17efu; recomp_jump(c, 0x8f17f5u); return;
}
__attribute__((noinline)) void fn_008f17f5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f17f5 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f17f5u; recomp_jump(c, 0x8f17fbu); return;
}
__attribute__((noinline)) void fn_008f17fb(X86 *RECOMP_CTX c) {
    {   /* 008f17fb CMP ESI,0x5 */
        uint32_t a_ = c->r[6], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f17fe FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f1804u; recomp_jump(c, 0x8f1717u); return; }  /* 008f1804 JNE 0x8f1717 */
    c->eip = 0x8f1804u; recomp_jump(c, 0x8f180au); return;
}
__attribute__((noinline)) void fn_008f180a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f180a FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1810u; recomp_jump(c, 0x8f171du); return;  /* 008f1810 JMP 0x8f171d */
}
__attribute__((noinline)) void fn_008f1820(X86 *RECOMP_CTX c) {
    {   /* 008f1820 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1822 PUSH 0x993768 */
        uint32_t v_ = 0x993768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f1827 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f182d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f182e MOV dword ptr FS:[0x0],ESP */
    {   /* 008f1835 SUB ESP,0x18 */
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
    c->r[0] = rd32(0xb4f1a8u);  /* 008f1838 MOV EAX,dword ptr [0xb4f1a8] */
    c->r[2] = rd32(0xacf828u);  /* 008f183d MOV EDX,dword ptr [0xacf828] */
    {   /* 008f1843 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb52048u);  /* 008f1844 MOV EBX,dword ptr [0xb52048] */
    {   /* 008f184a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f184b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (uint32_t)(rd8((c->r[0] + 0x9u)));  /* 008f184c MOVZX ESI,byte ptr [EAX + 0x9] */
    c->r[0] = rd32(0xacf824u);  /* 008f1850 MOV EAX,dword ptr [0xacf824] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 008f1855 MOV dword ptr [ESP + 0x1c],EDX */
    {   /* 008f1859 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x44u));  /* 008f185a MOV EDI,dword ptr [ESP + 0x44] */
    c->r[2] = rd32((c->r[7] + 0x2acu));  /* 008f185e MOV EDX,dword ptr [EDI + 0x2ac] */
    c->r[2] = (uint32_t)(rd8((c->r[2] + c->r[6])));  /* 008f1864 MOVZX EDX,byte ptr [EDX + ESI*0x1] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 008f1868 MOV dword ptr [ESP + 0x10],ECX */
    c->r[1] = rd32(0xacf820u);  /* 008f186c MOV ECX,dword ptr [0xacf820] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[2]));  /* 008f1872 MOV dword ptr [ESP + 0x44],EDX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 008f1876 MOV dword ptr [ESP + 0x18],ECX */
    c->r[1] = rd32(0xacf82cu);  /* 008f187a MOV ECX,dword ptr [0xacf82c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x44u)));  /* 008f1880 FILD dword ptr [ESP + 0x44] */
    {   /* 008f1884 SUB ESP,0x10 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3f800000u));  /* 008f1887 MOV dword ptr [ESP + 0x28],0x3f800000 */
    c->r[5] = rd32((c->r[4] + 0x28u));  /* 008f188f MOV EBP,dword ptr [ESP + 0x28] */
    c->r[2] = c->r[4];  /* 008f1893 MOV EDX,ESP */
    {   /* 008f1895 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(c->r[2], (uint32_t)(c->r[5]));  /* 008f1899 MOV dword ptr [EDX],EBP */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 008f189b MOV dword ptr [EDX + 0x4],EAX */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008f189e MOV EAX,dword ptr [ESP + 0x30] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 008f18a2 MOV dword ptr [EDX + 0x8],EAX */
    {   /* 008f18a5 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 008f18a7 MOV dword ptr [ESP + 0x28],EBX */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 008f18ab MOV dword ptr [EDX + 0xc],ECX */
    {   /* 008f18ae CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f18b3u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f18aeu; recomp_jump(c, 0x8f18b3u); return;
}
__attribute__((noinline)) void fn_008f18b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 008f18b3 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32(c->r[1]);  /* 008f18b6 MOV EBP,dword ptr [ECX] */
    c->r[2] = rd32(c->r[7]);  /* 008f18b8 MOV EDX,dword ptr [EDI] */
    {   /* 008f18ba ADD ESP,0x14 */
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
    {   /* 008f18bd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f18be MOV ECX,EDI */
    {   /* 008f18c0 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f18c6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f18c0u; recomp_jump(c, 0x8f18c6u); return;
}
__attribute__((noinline)) void fn_008f18c6(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x4u));  /* 008f18c6 MOV EBX,dword ptr [EBP + 0x4] */
    {   /* 008f18c9 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 008f18cb MOV dword ptr [ESP + 0x44],EAX */
    if (c->eflags_zf) { c->eip = 0x8f18cfu; recomp_jump(c, 0x8f1904u); return; }  /* 008f18cf JE 0x8f1904 */
    c->eip = 0x8f18cfu; recomp_jump(c, 0x8f18d1u); return;
}
__attribute__((noinline)) void fn_008f18d1(X86 *RECOMP_CTX c) {
    {   /* 008f18d1 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f18d3u; recomp_jump(c, 0x8f18f3u); return; }  /* 008f18d3 JE 0x8f18f3 */
    c->eip = 0x8f18d3u; recomp_jump(c, 0x8f18d5u); return;
}
__attribute__((noinline)) void fn_008f18d5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 008f18d5 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 008f18d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f18d9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f18dfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f18d9u; recomp_jump(c, 0x8f18dfu); return;
}
__attribute__((noinline)) void fn_008f18df(X86 *RECOMP_CTX c) {
    {   /* 008f18df TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f18e1u; recomp_jump(c, 0x8f18efu); return; }  /* 008f18e1 JNE 0x8f18ef */
    c->eip = 0x8f18e1u; recomp_jump(c, 0x8f18e3u); return;
}
__attribute__((noinline)) void fn_008f18e3(X86 *RECOMP_CTX c) {
    {   /* 008f18e3 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f18e5u; recomp_jump(c, 0x8f18efu); return; }  /* 008f18e5 JE 0x8f18ef */
    c->eip = 0x8f18e5u; recomp_jump(c, 0x8f18e7u); return;
}
__attribute__((noinline)) void fn_008f18e7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 008f18e7 MOV EDX,dword ptr [EBX] */
    {   /* 008f18e9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f18eb MOV ECX,EBX */
    {   /* 008f18ed CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f18efu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f18edu; recomp_jump(c, 0x8f18efu); return;
}
__attribute__((noinline)) void fn_008f18ef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 008f18ef MOV EAX,dword ptr [ESP + 0x44] */
    c->eip = 0x8f18efu; recomp_jump(c, 0x8f18f3u); return;
}
__attribute__((noinline)) void fn_008f18f3(X86 *RECOMP_CTX c) {
    {   /* 008f18f3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 008f18f5 MOV dword ptr [EBP + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f18f8u; recomp_jump(c, 0x8f1904u); return; }  /* 008f18f8 JE 0x8f1904 */
    c->eip = 0x8f18f8u; recomp_jump(c, 0x8f18fau); return;
}
__attribute__((noinline)) void fn_008f18fa(X86 *RECOMP_CTX c) {
    {   /* 008f18fa ADD EAX,0x4 */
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
    {   /* 008f18fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f18fe CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1904u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f18feu; recomp_jump(c, 0x8f1904u); return;
}
__attribute__((noinline)) void fn_008f1904(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 008f1904 MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 008f1908 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1909 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f190a MOV ECX,EBX */
    {   /* 008f190c CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1911u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f190cu; recomp_jump(c, 0x8f1911u); return;
}
__attribute__((noinline)) void fn_008f1911(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 008f1911 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 008f1915 MOV ECX,dword ptr [EAX + 0x24] */
    c->r[5] = rd32((c->r[1] + 0x4u));  /* 008f1918 MOV EBP,dword ptr [ECX + 0x4] */
    {   /* 008f191b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f191c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f191d MOV ECX,EBX */
    {   /* 008f191f CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1924u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x8f191fu; recomp_jump(c, 0x8f1924u); return;
}
__attribute__((noinline)) void fn_008f1924(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x4u));  /* 008f1924 MOV EBX,dword ptr [EBP + 0x4] */
    {   /* 008f1927 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 008f1929 MOV dword ptr [ESP + 0x44],EAX */
    if (c->eflags_zf) { c->eip = 0x8f192du; recomp_jump(c, 0x8f1962u); return; }  /* 008f192d JE 0x8f1962 */
    c->eip = 0x8f192du; recomp_jump(c, 0x8f192fu); return;
}
__attribute__((noinline)) void fn_008f192f(X86 *RECOMP_CTX c) {
    {   /* 008f192f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1931u; recomp_jump(c, 0x8f1951u); return; }  /* 008f1931 JE 0x8f1951 */
    c->eip = 0x8f1931u; recomp_jump(c, 0x8f1933u); return;
}
__attribute__((noinline)) void fn_008f1933(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 008f1933 LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 008f1936 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1937 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f193du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1937u; recomp_jump(c, 0x8f193du); return;
}
__attribute__((noinline)) void fn_008f193d(X86 *RECOMP_CTX c) {
    {   /* 008f193d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f193fu; recomp_jump(c, 0x8f194du); return; }  /* 008f193f JNE 0x8f194d */
    c->eip = 0x8f193fu; recomp_jump(c, 0x8f1941u); return;
}
__attribute__((noinline)) void fn_008f1941(X86 *RECOMP_CTX c) {
    {   /* 008f1941 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1943u; recomp_jump(c, 0x8f194du); return; }  /* 008f1943 JE 0x8f194d */
    c->eip = 0x8f1943u; recomp_jump(c, 0x8f1945u); return;
}
__attribute__((noinline)) void fn_008f1945(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 008f1945 MOV EAX,dword ptr [EBX] */
    {   /* 008f1947 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f1949 MOV ECX,EBX */
    {   /* 008f194b CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f194du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f194bu; recomp_jump(c, 0x8f194du); return;
}
__attribute__((noinline)) void fn_008f194d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 008f194d MOV EAX,dword ptr [ESP + 0x44] */
    c->eip = 0x8f194du; recomp_jump(c, 0x8f1951u); return;
}
__attribute__((noinline)) void fn_008f1951(X86 *RECOMP_CTX c) {
    {   /* 008f1951 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 008f1953 MOV dword ptr [EBP + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f1956u; recomp_jump(c, 0x8f1962u); return; }  /* 008f1956 JE 0x8f1962 */
    c->eip = 0x8f1956u; recomp_jump(c, 0x8f1958u); return;
}
__attribute__((noinline)) void fn_008f1958(X86 *RECOMP_CTX c) {
    {   /* 008f1958 ADD EAX,0x4 */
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
    {   /* 008f195b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f195c CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1962u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f195cu; recomp_jump(c, 0x8f1962u); return;
}
__attribute__((noinline)) void fn_008f1962(X86 *RECOMP_CTX c) {
    {   /* 008f1962 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 008f1963 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 008f1967 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f1968 MOV ECX,EDI */
    {   /* 008f196a CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f196fu);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f196au; recomp_jump(c, 0x8f196fu); return;
}
__attribute__((noinline)) void fn_008f196f(X86 *RECOMP_CTX c) {
    {   /* 008f196f CMP ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f1972u; recomp_jump(c, 0x8f1a97u); return; }  /* 008f1972 JNE 0x8f1a97 */
    c->eip = 0x8f1972u; recomp_jump(c, 0x8f1978u); return;
}
__attribute__((noinline)) void fn_008f1978(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1978 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1978u; recomp_jump(c, 0x8f197eu); return;
}
__attribute__((noinline)) void fn_008f197e(X86 *RECOMP_CTX c) {
    {   /* 008f197e CMP ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1981 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f1987u; recomp_jump(c, 0x8f1aacu); return; }  /* 008f1987 JNE 0x8f1aac */
    c->eip = 0x8f1987u; recomp_jump(c, 0x8f198du); return;
}
__attribute__((noinline)) void fn_008f198d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f198d FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f198du; recomp_jump(c, 0x8f1993u); return;
}
__attribute__((noinline)) void fn_008f1993(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1993 FLD float ptr [0xa60f94] */
    c->eip = 0x8f1993u; recomp_jump(c, 0x8f1999u); return;
}
__attribute__((noinline)) void fn_008f1999(X86 *RECOMP_CTX c) {
    {   /* 008f1999 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008f199d MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008f19a1 SUB ESP,0x10 */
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
    {   /* 008f19a4 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 008f19a8 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[1] = c->r[4];  /* 008f19ac MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 008f19ae MOV dword ptr [ECX],EDX */
    {   /* 008f19b0 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 008f19b4 MOV EDX,dword ptr [ESP + 0x30] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f19b8 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 008f19bb FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008f19bf MOV EAX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 008f19c3 MOV dword ptr [ECX + 0x8],EDX */
    {   /* 008f19c6 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 008f19c8 MOV dword ptr [ECX + 0xc],EAX */
    {   /* 008f19cb CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f19d0u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f19cbu; recomp_jump(c, 0x8f19d0u); return;
}
__attribute__((noinline)) void fn_008f19d0(X86 *RECOMP_CTX c) {
    {   /* 008f19d0 ADD ESP,0x14 */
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
    {   /* 008f19d3 CMP ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f19d6u; recomp_jump(c, 0x8f1ac6u); return; }  /* 008f19d6 JNE 0x8f1ac6 */
    c->eip = 0x8f19d6u; recomp_jump(c, 0x8f19dcu); return;
}
__attribute__((noinline)) void fn_008f19dc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f19dc FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f19dcu; recomp_jump(c, 0x8f19e2u); return;
}
__attribute__((noinline)) void fn_008f19e2(X86 *RECOMP_CTX c) {
    {   /* 008f19e2 CMP ESI,0x6 */
        uint32_t a_ = c->r[6], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f19e5 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f19ebu; recomp_jump(c, 0x8f1adbu); return; }  /* 008f19eb JNE 0x8f1adb */
    c->eip = 0x8f19ebu; recomp_jump(c, 0x8f19f1u); return;
}
__attribute__((noinline)) void fn_008f19f1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f19f1 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f19f1u; recomp_jump(c, 0x8f19f7u); return;
}
__attribute__((noinline)) void fn_008f19f7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f19f7 FLD float ptr [0xa60f94] */
    c->eip = 0x8f19f7u; recomp_jump(c, 0x8f19fdu); return;
}
__attribute__((noinline)) void fn_008f19fd(X86 *RECOMP_CTX c) {
    {   /* 008f19fd FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008f1a01 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008f1a05 SUB ESP,0x10 */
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
    {   /* 008f1a08 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 008f1a0c MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[1] = c->r[4];  /* 008f1a10 MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 008f1a12 MOV dword ptr [ECX],EDX */
    {   /* 008f1a14 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 008f1a18 MOV EDX,dword ptr [ESP + 0x30] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f1a1c MOV dword ptr [ECX + 0x4],EAX */
    {   /* 008f1a1f FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008f1a23 MOV EAX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 008f1a27 MOV dword ptr [ECX + 0x8],EDX */
    {   /* 008f1a2a PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 008f1a2c MOV dword ptr [ECX + 0xc],EAX */
    {   /* 008f1a2f CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1a34u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f1a2fu; recomp_jump(c, 0x8f1a34u); return;
}
__attribute__((noinline)) void fn_008f1a34(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x5cu))) & 0xffu);  /* 008f1a34 MOV AL,byte ptr [ESP + 0x5c] */
    {   /* 008f1a38 ADD ESP,0x14 */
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
    {   /* 008f1a3b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1a3du; recomp_jump(c, 0x8f1a82u); return; }  /* 008f1a3d JE 0x8f1a82 */
    c->eip = 0x8f1a3du; recomp_jump(c, 0x8f1a3fu); return;
}
__attribute__((noinline)) void fn_008f1a3f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 008f1a3f MOV ESI,dword ptr [ESP + 0x14] */
    c->r[3] = rd32((c->r[6] + 0x60u));  /* 008f1a43 MOV EBX,dword ptr [ESI + 0x60] */
    {   /* 008f1a46 INC EBX */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[6]));  /* 008f1a47 MOV dword ptr [ESP + 0x48],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 008f1a4b MOV dword ptr [ESI + 0x60],EBX */
    c->r[2] = rd32((c->r[7] + 0x38u));  /* 008f1a4e MOV EDX,dword ptr [EDI + 0x38] */
    c->r[1] = (c->r[4] + 0x48u);  /* 008f1a51 LEA ECX,dword ptr [ESP + 0x48] */
    {   /* 008f1a55 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1a56 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 008f1a57 LEA ECX,dword ptr [EDI + 0x40] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 008f1a5a MOV dword ptr [ESP + 0x38],0x0 */
    {   /* 008f1a62 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1a67u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f1a62u; recomp_jump(c, 0x8f1a67u); return;
}
__attribute__((noinline)) void fn_008f1a67(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008f1a67 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008f1a6a DEC EAX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(0xffffffffu));  /* 008f1a6b MOV dword ptr [ESP + 0x30],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008f1a73 MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f1a76u; recomp_jump(c, 0x8f1a7fu); return; }  /* 008f1a76 JNE 0x8f1a7f */
    c->eip = 0x8f1a76u; recomp_jump(c, 0x8f1a78u); return;
}
__attribute__((noinline)) void fn_008f1a78(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008f1a78 MOV ECX,ESI */
    {   /* 008f1a7a CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1a7fu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f1a7au; recomp_jump(c, 0x8f1a7fu); return;
}
__attribute__((noinline)) void fn_008f1a7f(X86 *RECOMP_CTX c) {
    {   /* 008f1a7f INC dword ptr [EDI + 0x38] */
        uint32_t ad_ = (c->r[7] + 0x38u);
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
    c->eip = 0x8f1a7fu; recomp_jump(c, 0x8f1a82u); return;
}
__attribute__((noinline)) void fn_008f1a82(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 008f1a82 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 008f1a86 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f1a87 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f1a88 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f1a89 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f1a90 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 008f1a91 ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 008f1a94 RET 0x14 */
}
__attribute__((noinline)) void fn_008f1a97(X86 *RECOMP_CTX c) {
    {   /* 008f1a97 CMP ESI,0x3 */
        uint32_t a_ = c->r[6], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1a9a FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f1aa0u; recomp_jump(c, 0x8f197eu); return; }  /* 008f1aa0 JNE 0x8f197e */
    c->eip = 0x8f1aa0u; recomp_jump(c, 0x8f1aa6u); return;
}
__attribute__((noinline)) void fn_008f1aa6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1aa6 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1aa6u; recomp_jump(c, 0x8f1aacu); return;
}
__attribute__((noinline)) void fn_008f1aac(X86 *RECOMP_CTX c) {
    {   /* 008f1aac CMP ESI,0x1 */
        uint32_t a_ = c->r[6], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1aaf FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f1ab5u; recomp_jump(c, 0x8f1993u); return; }  /* 008f1ab5 JNE 0x8f1993 */
    c->eip = 0x8f1ab5u; recomp_jump(c, 0x8f1abbu); return;
}
__attribute__((noinline)) void fn_008f1abb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1abb FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1ac1u; recomp_jump(c, 0x8f1999u); return;  /* 008f1ac1 JMP 0x8f1999 */
}
__attribute__((noinline)) void fn_008f1ac6(X86 *RECOMP_CTX c) {
    {   /* 008f1ac6 CMP ESI,0x7 */
        uint32_t a_ = c->r[6], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1ac9 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f1acfu; recomp_jump(c, 0x8f19e2u); return; }  /* 008f1acf JNE 0x8f19e2 */
    c->eip = 0x8f1acfu; recomp_jump(c, 0x8f1ad5u); return;
}
__attribute__((noinline)) void fn_008f1ad5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1ad5 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1ad5u; recomp_jump(c, 0x8f1adbu); return;
}
__attribute__((noinline)) void fn_008f1adb(X86 *RECOMP_CTX c) {
    {   /* 008f1adb CMP ESI,0x5 */
        uint32_t a_ = c->r[6], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1ade FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f1ae4u; recomp_jump(c, 0x8f19f7u); return; }  /* 008f1ae4 JNE 0x8f19f7 */
    c->eip = 0x8f1ae4u; recomp_jump(c, 0x8f1aeau); return;
}
__attribute__((noinline)) void fn_008f1aea(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1aea FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1af0u; recomp_jump(c, 0x8f19fdu); return;  /* 008f1af0 JMP 0x8f19fd */
}
__attribute__((noinline)) void fn_008f1b00(X86 *RECOMP_CTX c) {
    {   /* 008f1b00 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1b02 PUSH 0x993768 */
        uint32_t v_ = 0x993768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f1b07 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f1b0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f1b0e MOV dword ptr FS:[0x0],ESP */
    {   /* 008f1b15 SUB ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    c->r[0] = rd32(0xb4f1a8u);  /* 008f1b18 MOV EAX,dword ptr [0xb4f1a8] */
    c->r[2] = rd32(0xacf828u);  /* 008f1b1d MOV EDX,dword ptr [0xacf828] */
    {   /* 008f1b23 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb52024u);  /* 008f1b24 MOV EBX,dword ptr [0xb52024] */
    {   /* 008f1b2a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1b2b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x44u));  /* 008f1b2c MOV ESI,dword ptr [ESP + 0x44] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 008f1b30 MOV dword ptr [ESP + 0x20],EDX */
    c->r[2] = rd32((c->r[6] + 0x2acu));  /* 008f1b34 MOV EDX,dword ptr [ESI + 0x2ac] */
    {   /* 008f1b3a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (uint32_t)(rd8((c->r[0] + 0x9u)));  /* 008f1b3b MOVZX EDI,byte ptr [EAX + 0x9] */
    c->r[2] = (uint32_t)(rd8((c->r[2] + c->r[7])));  /* 008f1b3f MOVZX EDX,byte ptr [EDX + EDI*0x1] */
    c->r[0] = rd32(0xacf824u);  /* 008f1b43 MOV EAX,dword ptr [0xacf824] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 008f1b48 MOV dword ptr [ESP + 0x10],ECX */
    c->r[1] = rd32(0xacf820u);  /* 008f1b4c MOV ECX,dword ptr [0xacf820] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[2]));  /* 008f1b52 MOV dword ptr [ESP + 0x48],EDX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 008f1b56 MOV dword ptr [ESP + 0x1c],ECX */
    c->r[1] = rd32(0xacf82cu);  /* 008f1b5a MOV ECX,dword ptr [0xacf82c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x48u)));  /* 008f1b60 FILD dword ptr [ESP + 0x48] */
    {   /* 008f1b64 SUB ESP,0x10 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3f800000u));  /* 008f1b67 MOV dword ptr [ESP + 0x2c],0x3f800000 */
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 008f1b6f MOV EBP,dword ptr [ESP + 0x2c] */
    c->r[2] = c->r[4];  /* 008f1b73 MOV EDX,ESP */
    {   /* 008f1b75 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(c->r[2], (uint32_t)(c->r[5]));  /* 008f1b79 MOV dword ptr [EDX],EBP */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 008f1b7b MOV dword ptr [EDX + 0x4],EAX */
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008f1b7e MOV EAX,dword ptr [ESP + 0x34] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 008f1b82 MOV dword ptr [EDX + 0x8],EAX */
    {   /* 008f1b85 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 008f1b87 MOV dword ptr [ESP + 0x28],EBX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 008f1b8b MOV dword ptr [ESP + 0x2c],EDI */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 008f1b8f MOV dword ptr [EDX + 0xc],ECX */
    {   /* 008f1b92 CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1b97u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f1b92u; recomp_jump(c, 0x8f1b97u); return;
}
__attribute__((noinline)) void fn_008f1b97(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 008f1b97 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[3] = rd32(c->r[1]);  /* 008f1b9a MOV EBX,dword ptr [ECX] */
    c->r[2] = rd32(c->r[6]);  /* 008f1b9c MOV EDX,dword ptr [ESI] */
    {   /* 008f1b9e ADD ESP,0x14 */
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
    {   /* 008f1ba1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f1ba2 MOV ECX,ESI */
    {   /* 008f1ba4 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f1baau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1ba4u; recomp_jump(c, 0x8f1baau); return;
}
__attribute__((noinline)) void fn_008f1baa(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 008f1baa MOV EDI,dword ptr [EBX + 0x4] */
    c->r[5] = c->r[0];  /* 008f1bad MOV EBP,EAX */
    {   /* 008f1baf CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x8f1bb1u; recomp_jump(c, 0x8f1be2u); return; }  /* 008f1bb1 JE 0x8f1be2 */
    c->eip = 0x8f1bb1u; recomp_jump(c, 0x8f1bb3u); return;
}
__attribute__((noinline)) void fn_008f1bb3(X86 *RECOMP_CTX c) {
    {   /* 008f1bb3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1bb5u; recomp_jump(c, 0x8f1bd1u); return; }  /* 008f1bb5 JE 0x8f1bd1 */
    c->eip = 0x8f1bb5u; recomp_jump(c, 0x8f1bb7u); return;
}
__attribute__((noinline)) void fn_008f1bb7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f1bb7 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f1bba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1bbb CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1bc1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1bbbu; recomp_jump(c, 0x8f1bc1u); return;
}
__attribute__((noinline)) void fn_008f1bc1(X86 *RECOMP_CTX c) {
    {   /* 008f1bc1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f1bc3u; recomp_jump(c, 0x8f1bd1u); return; }  /* 008f1bc3 JNE 0x8f1bd1 */
    c->eip = 0x8f1bc3u; recomp_jump(c, 0x8f1bc5u); return;
}
__attribute__((noinline)) void fn_008f1bc5(X86 *RECOMP_CTX c) {
    {   /* 008f1bc5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1bc7u; recomp_jump(c, 0x8f1bd1u); return; }  /* 008f1bc7 JE 0x8f1bd1 */
    c->eip = 0x8f1bc7u; recomp_jump(c, 0x8f1bc9u); return;
}
__attribute__((noinline)) void fn_008f1bc9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f1bc9 MOV EDX,dword ptr [EDI] */
    {   /* 008f1bcb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f1bcd MOV ECX,EDI */
    {   /* 008f1bcf CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1bd1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1bcfu; recomp_jump(c, 0x8f1bd1u); return;
}
__attribute__((noinline)) void fn_008f1bd1(X86 *RECOMP_CTX c) {
    {   /* 008f1bd1 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 008f1bd3 MOV dword ptr [EBX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x8f1bd6u; recomp_jump(c, 0x8f1be2u); return; }  /* 008f1bd6 JE 0x8f1be2 */
    c->eip = 0x8f1bd6u; recomp_jump(c, 0x8f1bd8u); return;
}
__attribute__((noinline)) void fn_008f1bd8(X86 *RECOMP_CTX c) {
    {   /* 008f1bd8 ADD EBP,0x4 */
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
    {   /* 008f1bdb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1bdc CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1be2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1bdcu; recomp_jump(c, 0x8f1be2u); return;
}
__attribute__((noinline)) void fn_008f1be2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008f1be2 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008f1be6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1be7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f1be8 MOV ECX,EDI */
    {   /* 008f1bea CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1befu);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f1beau; recomp_jump(c, 0x8f1befu); return;
}
__attribute__((noinline)) void fn_008f1bef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 008f1bef MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 008f1bf3 MOV ECX,dword ptr [EAX + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008f1bf6 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[3] = rd32((c->r[1] + 0x4u));  /* 008f1bfa MOV EBX,dword ptr [ECX + 0x4] */
    {   /* 008f1bfd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1bfe PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f1bff MOV ECX,EDI */
    {   /* 008f1c01 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1c06u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x8f1c01u; recomp_jump(c, 0x8f1c06u); return;
}
__attribute__((noinline)) void fn_008f1c06(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 008f1c06 MOV EDI,dword ptr [EBX + 0x4] */
    c->r[5] = c->r[0];  /* 008f1c09 MOV EBP,EAX */
    {   /* 008f1c0b CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x8f1c0du; recomp_jump(c, 0x8f1c3eu); return; }  /* 008f1c0d JE 0x8f1c3e */
    c->eip = 0x8f1c0du; recomp_jump(c, 0x8f1c0fu); return;
}
__attribute__((noinline)) void fn_008f1c0f(X86 *RECOMP_CTX c) {
    {   /* 008f1c0f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1c11u; recomp_jump(c, 0x8f1c2du); return; }  /* 008f1c11 JE 0x8f1c2d */
    c->eip = 0x8f1c11u; recomp_jump(c, 0x8f1c13u); return;
}
__attribute__((noinline)) void fn_008f1c13(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f1c13 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f1c16 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1c17 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1c1du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1c17u; recomp_jump(c, 0x8f1c1du); return;
}
__attribute__((noinline)) void fn_008f1c1d(X86 *RECOMP_CTX c) {
    {   /* 008f1c1d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f1c1fu; recomp_jump(c, 0x8f1c2du); return; }  /* 008f1c1f JNE 0x8f1c2d */
    c->eip = 0x8f1c1fu; recomp_jump(c, 0x8f1c21u); return;
}
__attribute__((noinline)) void fn_008f1c21(X86 *RECOMP_CTX c) {
    {   /* 008f1c21 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1c23u; recomp_jump(c, 0x8f1c2du); return; }  /* 008f1c23 JE 0x8f1c2d */
    c->eip = 0x8f1c23u; recomp_jump(c, 0x8f1c25u); return;
}
__attribute__((noinline)) void fn_008f1c25(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f1c25 MOV EDX,dword ptr [EDI] */
    {   /* 008f1c27 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f1c29 MOV ECX,EDI */
    {   /* 008f1c2b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1c2du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1c2bu; recomp_jump(c, 0x8f1c2du); return;
}
__attribute__((noinline)) void fn_008f1c2d(X86 *RECOMP_CTX c) {
    {   /* 008f1c2d TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 008f1c2f MOV dword ptr [EBX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x8f1c32u; recomp_jump(c, 0x8f1c3eu); return; }  /* 008f1c32 JE 0x8f1c3e */
    c->eip = 0x8f1c32u; recomp_jump(c, 0x8f1c34u); return;
}
__attribute__((noinline)) void fn_008f1c34(X86 *RECOMP_CTX c) {
    {   /* 008f1c34 ADD EBP,0x4 */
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
    {   /* 008f1c37 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1c38 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1c3eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1c38u; recomp_jump(c, 0x8f1c3eu); return;
}
__attribute__((noinline)) void fn_008f1c3e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008f1c3e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008f1c42 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1c43 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1c44 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1c49u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f1c44u; recomp_jump(c, 0x8f1c49u); return;
}
__attribute__((noinline)) void fn_008f1c49(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 008f1c49 MOV EBP,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 008f1c4d MOV ECX,dword ptr [EBP + 0x24] */
    c->r[6] = rd32((c->r[1] + 0x8u));  /* 008f1c50 MOV ESI,dword ptr [ECX + 0x8] */
    c->r[0] = rd32(0xb4f414u);  /* 008f1c53 MOV EAX,dword ptr [0xb4f414] */
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 008f1c58 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 008f1c5b ADD ESI,0x4 */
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
    {   /* 008f1c5e CMP EDI,EAX */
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
    c->r[3] = c->r[0];  /* 008f1c60 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8f1c62u; recomp_jump(c, 0x8f1c92u); return; }  /* 008f1c62 JE 0x8f1c92 */
    c->eip = 0x8f1c62u; recomp_jump(c, 0x8f1c64u); return;
}
__attribute__((noinline)) void fn_008f1c64(X86 *RECOMP_CTX c) {
    {   /* 008f1c64 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1c66u; recomp_jump(c, 0x8f1c82u); return; }  /* 008f1c66 JE 0x8f1c82 */
    c->eip = 0x8f1c66u; recomp_jump(c, 0x8f1c68u); return;
}
__attribute__((noinline)) void fn_008f1c68(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 008f1c68 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 008f1c6b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1c6c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1c72u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1c6cu; recomp_jump(c, 0x8f1c72u); return;
}
__attribute__((noinline)) void fn_008f1c72(X86 *RECOMP_CTX c) {
    {   /* 008f1c72 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f1c74u; recomp_jump(c, 0x8f1c82u); return; }  /* 008f1c74 JNE 0x8f1c82 */
    c->eip = 0x8f1c74u; recomp_jump(c, 0x8f1c76u); return;
}
__attribute__((noinline)) void fn_008f1c76(X86 *RECOMP_CTX c) {
    {   /* 008f1c76 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1c78u; recomp_jump(c, 0x8f1c82u); return; }  /* 008f1c78 JE 0x8f1c82 */
    c->eip = 0x8f1c78u; recomp_jump(c, 0x8f1c7au); return;
}
__attribute__((noinline)) void fn_008f1c7a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008f1c7a MOV EAX,dword ptr [EDI] */
    {   /* 008f1c7c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f1c7e MOV ECX,EDI */
    {   /* 008f1c80 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1c82u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1c80u; recomp_jump(c, 0x8f1c82u); return;
}
__attribute__((noinline)) void fn_008f1c82(X86 *RECOMP_CTX c) {
    {   /* 008f1c82 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 008f1c84 MOV dword ptr [ESI],EBX */
    if (c->eflags_zf) { c->eip = 0x8f1c86u; recomp_jump(c, 0x8f1c92u); return; }  /* 008f1c86 JE 0x8f1c92 */
    c->eip = 0x8f1c86u; recomp_jump(c, 0x8f1c88u); return;
}
__attribute__((noinline)) void fn_008f1c88(X86 *RECOMP_CTX c) {
    {   /* 008f1c88 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f1c8b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1c8c CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1c92u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1c8cu; recomp_jump(c, 0x8f1c92u); return;
}
__attribute__((noinline)) void fn_008f1c92(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 008f1c92 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[1] + 0xcu));  /* 008f1c95 MOV EDI,dword ptr [ECX + 0xc] */
    c->r[0] = rd32(0xb4f3c8u);  /* 008f1c98 MOV EAX,dword ptr [0xb4f3c8] */
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 008f1c9d MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 008f1ca0 CMP ESI,EAX */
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
    c->r[3] = c->r[0];  /* 008f1ca2 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8f1ca4u; recomp_jump(c, 0x8f1cd5u); return; }  /* 008f1ca4 JE 0x8f1cd5 */
    c->eip = 0x8f1ca4u; recomp_jump(c, 0x8f1ca6u); return;
}
__attribute__((noinline)) void fn_008f1ca6(X86 *RECOMP_CTX c) {
    {   /* 008f1ca6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1ca8u; recomp_jump(c, 0x8f1cc4u); return; }  /* 008f1ca8 JE 0x8f1cc4 */
    c->eip = 0x8f1ca8u; recomp_jump(c, 0x8f1caau); return;
}
__attribute__((noinline)) void fn_008f1caa(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 008f1caa LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 008f1cad PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1cae CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1cb4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1caeu; recomp_jump(c, 0x8f1cb4u); return;
}
__attribute__((noinline)) void fn_008f1cb4(X86 *RECOMP_CTX c) {
    {   /* 008f1cb4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f1cb6u; recomp_jump(c, 0x8f1cc4u); return; }  /* 008f1cb6 JNE 0x8f1cc4 */
    c->eip = 0x8f1cb6u; recomp_jump(c, 0x8f1cb8u); return;
}
__attribute__((noinline)) void fn_008f1cb8(X86 *RECOMP_CTX c) {
    {   /* 008f1cb8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1cbau; recomp_jump(c, 0x8f1cc4u); return; }  /* 008f1cba JE 0x8f1cc4 */
    c->eip = 0x8f1cbau; recomp_jump(c, 0x8f1cbcu); return;
}
__attribute__((noinline)) void fn_008f1cbc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 008f1cbc MOV EAX,dword ptr [ESI] */
    {   /* 008f1cbe PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f1cc0 MOV ECX,ESI */
    {   /* 008f1cc2 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1cc4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1cc2u; recomp_jump(c, 0x8f1cc4u); return;
}
__attribute__((noinline)) void fn_008f1cc4(X86 *RECOMP_CTX c) {
    {   /* 008f1cc4 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[3]));  /* 008f1cc6 MOV dword ptr [EDI + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x8f1cc9u; recomp_jump(c, 0x8f1cd5u); return; }  /* 008f1cc9 JE 0x8f1cd5 */
    c->eip = 0x8f1cc9u; recomp_jump(c, 0x8f1ccbu); return;
}
__attribute__((noinline)) void fn_008f1ccb(X86 *RECOMP_CTX c) {
    {   /* 008f1ccb ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f1cce PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1ccf CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1cd5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1ccfu; recomp_jump(c, 0x8f1cd5u); return;
}
__attribute__((noinline)) void fn_008f1cd5(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 008f1cd5 MOV ESI,dword ptr [ESP + 0x18] */
    {   /* 008f1cd9 CMP ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f1cdcu; recomp_jump(c, 0x8f1e01u); return; }  /* 008f1cdc JNE 0x8f1e01 */
    c->eip = 0x8f1cdcu; recomp_jump(c, 0x8f1ce2u); return;
}
__attribute__((noinline)) void fn_008f1ce2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1ce2 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1ce2u; recomp_jump(c, 0x8f1ce8u); return;
}
__attribute__((noinline)) void fn_008f1ce8(X86 *RECOMP_CTX c) {
    {   /* 008f1ce8 CMP ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1ceb FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f1cf1u; recomp_jump(c, 0x8f1e16u); return; }  /* 008f1cf1 JNE 0x8f1e16 */
    c->eip = 0x8f1cf1u; recomp_jump(c, 0x8f1cf7u); return;
}
__attribute__((noinline)) void fn_008f1cf7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1cf7 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1cf7u; recomp_jump(c, 0x8f1cfdu); return;
}
__attribute__((noinline)) void fn_008f1cfd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1cfd FLD float ptr [0xa60f94] */
    c->eip = 0x8f1cfdu; recomp_jump(c, 0x8f1d03u); return;
}
__attribute__((noinline)) void fn_008f1d03(X86 *RECOMP_CTX c) {
    {   /* 008f1d03 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008f1d07 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008f1d0b SUB ESP,0x10 */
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
    {   /* 008f1d0e FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008f1d12 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = c->r[4];  /* 008f1d16 MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 008f1d18 MOV dword ptr [ECX],EDX */
    {   /* 008f1d1a FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008f1d1e MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f1d22 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 008f1d25 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 008f1d29 MOV EAX,dword ptr [ESP + 0x38] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 008f1d2d MOV dword ptr [ECX + 0x8],EDX */
    {   /* 008f1d30 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 008f1d32 MOV dword ptr [ECX + 0xc],EAX */
    {   /* 008f1d35 CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1d3au);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f1d35u; recomp_jump(c, 0x8f1d3au); return;
}
__attribute__((noinline)) void fn_008f1d3a(X86 *RECOMP_CTX c) {
    {   /* 008f1d3a ADD ESP,0x14 */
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
    {   /* 008f1d3d CMP ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f1d40u; recomp_jump(c, 0x8f1e30u); return; }  /* 008f1d40 JNE 0x8f1e30 */
    c->eip = 0x8f1d40u; recomp_jump(c, 0x8f1d46u); return;
}
__attribute__((noinline)) void fn_008f1d46(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1d46 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1d46u; recomp_jump(c, 0x8f1d4cu); return;
}
__attribute__((noinline)) void fn_008f1d4c(X86 *RECOMP_CTX c) {
    {   /* 008f1d4c CMP ESI,0x6 */
        uint32_t a_ = c->r[6], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1d4f FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f1d55u; recomp_jump(c, 0x8f1e45u); return; }  /* 008f1d55 JNE 0x8f1e45 */
    c->eip = 0x8f1d55u; recomp_jump(c, 0x8f1d5bu); return;
}
__attribute__((noinline)) void fn_008f1d5b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1d5b FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1d5bu; recomp_jump(c, 0x8f1d61u); return;
}
__attribute__((noinline)) void fn_008f1d61(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1d61 FLD float ptr [0xa60f94] */
    c->eip = 0x8f1d61u; recomp_jump(c, 0x8f1d67u); return;
}
__attribute__((noinline)) void fn_008f1d67(X86 *RECOMP_CTX c) {
    {   /* 008f1d67 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008f1d6b MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008f1d6f SUB ESP,0x10 */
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
    {   /* 008f1d72 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008f1d76 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = c->r[4];  /* 008f1d7a MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 008f1d7c MOV dword ptr [ECX],EDX */
    {   /* 008f1d7e FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008f1d82 MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f1d86 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 008f1d89 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 008f1d8d MOV EAX,dword ptr [ESP + 0x38] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 008f1d91 MOV dword ptr [ECX + 0x8],EDX */
    {   /* 008f1d94 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 008f1d96 MOV dword ptr [ECX + 0xc],EAX */
    {   /* 008f1d99 CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1d9eu);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f1d99u; recomp_jump(c, 0x8f1d9eu); return;
}
__attribute__((noinline)) void fn_008f1d9e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x60u))) & 0xffu);  /* 008f1d9e MOV AL,byte ptr [ESP + 0x60] */
    {   /* 008f1da2 ADD ESP,0x14 */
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
    {   /* 008f1da5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1da7u; recomp_jump(c, 0x8f1decu); return; }  /* 008f1da7 JE 0x8f1dec */
    c->eip = 0x8f1da7u; recomp_jump(c, 0x8f1da9u); return;
}
__attribute__((noinline)) void fn_008f1da9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x60u));  /* 008f1da9 MOV ESI,dword ptr [EBP + 0x60] */
    {   /* 008f1dac INC ESI */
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[5]));  /* 008f1dad MOV dword ptr [ESP + 0x4c],EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[6]));  /* 008f1db1 MOV dword ptr [EBP + 0x60],ESI */
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 008f1db4 MOV ESI,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 008f1db8 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x4cu);  /* 008f1dbb LEA ECX,dword ptr [ESP + 0x4c] */
    {   /* 008f1dbf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1dc0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 008f1dc1 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x0u));  /* 008f1dc4 MOV dword ptr [ESP + 0x3c],0x0 */
    {   /* 008f1dcc CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1dd1u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f1dccu; recomp_jump(c, 0x8f1dd1u); return;
}
__attribute__((noinline)) void fn_008f1dd1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 008f1dd1 MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 008f1dd4 DEC EAX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 008f1dd5 MOV dword ptr [ESP + 0x34],0xffffffff */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[0]));  /* 008f1ddd MOV dword ptr [EBP + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f1de0u; recomp_jump(c, 0x8f1de9u); return; }  /* 008f1de0 JNE 0x8f1de9 */
    c->eip = 0x8f1de0u; recomp_jump(c, 0x8f1de2u); return;
}
__attribute__((noinline)) void fn_008f1de2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 008f1de2 MOV ECX,EBP */
    {   /* 008f1de4 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1de9u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f1de4u; recomp_jump(c, 0x8f1de9u); return;
}
__attribute__((noinline)) void fn_008f1de9(X86 *RECOMP_CTX c) {
    {   /* 008f1de9 INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x8f1de9u; recomp_jump(c, 0x8f1decu); return;
}
__attribute__((noinline)) void fn_008f1dec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 008f1dec MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 008f1df0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f1df1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f1df2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f1df3 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f1dfa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 008f1dfb ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 008f1dfe RET 0x14 */
}
__attribute__((noinline)) void fn_008f1e01(X86 *RECOMP_CTX c) {
    {   /* 008f1e01 CMP ESI,0x3 */
        uint32_t a_ = c->r[6], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1e04 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f1e0au; recomp_jump(c, 0x8f1ce8u); return; }  /* 008f1e0a JNE 0x8f1ce8 */
    c->eip = 0x8f1e0au; recomp_jump(c, 0x8f1e10u); return;
}
__attribute__((noinline)) void fn_008f1e10(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1e10 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1e10u; recomp_jump(c, 0x8f1e16u); return;
}
__attribute__((noinline)) void fn_008f1e16(X86 *RECOMP_CTX c) {
    {   /* 008f1e16 CMP ESI,0x1 */
        uint32_t a_ = c->r[6], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1e19 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f1e1fu; recomp_jump(c, 0x8f1cfdu); return; }  /* 008f1e1f JNE 0x8f1cfd */
    c->eip = 0x8f1e1fu; recomp_jump(c, 0x8f1e25u); return;
}
__attribute__((noinline)) void fn_008f1e25(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1e25 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1e2bu; recomp_jump(c, 0x8f1d03u); return;  /* 008f1e2b JMP 0x8f1d03 */
}
__attribute__((noinline)) void fn_008f1e30(X86 *RECOMP_CTX c) {
    {   /* 008f1e30 CMP ESI,0x7 */
        uint32_t a_ = c->r[6], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1e33 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f1e39u; recomp_jump(c, 0x8f1d4cu); return; }  /* 008f1e39 JNE 0x8f1d4c */
    c->eip = 0x8f1e39u; recomp_jump(c, 0x8f1e3fu); return;
}
__attribute__((noinline)) void fn_008f1e3f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1e3f FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1e3fu; recomp_jump(c, 0x8f1e45u); return;
}
__attribute__((noinline)) void fn_008f1e45(X86 *RECOMP_CTX c) {
    {   /* 008f1e45 CMP ESI,0x5 */
        uint32_t a_ = c->r[6], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f1e48 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f1e4eu; recomp_jump(c, 0x8f1d61u); return; }  /* 008f1e4e JNE 0x8f1d61 */
    c->eip = 0x8f1e4eu; recomp_jump(c, 0x8f1e54u); return;
}
__attribute__((noinline)) void fn_008f1e54(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f1e54 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f1e5au; recomp_jump(c, 0x8f1d67u); return;  /* 008f1e5a JMP 0x8f1d67 */
}
__attribute__((noinline)) void fn_008f1e60(X86 *RECOMP_CTX c) {
    {   /* 008f1e60 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1e62 PUSH 0x993768 */
        uint32_t v_ = 0x993768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f1e67 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f1e6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f1e6e MOV dword ptr FS:[0x0],ESP */
    {   /* 008f1e75 SUB ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    c->r[0] = rd32(0xb4f1a8u);  /* 008f1e78 MOV EAX,dword ptr [0xb4f1a8] */
    c->r[2] = rd32(0xacf828u);  /* 008f1e7d MOV EDX,dword ptr [0xacf828] */
    {   /* 008f1e83 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb5204cu);  /* 008f1e84 MOV EBX,dword ptr [0xb5204c] */
    {   /* 008f1e8a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1e8b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x44u));  /* 008f1e8c MOV ESI,dword ptr [ESP + 0x44] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 008f1e90 MOV dword ptr [ESP + 0x20],EDX */
    c->r[2] = rd32((c->r[6] + 0x2acu));  /* 008f1e94 MOV EDX,dword ptr [ESI + 0x2ac] */
    {   /* 008f1e9a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (uint32_t)(rd8((c->r[0] + 0x9u)));  /* 008f1e9b MOVZX EDI,byte ptr [EAX + 0x9] */
    c->r[2] = (uint32_t)(rd8((c->r[2] + c->r[7])));  /* 008f1e9f MOVZX EDX,byte ptr [EDX + EDI*0x1] */
    c->r[0] = rd32(0xacf824u);  /* 008f1ea3 MOV EAX,dword ptr [0xacf824] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 008f1ea8 MOV dword ptr [ESP + 0x10],ECX */
    c->r[1] = rd32(0xacf820u);  /* 008f1eac MOV ECX,dword ptr [0xacf820] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[2]));  /* 008f1eb2 MOV dword ptr [ESP + 0x48],EDX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 008f1eb6 MOV dword ptr [ESP + 0x1c],ECX */
    c->r[1] = rd32(0xacf82cu);  /* 008f1eba MOV ECX,dword ptr [0xacf82c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x48u)));  /* 008f1ec0 FILD dword ptr [ESP + 0x48] */
    {   /* 008f1ec4 SUB ESP,0x10 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3f800000u));  /* 008f1ec7 MOV dword ptr [ESP + 0x2c],0x3f800000 */
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 008f1ecf MOV EBP,dword ptr [ESP + 0x2c] */
    c->r[2] = c->r[4];  /* 008f1ed3 MOV EDX,ESP */
    {   /* 008f1ed5 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(c->r[2], (uint32_t)(c->r[5]));  /* 008f1ed9 MOV dword ptr [EDX],EBP */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 008f1edb MOV dword ptr [EDX + 0x4],EAX */
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008f1ede MOV EAX,dword ptr [ESP + 0x34] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 008f1ee2 MOV dword ptr [EDX + 0x8],EAX */
    {   /* 008f1ee5 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 008f1ee7 MOV dword ptr [ESP + 0x28],EBX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 008f1eeb MOV dword ptr [ESP + 0x2c],EDI */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 008f1eef MOV dword ptr [EDX + 0xc],ECX */
    {   /* 008f1ef2 CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1ef7u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f1ef2u; recomp_jump(c, 0x8f1ef7u); return;
}
__attribute__((noinline)) void fn_008f1ef7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 008f1ef7 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[3] = rd32(c->r[1]);  /* 008f1efa MOV EBX,dword ptr [ECX] */
    c->r[2] = rd32(c->r[6]);  /* 008f1efc MOV EDX,dword ptr [ESI] */
    {   /* 008f1efe ADD ESP,0x14 */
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
    {   /* 008f1f01 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f1f02 MOV ECX,ESI */
    {   /* 008f1f04 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f1f0au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1f04u; recomp_jump(c, 0x8f1f0au); return;
}
__attribute__((noinline)) void fn_008f1f0a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 008f1f0a MOV EDI,dword ptr [EBX + 0x4] */
    c->r[5] = c->r[0];  /* 008f1f0d MOV EBP,EAX */
    {   /* 008f1f0f CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x8f1f11u; recomp_jump(c, 0x8f1f42u); return; }  /* 008f1f11 JE 0x8f1f42 */
    c->eip = 0x8f1f11u; recomp_jump(c, 0x8f1f13u); return;
}
__attribute__((noinline)) void fn_008f1f13(X86 *RECOMP_CTX c) {
    {   /* 008f1f13 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1f15u; recomp_jump(c, 0x8f1f31u); return; }  /* 008f1f15 JE 0x8f1f31 */
    c->eip = 0x8f1f15u; recomp_jump(c, 0x8f1f17u); return;
}
__attribute__((noinline)) void fn_008f1f17(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f1f17 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f1f1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1f1b CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1f21u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1f1bu; recomp_jump(c, 0x8f1f21u); return;
}
__attribute__((noinline)) void fn_008f1f21(X86 *RECOMP_CTX c) {
    {   /* 008f1f21 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f1f23u; recomp_jump(c, 0x8f1f31u); return; }  /* 008f1f23 JNE 0x8f1f31 */
    c->eip = 0x8f1f23u; recomp_jump(c, 0x8f1f25u); return;
}
__attribute__((noinline)) void fn_008f1f25(X86 *RECOMP_CTX c) {
    {   /* 008f1f25 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1f27u; recomp_jump(c, 0x8f1f31u); return; }  /* 008f1f27 JE 0x8f1f31 */
    c->eip = 0x8f1f27u; recomp_jump(c, 0x8f1f29u); return;
}
__attribute__((noinline)) void fn_008f1f29(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f1f29 MOV EDX,dword ptr [EDI] */
    {   /* 008f1f2b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f1f2d MOV ECX,EDI */
    {   /* 008f1f2f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1f31u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1f2fu; recomp_jump(c, 0x8f1f31u); return;
}
__attribute__((noinline)) void fn_008f1f31(X86 *RECOMP_CTX c) {
    {   /* 008f1f31 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 008f1f33 MOV dword ptr [EBX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x8f1f36u; recomp_jump(c, 0x8f1f42u); return; }  /* 008f1f36 JE 0x8f1f42 */
    c->eip = 0x8f1f36u; recomp_jump(c, 0x8f1f38u); return;
}
__attribute__((noinline)) void fn_008f1f38(X86 *RECOMP_CTX c) {
    {   /* 008f1f38 ADD EBP,0x4 */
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
    {   /* 008f1f3b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1f3c CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1f42u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1f3cu; recomp_jump(c, 0x8f1f42u); return;
}
__attribute__((noinline)) void fn_008f1f42(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008f1f42 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008f1f46 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1f47 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f1f48 MOV ECX,EDI */
    {   /* 008f1f4a CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1f4fu);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f1f4au; recomp_jump(c, 0x8f1f4fu); return;
}
__attribute__((noinline)) void fn_008f1f4f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 008f1f4f MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 008f1f53 MOV ECX,dword ptr [EAX + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008f1f56 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[3] = rd32((c->r[1] + 0x4u));  /* 008f1f5a MOV EBX,dword ptr [ECX + 0x4] */
    {   /* 008f1f5d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1f5e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f1f5f MOV ECX,EDI */
    {   /* 008f1f61 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1f66u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x8f1f61u; recomp_jump(c, 0x8f1f66u); return;
}
__attribute__((noinline)) void fn_008f1f66(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 008f1f66 MOV EDI,dword ptr [EBX + 0x4] */
    c->r[5] = c->r[0];  /* 008f1f69 MOV EBP,EAX */
    {   /* 008f1f6b CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x8f1f6du; recomp_jump(c, 0x8f1f9eu); return; }  /* 008f1f6d JE 0x8f1f9e */
    c->eip = 0x8f1f6du; recomp_jump(c, 0x8f1f6fu); return;
}
__attribute__((noinline)) void fn_008f1f6f(X86 *RECOMP_CTX c) {
    {   /* 008f1f6f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1f71u; recomp_jump(c, 0x8f1f8du); return; }  /* 008f1f71 JE 0x8f1f8d */
    c->eip = 0x8f1f71u; recomp_jump(c, 0x8f1f73u); return;
}
__attribute__((noinline)) void fn_008f1f73(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f1f73 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f1f76 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1f77 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1f7du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1f77u; recomp_jump(c, 0x8f1f7du); return;
}
__attribute__((noinline)) void fn_008f1f7d(X86 *RECOMP_CTX c) {
    {   /* 008f1f7d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f1f7fu; recomp_jump(c, 0x8f1f8du); return; }  /* 008f1f7f JNE 0x8f1f8d */
    c->eip = 0x8f1f7fu; recomp_jump(c, 0x8f1f81u); return;
}
__attribute__((noinline)) void fn_008f1f81(X86 *RECOMP_CTX c) {
    {   /* 008f1f81 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1f83u; recomp_jump(c, 0x8f1f8du); return; }  /* 008f1f83 JE 0x8f1f8d */
    c->eip = 0x8f1f83u; recomp_jump(c, 0x8f1f85u); return;
}
__attribute__((noinline)) void fn_008f1f85(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f1f85 MOV EDX,dword ptr [EDI] */
    {   /* 008f1f87 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f1f89 MOV ECX,EDI */
    {   /* 008f1f8b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1f8du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1f8bu; recomp_jump(c, 0x8f1f8du); return;
}
__attribute__((noinline)) void fn_008f1f8d(X86 *RECOMP_CTX c) {
    {   /* 008f1f8d TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 008f1f8f MOV dword ptr [EBX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x8f1f92u; recomp_jump(c, 0x8f1f9eu); return; }  /* 008f1f92 JE 0x8f1f9e */
    c->eip = 0x8f1f92u; recomp_jump(c, 0x8f1f94u); return;
}
__attribute__((noinline)) void fn_008f1f94(X86 *RECOMP_CTX c) {
    {   /* 008f1f94 ADD EBP,0x4 */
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
    {   /* 008f1f97 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1f98 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1f9eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1f98u; recomp_jump(c, 0x8f1f9eu); return;
}
__attribute__((noinline)) void fn_008f1f9e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008f1f9e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008f1fa2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1fa3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1fa4 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f1fa9u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f1fa4u; recomp_jump(c, 0x8f1fa9u); return;
}
__attribute__((noinline)) void fn_008f1fa9(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 008f1fa9 MOV EBP,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 008f1fad MOV ECX,dword ptr [EBP + 0x24] */
    c->r[6] = rd32((c->r[1] + 0x8u));  /* 008f1fb0 MOV ESI,dword ptr [ECX + 0x8] */
    c->r[0] = rd32(0xb4f414u);  /* 008f1fb3 MOV EAX,dword ptr [0xb4f414] */
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 008f1fb8 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 008f1fbb ADD ESI,0x4 */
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
    {   /* 008f1fbe CMP EDI,EAX */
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
    c->r[3] = c->r[0];  /* 008f1fc0 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8f1fc2u; recomp_jump(c, 0x8f1ff2u); return; }  /* 008f1fc2 JE 0x8f1ff2 */
    c->eip = 0x8f1fc2u; recomp_jump(c, 0x8f1fc4u); return;
}
__attribute__((noinline)) void fn_008f1fc4(X86 *RECOMP_CTX c) {
    {   /* 008f1fc4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1fc6u; recomp_jump(c, 0x8f1fe2u); return; }  /* 008f1fc6 JE 0x8f1fe2 */
    c->eip = 0x8f1fc6u; recomp_jump(c, 0x8f1fc8u); return;
}
__attribute__((noinline)) void fn_008f1fc8(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 008f1fc8 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 008f1fcb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1fcc CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1fd2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1fccu; recomp_jump(c, 0x8f1fd2u); return;
}
__attribute__((noinline)) void fn_008f1fd2(X86 *RECOMP_CTX c) {
    {   /* 008f1fd2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f1fd4u; recomp_jump(c, 0x8f1fe2u); return; }  /* 008f1fd4 JNE 0x8f1fe2 */
    c->eip = 0x8f1fd4u; recomp_jump(c, 0x8f1fd6u); return;
}
__attribute__((noinline)) void fn_008f1fd6(X86 *RECOMP_CTX c) {
    {   /* 008f1fd6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f1fd8u; recomp_jump(c, 0x8f1fe2u); return; }  /* 008f1fd8 JE 0x8f1fe2 */
    c->eip = 0x8f1fd8u; recomp_jump(c, 0x8f1fdau); return;
}
__attribute__((noinline)) void fn_008f1fda(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008f1fda MOV EAX,dword ptr [EDI] */
    {   /* 008f1fdc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f1fde MOV ECX,EDI */
    {   /* 008f1fe0 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1fe2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1fe0u; recomp_jump(c, 0x8f1fe2u); return;
}
__attribute__((noinline)) void fn_008f1fe2(X86 *RECOMP_CTX c) {
    {   /* 008f1fe2 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 008f1fe4 MOV dword ptr [ESI],EBX */
    if (c->eflags_zf) { c->eip = 0x8f1fe6u; recomp_jump(c, 0x8f1ff2u); return; }  /* 008f1fe6 JE 0x8f1ff2 */
    c->eip = 0x8f1fe6u; recomp_jump(c, 0x8f1fe8u); return;
}
__attribute__((noinline)) void fn_008f1fe8(X86 *RECOMP_CTX c) {
    {   /* 008f1fe8 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f1feb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f1fec CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f1ff2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f1fecu; recomp_jump(c, 0x8f1ff2u); return;
}
__attribute__((noinline)) void fn_008f1ff2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 008f1ff2 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[1] + 0xcu));  /* 008f1ff5 MOV EDI,dword ptr [ECX + 0xc] */
    c->r[0] = rd32(0xb4f3c8u);  /* 008f1ff8 MOV EAX,dword ptr [0xb4f3c8] */
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 008f1ffd MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 008f2000 CMP ESI,EAX */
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
    c->r[3] = c->r[0];  /* 008f2002 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8f2004u; recomp_jump(c, 0x8f2035u); return; }  /* 008f2004 JE 0x8f2035 */
    c->eip = 0x8f2004u; recomp_jump(c, 0x8f2006u); return;
}
__attribute__((noinline)) void fn_008f2006(X86 *RECOMP_CTX c) {
    {   /* 008f2006 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2008u; recomp_jump(c, 0x8f2024u); return; }  /* 008f2008 JE 0x8f2024 */
    c->eip = 0x8f2008u; recomp_jump(c, 0x8f200au); return;
}
__attribute__((noinline)) void fn_008f200a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 008f200a LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 008f200d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f200e CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f2014u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f200eu; recomp_jump(c, 0x8f2014u); return;
}
__attribute__((noinline)) void fn_008f2014(X86 *RECOMP_CTX c) {
    {   /* 008f2014 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f2016u; recomp_jump(c, 0x8f2024u); return; }  /* 008f2016 JNE 0x8f2024 */
    c->eip = 0x8f2016u; recomp_jump(c, 0x8f2018u); return;
}
__attribute__((noinline)) void fn_008f2018(X86 *RECOMP_CTX c) {
    {   /* 008f2018 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f201au; recomp_jump(c, 0x8f2024u); return; }  /* 008f201a JE 0x8f2024 */
    c->eip = 0x8f201au; recomp_jump(c, 0x8f201cu); return;
}
__attribute__((noinline)) void fn_008f201c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 008f201c MOV EAX,dword ptr [ESI] */
    {   /* 008f201e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f2020 MOV ECX,ESI */
    {   /* 008f2022 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f2024u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2022u; recomp_jump(c, 0x8f2024u); return;
}
__attribute__((noinline)) void fn_008f2024(X86 *RECOMP_CTX c) {
    {   /* 008f2024 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[3]));  /* 008f2026 MOV dword ptr [EDI + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x8f2029u; recomp_jump(c, 0x8f2035u); return; }  /* 008f2029 JE 0x8f2035 */
    c->eip = 0x8f2029u; recomp_jump(c, 0x8f202bu); return;
}
__attribute__((noinline)) void fn_008f202b(X86 *RECOMP_CTX c) {
    {   /* 008f202b ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f202e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f202f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f2035u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f202fu; recomp_jump(c, 0x8f2035u); return;
}
__attribute__((noinline)) void fn_008f2035(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 008f2035 MOV ESI,dword ptr [ESP + 0x18] */
    {   /* 008f2039 CMP ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f203cu; recomp_jump(c, 0x8f2161u); return; }  /* 008f203c JNE 0x8f2161 */
    c->eip = 0x8f203cu; recomp_jump(c, 0x8f2042u); return;
}
__attribute__((noinline)) void fn_008f2042(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f2042 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f2042u; recomp_jump(c, 0x8f2048u); return;
}
__attribute__((noinline)) void fn_008f2048(X86 *RECOMP_CTX c) {
    {   /* 008f2048 CMP ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f204b FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f2051u; recomp_jump(c, 0x8f2176u); return; }  /* 008f2051 JNE 0x8f2176 */
    c->eip = 0x8f2051u; recomp_jump(c, 0x8f2057u); return;
}
__attribute__((noinline)) void fn_008f2057(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f2057 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f2057u; recomp_jump(c, 0x8f205du); return;
}
__attribute__((noinline)) void fn_008f205d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f205d FLD float ptr [0xa60f94] */
    c->eip = 0x8f205du; recomp_jump(c, 0x8f2063u); return;
}
__attribute__((noinline)) void fn_008f2063(X86 *RECOMP_CTX c) {
    {   /* 008f2063 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008f2067 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008f206b SUB ESP,0x10 */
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
    {   /* 008f206e FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008f2072 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = c->r[4];  /* 008f2076 MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 008f2078 MOV dword ptr [ECX],EDX */
    {   /* 008f207a FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008f207e MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f2082 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 008f2085 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 008f2089 MOV EAX,dword ptr [ESP + 0x38] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 008f208d MOV dword ptr [ECX + 0x8],EDX */
    {   /* 008f2090 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 008f2092 MOV dword ptr [ECX + 0xc],EAX */
    {   /* 008f2095 CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f209au);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f2095u; recomp_jump(c, 0x8f209au); return;
}
__attribute__((noinline)) void fn_008f209a(X86 *RECOMP_CTX c) {
    {   /* 008f209a ADD ESP,0x14 */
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
    {   /* 008f209d CMP ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f20a0u; recomp_jump(c, 0x8f2190u); return; }  /* 008f20a0 JNE 0x8f2190 */
    c->eip = 0x8f20a0u; recomp_jump(c, 0x8f20a6u); return;
}
__attribute__((noinline)) void fn_008f20a6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f20a6 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f20a6u; recomp_jump(c, 0x8f20acu); return;
}
__attribute__((noinline)) void fn_008f20ac(X86 *RECOMP_CTX c) {
    {   /* 008f20ac CMP ESI,0x6 */
        uint32_t a_ = c->r[6], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f20af FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f20b5u; recomp_jump(c, 0x8f21a5u); return; }  /* 008f20b5 JNE 0x8f21a5 */
    c->eip = 0x8f20b5u; recomp_jump(c, 0x8f20bbu); return;
}
__attribute__((noinline)) void fn_008f20bb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f20bb FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f20bbu; recomp_jump(c, 0x8f20c1u); return;
}
__attribute__((noinline)) void fn_008f20c1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f20c1 FLD float ptr [0xa60f94] */
    c->eip = 0x8f20c1u; recomp_jump(c, 0x8f20c7u); return;
}
__attribute__((noinline)) void fn_008f20c7(X86 *RECOMP_CTX c) {
    {   /* 008f20c7 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008f20cb MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 008f20cf SUB ESP,0x10 */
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
    {   /* 008f20d2 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008f20d6 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = c->r[4];  /* 008f20da MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 008f20dc MOV dword ptr [ECX],EDX */
    {   /* 008f20de FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008f20e2 MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f20e6 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 008f20e9 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 008f20ed MOV EAX,dword ptr [ESP + 0x38] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 008f20f1 MOV dword ptr [ECX + 0x8],EDX */
    {   /* 008f20f4 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 008f20f6 MOV dword ptr [ECX + 0xc],EAX */
    {   /* 008f20f9 CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f20feu);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f20f9u; recomp_jump(c, 0x8f20feu); return;
}
__attribute__((noinline)) void fn_008f20fe(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x60u))) & 0xffu);  /* 008f20fe MOV AL,byte ptr [ESP + 0x60] */
    {   /* 008f2102 ADD ESP,0x14 */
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
    {   /* 008f2105 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2107u; recomp_jump(c, 0x8f214cu); return; }  /* 008f2107 JE 0x8f214c */
    c->eip = 0x8f2107u; recomp_jump(c, 0x8f2109u); return;
}
__attribute__((noinline)) void fn_008f2109(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x60u));  /* 008f2109 MOV ESI,dword ptr [EBP + 0x60] */
    {   /* 008f210c INC ESI */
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[5]));  /* 008f210d MOV dword ptr [ESP + 0x4c],EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[6]));  /* 008f2111 MOV dword ptr [EBP + 0x60],ESI */
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 008f2114 MOV ESI,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 008f2118 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x4cu);  /* 008f211b LEA ECX,dword ptr [ESP + 0x4c] */
    {   /* 008f211f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2120 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 008f2121 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x0u));  /* 008f2124 MOV dword ptr [ESP + 0x3c],0x0 */
    {   /* 008f212c CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2131u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f212cu; recomp_jump(c, 0x8f2131u); return;
}
__attribute__((noinline)) void fn_008f2131(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 008f2131 MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 008f2134 DEC EAX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 008f2135 MOV dword ptr [ESP + 0x34],0xffffffff */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[0]));  /* 008f213d MOV dword ptr [EBP + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f2140u; recomp_jump(c, 0x8f2149u); return; }  /* 008f2140 JNE 0x8f2149 */
    c->eip = 0x8f2140u; recomp_jump(c, 0x8f2142u); return;
}
__attribute__((noinline)) void fn_008f2142(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 008f2142 MOV ECX,EBP */
    {   /* 008f2144 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2149u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f2144u; recomp_jump(c, 0x8f2149u); return;
}
__attribute__((noinline)) void fn_008f2149(X86 *RECOMP_CTX c) {
    {   /* 008f2149 INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x8f2149u; recomp_jump(c, 0x8f214cu); return;
}
__attribute__((noinline)) void fn_008f214c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 008f214c MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 008f2150 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f2151 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f2152 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f2153 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f215a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 008f215b ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 008f215e RET 0x14 */
}
__attribute__((noinline)) void fn_008f2161(X86 *RECOMP_CTX c) {
    {   /* 008f2161 CMP ESI,0x3 */
        uint32_t a_ = c->r[6], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f2164 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f216au; recomp_jump(c, 0x8f2048u); return; }  /* 008f216a JNE 0x8f2048 */
    c->eip = 0x8f216au; recomp_jump(c, 0x8f2170u); return;
}
__attribute__((noinline)) void fn_008f2170(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f2170 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f2170u; recomp_jump(c, 0x8f2176u); return;
}
__attribute__((noinline)) void fn_008f2176(X86 *RECOMP_CTX c) {
    {   /* 008f2176 CMP ESI,0x1 */
        uint32_t a_ = c->r[6], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f2179 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f217fu; recomp_jump(c, 0x8f205du); return; }  /* 008f217f JNE 0x8f205d */
    c->eip = 0x8f217fu; recomp_jump(c, 0x8f2185u); return;
}
__attribute__((noinline)) void fn_008f2185(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f2185 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f218bu; recomp_jump(c, 0x8f2063u); return;  /* 008f218b JMP 0x8f2063 */
}
__attribute__((noinline)) void fn_008f2190(X86 *RECOMP_CTX c) {
    {   /* 008f2190 CMP ESI,0x7 */
        uint32_t a_ = c->r[6], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f2193 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f2199u; recomp_jump(c, 0x8f20acu); return; }  /* 008f2199 JNE 0x8f20ac */
    c->eip = 0x8f2199u; recomp_jump(c, 0x8f219fu); return;
}
__attribute__((noinline)) void fn_008f219f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f219f FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f219fu; recomp_jump(c, 0x8f21a5u); return;
}
__attribute__((noinline)) void fn_008f21a5(X86 *RECOMP_CTX c) {
    {   /* 008f21a5 CMP ESI,0x5 */
        uint32_t a_ = c->r[6], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f21a8 FLD float ptr [0xa60f94] */
    if (!c->eflags_zf) { c->eip = 0x8f21aeu; recomp_jump(c, 0x8f20c1u); return; }  /* 008f21ae JNE 0x8f20c1 */
    c->eip = 0x8f21aeu; recomp_jump(c, 0x8f21b4u); return;
}
__attribute__((noinline)) void fn_008f21b4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008f21b4 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8f21bau; recomp_jump(c, 0x8f20c7u); return;  /* 008f21ba JMP 0x8f20c7 */
}
__attribute__((noinline)) void fn_008f21c0(X86 *RECOMP_CTX c) {
    {   /* 008f21c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f21c2 PUSH 0x993788 */
        uint32_t v_ = 0x993788u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f21c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f21cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f21ce MOV dword ptr FS:[0x0],ESP */
    {   /* 008f21d5 SUB ESP,0x8 */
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
    fpush(c, (double)rdf32(0xb513c4u));  /* 008f21d8 FLD float ptr [0xb513c4] */
    {   /* 008f21de PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f21df FCOMP double ptr [0x9fb158] */
        fcom(c, ST(c, 0), rdf64(0x9fb158u));
        fdrop(c);
    }
    {   /* 008f21e5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(0x9eb07cu);  /* 008f21e6 MOV EBP,dword ptr [0x9eb07c] */
    {   /* 008f21ec PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb51a90u);  /* 008f21ed MOV ESI,dword ptr [0xb51a90] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008f21f3 FNSTSW AX */
    {   /* 008f21f5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 008f21f6 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 008f21f9 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 008f21fc MOV dword ptr [ESP + 0x10],ECX */
    if (!c->eflags_zf) { c->eip = 0x8f2200u; recomp_jump(c, 0x8f223fu); return; }  /* 008f2200 JNE 0x8f223f */
    c->eip = 0x8f2200u; recomp_jump(c, 0x8f2202u); return;
}
__attribute__((noinline)) void fn_008f2202(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb5196cu);  /* 008f2202 MOV EAX,dword ptr [0xb5196c] */
    {   /* 008f2207 CMP EDI,EAX */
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
    c->r[3] = c->r[0];  /* 008f2209 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8f220bu; recomp_jump(c, 0x8f2238u); return; }  /* 008f220b JE 0x8f2238 */
    c->eip = 0x8f220bu; recomp_jump(c, 0x8f220du); return;
}
__attribute__((noinline)) void fn_008f220d(X86 *RECOMP_CTX c) {
    {   /* 008f220d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f220fu; recomp_jump(c, 0x8f2227u); return; }  /* 008f220f JE 0x8f2227 */
    c->eip = 0x8f220fu; recomp_jump(c, 0x8f2211u); return;
}
__attribute__((noinline)) void fn_008f2211(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f2211 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f2214 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2215 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x8f2217u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2215u; recomp_jump(c, 0x8f2217u); return;
}
__attribute__((noinline)) void fn_008f2217(X86 *RECOMP_CTX c) {
    {   /* 008f2217 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f2219u; recomp_jump(c, 0x8f2227u); return; }  /* 008f2219 JNE 0x8f2227 */
    c->eip = 0x8f2219u; recomp_jump(c, 0x8f221bu); return;
}
__attribute__((noinline)) void fn_008f221b(X86 *RECOMP_CTX c) {
    {   /* 008f221b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f221du; recomp_jump(c, 0x8f2227u); return; }  /* 008f221d JE 0x8f2227 */
    c->eip = 0x8f221du; recomp_jump(c, 0x8f221fu); return;
}
__attribute__((noinline)) void fn_008f221f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f221f MOV EDX,dword ptr [EDI] */
    {   /* 008f2221 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f2223 MOV ECX,EDI */
    {   /* 008f2225 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f2227u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2225u; recomp_jump(c, 0x8f2227u); return;
}
__attribute__((noinline)) void fn_008f2227(X86 *RECOMP_CTX c) {
    {   /* 008f2227 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 008f2229 MOV dword ptr [ESI + 0x44],EBX */
    if (c->eflags_zf) { c->eip = 0x8f222cu; recomp_jump(c, 0x8f2238u); return; }  /* 008f222c JE 0x8f2238 */
    c->eip = 0x8f222cu; recomp_jump(c, 0x8f222eu); return;
}
__attribute__((noinline)) void fn_008f222e(X86 *RECOMP_CTX c) {
    {   /* 008f222e ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f2231 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2232 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f2238u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2232u; recomp_jump(c, 0x8f2238u); return;
}
__attribute__((noinline)) void fn_008f2238(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb516e4u);  /* 008f2238 MOV EAX,dword ptr [0xb516e4] */
    c->eip = 0x8f223du; recomp_jump(c, 0x8f227au); return;  /* 008f223d JMP 0x8f227a */
}
__attribute__((noinline)) void fn_008f223f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb5195cu);  /* 008f223f MOV EAX,dword ptr [0xb5195c] */
    {   /* 008f2244 CMP EDI,EAX */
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
    c->r[3] = c->r[0];  /* 008f2246 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8f2248u; recomp_jump(c, 0x8f2275u); return; }  /* 008f2248 JE 0x8f2275 */
    c->eip = 0x8f2248u; recomp_jump(c, 0x8f224au); return;
}
__attribute__((noinline)) void fn_008f224a(X86 *RECOMP_CTX c) {
    {   /* 008f224a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f224cu; recomp_jump(c, 0x8f2264u); return; }  /* 008f224c JE 0x8f2264 */
    c->eip = 0x8f224cu; recomp_jump(c, 0x8f224eu); return;
}
__attribute__((noinline)) void fn_008f224e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f224e LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f2251 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2252 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x8f2254u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2252u; recomp_jump(c, 0x8f2254u); return;
}
__attribute__((noinline)) void fn_008f2254(X86 *RECOMP_CTX c) {
    {   /* 008f2254 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f2256u; recomp_jump(c, 0x8f2264u); return; }  /* 008f2256 JNE 0x8f2264 */
    c->eip = 0x8f2256u; recomp_jump(c, 0x8f2258u); return;
}
__attribute__((noinline)) void fn_008f2258(X86 *RECOMP_CTX c) {
    {   /* 008f2258 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f225au; recomp_jump(c, 0x8f2264u); return; }  /* 008f225a JE 0x8f2264 */
    c->eip = 0x8f225au; recomp_jump(c, 0x8f225cu); return;
}
__attribute__((noinline)) void fn_008f225c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f225c MOV EDX,dword ptr [EDI] */
    {   /* 008f225e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f2260 MOV ECX,EDI */
    {   /* 008f2262 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f2264u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2262u; recomp_jump(c, 0x8f2264u); return;
}
__attribute__((noinline)) void fn_008f2264(X86 *RECOMP_CTX c) {
    {   /* 008f2264 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 008f2266 MOV dword ptr [ESI + 0x44],EBX */
    if (c->eflags_zf) { c->eip = 0x8f2269u; recomp_jump(c, 0x8f2275u); return; }  /* 008f2269 JE 0x8f2275 */
    c->eip = 0x8f2269u; recomp_jump(c, 0x8f226bu); return;
}
__attribute__((noinline)) void fn_008f226b(X86 *RECOMP_CTX c) {
    {   /* 008f226b ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f226e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f226f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f2275u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f226fu; recomp_jump(c, 0x8f2275u); return;
}
__attribute__((noinline)) void fn_008f2275(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb516d4u);  /* 008f2275 MOV EAX,dword ptr [0xb516d4] */
    c->eip = 0x8f2275u; recomp_jump(c, 0x8f227au); return;
}
__attribute__((noinline)) void fn_008f227a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 008f227a MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 008f227d CMP EDI,EAX */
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
    c->r[3] = c->r[0];  /* 008f227f MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x8f2281u; recomp_jump(c, 0x8f22aeu); return; }  /* 008f2281 JE 0x8f22ae */
    c->eip = 0x8f2281u; recomp_jump(c, 0x8f2283u); return;
}
__attribute__((noinline)) void fn_008f2283(X86 *RECOMP_CTX c) {
    {   /* 008f2283 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2285u; recomp_jump(c, 0x8f229du); return; }  /* 008f2285 JE 0x8f229d */
    c->eip = 0x8f2285u; recomp_jump(c, 0x8f2287u); return;
}
__attribute__((noinline)) void fn_008f2287(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008f2287 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008f228a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f228b CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x8f228du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f228bu; recomp_jump(c, 0x8f228du); return;
}
__attribute__((noinline)) void fn_008f228d(X86 *RECOMP_CTX c) {
    {   /* 008f228d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f228fu; recomp_jump(c, 0x8f229du); return; }  /* 008f228f JNE 0x8f229d */
    c->eip = 0x8f228fu; recomp_jump(c, 0x8f2291u); return;
}
__attribute__((noinline)) void fn_008f2291(X86 *RECOMP_CTX c) {
    {   /* 008f2291 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2293u; recomp_jump(c, 0x8f229du); return; }  /* 008f2293 JE 0x8f229d */
    c->eip = 0x8f2293u; recomp_jump(c, 0x8f2295u); return;
}
__attribute__((noinline)) void fn_008f2295(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008f2295 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 008f2297 MOV ECX,EDI */
    {   /* 008f2299 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f229b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f229du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f229bu; recomp_jump(c, 0x8f229du); return;
}
__attribute__((noinline)) void fn_008f229d(X86 *RECOMP_CTX c) {
    {   /* 008f229d TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[3]));  /* 008f229f MOV dword ptr [ESI + 0x58],EBX */
    if (c->eflags_zf) { c->eip = 0x8f22a2u; recomp_jump(c, 0x8f22aeu); return; }  /* 008f22a2 JE 0x8f22ae */
    c->eip = 0x8f22a2u; recomp_jump(c, 0x8f22a4u); return;
}
__attribute__((noinline)) void fn_008f22a4(X86 *RECOMP_CTX c) {
    {   /* 008f22a4 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 008f22a7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f22a8 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f22aeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f22a8u; recomp_jump(c, 0x8f22aeu); return;
}
__attribute__((noinline)) void fn_008f22ae(X86 *RECOMP_CTX c) {
    {   /* 008f22ae TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008f22b0 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x8f22b4u; recomp_jump(c, 0x8f22b9u); return; }  /* 008f22b4 JE 0x8f22b9 */
    c->eip = 0x8f22b4u; recomp_jump(c, 0x8f22b6u); return;
}
__attribute__((noinline)) void fn_008f22b6(X86 *RECOMP_CTX c) {
    {   /* 008f22b6 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    c->eip = 0x8f22b6u; recomp_jump(c, 0x8f22b9u); return;
}
__attribute__((noinline)) void fn_008f22b9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 008f22b9 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 008f22bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 008f22be MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0x38u));  /* 008f22c2 MOV ECX,dword ptr [EAX + 0x38] */
    {   /* 008f22c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x40u);  /* 008f22c6 LEA ECX,dword ptr [EAX + 0x40] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 008f22c9 MOV dword ptr [ESP + 0x28],0x0 */
    {   /* 008f22d1 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f22d6u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f22d1u; recomp_jump(c, 0x8f22d6u); return;
}
__attribute__((noinline)) void fn_008f22d6(X86 *RECOMP_CTX c) {
    {   /* 008f22d6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 008f22d8 MOV dword ptr [ESP + 0x20],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x8f22e0u; recomp_jump(c, 0x8f22eeu); return; }  /* 008f22e0 JE 0x8f22ee */
    c->eip = 0x8f22e0u; recomp_jump(c, 0x8f22e2u); return;
}
__attribute__((noinline)) void fn_008f22e2(X86 *RECOMP_CTX c) {
    {   /* 008f22e2 DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8f22e5u; recomp_jump(c, 0x8f22eeu); return; }  /* 008f22e5 JNE 0x8f22ee */
    c->eip = 0x8f22e5u; recomp_jump(c, 0x8f22e7u); return;
}
__attribute__((noinline)) void fn_008f22e7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008f22e7 MOV ECX,ESI */
    {   /* 008f22e9 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f22eeu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f22e9u; recomp_jump(c, 0x8f22eeu); return;
}
__attribute__((noinline)) void fn_008f22ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008f22ee MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[0] + 0x38u));  /* 008f22f2 MOV ECX,dword ptr [EAX + 0x38] */
    {   /* 008f22f5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f22f6 INC ECX */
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
    {   /* 008f22f7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[0] + 0x38u), (uint32_t)(c->r[1]));  /* 008f22f8 MOV dword ptr [EAX + 0x38],ECX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008f22fb MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008f22ff POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008f2300 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f2301 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f2308 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f230b RET 0x10 */
}
__attribute__((noinline)) void fn_008f2310(X86 *RECOMP_CTX c) {
    {   /* 008f2310 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2312 PUSH 0x993728 */
        uint32_t v_ = 0x993728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f2317 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f231d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f231e MOV dword ptr FS:[0x0],ESP */
    {   /* 008f2325 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2326 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2327 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2328 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb51a94u);  /* 008f2329 MOV ESI,dword ptr [0xb51a94] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 008f232f MOV EAX,dword ptr [ESI + 0x24] */
    c->r[5] = rd32(c->r[0]);  /* 008f2332 MOV EBP,dword ptr [EAX] */
    {   /* 008f2334 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 008f2335 MOV EDI,ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008f2337 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = rd32(c->r[1]);  /* 008f233b MOV EDX,dword ptr [ECX] */
    {   /* 008f233d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f233f CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f2345u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f233fu; recomp_jump(c, 0x8f2345u); return;
}
__attribute__((noinline)) void fn_008f2345(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x4u));  /* 008f2345 MOV EBX,dword ptr [EBP + 0x4] */
    {   /* 008f2348 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008f234a MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x8f234eu; recomp_jump(c, 0x8f2383u); return; }  /* 008f234e JE 0x8f2383 */
    c->eip = 0x8f234eu; recomp_jump(c, 0x8f2350u); return;
}
__attribute__((noinline)) void fn_008f2350(X86 *RECOMP_CTX c) {
    {   /* 008f2350 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2352u; recomp_jump(c, 0x8f2372u); return; }  /* 008f2352 JE 0x8f2372 */
    c->eip = 0x8f2352u; recomp_jump(c, 0x8f2354u); return;
}
__attribute__((noinline)) void fn_008f2354(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 008f2354 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 008f2357 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2358 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f235eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2358u; recomp_jump(c, 0x8f235eu); return;
}
__attribute__((noinline)) void fn_008f235e(X86 *RECOMP_CTX c) {
    {   /* 008f235e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f2360u; recomp_jump(c, 0x8f236eu); return; }  /* 008f2360 JNE 0x8f236e */
    c->eip = 0x8f2360u; recomp_jump(c, 0x8f2362u); return;
}
__attribute__((noinline)) void fn_008f2362(X86 *RECOMP_CTX c) {
    {   /* 008f2362 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2364u; recomp_jump(c, 0x8f236eu); return; }  /* 008f2364 JE 0x8f236e */
    c->eip = 0x8f2364u; recomp_jump(c, 0x8f2366u); return;
}
__attribute__((noinline)) void fn_008f2366(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 008f2366 MOV EDX,dword ptr [EBX] */
    {   /* 008f2368 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f236a MOV ECX,EBX */
    {   /* 008f236c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f236eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f236cu; recomp_jump(c, 0x8f236eu); return;
}
__attribute__((noinline)) void fn_008f236e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008f236e MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x8f236eu; recomp_jump(c, 0x8f2372u); return;
}
__attribute__((noinline)) void fn_008f2372(X86 *RECOMP_CTX c) {
    {   /* 008f2372 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 008f2374 MOV dword ptr [EBP + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f2377u; recomp_jump(c, 0x8f2383u); return; }  /* 008f2377 JE 0x8f2383 */
    c->eip = 0x8f2377u; recomp_jump(c, 0x8f2379u); return;
}
__attribute__((noinline)) void fn_008f2379(X86 *RECOMP_CTX c) {
    {   /* 008f2379 ADD EAX,0x4 */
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
    {   /* 008f237c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f237d CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f2383u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f237du; recomp_jump(c, 0x8f2383u); return;
}
__attribute__((noinline)) void fn_008f2383(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008f2383 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 008f2387 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2388 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f2389 MOV ECX,EDI */
    {   /* 008f238b CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2390u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f238bu; recomp_jump(c, 0x8f2390u); return;
}
__attribute__((noinline)) void fn_008f2390(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x60u));  /* 008f2390 MOV EBX,dword ptr [ESI + 0x60] */
    {   /* 008f2393 INC EBX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 008f2394 MOV dword ptr [ESP + 0x30],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 008f2398 MOV dword ptr [ESI + 0x60],EBX */
    c->r[2] = rd32((c->r[7] + 0x38u));  /* 008f239b MOV EDX,dword ptr [EDI + 0x38] */
    c->r[1] = (c->r[4] + 0x30u);  /* 008f239e LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 008f23a2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f23a3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 008f23a4 LEA ECX,dword ptr [EDI + 0x40] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 008f23a7 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 008f23af CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f23b4u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f23afu; recomp_jump(c, 0x8f23b4u); return;
}
__attribute__((noinline)) void fn_008f23b4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008f23b4 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008f23b7 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 008f23b8 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008f23c0 MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f23c3u; recomp_jump(c, 0x8f23ccu); return; }  /* 008f23c3 JNE 0x8f23cc */
    c->eip = 0x8f23c3u; recomp_jump(c, 0x8f23c5u); return;
}
__attribute__((noinline)) void fn_008f23c5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008f23c5 MOV ECX,ESI */
    {   /* 008f23c7 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f23ccu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f23c7u; recomp_jump(c, 0x8f23ccu); return;
}
__attribute__((noinline)) void fn_008f23cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 008f23cc MOV EAX,dword ptr [EDI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008f23cf MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008f23d3 INC EAX */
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
    wr32((c->r[7] + 0x38u), (uint32_t)(c->r[0]));  /* 008f23d4 MOV dword ptr [EDI + 0x38],EAX */
    {   /* 008f23d7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f23d8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f23d9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008f23da POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f23db MOV dword ptr FS:[0x0],ECX */
    {   /* 008f23e2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f23e5 RET 0x10 */
}
__attribute__((noinline)) void fn_008f23f0(X86 *RECOMP_CTX c) {
    {   /* 008f23f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f23f2 PUSH 0x993788 */
        uint32_t v_ = 0x993788u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f23f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f23fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f23fe MOV dword ptr FS:[0x0],ESP */
    {   /* 008f2405 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2406 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2407 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb51a98u);  /* 008f2408 MOV EDI,dword ptr [0xb51a98] */
    {   /* 008f240e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 008f2410 MOV ESI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 008f2412 MOV dword ptr [ESP + 0x8],EDI */
    if (c->eflags_zf) { c->eip = 0x8f2416u; recomp_jump(c, 0x8f241bu); return; }  /* 008f2416 JE 0x8f241b */
    c->eip = 0x8f2416u; recomp_jump(c, 0x8f2418u); return;
}
__attribute__((noinline)) void fn_008f2418(X86 *RECOMP_CTX c) {
    {   /* 008f2418 INC dword ptr [EDI + 0x60] */
        uint32_t ad_ = (c->r[7] + 0x60u);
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
    c->eip = 0x8f2418u; recomp_jump(c, 0x8f241bu); return;
}
__attribute__((noinline)) void fn_008f241b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 008f241b MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x8u);  /* 008f241e LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 008f2422 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2423 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 008f2424 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 008f2427 MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 008f242f CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2434u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f242fu; recomp_jump(c, 0x8f2434u); return;
}
__attribute__((noinline)) void fn_008f2434(X86 *RECOMP_CTX c) {
    {   /* 008f2434 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 008f2436 MOV dword ptr [ESP + 0x14],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x8f243eu; recomp_jump(c, 0x8f244cu); return; }  /* 008f243e JE 0x8f244c */
    c->eip = 0x8f243eu; recomp_jump(c, 0x8f2440u); return;
}
__attribute__((noinline)) void fn_008f2440(X86 *RECOMP_CTX c) {
    {   /* 008f2440 DEC dword ptr [EDI + 0x60] */
        uint32_t ad_ = (c->r[7] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8f2443u; recomp_jump(c, 0x8f244cu); return; }  /* 008f2443 JNE 0x8f244c */
    c->eip = 0x8f2443u; recomp_jump(c, 0x8f2445u); return;
}
__attribute__((noinline)) void fn_008f2445(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 008f2445 MOV ECX,EDI */
    {   /* 008f2447 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f244cu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f2447u; recomp_jump(c, 0x8f244cu); return;
}
__attribute__((noinline)) void fn_008f244c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 008f244c MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 008f244f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 008f2453 INC EAX */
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
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 008f2454 MOV dword ptr [ESI + 0x38],EAX */
    {   /* 008f2457 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f2458 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f2459 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f2460 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f2463 RET 0x10 */
}
__attribute__((noinline)) void fn_008f2470(X86 *RECOMP_CTX c) {
    {   /* 008f2470 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2472 PUSH 0x993728 */
        uint32_t v_ = 0x993728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f2477 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f247d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f247e MOV dword ptr FS:[0x0],ESP */
    {   /* 008f2485 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2486 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2487 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2488 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb51a9cu);  /* 008f2489 MOV ESI,dword ptr [0xb51a9c] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 008f248f MOV EAX,dword ptr [ESI + 0x24] */
    c->r[5] = rd32(c->r[0]);  /* 008f2492 MOV EBP,dword ptr [EAX] */
    {   /* 008f2494 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 008f2495 MOV EDI,ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008f2497 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = rd32(c->r[1]);  /* 008f249b MOV EDX,dword ptr [ECX] */
    {   /* 008f249d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f249f CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f24a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f249fu; recomp_jump(c, 0x8f24a5u); return;
}
__attribute__((noinline)) void fn_008f24a5(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x4u));  /* 008f24a5 MOV EBX,dword ptr [EBP + 0x4] */
    {   /* 008f24a8 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008f24aa MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x8f24aeu; recomp_jump(c, 0x8f24e3u); return; }  /* 008f24ae JE 0x8f24e3 */
    c->eip = 0x8f24aeu; recomp_jump(c, 0x8f24b0u); return;
}
__attribute__((noinline)) void fn_008f24b0(X86 *RECOMP_CTX c) {
    {   /* 008f24b0 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f24b2u; recomp_jump(c, 0x8f24d2u); return; }  /* 008f24b2 JE 0x8f24d2 */
    c->eip = 0x8f24b2u; recomp_jump(c, 0x8f24b4u); return;
}
__attribute__((noinline)) void fn_008f24b4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 008f24b4 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 008f24b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f24b8 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f24beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f24b8u; recomp_jump(c, 0x8f24beu); return;
}
__attribute__((noinline)) void fn_008f24be(X86 *RECOMP_CTX c) {
    {   /* 008f24be TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f24c0u; recomp_jump(c, 0x8f24ceu); return; }  /* 008f24c0 JNE 0x8f24ce */
    c->eip = 0x8f24c0u; recomp_jump(c, 0x8f24c2u); return;
}
__attribute__((noinline)) void fn_008f24c2(X86 *RECOMP_CTX c) {
    {   /* 008f24c2 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f24c4u; recomp_jump(c, 0x8f24ceu); return; }  /* 008f24c4 JE 0x8f24ce */
    c->eip = 0x8f24c4u; recomp_jump(c, 0x8f24c6u); return;
}
__attribute__((noinline)) void fn_008f24c6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 008f24c6 MOV EDX,dword ptr [EBX] */
    {   /* 008f24c8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f24ca MOV ECX,EBX */
    {   /* 008f24cc CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f24ceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f24ccu; recomp_jump(c, 0x8f24ceu); return;
}
__attribute__((noinline)) void fn_008f24ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008f24ce MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x8f24ceu; recomp_jump(c, 0x8f24d2u); return;
}
__attribute__((noinline)) void fn_008f24d2(X86 *RECOMP_CTX c) {
    {   /* 008f24d2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 008f24d4 MOV dword ptr [EBP + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f24d7u; recomp_jump(c, 0x8f24e3u); return; }  /* 008f24d7 JE 0x8f24e3 */
    c->eip = 0x8f24d7u; recomp_jump(c, 0x8f24d9u); return;
}
__attribute__((noinline)) void fn_008f24d9(X86 *RECOMP_CTX c) {
    {   /* 008f24d9 ADD EAX,0x4 */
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
    {   /* 008f24dc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f24dd CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f24e3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f24ddu; recomp_jump(c, 0x8f24e3u); return;
}
__attribute__((noinline)) void fn_008f24e3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008f24e3 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 008f24e7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f24e8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f24e9 MOV ECX,EDI */
    {   /* 008f24eb CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f24f0u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f24ebu; recomp_jump(c, 0x8f24f0u); return;
}
__attribute__((noinline)) void fn_008f24f0(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x60u));  /* 008f24f0 MOV EBX,dword ptr [ESI + 0x60] */
    {   /* 008f24f3 INC EBX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 008f24f4 MOV dword ptr [ESP + 0x30],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 008f24f8 MOV dword ptr [ESI + 0x60],EBX */
    c->r[2] = rd32((c->r[7] + 0x38u));  /* 008f24fb MOV EDX,dword ptr [EDI + 0x38] */
    c->r[1] = (c->r[4] + 0x30u);  /* 008f24fe LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 008f2502 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2503 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 008f2504 LEA ECX,dword ptr [EDI + 0x40] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 008f2507 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 008f250f CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2514u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f250fu; recomp_jump(c, 0x8f2514u); return;
}
__attribute__((noinline)) void fn_008f2514(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008f2514 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008f2517 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 008f2518 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008f2520 MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f2523u; recomp_jump(c, 0x8f252cu); return; }  /* 008f2523 JNE 0x8f252c */
    c->eip = 0x8f2523u; recomp_jump(c, 0x8f2525u); return;
}
__attribute__((noinline)) void fn_008f2525(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008f2525 MOV ECX,ESI */
    {   /* 008f2527 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f252cu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f2527u; recomp_jump(c, 0x8f252cu); return;
}
__attribute__((noinline)) void fn_008f252c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 008f252c MOV EAX,dword ptr [EDI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008f252f MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008f2533 INC EAX */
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
    wr32((c->r[7] + 0x38u), (uint32_t)(c->r[0]));  /* 008f2534 MOV dword ptr [EDI + 0x38],EAX */
    {   /* 008f2537 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f2538 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f2539 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008f253a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f253b MOV dword ptr FS:[0x0],ECX */
    {   /* 008f2542 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f2545 RET 0x10 */
}
__attribute__((noinline)) void fn_008f2550(X86 *RECOMP_CTX c) {
    {   /* 008f2550 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2552 PUSH 0x993728 */
        uint32_t v_ = 0x993728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f2557 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f255d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f255e MOV dword ptr FS:[0x0],ESP */
    {   /* 008f2565 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2566 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2567 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2568 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb51ff8u);  /* 008f2569 MOV ESI,dword ptr [0xb51ff8] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 008f256f MOV EAX,dword ptr [ESI + 0x24] */
    c->r[5] = rd32(c->r[0]);  /* 008f2572 MOV EBP,dword ptr [EAX] */
    {   /* 008f2574 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 008f2575 MOV EDI,ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008f2577 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 008f257b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f257d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f257e MOV ECX,EDI */
    {   /* 008f2580 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2585u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x8f2580u; recomp_jump(c, 0x8f2585u); return;
}
__attribute__((noinline)) void fn_008f2585(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x4u));  /* 008f2585 MOV EBX,dword ptr [EBP + 0x4] */
    {   /* 008f2588 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008f258a MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x8f258eu; recomp_jump(c, 0x8f25c3u); return; }  /* 008f258e JE 0x8f25c3 */
    c->eip = 0x8f258eu; recomp_jump(c, 0x8f2590u); return;
}
__attribute__((noinline)) void fn_008f2590(X86 *RECOMP_CTX c) {
    {   /* 008f2590 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2592u; recomp_jump(c, 0x8f25b2u); return; }  /* 008f2592 JE 0x8f25b2 */
    c->eip = 0x8f2592u; recomp_jump(c, 0x8f2594u); return;
}
__attribute__((noinline)) void fn_008f2594(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 008f2594 LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 008f2597 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2598 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f259eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2598u; recomp_jump(c, 0x8f259eu); return;
}
__attribute__((noinline)) void fn_008f259e(X86 *RECOMP_CTX c) {
    {   /* 008f259e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f25a0u; recomp_jump(c, 0x8f25aeu); return; }  /* 008f25a0 JNE 0x8f25ae */
    c->eip = 0x8f25a0u; recomp_jump(c, 0x8f25a2u); return;
}
__attribute__((noinline)) void fn_008f25a2(X86 *RECOMP_CTX c) {
    {   /* 008f25a2 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f25a4u; recomp_jump(c, 0x8f25aeu); return; }  /* 008f25a4 JE 0x8f25ae */
    c->eip = 0x8f25a4u; recomp_jump(c, 0x8f25a6u); return;
}
__attribute__((noinline)) void fn_008f25a6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 008f25a6 MOV EAX,dword ptr [EBX] */
    {   /* 008f25a8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f25aa MOV ECX,EBX */
    {   /* 008f25ac CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f25aeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f25acu; recomp_jump(c, 0x8f25aeu); return;
}
__attribute__((noinline)) void fn_008f25ae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008f25ae MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x8f25aeu; recomp_jump(c, 0x8f25b2u); return;
}
__attribute__((noinline)) void fn_008f25b2(X86 *RECOMP_CTX c) {
    {   /* 008f25b2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 008f25b4 MOV dword ptr [EBP + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f25b7u; recomp_jump(c, 0x8f25c3u); return; }  /* 008f25b7 JE 0x8f25c3 */
    c->eip = 0x8f25b7u; recomp_jump(c, 0x8f25b9u); return;
}
__attribute__((noinline)) void fn_008f25b9(X86 *RECOMP_CTX c) {
    {   /* 008f25b9 ADD EAX,0x4 */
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
    {   /* 008f25bc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f25bd CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f25c3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f25bdu; recomp_jump(c, 0x8f25c3u); return;
}
__attribute__((noinline)) void fn_008f25c3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008f25c3 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 008f25c7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f25c8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f25c9 MOV ECX,EDI */
    {   /* 008f25cb CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f25d0u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f25cbu; recomp_jump(c, 0x8f25d0u); return;
}
__attribute__((noinline)) void fn_008f25d0(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x60u));  /* 008f25d0 MOV EBP,dword ptr [ESI + 0x60] */
    {   /* 008f25d3 INC EBP */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 008f25d4 MOV dword ptr [ESP + 0x30],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[5]));  /* 008f25d8 MOV dword ptr [ESI + 0x60],EBP */
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 008f25db MOV EAX,dword ptr [EDI + 0x38] */
    c->r[2] = (c->r[4] + 0x30u);  /* 008f25de LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 008f25e2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f25e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 008f25e4 LEA ECX,dword ptr [EDI + 0x40] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 008f25e7 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 008f25ef CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f25f4u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f25efu; recomp_jump(c, 0x8f25f4u); return;
}
__attribute__((noinline)) void fn_008f25f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008f25f4 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008f25f7 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 008f25f8 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008f2600 MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f2603u; recomp_jump(c, 0x8f260cu); return; }  /* 008f2603 JNE 0x8f260c */
    c->eip = 0x8f2603u; recomp_jump(c, 0x8f2605u); return;
}
__attribute__((noinline)) void fn_008f2605(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008f2605 MOV ECX,ESI */
    {   /* 008f2607 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f260cu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f2607u; recomp_jump(c, 0x8f260cu); return;
}
__attribute__((noinline)) void fn_008f260c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 008f260c MOV EAX,dword ptr [EDI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008f260f MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008f2613 INC EAX */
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
    wr32((c->r[7] + 0x38u), (uint32_t)(c->r[0]));  /* 008f2614 MOV dword ptr [EDI + 0x38],EAX */
    {   /* 008f2617 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f2618 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f2619 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008f261a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f261b MOV dword ptr FS:[0x0],ECX */
    {   /* 008f2622 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f2625 RET 0x10 */
}
__attribute__((noinline)) void fn_008f2630(X86 *RECOMP_CTX c) {
    {   /* 008f2630 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2632 PUSH 0x993728 */
        uint32_t v_ = 0x993728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f2637 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f263d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f263e MOV dword ptr FS:[0x0],ESP */
    {   /* 008f2645 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2646 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2647 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2648 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb51ffcu);  /* 008f2649 MOV ESI,dword ptr [0xb51ffc] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 008f264f MOV EAX,dword ptr [ESI + 0x24] */
    c->r[5] = rd32(c->r[0]);  /* 008f2652 MOV EBP,dword ptr [EAX] */
    {   /* 008f2654 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 008f2655 MOV EDI,ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008f2657 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 008f265b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f265d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f265e MOV ECX,EDI */
    {   /* 008f2660 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2665u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x8f2660u; recomp_jump(c, 0x8f2665u); return;
}
__attribute__((noinline)) void fn_008f2665(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x4u));  /* 008f2665 MOV EBX,dword ptr [EBP + 0x4] */
    {   /* 008f2668 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008f266a MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x8f266eu; recomp_jump(c, 0x8f26a3u); return; }  /* 008f266e JE 0x8f26a3 */
    c->eip = 0x8f266eu; recomp_jump(c, 0x8f2670u); return;
}
__attribute__((noinline)) void fn_008f2670(X86 *RECOMP_CTX c) {
    {   /* 008f2670 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2672u; recomp_jump(c, 0x8f2692u); return; }  /* 008f2672 JE 0x8f2692 */
    c->eip = 0x8f2672u; recomp_jump(c, 0x8f2674u); return;
}
__attribute__((noinline)) void fn_008f2674(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 008f2674 LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 008f2677 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2678 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f267eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2678u; recomp_jump(c, 0x8f267eu); return;
}
__attribute__((noinline)) void fn_008f267e(X86 *RECOMP_CTX c) {
    {   /* 008f267e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f2680u; recomp_jump(c, 0x8f268eu); return; }  /* 008f2680 JNE 0x8f268e */
    c->eip = 0x8f2680u; recomp_jump(c, 0x8f2682u); return;
}
__attribute__((noinline)) void fn_008f2682(X86 *RECOMP_CTX c) {
    {   /* 008f2682 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2684u; recomp_jump(c, 0x8f268eu); return; }  /* 008f2684 JE 0x8f268e */
    c->eip = 0x8f2684u; recomp_jump(c, 0x8f2686u); return;
}
__attribute__((noinline)) void fn_008f2686(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 008f2686 MOV EAX,dword ptr [EBX] */
    {   /* 008f2688 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f268a MOV ECX,EBX */
    {   /* 008f268c CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f268eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f268cu; recomp_jump(c, 0x8f268eu); return;
}
__attribute__((noinline)) void fn_008f268e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008f268e MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x8f268eu; recomp_jump(c, 0x8f2692u); return;
}
__attribute__((noinline)) void fn_008f2692(X86 *RECOMP_CTX c) {
    {   /* 008f2692 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 008f2694 MOV dword ptr [EBP + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f2697u; recomp_jump(c, 0x8f26a3u); return; }  /* 008f2697 JE 0x8f26a3 */
    c->eip = 0x8f2697u; recomp_jump(c, 0x8f2699u); return;
}
__attribute__((noinline)) void fn_008f2699(X86 *RECOMP_CTX c) {
    {   /* 008f2699 ADD EAX,0x4 */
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
    {   /* 008f269c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f269d CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f26a3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f269du; recomp_jump(c, 0x8f26a3u); return;
}
__attribute__((noinline)) void fn_008f26a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008f26a3 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 008f26a7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f26a8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f26a9 MOV ECX,EDI */
    {   /* 008f26ab CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f26b0u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f26abu; recomp_jump(c, 0x8f26b0u); return;
}
__attribute__((noinline)) void fn_008f26b0(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x60u));  /* 008f26b0 MOV EBP,dword ptr [ESI + 0x60] */
    {   /* 008f26b3 INC EBP */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 008f26b4 MOV dword ptr [ESP + 0x30],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[5]));  /* 008f26b8 MOV dword ptr [ESI + 0x60],EBP */
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 008f26bb MOV EAX,dword ptr [EDI + 0x38] */
    c->r[2] = (c->r[4] + 0x30u);  /* 008f26be LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 008f26c2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f26c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 008f26c4 LEA ECX,dword ptr [EDI + 0x40] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 008f26c7 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 008f26cf CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f26d4u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f26cfu; recomp_jump(c, 0x8f26d4u); return;
}
__attribute__((noinline)) void fn_008f26d4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008f26d4 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008f26d7 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 008f26d8 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008f26e0 MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f26e3u; recomp_jump(c, 0x8f26ecu); return; }  /* 008f26e3 JNE 0x8f26ec */
    c->eip = 0x8f26e3u; recomp_jump(c, 0x8f26e5u); return;
}
__attribute__((noinline)) void fn_008f26e5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008f26e5 MOV ECX,ESI */
    {   /* 008f26e7 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f26ecu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f26e7u; recomp_jump(c, 0x8f26ecu); return;
}
__attribute__((noinline)) void fn_008f26ec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 008f26ec MOV EAX,dword ptr [EDI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008f26ef MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008f26f3 INC EAX */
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
    wr32((c->r[7] + 0x38u), (uint32_t)(c->r[0]));  /* 008f26f4 MOV dword ptr [EDI + 0x38],EAX */
    {   /* 008f26f7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f26f8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f26f9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008f26fa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f26fb MOV dword ptr FS:[0x0],ECX */
    {   /* 008f2702 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f2705 RET 0x10 */
}
__attribute__((noinline)) void fn_008f2710(X86 *RECOMP_CTX c) {
    {   /* 008f2710 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2712 PUSH 0x993728 */
        uint32_t v_ = 0x993728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f2717 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f271d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f271e MOV dword ptr FS:[0x0],ESP */
    {   /* 008f2725 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2726 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2727 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2728 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb52000u);  /* 008f2729 MOV ESI,dword ptr [0xb52000] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 008f272f MOV EAX,dword ptr [ESI + 0x24] */
    c->r[5] = rd32(c->r[0]);  /* 008f2732 MOV EBP,dword ptr [EAX] */
    {   /* 008f2734 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 008f2735 MOV EDI,ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008f2737 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 008f273b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f273d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f273e MOV ECX,EDI */
    {   /* 008f2740 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2745u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x8f2740u; recomp_jump(c, 0x8f2745u); return;
}
__attribute__((noinline)) void fn_008f2745(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x4u));  /* 008f2745 MOV EBX,dword ptr [EBP + 0x4] */
    {   /* 008f2748 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008f274a MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x8f274eu; recomp_jump(c, 0x8f2783u); return; }  /* 008f274e JE 0x8f2783 */
    c->eip = 0x8f274eu; recomp_jump(c, 0x8f2750u); return;
}
__attribute__((noinline)) void fn_008f2750(X86 *RECOMP_CTX c) {
    {   /* 008f2750 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2752u; recomp_jump(c, 0x8f2772u); return; }  /* 008f2752 JE 0x8f2772 */
    c->eip = 0x8f2752u; recomp_jump(c, 0x8f2754u); return;
}
__attribute__((noinline)) void fn_008f2754(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 008f2754 LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 008f2757 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2758 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f275eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2758u; recomp_jump(c, 0x8f275eu); return;
}
__attribute__((noinline)) void fn_008f275e(X86 *RECOMP_CTX c) {
    {   /* 008f275e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f2760u; recomp_jump(c, 0x8f276eu); return; }  /* 008f2760 JNE 0x8f276e */
    c->eip = 0x8f2760u; recomp_jump(c, 0x8f2762u); return;
}
__attribute__((noinline)) void fn_008f2762(X86 *RECOMP_CTX c) {
    {   /* 008f2762 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2764u; recomp_jump(c, 0x8f276eu); return; }  /* 008f2764 JE 0x8f276e */
    c->eip = 0x8f2764u; recomp_jump(c, 0x8f2766u); return;
}
__attribute__((noinline)) void fn_008f2766(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 008f2766 MOV EAX,dword ptr [EBX] */
    {   /* 008f2768 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f276a MOV ECX,EBX */
    {   /* 008f276c CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f276eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f276cu; recomp_jump(c, 0x8f276eu); return;
}
__attribute__((noinline)) void fn_008f276e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008f276e MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x8f276eu; recomp_jump(c, 0x8f2772u); return;
}
__attribute__((noinline)) void fn_008f2772(X86 *RECOMP_CTX c) {
    {   /* 008f2772 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 008f2774 MOV dword ptr [EBP + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f2777u; recomp_jump(c, 0x8f2783u); return; }  /* 008f2777 JE 0x8f2783 */
    c->eip = 0x8f2777u; recomp_jump(c, 0x8f2779u); return;
}
__attribute__((noinline)) void fn_008f2779(X86 *RECOMP_CTX c) {
    {   /* 008f2779 ADD EAX,0x4 */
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
    {   /* 008f277c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f277d CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f2783u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f277du; recomp_jump(c, 0x8f2783u); return;
}
__attribute__((noinline)) void fn_008f2783(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008f2783 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 008f2787 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2788 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008f2789 MOV ECX,EDI */
    {   /* 008f278b CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2790u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f278bu; recomp_jump(c, 0x8f2790u); return;
}
__attribute__((noinline)) void fn_008f2790(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x60u));  /* 008f2790 MOV EBP,dword ptr [ESI + 0x60] */
    {   /* 008f2793 INC EBP */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 008f2794 MOV dword ptr [ESP + 0x30],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[5]));  /* 008f2798 MOV dword ptr [ESI + 0x60],EBP */
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 008f279b MOV EAX,dword ptr [EDI + 0x38] */
    c->r[2] = (c->r[4] + 0x30u);  /* 008f279e LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 008f27a2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f27a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 008f27a4 LEA ECX,dword ptr [EDI + 0x40] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 008f27a7 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 008f27af CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f27b4u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f27afu; recomp_jump(c, 0x8f27b4u); return;
}
__attribute__((noinline)) void fn_008f27b4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008f27b4 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008f27b7 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 008f27b8 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008f27c0 MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x8f27c3u; recomp_jump(c, 0x8f27ccu); return; }  /* 008f27c3 JNE 0x8f27cc */
    c->eip = 0x8f27c3u; recomp_jump(c, 0x8f27c5u); return;
}
__attribute__((noinline)) void fn_008f27c5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008f27c5 MOV ECX,ESI */
    {   /* 008f27c7 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f27ccu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f27c7u; recomp_jump(c, 0x8f27ccu); return;
}
__attribute__((noinline)) void fn_008f27cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 008f27cc MOV EAX,dword ptr [EDI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008f27cf MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008f27d3 INC EAX */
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
    wr32((c->r[7] + 0x38u), (uint32_t)(c->r[0]));  /* 008f27d4 MOV dword ptr [EDI + 0x38],EAX */
    {   /* 008f27d7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f27d8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f27d9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008f27da POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f27db MOV dword ptr FS:[0x0],ECX */
    {   /* 008f27e2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f27e5 RET 0x10 */
}
__attribute__((noinline)) void fn_008f27f0(X86 *RECOMP_CTX c) {
    {   /* 008f27f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f27f2 PUSH 0x993788 */
        uint32_t v_ = 0x993788u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f27f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f27fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f27fe MOV dword ptr FS:[0x0],ESP */
    {   /* 008f2805 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2806 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2807 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb52004u);  /* 008f2808 MOV EDI,dword ptr [0xb52004] */
    {   /* 008f280e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 008f2810 MOV ESI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 008f2812 MOV dword ptr [ESP + 0x8],EDI */
    if (c->eflags_zf) { c->eip = 0x8f2816u; recomp_jump(c, 0x8f281bu); return; }  /* 008f2816 JE 0x8f281b */
    c->eip = 0x8f2816u; recomp_jump(c, 0x8f2818u); return;
}
__attribute__((noinline)) void fn_008f2818(X86 *RECOMP_CTX c) {
    {   /* 008f2818 INC dword ptr [EDI + 0x60] */
        uint32_t ad_ = (c->r[7] + 0x60u);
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
    c->eip = 0x8f2818u; recomp_jump(c, 0x8f281bu); return;
}
__attribute__((noinline)) void fn_008f281b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 008f281b MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x8u);  /* 008f281e LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 008f2822 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2823 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 008f2824 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 008f2827 MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 008f282f CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2834u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f282fu; recomp_jump(c, 0x8f2834u); return;
}
__attribute__((noinline)) void fn_008f2834(X86 *RECOMP_CTX c) {
    {   /* 008f2834 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 008f2836 MOV dword ptr [ESP + 0x14],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x8f283eu; recomp_jump(c, 0x8f284cu); return; }  /* 008f283e JE 0x8f284c */
    c->eip = 0x8f283eu; recomp_jump(c, 0x8f2840u); return;
}
__attribute__((noinline)) void fn_008f2840(X86 *RECOMP_CTX c) {
    {   /* 008f2840 DEC dword ptr [EDI + 0x60] */
        uint32_t ad_ = (c->r[7] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8f2843u; recomp_jump(c, 0x8f284cu); return; }  /* 008f2843 JNE 0x8f284c */
    c->eip = 0x8f2843u; recomp_jump(c, 0x8f2845u); return;
}
__attribute__((noinline)) void fn_008f2845(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 008f2845 MOV ECX,EDI */
    {   /* 008f2847 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f284cu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f2847u; recomp_jump(c, 0x8f284cu); return;
}
__attribute__((noinline)) void fn_008f284c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 008f284c MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 008f284f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 008f2853 INC EAX */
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
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 008f2854 MOV dword ptr [ESI + 0x38],EAX */
    {   /* 008f2857 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f2858 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f2859 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f2860 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f2863 RET 0x10 */
}
__attribute__((noinline)) void fn_008f2870(X86 *RECOMP_CTX c) {
    {   /* 008f2870 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2872 PUSH 0x993788 */
        uint32_t v_ = 0x993788u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f2877 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f287d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f287e MOV dword ptr FS:[0x0],ESP */
    {   /* 008f2885 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2886 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2887 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb52008u);  /* 008f2888 MOV EDI,dword ptr [0xb52008] */
    {   /* 008f288e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 008f2890 MOV ESI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 008f2892 MOV dword ptr [ESP + 0x8],EDI */
    if (c->eflags_zf) { c->eip = 0x8f2896u; recomp_jump(c, 0x8f289bu); return; }  /* 008f2896 JE 0x8f289b */
    c->eip = 0x8f2896u; recomp_jump(c, 0x8f2898u); return;
}
__attribute__((noinline)) void fn_008f2898(X86 *RECOMP_CTX c) {
    {   /* 008f2898 INC dword ptr [EDI + 0x60] */
        uint32_t ad_ = (c->r[7] + 0x60u);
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
    c->eip = 0x8f2898u; recomp_jump(c, 0x8f289bu); return;
}
__attribute__((noinline)) void fn_008f289b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 008f289b MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x8u);  /* 008f289e LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 008f28a2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f28a3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 008f28a4 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 008f28a7 MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 008f28af CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f28b4u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f28afu; recomp_jump(c, 0x8f28b4u); return;
}
__attribute__((noinline)) void fn_008f28b4(X86 *RECOMP_CTX c) {
    {   /* 008f28b4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 008f28b6 MOV dword ptr [ESP + 0x14],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x8f28beu; recomp_jump(c, 0x8f28ccu); return; }  /* 008f28be JE 0x8f28cc */
    c->eip = 0x8f28beu; recomp_jump(c, 0x8f28c0u); return;
}
__attribute__((noinline)) void fn_008f28c0(X86 *RECOMP_CTX c) {
    {   /* 008f28c0 DEC dword ptr [EDI + 0x60] */
        uint32_t ad_ = (c->r[7] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8f28c3u; recomp_jump(c, 0x8f28ccu); return; }  /* 008f28c3 JNE 0x8f28cc */
    c->eip = 0x8f28c3u; recomp_jump(c, 0x8f28c5u); return;
}
__attribute__((noinline)) void fn_008f28c5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 008f28c5 MOV ECX,EDI */
    {   /* 008f28c7 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f28ccu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f28c7u; recomp_jump(c, 0x8f28ccu); return;
}
__attribute__((noinline)) void fn_008f28cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 008f28cc MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 008f28cf MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 008f28d3 INC EAX */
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
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 008f28d4 MOV dword ptr [ESI + 0x38],EAX */
    {   /* 008f28d7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f28d8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f28d9 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f28e0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f28e3 RET 0x10 */
}
__attribute__((noinline)) void fn_008f28f0(X86 *RECOMP_CTX c) {
    {   /* 008f28f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f28f2 PUSH 0x993788 */
        uint32_t v_ = 0x993788u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f28f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f28fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f28fe MOV dword ptr FS:[0x0],ESP */
    {   /* 008f2905 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2906 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2907 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb5200cu);  /* 008f2908 MOV EDI,dword ptr [0xb5200c] */
    {   /* 008f290e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 008f2910 MOV ESI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 008f2912 MOV dword ptr [ESP + 0x8],EDI */
    if (c->eflags_zf) { c->eip = 0x8f2916u; recomp_jump(c, 0x8f291bu); return; }  /* 008f2916 JE 0x8f291b */
    c->eip = 0x8f2916u; recomp_jump(c, 0x8f2918u); return;
}
__attribute__((noinline)) void fn_008f2918(X86 *RECOMP_CTX c) {
    {   /* 008f2918 INC dword ptr [EDI + 0x60] */
        uint32_t ad_ = (c->r[7] + 0x60u);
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
    c->eip = 0x8f2918u; recomp_jump(c, 0x8f291bu); return;
}
__attribute__((noinline)) void fn_008f291b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 008f291b MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x8u);  /* 008f291e LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 008f2922 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2923 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 008f2924 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 008f2927 MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 008f292f CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2934u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f292fu; recomp_jump(c, 0x8f2934u); return;
}
__attribute__((noinline)) void fn_008f2934(X86 *RECOMP_CTX c) {
    {   /* 008f2934 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 008f2936 MOV dword ptr [ESP + 0x14],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x8f293eu; recomp_jump(c, 0x8f294cu); return; }  /* 008f293e JE 0x8f294c */
    c->eip = 0x8f293eu; recomp_jump(c, 0x8f2940u); return;
}
__attribute__((noinline)) void fn_008f2940(X86 *RECOMP_CTX c) {
    {   /* 008f2940 DEC dword ptr [EDI + 0x60] */
        uint32_t ad_ = (c->r[7] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8f2943u; recomp_jump(c, 0x8f294cu); return; }  /* 008f2943 JNE 0x8f294c */
    c->eip = 0x8f2943u; recomp_jump(c, 0x8f2945u); return;
}
__attribute__((noinline)) void fn_008f2945(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 008f2945 MOV ECX,EDI */
    {   /* 008f2947 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f294cu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f2947u; recomp_jump(c, 0x8f294cu); return;
}
__attribute__((noinline)) void fn_008f294c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 008f294c MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 008f294f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 008f2953 INC EAX */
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
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 008f2954 MOV dword ptr [ESI + 0x38],EAX */
    {   /* 008f2957 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f2958 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f2959 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f2960 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f2963 RET 0x10 */
}
__attribute__((noinline)) void fn_008f2970(X86 *RECOMP_CTX c) {
    {   /* 008f2970 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2972 PUSH 0x993788 */
        uint32_t v_ = 0x993788u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f2977 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f297d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f297e MOV dword ptr FS:[0x0],ESP */
    {   /* 008f2985 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2986 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2987 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb52010u);  /* 008f2988 MOV EDI,dword ptr [0xb52010] */
    {   /* 008f298e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 008f2990 MOV ESI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 008f2992 MOV dword ptr [ESP + 0x8],EDI */
    if (c->eflags_zf) { c->eip = 0x8f2996u; recomp_jump(c, 0x8f299bu); return; }  /* 008f2996 JE 0x8f299b */
    c->eip = 0x8f2996u; recomp_jump(c, 0x8f2998u); return;
}
__attribute__((noinline)) void fn_008f2998(X86 *RECOMP_CTX c) {
    {   /* 008f2998 INC dword ptr [EDI + 0x60] */
        uint32_t ad_ = (c->r[7] + 0x60u);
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
    c->eip = 0x8f2998u; recomp_jump(c, 0x8f299bu); return;
}
__attribute__((noinline)) void fn_008f299b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 008f299b MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x8u);  /* 008f299e LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 008f29a2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f29a3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 008f29a4 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 008f29a7 MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 008f29af CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f29b4u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f29afu; recomp_jump(c, 0x8f29b4u); return;
}
__attribute__((noinline)) void fn_008f29b4(X86 *RECOMP_CTX c) {
    {   /* 008f29b4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 008f29b6 MOV dword ptr [ESP + 0x14],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x8f29beu; recomp_jump(c, 0x8f29ccu); return; }  /* 008f29be JE 0x8f29cc */
    c->eip = 0x8f29beu; recomp_jump(c, 0x8f29c0u); return;
}
__attribute__((noinline)) void fn_008f29c0(X86 *RECOMP_CTX c) {
    {   /* 008f29c0 DEC dword ptr [EDI + 0x60] */
        uint32_t ad_ = (c->r[7] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8f29c3u; recomp_jump(c, 0x8f29ccu); return; }  /* 008f29c3 JNE 0x8f29cc */
    c->eip = 0x8f29c3u; recomp_jump(c, 0x8f29c5u); return;
}
__attribute__((noinline)) void fn_008f29c5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 008f29c5 MOV ECX,EDI */
    {   /* 008f29c7 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f29ccu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f29c7u; recomp_jump(c, 0x8f29ccu); return;
}
__attribute__((noinline)) void fn_008f29cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 008f29cc MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 008f29cf MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 008f29d3 INC EAX */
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
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 008f29d4 MOV dword ptr [ESI + 0x38],EAX */
    {   /* 008f29d7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f29d8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f29d9 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f29e0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f29e3 RET 0x10 */
}
__attribute__((noinline)) void fn_008f29f0(X86 *RECOMP_CTX c) {
    {   /* 008f29f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f29f2 PUSH 0x993788 */
        uint32_t v_ = 0x993788u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008f29f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f29fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f29fe MOV dword ptr FS:[0x0],ESP */
    {   /* 008f2a05 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2a06 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2a07 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb52014u);  /* 008f2a08 MOV EDI,dword ptr [0xb52014] */
    {   /* 008f2a0e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 008f2a10 MOV ESI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 008f2a12 MOV dword ptr [ESP + 0x8],EDI */
    if (c->eflags_zf) { c->eip = 0x8f2a16u; recomp_jump(c, 0x8f2a1bu); return; }  /* 008f2a16 JE 0x8f2a1b */
    c->eip = 0x8f2a16u; recomp_jump(c, 0x8f2a18u); return;
}
__attribute__((noinline)) void fn_008f2a18(X86 *RECOMP_CTX c) {
    {   /* 008f2a18 INC dword ptr [EDI + 0x60] */
        uint32_t ad_ = (c->r[7] + 0x60u);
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
    c->eip = 0x8f2a18u; recomp_jump(c, 0x8f2a1bu); return;
}
__attribute__((noinline)) void fn_008f2a1b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 008f2a1b MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x8u);  /* 008f2a1e LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 008f2a22 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2a23 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 008f2a24 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 008f2a27 MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 008f2a2f CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2a34u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f2a2fu; recomp_jump(c, 0x8f2a34u); return;
}
__attribute__((noinline)) void fn_008f2a34(X86 *RECOMP_CTX c) {
    {   /* 008f2a34 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 008f2a36 MOV dword ptr [ESP + 0x14],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x8f2a3eu; recomp_jump(c, 0x8f2a4cu); return; }  /* 008f2a3e JE 0x8f2a4c */
    c->eip = 0x8f2a3eu; recomp_jump(c, 0x8f2a40u); return;
}
__attribute__((noinline)) void fn_008f2a40(X86 *RECOMP_CTX c) {
    {   /* 008f2a40 DEC dword ptr [EDI + 0x60] */
        uint32_t ad_ = (c->r[7] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8f2a43u; recomp_jump(c, 0x8f2a4cu); return; }  /* 008f2a43 JNE 0x8f2a4c */
    c->eip = 0x8f2a43u; recomp_jump(c, 0x8f2a45u); return;
}
__attribute__((noinline)) void fn_008f2a45(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 008f2a45 MOV ECX,EDI */
    {   /* 008f2a47 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2a4cu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f2a47u; recomp_jump(c, 0x8f2a4cu); return;
}
__attribute__((noinline)) void fn_008f2a4c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 008f2a4c MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 008f2a4f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 008f2a53 INC EAX */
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
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 008f2a54 MOV dword ptr [ESI + 0x38],EAX */
    {   /* 008f2a57 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f2a58 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f2a59 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f2a60 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f2a63 RET 0x10 */
}
__attribute__((noinline)) void fn_008f2a70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 008f2a70 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f2a76 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2a78 PUSH 0x993728 */
        uint32_t v_ = 0x993728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2a7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 008f2a7e MOV EAX,dword ptr [ESP + 0x1c] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f2a82 MOV dword ptr FS:[0x0],ESP */
    {   /* 008f2a89 SUB ESP,0x8 */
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
    {   /* 008f2a8c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2a8d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb520acu);  /* 008f2a8e MOV ESI,dword ptr [0xb520ac] */
    {   /* 008f2a94 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0x2c4u));  /* 008f2a95 MOV EDI,dword ptr [EAX + 0x2c4] */
    {   /* 008f2a9b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 008f2a9d MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x8f2a9fu; recomp_jump(c, 0x8f2c11u); return; }  /* 008f2a9f JE 0x8f2c11 */
    c->eip = 0x8f2a9fu; recomp_jump(c, 0x8f2aa5u); return;
}
__attribute__((noinline)) void fn_008f2aa5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 008f2aa5 MOV ECX,dword ptr [ESI + 0x24] */
    {   /* 008f2aa8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(c->r[1]);  /* 008f2aa9 MOV EBP,dword ptr [ECX] */
    {   /* 008f2aab PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2aad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f2aae MOV ECX,EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 008f2ab0 MOV dword ptr [ESP + 0x1c],EBP */
    {   /* 008f2ab4 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2ab9u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x8f2ab4u; recomp_jump(c, 0x8f2ab9u); return;
}
__attribute__((noinline)) void fn_008f2ab9(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 008f2ab9 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 008f2abc CMP EBP,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008f2abe MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x8f2ac2u; recomp_jump(c, 0x8f2afcu); return; }  /* 008f2ac2 JE 0x8f2afc */
    c->eip = 0x8f2ac2u; recomp_jump(c, 0x8f2ac4u); return;
}
__attribute__((noinline)) void fn_008f2ac4(X86 *RECOMP_CTX c) {
    {   /* 008f2ac4 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2ac6u; recomp_jump(c, 0x8f2ae7u); return; }  /* 008f2ac6 JE 0x8f2ae7 */
    c->eip = 0x8f2ac6u; recomp_jump(c, 0x8f2ac8u); return;
}
__attribute__((noinline)) void fn_008f2ac8(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0x4u);  /* 008f2ac8 LEA EDX,dword ptr [EBP + 0x4] */
    {   /* 008f2acb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2acc CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f2ad2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2accu; recomp_jump(c, 0x8f2ad2u); return;
}
__attribute__((noinline)) void fn_008f2ad2(X86 *RECOMP_CTX c) {
    {   /* 008f2ad2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f2ad4u; recomp_jump(c, 0x8f2ae3u); return; }  /* 008f2ad4 JNE 0x8f2ae3 */
    c->eip = 0x8f2ad4u; recomp_jump(c, 0x8f2ad6u); return;
}
__attribute__((noinline)) void fn_008f2ad6(X86 *RECOMP_CTX c) {
    {   /* 008f2ad6 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2ad8u; recomp_jump(c, 0x8f2ae3u); return; }  /* 008f2ad8 JE 0x8f2ae3 */
    c->eip = 0x8f2ad8u; recomp_jump(c, 0x8f2adau); return;
}
__attribute__((noinline)) void fn_008f2ada(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 008f2ada MOV EAX,dword ptr [EBP] */
    {   /* 008f2add PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 008f2adf MOV ECX,EBP */
    {   /* 008f2ae1 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f2ae3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2ae1u; recomp_jump(c, 0x8f2ae3u); return;
}
__attribute__((noinline)) void fn_008f2ae3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008f2ae3 MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x8f2ae3u; recomp_jump(c, 0x8f2ae7u); return;
}
__attribute__((noinline)) void fn_008f2ae7(X86 *RECOMP_CTX c) {
    {   /* 008f2ae7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008f2ae9 MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f2aed MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f2af0u; recomp_jump(c, 0x8f2afcu); return; }  /* 008f2af0 JE 0x8f2afc */
    c->eip = 0x8f2af0u; recomp_jump(c, 0x8f2af2u); return;
}
__attribute__((noinline)) void fn_008f2af2(X86 *RECOMP_CTX c) {
    {   /* 008f2af2 ADD EAX,0x4 */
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
    {   /* 008f2af5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2af6 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f2afcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2af6u; recomp_jump(c, 0x8f2afcu); return;
}
__attribute__((noinline)) void fn_008f2afc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008f2afc MOV EDX,dword ptr [ESP + 0x34] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 008f2b00 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 008f2b04 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2b05 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f2b06 MOV ECX,EBX */
    {   /* 008f2b08 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2b0du);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f2b08u; recomp_jump(c, 0x8f2b0du); return;
}
__attribute__((noinline)) void fn_008f2b0d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 008f2b0d MOV ECX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 008f2b10 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 008f2b13 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[1] + 0x4u));  /* 008f2b15 MOV EBP,dword ptr [ECX + 0x4] */
    c->r[1] = c->r[5];  /* 008f2b18 MOV ECX,EBP */
    if (c->eflags_zf) { c->eip = 0x8f2b1au; recomp_jump(c, 0x8f2b1fu); return; }  /* 008f2b1a JE 0x8f2b1f */
    c->eip = 0x8f2b1au; recomp_jump(c, 0x8f2b1cu); return;
}
__attribute__((noinline)) void fn_008f2b1c(X86 *RECOMP_CTX c) {
    {   /* 008f2b1c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8f2b1du; recomp_jump(c, 0x8f2b26u); return;  /* 008f2b1d JMP 0x8f2b26 */
}
__attribute__((noinline)) void fn_008f2b1f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f3ccu);  /* 008f2b1f MOV EDX,dword ptr [0xb4f3cc] */
    {   /* 008f2b25 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8f2b25u; recomp_jump(c, 0x8f2b26u); return;
}
__attribute__((noinline)) void fn_008f2b26(X86 *RECOMP_CTX c) {
    {   /* 008f2b26 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2b2bu);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8f2b26u; recomp_jump(c, 0x8f2b2bu); return;
}
__attribute__((noinline)) void fn_008f2b2b(X86 *RECOMP_CTX c) {
    {   /* 008f2b2b PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 008f2b2d MOV ECX,EBP */
    {   /* 008f2b2f CALL 0x6d6370 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2b34u);
        recomp_call(c, 0x6d6370u);
    }
    c->eip = 0x8f2b2fu; recomp_jump(c, 0x8f2b34u); return;
}
__attribute__((noinline)) void fn_008f2b34(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008f2b34 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 008f2b38 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2b39 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f2b3a MOV ECX,EBX */
    {   /* 008f2b3c CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2b41u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f2b3cu; recomp_jump(c, 0x8f2b41u); return;
}
__attribute__((noinline)) void fn_008f2b41(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008f2b41 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008f2b44 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[7] + 0x5cu));  /* 008f2b46 MOV EBP,dword ptr [EDI + 0x5c] */
    if (!c->eflags_zf) { c->eip = 0x8f2b49u; recomp_jump(c, 0x8f2b53u); return; }  /* 008f2b49 JNE 0x8f2b53 */
    c->eip = 0x8f2b49u; recomp_jump(c, 0x8f2b4bu); return;
}
__attribute__((noinline)) void fn_008f2b4b(X86 *RECOMP_CTX c) {
    {   /* 008f2b4b CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2b50u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8f2b4bu; recomp_jump(c, 0x8f2b50u); return;
}
__attribute__((noinline)) void fn_008f2b50(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008f2b50 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8f2b50u; recomp_jump(c, 0x8f2b53u); return;
}
__attribute__((noinline)) void fn_008f2b53(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008f2b53 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008f2b56 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2b58 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2b59 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2b5b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2b60u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8f2b5bu; recomp_jump(c, 0x8f2b60u); return;
}
__attribute__((noinline)) void fn_008f2b60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008f2b60 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008f2b63 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[7] + 0x60u));  /* 008f2b65 MOV EBP,dword ptr [EDI + 0x60] */
    if (!c->eflags_zf) { c->eip = 0x8f2b68u; recomp_jump(c, 0x8f2b72u); return; }  /* 008f2b68 JNE 0x8f2b72 */
    c->eip = 0x8f2b68u; recomp_jump(c, 0x8f2b6au); return;
}
__attribute__((noinline)) void fn_008f2b6a(X86 *RECOMP_CTX c) {
    {   /* 008f2b6a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2b6fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8f2b6au; recomp_jump(c, 0x8f2b6fu); return;
}
__attribute__((noinline)) void fn_008f2b6f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008f2b6f MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8f2b6fu; recomp_jump(c, 0x8f2b72u); return;
}
__attribute__((noinline)) void fn_008f2b72(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008f2b72 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008f2b75 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2b77 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2b78 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2b7a CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2b7fu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8f2b7au; recomp_jump(c, 0x8f2b7fu); return;
}
__attribute__((noinline)) void fn_008f2b7f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008f2b7f MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008f2b82 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[7] + 0x64u));  /* 008f2b84 MOV EBP,dword ptr [EDI + 0x64] */
    if (!c->eflags_zf) { c->eip = 0x8f2b87u; recomp_jump(c, 0x8f2b91u); return; }  /* 008f2b87 JNE 0x8f2b91 */
    c->eip = 0x8f2b87u; recomp_jump(c, 0x8f2b89u); return;
}
__attribute__((noinline)) void fn_008f2b89(X86 *RECOMP_CTX c) {
    {   /* 008f2b89 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2b8eu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8f2b89u; recomp_jump(c, 0x8f2b8eu); return;
}
__attribute__((noinline)) void fn_008f2b8e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008f2b8e MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8f2b8eu; recomp_jump(c, 0x8f2b91u); return;
}
__attribute__((noinline)) void fn_008f2b91(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008f2b91 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008f2b94 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2b96 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2b97 PUSH 0xab */
        uint32_t v_ = 0xabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2b9c CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2ba1u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8f2b9cu; recomp_jump(c, 0x8f2ba1u); return;
}
__attribute__((noinline)) void fn_008f2ba1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008f2ba1 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008f2ba4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[7] + 0x68u));  /* 008f2ba6 MOV EDI,dword ptr [EDI + 0x68] */
    if (!c->eflags_zf) { c->eip = 0x8f2ba9u; recomp_jump(c, 0x8f2bb3u); return; }  /* 008f2ba9 JNE 0x8f2bb3 */
    c->eip = 0x8f2ba9u; recomp_jump(c, 0x8f2babu); return;
}
__attribute__((noinline)) void fn_008f2bab(X86 *RECOMP_CTX c) {
    {   /* 008f2bab CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2bb0u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8f2babu; recomp_jump(c, 0x8f2bb0u); return;
}
__attribute__((noinline)) void fn_008f2bb0(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008f2bb0 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8f2bb0u; recomp_jump(c, 0x8f2bb3u); return;
}
__attribute__((noinline)) void fn_008f2bb3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008f2bb3 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008f2bb6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2bb8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2bb9 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2bbb CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2bc0u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8f2bbbu; recomp_jump(c, 0x8f2bc0u); return;
}
__attribute__((noinline)) void fn_008f2bc0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 008f2bc0 MOV ECX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 008f2bc4 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 008f2bc8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2bc9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f2bca MOV ECX,EBX */
    {   /* 008f2bcc CALL 0x87a5d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2bd1u);
        recomp_call(c, 0x87a5d0u);
    }
    c->eip = 0x8f2bccu; recomp_jump(c, 0x8f2bd1u); return;
}
__attribute__((noinline)) void fn_008f2bd1(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x60u));  /* 008f2bd1 MOV EBP,dword ptr [ESI + 0x60] */
    {   /* 008f2bd4 INC EBP */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 008f2bd5 MOV dword ptr [ESP + 0x34],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[5]));  /* 008f2bd9 MOV dword ptr [ESI + 0x60],EBP */
    c->r[1] = rd32((c->r[3] + 0x38u));  /* 008f2bdc MOV ECX,dword ptr [EBX + 0x38] */
    c->r[0] = (c->r[4] + 0x34u);  /* 008f2bdf LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 008f2be3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2be4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x40u);  /* 008f2be5 LEA ECX,dword ptr [EBX + 0x40] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 008f2be8 MOV dword ptr [ESP + 0x28],0x0 */
    {   /* 008f2bf0 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2bf5u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f2bf0u; recomp_jump(c, 0x8f2bf5u); return;
}
__attribute__((noinline)) void fn_008f2bf5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008f2bf5 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008f2bf8 DEC EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 008f2bf9 MOV dword ptr [ESP + 0x20],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008f2c01 MOV dword ptr [ESI + 0x60],EAX */
    {   /* 008f2c04 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x8f2c05u; recomp_jump(c, 0x8f2c0eu); return; }  /* 008f2c05 JNE 0x8f2c0e */
    c->eip = 0x8f2c05u; recomp_jump(c, 0x8f2c07u); return;
}
__attribute__((noinline)) void fn_008f2c07(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008f2c07 MOV ECX,ESI */
    {   /* 008f2c09 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2c0eu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f2c09u; recomp_jump(c, 0x8f2c0eu); return;
}
__attribute__((noinline)) void fn_008f2c0e(X86 *RECOMP_CTX c) {
    {   /* 008f2c0e INC dword ptr [EBX + 0x38] */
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
    c->eip = 0x8f2c0eu; recomp_jump(c, 0x8f2c11u); return;
}
__attribute__((noinline)) void fn_008f2c11(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008f2c11 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008f2c15 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f2c16 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f2c17 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f2c18 MOV dword ptr FS:[0x0],ECX */
    {   /* 008f2c1f ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f2c22 RET 0x10 */
}
__attribute__((noinline)) void fn_008f2c30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 008f2c30 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008f2c36 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2c38 PUSH 0x993728 */
        uint32_t v_ = 0x993728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2c3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 008f2c3e MOV EAX,dword ptr [ESP + 0x1c] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008f2c42 MOV dword ptr FS:[0x0],ESP */
    {   /* 008f2c49 SUB ESP,0x8 */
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
    {   /* 008f2c4c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2c4d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb520b0u);  /* 008f2c4e MOV ESI,dword ptr [0xb520b0] */
    {   /* 008f2c54 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0x2c4u));  /* 008f2c55 MOV EDI,dword ptr [EAX + 0x2c4] */
    {   /* 008f2c5b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 008f2c5d MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x8f2c5fu; recomp_jump(c, 0x8f2dc8u); return; }  /* 008f2c5f JE 0x8f2dc8 */
    c->eip = 0x8f2c5fu; recomp_jump(c, 0x8f2c65u); return;
}
__attribute__((noinline)) void fn_008f2c65(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 008f2c65 MOV ECX,dword ptr [ESI + 0x24] */
    {   /* 008f2c68 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(c->r[1]);  /* 008f2c69 MOV EBP,dword ptr [ECX] */
    {   /* 008f2c6b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2c6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f2c6e MOV ECX,EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 008f2c70 MOV dword ptr [ESP + 0x1c],EBP */
    {   /* 008f2c74 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2c79u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x8f2c74u; recomp_jump(c, 0x8f2c79u); return;
}
__attribute__((noinline)) void fn_008f2c79(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 008f2c79 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 008f2c7c CMP EBP,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008f2c7e MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x8f2c82u; recomp_jump(c, 0x8f2cbcu); return; }  /* 008f2c82 JE 0x8f2cbc */
    c->eip = 0x8f2c82u; recomp_jump(c, 0x8f2c84u); return;
}
__attribute__((noinline)) void fn_008f2c84(X86 *RECOMP_CTX c) {
    {   /* 008f2c84 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2c86u; recomp_jump(c, 0x8f2ca7u); return; }  /* 008f2c86 JE 0x8f2ca7 */
    c->eip = 0x8f2c86u; recomp_jump(c, 0x8f2c88u); return;
}
__attribute__((noinline)) void fn_008f2c88(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0x4u);  /* 008f2c88 LEA EDX,dword ptr [EBP + 0x4] */
    {   /* 008f2c8b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2c8c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8f2c92u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2c8cu; recomp_jump(c, 0x8f2c92u); return;
}
__attribute__((noinline)) void fn_008f2c92(X86 *RECOMP_CTX c) {
    {   /* 008f2c92 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8f2c94u; recomp_jump(c, 0x8f2ca3u); return; }  /* 008f2c94 JNE 0x8f2ca3 */
    c->eip = 0x8f2c94u; recomp_jump(c, 0x8f2c96u); return;
}
__attribute__((noinline)) void fn_008f2c96(X86 *RECOMP_CTX c) {
    {   /* 008f2c96 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2c98u; recomp_jump(c, 0x8f2ca3u); return; }  /* 008f2c98 JE 0x8f2ca3 */
    c->eip = 0x8f2c98u; recomp_jump(c, 0x8f2c9au); return;
}
__attribute__((noinline)) void fn_008f2c9a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 008f2c9a MOV EAX,dword ptr [EBP] */
    {   /* 008f2c9d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 008f2c9f MOV ECX,EBP */
    {   /* 008f2ca1 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8f2ca3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2ca1u; recomp_jump(c, 0x8f2ca3u); return;
}
__attribute__((noinline)) void fn_008f2ca3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008f2ca3 MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x8f2ca3u; recomp_jump(c, 0x8f2ca7u); return;
}
__attribute__((noinline)) void fn_008f2ca7(X86 *RECOMP_CTX c) {
    {   /* 008f2ca7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008f2ca9 MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008f2cad MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x8f2cb0u; recomp_jump(c, 0x8f2cbcu); return; }  /* 008f2cb0 JE 0x8f2cbc */
    c->eip = 0x8f2cb0u; recomp_jump(c, 0x8f2cb2u); return;
}
__attribute__((noinline)) void fn_008f2cb2(X86 *RECOMP_CTX c) {
    {   /* 008f2cb2 ADD EAX,0x4 */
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
    {   /* 008f2cb5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2cb6 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8f2cbcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f2cb6u; recomp_jump(c, 0x8f2cbcu); return;
}
__attribute__((noinline)) void fn_008f2cbc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008f2cbc MOV EDX,dword ptr [ESP + 0x34] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 008f2cc0 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 008f2cc4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2cc5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f2cc6 MOV ECX,EBX */
    {   /* 008f2cc8 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2ccdu);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f2cc8u; recomp_jump(c, 0x8f2ccdu); return;
}
__attribute__((noinline)) void fn_008f2ccd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 008f2ccd MOV ECX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 008f2cd0 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 008f2cd3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[1] + 0x4u));  /* 008f2cd5 MOV EBP,dword ptr [ECX + 0x4] */
    c->r[1] = c->r[5];  /* 008f2cd8 MOV ECX,EBP */
    if (c->eflags_zf) { c->eip = 0x8f2cdau; recomp_jump(c, 0x8f2cdfu); return; }  /* 008f2cda JE 0x8f2cdf */
    c->eip = 0x8f2cdau; recomp_jump(c, 0x8f2cdcu); return;
}
__attribute__((noinline)) void fn_008f2cdc(X86 *RECOMP_CTX c) {
    {   /* 008f2cdc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8f2cddu; recomp_jump(c, 0x8f2ce6u); return;  /* 008f2cdd JMP 0x8f2ce6 */
}
__attribute__((noinline)) void fn_008f2cdf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f3ccu);  /* 008f2cdf MOV EDX,dword ptr [0xb4f3cc] */
    {   /* 008f2ce5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8f2ce5u; recomp_jump(c, 0x8f2ce6u); return;
}
__attribute__((noinline)) void fn_008f2ce6(X86 *RECOMP_CTX c) {
    {   /* 008f2ce6 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2cebu);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8f2ce6u; recomp_jump(c, 0x8f2cebu); return;
}
__attribute__((noinline)) void fn_008f2ceb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008f2ceb MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 008f2cef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2cf0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f2cf1 MOV ECX,EBX */
    {   /* 008f2cf3 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2cf8u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x8f2cf3u; recomp_jump(c, 0x8f2cf8u); return;
}
__attribute__((noinline)) void fn_008f2cf8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008f2cf8 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008f2cfb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[7] + 0x5cu));  /* 008f2cfd MOV EBP,dword ptr [EDI + 0x5c] */
    if (!c->eflags_zf) { c->eip = 0x8f2d00u; recomp_jump(c, 0x8f2d0au); return; }  /* 008f2d00 JNE 0x8f2d0a */
    c->eip = 0x8f2d00u; recomp_jump(c, 0x8f2d02u); return;
}
__attribute__((noinline)) void fn_008f2d02(X86 *RECOMP_CTX c) {
    {   /* 008f2d02 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2d07u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8f2d02u; recomp_jump(c, 0x8f2d07u); return;
}
__attribute__((noinline)) void fn_008f2d07(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008f2d07 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8f2d07u; recomp_jump(c, 0x8f2d0au); return;
}
__attribute__((noinline)) void fn_008f2d0a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008f2d0a MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008f2d0d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2d0f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2d10 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2d12 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2d17u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8f2d12u; recomp_jump(c, 0x8f2d17u); return;
}
__attribute__((noinline)) void fn_008f2d17(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008f2d17 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008f2d1a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[7] + 0x60u));  /* 008f2d1c MOV EBP,dword ptr [EDI + 0x60] */
    if (!c->eflags_zf) { c->eip = 0x8f2d1fu; recomp_jump(c, 0x8f2d29u); return; }  /* 008f2d1f JNE 0x8f2d29 */
    c->eip = 0x8f2d1fu; recomp_jump(c, 0x8f2d21u); return;
}
__attribute__((noinline)) void fn_008f2d21(X86 *RECOMP_CTX c) {
    {   /* 008f2d21 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2d26u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8f2d21u; recomp_jump(c, 0x8f2d26u); return;
}
__attribute__((noinline)) void fn_008f2d26(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008f2d26 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8f2d26u; recomp_jump(c, 0x8f2d29u); return;
}
__attribute__((noinline)) void fn_008f2d29(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008f2d29 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008f2d2c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2d2e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2d2f PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2d31 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2d36u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8f2d31u; recomp_jump(c, 0x8f2d36u); return;
}
__attribute__((noinline)) void fn_008f2d36(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008f2d36 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008f2d39 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[7] + 0x64u));  /* 008f2d3b MOV EBP,dword ptr [EDI + 0x64] */
    if (!c->eflags_zf) { c->eip = 0x8f2d3eu; recomp_jump(c, 0x8f2d48u); return; }  /* 008f2d3e JNE 0x8f2d48 */
    c->eip = 0x8f2d3eu; recomp_jump(c, 0x8f2d40u); return;
}
__attribute__((noinline)) void fn_008f2d40(X86 *RECOMP_CTX c) {
    {   /* 008f2d40 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2d45u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8f2d40u; recomp_jump(c, 0x8f2d45u); return;
}
__attribute__((noinline)) void fn_008f2d45(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008f2d45 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8f2d45u; recomp_jump(c, 0x8f2d48u); return;
}
__attribute__((noinline)) void fn_008f2d48(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008f2d48 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008f2d4b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2d4d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2d4e PUSH 0xab */
        uint32_t v_ = 0xabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2d53 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2d58u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8f2d53u; recomp_jump(c, 0x8f2d58u); return;
}
__attribute__((noinline)) void fn_008f2d58(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008f2d58 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008f2d5b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[7] + 0x68u));  /* 008f2d5d MOV EDI,dword ptr [EDI + 0x68] */
    if (!c->eflags_zf) { c->eip = 0x8f2d60u; recomp_jump(c, 0x8f2d6au); return; }  /* 008f2d60 JNE 0x8f2d6a */
    c->eip = 0x8f2d60u; recomp_jump(c, 0x8f2d62u); return;
}
__attribute__((noinline)) void fn_008f2d62(X86 *RECOMP_CTX c) {
    {   /* 008f2d62 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2d67u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8f2d62u; recomp_jump(c, 0x8f2d67u); return;
}
__attribute__((noinline)) void fn_008f2d67(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008f2d67 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8f2d67u; recomp_jump(c, 0x8f2d6au); return;
}
__attribute__((noinline)) void fn_008f2d6a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008f2d6a MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008f2d6d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2d6f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2d70 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2d72 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2d77u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8f2d72u; recomp_jump(c, 0x8f2d77u); return;
}
__attribute__((noinline)) void fn_008f2d77(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 008f2d77 MOV ECX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 008f2d7b MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 008f2d7f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2d80 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008f2d81 MOV ECX,EBX */
    {   /* 008f2d83 CALL 0x87a5d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2d88u);
        recomp_call(c, 0x87a5d0u);
    }
    c->eip = 0x8f2d83u; recomp_jump(c, 0x8f2d88u); return;
}
__attribute__((noinline)) void fn_008f2d88(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x60u));  /* 008f2d88 MOV EBP,dword ptr [ESI + 0x60] */
    {   /* 008f2d8b INC EBP */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 008f2d8c MOV dword ptr [ESP + 0x34],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[5]));  /* 008f2d90 MOV dword ptr [ESI + 0x60],EBP */
    c->r[1] = rd32((c->r[3] + 0x38u));  /* 008f2d93 MOV ECX,dword ptr [EBX + 0x38] */
    c->r[0] = (c->r[4] + 0x34u);  /* 008f2d96 LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 008f2d9a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008f2d9b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x40u);  /* 008f2d9c LEA ECX,dword ptr [EBX + 0x40] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 008f2d9f MOV dword ptr [ESP + 0x28],0x0 */
    {   /* 008f2da7 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2dacu);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x8f2da7u; recomp_jump(c, 0x8f2dacu); return;
}
__attribute__((noinline)) void fn_008f2dac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 008f2dac MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 008f2daf DEC EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 008f2db0 MOV dword ptr [ESP + 0x20],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 008f2db8 MOV dword ptr [ESI + 0x60],EAX */
    {   /* 008f2dbb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x8f2dbcu; recomp_jump(c, 0x8f2dc5u); return; }  /* 008f2dbc JNE 0x8f2dc5 */
    c->eip = 0x8f2dbcu; recomp_jump(c, 0x8f2dbeu); return;
}
__attribute__((noinline)) void fn_008f2dbe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008f2dbe MOV ECX,ESI */
    {   /* 008f2dc0 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2dc5u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8f2dc0u; recomp_jump(c, 0x8f2dc5u); return;
}
__attribute__((noinline)) void fn_008f2dc5(X86 *RECOMP_CTX c) {
    {   /* 008f2dc5 INC dword ptr [EBX + 0x38] */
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
    c->eip = 0x8f2dc5u; recomp_jump(c, 0x8f2dc8u); return;
}
__attribute__((noinline)) void fn_008f2dc8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008f2dc8 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008f2dcc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f2dcd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008f2dce POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008f2dcf MOV dword ptr FS:[0x0],ECX */
    {   /* 008f2dd6 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 008f2dd9 RET 0x10 */
}
__attribute__((noinline)) void fn_008f2de0(X86 *RECOMP_CTX c) {
    {   /* 008f2de0 SUB ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 008f2de3 MOV EAX,dword ptr [ESP + 0x20] */
    fpush(c, (double)rdf32(0xb483f0u));  /* 008f2de7 FLD float ptr [0xb483f0] */
    {   /* 008f2ded ADD EAX,0x128 */
        uint32_t a_ = c->r[0], b_ = 0x128u;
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
    c->r[1] = rd32(c->r[0]);  /* 008f2df2 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 008f2df4 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 008f2df7 MOV EAX,dword ptr [EAX + 0x8] */
    wr32(c->r[4], (uint32_t)(c->r[1]));  /* 008f2dfa MOV dword ptr [ESP],ECX */
    fpush(c, (double)rdf32(c->r[4]));  /* 008f2dfd FLD float ptr [ESP] */
    {   /* 008f2e00 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 008f2e02 MOV dword ptr [ESP + 0x8],EAX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 008f2e06 MOV dword ptr [ESP + 0x4],EDX */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008f2e0a FNSTSW AX */
    {   /* 008f2e0c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x8f2e0fu; recomp_jump(c, 0x8f2e3bu); return; }  /* 008f2e0f JP 0x8f2e3b */
    c->eip = 0x8f2e0fu; recomp_jump(c, 0x8f2e11u); return;
}
__attribute__((noinline)) void fn_008f2e11(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb483f4u));  /* 008f2e11 FLD float ptr [0xb483f4] */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 008f2e17 FLD float ptr [ESP + 0x4] */
    {   /* 008f2e1b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008f2e1d FNSTSW AX */
    {   /* 008f2e1f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x8f2e22u; recomp_jump(c, 0x8f2e3bu); return; }  /* 008f2e22 JP 0x8f2e3b */
    c->eip = 0x8f2e22u; recomp_jump(c, 0x8f2e24u); return;
}
__attribute__((noinline)) void fn_008f2e24(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb483f8u));  /* 008f2e24 FLD float ptr [0xb483f8] */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 008f2e2a FLD float ptr [ESP + 0x8] */
    {   /* 008f2e2e FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008f2e30 FNSTSW AX */
    {   /* 008f2e32 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x8f2e35u; recomp_jump(c, 0x8f2f32u); return; }  /* 008f2e35 JNP 0x8f2f32 */
    c->eip = 0x8f2e35u; recomp_jump(c, 0x8f2e3bu); return;
}
__attribute__((noinline)) void fn_008f2e3b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f365u)) & 0xffu);  /* 008f2e3b MOV AL,byte ptr [0xb4f365] */
    {   /* 008f2e40 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2e42u; recomp_jump(c, 0x8f2e76u); return; }  /* 008f2e42 JE 0x8f2e76 */
    c->eip = 0x8f2e42u; recomp_jump(c, 0x8f2e44u); return;
}
__attribute__((noinline)) void fn_008f2e44(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xb4f369u)) & 0xffu);  /* 008f2e44 MOV CL,byte ptr [0xb4f369] */
    {   /* 008f2e4a TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2e4cu; recomp_jump(c, 0x8f2e56u); return; }  /* 008f2e4c JE 0x8f2e56 */
    c->eip = 0x8f2e4cu; recomp_jump(c, 0x8f2e4eu); return;
}
__attribute__((noinline)) void fn_008f2e4e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb4f868u));  /* 008f2e4e FLD float ptr [0xb4f868] */
    c->eip = 0x8f2e54u; recomp_jump(c, 0x8f2e5cu); return;  /* 008f2e54 JMP 0x8f2e5c */
}
__attribute__((noinline)) void fn_008f2e56(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb4f864u));  /* 008f2e56 FLD float ptr [0xb4f864] */
    c->eip = 0x8f2e56u; recomp_jump(c, 0x8f2e5cu); return;
}
__attribute__((noinline)) void fn_008f2e5c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[4]));  /* 008f2e5c FLD float ptr [ESP] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 008f2e5f FMUL ST1 */
    {   /* 008f2e61 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 008f2e64 FLD float ptr [ESP + 0x4] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 008f2e68 FMUL ST1 */
    {   /* 008f2e6a FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 008f2e6e FMUL float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 008f2e72 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x8f2e72u; recomp_jump(c, 0x8f2e76u); return;
}
__attribute__((noinline)) void fn_008f2e76(X86 *RECOMP_CTX c) {
    {   /* 008f2e76 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(c->r[4]));  /* 008f2e78 FLD float ptr [ESP] */
    c->r[1] = rd32(0xb52290u);  /* 008f2e7b MOV ECX,dword ptr [0xb52290] */
    c->r[2] = rd32(0xb52294u);  /* 008f2e81 MOV EDX,dword ptr [0xb52294] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 008f2e87 MOV dword ptr [ESP + 0xc],ECX */
    {   /* 008f2e8b FADD float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[1] = rd32(0xb52298u);  /* 008f2e8f MOV ECX,dword ptr [0xb52298] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 008f2e95 MOV dword ptr [ESP + 0x10],EDX */
    {   /* 008f2e99 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 008f2e9d FLD float ptr [ESP + 0x4] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 008f2ea1 MOV dword ptr [ESP + 0x14],ECX */
    {   /* 008f2ea5 FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[1] = rd32(0xb5229cu);  /* 008f2ea9 MOV ECX,dword ptr [0xb5229c] */
    {   /* 008f2eaf FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 008f2ebb FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { c->eip = 0x8f2ebfu; recomp_jump(c, 0x8f2f0cu); return; }  /* 008f2ebf JNE 0x8f2f0c */
    c->eip = 0x8f2ebfu; recomp_jump(c, 0x8f2ec1u); return;
}
__attribute__((noinline)) void fn_008f2ec1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 008f2ec1 FLD float ptr [ESP + 0xc] */
    {   /* 008f2ec5 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008f2ecb FNSTSW AX */
    {   /* 008f2ecd TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x8f2ed0u; recomp_jump(c, 0x8f2edau); return; }  /* 008f2ed0 JNP 0x8f2eda */
    c->eip = 0x8f2ed0u; recomp_jump(c, 0x8f2ed2u); return;
}
__attribute__((noinline)) void fn_008f2ed2(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x3f800000u));  /* 008f2ed2 MOV dword ptr [ESP + 0xc],0x3f800000 */
    c->eip = 0x8f2ed2u; recomp_jump(c, 0x8f2edau); return;
}
__attribute__((noinline)) void fn_008f2eda(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 008f2eda FLD float ptr [ESP + 0x10] */
    {   /* 008f2ede FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008f2ee4 FNSTSW AX */
    {   /* 008f2ee6 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x8f2ee9u; recomp_jump(c, 0x8f2ef3u); return; }  /* 008f2ee9 JNP 0x8f2ef3 */
    c->eip = 0x8f2ee9u; recomp_jump(c, 0x8f2eebu); return;
}
__attribute__((noinline)) void fn_008f2eeb(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 008f2eeb MOV dword ptr [ESP + 0x10],0x3f800000 */
    c->eip = 0x8f2eebu; recomp_jump(c, 0x8f2ef3u); return;
}
__attribute__((noinline)) void fn_008f2ef3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 008f2ef3 FLD float ptr [ESP + 0x14] */
    {   /* 008f2ef7 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008f2efd FNSTSW AX */
    {   /* 008f2eff TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x8f2f02u; recomp_jump(c, 0x8f2f0cu); return; }  /* 008f2f02 JNP 0x8f2f0c */
    c->eip = 0x8f2f02u; recomp_jump(c, 0x8f2f04u); return;
}
__attribute__((noinline)) void fn_008f2f04(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 008f2f04 MOV dword ptr [ESP + 0x14],0x3f800000 */
    c->eip = 0x8f2f04u; recomp_jump(c, 0x8f2f0cu); return;
}
__attribute__((noinline)) void fn_008f2f0c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 008f2f0c MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 008f2f10 SUB ESP,0x10 */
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
    c->r[2] = c->r[4];  /* 008f2f13 MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 008f2f15 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 008f2f17 MOV EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 008f2f1b MOV dword ptr [EDX + 0x4],EAX */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 008f2f1e MOV EAX,dword ptr [ESP + 0x24] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 008f2f22 MOV dword ptr [EDX + 0x8],EAX */
    {   /* 008f2f25 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 008f2f27 MOV dword ptr [EDX + 0xc],ECX */
    {   /* 008f2f2a CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2f2fu);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f2f2au; recomp_jump(c, 0x8f2f2fu); return;
}
__attribute__((noinline)) void fn_008f2f2f(X86 *RECOMP_CTX c) {
    {   /* 008f2f2f ADD ESP,0x14 */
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
    c->eip = 0x8f2f2fu; recomp_jump(c, 0x8f2f32u); return;
}
__attribute__((noinline)) void fn_008f2f32(X86 *RECOMP_CTX c) {
    {   /* 008f2f32 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008f2f35 RET 0x4 */
}
__attribute__((noinline)) void fn_008f2f40(X86 *RECOMP_CTX c) {
    {   /* 008f2f40 SUB ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 008f2f43 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 008f2f47 ADD EAX,0x128 */
        uint32_t a_ = c->r[0], b_ = 0x128u;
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
    c->r[1] = rd32(c->r[0]);  /* 008f2f4c MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 008f2f4e MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 008f2f51 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 008f2f54 MOV dword ptr [ESP + 0x8],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f365u)) & 0xffu);  /* 008f2f58 MOV AL,byte ptr [0xb4f365] */
    {   /* 008f2f5d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[4], (uint32_t)(c->r[1]));  /* 008f2f5f MOV dword ptr [ESP],ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 008f2f62 MOV dword ptr [ESP + 0x4],EDX */
    if (c->eflags_zf) { c->eip = 0x8f2f66u; recomp_jump(c, 0x8f2f97u); return; }  /* 008f2f66 JE 0x8f2f97 */
    c->eip = 0x8f2f66u; recomp_jump(c, 0x8f2f68u); return;
}
__attribute__((noinline)) void fn_008f2f68(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f369u)) & 0xffu);  /* 008f2f68 MOV AL,byte ptr [0xb4f369] */
    {   /* 008f2f6d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2f6fu; recomp_jump(c, 0x8f2f79u); return; }  /* 008f2f6f JE 0x8f2f79 */
    c->eip = 0x8f2f6fu; recomp_jump(c, 0x8f2f71u); return;
}
__attribute__((noinline)) void fn_008f2f71(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb4f868u));  /* 008f2f71 FLD float ptr [0xb4f868] */
    c->eip = 0x8f2f77u; recomp_jump(c, 0x8f2f7fu); return;  /* 008f2f77 JMP 0x8f2f7f */
}
__attribute__((noinline)) void fn_008f2f79(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb4f864u));  /* 008f2f79 FLD float ptr [0xb4f864] */
    c->eip = 0x8f2f79u; recomp_jump(c, 0x8f2f7fu); return;
}
__attribute__((noinline)) void fn_008f2f7f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[4]));  /* 008f2f7f FLD float ptr [ESP] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 008f2f82 FMUL ST1 */
    {   /* 008f2f84 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 008f2f87 FLD float ptr [ESP + 0x4] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 008f2f8b FMUL ST1 */
    {   /* 008f2f8d FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 008f2f91 FMUL float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->eip = 0x8f2f95u; recomp_jump(c, 0x8f2f9bu); return;  /* 008f2f95 JMP 0x8f2f9b */
}
__attribute__((noinline)) void fn_008f2f97(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 008f2f97 FLD float ptr [ESP + 0x8] */
    c->eip = 0x8f2f97u; recomp_jump(c, 0x8f2f9bu); return;
}
__attribute__((noinline)) void fn_008f2f9b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[4]);  /* 008f2f9b MOV ECX,dword ptr [ESP] */
    {   /* 008f2f9e FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 008f2fa2 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 008f2fa6 SUB ESP,0x10 */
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
    c->r[0] = c->r[4];  /* 008f2fa9 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 008f2fab MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 008f2fad MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 008f2fb0 MOV dword ptr [ESP + 0x1c],ECX */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 008f2fb4 MOV ECX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 008f2fb8 MOV dword ptr [ESP + 0x20],EDX */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3f800000u));  /* 008f2fbc MOV dword ptr [ESP + 0x28],0x3f800000 */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 008f2fc4 MOV EDX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 008f2fc8 MOV dword ptr [EAX + 0x8],ECX */
    {   /* 008f2fcb PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 008f2fcd MOV dword ptr [EAX + 0xc],EDX */
    {   /* 008f2fd0 CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f2fd5u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8f2fd0u; recomp_jump(c, 0x8f2fd5u); return;
}
__attribute__((noinline)) void fn_008f2fd5(X86 *RECOMP_CTX c) {
    {   /* 008f2fd5 ADD ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008f2fd8 RET 0x4 */
}
__attribute__((noinline)) void fn_008f2fe0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 008f2fe0 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 008f2fe4 SUB ESP,0x20 */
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
    {   /* 008f2fe7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f2fe9u; recomp_jump(c, 0x8f3132u); return; }  /* 008f2fe9 JE 0x8f3132 */
    c->eip = 0x8f2fe9u; recomp_jump(c, 0x8f2fefu); return;
}
__attribute__((noinline)) void fn_008f2fef(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x180u)));  /* 008f2fef FLD float ptr [ECX + 0x180] */
    fpush(c, (double)rdf32((c->r[1] + 0x184u)));  /* 008f2ff5 FLD float ptr [ECX + 0x184] */
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f2ffb FLD float ptr [0xa60f94] */
    fpush_st(c, 1);  /* 008f3001 FLD ST1 */
    {   /* 008f3003 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008f3005 FNSTSW AX */
    {   /* 008f3007 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x8f300au; recomp_jump(c, 0x8f309du); return; }  /* 008f300a JP 0x8f309d */
    c->eip = 0x8f300au; recomp_jump(c, 0x8f3010u); return;
}
__attribute__((noinline)) void fn_008f3010(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008f3010 FLD float ptr [0xa60f94] */
    fpush_st(c, 2);  /* 008f3016 FLD ST2 */
    {   /* 008f3018 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008f301a FNSTSW AX */
    {   /* 008f301c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x8f301fu; recomp_jump(c, 0x8f309du); return; }  /* 008f301f JP 0x8f309d */
    c->eip = 0x8f301fu; recomp_jump(c, 0x8f3021u); return;
}
__attribute__((noinline)) void fn_008f3021(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x48f42400u));  /* 008f3021 MOV dword ptr [ESP],0x48f42400 */
    fdrop(c);  /* 008f3028 FSTP ST0 */
    c->r[0] = rd32(c->r[4]);  /* 008f302a MOV EAX,dword ptr [ESP] */
    fdrop(c);  /* 008f302d FSTP ST0 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x0u));  /* 008f302f MOV dword ptr [ESP + 0x4],0x0 */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 008f3037 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(0xb52430u, (uint32_t)(c->r[0]));  /* 008f303b MOV dword ptr [0xb52430],EAX */
    wr32(0xb52434u, (uint32_t)(c->r[1]));  /* 008f3040 MOV dword ptr [0xb52434],ECX */
    c->r[1] = rd32(0xacf820u);  /* 008f3046 MOV ECX,dword ptr [0xacf820] */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 008f304c MOV dword ptr [ESP + 0x8],0x0 */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 008f3054 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 008f3058 MOV dword ptr [ESP + 0xc],0x0 */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 008f3060 MOV EAX,dword ptr [ESP + 0xc] */
    wr32(0xb52438u, (uint32_t)(c->r[2]));  /* 008f3064 MOV dword ptr [0xb52438],EDX */
    c->r[2] = rd32(0xacf824u);  /* 008f306a MOV EDX,dword ptr [0xacf824] */
    wr32(0xb5243cu, (uint32_t)(c->r[0]));  /* 008f3070 MOV dword ptr [0xb5243c],EAX */
    c->r[0] = rd32(0xacf828u);  /* 008f3075 MOV EAX,dword ptr [0xacf828] */
    wr32(0xb52440u, (uint32_t)(c->r[1]));  /* 008f307a MOV dword ptr [0xb52440],ECX */
    c->r[1] = rd32(0xacf82cu);  /* 008f3080 MOV ECX,dword ptr [0xacf82c] */
    wr32(0xb52444u, (uint32_t)(c->r[2]));  /* 008f3086 MOV dword ptr [0xb52444],EDX */
    wr32(0xb52448u, (uint32_t)(c->r[0]));  /* 008f308c MOV dword ptr [0xb52448],EAX */
    wr32(0xb5244cu, (uint32_t)(c->r[1]));  /* 008f3091 MOV dword ptr [0xb5244c],ECX */
    {   /* 008f3097 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008f309a RET 0x4 */
}
__attribute__((noinline)) void fn_008f309d(X86 *RECOMP_CTX c) {
    {   /* 008f309d ADD ECX,0x108 */
        uint32_t a_ = c->r[1], b_ = 0x108u;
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
    wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));  /* 008f30a3 FST float ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[1]);  /* 008f30a7 MOV EDX,dword ptr [ECX] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 008f30a9 FSUB ST1 */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 008f30ab MOV EAX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 008f30ae MOV ECX,dword ptr [ECX + 0x8] */
    wr32(c->r[4], (uint32_t)(c->r[2]));  /* 008f30b1 MOV dword ptr [ESP],EDX */
    {   /* 008f30b4 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 008f30b8 MOV EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 008f30bc MOV dword ptr [ESP + 0x4],EAX */
    fdrop(c);  /* 008f30c0 FSTP ST0 */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 008f30c2 MOV EAX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 008f30c6 MOV dword ptr [ESP + 0x8],ECX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 008f30ca MOV dword ptr [ESP + 0x18],0x0 */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008f30d2 MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 008f30d6 MOV dword ptr [ESP + 0x1c],0x0 */
    wr32(0xb52430u, (uint32_t)(c->r[2]));  /* 008f30de MOV dword ptr [0xb52430],EDX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 008f30e4 MOV EDX,dword ptr [ESP + 0x1c] */
    wr32(0xb52434u, (uint32_t)(c->r[0]));  /* 008f30e8 MOV dword ptr [0xb52434],EAX */
    c->r[0] = rd32(c->r[4]);  /* 008f30ed MOV EAX,dword ptr [ESP] */
    wr32(0xb52438u, (uint32_t)(c->r[1]));  /* 008f30f0 MOV dword ptr [0xb52438],ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 008f30f6 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(0xb5243cu, (uint32_t)(c->r[2]));  /* 008f30fa MOV dword ptr [0xb5243c],EDX */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 008f3100 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008f3104 MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 008f3108 MOV dword ptr [ESP + 0x1c],0x0 */
    wr32(0xb52440u, (uint32_t)(c->r[0]));  /* 008f3110 MOV dword ptr [0xb52440],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 008f3115 MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 008f3119 MOV dword ptr [ESP + 0x14],ECX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 008f311d MOV dword ptr [ESP + 0x18],EDX */
    wr32(0xb52444u, (uint32_t)(c->r[1]));  /* 008f3121 MOV dword ptr [0xb52444],ECX */
    wr32(0xb52448u, (uint32_t)(c->r[2]));  /* 008f3127 MOV dword ptr [0xb52448],EDX */
    wr32(0xb5244cu, (uint32_t)(c->r[0]));  /* 008f312d MOV dword ptr [0xb5244c],EAX */
    c->eip = 0x8f312du; recomp_jump(c, 0x8f3132u); return;
}
__attribute__((noinline)) void fn_008f3132(X86 *RECOMP_CTX c) {
    {   /* 008f3132 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008f3135 RET 0x4 */
}
__attribute__((noinline)) void fn_008f3140(X86 *RECOMP_CTX c) {
    {   /* 008f3140 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 008f3141 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 008f3145 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f3147u; recomp_jump(c, 0x8f3167u); return; }  /* 008f3147 JE 0x8f3167 */
    c->eip = 0x8f3147u; recomp_jump(c, 0x8f3149u); return;
}
__attribute__((noinline)) void fn_008f3149(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 008f3149 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 008f314d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f314fu; recomp_jump(c, 0x8f3167u); return; }  /* 008f314f JE 0x8f3167 */
    c->eip = 0x8f314fu; recomp_jump(c, 0x8f3151u); return;
}
__attribute__((noinline)) void fn_008f3151(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f529u)) & 0xffu);  /* 008f3151 MOV AL,byte ptr [0xb4f529] */
    {   /* 008f3156 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f3158u; recomp_jump(c, 0x8f3167u); return; }  /* 008f3158 JE 0x8f3167 */
    c->eip = 0x8f3158u; recomp_jump(c, 0x8f315au); return;
}
__attribute__((noinline)) void fn_008f315a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 008f315a MOV EAX,dword ptr [ECX] */
    {   /* 008f315c CALL dword ptr [EAX + 0x78] */
        uint32_t t_ = rd32((c->r[0] + 0x78u));
        c->r[4] -= 4; wr32(c->r[4], 0x8f315fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f315cu; recomp_jump(c, 0x8f315fu); return;
}
__attribute__((noinline)) void fn_008f315f(X86 *RECOMP_CTX c) {
    {   /* 008f315f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f3160 MOV ECX,ESI */
    {   /* 008f3162 CALL 0x6d6370 */
        c->r[4] -= 4; wr32(c->r[4], 0x8f3167u);
        recomp_call(c, 0x6d6370u);
    }
    c->eip = 0x8f3162u; recomp_jump(c, 0x8f3167u); return;
}
__attribute__((noinline)) void fn_008f3167(X86 *RECOMP_CTX c) {
    {   /* 008f3167 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 008f3168 RET 0x8 */
}
__attribute__((noinline)) void fn_008f3170(X86 *RECOMP_CTX c) {
    {   /* 008f3170 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 008f3171 MOV ESI,dword ptr [ESP + 0x8] */
    c->r[0] = rd32(c->r[6]);  /* 008f3175 MOV EAX,dword ptr [ESI] */
    {   /* 008f3177 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008f3178 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008f317c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f317d MOV ECX,ESI */
    {   /* 008f317f CALL dword ptr [EAX + 0x8c] */
        uint32_t t_ = rd32((c->r[0] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x8f3185u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f317fu; recomp_jump(c, 0x8f3185u); return;
}
__attribute__((noinline)) void fn_008f3185(X86 *RECOMP_CTX c) {
    {   /* 008f3185 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8f3187u; recomp_jump(c, 0x8f3199u); return; }  /* 008f3187 JE 0x8f3199 */
    c->eip = 0x8f3187u; recomp_jump(c, 0x8f3189u); return;
}
__attribute__((noinline)) void fn_008f3189(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008f3189 MOV EDX,dword ptr [ESI] */
    {   /* 008f318b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008f318c MOV ECX,ESI */
    {   /* 008f318e CALL dword ptr [EDX + 0x8c] */
        uint32_t t_ = rd32((c->r[2] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x8f3194u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8f318eu; recomp_jump(c, 0x8f3194u); return;
}
__attribute__((noinline)) void fn_008f3194(X86 *RECOMP_CTX c) {
    {   /* 008f3194 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f3195 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 008f3196 RET 0x8 */
}
__attribute__((noinline)) void fn_008f3199(X86 *RECOMP_CTX c) {
    {   /* 008f3199 TEST dword ptr [ESI + 0x180],0x80 */
        uint32_t r_ = (rd32((c->r[6] + 0x180u)) & 0x80u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xb4f400u);  /* 008f31a3 MOV EAX,dword ptr [0xb4f400] */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x8f31a8u; recomp_jump(c, 0x8f31afu); return; }  /* 008f31a8 JA 0x8f31af */
    c->eip = 0x8f31a8u; recomp_jump(c, 0x8f31aau); return;
}
__attribute__((noinline)) void fn_008f31aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f3d8u);  /* 008f31aa MOV EAX,dword ptr [0xb4f3d8] */
    c->eip = 0x8f31aau; recomp_jump(c, 0x8f31afu); return;
}
__attribute__((noinline)) void fn_008f31af(X86 *RECOMP_CTX c) {
    {   /* 008f31af POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008f31b0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 008f31b1 RET 0x8 */
}
bool unit_008f0037(X86* c, uint32_t va) {
    switch (va) {
    case 0x8f0037: fn_008f0037(c); return true;
    case 0x8f007d: fn_008f007d(c); return true;
    case 0x8f00c0: fn_008f00c0(c); return true;
    case 0x8f0103: fn_008f0103(c); return true;
    case 0x8f010c: fn_008f010c(c); return true;
    case 0x8f0115: fn_008f0115(c); return true;
    case 0x8f0118: fn_008f0118(c); return true;
    case 0x8f0139: fn_008f0139(c); return true;
    case 0x8f0145: fn_008f0145(c); return true;
    case 0x8f0147: fn_008f0147(c); return true;
    case 0x8f014f: fn_008f014f(c); return true;
    case 0x8f0153: fn_008f0153(c); return true;
    case 0x8f0188: fn_008f0188(c); return true;
    case 0x8f019c: fn_008f019c(c); return true;
    case 0x8f01a3: fn_008f01a3(c); return true;
    case 0x8f01e0: fn_008f01e0(c); return true;
    case 0x8f0229: fn_008f0229(c); return true;
    case 0x8f0235: fn_008f0235(c); return true;
    case 0x8f0246: fn_008f0246(c); return true;
    case 0x8f025b: fn_008f025b(c); return true;
    case 0x8f025d: fn_008f025d(c); return true;
    case 0x8f0270: fn_008f0270(c); return true;
    case 0x8f0274: fn_008f0274(c); return true;
    case 0x8f027e: fn_008f027e(c); return true;
    case 0x8f0282: fn_008f0282(c); return true;
    case 0x8f0286: fn_008f0286(c); return true;
    case 0x8f028e: fn_008f028e(c); return true;
    case 0x8f0295: fn_008f0295(c); return true;
    case 0x8f029f: fn_008f029f(c); return true;
    case 0x8f02b2: fn_008f02b2(c); return true;
    case 0x8f02bb: fn_008f02bb(c); return true;
    case 0x8f02bf: fn_008f02bf(c); return true;
    case 0x8f02c9: fn_008f02c9(c); return true;
    case 0x8f02cd: fn_008f02cd(c); return true;
    case 0x8f02d1: fn_008f02d1(c); return true;
    case 0x8f02d9: fn_008f02d9(c); return true;
    case 0x8f02e0: fn_008f02e0(c); return true;
    case 0x8f02ea: fn_008f02ea(c); return true;
    case 0x8f02f9: fn_008f02f9(c); return true;
    case 0x8f030d: fn_008f030d(c); return true;
    case 0x8f031a: fn_008f031a(c); return true;
    case 0x8f0329: fn_008f0329(c); return true;
    case 0x8f0330: fn_008f0330(c); return true;
    case 0x8f0334: fn_008f0334(c); return true;
    case 0x8f033e: fn_008f033e(c); return true;
    case 0x8f0342: fn_008f0342(c); return true;
    case 0x8f034a: fn_008f034a(c); return true;
    case 0x8f0351: fn_008f0351(c); return true;
    case 0x8f0355: fn_008f0355(c); return true;
    case 0x8f035f: fn_008f035f(c); return true;
    case 0x8f0363: fn_008f0363(c); return true;
    case 0x8f0367: fn_008f0367(c); return true;
    case 0x8f036f: fn_008f036f(c); return true;
    case 0x8f0376: fn_008f0376(c); return true;
    case 0x8f0380: fn_008f0380(c); return true;
    case 0x8f0389: fn_008f0389(c); return true;
    case 0x8f03b1: fn_008f03b1(c); return true;
    case 0x8f03c2: fn_008f03c2(c); return true;
    case 0x8f03c9: fn_008f03c9(c); return true;
    case 0x8f03f0: fn_008f03f0(c); return true;
    case 0x8f0439: fn_008f0439(c); return true;
    case 0x8f0445: fn_008f0445(c); return true;
    case 0x8f0456: fn_008f0456(c); return true;
    case 0x8f046b: fn_008f046b(c); return true;
    case 0x8f046d: fn_008f046d(c); return true;
    case 0x8f0480: fn_008f0480(c); return true;
    case 0x8f0484: fn_008f0484(c); return true;
    case 0x8f048e: fn_008f048e(c); return true;
    case 0x8f0492: fn_008f0492(c); return true;
    case 0x8f0496: fn_008f0496(c); return true;
    case 0x8f049e: fn_008f049e(c); return true;
    case 0x8f04a5: fn_008f04a5(c); return true;
    case 0x8f04af: fn_008f04af(c); return true;
    case 0x8f04c2: fn_008f04c2(c); return true;
    case 0x8f04cb: fn_008f04cb(c); return true;
    case 0x8f04cf: fn_008f04cf(c); return true;
    case 0x8f04d9: fn_008f04d9(c); return true;
    case 0x8f04dd: fn_008f04dd(c); return true;
    case 0x8f04e1: fn_008f04e1(c); return true;
    case 0x8f04e9: fn_008f04e9(c); return true;
    case 0x8f04f0: fn_008f04f0(c); return true;
    case 0x8f04fa: fn_008f04fa(c); return true;
    case 0x8f0509: fn_008f0509(c); return true;
    case 0x8f051d: fn_008f051d(c); return true;
    case 0x8f052a: fn_008f052a(c); return true;
    case 0x8f0539: fn_008f0539(c); return true;
    case 0x8f0540: fn_008f0540(c); return true;
    case 0x8f0544: fn_008f0544(c); return true;
    case 0x8f054e: fn_008f054e(c); return true;
    case 0x8f0552: fn_008f0552(c); return true;
    case 0x8f055a: fn_008f055a(c); return true;
    case 0x8f0561: fn_008f0561(c); return true;
    case 0x8f0565: fn_008f0565(c); return true;
    case 0x8f056f: fn_008f056f(c); return true;
    case 0x8f0573: fn_008f0573(c); return true;
    case 0x8f0577: fn_008f0577(c); return true;
    case 0x8f057f: fn_008f057f(c); return true;
    case 0x8f0586: fn_008f0586(c); return true;
    case 0x8f0590: fn_008f0590(c); return true;
    case 0x8f0599: fn_008f0599(c); return true;
    case 0x8f05c1: fn_008f05c1(c); return true;
    case 0x8f05d2: fn_008f05d2(c); return true;
    case 0x8f05d9: fn_008f05d9(c); return true;
    case 0x8f0600: fn_008f0600(c); return true;
    case 0x8f0644: fn_008f0644(c); return true;
    case 0x8f0657: fn_008f0657(c); return true;
    case 0x8f065b: fn_008f065b(c); return true;
    case 0x8f0665: fn_008f0665(c); return true;
    case 0x8f0669: fn_008f0669(c); return true;
    case 0x8f066d: fn_008f066d(c); return true;
    case 0x8f0675: fn_008f0675(c); return true;
    case 0x8f067c: fn_008f067c(c); return true;
    case 0x8f0686: fn_008f0686(c); return true;
    case 0x8f06a6: fn_008f06a6(c); return true;
    case 0x8f06af: fn_008f06af(c); return true;
    case 0x8f06b3: fn_008f06b3(c); return true;
    case 0x8f06bd: fn_008f06bd(c); return true;
    case 0x8f06c1: fn_008f06c1(c); return true;
    case 0x8f06c5: fn_008f06c5(c); return true;
    case 0x8f06cd: fn_008f06cd(c); return true;
    case 0x8f06d4: fn_008f06d4(c); return true;
    case 0x8f06de: fn_008f06de(c); return true;
    case 0x8f06ed: fn_008f06ed(c); return true;
    case 0x8f0701: fn_008f0701(c); return true;
    case 0x8f070e: fn_008f070e(c); return true;
    case 0x8f071d: fn_008f071d(c); return true;
    case 0x8f0724: fn_008f0724(c); return true;
    case 0x8f0728: fn_008f0728(c); return true;
    case 0x8f0732: fn_008f0732(c); return true;
    case 0x8f0736: fn_008f0736(c); return true;
    case 0x8f073e: fn_008f073e(c); return true;
    case 0x8f0745: fn_008f0745(c); return true;
    case 0x8f0749: fn_008f0749(c); return true;
    case 0x8f0753: fn_008f0753(c); return true;
    case 0x8f0757: fn_008f0757(c); return true;
    case 0x8f075b: fn_008f075b(c); return true;
    case 0x8f0763: fn_008f0763(c); return true;
    case 0x8f076a: fn_008f076a(c); return true;
    case 0x8f0774: fn_008f0774(c); return true;
    case 0x8f077d: fn_008f077d(c); return true;
    case 0x8f07a5: fn_008f07a5(c); return true;
    case 0x8f07b6: fn_008f07b6(c); return true;
    case 0x8f07bd: fn_008f07bd(c); return true;
    case 0x8f07e0: fn_008f07e0(c); return true;
    case 0x8f082b: fn_008f082b(c); return true;
    case 0x8f0834: fn_008f0834(c); return true;
    case 0x8f0838: fn_008f0838(c); return true;
    case 0x8f0842: fn_008f0842(c); return true;
    case 0x8f0846: fn_008f0846(c); return true;
    case 0x8f084a: fn_008f084a(c); return true;
    case 0x8f0852: fn_008f0852(c); return true;
    case 0x8f0859: fn_008f0859(c); return true;
    case 0x8f0863: fn_008f0863(c); return true;
    case 0x8f0870: fn_008f0870(c); return true;
    case 0x8f0887: fn_008f0887(c); return true;
    case 0x8f0890: fn_008f0890(c); return true;
    case 0x8f0894: fn_008f0894(c); return true;
    case 0x8f089e: fn_008f089e(c); return true;
    case 0x8f08a2: fn_008f08a2(c); return true;
    case 0x8f08a6: fn_008f08a6(c); return true;
    case 0x8f08ae: fn_008f08ae(c); return true;
    case 0x8f08b5: fn_008f08b5(c); return true;
    case 0x8f08bf: fn_008f08bf(c); return true;
    case 0x8f08ca: fn_008f08ca(c); return true;
    case 0x8f08e5: fn_008f08e5(c); return true;
    case 0x8f08e9: fn_008f08e9(c); return true;
    case 0x8f08f3: fn_008f08f3(c); return true;
    case 0x8f08f7: fn_008f08f7(c); return true;
    case 0x8f08fb: fn_008f08fb(c); return true;
    case 0x8f0903: fn_008f0903(c); return true;
    case 0x8f0909: fn_008f0909(c); return true;
    case 0x8f0913: fn_008f0913(c); return true;
    case 0x8f0927: fn_008f0927(c); return true;
    case 0x8f092b: fn_008f092b(c); return true;
    case 0x8f0935: fn_008f0935(c); return true;
    case 0x8f0939: fn_008f0939(c); return true;
    case 0x8f093d: fn_008f093d(c); return true;
    case 0x8f0945: fn_008f0945(c); return true;
    case 0x8f094c: fn_008f094c(c); return true;
    case 0x8f0956: fn_008f0956(c); return true;
    case 0x8f0963: fn_008f0963(c); return true;
    case 0x8f0969: fn_008f0969(c); return true;
    case 0x8f0978: fn_008f0978(c); return true;
    case 0x8f097e: fn_008f097e(c); return true;
    case 0x8f0984: fn_008f0984(c); return true;
    case 0x8f09bb: fn_008f09bb(c); return true;
    case 0x8f09c7: fn_008f09c7(c); return true;
    case 0x8f09cd: fn_008f09cd(c); return true;
    case 0x8f09dc: fn_008f09dc(c); return true;
    case 0x8f09e2: fn_008f09e2(c); return true;
    case 0x8f09e8: fn_008f09e8(c); return true;
    case 0x8f0a1f: fn_008f0a1f(c); return true;
    case 0x8f0a2a: fn_008f0a2a(c); return true;
    case 0x8f0a52: fn_008f0a52(c); return true;
    case 0x8f0a63: fn_008f0a63(c); return true;
    case 0x8f0a6a: fn_008f0a6a(c); return true;
    case 0x8f0a6d: fn_008f0a6d(c); return true;
    case 0x8f0a82: fn_008f0a82(c); return true;
    case 0x8f0a91: fn_008f0a91(c); return true;
    case 0x8f0a97: fn_008f0a97(c); return true;
    case 0x8f0aa6: fn_008f0aa6(c); return true;
    case 0x8f0ab1: fn_008f0ab1(c); return true;
    case 0x8f0ac0: fn_008f0ac0(c); return true;
    case 0x8f0ac6: fn_008f0ac6(c); return true;
    case 0x8f0ad5: fn_008f0ad5(c); return true;
    case 0x8f0ae0: fn_008f0ae0(c); return true;
    case 0x8f0b2b: fn_008f0b2b(c); return true;
    case 0x8f0b34: fn_008f0b34(c); return true;
    case 0x8f0b38: fn_008f0b38(c); return true;
    case 0x8f0b42: fn_008f0b42(c); return true;
    case 0x8f0b46: fn_008f0b46(c); return true;
    case 0x8f0b4a: fn_008f0b4a(c); return true;
    case 0x8f0b52: fn_008f0b52(c); return true;
    case 0x8f0b59: fn_008f0b59(c); return true;
    case 0x8f0b63: fn_008f0b63(c); return true;
    case 0x8f0b70: fn_008f0b70(c); return true;
    case 0x8f0b87: fn_008f0b87(c); return true;
    case 0x8f0b90: fn_008f0b90(c); return true;
    case 0x8f0b94: fn_008f0b94(c); return true;
    case 0x8f0b9e: fn_008f0b9e(c); return true;
    case 0x8f0ba2: fn_008f0ba2(c); return true;
    case 0x8f0ba6: fn_008f0ba6(c); return true;
    case 0x8f0bae: fn_008f0bae(c); return true;
    case 0x8f0bb5: fn_008f0bb5(c); return true;
    case 0x8f0bbf: fn_008f0bbf(c); return true;
    case 0x8f0bca: fn_008f0bca(c); return true;
    case 0x8f0be5: fn_008f0be5(c); return true;
    case 0x8f0be9: fn_008f0be9(c); return true;
    case 0x8f0bf3: fn_008f0bf3(c); return true;
    case 0x8f0bf7: fn_008f0bf7(c); return true;
    case 0x8f0bfb: fn_008f0bfb(c); return true;
    case 0x8f0c03: fn_008f0c03(c); return true;
    case 0x8f0c09: fn_008f0c09(c); return true;
    case 0x8f0c13: fn_008f0c13(c); return true;
    case 0x8f0c27: fn_008f0c27(c); return true;
    case 0x8f0c2b: fn_008f0c2b(c); return true;
    case 0x8f0c35: fn_008f0c35(c); return true;
    case 0x8f0c39: fn_008f0c39(c); return true;
    case 0x8f0c3d: fn_008f0c3d(c); return true;
    case 0x8f0c45: fn_008f0c45(c); return true;
    case 0x8f0c4c: fn_008f0c4c(c); return true;
    case 0x8f0c56: fn_008f0c56(c); return true;
    case 0x8f0c63: fn_008f0c63(c); return true;
    case 0x8f0c69: fn_008f0c69(c); return true;
    case 0x8f0c78: fn_008f0c78(c); return true;
    case 0x8f0c7e: fn_008f0c7e(c); return true;
    case 0x8f0c84: fn_008f0c84(c); return true;
    case 0x8f0cbb: fn_008f0cbb(c); return true;
    case 0x8f0cc7: fn_008f0cc7(c); return true;
    case 0x8f0ccd: fn_008f0ccd(c); return true;
    case 0x8f0cdc: fn_008f0cdc(c); return true;
    case 0x8f0ce2: fn_008f0ce2(c); return true;
    case 0x8f0ce8: fn_008f0ce8(c); return true;
    case 0x8f0d1f: fn_008f0d1f(c); return true;
    case 0x8f0d2a: fn_008f0d2a(c); return true;
    case 0x8f0d52: fn_008f0d52(c); return true;
    case 0x8f0d63: fn_008f0d63(c); return true;
    case 0x8f0d6a: fn_008f0d6a(c); return true;
    case 0x8f0d6d: fn_008f0d6d(c); return true;
    case 0x8f0d82: fn_008f0d82(c); return true;
    case 0x8f0d91: fn_008f0d91(c); return true;
    case 0x8f0d97: fn_008f0d97(c); return true;
    case 0x8f0da6: fn_008f0da6(c); return true;
    case 0x8f0db1: fn_008f0db1(c); return true;
    case 0x8f0dc0: fn_008f0dc0(c); return true;
    case 0x8f0dc6: fn_008f0dc6(c); return true;
    case 0x8f0dd5: fn_008f0dd5(c); return true;
    case 0x8f0de0: fn_008f0de0(c); return true;
    case 0x8f0e27: fn_008f0e27(c); return true;
    case 0x8f0e32: fn_008f0e32(c); return true;
    case 0x8f0e36: fn_008f0e36(c); return true;
    case 0x8f0e40: fn_008f0e40(c); return true;
    case 0x8f0e44: fn_008f0e44(c); return true;
    case 0x8f0e48: fn_008f0e48(c); return true;
    case 0x8f0e50: fn_008f0e50(c); return true;
    case 0x8f0e54: fn_008f0e54(c); return true;
    case 0x8f0e5b: fn_008f0e5b(c); return true;
    case 0x8f0e65: fn_008f0e65(c); return true;
    case 0x8f0e72: fn_008f0e72(c); return true;
    case 0x8f0e89: fn_008f0e89(c); return true;
    case 0x8f0e92: fn_008f0e92(c); return true;
    case 0x8f0e96: fn_008f0e96(c); return true;
    case 0x8f0ea0: fn_008f0ea0(c); return true;
    case 0x8f0ea4: fn_008f0ea4(c); return true;
    case 0x8f0ea8: fn_008f0ea8(c); return true;
    case 0x8f0eb0: fn_008f0eb0(c); return true;
    case 0x8f0ebb: fn_008f0ebb(c); return true;
    case 0x8f0ec5: fn_008f0ec5(c); return true;
    case 0x8f0ed6: fn_008f0ed6(c); return true;
    case 0x8f0ede: fn_008f0ede(c); return true;
    case 0x8f0f02: fn_008f0f02(c); return true;
    case 0x8f0f13: fn_008f0f13(c); return true;
    case 0x8f0f1a: fn_008f0f1a(c); return true;
    case 0x8f0f1d: fn_008f0f1d(c); return true;
    case 0x8f0f40: fn_008f0f40(c); return true;
    case 0x8f0fcf: fn_008f0fcf(c); return true;
    case 0x8f0fe6: fn_008f0fe6(c); return true;
    case 0x8f0ff1: fn_008f0ff1(c); return true;
    case 0x8f0ff5: fn_008f0ff5(c); return true;
    case 0x8f0fff: fn_008f0fff(c); return true;
    case 0x8f1003: fn_008f1003(c); return true;
    case 0x8f1007: fn_008f1007(c); return true;
    case 0x8f100f: fn_008f100f(c); return true;
    case 0x8f1013: fn_008f1013(c); return true;
    case 0x8f101e: fn_008f101e(c); return true;
    case 0x8f1028: fn_008f1028(c); return true;
    case 0x8f1039: fn_008f1039(c); return true;
    case 0x8f104c: fn_008f104c(c); return true;
    case 0x8f105b: fn_008f105b(c); return true;
    case 0x8f105f: fn_008f105f(c); return true;
    case 0x8f1069: fn_008f1069(c); return true;
    case 0x8f106d: fn_008f106d(c); return true;
    case 0x8f1071: fn_008f1071(c); return true;
    case 0x8f1079: fn_008f1079(c); return true;
    case 0x8f107d: fn_008f107d(c); return true;
    case 0x8f1088: fn_008f1088(c); return true;
    case 0x8f1092: fn_008f1092(c); return true;
    case 0x8f109f: fn_008f109f(c); return true;
    case 0x8f10a7: fn_008f10a7(c); return true;
    case 0x8f10cb: fn_008f10cb(c); return true;
    case 0x8f10dc: fn_008f10dc(c); return true;
    case 0x8f10e3: fn_008f10e3(c); return true;
    case 0x8f10e6: fn_008f10e6(c); return true;
    case 0x8f1100: fn_008f1100(c); return true;
    case 0x8f118f: fn_008f118f(c); return true;
    case 0x8f11a6: fn_008f11a6(c); return true;
    case 0x8f11b1: fn_008f11b1(c); return true;
    case 0x8f11b5: fn_008f11b5(c); return true;
    case 0x8f11bf: fn_008f11bf(c); return true;
    case 0x8f11c3: fn_008f11c3(c); return true;
    case 0x8f11c7: fn_008f11c7(c); return true;
    case 0x8f11cf: fn_008f11cf(c); return true;
    case 0x8f11d3: fn_008f11d3(c); return true;
    case 0x8f11de: fn_008f11de(c); return true;
    case 0x8f11e8: fn_008f11e8(c); return true;
    case 0x8f11f9: fn_008f11f9(c); return true;
    case 0x8f120c: fn_008f120c(c); return true;
    case 0x8f121b: fn_008f121b(c); return true;
    case 0x8f121f: fn_008f121f(c); return true;
    case 0x8f1229: fn_008f1229(c); return true;
    case 0x8f122d: fn_008f122d(c); return true;
    case 0x8f1231: fn_008f1231(c); return true;
    case 0x8f1239: fn_008f1239(c); return true;
    case 0x8f123d: fn_008f123d(c); return true;
    case 0x8f1248: fn_008f1248(c); return true;
    case 0x8f1252: fn_008f1252(c); return true;
    case 0x8f125f: fn_008f125f(c); return true;
    case 0x8f1267: fn_008f1267(c); return true;
    case 0x8f128b: fn_008f128b(c); return true;
    case 0x8f129c: fn_008f129c(c); return true;
    case 0x8f12a3: fn_008f12a3(c); return true;
    case 0x8f12a6: fn_008f12a6(c); return true;
    case 0x8f12c0: fn_008f12c0(c); return true;
    case 0x8f1307: fn_008f1307(c); return true;
    case 0x8f1312: fn_008f1312(c); return true;
    case 0x8f1316: fn_008f1316(c); return true;
    case 0x8f1320: fn_008f1320(c); return true;
    case 0x8f1324: fn_008f1324(c); return true;
    case 0x8f1328: fn_008f1328(c); return true;
    case 0x8f1330: fn_008f1330(c); return true;
    case 0x8f1334: fn_008f1334(c); return true;
    case 0x8f133b: fn_008f133b(c); return true;
    case 0x8f1345: fn_008f1345(c); return true;
    case 0x8f1352: fn_008f1352(c); return true;
    case 0x8f1369: fn_008f1369(c); return true;
    case 0x8f1372: fn_008f1372(c); return true;
    case 0x8f1376: fn_008f1376(c); return true;
    case 0x8f1380: fn_008f1380(c); return true;
    case 0x8f1384: fn_008f1384(c); return true;
    case 0x8f1388: fn_008f1388(c); return true;
    case 0x8f1390: fn_008f1390(c); return true;
    case 0x8f139b: fn_008f139b(c); return true;
    case 0x8f13a5: fn_008f13a5(c); return true;
    case 0x8f13b6: fn_008f13b6(c); return true;
    case 0x8f13bf: fn_008f13bf(c); return true;
    case 0x8f13c5: fn_008f13c5(c); return true;
    case 0x8f13d4: fn_008f13d4(c); return true;
    case 0x8f13da: fn_008f13da(c); return true;
    case 0x8f13e0: fn_008f13e0(c); return true;
    case 0x8f1417: fn_008f1417(c); return true;
    case 0x8f1423: fn_008f1423(c); return true;
    case 0x8f1429: fn_008f1429(c); return true;
    case 0x8f1438: fn_008f1438(c); return true;
    case 0x8f143e: fn_008f143e(c); return true;
    case 0x8f1444: fn_008f1444(c); return true;
    case 0x8f147b: fn_008f147b(c); return true;
    case 0x8f1486: fn_008f1486(c); return true;
    case 0x8f14ae: fn_008f14ae(c); return true;
    case 0x8f14bf: fn_008f14bf(c); return true;
    case 0x8f14c6: fn_008f14c6(c); return true;
    case 0x8f14c9: fn_008f14c9(c); return true;
    case 0x8f14de: fn_008f14de(c); return true;
    case 0x8f14ed: fn_008f14ed(c); return true;
    case 0x8f14f3: fn_008f14f3(c); return true;
    case 0x8f1502: fn_008f1502(c); return true;
    case 0x8f150d: fn_008f150d(c); return true;
    case 0x8f151c: fn_008f151c(c); return true;
    case 0x8f1522: fn_008f1522(c); return true;
    case 0x8f1531: fn_008f1531(c); return true;
    case 0x8f1540: fn_008f1540(c); return true;
    case 0x8f15d3: fn_008f15d3(c); return true;
    case 0x8f15e6: fn_008f15e6(c); return true;
    case 0x8f15f1: fn_008f15f1(c); return true;
    case 0x8f15f5: fn_008f15f5(c); return true;
    case 0x8f15ff: fn_008f15ff(c); return true;
    case 0x8f1603: fn_008f1603(c); return true;
    case 0x8f1607: fn_008f1607(c); return true;
    case 0x8f160f: fn_008f160f(c); return true;
    case 0x8f1613: fn_008f1613(c); return true;
    case 0x8f161a: fn_008f161a(c); return true;
    case 0x8f1624: fn_008f1624(c); return true;
    case 0x8f1631: fn_008f1631(c); return true;
    case 0x8f1644: fn_008f1644(c); return true;
    case 0x8f164f: fn_008f164f(c); return true;
    case 0x8f1653: fn_008f1653(c); return true;
    case 0x8f165d: fn_008f165d(c); return true;
    case 0x8f1661: fn_008f1661(c); return true;
    case 0x8f1665: fn_008f1665(c); return true;
    case 0x8f166d: fn_008f166d(c); return true;
    case 0x8f1671: fn_008f1671(c); return true;
    case 0x8f1678: fn_008f1678(c); return true;
    case 0x8f1682: fn_008f1682(c); return true;
    case 0x8f168f: fn_008f168f(c); return true;
    case 0x8f1698: fn_008f1698(c); return true;
    case 0x8f169e: fn_008f169e(c); return true;
    case 0x8f16ad: fn_008f16ad(c); return true;
    case 0x8f16b3: fn_008f16b3(c); return true;
    case 0x8f16b9: fn_008f16b9(c); return true;
    case 0x8f16f0: fn_008f16f0(c); return true;
    case 0x8f16fc: fn_008f16fc(c); return true;
    case 0x8f1702: fn_008f1702(c); return true;
    case 0x8f1711: fn_008f1711(c); return true;
    case 0x8f1717: fn_008f1717(c); return true;
    case 0x8f171d: fn_008f171d(c); return true;
    case 0x8f1754: fn_008f1754(c); return true;
    case 0x8f175f: fn_008f175f(c); return true;
    case 0x8f1787: fn_008f1787(c); return true;
    case 0x8f1798: fn_008f1798(c); return true;
    case 0x8f179f: fn_008f179f(c); return true;
    case 0x8f17a2: fn_008f17a2(c); return true;
    case 0x8f17b7: fn_008f17b7(c); return true;
    case 0x8f17c6: fn_008f17c6(c); return true;
    case 0x8f17cc: fn_008f17cc(c); return true;
    case 0x8f17db: fn_008f17db(c); return true;
    case 0x8f17e6: fn_008f17e6(c); return true;
    case 0x8f17f5: fn_008f17f5(c); return true;
    case 0x8f17fb: fn_008f17fb(c); return true;
    case 0x8f180a: fn_008f180a(c); return true;
    case 0x8f1820: fn_008f1820(c); return true;
    case 0x8f18b3: fn_008f18b3(c); return true;
    case 0x8f18c6: fn_008f18c6(c); return true;
    case 0x8f18d1: fn_008f18d1(c); return true;
    case 0x8f18d5: fn_008f18d5(c); return true;
    case 0x8f18df: fn_008f18df(c); return true;
    case 0x8f18e3: fn_008f18e3(c); return true;
    case 0x8f18e7: fn_008f18e7(c); return true;
    case 0x8f18ef: fn_008f18ef(c); return true;
    case 0x8f18f3: fn_008f18f3(c); return true;
    case 0x8f18fa: fn_008f18fa(c); return true;
    case 0x8f1904: fn_008f1904(c); return true;
    case 0x8f1911: fn_008f1911(c); return true;
    case 0x8f1924: fn_008f1924(c); return true;
    case 0x8f192f: fn_008f192f(c); return true;
    case 0x8f1933: fn_008f1933(c); return true;
    case 0x8f193d: fn_008f193d(c); return true;
    case 0x8f1941: fn_008f1941(c); return true;
    case 0x8f1945: fn_008f1945(c); return true;
    case 0x8f194d: fn_008f194d(c); return true;
    case 0x8f1951: fn_008f1951(c); return true;
    case 0x8f1958: fn_008f1958(c); return true;
    case 0x8f1962: fn_008f1962(c); return true;
    case 0x8f196f: fn_008f196f(c); return true;
    case 0x8f1978: fn_008f1978(c); return true;
    case 0x8f197e: fn_008f197e(c); return true;
    case 0x8f198d: fn_008f198d(c); return true;
    case 0x8f1993: fn_008f1993(c); return true;
    case 0x8f1999: fn_008f1999(c); return true;
    case 0x8f19d0: fn_008f19d0(c); return true;
    case 0x8f19dc: fn_008f19dc(c); return true;
    case 0x8f19e2: fn_008f19e2(c); return true;
    case 0x8f19f1: fn_008f19f1(c); return true;
    case 0x8f19f7: fn_008f19f7(c); return true;
    case 0x8f19fd: fn_008f19fd(c); return true;
    case 0x8f1a34: fn_008f1a34(c); return true;
    case 0x8f1a3f: fn_008f1a3f(c); return true;
    case 0x8f1a67: fn_008f1a67(c); return true;
    case 0x8f1a78: fn_008f1a78(c); return true;
    case 0x8f1a7f: fn_008f1a7f(c); return true;
    case 0x8f1a82: fn_008f1a82(c); return true;
    case 0x8f1a97: fn_008f1a97(c); return true;
    case 0x8f1aa6: fn_008f1aa6(c); return true;
    case 0x8f1aac: fn_008f1aac(c); return true;
    case 0x8f1abb: fn_008f1abb(c); return true;
    case 0x8f1ac6: fn_008f1ac6(c); return true;
    case 0x8f1ad5: fn_008f1ad5(c); return true;
    case 0x8f1adb: fn_008f1adb(c); return true;
    case 0x8f1aea: fn_008f1aea(c); return true;
    case 0x8f1b00: fn_008f1b00(c); return true;
    case 0x8f1b97: fn_008f1b97(c); return true;
    case 0x8f1baa: fn_008f1baa(c); return true;
    case 0x8f1bb3: fn_008f1bb3(c); return true;
    case 0x8f1bb7: fn_008f1bb7(c); return true;
    case 0x8f1bc1: fn_008f1bc1(c); return true;
    case 0x8f1bc5: fn_008f1bc5(c); return true;
    case 0x8f1bc9: fn_008f1bc9(c); return true;
    case 0x8f1bd1: fn_008f1bd1(c); return true;
    case 0x8f1bd8: fn_008f1bd8(c); return true;
    case 0x8f1be2: fn_008f1be2(c); return true;
    case 0x8f1bef: fn_008f1bef(c); return true;
    case 0x8f1c06: fn_008f1c06(c); return true;
    case 0x8f1c0f: fn_008f1c0f(c); return true;
    case 0x8f1c13: fn_008f1c13(c); return true;
    case 0x8f1c1d: fn_008f1c1d(c); return true;
    case 0x8f1c21: fn_008f1c21(c); return true;
    case 0x8f1c25: fn_008f1c25(c); return true;
    case 0x8f1c2d: fn_008f1c2d(c); return true;
    case 0x8f1c34: fn_008f1c34(c); return true;
    case 0x8f1c3e: fn_008f1c3e(c); return true;
    case 0x8f1c49: fn_008f1c49(c); return true;
    case 0x8f1c64: fn_008f1c64(c); return true;
    case 0x8f1c68: fn_008f1c68(c); return true;
    case 0x8f1c72: fn_008f1c72(c); return true;
    case 0x8f1c76: fn_008f1c76(c); return true;
    case 0x8f1c7a: fn_008f1c7a(c); return true;
    case 0x8f1c82: fn_008f1c82(c); return true;
    case 0x8f1c88: fn_008f1c88(c); return true;
    case 0x8f1c92: fn_008f1c92(c); return true;
    case 0x8f1ca6: fn_008f1ca6(c); return true;
    case 0x8f1caa: fn_008f1caa(c); return true;
    case 0x8f1cb4: fn_008f1cb4(c); return true;
    case 0x8f1cb8: fn_008f1cb8(c); return true;
    case 0x8f1cbc: fn_008f1cbc(c); return true;
    case 0x8f1cc4: fn_008f1cc4(c); return true;
    case 0x8f1ccb: fn_008f1ccb(c); return true;
    case 0x8f1cd5: fn_008f1cd5(c); return true;
    case 0x8f1ce2: fn_008f1ce2(c); return true;
    case 0x8f1ce8: fn_008f1ce8(c); return true;
    case 0x8f1cf7: fn_008f1cf7(c); return true;
    case 0x8f1cfd: fn_008f1cfd(c); return true;
    case 0x8f1d03: fn_008f1d03(c); return true;
    case 0x8f1d3a: fn_008f1d3a(c); return true;
    case 0x8f1d46: fn_008f1d46(c); return true;
    case 0x8f1d4c: fn_008f1d4c(c); return true;
    case 0x8f1d5b: fn_008f1d5b(c); return true;
    case 0x8f1d61: fn_008f1d61(c); return true;
    case 0x8f1d67: fn_008f1d67(c); return true;
    case 0x8f1d9e: fn_008f1d9e(c); return true;
    case 0x8f1da9: fn_008f1da9(c); return true;
    case 0x8f1dd1: fn_008f1dd1(c); return true;
    case 0x8f1de2: fn_008f1de2(c); return true;
    case 0x8f1de9: fn_008f1de9(c); return true;
    case 0x8f1dec: fn_008f1dec(c); return true;
    case 0x8f1e01: fn_008f1e01(c); return true;
    case 0x8f1e10: fn_008f1e10(c); return true;
    case 0x8f1e16: fn_008f1e16(c); return true;
    case 0x8f1e25: fn_008f1e25(c); return true;
    case 0x8f1e30: fn_008f1e30(c); return true;
    case 0x8f1e3f: fn_008f1e3f(c); return true;
    case 0x8f1e45: fn_008f1e45(c); return true;
    case 0x8f1e54: fn_008f1e54(c); return true;
    case 0x8f1e60: fn_008f1e60(c); return true;
    case 0x8f1ef7: fn_008f1ef7(c); return true;
    case 0x8f1f0a: fn_008f1f0a(c); return true;
    case 0x8f1f13: fn_008f1f13(c); return true;
    case 0x8f1f17: fn_008f1f17(c); return true;
    case 0x8f1f21: fn_008f1f21(c); return true;
    case 0x8f1f25: fn_008f1f25(c); return true;
    case 0x8f1f29: fn_008f1f29(c); return true;
    case 0x8f1f31: fn_008f1f31(c); return true;
    case 0x8f1f38: fn_008f1f38(c); return true;
    case 0x8f1f42: fn_008f1f42(c); return true;
    case 0x8f1f4f: fn_008f1f4f(c); return true;
    case 0x8f1f66: fn_008f1f66(c); return true;
    case 0x8f1f6f: fn_008f1f6f(c); return true;
    case 0x8f1f73: fn_008f1f73(c); return true;
    case 0x8f1f7d: fn_008f1f7d(c); return true;
    case 0x8f1f81: fn_008f1f81(c); return true;
    case 0x8f1f85: fn_008f1f85(c); return true;
    case 0x8f1f8d: fn_008f1f8d(c); return true;
    case 0x8f1f94: fn_008f1f94(c); return true;
    case 0x8f1f9e: fn_008f1f9e(c); return true;
    case 0x8f1fa9: fn_008f1fa9(c); return true;
    case 0x8f1fc4: fn_008f1fc4(c); return true;
    case 0x8f1fc8: fn_008f1fc8(c); return true;
    case 0x8f1fd2: fn_008f1fd2(c); return true;
    case 0x8f1fd6: fn_008f1fd6(c); return true;
    case 0x8f1fda: fn_008f1fda(c); return true;
    case 0x8f1fe2: fn_008f1fe2(c); return true;
    case 0x8f1fe8: fn_008f1fe8(c); return true;
    case 0x8f1ff2: fn_008f1ff2(c); return true;
    case 0x8f2006: fn_008f2006(c); return true;
    case 0x8f200a: fn_008f200a(c); return true;
    case 0x8f2014: fn_008f2014(c); return true;
    case 0x8f2018: fn_008f2018(c); return true;
    case 0x8f201c: fn_008f201c(c); return true;
    case 0x8f2024: fn_008f2024(c); return true;
    case 0x8f202b: fn_008f202b(c); return true;
    case 0x8f2035: fn_008f2035(c); return true;
    case 0x8f2042: fn_008f2042(c); return true;
    case 0x8f2048: fn_008f2048(c); return true;
    case 0x8f2057: fn_008f2057(c); return true;
    case 0x8f205d: fn_008f205d(c); return true;
    case 0x8f2063: fn_008f2063(c); return true;
    case 0x8f209a: fn_008f209a(c); return true;
    case 0x8f20a6: fn_008f20a6(c); return true;
    case 0x8f20ac: fn_008f20ac(c); return true;
    case 0x8f20bb: fn_008f20bb(c); return true;
    case 0x8f20c1: fn_008f20c1(c); return true;
    case 0x8f20c7: fn_008f20c7(c); return true;
    case 0x8f20fe: fn_008f20fe(c); return true;
    case 0x8f2109: fn_008f2109(c); return true;
    case 0x8f2131: fn_008f2131(c); return true;
    case 0x8f2142: fn_008f2142(c); return true;
    case 0x8f2149: fn_008f2149(c); return true;
    case 0x8f214c: fn_008f214c(c); return true;
    case 0x8f2161: fn_008f2161(c); return true;
    case 0x8f2170: fn_008f2170(c); return true;
    case 0x8f2176: fn_008f2176(c); return true;
    case 0x8f2185: fn_008f2185(c); return true;
    case 0x8f2190: fn_008f2190(c); return true;
    case 0x8f219f: fn_008f219f(c); return true;
    case 0x8f21a5: fn_008f21a5(c); return true;
    case 0x8f21b4: fn_008f21b4(c); return true;
    case 0x8f21c0: fn_008f21c0(c); return true;
    case 0x8f2202: fn_008f2202(c); return true;
    case 0x8f220d: fn_008f220d(c); return true;
    case 0x8f2211: fn_008f2211(c); return true;
    case 0x8f2217: fn_008f2217(c); return true;
    case 0x8f221b: fn_008f221b(c); return true;
    case 0x8f221f: fn_008f221f(c); return true;
    case 0x8f2227: fn_008f2227(c); return true;
    case 0x8f222e: fn_008f222e(c); return true;
    case 0x8f2238: fn_008f2238(c); return true;
    case 0x8f223f: fn_008f223f(c); return true;
    case 0x8f224a: fn_008f224a(c); return true;
    case 0x8f224e: fn_008f224e(c); return true;
    case 0x8f2254: fn_008f2254(c); return true;
    case 0x8f2258: fn_008f2258(c); return true;
    case 0x8f225c: fn_008f225c(c); return true;
    case 0x8f2264: fn_008f2264(c); return true;
    case 0x8f226b: fn_008f226b(c); return true;
    case 0x8f2275: fn_008f2275(c); return true;
    case 0x8f227a: fn_008f227a(c); return true;
    case 0x8f2283: fn_008f2283(c); return true;
    case 0x8f2287: fn_008f2287(c); return true;
    case 0x8f228d: fn_008f228d(c); return true;
    case 0x8f2291: fn_008f2291(c); return true;
    case 0x8f2295: fn_008f2295(c); return true;
    case 0x8f229d: fn_008f229d(c); return true;
    case 0x8f22a4: fn_008f22a4(c); return true;
    case 0x8f22ae: fn_008f22ae(c); return true;
    case 0x8f22b6: fn_008f22b6(c); return true;
    case 0x8f22b9: fn_008f22b9(c); return true;
    case 0x8f22d6: fn_008f22d6(c); return true;
    case 0x8f22e2: fn_008f22e2(c); return true;
    case 0x8f22e7: fn_008f22e7(c); return true;
    case 0x8f22ee: fn_008f22ee(c); return true;
    case 0x8f2310: fn_008f2310(c); return true;
    case 0x8f2345: fn_008f2345(c); return true;
    case 0x8f2350: fn_008f2350(c); return true;
    case 0x8f2354: fn_008f2354(c); return true;
    case 0x8f235e: fn_008f235e(c); return true;
    case 0x8f2362: fn_008f2362(c); return true;
    case 0x8f2366: fn_008f2366(c); return true;
    case 0x8f236e: fn_008f236e(c); return true;
    case 0x8f2372: fn_008f2372(c); return true;
    case 0x8f2379: fn_008f2379(c); return true;
    case 0x8f2383: fn_008f2383(c); return true;
    case 0x8f2390: fn_008f2390(c); return true;
    case 0x8f23b4: fn_008f23b4(c); return true;
    case 0x8f23c5: fn_008f23c5(c); return true;
    case 0x8f23cc: fn_008f23cc(c); return true;
    case 0x8f23f0: fn_008f23f0(c); return true;
    case 0x8f2418: fn_008f2418(c); return true;
    case 0x8f241b: fn_008f241b(c); return true;
    case 0x8f2434: fn_008f2434(c); return true;
    case 0x8f2440: fn_008f2440(c); return true;
    case 0x8f2445: fn_008f2445(c); return true;
    case 0x8f244c: fn_008f244c(c); return true;
    case 0x8f2470: fn_008f2470(c); return true;
    case 0x8f24a5: fn_008f24a5(c); return true;
    case 0x8f24b0: fn_008f24b0(c); return true;
    case 0x8f24b4: fn_008f24b4(c); return true;
    case 0x8f24be: fn_008f24be(c); return true;
    case 0x8f24c2: fn_008f24c2(c); return true;
    case 0x8f24c6: fn_008f24c6(c); return true;
    case 0x8f24ce: fn_008f24ce(c); return true;
    case 0x8f24d2: fn_008f24d2(c); return true;
    case 0x8f24d9: fn_008f24d9(c); return true;
    case 0x8f24e3: fn_008f24e3(c); return true;
    case 0x8f24f0: fn_008f24f0(c); return true;
    case 0x8f2514: fn_008f2514(c); return true;
    case 0x8f2525: fn_008f2525(c); return true;
    case 0x8f252c: fn_008f252c(c); return true;
    case 0x8f2550: fn_008f2550(c); return true;
    case 0x8f2585: fn_008f2585(c); return true;
    case 0x8f2590: fn_008f2590(c); return true;
    case 0x8f2594: fn_008f2594(c); return true;
    case 0x8f259e: fn_008f259e(c); return true;
    case 0x8f25a2: fn_008f25a2(c); return true;
    case 0x8f25a6: fn_008f25a6(c); return true;
    case 0x8f25ae: fn_008f25ae(c); return true;
    case 0x8f25b2: fn_008f25b2(c); return true;
    case 0x8f25b9: fn_008f25b9(c); return true;
    case 0x8f25c3: fn_008f25c3(c); return true;
    case 0x8f25d0: fn_008f25d0(c); return true;
    case 0x8f25f4: fn_008f25f4(c); return true;
    case 0x8f2605: fn_008f2605(c); return true;
    case 0x8f260c: fn_008f260c(c); return true;
    case 0x8f2630: fn_008f2630(c); return true;
    case 0x8f2665: fn_008f2665(c); return true;
    case 0x8f2670: fn_008f2670(c); return true;
    case 0x8f2674: fn_008f2674(c); return true;
    case 0x8f267e: fn_008f267e(c); return true;
    case 0x8f2682: fn_008f2682(c); return true;
    case 0x8f2686: fn_008f2686(c); return true;
    case 0x8f268e: fn_008f268e(c); return true;
    case 0x8f2692: fn_008f2692(c); return true;
    case 0x8f2699: fn_008f2699(c); return true;
    case 0x8f26a3: fn_008f26a3(c); return true;
    case 0x8f26b0: fn_008f26b0(c); return true;
    case 0x8f26d4: fn_008f26d4(c); return true;
    case 0x8f26e5: fn_008f26e5(c); return true;
    case 0x8f26ec: fn_008f26ec(c); return true;
    case 0x8f2710: fn_008f2710(c); return true;
    case 0x8f2745: fn_008f2745(c); return true;
    case 0x8f2750: fn_008f2750(c); return true;
    case 0x8f2754: fn_008f2754(c); return true;
    case 0x8f275e: fn_008f275e(c); return true;
    case 0x8f2762: fn_008f2762(c); return true;
    case 0x8f2766: fn_008f2766(c); return true;
    case 0x8f276e: fn_008f276e(c); return true;
    case 0x8f2772: fn_008f2772(c); return true;
    case 0x8f2779: fn_008f2779(c); return true;
    case 0x8f2783: fn_008f2783(c); return true;
    case 0x8f2790: fn_008f2790(c); return true;
    case 0x8f27b4: fn_008f27b4(c); return true;
    case 0x8f27c5: fn_008f27c5(c); return true;
    case 0x8f27cc: fn_008f27cc(c); return true;
    case 0x8f27f0: fn_008f27f0(c); return true;
    case 0x8f2818: fn_008f2818(c); return true;
    case 0x8f281b: fn_008f281b(c); return true;
    case 0x8f2834: fn_008f2834(c); return true;
    case 0x8f2840: fn_008f2840(c); return true;
    case 0x8f2845: fn_008f2845(c); return true;
    case 0x8f284c: fn_008f284c(c); return true;
    case 0x8f2870: fn_008f2870(c); return true;
    case 0x8f2898: fn_008f2898(c); return true;
    case 0x8f289b: fn_008f289b(c); return true;
    case 0x8f28b4: fn_008f28b4(c); return true;
    case 0x8f28c0: fn_008f28c0(c); return true;
    case 0x8f28c5: fn_008f28c5(c); return true;
    case 0x8f28cc: fn_008f28cc(c); return true;
    case 0x8f28f0: fn_008f28f0(c); return true;
    case 0x8f2918: fn_008f2918(c); return true;
    case 0x8f291b: fn_008f291b(c); return true;
    case 0x8f2934: fn_008f2934(c); return true;
    case 0x8f2940: fn_008f2940(c); return true;
    case 0x8f2945: fn_008f2945(c); return true;
    case 0x8f294c: fn_008f294c(c); return true;
    case 0x8f2970: fn_008f2970(c); return true;
    case 0x8f2998: fn_008f2998(c); return true;
    case 0x8f299b: fn_008f299b(c); return true;
    case 0x8f29b4: fn_008f29b4(c); return true;
    case 0x8f29c0: fn_008f29c0(c); return true;
    case 0x8f29c5: fn_008f29c5(c); return true;
    case 0x8f29cc: fn_008f29cc(c); return true;
    case 0x8f29f0: fn_008f29f0(c); return true;
    case 0x8f2a18: fn_008f2a18(c); return true;
    case 0x8f2a1b: fn_008f2a1b(c); return true;
    case 0x8f2a34: fn_008f2a34(c); return true;
    case 0x8f2a40: fn_008f2a40(c); return true;
    case 0x8f2a45: fn_008f2a45(c); return true;
    case 0x8f2a4c: fn_008f2a4c(c); return true;
    case 0x8f2a70: fn_008f2a70(c); return true;
    case 0x8f2aa5: fn_008f2aa5(c); return true;
    case 0x8f2ab9: fn_008f2ab9(c); return true;
    case 0x8f2ac4: fn_008f2ac4(c); return true;
    case 0x8f2ac8: fn_008f2ac8(c); return true;
    case 0x8f2ad2: fn_008f2ad2(c); return true;
    case 0x8f2ad6: fn_008f2ad6(c); return true;
    case 0x8f2ada: fn_008f2ada(c); return true;
    case 0x8f2ae3: fn_008f2ae3(c); return true;
    case 0x8f2ae7: fn_008f2ae7(c); return true;
    case 0x8f2af2: fn_008f2af2(c); return true;
    case 0x8f2afc: fn_008f2afc(c); return true;
    case 0x8f2b0d: fn_008f2b0d(c); return true;
    case 0x8f2b1c: fn_008f2b1c(c); return true;
    case 0x8f2b1f: fn_008f2b1f(c); return true;
    case 0x8f2b26: fn_008f2b26(c); return true;
    case 0x8f2b2b: fn_008f2b2b(c); return true;
    case 0x8f2b34: fn_008f2b34(c); return true;
    case 0x8f2b41: fn_008f2b41(c); return true;
    case 0x8f2b4b: fn_008f2b4b(c); return true;
    case 0x8f2b50: fn_008f2b50(c); return true;
    case 0x8f2b53: fn_008f2b53(c); return true;
    case 0x8f2b60: fn_008f2b60(c); return true;
    case 0x8f2b6a: fn_008f2b6a(c); return true;
    case 0x8f2b6f: fn_008f2b6f(c); return true;
    case 0x8f2b72: fn_008f2b72(c); return true;
    case 0x8f2b7f: fn_008f2b7f(c); return true;
    case 0x8f2b89: fn_008f2b89(c); return true;
    case 0x8f2b8e: fn_008f2b8e(c); return true;
    case 0x8f2b91: fn_008f2b91(c); return true;
    case 0x8f2ba1: fn_008f2ba1(c); return true;
    case 0x8f2bab: fn_008f2bab(c); return true;
    case 0x8f2bb0: fn_008f2bb0(c); return true;
    case 0x8f2bb3: fn_008f2bb3(c); return true;
    case 0x8f2bc0: fn_008f2bc0(c); return true;
    case 0x8f2bd1: fn_008f2bd1(c); return true;
    case 0x8f2bf5: fn_008f2bf5(c); return true;
    case 0x8f2c07: fn_008f2c07(c); return true;
    case 0x8f2c0e: fn_008f2c0e(c); return true;
    case 0x8f2c11: fn_008f2c11(c); return true;
    case 0x8f2c30: fn_008f2c30(c); return true;
    case 0x8f2c65: fn_008f2c65(c); return true;
    case 0x8f2c79: fn_008f2c79(c); return true;
    case 0x8f2c84: fn_008f2c84(c); return true;
    case 0x8f2c88: fn_008f2c88(c); return true;
    case 0x8f2c92: fn_008f2c92(c); return true;
    case 0x8f2c96: fn_008f2c96(c); return true;
    case 0x8f2c9a: fn_008f2c9a(c); return true;
    case 0x8f2ca3: fn_008f2ca3(c); return true;
    case 0x8f2ca7: fn_008f2ca7(c); return true;
    case 0x8f2cb2: fn_008f2cb2(c); return true;
    case 0x8f2cbc: fn_008f2cbc(c); return true;
    case 0x8f2ccd: fn_008f2ccd(c); return true;
    case 0x8f2cdc: fn_008f2cdc(c); return true;
    case 0x8f2cdf: fn_008f2cdf(c); return true;
    case 0x8f2ce6: fn_008f2ce6(c); return true;
    case 0x8f2ceb: fn_008f2ceb(c); return true;
    case 0x8f2cf8: fn_008f2cf8(c); return true;
    case 0x8f2d02: fn_008f2d02(c); return true;
    case 0x8f2d07: fn_008f2d07(c); return true;
    case 0x8f2d0a: fn_008f2d0a(c); return true;
    case 0x8f2d17: fn_008f2d17(c); return true;
    case 0x8f2d21: fn_008f2d21(c); return true;
    case 0x8f2d26: fn_008f2d26(c); return true;
    case 0x8f2d29: fn_008f2d29(c); return true;
    case 0x8f2d36: fn_008f2d36(c); return true;
    case 0x8f2d40: fn_008f2d40(c); return true;
    case 0x8f2d45: fn_008f2d45(c); return true;
    case 0x8f2d48: fn_008f2d48(c); return true;
    case 0x8f2d58: fn_008f2d58(c); return true;
    case 0x8f2d62: fn_008f2d62(c); return true;
    case 0x8f2d67: fn_008f2d67(c); return true;
    case 0x8f2d6a: fn_008f2d6a(c); return true;
    case 0x8f2d77: fn_008f2d77(c); return true;
    case 0x8f2d88: fn_008f2d88(c); return true;
    case 0x8f2dac: fn_008f2dac(c); return true;
    case 0x8f2dbe: fn_008f2dbe(c); return true;
    case 0x8f2dc5: fn_008f2dc5(c); return true;
    case 0x8f2dc8: fn_008f2dc8(c); return true;
    case 0x8f2de0: fn_008f2de0(c); return true;
    case 0x8f2e11: fn_008f2e11(c); return true;
    case 0x8f2e24: fn_008f2e24(c); return true;
    case 0x8f2e3b: fn_008f2e3b(c); return true;
    case 0x8f2e44: fn_008f2e44(c); return true;
    case 0x8f2e4e: fn_008f2e4e(c); return true;
    case 0x8f2e56: fn_008f2e56(c); return true;
    case 0x8f2e5c: fn_008f2e5c(c); return true;
    case 0x8f2e76: fn_008f2e76(c); return true;
    case 0x8f2ec1: fn_008f2ec1(c); return true;
    case 0x8f2ed2: fn_008f2ed2(c); return true;
    case 0x8f2eda: fn_008f2eda(c); return true;
    case 0x8f2eeb: fn_008f2eeb(c); return true;
    case 0x8f2ef3: fn_008f2ef3(c); return true;
    case 0x8f2f04: fn_008f2f04(c); return true;
    case 0x8f2f0c: fn_008f2f0c(c); return true;
    case 0x8f2f2f: fn_008f2f2f(c); return true;
    case 0x8f2f32: fn_008f2f32(c); return true;
    case 0x8f2f40: fn_008f2f40(c); return true;
    case 0x8f2f68: fn_008f2f68(c); return true;
    case 0x8f2f71: fn_008f2f71(c); return true;
    case 0x8f2f79: fn_008f2f79(c); return true;
    case 0x8f2f7f: fn_008f2f7f(c); return true;
    case 0x8f2f97: fn_008f2f97(c); return true;
    case 0x8f2f9b: fn_008f2f9b(c); return true;
    case 0x8f2fd5: fn_008f2fd5(c); return true;
    case 0x8f2fe0: fn_008f2fe0(c); return true;
    case 0x8f2fef: fn_008f2fef(c); return true;
    case 0x8f3010: fn_008f3010(c); return true;
    case 0x8f3021: fn_008f3021(c); return true;
    case 0x8f309d: fn_008f309d(c); return true;
    case 0x8f3132: fn_008f3132(c); return true;
    case 0x8f3140: fn_008f3140(c); return true;
    case 0x8f3149: fn_008f3149(c); return true;
    case 0x8f3151: fn_008f3151(c); return true;
    case 0x8f315a: fn_008f315a(c); return true;
    case 0x8f315f: fn_008f315f(c); return true;
    case 0x8f3167: fn_008f3167(c); return true;
    case 0x8f3170: fn_008f3170(c); return true;
    case 0x8f3185: fn_008f3185(c); return true;
    case 0x8f3189: fn_008f3189(c); return true;
    case 0x8f3194: fn_008f3194(c); return true;
    case 0x8f3199: fn_008f3199(c); return true;
    case 0x8f31aa: fn_008f31aa(c); return true;
    case 0x8f31af: fn_008f31af(c); return true;
    default: return false;
    }
}
