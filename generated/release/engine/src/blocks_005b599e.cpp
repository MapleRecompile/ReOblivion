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
__attribute__((noinline)) void fn_009b599e(X86 *RECOMP_CTX c) {
    {   /* 009b599e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b599f RET */
}
__attribute__((noinline)) void fn_009b59a0(X86 *RECOMP_CTX c) {
    {   /* 009b59a0 PUSH 0xa20038 */
        uint32_t v_ = 0xa20038u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b59a5 PUSH 0xa20024 */
        uint32_t v_ = 0xa20024u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeab8u;  /* 009b59aa MOV ECX,0xadeab8 */
    {   /* 009b59af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b59b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b59afu; recomp_jump(c, 0x9b59b4u); return;
}
__attribute__((noinline)) void fn_009b59b4(X86 *RECOMP_CTX c) {
    {   /* 009b59b4 PUSH 0x9e70d0 */
        uint32_t v_ = 0x9e70d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b59b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b59beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b59b9u; recomp_jump(c, 0x9b59beu); return;
}
__attribute__((noinline)) void fn_009b59be(X86 *RECOMP_CTX c) {
    {   /* 009b59be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b59bf RET */
}
__attribute__((noinline)) void fn_009b59c0(X86 *RECOMP_CTX c) {
    {   /* 009b59c0 PUSH 0xa2005c */
        uint32_t v_ = 0xa2005cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b59c5 PUSH 0xa20040 */
        uint32_t v_ = 0xa20040u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf488u;  /* 009b59ca MOV ECX,0xadf488 */
    {   /* 009b59cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b59d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b59cfu; recomp_jump(c, 0x9b59d4u); return;
}
__attribute__((noinline)) void fn_009b59d4(X86 *RECOMP_CTX c) {
    {   /* 009b59d4 PUSH 0x9e70e0 */
        uint32_t v_ = 0x9e70e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b59d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b59deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b59d9u; recomp_jump(c, 0x9b59deu); return;
}
__attribute__((noinline)) void fn_009b59de(X86 *RECOMP_CTX c) {
    {   /* 009b59de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b59df RET */
}
__attribute__((noinline)) void fn_009b59e0(X86 *RECOMP_CTX c) {
    {   /* 009b59e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b59e2 PUSH 0x97ef71 */
        uint32_t v_ = 0x97ef71u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 009b59e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 009b59ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 009b59ee MOV dword ptr FS:[0x0],ESP */
    {   /* 009b59f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b59f6 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b59f8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b59fdu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b59f8u; recomp_jump(c, 0x9b59fdu); return;
}
__attribute__((noinline)) void fn_009b59fd(X86 *RECOMP_CTX c) {
    {   /* 009b59fd ADD ESP,0x4 */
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
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 009b5a00 MOV dword ptr [ESP],EAX */
    {   /* 009b5a03 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 009b5a05 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x9b5a0du; recomp_jump(c, 0x9b5a22u); return; }  /* 009b5a0d JE 0x9b5a22 */
    c->eip = 0x9b5a0du; recomp_jump(c, 0x9b5a0fu); return;
}
__attribute__((noinline)) void fn_009b5a0f(X86 *RECOMP_CTX c) {
    {   /* 009b5a0f PUSH 0xa2020c */
        uint32_t v_ = 0xa2020cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5a14 PUSH 0xa201fc */
        uint32_t v_ = 0xa201fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5a19 MOV ECX,EAX */
    {   /* 009b5a1b CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5a20u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5a1bu; recomp_jump(c, 0x9b5a20u); return;
}
__attribute__((noinline)) void fn_009b5a20(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5a20u; recomp_jump(c, 0x9b5a24u); return;  /* 009b5a20 JMP 0x9b5a24 */
}
__attribute__((noinline)) void fn_009b5a22(X86 *RECOMP_CTX c) {
    {   /* 009b5a22 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5a22u; recomp_jump(c, 0x9b5a24u); return;
}
__attribute__((noinline)) void fn_009b5a24(X86 *RECOMP_CTX c) {
    {   /* 009b5a24 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5a25 OR ESI,0xffffffff */
        uint32_t r_ = (c->r[6] | 0xffffffffu) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009b5a28 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5a2a MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfadcu, (uint32_t)(c->r[0]));  /* 009b5a2e MOV dword ptr [0xadfadc],EAX */
    {   /* 009b5a33 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5a38u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5a33u; recomp_jump(c, 0x9b5a38u); return;
}
__attribute__((noinline)) void fn_009b5a38(X86 *RECOMP_CTX c) {
    {   /* 009b5a38 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5a3b MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5a3f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x1u));  /* 009b5a41 MOV dword ptr [ESP + 0x10],0x1 */
    if (c->eflags_zf) { c->eip = 0x9b5a49u; recomp_jump(c, 0x9b5a5eu); return; }  /* 009b5a49 JE 0x9b5a5e */
    c->eip = 0x9b5a49u; recomp_jump(c, 0x9b5a4bu); return;
}
__attribute__((noinline)) void fn_009b5a4b(X86 *RECOMP_CTX c) {
    {   /* 009b5a4b PUSH 0x9ef90c */
        uint32_t v_ = 0x9ef90cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5a50 PUSH 0xa201ec */
        uint32_t v_ = 0xa201ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5a55 MOV ECX,EAX */
    {   /* 009b5a57 CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5a5cu);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5a57u; recomp_jump(c, 0x9b5a5cu); return;
}
__attribute__((noinline)) void fn_009b5a5c(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5a5cu; recomp_jump(c, 0x9b5a60u); return;  /* 009b5a5c JMP 0x9b5a60 */
}
__attribute__((noinline)) void fn_009b5a5e(X86 *RECOMP_CTX c) {
    {   /* 009b5a5e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5a5eu; recomp_jump(c, 0x9b5a60u); return;
}
__attribute__((noinline)) void fn_009b5a60(X86 *RECOMP_CTX c) {
    {   /* 009b5a60 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5a62 MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfae0u, (uint32_t)(c->r[0]));  /* 009b5a66 MOV dword ptr [0xadfae0],EAX */
    {   /* 009b5a6b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5a70u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5a6bu; recomp_jump(c, 0x9b5a70u); return;
}
__attribute__((noinline)) void fn_009b5a70(X86 *RECOMP_CTX c) {
    {   /* 009b5a70 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5a73 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5a77 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x2u));  /* 009b5a79 MOV dword ptr [ESP + 0x10],0x2 */
    if (c->eflags_zf) { c->eip = 0x9b5a81u; recomp_jump(c, 0x9b5a96u); return; }  /* 009b5a81 JE 0x9b5a96 */
    c->eip = 0x9b5a81u; recomp_jump(c, 0x9b5a83u); return;
}
__attribute__((noinline)) void fn_009b5a83(X86 *RECOMP_CTX c) {
    {   /* 009b5a83 PUSH 0xa201e8 */
        uint32_t v_ = 0xa201e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5a88 PUSH 0xa201d8 */
        uint32_t v_ = 0xa201d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5a8d MOV ECX,EAX */
    {   /* 009b5a8f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5a94u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5a8fu; recomp_jump(c, 0x9b5a94u); return;
}
__attribute__((noinline)) void fn_009b5a94(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5a94u; recomp_jump(c, 0x9b5a98u); return;  /* 009b5a94 JMP 0x9b5a98 */
}
__attribute__((noinline)) void fn_009b5a96(X86 *RECOMP_CTX c) {
    {   /* 009b5a96 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5a96u; recomp_jump(c, 0x9b5a98u); return;
}
__attribute__((noinline)) void fn_009b5a98(X86 *RECOMP_CTX c) {
    {   /* 009b5a98 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5a9a MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfae4u, (uint32_t)(c->r[0]));  /* 009b5a9e MOV dword ptr [0xadfae4],EAX */
    {   /* 009b5aa3 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5aa8u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5aa3u; recomp_jump(c, 0x9b5aa8u); return;
}
__attribute__((noinline)) void fn_009b5aa8(X86 *RECOMP_CTX c) {
    {   /* 009b5aa8 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5aab MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5aaf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3u));  /* 009b5ab1 MOV dword ptr [ESP + 0x10],0x3 */
    if (c->eflags_zf) { c->eip = 0x9b5ab9u; recomp_jump(c, 0x9b5aceu); return; }  /* 009b5ab9 JE 0x9b5ace */
    c->eip = 0x9b5ab9u; recomp_jump(c, 0x9b5abbu); return;
}
__attribute__((noinline)) void fn_009b5abb(X86 *RECOMP_CTX c) {
    {   /* 009b5abb PUSH 0xa0bad4 */
        uint32_t v_ = 0xa0bad4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5ac0 PUSH 0xa201c4 */
        uint32_t v_ = 0xa201c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5ac5 MOV ECX,EAX */
    {   /* 009b5ac7 CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5accu);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5ac7u; recomp_jump(c, 0x9b5accu); return;
}
__attribute__((noinline)) void fn_009b5acc(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5accu; recomp_jump(c, 0x9b5ad0u); return;  /* 009b5acc JMP 0x9b5ad0 */
}
__attribute__((noinline)) void fn_009b5ace(X86 *RECOMP_CTX c) {
    {   /* 009b5ace XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5aceu; recomp_jump(c, 0x9b5ad0u); return;
}
__attribute__((noinline)) void fn_009b5ad0(X86 *RECOMP_CTX c) {
    {   /* 009b5ad0 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5ad2 MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfae8u, (uint32_t)(c->r[0]));  /* 009b5ad6 MOV dword ptr [0xadfae8],EAX */
    {   /* 009b5adb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5ae0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5adbu; recomp_jump(c, 0x9b5ae0u); return;
}
__attribute__((noinline)) void fn_009b5ae0(X86 *RECOMP_CTX c) {
    {   /* 009b5ae0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5ae3 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5ae7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x4u));  /* 009b5ae9 MOV dword ptr [ESP + 0x10],0x4 */
    if (c->eflags_zf) { c->eip = 0x9b5af1u; recomp_jump(c, 0x9b5b06u); return; }  /* 009b5af1 JE 0x9b5b06 */
    c->eip = 0x9b5af1u; recomp_jump(c, 0x9b5af3u); return;
}
__attribute__((noinline)) void fn_009b5af3(X86 *RECOMP_CTX c) {
    {   /* 009b5af3 PUSH 0xa1d8b4 */
        uint32_t v_ = 0xa1d8b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5af8 PUSH 0xa201b0 */
        uint32_t v_ = 0xa201b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5afd MOV ECX,EAX */
    {   /* 009b5aff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5b04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5affu; recomp_jump(c, 0x9b5b04u); return;
}
__attribute__((noinline)) void fn_009b5b04(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5b04u; recomp_jump(c, 0x9b5b08u); return;  /* 009b5b04 JMP 0x9b5b08 */
}
__attribute__((noinline)) void fn_009b5b06(X86 *RECOMP_CTX c) {
    {   /* 009b5b06 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5b06u; recomp_jump(c, 0x9b5b08u); return;
}
__attribute__((noinline)) void fn_009b5b08(X86 *RECOMP_CTX c) {
    {   /* 009b5b08 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5b0a MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfaecu, (uint32_t)(c->r[0]));  /* 009b5b0e MOV dword ptr [0xadfaec],EAX */
    {   /* 009b5b13 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5b18u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5b13u; recomp_jump(c, 0x9b5b18u); return;
}
__attribute__((noinline)) void fn_009b5b18(X86 *RECOMP_CTX c) {
    {   /* 009b5b18 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5b1b MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5b1f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x5u));  /* 009b5b21 MOV dword ptr [ESP + 0x10],0x5 */
    if (c->eflags_zf) { c->eip = 0x9b5b29u; recomp_jump(c, 0x9b5b3eu); return; }  /* 009b5b29 JE 0x9b5b3e */
    c->eip = 0x9b5b29u; recomp_jump(c, 0x9b5b2bu); return;
}
__attribute__((noinline)) void fn_009b5b2b(X86 *RECOMP_CTX c) {
    {   /* 009b5b2b PUSH 0xa201a8 */
        uint32_t v_ = 0xa201a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5b30 PUSH 0xa20198 */
        uint32_t v_ = 0xa20198u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5b35 MOV ECX,EAX */
    {   /* 009b5b37 CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5b3cu);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5b37u; recomp_jump(c, 0x9b5b3cu); return;
}
__attribute__((noinline)) void fn_009b5b3c(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5b3cu; recomp_jump(c, 0x9b5b40u); return;  /* 009b5b3c JMP 0x9b5b40 */
}
__attribute__((noinline)) void fn_009b5b3e(X86 *RECOMP_CTX c) {
    {   /* 009b5b3e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5b3eu; recomp_jump(c, 0x9b5b40u); return;
}
__attribute__((noinline)) void fn_009b5b40(X86 *RECOMP_CTX c) {
    {   /* 009b5b40 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5b42 MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfaf0u, (uint32_t)(c->r[0]));  /* 009b5b46 MOV dword ptr [0xadfaf0],EAX */
    {   /* 009b5b4b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5b50u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5b4bu; recomp_jump(c, 0x9b5b50u); return;
}
__attribute__((noinline)) void fn_009b5b50(X86 *RECOMP_CTX c) {
    {   /* 009b5b50 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5b53 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5b57 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x6u));  /* 009b5b59 MOV dword ptr [ESP + 0x10],0x6 */
    if (c->eflags_zf) { c->eip = 0x9b5b61u; recomp_jump(c, 0x9b5b76u); return; }  /* 009b5b61 JE 0x9b5b76 */
    c->eip = 0x9b5b61u; recomp_jump(c, 0x9b5b63u); return;
}
__attribute__((noinline)) void fn_009b5b63(X86 *RECOMP_CTX c) {
    {   /* 009b5b63 PUSH 0xa1fe40 */
        uint32_t v_ = 0xa1fe40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5b68 PUSH 0xa20188 */
        uint32_t v_ = 0xa20188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5b6d MOV ECX,EAX */
    {   /* 009b5b6f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5b74u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5b6fu; recomp_jump(c, 0x9b5b74u); return;
}
__attribute__((noinline)) void fn_009b5b74(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5b74u; recomp_jump(c, 0x9b5b78u); return;  /* 009b5b74 JMP 0x9b5b78 */
}
__attribute__((noinline)) void fn_009b5b76(X86 *RECOMP_CTX c) {
    {   /* 009b5b76 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5b76u; recomp_jump(c, 0x9b5b78u); return;
}
__attribute__((noinline)) void fn_009b5b78(X86 *RECOMP_CTX c) {
    {   /* 009b5b78 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5b7a MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfaf4u, (uint32_t)(c->r[0]));  /* 009b5b7e MOV dword ptr [0xadfaf4],EAX */
    {   /* 009b5b83 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5b88u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5b83u; recomp_jump(c, 0x9b5b88u); return;
}
__attribute__((noinline)) void fn_009b5b88(X86 *RECOMP_CTX c) {
    {   /* 009b5b88 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5b8b MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5b8f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x7u));  /* 009b5b91 MOV dword ptr [ESP + 0x10],0x7 */
    if (c->eflags_zf) { c->eip = 0x9b5b99u; recomp_jump(c, 0x9b5baeu); return; }  /* 009b5b99 JE 0x9b5bae */
    c->eip = 0x9b5b99u; recomp_jump(c, 0x9b5b9bu); return;
}
__attribute__((noinline)) void fn_009b5b9b(X86 *RECOMP_CTX c) {
    {   /* 009b5b9b PUSH 0x9ef90c */
        uint32_t v_ = 0x9ef90cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5ba0 PUSH 0xa20174 */
        uint32_t v_ = 0xa20174u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5ba5 MOV ECX,EAX */
    {   /* 009b5ba7 CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5bacu);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5ba7u; recomp_jump(c, 0x9b5bacu); return;
}
__attribute__((noinline)) void fn_009b5bac(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5bacu; recomp_jump(c, 0x9b5bb0u); return;  /* 009b5bac JMP 0x9b5bb0 */
}
__attribute__((noinline)) void fn_009b5bae(X86 *RECOMP_CTX c) {
    {   /* 009b5bae XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5baeu; recomp_jump(c, 0x9b5bb0u); return;
}
__attribute__((noinline)) void fn_009b5bb0(X86 *RECOMP_CTX c) {
    {   /* 009b5bb0 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5bb2 MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfaf8u, (uint32_t)(c->r[0]));  /* 009b5bb6 MOV dword ptr [0xadfaf8],EAX */
    {   /* 009b5bbb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5bc0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5bbbu; recomp_jump(c, 0x9b5bc0u); return;
}
__attribute__((noinline)) void fn_009b5bc0(X86 *RECOMP_CTX c) {
    {   /* 009b5bc0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5bc3 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5bc7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x8u));  /* 009b5bc9 MOV dword ptr [ESP + 0x10],0x8 */
    if (c->eflags_zf) { c->eip = 0x9b5bd1u; recomp_jump(c, 0x9b5be6u); return; }  /* 009b5bd1 JE 0x9b5be6 */
    c->eip = 0x9b5bd1u; recomp_jump(c, 0x9b5bd3u); return;
}
__attribute__((noinline)) void fn_009b5bd3(X86 *RECOMP_CTX c) {
    {   /* 009b5bd3 PUSH 0xa2016c */
        uint32_t v_ = 0xa2016cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5bd8 PUSH 0xa20158 */
        uint32_t v_ = 0xa20158u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5bdd MOV ECX,EAX */
    {   /* 009b5bdf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5be4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5bdfu; recomp_jump(c, 0x9b5be4u); return;
}
__attribute__((noinline)) void fn_009b5be4(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5be4u; recomp_jump(c, 0x9b5be8u); return;  /* 009b5be4 JMP 0x9b5be8 */
}
__attribute__((noinline)) void fn_009b5be6(X86 *RECOMP_CTX c) {
    {   /* 009b5be6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5be6u; recomp_jump(c, 0x9b5be8u); return;
}
__attribute__((noinline)) void fn_009b5be8(X86 *RECOMP_CTX c) {
    {   /* 009b5be8 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5bea MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfafcu, (uint32_t)(c->r[0]));  /* 009b5bee MOV dword ptr [0xadfafc],EAX */
    {   /* 009b5bf3 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5bf8u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5bf3u; recomp_jump(c, 0x9b5bf8u); return;
}
__attribute__((noinline)) void fn_009b5bf8(X86 *RECOMP_CTX c) {
    {   /* 009b5bf8 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5bfb MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5bff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x9u));  /* 009b5c01 MOV dword ptr [ESP + 0x10],0x9 */
    if (c->eflags_zf) { c->eip = 0x9b5c09u; recomp_jump(c, 0x9b5c1eu); return; }  /* 009b5c09 JE 0x9b5c1e */
    c->eip = 0x9b5c09u; recomp_jump(c, 0x9b5c0bu); return;
}
__attribute__((noinline)) void fn_009b5c0b(X86 *RECOMP_CTX c) {
    {   /* 009b5c0b PUSH 0xa1fe40 */
        uint32_t v_ = 0xa1fe40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5c10 PUSH 0xa20144 */
        uint32_t v_ = 0xa20144u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5c15 MOV ECX,EAX */
    {   /* 009b5c17 CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5c1cu);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5c17u; recomp_jump(c, 0x9b5c1cu); return;
}
__attribute__((noinline)) void fn_009b5c1c(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5c1cu; recomp_jump(c, 0x9b5c20u); return;  /* 009b5c1c JMP 0x9b5c20 */
}
__attribute__((noinline)) void fn_009b5c1e(X86 *RECOMP_CTX c) {
    {   /* 009b5c1e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5c1eu; recomp_jump(c, 0x9b5c20u); return;
}
__attribute__((noinline)) void fn_009b5c20(X86 *RECOMP_CTX c) {
    {   /* 009b5c20 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5c22 MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfb00u, (uint32_t)(c->r[0]));  /* 009b5c26 MOV dword ptr [0xadfb00],EAX */
    {   /* 009b5c2b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5c30u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5c2bu; recomp_jump(c, 0x9b5c30u); return;
}
__attribute__((noinline)) void fn_009b5c30(X86 *RECOMP_CTX c) {
    {   /* 009b5c30 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5c33 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5c37 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0xau));  /* 009b5c39 MOV dword ptr [ESP + 0x10],0xa */
    if (c->eflags_zf) { c->eip = 0x9b5c41u; recomp_jump(c, 0x9b5c56u); return; }  /* 009b5c41 JE 0x9b5c56 */
    c->eip = 0x9b5c41u; recomp_jump(c, 0x9b5c43u); return;
}
__attribute__((noinline)) void fn_009b5c43(X86 *RECOMP_CTX c) {
    {   /* 009b5c43 PUSH 0xa20138 */
        uint32_t v_ = 0xa20138u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5c48 PUSH 0xa20124 */
        uint32_t v_ = 0xa20124u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5c4d MOV ECX,EAX */
    {   /* 009b5c4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5c54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5c4fu; recomp_jump(c, 0x9b5c54u); return;
}
__attribute__((noinline)) void fn_009b5c54(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5c54u; recomp_jump(c, 0x9b5c58u); return;  /* 009b5c54 JMP 0x9b5c58 */
}
__attribute__((noinline)) void fn_009b5c56(X86 *RECOMP_CTX c) {
    {   /* 009b5c56 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5c56u; recomp_jump(c, 0x9b5c58u); return;
}
__attribute__((noinline)) void fn_009b5c58(X86 *RECOMP_CTX c) {
    {   /* 009b5c58 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5c5a MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfb04u, (uint32_t)(c->r[0]));  /* 009b5c5e MOV dword ptr [0xadfb04],EAX */
    {   /* 009b5c63 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5c68u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5c63u; recomp_jump(c, 0x9b5c68u); return;
}
__attribute__((noinline)) void fn_009b5c68(X86 *RECOMP_CTX c) {
    {   /* 009b5c68 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5c6b MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5c6f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0xbu));  /* 009b5c71 MOV dword ptr [ESP + 0x10],0xb */
    if (c->eflags_zf) { c->eip = 0x9b5c79u; recomp_jump(c, 0x9b5c8eu); return; }  /* 009b5c79 JE 0x9b5c8e */
    c->eip = 0x9b5c79u; recomp_jump(c, 0x9b5c7bu); return;
}
__attribute__((noinline)) void fn_009b5c7b(X86 *RECOMP_CTX c) {
    {   /* 009b5c7b PUSH 0xa0e880 */
        uint32_t v_ = 0xa0e880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5c80 PUSH 0xa20110 */
        uint32_t v_ = 0xa20110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5c85 MOV ECX,EAX */
    {   /* 009b5c87 CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5c8cu);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5c87u; recomp_jump(c, 0x9b5c8cu); return;
}
__attribute__((noinline)) void fn_009b5c8c(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5c8cu; recomp_jump(c, 0x9b5c90u); return;  /* 009b5c8c JMP 0x9b5c90 */
}
__attribute__((noinline)) void fn_009b5c8e(X86 *RECOMP_CTX c) {
    {   /* 009b5c8e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5c8eu; recomp_jump(c, 0x9b5c90u); return;
}
__attribute__((noinline)) void fn_009b5c90(X86 *RECOMP_CTX c) {
    {   /* 009b5c90 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5c92 MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfb08u, (uint32_t)(c->r[0]));  /* 009b5c96 MOV dword ptr [0xadfb08],EAX */
    {   /* 009b5c9b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5ca0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5c9bu; recomp_jump(c, 0x9b5ca0u); return;
}
__attribute__((noinline)) void fn_009b5ca0(X86 *RECOMP_CTX c) {
    {   /* 009b5ca0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5ca3 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5ca7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0xcu));  /* 009b5ca9 MOV dword ptr [ESP + 0x10],0xc */
    if (c->eflags_zf) { c->eip = 0x9b5cb1u; recomp_jump(c, 0x9b5cc6u); return; }  /* 009b5cb1 JE 0x9b5cc6 */
    c->eip = 0x9b5cb1u; recomp_jump(c, 0x9b5cb3u); return;
}
__attribute__((noinline)) void fn_009b5cb3(X86 *RECOMP_CTX c) {
    {   /* 009b5cb3 PUSH 0x9ffa88 */
        uint32_t v_ = 0x9ffa88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5cb8 PUSH 0xa200fc */
        uint32_t v_ = 0xa200fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5cbd MOV ECX,EAX */
    {   /* 009b5cbf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5cc4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5cbfu; recomp_jump(c, 0x9b5cc4u); return;
}
__attribute__((noinline)) void fn_009b5cc4(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5cc4u; recomp_jump(c, 0x9b5cc8u); return;  /* 009b5cc4 JMP 0x9b5cc8 */
}
__attribute__((noinline)) void fn_009b5cc6(X86 *RECOMP_CTX c) {
    {   /* 009b5cc6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5cc6u; recomp_jump(c, 0x9b5cc8u); return;
}
__attribute__((noinline)) void fn_009b5cc8(X86 *RECOMP_CTX c) {
    {   /* 009b5cc8 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5cca MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfb0cu, (uint32_t)(c->r[0]));  /* 009b5cce MOV dword ptr [0xadfb0c],EAX */
    {   /* 009b5cd3 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5cd8u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5cd3u; recomp_jump(c, 0x9b5cd8u); return;
}
__attribute__((noinline)) void fn_009b5cd8(X86 *RECOMP_CTX c) {
    {   /* 009b5cd8 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5cdb MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5cdf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0xdu));  /* 009b5ce1 MOV dword ptr [ESP + 0x10],0xd */
    if (c->eflags_zf) { c->eip = 0x9b5ce9u; recomp_jump(c, 0x9b5cfeu); return; }  /* 009b5ce9 JE 0x9b5cfe */
    c->eip = 0x9b5ce9u; recomp_jump(c, 0x9b5cebu); return;
}
__attribute__((noinline)) void fn_009b5ceb(X86 *RECOMP_CTX c) {
    {   /* 009b5ceb PUSH 0xa200f4 */
        uint32_t v_ = 0xa200f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5cf0 PUSH 0xa200e0 */
        uint32_t v_ = 0xa200e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5cf5 MOV ECX,EAX */
    {   /* 009b5cf7 CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5cfcu);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5cf7u; recomp_jump(c, 0x9b5cfcu); return;
}
__attribute__((noinline)) void fn_009b5cfc(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5cfcu; recomp_jump(c, 0x9b5d00u); return;  /* 009b5cfc JMP 0x9b5d00 */
}
__attribute__((noinline)) void fn_009b5cfe(X86 *RECOMP_CTX c) {
    {   /* 009b5cfe XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5cfeu; recomp_jump(c, 0x9b5d00u); return;
}
__attribute__((noinline)) void fn_009b5d00(X86 *RECOMP_CTX c) {
    {   /* 009b5d00 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5d02 MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfb10u, (uint32_t)(c->r[0]));  /* 009b5d06 MOV dword ptr [0xadfb10],EAX */
    {   /* 009b5d0b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5d10u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5d0bu; recomp_jump(c, 0x9b5d10u); return;
}
__attribute__((noinline)) void fn_009b5d10(X86 *RECOMP_CTX c) {
    {   /* 009b5d10 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5d13 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5d17 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0xeu));  /* 009b5d19 MOV dword ptr [ESP + 0x10],0xe */
    if (c->eflags_zf) { c->eip = 0x9b5d21u; recomp_jump(c, 0x9b5d36u); return; }  /* 009b5d21 JE 0x9b5d36 */
    c->eip = 0x9b5d21u; recomp_jump(c, 0x9b5d23u); return;
}
__attribute__((noinline)) void fn_009b5d23(X86 *RECOMP_CTX c) {
    {   /* 009b5d23 PUSH 0xa200dc */
        uint32_t v_ = 0xa200dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5d28 PUSH 0xa200cc */
        uint32_t v_ = 0xa200ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5d2d MOV ECX,EAX */
    {   /* 009b5d2f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5d34u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5d2fu; recomp_jump(c, 0x9b5d34u); return;
}
__attribute__((noinline)) void fn_009b5d34(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5d34u; recomp_jump(c, 0x9b5d38u); return;  /* 009b5d34 JMP 0x9b5d38 */
}
__attribute__((noinline)) void fn_009b5d36(X86 *RECOMP_CTX c) {
    {   /* 009b5d36 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5d36u; recomp_jump(c, 0x9b5d38u); return;
}
__attribute__((noinline)) void fn_009b5d38(X86 *RECOMP_CTX c) {
    {   /* 009b5d38 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5d3a MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfb14u, (uint32_t)(c->r[0]));  /* 009b5d3e MOV dword ptr [0xadfb14],EAX */
    {   /* 009b5d43 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5d48u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5d43u; recomp_jump(c, 0x9b5d48u); return;
}
__attribute__((noinline)) void fn_009b5d48(X86 *RECOMP_CTX c) {
    {   /* 009b5d48 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5d4b MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5d4f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0xfu));  /* 009b5d51 MOV dword ptr [ESP + 0x10],0xf */
    if (c->eflags_zf) { c->eip = 0x9b5d59u; recomp_jump(c, 0x9b5d6eu); return; }  /* 009b5d59 JE 0x9b5d6e */
    c->eip = 0x9b5d59u; recomp_jump(c, 0x9b5d5bu); return;
}
__attribute__((noinline)) void fn_009b5d5b(X86 *RECOMP_CTX c) {
    {   /* 009b5d5b PUSH 0xa11154 */
        uint32_t v_ = 0xa11154u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5d60 PUSH 0xa200b8 */
        uint32_t v_ = 0xa200b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5d65 MOV ECX,EAX */
    {   /* 009b5d67 CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5d6cu);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5d67u; recomp_jump(c, 0x9b5d6cu); return;
}
__attribute__((noinline)) void fn_009b5d6c(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5d6cu; recomp_jump(c, 0x9b5d70u); return;  /* 009b5d6c JMP 0x9b5d70 */
}
__attribute__((noinline)) void fn_009b5d6e(X86 *RECOMP_CTX c) {
    {   /* 009b5d6e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5d6eu; recomp_jump(c, 0x9b5d70u); return;
}
__attribute__((noinline)) void fn_009b5d70(X86 *RECOMP_CTX c) {
    {   /* 009b5d70 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5d72 MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfb18u, (uint32_t)(c->r[0]));  /* 009b5d76 MOV dword ptr [0xadfb18],EAX */
    {   /* 009b5d7b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5d80u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5d7bu; recomp_jump(c, 0x9b5d80u); return;
}
__attribute__((noinline)) void fn_009b5d80(X86 *RECOMP_CTX c) {
    {   /* 009b5d80 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5d83 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5d87 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x10u));  /* 009b5d89 MOV dword ptr [ESP + 0x10],0x10 */
    if (c->eflags_zf) { c->eip = 0x9b5d91u; recomp_jump(c, 0x9b5da6u); return; }  /* 009b5d91 JE 0x9b5da6 */
    c->eip = 0x9b5d91u; recomp_jump(c, 0x9b5d93u); return;
}
__attribute__((noinline)) void fn_009b5d93(X86 *RECOMP_CTX c) {
    {   /* 009b5d93 PUSH 0xa200b0 */
        uint32_t v_ = 0xa200b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5d98 PUSH 0xa200a0 */
        uint32_t v_ = 0xa200a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5d9d MOV ECX,EAX */
    {   /* 009b5d9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5da4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5d9fu; recomp_jump(c, 0x9b5da4u); return;
}
__attribute__((noinline)) void fn_009b5da4(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5da4u; recomp_jump(c, 0x9b5da8u); return;  /* 009b5da4 JMP 0x9b5da8 */
}
__attribute__((noinline)) void fn_009b5da6(X86 *RECOMP_CTX c) {
    {   /* 009b5da6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5da6u; recomp_jump(c, 0x9b5da8u); return;
}
__attribute__((noinline)) void fn_009b5da8(X86 *RECOMP_CTX c) {
    {   /* 009b5da8 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5daa MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfb1cu, (uint32_t)(c->r[0]));  /* 009b5dae MOV dword ptr [0xadfb1c],EAX */
    {   /* 009b5db3 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5db8u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5db3u; recomp_jump(c, 0x9b5db8u); return;
}
__attribute__((noinline)) void fn_009b5db8(X86 *RECOMP_CTX c) {
    {   /* 009b5db8 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5dbb MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5dbf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x11u));  /* 009b5dc1 MOV dword ptr [ESP + 0x10],0x11 */
    if (c->eflags_zf) { c->eip = 0x9b5dc9u; recomp_jump(c, 0x9b5ddeu); return; }  /* 009b5dc9 JE 0x9b5dde */
    c->eip = 0x9b5dc9u; recomp_jump(c, 0x9b5dcbu); return;
}
__attribute__((noinline)) void fn_009b5dcb(X86 *RECOMP_CTX c) {
    {   /* 009b5dcb PUSH 0xa20098 */
        uint32_t v_ = 0xa20098u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5dd0 PUSH 0xa20084 */
        uint32_t v_ = 0xa20084u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5dd5 MOV ECX,EAX */
    {   /* 009b5dd7 CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5ddcu);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5dd7u; recomp_jump(c, 0x9b5ddcu); return;
}
__attribute__((noinline)) void fn_009b5ddc(X86 *RECOMP_CTX c) {
    c->eip = 0x9b5ddcu; recomp_jump(c, 0x9b5de0u); return;  /* 009b5ddc JMP 0x9b5de0 */
}
__attribute__((noinline)) void fn_009b5dde(X86 *RECOMP_CTX c) {
    {   /* 009b5dde XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9b5ddeu; recomp_jump(c, 0x9b5de0u); return;
}
__attribute__((noinline)) void fn_009b5de0(X86 *RECOMP_CTX c) {
    {   /* 009b5de0 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009b5de2 MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfb20u, (uint32_t)(c->r[0]));  /* 009b5de6 MOV dword ptr [0xadfb20],EAX */
    {   /* 009b5deb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5df0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9b5debu; recomp_jump(c, 0x9b5df0u); return;
}
__attribute__((noinline)) void fn_009b5df0(X86 *RECOMP_CTX c) {
    {   /* 009b5df0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009b5df3 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009b5df7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x12u));  /* 009b5df9 MOV dword ptr [ESP + 0x10],0x12 */
    {   /* 009b5e01 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x9b5e02u; recomp_jump(c, 0x9b5e29u); return; }  /* 009b5e02 JE 0x9b5e29 */
    c->eip = 0x9b5e02u; recomp_jump(c, 0x9b5e04u); return;
}
__attribute__((noinline)) void fn_009b5e04(X86 *RECOMP_CTX c) {
    {   /* 009b5e04 PUSH 0xa111bc */
        uint32_t v_ = 0xa111bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5e09 PUSH 0xa20070 */
        uint32_t v_ = 0xa20070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009b5e0e MOV ECX,EAX */
    {   /* 009b5e10 CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5e15u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5e10u; recomp_jump(c, 0x9b5e15u); return;
}
__attribute__((noinline)) void fn_009b5e15(X86 *RECOMP_CTX c) {
    wr32(0xadfb24u, (uint32_t)(c->r[0]));  /* 009b5e15 MOV dword ptr [0xadfb24],EAX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 009b5e1a MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 009b5e1e MOV dword ptr FS:[0x0],ECX */
    {   /* 009b5e25 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5e28 RET */
}
__attribute__((noinline)) void fn_009b5e29(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 009b5e29 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 009b5e2d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xadfb24u, (uint32_t)(c->r[0]));  /* 009b5e2f MOV dword ptr [0xadfb24],EAX */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 009b5e34 MOV dword ptr FS:[0x0],ECX */
    {   /* 009b5e3b ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5e3e RET */
}
__attribute__((noinline)) void fn_009b5e40(X86 *RECOMP_CTX c) {
    {   /* 009b5e40 PUSH 0xa20228 */
        uint32_t v_ = 0xa20228u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5e45 PUSH 0xa20214 */
        uint32_t v_ = 0xa20214u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf688u;  /* 009b5e4a MOV ECX,0xadf688 */
    {   /* 009b5e4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5e54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5e4fu; recomp_jump(c, 0x9b5e54u); return;
}
__attribute__((noinline)) void fn_009b5e54(X86 *RECOMP_CTX c) {
    {   /* 009b5e54 PUSH 0x9e70f0 */
        uint32_t v_ = 0x9e70f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5e59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5e5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b5e59u; recomp_jump(c, 0x9b5e5eu); return;
}
__attribute__((noinline)) void fn_009b5e5e(X86 *RECOMP_CTX c) {
    {   /* 009b5e5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5e5f RET */
}
__attribute__((noinline)) void fn_009b5e60(X86 *RECOMP_CTX c) {
    {   /* 009b5e60 PUSH 0xa0f948 */
        uint32_t v_ = 0xa0f948u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5e65 PUSH 0xa2023c */
        uint32_t v_ = 0xa2023cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf100u;  /* 009b5e6a MOV ECX,0xadf100 */
    {   /* 009b5e6f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5e74u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5e6fu; recomp_jump(c, 0x9b5e74u); return;
}
__attribute__((noinline)) void fn_009b5e74(X86 *RECOMP_CTX c) {
    {   /* 009b5e74 PUSH 0x9e7100 */
        uint32_t v_ = 0x9e7100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5e79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5e7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b5e79u; recomp_jump(c, 0x9b5e7eu); return;
}
__attribute__((noinline)) void fn_009b5e7e(X86 *RECOMP_CTX c) {
    {   /* 009b5e7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5e7f RET */
}
__attribute__((noinline)) void fn_009b5e80(X86 *RECOMP_CTX c) {
    {   /* 009b5e80 PUSH 0xa0f940 */
        uint32_t v_ = 0xa0f940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5e85 PUSH 0xa20244 */
        uint32_t v_ = 0xa20244u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf070u;  /* 009b5e8a MOV ECX,0xadf070 */
    {   /* 009b5e8f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5e94u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b5e8fu; recomp_jump(c, 0x9b5e94u); return;
}
__attribute__((noinline)) void fn_009b5e94(X86 *RECOMP_CTX c) {
    {   /* 009b5e94 PUSH 0x9e7110 */
        uint32_t v_ = 0x9e7110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b5e99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5e9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b5e99u; recomp_jump(c, 0x9b5e9eu); return;
}
__attribute__((noinline)) void fn_009b5e9e(X86 *RECOMP_CTX c) {
    {   /* 009b5e9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5e9f RET */
}
__attribute__((noinline)) void fn_009b5ea0(X86 *RECOMP_CTX c) {
    {   /* 009b5ea0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5ea5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b5ea0u; recomp_jump(c, 0x9b5ea5u); return;
}
__attribute__((noinline)) void fn_009b5ea5(X86 *RECOMP_CTX c) {
    wr32(0xadffb0u, (uint32_t)(c->r[0]));  /* 009b5ea5 MOV dword ptr [0xadffb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5eaa RET */
}
__attribute__((noinline)) void fn_009b5eb0(X86 *RECOMP_CTX c) {
    {   /* 009b5eb0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5eb5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b5eb0u; recomp_jump(c, 0x9b5eb5u); return;
}
__attribute__((noinline)) void fn_009b5eb5(X86 *RECOMP_CTX c) {
    wr32(0xadff6cu, (uint32_t)(c->r[0]));  /* 009b5eb5 MOV dword ptr [0xadff6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5eba RET */
}
__attribute__((noinline)) void fn_009b5ec0(X86 *RECOMP_CTX c) {
    {   /* 009b5ec0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5ec5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b5ec0u; recomp_jump(c, 0x9b5ec5u); return;
}
__attribute__((noinline)) void fn_009b5ec5(X86 *RECOMP_CTX c) {
    wr32(0xadffa4u, (uint32_t)(c->r[0]));  /* 009b5ec5 MOV dword ptr [0xadffa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5eca RET */
}
__attribute__((noinline)) void fn_009b5ed0(X86 *RECOMP_CTX c) {
    {   /* 009b5ed0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5ed5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b5ed0u; recomp_jump(c, 0x9b5ed5u); return;
}
__attribute__((noinline)) void fn_009b5ed5(X86 *RECOMP_CTX c) {
    wr32(0xae0014u, (uint32_t)(c->r[0]));  /* 009b5ed5 MOV dword ptr [0xae0014],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5eda RET */
}
__attribute__((noinline)) void fn_009b5ee0(X86 *RECOMP_CTX c) {
    {   /* 009b5ee0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5ee5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b5ee0u; recomp_jump(c, 0x9b5ee5u); return;
}
__attribute__((noinline)) void fn_009b5ee5(X86 *RECOMP_CTX c) {
    wr32(0xadffd0u, (uint32_t)(c->r[0]));  /* 009b5ee5 MOV dword ptr [0xadffd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5eea RET */
}
__attribute__((noinline)) void fn_009b5ef0(X86 *RECOMP_CTX c) {
    {   /* 009b5ef0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5ef5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b5ef0u; recomp_jump(c, 0x9b5ef5u); return;
}
__attribute__((noinline)) void fn_009b5ef5(X86 *RECOMP_CTX c) {
    wr32(0xadff68u, (uint32_t)(c->r[0]));  /* 009b5ef5 MOV dword ptr [0xadff68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5efa RET */
}
__attribute__((noinline)) void fn_009b5f00(X86 *RECOMP_CTX c) {
    {   /* 009b5f00 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5f05u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b5f00u; recomp_jump(c, 0x9b5f05u); return;
}
__attribute__((noinline)) void fn_009b5f05(X86 *RECOMP_CTX c) {
    wr32(0xae0040u, (uint32_t)(c->r[0]));  /* 009b5f05 MOV dword ptr [0xae0040],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5f0a RET */
}
__attribute__((noinline)) void fn_009b5f10(X86 *RECOMP_CTX c) {
    {   /* 009b5f10 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5f15u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b5f10u; recomp_jump(c, 0x9b5f15u); return;
}
__attribute__((noinline)) void fn_009b5f15(X86 *RECOMP_CTX c) {
    wr32(0xadff84u, (uint32_t)(c->r[0]));  /* 009b5f15 MOV dword ptr [0xadff84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5f1a RET */
}
__attribute__((noinline)) void fn_009b5f20(X86 *RECOMP_CTX c) {
    {   /* 009b5f20 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5f25u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b5f20u; recomp_jump(c, 0x9b5f25u); return;
}
__attribute__((noinline)) void fn_009b5f25(X86 *RECOMP_CTX c) {
    wr32(0xadff8cu, (uint32_t)(c->r[0]));  /* 009b5f25 MOV dword ptr [0xadff8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5f2a RET */
}
__attribute__((noinline)) void fn_009b5f30(X86 *RECOMP_CTX c) {
    {   /* 009b5f30 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5f35u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b5f30u; recomp_jump(c, 0x9b5f35u); return;
}
__attribute__((noinline)) void fn_009b5f35(X86 *RECOMP_CTX c) {
    wr32(0xae0044u, (uint32_t)(c->r[0]));  /* 009b5f35 MOV dword ptr [0xae0044],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5f3a RET */
}
__attribute__((noinline)) void fn_009b5f40(X86 *RECOMP_CTX c) {
    {   /* 009b5f40 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5f45u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b5f40u; recomp_jump(c, 0x9b5f45u); return;
}
__attribute__((noinline)) void fn_009b5f45(X86 *RECOMP_CTX c) {
    wr32(0xae0004u, (uint32_t)(c->r[0]));  /* 009b5f45 MOV dword ptr [0xae0004],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5f4a RET */
}
__attribute__((noinline)) void fn_009b5f50(X86 *RECOMP_CTX c) {
    {   /* 009b5f50 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5f55u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b5f50u; recomp_jump(c, 0x9b5f55u); return;
}
__attribute__((noinline)) void fn_009b5f55(X86 *RECOMP_CTX c) {
    wr32(0xadff88u, (uint32_t)(c->r[0]));  /* 009b5f55 MOV dword ptr [0xadff88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5f5a RET */
}
__attribute__((noinline)) void fn_009b5f60(X86 *RECOMP_CTX c) {
    {   /* 009b5f60 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5f65u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b5f60u; recomp_jump(c, 0x9b5f65u); return;
}
__attribute__((noinline)) void fn_009b5f65(X86 *RECOMP_CTX c) {
    wr32(0xae0034u, (uint32_t)(c->r[0]));  /* 009b5f65 MOV dword ptr [0xae0034],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5f6a RET */
}
__attribute__((noinline)) void fn_009b5f70(X86 *RECOMP_CTX c) {
    {   /* 009b5f70 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5f75u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b5f70u; recomp_jump(c, 0x9b5f75u); return;
}
__attribute__((noinline)) void fn_009b5f75(X86 *RECOMP_CTX c) {
    wr32(0xadff70u, (uint32_t)(c->r[0]));  /* 009b5f75 MOV dword ptr [0xadff70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5f7a RET */
}
__attribute__((noinline)) void fn_009b5f80(X86 *RECOMP_CTX c) {
    {   /* 009b5f80 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5f85u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b5f80u; recomp_jump(c, 0x9b5f85u); return;
}
__attribute__((noinline)) void fn_009b5f85(X86 *RECOMP_CTX c) {
    wr32(0xadffbcu, (uint32_t)(c->r[0]));  /* 009b5f85 MOV dword ptr [0xadffbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5f8a RET */
}
__attribute__((noinline)) void fn_009b5f90(X86 *RECOMP_CTX c) {
    {   /* 009b5f90 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5f95u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b5f90u; recomp_jump(c, 0x9b5f95u); return;
}
__attribute__((noinline)) void fn_009b5f95(X86 *RECOMP_CTX c) {
    wr32(0xadffdcu, (uint32_t)(c->r[0]));  /* 009b5f95 MOV dword ptr [0xadffdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5f9a RET */
}
__attribute__((noinline)) void fn_009b5fa0(X86 *RECOMP_CTX c) {
    {   /* 009b5fa0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5fa5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b5fa0u; recomp_jump(c, 0x9b5fa5u); return;
}
__attribute__((noinline)) void fn_009b5fa5(X86 *RECOMP_CTX c) {
    wr32(0xadffd8u, (uint32_t)(c->r[0]));  /* 009b5fa5 MOV dword ptr [0xadffd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5faa RET */
}
__attribute__((noinline)) void fn_009b5fb0(X86 *RECOMP_CTX c) {
    {   /* 009b5fb0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5fb5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b5fb0u; recomp_jump(c, 0x9b5fb5u); return;
}
__attribute__((noinline)) void fn_009b5fb5(X86 *RECOMP_CTX c) {
    wr32(0xae0000u, (uint32_t)(c->r[0]));  /* 009b5fb5 MOV dword ptr [0xae0000],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5fba RET */
}
__attribute__((noinline)) void fn_009b5fc0(X86 *RECOMP_CTX c) {
    {   /* 009b5fc0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5fc5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b5fc0u; recomp_jump(c, 0x9b5fc5u); return;
}
__attribute__((noinline)) void fn_009b5fc5(X86 *RECOMP_CTX c) {
    wr32(0xadffd4u, (uint32_t)(c->r[0]));  /* 009b5fc5 MOV dword ptr [0xadffd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5fca RET */
}
__attribute__((noinline)) void fn_009b5fd0(X86 *RECOMP_CTX c) {
    {   /* 009b5fd0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5fd5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b5fd0u; recomp_jump(c, 0x9b5fd5u); return;
}
__attribute__((noinline)) void fn_009b5fd5(X86 *RECOMP_CTX c) {
    wr32(0xadff90u, (uint32_t)(c->r[0]));  /* 009b5fd5 MOV dword ptr [0xadff90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5fda RET */
}
__attribute__((noinline)) void fn_009b5fe0(X86 *RECOMP_CTX c) {
    {   /* 009b5fe0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b5fe5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b5fe0u; recomp_jump(c, 0x9b5fe5u); return;
}
__attribute__((noinline)) void fn_009b5fe5(X86 *RECOMP_CTX c) {
    wr32(0xae0008u, (uint32_t)(c->r[0]));  /* 009b5fe5 MOV dword ptr [0xae0008],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b5fea RET */
}
__attribute__((noinline)) void fn_009b5ff0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae0028u;  /* 009b5ff0 MOV ECX,0xae0028 */
    c->eip = 0x9b5ff5u; recomp_jump(c, 0x6f0c20u); return;  /* 009b5ff5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b6000(X86 *RECOMP_CTX c) {
    {   /* 009b6000 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6005 PUSH 0xa203cc */
        uint32_t v_ = 0xa203ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0020u;  /* 009b600a MOV ECX,0xae0020 */
    {   /* 009b600f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6014u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9b600fu; recomp_jump(c, 0x9b6014u); return;
}
__attribute__((noinline)) void fn_009b6014(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6014 RET */
}
__attribute__((noinline)) void fn_009b6020(X86 *RECOMP_CTX c) {
    {   /* 009b6020 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6025 PUSH 0xa203e4 */
        uint32_t v_ = 0xa203e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadff60u;  /* 009b602a MOV ECX,0xadff60 */
    {   /* 009b602f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6034u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b602fu; recomp_jump(c, 0x9b6034u); return;
}
__attribute__((noinline)) void fn_009b6034(X86 *RECOMP_CTX c) {
    {   /* 009b6034 PUSH 0x9e7120 */
        uint32_t v_ = 0x9e7120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6039 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b603eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6039u; recomp_jump(c, 0x9b603eu); return;
}
__attribute__((noinline)) void fn_009b603e(X86 *RECOMP_CTX c) {
    {   /* 009b603e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b603f RET */
}
__attribute__((noinline)) void fn_009b6040(X86 *RECOMP_CTX c) {
    {   /* 009b6040 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6045 PUSH 0xa203fc */
        uint32_t v_ = 0xa203fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadff7cu;  /* 009b604a MOV ECX,0xadff7c */
    {   /* 009b604f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6054u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b604fu; recomp_jump(c, 0x9b6054u); return;
}
__attribute__((noinline)) void fn_009b6054(X86 *RECOMP_CTX c) {
    {   /* 009b6054 PUSH 0x9e7130 */
        uint32_t v_ = 0x9e7130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6059 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b605eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6059u; recomp_jump(c, 0x9b605eu); return;
}
__attribute__((noinline)) void fn_009b605e(X86 *RECOMP_CTX c) {
    {   /* 009b605e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b605f RET */
}
__attribute__((noinline)) void fn_009b6060(X86 *RECOMP_CTX c) {
    {   /* 009b6060 PUSH 0x3c07fcb9 */
        uint32_t v_ = 0x3c07fcb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6065 PUSH 0xa20414 */
        uint32_t v_ = 0xa20414u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadff74u;  /* 009b606a MOV ECX,0xadff74 */
    {   /* 009b606f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6074u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b606fu; recomp_jump(c, 0x9b6074u); return;
}
__attribute__((noinline)) void fn_009b6074(X86 *RECOMP_CTX c) {
    {   /* 009b6074 PUSH 0x9e7140 */
        uint32_t v_ = 0x9e7140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6079 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b607eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6079u; recomp_jump(c, 0x9b607eu); return;
}
__attribute__((noinline)) void fn_009b607e(X86 *RECOMP_CTX c) {
    {   /* 009b607e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b607f RET */
}
__attribute__((noinline)) void fn_009b6080(X86 *RECOMP_CTX c) {
    {   /* 009b6080 PUSH 0x3e4ccccd */
        uint32_t v_ = 0x3e4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6085 PUSH 0xa20424 */
        uint32_t v_ = 0xa20424u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadff9cu;  /* 009b608a MOV ECX,0xadff9c */
    {   /* 009b608f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6094u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b608fu; recomp_jump(c, 0x9b6094u); return;
}
__attribute__((noinline)) void fn_009b6094(X86 *RECOMP_CTX c) {
    {   /* 009b6094 PUSH 0x9e7150 */
        uint32_t v_ = 0x9e7150u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6099 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b609eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6099u; recomp_jump(c, 0x9b609eu); return;
}
__attribute__((noinline)) void fn_009b609e(X86 *RECOMP_CTX c) {
    {   /* 009b609e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b609f RET */
}
__attribute__((noinline)) void fn_009b60a0(X86 *RECOMP_CTX c) {
    {   /* 009b60a0 PUSH 0x3e2e147b */
        uint32_t v_ = 0x3e2e147bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b60a5 PUSH 0xa20434 */
        uint32_t v_ = 0xa20434u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadfff8u;  /* 009b60aa MOV ECX,0xadfff8 */
    {   /* 009b60af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b60b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b60afu; recomp_jump(c, 0x9b60b4u); return;
}
__attribute__((noinline)) void fn_009b60b4(X86 *RECOMP_CTX c) {
    {   /* 009b60b4 PUSH 0x9e7160 */
        uint32_t v_ = 0x9e7160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b60b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b60beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b60b9u; recomp_jump(c, 0x9b60beu); return;
}
__attribute__((noinline)) void fn_009b60be(X86 *RECOMP_CTX c) {
    {   /* 009b60be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b60bf RET */
}
__attribute__((noinline)) void fn_009b60c0(X86 *RECOMP_CTX c) {
    {   /* 009b60c0 PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b60c5 PUSH 0xa20444 */
        uint32_t v_ = 0xa20444u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadffb4u;  /* 009b60ca MOV ECX,0xadffb4 */
    {   /* 009b60cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b60d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b60cfu; recomp_jump(c, 0x9b60d4u); return;
}
__attribute__((noinline)) void fn_009b60d4(X86 *RECOMP_CTX c) {
    {   /* 009b60d4 PUSH 0x9e7170 */
        uint32_t v_ = 0x9e7170u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b60d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b60deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b60d9u; recomp_jump(c, 0x9b60deu); return;
}
__attribute__((noinline)) void fn_009b60de(X86 *RECOMP_CTX c) {
    {   /* 009b60de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b60df RET */
}
__attribute__((noinline)) void fn_009b60e0(X86 *RECOMP_CTX c) {
    {   /* 009b60e0 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b60e5 PUSH 0xa20454 */
        uint32_t v_ = 0xa20454u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0018u;  /* 009b60ea MOV ECX,0xae0018 */
    {   /* 009b60ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b60f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b60efu; recomp_jump(c, 0x9b60f4u); return;
}
__attribute__((noinline)) void fn_009b60f4(X86 *RECOMP_CTX c) {
    {   /* 009b60f4 PUSH 0x9e7180 */
        uint32_t v_ = 0x9e7180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b60f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b60feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b60f9u; recomp_jump(c, 0x9b60feu); return;
}
__attribute__((noinline)) void fn_009b60fe(X86 *RECOMP_CTX c) {
    {   /* 009b60fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b60ff RET */
}
__attribute__((noinline)) void fn_009b6100(X86 *RECOMP_CTX c) {
    {   /* 009b6100 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6105 PUSH 0xa20464 */
        uint32_t v_ = 0xa20464u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadffc8u;  /* 009b610a MOV ECX,0xadffc8 */
    {   /* 009b610f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6114u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b610fu; recomp_jump(c, 0x9b6114u); return;
}
__attribute__((noinline)) void fn_009b6114(X86 *RECOMP_CTX c) {
    {   /* 009b6114 PUSH 0x9e7190 */
        uint32_t v_ = 0x9e7190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6119 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b611eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6119u; recomp_jump(c, 0x9b611eu); return;
}
__attribute__((noinline)) void fn_009b611e(X86 *RECOMP_CTX c) {
    {   /* 009b611e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b611f RET */
}
__attribute__((noinline)) void fn_009b6120(X86 *RECOMP_CTX c) {
    {   /* 009b6120 PUSH 0x42700000 */
        uint32_t v_ = 0x42700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6125 PUSH 0xa20470 */
        uint32_t v_ = 0xa20470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadffe8u;  /* 009b612a MOV ECX,0xadffe8 */
    {   /* 009b612f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6134u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b612fu; recomp_jump(c, 0x9b6134u); return;
}
__attribute__((noinline)) void fn_009b6134(X86 *RECOMP_CTX c) {
    {   /* 009b6134 PUSH 0x9e71a0 */
        uint32_t v_ = 0x9e71a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6139 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b613eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6139u; recomp_jump(c, 0x9b613eu); return;
}
__attribute__((noinline)) void fn_009b613e(X86 *RECOMP_CTX c) {
    {   /* 009b613e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b613f RET */
}
__attribute__((noinline)) void fn_009b6140(X86 *RECOMP_CTX c) {
    {   /* 009b6140 PUSH 0xc2700000 */
        uint32_t v_ = 0xc2700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6145 PUSH 0xa2047c */
        uint32_t v_ = 0xa2047cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadffa8u;  /* 009b614a MOV ECX,0xadffa8 */
    {   /* 009b614f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6154u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b614fu; recomp_jump(c, 0x9b6154u); return;
}
__attribute__((noinline)) void fn_009b6154(X86 *RECOMP_CTX c) {
    {   /* 009b6154 PUSH 0x9e71b0 */
        uint32_t v_ = 0x9e71b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6159 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b615eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6159u; recomp_jump(c, 0x9b615eu); return;
}
__attribute__((noinline)) void fn_009b615e(X86 *RECOMP_CTX c) {
    {   /* 009b615e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b615f RET */
}
__attribute__((noinline)) void fn_009b6160(X86 *RECOMP_CTX c) {
    {   /* 009b6160 PUSH 0x42700000 */
        uint32_t v_ = 0x42700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6165 PUSH 0xa20488 */
        uint32_t v_ = 0xa20488u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0038u;  /* 009b616a MOV ECX,0xae0038 */
    {   /* 009b616f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6174u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b616fu; recomp_jump(c, 0x9b6174u); return;
}
__attribute__((noinline)) void fn_009b6174(X86 *RECOMP_CTX c) {
    {   /* 009b6174 PUSH 0x9e71c0 */
        uint32_t v_ = 0x9e71c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6179 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b617eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6179u; recomp_jump(c, 0x9b617eu); return;
}
__attribute__((noinline)) void fn_009b617e(X86 *RECOMP_CTX c) {
    {   /* 009b617e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b617f RET */
}
__attribute__((noinline)) void fn_009b6180(X86 *RECOMP_CTX c) {
    {   /* 009b6180 PUSH 0x41e00000 */
        uint32_t v_ = 0x41e00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6185 PUSH 0xa20494 */
        uint32_t v_ = 0xa20494u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadff94u;  /* 009b618a MOV ECX,0xadff94 */
    {   /* 009b618f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6194u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b618fu; recomp_jump(c, 0x9b6194u); return;
}
__attribute__((noinline)) void fn_009b6194(X86 *RECOMP_CTX c) {
    {   /* 009b6194 PUSH 0x9e71d0 */
        uint32_t v_ = 0x9e71d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6199 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b619eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6199u; recomp_jump(c, 0x9b619eu); return;
}
__attribute__((noinline)) void fn_009b619e(X86 *RECOMP_CTX c) {
    {   /* 009b619e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b619f RET */
}
__attribute__((noinline)) void fn_009b61a0(X86 *RECOMP_CTX c) {
    {   /* 009b61a0 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b61a5 PUSH 0xa204a0 */
        uint32_t v_ = 0xa204a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae000cu;  /* 009b61aa MOV ECX,0xae000c */
    {   /* 009b61af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b61b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b61afu; recomp_jump(c, 0x9b61b4u); return;
}
__attribute__((noinline)) void fn_009b61b4(X86 *RECOMP_CTX c) {
    {   /* 009b61b4 PUSH 0x9e71e0 */
        uint32_t v_ = 0x9e71e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b61b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b61beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b61b9u; recomp_jump(c, 0x9b61beu); return;
}
__attribute__((noinline)) void fn_009b61be(X86 *RECOMP_CTX c) {
    {   /* 009b61be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b61bf RET */
}
__attribute__((noinline)) void fn_009b61c0(X86 *RECOMP_CTX c) {
    {   /* 009b61c0 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b61c5 PUSH 0xa204ac */
        uint32_t v_ = 0xa204acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadfff0u;  /* 009b61ca MOV ECX,0xadfff0 */
    {   /* 009b61cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b61d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b61cfu; recomp_jump(c, 0x9b61d4u); return;
}
__attribute__((noinline)) void fn_009b61d4(X86 *RECOMP_CTX c) {
    {   /* 009b61d4 PUSH 0x9e71f0 */
        uint32_t v_ = 0x9e71f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b61d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b61deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b61d9u; recomp_jump(c, 0x9b61deu); return;
}
__attribute__((noinline)) void fn_009b61de(X86 *RECOMP_CTX c) {
    {   /* 009b61de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b61df RET */
}
__attribute__((noinline)) void fn_009b61e0(X86 *RECOMP_CTX c) {
    {   /* 009b61e0 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b61e5 PUSH 0xa204c0 */
        uint32_t v_ = 0xa204c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae002cu;  /* 009b61ea MOV ECX,0xae002c */
    {   /* 009b61ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b61f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b61efu; recomp_jump(c, 0x9b61f4u); return;
}
__attribute__((noinline)) void fn_009b61f4(X86 *RECOMP_CTX c) {
    {   /* 009b61f4 PUSH 0x9e7200 */
        uint32_t v_ = 0x9e7200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b61f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b61feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b61f9u; recomp_jump(c, 0x9b61feu); return;
}
__attribute__((noinline)) void fn_009b61fe(X86 *RECOMP_CTX c) {
    {   /* 009b61fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b61ff RET */
}
__attribute__((noinline)) void fn_009b6200(X86 *RECOMP_CTX c) {
    {   /* 009b6200 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6202 PUSH 0xa204d0 */
        uint32_t v_ = 0xa204d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadffc0u;  /* 009b6207 MOV ECX,0xadffc0 */
    {   /* 009b620c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6211u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b620cu; recomp_jump(c, 0x9b6211u); return;
}
__attribute__((noinline)) void fn_009b6211(X86 *RECOMP_CTX c) {
    {   /* 009b6211 PUSH 0x9e7210 */
        uint32_t v_ = 0x9e7210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6216 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b621bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6216u; recomp_jump(c, 0x9b621bu); return;
}
__attribute__((noinline)) void fn_009b621b(X86 *RECOMP_CTX c) {
    {   /* 009b621b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b621c RET */
}
__attribute__((noinline)) void fn_009b6220(X86 *RECOMP_CTX c) {
    {   /* 009b6220 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6222 PUSH 0xa204e0 */
        uint32_t v_ = 0xa204e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0048u;  /* 009b6227 MOV ECX,0xae0048 */
    {   /* 009b622c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6231u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b622cu; recomp_jump(c, 0x9b6231u); return;
}
__attribute__((noinline)) void fn_009b6231(X86 *RECOMP_CTX c) {
    {   /* 009b6231 PUSH 0x9e7220 */
        uint32_t v_ = 0x9e7220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6236 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b623bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6236u; recomp_jump(c, 0x9b623bu); return;
}
__attribute__((noinline)) void fn_009b623b(X86 *RECOMP_CTX c) {
    {   /* 009b623b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b623c RET */
}
__attribute__((noinline)) void fn_009b6240(X86 *RECOMP_CTX c) {
    {   /* 009b6240 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6245 PUSH 0xa204f0 */
        uint32_t v_ = 0xa204f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadffe0u;  /* 009b624a MOV ECX,0xadffe0 */
    {   /* 009b624f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6254u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b624fu; recomp_jump(c, 0x9b6254u); return;
}
__attribute__((noinline)) void fn_009b6254(X86 *RECOMP_CTX c) {
    {   /* 009b6254 PUSH 0x9e7230 */
        uint32_t v_ = 0x9e7230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6259 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b625eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6259u; recomp_jump(c, 0x9b625eu); return;
}
__attribute__((noinline)) void fn_009b625e(X86 *RECOMP_CTX c) {
    {   /* 009b625e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b625f RET */
}
__attribute__((noinline)) void fn_009b6260(X86 *RECOMP_CTX c) {
    {   /* 009b6260 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6262 PUSH 0xa20520 */
        uint32_t v_ = 0xa20520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0050u;  /* 009b6267 MOV ECX,0xae0050 */
    {   /* 009b626c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6271u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b626cu; recomp_jump(c, 0x9b6271u); return;
}
__attribute__((noinline)) void fn_009b6271(X86 *RECOMP_CTX c) {
    {   /* 009b6271 PUSH 0x9e7240 */
        uint32_t v_ = 0x9e7240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6276 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b627bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6276u; recomp_jump(c, 0x9b627bu); return;
}
__attribute__((noinline)) void fn_009b627b(X86 *RECOMP_CTX c) {
    {   /* 009b627b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b627c RET */
}
__attribute__((noinline)) void fn_009b6280(X86 *RECOMP_CTX c) {
    {   /* 009b6280 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6285u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b6280u; recomp_jump(c, 0x9b6285u); return;
}
__attribute__((noinline)) void fn_009b6285(X86 *RECOMP_CTX c) {
    wr32(0xae0078u, (uint32_t)(c->r[0]));  /* 009b6285 MOV dword ptr [0xae0078],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b628a RET */
}
__attribute__((noinline)) void fn_009b6290(X86 *RECOMP_CTX c) {
    {   /* 009b6290 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6295u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b6290u; recomp_jump(c, 0x9b6295u); return;
}
__attribute__((noinline)) void fn_009b6295(X86 *RECOMP_CTX c) {
    wr32(0xae005cu, (uint32_t)(c->r[0]));  /* 009b6295 MOV dword ptr [0xae005c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b629a RET */
}
__attribute__((noinline)) void fn_009b62a0(X86 *RECOMP_CTX c) {
    {   /* 009b62a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b62a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b62a0u; recomp_jump(c, 0x9b62a5u); return;
}
__attribute__((noinline)) void fn_009b62a5(X86 *RECOMP_CTX c) {
    wr32(0xae0074u, (uint32_t)(c->r[0]));  /* 009b62a5 MOV dword ptr [0xae0074],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b62aa RET */
}
__attribute__((noinline)) void fn_009b62b0(X86 *RECOMP_CTX c) {
    {   /* 009b62b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b62b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b62b0u; recomp_jump(c, 0x9b62b5u); return;
}
__attribute__((noinline)) void fn_009b62b5(X86 *RECOMP_CTX c) {
    wr32(0xae009cu, (uint32_t)(c->r[0]));  /* 009b62b5 MOV dword ptr [0xae009c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b62ba RET */
}
__attribute__((noinline)) void fn_009b62c0(X86 *RECOMP_CTX c) {
    {   /* 009b62c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b62c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b62c0u; recomp_jump(c, 0x9b62c5u); return;
}
__attribute__((noinline)) void fn_009b62c5(X86 *RECOMP_CTX c) {
    wr32(0xae0080u, (uint32_t)(c->r[0]));  /* 009b62c5 MOV dword ptr [0xae0080],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b62ca RET */
}
__attribute__((noinline)) void fn_009b62d0(X86 *RECOMP_CTX c) {
    {   /* 009b62d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b62d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b62d0u; recomp_jump(c, 0x9b62d5u); return;
}
__attribute__((noinline)) void fn_009b62d5(X86 *RECOMP_CTX c) {
    wr32(0xae0058u, (uint32_t)(c->r[0]));  /* 009b62d5 MOV dword ptr [0xae0058],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b62da RET */
}
__attribute__((noinline)) void fn_009b62e0(X86 *RECOMP_CTX c) {
    {   /* 009b62e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b62e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b62e0u; recomp_jump(c, 0x9b62e5u); return;
}
__attribute__((noinline)) void fn_009b62e5(X86 *RECOMP_CTX c) {
    wr32(0xae00a8u, (uint32_t)(c->r[0]));  /* 009b62e5 MOV dword ptr [0xae00a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b62ea RET */
}
__attribute__((noinline)) void fn_009b62f0(X86 *RECOMP_CTX c) {
    {   /* 009b62f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b62f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b62f0u; recomp_jump(c, 0x9b62f5u); return;
}
__attribute__((noinline)) void fn_009b62f5(X86 *RECOMP_CTX c) {
    wr32(0xae0064u, (uint32_t)(c->r[0]));  /* 009b62f5 MOV dword ptr [0xae0064],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b62fa RET */
}
__attribute__((noinline)) void fn_009b6300(X86 *RECOMP_CTX c) {
    {   /* 009b6300 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6305u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b6300u; recomp_jump(c, 0x9b6305u); return;
}
__attribute__((noinline)) void fn_009b6305(X86 *RECOMP_CTX c) {
    wr32(0xae006cu, (uint32_t)(c->r[0]));  /* 009b6305 MOV dword ptr [0xae006c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b630a RET */
}
__attribute__((noinline)) void fn_009b6310(X86 *RECOMP_CTX c) {
    {   /* 009b6310 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6315u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b6310u; recomp_jump(c, 0x9b6315u); return;
}
__attribute__((noinline)) void fn_009b6315(X86 *RECOMP_CTX c) {
    wr32(0xae00acu, (uint32_t)(c->r[0]));  /* 009b6315 MOV dword ptr [0xae00ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b631a RET */
}
__attribute__((noinline)) void fn_009b6320(X86 *RECOMP_CTX c) {
    {   /* 009b6320 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6325u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b6320u; recomp_jump(c, 0x9b6325u); return;
}
__attribute__((noinline)) void fn_009b6325(X86 *RECOMP_CTX c) {
    wr32(0xae0094u, (uint32_t)(c->r[0]));  /* 009b6325 MOV dword ptr [0xae0094],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b632a RET */
}
__attribute__((noinline)) void fn_009b6330(X86 *RECOMP_CTX c) {
    {   /* 009b6330 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6335u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b6330u; recomp_jump(c, 0x9b6335u); return;
}
__attribute__((noinline)) void fn_009b6335(X86 *RECOMP_CTX c) {
    wr32(0xae0068u, (uint32_t)(c->r[0]));  /* 009b6335 MOV dword ptr [0xae0068],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b633a RET */
}
__attribute__((noinline)) void fn_009b6340(X86 *RECOMP_CTX c) {
    {   /* 009b6340 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6345u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b6340u; recomp_jump(c, 0x9b6345u); return;
}
__attribute__((noinline)) void fn_009b6345(X86 *RECOMP_CTX c) {
    wr32(0xae00a4u, (uint32_t)(c->r[0]));  /* 009b6345 MOV dword ptr [0xae00a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b634a RET */
}
__attribute__((noinline)) void fn_009b6350(X86 *RECOMP_CTX c) {
    {   /* 009b6350 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6355u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b6350u; recomp_jump(c, 0x9b6355u); return;
}
__attribute__((noinline)) void fn_009b6355(X86 *RECOMP_CTX c) {
    wr32(0xae0060u, (uint32_t)(c->r[0]));  /* 009b6355 MOV dword ptr [0xae0060],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b635a RET */
}
__attribute__((noinline)) void fn_009b6360(X86 *RECOMP_CTX c) {
    {   /* 009b6360 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6365u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b6360u; recomp_jump(c, 0x9b6365u); return;
}
__attribute__((noinline)) void fn_009b6365(X86 *RECOMP_CTX c) {
    wr32(0xae007cu, (uint32_t)(c->r[0]));  /* 009b6365 MOV dword ptr [0xae007c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b636a RET */
}
__attribute__((noinline)) void fn_009b6370(X86 *RECOMP_CTX c) {
    {   /* 009b6370 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6375u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b6370u; recomp_jump(c, 0x9b6375u); return;
}
__attribute__((noinline)) void fn_009b6375(X86 *RECOMP_CTX c) {
    wr32(0xae008cu, (uint32_t)(c->r[0]));  /* 009b6375 MOV dword ptr [0xae008c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b637a RET */
}
__attribute__((noinline)) void fn_009b6380(X86 *RECOMP_CTX c) {
    {   /* 009b6380 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6385u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b6380u; recomp_jump(c, 0x9b6385u); return;
}
__attribute__((noinline)) void fn_009b6385(X86 *RECOMP_CTX c) {
    wr32(0xae0088u, (uint32_t)(c->r[0]));  /* 009b6385 MOV dword ptr [0xae0088],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b638a RET */
}
__attribute__((noinline)) void fn_009b6390(X86 *RECOMP_CTX c) {
    {   /* 009b6390 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6395u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b6390u; recomp_jump(c, 0x9b6395u); return;
}
__attribute__((noinline)) void fn_009b6395(X86 *RECOMP_CTX c) {
    wr32(0xae0090u, (uint32_t)(c->r[0]));  /* 009b6395 MOV dword ptr [0xae0090],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b639a RET */
}
__attribute__((noinline)) void fn_009b63a0(X86 *RECOMP_CTX c) {
    {   /* 009b63a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b63a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b63a0u; recomp_jump(c, 0x9b63a5u); return;
}
__attribute__((noinline)) void fn_009b63a5(X86 *RECOMP_CTX c) {
    wr32(0xae0084u, (uint32_t)(c->r[0]));  /* 009b63a5 MOV dword ptr [0xae0084],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b63aa RET */
}
__attribute__((noinline)) void fn_009b63b0(X86 *RECOMP_CTX c) {
    {   /* 009b63b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b63b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b63b0u; recomp_jump(c, 0x9b63b5u); return;
}
__attribute__((noinline)) void fn_009b63b5(X86 *RECOMP_CTX c) {
    wr32(0xae0070u, (uint32_t)(c->r[0]));  /* 009b63b5 MOV dword ptr [0xae0070],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b63ba RET */
}
__attribute__((noinline)) void fn_009b63c0(X86 *RECOMP_CTX c) {
    {   /* 009b63c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b63c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b63c0u; recomp_jump(c, 0x9b63c5u); return;
}
__attribute__((noinline)) void fn_009b63c5(X86 *RECOMP_CTX c) {
    wr32(0xae0098u, (uint32_t)(c->r[0]));  /* 009b63c5 MOV dword ptr [0xae0098],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b63ca RET */
}
__attribute__((noinline)) void fn_009b63d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae00a0u;  /* 009b63d0 MOV ECX,0xae00a0 */
    c->eip = 0x9b63d5u; recomp_jump(c, 0x6f0c20u); return;  /* 009b63d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b63e0(X86 *RECOMP_CTX c) {
    {   /* 009b63e0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b63e5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b63e0u; recomp_jump(c, 0x9b63e5u); return;
}
__attribute__((noinline)) void fn_009b63e5(X86 *RECOMP_CTX c) {
    wr32(0xae0150u, (uint32_t)(c->r[0]));  /* 009b63e5 MOV dword ptr [0xae0150],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b63ea RET */
}
__attribute__((noinline)) void fn_009b63f0(X86 *RECOMP_CTX c) {
    {   /* 009b63f0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b63f5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b63f0u; recomp_jump(c, 0x9b63f5u); return;
}
__attribute__((noinline)) void fn_009b63f5(X86 *RECOMP_CTX c) {
    wr32(0xae0114u, (uint32_t)(c->r[0]));  /* 009b63f5 MOV dword ptr [0xae0114],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b63fa RET */
}
__attribute__((noinline)) void fn_009b6400(X86 *RECOMP_CTX c) {
    {   /* 009b6400 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6405u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b6400u; recomp_jump(c, 0x9b6405u); return;
}
__attribute__((noinline)) void fn_009b6405(X86 *RECOMP_CTX c) {
    wr32(0xae0144u, (uint32_t)(c->r[0]));  /* 009b6405 MOV dword ptr [0xae0144],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b640a RET */
}
__attribute__((noinline)) void fn_009b6410(X86 *RECOMP_CTX c) {
    {   /* 009b6410 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6415u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b6410u; recomp_jump(c, 0x9b6415u); return;
}
__attribute__((noinline)) void fn_009b6415(X86 *RECOMP_CTX c) {
    wr32(0xae038cu, (uint32_t)(c->r[0]));  /* 009b6415 MOV dword ptr [0xae038c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b641a RET */
}
__attribute__((noinline)) void fn_009b6420(X86 *RECOMP_CTX c) {
    {   /* 009b6420 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6425u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b6420u; recomp_jump(c, 0x9b6425u); return;
}
__attribute__((noinline)) void fn_009b6425(X86 *RECOMP_CTX c) {
    wr32(0xae0180u, (uint32_t)(c->r[0]));  /* 009b6425 MOV dword ptr [0xae0180],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b642a RET */
}
__attribute__((noinline)) void fn_009b6430(X86 *RECOMP_CTX c) {
    {   /* 009b6430 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6435u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b6430u; recomp_jump(c, 0x9b6435u); return;
}
__attribute__((noinline)) void fn_009b6435(X86 *RECOMP_CTX c) {
    wr32(0xae0108u, (uint32_t)(c->r[0]));  /* 009b6435 MOV dword ptr [0xae0108],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b643a RET */
}
__attribute__((noinline)) void fn_009b6440(X86 *RECOMP_CTX c) {
    {   /* 009b6440 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6445u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b6440u; recomp_jump(c, 0x9b6445u); return;
}
__attribute__((noinline)) void fn_009b6445(X86 *RECOMP_CTX c) {
    wr32(0xae03a8u, (uint32_t)(c->r[0]));  /* 009b6445 MOV dword ptr [0xae03a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b644a RET */
}
__attribute__((noinline)) void fn_009b6450(X86 *RECOMP_CTX c) {
    {   /* 009b6450 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6455u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b6450u; recomp_jump(c, 0x9b6455u); return;
}
__attribute__((noinline)) void fn_009b6455(X86 *RECOMP_CTX c) {
    wr32(0xae0124u, (uint32_t)(c->r[0]));  /* 009b6455 MOV dword ptr [0xae0124],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b645a RET */
}
__attribute__((noinline)) void fn_009b6460(X86 *RECOMP_CTX c) {
    {   /* 009b6460 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6465u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b6460u; recomp_jump(c, 0x9b6465u); return;
}
__attribute__((noinline)) void fn_009b6465(X86 *RECOMP_CTX c) {
    wr32(0xae012cu, (uint32_t)(c->r[0]));  /* 009b6465 MOV dword ptr [0xae012c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b646a RET */
}
__attribute__((noinline)) void fn_009b6470(X86 *RECOMP_CTX c) {
    {   /* 009b6470 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6475u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b6470u; recomp_jump(c, 0x9b6475u); return;
}
__attribute__((noinline)) void fn_009b6475(X86 *RECOMP_CTX c) {
    wr32(0xae03acu, (uint32_t)(c->r[0]));  /* 009b6475 MOV dword ptr [0xae03ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b647a RET */
}
__attribute__((noinline)) void fn_009b6480(X86 *RECOMP_CTX c) {
    {   /* 009b6480 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6485u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b6480u; recomp_jump(c, 0x9b6485u); return;
}
__attribute__((noinline)) void fn_009b6485(X86 *RECOMP_CTX c) {
    wr32(0xae0384u, (uint32_t)(c->r[0]));  /* 009b6485 MOV dword ptr [0xae0384],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b648a RET */
}
__attribute__((noinline)) void fn_009b6490(X86 *RECOMP_CTX c) {
    {   /* 009b6490 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6495u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b6490u; recomp_jump(c, 0x9b6495u); return;
}
__attribute__((noinline)) void fn_009b6495(X86 *RECOMP_CTX c) {
    wr32(0xae0128u, (uint32_t)(c->r[0]));  /* 009b6495 MOV dword ptr [0xae0128],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b649a RET */
}
__attribute__((noinline)) void fn_009b64a0(X86 *RECOMP_CTX c) {
    {   /* 009b64a0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b64a5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b64a0u; recomp_jump(c, 0x9b64a5u); return;
}
__attribute__((noinline)) void fn_009b64a5(X86 *RECOMP_CTX c) {
    wr32(0xae03a4u, (uint32_t)(c->r[0]));  /* 009b64a5 MOV dword ptr [0xae03a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b64aa RET */
}
__attribute__((noinline)) void fn_009b64b0(X86 *RECOMP_CTX c) {
    {   /* 009b64b0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b64b5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b64b0u; recomp_jump(c, 0x9b64b5u); return;
}
__attribute__((noinline)) void fn_009b64b5(X86 *RECOMP_CTX c) {
    wr32(0xae0118u, (uint32_t)(c->r[0]));  /* 009b64b5 MOV dword ptr [0xae0118],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b64ba RET */
}
__attribute__((noinline)) void fn_009b64c0(X86 *RECOMP_CTX c) {
    {   /* 009b64c0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b64c5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b64c0u; recomp_jump(c, 0x9b64c5u); return;
}
__attribute__((noinline)) void fn_009b64c5(X86 *RECOMP_CTX c) {
    wr32(0xae0164u, (uint32_t)(c->r[0]));  /* 009b64c5 MOV dword ptr [0xae0164],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b64ca RET */
}
__attribute__((noinline)) void fn_009b64d0(X86 *RECOMP_CTX c) {
    {   /* 009b64d0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b64d5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b64d0u; recomp_jump(c, 0x9b64d5u); return;
}
__attribute__((noinline)) void fn_009b64d5(X86 *RECOMP_CTX c) {
    wr32(0xae0194u, (uint32_t)(c->r[0]));  /* 009b64d5 MOV dword ptr [0xae0194],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b64da RET */
}
__attribute__((noinline)) void fn_009b64e0(X86 *RECOMP_CTX c) {
    {   /* 009b64e0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b64e5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b64e0u; recomp_jump(c, 0x9b64e5u); return;
}
__attribute__((noinline)) void fn_009b64e5(X86 *RECOMP_CTX c) {
    wr32(0xae0190u, (uint32_t)(c->r[0]));  /* 009b64e5 MOV dword ptr [0xae0190],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b64ea RET */
}
__attribute__((noinline)) void fn_009b64f0(X86 *RECOMP_CTX c) {
    {   /* 009b64f0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b64f5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b64f0u; recomp_jump(c, 0x9b64f5u); return;
}
__attribute__((noinline)) void fn_009b64f5(X86 *RECOMP_CTX c) {
    wr32(0xae0380u, (uint32_t)(c->r[0]));  /* 009b64f5 MOV dword ptr [0xae0380],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b64fa RET */
}
__attribute__((noinline)) void fn_009b6500(X86 *RECOMP_CTX c) {
    {   /* 009b6500 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6505u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b6500u; recomp_jump(c, 0x9b6505u); return;
}
__attribute__((noinline)) void fn_009b6505(X86 *RECOMP_CTX c) {
    wr32(0xae0184u, (uint32_t)(c->r[0]));  /* 009b6505 MOV dword ptr [0xae0184],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b650a RET */
}
__attribute__((noinline)) void fn_009b6510(X86 *RECOMP_CTX c) {
    {   /* 009b6510 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6515u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b6510u; recomp_jump(c, 0x9b6515u); return;
}
__attribute__((noinline)) void fn_009b6515(X86 *RECOMP_CTX c) {
    wr32(0xae0130u, (uint32_t)(c->r[0]));  /* 009b6515 MOV dword ptr [0xae0130],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b651a RET */
}
__attribute__((noinline)) void fn_009b6520(X86 *RECOMP_CTX c) {
    {   /* 009b6520 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6525u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b6520u; recomp_jump(c, 0x9b6525u); return;
}
__attribute__((noinline)) void fn_009b6525(X86 *RECOMP_CTX c) {
    wr32(0xae0388u, (uint32_t)(c->r[0]));  /* 009b6525 MOV dword ptr [0xae0388],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b652a RET */
}
__attribute__((noinline)) void fn_009b6530(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae0390u;  /* 009b6530 MOV ECX,0xae0390 */
    c->eip = 0x9b6535u; recomp_jump(c, 0x6f0c20u); return;  /* 009b6535 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b6540(X86 *RECOMP_CTX c) {
    {   /* 009b6540 PUSH 0xae0200 */
        uint32_t v_ = 0xae0200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6545 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9b654bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9b6545u; recomp_jump(c, 0x9b654bu); return;
}
__attribute__((noinline)) void fn_009b654b(X86 *RECOMP_CTX c) {
    {   /* 009b654b PUSH 0x9e7250 */
        uint32_t v_ = 0x9e7250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6550 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6555u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6550u; recomp_jump(c, 0x9b6555u); return;
}
__attribute__((noinline)) void fn_009b6555(X86 *RECOMP_CTX c) {
    {   /* 009b6555 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6556 RET */
}
__attribute__((noinline)) void fn_009b6560(X86 *RECOMP_CTX c) {
    {   /* 009b6560 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6562 PUSH 0xa20d1c */
        uint32_t v_ = 0xa20d1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0178u;  /* 009b6567 MOV ECX,0xae0178 */
    {   /* 009b656c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6571u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b656cu; recomp_jump(c, 0x9b6571u); return;
}
__attribute__((noinline)) void fn_009b6571(X86 *RECOMP_CTX c) {
    {   /* 009b6571 PUSH 0x9e7280 */
        uint32_t v_ = 0x9e7280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6576 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b657bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6576u; recomp_jump(c, 0x9b657bu); return;
}
__attribute__((noinline)) void fn_009b657b(X86 *RECOMP_CTX c) {
    {   /* 009b657b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b657c RET */
}
__attribute__((noinline)) void fn_009b6580(X86 *RECOMP_CTX c) {
    {   /* 009b6580 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6582 PUSH 0xa20d38 */
        uint32_t v_ = 0xa20d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0170u;  /* 009b6587 MOV ECX,0xae0170 */
    {   /* 009b658c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6591u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b658cu; recomp_jump(c, 0x9b6591u); return;
}
__attribute__((noinline)) void fn_009b6591(X86 *RECOMP_CTX c) {
    {   /* 009b6591 PUSH 0x9e7290 */
        uint32_t v_ = 0x9e7290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6596 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b659bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6596u; recomp_jump(c, 0x9b659bu); return;
}
__attribute__((noinline)) void fn_009b659b(X86 *RECOMP_CTX c) {
    {   /* 009b659b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b659c RET */
}
__attribute__((noinline)) void fn_009b65a0(X86 *RECOMP_CTX c) {
    {   /* 009b65a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b65a2 PUSH 0xa20d50 */
        uint32_t v_ = 0xa20d50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0148u;  /* 009b65a7 MOV ECX,0xae0148 */
    {   /* 009b65ac CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b65b1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b65acu; recomp_jump(c, 0x9b65b1u); return;
}
__attribute__((noinline)) void fn_009b65b1(X86 *RECOMP_CTX c) {
    {   /* 009b65b1 PUSH 0x9e72a0 */
        uint32_t v_ = 0x9e72a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b65b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b65bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b65b6u; recomp_jump(c, 0x9b65bbu); return;
}
__attribute__((noinline)) void fn_009b65bb(X86 *RECOMP_CTX c) {
    {   /* 009b65bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b65bc RET */
}
__attribute__((noinline)) void fn_009b65c0(X86 *RECOMP_CTX c) {
    {   /* 009b65c0 PUSH 0x43fa0000 */
        uint32_t v_ = 0x43fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b65c5 PUSH 0xa20d64 */
        uint32_t v_ = 0xa20d64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0394u;  /* 009b65ca MOV ECX,0xae0394 */
    {   /* 009b65cf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b65d4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b65cfu; recomp_jump(c, 0x9b65d4u); return;
}
__attribute__((noinline)) void fn_009b65d4(X86 *RECOMP_CTX c) {
    {   /* 009b65d4 PUSH 0x9e72b0 */
        uint32_t v_ = 0x9e72b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b65d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b65deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b65d9u; recomp_jump(c, 0x9b65deu); return;
}
__attribute__((noinline)) void fn_009b65de(X86 *RECOMP_CTX c) {
    {   /* 009b65de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b65df RET */
}
__attribute__((noinline)) void fn_009b65e0(X86 *RECOMP_CTX c) {
    {   /* 009b65e0 PUSH 0x44fa0000 */
        uint32_t v_ = 0x44fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b65e5 PUSH 0xa20d78 */
        uint32_t v_ = 0xa20d78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae039cu;  /* 009b65ea MOV ECX,0xae039c */
    {   /* 009b65ef CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b65f4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b65efu; recomp_jump(c, 0x9b65f4u); return;
}
__attribute__((noinline)) void fn_009b65f4(X86 *RECOMP_CTX c) {
    {   /* 009b65f4 PUSH 0x9e72c0 */
        uint32_t v_ = 0x9e72c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b65f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b65feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b65f9u; recomp_jump(c, 0x9b65feu); return;
}
__attribute__((noinline)) void fn_009b65fe(X86 *RECOMP_CTX c) {
    {   /* 009b65fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b65ff RET */
}
__attribute__((noinline)) void fn_009b6600(X86 *RECOMP_CTX c) {
    {   /* 009b6600 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6602 PUSH 0xa20d90 */
        uint32_t v_ = 0xa20d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae010cu;  /* 009b6607 MOV ECX,0xae010c */
    {   /* 009b660c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6611u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b660cu; recomp_jump(c, 0x9b6611u); return;
}
__attribute__((noinline)) void fn_009b6611(X86 *RECOMP_CTX c) {
    {   /* 009b6611 PUSH 0x9e72d0 */
        uint32_t v_ = 0x9e72d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6616 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b661bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6616u; recomp_jump(c, 0x9b661bu); return;
}
__attribute__((noinline)) void fn_009b661b(X86 *RECOMP_CTX c) {
    {   /* 009b661b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b661c RET */
}
__attribute__((noinline)) void fn_009b6620(X86 *RECOMP_CTX c) {
    {   /* 009b6620 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6622 PUSH 0xa20db8 */
        uint32_t v_ = 0xa20db8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0188u;  /* 009b6627 MOV ECX,0xae0188 */
    {   /* 009b662c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6631u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b662cu; recomp_jump(c, 0x9b6631u); return;
}
__attribute__((noinline)) void fn_009b6631(X86 *RECOMP_CTX c) {
    {   /* 009b6631 PUSH 0x9e72e0 */
        uint32_t v_ = 0x9e72e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6636 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b663bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6636u; recomp_jump(c, 0x9b663bu); return;
}
__attribute__((noinline)) void fn_009b663b(X86 *RECOMP_CTX c) {
    {   /* 009b663b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b663c RET */
}
__attribute__((noinline)) void fn_009b6640(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae0134u;  /* 009b6640 MOV ECX,0xae0134 */
    {   /* 009b6645 CALL 0x434f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b664au);
        recomp_call(c, 0x434f00u);
    }
    c->eip = 0x9b6645u; recomp_jump(c, 0x9b664au); return;
}
__attribute__((noinline)) void fn_009b664a(X86 *RECOMP_CTX c) {
    {   /* 009b664a PUSH 0x9e72f0 */
        uint32_t v_ = 0x9e72f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b664f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6654u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b664fu; recomp_jump(c, 0x9b6654u); return;
}
__attribute__((noinline)) void fn_009b6654(X86 *RECOMP_CTX c) {
    {   /* 009b6654 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6655 RET */
}
__attribute__((noinline)) void fn_009b6660(X86 *RECOMP_CTX c) {
    {   /* 009b6660 PUSH 0x4000000 */
        uint32_t v_ = 0x4000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6665 PUSH 0xa20dd4 */
        uint32_t v_ = 0xa20dd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0154u;  /* 009b666a MOV ECX,0xae0154 */
    {   /* 009b666f CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6674u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x9b666fu; recomp_jump(c, 0x9b6674u); return;
}
__attribute__((noinline)) void fn_009b6674(X86 *RECOMP_CTX c) {
    {   /* 009b6674 PUSH 0x9e7300 */
        uint32_t v_ = 0x9e7300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6679 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b667eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6679u; recomp_jump(c, 0x9b667eu); return;
}
__attribute__((noinline)) void fn_009b667e(X86 *RECOMP_CTX c) {
    {   /* 009b667e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b667f RET */
}
__attribute__((noinline)) void fn_009b6680(X86 *RECOMP_CTX c) {
    {   /* 009b6680 PUSH 0x4000000 */
        uint32_t v_ = 0x4000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6685 PUSH 0xa20df4 */
        uint32_t v_ = 0xa20df4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae011cu;  /* 009b668a MOV ECX,0xae011c */
    {   /* 009b668f CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6694u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x9b668fu; recomp_jump(c, 0x9b6694u); return;
}
__attribute__((noinline)) void fn_009b6694(X86 *RECOMP_CTX c) {
    {   /* 009b6694 PUSH 0x9e7310 */
        uint32_t v_ = 0x9e7310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6699 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b669eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6699u; recomp_jump(c, 0x9b669eu); return;
}
__attribute__((noinline)) void fn_009b669e(X86 *RECOMP_CTX c) {
    {   /* 009b669e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b669f RET */
}
__attribute__((noinline)) void fn_009b66a0(X86 *RECOMP_CTX c) {
    {   /* 009b66a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b66a2 PUSH 0xa20e14 */
        uint32_t v_ = 0xa20e14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0280u;  /* 009b66a7 MOV ECX,0xae0280 */
    {   /* 009b66ac CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b66b1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b66acu; recomp_jump(c, 0x9b66b1u); return;
}
__attribute__((noinline)) void fn_009b66b1(X86 *RECOMP_CTX c) {
    {   /* 009b66b1 PUSH 0x9e7320 */
        uint32_t v_ = 0x9e7320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b66b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b66bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b66b6u; recomp_jump(c, 0x9b66bbu); return;
}
__attribute__((noinline)) void fn_009b66bb(X86 *RECOMP_CTX c) {
    {   /* 009b66bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b66bc RET */
}
__attribute__((noinline)) void fn_009b66c0(X86 *RECOMP_CTX c) {
    {   /* 009b66c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b66c2 PUSH 0xa20e38 */
        uint32_t v_ = 0xa20e38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae015cu;  /* 009b66c7 MOV ECX,0xae015c */
    {   /* 009b66cc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b66d1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b66ccu; recomp_jump(c, 0x9b66d1u); return;
}
__attribute__((noinline)) void fn_009b66d1(X86 *RECOMP_CTX c) {
    {   /* 009b66d1 PUSH 0x9e7330 */
        uint32_t v_ = 0x9e7330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b66d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b66dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b66d6u; recomp_jump(c, 0x9b66dbu); return;
}
__attribute__((noinline)) void fn_009b66db(X86 *RECOMP_CTX c) {
    {   /* 009b66db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b66dc RET */
}
__attribute__((noinline)) void fn_009b66e0(X86 *RECOMP_CTX c) {
    {   /* 009b66e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b66e2 PUSH 0xa20e5c */
        uint32_t v_ = 0xa20e5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0168u;  /* 009b66e7 MOV ECX,0xae0168 */
    {   /* 009b66ec CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b66f1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b66ecu; recomp_jump(c, 0x9b66f1u); return;
}
__attribute__((noinline)) void fn_009b66f1(X86 *RECOMP_CTX c) {
    {   /* 009b66f1 PUSH 0x9e7340 */
        uint32_t v_ = 0x9e7340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b66f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b66fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b66f6u; recomp_jump(c, 0x9b66fbu); return;
}
__attribute__((noinline)) void fn_009b66fb(X86 *RECOMP_CTX c) {
    {   /* 009b66fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b66fc RET */
}
__attribute__((noinline)) void fn_009b6700(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xabd704u);  /* 009b6700 MOV EAX,dword ptr [0xabd704] */
    {   /* 009b6705 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6707 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6709 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b670a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b670c CALL dword ptr [0x9eb130] */
        uint32_t t_ = rd32(0x9eb130u);
        c->r[4] -= 4; wr32(c->r[4], 0x9b6712u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9b670cu; recomp_jump(c, 0x9b6712u); return;
}
__attribute__((noinline)) void fn_009b6712(X86 *RECOMP_CTX c) {
    {   /* 009b6712 PUSH 0x9e7260 */
        uint32_t v_ = 0x9e7260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xabd70cu, (uint32_t)(c->r[0]));  /* 009b6717 MOV dword ptr [0xabd70c],EAX */
    {   /* 009b671c CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6721u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b671cu; recomp_jump(c, 0x9b6721u); return;
}
__attribute__((noinline)) void fn_009b6721(X86 *RECOMP_CTX c) {
    {   /* 009b6721 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6722 RET */
}
__attribute__((noinline)) void fn_009b6730(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae0300u;  /* 009b6730 MOV ECX,0xae0300 */
    {   /* 009b6735 CALL 0x401000 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b673au);
        recomp_call(c, 0x401000u);
    }
    c->eip = 0x9b6735u; recomp_jump(c, 0x9b673au); return;
}
__attribute__((noinline)) void fn_009b673a(X86 *RECOMP_CTX c) {
    {   /* 009b673a PUSH 0x9e7270 */
        uint32_t v_ = 0x9e7270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b673f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6744u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b673fu; recomp_jump(c, 0x9b6744u); return;
}
__attribute__((noinline)) void fn_009b6744(X86 *RECOMP_CTX c) {
    {   /* 009b6744 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6745 RET */
}
__attribute__((noinline)) void fn_009b6750(X86 *RECOMP_CTX c) {
    {   /* 009b6750 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6755u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b6750u; recomp_jump(c, 0x9b6755u); return;
}
__attribute__((noinline)) void fn_009b6755(X86 *RECOMP_CTX c) {
    wr32(0xae03e0u, (uint32_t)(c->r[0]));  /* 009b6755 MOV dword ptr [0xae03e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b675a RET */
}
__attribute__((noinline)) void fn_009b6760(X86 *RECOMP_CTX c) {
    {   /* 009b6760 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6765u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b6760u; recomp_jump(c, 0x9b6765u); return;
}
__attribute__((noinline)) void fn_009b6765(X86 *RECOMP_CTX c) {
    wr32(0xae03c4u, (uint32_t)(c->r[0]));  /* 009b6765 MOV dword ptr [0xae03c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b676a RET */
}
__attribute__((noinline)) void fn_009b6770(X86 *RECOMP_CTX c) {
    {   /* 009b6770 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6775u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b6770u; recomp_jump(c, 0x9b6775u); return;
}
__attribute__((noinline)) void fn_009b6775(X86 *RECOMP_CTX c) {
    wr32(0xae03dcu, (uint32_t)(c->r[0]));  /* 009b6775 MOV dword ptr [0xae03dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b677a RET */
}
__attribute__((noinline)) void fn_009b6780(X86 *RECOMP_CTX c) {
    {   /* 009b6780 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6785u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b6780u; recomp_jump(c, 0x9b6785u); return;
}
__attribute__((noinline)) void fn_009b6785(X86 *RECOMP_CTX c) {
    wr32(0xae0404u, (uint32_t)(c->r[0]));  /* 009b6785 MOV dword ptr [0xae0404],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b678a RET */
}
__attribute__((noinline)) void fn_009b6790(X86 *RECOMP_CTX c) {
    {   /* 009b6790 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6795u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b6790u; recomp_jump(c, 0x9b6795u); return;
}
__attribute__((noinline)) void fn_009b6795(X86 *RECOMP_CTX c) {
    wr32(0xae03e8u, (uint32_t)(c->r[0]));  /* 009b6795 MOV dword ptr [0xae03e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b679a RET */
}
__attribute__((noinline)) void fn_009b67a0(X86 *RECOMP_CTX c) {
    {   /* 009b67a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b67a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b67a0u; recomp_jump(c, 0x9b67a5u); return;
}
__attribute__((noinline)) void fn_009b67a5(X86 *RECOMP_CTX c) {
    wr32(0xae03c0u, (uint32_t)(c->r[0]));  /* 009b67a5 MOV dword ptr [0xae03c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b67aa RET */
}
__attribute__((noinline)) void fn_009b67b0(X86 *RECOMP_CTX c) {
    {   /* 009b67b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b67b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b67b0u; recomp_jump(c, 0x9b67b5u); return;
}
__attribute__((noinline)) void fn_009b67b5(X86 *RECOMP_CTX c) {
    wr32(0xae0410u, (uint32_t)(c->r[0]));  /* 009b67b5 MOV dword ptr [0xae0410],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b67ba RET */
}
__attribute__((noinline)) void fn_009b67c0(X86 *RECOMP_CTX c) {
    {   /* 009b67c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b67c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b67c0u; recomp_jump(c, 0x9b67c5u); return;
}
__attribute__((noinline)) void fn_009b67c5(X86 *RECOMP_CTX c) {
    wr32(0xae03ccu, (uint32_t)(c->r[0]));  /* 009b67c5 MOV dword ptr [0xae03cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b67ca RET */
}
__attribute__((noinline)) void fn_009b67d0(X86 *RECOMP_CTX c) {
    {   /* 009b67d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b67d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b67d0u; recomp_jump(c, 0x9b67d5u); return;
}
__attribute__((noinline)) void fn_009b67d5(X86 *RECOMP_CTX c) {
    wr32(0xae03d4u, (uint32_t)(c->r[0]));  /* 009b67d5 MOV dword ptr [0xae03d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b67da RET */
}
__attribute__((noinline)) void fn_009b67e0(X86 *RECOMP_CTX c) {
    {   /* 009b67e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b67e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b67e0u; recomp_jump(c, 0x9b67e5u); return;
}
__attribute__((noinline)) void fn_009b67e5(X86 *RECOMP_CTX c) {
    wr32(0xae0414u, (uint32_t)(c->r[0]));  /* 009b67e5 MOV dword ptr [0xae0414],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b67ea RET */
}
__attribute__((noinline)) void fn_009b67f0(X86 *RECOMP_CTX c) {
    {   /* 009b67f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b67f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b67f0u; recomp_jump(c, 0x9b67f5u); return;
}
__attribute__((noinline)) void fn_009b67f5(X86 *RECOMP_CTX c) {
    wr32(0xae03fcu, (uint32_t)(c->r[0]));  /* 009b67f5 MOV dword ptr [0xae03fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b67fa RET */
}
__attribute__((noinline)) void fn_009b6800(X86 *RECOMP_CTX c) {
    {   /* 009b6800 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6805u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b6800u; recomp_jump(c, 0x9b6805u); return;
}
__attribute__((noinline)) void fn_009b6805(X86 *RECOMP_CTX c) {
    wr32(0xae03d0u, (uint32_t)(c->r[0]));  /* 009b6805 MOV dword ptr [0xae03d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b680a RET */
}
__attribute__((noinline)) void fn_009b6810(X86 *RECOMP_CTX c) {
    {   /* 009b6810 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6815u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b6810u; recomp_jump(c, 0x9b6815u); return;
}
__attribute__((noinline)) void fn_009b6815(X86 *RECOMP_CTX c) {
    wr32(0xae040cu, (uint32_t)(c->r[0]));  /* 009b6815 MOV dword ptr [0xae040c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b681a RET */
}
__attribute__((noinline)) void fn_009b6820(X86 *RECOMP_CTX c) {
    {   /* 009b6820 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6825u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b6820u; recomp_jump(c, 0x9b6825u); return;
}
__attribute__((noinline)) void fn_009b6825(X86 *RECOMP_CTX c) {
    wr32(0xae03c8u, (uint32_t)(c->r[0]));  /* 009b6825 MOV dword ptr [0xae03c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b682a RET */
}
__attribute__((noinline)) void fn_009b6830(X86 *RECOMP_CTX c) {
    {   /* 009b6830 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6835u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b6830u; recomp_jump(c, 0x9b6835u); return;
}
__attribute__((noinline)) void fn_009b6835(X86 *RECOMP_CTX c) {
    wr32(0xae03e4u, (uint32_t)(c->r[0]));  /* 009b6835 MOV dword ptr [0xae03e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b683a RET */
}
__attribute__((noinline)) void fn_009b6840(X86 *RECOMP_CTX c) {
    {   /* 009b6840 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6845u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b6840u; recomp_jump(c, 0x9b6845u); return;
}
__attribute__((noinline)) void fn_009b6845(X86 *RECOMP_CTX c) {
    wr32(0xae03f4u, (uint32_t)(c->r[0]));  /* 009b6845 MOV dword ptr [0xae03f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b684a RET */
}
__attribute__((noinline)) void fn_009b6850(X86 *RECOMP_CTX c) {
    {   /* 009b6850 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6855u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b6850u; recomp_jump(c, 0x9b6855u); return;
}
__attribute__((noinline)) void fn_009b6855(X86 *RECOMP_CTX c) {
    wr32(0xae03f0u, (uint32_t)(c->r[0]));  /* 009b6855 MOV dword ptr [0xae03f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b685a RET */
}
__attribute__((noinline)) void fn_009b6860(X86 *RECOMP_CTX c) {
    {   /* 009b6860 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6865u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b6860u; recomp_jump(c, 0x9b6865u); return;
}
__attribute__((noinline)) void fn_009b6865(X86 *RECOMP_CTX c) {
    wr32(0xae03f8u, (uint32_t)(c->r[0]));  /* 009b6865 MOV dword ptr [0xae03f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b686a RET */
}
__attribute__((noinline)) void fn_009b6870(X86 *RECOMP_CTX c) {
    {   /* 009b6870 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6875u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b6870u; recomp_jump(c, 0x9b6875u); return;
}
__attribute__((noinline)) void fn_009b6875(X86 *RECOMP_CTX c) {
    wr32(0xae03ecu, (uint32_t)(c->r[0]));  /* 009b6875 MOV dword ptr [0xae03ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b687a RET */
}
__attribute__((noinline)) void fn_009b6880(X86 *RECOMP_CTX c) {
    {   /* 009b6880 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6885u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b6880u; recomp_jump(c, 0x9b6885u); return;
}
__attribute__((noinline)) void fn_009b6885(X86 *RECOMP_CTX c) {
    wr32(0xae03d8u, (uint32_t)(c->r[0]));  /* 009b6885 MOV dword ptr [0xae03d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b688a RET */
}
__attribute__((noinline)) void fn_009b6890(X86 *RECOMP_CTX c) {
    {   /* 009b6890 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6895u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b6890u; recomp_jump(c, 0x9b6895u); return;
}
__attribute__((noinline)) void fn_009b6895(X86 *RECOMP_CTX c) {
    wr32(0xae0400u, (uint32_t)(c->r[0]));  /* 009b6895 MOV dword ptr [0xae0400],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b689a RET */
}
__attribute__((noinline)) void fn_009b68a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae0408u;  /* 009b68a0 MOV ECX,0xae0408 */
    c->eip = 0x9b68a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009b68a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b68b0(X86 *RECOMP_CTX c) {
    {   /* 009b68b0 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b68b5 PUSH 0xa2108c */
        uint32_t v_ = 0xa2108cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae03b8u;  /* 009b68ba MOV ECX,0xae03b8 */
    {   /* 009b68bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b68c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9b68bfu; recomp_jump(c, 0x9b68c4u); return;
}
__attribute__((noinline)) void fn_009b68c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b68c4 RET */
}
__attribute__((noinline)) void fn_009b68d0(X86 *RECOMP_CTX c) {
    {   /* 009b68d0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b68d5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b68d0u; recomp_jump(c, 0x9b68d5u); return;
}
__attribute__((noinline)) void fn_009b68d5(X86 *RECOMP_CTX c) {
    wr32(0xae06a4u, (uint32_t)(c->r[0]));  /* 009b68d5 MOV dword ptr [0xae06a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b68da RET */
}
__attribute__((noinline)) void fn_009b68e0(X86 *RECOMP_CTX c) {
    {   /* 009b68e0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b68e5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b68e0u; recomp_jump(c, 0x9b68e5u); return;
}
__attribute__((noinline)) void fn_009b68e5(X86 *RECOMP_CTX c) {
    wr32(0xae0688u, (uint32_t)(c->r[0]));  /* 009b68e5 MOV dword ptr [0xae0688],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b68ea RET */
}
__attribute__((noinline)) void fn_009b68f0(X86 *RECOMP_CTX c) {
    {   /* 009b68f0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b68f5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b68f0u; recomp_jump(c, 0x9b68f5u); return;
}
__attribute__((noinline)) void fn_009b68f5(X86 *RECOMP_CTX c) {
    wr32(0xae06a0u, (uint32_t)(c->r[0]));  /* 009b68f5 MOV dword ptr [0xae06a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b68fa RET */
}
__attribute__((noinline)) void fn_009b6900(X86 *RECOMP_CTX c) {
    {   /* 009b6900 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6905u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b6900u; recomp_jump(c, 0x9b6905u); return;
}
__attribute__((noinline)) void fn_009b6905(X86 *RECOMP_CTX c) {
    wr32(0xae06e0u, (uint32_t)(c->r[0]));  /* 009b6905 MOV dword ptr [0xae06e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b690a RET */
}
__attribute__((noinline)) void fn_009b6910(X86 *RECOMP_CTX c) {
    {   /* 009b6910 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6915u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b6910u; recomp_jump(c, 0x9b6915u); return;
}
__attribute__((noinline)) void fn_009b6915(X86 *RECOMP_CTX c) {
    wr32(0xae06bcu, (uint32_t)(c->r[0]));  /* 009b6915 MOV dword ptr [0xae06bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b691a RET */
}
__attribute__((noinline)) void fn_009b6920(X86 *RECOMP_CTX c) {
    {   /* 009b6920 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6925u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b6920u; recomp_jump(c, 0x9b6925u); return;
}
__attribute__((noinline)) void fn_009b6925(X86 *RECOMP_CTX c) {
    wr32(0xae0684u, (uint32_t)(c->r[0]));  /* 009b6925 MOV dword ptr [0xae0684],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b692a RET */
}
__attribute__((noinline)) void fn_009b6930(X86 *RECOMP_CTX c) {
    {   /* 009b6930 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6935u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b6930u; recomp_jump(c, 0x9b6935u); return;
}
__attribute__((noinline)) void fn_009b6935(X86 *RECOMP_CTX c) {
    wr32(0xae06f4u, (uint32_t)(c->r[0]));  /* 009b6935 MOV dword ptr [0xae06f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b693a RET */
}
__attribute__((noinline)) void fn_009b6940(X86 *RECOMP_CTX c) {
    {   /* 009b6940 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6945u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b6940u; recomp_jump(c, 0x9b6945u); return;
}
__attribute__((noinline)) void fn_009b6945(X86 *RECOMP_CTX c) {
    wr32(0xae0690u, (uint32_t)(c->r[0]));  /* 009b6945 MOV dword ptr [0xae0690],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b694a RET */
}
__attribute__((noinline)) void fn_009b6950(X86 *RECOMP_CTX c) {
    {   /* 009b6950 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6955u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b6950u; recomp_jump(c, 0x9b6955u); return;
}
__attribute__((noinline)) void fn_009b6955(X86 *RECOMP_CTX c) {
    wr32(0xae0698u, (uint32_t)(c->r[0]));  /* 009b6955 MOV dword ptr [0xae0698],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b695a RET */
}
__attribute__((noinline)) void fn_009b6960(X86 *RECOMP_CTX c) {
    {   /* 009b6960 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6965u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b6960u; recomp_jump(c, 0x9b6965u); return;
}
__attribute__((noinline)) void fn_009b6965(X86 *RECOMP_CTX c) {
    wr32(0xae06f8u, (uint32_t)(c->r[0]));  /* 009b6965 MOV dword ptr [0xae06f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b696a RET */
}
__attribute__((noinline)) void fn_009b6970(X86 *RECOMP_CTX c) {
    {   /* 009b6970 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6975u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b6970u; recomp_jump(c, 0x9b6975u); return;
}
__attribute__((noinline)) void fn_009b6975(X86 *RECOMP_CTX c) {
    wr32(0xae06d0u, (uint32_t)(c->r[0]));  /* 009b6975 MOV dword ptr [0xae06d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b697a RET */
}
__attribute__((noinline)) void fn_009b6980(X86 *RECOMP_CTX c) {
    {   /* 009b6980 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6985u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b6980u; recomp_jump(c, 0x9b6985u); return;
}
__attribute__((noinline)) void fn_009b6985(X86 *RECOMP_CTX c) {
    wr32(0xae0694u, (uint32_t)(c->r[0]));  /* 009b6985 MOV dword ptr [0xae0694],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b698a RET */
}
__attribute__((noinline)) void fn_009b6990(X86 *RECOMP_CTX c) {
    {   /* 009b6990 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6995u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b6990u; recomp_jump(c, 0x9b6995u); return;
}
__attribute__((noinline)) void fn_009b6995(X86 *RECOMP_CTX c) {
    wr32(0xae06f0u, (uint32_t)(c->r[0]));  /* 009b6995 MOV dword ptr [0xae06f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b699a RET */
}
__attribute__((noinline)) void fn_009b69a0(X86 *RECOMP_CTX c) {
    {   /* 009b69a0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b69a5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b69a0u; recomp_jump(c, 0x9b69a5u); return;
}
__attribute__((noinline)) void fn_009b69a5(X86 *RECOMP_CTX c) {
    wr32(0xae068cu, (uint32_t)(c->r[0]));  /* 009b69a5 MOV dword ptr [0xae068c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b69aa RET */
}
__attribute__((noinline)) void fn_009b69b0(X86 *RECOMP_CTX c) {
    {   /* 009b69b0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b69b5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b69b0u; recomp_jump(c, 0x9b69b5u); return;
}
__attribute__((noinline)) void fn_009b69b5(X86 *RECOMP_CTX c) {
    wr32(0xae06a8u, (uint32_t)(c->r[0]));  /* 009b69b5 MOV dword ptr [0xae06a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b69ba RET */
}
__attribute__((noinline)) void fn_009b69c0(X86 *RECOMP_CTX c) {
    {   /* 009b69c0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b69c5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b69c0u; recomp_jump(c, 0x9b69c5u); return;
}
__attribute__((noinline)) void fn_009b69c5(X86 *RECOMP_CTX c) {
    wr32(0xae06c8u, (uint32_t)(c->r[0]));  /* 009b69c5 MOV dword ptr [0xae06c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b69ca RET */
}
__attribute__((noinline)) void fn_009b69d0(X86 *RECOMP_CTX c) {
    {   /* 009b69d0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b69d5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b69d0u; recomp_jump(c, 0x9b69d5u); return;
}
__attribute__((noinline)) void fn_009b69d5(X86 *RECOMP_CTX c) {
    wr32(0xae06c4u, (uint32_t)(c->r[0]));  /* 009b69d5 MOV dword ptr [0xae06c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b69da RET */
}
__attribute__((noinline)) void fn_009b69e0(X86 *RECOMP_CTX c) {
    {   /* 009b69e0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b69e5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b69e0u; recomp_jump(c, 0x9b69e5u); return;
}
__attribute__((noinline)) void fn_009b69e5(X86 *RECOMP_CTX c) {
    wr32(0xae06ccu, (uint32_t)(c->r[0]));  /* 009b69e5 MOV dword ptr [0xae06cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b69ea RET */
}
__attribute__((noinline)) void fn_009b69f0(X86 *RECOMP_CTX c) {
    {   /* 009b69f0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b69f5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b69f0u; recomp_jump(c, 0x9b69f5u); return;
}
__attribute__((noinline)) void fn_009b69f5(X86 *RECOMP_CTX c) {
    wr32(0xae06c0u, (uint32_t)(c->r[0]));  /* 009b69f5 MOV dword ptr [0xae06c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b69fa RET */
}
__attribute__((noinline)) void fn_009b6a00(X86 *RECOMP_CTX c) {
    {   /* 009b6a00 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6a05u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b6a00u; recomp_jump(c, 0x9b6a05u); return;
}
__attribute__((noinline)) void fn_009b6a05(X86 *RECOMP_CTX c) {
    wr32(0xae069cu, (uint32_t)(c->r[0]));  /* 009b6a05 MOV dword ptr [0xae069c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6a0a RET */
}
__attribute__((noinline)) void fn_009b6a10(X86 *RECOMP_CTX c) {
    {   /* 009b6a10 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6a15u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b6a10u; recomp_jump(c, 0x9b6a15u); return;
}
__attribute__((noinline)) void fn_009b6a15(X86 *RECOMP_CTX c) {
    wr32(0xae06d4u, (uint32_t)(c->r[0]));  /* 009b6a15 MOV dword ptr [0xae06d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6a1a RET */
}
__attribute__((noinline)) void fn_009b6a20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae06e4u;  /* 009b6a20 MOV ECX,0xae06e4 */
    c->eip = 0x9b6a25u; recomp_jump(c, 0x6f0c20u); return;  /* 009b6a25 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b6a30(X86 *RECOMP_CTX c) {
    {   /* 009b6a30 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6a35 PUSH 0xa2136c */
        uint32_t v_ = 0xa2136cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae06b4u;  /* 009b6a3a MOV ECX,0xae06b4 */
    {   /* 009b6a3f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6a44u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9b6a3fu; recomp_jump(c, 0x9b6a44u); return;
}
__attribute__((noinline)) void fn_009b6a44(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6a44 RET */
}
__attribute__((noinline)) void fn_009b6a50(X86 *RECOMP_CTX c) {
    {   /* 009b6a50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6a52 PUSH 0xa21388 */
        uint32_t v_ = 0xa21388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae06d8u;  /* 009b6a57 MOV ECX,0xae06d8 */
    {   /* 009b6a5c CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6a61u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9b6a5cu; recomp_jump(c, 0x9b6a61u); return;
}
__attribute__((noinline)) void fn_009b6a61(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6a61 RET */
}
__attribute__((noinline)) void fn_009b6a70(X86 *RECOMP_CTX c) {
    {   /* 009b6a70 PUSH 0xae06d8 */
        uint32_t v_ = 0xae06d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6a75 PUSH 0xa2139c */
        uint32_t v_ = 0xa2139cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae06acu;  /* 009b6a7a MOV ECX,0xae06ac */
    {   /* 009b6a7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6a84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9b6a7fu; recomp_jump(c, 0x9b6a84u); return;
}
__attribute__((noinline)) void fn_009b6a84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6a84 RET */
}
__attribute__((noinline)) void fn_009b6a90(X86 *RECOMP_CTX c) {
    {   /* 009b6a90 PUSH 0xae06d8 */
        uint32_t v_ = 0xae06d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6a95 PUSH 0xa213b4 */
        uint32_t v_ = 0xa213b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae06e8u;  /* 009b6a9a MOV ECX,0xae06e8 */
    {   /* 009b6a9f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6aa4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9b6a9fu; recomp_jump(c, 0x9b6aa4u); return;
}
__attribute__((noinline)) void fn_009b6aa4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6aa4 RET */
}
__attribute__((noinline)) void fn_009b6ab0(X86 *RECOMP_CTX c) {
    {   /* 009b6ab0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6ab5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b6ab0u; recomp_jump(c, 0x9b6ab5u); return;
}
__attribute__((noinline)) void fn_009b6ab5(X86 *RECOMP_CTX c) {
    wr32(0xae072cu, (uint32_t)(c->r[0]));  /* 009b6ab5 MOV dword ptr [0xae072c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6aba RET */
}
__attribute__((noinline)) void fn_009b6ac0(X86 *RECOMP_CTX c) {
    {   /* 009b6ac0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6ac5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b6ac0u; recomp_jump(c, 0x9b6ac5u); return;
}
__attribute__((noinline)) void fn_009b6ac5(X86 *RECOMP_CTX c) {
    wr32(0xae0708u, (uint32_t)(c->r[0]));  /* 009b6ac5 MOV dword ptr [0xae0708],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6aca RET */
}
__attribute__((noinline)) void fn_009b6ad0(X86 *RECOMP_CTX c) {
    {   /* 009b6ad0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6ad5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b6ad0u; recomp_jump(c, 0x9b6ad5u); return;
}
__attribute__((noinline)) void fn_009b6ad5(X86 *RECOMP_CTX c) {
    wr32(0xae0720u, (uint32_t)(c->r[0]));  /* 009b6ad5 MOV dword ptr [0xae0720],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6ada RET */
}
__attribute__((noinline)) void fn_009b6ae0(X86 *RECOMP_CTX c) {
    {   /* 009b6ae0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6ae5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b6ae0u; recomp_jump(c, 0x9b6ae5u); return;
}
__attribute__((noinline)) void fn_009b6ae5(X86 *RECOMP_CTX c) {
    wr32(0xae0750u, (uint32_t)(c->r[0]));  /* 009b6ae5 MOV dword ptr [0xae0750],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6aea RET */
}
__attribute__((noinline)) void fn_009b6af0(X86 *RECOMP_CTX c) {
    {   /* 009b6af0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6af5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b6af0u; recomp_jump(c, 0x9b6af5u); return;
}
__attribute__((noinline)) void fn_009b6af5(X86 *RECOMP_CTX c) {
    wr32(0xae0734u, (uint32_t)(c->r[0]));  /* 009b6af5 MOV dword ptr [0xae0734],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6afa RET */
}
__attribute__((noinline)) void fn_009b6b00(X86 *RECOMP_CTX c) {
    {   /* 009b6b00 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6b05u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b6b00u; recomp_jump(c, 0x9b6b05u); return;
}
__attribute__((noinline)) void fn_009b6b05(X86 *RECOMP_CTX c) {
    wr32(0xae0704u, (uint32_t)(c->r[0]));  /* 009b6b05 MOV dword ptr [0xae0704],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6b0a RET */
}
__attribute__((noinline)) void fn_009b6b10(X86 *RECOMP_CTX c) {
    {   /* 009b6b10 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6b15u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b6b10u; recomp_jump(c, 0x9b6b15u); return;
}
__attribute__((noinline)) void fn_009b6b15(X86 *RECOMP_CTX c) {
    wr32(0xae075cu, (uint32_t)(c->r[0]));  /* 009b6b15 MOV dword ptr [0xae075c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6b1a RET */
}
__attribute__((noinline)) void fn_009b6b20(X86 *RECOMP_CTX c) {
    {   /* 009b6b20 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6b25u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b6b20u; recomp_jump(c, 0x9b6b25u); return;
}
__attribute__((noinline)) void fn_009b6b25(X86 *RECOMP_CTX c) {
    wr32(0xae0710u, (uint32_t)(c->r[0]));  /* 009b6b25 MOV dword ptr [0xae0710],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6b2a RET */
}
__attribute__((noinline)) void fn_009b6b30(X86 *RECOMP_CTX c) {
    {   /* 009b6b30 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6b35u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b6b30u; recomp_jump(c, 0x9b6b35u); return;
}
__attribute__((noinline)) void fn_009b6b35(X86 *RECOMP_CTX c) {
    wr32(0xae0718u, (uint32_t)(c->r[0]));  /* 009b6b35 MOV dword ptr [0xae0718],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6b3a RET */
}
__attribute__((noinline)) void fn_009b6b40(X86 *RECOMP_CTX c) {
    {   /* 009b6b40 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6b45u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b6b40u; recomp_jump(c, 0x9b6b45u); return;
}
__attribute__((noinline)) void fn_009b6b45(X86 *RECOMP_CTX c) {
    wr32(0xae0760u, (uint32_t)(c->r[0]));  /* 009b6b45 MOV dword ptr [0xae0760],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6b4a RET */
}
__attribute__((noinline)) void fn_009b6b50(X86 *RECOMP_CTX c) {
    {   /* 009b6b50 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6b55u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b6b50u; recomp_jump(c, 0x9b6b55u); return;
}
__attribute__((noinline)) void fn_009b6b55(X86 *RECOMP_CTX c) {
    wr32(0xae0748u, (uint32_t)(c->r[0]));  /* 009b6b55 MOV dword ptr [0xae0748],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6b5a RET */
}
__attribute__((noinline)) void fn_009b6b60(X86 *RECOMP_CTX c) {
    {   /* 009b6b60 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6b65u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b6b60u; recomp_jump(c, 0x9b6b65u); return;
}
__attribute__((noinline)) void fn_009b6b65(X86 *RECOMP_CTX c) {
    wr32(0xae0714u, (uint32_t)(c->r[0]));  /* 009b6b65 MOV dword ptr [0xae0714],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6b6a RET */
}
__attribute__((noinline)) void fn_009b6b70(X86 *RECOMP_CTX c) {
    {   /* 009b6b70 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6b75u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b6b70u; recomp_jump(c, 0x9b6b75u); return;
}
__attribute__((noinline)) void fn_009b6b75(X86 *RECOMP_CTX c) {
    wr32(0xae0758u, (uint32_t)(c->r[0]));  /* 009b6b75 MOV dword ptr [0xae0758],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6b7a RET */
}
__attribute__((noinline)) void fn_009b6b80(X86 *RECOMP_CTX c) {
    {   /* 009b6b80 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6b85u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b6b80u; recomp_jump(c, 0x9b6b85u); return;
}
__attribute__((noinline)) void fn_009b6b85(X86 *RECOMP_CTX c) {
    wr32(0xae070cu, (uint32_t)(c->r[0]));  /* 009b6b85 MOV dword ptr [0xae070c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6b8a RET */
}
__attribute__((noinline)) void fn_009b6b90(X86 *RECOMP_CTX c) {
    {   /* 009b6b90 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6b95u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b6b90u; recomp_jump(c, 0x9b6b95u); return;
}
__attribute__((noinline)) void fn_009b6b95(X86 *RECOMP_CTX c) {
    wr32(0xae0730u, (uint32_t)(c->r[0]));  /* 009b6b95 MOV dword ptr [0xae0730],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6b9a RET */
}
__attribute__((noinline)) void fn_009b6ba0(X86 *RECOMP_CTX c) {
    {   /* 009b6ba0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6ba5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b6ba0u; recomp_jump(c, 0x9b6ba5u); return;
}
__attribute__((noinline)) void fn_009b6ba5(X86 *RECOMP_CTX c) {
    wr32(0xae0740u, (uint32_t)(c->r[0]));  /* 009b6ba5 MOV dword ptr [0xae0740],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6baa RET */
}
__attribute__((noinline)) void fn_009b6bb0(X86 *RECOMP_CTX c) {
    {   /* 009b6bb0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6bb5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b6bb0u; recomp_jump(c, 0x9b6bb5u); return;
}
__attribute__((noinline)) void fn_009b6bb5(X86 *RECOMP_CTX c) {
    wr32(0xae073cu, (uint32_t)(c->r[0]));  /* 009b6bb5 MOV dword ptr [0xae073c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6bba RET */
}
__attribute__((noinline)) void fn_009b6bc0(X86 *RECOMP_CTX c) {
    {   /* 009b6bc0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6bc5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b6bc0u; recomp_jump(c, 0x9b6bc5u); return;
}
__attribute__((noinline)) void fn_009b6bc5(X86 *RECOMP_CTX c) {
    wr32(0xae0744u, (uint32_t)(c->r[0]));  /* 009b6bc5 MOV dword ptr [0xae0744],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6bca RET */
}
__attribute__((noinline)) void fn_009b6bd0(X86 *RECOMP_CTX c) {
    {   /* 009b6bd0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6bd5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b6bd0u; recomp_jump(c, 0x9b6bd5u); return;
}
__attribute__((noinline)) void fn_009b6bd5(X86 *RECOMP_CTX c) {
    wr32(0xae0738u, (uint32_t)(c->r[0]));  /* 009b6bd5 MOV dword ptr [0xae0738],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6bda RET */
}
__attribute__((noinline)) void fn_009b6be0(X86 *RECOMP_CTX c) {
    {   /* 009b6be0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6be5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b6be0u; recomp_jump(c, 0x9b6be5u); return;
}
__attribute__((noinline)) void fn_009b6be5(X86 *RECOMP_CTX c) {
    wr32(0xae071cu, (uint32_t)(c->r[0]));  /* 009b6be5 MOV dword ptr [0xae071c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6bea RET */
}
__attribute__((noinline)) void fn_009b6bf0(X86 *RECOMP_CTX c) {
    {   /* 009b6bf0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6bf5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b6bf0u; recomp_jump(c, 0x9b6bf5u); return;
}
__attribute__((noinline)) void fn_009b6bf5(X86 *RECOMP_CTX c) {
    wr32(0xae074cu, (uint32_t)(c->r[0]));  /* 009b6bf5 MOV dword ptr [0xae074c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6bfa RET */
}
__attribute__((noinline)) void fn_009b6c00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae0754u;  /* 009b6c00 MOV ECX,0xae0754 */
    c->eip = 0x9b6c05u; recomp_jump(c, 0x6f0c20u); return;  /* 009b6c05 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b6c10(X86 *RECOMP_CTX c) {
    {   /* 009b6c10 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6c15 PUSH 0xa215e4 */
        uint32_t v_ = 0xa215e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0724u;  /* 009b6c1a MOV ECX,0xae0724 */
    {   /* 009b6c1f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6c24u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9b6c1fu; recomp_jump(c, 0x9b6c24u); return;
}
__attribute__((noinline)) void fn_009b6c24(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6c24 RET */
}
__attribute__((noinline)) void fn_009b6c30(X86 *RECOMP_CTX c) {
    {   /* 009b6c30 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6c35u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b6c30u; recomp_jump(c, 0x9b6c35u); return;
}
__attribute__((noinline)) void fn_009b6c35(X86 *RECOMP_CTX c) {
    wr32(0xae07d8u, (uint32_t)(c->r[0]));  /* 009b6c35 MOV dword ptr [0xae07d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6c3a RET */
}
__attribute__((noinline)) void fn_009b6c40(X86 *RECOMP_CTX c) {
    {   /* 009b6c40 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6c45u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b6c40u; recomp_jump(c, 0x9b6c45u); return;
}
__attribute__((noinline)) void fn_009b6c45(X86 *RECOMP_CTX c) {
    wr32(0xae07acu, (uint32_t)(c->r[0]));  /* 009b6c45 MOV dword ptr [0xae07ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6c4a RET */
}
__attribute__((noinline)) void fn_009b6c50(X86 *RECOMP_CTX c) {
    {   /* 009b6c50 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6c55u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b6c50u; recomp_jump(c, 0x9b6c55u); return;
}
__attribute__((noinline)) void fn_009b6c55(X86 *RECOMP_CTX c) {
    wr32(0xae07d4u, (uint32_t)(c->r[0]));  /* 009b6c55 MOV dword ptr [0xae07d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6c5a RET */
}
__attribute__((noinline)) void fn_009b6c60(X86 *RECOMP_CTX c) {
    {   /* 009b6c60 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6c65u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b6c60u; recomp_jump(c, 0x9b6c65u); return;
}
__attribute__((noinline)) void fn_009b6c65(X86 *RECOMP_CTX c) {
    wr32(0xae0864u, (uint32_t)(c->r[0]));  /* 009b6c65 MOV dword ptr [0xae0864],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6c6a RET */
}
__attribute__((noinline)) void fn_009b6c70(X86 *RECOMP_CTX c) {
    {   /* 009b6c70 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6c75u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b6c70u; recomp_jump(c, 0x9b6c75u); return;
}
__attribute__((noinline)) void fn_009b6c75(X86 *RECOMP_CTX c) {
    wr32(0xae0808u, (uint32_t)(c->r[0]));  /* 009b6c75 MOV dword ptr [0xae0808],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6c7a RET */
}
__attribute__((noinline)) void fn_009b6c80(X86 *RECOMP_CTX c) {
    {   /* 009b6c80 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6c85u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b6c80u; recomp_jump(c, 0x9b6c85u); return;
}
__attribute__((noinline)) void fn_009b6c85(X86 *RECOMP_CTX c) {
    wr32(0xae07a0u, (uint32_t)(c->r[0]));  /* 009b6c85 MOV dword ptr [0xae07a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6c8a RET */
}
__attribute__((noinline)) void fn_009b6c90(X86 *RECOMP_CTX c) {
    {   /* 009b6c90 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6c95u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b6c90u; recomp_jump(c, 0x9b6c95u); return;
}
__attribute__((noinline)) void fn_009b6c95(X86 *RECOMP_CTX c) {
    wr32(0xae0878u, (uint32_t)(c->r[0]));  /* 009b6c95 MOV dword ptr [0xae0878],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6c9a RET */
}
__attribute__((noinline)) void fn_009b6ca0(X86 *RECOMP_CTX c) {
    {   /* 009b6ca0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6ca5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b6ca0u; recomp_jump(c, 0x9b6ca5u); return;
}
__attribute__((noinline)) void fn_009b6ca5(X86 *RECOMP_CTX c) {
    wr32(0xae07c4u, (uint32_t)(c->r[0]));  /* 009b6ca5 MOV dword ptr [0xae07c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6caa RET */
}
__attribute__((noinline)) void fn_009b6cb0(X86 *RECOMP_CTX c) {
    {   /* 009b6cb0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6cb5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b6cb0u; recomp_jump(c, 0x9b6cb5u); return;
}
__attribute__((noinline)) void fn_009b6cb5(X86 *RECOMP_CTX c) {
    wr32(0xae07ccu, (uint32_t)(c->r[0]));  /* 009b6cb5 MOV dword ptr [0xae07cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6cba RET */
}
__attribute__((noinline)) void fn_009b6cc0(X86 *RECOMP_CTX c) {
    {   /* 009b6cc0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6cc5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b6cc0u; recomp_jump(c, 0x9b6cc5u); return;
}
__attribute__((noinline)) void fn_009b6cc5(X86 *RECOMP_CTX c) {
    wr32(0xae0980u, (uint32_t)(c->r[0]));  /* 009b6cc5 MOV dword ptr [0xae0980],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6cca RET */
}
__attribute__((noinline)) void fn_009b6cd0(X86 *RECOMP_CTX c) {
    {   /* 009b6cd0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6cd5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b6cd0u; recomp_jump(c, 0x9b6cd5u); return;
}
__attribute__((noinline)) void fn_009b6cd5(X86 *RECOMP_CTX c) {
    wr32(0xae085cu, (uint32_t)(c->r[0]));  /* 009b6cd5 MOV dword ptr [0xae085c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6cda RET */
}
__attribute__((noinline)) void fn_009b6ce0(X86 *RECOMP_CTX c) {
    {   /* 009b6ce0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6ce5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b6ce0u; recomp_jump(c, 0x9b6ce5u); return;
}
__attribute__((noinline)) void fn_009b6ce5(X86 *RECOMP_CTX c) {
    wr32(0xae07c8u, (uint32_t)(c->r[0]));  /* 009b6ce5 MOV dword ptr [0xae07c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6cea RET */
}
__attribute__((noinline)) void fn_009b6cf0(X86 *RECOMP_CTX c) {
    {   /* 009b6cf0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6cf5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b6cf0u; recomp_jump(c, 0x9b6cf5u); return;
}
__attribute__((noinline)) void fn_009b6cf5(X86 *RECOMP_CTX c) {
    wr32(0xae0874u, (uint32_t)(c->r[0]));  /* 009b6cf5 MOV dword ptr [0xae0874],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6cfa RET */
}
__attribute__((noinline)) void fn_009b6d00(X86 *RECOMP_CTX c) {
    {   /* 009b6d00 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6d05u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b6d00u; recomp_jump(c, 0x9b6d05u); return;
}
__attribute__((noinline)) void fn_009b6d05(X86 *RECOMP_CTX c) {
    wr32(0xae07b0u, (uint32_t)(c->r[0]));  /* 009b6d05 MOV dword ptr [0xae07b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6d0a RET */
}
__attribute__((noinline)) void fn_009b6d10(X86 *RECOMP_CTX c) {
    {   /* 009b6d10 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6d15u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b6d10u; recomp_jump(c, 0x9b6d15u); return;
}
__attribute__((noinline)) void fn_009b6d15(X86 *RECOMP_CTX c) {
    wr32(0xae07dcu, (uint32_t)(c->r[0]));  /* 009b6d15 MOV dword ptr [0xae07dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6d1a RET */
}
__attribute__((noinline)) void fn_009b6d20(X86 *RECOMP_CTX c) {
    {   /* 009b6d20 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6d25u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b6d20u; recomp_jump(c, 0x9b6d25u); return;
}
__attribute__((noinline)) void fn_009b6d25(X86 *RECOMP_CTX c) {
    wr32(0xae0824u, (uint32_t)(c->r[0]));  /* 009b6d25 MOV dword ptr [0xae0824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6d2a RET */
}
__attribute__((noinline)) void fn_009b6d30(X86 *RECOMP_CTX c) {
    {   /* 009b6d30 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6d35u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b6d30u; recomp_jump(c, 0x9b6d35u); return;
}
__attribute__((noinline)) void fn_009b6d35(X86 *RECOMP_CTX c) {
    wr32(0xae0820u, (uint32_t)(c->r[0]));  /* 009b6d35 MOV dword ptr [0xae0820],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6d3a RET */
}
__attribute__((noinline)) void fn_009b6d40(X86 *RECOMP_CTX c) {
    {   /* 009b6d40 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6d45u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b6d40u; recomp_jump(c, 0x9b6d45u); return;
}
__attribute__((noinline)) void fn_009b6d45(X86 *RECOMP_CTX c) {
    wr32(0xae0850u, (uint32_t)(c->r[0]));  /* 009b6d45 MOV dword ptr [0xae0850],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6d4a RET */
}
__attribute__((noinline)) void fn_009b6d50(X86 *RECOMP_CTX c) {
    {   /* 009b6d50 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6d55u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b6d50u; recomp_jump(c, 0x9b6d55u); return;
}
__attribute__((noinline)) void fn_009b6d55(X86 *RECOMP_CTX c) {
    wr32(0xae0814u, (uint32_t)(c->r[0]));  /* 009b6d55 MOV dword ptr [0xae0814],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6d5a RET */
}
__attribute__((noinline)) void fn_009b6d60(X86 *RECOMP_CTX c) {
    {   /* 009b6d60 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6d65u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b6d60u; recomp_jump(c, 0x9b6d65u); return;
}
__attribute__((noinline)) void fn_009b6d65(X86 *RECOMP_CTX c) {
    wr32(0xae07d0u, (uint32_t)(c->r[0]));  /* 009b6d65 MOV dword ptr [0xae07d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6d6a RET */
}
__attribute__((noinline)) void fn_009b6d70(X86 *RECOMP_CTX c) {
    {   /* 009b6d70 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6d75u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b6d70u; recomp_jump(c, 0x9b6d75u); return;
}
__attribute__((noinline)) void fn_009b6d75(X86 *RECOMP_CTX c) {
    wr32(0xae0860u, (uint32_t)(c->r[0]));  /* 009b6d75 MOV dword ptr [0xae0860],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6d7a RET */
}
__attribute__((noinline)) void fn_009b6d80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae0870u;  /* 009b6d80 MOV ECX,0xae0870 */
    c->eip = 0x9b6d85u; recomp_jump(c, 0x6f0c20u); return;  /* 009b6d85 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b6d90(X86 *RECOMP_CTX c) {
    {   /* 009b6d90 PUSH 0x45000000 */
        uint32_t v_ = 0x45000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6d95 PUSH 0xa21694 */
        uint32_t v_ = 0xa21694u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0828u;  /* 009b6d9a MOV ECX,0xae0828 */
    {   /* 009b6d9f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6da4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b6d9fu; recomp_jump(c, 0x9b6da4u); return;
}
__attribute__((noinline)) void fn_009b6da4(X86 *RECOMP_CTX c) {
    {   /* 009b6da4 PUSH 0x9e7370 */
        uint32_t v_ = 0x9e7370u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6da9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6daeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6da9u; recomp_jump(c, 0x9b6daeu); return;
}
__attribute__((noinline)) void fn_009b6dae(X86 *RECOMP_CTX c) {
    {   /* 009b6dae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6daf RET */
}
__attribute__((noinline)) void fn_009b6db0(X86 *RECOMP_CTX c) {
    {   /* 009b6db0 PUSH 0x46800000 */
        uint32_t v_ = 0x46800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6db5 PUSH 0xa216ac */
        uint32_t v_ = 0xa216acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae07e8u;  /* 009b6dba MOV ECX,0xae07e8 */
    {   /* 009b6dbf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6dc4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b6dbfu; recomp_jump(c, 0x9b6dc4u); return;
}
__attribute__((noinline)) void fn_009b6dc4(X86 *RECOMP_CTX c) {
    {   /* 009b6dc4 PUSH 0x9e7380 */
        uint32_t v_ = 0x9e7380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6dc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6dceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6dc9u; recomp_jump(c, 0x9b6dceu); return;
}
__attribute__((noinline)) void fn_009b6dce(X86 *RECOMP_CTX c) {
    {   /* 009b6dce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6dcf RET */
}
__attribute__((noinline)) void fn_009b6dd0(X86 *RECOMP_CTX c) {
    {   /* 009b6dd0 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6dd5 PUSH 0xa216c4 */
        uint32_t v_ = 0xa216c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0840u;  /* 009b6dda MOV ECX,0xae0840 */
    {   /* 009b6ddf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6de4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b6ddfu; recomp_jump(c, 0x9b6de4u); return;
}
__attribute__((noinline)) void fn_009b6de4(X86 *RECOMP_CTX c) {
    {   /* 009b6de4 PUSH 0x9e7390 */
        uint32_t v_ = 0x9e7390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6de9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6deeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6de9u; recomp_jump(c, 0x9b6deeu); return;
}
__attribute__((noinline)) void fn_009b6dee(X86 *RECOMP_CTX c) {
    {   /* 009b6dee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6def RET */
}
__attribute__((noinline)) void fn_009b6df0(X86 *RECOMP_CTX c) {
    {   /* 009b6df0 PUSH 0x3d4ccccd */
        uint32_t v_ = 0x3d4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6df5 PUSH 0xa216d8 */
        uint32_t v_ = 0xa216d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0790u;  /* 009b6dfa MOV ECX,0xae0790 */
    {   /* 009b6dff CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6e04u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b6dffu; recomp_jump(c, 0x9b6e04u); return;
}
__attribute__((noinline)) void fn_009b6e04(X86 *RECOMP_CTX c) {
    {   /* 009b6e04 PUSH 0x9e73a0 */
        uint32_t v_ = 0x9e73a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6e09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6e0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6e09u; recomp_jump(c, 0x9b6e0eu); return;
}
__attribute__((noinline)) void fn_009b6e0e(X86 *RECOMP_CTX c) {
    {   /* 009b6e0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6e0f RET */
}
__attribute__((noinline)) void fn_009b6e10(X86 *RECOMP_CTX c) {
    {   /* 009b6e10 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6e15 PUSH 0xa216ec */
        uint32_t v_ = 0xa216ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0798u;  /* 009b6e1a MOV ECX,0xae0798 */
    {   /* 009b6e1f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6e24u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b6e1fu; recomp_jump(c, 0x9b6e24u); return;
}
__attribute__((noinline)) void fn_009b6e24(X86 *RECOMP_CTX c) {
    {   /* 009b6e24 PUSH 0x9e73b0 */
        uint32_t v_ = 0x9e73b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6e29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6e2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6e29u; recomp_jump(c, 0x9b6e2eu); return;
}
__attribute__((noinline)) void fn_009b6e2e(X86 *RECOMP_CTX c) {
    {   /* 009b6e2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6e2f RET */
}
__attribute__((noinline)) void fn_009b6e30(X86 *RECOMP_CTX c) {
    {   /* 009b6e30 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6e35 PUSH 0xa21700 */
        uint32_t v_ = 0xa21700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae07f0u;  /* 009b6e3a MOV ECX,0xae07f0 */
    {   /* 009b6e3f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6e44u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b6e3fu; recomp_jump(c, 0x9b6e44u); return;
}
__attribute__((noinline)) void fn_009b6e44(X86 *RECOMP_CTX c) {
    {   /* 009b6e44 PUSH 0x9e73c0 */
        uint32_t v_ = 0x9e73c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6e49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6e4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6e49u; recomp_jump(c, 0x9b6e4eu); return;
}
__attribute__((noinline)) void fn_009b6e4e(X86 *RECOMP_CTX c) {
    {   /* 009b6e4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6e4f RET */
}
__attribute__((noinline)) void fn_009b6e50(X86 *RECOMP_CTX c) {
    {   /* 009b6e50 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6e55 PUSH 0xa21718 */
        uint32_t v_ = 0xa21718u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae07a4u;  /* 009b6e5a MOV ECX,0xae07a4 */
    {   /* 009b6e5f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6e64u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b6e5fu; recomp_jump(c, 0x9b6e64u); return;
}
__attribute__((noinline)) void fn_009b6e64(X86 *RECOMP_CTX c) {
    {   /* 009b6e64 PUSH 0x9e73d0 */
        uint32_t v_ = 0x9e73d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6e69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6e6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6e69u; recomp_jump(c, 0x9b6e6eu); return;
}
__attribute__((noinline)) void fn_009b6e6e(X86 *RECOMP_CTX c) {
    {   /* 009b6e6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6e6f RET */
}
__attribute__((noinline)) void fn_009b6e70(X86 *RECOMP_CTX c) {
    {   /* 009b6e70 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6e75 PUSH 0xa21734 */
        uint32_t v_ = 0xa21734u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0818u;  /* 009b6e7a MOV ECX,0xae0818 */
    {   /* 009b6e7f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6e84u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b6e7fu; recomp_jump(c, 0x9b6e84u); return;
}
__attribute__((noinline)) void fn_009b6e84(X86 *RECOMP_CTX c) {
    {   /* 009b6e84 PUSH 0x9e73e0 */
        uint32_t v_ = 0x9e73e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6e89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6e8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6e89u; recomp_jump(c, 0x9b6e8eu); return;
}
__attribute__((noinline)) void fn_009b6e8e(X86 *RECOMP_CTX c) {
    {   /* 009b6e8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6e8f RET */
}
__attribute__((noinline)) void fn_009b6e90(X86 *RECOMP_CTX c) {
    {   /* 009b6e90 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6e95 PUSH 0xa21754 */
        uint32_t v_ = 0xa21754u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0788u;  /* 009b6e9a MOV ECX,0xae0788 */
    {   /* 009b6e9f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6ea4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b6e9fu; recomp_jump(c, 0x9b6ea4u); return;
}
__attribute__((noinline)) void fn_009b6ea4(X86 *RECOMP_CTX c) {
    {   /* 009b6ea4 PUSH 0x9e73f0 */
        uint32_t v_ = 0x9e73f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6ea9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6eaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6ea9u; recomp_jump(c, 0x9b6eaeu); return;
}
__attribute__((noinline)) void fn_009b6eae(X86 *RECOMP_CTX c) {
    {   /* 009b6eae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6eaf RET */
}
__attribute__((noinline)) void fn_009b6eb0(X86 *RECOMP_CTX c) {
    {   /* 009b6eb0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6eb5 PUSH 0xa21774 */
        uint32_t v_ = 0xa21774u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0848u;  /* 009b6eba MOV ECX,0xae0848 */
    {   /* 009b6ebf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6ec4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b6ebfu; recomp_jump(c, 0x9b6ec4u); return;
}
__attribute__((noinline)) void fn_009b6ec4(X86 *RECOMP_CTX c) {
    {   /* 009b6ec4 PUSH 0x9e7400 */
        uint32_t v_ = 0x9e7400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6ec9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6eceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6ec9u; recomp_jump(c, 0x9b6eceu); return;
}
__attribute__((noinline)) void fn_009b6ece(X86 *RECOMP_CTX c) {
    {   /* 009b6ece POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6ecf RET */
}
__attribute__((noinline)) void fn_009b6ed0(X86 *RECOMP_CTX c) {
    {   /* 009b6ed0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6ed2 PUSH 0xa21794 */
        uint32_t v_ = 0xa21794u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae07f8u;  /* 009b6ed7 MOV ECX,0xae07f8 */
    {   /* 009b6edc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6ee1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b6edcu; recomp_jump(c, 0x9b6ee1u); return;
}
__attribute__((noinline)) void fn_009b6ee1(X86 *RECOMP_CTX c) {
    {   /* 009b6ee1 PUSH 0x9e7410 */
        uint32_t v_ = 0x9e7410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6ee6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6eebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6ee6u; recomp_jump(c, 0x9b6eebu); return;
}
__attribute__((noinline)) void fn_009b6eeb(X86 *RECOMP_CTX c) {
    {   /* 009b6eeb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6eec RET */
}
__attribute__((noinline)) void fn_009b6ef0(X86 *RECOMP_CTX c) {
    {   /* 009b6ef0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6ef2 PUSH 0xa217ac */
        uint32_t v_ = 0xa217acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0830u;  /* 009b6ef7 MOV ECX,0xae0830 */
    {   /* 009b6efc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6f01u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b6efcu; recomp_jump(c, 0x9b6f01u); return;
}
__attribute__((noinline)) void fn_009b6f01(X86 *RECOMP_CTX c) {
    {   /* 009b6f01 PUSH 0x9e7420 */
        uint32_t v_ = 0x9e7420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6f06 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6f0bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6f06u; recomp_jump(c, 0x9b6f0bu); return;
}
__attribute__((noinline)) void fn_009b6f0b(X86 *RECOMP_CTX c) {
    {   /* 009b6f0b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6f0c RET */
}
__attribute__((noinline)) void fn_009b6f10(X86 *RECOMP_CTX c) {
    {   /* 009b6f10 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6f15 PUSH 0xa217c4 */
        uint32_t v_ = 0xa217c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae07b4u;  /* 009b6f1a MOV ECX,0xae07b4 */
    {   /* 009b6f1f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6f24u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b6f1fu; recomp_jump(c, 0x9b6f24u); return;
}
__attribute__((noinline)) void fn_009b6f24(X86 *RECOMP_CTX c) {
    {   /* 009b6f24 PUSH 0x9e7430 */
        uint32_t v_ = 0x9e7430u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6f29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6f2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6f29u; recomp_jump(c, 0x9b6f2eu); return;
}
__attribute__((noinline)) void fn_009b6f2e(X86 *RECOMP_CTX c) {
    {   /* 009b6f2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6f2f RET */
}
__attribute__((noinline)) void fn_009b6f30(X86 *RECOMP_CTX c) {
    {   /* 009b6f30 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6f35 PUSH 0xa217e0 */
        uint32_t v_ = 0xa217e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae07e0u;  /* 009b6f3a MOV ECX,0xae07e0 */
    {   /* 009b6f3f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6f44u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b6f3fu; recomp_jump(c, 0x9b6f44u); return;
}
__attribute__((noinline)) void fn_009b6f44(X86 *RECOMP_CTX c) {
    {   /* 009b6f44 PUSH 0x9e7440 */
        uint32_t v_ = 0x9e7440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6f49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6f4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6f49u; recomp_jump(c, 0x9b6f4eu); return;
}
__attribute__((noinline)) void fn_009b6f4e(X86 *RECOMP_CTX c) {
    {   /* 009b6f4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6f4f RET */
}
__attribute__((noinline)) void fn_009b6f50(X86 *RECOMP_CTX c) {
    {   /* 009b6f50 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6f55 PUSH 0xa217f8 */
        uint32_t v_ = 0xa217f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0838u;  /* 009b6f5a MOV ECX,0xae0838 */
    {   /* 009b6f5f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6f64u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b6f5fu; recomp_jump(c, 0x9b6f64u); return;
}
__attribute__((noinline)) void fn_009b6f64(X86 *RECOMP_CTX c) {
    {   /* 009b6f64 PUSH 0x9e7450 */
        uint32_t v_ = 0x9e7450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6f69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6f6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6f69u; recomp_jump(c, 0x9b6f6eu); return;
}
__attribute__((noinline)) void fn_009b6f6e(X86 *RECOMP_CTX c) {
    {   /* 009b6f6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6f6f RET */
}
__attribute__((noinline)) void fn_009b6f70(X86 *RECOMP_CTX c) {
    {   /* 009b6f70 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6f75 PUSH 0xa21810 */
        uint32_t v_ = 0xa21810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae087cu;  /* 009b6f7a MOV ECX,0xae087c */
    {   /* 009b6f7f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6f84u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b6f7fu; recomp_jump(c, 0x9b6f84u); return;
}
__attribute__((noinline)) void fn_009b6f84(X86 *RECOMP_CTX c) {
    {   /* 009b6f84 PUSH 0x9e7460 */
        uint32_t v_ = 0x9e7460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6f89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6f8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6f89u; recomp_jump(c, 0x9b6f8eu); return;
}
__attribute__((noinline)) void fn_009b6f8e(X86 *RECOMP_CTX c) {
    {   /* 009b6f8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6f8f RET */
}
__attribute__((noinline)) void fn_009b6f90(X86 *RECOMP_CTX c) {
    {   /* 009b6f90 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6f95 PUSH 0xa21834 */
        uint32_t v_ = 0xa21834u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae07bcu;  /* 009b6f9a MOV ECX,0xae07bc */
    {   /* 009b6f9f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6fa4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b6f9fu; recomp_jump(c, 0x9b6fa4u); return;
}
__attribute__((noinline)) void fn_009b6fa4(X86 *RECOMP_CTX c) {
    {   /* 009b6fa4 PUSH 0x9e7470 */
        uint32_t v_ = 0x9e7470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6fa9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6faeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6fa9u; recomp_jump(c, 0x9b6faeu); return;
}
__attribute__((noinline)) void fn_009b6fae(X86 *RECOMP_CTX c) {
    {   /* 009b6fae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6faf RET */
}
__attribute__((noinline)) void fn_009b6fb0(X86 *RECOMP_CTX c) {
    {   /* 009b6fb0 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6fb5 PUSH 0xa21854 */
        uint32_t v_ = 0xa21854u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae080cu;  /* 009b6fba MOV ECX,0xae080c */
    {   /* 009b6fbf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6fc4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b6fbfu; recomp_jump(c, 0x9b6fc4u); return;
}
__attribute__((noinline)) void fn_009b6fc4(X86 *RECOMP_CTX c) {
    {   /* 009b6fc4 PUSH 0x9e7480 */
        uint32_t v_ = 0x9e7480u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6fc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6fceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6fc9u; recomp_jump(c, 0x9b6fceu); return;
}
__attribute__((noinline)) void fn_009b6fce(X86 *RECOMP_CTX c) {
    {   /* 009b6fce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6fcf RET */
}
__attribute__((noinline)) void fn_009b6fd0(X86 *RECOMP_CTX c) {
    {   /* 009b6fd0 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6fd5 PUSH 0xa21874 */
        uint32_t v_ = 0xa21874u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0868u;  /* 009b6fda MOV ECX,0xae0868 */
    {   /* 009b6fdf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6fe4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b6fdfu; recomp_jump(c, 0x9b6fe4u); return;
}
__attribute__((noinline)) void fn_009b6fe4(X86 *RECOMP_CTX c) {
    {   /* 009b6fe4 PUSH 0x9e7490 */
        uint32_t v_ = 0x9e7490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6fe9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b6feeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b6fe9u; recomp_jump(c, 0x9b6feeu); return;
}
__attribute__((noinline)) void fn_009b6fee(X86 *RECOMP_CTX c) {
    {   /* 009b6fee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b6fef RET */
}
__attribute__((noinline)) void fn_009b6ff0(X86 *RECOMP_CTX c) {
    {   /* 009b6ff0 PUSH 0x200 */
        uint32_t v_ = 0x200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b6ff5 PUSH 0xa21894 */
        uint32_t v_ = 0xa21894u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0800u;  /* 009b6ffa MOV ECX,0xae0800 */
    {   /* 009b6fff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7004u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b6fffu; recomp_jump(c, 0x9b7004u); return;
}
__attribute__((noinline)) void fn_009b7004(X86 *RECOMP_CTX c) {
    {   /* 009b7004 PUSH 0x9e74a0 */
        uint32_t v_ = 0x9e74a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7009 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b700eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7009u; recomp_jump(c, 0x9b700eu); return;
}
__attribute__((noinline)) void fn_009b700e(X86 *RECOMP_CTX c) {
    {   /* 009b700e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b700f RET */
}
__attribute__((noinline)) void fn_009b7010(X86 *RECOMP_CTX c) {
    {   /* 009b7010 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7015 PUSH 0xa218b4 */
        uint32_t v_ = 0xa218b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0854u;  /* 009b701a MOV ECX,0xae0854 */
    {   /* 009b701f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7024u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b701fu; recomp_jump(c, 0x9b7024u); return;
}
__attribute__((noinline)) void fn_009b7024(X86 *RECOMP_CTX c) {
    {   /* 009b7024 PUSH 0x9e74b0 */
        uint32_t v_ = 0x9e74b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7029 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b702eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7029u; recomp_jump(c, 0x9b702eu); return;
}
__attribute__((noinline)) void fn_009b702e(X86 *RECOMP_CTX c) {
    {   /* 009b702e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b702f RET */
}
__attribute__((noinline)) void fn_009b7030(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae0900u;  /* 009b7030 MOV ECX,0xae0900 */
    {   /* 009b7035 CALL 0x401000 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b703au);
        recomp_call(c, 0x401000u);
    }
    c->eip = 0x9b7035u; recomp_jump(c, 0x9b703au); return;
}
__attribute__((noinline)) void fn_009b703a(X86 *RECOMP_CTX c) {
    {   /* 009b703a PUSH 0x9e7360 */
        uint32_t v_ = 0x9e7360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b703f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7044u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b703fu; recomp_jump(c, 0x9b7044u); return;
}
__attribute__((noinline)) void fn_009b7044(X86 *RECOMP_CTX c) {
    {   /* 009b7044 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7045 RET */
}
__attribute__((noinline)) void fn_009b7050(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae0a00u;  /* 009b7050 MOV ECX,0xae0a00 */
    {   /* 009b7055 CALL 0x401000 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b705au);
        recomp_call(c, 0x401000u);
    }
    c->eip = 0x9b7055u; recomp_jump(c, 0x9b705au); return;
}
__attribute__((noinline)) void fn_009b705a(X86 *RECOMP_CTX c) {
    {   /* 009b705a PUSH 0x9e74c0 */
        uint32_t v_ = 0x9e74c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b705f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7064u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b705fu; recomp_jump(c, 0x9b7064u); return;
}
__attribute__((noinline)) void fn_009b7064(X86 *RECOMP_CTX c) {
    {   /* 009b7064 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7065 RET */
}
__attribute__((noinline)) void fn_009b7070(X86 *RECOMP_CTX c) {
    {   /* 009b7070 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7075u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b7070u; recomp_jump(c, 0x9b7075u); return;
}
__attribute__((noinline)) void fn_009b7075(X86 *RECOMP_CTX c) {
    wr32(0xae0aacu, (uint32_t)(c->r[0]));  /* 009b7075 MOV dword ptr [0xae0aac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b707a RET */
}
__attribute__((noinline)) void fn_009b7080(X86 *RECOMP_CTX c) {
    {   /* 009b7080 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7085u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b7080u; recomp_jump(c, 0x9b7085u); return;
}
__attribute__((noinline)) void fn_009b7085(X86 *RECOMP_CTX c) {
    wr32(0xae0a90u, (uint32_t)(c->r[0]));  /* 009b7085 MOV dword ptr [0xae0a90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b708a RET */
}
__attribute__((noinline)) void fn_009b7090(X86 *RECOMP_CTX c) {
    {   /* 009b7090 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7095u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b7090u; recomp_jump(c, 0x9b7095u); return;
}
__attribute__((noinline)) void fn_009b7095(X86 *RECOMP_CTX c) {
    wr32(0xae0aa8u, (uint32_t)(c->r[0]));  /* 009b7095 MOV dword ptr [0xae0aa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b709a RET */
}
__attribute__((noinline)) void fn_009b70a0(X86 *RECOMP_CTX c) {
    {   /* 009b70a0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b70a5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b70a0u; recomp_jump(c, 0x9b70a5u); return;
}
__attribute__((noinline)) void fn_009b70a5(X86 *RECOMP_CTX c) {
    wr32(0xae0ae8u, (uint32_t)(c->r[0]));  /* 009b70a5 MOV dword ptr [0xae0ae8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b70aa RET */
}
__attribute__((noinline)) void fn_009b70b0(X86 *RECOMP_CTX c) {
    {   /* 009b70b0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b70b5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b70b0u; recomp_jump(c, 0x9b70b5u); return;
}
__attribute__((noinline)) void fn_009b70b5(X86 *RECOMP_CTX c) {
    wr32(0xae0ac4u, (uint32_t)(c->r[0]));  /* 009b70b5 MOV dword ptr [0xae0ac4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b70ba RET */
}
__attribute__((noinline)) void fn_009b70c0(X86 *RECOMP_CTX c) {
    {   /* 009b70c0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b70c5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b70c0u; recomp_jump(c, 0x9b70c5u); return;
}
__attribute__((noinline)) void fn_009b70c5(X86 *RECOMP_CTX c) {
    wr32(0xae0a8cu, (uint32_t)(c->r[0]));  /* 009b70c5 MOV dword ptr [0xae0a8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b70ca RET */
}
__attribute__((noinline)) void fn_009b70d0(X86 *RECOMP_CTX c) {
    {   /* 009b70d0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b70d5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b70d0u; recomp_jump(c, 0x9b70d5u); return;
}
__attribute__((noinline)) void fn_009b70d5(X86 *RECOMP_CTX c) {
    wr32(0xae0b04u, (uint32_t)(c->r[0]));  /* 009b70d5 MOV dword ptr [0xae0b04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b70da RET */
}
__attribute__((noinline)) void fn_009b70e0(X86 *RECOMP_CTX c) {
    {   /* 009b70e0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b70e5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b70e0u; recomp_jump(c, 0x9b70e5u); return;
}
__attribute__((noinline)) void fn_009b70e5(X86 *RECOMP_CTX c) {
    wr32(0xae0a98u, (uint32_t)(c->r[0]));  /* 009b70e5 MOV dword ptr [0xae0a98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b70ea RET */
}
__attribute__((noinline)) void fn_009b70f0(X86 *RECOMP_CTX c) {
    {   /* 009b70f0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b70f5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b70f0u; recomp_jump(c, 0x9b70f5u); return;
}
__attribute__((noinline)) void fn_009b70f5(X86 *RECOMP_CTX c) {
    wr32(0xae0aa0u, (uint32_t)(c->r[0]));  /* 009b70f5 MOV dword ptr [0xae0aa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b70fa RET */
}
__attribute__((noinline)) void fn_009b7100(X86 *RECOMP_CTX c) {
    {   /* 009b7100 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7105u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b7100u; recomp_jump(c, 0x9b7105u); return;
}
__attribute__((noinline)) void fn_009b7105(X86 *RECOMP_CTX c) {
    wr32(0xae0b08u, (uint32_t)(c->r[0]));  /* 009b7105 MOV dword ptr [0xae0b08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b710a RET */
}
__attribute__((noinline)) void fn_009b7110(X86 *RECOMP_CTX c) {
    {   /* 009b7110 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7115u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b7110u; recomp_jump(c, 0x9b7115u); return;
}
__attribute__((noinline)) void fn_009b7115(X86 *RECOMP_CTX c) {
    wr32(0xae0ae0u, (uint32_t)(c->r[0]));  /* 009b7115 MOV dword ptr [0xae0ae0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b711a RET */
}
__attribute__((noinline)) void fn_009b7120(X86 *RECOMP_CTX c) {
    {   /* 009b7120 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7125u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b7120u; recomp_jump(c, 0x9b7125u); return;
}
__attribute__((noinline)) void fn_009b7125(X86 *RECOMP_CTX c) {
    wr32(0xae0a9cu, (uint32_t)(c->r[0]));  /* 009b7125 MOV dword ptr [0xae0a9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b712a RET */
}
__attribute__((noinline)) void fn_009b7130(X86 *RECOMP_CTX c) {
    {   /* 009b7130 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7135u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b7130u; recomp_jump(c, 0x9b7135u); return;
}
__attribute__((noinline)) void fn_009b7135(X86 *RECOMP_CTX c) {
    wr32(0xae0af8u, (uint32_t)(c->r[0]));  /* 009b7135 MOV dword ptr [0xae0af8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b713a RET */
}
__attribute__((noinline)) void fn_009b7140(X86 *RECOMP_CTX c) {
    {   /* 009b7140 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7145u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b7140u; recomp_jump(c, 0x9b7145u); return;
}
__attribute__((noinline)) void fn_009b7145(X86 *RECOMP_CTX c) {
    wr32(0xae0a94u, (uint32_t)(c->r[0]));  /* 009b7145 MOV dword ptr [0xae0a94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b714a RET */
}
__attribute__((noinline)) void fn_009b7150(X86 *RECOMP_CTX c) {
    {   /* 009b7150 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7155u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b7150u; recomp_jump(c, 0x9b7155u); return;
}
__attribute__((noinline)) void fn_009b7155(X86 *RECOMP_CTX c) {
    wr32(0xae0ab0u, (uint32_t)(c->r[0]));  /* 009b7155 MOV dword ptr [0xae0ab0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b715a RET */
}
__attribute__((noinline)) void fn_009b7160(X86 *RECOMP_CTX c) {
    {   /* 009b7160 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7165u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b7160u; recomp_jump(c, 0x9b7165u); return;
}
__attribute__((noinline)) void fn_009b7165(X86 *RECOMP_CTX c) {
    wr32(0xae0ad0u, (uint32_t)(c->r[0]));  /* 009b7165 MOV dword ptr [0xae0ad0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b716a RET */
}
__attribute__((noinline)) void fn_009b7170(X86 *RECOMP_CTX c) {
    {   /* 009b7170 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7175u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b7170u; recomp_jump(c, 0x9b7175u); return;
}
__attribute__((noinline)) void fn_009b7175(X86 *RECOMP_CTX c) {
    wr32(0xae0accu, (uint32_t)(c->r[0]));  /* 009b7175 MOV dword ptr [0xae0acc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b717a RET */
}
__attribute__((noinline)) void fn_009b7180(X86 *RECOMP_CTX c) {
    {   /* 009b7180 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7185u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b7180u; recomp_jump(c, 0x9b7185u); return;
}
__attribute__((noinline)) void fn_009b7185(X86 *RECOMP_CTX c) {
    wr32(0xae0adcu, (uint32_t)(c->r[0]));  /* 009b7185 MOV dword ptr [0xae0adc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b718a RET */
}
__attribute__((noinline)) void fn_009b7190(X86 *RECOMP_CTX c) {
    {   /* 009b7190 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7195u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b7190u; recomp_jump(c, 0x9b7195u); return;
}
__attribute__((noinline)) void fn_009b7195(X86 *RECOMP_CTX c) {
    wr32(0xae0ac8u, (uint32_t)(c->r[0]));  /* 009b7195 MOV dword ptr [0xae0ac8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b719a RET */
}
__attribute__((noinline)) void fn_009b71a0(X86 *RECOMP_CTX c) {
    {   /* 009b71a0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b71a5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b71a0u; recomp_jump(c, 0x9b71a5u); return;
}
__attribute__((noinline)) void fn_009b71a5(X86 *RECOMP_CTX c) {
    wr32(0xae0aa4u, (uint32_t)(c->r[0]));  /* 009b71a5 MOV dword ptr [0xae0aa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b71aa RET */
}
__attribute__((noinline)) void fn_009b71b0(X86 *RECOMP_CTX c) {
    {   /* 009b71b0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b71b5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b71b0u; recomp_jump(c, 0x9b71b5u); return;
}
__attribute__((noinline)) void fn_009b71b5(X86 *RECOMP_CTX c) {
    wr32(0xae0ae4u, (uint32_t)(c->r[0]));  /* 009b71b5 MOV dword ptr [0xae0ae4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b71ba RET */
}
__attribute__((noinline)) void fn_009b71c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae0aecu;  /* 009b71c0 MOV ECX,0xae0aec */
    c->eip = 0x9b71c5u; recomp_jump(c, 0x6f0c20u); return;  /* 009b71c5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b71d0(X86 *RECOMP_CTX c) {
    {   /* 009b71d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b71d2 PUSH 0xa21f20 */
        uint32_t v_ = 0xa21f20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0ad4u;  /* 009b71d7 MOV ECX,0xae0ad4 */
    {   /* 009b71dc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b71e1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b71dcu; recomp_jump(c, 0x9b71e1u); return;
}
__attribute__((noinline)) void fn_009b71e1(X86 *RECOMP_CTX c) {
    {   /* 009b71e1 PUSH 0x9e74d0 */
        uint32_t v_ = 0x9e74d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b71e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b71ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b71e6u; recomp_jump(c, 0x9b71ebu); return;
}
__attribute__((noinline)) void fn_009b71eb(X86 *RECOMP_CTX c) {
    {   /* 009b71eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b71ec RET */
}
__attribute__((noinline)) void fn_009b71f0(X86 *RECOMP_CTX c) {
    {   /* 009b71f0 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b71f2 PUSH 0xa21f30 */
        uint32_t v_ = 0xa21f30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0afcu;  /* 009b71f7 MOV ECX,0xae0afc */
    {   /* 009b71fc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7201u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9b71fcu; recomp_jump(c, 0x9b7201u); return;
}
__attribute__((noinline)) void fn_009b7201(X86 *RECOMP_CTX c) {
    {   /* 009b7201 PUSH 0x9e74e0 */
        uint32_t v_ = 0x9e74e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7206 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b720bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7206u; recomp_jump(c, 0x9b720bu); return;
}
__attribute__((noinline)) void fn_009b720b(X86 *RECOMP_CTX c) {
    {   /* 009b720b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b720c RET */
}
__attribute__((noinline)) void fn_009b7210(X86 *RECOMP_CTX c) {
    {   /* 009b7210 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7212 PUSH 0xa21f3c */
        uint32_t v_ = 0xa21f3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0ab4u;  /* 009b7217 MOV ECX,0xae0ab4 */
    {   /* 009b721c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7221u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9b721cu; recomp_jump(c, 0x9b7221u); return;
}
__attribute__((noinline)) void fn_009b7221(X86 *RECOMP_CTX c) {
    {   /* 009b7221 PUSH 0x9e74f0 */
        uint32_t v_ = 0x9e74f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7226 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b722bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7226u; recomp_jump(c, 0x9b722bu); return;
}
__attribute__((noinline)) void fn_009b722b(X86 *RECOMP_CTX c) {
    {   /* 009b722b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b722c RET */
}
__attribute__((noinline)) void fn_009b7230(X86 *RECOMP_CTX c) {
    {   /* 009b7230 PUSH 0x50 */
        uint32_t v_ = 0x50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7232 PUSH 0xa21f48 */
        uint32_t v_ = 0xa21f48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0af0u;  /* 009b7237 MOV ECX,0xae0af0 */
    {   /* 009b723c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7241u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9b723cu; recomp_jump(c, 0x9b7241u); return;
}
__attribute__((noinline)) void fn_009b7241(X86 *RECOMP_CTX c) {
    {   /* 009b7241 PUSH 0x9e7500 */
        uint32_t v_ = 0x9e7500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7246 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b724bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7246u; recomp_jump(c, 0x9b724bu); return;
}
__attribute__((noinline)) void fn_009b724b(X86 *RECOMP_CTX c) {
    {   /* 009b724b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b724c RET */
}
__attribute__((noinline)) void fn_009b7250(X86 *RECOMP_CTX c) {
    {   /* 009b7250 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7252 PUSH 0xa21f54 */
        uint32_t v_ = 0xa21f54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0a84u;  /* 009b7257 MOV ECX,0xae0a84 */
    {   /* 009b725c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7261u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9b725cu; recomp_jump(c, 0x9b7261u); return;
}
__attribute__((noinline)) void fn_009b7261(X86 *RECOMP_CTX c) {
    {   /* 009b7261 PUSH 0x9e7510 */
        uint32_t v_ = 0x9e7510u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7266 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b726bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7266u; recomp_jump(c, 0x9b726bu); return;
}
__attribute__((noinline)) void fn_009b726b(X86 *RECOMP_CTX c) {
    {   /* 009b726b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b726c RET */
}
__attribute__((noinline)) void fn_009b7270(X86 *RECOMP_CTX c) {
    {   /* 009b7270 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7275 PUSH 0xa21f64 */
        uint32_t v_ = 0xa21f64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0abcu;  /* 009b727a MOV ECX,0xae0abc */
    {   /* 009b727f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7284u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b727fu; recomp_jump(c, 0x9b7284u); return;
}
__attribute__((noinline)) void fn_009b7284(X86 *RECOMP_CTX c) {
    {   /* 009b7284 PUSH 0x9e7520 */
        uint32_t v_ = 0x9e7520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7289 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b728eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7289u; recomp_jump(c, 0x9b728eu); return;
}
__attribute__((noinline)) void fn_009b728e(X86 *RECOMP_CTX c) {
    {   /* 009b728e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b728f RET */
}
__attribute__((noinline)) void fn_009b7290(X86 *RECOMP_CTX c) {
    {   /* 009b7290 PUSH 0xa0de30 */
        uint32_t v_ = 0xa0de30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7295 PUSH 0xa22034 */
        uint32_t v_ = 0xa22034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0cbcu;  /* 009b729a MOV ECX,0xae0cbc */
    {   /* 009b729f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b72a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b729fu; recomp_jump(c, 0x9b72a4u); return;
}
__attribute__((noinline)) void fn_009b72a4(X86 *RECOMP_CTX c) {
    {   /* 009b72a4 PUSH 0x9e7530 */
        uint32_t v_ = 0x9e7530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b72a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b72aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b72a9u; recomp_jump(c, 0x9b72aeu); return;
}
__attribute__((noinline)) void fn_009b72ae(X86 *RECOMP_CTX c) {
    {   /* 009b72ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b72af RET */
}
__attribute__((noinline)) void fn_009b72b0(X86 *RECOMP_CTX c) {
    {   /* 009b72b0 PUSH 0xa0de20 */
        uint32_t v_ = 0xa0de20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b72b5 PUSH 0xa2204c */
        uint32_t v_ = 0xa2204cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b94u;  /* 009b72ba MOV ECX,0xae0b94 */
    {   /* 009b72bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b72c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b72bfu; recomp_jump(c, 0x9b72c4u); return;
}
__attribute__((noinline)) void fn_009b72c4(X86 *RECOMP_CTX c) {
    {   /* 009b72c4 PUSH 0x9e7540 */
        uint32_t v_ = 0x9e7540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b72c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b72ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b72c9u; recomp_jump(c, 0x9b72ceu); return;
}
__attribute__((noinline)) void fn_009b72ce(X86 *RECOMP_CTX c) {
    {   /* 009b72ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b72cf RET */
}
__attribute__((noinline)) void fn_009b72d0(X86 *RECOMP_CTX c) {
    {   /* 009b72d0 PUSH 0xa0de14 */
        uint32_t v_ = 0xa0de14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b72d5 PUSH 0xa22068 */
        uint32_t v_ = 0xa22068u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d1cu;  /* 009b72da MOV ECX,0xae0d1c */
    {   /* 009b72df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b72e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b72dfu; recomp_jump(c, 0x9b72e4u); return;
}
__attribute__((noinline)) void fn_009b72e4(X86 *RECOMP_CTX c) {
    {   /* 009b72e4 PUSH 0x9e7550 */
        uint32_t v_ = 0x9e7550u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b72e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b72eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b72e9u; recomp_jump(c, 0x9b72eeu); return;
}
__attribute__((noinline)) void fn_009b72ee(X86 *RECOMP_CTX c) {
    {   /* 009b72ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b72ef RET */
}
__attribute__((noinline)) void fn_009b72f0(X86 *RECOMP_CTX c) {
    {   /* 009b72f0 PUSH 0xa0de0c */
        uint32_t v_ = 0xa0de0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b72f5 PUSH 0xa22080 */
        uint32_t v_ = 0xa22080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e5cu;  /* 009b72fa MOV ECX,0xae0e5c */
    {   /* 009b72ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7304u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b72ffu; recomp_jump(c, 0x9b7304u); return;
}
__attribute__((noinline)) void fn_009b7304(X86 *RECOMP_CTX c) {
    {   /* 009b7304 PUSH 0x9e7560 */
        uint32_t v_ = 0x9e7560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7309 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b730eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7309u; recomp_jump(c, 0x9b730eu); return;
}
__attribute__((noinline)) void fn_009b730e(X86 *RECOMP_CTX c) {
    {   /* 009b730e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b730f RET */
}
__attribute__((noinline)) void fn_009b7310(X86 *RECOMP_CTX c) {
    {   /* 009b7310 PUSH 0xa0de04 */
        uint32_t v_ = 0xa0de04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7315 PUSH 0xa22098 */
        uint32_t v_ = 0xa22098u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d44u;  /* 009b731a MOV ECX,0xae0d44 */
    {   /* 009b731f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7324u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b731fu; recomp_jump(c, 0x9b7324u); return;
}
__attribute__((noinline)) void fn_009b7324(X86 *RECOMP_CTX c) {
    {   /* 009b7324 PUSH 0x9e7570 */
        uint32_t v_ = 0x9e7570u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7329 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b732eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7329u; recomp_jump(c, 0x9b732eu); return;
}
__attribute__((noinline)) void fn_009b732e(X86 *RECOMP_CTX c) {
    {   /* 009b732e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b732f RET */
}
__attribute__((noinline)) void fn_009b7330(X86 *RECOMP_CTX c) {
    {   /* 009b7330 PUSH 0xa0ddf8 */
        uint32_t v_ = 0xa0ddf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7335 PUSH 0xa220ac */
        uint32_t v_ = 0xa220acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c1cu;  /* 009b733a MOV ECX,0xae0c1c */
    {   /* 009b733f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7344u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b733fu; recomp_jump(c, 0x9b7344u); return;
}
__attribute__((noinline)) void fn_009b7344(X86 *RECOMP_CTX c) {
    {   /* 009b7344 PUSH 0x9e7580 */
        uint32_t v_ = 0x9e7580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7349 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b734eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7349u; recomp_jump(c, 0x9b734eu); return;
}
__attribute__((noinline)) void fn_009b734e(X86 *RECOMP_CTX c) {
    {   /* 009b734e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b734f RET */
}
__attribute__((noinline)) void fn_009b7350(X86 *RECOMP_CTX c) {
    {   /* 009b7350 PUSH 0xa0ddec */
        uint32_t v_ = 0xa0ddecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7355 PUSH 0xa220c4 */
        uint32_t v_ = 0xa220c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0db4u;  /* 009b735a MOV ECX,0xae0db4 */
    {   /* 009b735f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7364u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b735fu; recomp_jump(c, 0x9b7364u); return;
}
__attribute__((noinline)) void fn_009b7364(X86 *RECOMP_CTX c) {
    {   /* 009b7364 PUSH 0x9e7590 */
        uint32_t v_ = 0x9e7590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7369 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b736eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7369u; recomp_jump(c, 0x9b736eu); return;
}
__attribute__((noinline)) void fn_009b736e(X86 *RECOMP_CTX c) {
    {   /* 009b736e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b736f RET */
}
__attribute__((noinline)) void fn_009b7370(X86 *RECOMP_CTX c) {
    {   /* 009b7370 PUSH 0xa0dde4 */
        uint32_t v_ = 0xa0dde4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7375 PUSH 0xa220e0 */
        uint32_t v_ = 0xa220e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b14u;  /* 009b737a MOV ECX,0xae0b14 */
    {   /* 009b737f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7384u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b737fu; recomp_jump(c, 0x9b7384u); return;
}
__attribute__((noinline)) void fn_009b7384(X86 *RECOMP_CTX c) {
    {   /* 009b7384 PUSH 0x9e75a0 */
        uint32_t v_ = 0x9e75a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7389 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b738eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7389u; recomp_jump(c, 0x9b738eu); return;
}
__attribute__((noinline)) void fn_009b738e(X86 *RECOMP_CTX c) {
    {   /* 009b738e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b738f RET */
}
__attribute__((noinline)) void fn_009b7390(X86 *RECOMP_CTX c) {
    {   /* 009b7390 PUSH 0xa0dddc */
        uint32_t v_ = 0xa0dddcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7395 PUSH 0xa220f4 */
        uint32_t v_ = 0xa220f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e34u;  /* 009b739a MOV ECX,0xae0e34 */
    {   /* 009b739f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b73a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b739fu; recomp_jump(c, 0x9b73a4u); return;
}
__attribute__((noinline)) void fn_009b73a4(X86 *RECOMP_CTX c) {
    {   /* 009b73a4 PUSH 0x9e75b0 */
        uint32_t v_ = 0x9e75b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b73a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b73aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b73a9u; recomp_jump(c, 0x9b73aeu); return;
}
__attribute__((noinline)) void fn_009b73ae(X86 *RECOMP_CTX c) {
    {   /* 009b73ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b73af RET */
}
__attribute__((noinline)) void fn_009b73b0(X86 *RECOMP_CTX c) {
    {   /* 009b73b0 PUSH 0xa0ddd4 */
        uint32_t v_ = 0xa0ddd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b73b5 PUSH 0xa22110 */
        uint32_t v_ = 0xa22110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0bd4u;  /* 009b73ba MOV ECX,0xae0bd4 */
    {   /* 009b73bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b73c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b73bfu; recomp_jump(c, 0x9b73c4u); return;
}
__attribute__((noinline)) void fn_009b73c4(X86 *RECOMP_CTX c) {
    {   /* 009b73c4 PUSH 0x9e75c0 */
        uint32_t v_ = 0x9e75c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b73c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b73ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b73c9u; recomp_jump(c, 0x9b73ceu); return;
}
__attribute__((noinline)) void fn_009b73ce(X86 *RECOMP_CTX c) {
    {   /* 009b73ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b73cf RET */
}
__attribute__((noinline)) void fn_009b73d0(X86 *RECOMP_CTX c) {
    {   /* 009b73d0 PUSH 0xa0ddcc */
        uint32_t v_ = 0xa0ddccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b73d5 PUSH 0xa22130 */
        uint32_t v_ = 0xa22130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c3cu;  /* 009b73da MOV ECX,0xae0c3c */
    {   /* 009b73df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b73e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b73dfu; recomp_jump(c, 0x9b73e4u); return;
}
__attribute__((noinline)) void fn_009b73e4(X86 *RECOMP_CTX c) {
    {   /* 009b73e4 PUSH 0x9e75d0 */
        uint32_t v_ = 0x9e75d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b73e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b73eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b73e9u; recomp_jump(c, 0x9b73eeu); return;
}
__attribute__((noinline)) void fn_009b73ee(X86 *RECOMP_CTX c) {
    {   /* 009b73ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b73ef RET */
}
__attribute__((noinline)) void fn_009b73f0(X86 *RECOMP_CTX c) {
    {   /* 009b73f0 PUSH 0xa0ddc0 */
        uint32_t v_ = 0xa0ddc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b73f5 PUSH 0xa22150 */
        uint32_t v_ = 0xa22150u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e04u;  /* 009b73fa MOV ECX,0xae0e04 */
    {   /* 009b73ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7404u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b73ffu; recomp_jump(c, 0x9b7404u); return;
}
__attribute__((noinline)) void fn_009b7404(X86 *RECOMP_CTX c) {
    {   /* 009b7404 PUSH 0x9e75e0 */
        uint32_t v_ = 0x9e75e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7409 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b740eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7409u; recomp_jump(c, 0x9b740eu); return;
}
__attribute__((noinline)) void fn_009b740e(X86 *RECOMP_CTX c) {
    {   /* 009b740e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b740f RET */
}
__attribute__((noinline)) void fn_009b7410(X86 *RECOMP_CTX c) {
    {   /* 009b7410 PUSH 0xa0ddb8 */
        uint32_t v_ = 0xa0ddb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7415 PUSH 0xa22174 */
        uint32_t v_ = 0xa22174u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0dc4u;  /* 009b741a MOV ECX,0xae0dc4 */
    {   /* 009b741f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7424u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b741fu; recomp_jump(c, 0x9b7424u); return;
}
__attribute__((noinline)) void fn_009b7424(X86 *RECOMP_CTX c) {
    {   /* 009b7424 PUSH 0x9e75f0 */
        uint32_t v_ = 0x9e75f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7429 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b742eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7429u; recomp_jump(c, 0x9b742eu); return;
}
__attribute__((noinline)) void fn_009b742e(X86 *RECOMP_CTX c) {
    {   /* 009b742e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b742f RET */
}
__attribute__((noinline)) void fn_009b7430(X86 *RECOMP_CTX c) {
    {   /* 009b7430 PUSH 0xa0ddac */
        uint32_t v_ = 0xa0ddacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7435 PUSH 0xa22188 */
        uint32_t v_ = 0xa22188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0ddcu;  /* 009b743a MOV ECX,0xae0ddc */
    {   /* 009b743f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7444u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b743fu; recomp_jump(c, 0x9b7444u); return;
}
__attribute__((noinline)) void fn_009b7444(X86 *RECOMP_CTX c) {
    {   /* 009b7444 PUSH 0x9e7600 */
        uint32_t v_ = 0x9e7600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7449 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b744eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7449u; recomp_jump(c, 0x9b744eu); return;
}
__attribute__((noinline)) void fn_009b744e(X86 *RECOMP_CTX c) {
    {   /* 009b744e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b744f RET */
}
__attribute__((noinline)) void fn_009b7450(X86 *RECOMP_CTX c) {
    {   /* 009b7450 PUSH 0x9f86ec */
        uint32_t v_ = 0x9f86ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7455 PUSH 0xa2219c */
        uint32_t v_ = 0xa2219cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0dd4u;  /* 009b745a MOV ECX,0xae0dd4 */
    {   /* 009b745f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7464u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b745fu; recomp_jump(c, 0x9b7464u); return;
}
__attribute__((noinline)) void fn_009b7464(X86 *RECOMP_CTX c) {
    {   /* 009b7464 PUSH 0x9e7610 */
        uint32_t v_ = 0x9e7610u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7469 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b746eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7469u; recomp_jump(c, 0x9b746eu); return;
}
__attribute__((noinline)) void fn_009b746e(X86 *RECOMP_CTX c) {
    {   /* 009b746e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b746f RET */
}
__attribute__((noinline)) void fn_009b7470(X86 *RECOMP_CTX c) {
    {   /* 009b7470 PUSH 0xa0dda4 */
        uint32_t v_ = 0xa0dda4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7475 PUSH 0xa221ac */
        uint32_t v_ = 0xa221acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e24u;  /* 009b747a MOV ECX,0xae0e24 */
    {   /* 009b747f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7484u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b747fu; recomp_jump(c, 0x9b7484u); return;
}
__attribute__((noinline)) void fn_009b7484(X86 *RECOMP_CTX c) {
    {   /* 009b7484 PUSH 0x9e7620 */
        uint32_t v_ = 0x9e7620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7489 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b748eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7489u; recomp_jump(c, 0x9b748eu); return;
}
__attribute__((noinline)) void fn_009b748e(X86 *RECOMP_CTX c) {
    {   /* 009b748e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b748f RET */
}
__attribute__((noinline)) void fn_009b7490(X86 *RECOMP_CTX c) {
    {   /* 009b7490 PUSH 0x9f86f4 */
        uint32_t v_ = 0x9f86f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7495 PUSH 0xa221bc */
        uint32_t v_ = 0xa221bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0dbcu;  /* 009b749a MOV ECX,0xae0dbc */
    {   /* 009b749f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b74a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b749fu; recomp_jump(c, 0x9b74a4u); return;
}
__attribute__((noinline)) void fn_009b74a4(X86 *RECOMP_CTX c) {
    {   /* 009b74a4 PUSH 0x9e7630 */
        uint32_t v_ = 0x9e7630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b74a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b74aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b74a9u; recomp_jump(c, 0x9b74aeu); return;
}
__attribute__((noinline)) void fn_009b74ae(X86 *RECOMP_CTX c) {
    {   /* 009b74ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b74af RET */
}
__attribute__((noinline)) void fn_009b74b0(X86 *RECOMP_CTX c) {
    {   /* 009b74b0 PUSH 0xa221e4 */
        uint32_t v_ = 0xa221e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b74b5 PUSH 0xa221cc */
        uint32_t v_ = 0xa221ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d84u;  /* 009b74ba MOV ECX,0xae0d84 */
    {   /* 009b74bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b74c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b74bfu; recomp_jump(c, 0x9b74c4u); return;
}
__attribute__((noinline)) void fn_009b74c4(X86 *RECOMP_CTX c) {
    {   /* 009b74c4 PUSH 0x9e7640 */
        uint32_t v_ = 0x9e7640u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b74c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b74ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b74c9u; recomp_jump(c, 0x9b74ceu); return;
}
__attribute__((noinline)) void fn_009b74ce(X86 *RECOMP_CTX c) {
    {   /* 009b74ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b74cf RET */
}
__attribute__((noinline)) void fn_009b74d0(X86 *RECOMP_CTX c) {
    {   /* 009b74d0 PUSH 0xa2220c */
        uint32_t v_ = 0xa2220cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b74d5 PUSH 0xa221f4 */
        uint32_t v_ = 0xa221f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0da4u;  /* 009b74da MOV ECX,0xae0da4 */
    {   /* 009b74df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b74e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b74dfu; recomp_jump(c, 0x9b74e4u); return;
}
__attribute__((noinline)) void fn_009b74e4(X86 *RECOMP_CTX c) {
    {   /* 009b74e4 PUSH 0x9e7650 */
        uint32_t v_ = 0x9e7650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b74e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b74eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b74e9u; recomp_jump(c, 0x9b74eeu); return;
}
__attribute__((noinline)) void fn_009b74ee(X86 *RECOMP_CTX c) {
    {   /* 009b74ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b74ef RET */
}
__attribute__((noinline)) void fn_009b74f0(X86 *RECOMP_CTX c) {
    {   /* 009b74f0 PUSH 0xa0dd84 */
        uint32_t v_ = 0xa0dd84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b74f5 PUSH 0xa22218 */
        uint32_t v_ = 0xa22218u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0de4u;  /* 009b74fa MOV ECX,0xae0de4 */
    {   /* 009b74ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7504u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b74ffu; recomp_jump(c, 0x9b7504u); return;
}
__attribute__((noinline)) void fn_009b7504(X86 *RECOMP_CTX c) {
    {   /* 009b7504 PUSH 0x9e7660 */
        uint32_t v_ = 0x9e7660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7509 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b750eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7509u; recomp_jump(c, 0x9b750eu); return;
}
__attribute__((noinline)) void fn_009b750e(X86 *RECOMP_CTX c) {
    {   /* 009b750e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b750f RET */
}
__attribute__((noinline)) void fn_009b7510(X86 *RECOMP_CTX c) {
    {   /* 009b7510 PUSH 0x9f0470 */
        uint32_t v_ = 0x9f0470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7515 PUSH 0xa2222c */
        uint32_t v_ = 0xa2222cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c7cu;  /* 009b751a MOV ECX,0xae0c7c */
    {   /* 009b751f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7524u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b751fu; recomp_jump(c, 0x9b7524u); return;
}
__attribute__((noinline)) void fn_009b7524(X86 *RECOMP_CTX c) {
    {   /* 009b7524 PUSH 0x9e7670 */
        uint32_t v_ = 0x9e7670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7529 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b752eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7529u; recomp_jump(c, 0x9b752eu); return;
}
__attribute__((noinline)) void fn_009b752e(X86 *RECOMP_CTX c) {
    {   /* 009b752e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b752f RET */
}
__attribute__((noinline)) void fn_009b7530(X86 *RECOMP_CTX c) {
    {   /* 009b7530 PUSH 0x9f0494 */
        uint32_t v_ = 0x9f0494u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7535 PUSH 0xa22244 */
        uint32_t v_ = 0xa22244u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0cb4u;  /* 009b753a MOV ECX,0xae0cb4 */
    {   /* 009b753f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7544u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b753fu; recomp_jump(c, 0x9b7544u); return;
}
__attribute__((noinline)) void fn_009b7544(X86 *RECOMP_CTX c) {
    {   /* 009b7544 PUSH 0x9e7680 */
        uint32_t v_ = 0x9e7680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7549 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b754eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7549u; recomp_jump(c, 0x9b754eu); return;
}
__attribute__((noinline)) void fn_009b754e(X86 *RECOMP_CTX c) {
    {   /* 009b754e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b754f RET */
}
__attribute__((noinline)) void fn_009b7550(X86 *RECOMP_CTX c) {
    {   /* 009b7550 PUSH 0x9f04b8 */
        uint32_t v_ = 0x9f04b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7555 PUSH 0xa2225c */
        uint32_t v_ = 0xa2225cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e7cu;  /* 009b755a MOV ECX,0xae0e7c */
    {   /* 009b755f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7564u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b755fu; recomp_jump(c, 0x9b7564u); return;
}
__attribute__((noinline)) void fn_009b7564(X86 *RECOMP_CTX c) {
    {   /* 009b7564 PUSH 0x9e7690 */
        uint32_t v_ = 0x9e7690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7569 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b756eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7569u; recomp_jump(c, 0x9b756eu); return;
}
__attribute__((noinline)) void fn_009b756e(X86 *RECOMP_CTX c) {
    {   /* 009b756e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b756f RET */
}
__attribute__((noinline)) void fn_009b7570(X86 *RECOMP_CTX c) {
    {   /* 009b7570 PUSH 0x9f04dc */
        uint32_t v_ = 0x9f04dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7575 PUSH 0xa22274 */
        uint32_t v_ = 0xa22274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b44u;  /* 009b757a MOV ECX,0xae0b44 */
    {   /* 009b757f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7584u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b757fu; recomp_jump(c, 0x9b7584u); return;
}
__attribute__((noinline)) void fn_009b7584(X86 *RECOMP_CTX c) {
    {   /* 009b7584 PUSH 0x9e76a0 */
        uint32_t v_ = 0x9e76a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7589 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b758eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7589u; recomp_jump(c, 0x9b758eu); return;
}
__attribute__((noinline)) void fn_009b758e(X86 *RECOMP_CTX c) {
    {   /* 009b758e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b758f RET */
}
__attribute__((noinline)) void fn_009b7590(X86 *RECOMP_CTX c) {
    {   /* 009b7590 PUSH 0x9f0500 */
        uint32_t v_ = 0x9f0500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7595 PUSH 0xa22288 */
        uint32_t v_ = 0xa22288u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e8cu;  /* 009b759a MOV ECX,0xae0e8c */
    {   /* 009b759f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b75a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b759fu; recomp_jump(c, 0x9b75a4u); return;
}
__attribute__((noinline)) void fn_009b75a4(X86 *RECOMP_CTX c) {
    {   /* 009b75a4 PUSH 0x9e76b0 */
        uint32_t v_ = 0x9e76b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b75a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b75aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b75a9u; recomp_jump(c, 0x9b75aeu); return;
}
__attribute__((noinline)) void fn_009b75ae(X86 *RECOMP_CTX c) {
    {   /* 009b75ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b75af RET */
}
__attribute__((noinline)) void fn_009b75b0(X86 *RECOMP_CTX c) {
    {   /* 009b75b0 PUSH 0x9f0524 */
        uint32_t v_ = 0x9f0524u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b75b5 PUSH 0xa2229c */
        uint32_t v_ = 0xa2229cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d3cu;  /* 009b75ba MOV ECX,0xae0d3c */
    {   /* 009b75bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b75c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b75bfu; recomp_jump(c, 0x9b75c4u); return;
}
__attribute__((noinline)) void fn_009b75c4(X86 *RECOMP_CTX c) {
    {   /* 009b75c4 PUSH 0x9e76c0 */
        uint32_t v_ = 0x9e76c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b75c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b75ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b75c9u; recomp_jump(c, 0x9b75ceu); return;
}
__attribute__((noinline)) void fn_009b75ce(X86 *RECOMP_CTX c) {
    {   /* 009b75ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b75cf RET */
}
__attribute__((noinline)) void fn_009b75d0(X86 *RECOMP_CTX c) {
    {   /* 009b75d0 PUSH 0xa0dd78 */
        uint32_t v_ = 0xa0dd78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b75d5 PUSH 0xa222b4 */
        uint32_t v_ = 0xa222b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c8cu;  /* 009b75da MOV ECX,0xae0c8c */
    {   /* 009b75df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b75e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b75dfu; recomp_jump(c, 0x9b75e4u); return;
}
__attribute__((noinline)) void fn_009b75e4(X86 *RECOMP_CTX c) {
    {   /* 009b75e4 PUSH 0x9e76d0 */
        uint32_t v_ = 0x9e76d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b75e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b75eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b75e9u; recomp_jump(c, 0x9b75eeu); return;
}
__attribute__((noinline)) void fn_009b75ee(X86 *RECOMP_CTX c) {
    {   /* 009b75ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b75ef RET */
}
__attribute__((noinline)) void fn_009b75f0(X86 *RECOMP_CTX c) {
    {   /* 009b75f0 PUSH 0xa222e4 */
        uint32_t v_ = 0xa222e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b75f5 PUSH 0xa222cc */
        uint32_t v_ = 0xa222ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e44u;  /* 009b75fa MOV ECX,0xae0e44 */
    {   /* 009b75ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7604u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b75ffu; recomp_jump(c, 0x9b7604u); return;
}
__attribute__((noinline)) void fn_009b7604(X86 *RECOMP_CTX c) {
    {   /* 009b7604 PUSH 0x9e76e0 */
        uint32_t v_ = 0x9e76e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7609 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b760eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7609u; recomp_jump(c, 0x9b760eu); return;
}
__attribute__((noinline)) void fn_009b760e(X86 *RECOMP_CTX c) {
    {   /* 009b760e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b760f RET */
}
__attribute__((noinline)) void fn_009b7610(X86 *RECOMP_CTX c) {
    {   /* 009b7610 PUSH 0xa0dd60 */
        uint32_t v_ = 0xa0dd60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7615 PUSH 0xa222f0 */
        uint32_t v_ = 0xa222f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b4cu;  /* 009b761a MOV ECX,0xae0b4c */
    {   /* 009b761f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7624u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b761fu; recomp_jump(c, 0x9b7624u); return;
}
__attribute__((noinline)) void fn_009b7624(X86 *RECOMP_CTX c) {
    {   /* 009b7624 PUSH 0x9e76f0 */
        uint32_t v_ = 0x9e76f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7629 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b762eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7629u; recomp_jump(c, 0x9b762eu); return;
}
__attribute__((noinline)) void fn_009b762e(X86 *RECOMP_CTX c) {
    {   /* 009b762e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b762f RET */
}
__attribute__((noinline)) void fn_009b7630(X86 *RECOMP_CTX c) {
    {   /* 009b7630 PUSH 0xa0dd54 */
        uint32_t v_ = 0xa0dd54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7635 PUSH 0xa22304 */
        uint32_t v_ = 0xa22304u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c14u;  /* 009b763a MOV ECX,0xae0c14 */
    {   /* 009b763f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7644u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b763fu; recomp_jump(c, 0x9b7644u); return;
}
__attribute__((noinline)) void fn_009b7644(X86 *RECOMP_CTX c) {
    {   /* 009b7644 PUSH 0x9e7700 */
        uint32_t v_ = 0x9e7700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7649 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b764eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7649u; recomp_jump(c, 0x9b764eu); return;
}
__attribute__((noinline)) void fn_009b764e(X86 *RECOMP_CTX c) {
    {   /* 009b764e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b764f RET */
}
__attribute__((noinline)) void fn_009b7650(X86 *RECOMP_CTX c) {
    {   /* 009b7650 PUSH 0xa0dd48 */
        uint32_t v_ = 0xa0dd48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7655 PUSH 0xa2231c */
        uint32_t v_ = 0xa2231cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0cfcu;  /* 009b765a MOV ECX,0xae0cfc */
    {   /* 009b765f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7664u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b765fu; recomp_jump(c, 0x9b7664u); return;
}
__attribute__((noinline)) void fn_009b7664(X86 *RECOMP_CTX c) {
    {   /* 009b7664 PUSH 0x9e7710 */
        uint32_t v_ = 0x9e7710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7669 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b766eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7669u; recomp_jump(c, 0x9b766eu); return;
}
__attribute__((noinline)) void fn_009b766e(X86 *RECOMP_CTX c) {
    {   /* 009b766e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b766f RET */
}
__attribute__((noinline)) void fn_009b7670(X86 *RECOMP_CTX c) {
    {   /* 009b7670 PUSH 0xa0dd40 */
        uint32_t v_ = 0xa0dd40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7675 PUSH 0xa22330 */
        uint32_t v_ = 0xa22330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d74u;  /* 009b767a MOV ECX,0xae0d74 */
    {   /* 009b767f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7684u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b767fu; recomp_jump(c, 0x9b7684u); return;
}
__attribute__((noinline)) void fn_009b7684(X86 *RECOMP_CTX c) {
    {   /* 009b7684 PUSH 0x9e7720 */
        uint32_t v_ = 0x9e7720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7689 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b768eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7689u; recomp_jump(c, 0x9b768eu); return;
}
__attribute__((noinline)) void fn_009b768e(X86 *RECOMP_CTX c) {
    {   /* 009b768e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b768f RET */
}
__attribute__((noinline)) void fn_009b7690(X86 *RECOMP_CTX c) {
    {   /* 009b7690 PUSH 0xa0dd34 */
        uint32_t v_ = 0xa0dd34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7695 PUSH 0xa22340 */
        uint32_t v_ = 0xa22340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b24u;  /* 009b769a MOV ECX,0xae0b24 */
    {   /* 009b769f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b76a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b769fu; recomp_jump(c, 0x9b76a4u); return;
}
__attribute__((noinline)) void fn_009b76a4(X86 *RECOMP_CTX c) {
    {   /* 009b76a4 PUSH 0x9e7730 */
        uint32_t v_ = 0x9e7730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b76a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b76aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b76a9u; recomp_jump(c, 0x9b76aeu); return;
}
__attribute__((noinline)) void fn_009b76ae(X86 *RECOMP_CTX c) {
    {   /* 009b76ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b76af RET */
}
__attribute__((noinline)) void fn_009b76b0(X86 *RECOMP_CTX c) {
    {   /* 009b76b0 PUSH 0xa0dd28 */
        uint32_t v_ = 0xa0dd28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b76b5 PUSH 0xa22358 */
        uint32_t v_ = 0xa22358u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d24u;  /* 009b76ba MOV ECX,0xae0d24 */
    {   /* 009b76bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b76c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b76bfu; recomp_jump(c, 0x9b76c4u); return;
}
__attribute__((noinline)) void fn_009b76c4(X86 *RECOMP_CTX c) {
    {   /* 009b76c4 PUSH 0x9e7740 */
        uint32_t v_ = 0x9e7740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b76c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b76ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b76c9u; recomp_jump(c, 0x9b76ceu); return;
}
__attribute__((noinline)) void fn_009b76ce(X86 *RECOMP_CTX c) {
    {   /* 009b76ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b76cf RET */
}
__attribute__((noinline)) void fn_009b76d0(X86 *RECOMP_CTX c) {
    {   /* 009b76d0 PUSH 0xa0dd1c */
        uint32_t v_ = 0xa0dd1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b76d5 PUSH 0xa22370 */
        uint32_t v_ = 0xa22370u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b3cu;  /* 009b76da MOV ECX,0xae0b3c */
    {   /* 009b76df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b76e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b76dfu; recomp_jump(c, 0x9b76e4u); return;
}
__attribute__((noinline)) void fn_009b76e4(X86 *RECOMP_CTX c) {
    {   /* 009b76e4 PUSH 0x9e7750 */
        uint32_t v_ = 0x9e7750u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b76e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b76eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b76e9u; recomp_jump(c, 0x9b76eeu); return;
}
__attribute__((noinline)) void fn_009b76ee(X86 *RECOMP_CTX c) {
    {   /* 009b76ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b76ef RET */
}
__attribute__((noinline)) void fn_009b76f0(X86 *RECOMP_CTX c) {
    {   /* 009b76f0 PUSH 0xa0dd14 */
        uint32_t v_ = 0xa0dd14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b76f5 PUSH 0xa22388 */
        uint32_t v_ = 0xa22388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0ce4u;  /* 009b76fa MOV ECX,0xae0ce4 */
    {   /* 009b76ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7704u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b76ffu; recomp_jump(c, 0x9b7704u); return;
}
__attribute__((noinline)) void fn_009b7704(X86 *RECOMP_CTX c) {
    {   /* 009b7704 PUSH 0x9e7760 */
        uint32_t v_ = 0x9e7760u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7709 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b770eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7709u; recomp_jump(c, 0x9b770eu); return;
}
__attribute__((noinline)) void fn_009b770e(X86 *RECOMP_CTX c) {
    {   /* 009b770e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b770f RET */
}
__attribute__((noinline)) void fn_009b7710(X86 *RECOMP_CTX c) {
    {   /* 009b7710 PUSH 0xa0dd04 */
        uint32_t v_ = 0xa0dd04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7715 PUSH 0xa2239c */
        uint32_t v_ = 0xa2239cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c2cu;  /* 009b771a MOV ECX,0xae0c2c */
    {   /* 009b771f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7724u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b771fu; recomp_jump(c, 0x9b7724u); return;
}
__attribute__((noinline)) void fn_009b7724(X86 *RECOMP_CTX c) {
    {   /* 009b7724 PUSH 0x9e7770 */
        uint32_t v_ = 0x9e7770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7729 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b772eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7729u; recomp_jump(c, 0x9b772eu); return;
}
__attribute__((noinline)) void fn_009b772e(X86 *RECOMP_CTX c) {
    {   /* 009b772e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b772f RET */
}
__attribute__((noinline)) void fn_009b7730(X86 *RECOMP_CTX c) {
    {   /* 009b7730 PUSH 0xa0dcfc */
        uint32_t v_ = 0xa0dcfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7735 PUSH 0xa223b8 */
        uint32_t v_ = 0xa223b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b6cu;  /* 009b773a MOV ECX,0xae0b6c */
    {   /* 009b773f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7744u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b773fu; recomp_jump(c, 0x9b7744u); return;
}
__attribute__((noinline)) void fn_009b7744(X86 *RECOMP_CTX c) {
    {   /* 009b7744 PUSH 0x9e7780 */
        uint32_t v_ = 0x9e7780u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7749 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b774eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7749u; recomp_jump(c, 0x9b774eu); return;
}
__attribute__((noinline)) void fn_009b774e(X86 *RECOMP_CTX c) {
    {   /* 009b774e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b774f RET */
}
__attribute__((noinline)) void fn_009b7750(X86 *RECOMP_CTX c) {
    {   /* 009b7750 PUSH 0xa0dcf4 */
        uint32_t v_ = 0xa0dcf4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7755 PUSH 0xa223cc */
        uint32_t v_ = 0xa223ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e4cu;  /* 009b775a MOV ECX,0xae0e4c */
    {   /* 009b775f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7764u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b775fu; recomp_jump(c, 0x9b7764u); return;
}
__attribute__((noinline)) void fn_009b7764(X86 *RECOMP_CTX c) {
    {   /* 009b7764 PUSH 0x9e7790 */
        uint32_t v_ = 0x9e7790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7769 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b776eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7769u; recomp_jump(c, 0x9b776eu); return;
}
__attribute__((noinline)) void fn_009b776e(X86 *RECOMP_CTX c) {
    {   /* 009b776e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b776f RET */
}
__attribute__((noinline)) void fn_009b7770(X86 *RECOMP_CTX c) {
    {   /* 009b7770 PUSH 0xa0dcec */
        uint32_t v_ = 0xa0dcecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7775 PUSH 0xa223dc */
        uint32_t v_ = 0xa223dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0decu;  /* 009b777a MOV ECX,0xae0dec */
    {   /* 009b777f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7784u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b777fu; recomp_jump(c, 0x9b7784u); return;
}
__attribute__((noinline)) void fn_009b7784(X86 *RECOMP_CTX c) {
    {   /* 009b7784 PUSH 0x9e77a0 */
        uint32_t v_ = 0x9e77a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7789 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b778eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7789u; recomp_jump(c, 0x9b778eu); return;
}
__attribute__((noinline)) void fn_009b778e(X86 *RECOMP_CTX c) {
    {   /* 009b778e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b778f RET */
}
__attribute__((noinline)) void fn_009b7790(X86 *RECOMP_CTX c) {
    {   /* 009b7790 PUSH 0xa22408 */
        uint32_t v_ = 0xa22408u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7795 PUSH 0xa223f0 */
        uint32_t v_ = 0xa223f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c44u;  /* 009b779a MOV ECX,0xae0c44 */
    {   /* 009b779f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b77a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b779fu; recomp_jump(c, 0x9b77a4u); return;
}
__attribute__((noinline)) void fn_009b77a4(X86 *RECOMP_CTX c) {
    {   /* 009b77a4 PUSH 0x9e77b0 */
        uint32_t v_ = 0x9e77b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b77a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b77aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b77a9u; recomp_jump(c, 0x9b77aeu); return;
}
__attribute__((noinline)) void fn_009b77ae(X86 *RECOMP_CTX c) {
    {   /* 009b77ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b77af RET */
}
__attribute__((noinline)) void fn_009b77b0(X86 *RECOMP_CTX c) {
    {   /* 009b77b0 PUSH 0xa2243c */
        uint32_t v_ = 0xa2243cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b77b5 PUSH 0xa22420 */
        uint32_t v_ = 0xa22420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0bacu;  /* 009b77ba MOV ECX,0xae0bac */
    {   /* 009b77bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b77c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b77bfu; recomp_jump(c, 0x9b77c4u); return;
}
__attribute__((noinline)) void fn_009b77c4(X86 *RECOMP_CTX c) {
    {   /* 009b77c4 PUSH 0x9e77c0 */
        uint32_t v_ = 0x9e77c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b77c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b77ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b77c9u; recomp_jump(c, 0x9b77ceu); return;
}
__attribute__((noinline)) void fn_009b77ce(X86 *RECOMP_CTX c) {
    {   /* 009b77ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b77cf RET */
}
__attribute__((noinline)) void fn_009b77d0(X86 *RECOMP_CTX c) {
    {   /* 009b77d0 PUSH 0xa22470 */
        uint32_t v_ = 0xa22470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b77d5 PUSH 0xa22458 */
        uint32_t v_ = 0xa22458u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e64u;  /* 009b77da MOV ECX,0xae0e64 */
    {   /* 009b77df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b77e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b77dfu; recomp_jump(c, 0x9b77e4u); return;
}
__attribute__((noinline)) void fn_009b77e4(X86 *RECOMP_CTX c) {
    {   /* 009b77e4 PUSH 0x9e77d0 */
        uint32_t v_ = 0x9e77d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b77e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b77eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b77e9u; recomp_jump(c, 0x9b77eeu); return;
}
__attribute__((noinline)) void fn_009b77ee(X86 *RECOMP_CTX c) {
    {   /* 009b77ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b77ef RET */
}
__attribute__((noinline)) void fn_009b77f0(X86 *RECOMP_CTX c) {
    {   /* 009b77f0 PUSH 0xa224a0 */
        uint32_t v_ = 0xa224a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b77f5 PUSH 0xa22488 */
        uint32_t v_ = 0xa22488u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d7cu;  /* 009b77fa MOV ECX,0xae0d7c */
    {   /* 009b77ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7804u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b77ffu; recomp_jump(c, 0x9b7804u); return;
}
__attribute__((noinline)) void fn_009b7804(X86 *RECOMP_CTX c) {
    {   /* 009b7804 PUSH 0x9e77e0 */
        uint32_t v_ = 0x9e77e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7809 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b780eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7809u; recomp_jump(c, 0x9b780eu); return;
}
__attribute__((noinline)) void fn_009b780e(X86 *RECOMP_CTX c) {
    {   /* 009b780e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b780f RET */
}
__attribute__((noinline)) void fn_009b7810(X86 *RECOMP_CTX c) {
    {   /* 009b7810 PUSH 0xa224c8 */
        uint32_t v_ = 0xa224c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7815 PUSH 0xa224b4 */
        uint32_t v_ = 0xa224b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b84u;  /* 009b781a MOV ECX,0xae0b84 */
    {   /* 009b781f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7824u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b781fu; recomp_jump(c, 0x9b7824u); return;
}
__attribute__((noinline)) void fn_009b7824(X86 *RECOMP_CTX c) {
    {   /* 009b7824 PUSH 0x9e77f0 */
        uint32_t v_ = 0x9e77f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7829 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b782eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7829u; recomp_jump(c, 0x9b782eu); return;
}
__attribute__((noinline)) void fn_009b782e(X86 *RECOMP_CTX c) {
    {   /* 009b782e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b782f RET */
}
__attribute__((noinline)) void fn_009b7830(X86 *RECOMP_CTX c) {
    {   /* 009b7830 PUSH 0xa224f4 */
        uint32_t v_ = 0xa224f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7835 PUSH 0xa224dc */
        uint32_t v_ = 0xa224dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c94u;  /* 009b783a MOV ECX,0xae0c94 */
    {   /* 009b783f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7844u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b783fu; recomp_jump(c, 0x9b7844u); return;
}
__attribute__((noinline)) void fn_009b7844(X86 *RECOMP_CTX c) {
    {   /* 009b7844 PUSH 0x9e7800 */
        uint32_t v_ = 0x9e7800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7849 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b784eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7849u; recomp_jump(c, 0x9b784eu); return;
}
__attribute__((noinline)) void fn_009b784e(X86 *RECOMP_CTX c) {
    {   /* 009b784e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b784f RET */
}
__attribute__((noinline)) void fn_009b7850(X86 *RECOMP_CTX c) {
    {   /* 009b7850 PUSH 0xa22528 */
        uint32_t v_ = 0xa22528u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7855 PUSH 0xa2250c */
        uint32_t v_ = 0xa2250cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b54u;  /* 009b785a MOV ECX,0xae0b54 */
    {   /* 009b785f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7864u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b785fu; recomp_jump(c, 0x9b7864u); return;
}
__attribute__((noinline)) void fn_009b7864(X86 *RECOMP_CTX c) {
    {   /* 009b7864 PUSH 0x9e7810 */
        uint32_t v_ = 0x9e7810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7869 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b786eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7869u; recomp_jump(c, 0x9b786eu); return;
}
__attribute__((noinline)) void fn_009b786e(X86 *RECOMP_CTX c) {
    {   /* 009b786e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b786f RET */
}
__attribute__((noinline)) void fn_009b7870(X86 *RECOMP_CTX c) {
    {   /* 009b7870 PUSH 0xa22554 */
        uint32_t v_ = 0xa22554u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7875 PUSH 0xa22540 */
        uint32_t v_ = 0xa22540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e14u;  /* 009b787a MOV ECX,0xae0e14 */
    {   /* 009b787f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7884u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b787fu; recomp_jump(c, 0x9b7884u); return;
}
__attribute__((noinline)) void fn_009b7884(X86 *RECOMP_CTX c) {
    {   /* 009b7884 PUSH 0x9e7820 */
        uint32_t v_ = 0x9e7820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7889 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b788eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7889u; recomp_jump(c, 0x9b788eu); return;
}
__attribute__((noinline)) void fn_009b788e(X86 *RECOMP_CTX c) {
    {   /* 009b788e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b788f RET */
}
__attribute__((noinline)) void fn_009b7890(X86 *RECOMP_CTX c) {
    {   /* 009b7890 PUSH 0xa22584 */
        uint32_t v_ = 0xa22584u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7895 PUSH 0xa22568 */
        uint32_t v_ = 0xa22568u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0bfcu;  /* 009b789a MOV ECX,0xae0bfc */
    {   /* 009b789f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b78a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b789fu; recomp_jump(c, 0x9b78a4u); return;
}
__attribute__((noinline)) void fn_009b78a4(X86 *RECOMP_CTX c) {
    {   /* 009b78a4 PUSH 0x9e7830 */
        uint32_t v_ = 0x9e7830u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b78a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b78aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b78a9u; recomp_jump(c, 0x9b78aeu); return;
}
__attribute__((noinline)) void fn_009b78ae(X86 *RECOMP_CTX c) {
    {   /* 009b78ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b78af RET */
}
__attribute__((noinline)) void fn_009b78b0(X86 *RECOMP_CTX c) {
    {   /* 009b78b0 PUSH 0xa225b8 */
        uint32_t v_ = 0xa225b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b78b5 PUSH 0xa22598 */
        uint32_t v_ = 0xa22598u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d04u;  /* 009b78ba MOV ECX,0xae0d04 */
    {   /* 009b78bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b78c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b78bfu; recomp_jump(c, 0x9b78c4u); return;
}
__attribute__((noinline)) void fn_009b78c4(X86 *RECOMP_CTX c) {
    {   /* 009b78c4 PUSH 0x9e7840 */
        uint32_t v_ = 0x9e7840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b78c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b78ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b78c9u; recomp_jump(c, 0x9b78ceu); return;
}
__attribute__((noinline)) void fn_009b78ce(X86 *RECOMP_CTX c) {
    {   /* 009b78ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b78cf RET */
}
__attribute__((noinline)) void fn_009b78d0(X86 *RECOMP_CTX c) {
    {   /* 009b78d0 PUSH 0xa225ec */
        uint32_t v_ = 0xa225ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b78d5 PUSH 0xa225cc */
        uint32_t v_ = 0xa225ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0cd4u;  /* 009b78da MOV ECX,0xae0cd4 */
    {   /* 009b78df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b78e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b78dfu; recomp_jump(c, 0x9b78e4u); return;
}
__attribute__((noinline)) void fn_009b78e4(X86 *RECOMP_CTX c) {
    {   /* 009b78e4 PUSH 0x9e7850 */
        uint32_t v_ = 0x9e7850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b78e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b78eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b78e9u; recomp_jump(c, 0x9b78eeu); return;
}
__attribute__((noinline)) void fn_009b78ee(X86 *RECOMP_CTX c) {
    {   /* 009b78ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b78ef RET */
}
__attribute__((noinline)) void fn_009b78f0(X86 *RECOMP_CTX c) {
    {   /* 009b78f0 PUSH 0xa22624 */
        uint32_t v_ = 0xa22624u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b78f5 PUSH 0xa22600 */
        uint32_t v_ = 0xa22600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0bccu;  /* 009b78fa MOV ECX,0xae0bcc */
    {   /* 009b78ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7904u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b78ffu; recomp_jump(c, 0x9b7904u); return;
}
__attribute__((noinline)) void fn_009b7904(X86 *RECOMP_CTX c) {
    {   /* 009b7904 PUSH 0x9e7860 */
        uint32_t v_ = 0x9e7860u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7909 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b790eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7909u; recomp_jump(c, 0x9b790eu); return;
}
__attribute__((noinline)) void fn_009b790e(X86 *RECOMP_CTX c) {
    {   /* 009b790e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b790f RET */
}
__attribute__((noinline)) void fn_009b7910(X86 *RECOMP_CTX c) {
    {   /* 009b7910 PUSH 0xa22650 */
        uint32_t v_ = 0xa22650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7915 PUSH 0xa2263c */
        uint32_t v_ = 0xa2263cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c74u;  /* 009b791a MOV ECX,0xae0c74 */
    {   /* 009b791f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7924u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b791fu; recomp_jump(c, 0x9b7924u); return;
}
__attribute__((noinline)) void fn_009b7924(X86 *RECOMP_CTX c) {
    {   /* 009b7924 PUSH 0x9e7870 */
        uint32_t v_ = 0x9e7870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7929 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b792eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7929u; recomp_jump(c, 0x9b792eu); return;
}
__attribute__((noinline)) void fn_009b792e(X86 *RECOMP_CTX c) {
    {   /* 009b792e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b792f RET */
}
__attribute__((noinline)) void fn_009b7930(X86 *RECOMP_CTX c) {
    {   /* 009b7930 PUSH 0xa22678 */
        uint32_t v_ = 0xa22678u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7935 PUSH 0xa22664 */
        uint32_t v_ = 0xa22664u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0ca4u;  /* 009b793a MOV ECX,0xae0ca4 */
    {   /* 009b793f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7944u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b793fu; recomp_jump(c, 0x9b7944u); return;
}
__attribute__((noinline)) void fn_009b7944(X86 *RECOMP_CTX c) {
    {   /* 009b7944 PUSH 0x9e7880 */
        uint32_t v_ = 0x9e7880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7949 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b794eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7949u; recomp_jump(c, 0x9b794eu); return;
}
__attribute__((noinline)) void fn_009b794e(X86 *RECOMP_CTX c) {
    {   /* 009b794e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b794f RET */
}
__attribute__((noinline)) void fn_009b7950(X86 *RECOMP_CTX c) {
    {   /* 009b7950 PUSH 0xa226a0 */
        uint32_t v_ = 0xa226a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7955 PUSH 0xa22690 */
        uint32_t v_ = 0xa22690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0bb4u;  /* 009b795a MOV ECX,0xae0bb4 */
    {   /* 009b795f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7964u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b795fu; recomp_jump(c, 0x9b7964u); return;
}
__attribute__((noinline)) void fn_009b7964(X86 *RECOMP_CTX c) {
    {   /* 009b7964 PUSH 0x9e7890 */
        uint32_t v_ = 0x9e7890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7969 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b796eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7969u; recomp_jump(c, 0x9b796eu); return;
}
__attribute__((noinline)) void fn_009b796e(X86 *RECOMP_CTX c) {
    {   /* 009b796e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b796f RET */
}
__attribute__((noinline)) void fn_009b7970(X86 *RECOMP_CTX c) {
    {   /* 009b7970 PUSH 0xa226c4 */
        uint32_t v_ = 0xa226c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7975 PUSH 0xa226b4 */
        uint32_t v_ = 0xa226b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d64u;  /* 009b797a MOV ECX,0xae0d64 */
    {   /* 009b797f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7984u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b797fu; recomp_jump(c, 0x9b7984u); return;
}
__attribute__((noinline)) void fn_009b7984(X86 *RECOMP_CTX c) {
    {   /* 009b7984 PUSH 0x9e78a0 */
        uint32_t v_ = 0x9e78a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7989 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b798eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7989u; recomp_jump(c, 0x9b798eu); return;
}
__attribute__((noinline)) void fn_009b798e(X86 *RECOMP_CTX c) {
    {   /* 009b798e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b798f RET */
}
__attribute__((noinline)) void fn_009b7990(X86 *RECOMP_CTX c) {
    {   /* 009b7990 PUSH 0xa226e8 */
        uint32_t v_ = 0xa226e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7995 PUSH 0xa226d8 */
        uint32_t v_ = 0xa226d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0cc4u;  /* 009b799a MOV ECX,0xae0cc4 */
    {   /* 009b799f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b79a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b799fu; recomp_jump(c, 0x9b79a4u); return;
}
__attribute__((noinline)) void fn_009b79a4(X86 *RECOMP_CTX c) {
    {   /* 009b79a4 PUSH 0x9e78b0 */
        uint32_t v_ = 0x9e78b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b79a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b79aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b79a9u; recomp_jump(c, 0x9b79aeu); return;
}
__attribute__((noinline)) void fn_009b79ae(X86 *RECOMP_CTX c) {
    {   /* 009b79ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b79af RET */
}
__attribute__((noinline)) void fn_009b79b0(X86 *RECOMP_CTX c) {
    {   /* 009b79b0 PUSH 0xa22714 */
        uint32_t v_ = 0xa22714u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b79b5 PUSH 0xa226fc */
        uint32_t v_ = 0xa226fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c5cu;  /* 009b79ba MOV ECX,0xae0c5c */
    {   /* 009b79bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b79c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b79bfu; recomp_jump(c, 0x9b79c4u); return;
}
__attribute__((noinline)) void fn_009b79c4(X86 *RECOMP_CTX c) {
    {   /* 009b79c4 PUSH 0x9e78c0 */
        uint32_t v_ = 0x9e78c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b79c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b79ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b79c9u; recomp_jump(c, 0x9b79ceu); return;
}
__attribute__((noinline)) void fn_009b79ce(X86 *RECOMP_CTX c) {
    {   /* 009b79ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b79cf RET */
}
__attribute__((noinline)) void fn_009b79d0(X86 *RECOMP_CTX c) {
    {   /* 009b79d0 PUSH 0xa22748 */
        uint32_t v_ = 0xa22748u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b79d5 PUSH 0xa22730 */
        uint32_t v_ = 0xa22730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0bdcu;  /* 009b79da MOV ECX,0xae0bdc */
    {   /* 009b79df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b79e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b79dfu; recomp_jump(c, 0x9b79e4u); return;
}
__attribute__((noinline)) void fn_009b79e4(X86 *RECOMP_CTX c) {
    {   /* 009b79e4 PUSH 0x9e78d0 */
        uint32_t v_ = 0x9e78d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b79e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b79eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b79e9u; recomp_jump(c, 0x9b79eeu); return;
}
__attribute__((noinline)) void fn_009b79ee(X86 *RECOMP_CTX c) {
    {   /* 009b79ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b79ef RET */
}
__attribute__((noinline)) void fn_009b79f0(X86 *RECOMP_CTX c) {
    {   /* 009b79f0 PUSH 0xa22774 */
        uint32_t v_ = 0xa22774u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b79f5 PUSH 0xa22760 */
        uint32_t v_ = 0xa22760u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0be4u;  /* 009b79fa MOV ECX,0xae0be4 */
    {   /* 009b79ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7a04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b79ffu; recomp_jump(c, 0x9b7a04u); return;
}
__attribute__((noinline)) void fn_009b7a04(X86 *RECOMP_CTX c) {
    {   /* 009b7a04 PUSH 0x9e78e0 */
        uint32_t v_ = 0x9e78e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7a09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7a0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7a09u; recomp_jump(c, 0x9b7a0eu); return;
}
__attribute__((noinline)) void fn_009b7a0e(X86 *RECOMP_CTX c) {
    {   /* 009b7a0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7a0f RET */
}
__attribute__((noinline)) void fn_009b7a10(X86 *RECOMP_CTX c) {
    {   /* 009b7a10 PUSH 0xa227a0 */
        uint32_t v_ = 0xa227a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7a15 PUSH 0xa22788 */
        uint32_t v_ = 0xa22788u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0df4u;  /* 009b7a1a MOV ECX,0xae0df4 */
    {   /* 009b7a1f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7a24u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7a1fu; recomp_jump(c, 0x9b7a24u); return;
}
__attribute__((noinline)) void fn_009b7a24(X86 *RECOMP_CTX c) {
    {   /* 009b7a24 PUSH 0x9e78f0 */
        uint32_t v_ = 0x9e78f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7a29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7a2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7a29u; recomp_jump(c, 0x9b7a2eu); return;
}
__attribute__((noinline)) void fn_009b7a2e(X86 *RECOMP_CTX c) {
    {   /* 009b7a2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7a2f RET */
}
__attribute__((noinline)) void fn_009b7a30(X86 *RECOMP_CTX c) {
    {   /* 009b7a30 PUSH 0xa227d0 */
        uint32_t v_ = 0xa227d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7a35 PUSH 0xa227b8 */
        uint32_t v_ = 0xa227b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c24u;  /* 009b7a3a MOV ECX,0xae0c24 */
    {   /* 009b7a3f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7a44u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7a3fu; recomp_jump(c, 0x9b7a44u); return;
}
__attribute__((noinline)) void fn_009b7a44(X86 *RECOMP_CTX c) {
    {   /* 009b7a44 PUSH 0x9e7900 */
        uint32_t v_ = 0x9e7900u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7a49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7a4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7a49u; recomp_jump(c, 0x9b7a4eu); return;
}
__attribute__((noinline)) void fn_009b7a4e(X86 *RECOMP_CTX c) {
    {   /* 009b7a4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7a4f RET */
}
__attribute__((noinline)) void fn_009b7a50(X86 *RECOMP_CTX c) {
    {   /* 009b7a50 PUSH 0xa22800 */
        uint32_t v_ = 0xa22800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7a55 PUSH 0xa227e8 */
        uint32_t v_ = 0xa227e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d14u;  /* 009b7a5a MOV ECX,0xae0d14 */
    {   /* 009b7a5f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7a64u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7a5fu; recomp_jump(c, 0x9b7a64u); return;
}
__attribute__((noinline)) void fn_009b7a64(X86 *RECOMP_CTX c) {
    {   /* 009b7a64 PUSH 0x9e7910 */
        uint32_t v_ = 0x9e7910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7a69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7a6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7a69u; recomp_jump(c, 0x9b7a6eu); return;
}
__attribute__((noinline)) void fn_009b7a6e(X86 *RECOMP_CTX c) {
    {   /* 009b7a6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7a6f RET */
}
__attribute__((noinline)) void fn_009b7a70(X86 *RECOMP_CTX c) {
    {   /* 009b7a70 PUSH 0xa2282c */
        uint32_t v_ = 0xa2282cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7a75 PUSH 0xa22818 */
        uint32_t v_ = 0xa22818u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c4cu;  /* 009b7a7a MOV ECX,0xae0c4c */
    {   /* 009b7a7f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7a84u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7a7fu; recomp_jump(c, 0x9b7a84u); return;
}
__attribute__((noinline)) void fn_009b7a84(X86 *RECOMP_CTX c) {
    {   /* 009b7a84 PUSH 0x9e7920 */
        uint32_t v_ = 0x9e7920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7a89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7a8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7a89u; recomp_jump(c, 0x9b7a8eu); return;
}
__attribute__((noinline)) void fn_009b7a8e(X86 *RECOMP_CTX c) {
    {   /* 009b7a8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7a8f RET */
}
__attribute__((noinline)) void fn_009b7a90(X86 *RECOMP_CTX c) {
    {   /* 009b7a90 PUSH 0xa22858 */
        uint32_t v_ = 0xa22858u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7a95 PUSH 0xa22844 */
        uint32_t v_ = 0xa22844u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d9cu;  /* 009b7a9a MOV ECX,0xae0d9c */
    {   /* 009b7a9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7aa4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7a9fu; recomp_jump(c, 0x9b7aa4u); return;
}
__attribute__((noinline)) void fn_009b7aa4(X86 *RECOMP_CTX c) {
    {   /* 009b7aa4 PUSH 0x9e7930 */
        uint32_t v_ = 0x9e7930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7aa9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7aaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7aa9u; recomp_jump(c, 0x9b7aaeu); return;
}
__attribute__((noinline)) void fn_009b7aae(X86 *RECOMP_CTX c) {
    {   /* 009b7aae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7aaf RET */
}
__attribute__((noinline)) void fn_009b7ab0(X86 *RECOMP_CTX c) {
    {   /* 009b7ab0 PUSH 0xa22888 */
        uint32_t v_ = 0xa22888u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7ab5 PUSH 0xa22870 */
        uint32_t v_ = 0xa22870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c0cu;  /* 009b7aba MOV ECX,0xae0c0c */
    {   /* 009b7abf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7ac4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7abfu; recomp_jump(c, 0x9b7ac4u); return;
}
__attribute__((noinline)) void fn_009b7ac4(X86 *RECOMP_CTX c) {
    {   /* 009b7ac4 PUSH 0x9e7940 */
        uint32_t v_ = 0x9e7940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7ac9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7aceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7ac9u; recomp_jump(c, 0x9b7aceu); return;
}
__attribute__((noinline)) void fn_009b7ace(X86 *RECOMP_CTX c) {
    {   /* 009b7ace POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7acf RET */
}
__attribute__((noinline)) void fn_009b7ad0(X86 *RECOMP_CTX c) {
    {   /* 009b7ad0 PUSH 0xa228b8 */
        uint32_t v_ = 0xa228b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7ad5 PUSH 0xa228a0 */
        uint32_t v_ = 0xa228a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d34u;  /* 009b7ada MOV ECX,0xae0d34 */
    {   /* 009b7adf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7ae4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7adfu; recomp_jump(c, 0x9b7ae4u); return;
}
__attribute__((noinline)) void fn_009b7ae4(X86 *RECOMP_CTX c) {
    {   /* 009b7ae4 PUSH 0x9e7950 */
        uint32_t v_ = 0x9e7950u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7ae9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7aeeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7ae9u; recomp_jump(c, 0x9b7aeeu); return;
}
__attribute__((noinline)) void fn_009b7aee(X86 *RECOMP_CTX c) {
    {   /* 009b7aee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7aef RET */
}
__attribute__((noinline)) void fn_009b7af0(X86 *RECOMP_CTX c) {
    {   /* 009b7af0 PUSH 0xa228e8 */
        uint32_t v_ = 0xa228e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7af5 PUSH 0xa228d0 */
        uint32_t v_ = 0xa228d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b74u;  /* 009b7afa MOV ECX,0xae0b74 */
    {   /* 009b7aff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7b04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7affu; recomp_jump(c, 0x9b7b04u); return;
}
__attribute__((noinline)) void fn_009b7b04(X86 *RECOMP_CTX c) {
    {   /* 009b7b04 PUSH 0x9e7960 */
        uint32_t v_ = 0x9e7960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7b09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7b0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7b09u; recomp_jump(c, 0x9b7b0eu); return;
}
__attribute__((noinline)) void fn_009b7b0e(X86 *RECOMP_CTX c) {
    {   /* 009b7b0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7b0f RET */
}
__attribute__((noinline)) void fn_009b7b10(X86 *RECOMP_CTX c) {
    {   /* 009b7b10 PUSH 0xa22914 */
        uint32_t v_ = 0xa22914u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7b15 PUSH 0xa22900 */
        uint32_t v_ = 0xa22900u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d5cu;  /* 009b7b1a MOV ECX,0xae0d5c */
    {   /* 009b7b1f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7b24u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7b1fu; recomp_jump(c, 0x9b7b24u); return;
}
__attribute__((noinline)) void fn_009b7b24(X86 *RECOMP_CTX c) {
    {   /* 009b7b24 PUSH 0x9e7970 */
        uint32_t v_ = 0x9e7970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7b29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7b2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7b29u; recomp_jump(c, 0x9b7b2eu); return;
}
__attribute__((noinline)) void fn_009b7b2e(X86 *RECOMP_CTX c) {
    {   /* 009b7b2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7b2f RET */
}
__attribute__((noinline)) void fn_009b7b30(X86 *RECOMP_CTX c) {
    {   /* 009b7b30 PUSH 0xa22944 */
        uint32_t v_ = 0xa22944u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7b35 PUSH 0xa2292c */
        uint32_t v_ = 0xa2292cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c04u;  /* 009b7b3a MOV ECX,0xae0c04 */
    {   /* 009b7b3f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7b44u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7b3fu; recomp_jump(c, 0x9b7b44u); return;
}
__attribute__((noinline)) void fn_009b7b44(X86 *RECOMP_CTX c) {
    {   /* 009b7b44 PUSH 0x9e7980 */
        uint32_t v_ = 0x9e7980u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7b49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7b4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7b49u; recomp_jump(c, 0x9b7b4eu); return;
}
__attribute__((noinline)) void fn_009b7b4e(X86 *RECOMP_CTX c) {
    {   /* 009b7b4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7b4f RET */
}
__attribute__((noinline)) void fn_009b7b50(X86 *RECOMP_CTX c) {
    {   /* 009b7b50 PUSH 0xa22970 */
        uint32_t v_ = 0xa22970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7b55 PUSH 0xa2295c */
        uint32_t v_ = 0xa2295cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0cccu;  /* 009b7b5a MOV ECX,0xae0ccc */
    {   /* 009b7b5f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7b64u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7b5fu; recomp_jump(c, 0x9b7b64u); return;
}
__attribute__((noinline)) void fn_009b7b64(X86 *RECOMP_CTX c) {
    {   /* 009b7b64 PUSH 0x9e7990 */
        uint32_t v_ = 0x9e7990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7b69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7b6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7b69u; recomp_jump(c, 0x9b7b6eu); return;
}
__attribute__((noinline)) void fn_009b7b6e(X86 *RECOMP_CTX c) {
    {   /* 009b7b6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7b6f RET */
}
__attribute__((noinline)) void fn_009b7b70(X86 *RECOMP_CTX c) {
    {   /* 009b7b70 PUSH 0xa22998 */
        uint32_t v_ = 0xa22998u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7b75 PUSH 0xa22988 */
        uint32_t v_ = 0xa22988u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b0cu;  /* 009b7b7a MOV ECX,0xae0b0c */
    {   /* 009b7b7f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7b84u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7b7fu; recomp_jump(c, 0x9b7b84u); return;
}
__attribute__((noinline)) void fn_009b7b84(X86 *RECOMP_CTX c) {
    {   /* 009b7b84 PUSH 0x9e79a0 */
        uint32_t v_ = 0x9e79a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7b89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7b8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7b89u; recomp_jump(c, 0x9b7b8eu); return;
}
__attribute__((noinline)) void fn_009b7b8e(X86 *RECOMP_CTX c) {
    {   /* 009b7b8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7b8f RET */
}
__attribute__((noinline)) void fn_009b7b90(X86 *RECOMP_CTX c) {
    {   /* 009b7b90 PUSH 0xa229c4 */
        uint32_t v_ = 0xa229c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7b95 PUSH 0xa229ac */
        uint32_t v_ = 0xa229acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b8cu;  /* 009b7b9a MOV ECX,0xae0b8c */
    {   /* 009b7b9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7ba4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7b9fu; recomp_jump(c, 0x9b7ba4u); return;
}
__attribute__((noinline)) void fn_009b7ba4(X86 *RECOMP_CTX c) {
    {   /* 009b7ba4 PUSH 0x9e79b0 */
        uint32_t v_ = 0x9e79b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7ba9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7baeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7ba9u; recomp_jump(c, 0x9b7baeu); return;
}
__attribute__((noinline)) void fn_009b7bae(X86 *RECOMP_CTX c) {
    {   /* 009b7bae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7baf RET */
}
__attribute__((noinline)) void fn_009b7bb0(X86 *RECOMP_CTX c) {
    {   /* 009b7bb0 PUSH 0xa229f4 */
        uint32_t v_ = 0xa229f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7bb5 PUSH 0xa229dc */
        uint32_t v_ = 0xa229dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e2cu;  /* 009b7bba MOV ECX,0xae0e2c */
    {   /* 009b7bbf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7bc4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7bbfu; recomp_jump(c, 0x9b7bc4u); return;
}
__attribute__((noinline)) void fn_009b7bc4(X86 *RECOMP_CTX c) {
    {   /* 009b7bc4 PUSH 0x9e79c0 */
        uint32_t v_ = 0x9e79c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7bc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7bceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7bc9u; recomp_jump(c, 0x9b7bceu); return;
}
__attribute__((noinline)) void fn_009b7bce(X86 *RECOMP_CTX c) {
    {   /* 009b7bce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7bcf RET */
}
__attribute__((noinline)) void fn_009b7bd0(X86 *RECOMP_CTX c) {
    {   /* 009b7bd0 PUSH 0xa22a38 */
        uint32_t v_ = 0xa22a38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7bd5 PUSH 0xa22a1c */
        uint32_t v_ = 0xa22a1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e54u;  /* 009b7bda MOV ECX,0xae0e54 */
    {   /* 009b7bdf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7be4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7bdfu; recomp_jump(c, 0x9b7be4u); return;
}
__attribute__((noinline)) void fn_009b7be4(X86 *RECOMP_CTX c) {
    {   /* 009b7be4 PUSH 0x9e79d0 */
        uint32_t v_ = 0x9e79d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7be9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7beeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7be9u; recomp_jump(c, 0x9b7beeu); return;
}
__attribute__((noinline)) void fn_009b7bee(X86 *RECOMP_CTX c) {
    {   /* 009b7bee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7bef RET */
}
__attribute__((noinline)) void fn_009b7bf0(X86 *RECOMP_CTX c) {
    {   /* 009b7bf0 PUSH 0xa22a7c */
        uint32_t v_ = 0xa22a7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7bf5 PUSH 0xa22a64 */
        uint32_t v_ = 0xa22a64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0cecu;  /* 009b7bfa MOV ECX,0xae0cec */
    {   /* 009b7bff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7c04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7bffu; recomp_jump(c, 0x9b7c04u); return;
}
__attribute__((noinline)) void fn_009b7c04(X86 *RECOMP_CTX c) {
    {   /* 009b7c04 PUSH 0x9e79e0 */
        uint32_t v_ = 0x9e79e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7c09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7c0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7c09u; recomp_jump(c, 0x9b7c0eu); return;
}
__attribute__((noinline)) void fn_009b7c0e(X86 *RECOMP_CTX c) {
    {   /* 009b7c0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7c0f RET */
}
__attribute__((noinline)) void fn_009b7c10(X86 *RECOMP_CTX c) {
    {   /* 009b7c10 PUSH 0xa22abc */
        uint32_t v_ = 0xa22abcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7c15 PUSH 0xa22aa4 */
        uint32_t v_ = 0xa22aa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d0cu;  /* 009b7c1a MOV ECX,0xae0d0c */
    {   /* 009b7c1f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7c24u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7c1fu; recomp_jump(c, 0x9b7c24u); return;
}
__attribute__((noinline)) void fn_009b7c24(X86 *RECOMP_CTX c) {
    {   /* 009b7c24 PUSH 0x9e79f0 */
        uint32_t v_ = 0x9e79f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7c29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7c2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7c29u; recomp_jump(c, 0x9b7c2eu); return;
}
__attribute__((noinline)) void fn_009b7c2e(X86 *RECOMP_CTX c) {
    {   /* 009b7c2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7c2f RET */
}
__attribute__((noinline)) void fn_009b7c30(X86 *RECOMP_CTX c) {
    {   /* 009b7c30 PUSH 0xa22af8 */
        uint32_t v_ = 0xa22af8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7c35 PUSH 0xa22ae4 */
        uint32_t v_ = 0xa22ae4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c64u;  /* 009b7c3a MOV ECX,0xae0c64 */
    {   /* 009b7c3f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7c44u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7c3fu; recomp_jump(c, 0x9b7c44u); return;
}
__attribute__((noinline)) void fn_009b7c44(X86 *RECOMP_CTX c) {
    {   /* 009b7c44 PUSH 0x9e7a00 */
        uint32_t v_ = 0x9e7a00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7c49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7c4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7c49u; recomp_jump(c, 0x9b7c4eu); return;
}
__attribute__((noinline)) void fn_009b7c4e(X86 *RECOMP_CTX c) {
    {   /* 009b7c4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7c4f RET */
}
__attribute__((noinline)) void fn_009b7c50(X86 *RECOMP_CTX c) {
    {   /* 009b7c50 PUSH 0xa22b34 */
        uint32_t v_ = 0xa22b34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7c55 PUSH 0xa22b1c */
        uint32_t v_ = 0xa22b1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d54u;  /* 009b7c5a MOV ECX,0xae0d54 */
    {   /* 009b7c5f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7c64u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7c5fu; recomp_jump(c, 0x9b7c64u); return;
}
__attribute__((noinline)) void fn_009b7c64(X86 *RECOMP_CTX c) {
    {   /* 009b7c64 PUSH 0x9e7a10 */
        uint32_t v_ = 0x9e7a10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7c69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7c6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7c69u; recomp_jump(c, 0x9b7c6eu); return;
}
__attribute__((noinline)) void fn_009b7c6e(X86 *RECOMP_CTX c) {
    {   /* 009b7c6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7c6f RET */
}
__attribute__((noinline)) void fn_009b7c70(X86 *RECOMP_CTX c) {
    {   /* 009b7c70 PUSH 0xa22b78 */
        uint32_t v_ = 0xa22b78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7c75 PUSH 0xa22b5c */
        uint32_t v_ = 0xa22b5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0ba4u;  /* 009b7c7a MOV ECX,0xae0ba4 */
    {   /* 009b7c7f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7c84u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7c7fu; recomp_jump(c, 0x9b7c84u); return;
}
__attribute__((noinline)) void fn_009b7c84(X86 *RECOMP_CTX c) {
    {   /* 009b7c84 PUSH 0x9e7a20 */
        uint32_t v_ = 0x9e7a20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7c89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7c8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7c89u; recomp_jump(c, 0x9b7c8eu); return;
}
__attribute__((noinline)) void fn_009b7c8e(X86 *RECOMP_CTX c) {
    {   /* 009b7c8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7c8f RET */
}
__attribute__((noinline)) void fn_009b7c90(X86 *RECOMP_CTX c) {
    {   /* 009b7c90 PUSH 0xa22bb8 */
        uint32_t v_ = 0xa22bb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7c95 PUSH 0xa22ba4 */
        uint32_t v_ = 0xa22ba4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e0cu;  /* 009b7c9a MOV ECX,0xae0e0c */
    {   /* 009b7c9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7ca4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7c9fu; recomp_jump(c, 0x9b7ca4u); return;
}
__attribute__((noinline)) void fn_009b7ca4(X86 *RECOMP_CTX c) {
    {   /* 009b7ca4 PUSH 0x9e7a30 */
        uint32_t v_ = 0x9e7a30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7ca9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7caeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7ca9u; recomp_jump(c, 0x9b7caeu); return;
}
__attribute__((noinline)) void fn_009b7cae(X86 *RECOMP_CTX c) {
    {   /* 009b7cae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7caf RET */
}
__attribute__((noinline)) void fn_009b7cb0(X86 *RECOMP_CTX c) {
    {   /* 009b7cb0 PUSH 0xa22bf8 */
        uint32_t v_ = 0xa22bf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7cb5 PUSH 0xa22bdc */
        uint32_t v_ = 0xa22bdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0cdcu;  /* 009b7cba MOV ECX,0xae0cdc */
    {   /* 009b7cbf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7cc4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7cbfu; recomp_jump(c, 0x9b7cc4u); return;
}
__attribute__((noinline)) void fn_009b7cc4(X86 *RECOMP_CTX c) {
    {   /* 009b7cc4 PUSH 0x9e7a40 */
        uint32_t v_ = 0x9e7a40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7cc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7cceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7cc9u; recomp_jump(c, 0x9b7cceu); return;
}
__attribute__((noinline)) void fn_009b7cce(X86 *RECOMP_CTX c) {
    {   /* 009b7cce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7ccf RET */
}
__attribute__((noinline)) void fn_009b7cd0(X86 *RECOMP_CTX c) {
    {   /* 009b7cd0 PUSH 0xa22c58 */
        uint32_t v_ = 0xa22c58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7cd5 PUSH 0xa22c38 */
        uint32_t v_ = 0xa22c38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0bbcu;  /* 009b7cda MOV ECX,0xae0bbc */
    {   /* 009b7cdf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7ce4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7cdfu; recomp_jump(c, 0x9b7ce4u); return;
}
__attribute__((noinline)) void fn_009b7ce4(X86 *RECOMP_CTX c) {
    {   /* 009b7ce4 PUSH 0x9e7a50 */
        uint32_t v_ = 0x9e7a50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7ce9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7ceeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7ce9u; recomp_jump(c, 0x9b7ceeu); return;
}
__attribute__((noinline)) void fn_009b7cee(X86 *RECOMP_CTX c) {
    {   /* 009b7cee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7cef RET */
}
__attribute__((noinline)) void fn_009b7cf0(X86 *RECOMP_CTX c) {
    {   /* 009b7cf0 PUSH 0xa22cbc */
        uint32_t v_ = 0xa22cbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7cf5 PUSH 0xa22c9c */
        uint32_t v_ = 0xa22c9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e94u;  /* 009b7cfa MOV ECX,0xae0e94 */
    {   /* 009b7cff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7d04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7cffu; recomp_jump(c, 0x9b7d04u); return;
}
__attribute__((noinline)) void fn_009b7d04(X86 *RECOMP_CTX c) {
    {   /* 009b7d04 PUSH 0x9e7a60 */
        uint32_t v_ = 0x9e7a60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7d09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7d0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7d09u; recomp_jump(c, 0x9b7d0eu); return;
}
__attribute__((noinline)) void fn_009b7d0e(X86 *RECOMP_CTX c) {
    {   /* 009b7d0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7d0f RET */
}
__attribute__((noinline)) void fn_009b7d10(X86 *RECOMP_CTX c) {
    {   /* 009b7d10 PUSH 0xa22d18 */
        uint32_t v_ = 0xa22d18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7d15 PUSH 0xa22cfc */
        uint32_t v_ = 0xa22cfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0dfcu;  /* 009b7d1a MOV ECX,0xae0dfc */
    {   /* 009b7d1f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7d24u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7d1fu; recomp_jump(c, 0x9b7d24u); return;
}
__attribute__((noinline)) void fn_009b7d24(X86 *RECOMP_CTX c) {
    {   /* 009b7d24 PUSH 0x9e7a70 */
        uint32_t v_ = 0x9e7a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7d29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7d2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7d29u; recomp_jump(c, 0x9b7d2eu); return;
}
__attribute__((noinline)) void fn_009b7d2e(X86 *RECOMP_CTX c) {
    {   /* 009b7d2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7d2f RET */
}
__attribute__((noinline)) void fn_009b7d30(X86 *RECOMP_CTX c) {
    {   /* 009b7d30 PUSH 0xa22d70 */
        uint32_t v_ = 0xa22d70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7d35 PUSH 0xa22d54 */
        uint32_t v_ = 0xa22d54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d6cu;  /* 009b7d3a MOV ECX,0xae0d6c */
    {   /* 009b7d3f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7d44u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7d3fu; recomp_jump(c, 0x9b7d44u); return;
}
__attribute__((noinline)) void fn_009b7d44(X86 *RECOMP_CTX c) {
    {   /* 009b7d44 PUSH 0x9e7a80 */
        uint32_t v_ = 0x9e7a80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7d49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7d4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7d49u; recomp_jump(c, 0x9b7d4eu); return;
}
__attribute__((noinline)) void fn_009b7d4e(X86 *RECOMP_CTX c) {
    {   /* 009b7d4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7d4f RET */
}
__attribute__((noinline)) void fn_009b7d50(X86 *RECOMP_CTX c) {
    {   /* 009b7d50 PUSH 0xa22dcc */
        uint32_t v_ = 0xa22dccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7d55 PUSH 0xa22dac */
        uint32_t v_ = 0xa22dacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e3cu;  /* 009b7d5a MOV ECX,0xae0e3c */
    {   /* 009b7d5f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7d64u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7d5fu; recomp_jump(c, 0x9b7d64u); return;
}
__attribute__((noinline)) void fn_009b7d64(X86 *RECOMP_CTX c) {
    {   /* 009b7d64 PUSH 0x9e7a90 */
        uint32_t v_ = 0x9e7a90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7d69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7d6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7d69u; recomp_jump(c, 0x9b7d6eu); return;
}
__attribute__((noinline)) void fn_009b7d6e(X86 *RECOMP_CTX c) {
    {   /* 009b7d6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7d6f RET */
}
__attribute__((noinline)) void fn_009b7d70(X86 *RECOMP_CTX c) {
    {   /* 009b7d70 PUSH 0xa22e30 */
        uint32_t v_ = 0xa22e30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7d75 PUSH 0xa22e0c */
        uint32_t v_ = 0xa22e0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0cf4u;  /* 009b7d7a MOV ECX,0xae0cf4 */
    {   /* 009b7d7f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7d84u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7d7fu; recomp_jump(c, 0x9b7d84u); return;
}
__attribute__((noinline)) void fn_009b7d84(X86 *RECOMP_CTX c) {
    {   /* 009b7d84 PUSH 0x9e7aa0 */
        uint32_t v_ = 0x9e7aa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7d89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7d8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7d89u; recomp_jump(c, 0x9b7d8eu); return;
}
__attribute__((noinline)) void fn_009b7d8e(X86 *RECOMP_CTX c) {
    {   /* 009b7d8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7d8f RET */
}
__attribute__((noinline)) void fn_009b7d90(X86 *RECOMP_CTX c) {
    {   /* 009b7d90 PUSH 0xa22e88 */
        uint32_t v_ = 0xa22e88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7d95 PUSH 0xa22e70 */
        uint32_t v_ = 0xa22e70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c34u;  /* 009b7d9a MOV ECX,0xae0c34 */
    {   /* 009b7d9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7da4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7d9fu; recomp_jump(c, 0x9b7da4u); return;
}
__attribute__((noinline)) void fn_009b7da4(X86 *RECOMP_CTX c) {
    {   /* 009b7da4 PUSH 0x9e7ab0 */
        uint32_t v_ = 0x9e7ab0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7da9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7daeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7da9u; recomp_jump(c, 0x9b7daeu); return;
}
__attribute__((noinline)) void fn_009b7dae(X86 *RECOMP_CTX c) {
    {   /* 009b7dae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7daf RET */
}
__attribute__((noinline)) void fn_009b7db0(X86 *RECOMP_CTX c) {
    {   /* 009b7db0 PUSH 0xa22ee0 */
        uint32_t v_ = 0xa22ee0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7db5 PUSH 0xa22ec4 */
        uint32_t v_ = 0xa22ec4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b5cu;  /* 009b7dba MOV ECX,0xae0b5c */
    {   /* 009b7dbf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7dc4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7dbfu; recomp_jump(c, 0x9b7dc4u); return;
}
__attribute__((noinline)) void fn_009b7dc4(X86 *RECOMP_CTX c) {
    {   /* 009b7dc4 PUSH 0x9e7ac0 */
        uint32_t v_ = 0x9e7ac0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7dc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7dceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7dc9u; recomp_jump(c, 0x9b7dceu); return;
}
__attribute__((noinline)) void fn_009b7dce(X86 *RECOMP_CTX c) {
    {   /* 009b7dce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7dcf RET */
}
__attribute__((noinline)) void fn_009b7dd0(X86 *RECOMP_CTX c) {
    {   /* 009b7dd0 PUSH 0xa22f28 */
        uint32_t v_ = 0xa22f28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7dd5 PUSH 0xa22f08 */
        uint32_t v_ = 0xa22f08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b2cu;  /* 009b7dda MOV ECX,0xae0b2c */
    {   /* 009b7ddf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7de4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7ddfu; recomp_jump(c, 0x9b7de4u); return;
}
__attribute__((noinline)) void fn_009b7de4(X86 *RECOMP_CTX c) {
    {   /* 009b7de4 PUSH 0x9e7ad0 */
        uint32_t v_ = 0x9e7ad0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7de9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7deeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7de9u; recomp_jump(c, 0x9b7deeu); return;
}
__attribute__((noinline)) void fn_009b7dee(X86 *RECOMP_CTX c) {
    {   /* 009b7dee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7def RET */
}
__attribute__((noinline)) void fn_009b7df0(X86 *RECOMP_CTX c) {
    {   /* 009b7df0 PUSH 0xa22f70 */
        uint32_t v_ = 0xa22f70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7df5 PUSH 0xa22f50 */
        uint32_t v_ = 0xa22f50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b64u;  /* 009b7dfa MOV ECX,0xae0b64 */
    {   /* 009b7dff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7e04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7dffu; recomp_jump(c, 0x9b7e04u); return;
}
__attribute__((noinline)) void fn_009b7e04(X86 *RECOMP_CTX c) {
    {   /* 009b7e04 PUSH 0x9e7ae0 */
        uint32_t v_ = 0x9e7ae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7e09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7e0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7e09u; recomp_jump(c, 0x9b7e0eu); return;
}
__attribute__((noinline)) void fn_009b7e0e(X86 *RECOMP_CTX c) {
    {   /* 009b7e0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7e0f RET */
}
__attribute__((noinline)) void fn_009b7e10(X86 *RECOMP_CTX c) {
    {   /* 009b7e10 PUSH 0xa22fbc */
        uint32_t v_ = 0xa22fbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7e15 PUSH 0xa22f98 */
        uint32_t v_ = 0xa22f98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e84u;  /* 009b7e1a MOV ECX,0xae0e84 */
    {   /* 009b7e1f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7e24u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7e1fu; recomp_jump(c, 0x9b7e24u); return;
}
__attribute__((noinline)) void fn_009b7e24(X86 *RECOMP_CTX c) {
    {   /* 009b7e24 PUSH 0x9e7af0 */
        uint32_t v_ = 0x9e7af0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7e29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7e2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7e29u; recomp_jump(c, 0x9b7e2eu); return;
}
__attribute__((noinline)) void fn_009b7e2e(X86 *RECOMP_CTX c) {
    {   /* 009b7e2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7e2f RET */
}
__attribute__((noinline)) void fn_009b7e30(X86 *RECOMP_CTX c) {
    {   /* 009b7e30 PUSH 0xa22ffc */
        uint32_t v_ = 0xa22ffcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7e35 PUSH 0xa22fe8 */
        uint32_t v_ = 0xa22fe8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e1cu;  /* 009b7e3a MOV ECX,0xae0e1c */
    {   /* 009b7e3f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7e44u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7e3fu; recomp_jump(c, 0x9b7e44u); return;
}
__attribute__((noinline)) void fn_009b7e44(X86 *RECOMP_CTX c) {
    {   /* 009b7e44 PUSH 0x9e7b00 */
        uint32_t v_ = 0x9e7b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7e49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7e4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7e49u; recomp_jump(c, 0x9b7e4eu); return;
}
__attribute__((noinline)) void fn_009b7e4e(X86 *RECOMP_CTX c) {
    {   /* 009b7e4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7e4f RET */
}
__attribute__((noinline)) void fn_009b7e50(X86 *RECOMP_CTX c) {
    {   /* 009b7e50 PUSH 0xa23038 */
        uint32_t v_ = 0xa23038u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7e55 PUSH 0xa23024 */
        uint32_t v_ = 0xa23024u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0becu;  /* 009b7e5a MOV ECX,0xae0bec */
    {   /* 009b7e5f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7e64u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7e5fu; recomp_jump(c, 0x9b7e64u); return;
}
__attribute__((noinline)) void fn_009b7e64(X86 *RECOMP_CTX c) {
    {   /* 009b7e64 PUSH 0x9e7b10 */
        uint32_t v_ = 0x9e7b10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7e69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7e6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7e69u; recomp_jump(c, 0x9b7e6eu); return;
}
__attribute__((noinline)) void fn_009b7e6e(X86 *RECOMP_CTX c) {
    {   /* 009b7e6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7e6f RET */
}
__attribute__((noinline)) void fn_009b7e70(X86 *RECOMP_CTX c) {
    {   /* 009b7e70 PUSH 0xa23070 */
        uint32_t v_ = 0xa23070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7e75 PUSH 0xa23060 */
        uint32_t v_ = 0xa23060u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b1cu;  /* 009b7e7a MOV ECX,0xae0b1c */
    {   /* 009b7e7f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7e84u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7e7fu; recomp_jump(c, 0x9b7e84u); return;
}
__attribute__((noinline)) void fn_009b7e84(X86 *RECOMP_CTX c) {
    {   /* 009b7e84 PUSH 0x9e7b20 */
        uint32_t v_ = 0x9e7b20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7e89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7e8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7e89u; recomp_jump(c, 0x9b7e8eu); return;
}
__attribute__((noinline)) void fn_009b7e8e(X86 *RECOMP_CTX c) {
    {   /* 009b7e8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7e8f RET */
}
__attribute__((noinline)) void fn_009b7e90(X86 *RECOMP_CTX c) {
    {   /* 009b7e90 PUSH 0xa230a4 */
        uint32_t v_ = 0xa230a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7e95 PUSH 0xa23094 */
        uint32_t v_ = 0xa23094u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0bc4u;  /* 009b7e9a MOV ECX,0xae0bc4 */
    {   /* 009b7e9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7ea4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7e9fu; recomp_jump(c, 0x9b7ea4u); return;
}
__attribute__((noinline)) void fn_009b7ea4(X86 *RECOMP_CTX c) {
    {   /* 009b7ea4 PUSH 0x9e7b30 */
        uint32_t v_ = 0x9e7b30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7ea9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7eaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7ea9u; recomp_jump(c, 0x9b7eaeu); return;
}
__attribute__((noinline)) void fn_009b7eae(X86 *RECOMP_CTX c) {
    {   /* 009b7eae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7eaf RET */
}
__attribute__((noinline)) void fn_009b7eb0(X86 *RECOMP_CTX c) {
    {   /* 009b7eb0 PUSH 0xa230d8 */
        uint32_t v_ = 0xa230d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7eb5 PUSH 0xa230c8 */
        uint32_t v_ = 0xa230c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0cacu;  /* 009b7eba MOV ECX,0xae0cac */
    {   /* 009b7ebf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7ec4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7ebfu; recomp_jump(c, 0x9b7ec4u); return;
}
__attribute__((noinline)) void fn_009b7ec4(X86 *RECOMP_CTX c) {
    {   /* 009b7ec4 PUSH 0x9e7b40 */
        uint32_t v_ = 0x9e7b40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7ec9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7eceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7ec9u; recomp_jump(c, 0x9b7eceu); return;
}
__attribute__((noinline)) void fn_009b7ece(X86 *RECOMP_CTX c) {
    {   /* 009b7ece POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7ecf RET */
}
__attribute__((noinline)) void fn_009b7ed0(X86 *RECOMP_CTX c) {
    {   /* 009b7ed0 PUSH 0xa23114 */
        uint32_t v_ = 0xa23114u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7ed5 PUSH 0xa230fc */
        uint32_t v_ = 0xa230fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0dccu;  /* 009b7eda MOV ECX,0xae0dcc */
    {   /* 009b7edf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7ee4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7edfu; recomp_jump(c, 0x9b7ee4u); return;
}
__attribute__((noinline)) void fn_009b7ee4(X86 *RECOMP_CTX c) {
    {   /* 009b7ee4 PUSH 0x9e7b50 */
        uint32_t v_ = 0x9e7b50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7ee9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7eeeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7ee9u; recomp_jump(c, 0x9b7eeeu); return;
}
__attribute__((noinline)) void fn_009b7eee(X86 *RECOMP_CTX c) {
    {   /* 009b7eee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7eef RET */
}
__attribute__((noinline)) void fn_009b7ef0(X86 *RECOMP_CTX c) {
    {   /* 009b7ef0 PUSH 0xa23158 */
        uint32_t v_ = 0xa23158u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7ef5 PUSH 0xa23140 */
        uint32_t v_ = 0xa23140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d2cu;  /* 009b7efa MOV ECX,0xae0d2c */
    {   /* 009b7eff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7f04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7effu; recomp_jump(c, 0x9b7f04u); return;
}
__attribute__((noinline)) void fn_009b7f04(X86 *RECOMP_CTX c) {
    {   /* 009b7f04 PUSH 0x9e7b60 */
        uint32_t v_ = 0x9e7b60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7f09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7f0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7f09u; recomp_jump(c, 0x9b7f0eu); return;
}
__attribute__((noinline)) void fn_009b7f0e(X86 *RECOMP_CTX c) {
    {   /* 009b7f0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7f0f RET */
}
__attribute__((noinline)) void fn_009b7f10(X86 *RECOMP_CTX c) {
    {   /* 009b7f10 PUSH 0xa23198 */
        uint32_t v_ = 0xa23198u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7f15 PUSH 0xa23184 */
        uint32_t v_ = 0xa23184u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b9cu;  /* 009b7f1a MOV ECX,0xae0b9c */
    {   /* 009b7f1f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7f24u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7f1fu; recomp_jump(c, 0x9b7f24u); return;
}
__attribute__((noinline)) void fn_009b7f24(X86 *RECOMP_CTX c) {
    {   /* 009b7f24 PUSH 0x9e7b70 */
        uint32_t v_ = 0x9e7b70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7f29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7f2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7f29u; recomp_jump(c, 0x9b7f2eu); return;
}
__attribute__((noinline)) void fn_009b7f2e(X86 *RECOMP_CTX c) {
    {   /* 009b7f2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7f2f RET */
}
__attribute__((noinline)) void fn_009b7f30(X86 *RECOMP_CTX c) {
    {   /* 009b7f30 PUSH 0xa231d8 */
        uint32_t v_ = 0xa231d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7f35 PUSH 0xa231c0 */
        uint32_t v_ = 0xa231c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e74u;  /* 009b7f3a MOV ECX,0xae0e74 */
    {   /* 009b7f3f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7f44u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7f3fu; recomp_jump(c, 0x9b7f44u); return;
}
__attribute__((noinline)) void fn_009b7f44(X86 *RECOMP_CTX c) {
    {   /* 009b7f44 PUSH 0x9e7b80 */
        uint32_t v_ = 0x9e7b80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7f49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7f4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7f49u; recomp_jump(c, 0x9b7f4eu); return;
}
__attribute__((noinline)) void fn_009b7f4e(X86 *RECOMP_CTX c) {
    {   /* 009b7f4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7f4f RET */
}
__attribute__((noinline)) void fn_009b7f50(X86 *RECOMP_CTX c) {
    {   /* 009b7f50 PUSH 0xa2321c */
        uint32_t v_ = 0xa2321cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7f55 PUSH 0xa23204 */
        uint32_t v_ = 0xa23204u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0e6cu;  /* 009b7f5a MOV ECX,0xae0e6c */
    {   /* 009b7f5f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7f64u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7f5fu; recomp_jump(c, 0x9b7f64u); return;
}
__attribute__((noinline)) void fn_009b7f64(X86 *RECOMP_CTX c) {
    {   /* 009b7f64 PUSH 0x9e7b90 */
        uint32_t v_ = 0x9e7b90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7f69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7f6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7f69u; recomp_jump(c, 0x9b7f6eu); return;
}
__attribute__((noinline)) void fn_009b7f6e(X86 *RECOMP_CTX c) {
    {   /* 009b7f6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7f6f RET */
}
__attribute__((noinline)) void fn_009b7f70(X86 *RECOMP_CTX c) {
    {   /* 009b7f70 PUSH 0xa23260 */
        uint32_t v_ = 0xa23260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7f75 PUSH 0xa23248 */
        uint32_t v_ = 0xa23248u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c54u;  /* 009b7f7a MOV ECX,0xae0c54 */
    {   /* 009b7f7f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7f84u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7f7fu; recomp_jump(c, 0x9b7f84u); return;
}
__attribute__((noinline)) void fn_009b7f84(X86 *RECOMP_CTX c) {
    {   /* 009b7f84 PUSH 0x9e7ba0 */
        uint32_t v_ = 0x9e7ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7f89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7f8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7f89u; recomp_jump(c, 0x9b7f8eu); return;
}
__attribute__((noinline)) void fn_009b7f8e(X86 *RECOMP_CTX c) {
    {   /* 009b7f8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7f8f RET */
}
__attribute__((noinline)) void fn_009b7f90(X86 *RECOMP_CTX c) {
    {   /* 009b7f90 PUSH 0xa232a0 */
        uint32_t v_ = 0xa232a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7f95 PUSH 0xa2328c */
        uint32_t v_ = 0xa2328cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d94u;  /* 009b7f9a MOV ECX,0xae0d94 */
    {   /* 009b7f9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7fa4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7f9fu; recomp_jump(c, 0x9b7fa4u); return;
}
__attribute__((noinline)) void fn_009b7fa4(X86 *RECOMP_CTX c) {
    {   /* 009b7fa4 PUSH 0x9e7bb0 */
        uint32_t v_ = 0x9e7bb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7fa9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7faeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7fa9u; recomp_jump(c, 0x9b7faeu); return;
}
__attribute__((noinline)) void fn_009b7fae(X86 *RECOMP_CTX c) {
    {   /* 009b7fae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7faf RET */
}
__attribute__((noinline)) void fn_009b7fb0(X86 *RECOMP_CTX c) {
    {   /* 009b7fb0 PUSH 0xa232dc */
        uint32_t v_ = 0xa232dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7fb5 PUSH 0xa232c8 */
        uint32_t v_ = 0xa232c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b34u;  /* 009b7fba MOV ECX,0xae0b34 */
    {   /* 009b7fbf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7fc4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7fbfu; recomp_jump(c, 0x9b7fc4u); return;
}
__attribute__((noinline)) void fn_009b7fc4(X86 *RECOMP_CTX c) {
    {   /* 009b7fc4 PUSH 0x9e7bc0 */
        uint32_t v_ = 0x9e7bc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7fc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7fceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7fc9u; recomp_jump(c, 0x9b7fceu); return;
}
__attribute__((noinline)) void fn_009b7fce(X86 *RECOMP_CTX c) {
    {   /* 009b7fce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7fcf RET */
}
__attribute__((noinline)) void fn_009b7fd0(X86 *RECOMP_CTX c) {
    {   /* 009b7fd0 PUSH 0xa2331c */
        uint32_t v_ = 0xa2331cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7fd5 PUSH 0xa23304 */
        uint32_t v_ = 0xa23304u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c9cu;  /* 009b7fda MOV ECX,0xae0c9c */
    {   /* 009b7fdf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7fe4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7fdfu; recomp_jump(c, 0x9b7fe4u); return;
}
__attribute__((noinline)) void fn_009b7fe4(X86 *RECOMP_CTX c) {
    {   /* 009b7fe4 PUSH 0x9e7bd0 */
        uint32_t v_ = 0x9e7bd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7fe9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b7feeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b7fe9u; recomp_jump(c, 0x9b7feeu); return;
}
__attribute__((noinline)) void fn_009b7fee(X86 *RECOMP_CTX c) {
    {   /* 009b7fee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b7fef RET */
}
__attribute__((noinline)) void fn_009b7ff0(X86 *RECOMP_CTX c) {
    {   /* 009b7ff0 PUSH 0xa23360 */
        uint32_t v_ = 0xa23360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b7ff5 PUSH 0xa23348 */
        uint32_t v_ = 0xa23348u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c6cu;  /* 009b7ffa MOV ECX,0xae0c6c */
    {   /* 009b7fff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8004u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b7fffu; recomp_jump(c, 0x9b8004u); return;
}
__attribute__((noinline)) void fn_009b8004(X86 *RECOMP_CTX c) {
    {   /* 009b8004 PUSH 0x9e7be0 */
        uint32_t v_ = 0x9e7be0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8009 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b800eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8009u; recomp_jump(c, 0x9b800eu); return;
}
__attribute__((noinline)) void fn_009b800e(X86 *RECOMP_CTX c) {
    {   /* 009b800e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b800f RET */
}
__attribute__((noinline)) void fn_009b8010(X86 *RECOMP_CTX c) {
    {   /* 009b8010 PUSH 0xa233a4 */
        uint32_t v_ = 0xa233a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8015 PUSH 0xa2338c */
        uint32_t v_ = 0xa2338cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0b7cu;  /* 009b801a MOV ECX,0xae0b7c */
    {   /* 009b801f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8024u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b801fu; recomp_jump(c, 0x9b8024u); return;
}
__attribute__((noinline)) void fn_009b8024(X86 *RECOMP_CTX c) {
    {   /* 009b8024 PUSH 0x9e7bf0 */
        uint32_t v_ = 0x9e7bf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8029 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b802eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8029u; recomp_jump(c, 0x9b802eu); return;
}
__attribute__((noinline)) void fn_009b802e(X86 *RECOMP_CTX c) {
    {   /* 009b802e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b802f RET */
}
__attribute__((noinline)) void fn_009b8030(X86 *RECOMP_CTX c) {
    {   /* 009b8030 PUSH 0xa233e4 */
        uint32_t v_ = 0xa233e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8035 PUSH 0xa233d0 */
        uint32_t v_ = 0xa233d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d8cu;  /* 009b803a MOV ECX,0xae0d8c */
    {   /* 009b803f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8044u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b803fu; recomp_jump(c, 0x9b8044u); return;
}
__attribute__((noinline)) void fn_009b8044(X86 *RECOMP_CTX c) {
    {   /* 009b8044 PUSH 0x9e7c00 */
        uint32_t v_ = 0x9e7c00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8049 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b804eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8049u; recomp_jump(c, 0x9b804eu); return;
}
__attribute__((noinline)) void fn_009b804e(X86 *RECOMP_CTX c) {
    {   /* 009b804e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b804f RET */
}
__attribute__((noinline)) void fn_009b8050(X86 *RECOMP_CTX c) {
    {   /* 009b8050 PUSH 0xa23424 */
        uint32_t v_ = 0xa23424u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8055 PUSH 0xa2340c */
        uint32_t v_ = 0xa2340cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0bf4u;  /* 009b805a MOV ECX,0xae0bf4 */
    {   /* 009b805f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8064u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b805fu; recomp_jump(c, 0x9b8064u); return;
}
__attribute__((noinline)) void fn_009b8064(X86 *RECOMP_CTX c) {
    {   /* 009b8064 PUSH 0x9e7c10 */
        uint32_t v_ = 0x9e7c10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8069 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b806eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8069u; recomp_jump(c, 0x9b806eu); return;
}
__attribute__((noinline)) void fn_009b806e(X86 *RECOMP_CTX c) {
    {   /* 009b806e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b806f RET */
}
__attribute__((noinline)) void fn_009b8070(X86 *RECOMP_CTX c) {
    {   /* 009b8070 PUSH 0xa23464 */
        uint32_t v_ = 0xa23464u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8075 PUSH 0xa23450 */
        uint32_t v_ = 0xa23450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0d4cu;  /* 009b807a MOV ECX,0xae0d4c */
    {   /* 009b807f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8084u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b807fu; recomp_jump(c, 0x9b8084u); return;
}
__attribute__((noinline)) void fn_009b8084(X86 *RECOMP_CTX c) {
    {   /* 009b8084 PUSH 0x9e7c20 */
        uint32_t v_ = 0x9e7c20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8089 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b808eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8089u; recomp_jump(c, 0x9b808eu); return;
}
__attribute__((noinline)) void fn_009b808e(X86 *RECOMP_CTX c) {
    {   /* 009b808e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b808f RET */
}
__attribute__((noinline)) void fn_009b8090(X86 *RECOMP_CTX c) {
    {   /* 009b8090 PUSH 0xa2349c */
        uint32_t v_ = 0xa2349cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8095 PUSH 0xa2348c */
        uint32_t v_ = 0xa2348cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0c84u;  /* 009b809a MOV ECX,0xae0c84 */
    {   /* 009b809f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b80a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b809fu; recomp_jump(c, 0x9b80a4u); return;
}
__attribute__((noinline)) void fn_009b80a4(X86 *RECOMP_CTX c) {
    {   /* 009b80a4 PUSH 0x9e7c30 */
        uint32_t v_ = 0x9e7c30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b80a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b80aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b80a9u; recomp_jump(c, 0x9b80aeu); return;
}
__attribute__((noinline)) void fn_009b80ae(X86 *RECOMP_CTX c) {
    {   /* 009b80ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b80af RET */
}
__attribute__((noinline)) void fn_009b80b0(X86 *RECOMP_CTX c) {
    {   /* 009b80b0 PUSH 0xa234d8 */
        uint32_t v_ = 0xa234d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b80b5 PUSH 0xa234c0 */
        uint32_t v_ = 0xa234c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0dacu;  /* 009b80ba MOV ECX,0xae0dac */
    {   /* 009b80bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b80c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b80bfu; recomp_jump(c, 0x9b80c4u); return;
}
__attribute__((noinline)) void fn_009b80c4(X86 *RECOMP_CTX c) {
    {   /* 009b80c4 PUSH 0x9e7c40 */
        uint32_t v_ = 0x9e7c40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b80c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b80ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b80c9u; recomp_jump(c, 0x9b80ceu); return;
}
__attribute__((noinline)) void fn_009b80ce(X86 *RECOMP_CTX c) {
    {   /* 009b80ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b80cf RET */
}
__attribute__((noinline)) void fn_009b80d0(X86 *RECOMP_CTX c) {
    {   /* 009b80d0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b80d5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b80d0u; recomp_jump(c, 0x9b80d5u); return;
}
__attribute__((noinline)) void fn_009b80d5(X86 *RECOMP_CTX c) {
    wr32(0xae0ec8u, (uint32_t)(c->r[0]));  /* 009b80d5 MOV dword ptr [0xae0ec8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b80da RET */
}
__attribute__((noinline)) void fn_009b80e0(X86 *RECOMP_CTX c) {
    {   /* 009b80e0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b80e5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b80e0u; recomp_jump(c, 0x9b80e5u); return;
}
__attribute__((noinline)) void fn_009b80e5(X86 *RECOMP_CTX c) {
    wr32(0xae0eacu, (uint32_t)(c->r[0]));  /* 009b80e5 MOV dword ptr [0xae0eac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b80ea RET */
}
__attribute__((noinline)) void fn_009b80f0(X86 *RECOMP_CTX c) {
    {   /* 009b80f0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b80f5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b80f0u; recomp_jump(c, 0x9b80f5u); return;
}
__attribute__((noinline)) void fn_009b80f5(X86 *RECOMP_CTX c) {
    wr32(0xae0ec4u, (uint32_t)(c->r[0]));  /* 009b80f5 MOV dword ptr [0xae0ec4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b80fa RET */
}
__attribute__((noinline)) void fn_009b8100(X86 *RECOMP_CTX c) {
    {   /* 009b8100 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8105u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b8100u; recomp_jump(c, 0x9b8105u); return;
}
__attribute__((noinline)) void fn_009b8105(X86 *RECOMP_CTX c) {
    wr32(0xae0f1cu, (uint32_t)(c->r[0]));  /* 009b8105 MOV dword ptr [0xae0f1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b810a RET */
}
__attribute__((noinline)) void fn_009b8110(X86 *RECOMP_CTX c) {
    {   /* 009b8110 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8115u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b8110u; recomp_jump(c, 0x9b8115u); return;
}
__attribute__((noinline)) void fn_009b8115(X86 *RECOMP_CTX c) {
    wr32(0xae0ee8u, (uint32_t)(c->r[0]));  /* 009b8115 MOV dword ptr [0xae0ee8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b811a RET */
}
__attribute__((noinline)) void fn_009b8120(X86 *RECOMP_CTX c) {
    {   /* 009b8120 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8125u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b8120u; recomp_jump(c, 0x9b8125u); return;
}
__attribute__((noinline)) void fn_009b8125(X86 *RECOMP_CTX c) {
    wr32(0xae0ea8u, (uint32_t)(c->r[0]));  /* 009b8125 MOV dword ptr [0xae0ea8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b812a RET */
}
__attribute__((noinline)) void fn_009b8130(X86 *RECOMP_CTX c) {
    {   /* 009b8130 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8135u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b8130u; recomp_jump(c, 0x9b8135u); return;
}
__attribute__((noinline)) void fn_009b8135(X86 *RECOMP_CTX c) {
    wr32(0xae0f28u, (uint32_t)(c->r[0]));  /* 009b8135 MOV dword ptr [0xae0f28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b813a RET */
}
__attribute__((noinline)) void fn_009b8140(X86 *RECOMP_CTX c) {
    {   /* 009b8140 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8145u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b8140u; recomp_jump(c, 0x9b8145u); return;
}
__attribute__((noinline)) void fn_009b8145(X86 *RECOMP_CTX c) {
    wr32(0xae0eb4u, (uint32_t)(c->r[0]));  /* 009b8145 MOV dword ptr [0xae0eb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b814a RET */
}
__attribute__((noinline)) void fn_009b8150(X86 *RECOMP_CTX c) {
    {   /* 009b8150 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8155u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b8150u; recomp_jump(c, 0x9b8155u); return;
}
__attribute__((noinline)) void fn_009b8155(X86 *RECOMP_CTX c) {
    wr32(0xae0ebcu, (uint32_t)(c->r[0]));  /* 009b8155 MOV dword ptr [0xae0ebc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b815a RET */
}
__attribute__((noinline)) void fn_009b8160(X86 *RECOMP_CTX c) {
    {   /* 009b8160 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8165u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b8160u; recomp_jump(c, 0x9b8165u); return;
}
__attribute__((noinline)) void fn_009b8165(X86 *RECOMP_CTX c) {
    wr32(0xae0f2cu, (uint32_t)(c->r[0]));  /* 009b8165 MOV dword ptr [0xae0f2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b816a RET */
}
__attribute__((noinline)) void fn_009b8170(X86 *RECOMP_CTX c) {
    {   /* 009b8170 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8175u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b8170u; recomp_jump(c, 0x9b8175u); return;
}
__attribute__((noinline)) void fn_009b8175(X86 *RECOMP_CTX c) {
    wr32(0xae0f04u, (uint32_t)(c->r[0]));  /* 009b8175 MOV dword ptr [0xae0f04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b817a RET */
}
__attribute__((noinline)) void fn_009b8180(X86 *RECOMP_CTX c) {
    {   /* 009b8180 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8185u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b8180u; recomp_jump(c, 0x9b8185u); return;
}
__attribute__((noinline)) void fn_009b8185(X86 *RECOMP_CTX c) {
    wr32(0xae0eb8u, (uint32_t)(c->r[0]));  /* 009b8185 MOV dword ptr [0xae0eb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b818a RET */
}
__attribute__((noinline)) void fn_009b8190(X86 *RECOMP_CTX c) {
    {   /* 009b8190 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8195u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b8190u; recomp_jump(c, 0x9b8195u); return;
}
__attribute__((noinline)) void fn_009b8195(X86 *RECOMP_CTX c) {
    wr32(0xae0f24u, (uint32_t)(c->r[0]));  /* 009b8195 MOV dword ptr [0xae0f24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b819a RET */
}
__attribute__((noinline)) void fn_009b81a0(X86 *RECOMP_CTX c) {
    {   /* 009b81a0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b81a5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b81a0u; recomp_jump(c, 0x9b81a5u); return;
}
__attribute__((noinline)) void fn_009b81a5(X86 *RECOMP_CTX c) {
    wr32(0xae0eb0u, (uint32_t)(c->r[0]));  /* 009b81a5 MOV dword ptr [0xae0eb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b81aa RET */
}
__attribute__((noinline)) void fn_009b81b0(X86 *RECOMP_CTX c) {
    {   /* 009b81b0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b81b5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b81b0u; recomp_jump(c, 0x9b81b5u); return;
}
__attribute__((noinline)) void fn_009b81b5(X86 *RECOMP_CTX c) {
    wr32(0xae0eccu, (uint32_t)(c->r[0]));  /* 009b81b5 MOV dword ptr [0xae0ecc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b81ba RET */
}
__attribute__((noinline)) void fn_009b81c0(X86 *RECOMP_CTX c) {
    {   /* 009b81c0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b81c5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b81c0u; recomp_jump(c, 0x9b81c5u); return;
}
__attribute__((noinline)) void fn_009b81c5(X86 *RECOMP_CTX c) {
    wr32(0xae0ef4u, (uint32_t)(c->r[0]));  /* 009b81c5 MOV dword ptr [0xae0ef4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b81ca RET */
}
__attribute__((noinline)) void fn_009b81d0(X86 *RECOMP_CTX c) {
    {   /* 009b81d0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b81d5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b81d0u; recomp_jump(c, 0x9b81d5u); return;
}
__attribute__((noinline)) void fn_009b81d5(X86 *RECOMP_CTX c) {
    wr32(0xae0ef0u, (uint32_t)(c->r[0]));  /* 009b81d5 MOV dword ptr [0xae0ef0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b81da RET */
}
__attribute__((noinline)) void fn_009b81e0(X86 *RECOMP_CTX c) {
    {   /* 009b81e0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b81e5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b81e0u; recomp_jump(c, 0x9b81e5u); return;
}
__attribute__((noinline)) void fn_009b81e5(X86 *RECOMP_CTX c) {
    wr32(0xae0f00u, (uint32_t)(c->r[0]));  /* 009b81e5 MOV dword ptr [0xae0f00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b81ea RET */
}
__attribute__((noinline)) void fn_009b81f0(X86 *RECOMP_CTX c) {
    {   /* 009b81f0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b81f5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b81f0u; recomp_jump(c, 0x9b81f5u); return;
}
__attribute__((noinline)) void fn_009b81f5(X86 *RECOMP_CTX c) {
    wr32(0xae0eecu, (uint32_t)(c->r[0]));  /* 009b81f5 MOV dword ptr [0xae0eec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b81fa RET */
}
__attribute__((noinline)) void fn_009b8200(X86 *RECOMP_CTX c) {
    {   /* 009b8200 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8205u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b8200u; recomp_jump(c, 0x9b8205u); return;
}
__attribute__((noinline)) void fn_009b8205(X86 *RECOMP_CTX c) {
    wr32(0xae0ec0u, (uint32_t)(c->r[0]));  /* 009b8205 MOV dword ptr [0xae0ec0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b820a RET */
}
__attribute__((noinline)) void fn_009b8210(X86 *RECOMP_CTX c) {
    {   /* 009b8210 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8215u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b8210u; recomp_jump(c, 0x9b8215u); return;
}
__attribute__((noinline)) void fn_009b8215(X86 *RECOMP_CTX c) {
    wr32(0xae0f08u, (uint32_t)(c->r[0]));  /* 009b8215 MOV dword ptr [0xae0f08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b821a RET */
}
__attribute__((noinline)) void fn_009b8220(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae0f20u;  /* 009b8220 MOV ECX,0xae0f20 */
    c->eip = 0x9b8225u; recomp_jump(c, 0x6f0c20u); return;  /* 009b8225 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b8230(X86 *RECOMP_CTX c) {
    {   /* 009b8230 PUSH 0x469c4000 */
        uint32_t v_ = 0x469c4000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8235 PUSH 0xa23a10 */
        uint32_t v_ = 0xa23a10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0ef8u;  /* 009b823a MOV ECX,0xae0ef8 */
    {   /* 009b823f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8244u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b823fu; recomp_jump(c, 0x9b8244u); return;
}
__attribute__((noinline)) void fn_009b8244(X86 *RECOMP_CTX c) {
    {   /* 009b8244 PUSH 0x9e7c50 */
        uint32_t v_ = 0x9e7c50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8249 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b824eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8249u; recomp_jump(c, 0x9b824eu); return;
}
__attribute__((noinline)) void fn_009b824e(X86 *RECOMP_CTX c) {
    {   /* 009b824e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b824f RET */
}
__attribute__((noinline)) void fn_009b8250(X86 *RECOMP_CTX c) {
    {   /* 009b8250 PUSH 0xa114c4 */
        uint32_t v_ = 0xa114c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8255 PUSH 0xa23a24 */
        uint32_t v_ = 0xa23a24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0ed8u;  /* 009b825a MOV ECX,0xae0ed8 */
    {   /* 009b825f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8264u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b825fu; recomp_jump(c, 0x9b8264u); return;
}
__attribute__((noinline)) void fn_009b8264(X86 *RECOMP_CTX c) {
    {   /* 009b8264 PUSH 0x9e7c60 */
        uint32_t v_ = 0x9e7c60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8269 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b826eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8269u; recomp_jump(c, 0x9b826eu); return;
}
__attribute__((noinline)) void fn_009b826e(X86 *RECOMP_CTX c) {
    {   /* 009b826e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b826f RET */
}
__attribute__((noinline)) void fn_009b8270(X86 *RECOMP_CTX c) {
    {   /* 009b8270 PUSH 0xa114a0 */
        uint32_t v_ = 0xa114a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8275 PUSH 0xa23a34 */
        uint32_t v_ = 0xa23a34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0ed0u;  /* 009b827a MOV ECX,0xae0ed0 */
    {   /* 009b827f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8284u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b827fu; recomp_jump(c, 0x9b8284u); return;
}
__attribute__((noinline)) void fn_009b8284(X86 *RECOMP_CTX c) {
    {   /* 009b8284 PUSH 0x9e7c70 */
        uint32_t v_ = 0x9e7c70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8289 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b828eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8289u; recomp_jump(c, 0x9b828eu); return;
}
__attribute__((noinline)) void fn_009b828e(X86 *RECOMP_CTX c) {
    {   /* 009b828e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b828f RET */
}
__attribute__((noinline)) void fn_009b8290(X86 *RECOMP_CTX c) {
    {   /* 009b8290 PUSH 0xa114b8 */
        uint32_t v_ = 0xa114b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8295 PUSH 0xa23a4c */
        uint32_t v_ = 0xa23a4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0f0cu;  /* 009b829a MOV ECX,0xae0f0c */
    {   /* 009b829f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b82a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b829fu; recomp_jump(c, 0x9b82a4u); return;
}
__attribute__((noinline)) void fn_009b82a4(X86 *RECOMP_CTX c) {
    {   /* 009b82a4 PUSH 0x9e7c80 */
        uint32_t v_ = 0x9e7c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b82a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b82aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b82a9u; recomp_jump(c, 0x9b82aeu); return;
}
__attribute__((noinline)) void fn_009b82ae(X86 *RECOMP_CTX c) {
    {   /* 009b82ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b82af RET */
}
__attribute__((noinline)) void fn_009b82b0(X86 *RECOMP_CTX c) {
    {   /* 009b82b0 PUSH 0xa0e55c */
        uint32_t v_ = 0xa0e55cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b82b5 PUSH 0xa23a60 */
        uint32_t v_ = 0xa23a60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0ea0u;  /* 009b82ba MOV ECX,0xae0ea0 */
    {   /* 009b82bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b82c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b82bfu; recomp_jump(c, 0x9b82c4u); return;
}
__attribute__((noinline)) void fn_009b82c4(X86 *RECOMP_CTX c) {
    {   /* 009b82c4 PUSH 0x9e7c90 */
        uint32_t v_ = 0x9e7c90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b82c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b82ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b82c9u; recomp_jump(c, 0x9b82ceu); return;
}
__attribute__((noinline)) void fn_009b82ce(X86 *RECOMP_CTX c) {
    {   /* 009b82ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b82cf RET */
}
__attribute__((noinline)) void fn_009b82d0(X86 *RECOMP_CTX c) {
    {   /* 009b82d0 PUSH 0xa11490 */
        uint32_t v_ = 0xa11490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b82d5 PUSH 0xa23a74 */
        uint32_t v_ = 0xa23a74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0ee0u;  /* 009b82da MOV ECX,0xae0ee0 */
    {   /* 009b82df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b82e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b82dfu; recomp_jump(c, 0x9b82e4u); return;
}
__attribute__((noinline)) void fn_009b82e4(X86 *RECOMP_CTX c) {
    {   /* 009b82e4 PUSH 0x9e7ca0 */
        uint32_t v_ = 0x9e7ca0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b82e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b82eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b82e9u; recomp_jump(c, 0x9b82eeu); return;
}
__attribute__((noinline)) void fn_009b82ee(X86 *RECOMP_CTX c) {
    {   /* 009b82ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b82ef RET */
}
__attribute__((noinline)) void fn_009b82f0(X86 *RECOMP_CTX c) {
    {   /* 009b82f0 PUSH 0xa23aa0 */
        uint32_t v_ = 0xa23aa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b82f5 PUSH 0xa23a88 */
        uint32_t v_ = 0xa23a88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0f14u;  /* 009b82fa MOV ECX,0xae0f14 */
    {   /* 009b82ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8304u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b82ffu; recomp_jump(c, 0x9b8304u); return;
}
__attribute__((noinline)) void fn_009b8304(X86 *RECOMP_CTX c) {
    {   /* 009b8304 PUSH 0x9e7cb0 */
        uint32_t v_ = 0x9e7cb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8309 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b830eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8309u; recomp_jump(c, 0x9b830eu); return;
}
__attribute__((noinline)) void fn_009b830e(X86 *RECOMP_CTX c) {
    {   /* 009b830e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b830f RET */
}
__attribute__((noinline)) void fn_009b8310(X86 *RECOMP_CTX c) {
    {   /* 009b8310 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8315u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b8310u; recomp_jump(c, 0x9b8315u); return;
}
__attribute__((noinline)) void fn_009b8315(X86 *RECOMP_CTX c) {
    wr32(0xae0f50u, (uint32_t)(c->r[0]));  /* 009b8315 MOV dword ptr [0xae0f50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b831a RET */
}
__attribute__((noinline)) void fn_009b8320(X86 *RECOMP_CTX c) {
    {   /* 009b8320 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8325u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b8320u; recomp_jump(c, 0x9b8325u); return;
}
__attribute__((noinline)) void fn_009b8325(X86 *RECOMP_CTX c) {
    wr32(0xae0f34u, (uint32_t)(c->r[0]));  /* 009b8325 MOV dword ptr [0xae0f34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b832a RET */
}
__attribute__((noinline)) void fn_009b8330(X86 *RECOMP_CTX c) {
    {   /* 009b8330 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8335u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b8330u; recomp_jump(c, 0x9b8335u); return;
}
__attribute__((noinline)) void fn_009b8335(X86 *RECOMP_CTX c) {
    wr32(0xae0f4cu, (uint32_t)(c->r[0]));  /* 009b8335 MOV dword ptr [0xae0f4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b833a RET */
}
__attribute__((noinline)) void fn_009b8340(X86 *RECOMP_CTX c) {
    {   /* 009b8340 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8345u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b8340u; recomp_jump(c, 0x9b8345u); return;
}
__attribute__((noinline)) void fn_009b8345(X86 *RECOMP_CTX c) {
    wr32(0xae0f74u, (uint32_t)(c->r[0]));  /* 009b8345 MOV dword ptr [0xae0f74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b834a RET */
}
__attribute__((noinline)) void fn_009b8350(X86 *RECOMP_CTX c) {
    {   /* 009b8350 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8355u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b8350u; recomp_jump(c, 0x9b8355u); return;
}
__attribute__((noinline)) void fn_009b8355(X86 *RECOMP_CTX c) {
    wr32(0xae0f58u, (uint32_t)(c->r[0]));  /* 009b8355 MOV dword ptr [0xae0f58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b835a RET */
}
__attribute__((noinline)) void fn_009b8360(X86 *RECOMP_CTX c) {
    {   /* 009b8360 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8365u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b8360u; recomp_jump(c, 0x9b8365u); return;
}
__attribute__((noinline)) void fn_009b8365(X86 *RECOMP_CTX c) {
    wr32(0xae0f30u, (uint32_t)(c->r[0]));  /* 009b8365 MOV dword ptr [0xae0f30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b836a RET */
}
__attribute__((noinline)) void fn_009b8370(X86 *RECOMP_CTX c) {
    {   /* 009b8370 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8375u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b8370u; recomp_jump(c, 0x9b8375u); return;
}
__attribute__((noinline)) void fn_009b8375(X86 *RECOMP_CTX c) {
    wr32(0xae0f80u, (uint32_t)(c->r[0]));  /* 009b8375 MOV dword ptr [0xae0f80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b837a RET */
}
__attribute__((noinline)) void fn_009b8380(X86 *RECOMP_CTX c) {
    {   /* 009b8380 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8385u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b8380u; recomp_jump(c, 0x9b8385u); return;
}
__attribute__((noinline)) void fn_009b8385(X86 *RECOMP_CTX c) {
    wr32(0xae0f3cu, (uint32_t)(c->r[0]));  /* 009b8385 MOV dword ptr [0xae0f3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b838a RET */
}
__attribute__((noinline)) void fn_009b8390(X86 *RECOMP_CTX c) {
    {   /* 009b8390 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8395u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b8390u; recomp_jump(c, 0x9b8395u); return;
}
__attribute__((noinline)) void fn_009b8395(X86 *RECOMP_CTX c) {
    wr32(0xae0f44u, (uint32_t)(c->r[0]));  /* 009b8395 MOV dword ptr [0xae0f44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b839a RET */
}
__attribute__((noinline)) void fn_009b83a0(X86 *RECOMP_CTX c) {
    {   /* 009b83a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b83a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b83a0u; recomp_jump(c, 0x9b83a5u); return;
}
__attribute__((noinline)) void fn_009b83a5(X86 *RECOMP_CTX c) {
    wr32(0xae0f84u, (uint32_t)(c->r[0]));  /* 009b83a5 MOV dword ptr [0xae0f84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b83aa RET */
}
__attribute__((noinline)) void fn_009b83b0(X86 *RECOMP_CTX c) {
    {   /* 009b83b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b83b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b83b0u; recomp_jump(c, 0x9b83b5u); return;
}
__attribute__((noinline)) void fn_009b83b5(X86 *RECOMP_CTX c) {
    wr32(0xae0f6cu, (uint32_t)(c->r[0]));  /* 009b83b5 MOV dword ptr [0xae0f6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b83ba RET */
}
__attribute__((noinline)) void fn_009b83c0(X86 *RECOMP_CTX c) {
    {   /* 009b83c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b83c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b83c0u; recomp_jump(c, 0x9b83c5u); return;
}
__attribute__((noinline)) void fn_009b83c5(X86 *RECOMP_CTX c) {
    wr32(0xae0f40u, (uint32_t)(c->r[0]));  /* 009b83c5 MOV dword ptr [0xae0f40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b83ca RET */
}
__attribute__((noinline)) void fn_009b83d0(X86 *RECOMP_CTX c) {
    {   /* 009b83d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b83d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b83d0u; recomp_jump(c, 0x9b83d5u); return;
}
__attribute__((noinline)) void fn_009b83d5(X86 *RECOMP_CTX c) {
    wr32(0xae0f7cu, (uint32_t)(c->r[0]));  /* 009b83d5 MOV dword ptr [0xae0f7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b83da RET */
}
__attribute__((noinline)) void fn_009b83e0(X86 *RECOMP_CTX c) {
    {   /* 009b83e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b83e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b83e0u; recomp_jump(c, 0x9b83e5u); return;
}
__attribute__((noinline)) void fn_009b83e5(X86 *RECOMP_CTX c) {
    wr32(0xae0f38u, (uint32_t)(c->r[0]));  /* 009b83e5 MOV dword ptr [0xae0f38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b83ea RET */
}
__attribute__((noinline)) void fn_009b83f0(X86 *RECOMP_CTX c) {
    {   /* 009b83f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b83f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b83f0u; recomp_jump(c, 0x9b83f5u); return;
}
__attribute__((noinline)) void fn_009b83f5(X86 *RECOMP_CTX c) {
    wr32(0xae0f54u, (uint32_t)(c->r[0]));  /* 009b83f5 MOV dword ptr [0xae0f54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b83fa RET */
}
__attribute__((noinline)) void fn_009b8400(X86 *RECOMP_CTX c) {
    {   /* 009b8400 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8405u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b8400u; recomp_jump(c, 0x9b8405u); return;
}
__attribute__((noinline)) void fn_009b8405(X86 *RECOMP_CTX c) {
    wr32(0xae0f64u, (uint32_t)(c->r[0]));  /* 009b8405 MOV dword ptr [0xae0f64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b840a RET */
}
__attribute__((noinline)) void fn_009b8410(X86 *RECOMP_CTX c) {
    {   /* 009b8410 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8415u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b8410u; recomp_jump(c, 0x9b8415u); return;
}
__attribute__((noinline)) void fn_009b8415(X86 *RECOMP_CTX c) {
    wr32(0xae0f60u, (uint32_t)(c->r[0]));  /* 009b8415 MOV dword ptr [0xae0f60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b841a RET */
}
__attribute__((noinline)) void fn_009b8420(X86 *RECOMP_CTX c) {
    {   /* 009b8420 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8425u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b8420u; recomp_jump(c, 0x9b8425u); return;
}
__attribute__((noinline)) void fn_009b8425(X86 *RECOMP_CTX c) {
    wr32(0xae0f68u, (uint32_t)(c->r[0]));  /* 009b8425 MOV dword ptr [0xae0f68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b842a RET */
}
__attribute__((noinline)) void fn_009b8430(X86 *RECOMP_CTX c) {
    {   /* 009b8430 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8435u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b8430u; recomp_jump(c, 0x9b8435u); return;
}
__attribute__((noinline)) void fn_009b8435(X86 *RECOMP_CTX c) {
    wr32(0xae0f5cu, (uint32_t)(c->r[0]));  /* 009b8435 MOV dword ptr [0xae0f5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b843a RET */
}
__attribute__((noinline)) void fn_009b8440(X86 *RECOMP_CTX c) {
    {   /* 009b8440 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8445u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b8440u; recomp_jump(c, 0x9b8445u); return;
}
__attribute__((noinline)) void fn_009b8445(X86 *RECOMP_CTX c) {
    wr32(0xae0f48u, (uint32_t)(c->r[0]));  /* 009b8445 MOV dword ptr [0xae0f48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b844a RET */
}
__attribute__((noinline)) void fn_009b8450(X86 *RECOMP_CTX c) {
    {   /* 009b8450 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8455u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b8450u; recomp_jump(c, 0x9b8455u); return;
}
__attribute__((noinline)) void fn_009b8455(X86 *RECOMP_CTX c) {
    wr32(0xae0f70u, (uint32_t)(c->r[0]));  /* 009b8455 MOV dword ptr [0xae0f70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b845a RET */
}
__attribute__((noinline)) void fn_009b8460(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae0f78u;  /* 009b8460 MOV ECX,0xae0f78 */
    c->eip = 0x9b8465u; recomp_jump(c, 0x6f0c20u); return;  /* 009b8465 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b8470(X86 *RECOMP_CTX c) {
    {   /* 009b8470 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8475 PUSH 0xa23f84 */
        uint32_t v_ = 0xa23f84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0fa8u;  /* 009b847a MOV ECX,0xae0fa8 */
    {   /* 009b847f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8484u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b847fu; recomp_jump(c, 0x9b8484u); return;
}
__attribute__((noinline)) void fn_009b8484(X86 *RECOMP_CTX c) {
    {   /* 009b8484 PUSH 0x9e7cc0 */
        uint32_t v_ = 0x9e7cc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8489 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b848eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8489u; recomp_jump(c, 0x9b848eu); return;
}
__attribute__((noinline)) void fn_009b848e(X86 *RECOMP_CTX c) {
    {   /* 009b848e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b848f RET */
}
__attribute__((noinline)) void fn_009b8490(X86 *RECOMP_CTX c) {
    {   /* 009b8490 PUSH 0x469c4000 */
        uint32_t v_ = 0x469c4000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8495 PUSH 0xa23fa0 */
        uint32_t v_ = 0xa23fa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0fa0u;  /* 009b849a MOV ECX,0xae0fa0 */
    {   /* 009b849f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b84a4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b849fu; recomp_jump(c, 0x9b84a4u); return;
}
__attribute__((noinline)) void fn_009b84a4(X86 *RECOMP_CTX c) {
    {   /* 009b84a4 PUSH 0x9e7cd0 */
        uint32_t v_ = 0x9e7cd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b84a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b84aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b84a9u; recomp_jump(c, 0x9b84aeu); return;
}
__attribute__((noinline)) void fn_009b84ae(X86 *RECOMP_CTX c) {
    {   /* 009b84ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b84af RET */
}
__attribute__((noinline)) void fn_009b84b0(X86 *RECOMP_CTX c) {
    {   /* 009b84b0 PUSH 0x459c4000 */
        uint32_t v_ = 0x459c4000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b84b5 PUSH 0xa23fc0 */
        uint32_t v_ = 0xa23fc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1048u;  /* 009b84ba MOV ECX,0xae1048 */
    {   /* 009b84bf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b84c4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b84bfu; recomp_jump(c, 0x9b84c4u); return;
}
__attribute__((noinline)) void fn_009b84c4(X86 *RECOMP_CTX c) {
    {   /* 009b84c4 PUSH 0x9e7ce0 */
        uint32_t v_ = 0x9e7ce0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b84c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b84ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b84c9u; recomp_jump(c, 0x9b84ceu); return;
}
__attribute__((noinline)) void fn_009b84ce(X86 *RECOMP_CTX c) {
    {   /* 009b84ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b84cf RET */
}
__attribute__((noinline)) void fn_009b84d0(X86 *RECOMP_CTX c) {
    {   /* 009b84d0 PUSH 0x45ea6000 */
        uint32_t v_ = 0x45ea6000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b84d5 PUSH 0xa23fd8 */
        uint32_t v_ = 0xa23fd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1038u;  /* 009b84da MOV ECX,0xae1038 */
    {   /* 009b84df CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b84e4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b84dfu; recomp_jump(c, 0x9b84e4u); return;
}
__attribute__((noinline)) void fn_009b84e4(X86 *RECOMP_CTX c) {
    {   /* 009b84e4 PUSH 0x9e7cf0 */
        uint32_t v_ = 0x9e7cf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b84e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b84eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b84e9u; recomp_jump(c, 0x9b84eeu); return;
}
__attribute__((noinline)) void fn_009b84ee(X86 *RECOMP_CTX c) {
    {   /* 009b84ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b84ef RET */
}
__attribute__((noinline)) void fn_009b84f0(X86 *RECOMP_CTX c) {
    {   /* 009b84f0 PUSH 0x469c4000 */
        uint32_t v_ = 0x469c4000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b84f5 PUSH 0xa23ff4 */
        uint32_t v_ = 0xa23ff4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0ff0u;  /* 009b84fa MOV ECX,0xae0ff0 */
    {   /* 009b84ff CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8504u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b84ffu; recomp_jump(c, 0x9b8504u); return;
}
__attribute__((noinline)) void fn_009b8504(X86 *RECOMP_CTX c) {
    {   /* 009b8504 PUSH 0x9e7d00 */
        uint32_t v_ = 0x9e7d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8509 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b850eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8509u; recomp_jump(c, 0x9b850eu); return;
}
__attribute__((noinline)) void fn_009b850e(X86 *RECOMP_CTX c) {
    {   /* 009b850e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b850f RET */
}
__attribute__((noinline)) void fn_009b8510(X86 *RECOMP_CTX c) {
    {   /* 009b8510 PUSH 0x469c4000 */
        uint32_t v_ = 0x469c4000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8515 PUSH 0xa2400c */
        uint32_t v_ = 0xa2400cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0f90u;  /* 009b851a MOV ECX,0xae0f90 */
    {   /* 009b851f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8524u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b851fu; recomp_jump(c, 0x9b8524u); return;
}
__attribute__((noinline)) void fn_009b8524(X86 *RECOMP_CTX c) {
    {   /* 009b8524 PUSH 0x9e7d10 */
        uint32_t v_ = 0x9e7d10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8529 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b852eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8529u; recomp_jump(c, 0x9b852eu); return;
}
__attribute__((noinline)) void fn_009b852e(X86 *RECOMP_CTX c) {
    {   /* 009b852e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b852f RET */
}
__attribute__((noinline)) void fn_009b8530(X86 *RECOMP_CTX c) {
    {   /* 009b8530 PUSH 0x48c80000 */
        uint32_t v_ = 0x48c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8535 PUSH 0xa24024 */
        uint32_t v_ = 0xa24024u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1000u;  /* 009b853a MOV ECX,0xae1000 */
    {   /* 009b853f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8544u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b853fu; recomp_jump(c, 0x9b8544u); return;
}
__attribute__((noinline)) void fn_009b8544(X86 *RECOMP_CTX c) {
    {   /* 009b8544 PUSH 0x9e7d20 */
        uint32_t v_ = 0x9e7d20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8549 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b854eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8549u; recomp_jump(c, 0x9b854eu); return;
}
__attribute__((noinline)) void fn_009b854e(X86 *RECOMP_CTX c) {
    {   /* 009b854e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b854f RET */
}
__attribute__((noinline)) void fn_009b8550(X86 *RECOMP_CTX c) {
    {   /* 009b8550 PUSH 0x47200000 */
        uint32_t v_ = 0x47200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8555 PUSH 0xa24040 */
        uint32_t v_ = 0xa24040u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0fc8u;  /* 009b855a MOV ECX,0xae0fc8 */
    {   /* 009b855f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8564u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b855fu; recomp_jump(c, 0x9b8564u); return;
}
__attribute__((noinline)) void fn_009b8564(X86 *RECOMP_CTX c) {
    {   /* 009b8564 PUSH 0x9e7d30 */
        uint32_t v_ = 0x9e7d30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8569 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b856eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8569u; recomp_jump(c, 0x9b856eu); return;
}
__attribute__((noinline)) void fn_009b856e(X86 *RECOMP_CTX c) {
    {   /* 009b856e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b856f RET */
}
__attribute__((noinline)) void fn_009b8570(X86 *RECOMP_CTX c) {
    {   /* 009b8570 PUSH 0x47200000 */
        uint32_t v_ = 0x47200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8575 PUSH 0xa2405c */
        uint32_t v_ = 0xa2405cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1028u;  /* 009b857a MOV ECX,0xae1028 */
    {   /* 009b857f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8584u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b857fu; recomp_jump(c, 0x9b8584u); return;
}
__attribute__((noinline)) void fn_009b8584(X86 *RECOMP_CTX c) {
    {   /* 009b8584 PUSH 0x9e7d40 */
        uint32_t v_ = 0x9e7d40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8589 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b858eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8589u; recomp_jump(c, 0x9b858eu); return;
}
__attribute__((noinline)) void fn_009b858e(X86 *RECOMP_CTX c) {
    {   /* 009b858e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b858f RET */
}
__attribute__((noinline)) void fn_009b8590(X86 *RECOMP_CTX c) {
    {   /* 009b8590 PUSH 0x44000000 */
        uint32_t v_ = 0x44000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8595 PUSH 0xa24078 */
        uint32_t v_ = 0xa24078u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0f98u;  /* 009b859a MOV ECX,0xae0f98 */
    {   /* 009b859f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b85a4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b859fu; recomp_jump(c, 0x9b85a4u); return;
}
__attribute__((noinline)) void fn_009b85a4(X86 *RECOMP_CTX c) {
    {   /* 009b85a4 PUSH 0x9e7d50 */
        uint32_t v_ = 0x9e7d50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b85a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b85aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b85a9u; recomp_jump(c, 0x9b85aeu); return;
}
__attribute__((noinline)) void fn_009b85ae(X86 *RECOMP_CTX c) {
    {   /* 009b85ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b85af RET */
}
__attribute__((noinline)) void fn_009b85b0(X86 *RECOMP_CTX c) {
    {   /* 009b85b0 PUSH 0x3e4ccccd */
        uint32_t v_ = 0x3e4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b85b5 PUSH 0xa24098 */
        uint32_t v_ = 0xa24098u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0fd0u;  /* 009b85ba MOV ECX,0xae0fd0 */
    {   /* 009b85bf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b85c4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b85bfu; recomp_jump(c, 0x9b85c4u); return;
}
__attribute__((noinline)) void fn_009b85c4(X86 *RECOMP_CTX c) {
    {   /* 009b85c4 PUSH 0x9e7d60 */
        uint32_t v_ = 0x9e7d60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b85c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b85ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b85c9u; recomp_jump(c, 0x9b85ceu); return;
}
__attribute__((noinline)) void fn_009b85ce(X86 *RECOMP_CTX c) {
    {   /* 009b85ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b85cf RET */
}
__attribute__((noinline)) void fn_009b85d0(X86 *RECOMP_CTX c) {
    {   /* 009b85d0 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b85d5 PUSH 0xa240ac */
        uint32_t v_ = 0xa240acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1018u;  /* 009b85da MOV ECX,0xae1018 */
    {   /* 009b85df CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b85e4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b85dfu; recomp_jump(c, 0x9b85e4u); return;
}
__attribute__((noinline)) void fn_009b85e4(X86 *RECOMP_CTX c) {
    {   /* 009b85e4 PUSH 0x9e7d70 */
        uint32_t v_ = 0x9e7d70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b85e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b85eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b85e9u; recomp_jump(c, 0x9b85eeu); return;
}
__attribute__((noinline)) void fn_009b85ee(X86 *RECOMP_CTX c) {
    {   /* 009b85ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b85ef RET */
}
__attribute__((noinline)) void fn_009b85f0(X86 *RECOMP_CTX c) {
    {   /* 009b85f0 PUSH 0x43fa0000 */
        uint32_t v_ = 0x43fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b85f5 PUSH 0xa240c4 */
        uint32_t v_ = 0xa240c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0fd8u;  /* 009b85fa MOV ECX,0xae0fd8 */
    {   /* 009b85ff CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8604u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b85ffu; recomp_jump(c, 0x9b8604u); return;
}
__attribute__((noinline)) void fn_009b8604(X86 *RECOMP_CTX c) {
    {   /* 009b8604 PUSH 0x9e7d80 */
        uint32_t v_ = 0x9e7d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8609 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b860eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8609u; recomp_jump(c, 0x9b860eu); return;
}
__attribute__((noinline)) void fn_009b860e(X86 *RECOMP_CTX c) {
    {   /* 009b860e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b860f RET */
}
__attribute__((noinline)) void fn_009b8610(X86 *RECOMP_CTX c) {
    {   /* 009b8610 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8615 PUSH 0xa240dc */
        uint32_t v_ = 0xa240dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1010u;  /* 009b861a MOV ECX,0xae1010 */
    {   /* 009b861f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8624u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b861fu; recomp_jump(c, 0x9b8624u); return;
}
__attribute__((noinline)) void fn_009b8624(X86 *RECOMP_CTX c) {
    {   /* 009b8624 PUSH 0x9e7d90 */
        uint32_t v_ = 0x9e7d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8629 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b862eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8629u; recomp_jump(c, 0x9b862eu); return;
}
__attribute__((noinline)) void fn_009b862e(X86 *RECOMP_CTX c) {
    {   /* 009b862e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b862f RET */
}
__attribute__((noinline)) void fn_009b8630(X86 *RECOMP_CTX c) {
    {   /* 009b8630 PUSH 0x43000000 */
        uint32_t v_ = 0x43000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8635 PUSH 0xa24100 */
        uint32_t v_ = 0xa24100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1008u;  /* 009b863a MOV ECX,0xae1008 */
    {   /* 009b863f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8644u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b863fu; recomp_jump(c, 0x9b8644u); return;
}
__attribute__((noinline)) void fn_009b8644(X86 *RECOMP_CTX c) {
    {   /* 009b8644 PUSH 0x9e7da0 */
        uint32_t v_ = 0x9e7da0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8649 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b864eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8649u; recomp_jump(c, 0x9b864eu); return;
}
__attribute__((noinline)) void fn_009b864e(X86 *RECOMP_CTX c) {
    {   /* 009b864e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b864f RET */
}
__attribute__((noinline)) void fn_009b8650(X86 *RECOMP_CTX c) {
    {   /* 009b8650 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8655 PUSH 0xa24120 */
        uint32_t v_ = 0xa24120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1030u;  /* 009b865a MOV ECX,0xae1030 */
    {   /* 009b865f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8664u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b865fu; recomp_jump(c, 0x9b8664u); return;
}
__attribute__((noinline)) void fn_009b8664(X86 *RECOMP_CTX c) {
    {   /* 009b8664 PUSH 0x9e7db0 */
        uint32_t v_ = 0x9e7db0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8669 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b866eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8669u; recomp_jump(c, 0x9b866eu); return;
}
__attribute__((noinline)) void fn_009b866e(X86 *RECOMP_CTX c) {
    {   /* 009b866e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b866f RET */
}
__attribute__((noinline)) void fn_009b8670(X86 *RECOMP_CTX c) {
    {   /* 009b8670 PUSH 0x42480000 */
        uint32_t v_ = 0x42480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8675 PUSH 0xa24140 */
        uint32_t v_ = 0xa24140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1020u;  /* 009b867a MOV ECX,0xae1020 */
    {   /* 009b867f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8684u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b867fu; recomp_jump(c, 0x9b8684u); return;
}
__attribute__((noinline)) void fn_009b8684(X86 *RECOMP_CTX c) {
    {   /* 009b8684 PUSH 0x9e7dc0 */
        uint32_t v_ = 0x9e7dc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8689 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b868eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8689u; recomp_jump(c, 0x9b868eu); return;
}
__attribute__((noinline)) void fn_009b868e(X86 *RECOMP_CTX c) {
    {   /* 009b868e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b868f RET */
}
__attribute__((noinline)) void fn_009b8690(X86 *RECOMP_CTX c) {
    {   /* 009b8690 PUSH 0x42480000 */
        uint32_t v_ = 0x42480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8695 PUSH 0xa24160 */
        uint32_t v_ = 0xa24160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0ff8u;  /* 009b869a MOV ECX,0xae0ff8 */
    {   /* 009b869f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b86a4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b869fu; recomp_jump(c, 0x9b86a4u); return;
}
__attribute__((noinline)) void fn_009b86a4(X86 *RECOMP_CTX c) {
    {   /* 009b86a4 PUSH 0x9e7dd0 */
        uint32_t v_ = 0x9e7dd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b86a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b86aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b86a9u; recomp_jump(c, 0x9b86aeu); return;
}
__attribute__((noinline)) void fn_009b86ae(X86 *RECOMP_CTX c) {
    {   /* 009b86ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b86af RET */
}
__attribute__((noinline)) void fn_009b86b0(X86 *RECOMP_CTX c) {
    {   /* 009b86b0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b86b5 PUSH 0xa24180 */
        uint32_t v_ = 0xa24180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0fb0u;  /* 009b86ba MOV ECX,0xae0fb0 */
    {   /* 009b86bf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b86c4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b86bfu; recomp_jump(c, 0x9b86c4u); return;
}
__attribute__((noinline)) void fn_009b86c4(X86 *RECOMP_CTX c) {
    {   /* 009b86c4 PUSH 0x9e7de0 */
        uint32_t v_ = 0x9e7de0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b86c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b86ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b86c9u; recomp_jump(c, 0x9b86ceu); return;
}
__attribute__((noinline)) void fn_009b86ce(X86 *RECOMP_CTX c) {
    {   /* 009b86ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b86cf RET */
}
__attribute__((noinline)) void fn_009b86d0(X86 *RECOMP_CTX c) {
    {   /* 009b86d0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b86d5 PUSH 0xa241a8 */
        uint32_t v_ = 0xa241a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1040u;  /* 009b86da MOV ECX,0xae1040 */
    {   /* 009b86df CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b86e4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b86dfu; recomp_jump(c, 0x9b86e4u); return;
}
__attribute__((noinline)) void fn_009b86e4(X86 *RECOMP_CTX c) {
    {   /* 009b86e4 PUSH 0x9e7df0 */
        uint32_t v_ = 0x9e7df0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b86e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b86eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b86e9u; recomp_jump(c, 0x9b86eeu); return;
}
__attribute__((noinline)) void fn_009b86ee(X86 *RECOMP_CTX c) {
    {   /* 009b86ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b86ef RET */
}
__attribute__((noinline)) void fn_009b86f0(X86 *RECOMP_CTX c) {
    {   /* 009b86f0 PUSH 0x41f00000 */
        uint32_t v_ = 0x41f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b86f5 PUSH 0xa241c4 */
        uint32_t v_ = 0xa241c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0fc0u;  /* 009b86fa MOV ECX,0xae0fc0 */
    {   /* 009b86ff CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8704u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b86ffu; recomp_jump(c, 0x9b8704u); return;
}
__attribute__((noinline)) void fn_009b8704(X86 *RECOMP_CTX c) {
    {   /* 009b8704 PUSH 0x9e7e00 */
        uint32_t v_ = 0x9e7e00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8709 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b870eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8709u; recomp_jump(c, 0x9b870eu); return;
}
__attribute__((noinline)) void fn_009b870e(X86 *RECOMP_CTX c) {
    {   /* 009b870e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b870f RET */
}
__attribute__((noinline)) void fn_009b8710(X86 *RECOMP_CTX c) {
    {   /* 009b8710 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8715 PUSH 0xa241e4 */
        uint32_t v_ = 0xa241e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1050u;  /* 009b871a MOV ECX,0xae1050 */
    {   /* 009b871f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8724u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b871fu; recomp_jump(c, 0x9b8724u); return;
}
__attribute__((noinline)) void fn_009b8724(X86 *RECOMP_CTX c) {
    {   /* 009b8724 PUSH 0x9e7e10 */
        uint32_t v_ = 0x9e7e10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8729 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b872eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8729u; recomp_jump(c, 0x9b872eu); return;
}
__attribute__((noinline)) void fn_009b872e(X86 *RECOMP_CTX c) {
    {   /* 009b872e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b872f RET */
}
__attribute__((noinline)) void fn_009b8730(X86 *RECOMP_CTX c) {
    {   /* 009b8730 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8735 PUSH 0xa24200 */
        uint32_t v_ = 0xa24200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0fe0u;  /* 009b873a MOV ECX,0xae0fe0 */
    {   /* 009b873f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8744u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b873fu; recomp_jump(c, 0x9b8744u); return;
}
__attribute__((noinline)) void fn_009b8744(X86 *RECOMP_CTX c) {
    {   /* 009b8744 PUSH 0x9e7e20 */
        uint32_t v_ = 0x9e7e20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8749 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b874eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8749u; recomp_jump(c, 0x9b874eu); return;
}
__attribute__((noinline)) void fn_009b874e(X86 *RECOMP_CTX c) {
    {   /* 009b874e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b874f RET */
}
__attribute__((noinline)) void fn_009b8750(X86 *RECOMP_CTX c) {
    {   /* 009b8750 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8755 PUSH 0xa24228 */
        uint32_t v_ = 0xa24228u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0f88u;  /* 009b875a MOV ECX,0xae0f88 */
    {   /* 009b875f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8764u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b875fu; recomp_jump(c, 0x9b8764u); return;
}
__attribute__((noinline)) void fn_009b8764(X86 *RECOMP_CTX c) {
    {   /* 009b8764 PUSH 0x9e7e30 */
        uint32_t v_ = 0x9e7e30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8769 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b876eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8769u; recomp_jump(c, 0x9b876eu); return;
}
__attribute__((noinline)) void fn_009b876e(X86 *RECOMP_CTX c) {
    {   /* 009b876e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b876f RET */
}
__attribute__((noinline)) void fn_009b8770(X86 *RECOMP_CTX c) {
    {   /* 009b8770 PUSH 0x43340000 */
        uint32_t v_ = 0x43340000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8775 PUSH 0xa24240 */
        uint32_t v_ = 0xa24240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0fb8u;  /* 009b877a MOV ECX,0xae0fb8 */
    {   /* 009b877f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8784u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b877fu; recomp_jump(c, 0x9b8784u); return;
}
__attribute__((noinline)) void fn_009b8784(X86 *RECOMP_CTX c) {
    {   /* 009b8784 PUSH 0x9e7e40 */
        uint32_t v_ = 0x9e7e40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8789 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b878eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8789u; recomp_jump(c, 0x9b878eu); return;
}
__attribute__((noinline)) void fn_009b878e(X86 *RECOMP_CTX c) {
    {   /* 009b878e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b878f RET */
}
__attribute__((noinline)) void fn_009b8790(X86 *RECOMP_CTX c) {
    {   /* 009b8790 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8795 PUSH 0xa24258 */
        uint32_t v_ = 0xa24258u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0fe8u;  /* 009b879a MOV ECX,0xae0fe8 */
    {   /* 009b879f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b87a4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9b879fu; recomp_jump(c, 0x9b87a4u); return;
}
__attribute__((noinline)) void fn_009b87a4(X86 *RECOMP_CTX c) {
    {   /* 009b87a4 PUSH 0x9e7e50 */
        uint32_t v_ = 0x9e7e50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b87a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b87aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b87a9u; recomp_jump(c, 0x9b87aeu); return;
}
__attribute__((noinline)) void fn_009b87ae(X86 *RECOMP_CTX c) {
    {   /* 009b87ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b87af RET */
}
__attribute__((noinline)) void fn_009b87b0(X86 *RECOMP_CTX c) {
    {   /* 009b87b0 PUSH 0xa24280 */
        uint32_t v_ = 0xa24280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b87b5 PUSH 0xa2426c */
        uint32_t v_ = 0xa2426cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1070u;  /* 009b87ba MOV ECX,0xae1070 */
    {   /* 009b87bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b87c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b87bfu; recomp_jump(c, 0x9b87c4u); return;
}
__attribute__((noinline)) void fn_009b87c4(X86 *RECOMP_CTX c) {
    {   /* 009b87c4 PUSH 0x9e7e60 */
        uint32_t v_ = 0x9e7e60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b87c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b87ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b87c9u; recomp_jump(c, 0x9b87ceu); return;
}
__attribute__((noinline)) void fn_009b87ce(X86 *RECOMP_CTX c) {
    {   /* 009b87ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b87cf RET */
}
__attribute__((noinline)) void fn_009b87d0(X86 *RECOMP_CTX c) {
    {   /* 009b87d0 PUSH 0xa242a0 */
        uint32_t v_ = 0xa242a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b87d5 PUSH 0xa24288 */
        uint32_t v_ = 0xa24288u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1068u;  /* 009b87da MOV ECX,0xae1068 */
    {   /* 009b87df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b87e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b87dfu; recomp_jump(c, 0x9b87e4u); return;
}
__attribute__((noinline)) void fn_009b87e4(X86 *RECOMP_CTX c) {
    {   /* 009b87e4 PUSH 0x9e7e70 */
        uint32_t v_ = 0x9e7e70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b87e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b87eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b87e9u; recomp_jump(c, 0x9b87eeu); return;
}
__attribute__((noinline)) void fn_009b87ee(X86 *RECOMP_CTX c) {
    {   /* 009b87ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b87ef RET */
}
__attribute__((noinline)) void fn_009b87f0(X86 *RECOMP_CTX c) {
    {   /* 009b87f0 PUSH 0xa242c4 */
        uint32_t v_ = 0xa242c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b87f5 PUSH 0xa242ac */
        uint32_t v_ = 0xa242acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1080u;  /* 009b87fa MOV ECX,0xae1080 */
    {   /* 009b87ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8804u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b87ffu; recomp_jump(c, 0x9b8804u); return;
}
__attribute__((noinline)) void fn_009b8804(X86 *RECOMP_CTX c) {
    {   /* 009b8804 PUSH 0x9e7e80 */
        uint32_t v_ = 0x9e7e80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8809 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b880eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8809u; recomp_jump(c, 0x9b880eu); return;
}
__attribute__((noinline)) void fn_009b880e(X86 *RECOMP_CTX c) {
    {   /* 009b880e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b880f RET */
}
__attribute__((noinline)) void fn_009b8810(X86 *RECOMP_CTX c) {
    {   /* 009b8810 PUSH 0xa242e4 */
        uint32_t v_ = 0xa242e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8815 PUSH 0xa242d0 */
        uint32_t v_ = 0xa242d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1060u;  /* 009b881a MOV ECX,0xae1060 */
    {   /* 009b881f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8824u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b881fu; recomp_jump(c, 0x9b8824u); return;
}
__attribute__((noinline)) void fn_009b8824(X86 *RECOMP_CTX c) {
    {   /* 009b8824 PUSH 0x9e7e90 */
        uint32_t v_ = 0x9e7e90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8829 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b882eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8829u; recomp_jump(c, 0x9b882eu); return;
}
__attribute__((noinline)) void fn_009b882e(X86 *RECOMP_CTX c) {
    {   /* 009b882e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b882f RET */
}
__attribute__((noinline)) void fn_009b8830(X86 *RECOMP_CTX c) {
    {   /* 009b8830 PUSH 0xa24300 */
        uint32_t v_ = 0xa24300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8835 PUSH 0xa242ec */
        uint32_t v_ = 0xa242ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1088u;  /* 009b883a MOV ECX,0xae1088 */
    {   /* 009b883f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8844u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9b883fu; recomp_jump(c, 0x9b8844u); return;
}
__attribute__((noinline)) void fn_009b8844(X86 *RECOMP_CTX c) {
    {   /* 009b8844 PUSH 0x9e7ea0 */
        uint32_t v_ = 0x9e7ea0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8849 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b884eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8849u; recomp_jump(c, 0x9b884eu); return;
}
__attribute__((noinline)) void fn_009b884e(X86 *RECOMP_CTX c) {
    {   /* 009b884e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b884f RET */
}
__attribute__((noinline)) void fn_009b8850(X86 *RECOMP_CTX c) {
    {   /* 009b8850 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8852 PUSH 0xa24308 */
        uint32_t v_ = 0xa24308u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1058u;  /* 009b8857 MOV ECX,0xae1058 */
    {   /* 009b885c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8861u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9b885cu; recomp_jump(c, 0x9b8861u); return;
}
__attribute__((noinline)) void fn_009b8861(X86 *RECOMP_CTX c) {
    {   /* 009b8861 PUSH 0x9e7eb0 */
        uint32_t v_ = 0x9e7eb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8866 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b886bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8866u; recomp_jump(c, 0x9b886bu); return;
}
__attribute__((noinline)) void fn_009b886b(X86 *RECOMP_CTX c) {
    {   /* 009b886b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b886c RET */
}
__attribute__((noinline)) void fn_009b8870(X86 *RECOMP_CTX c) {
    {   /* 009b8870 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8872 PUSH 0xa2431c */
        uint32_t v_ = 0xa2431cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1098u;  /* 009b8877 MOV ECX,0xae1098 */
    {   /* 009b887c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8881u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9b887cu; recomp_jump(c, 0x9b8881u); return;
}
__attribute__((noinline)) void fn_009b8881(X86 *RECOMP_CTX c) {
    {   /* 009b8881 PUSH 0x9e7ec0 */
        uint32_t v_ = 0x9e7ec0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8886 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b888bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8886u; recomp_jump(c, 0x9b888bu); return;
}
__attribute__((noinline)) void fn_009b888b(X86 *RECOMP_CTX c) {
    {   /* 009b888b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b888c RET */
}
__attribute__((noinline)) void fn_009b8890(X86 *RECOMP_CTX c) {
    {   /* 009b8890 PUSH 0x4b */
        uint32_t v_ = 0x4bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8892 PUSH 0xa24330 */
        uint32_t v_ = 0xa24330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1078u;  /* 009b8897 MOV ECX,0xae1078 */
    {   /* 009b889c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b88a1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9b889cu; recomp_jump(c, 0x9b88a1u); return;
}
__attribute__((noinline)) void fn_009b88a1(X86 *RECOMP_CTX c) {
    {   /* 009b88a1 PUSH 0x9e7ed0 */
        uint32_t v_ = 0x9e7ed0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b88a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b88abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b88a6u; recomp_jump(c, 0x9b88abu); return;
}
__attribute__((noinline)) void fn_009b88ab(X86 *RECOMP_CTX c) {
    {   /* 009b88ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b88ac RET */
}
__attribute__((noinline)) void fn_009b88b0(X86 *RECOMP_CTX c) {
    {   /* 009b88b0 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b88b2 PUSH 0xa24340 */
        uint32_t v_ = 0xa24340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1090u;  /* 009b88b7 MOV ECX,0xae1090 */
    {   /* 009b88bc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b88c1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9b88bcu; recomp_jump(c, 0x9b88c1u); return;
}
__attribute__((noinline)) void fn_009b88c1(X86 *RECOMP_CTX c) {
    {   /* 009b88c1 PUSH 0x9e7ee0 */
        uint32_t v_ = 0x9e7ee0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b88c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b88cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b88c6u; recomp_jump(c, 0x9b88cbu); return;
}
__attribute__((noinline)) void fn_009b88cb(X86 *RECOMP_CTX c) {
    {   /* 009b88cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b88cc RET */
}
__attribute__((noinline)) void fn_009b88d0(X86 *RECOMP_CTX c) {
    {   /* 009b88d0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b88d5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b88d0u; recomp_jump(c, 0x9b88d5u); return;
}
__attribute__((noinline)) void fn_009b88d5(X86 *RECOMP_CTX c) {
    wr32(0xae10c0u, (uint32_t)(c->r[0]));  /* 009b88d5 MOV dword ptr [0xae10c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b88da RET */
}
__attribute__((noinline)) void fn_009b88e0(X86 *RECOMP_CTX c) {
    {   /* 009b88e0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b88e5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b88e0u; recomp_jump(c, 0x9b88e5u); return;
}
__attribute__((noinline)) void fn_009b88e5(X86 *RECOMP_CTX c) {
    wr32(0xae10a4u, (uint32_t)(c->r[0]));  /* 009b88e5 MOV dword ptr [0xae10a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b88ea RET */
}
__attribute__((noinline)) void fn_009b88f0(X86 *RECOMP_CTX c) {
    {   /* 009b88f0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b88f5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b88f0u; recomp_jump(c, 0x9b88f5u); return;
}
__attribute__((noinline)) void fn_009b88f5(X86 *RECOMP_CTX c) {
    wr32(0xae10bcu, (uint32_t)(c->r[0]));  /* 009b88f5 MOV dword ptr [0xae10bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b88fa RET */
}
__attribute__((noinline)) void fn_009b8900(X86 *RECOMP_CTX c) {
    {   /* 009b8900 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8905u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b8900u; recomp_jump(c, 0x9b8905u); return;
}
__attribute__((noinline)) void fn_009b8905(X86 *RECOMP_CTX c) {
    wr32(0xae10e4u, (uint32_t)(c->r[0]));  /* 009b8905 MOV dword ptr [0xae10e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b890a RET */
}
__attribute__((noinline)) void fn_009b8910(X86 *RECOMP_CTX c) {
    {   /* 009b8910 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8915u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b8910u; recomp_jump(c, 0x9b8915u); return;
}
__attribute__((noinline)) void fn_009b8915(X86 *RECOMP_CTX c) {
    wr32(0xae10c8u, (uint32_t)(c->r[0]));  /* 009b8915 MOV dword ptr [0xae10c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b891a RET */
}
__attribute__((noinline)) void fn_009b8920(X86 *RECOMP_CTX c) {
    {   /* 009b8920 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8925u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b8920u; recomp_jump(c, 0x9b8925u); return;
}
__attribute__((noinline)) void fn_009b8925(X86 *RECOMP_CTX c) {
    wr32(0xae10a0u, (uint32_t)(c->r[0]));  /* 009b8925 MOV dword ptr [0xae10a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b892a RET */
}
__attribute__((noinline)) void fn_009b8930(X86 *RECOMP_CTX c) {
    {   /* 009b8930 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8935u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b8930u; recomp_jump(c, 0x9b8935u); return;
}
__attribute__((noinline)) void fn_009b8935(X86 *RECOMP_CTX c) {
    wr32(0xae10f0u, (uint32_t)(c->r[0]));  /* 009b8935 MOV dword ptr [0xae10f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b893a RET */
}
__attribute__((noinline)) void fn_009b8940(X86 *RECOMP_CTX c) {
    {   /* 009b8940 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8945u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b8940u; recomp_jump(c, 0x9b8945u); return;
}
__attribute__((noinline)) void fn_009b8945(X86 *RECOMP_CTX c) {
    wr32(0xae10acu, (uint32_t)(c->r[0]));  /* 009b8945 MOV dword ptr [0xae10ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b894a RET */
}
__attribute__((noinline)) void fn_009b8950(X86 *RECOMP_CTX c) {
    {   /* 009b8950 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8955u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b8950u; recomp_jump(c, 0x9b8955u); return;
}
__attribute__((noinline)) void fn_009b8955(X86 *RECOMP_CTX c) {
    wr32(0xae10b4u, (uint32_t)(c->r[0]));  /* 009b8955 MOV dword ptr [0xae10b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b895a RET */
}
__attribute__((noinline)) void fn_009b8960(X86 *RECOMP_CTX c) {
    {   /* 009b8960 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8965u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b8960u; recomp_jump(c, 0x9b8965u); return;
}
__attribute__((noinline)) void fn_009b8965(X86 *RECOMP_CTX c) {
    wr32(0xae10f4u, (uint32_t)(c->r[0]));  /* 009b8965 MOV dword ptr [0xae10f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b896a RET */
}
__attribute__((noinline)) void fn_009b8970(X86 *RECOMP_CTX c) {
    {   /* 009b8970 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8975u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b8970u; recomp_jump(c, 0x9b8975u); return;
}
__attribute__((noinline)) void fn_009b8975(X86 *RECOMP_CTX c) {
    wr32(0xae10dcu, (uint32_t)(c->r[0]));  /* 009b8975 MOV dword ptr [0xae10dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b897a RET */
}
__attribute__((noinline)) void fn_009b8980(X86 *RECOMP_CTX c) {
    {   /* 009b8980 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8985u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b8980u; recomp_jump(c, 0x9b8985u); return;
}
__attribute__((noinline)) void fn_009b8985(X86 *RECOMP_CTX c) {
    wr32(0xae10b0u, (uint32_t)(c->r[0]));  /* 009b8985 MOV dword ptr [0xae10b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b898a RET */
}
__attribute__((noinline)) void fn_009b8990(X86 *RECOMP_CTX c) {
    {   /* 009b8990 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8995u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b8990u; recomp_jump(c, 0x9b8995u); return;
}
__attribute__((noinline)) void fn_009b8995(X86 *RECOMP_CTX c) {
    wr32(0xae10ecu, (uint32_t)(c->r[0]));  /* 009b8995 MOV dword ptr [0xae10ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b899a RET */
}
__attribute__((noinline)) void fn_009b89a0(X86 *RECOMP_CTX c) {
    {   /* 009b89a0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b89a5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b89a0u; recomp_jump(c, 0x9b89a5u); return;
}
__attribute__((noinline)) void fn_009b89a5(X86 *RECOMP_CTX c) {
    wr32(0xae10a8u, (uint32_t)(c->r[0]));  /* 009b89a5 MOV dword ptr [0xae10a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b89aa RET */
}
__attribute__((noinline)) void fn_009b89b0(X86 *RECOMP_CTX c) {
    {   /* 009b89b0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b89b5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b89b0u; recomp_jump(c, 0x9b89b5u); return;
}
__attribute__((noinline)) void fn_009b89b5(X86 *RECOMP_CTX c) {
    wr32(0xae10c4u, (uint32_t)(c->r[0]));  /* 009b89b5 MOV dword ptr [0xae10c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b89ba RET */
}
__attribute__((noinline)) void fn_009b89c0(X86 *RECOMP_CTX c) {
    {   /* 009b89c0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b89c5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b89c0u; recomp_jump(c, 0x9b89c5u); return;
}
__attribute__((noinline)) void fn_009b89c5(X86 *RECOMP_CTX c) {
    wr32(0xae10d4u, (uint32_t)(c->r[0]));  /* 009b89c5 MOV dword ptr [0xae10d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b89ca RET */
}
__attribute__((noinline)) void fn_009b89d0(X86 *RECOMP_CTX c) {
    {   /* 009b89d0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b89d5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b89d0u; recomp_jump(c, 0x9b89d5u); return;
}
__attribute__((noinline)) void fn_009b89d5(X86 *RECOMP_CTX c) {
    wr32(0xae10d0u, (uint32_t)(c->r[0]));  /* 009b89d5 MOV dword ptr [0xae10d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b89da RET */
}
__attribute__((noinline)) void fn_009b89e0(X86 *RECOMP_CTX c) {
    {   /* 009b89e0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b89e5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b89e0u; recomp_jump(c, 0x9b89e5u); return;
}
__attribute__((noinline)) void fn_009b89e5(X86 *RECOMP_CTX c) {
    wr32(0xae10d8u, (uint32_t)(c->r[0]));  /* 009b89e5 MOV dword ptr [0xae10d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b89ea RET */
}
__attribute__((noinline)) void fn_009b89f0(X86 *RECOMP_CTX c) {
    {   /* 009b89f0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b89f5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b89f0u; recomp_jump(c, 0x9b89f5u); return;
}
__attribute__((noinline)) void fn_009b89f5(X86 *RECOMP_CTX c) {
    wr32(0xae10ccu, (uint32_t)(c->r[0]));  /* 009b89f5 MOV dword ptr [0xae10cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b89fa RET */
}
__attribute__((noinline)) void fn_009b8a00(X86 *RECOMP_CTX c) {
    {   /* 009b8a00 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8a05u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b8a00u; recomp_jump(c, 0x9b8a05u); return;
}
__attribute__((noinline)) void fn_009b8a05(X86 *RECOMP_CTX c) {
    wr32(0xae10b8u, (uint32_t)(c->r[0]));  /* 009b8a05 MOV dword ptr [0xae10b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8a0a RET */
}
__attribute__((noinline)) void fn_009b8a10(X86 *RECOMP_CTX c) {
    {   /* 009b8a10 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8a15u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b8a10u; recomp_jump(c, 0x9b8a15u); return;
}
__attribute__((noinline)) void fn_009b8a15(X86 *RECOMP_CTX c) {
    wr32(0xae10e0u, (uint32_t)(c->r[0]));  /* 009b8a15 MOV dword ptr [0xae10e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8a1a RET */
}
__attribute__((noinline)) void fn_009b8a20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae10e8u;  /* 009b8a20 MOV ECX,0xae10e8 */
    c->eip = 0x9b8a25u; recomp_jump(c, 0x6f0c20u); return;  /* 009b8a25 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b8a30(X86 *RECOMP_CTX c) {
    {   /* 009b8a30 PUSH 0xb49cdc */
        uint32_t v_ = 0xb49cdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8a35 PUSH 0xa2463c */
        uint32_t v_ = 0xa2463cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1200u;  /* 009b8a3a MOV ECX,0xae1200 */
    {   /* 009b8a3f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8a44u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9b8a3fu; recomp_jump(c, 0x9b8a44u); return;
}
__attribute__((noinline)) void fn_009b8a44(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8a44 RET */
}
__attribute__((noinline)) void fn_009b8a50(X86 *RECOMP_CTX c) {
    {   /* 009b8a50 PUSH 0xae1180 */
        uint32_t v_ = 0xae1180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8a55 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9b8a5bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9b8a55u; recomp_jump(c, 0x9b8a5bu); return;
}
__attribute__((noinline)) void fn_009b8a5b(X86 *RECOMP_CTX c) {
    {   /* 009b8a5b PUSH 0x9e7ef0 */
        uint32_t v_ = 0x9e7ef0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8a60 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8a65u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8a60u; recomp_jump(c, 0x9b8a65u); return;
}
__attribute__((noinline)) void fn_009b8a65(X86 *RECOMP_CTX c) {
    {   /* 009b8a65 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8a66 RET */
}
__attribute__((noinline)) void fn_009b8a70(X86 *RECOMP_CTX c) {
    {   /* 009b8a70 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1100u;  /* 009b8a72 MOV ECX,0xae1100 */
    {   /* 009b8a77 CALL 0x55f530 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8a7cu);
        recomp_call(c, 0x55f530u);
    }
    c->eip = 0x9b8a77u; recomp_jump(c, 0x9b8a7cu); return;
}
__attribute__((noinline)) void fn_009b8a7c(X86 *RECOMP_CTX c) {
    {   /* 009b8a7c PUSH 0x9e7f00 */
        uint32_t v_ = 0x9e7f00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8a81 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8a86u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8a81u; recomp_jump(c, 0x9b8a86u); return;
}
__attribute__((noinline)) void fn_009b8a86(X86 *RECOMP_CTX c) {
    {   /* 009b8a86 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8a87 RET */
}
__attribute__((noinline)) void fn_009b8a90(X86 *RECOMP_CTX c) {
    {   /* 009b8a90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8a92 PUSH 0xa246c4 */
        uint32_t v_ = 0xa246c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1208u;  /* 009b8a97 MOV ECX,0xae1208 */
    {   /* 009b8a9c CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8aa1u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9b8a9cu; recomp_jump(c, 0x9b8aa1u); return;
}
__attribute__((noinline)) void fn_009b8aa1(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8aa1 RET */
}
__attribute__((noinline)) void fn_009b8ab0(X86 *RECOMP_CTX c) {
    {   /* 009b8ab0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8ab5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b8ab0u; recomp_jump(c, 0x9b8ab5u); return;
}
__attribute__((noinline)) void fn_009b8ab5(X86 *RECOMP_CTX c) {
    wr32(0xae1230u, (uint32_t)(c->r[0]));  /* 009b8ab5 MOV dword ptr [0xae1230],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8aba RET */
}
__attribute__((noinline)) void fn_009b8ac0(X86 *RECOMP_CTX c) {
    {   /* 009b8ac0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8ac5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b8ac0u; recomp_jump(c, 0x9b8ac5u); return;
}
__attribute__((noinline)) void fn_009b8ac5(X86 *RECOMP_CTX c) {
    wr32(0xae1214u, (uint32_t)(c->r[0]));  /* 009b8ac5 MOV dword ptr [0xae1214],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8aca RET */
}
__attribute__((noinline)) void fn_009b8ad0(X86 *RECOMP_CTX c) {
    {   /* 009b8ad0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8ad5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b8ad0u; recomp_jump(c, 0x9b8ad5u); return;
}
__attribute__((noinline)) void fn_009b8ad5(X86 *RECOMP_CTX c) {
    wr32(0xae122cu, (uint32_t)(c->r[0]));  /* 009b8ad5 MOV dword ptr [0xae122c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8ada RET */
}
__attribute__((noinline)) void fn_009b8ae0(X86 *RECOMP_CTX c) {
    {   /* 009b8ae0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8ae5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b8ae0u; recomp_jump(c, 0x9b8ae5u); return;
}
__attribute__((noinline)) void fn_009b8ae5(X86 *RECOMP_CTX c) {
    wr32(0xae125cu, (uint32_t)(c->r[0]));  /* 009b8ae5 MOV dword ptr [0xae125c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8aea RET */
}
__attribute__((noinline)) void fn_009b8af0(X86 *RECOMP_CTX c) {
    {   /* 009b8af0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8af5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b8af0u; recomp_jump(c, 0x9b8af5u); return;
}
__attribute__((noinline)) void fn_009b8af5(X86 *RECOMP_CTX c) {
    wr32(0xae1240u, (uint32_t)(c->r[0]));  /* 009b8af5 MOV dword ptr [0xae1240],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8afa RET */
}
__attribute__((noinline)) void fn_009b8b00(X86 *RECOMP_CTX c) {
    {   /* 009b8b00 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8b05u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b8b00u; recomp_jump(c, 0x9b8b05u); return;
}
__attribute__((noinline)) void fn_009b8b05(X86 *RECOMP_CTX c) {
    wr32(0xae1210u, (uint32_t)(c->r[0]));  /* 009b8b05 MOV dword ptr [0xae1210],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8b0a RET */
}
__attribute__((noinline)) void fn_009b8b10(X86 *RECOMP_CTX c) {
    {   /* 009b8b10 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8b15u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b8b10u; recomp_jump(c, 0x9b8b15u); return;
}
__attribute__((noinline)) void fn_009b8b15(X86 *RECOMP_CTX c) {
    wr32(0xae1268u, (uint32_t)(c->r[0]));  /* 009b8b15 MOV dword ptr [0xae1268],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8b1a RET */
}
__attribute__((noinline)) void fn_009b8b20(X86 *RECOMP_CTX c) {
    {   /* 009b8b20 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8b25u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b8b20u; recomp_jump(c, 0x9b8b25u); return;
}
__attribute__((noinline)) void fn_009b8b25(X86 *RECOMP_CTX c) {
    wr32(0xae121cu, (uint32_t)(c->r[0]));  /* 009b8b25 MOV dword ptr [0xae121c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8b2a RET */
}
__attribute__((noinline)) void fn_009b8b30(X86 *RECOMP_CTX c) {
    {   /* 009b8b30 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8b35u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b8b30u; recomp_jump(c, 0x9b8b35u); return;
}
__attribute__((noinline)) void fn_009b8b35(X86 *RECOMP_CTX c) {
    wr32(0xae1224u, (uint32_t)(c->r[0]));  /* 009b8b35 MOV dword ptr [0xae1224],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8b3a RET */
}
__attribute__((noinline)) void fn_009b8b40(X86 *RECOMP_CTX c) {
    {   /* 009b8b40 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8b45u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b8b40u; recomp_jump(c, 0x9b8b45u); return;
}
__attribute__((noinline)) void fn_009b8b45(X86 *RECOMP_CTX c) {
    wr32(0xae126cu, (uint32_t)(c->r[0]));  /* 009b8b45 MOV dword ptr [0xae126c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8b4a RET */
}
__attribute__((noinline)) void fn_009b8b50(X86 *RECOMP_CTX c) {
    {   /* 009b8b50 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8b55u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b8b50u; recomp_jump(c, 0x9b8b55u); return;
}
__attribute__((noinline)) void fn_009b8b55(X86 *RECOMP_CTX c) {
    wr32(0xae1254u, (uint32_t)(c->r[0]));  /* 009b8b55 MOV dword ptr [0xae1254],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8b5a RET */
}
__attribute__((noinline)) void fn_009b8b60(X86 *RECOMP_CTX c) {
    {   /* 009b8b60 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8b65u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b8b60u; recomp_jump(c, 0x9b8b65u); return;
}
__attribute__((noinline)) void fn_009b8b65(X86 *RECOMP_CTX c) {
    wr32(0xae1220u, (uint32_t)(c->r[0]));  /* 009b8b65 MOV dword ptr [0xae1220],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8b6a RET */
}
__attribute__((noinline)) void fn_009b8b70(X86 *RECOMP_CTX c) {
    {   /* 009b8b70 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8b75u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b8b70u; recomp_jump(c, 0x9b8b75u); return;
}
__attribute__((noinline)) void fn_009b8b75(X86 *RECOMP_CTX c) {
    wr32(0xae1264u, (uint32_t)(c->r[0]));  /* 009b8b75 MOV dword ptr [0xae1264],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8b7a RET */
}
__attribute__((noinline)) void fn_009b8b80(X86 *RECOMP_CTX c) {
    {   /* 009b8b80 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8b85u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b8b80u; recomp_jump(c, 0x9b8b85u); return;
}
__attribute__((noinline)) void fn_009b8b85(X86 *RECOMP_CTX c) {
    wr32(0xae1218u, (uint32_t)(c->r[0]));  /* 009b8b85 MOV dword ptr [0xae1218],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8b8a RET */
}
__attribute__((noinline)) void fn_009b8b90(X86 *RECOMP_CTX c) {
    {   /* 009b8b90 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8b95u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b8b90u; recomp_jump(c, 0x9b8b95u); return;
}
__attribute__((noinline)) void fn_009b8b95(X86 *RECOMP_CTX c) {
    wr32(0xae1234u, (uint32_t)(c->r[0]));  /* 009b8b95 MOV dword ptr [0xae1234],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8b9a RET */
}
__attribute__((noinline)) void fn_009b8ba0(X86 *RECOMP_CTX c) {
    {   /* 009b8ba0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8ba5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b8ba0u; recomp_jump(c, 0x9b8ba5u); return;
}
__attribute__((noinline)) void fn_009b8ba5(X86 *RECOMP_CTX c) {
    wr32(0xae124cu, (uint32_t)(c->r[0]));  /* 009b8ba5 MOV dword ptr [0xae124c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8baa RET */
}
__attribute__((noinline)) void fn_009b8bb0(X86 *RECOMP_CTX c) {
    {   /* 009b8bb0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8bb5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b8bb0u; recomp_jump(c, 0x9b8bb5u); return;
}
__attribute__((noinline)) void fn_009b8bb5(X86 *RECOMP_CTX c) {
    wr32(0xae1248u, (uint32_t)(c->r[0]));  /* 009b8bb5 MOV dword ptr [0xae1248],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8bba RET */
}
__attribute__((noinline)) void fn_009b8bc0(X86 *RECOMP_CTX c) {
    {   /* 009b8bc0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8bc5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b8bc0u; recomp_jump(c, 0x9b8bc5u); return;
}
__attribute__((noinline)) void fn_009b8bc5(X86 *RECOMP_CTX c) {
    wr32(0xae1250u, (uint32_t)(c->r[0]));  /* 009b8bc5 MOV dword ptr [0xae1250],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8bca RET */
}
__attribute__((noinline)) void fn_009b8bd0(X86 *RECOMP_CTX c) {
    {   /* 009b8bd0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8bd5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b8bd0u; recomp_jump(c, 0x9b8bd5u); return;
}
__attribute__((noinline)) void fn_009b8bd5(X86 *RECOMP_CTX c) {
    wr32(0xae1244u, (uint32_t)(c->r[0]));  /* 009b8bd5 MOV dword ptr [0xae1244],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8bda RET */
}
__attribute__((noinline)) void fn_009b8be0(X86 *RECOMP_CTX c) {
    {   /* 009b8be0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8be5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b8be0u; recomp_jump(c, 0x9b8be5u); return;
}
__attribute__((noinline)) void fn_009b8be5(X86 *RECOMP_CTX c) {
    wr32(0xae1228u, (uint32_t)(c->r[0]));  /* 009b8be5 MOV dword ptr [0xae1228],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8bea RET */
}
__attribute__((noinline)) void fn_009b8bf0(X86 *RECOMP_CTX c) {
    {   /* 009b8bf0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8bf5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b8bf0u; recomp_jump(c, 0x9b8bf5u); return;
}
__attribute__((noinline)) void fn_009b8bf5(X86 *RECOMP_CTX c) {
    wr32(0xae1258u, (uint32_t)(c->r[0]));  /* 009b8bf5 MOV dword ptr [0xae1258],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8bfa RET */
}
__attribute__((noinline)) void fn_009b8c00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae1260u;  /* 009b8c00 MOV ECX,0xae1260 */
    c->eip = 0x9b8c05u; recomp_jump(c, 0x6f0c20u); return;  /* 009b8c05 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b8c10(X86 *RECOMP_CTX c) {
    {   /* 009b8c10 PUSH 0xae1208 */
        uint32_t v_ = 0xae1208u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8c15 PUSH 0xa24978 */
        uint32_t v_ = 0xa24978u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1238u;  /* 009b8c1a MOV ECX,0xae1238 */
    {   /* 009b8c1f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8c24u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9b8c1fu; recomp_jump(c, 0x9b8c24u); return;
}
__attribute__((noinline)) void fn_009b8c24(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8c24 RET */
}
__attribute__((noinline)) void fn_009b8c30(X86 *RECOMP_CTX c) {
    {   /* 009b8c30 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8c35u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b8c30u; recomp_jump(c, 0x9b8c35u); return;
}
__attribute__((noinline)) void fn_009b8c35(X86 *RECOMP_CTX c) {
    wr32(0xae1294u, (uint32_t)(c->r[0]));  /* 009b8c35 MOV dword ptr [0xae1294],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8c3a RET */
}
__attribute__((noinline)) void fn_009b8c40(X86 *RECOMP_CTX c) {
    {   /* 009b8c40 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8c45u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b8c40u; recomp_jump(c, 0x9b8c45u); return;
}
__attribute__((noinline)) void fn_009b8c45(X86 *RECOMP_CTX c) {
    wr32(0xae1278u, (uint32_t)(c->r[0]));  /* 009b8c45 MOV dword ptr [0xae1278],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8c4a RET */
}
__attribute__((noinline)) void fn_009b8c50(X86 *RECOMP_CTX c) {
    {   /* 009b8c50 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8c55u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b8c50u; recomp_jump(c, 0x9b8c55u); return;
}
__attribute__((noinline)) void fn_009b8c55(X86 *RECOMP_CTX c) {
    wr32(0xae1290u, (uint32_t)(c->r[0]));  /* 009b8c55 MOV dword ptr [0xae1290],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8c5a RET */
}
__attribute__((noinline)) void fn_009b8c60(X86 *RECOMP_CTX c) {
    {   /* 009b8c60 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8c65u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b8c60u; recomp_jump(c, 0x9b8c65u); return;
}
__attribute__((noinline)) void fn_009b8c65(X86 *RECOMP_CTX c) {
    wr32(0xae12c0u, (uint32_t)(c->r[0]));  /* 009b8c65 MOV dword ptr [0xae12c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8c6a RET */
}
__attribute__((noinline)) void fn_009b8c70(X86 *RECOMP_CTX c) {
    {   /* 009b8c70 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8c75u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b8c70u; recomp_jump(c, 0x9b8c75u); return;
}
__attribute__((noinline)) void fn_009b8c75(X86 *RECOMP_CTX c) {
    wr32(0xae129cu, (uint32_t)(c->r[0]));  /* 009b8c75 MOV dword ptr [0xae129c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8c7a RET */
}
__attribute__((noinline)) void fn_009b8c80(X86 *RECOMP_CTX c) {
    {   /* 009b8c80 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8c85u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b8c80u; recomp_jump(c, 0x9b8c85u); return;
}
__attribute__((noinline)) void fn_009b8c85(X86 *RECOMP_CTX c) {
    wr32(0xae1274u, (uint32_t)(c->r[0]));  /* 009b8c85 MOV dword ptr [0xae1274],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8c8a RET */
}
__attribute__((noinline)) void fn_009b8c90(X86 *RECOMP_CTX c) {
    {   /* 009b8c90 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8c95u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b8c90u; recomp_jump(c, 0x9b8c95u); return;
}
__attribute__((noinline)) void fn_009b8c95(X86 *RECOMP_CTX c) {
    wr32(0xae12ccu, (uint32_t)(c->r[0]));  /* 009b8c95 MOV dword ptr [0xae12cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8c9a RET */
}
__attribute__((noinline)) void fn_009b8ca0(X86 *RECOMP_CTX c) {
    {   /* 009b8ca0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8ca5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b8ca0u; recomp_jump(c, 0x9b8ca5u); return;
}
__attribute__((noinline)) void fn_009b8ca5(X86 *RECOMP_CTX c) {
    wr32(0xae1280u, (uint32_t)(c->r[0]));  /* 009b8ca5 MOV dword ptr [0xae1280],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8caa RET */
}
__attribute__((noinline)) void fn_009b8cb0(X86 *RECOMP_CTX c) {
    {   /* 009b8cb0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8cb5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b8cb0u; recomp_jump(c, 0x9b8cb5u); return;
}
__attribute__((noinline)) void fn_009b8cb5(X86 *RECOMP_CTX c) {
    wr32(0xae1288u, (uint32_t)(c->r[0]));  /* 009b8cb5 MOV dword ptr [0xae1288],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8cba RET */
}
__attribute__((noinline)) void fn_009b8cc0(X86 *RECOMP_CTX c) {
    {   /* 009b8cc0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8cc5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b8cc0u; recomp_jump(c, 0x9b8cc5u); return;
}
__attribute__((noinline)) void fn_009b8cc5(X86 *RECOMP_CTX c) {
    wr32(0xae12d0u, (uint32_t)(c->r[0]));  /* 009b8cc5 MOV dword ptr [0xae12d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8cca RET */
}
__attribute__((noinline)) void fn_009b8cd0(X86 *RECOMP_CTX c) {
    {   /* 009b8cd0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8cd5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b8cd0u; recomp_jump(c, 0x9b8cd5u); return;
}
__attribute__((noinline)) void fn_009b8cd5(X86 *RECOMP_CTX c) {
    wr32(0xae12b8u, (uint32_t)(c->r[0]));  /* 009b8cd5 MOV dword ptr [0xae12b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8cda RET */
}
__attribute__((noinline)) void fn_009b8ce0(X86 *RECOMP_CTX c) {
    {   /* 009b8ce0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8ce5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b8ce0u; recomp_jump(c, 0x9b8ce5u); return;
}
__attribute__((noinline)) void fn_009b8ce5(X86 *RECOMP_CTX c) {
    wr32(0xae1284u, (uint32_t)(c->r[0]));  /* 009b8ce5 MOV dword ptr [0xae1284],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8cea RET */
}
__attribute__((noinline)) void fn_009b8cf0(X86 *RECOMP_CTX c) {
    {   /* 009b8cf0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8cf5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b8cf0u; recomp_jump(c, 0x9b8cf5u); return;
}
__attribute__((noinline)) void fn_009b8cf5(X86 *RECOMP_CTX c) {
    wr32(0xae12c8u, (uint32_t)(c->r[0]));  /* 009b8cf5 MOV dword ptr [0xae12c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8cfa RET */
}
__attribute__((noinline)) void fn_009b8d00(X86 *RECOMP_CTX c) {
    {   /* 009b8d00 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8d05u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b8d00u; recomp_jump(c, 0x9b8d05u); return;
}
__attribute__((noinline)) void fn_009b8d05(X86 *RECOMP_CTX c) {
    wr32(0xae127cu, (uint32_t)(c->r[0]));  /* 009b8d05 MOV dword ptr [0xae127c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8d0a RET */
}
__attribute__((noinline)) void fn_009b8d10(X86 *RECOMP_CTX c) {
    {   /* 009b8d10 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8d15u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b8d10u; recomp_jump(c, 0x9b8d15u); return;
}
__attribute__((noinline)) void fn_009b8d15(X86 *RECOMP_CTX c) {
    wr32(0xae1298u, (uint32_t)(c->r[0]));  /* 009b8d15 MOV dword ptr [0xae1298],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8d1a RET */
}
__attribute__((noinline)) void fn_009b8d20(X86 *RECOMP_CTX c) {
    {   /* 009b8d20 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8d25u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b8d20u; recomp_jump(c, 0x9b8d25u); return;
}
__attribute__((noinline)) void fn_009b8d25(X86 *RECOMP_CTX c) {
    wr32(0xae12a8u, (uint32_t)(c->r[0]));  /* 009b8d25 MOV dword ptr [0xae12a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8d2a RET */
}
__attribute__((noinline)) void fn_009b8d30(X86 *RECOMP_CTX c) {
    {   /* 009b8d30 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8d35u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b8d30u; recomp_jump(c, 0x9b8d35u); return;
}
__attribute__((noinline)) void fn_009b8d35(X86 *RECOMP_CTX c) {
    wr32(0xae12a4u, (uint32_t)(c->r[0]));  /* 009b8d35 MOV dword ptr [0xae12a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8d3a RET */
}
__attribute__((noinline)) void fn_009b8d40(X86 *RECOMP_CTX c) {
    {   /* 009b8d40 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8d45u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b8d40u; recomp_jump(c, 0x9b8d45u); return;
}
__attribute__((noinline)) void fn_009b8d45(X86 *RECOMP_CTX c) {
    wr32(0xae12b4u, (uint32_t)(c->r[0]));  /* 009b8d45 MOV dword ptr [0xae12b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8d4a RET */
}
__attribute__((noinline)) void fn_009b8d50(X86 *RECOMP_CTX c) {
    {   /* 009b8d50 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8d55u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b8d50u; recomp_jump(c, 0x9b8d55u); return;
}
__attribute__((noinline)) void fn_009b8d55(X86 *RECOMP_CTX c) {
    wr32(0xae12a0u, (uint32_t)(c->r[0]));  /* 009b8d55 MOV dword ptr [0xae12a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8d5a RET */
}
__attribute__((noinline)) void fn_009b8d60(X86 *RECOMP_CTX c) {
    {   /* 009b8d60 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8d65u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b8d60u; recomp_jump(c, 0x9b8d65u); return;
}
__attribute__((noinline)) void fn_009b8d65(X86 *RECOMP_CTX c) {
    wr32(0xae128cu, (uint32_t)(c->r[0]));  /* 009b8d65 MOV dword ptr [0xae128c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8d6a RET */
}
__attribute__((noinline)) void fn_009b8d70(X86 *RECOMP_CTX c) {
    {   /* 009b8d70 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8d75u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b8d70u; recomp_jump(c, 0x9b8d75u); return;
}
__attribute__((noinline)) void fn_009b8d75(X86 *RECOMP_CTX c) {
    wr32(0xae12bcu, (uint32_t)(c->r[0]));  /* 009b8d75 MOV dword ptr [0xae12bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8d7a RET */
}
__attribute__((noinline)) void fn_009b8d80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae12c4u;  /* 009b8d80 MOV ECX,0xae12c4 */
    c->eip = 0x9b8d85u; recomp_jump(c, 0x6f0c20u); return;  /* 009b8d85 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b8d90(X86 *RECOMP_CTX c) {
    {   /* 009b8d90 PUSH 0xae1208 */
        uint32_t v_ = 0xae1208u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8d95 PUSH 0xa24b80 */
        uint32_t v_ = 0xa24b80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae12acu;  /* 009b8d9a MOV ECX,0xae12ac */
    {   /* 009b8d9f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8da4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9b8d9fu; recomp_jump(c, 0x9b8da4u); return;
}
__attribute__((noinline)) void fn_009b8da4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8da4 RET */
}
__attribute__((noinline)) void fn_009b8db0(X86 *RECOMP_CTX c) {
    {   /* 009b8db0 PUSH 0xae1208 */
        uint32_t v_ = 0xae1208u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8db5 PUSH 0xa24c64 */
        uint32_t v_ = 0xa24c64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae12d4u;  /* 009b8dba MOV ECX,0xae12d4 */
    {   /* 009b8dbf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8dc4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9b8dbfu; recomp_jump(c, 0x9b8dc4u); return;
}
__attribute__((noinline)) void fn_009b8dc4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8dc4 RET */
}
__attribute__((noinline)) void fn_009b8dd0(X86 *RECOMP_CTX c) {
    {   /* 009b8dd0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8dd5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b8dd0u; recomp_jump(c, 0x9b8dd5u); return;
}
__attribute__((noinline)) void fn_009b8dd5(X86 *RECOMP_CTX c) {
    wr32(0xae1300u, (uint32_t)(c->r[0]));  /* 009b8dd5 MOV dword ptr [0xae1300],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8dda RET */
}
__attribute__((noinline)) void fn_009b8de0(X86 *RECOMP_CTX c) {
    {   /* 009b8de0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8de5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b8de0u; recomp_jump(c, 0x9b8de5u); return;
}
__attribute__((noinline)) void fn_009b8de5(X86 *RECOMP_CTX c) {
    wr32(0xae12e4u, (uint32_t)(c->r[0]));  /* 009b8de5 MOV dword ptr [0xae12e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8dea RET */
}
__attribute__((noinline)) void fn_009b8df0(X86 *RECOMP_CTX c) {
    {   /* 009b8df0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8df5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b8df0u; recomp_jump(c, 0x9b8df5u); return;
}
__attribute__((noinline)) void fn_009b8df5(X86 *RECOMP_CTX c) {
    wr32(0xae12fcu, (uint32_t)(c->r[0]));  /* 009b8df5 MOV dword ptr [0xae12fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8dfa RET */
}
__attribute__((noinline)) void fn_009b8e00(X86 *RECOMP_CTX c) {
    {   /* 009b8e00 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8e05u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b8e00u; recomp_jump(c, 0x9b8e05u); return;
}
__attribute__((noinline)) void fn_009b8e05(X86 *RECOMP_CTX c) {
    wr32(0xae133cu, (uint32_t)(c->r[0]));  /* 009b8e05 MOV dword ptr [0xae133c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8e0a RET */
}
__attribute__((noinline)) void fn_009b8e10(X86 *RECOMP_CTX c) {
    {   /* 009b8e10 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8e15u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b8e10u; recomp_jump(c, 0x9b8e15u); return;
}
__attribute__((noinline)) void fn_009b8e15(X86 *RECOMP_CTX c) {
    wr32(0xae1310u, (uint32_t)(c->r[0]));  /* 009b8e15 MOV dword ptr [0xae1310],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8e1a RET */
}
__attribute__((noinline)) void fn_009b8e20(X86 *RECOMP_CTX c) {
    {   /* 009b8e20 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8e25u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b8e20u; recomp_jump(c, 0x9b8e25u); return;
}
__attribute__((noinline)) void fn_009b8e25(X86 *RECOMP_CTX c) {
    wr32(0xae12e0u, (uint32_t)(c->r[0]));  /* 009b8e25 MOV dword ptr [0xae12e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8e2a RET */
}
__attribute__((noinline)) void fn_009b8e30(X86 *RECOMP_CTX c) {
    {   /* 009b8e30 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8e35u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b8e30u; recomp_jump(c, 0x9b8e35u); return;
}
__attribute__((noinline)) void fn_009b8e35(X86 *RECOMP_CTX c) {
    wr32(0xae1348u, (uint32_t)(c->r[0]));  /* 009b8e35 MOV dword ptr [0xae1348],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8e3a RET */
}
__attribute__((noinline)) void fn_009b8e40(X86 *RECOMP_CTX c) {
    {   /* 009b8e40 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8e45u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b8e40u; recomp_jump(c, 0x9b8e45u); return;
}
__attribute__((noinline)) void fn_009b8e45(X86 *RECOMP_CTX c) {
    wr32(0xae12ecu, (uint32_t)(c->r[0]));  /* 009b8e45 MOV dword ptr [0xae12ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8e4a RET */
}
__attribute__((noinline)) void fn_009b8e50(X86 *RECOMP_CTX c) {
    {   /* 009b8e50 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8e55u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b8e50u; recomp_jump(c, 0x9b8e55u); return;
}
__attribute__((noinline)) void fn_009b8e55(X86 *RECOMP_CTX c) {
    wr32(0xae12f4u, (uint32_t)(c->r[0]));  /* 009b8e55 MOV dword ptr [0xae12f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8e5a RET */
}
__attribute__((noinline)) void fn_009b8e60(X86 *RECOMP_CTX c) {
    {   /* 009b8e60 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8e65u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b8e60u; recomp_jump(c, 0x9b8e65u); return;
}
__attribute__((noinline)) void fn_009b8e65(X86 *RECOMP_CTX c) {
    wr32(0xae134cu, (uint32_t)(c->r[0]));  /* 009b8e65 MOV dword ptr [0xae134c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8e6a RET */
}
__attribute__((noinline)) void fn_009b8e70(X86 *RECOMP_CTX c) {
    {   /* 009b8e70 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8e75u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b8e70u; recomp_jump(c, 0x9b8e75u); return;
}
__attribute__((noinline)) void fn_009b8e75(X86 *RECOMP_CTX c) {
    wr32(0xae1334u, (uint32_t)(c->r[0]));  /* 009b8e75 MOV dword ptr [0xae1334],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8e7a RET */
}
__attribute__((noinline)) void fn_009b8e80(X86 *RECOMP_CTX c) {
    {   /* 009b8e80 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8e85u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b8e80u; recomp_jump(c, 0x9b8e85u); return;
}
__attribute__((noinline)) void fn_009b8e85(X86 *RECOMP_CTX c) {
    wr32(0xae12f0u, (uint32_t)(c->r[0]));  /* 009b8e85 MOV dword ptr [0xae12f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8e8a RET */
}
__attribute__((noinline)) void fn_009b8e90(X86 *RECOMP_CTX c) {
    {   /* 009b8e90 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8e95u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b8e90u; recomp_jump(c, 0x9b8e95u); return;
}
__attribute__((noinline)) void fn_009b8e95(X86 *RECOMP_CTX c) {
    wr32(0xae1344u, (uint32_t)(c->r[0]));  /* 009b8e95 MOV dword ptr [0xae1344],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8e9a RET */
}
__attribute__((noinline)) void fn_009b8ea0(X86 *RECOMP_CTX c) {
    {   /* 009b8ea0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8ea5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b8ea0u; recomp_jump(c, 0x9b8ea5u); return;
}
__attribute__((noinline)) void fn_009b8ea5(X86 *RECOMP_CTX c) {
    wr32(0xae12e8u, (uint32_t)(c->r[0]));  /* 009b8ea5 MOV dword ptr [0xae12e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8eaa RET */
}
__attribute__((noinline)) void fn_009b8eb0(X86 *RECOMP_CTX c) {
    {   /* 009b8eb0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8eb5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b8eb0u; recomp_jump(c, 0x9b8eb5u); return;
}
__attribute__((noinline)) void fn_009b8eb5(X86 *RECOMP_CTX c) {
    wr32(0xae1304u, (uint32_t)(c->r[0]));  /* 009b8eb5 MOV dword ptr [0xae1304],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8eba RET */
}
__attribute__((noinline)) void fn_009b8ec0(X86 *RECOMP_CTX c) {
    {   /* 009b8ec0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8ec5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b8ec0u; recomp_jump(c, 0x9b8ec5u); return;
}
__attribute__((noinline)) void fn_009b8ec5(X86 *RECOMP_CTX c) {
    wr32(0xae131cu, (uint32_t)(c->r[0]));  /* 009b8ec5 MOV dword ptr [0xae131c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8eca RET */
}
__attribute__((noinline)) void fn_009b8ed0(X86 *RECOMP_CTX c) {
    {   /* 009b8ed0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8ed5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b8ed0u; recomp_jump(c, 0x9b8ed5u); return;
}
__attribute__((noinline)) void fn_009b8ed5(X86 *RECOMP_CTX c) {
    wr32(0xae1318u, (uint32_t)(c->r[0]));  /* 009b8ed5 MOV dword ptr [0xae1318],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8eda RET */
}
__attribute__((noinline)) void fn_009b8ee0(X86 *RECOMP_CTX c) {
    {   /* 009b8ee0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8ee5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b8ee0u; recomp_jump(c, 0x9b8ee5u); return;
}
__attribute__((noinline)) void fn_009b8ee5(X86 *RECOMP_CTX c) {
    wr32(0xae1330u, (uint32_t)(c->r[0]));  /* 009b8ee5 MOV dword ptr [0xae1330],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8eea RET */
}
__attribute__((noinline)) void fn_009b8ef0(X86 *RECOMP_CTX c) {
    {   /* 009b8ef0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8ef5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b8ef0u; recomp_jump(c, 0x9b8ef5u); return;
}
__attribute__((noinline)) void fn_009b8ef5(X86 *RECOMP_CTX c) {
    wr32(0xae1314u, (uint32_t)(c->r[0]));  /* 009b8ef5 MOV dword ptr [0xae1314],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8efa RET */
}
__attribute__((noinline)) void fn_009b8f00(X86 *RECOMP_CTX c) {
    {   /* 009b8f00 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8f05u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b8f00u; recomp_jump(c, 0x9b8f05u); return;
}
__attribute__((noinline)) void fn_009b8f05(X86 *RECOMP_CTX c) {
    wr32(0xae12f8u, (uint32_t)(c->r[0]));  /* 009b8f05 MOV dword ptr [0xae12f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8f0a RET */
}
__attribute__((noinline)) void fn_009b8f10(X86 *RECOMP_CTX c) {
    {   /* 009b8f10 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8f15u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b8f10u; recomp_jump(c, 0x9b8f15u); return;
}
__attribute__((noinline)) void fn_009b8f15(X86 *RECOMP_CTX c) {
    wr32(0xae1338u, (uint32_t)(c->r[0]));  /* 009b8f15 MOV dword ptr [0xae1338],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8f1a RET */
}
__attribute__((noinline)) void fn_009b8f20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae1340u;  /* 009b8f20 MOV ECX,0xae1340 */
    c->eip = 0x9b8f25u; recomp_jump(c, 0x6f0c20u); return;  /* 009b8f25 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b8f30(X86 *RECOMP_CTX c) {
    {   /* 009b8f30 PUSH 0xfffbe9ff */
        uint32_t v_ = 0xfffbe9ffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8f35 PUSH 0xa24d48 */
        uint32_t v_ = 0xa24d48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1320u;  /* 009b8f3a MOV ECX,0xae1320 */
    {   /* 009b8f3f CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8f44u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x9b8f3fu; recomp_jump(c, 0x9b8f44u); return;
}
__attribute__((noinline)) void fn_009b8f44(X86 *RECOMP_CTX c) {
    {   /* 009b8f44 PUSH 0x9e7f10 */
        uint32_t v_ = 0x9e7f10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8f49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8f4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8f49u; recomp_jump(c, 0x9b8f4eu); return;
}
__attribute__((noinline)) void fn_009b8f4e(X86 *RECOMP_CTX c) {
    {   /* 009b8f4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8f4f RET */
}
__attribute__((noinline)) void fn_009b8f50(X86 *RECOMP_CTX c) {
    {   /* 009b8f50 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8f52 PUSH 0xa24d60 */
        uint32_t v_ = 0xa24d60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1308u;  /* 009b8f57 MOV ECX,0xae1308 */
    {   /* 009b8f5c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8f61u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b8f5cu; recomp_jump(c, 0x9b8f61u); return;
}
__attribute__((noinline)) void fn_009b8f61(X86 *RECOMP_CTX c) {
    {   /* 009b8f61 PUSH 0x9e7f20 */
        uint32_t v_ = 0x9e7f20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8f66 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8f6bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b8f66u; recomp_jump(c, 0x9b8f6bu); return;
}
__attribute__((noinline)) void fn_009b8f6b(X86 *RECOMP_CTX c) {
    {   /* 009b8f6b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8f6c RET */
}
__attribute__((noinline)) void fn_009b8f70(X86 *RECOMP_CTX c) {
    {   /* 009b8f70 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b8f75 PUSH 0xa24d74 */
        uint32_t v_ = 0xa24d74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1328u;  /* 009b8f7a MOV ECX,0xae1328 */
    {   /* 009b8f7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8f84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9b8f7fu; recomp_jump(c, 0x9b8f84u); return;
}
__attribute__((noinline)) void fn_009b8f84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8f84 RET */
}
__attribute__((noinline)) void fn_009b8f90(X86 *RECOMP_CTX c) {
    {   /* 009b8f90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8f95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b8f90u; recomp_jump(c, 0x9b8f95u); return;
}
__attribute__((noinline)) void fn_009b8f95(X86 *RECOMP_CTX c) {
    wr32(0xae1374u, (uint32_t)(c->r[0]));  /* 009b8f95 MOV dword ptr [0xae1374],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8f9a RET */
}
__attribute__((noinline)) void fn_009b8fa0(X86 *RECOMP_CTX c) {
    {   /* 009b8fa0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8fa5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b8fa0u; recomp_jump(c, 0x9b8fa5u); return;
}
__attribute__((noinline)) void fn_009b8fa5(X86 *RECOMP_CTX c) {
    wr32(0xae1358u, (uint32_t)(c->r[0]));  /* 009b8fa5 MOV dword ptr [0xae1358],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8faa RET */
}
__attribute__((noinline)) void fn_009b8fb0(X86 *RECOMP_CTX c) {
    {   /* 009b8fb0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8fb5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b8fb0u; recomp_jump(c, 0x9b8fb5u); return;
}
__attribute__((noinline)) void fn_009b8fb5(X86 *RECOMP_CTX c) {
    wr32(0xae1370u, (uint32_t)(c->r[0]));  /* 009b8fb5 MOV dword ptr [0xae1370],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8fba RET */
}
__attribute__((noinline)) void fn_009b8fc0(X86 *RECOMP_CTX c) {
    {   /* 009b8fc0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8fc5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b8fc0u; recomp_jump(c, 0x9b8fc5u); return;
}
__attribute__((noinline)) void fn_009b8fc5(X86 *RECOMP_CTX c) {
    wr32(0xae1398u, (uint32_t)(c->r[0]));  /* 009b8fc5 MOV dword ptr [0xae1398],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8fca RET */
}
__attribute__((noinline)) void fn_009b8fd0(X86 *RECOMP_CTX c) {
    {   /* 009b8fd0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8fd5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b8fd0u; recomp_jump(c, 0x9b8fd5u); return;
}
__attribute__((noinline)) void fn_009b8fd5(X86 *RECOMP_CTX c) {
    wr32(0xae137cu, (uint32_t)(c->r[0]));  /* 009b8fd5 MOV dword ptr [0xae137c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8fda RET */
}
__attribute__((noinline)) void fn_009b8fe0(X86 *RECOMP_CTX c) {
    {   /* 009b8fe0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8fe5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b8fe0u; recomp_jump(c, 0x9b8fe5u); return;
}
__attribute__((noinline)) void fn_009b8fe5(X86 *RECOMP_CTX c) {
    wr32(0xae1354u, (uint32_t)(c->r[0]));  /* 009b8fe5 MOV dword ptr [0xae1354],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8fea RET */
}
__attribute__((noinline)) void fn_009b8ff0(X86 *RECOMP_CTX c) {
    {   /* 009b8ff0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b8ff5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b8ff0u; recomp_jump(c, 0x9b8ff5u); return;
}
__attribute__((noinline)) void fn_009b8ff5(X86 *RECOMP_CTX c) {
    wr32(0xae13a4u, (uint32_t)(c->r[0]));  /* 009b8ff5 MOV dword ptr [0xae13a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b8ffa RET */
}
__attribute__((noinline)) void fn_009b9000(X86 *RECOMP_CTX c) {
    {   /* 009b9000 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9005u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b9000u; recomp_jump(c, 0x9b9005u); return;
}
__attribute__((noinline)) void fn_009b9005(X86 *RECOMP_CTX c) {
    wr32(0xae1360u, (uint32_t)(c->r[0]));  /* 009b9005 MOV dword ptr [0xae1360],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b900a RET */
}
__attribute__((noinline)) void fn_009b9010(X86 *RECOMP_CTX c) {
    {   /* 009b9010 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9015u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b9010u; recomp_jump(c, 0x9b9015u); return;
}
__attribute__((noinline)) void fn_009b9015(X86 *RECOMP_CTX c) {
    wr32(0xae1368u, (uint32_t)(c->r[0]));  /* 009b9015 MOV dword ptr [0xae1368],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b901a RET */
}
__attribute__((noinline)) void fn_009b9020(X86 *RECOMP_CTX c) {
    {   /* 009b9020 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9025u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b9020u; recomp_jump(c, 0x9b9025u); return;
}
__attribute__((noinline)) void fn_009b9025(X86 *RECOMP_CTX c) {
    wr32(0xae13a8u, (uint32_t)(c->r[0]));  /* 009b9025 MOV dword ptr [0xae13a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b902a RET */
}
__attribute__((noinline)) void fn_009b9030(X86 *RECOMP_CTX c) {
    {   /* 009b9030 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9035u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b9030u; recomp_jump(c, 0x9b9035u); return;
}
__attribute__((noinline)) void fn_009b9035(X86 *RECOMP_CTX c) {
    wr32(0xae1390u, (uint32_t)(c->r[0]));  /* 009b9035 MOV dword ptr [0xae1390],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b903a RET */
}
__attribute__((noinline)) void fn_009b9040(X86 *RECOMP_CTX c) {
    {   /* 009b9040 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9045u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b9040u; recomp_jump(c, 0x9b9045u); return;
}
__attribute__((noinline)) void fn_009b9045(X86 *RECOMP_CTX c) {
    wr32(0xae1364u, (uint32_t)(c->r[0]));  /* 009b9045 MOV dword ptr [0xae1364],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b904a RET */
}
__attribute__((noinline)) void fn_009b9050(X86 *RECOMP_CTX c) {
    {   /* 009b9050 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9055u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b9050u; recomp_jump(c, 0x9b9055u); return;
}
__attribute__((noinline)) void fn_009b9055(X86 *RECOMP_CTX c) {
    wr32(0xae13a0u, (uint32_t)(c->r[0]));  /* 009b9055 MOV dword ptr [0xae13a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b905a RET */
}
__attribute__((noinline)) void fn_009b9060(X86 *RECOMP_CTX c) {
    {   /* 009b9060 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9065u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b9060u; recomp_jump(c, 0x9b9065u); return;
}
__attribute__((noinline)) void fn_009b9065(X86 *RECOMP_CTX c) {
    wr32(0xae135cu, (uint32_t)(c->r[0]));  /* 009b9065 MOV dword ptr [0xae135c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b906a RET */
}
__attribute__((noinline)) void fn_009b9070(X86 *RECOMP_CTX c) {
    {   /* 009b9070 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9075u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b9070u; recomp_jump(c, 0x9b9075u); return;
}
__attribute__((noinline)) void fn_009b9075(X86 *RECOMP_CTX c) {
    wr32(0xae1378u, (uint32_t)(c->r[0]));  /* 009b9075 MOV dword ptr [0xae1378],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b907a RET */
}
__attribute__((noinline)) void fn_009b9080(X86 *RECOMP_CTX c) {
    {   /* 009b9080 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9085u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b9080u; recomp_jump(c, 0x9b9085u); return;
}
__attribute__((noinline)) void fn_009b9085(X86 *RECOMP_CTX c) {
    wr32(0xae1388u, (uint32_t)(c->r[0]));  /* 009b9085 MOV dword ptr [0xae1388],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b908a RET */
}
__attribute__((noinline)) void fn_009b9090(X86 *RECOMP_CTX c) {
    {   /* 009b9090 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9095u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b9090u; recomp_jump(c, 0x9b9095u); return;
}
__attribute__((noinline)) void fn_009b9095(X86 *RECOMP_CTX c) {
    wr32(0xae1384u, (uint32_t)(c->r[0]));  /* 009b9095 MOV dword ptr [0xae1384],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b909a RET */
}
__attribute__((noinline)) void fn_009b90a0(X86 *RECOMP_CTX c) {
    {   /* 009b90a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b90a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b90a0u; recomp_jump(c, 0x9b90a5u); return;
}
__attribute__((noinline)) void fn_009b90a5(X86 *RECOMP_CTX c) {
    wr32(0xae138cu, (uint32_t)(c->r[0]));  /* 009b90a5 MOV dword ptr [0xae138c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b90aa RET */
}
__attribute__((noinline)) void fn_009b90b0(X86 *RECOMP_CTX c) {
    {   /* 009b90b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b90b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b90b0u; recomp_jump(c, 0x9b90b5u); return;
}
__attribute__((noinline)) void fn_009b90b5(X86 *RECOMP_CTX c) {
    wr32(0xae1380u, (uint32_t)(c->r[0]));  /* 009b90b5 MOV dword ptr [0xae1380],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b90ba RET */
}
__attribute__((noinline)) void fn_009b90c0(X86 *RECOMP_CTX c) {
    {   /* 009b90c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b90c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b90c0u; recomp_jump(c, 0x9b90c5u); return;
}
__attribute__((noinline)) void fn_009b90c5(X86 *RECOMP_CTX c) {
    wr32(0xae136cu, (uint32_t)(c->r[0]));  /* 009b90c5 MOV dword ptr [0xae136c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b90ca RET */
}
__attribute__((noinline)) void fn_009b90d0(X86 *RECOMP_CTX c) {
    {   /* 009b90d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b90d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b90d0u; recomp_jump(c, 0x9b90d5u); return;
}
__attribute__((noinline)) void fn_009b90d5(X86 *RECOMP_CTX c) {
    wr32(0xae1394u, (uint32_t)(c->r[0]));  /* 009b90d5 MOV dword ptr [0xae1394],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b90da RET */
}
__attribute__((noinline)) void fn_009b90e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae139cu;  /* 009b90e0 MOV ECX,0xae139c */
    c->eip = 0x9b90e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009b90e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b90f0(X86 *RECOMP_CTX c) {
    {   /* 009b90f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b90f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b90f0u; recomp_jump(c, 0x9b90f5u); return;
}
__attribute__((noinline)) void fn_009b90f5(X86 *RECOMP_CTX c) {
    wr32(0xae13d8u, (uint32_t)(c->r[0]));  /* 009b90f5 MOV dword ptr [0xae13d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b90fa RET */
}
__attribute__((noinline)) void fn_009b9100(X86 *RECOMP_CTX c) {
    {   /* 009b9100 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9105u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b9100u; recomp_jump(c, 0x9b9105u); return;
}
__attribute__((noinline)) void fn_009b9105(X86 *RECOMP_CTX c) {
    wr32(0xae13bcu, (uint32_t)(c->r[0]));  /* 009b9105 MOV dword ptr [0xae13bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b910a RET */
}
__attribute__((noinline)) void fn_009b9110(X86 *RECOMP_CTX c) {
    {   /* 009b9110 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9115u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b9110u; recomp_jump(c, 0x9b9115u); return;
}
__attribute__((noinline)) void fn_009b9115(X86 *RECOMP_CTX c) {
    wr32(0xae13d4u, (uint32_t)(c->r[0]));  /* 009b9115 MOV dword ptr [0xae13d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b911a RET */
}
__attribute__((noinline)) void fn_009b9120(X86 *RECOMP_CTX c) {
    {   /* 009b9120 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9125u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b9120u; recomp_jump(c, 0x9b9125u); return;
}
__attribute__((noinline)) void fn_009b9125(X86 *RECOMP_CTX c) {
    wr32(0xae1414u, (uint32_t)(c->r[0]));  /* 009b9125 MOV dword ptr [0xae1414],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b912a RET */
}
__attribute__((noinline)) void fn_009b9130(X86 *RECOMP_CTX c) {
    {   /* 009b9130 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9135u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b9130u; recomp_jump(c, 0x9b9135u); return;
}
__attribute__((noinline)) void fn_009b9135(X86 *RECOMP_CTX c) {
    wr32(0xae13e8u, (uint32_t)(c->r[0]));  /* 009b9135 MOV dword ptr [0xae13e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b913a RET */
}
__attribute__((noinline)) void fn_009b9140(X86 *RECOMP_CTX c) {
    {   /* 009b9140 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9145u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b9140u; recomp_jump(c, 0x9b9145u); return;
}
__attribute__((noinline)) void fn_009b9145(X86 *RECOMP_CTX c) {
    wr32(0xae13b8u, (uint32_t)(c->r[0]));  /* 009b9145 MOV dword ptr [0xae13b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b914a RET */
}
__attribute__((noinline)) void fn_009b9150(X86 *RECOMP_CTX c) {
    {   /* 009b9150 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9155u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b9150u; recomp_jump(c, 0x9b9155u); return;
}
__attribute__((noinline)) void fn_009b9155(X86 *RECOMP_CTX c) {
    wr32(0xae1420u, (uint32_t)(c->r[0]));  /* 009b9155 MOV dword ptr [0xae1420],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b915a RET */
}
__attribute__((noinline)) void fn_009b9160(X86 *RECOMP_CTX c) {
    {   /* 009b9160 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9165u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b9160u; recomp_jump(c, 0x9b9165u); return;
}
__attribute__((noinline)) void fn_009b9165(X86 *RECOMP_CTX c) {
    wr32(0xae13c4u, (uint32_t)(c->r[0]));  /* 009b9165 MOV dword ptr [0xae13c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b916a RET */
}
__attribute__((noinline)) void fn_009b9170(X86 *RECOMP_CTX c) {
    {   /* 009b9170 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9175u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b9170u; recomp_jump(c, 0x9b9175u); return;
}
__attribute__((noinline)) void fn_009b9175(X86 *RECOMP_CTX c) {
    wr32(0xae13ccu, (uint32_t)(c->r[0]));  /* 009b9175 MOV dword ptr [0xae13cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b917a RET */
}
__attribute__((noinline)) void fn_009b9180(X86 *RECOMP_CTX c) {
    {   /* 009b9180 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9185u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b9180u; recomp_jump(c, 0x9b9185u); return;
}
__attribute__((noinline)) void fn_009b9185(X86 *RECOMP_CTX c) {
    wr32(0xae1434u, (uint32_t)(c->r[0]));  /* 009b9185 MOV dword ptr [0xae1434],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b918a RET */
}
__attribute__((noinline)) void fn_009b9190(X86 *RECOMP_CTX c) {
    {   /* 009b9190 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9195u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b9190u; recomp_jump(c, 0x9b9195u); return;
}
__attribute__((noinline)) void fn_009b9195(X86 *RECOMP_CTX c) {
    wr32(0xae140cu, (uint32_t)(c->r[0]));  /* 009b9195 MOV dword ptr [0xae140c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b919a RET */
}
__attribute__((noinline)) void fn_009b91a0(X86 *RECOMP_CTX c) {
    {   /* 009b91a0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b91a5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b91a0u; recomp_jump(c, 0x9b91a5u); return;
}
__attribute__((noinline)) void fn_009b91a5(X86 *RECOMP_CTX c) {
    wr32(0xae13c8u, (uint32_t)(c->r[0]));  /* 009b91a5 MOV dword ptr [0xae13c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b91aa RET */
}
__attribute__((noinline)) void fn_009b91b0(X86 *RECOMP_CTX c) {
    {   /* 009b91b0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b91b5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b91b0u; recomp_jump(c, 0x9b91b5u); return;
}
__attribute__((noinline)) void fn_009b91b5(X86 *RECOMP_CTX c) {
    wr32(0xae141cu, (uint32_t)(c->r[0]));  /* 009b91b5 MOV dword ptr [0xae141c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b91ba RET */
}
__attribute__((noinline)) void fn_009b91c0(X86 *RECOMP_CTX c) {
    {   /* 009b91c0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b91c5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b91c0u; recomp_jump(c, 0x9b91c5u); return;
}
__attribute__((noinline)) void fn_009b91c5(X86 *RECOMP_CTX c) {
    wr32(0xae13c0u, (uint32_t)(c->r[0]));  /* 009b91c5 MOV dword ptr [0xae13c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b91ca RET */
}
__attribute__((noinline)) void fn_009b91d0(X86 *RECOMP_CTX c) {
    {   /* 009b91d0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b91d5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b91d0u; recomp_jump(c, 0x9b91d5u); return;
}
__attribute__((noinline)) void fn_009b91d5(X86 *RECOMP_CTX c) {
    wr32(0xae13dcu, (uint32_t)(c->r[0]));  /* 009b91d5 MOV dword ptr [0xae13dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b91da RET */
}
__attribute__((noinline)) void fn_009b91e0(X86 *RECOMP_CTX c) {
    {   /* 009b91e0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b91e5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b91e0u; recomp_jump(c, 0x9b91e5u); return;
}
__attribute__((noinline)) void fn_009b91e5(X86 *RECOMP_CTX c) {
    wr32(0xae13f4u, (uint32_t)(c->r[0]));  /* 009b91e5 MOV dword ptr [0xae13f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b91ea RET */
}
__attribute__((noinline)) void fn_009b91f0(X86 *RECOMP_CTX c) {
    {   /* 009b91f0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b91f5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b91f0u; recomp_jump(c, 0x9b91f5u); return;
}
__attribute__((noinline)) void fn_009b91f5(X86 *RECOMP_CTX c) {
    wr32(0xae13f0u, (uint32_t)(c->r[0]));  /* 009b91f5 MOV dword ptr [0xae13f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b91fa RET */
}
__attribute__((noinline)) void fn_009b9200(X86 *RECOMP_CTX c) {
    {   /* 009b9200 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9205u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b9200u; recomp_jump(c, 0x9b9205u); return;
}
__attribute__((noinline)) void fn_009b9205(X86 *RECOMP_CTX c) {
    wr32(0xae1408u, (uint32_t)(c->r[0]));  /* 009b9205 MOV dword ptr [0xae1408],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b920a RET */
}
__attribute__((noinline)) void fn_009b9210(X86 *RECOMP_CTX c) {
    {   /* 009b9210 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9215u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b9210u; recomp_jump(c, 0x9b9215u); return;
}
__attribute__((noinline)) void fn_009b9215(X86 *RECOMP_CTX c) {
    wr32(0xae13ecu, (uint32_t)(c->r[0]));  /* 009b9215 MOV dword ptr [0xae13ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b921a RET */
}
__attribute__((noinline)) void fn_009b9220(X86 *RECOMP_CTX c) {
    {   /* 009b9220 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9225u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b9220u; recomp_jump(c, 0x9b9225u); return;
}
__attribute__((noinline)) void fn_009b9225(X86 *RECOMP_CTX c) {
    wr32(0xae13d0u, (uint32_t)(c->r[0]));  /* 009b9225 MOV dword ptr [0xae13d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b922a RET */
}
__attribute__((noinline)) void fn_009b9230(X86 *RECOMP_CTX c) {
    {   /* 009b9230 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9235u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b9230u; recomp_jump(c, 0x9b9235u); return;
}
__attribute__((noinline)) void fn_009b9235(X86 *RECOMP_CTX c) {
    wr32(0xae1410u, (uint32_t)(c->r[0]));  /* 009b9235 MOV dword ptr [0xae1410],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b923a RET */
}
__attribute__((noinline)) void fn_009b9240(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae1418u;  /* 009b9240 MOV ECX,0xae1418 */
    c->eip = 0x9b9245u; recomp_jump(c, 0x6f0c20u); return;  /* 009b9245 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b9250(X86 *RECOMP_CTX c) {
    {   /* 009b9250 PUSH 0xa2500c */
        uint32_t v_ = 0xa2500cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9255 PUSH 0xa24ff8 */
        uint32_t v_ = 0xa24ff8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1424u;  /* 009b925a MOV ECX,0xae1424 */
    {   /* 009b925f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9264u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9b925fu; recomp_jump(c, 0x9b9264u); return;
}
__attribute__((noinline)) void fn_009b9264(X86 *RECOMP_CTX c) {
    {   /* 009b9264 PUSH 0x9e7f30 */
        uint32_t v_ = 0x9e7f30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9269 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b926eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9269u; recomp_jump(c, 0x9b926eu); return;
}
__attribute__((noinline)) void fn_009b926e(X86 *RECOMP_CTX c) {
    {   /* 009b926e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b926f RET */
}
__attribute__((noinline)) void fn_009b9270(X86 *RECOMP_CTX c) {
    {   /* 009b9270 PUSH 0xa25044 */
        uint32_t v_ = 0xa25044u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9275 PUSH 0xa25030 */
        uint32_t v_ = 0xa25030u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae142cu;  /* 009b927a MOV ECX,0xae142c */
    {   /* 009b927f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9284u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9b927fu; recomp_jump(c, 0x9b9284u); return;
}
__attribute__((noinline)) void fn_009b9284(X86 *RECOMP_CTX c) {
    {   /* 009b9284 PUSH 0x9e7f40 */
        uint32_t v_ = 0x9e7f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9289 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b928eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9289u; recomp_jump(c, 0x9b928eu); return;
}
__attribute__((noinline)) void fn_009b928e(X86 *RECOMP_CTX c) {
    {   /* 009b928e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b928f RET */
}
__attribute__((noinline)) void fn_009b9290(X86 *RECOMP_CTX c) {
    {   /* 009b9290 PUSH 0xa2507c */
        uint32_t v_ = 0xa2507cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9295 PUSH 0xa25068 */
        uint32_t v_ = 0xa25068u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae13f8u;  /* 009b929a MOV ECX,0xae13f8 */
    {   /* 009b929f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b92a4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9b929fu; recomp_jump(c, 0x9b92a4u); return;
}
__attribute__((noinline)) void fn_009b92a4(X86 *RECOMP_CTX c) {
    {   /* 009b92a4 PUSH 0x9e7f50 */
        uint32_t v_ = 0x9e7f50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b92a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b92aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b92a9u; recomp_jump(c, 0x9b92aeu); return;
}
__attribute__((noinline)) void fn_009b92ae(X86 *RECOMP_CTX c) {
    {   /* 009b92ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b92af RET */
}
__attribute__((noinline)) void fn_009b92b0(X86 *RECOMP_CTX c) {
    {   /* 009b92b0 PUSH 0xa250b4 */
        uint32_t v_ = 0xa250b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b92b5 PUSH 0xa250a0 */
        uint32_t v_ = 0xa250a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae13e0u;  /* 009b92ba MOV ECX,0xae13e0 */
    {   /* 009b92bf CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b92c4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9b92bfu; recomp_jump(c, 0x9b92c4u); return;
}
__attribute__((noinline)) void fn_009b92c4(X86 *RECOMP_CTX c) {
    {   /* 009b92c4 PUSH 0x9e7f60 */
        uint32_t v_ = 0x9e7f60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b92c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b92ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b92c9u; recomp_jump(c, 0x9b92ceu); return;
}
__attribute__((noinline)) void fn_009b92ce(X86 *RECOMP_CTX c) {
    {   /* 009b92ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b92cf RET */
}
__attribute__((noinline)) void fn_009b92d0(X86 *RECOMP_CTX c) {
    {   /* 009b92d0 PUSH 0xa250e4 */
        uint32_t v_ = 0xa250e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b92d5 PUSH 0xa250d0 */
        uint32_t v_ = 0xa250d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1400u;  /* 009b92da MOV ECX,0xae1400 */
    {   /* 009b92df CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b92e4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9b92dfu; recomp_jump(c, 0x9b92e4u); return;
}
__attribute__((noinline)) void fn_009b92e4(X86 *RECOMP_CTX c) {
    {   /* 009b92e4 PUSH 0x9e7f70 */
        uint32_t v_ = 0x9e7f70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b92e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b92eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b92e9u; recomp_jump(c, 0x9b92eeu); return;
}
__attribute__((noinline)) void fn_009b92ee(X86 *RECOMP_CTX c) {
    {   /* 009b92ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b92ef RET */
}
__attribute__((noinline)) void fn_009b92f0(X86 *RECOMP_CTX c) {
    {   /* 009b92f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b92f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b92f0u; recomp_jump(c, 0x9b92f5u); return;
}
__attribute__((noinline)) void fn_009b92f5(X86 *RECOMP_CTX c) {
    wr32(0xae1478u, (uint32_t)(c->r[0]));  /* 009b92f5 MOV dword ptr [0xae1478],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b92fa RET */
}
__attribute__((noinline)) void fn_009b9300(X86 *RECOMP_CTX c) {
    {   /* 009b9300 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9305u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b9300u; recomp_jump(c, 0x9b9305u); return;
}
__attribute__((noinline)) void fn_009b9305(X86 *RECOMP_CTX c) {
    wr32(0xae145cu, (uint32_t)(c->r[0]));  /* 009b9305 MOV dword ptr [0xae145c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b930a RET */
}
__attribute__((noinline)) void fn_009b9310(X86 *RECOMP_CTX c) {
    {   /* 009b9310 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9315u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b9310u; recomp_jump(c, 0x9b9315u); return;
}
__attribute__((noinline)) void fn_009b9315(X86 *RECOMP_CTX c) {
    wr32(0xae1474u, (uint32_t)(c->r[0]));  /* 009b9315 MOV dword ptr [0xae1474],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b931a RET */
}
__attribute__((noinline)) void fn_009b9320(X86 *RECOMP_CTX c) {
    {   /* 009b9320 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9325u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b9320u; recomp_jump(c, 0x9b9325u); return;
}
__attribute__((noinline)) void fn_009b9325(X86 *RECOMP_CTX c) {
    wr32(0xae14ccu, (uint32_t)(c->r[0]));  /* 009b9325 MOV dword ptr [0xae14cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b932a RET */
}
__attribute__((noinline)) void fn_009b9330(X86 *RECOMP_CTX c) {
    {   /* 009b9330 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9335u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b9330u; recomp_jump(c, 0x9b9335u); return;
}
__attribute__((noinline)) void fn_009b9335(X86 *RECOMP_CTX c) {
    wr32(0xae1498u, (uint32_t)(c->r[0]));  /* 009b9335 MOV dword ptr [0xae1498],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b933a RET */
}
__attribute__((noinline)) void fn_009b9340(X86 *RECOMP_CTX c) {
    {   /* 009b9340 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9345u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b9340u; recomp_jump(c, 0x9b9345u); return;
}
__attribute__((noinline)) void fn_009b9345(X86 *RECOMP_CTX c) {
    wr32(0xae1458u, (uint32_t)(c->r[0]));  /* 009b9345 MOV dword ptr [0xae1458],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b934a RET */
}
__attribute__((noinline)) void fn_009b9350(X86 *RECOMP_CTX c) {
    {   /* 009b9350 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9355u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b9350u; recomp_jump(c, 0x9b9355u); return;
}
__attribute__((noinline)) void fn_009b9355(X86 *RECOMP_CTX c) {
    wr32(0xae14e0u, (uint32_t)(c->r[0]));  /* 009b9355 MOV dword ptr [0xae14e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b935a RET */
}
__attribute__((noinline)) void fn_009b9360(X86 *RECOMP_CTX c) {
    {   /* 009b9360 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9365u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b9360u; recomp_jump(c, 0x9b9365u); return;
}
__attribute__((noinline)) void fn_009b9365(X86 *RECOMP_CTX c) {
    wr32(0xae1464u, (uint32_t)(c->r[0]));  /* 009b9365 MOV dword ptr [0xae1464],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b936a RET */
}
__attribute__((noinline)) void fn_009b9370(X86 *RECOMP_CTX c) {
    {   /* 009b9370 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9375u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b9370u; recomp_jump(c, 0x9b9375u); return;
}
__attribute__((noinline)) void fn_009b9375(X86 *RECOMP_CTX c) {
    wr32(0xae146cu, (uint32_t)(c->r[0]));  /* 009b9375 MOV dword ptr [0xae146c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b937a RET */
}
__attribute__((noinline)) void fn_009b9380(X86 *RECOMP_CTX c) {
    {   /* 009b9380 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9385u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b9380u; recomp_jump(c, 0x9b9385u); return;
}
__attribute__((noinline)) void fn_009b9385(X86 *RECOMP_CTX c) {
    wr32(0xae14ecu, (uint32_t)(c->r[0]));  /* 009b9385 MOV dword ptr [0xae14ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b938a RET */
}
__attribute__((noinline)) void fn_009b9390(X86 *RECOMP_CTX c) {
    {   /* 009b9390 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9395u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b9390u; recomp_jump(c, 0x9b9395u); return;
}
__attribute__((noinline)) void fn_009b9395(X86 *RECOMP_CTX c) {
    wr32(0xae14c4u, (uint32_t)(c->r[0]));  /* 009b9395 MOV dword ptr [0xae14c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b939a RET */
}
__attribute__((noinline)) void fn_009b93a0(X86 *RECOMP_CTX c) {
    {   /* 009b93a0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b93a5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b93a0u; recomp_jump(c, 0x9b93a5u); return;
}
__attribute__((noinline)) void fn_009b93a5(X86 *RECOMP_CTX c) {
    wr32(0xae1468u, (uint32_t)(c->r[0]));  /* 009b93a5 MOV dword ptr [0xae1468],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b93aa RET */
}
__attribute__((noinline)) void fn_009b93b0(X86 *RECOMP_CTX c) {
    {   /* 009b93b0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b93b5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b93b0u; recomp_jump(c, 0x9b93b5u); return;
}
__attribute__((noinline)) void fn_009b93b5(X86 *RECOMP_CTX c) {
    wr32(0xae14dcu, (uint32_t)(c->r[0]));  /* 009b93b5 MOV dword ptr [0xae14dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b93ba RET */
}
__attribute__((noinline)) void fn_009b93c0(X86 *RECOMP_CTX c) {
    {   /* 009b93c0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b93c5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b93c0u; recomp_jump(c, 0x9b93c5u); return;
}
__attribute__((noinline)) void fn_009b93c5(X86 *RECOMP_CTX c) {
    wr32(0xae1460u, (uint32_t)(c->r[0]));  /* 009b93c5 MOV dword ptr [0xae1460],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b93ca RET */
}
__attribute__((noinline)) void fn_009b93d0(X86 *RECOMP_CTX c) {
    {   /* 009b93d0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b93d5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b93d0u; recomp_jump(c, 0x9b93d5u); return;
}
__attribute__((noinline)) void fn_009b93d5(X86 *RECOMP_CTX c) {
    wr32(0xae1484u, (uint32_t)(c->r[0]));  /* 009b93d5 MOV dword ptr [0xae1484],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b93da RET */
}
__attribute__((noinline)) void fn_009b93e0(X86 *RECOMP_CTX c) {
    {   /* 009b93e0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b93e5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b93e0u; recomp_jump(c, 0x9b93e5u); return;
}
__attribute__((noinline)) void fn_009b93e5(X86 *RECOMP_CTX c) {
    wr32(0xae14a4u, (uint32_t)(c->r[0]));  /* 009b93e5 MOV dword ptr [0xae14a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b93ea RET */
}
__attribute__((noinline)) void fn_009b93f0(X86 *RECOMP_CTX c) {
    {   /* 009b93f0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b93f5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b93f0u; recomp_jump(c, 0x9b93f5u); return;
}
__attribute__((noinline)) void fn_009b93f5(X86 *RECOMP_CTX c) {
    wr32(0xae14a0u, (uint32_t)(c->r[0]));  /* 009b93f5 MOV dword ptr [0xae14a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b93fa RET */
}
__attribute__((noinline)) void fn_009b9400(X86 *RECOMP_CTX c) {
    {   /* 009b9400 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9405u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b9400u; recomp_jump(c, 0x9b9405u); return;
}
__attribute__((noinline)) void fn_009b9405(X86 *RECOMP_CTX c) {
    wr32(0xae14c0u, (uint32_t)(c->r[0]));  /* 009b9405 MOV dword ptr [0xae14c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b940a RET */
}
__attribute__((noinline)) void fn_009b9410(X86 *RECOMP_CTX c) {
    {   /* 009b9410 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9415u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b9410u; recomp_jump(c, 0x9b9415u); return;
}
__attribute__((noinline)) void fn_009b9415(X86 *RECOMP_CTX c) {
    wr32(0xae149cu, (uint32_t)(c->r[0]));  /* 009b9415 MOV dword ptr [0xae149c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b941a RET */
}
__attribute__((noinline)) void fn_009b9420(X86 *RECOMP_CTX c) {
    {   /* 009b9420 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9425u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b9420u; recomp_jump(c, 0x9b9425u); return;
}
__attribute__((noinline)) void fn_009b9425(X86 *RECOMP_CTX c) {
    wr32(0xae1470u, (uint32_t)(c->r[0]));  /* 009b9425 MOV dword ptr [0xae1470],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b942a RET */
}
__attribute__((noinline)) void fn_009b9430(X86 *RECOMP_CTX c) {
    {   /* 009b9430 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9435u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b9430u; recomp_jump(c, 0x9b9435u); return;
}
__attribute__((noinline)) void fn_009b9435(X86 *RECOMP_CTX c) {
    wr32(0xae14c8u, (uint32_t)(c->r[0]));  /* 009b9435 MOV dword ptr [0xae14c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b943a RET */
}
__attribute__((noinline)) void fn_009b9440(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae14d8u;  /* 009b9440 MOV ECX,0xae14d8 */
    c->eip = 0x9b9445u; recomp_jump(c, 0x6f0c20u); return;  /* 009b9445 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b9450(X86 *RECOMP_CTX c) {
    {   /* 009b9450 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9452 PUSH 0xa2510c */
        uint32_t v_ = 0xa2510cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae14a8u;  /* 009b9457 MOV ECX,0xae14a8 */
    {   /* 009b945c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9461u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b945cu; recomp_jump(c, 0x9b9461u); return;
}
__attribute__((noinline)) void fn_009b9461(X86 *RECOMP_CTX c) {
    {   /* 009b9461 PUSH 0x9e7f80 */
        uint32_t v_ = 0x9e7f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9466 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b946bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9466u; recomp_jump(c, 0x9b946bu); return;
}
__attribute__((noinline)) void fn_009b946b(X86 *RECOMP_CTX c) {
    {   /* 009b946b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b946c RET */
}
__attribute__((noinline)) void fn_009b9470(X86 *RECOMP_CTX c) {
    {   /* 009b9470 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9472 PUSH 0xa25128 */
        uint32_t v_ = 0xa25128u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1488u;  /* 009b9477 MOV ECX,0xae1488 */
    {   /* 009b947c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9481u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b947cu; recomp_jump(c, 0x9b9481u); return;
}
__attribute__((noinline)) void fn_009b9481(X86 *RECOMP_CTX c) {
    {   /* 009b9481 PUSH 0x9e7f90 */
        uint32_t v_ = 0x9e7f90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9486 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b948bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9486u; recomp_jump(c, 0x9b948bu); return;
}
__attribute__((noinline)) void fn_009b948b(X86 *RECOMP_CTX c) {
    {   /* 009b948b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b948c RET */
}
__attribute__((noinline)) void fn_009b9490(X86 *RECOMP_CTX c) {
    {   /* 009b9490 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9492 PUSH 0xa25144 */
        uint32_t v_ = 0xa25144u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae14e4u;  /* 009b9497 MOV ECX,0xae14e4 */
    {   /* 009b949c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b94a1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b949cu; recomp_jump(c, 0x9b94a1u); return;
}
__attribute__((noinline)) void fn_009b94a1(X86 *RECOMP_CTX c) {
    {   /* 009b94a1 PUSH 0x9e7fa0 */
        uint32_t v_ = 0x9e7fa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b94a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b94abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b94a6u; recomp_jump(c, 0x9b94abu); return;
}
__attribute__((noinline)) void fn_009b94ab(X86 *RECOMP_CTX c) {
    {   /* 009b94ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b94ac RET */
}
__attribute__((noinline)) void fn_009b94b0(X86 *RECOMP_CTX c) {
    {   /* 009b94b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b94b2 PUSH 0xa25158 */
        uint32_t v_ = 0xa25158u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae14b8u;  /* 009b94b7 MOV ECX,0xae14b8 */
    {   /* 009b94bc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b94c1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b94bcu; recomp_jump(c, 0x9b94c1u); return;
}
__attribute__((noinline)) void fn_009b94c1(X86 *RECOMP_CTX c) {
    {   /* 009b94c1 PUSH 0x9e7fb0 */
        uint32_t v_ = 0x9e7fb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b94c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b94cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b94c6u; recomp_jump(c, 0x9b94cbu); return;
}
__attribute__((noinline)) void fn_009b94cb(X86 *RECOMP_CTX c) {
    {   /* 009b94cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b94cc RET */
}
__attribute__((noinline)) void fn_009b94d0(X86 *RECOMP_CTX c) {
    {   /* 009b94d0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b94d2 PUSH 0xa25170 */
        uint32_t v_ = 0xa25170u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae147cu;  /* 009b94d7 MOV ECX,0xae147c */
    {   /* 009b94dc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b94e1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b94dcu; recomp_jump(c, 0x9b94e1u); return;
}
__attribute__((noinline)) void fn_009b94e1(X86 *RECOMP_CTX c) {
    {   /* 009b94e1 PUSH 0x9e7fc0 */
        uint32_t v_ = 0x9e7fc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b94e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b94ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b94e6u; recomp_jump(c, 0x9b94ebu); return;
}
__attribute__((noinline)) void fn_009b94eb(X86 *RECOMP_CTX c) {
    {   /* 009b94eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b94ec RET */
}
__attribute__((noinline)) void fn_009b94f0(X86 *RECOMP_CTX c) {
    {   /* 009b94f0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b94f2 PUSH 0xa25188 */
        uint32_t v_ = 0xa25188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1490u;  /* 009b94f7 MOV ECX,0xae1490 */
    {   /* 009b94fc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9501u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b94fcu; recomp_jump(c, 0x9b9501u); return;
}
__attribute__((noinline)) void fn_009b9501(X86 *RECOMP_CTX c) {
    {   /* 009b9501 PUSH 0x9e7fd0 */
        uint32_t v_ = 0x9e7fd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9506 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b950bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9506u; recomp_jump(c, 0x9b950bu); return;
}
__attribute__((noinline)) void fn_009b950b(X86 *RECOMP_CTX c) {
    {   /* 009b950b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b950c RET */
}
__attribute__((noinline)) void fn_009b9510(X86 *RECOMP_CTX c) {
    {   /* 009b9510 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9512 PUSH 0xa251a0 */
        uint32_t v_ = 0xa251a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae14b0u;  /* 009b9517 MOV ECX,0xae14b0 */
    {   /* 009b951c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9521u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b951cu; recomp_jump(c, 0x9b9521u); return;
}
__attribute__((noinline)) void fn_009b9521(X86 *RECOMP_CTX c) {
    {   /* 009b9521 PUSH 0x9e7fe0 */
        uint32_t v_ = 0x9e7fe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9526 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b952bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9526u; recomp_jump(c, 0x9b952bu); return;
}
__attribute__((noinline)) void fn_009b952b(X86 *RECOMP_CTX c) {
    {   /* 009b952b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b952c RET */
}
__attribute__((noinline)) void fn_009b9530(X86 *RECOMP_CTX c) {
    {   /* 009b9530 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9532 PUSH 0xa251c8 */
        uint32_t v_ = 0xa251c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae14d0u;  /* 009b9537 MOV ECX,0xae14d0 */
    {   /* 009b953c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9541u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b953cu; recomp_jump(c, 0x9b9541u); return;
}
__attribute__((noinline)) void fn_009b9541(X86 *RECOMP_CTX c) {
    {   /* 009b9541 PUSH 0x9e7ff0 */
        uint32_t v_ = 0x9e7ff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9546 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b954bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9546u; recomp_jump(c, 0x9b954bu); return;
}
__attribute__((noinline)) void fn_009b954b(X86 *RECOMP_CTX c) {
    {   /* 009b954b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b954c RET */
}
__attribute__((noinline)) void fn_009b9550(X86 *RECOMP_CTX c) {
    {   /* 009b9550 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9555u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b9550u; recomp_jump(c, 0x9b9555u); return;
}
__attribute__((noinline)) void fn_009b9555(X86 *RECOMP_CTX c) {
    wr32(0xae1530u, (uint32_t)(c->r[0]));  /* 009b9555 MOV dword ptr [0xae1530],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b955a RET */
}
__attribute__((noinline)) void fn_009b9560(X86 *RECOMP_CTX c) {
    {   /* 009b9560 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9565u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b9560u; recomp_jump(c, 0x9b9565u); return;
}
__attribute__((noinline)) void fn_009b9565(X86 *RECOMP_CTX c) {
    wr32(0xae150cu, (uint32_t)(c->r[0]));  /* 009b9565 MOV dword ptr [0xae150c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b956a RET */
}
__attribute__((noinline)) void fn_009b9570(X86 *RECOMP_CTX c) {
    {   /* 009b9570 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9575u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b9570u; recomp_jump(c, 0x9b9575u); return;
}
__attribute__((noinline)) void fn_009b9575(X86 *RECOMP_CTX c) {
    wr32(0xae152cu, (uint32_t)(c->r[0]));  /* 009b9575 MOV dword ptr [0xae152c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b957a RET */
}
__attribute__((noinline)) void fn_009b9580(X86 *RECOMP_CTX c) {
    {   /* 009b9580 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9585u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b9580u; recomp_jump(c, 0x9b9585u); return;
}
__attribute__((noinline)) void fn_009b9585(X86 *RECOMP_CTX c) {
    wr32(0xae15d4u, (uint32_t)(c->r[0]));  /* 009b9585 MOV dword ptr [0xae15d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b958a RET */
}
__attribute__((noinline)) void fn_009b9590(X86 *RECOMP_CTX c) {
    {   /* 009b9590 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9595u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b9590u; recomp_jump(c, 0x9b9595u); return;
}
__attribute__((noinline)) void fn_009b9595(X86 *RECOMP_CTX c) {
    wr32(0xae1588u, (uint32_t)(c->r[0]));  /* 009b9595 MOV dword ptr [0xae1588],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b959a RET */
}
__attribute__((noinline)) void fn_009b95a0(X86 *RECOMP_CTX c) {
    {   /* 009b95a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b95a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b95a0u; recomp_jump(c, 0x9b95a5u); return;
}
__attribute__((noinline)) void fn_009b95a5(X86 *RECOMP_CTX c) {
    wr32(0xae1508u, (uint32_t)(c->r[0]));  /* 009b95a5 MOV dword ptr [0xae1508],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b95aa RET */
}
__attribute__((noinline)) void fn_009b95b0(X86 *RECOMP_CTX c) {
    {   /* 009b95b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b95b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b95b0u; recomp_jump(c, 0x9b95b5u); return;
}
__attribute__((noinline)) void fn_009b95b5(X86 *RECOMP_CTX c) {
    wr32(0xae15e8u, (uint32_t)(c->r[0]));  /* 009b95b5 MOV dword ptr [0xae15e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b95ba RET */
}
__attribute__((noinline)) void fn_009b95c0(X86 *RECOMP_CTX c) {
    {   /* 009b95c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b95c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b95c0u; recomp_jump(c, 0x9b95c5u); return;
}
__attribute__((noinline)) void fn_009b95c5(X86 *RECOMP_CTX c) {
    wr32(0xae1514u, (uint32_t)(c->r[0]));  /* 009b95c5 MOV dword ptr [0xae1514],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b95ca RET */
}
__attribute__((noinline)) void fn_009b95d0(X86 *RECOMP_CTX c) {
    {   /* 009b95d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b95d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b95d0u; recomp_jump(c, 0x9b95d5u); return;
}
__attribute__((noinline)) void fn_009b95d5(X86 *RECOMP_CTX c) {
    wr32(0xae151cu, (uint32_t)(c->r[0]));  /* 009b95d5 MOV dword ptr [0xae151c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b95da RET */
}
__attribute__((noinline)) void fn_009b95e0(X86 *RECOMP_CTX c) {
    {   /* 009b95e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b95e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b95e0u; recomp_jump(c, 0x9b95e5u); return;
}
__attribute__((noinline)) void fn_009b95e5(X86 *RECOMP_CTX c) {
    wr32(0xae15ecu, (uint32_t)(c->r[0]));  /* 009b95e5 MOV dword ptr [0xae15ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b95ea RET */
}
__attribute__((noinline)) void fn_009b95f0(X86 *RECOMP_CTX c) {
    {   /* 009b95f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b95f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b95f0u; recomp_jump(c, 0x9b95f5u); return;
}
__attribute__((noinline)) void fn_009b95f5(X86 *RECOMP_CTX c) {
    wr32(0xae15ccu, (uint32_t)(c->r[0]));  /* 009b95f5 MOV dword ptr [0xae15cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b95fa RET */
}
__attribute__((noinline)) void fn_009b9600(X86 *RECOMP_CTX c) {
    {   /* 009b9600 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9605u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b9600u; recomp_jump(c, 0x9b9605u); return;
}
__attribute__((noinline)) void fn_009b9605(X86 *RECOMP_CTX c) {
    wr32(0xae1518u, (uint32_t)(c->r[0]));  /* 009b9605 MOV dword ptr [0xae1518],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b960a RET */
}
__attribute__((noinline)) void fn_009b9610(X86 *RECOMP_CTX c) {
    {   /* 009b9610 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9615u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b9610u; recomp_jump(c, 0x9b9615u); return;
}
__attribute__((noinline)) void fn_009b9615(X86 *RECOMP_CTX c) {
    wr32(0xae15e4u, (uint32_t)(c->r[0]));  /* 009b9615 MOV dword ptr [0xae15e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b961a RET */
}
__attribute__((noinline)) void fn_009b9620(X86 *RECOMP_CTX c) {
    {   /* 009b9620 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9625u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b9620u; recomp_jump(c, 0x9b9625u); return;
}
__attribute__((noinline)) void fn_009b9625(X86 *RECOMP_CTX c) {
    wr32(0xae1510u, (uint32_t)(c->r[0]));  /* 009b9625 MOV dword ptr [0xae1510],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b962a RET */
}
__attribute__((noinline)) void fn_009b9630(X86 *RECOMP_CTX c) {
    {   /* 009b9630 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9635u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b9630u; recomp_jump(c, 0x9b9635u); return;
}
__attribute__((noinline)) void fn_009b9635(X86 *RECOMP_CTX c) {
    wr32(0xae1544u, (uint32_t)(c->r[0]));  /* 009b9635 MOV dword ptr [0xae1544],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b963a RET */
}
__attribute__((noinline)) void fn_009b9640(X86 *RECOMP_CTX c) {
    {   /* 009b9640 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9645u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b9640u; recomp_jump(c, 0x9b9645u); return;
}
__attribute__((noinline)) void fn_009b9645(X86 *RECOMP_CTX c) {
    wr32(0xae15a4u, (uint32_t)(c->r[0]));  /* 009b9645 MOV dword ptr [0xae15a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b964a RET */
}
__attribute__((noinline)) void fn_009b9650(X86 *RECOMP_CTX c) {
    {   /* 009b9650 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9655u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b9650u; recomp_jump(c, 0x9b9655u); return;
}
__attribute__((noinline)) void fn_009b9655(X86 *RECOMP_CTX c) {
    wr32(0xae15a0u, (uint32_t)(c->r[0]));  /* 009b9655 MOV dword ptr [0xae15a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b965a RET */
}
__attribute__((noinline)) void fn_009b9660(X86 *RECOMP_CTX c) {
    {   /* 009b9660 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9665u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b9660u; recomp_jump(c, 0x9b9665u); return;
}
__attribute__((noinline)) void fn_009b9665(X86 *RECOMP_CTX c) {
    wr32(0xae15c8u, (uint32_t)(c->r[0]));  /* 009b9665 MOV dword ptr [0xae15c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b966a RET */
}
__attribute__((noinline)) void fn_009b9670(X86 *RECOMP_CTX c) {
    {   /* 009b9670 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9675u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b9670u; recomp_jump(c, 0x9b9675u); return;
}
__attribute__((noinline)) void fn_009b9675(X86 *RECOMP_CTX c) {
    wr32(0xae1594u, (uint32_t)(c->r[0]));  /* 009b9675 MOV dword ptr [0xae1594],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b967a RET */
}
__attribute__((noinline)) void fn_009b9680(X86 *RECOMP_CTX c) {
    {   /* 009b9680 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9685u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b9680u; recomp_jump(c, 0x9b9685u); return;
}
__attribute__((noinline)) void fn_009b9685(X86 *RECOMP_CTX c) {
    wr32(0xae1520u, (uint32_t)(c->r[0]));  /* 009b9685 MOV dword ptr [0xae1520],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b968a RET */
}
__attribute__((noinline)) void fn_009b9690(X86 *RECOMP_CTX c) {
    {   /* 009b9690 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9695u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b9690u; recomp_jump(c, 0x9b9695u); return;
}
__attribute__((noinline)) void fn_009b9695(X86 *RECOMP_CTX c) {
    wr32(0xae15d0u, (uint32_t)(c->r[0]));  /* 009b9695 MOV dword ptr [0xae15d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b969a RET */
}
__attribute__((noinline)) void fn_009b96a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae15e0u;  /* 009b96a0 MOV ECX,0xae15e0 */
    c->eip = 0x9b96a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009b96a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b96b0(X86 *RECOMP_CTX c) {
    {   /* 009b96b0 PUSH 0x399d4952 */
        uint32_t v_ = 0x399d4952u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b96b5 PUSH 0xa258bc */
        uint32_t v_ = 0xa258bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae15b8u;  /* 009b96ba MOV ECX,0xae15b8 */
    {   /* 009b96bf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b96c4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b96bfu; recomp_jump(c, 0x9b96c4u); return;
}
__attribute__((noinline)) void fn_009b96c4(X86 *RECOMP_CTX c) {
    {   /* 009b96c4 PUSH 0x9e8000 */
        uint32_t v_ = 0x9e8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b96c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b96ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b96c9u; recomp_jump(c, 0x9b96ceu); return;
}
__attribute__((noinline)) void fn_009b96ce(X86 *RECOMP_CTX c) {
    {   /* 009b96ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b96cf RET */
}
__attribute__((noinline)) void fn_009b96d0(X86 *RECOMP_CTX c) {
    {   /* 009b96d0 PUSH 0x3a98 */
        uint32_t v_ = 0x3a98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b96d5 PUSH 0xa258dc */
        uint32_t v_ = 0xa258dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1560u;  /* 009b96da MOV ECX,0xae1560 */
    {   /* 009b96df CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b96e4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b96dfu; recomp_jump(c, 0x9b96e4u); return;
}
__attribute__((noinline)) void fn_009b96e4(X86 *RECOMP_CTX c) {
    {   /* 009b96e4 PUSH 0x9e8010 */
        uint32_t v_ = 0x9e8010u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b96e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b96eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b96e9u; recomp_jump(c, 0x9b96eeu); return;
}
__attribute__((noinline)) void fn_009b96ee(X86 *RECOMP_CTX c) {
    {   /* 009b96ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b96ef RET */
}
__attribute__((noinline)) void fn_009b96f0(X86 *RECOMP_CTX c) {
    {   /* 009b96f0 PUSH 0x43960000 */
        uint32_t v_ = 0x43960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b96f5 PUSH 0xa25900 */
        uint32_t v_ = 0xa25900u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1558u;  /* 009b96fa MOV ECX,0xae1558 */
    {   /* 009b96ff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9704u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b96ffu; recomp_jump(c, 0x9b9704u); return;
}
__attribute__((noinline)) void fn_009b9704(X86 *RECOMP_CTX c) {
    {   /* 009b9704 PUSH 0x9e8020 */
        uint32_t v_ = 0x9e8020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9709 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b970eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9709u; recomp_jump(c, 0x9b970eu); return;
}
__attribute__((noinline)) void fn_009b970e(X86 *RECOMP_CTX c) {
    {   /* 009b970e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b970f RET */
}
__attribute__((noinline)) void fn_009b9710(X86 *RECOMP_CTX c) {
    {   /* 009b9710 PUSH 0x43960000 */
        uint32_t v_ = 0x43960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9715 PUSH 0xa25920 */
        uint32_t v_ = 0xa25920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1500u;  /* 009b971a MOV ECX,0xae1500 */
    {   /* 009b971f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9724u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b971fu; recomp_jump(c, 0x9b9724u); return;
}
__attribute__((noinline)) void fn_009b9724(X86 *RECOMP_CTX c) {
    {   /* 009b9724 PUSH 0x9e8030 */
        uint32_t v_ = 0x9e8030u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9729 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b972eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9729u; recomp_jump(c, 0x9b972eu); return;
}
__attribute__((noinline)) void fn_009b972e(X86 *RECOMP_CTX c) {
    {   /* 009b972e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b972f RET */
}
__attribute__((noinline)) void fn_009b9730(X86 *RECOMP_CTX c) {
    {   /* 009b9730 PUSH 0x41800000 */
        uint32_t v_ = 0x41800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9735 PUSH 0xa25944 */
        uint32_t v_ = 0xa25944u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1548u;  /* 009b973a MOV ECX,0xae1548 */
    {   /* 009b973f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9744u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b973fu; recomp_jump(c, 0x9b9744u); return;
}
__attribute__((noinline)) void fn_009b9744(X86 *RECOMP_CTX c) {
    {   /* 009b9744 PUSH 0x9e8040 */
        uint32_t v_ = 0x9e8040u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9749 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b974eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9749u; recomp_jump(c, 0x9b974eu); return;
}
__attribute__((noinline)) void fn_009b974e(X86 *RECOMP_CTX c) {
    {   /* 009b974e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b974f RET */
}
__attribute__((noinline)) void fn_009b9750(X86 *RECOMP_CTX c) {
    {   /* 009b9750 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9752 PUSH 0xa25968 */
        uint32_t v_ = 0xa25968u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1568u;  /* 009b9757 MOV ECX,0xae1568 */
    {   /* 009b975c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9761u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b975cu; recomp_jump(c, 0x9b9761u); return;
}
__attribute__((noinline)) void fn_009b9761(X86 *RECOMP_CTX c) {
    {   /* 009b9761 PUSH 0x9e8050 */
        uint32_t v_ = 0x9e8050u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9766 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b976bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9766u; recomp_jump(c, 0x9b976bu); return;
}
__attribute__((noinline)) void fn_009b976b(X86 *RECOMP_CTX c) {
    {   /* 009b976b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b976c RET */
}
__attribute__((noinline)) void fn_009b9770(X86 *RECOMP_CTX c) {
    {   /* 009b9770 PUSH 0x43fa0000 */
        uint32_t v_ = 0x43fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9775 PUSH 0xa25990 */
        uint32_t v_ = 0xa25990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1534u;  /* 009b977a MOV ECX,0xae1534 */
    {   /* 009b977f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9784u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b977fu; recomp_jump(c, 0x9b9784u); return;
}
__attribute__((noinline)) void fn_009b9784(X86 *RECOMP_CTX c) {
    {   /* 009b9784 PUSH 0x9e8060 */
        uint32_t v_ = 0x9e8060u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9789 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b978eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9789u; recomp_jump(c, 0x9b978eu); return;
}
__attribute__((noinline)) void fn_009b978e(X86 *RECOMP_CTX c) {
    {   /* 009b978e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b978f RET */
}
__attribute__((noinline)) void fn_009b9790(X86 *RECOMP_CTX c) {
    {   /* 009b9790 PUSH 0x42480000 */
        uint32_t v_ = 0x42480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9795 PUSH 0xa259ac */
        uint32_t v_ = 0xa259acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1598u;  /* 009b979a MOV ECX,0xae1598 */
    {   /* 009b979f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b97a4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b979fu; recomp_jump(c, 0x9b97a4u); return;
}
__attribute__((noinline)) void fn_009b97a4(X86 *RECOMP_CTX c) {
    {   /* 009b97a4 PUSH 0x9e8070 */
        uint32_t v_ = 0x9e8070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b97a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b97aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b97a9u; recomp_jump(c, 0x9b97aeu); return;
}
__attribute__((noinline)) void fn_009b97ae(X86 *RECOMP_CTX c) {
    {   /* 009b97ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b97af RET */
}
__attribute__((noinline)) void fn_009b97b0(X86 *RECOMP_CTX c) {
    {   /* 009b97b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b97b2 PUSH 0xa259cc */
        uint32_t v_ = 0xa259ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1570u;  /* 009b97b7 MOV ECX,0xae1570 */
    {   /* 009b97bc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b97c1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9b97bcu; recomp_jump(c, 0x9b97c1u); return;
}
__attribute__((noinline)) void fn_009b97c1(X86 *RECOMP_CTX c) {
    {   /* 009b97c1 PUSH 0x9e8080 */
        uint32_t v_ = 0x9e8080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b97c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b97cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b97c6u; recomp_jump(c, 0x9b97cbu); return;
}
__attribute__((noinline)) void fn_009b97cb(X86 *RECOMP_CTX c) {
    {   /* 009b97cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b97cc RET */
}
__attribute__((noinline)) void fn_009b97d0(X86 *RECOMP_CTX c) {
    {   /* 009b97d0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b97d5 PUSH 0xa259e4 */
        uint32_t v_ = 0xa259e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae153cu;  /* 009b97da MOV ECX,0xae153c */
    {   /* 009b97df CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b97e4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b97dfu; recomp_jump(c, 0x9b97e4u); return;
}
__attribute__((noinline)) void fn_009b97e4(X86 *RECOMP_CTX c) {
    {   /* 009b97e4 PUSH 0x9e8090 */
        uint32_t v_ = 0x9e8090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b97e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b97eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b97e9u; recomp_jump(c, 0x9b97eeu); return;
}
__attribute__((noinline)) void fn_009b97ee(X86 *RECOMP_CTX c) {
    {   /* 009b97ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b97ef RET */
}
__attribute__((noinline)) void fn_009b97f0(X86 *RECOMP_CTX c) {
    {   /* 009b97f0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b97f5 PUSH 0xa25a0c */
        uint32_t v_ = 0xa25a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1550u;  /* 009b97fa MOV ECX,0xae1550 */
    {   /* 009b97ff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9804u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b97ffu; recomp_jump(c, 0x9b9804u); return;
}
__attribute__((noinline)) void fn_009b9804(X86 *RECOMP_CTX c) {
    {   /* 009b9804 PUSH 0x9e80a0 */
        uint32_t v_ = 0x9e80a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9809 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b980eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9809u; recomp_jump(c, 0x9b980eu); return;
}
__attribute__((noinline)) void fn_009b980e(X86 *RECOMP_CTX c) {
    {   /* 009b980e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b980f RET */
}
__attribute__((noinline)) void fn_009b9810(X86 *RECOMP_CTX c) {
    {   /* 009b9810 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9815 PUSH 0xa25a34 */
        uint32_t v_ = 0xa25a34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae15a8u;  /* 009b981a MOV ECX,0xae15a8 */
    {   /* 009b981f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9824u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b981fu; recomp_jump(c, 0x9b9824u); return;
}
__attribute__((noinline)) void fn_009b9824(X86 *RECOMP_CTX c) {
    {   /* 009b9824 PUSH 0x9e80b0 */
        uint32_t v_ = 0x9e80b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9829 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b982eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9829u; recomp_jump(c, 0x9b982eu); return;
}
__attribute__((noinline)) void fn_009b982e(X86 *RECOMP_CTX c) {
    {   /* 009b982e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b982f RET */
}
__attribute__((noinline)) void fn_009b9830(X86 *RECOMP_CTX c) {
    {   /* 009b9830 PUSH 0x3f4ccccd */
        uint32_t v_ = 0x3f4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9835 PUSH 0xa25a5c */
        uint32_t v_ = 0xa25a5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1524u;  /* 009b983a MOV ECX,0xae1524 */
    {   /* 009b983f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9844u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b983fu; recomp_jump(c, 0x9b9844u); return;
}
__attribute__((noinline)) void fn_009b9844(X86 *RECOMP_CTX c) {
    {   /* 009b9844 PUSH 0x9e80c0 */
        uint32_t v_ = 0x9e80c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9849 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b984eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9849u; recomp_jump(c, 0x9b984eu); return;
}
__attribute__((noinline)) void fn_009b984e(X86 *RECOMP_CTX c) {
    {   /* 009b984e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b984f RET */
}
__attribute__((noinline)) void fn_009b9850(X86 *RECOMP_CTX c) {
    {   /* 009b9850 PUSH 0x3f4ccccd */
        uint32_t v_ = 0x3f4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9855 PUSH 0xa25a84 */
        uint32_t v_ = 0xa25a84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1580u;  /* 009b985a MOV ECX,0xae1580 */
    {   /* 009b985f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9864u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b985fu; recomp_jump(c, 0x9b9864u); return;
}
__attribute__((noinline)) void fn_009b9864(X86 *RECOMP_CTX c) {
    {   /* 009b9864 PUSH 0x9e80d0 */
        uint32_t v_ = 0x9e80d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9869 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b986eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9869u; recomp_jump(c, 0x9b986eu); return;
}
__attribute__((noinline)) void fn_009b986e(X86 *RECOMP_CTX c) {
    {   /* 009b986e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b986f RET */
}
__attribute__((noinline)) void fn_009b9870(X86 *RECOMP_CTX c) {
    {   /* 009b9870 PUSH 0x3f4ccccd */
        uint32_t v_ = 0x3f4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9875 PUSH 0xa25aac */
        uint32_t v_ = 0xa25aacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae14f8u;  /* 009b987a MOV ECX,0xae14f8 */
    {   /* 009b987f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9884u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b987fu; recomp_jump(c, 0x9b9884u); return;
}
__attribute__((noinline)) void fn_009b9884(X86 *RECOMP_CTX c) {
    {   /* 009b9884 PUSH 0x9e80e0 */
        uint32_t v_ = 0x9e80e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9889 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b988eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9889u; recomp_jump(c, 0x9b988eu); return;
}
__attribute__((noinline)) void fn_009b988e(X86 *RECOMP_CTX c) {
    {   /* 009b988e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b988f RET */
}
__attribute__((noinline)) void fn_009b9890(X86 *RECOMP_CTX c) {
    {   /* 009b9890 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9892 PUSH 0xa25ad4 */
        uint32_t v_ = 0xa25ad4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae15c0u;  /* 009b9897 MOV ECX,0xae15c0 */
    {   /* 009b989c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b98a1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b989cu; recomp_jump(c, 0x9b98a1u); return;
}
__attribute__((noinline)) void fn_009b98a1(X86 *RECOMP_CTX c) {
    {   /* 009b98a1 PUSH 0x9e80f0 */
        uint32_t v_ = 0x9e80f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b98a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b98abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b98a6u; recomp_jump(c, 0x9b98abu); return;
}
__attribute__((noinline)) void fn_009b98ab(X86 *RECOMP_CTX c) {
    {   /* 009b98ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b98ac RET */
}
__attribute__((noinline)) void fn_009b98b0(X86 *RECOMP_CTX c) {
    {   /* 009b98b0 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b98b2 PUSH 0xa25aec */
        uint32_t v_ = 0xa25aecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae15b0u;  /* 009b98b7 MOV ECX,0xae15b0 */
    {   /* 009b98bc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b98c1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b98bcu; recomp_jump(c, 0x9b98c1u); return;
}
__attribute__((noinline)) void fn_009b98c1(X86 *RECOMP_CTX c) {
    {   /* 009b98c1 PUSH 0x9e8100 */
        uint32_t v_ = 0x9e8100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b98c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b98cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b98c6u; recomp_jump(c, 0x9b98cbu); return;
}
__attribute__((noinline)) void fn_009b98cb(X86 *RECOMP_CTX c) {
    {   /* 009b98cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b98cc RET */
}
__attribute__((noinline)) void fn_009b98d0(X86 *RECOMP_CTX c) {
    {   /* 009b98d0 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b98d2 PUSH 0xa25b04 */
        uint32_t v_ = 0xa25b04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae158cu;  /* 009b98d7 MOV ECX,0xae158c */
    {   /* 009b98dc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b98e1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b98dcu; recomp_jump(c, 0x9b98e1u); return;
}
__attribute__((noinline)) void fn_009b98e1(X86 *RECOMP_CTX c) {
    {   /* 009b98e1 PUSH 0x9e8110 */
        uint32_t v_ = 0x9e8110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b98e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b98ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b98e6u; recomp_jump(c, 0x9b98ebu); return;
}
__attribute__((noinline)) void fn_009b98eb(X86 *RECOMP_CTX c) {
    {   /* 009b98eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b98ec RET */
}
__attribute__((noinline)) void fn_009b98f0(X86 *RECOMP_CTX c) {
    {   /* 009b98f0 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b98f2 PUSH 0xa25b20 */
        uint32_t v_ = 0xa25b20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae15d8u;  /* 009b98f7 MOV ECX,0xae15d8 */
    {   /* 009b98fc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9901u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b98fcu; recomp_jump(c, 0x9b9901u); return;
}
__attribute__((noinline)) void fn_009b9901(X86 *RECOMP_CTX c) {
    {   /* 009b9901 PUSH 0x9e8120 */
        uint32_t v_ = 0x9e8120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9906 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b990bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9906u; recomp_jump(c, 0x9b990bu); return;
}
__attribute__((noinline)) void fn_009b990b(X86 *RECOMP_CTX c) {
    {   /* 009b990b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b990c RET */
}
__attribute__((noinline)) void fn_009b9910(X86 *RECOMP_CTX c) {
    {   /* 009b9910 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9915 PUSH 0xa25b3c */
        uint32_t v_ = 0xa25b3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1578u;  /* 009b991a MOV ECX,0xae1578 */
    {   /* 009b991f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9924u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b991fu; recomp_jump(c, 0x9b9924u); return;
}
__attribute__((noinline)) void fn_009b9924(X86 *RECOMP_CTX c) {
    {   /* 009b9924 PUSH 0x9e8130 */
        uint32_t v_ = 0x9e8130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9929 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b992eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9929u; recomp_jump(c, 0x9b992eu); return;
}
__attribute__((noinline)) void fn_009b992e(X86 *RECOMP_CTX c) {
    {   /* 009b992e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b992f RET */
}
__attribute__((noinline)) void fn_009b9930(X86 *RECOMP_CTX c) {
    {   /* 009b9930 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9935u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b9930u; recomp_jump(c, 0x9b9935u); return;
}
__attribute__((noinline)) void fn_009b9935(X86 *RECOMP_CTX c) {
    wr32(0xae1624u, (uint32_t)(c->r[0]));  /* 009b9935 MOV dword ptr [0xae1624],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b993a RET */
}
__attribute__((noinline)) void fn_009b9940(X86 *RECOMP_CTX c) {
    {   /* 009b9940 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9945u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b9940u; recomp_jump(c, 0x9b9945u); return;
}
__attribute__((noinline)) void fn_009b9945(X86 *RECOMP_CTX c) {
    wr32(0xae1608u, (uint32_t)(c->r[0]));  /* 009b9945 MOV dword ptr [0xae1608],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b994a RET */
}
__attribute__((noinline)) void fn_009b9950(X86 *RECOMP_CTX c) {
    {   /* 009b9950 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9955u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b9950u; recomp_jump(c, 0x9b9955u); return;
}
__attribute__((noinline)) void fn_009b9955(X86 *RECOMP_CTX c) {
    wr32(0xae1620u, (uint32_t)(c->r[0]));  /* 009b9955 MOV dword ptr [0xae1620],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b995a RET */
}
__attribute__((noinline)) void fn_009b9960(X86 *RECOMP_CTX c) {
    {   /* 009b9960 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9965u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b9960u; recomp_jump(c, 0x9b9965u); return;
}
__attribute__((noinline)) void fn_009b9965(X86 *RECOMP_CTX c) {
    wr32(0xae1670u, (uint32_t)(c->r[0]));  /* 009b9965 MOV dword ptr [0xae1670],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b996a RET */
}
__attribute__((noinline)) void fn_009b9970(X86 *RECOMP_CTX c) {
    {   /* 009b9970 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9975u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b9970u; recomp_jump(c, 0x9b9975u); return;
}
__attribute__((noinline)) void fn_009b9975(X86 *RECOMP_CTX c) {
    wr32(0xae1640u, (uint32_t)(c->r[0]));  /* 009b9975 MOV dword ptr [0xae1640],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b997a RET */
}
__attribute__((noinline)) void fn_009b9980(X86 *RECOMP_CTX c) {
    {   /* 009b9980 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9985u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b9980u; recomp_jump(c, 0x9b9985u); return;
}
__attribute__((noinline)) void fn_009b9985(X86 *RECOMP_CTX c) {
    wr32(0xae1604u, (uint32_t)(c->r[0]));  /* 009b9985 MOV dword ptr [0xae1604],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b998a RET */
}
__attribute__((noinline)) void fn_009b9990(X86 *RECOMP_CTX c) {
    {   /* 009b9990 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9995u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b9990u; recomp_jump(c, 0x9b9995u); return;
}
__attribute__((noinline)) void fn_009b9995(X86 *RECOMP_CTX c) {
    wr32(0xae167cu, (uint32_t)(c->r[0]));  /* 009b9995 MOV dword ptr [0xae167c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b999a RET */
}
__attribute__((noinline)) void fn_009b99a0(X86 *RECOMP_CTX c) {
    {   /* 009b99a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b99a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b99a0u; recomp_jump(c, 0x9b99a5u); return;
}
__attribute__((noinline)) void fn_009b99a5(X86 *RECOMP_CTX c) {
    wr32(0xae1610u, (uint32_t)(c->r[0]));  /* 009b99a5 MOV dword ptr [0xae1610],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b99aa RET */
}
__attribute__((noinline)) void fn_009b99b0(X86 *RECOMP_CTX c) {
    {   /* 009b99b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b99b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b99b0u; recomp_jump(c, 0x9b99b5u); return;
}
__attribute__((noinline)) void fn_009b99b5(X86 *RECOMP_CTX c) {
    wr32(0xae1618u, (uint32_t)(c->r[0]));  /* 009b99b5 MOV dword ptr [0xae1618],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b99ba RET */
}
__attribute__((noinline)) void fn_009b99c0(X86 *RECOMP_CTX c) {
    {   /* 009b99c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b99c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b99c0u; recomp_jump(c, 0x9b99c5u); return;
}
__attribute__((noinline)) void fn_009b99c5(X86 *RECOMP_CTX c) {
    wr32(0xae1680u, (uint32_t)(c->r[0]));  /* 009b99c5 MOV dword ptr [0xae1680],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b99ca RET */
}
__attribute__((noinline)) void fn_009b99d0(X86 *RECOMP_CTX c) {
    {   /* 009b99d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b99d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b99d0u; recomp_jump(c, 0x9b99d5u); return;
}
__attribute__((noinline)) void fn_009b99d5(X86 *RECOMP_CTX c) {
    wr32(0xae1668u, (uint32_t)(c->r[0]));  /* 009b99d5 MOV dword ptr [0xae1668],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b99da RET */
}
__attribute__((noinline)) void fn_009b99e0(X86 *RECOMP_CTX c) {
    {   /* 009b99e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b99e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b99e0u; recomp_jump(c, 0x9b99e5u); return;
}
__attribute__((noinline)) void fn_009b99e5(X86 *RECOMP_CTX c) {
    wr32(0xae1614u, (uint32_t)(c->r[0]));  /* 009b99e5 MOV dword ptr [0xae1614],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b99ea RET */
}
__attribute__((noinline)) void fn_009b99f0(X86 *RECOMP_CTX c) {
    {   /* 009b99f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b99f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b99f0u; recomp_jump(c, 0x9b99f5u); return;
}
__attribute__((noinline)) void fn_009b99f5(X86 *RECOMP_CTX c) {
    wr32(0xae1678u, (uint32_t)(c->r[0]));  /* 009b99f5 MOV dword ptr [0xae1678],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b99fa RET */
}
__attribute__((noinline)) void fn_009b9a00(X86 *RECOMP_CTX c) {
    {   /* 009b9a00 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9a05u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b9a00u; recomp_jump(c, 0x9b9a05u); return;
}
__attribute__((noinline)) void fn_009b9a05(X86 *RECOMP_CTX c) {
    wr32(0xae160cu, (uint32_t)(c->r[0]));  /* 009b9a05 MOV dword ptr [0xae160c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9a0a RET */
}
__attribute__((noinline)) void fn_009b9a10(X86 *RECOMP_CTX c) {
    {   /* 009b9a10 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9a15u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b9a10u; recomp_jump(c, 0x9b9a15u); return;
}
__attribute__((noinline)) void fn_009b9a15(X86 *RECOMP_CTX c) {
    wr32(0xae1628u, (uint32_t)(c->r[0]));  /* 009b9a15 MOV dword ptr [0xae1628],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9a1a RET */
}
__attribute__((noinline)) void fn_009b9a20(X86 *RECOMP_CTX c) {
    {   /* 009b9a20 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9a25u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b9a20u; recomp_jump(c, 0x9b9a25u); return;
}
__attribute__((noinline)) void fn_009b9a25(X86 *RECOMP_CTX c) {
    wr32(0xae164cu, (uint32_t)(c->r[0]));  /* 009b9a25 MOV dword ptr [0xae164c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9a2a RET */
}
__attribute__((noinline)) void fn_009b9a30(X86 *RECOMP_CTX c) {
    {   /* 009b9a30 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9a35u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b9a30u; recomp_jump(c, 0x9b9a35u); return;
}
__attribute__((noinline)) void fn_009b9a35(X86 *RECOMP_CTX c) {
    wr32(0xae1648u, (uint32_t)(c->r[0]));  /* 009b9a35 MOV dword ptr [0xae1648],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9a3a RET */
}
__attribute__((noinline)) void fn_009b9a40(X86 *RECOMP_CTX c) {
    {   /* 009b9a40 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9a45u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b9a40u; recomp_jump(c, 0x9b9a45u); return;
}
__attribute__((noinline)) void fn_009b9a45(X86 *RECOMP_CTX c) {
    wr32(0xae1664u, (uint32_t)(c->r[0]));  /* 009b9a45 MOV dword ptr [0xae1664],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9a4a RET */
}
__attribute__((noinline)) void fn_009b9a50(X86 *RECOMP_CTX c) {
    {   /* 009b9a50 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9a55u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b9a50u; recomp_jump(c, 0x9b9a55u); return;
}
__attribute__((noinline)) void fn_009b9a55(X86 *RECOMP_CTX c) {
    wr32(0xae1644u, (uint32_t)(c->r[0]));  /* 009b9a55 MOV dword ptr [0xae1644],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9a5a RET */
}
__attribute__((noinline)) void fn_009b9a60(X86 *RECOMP_CTX c) {
    {   /* 009b9a60 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9a65u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b9a60u; recomp_jump(c, 0x9b9a65u); return;
}
__attribute__((noinline)) void fn_009b9a65(X86 *RECOMP_CTX c) {
    wr32(0xae161cu, (uint32_t)(c->r[0]));  /* 009b9a65 MOV dword ptr [0xae161c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9a6a RET */
}
__attribute__((noinline)) void fn_009b9a70(X86 *RECOMP_CTX c) {
    {   /* 009b9a70 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9a75u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b9a70u; recomp_jump(c, 0x9b9a75u); return;
}
__attribute__((noinline)) void fn_009b9a75(X86 *RECOMP_CTX c) {
    wr32(0xae166cu, (uint32_t)(c->r[0]));  /* 009b9a75 MOV dword ptr [0xae166c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9a7a RET */
}
__attribute__((noinline)) void fn_009b9a80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae1674u;  /* 009b9a80 MOV ECX,0xae1674 */
    c->eip = 0x9b9a85u; recomp_jump(c, 0x6f0c20u); return;  /* 009b9a85 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b9a90(X86 *RECOMP_CTX c) {
    {   /* 009b9a90 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9a92 PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1650u;  /* 009b9a94 MOV ECX,0xae1650 */
    {   /* 009b9a99 CALL 0x5789e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9a9eu);
        recomp_call(c, 0x5789e0u);
    }
    c->eip = 0x9b9a99u; recomp_jump(c, 0x9b9a9eu); return;
}
__attribute__((noinline)) void fn_009b9a9e(X86 *RECOMP_CTX c) {
    {   /* 009b9a9e PUSH 0x9e8160 */
        uint32_t v_ = 0x9e8160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9aa3 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9aa8u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9aa3u; recomp_jump(c, 0x9b9aa8u); return;
}
__attribute__((noinline)) void fn_009b9aa8(X86 *RECOMP_CTX c) {
    {   /* 009b9aa8 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9aa9 RET */
}
__attribute__((noinline)) void fn_009b9ab0(X86 *RECOMP_CTX c) {
    {   /* 009b9ab0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9ab2 PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae162cu;  /* 009b9ab4 MOV ECX,0xae162c */
    {   /* 009b9ab9 CALL 0x578a20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9abeu);
        recomp_call(c, 0x578a20u);
    }
    c->eip = 0x9b9ab9u; recomp_jump(c, 0x9b9abeu); return;
}
__attribute__((noinline)) void fn_009b9abe(X86 *RECOMP_CTX c) {
    {   /* 009b9abe PUSH 0x9e8170 */
        uint32_t v_ = 0x9e8170u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9ac3 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9ac8u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9ac3u; recomp_jump(c, 0x9b9ac8u); return;
}
__attribute__((noinline)) void fn_009b9ac8(X86 *RECOMP_CTX c) {
    {   /* 009b9ac8 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9ac9 RET */
}
__attribute__((noinline)) void fn_009b9ad0(X86 *RECOMP_CTX c) {
    {   /* 009b9ad0 PUSH 0x9e8140 */
        uint32_t v_ = 0x9e8140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9ad5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9adau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9ad5u; recomp_jump(c, 0x9b9adau); return;
}
__attribute__((noinline)) void fn_009b9ada(X86 *RECOMP_CTX c) {
    {   /* 009b9ada POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9adb RET */
}
__attribute__((noinline)) void fn_009b9ae0(X86 *RECOMP_CTX c) {
    {   /* 009b9ae0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9ae5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b9ae0u; recomp_jump(c, 0x9b9ae5u); return;
}
__attribute__((noinline)) void fn_009b9ae5(X86 *RECOMP_CTX c) {
    wr32(0xae16b4u, (uint32_t)(c->r[0]));  /* 009b9ae5 MOV dword ptr [0xae16b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9aea RET */
}
__attribute__((noinline)) void fn_009b9af0(X86 *RECOMP_CTX c) {
    {   /* 009b9af0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9af5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b9af0u; recomp_jump(c, 0x9b9af5u); return;
}
__attribute__((noinline)) void fn_009b9af5(X86 *RECOMP_CTX c) {
    wr32(0xae1694u, (uint32_t)(c->r[0]));  /* 009b9af5 MOV dword ptr [0xae1694],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9afa RET */
}
__attribute__((noinline)) void fn_009b9b00(X86 *RECOMP_CTX c) {
    {   /* 009b9b00 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9b05u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b9b00u; recomp_jump(c, 0x9b9b05u); return;
}
__attribute__((noinline)) void fn_009b9b05(X86 *RECOMP_CTX c) {
    wr32(0xae16b0u, (uint32_t)(c->r[0]));  /* 009b9b05 MOV dword ptr [0xae16b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9b0a RET */
}
__attribute__((noinline)) void fn_009b9b10(X86 *RECOMP_CTX c) {
    {   /* 009b9b10 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9b15u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b9b10u; recomp_jump(c, 0x9b9b15u); return;
}
__attribute__((noinline)) void fn_009b9b15(X86 *RECOMP_CTX c) {
    wr32(0xae16ecu, (uint32_t)(c->r[0]));  /* 009b9b15 MOV dword ptr [0xae16ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9b1a RET */
}
__attribute__((noinline)) void fn_009b9b20(X86 *RECOMP_CTX c) {
    {   /* 009b9b20 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9b25u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b9b20u; recomp_jump(c, 0x9b9b25u); return;
}
__attribute__((noinline)) void fn_009b9b25(X86 *RECOMP_CTX c) {
    wr32(0xae16c4u, (uint32_t)(c->r[0]));  /* 009b9b25 MOV dword ptr [0xae16c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9b2a RET */
}
__attribute__((noinline)) void fn_009b9b30(X86 *RECOMP_CTX c) {
    {   /* 009b9b30 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9b35u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b9b30u; recomp_jump(c, 0x9b9b35u); return;
}
__attribute__((noinline)) void fn_009b9b35(X86 *RECOMP_CTX c) {
    wr32(0xae1690u, (uint32_t)(c->r[0]));  /* 009b9b35 MOV dword ptr [0xae1690],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9b3a RET */
}
__attribute__((noinline)) void fn_009b9b40(X86 *RECOMP_CTX c) {
    {   /* 009b9b40 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9b45u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b9b40u; recomp_jump(c, 0x9b9b45u); return;
}
__attribute__((noinline)) void fn_009b9b45(X86 *RECOMP_CTX c) {
    wr32(0xae1700u, (uint32_t)(c->r[0]));  /* 009b9b45 MOV dword ptr [0xae1700],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9b4a RET */
}
__attribute__((noinline)) void fn_009b9b50(X86 *RECOMP_CTX c) {
    {   /* 009b9b50 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9b55u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b9b50u; recomp_jump(c, 0x9b9b55u); return;
}
__attribute__((noinline)) void fn_009b9b55(X86 *RECOMP_CTX c) {
    wr32(0xae169cu, (uint32_t)(c->r[0]));  /* 009b9b55 MOV dword ptr [0xae169c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9b5a RET */
}
__attribute__((noinline)) void fn_009b9b60(X86 *RECOMP_CTX c) {
    {   /* 009b9b60 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9b65u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b9b60u; recomp_jump(c, 0x9b9b65u); return;
}
__attribute__((noinline)) void fn_009b9b65(X86 *RECOMP_CTX c) {
    wr32(0xae16a4u, (uint32_t)(c->r[0]));  /* 009b9b65 MOV dword ptr [0xae16a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9b6a RET */
}
__attribute__((noinline)) void fn_009b9b70(X86 *RECOMP_CTX c) {
    {   /* 009b9b70 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9b75u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b9b70u; recomp_jump(c, 0x9b9b75u); return;
}
__attribute__((noinline)) void fn_009b9b75(X86 *RECOMP_CTX c) {
    wr32(0xae170cu, (uint32_t)(c->r[0]));  /* 009b9b75 MOV dword ptr [0xae170c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9b7a RET */
}
__attribute__((noinline)) void fn_009b9b80(X86 *RECOMP_CTX c) {
    {   /* 009b9b80 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9b85u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b9b80u; recomp_jump(c, 0x9b9b85u); return;
}
__attribute__((noinline)) void fn_009b9b85(X86 *RECOMP_CTX c) {
    wr32(0xae16e4u, (uint32_t)(c->r[0]));  /* 009b9b85 MOV dword ptr [0xae16e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9b8a RET */
}
__attribute__((noinline)) void fn_009b9b90(X86 *RECOMP_CTX c) {
    {   /* 009b9b90 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9b95u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b9b90u; recomp_jump(c, 0x9b9b95u); return;
}
__attribute__((noinline)) void fn_009b9b95(X86 *RECOMP_CTX c) {
    wr32(0xae16a0u, (uint32_t)(c->r[0]));  /* 009b9b95 MOV dword ptr [0xae16a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9b9a RET */
}
__attribute__((noinline)) void fn_009b9ba0(X86 *RECOMP_CTX c) {
    {   /* 009b9ba0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9ba5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b9ba0u; recomp_jump(c, 0x9b9ba5u); return;
}
__attribute__((noinline)) void fn_009b9ba5(X86 *RECOMP_CTX c) {
    wr32(0xae16fcu, (uint32_t)(c->r[0]));  /* 009b9ba5 MOV dword ptr [0xae16fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9baa RET */
}
__attribute__((noinline)) void fn_009b9bb0(X86 *RECOMP_CTX c) {
    {   /* 009b9bb0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9bb5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b9bb0u; recomp_jump(c, 0x9b9bb5u); return;
}
__attribute__((noinline)) void fn_009b9bb5(X86 *RECOMP_CTX c) {
    wr32(0xae1698u, (uint32_t)(c->r[0]));  /* 009b9bb5 MOV dword ptr [0xae1698],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9bba RET */
}
__attribute__((noinline)) void fn_009b9bc0(X86 *RECOMP_CTX c) {
    {   /* 009b9bc0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9bc5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b9bc0u; recomp_jump(c, 0x9b9bc5u); return;
}
__attribute__((noinline)) void fn_009b9bc5(X86 *RECOMP_CTX c) {
    wr32(0xae16b8u, (uint32_t)(c->r[0]));  /* 009b9bc5 MOV dword ptr [0xae16b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9bca RET */
}
__attribute__((noinline)) void fn_009b9bd0(X86 *RECOMP_CTX c) {
    {   /* 009b9bd0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9bd5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b9bd0u; recomp_jump(c, 0x9b9bd5u); return;
}
__attribute__((noinline)) void fn_009b9bd5(X86 *RECOMP_CTX c) {
    wr32(0xae16d0u, (uint32_t)(c->r[0]));  /* 009b9bd5 MOV dword ptr [0xae16d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9bda RET */
}
__attribute__((noinline)) void fn_009b9be0(X86 *RECOMP_CTX c) {
    {   /* 009b9be0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9be5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b9be0u; recomp_jump(c, 0x9b9be5u); return;
}
__attribute__((noinline)) void fn_009b9be5(X86 *RECOMP_CTX c) {
    wr32(0xae16ccu, (uint32_t)(c->r[0]));  /* 009b9be5 MOV dword ptr [0xae16cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9bea RET */
}
__attribute__((noinline)) void fn_009b9bf0(X86 *RECOMP_CTX c) {
    {   /* 009b9bf0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9bf5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b9bf0u; recomp_jump(c, 0x9b9bf5u); return;
}
__attribute__((noinline)) void fn_009b9bf5(X86 *RECOMP_CTX c) {
    wr32(0xae16e0u, (uint32_t)(c->r[0]));  /* 009b9bf5 MOV dword ptr [0xae16e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9bfa RET */
}
__attribute__((noinline)) void fn_009b9c00(X86 *RECOMP_CTX c) {
    {   /* 009b9c00 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9c05u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b9c00u; recomp_jump(c, 0x9b9c05u); return;
}
__attribute__((noinline)) void fn_009b9c05(X86 *RECOMP_CTX c) {
    wr32(0xae16c8u, (uint32_t)(c->r[0]));  /* 009b9c05 MOV dword ptr [0xae16c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9c0a RET */
}
__attribute__((noinline)) void fn_009b9c10(X86 *RECOMP_CTX c) {
    {   /* 009b9c10 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9c15u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b9c10u; recomp_jump(c, 0x9b9c15u); return;
}
__attribute__((noinline)) void fn_009b9c15(X86 *RECOMP_CTX c) {
    wr32(0xae16a8u, (uint32_t)(c->r[0]));  /* 009b9c15 MOV dword ptr [0xae16a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9c1a RET */
}
__attribute__((noinline)) void fn_009b9c20(X86 *RECOMP_CTX c) {
    {   /* 009b9c20 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9c25u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b9c20u; recomp_jump(c, 0x9b9c25u); return;
}
__attribute__((noinline)) void fn_009b9c25(X86 *RECOMP_CTX c) {
    wr32(0xae16e8u, (uint32_t)(c->r[0]));  /* 009b9c25 MOV dword ptr [0xae16e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9c2a RET */
}
__attribute__((noinline)) void fn_009b9c30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae16f8u;  /* 009b9c30 MOV ECX,0xae16f8 */
    c->eip = 0x9b9c35u; recomp_jump(c, 0x6f0c20u); return;  /* 009b9c35 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b9c40(X86 *RECOMP_CTX c) {
    {   /* 009b9c40 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9c42 PUSH 0xa26440 */
        uint32_t v_ = 0xa26440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae16d4u;  /* 009b9c47 MOV ECX,0xae16d4 */
    {   /* 009b9c4c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9c51u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b9c4cu; recomp_jump(c, 0x9b9c51u); return;
}
__attribute__((noinline)) void fn_009b9c51(X86 *RECOMP_CTX c) {
    {   /* 009b9c51 PUSH 0x9e8180 */
        uint32_t v_ = 0x9e8180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9c56 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9c5bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9c56u; recomp_jump(c, 0x9b9c5bu); return;
}
__attribute__((noinline)) void fn_009b9c5b(X86 *RECOMP_CTX c) {
    {   /* 009b9c5b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9c5c RET */
}
__attribute__((noinline)) void fn_009b9c60(X86 *RECOMP_CTX c) {
    {   /* 009b9c60 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9c62 PUSH 0xa2645c */
        uint32_t v_ = 0xa2645cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae16bcu;  /* 009b9c67 MOV ECX,0xae16bc */
    {   /* 009b9c6c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9c71u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b9c6cu; recomp_jump(c, 0x9b9c71u); return;
}
__attribute__((noinline)) void fn_009b9c71(X86 *RECOMP_CTX c) {
    {   /* 009b9c71 PUSH 0x9e8190 */
        uint32_t v_ = 0x9e8190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9c76 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9c7bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9c76u; recomp_jump(c, 0x9b9c7bu); return;
}
__attribute__((noinline)) void fn_009b9c7b(X86 *RECOMP_CTX c) {
    {   /* 009b9c7b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9c7c RET */
}
__attribute__((noinline)) void fn_009b9c80(X86 *RECOMP_CTX c) {
    {   /* 009b9c80 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9c82 PUSH 0xa26478 */
        uint32_t v_ = 0xa26478u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae16f0u;  /* 009b9c87 MOV ECX,0xae16f0 */
    {   /* 009b9c8c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9c91u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b9c8cu; recomp_jump(c, 0x9b9c91u); return;
}
__attribute__((noinline)) void fn_009b9c91(X86 *RECOMP_CTX c) {
    {   /* 009b9c91 PUSH 0x9e81a0 */
        uint32_t v_ = 0x9e81a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9c96 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9c9bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9c96u; recomp_jump(c, 0x9b9c9bu); return;
}
__attribute__((noinline)) void fn_009b9c9b(X86 *RECOMP_CTX c) {
    {   /* 009b9c9b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9c9c RET */
}
__attribute__((noinline)) void fn_009b9ca0(X86 *RECOMP_CTX c) {
    {   /* 009b9ca0 PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9ca2 PUSH 0xa2648c */
        uint32_t v_ = 0xa2648cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1704u;  /* 009b9ca7 MOV ECX,0xae1704 */
    {   /* 009b9cac CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9cb1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b9cacu; recomp_jump(c, 0x9b9cb1u); return;
}
__attribute__((noinline)) void fn_009b9cb1(X86 *RECOMP_CTX c) {
    {   /* 009b9cb1 PUSH 0x9e81b0 */
        uint32_t v_ = 0x9e81b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9cb6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9cbbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9cb6u; recomp_jump(c, 0x9b9cbbu); return;
}
__attribute__((noinline)) void fn_009b9cbb(X86 *RECOMP_CTX c) {
    {   /* 009b9cbb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9cbc RET */
}
__attribute__((noinline)) void fn_009b9cc0(X86 *RECOMP_CTX c) {
    {   /* 009b9cc0 PUSH 0x37a */
        uint32_t v_ = 0x37au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9cc5 PUSH 0xa264a4 */
        uint32_t v_ = 0xa264a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae1688u;  /* 009b9cca MOV ECX,0xae1688 */
    {   /* 009b9ccf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9cd4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9b9ccfu; recomp_jump(c, 0x9b9cd4u); return;
}
__attribute__((noinline)) void fn_009b9cd4(X86 *RECOMP_CTX c) {
    {   /* 009b9cd4 PUSH 0x9e81c0 */
        uint32_t v_ = 0x9e81c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9cd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9cdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9cd9u; recomp_jump(c, 0x9b9cdeu); return;
}
__attribute__((noinline)) void fn_009b9cde(X86 *RECOMP_CTX c) {
    {   /* 009b9cde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9cdf RET */
}
__attribute__((noinline)) void fn_009b9ce0(X86 *RECOMP_CTX c) {
    {   /* 009b9ce0 CALL 0x570360 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9ce5u);
        recomp_call(c, 0x570360u);
    }
    c->eip = 0x9b9ce0u; recomp_jump(c, 0x9b9ce5u); return;
}
__attribute__((noinline)) void fn_009b9ce5(X86 *RECOMP_CTX c) {
    {   /* 009b9ce5 FIADD dword ptr [0xae1704] */
        double v_ = (double)(int32_t)rd32(0xae1704u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 009b9ceb CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9cf0u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x9b9cebu; recomp_jump(c, 0x9b9cf0u); return;
}
__attribute__((noinline)) void fn_009b9cf0(X86 *RECOMP_CTX c) {
    wr32(0xae16acu, (uint32_t)(c->r[0]));  /* 009b9cf0 MOV dword ptr [0xae16ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9cf5 RET */
}
__attribute__((noinline)) void fn_009b9d00(X86 *RECOMP_CTX c) {
    {   /* 009b9d00 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush_int(c, (int32_t)rd32(0xae1688u));  /* 009b9d01 FILD dword ptr [0xae1688] */
    {   /* 009b9d07 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 009b9d0a CALL 0x5703c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9d0fu);
        recomp_call(c, 0x5703c0u);
    }
    c->eip = 0x9b9d0au; recomp_jump(c, 0x9b9d0fu); return;
}
__attribute__((noinline)) void fn_009b9d0f(X86 *RECOMP_CTX c) {
    {   /* 009b9d0f FSUBR float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 009b9d12 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9d17u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x9b9d12u; recomp_jump(c, 0x9b9d17u); return;
}
__attribute__((noinline)) void fn_009b9d17(X86 *RECOMP_CTX c) {
    wr32(0xae16dcu, (uint32_t)(c->r[0]));  /* 009b9d17 MOV dword ptr [0xae16dc],EAX */
    {   /* 009b9d1c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9d1d RET */
}
__attribute__((noinline)) void fn_009b9d20(X86 *RECOMP_CTX c) {
    {   /* 009b9d20 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9d25u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b9d20u; recomp_jump(c, 0x9b9d25u); return;
}
__attribute__((noinline)) void fn_009b9d25(X86 *RECOMP_CTX c) {
    wr32(0xae1734u, (uint32_t)(c->r[0]));  /* 009b9d25 MOV dword ptr [0xae1734],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9d2a RET */
}
__attribute__((noinline)) void fn_009b9d30(X86 *RECOMP_CTX c) {
    {   /* 009b9d30 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9d35u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b9d30u; recomp_jump(c, 0x9b9d35u); return;
}
__attribute__((noinline)) void fn_009b9d35(X86 *RECOMP_CTX c) {
    wr32(0xae1718u, (uint32_t)(c->r[0]));  /* 009b9d35 MOV dword ptr [0xae1718],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9d3a RET */
}
__attribute__((noinline)) void fn_009b9d40(X86 *RECOMP_CTX c) {
    {   /* 009b9d40 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9d45u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b9d40u; recomp_jump(c, 0x9b9d45u); return;
}
__attribute__((noinline)) void fn_009b9d45(X86 *RECOMP_CTX c) {
    wr32(0xae1730u, (uint32_t)(c->r[0]));  /* 009b9d45 MOV dword ptr [0xae1730],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9d4a RET */
}
__attribute__((noinline)) void fn_009b9d50(X86 *RECOMP_CTX c) {
    {   /* 009b9d50 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9d55u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b9d50u; recomp_jump(c, 0x9b9d55u); return;
}
__attribute__((noinline)) void fn_009b9d55(X86 *RECOMP_CTX c) {
    wr32(0xae1758u, (uint32_t)(c->r[0]));  /* 009b9d55 MOV dword ptr [0xae1758],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9d5a RET */
}
__attribute__((noinline)) void fn_009b9d60(X86 *RECOMP_CTX c) {
    {   /* 009b9d60 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9d65u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b9d60u; recomp_jump(c, 0x9b9d65u); return;
}
__attribute__((noinline)) void fn_009b9d65(X86 *RECOMP_CTX c) {
    wr32(0xae173cu, (uint32_t)(c->r[0]));  /* 009b9d65 MOV dword ptr [0xae173c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9d6a RET */
}
__attribute__((noinline)) void fn_009b9d70(X86 *RECOMP_CTX c) {
    {   /* 009b9d70 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9d75u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b9d70u; recomp_jump(c, 0x9b9d75u); return;
}
__attribute__((noinline)) void fn_009b9d75(X86 *RECOMP_CTX c) {
    wr32(0xae1714u, (uint32_t)(c->r[0]));  /* 009b9d75 MOV dword ptr [0xae1714],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9d7a RET */
}
__attribute__((noinline)) void fn_009b9d80(X86 *RECOMP_CTX c) {
    {   /* 009b9d80 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9d85u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b9d80u; recomp_jump(c, 0x9b9d85u); return;
}
__attribute__((noinline)) void fn_009b9d85(X86 *RECOMP_CTX c) {
    wr32(0xae1764u, (uint32_t)(c->r[0]));  /* 009b9d85 MOV dword ptr [0xae1764],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9d8a RET */
}
__attribute__((noinline)) void fn_009b9d90(X86 *RECOMP_CTX c) {
    {   /* 009b9d90 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9d95u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b9d90u; recomp_jump(c, 0x9b9d95u); return;
}
__attribute__((noinline)) void fn_009b9d95(X86 *RECOMP_CTX c) {
    wr32(0xae1720u, (uint32_t)(c->r[0]));  /* 009b9d95 MOV dword ptr [0xae1720],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9d9a RET */
}
__attribute__((noinline)) void fn_009b9da0(X86 *RECOMP_CTX c) {
    {   /* 009b9da0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9da5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b9da0u; recomp_jump(c, 0x9b9da5u); return;
}
__attribute__((noinline)) void fn_009b9da5(X86 *RECOMP_CTX c) {
    wr32(0xae1728u, (uint32_t)(c->r[0]));  /* 009b9da5 MOV dword ptr [0xae1728],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9daa RET */
}
__attribute__((noinline)) void fn_009b9db0(X86 *RECOMP_CTX c) {
    {   /* 009b9db0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9db5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b9db0u; recomp_jump(c, 0x9b9db5u); return;
}
__attribute__((noinline)) void fn_009b9db5(X86 *RECOMP_CTX c) {
    wr32(0xae1768u, (uint32_t)(c->r[0]));  /* 009b9db5 MOV dword ptr [0xae1768],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9dba RET */
}
__attribute__((noinline)) void fn_009b9dc0(X86 *RECOMP_CTX c) {
    {   /* 009b9dc0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9dc5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b9dc0u; recomp_jump(c, 0x9b9dc5u); return;
}
__attribute__((noinline)) void fn_009b9dc5(X86 *RECOMP_CTX c) {
    wr32(0xae1750u, (uint32_t)(c->r[0]));  /* 009b9dc5 MOV dword ptr [0xae1750],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9dca RET */
}
__attribute__((noinline)) void fn_009b9dd0(X86 *RECOMP_CTX c) {
    {   /* 009b9dd0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9dd5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b9dd0u; recomp_jump(c, 0x9b9dd5u); return;
}
__attribute__((noinline)) void fn_009b9dd5(X86 *RECOMP_CTX c) {
    wr32(0xae1724u, (uint32_t)(c->r[0]));  /* 009b9dd5 MOV dword ptr [0xae1724],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9dda RET */
}
__attribute__((noinline)) void fn_009b9de0(X86 *RECOMP_CTX c) {
    {   /* 009b9de0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9de5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b9de0u; recomp_jump(c, 0x9b9de5u); return;
}
__attribute__((noinline)) void fn_009b9de5(X86 *RECOMP_CTX c) {
    wr32(0xae1760u, (uint32_t)(c->r[0]));  /* 009b9de5 MOV dword ptr [0xae1760],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9dea RET */
}
__attribute__((noinline)) void fn_009b9df0(X86 *RECOMP_CTX c) {
    {   /* 009b9df0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9df5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b9df0u; recomp_jump(c, 0x9b9df5u); return;
}
__attribute__((noinline)) void fn_009b9df5(X86 *RECOMP_CTX c) {
    wr32(0xae171cu, (uint32_t)(c->r[0]));  /* 009b9df5 MOV dword ptr [0xae171c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9dfa RET */
}
__attribute__((noinline)) void fn_009b9e00(X86 *RECOMP_CTX c) {
    {   /* 009b9e00 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9e05u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b9e00u; recomp_jump(c, 0x9b9e05u); return;
}
__attribute__((noinline)) void fn_009b9e05(X86 *RECOMP_CTX c) {
    wr32(0xae1738u, (uint32_t)(c->r[0]));  /* 009b9e05 MOV dword ptr [0xae1738],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9e0a RET */
}
__attribute__((noinline)) void fn_009b9e10(X86 *RECOMP_CTX c) {
    {   /* 009b9e10 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9e15u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b9e10u; recomp_jump(c, 0x9b9e15u); return;
}
__attribute__((noinline)) void fn_009b9e15(X86 *RECOMP_CTX c) {
    wr32(0xae1748u, (uint32_t)(c->r[0]));  /* 009b9e15 MOV dword ptr [0xae1748],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9e1a RET */
}
__attribute__((noinline)) void fn_009b9e20(X86 *RECOMP_CTX c) {
    {   /* 009b9e20 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9e25u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b9e20u; recomp_jump(c, 0x9b9e25u); return;
}
__attribute__((noinline)) void fn_009b9e25(X86 *RECOMP_CTX c) {
    wr32(0xae1744u, (uint32_t)(c->r[0]));  /* 009b9e25 MOV dword ptr [0xae1744],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9e2a RET */
}
__attribute__((noinline)) void fn_009b9e30(X86 *RECOMP_CTX c) {
    {   /* 009b9e30 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9e35u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b9e30u; recomp_jump(c, 0x9b9e35u); return;
}
__attribute__((noinline)) void fn_009b9e35(X86 *RECOMP_CTX c) {
    wr32(0xae174cu, (uint32_t)(c->r[0]));  /* 009b9e35 MOV dword ptr [0xae174c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9e3a RET */
}
__attribute__((noinline)) void fn_009b9e40(X86 *RECOMP_CTX c) {
    {   /* 009b9e40 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9e45u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b9e40u; recomp_jump(c, 0x9b9e45u); return;
}
__attribute__((noinline)) void fn_009b9e45(X86 *RECOMP_CTX c) {
    wr32(0xae1740u, (uint32_t)(c->r[0]));  /* 009b9e45 MOV dword ptr [0xae1740],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9e4a RET */
}
__attribute__((noinline)) void fn_009b9e50(X86 *RECOMP_CTX c) {
    {   /* 009b9e50 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9e55u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b9e50u; recomp_jump(c, 0x9b9e55u); return;
}
__attribute__((noinline)) void fn_009b9e55(X86 *RECOMP_CTX c) {
    wr32(0xae172cu, (uint32_t)(c->r[0]));  /* 009b9e55 MOV dword ptr [0xae172c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9e5a RET */
}
__attribute__((noinline)) void fn_009b9e60(X86 *RECOMP_CTX c) {
    {   /* 009b9e60 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9e65u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b9e60u; recomp_jump(c, 0x9b9e65u); return;
}
__attribute__((noinline)) void fn_009b9e65(X86 *RECOMP_CTX c) {
    wr32(0xae1754u, (uint32_t)(c->r[0]));  /* 009b9e65 MOV dword ptr [0xae1754],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9e6a RET */
}
__attribute__((noinline)) void fn_009b9e70(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae175cu;  /* 009b9e70 MOV ECX,0xae175c */
    c->eip = 0x9b9e75u; recomp_jump(c, 0x6f0c20u); return;  /* 009b9e75 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b9e80(X86 *RECOMP_CTX c) {
    {   /* 009b9e80 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9e85u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9b9e80u; recomp_jump(c, 0x9b9e85u); return;
}
__attribute__((noinline)) void fn_009b9e85(X86 *RECOMP_CTX c) {
    wr32(0xae2134u, (uint32_t)(c->r[0]));  /* 009b9e85 MOV dword ptr [0xae2134],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9e8a RET */
}
__attribute__((noinline)) void fn_009b9e90(X86 *RECOMP_CTX c) {
    {   /* 009b9e90 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9e95u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9b9e90u; recomp_jump(c, 0x9b9e95u); return;
}
__attribute__((noinline)) void fn_009b9e95(X86 *RECOMP_CTX c) {
    wr32(0xae2118u, (uint32_t)(c->r[0]));  /* 009b9e95 MOV dword ptr [0xae2118],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9e9a RET */
}
__attribute__((noinline)) void fn_009b9ea0(X86 *RECOMP_CTX c) {
    {   /* 009b9ea0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9ea5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9b9ea0u; recomp_jump(c, 0x9b9ea5u); return;
}
__attribute__((noinline)) void fn_009b9ea5(X86 *RECOMP_CTX c) {
    wr32(0xae2130u, (uint32_t)(c->r[0]));  /* 009b9ea5 MOV dword ptr [0xae2130],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9eaa RET */
}
__attribute__((noinline)) void fn_009b9eb0(X86 *RECOMP_CTX c) {
    {   /* 009b9eb0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9eb5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9b9eb0u; recomp_jump(c, 0x9b9eb5u); return;
}
__attribute__((noinline)) void fn_009b9eb5(X86 *RECOMP_CTX c) {
    wr32(0xae2158u, (uint32_t)(c->r[0]));  /* 009b9eb5 MOV dword ptr [0xae2158],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9eba RET */
}
__attribute__((noinline)) void fn_009b9ec0(X86 *RECOMP_CTX c) {
    {   /* 009b9ec0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9ec5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9b9ec0u; recomp_jump(c, 0x9b9ec5u); return;
}
__attribute__((noinline)) void fn_009b9ec5(X86 *RECOMP_CTX c) {
    wr32(0xae213cu, (uint32_t)(c->r[0]));  /* 009b9ec5 MOV dword ptr [0xae213c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9eca RET */
}
__attribute__((noinline)) void fn_009b9ed0(X86 *RECOMP_CTX c) {
    {   /* 009b9ed0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9ed5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9b9ed0u; recomp_jump(c, 0x9b9ed5u); return;
}
__attribute__((noinline)) void fn_009b9ed5(X86 *RECOMP_CTX c) {
    wr32(0xae2114u, (uint32_t)(c->r[0]));  /* 009b9ed5 MOV dword ptr [0xae2114],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9eda RET */
}
__attribute__((noinline)) void fn_009b9ee0(X86 *RECOMP_CTX c) {
    {   /* 009b9ee0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9ee5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9b9ee0u; recomp_jump(c, 0x9b9ee5u); return;
}
__attribute__((noinline)) void fn_009b9ee5(X86 *RECOMP_CTX c) {
    wr32(0xae2328u, (uint32_t)(c->r[0]));  /* 009b9ee5 MOV dword ptr [0xae2328],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9eea RET */
}
__attribute__((noinline)) void fn_009b9ef0(X86 *RECOMP_CTX c) {
    {   /* 009b9ef0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9ef5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9b9ef0u; recomp_jump(c, 0x9b9ef5u); return;
}
__attribute__((noinline)) void fn_009b9ef5(X86 *RECOMP_CTX c) {
    wr32(0xae2120u, (uint32_t)(c->r[0]));  /* 009b9ef5 MOV dword ptr [0xae2120],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9efa RET */
}
__attribute__((noinline)) void fn_009b9f00(X86 *RECOMP_CTX c) {
    {   /* 009b9f00 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9f05u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9b9f00u; recomp_jump(c, 0x9b9f05u); return;
}
__attribute__((noinline)) void fn_009b9f05(X86 *RECOMP_CTX c) {
    wr32(0xae2128u, (uint32_t)(c->r[0]));  /* 009b9f05 MOV dword ptr [0xae2128],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9f0a RET */
}
__attribute__((noinline)) void fn_009b9f10(X86 *RECOMP_CTX c) {
    {   /* 009b9f10 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9f15u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9b9f10u; recomp_jump(c, 0x9b9f15u); return;
}
__attribute__((noinline)) void fn_009b9f15(X86 *RECOMP_CTX c) {
    wr32(0xae232cu, (uint32_t)(c->r[0]));  /* 009b9f15 MOV dword ptr [0xae232c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9f1a RET */
}
__attribute__((noinline)) void fn_009b9f20(X86 *RECOMP_CTX c) {
    {   /* 009b9f20 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9f25u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9b9f20u; recomp_jump(c, 0x9b9f25u); return;
}
__attribute__((noinline)) void fn_009b9f25(X86 *RECOMP_CTX c) {
    wr32(0xae2150u, (uint32_t)(c->r[0]));  /* 009b9f25 MOV dword ptr [0xae2150],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9f2a RET */
}
__attribute__((noinline)) void fn_009b9f30(X86 *RECOMP_CTX c) {
    {   /* 009b9f30 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9f35u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9b9f30u; recomp_jump(c, 0x9b9f35u); return;
}
__attribute__((noinline)) void fn_009b9f35(X86 *RECOMP_CTX c) {
    wr32(0xae2124u, (uint32_t)(c->r[0]));  /* 009b9f35 MOV dword ptr [0xae2124],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9f3a RET */
}
__attribute__((noinline)) void fn_009b9f40(X86 *RECOMP_CTX c) {
    {   /* 009b9f40 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9f45u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9b9f40u; recomp_jump(c, 0x9b9f45u); return;
}
__attribute__((noinline)) void fn_009b9f45(X86 *RECOMP_CTX c) {
    wr32(0xae2324u, (uint32_t)(c->r[0]));  /* 009b9f45 MOV dword ptr [0xae2324],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9f4a RET */
}
__attribute__((noinline)) void fn_009b9f50(X86 *RECOMP_CTX c) {
    {   /* 009b9f50 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9f55u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9b9f50u; recomp_jump(c, 0x9b9f55u); return;
}
__attribute__((noinline)) void fn_009b9f55(X86 *RECOMP_CTX c) {
    wr32(0xae211cu, (uint32_t)(c->r[0]));  /* 009b9f55 MOV dword ptr [0xae211c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9f5a RET */
}
__attribute__((noinline)) void fn_009b9f60(X86 *RECOMP_CTX c) {
    {   /* 009b9f60 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9f65u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9b9f60u; recomp_jump(c, 0x9b9f65u); return;
}
__attribute__((noinline)) void fn_009b9f65(X86 *RECOMP_CTX c) {
    wr32(0xae2138u, (uint32_t)(c->r[0]));  /* 009b9f65 MOV dword ptr [0xae2138],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9f6a RET */
}
__attribute__((noinline)) void fn_009b9f70(X86 *RECOMP_CTX c) {
    {   /* 009b9f70 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9f75u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9b9f70u; recomp_jump(c, 0x9b9f75u); return;
}
__attribute__((noinline)) void fn_009b9f75(X86 *RECOMP_CTX c) {
    wr32(0xae2148u, (uint32_t)(c->r[0]));  /* 009b9f75 MOV dword ptr [0xae2148],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9f7a RET */
}
__attribute__((noinline)) void fn_009b9f80(X86 *RECOMP_CTX c) {
    {   /* 009b9f80 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9f85u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9b9f80u; recomp_jump(c, 0x9b9f85u); return;
}
__attribute__((noinline)) void fn_009b9f85(X86 *RECOMP_CTX c) {
    wr32(0xae2144u, (uint32_t)(c->r[0]));  /* 009b9f85 MOV dword ptr [0xae2144],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9f8a RET */
}
__attribute__((noinline)) void fn_009b9f90(X86 *RECOMP_CTX c) {
    {   /* 009b9f90 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9f95u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9b9f90u; recomp_jump(c, 0x9b9f95u); return;
}
__attribute__((noinline)) void fn_009b9f95(X86 *RECOMP_CTX c) {
    wr32(0xae214cu, (uint32_t)(c->r[0]));  /* 009b9f95 MOV dword ptr [0xae214c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9f9a RET */
}
__attribute__((noinline)) void fn_009b9fa0(X86 *RECOMP_CTX c) {
    {   /* 009b9fa0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9fa5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9b9fa0u; recomp_jump(c, 0x9b9fa5u); return;
}
__attribute__((noinline)) void fn_009b9fa5(X86 *RECOMP_CTX c) {
    wr32(0xae2140u, (uint32_t)(c->r[0]));  /* 009b9fa5 MOV dword ptr [0xae2140],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9faa RET */
}
__attribute__((noinline)) void fn_009b9fb0(X86 *RECOMP_CTX c) {
    {   /* 009b9fb0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9fb5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9b9fb0u; recomp_jump(c, 0x9b9fb5u); return;
}
__attribute__((noinline)) void fn_009b9fb5(X86 *RECOMP_CTX c) {
    wr32(0xae212cu, (uint32_t)(c->r[0]));  /* 009b9fb5 MOV dword ptr [0xae212c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9fba RET */
}
__attribute__((noinline)) void fn_009b9fc0(X86 *RECOMP_CTX c) {
    {   /* 009b9fc0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9fc5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9b9fc0u; recomp_jump(c, 0x9b9fc5u); return;
}
__attribute__((noinline)) void fn_009b9fc5(X86 *RECOMP_CTX c) {
    wr32(0xae2154u, (uint32_t)(c->r[0]));  /* 009b9fc5 MOV dword ptr [0xae2154],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009b9fca RET */
}
__attribute__((noinline)) void fn_009b9fd0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2320u;  /* 009b9fd0 MOV ECX,0xae2320 */
    c->eip = 0x9b9fd5u; recomp_jump(c, 0x6f0c20u); return;  /* 009b9fd5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009b9fe0(X86 *RECOMP_CTX c) {
    {   /* 009b9fe0 PUSH 0x57cfc0 */
        uint32_t v_ = 0x57cfc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9fe5 PUSH 0x57d080 */
        uint32_t v_ = 0x57d080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9fea PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9fec PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9fee PUSH 0xae2160 */
        uint32_t v_ = 0xae2160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9ff3 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9b9ff8u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9b9ff3u; recomp_jump(c, 0x9b9ff8u); return;
}
__attribute__((noinline)) void fn_009b9ff8(X86 *RECOMP_CTX c) {
    {   /* 009b9ff8 PUSH 0x9e81f0 */
        uint32_t v_ = 0x9e81f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009b9ffd CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba002u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9b9ffdu; recomp_jump(c, 0x9ba002u); return;
}
__attribute__((noinline)) void fn_009ba002(X86 *RECOMP_CTX c) {
    {   /* 009ba002 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba003 RET */
}
__attribute__((noinline)) void fn_009ba010(X86 *RECOMP_CTX c) {
    {   /* 009ba010 PUSH 0x9e81d0 */
        uint32_t v_ = 0x9e81d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ba015 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba01au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ba015u; recomp_jump(c, 0x9ba01au); return;
}
__attribute__((noinline)) void fn_009ba01a(X86 *RECOMP_CTX c) {
    {   /* 009ba01a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba01b RET */
}
__attribute__((noinline)) void fn_009ba020(X86 *RECOMP_CTX c) {
    {   /* 009ba020 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba025u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ba020u; recomp_jump(c, 0x9ba025u); return;
}
__attribute__((noinline)) void fn_009ba025(X86 *RECOMP_CTX c) {
    wr32(0xae2350u, (uint32_t)(c->r[0]));  /* 009ba025 MOV dword ptr [0xae2350],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba02a RET */
}
__attribute__((noinline)) void fn_009ba030(X86 *RECOMP_CTX c) {
    {   /* 009ba030 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba035u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ba030u; recomp_jump(c, 0x9ba035u); return;
}
__attribute__((noinline)) void fn_009ba035(X86 *RECOMP_CTX c) {
    wr32(0xae2334u, (uint32_t)(c->r[0]));  /* 009ba035 MOV dword ptr [0xae2334],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba03a RET */
}
__attribute__((noinline)) void fn_009ba040(X86 *RECOMP_CTX c) {
    {   /* 009ba040 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba045u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ba040u; recomp_jump(c, 0x9ba045u); return;
}
__attribute__((noinline)) void fn_009ba045(X86 *RECOMP_CTX c) {
    wr32(0xae234cu, (uint32_t)(c->r[0]));  /* 009ba045 MOV dword ptr [0xae234c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba04a RET */
}
__attribute__((noinline)) void fn_009ba050(X86 *RECOMP_CTX c) {
    {   /* 009ba050 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba055u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ba050u; recomp_jump(c, 0x9ba055u); return;
}
__attribute__((noinline)) void fn_009ba055(X86 *RECOMP_CTX c) {
    wr32(0xae2374u, (uint32_t)(c->r[0]));  /* 009ba055 MOV dword ptr [0xae2374],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba05a RET */
}
__attribute__((noinline)) void fn_009ba060(X86 *RECOMP_CTX c) {
    {   /* 009ba060 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba065u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ba060u; recomp_jump(c, 0x9ba065u); return;
}
__attribute__((noinline)) void fn_009ba065(X86 *RECOMP_CTX c) {
    wr32(0xae2358u, (uint32_t)(c->r[0]));  /* 009ba065 MOV dword ptr [0xae2358],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba06a RET */
}
__attribute__((noinline)) void fn_009ba070(X86 *RECOMP_CTX c) {
    {   /* 009ba070 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba075u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ba070u; recomp_jump(c, 0x9ba075u); return;
}
__attribute__((noinline)) void fn_009ba075(X86 *RECOMP_CTX c) {
    wr32(0xae2330u, (uint32_t)(c->r[0]));  /* 009ba075 MOV dword ptr [0xae2330],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba07a RET */
}
__attribute__((noinline)) void fn_009ba080(X86 *RECOMP_CTX c) {
    {   /* 009ba080 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba085u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ba080u; recomp_jump(c, 0x9ba085u); return;
}
__attribute__((noinline)) void fn_009ba085(X86 *RECOMP_CTX c) {
    wr32(0xae2380u, (uint32_t)(c->r[0]));  /* 009ba085 MOV dword ptr [0xae2380],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba08a RET */
}
__attribute__((noinline)) void fn_009ba090(X86 *RECOMP_CTX c) {
    {   /* 009ba090 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba095u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ba090u; recomp_jump(c, 0x9ba095u); return;
}
__attribute__((noinline)) void fn_009ba095(X86 *RECOMP_CTX c) {
    wr32(0xae233cu, (uint32_t)(c->r[0]));  /* 009ba095 MOV dword ptr [0xae233c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba09a RET */
}
__attribute__((noinline)) void fn_009ba0a0(X86 *RECOMP_CTX c) {
    {   /* 009ba0a0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba0a5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ba0a0u; recomp_jump(c, 0x9ba0a5u); return;
}
__attribute__((noinline)) void fn_009ba0a5(X86 *RECOMP_CTX c) {
    wr32(0xae2344u, (uint32_t)(c->r[0]));  /* 009ba0a5 MOV dword ptr [0xae2344],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba0aa RET */
}
__attribute__((noinline)) void fn_009ba0b0(X86 *RECOMP_CTX c) {
    {   /* 009ba0b0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba0b5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ba0b0u; recomp_jump(c, 0x9ba0b5u); return;
}
__attribute__((noinline)) void fn_009ba0b5(X86 *RECOMP_CTX c) {
    wr32(0xae2384u, (uint32_t)(c->r[0]));  /* 009ba0b5 MOV dword ptr [0xae2384],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba0ba RET */
}
__attribute__((noinline)) void fn_009ba0c0(X86 *RECOMP_CTX c) {
    {   /* 009ba0c0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba0c5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ba0c0u; recomp_jump(c, 0x9ba0c5u); return;
}
__attribute__((noinline)) void fn_009ba0c5(X86 *RECOMP_CTX c) {
    wr32(0xae236cu, (uint32_t)(c->r[0]));  /* 009ba0c5 MOV dword ptr [0xae236c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba0ca RET */
}
__attribute__((noinline)) void fn_009ba0d0(X86 *RECOMP_CTX c) {
    {   /* 009ba0d0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba0d5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ba0d0u; recomp_jump(c, 0x9ba0d5u); return;
}
__attribute__((noinline)) void fn_009ba0d5(X86 *RECOMP_CTX c) {
    wr32(0xae2340u, (uint32_t)(c->r[0]));  /* 009ba0d5 MOV dword ptr [0xae2340],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba0da RET */
}
__attribute__((noinline)) void fn_009ba0e0(X86 *RECOMP_CTX c) {
    {   /* 009ba0e0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba0e5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ba0e0u; recomp_jump(c, 0x9ba0e5u); return;
}
__attribute__((noinline)) void fn_009ba0e5(X86 *RECOMP_CTX c) {
    wr32(0xae237cu, (uint32_t)(c->r[0]));  /* 009ba0e5 MOV dword ptr [0xae237c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba0ea RET */
}
__attribute__((noinline)) void fn_009ba0f0(X86 *RECOMP_CTX c) {
    {   /* 009ba0f0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba0f5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ba0f0u; recomp_jump(c, 0x9ba0f5u); return;
}
__attribute__((noinline)) void fn_009ba0f5(X86 *RECOMP_CTX c) {
    wr32(0xae2338u, (uint32_t)(c->r[0]));  /* 009ba0f5 MOV dword ptr [0xae2338],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba0fa RET */
}
__attribute__((noinline)) void fn_009ba100(X86 *RECOMP_CTX c) {
    {   /* 009ba100 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba105u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ba100u; recomp_jump(c, 0x9ba105u); return;
}
__attribute__((noinline)) void fn_009ba105(X86 *RECOMP_CTX c) {
    wr32(0xae2354u, (uint32_t)(c->r[0]));  /* 009ba105 MOV dword ptr [0xae2354],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba10a RET */
}
__attribute__((noinline)) void fn_009ba110(X86 *RECOMP_CTX c) {
    {   /* 009ba110 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba115u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ba110u; recomp_jump(c, 0x9ba115u); return;
}
__attribute__((noinline)) void fn_009ba115(X86 *RECOMP_CTX c) {
    wr32(0xae2364u, (uint32_t)(c->r[0]));  /* 009ba115 MOV dword ptr [0xae2364],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba11a RET */
}
__attribute__((noinline)) void fn_009ba120(X86 *RECOMP_CTX c) {
    {   /* 009ba120 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba125u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ba120u; recomp_jump(c, 0x9ba125u); return;
}
__attribute__((noinline)) void fn_009ba125(X86 *RECOMP_CTX c) {
    wr32(0xae2360u, (uint32_t)(c->r[0]));  /* 009ba125 MOV dword ptr [0xae2360],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba12a RET */
}
__attribute__((noinline)) void fn_009ba130(X86 *RECOMP_CTX c) {
    {   /* 009ba130 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba135u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ba130u; recomp_jump(c, 0x9ba135u); return;
}
__attribute__((noinline)) void fn_009ba135(X86 *RECOMP_CTX c) {
    wr32(0xae2368u, (uint32_t)(c->r[0]));  /* 009ba135 MOV dword ptr [0xae2368],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba13a RET */
}
__attribute__((noinline)) void fn_009ba140(X86 *RECOMP_CTX c) {
    {   /* 009ba140 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba145u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ba140u; recomp_jump(c, 0x9ba145u); return;
}
__attribute__((noinline)) void fn_009ba145(X86 *RECOMP_CTX c) {
    wr32(0xae235cu, (uint32_t)(c->r[0]));  /* 009ba145 MOV dword ptr [0xae235c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba14a RET */
}
__attribute__((noinline)) void fn_009ba150(X86 *RECOMP_CTX c) {
    {   /* 009ba150 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba155u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ba150u; recomp_jump(c, 0x9ba155u); return;
}
__attribute__((noinline)) void fn_009ba155(X86 *RECOMP_CTX c) {
    wr32(0xae2348u, (uint32_t)(c->r[0]));  /* 009ba155 MOV dword ptr [0xae2348],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba15a RET */
}
__attribute__((noinline)) void fn_009ba160(X86 *RECOMP_CTX c) {
    {   /* 009ba160 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba165u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ba160u; recomp_jump(c, 0x9ba165u); return;
}
__attribute__((noinline)) void fn_009ba165(X86 *RECOMP_CTX c) {
    wr32(0xae2370u, (uint32_t)(c->r[0]));  /* 009ba165 MOV dword ptr [0xae2370],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba16a RET */
}
__attribute__((noinline)) void fn_009ba170(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2378u;  /* 009ba170 MOV ECX,0xae2378 */
    c->eip = 0x9ba175u; recomp_jump(c, 0x6f0c20u); return;  /* 009ba175 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ba180(X86 *RECOMP_CTX c) {
    {   /* 009ba180 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba185u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ba180u; recomp_jump(c, 0x9ba185u); return;
}
__attribute__((noinline)) void fn_009ba185(X86 *RECOMP_CTX c) {
    wr32(0xae23a8u, (uint32_t)(c->r[0]));  /* 009ba185 MOV dword ptr [0xae23a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba18a RET */
}
__attribute__((noinline)) void fn_009ba190(X86 *RECOMP_CTX c) {
    {   /* 009ba190 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba195u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ba190u; recomp_jump(c, 0x9ba195u); return;
}
__attribute__((noinline)) void fn_009ba195(X86 *RECOMP_CTX c) {
    wr32(0xae238cu, (uint32_t)(c->r[0]));  /* 009ba195 MOV dword ptr [0xae238c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba19a RET */
}
__attribute__((noinline)) void fn_009ba1a0(X86 *RECOMP_CTX c) {
    {   /* 009ba1a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba1a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ba1a0u; recomp_jump(c, 0x9ba1a5u); return;
}
__attribute__((noinline)) void fn_009ba1a5(X86 *RECOMP_CTX c) {
    wr32(0xae23a4u, (uint32_t)(c->r[0]));  /* 009ba1a5 MOV dword ptr [0xae23a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba1aa RET */
}
__attribute__((noinline)) void fn_009ba1b0(X86 *RECOMP_CTX c) {
    {   /* 009ba1b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba1b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ba1b0u; recomp_jump(c, 0x9ba1b5u); return;
}
__attribute__((noinline)) void fn_009ba1b5(X86 *RECOMP_CTX c) {
    wr32(0xae23ccu, (uint32_t)(c->r[0]));  /* 009ba1b5 MOV dword ptr [0xae23cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba1ba RET */
}
__attribute__((noinline)) void fn_009ba1c0(X86 *RECOMP_CTX c) {
    {   /* 009ba1c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba1c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ba1c0u; recomp_jump(c, 0x9ba1c5u); return;
}
__attribute__((noinline)) void fn_009ba1c5(X86 *RECOMP_CTX c) {
    wr32(0xae23b0u, (uint32_t)(c->r[0]));  /* 009ba1c5 MOV dword ptr [0xae23b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba1ca RET */
}
__attribute__((noinline)) void fn_009ba1d0(X86 *RECOMP_CTX c) {
    {   /* 009ba1d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba1d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ba1d0u; recomp_jump(c, 0x9ba1d5u); return;
}
__attribute__((noinline)) void fn_009ba1d5(X86 *RECOMP_CTX c) {
    wr32(0xae2388u, (uint32_t)(c->r[0]));  /* 009ba1d5 MOV dword ptr [0xae2388],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba1da RET */
}
__attribute__((noinline)) void fn_009ba1e0(X86 *RECOMP_CTX c) {
    {   /* 009ba1e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba1e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ba1e0u; recomp_jump(c, 0x9ba1e5u); return;
}
__attribute__((noinline)) void fn_009ba1e5(X86 *RECOMP_CTX c) {
    wr32(0xae23d8u, (uint32_t)(c->r[0]));  /* 009ba1e5 MOV dword ptr [0xae23d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba1ea RET */
}
__attribute__((noinline)) void fn_009ba1f0(X86 *RECOMP_CTX c) {
    {   /* 009ba1f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba1f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ba1f0u; recomp_jump(c, 0x9ba1f5u); return;
}
__attribute__((noinline)) void fn_009ba1f5(X86 *RECOMP_CTX c) {
    wr32(0xae2394u, (uint32_t)(c->r[0]));  /* 009ba1f5 MOV dword ptr [0xae2394],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba1fa RET */
}
__attribute__((noinline)) void fn_009ba200(X86 *RECOMP_CTX c) {
    {   /* 009ba200 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba205u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ba200u; recomp_jump(c, 0x9ba205u); return;
}
__attribute__((noinline)) void fn_009ba205(X86 *RECOMP_CTX c) {
    wr32(0xae239cu, (uint32_t)(c->r[0]));  /* 009ba205 MOV dword ptr [0xae239c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba20a RET */
}
__attribute__((noinline)) void fn_009ba210(X86 *RECOMP_CTX c) {
    {   /* 009ba210 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba215u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ba210u; recomp_jump(c, 0x9ba215u); return;
}
__attribute__((noinline)) void fn_009ba215(X86 *RECOMP_CTX c) {
    wr32(0xae23dcu, (uint32_t)(c->r[0]));  /* 009ba215 MOV dword ptr [0xae23dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba21a RET */
}
__attribute__((noinline)) void fn_009ba220(X86 *RECOMP_CTX c) {
    {   /* 009ba220 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba225u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ba220u; recomp_jump(c, 0x9ba225u); return;
}
__attribute__((noinline)) void fn_009ba225(X86 *RECOMP_CTX c) {
    wr32(0xae23c4u, (uint32_t)(c->r[0]));  /* 009ba225 MOV dword ptr [0xae23c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba22a RET */
}
__attribute__((noinline)) void fn_009ba230(X86 *RECOMP_CTX c) {
    {   /* 009ba230 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba235u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ba230u; recomp_jump(c, 0x9ba235u); return;
}
__attribute__((noinline)) void fn_009ba235(X86 *RECOMP_CTX c) {
    wr32(0xae2398u, (uint32_t)(c->r[0]));  /* 009ba235 MOV dword ptr [0xae2398],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba23a RET */
}
__attribute__((noinline)) void fn_009ba240(X86 *RECOMP_CTX c) {
    {   /* 009ba240 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba245u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ba240u; recomp_jump(c, 0x9ba245u); return;
}
__attribute__((noinline)) void fn_009ba245(X86 *RECOMP_CTX c) {
    wr32(0xae23d4u, (uint32_t)(c->r[0]));  /* 009ba245 MOV dword ptr [0xae23d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba24a RET */
}
__attribute__((noinline)) void fn_009ba250(X86 *RECOMP_CTX c) {
    {   /* 009ba250 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba255u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ba250u; recomp_jump(c, 0x9ba255u); return;
}
__attribute__((noinline)) void fn_009ba255(X86 *RECOMP_CTX c) {
    wr32(0xae2390u, (uint32_t)(c->r[0]));  /* 009ba255 MOV dword ptr [0xae2390],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba25a RET */
}
__attribute__((noinline)) void fn_009ba260(X86 *RECOMP_CTX c) {
    {   /* 009ba260 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba265u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ba260u; recomp_jump(c, 0x9ba265u); return;
}
__attribute__((noinline)) void fn_009ba265(X86 *RECOMP_CTX c) {
    wr32(0xae23acu, (uint32_t)(c->r[0]));  /* 009ba265 MOV dword ptr [0xae23ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba26a RET */
}
__attribute__((noinline)) void fn_009ba270(X86 *RECOMP_CTX c) {
    {   /* 009ba270 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba275u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ba270u; recomp_jump(c, 0x9ba275u); return;
}
__attribute__((noinline)) void fn_009ba275(X86 *RECOMP_CTX c) {
    wr32(0xae23bcu, (uint32_t)(c->r[0]));  /* 009ba275 MOV dword ptr [0xae23bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba27a RET */
}
__attribute__((noinline)) void fn_009ba280(X86 *RECOMP_CTX c) {
    {   /* 009ba280 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba285u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ba280u; recomp_jump(c, 0x9ba285u); return;
}
__attribute__((noinline)) void fn_009ba285(X86 *RECOMP_CTX c) {
    wr32(0xae23b8u, (uint32_t)(c->r[0]));  /* 009ba285 MOV dword ptr [0xae23b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba28a RET */
}
__attribute__((noinline)) void fn_009ba290(X86 *RECOMP_CTX c) {
    {   /* 009ba290 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba295u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ba290u; recomp_jump(c, 0x9ba295u); return;
}
__attribute__((noinline)) void fn_009ba295(X86 *RECOMP_CTX c) {
    wr32(0xae23c0u, (uint32_t)(c->r[0]));  /* 009ba295 MOV dword ptr [0xae23c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba29a RET */
}
__attribute__((noinline)) void fn_009ba2a0(X86 *RECOMP_CTX c) {
    {   /* 009ba2a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba2a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ba2a0u; recomp_jump(c, 0x9ba2a5u); return;
}
__attribute__((noinline)) void fn_009ba2a5(X86 *RECOMP_CTX c) {
    wr32(0xae23b4u, (uint32_t)(c->r[0]));  /* 009ba2a5 MOV dword ptr [0xae23b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba2aa RET */
}
__attribute__((noinline)) void fn_009ba2b0(X86 *RECOMP_CTX c) {
    {   /* 009ba2b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba2b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ba2b0u; recomp_jump(c, 0x9ba2b5u); return;
}
__attribute__((noinline)) void fn_009ba2b5(X86 *RECOMP_CTX c) {
    wr32(0xae23a0u, (uint32_t)(c->r[0]));  /* 009ba2b5 MOV dword ptr [0xae23a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba2ba RET */
}
__attribute__((noinline)) void fn_009ba2c0(X86 *RECOMP_CTX c) {
    {   /* 009ba2c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba2c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ba2c0u; recomp_jump(c, 0x9ba2c5u); return;
}
__attribute__((noinline)) void fn_009ba2c5(X86 *RECOMP_CTX c) {
    wr32(0xae23c8u, (uint32_t)(c->r[0]));  /* 009ba2c5 MOV dword ptr [0xae23c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba2ca RET */
}
__attribute__((noinline)) void fn_009ba2d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae23d0u;  /* 009ba2d0 MOV ECX,0xae23d0 */
    c->eip = 0x9ba2d5u; recomp_jump(c, 0x6f0c20u); return;  /* 009ba2d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ba2e0(X86 *RECOMP_CTX c) {
    {   /* 009ba2e0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba2e5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ba2e0u; recomp_jump(c, 0x9ba2e5u); return;
}
__attribute__((noinline)) void fn_009ba2e5(X86 *RECOMP_CTX c) {
    wr32(0xae2400u, (uint32_t)(c->r[0]));  /* 009ba2e5 MOV dword ptr [0xae2400],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba2ea RET */
}
__attribute__((noinline)) void fn_009ba2f0(X86 *RECOMP_CTX c) {
    {   /* 009ba2f0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba2f5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ba2f0u; recomp_jump(c, 0x9ba2f5u); return;
}
__attribute__((noinline)) void fn_009ba2f5(X86 *RECOMP_CTX c) {
    wr32(0xae23e4u, (uint32_t)(c->r[0]));  /* 009ba2f5 MOV dword ptr [0xae23e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba2fa RET */
}
__attribute__((noinline)) void fn_009ba300(X86 *RECOMP_CTX c) {
    {   /* 009ba300 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba305u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ba300u; recomp_jump(c, 0x9ba305u); return;
}
__attribute__((noinline)) void fn_009ba305(X86 *RECOMP_CTX c) {
    wr32(0xae23fcu, (uint32_t)(c->r[0]));  /* 009ba305 MOV dword ptr [0xae23fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba30a RET */
}
__attribute__((noinline)) void fn_009ba310(X86 *RECOMP_CTX c) {
    {   /* 009ba310 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba315u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ba310u; recomp_jump(c, 0x9ba315u); return;
}
__attribute__((noinline)) void fn_009ba315(X86 *RECOMP_CTX c) {
    wr32(0xae2424u, (uint32_t)(c->r[0]));  /* 009ba315 MOV dword ptr [0xae2424],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba31a RET */
}
__attribute__((noinline)) void fn_009ba320(X86 *RECOMP_CTX c) {
    {   /* 009ba320 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba325u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ba320u; recomp_jump(c, 0x9ba325u); return;
}
__attribute__((noinline)) void fn_009ba325(X86 *RECOMP_CTX c) {
    wr32(0xae2408u, (uint32_t)(c->r[0]));  /* 009ba325 MOV dword ptr [0xae2408],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba32a RET */
}
__attribute__((noinline)) void fn_009ba330(X86 *RECOMP_CTX c) {
    {   /* 009ba330 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba335u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ba330u; recomp_jump(c, 0x9ba335u); return;
}
__attribute__((noinline)) void fn_009ba335(X86 *RECOMP_CTX c) {
    wr32(0xae23e0u, (uint32_t)(c->r[0]));  /* 009ba335 MOV dword ptr [0xae23e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba33a RET */
}
__attribute__((noinline)) void fn_009ba340(X86 *RECOMP_CTX c) {
    {   /* 009ba340 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba345u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ba340u; recomp_jump(c, 0x9ba345u); return;
}
__attribute__((noinline)) void fn_009ba345(X86 *RECOMP_CTX c) {
    wr32(0xae2430u, (uint32_t)(c->r[0]));  /* 009ba345 MOV dword ptr [0xae2430],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba34a RET */
}
__attribute__((noinline)) void fn_009ba350(X86 *RECOMP_CTX c) {
    {   /* 009ba350 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba355u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ba350u; recomp_jump(c, 0x9ba355u); return;
}
__attribute__((noinline)) void fn_009ba355(X86 *RECOMP_CTX c) {
    wr32(0xae23ecu, (uint32_t)(c->r[0]));  /* 009ba355 MOV dword ptr [0xae23ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba35a RET */
}
__attribute__((noinline)) void fn_009ba360(X86 *RECOMP_CTX c) {
    {   /* 009ba360 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba365u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ba360u; recomp_jump(c, 0x9ba365u); return;
}
__attribute__((noinline)) void fn_009ba365(X86 *RECOMP_CTX c) {
    wr32(0xae23f4u, (uint32_t)(c->r[0]));  /* 009ba365 MOV dword ptr [0xae23f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba36a RET */
}
__attribute__((noinline)) void fn_009ba370(X86 *RECOMP_CTX c) {
    {   /* 009ba370 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba375u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ba370u; recomp_jump(c, 0x9ba375u); return;
}
__attribute__((noinline)) void fn_009ba375(X86 *RECOMP_CTX c) {
    wr32(0xae2434u, (uint32_t)(c->r[0]));  /* 009ba375 MOV dword ptr [0xae2434],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba37a RET */
}
__attribute__((noinline)) void fn_009ba380(X86 *RECOMP_CTX c) {
    {   /* 009ba380 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba385u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ba380u; recomp_jump(c, 0x9ba385u); return;
}
__attribute__((noinline)) void fn_009ba385(X86 *RECOMP_CTX c) {
    wr32(0xae241cu, (uint32_t)(c->r[0]));  /* 009ba385 MOV dword ptr [0xae241c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba38a RET */
}
__attribute__((noinline)) void fn_009ba390(X86 *RECOMP_CTX c) {
    {   /* 009ba390 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba395u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ba390u; recomp_jump(c, 0x9ba395u); return;
}
__attribute__((noinline)) void fn_009ba395(X86 *RECOMP_CTX c) {
    wr32(0xae23f0u, (uint32_t)(c->r[0]));  /* 009ba395 MOV dword ptr [0xae23f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba39a RET */
}
__attribute__((noinline)) void fn_009ba3a0(X86 *RECOMP_CTX c) {
    {   /* 009ba3a0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba3a5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ba3a0u; recomp_jump(c, 0x9ba3a5u); return;
}
__attribute__((noinline)) void fn_009ba3a5(X86 *RECOMP_CTX c) {
    wr32(0xae242cu, (uint32_t)(c->r[0]));  /* 009ba3a5 MOV dword ptr [0xae242c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba3aa RET */
}
bool unit_009b599e(X86* c, uint32_t va) {
    switch (va) {
    case 0x9b599e: fn_009b599e(c); return true;
    case 0x9b59a0: fn_009b59a0(c); return true;
    case 0x9b59b4: fn_009b59b4(c); return true;
    case 0x9b59be: fn_009b59be(c); return true;
    case 0x9b59c0: fn_009b59c0(c); return true;
    case 0x9b59d4: fn_009b59d4(c); return true;
    case 0x9b59de: fn_009b59de(c); return true;
    case 0x9b59e0: fn_009b59e0(c); return true;
    case 0x9b59fd: fn_009b59fd(c); return true;
    case 0x9b5a0f: fn_009b5a0f(c); return true;
    case 0x9b5a20: fn_009b5a20(c); return true;
    case 0x9b5a22: fn_009b5a22(c); return true;
    case 0x9b5a24: fn_009b5a24(c); return true;
    case 0x9b5a38: fn_009b5a38(c); return true;
    case 0x9b5a4b: fn_009b5a4b(c); return true;
    case 0x9b5a5c: fn_009b5a5c(c); return true;
    case 0x9b5a5e: fn_009b5a5e(c); return true;
    case 0x9b5a60: fn_009b5a60(c); return true;
    case 0x9b5a70: fn_009b5a70(c); return true;
    case 0x9b5a83: fn_009b5a83(c); return true;
    case 0x9b5a94: fn_009b5a94(c); return true;
    case 0x9b5a96: fn_009b5a96(c); return true;
    case 0x9b5a98: fn_009b5a98(c); return true;
    case 0x9b5aa8: fn_009b5aa8(c); return true;
    case 0x9b5abb: fn_009b5abb(c); return true;
    case 0x9b5acc: fn_009b5acc(c); return true;
    case 0x9b5ace: fn_009b5ace(c); return true;
    case 0x9b5ad0: fn_009b5ad0(c); return true;
    case 0x9b5ae0: fn_009b5ae0(c); return true;
    case 0x9b5af3: fn_009b5af3(c); return true;
    case 0x9b5b04: fn_009b5b04(c); return true;
    case 0x9b5b06: fn_009b5b06(c); return true;
    case 0x9b5b08: fn_009b5b08(c); return true;
    case 0x9b5b18: fn_009b5b18(c); return true;
    case 0x9b5b2b: fn_009b5b2b(c); return true;
    case 0x9b5b3c: fn_009b5b3c(c); return true;
    case 0x9b5b3e: fn_009b5b3e(c); return true;
    case 0x9b5b40: fn_009b5b40(c); return true;
    case 0x9b5b50: fn_009b5b50(c); return true;
    case 0x9b5b63: fn_009b5b63(c); return true;
    case 0x9b5b74: fn_009b5b74(c); return true;
    case 0x9b5b76: fn_009b5b76(c); return true;
    case 0x9b5b78: fn_009b5b78(c); return true;
    case 0x9b5b88: fn_009b5b88(c); return true;
    case 0x9b5b9b: fn_009b5b9b(c); return true;
    case 0x9b5bac: fn_009b5bac(c); return true;
    case 0x9b5bae: fn_009b5bae(c); return true;
    case 0x9b5bb0: fn_009b5bb0(c); return true;
    case 0x9b5bc0: fn_009b5bc0(c); return true;
    case 0x9b5bd3: fn_009b5bd3(c); return true;
    case 0x9b5be4: fn_009b5be4(c); return true;
    case 0x9b5be6: fn_009b5be6(c); return true;
    case 0x9b5be8: fn_009b5be8(c); return true;
    case 0x9b5bf8: fn_009b5bf8(c); return true;
    case 0x9b5c0b: fn_009b5c0b(c); return true;
    case 0x9b5c1c: fn_009b5c1c(c); return true;
    case 0x9b5c1e: fn_009b5c1e(c); return true;
    case 0x9b5c20: fn_009b5c20(c); return true;
    case 0x9b5c30: fn_009b5c30(c); return true;
    case 0x9b5c43: fn_009b5c43(c); return true;
    case 0x9b5c54: fn_009b5c54(c); return true;
    case 0x9b5c56: fn_009b5c56(c); return true;
    case 0x9b5c58: fn_009b5c58(c); return true;
    case 0x9b5c68: fn_009b5c68(c); return true;
    case 0x9b5c7b: fn_009b5c7b(c); return true;
    case 0x9b5c8c: fn_009b5c8c(c); return true;
    case 0x9b5c8e: fn_009b5c8e(c); return true;
    case 0x9b5c90: fn_009b5c90(c); return true;
    case 0x9b5ca0: fn_009b5ca0(c); return true;
    case 0x9b5cb3: fn_009b5cb3(c); return true;
    case 0x9b5cc4: fn_009b5cc4(c); return true;
    case 0x9b5cc6: fn_009b5cc6(c); return true;
    case 0x9b5cc8: fn_009b5cc8(c); return true;
    case 0x9b5cd8: fn_009b5cd8(c); return true;
    case 0x9b5ceb: fn_009b5ceb(c); return true;
    case 0x9b5cfc: fn_009b5cfc(c); return true;
    case 0x9b5cfe: fn_009b5cfe(c); return true;
    case 0x9b5d00: fn_009b5d00(c); return true;
    case 0x9b5d10: fn_009b5d10(c); return true;
    case 0x9b5d23: fn_009b5d23(c); return true;
    case 0x9b5d34: fn_009b5d34(c); return true;
    case 0x9b5d36: fn_009b5d36(c); return true;
    case 0x9b5d38: fn_009b5d38(c); return true;
    case 0x9b5d48: fn_009b5d48(c); return true;
    case 0x9b5d5b: fn_009b5d5b(c); return true;
    case 0x9b5d6c: fn_009b5d6c(c); return true;
    case 0x9b5d6e: fn_009b5d6e(c); return true;
    case 0x9b5d70: fn_009b5d70(c); return true;
    case 0x9b5d80: fn_009b5d80(c); return true;
    case 0x9b5d93: fn_009b5d93(c); return true;
    case 0x9b5da4: fn_009b5da4(c); return true;
    case 0x9b5da6: fn_009b5da6(c); return true;
    case 0x9b5da8: fn_009b5da8(c); return true;
    case 0x9b5db8: fn_009b5db8(c); return true;
    case 0x9b5dcb: fn_009b5dcb(c); return true;
    case 0x9b5ddc: fn_009b5ddc(c); return true;
    case 0x9b5dde: fn_009b5dde(c); return true;
    case 0x9b5de0: fn_009b5de0(c); return true;
    case 0x9b5df0: fn_009b5df0(c); return true;
    case 0x9b5e04: fn_009b5e04(c); return true;
    case 0x9b5e15: fn_009b5e15(c); return true;
    case 0x9b5e29: fn_009b5e29(c); return true;
    case 0x9b5e40: fn_009b5e40(c); return true;
    case 0x9b5e54: fn_009b5e54(c); return true;
    case 0x9b5e5e: fn_009b5e5e(c); return true;
    case 0x9b5e60: fn_009b5e60(c); return true;
    case 0x9b5e74: fn_009b5e74(c); return true;
    case 0x9b5e7e: fn_009b5e7e(c); return true;
    case 0x9b5e80: fn_009b5e80(c); return true;
    case 0x9b5e94: fn_009b5e94(c); return true;
    case 0x9b5e9e: fn_009b5e9e(c); return true;
    case 0x9b5ea0: fn_009b5ea0(c); return true;
    case 0x9b5ea5: fn_009b5ea5(c); return true;
    case 0x9b5eb0: fn_009b5eb0(c); return true;
    case 0x9b5eb5: fn_009b5eb5(c); return true;
    case 0x9b5ec0: fn_009b5ec0(c); return true;
    case 0x9b5ec5: fn_009b5ec5(c); return true;
    case 0x9b5ed0: fn_009b5ed0(c); return true;
    case 0x9b5ed5: fn_009b5ed5(c); return true;
    case 0x9b5ee0: fn_009b5ee0(c); return true;
    case 0x9b5ee5: fn_009b5ee5(c); return true;
    case 0x9b5ef0: fn_009b5ef0(c); return true;
    case 0x9b5ef5: fn_009b5ef5(c); return true;
    case 0x9b5f00: fn_009b5f00(c); return true;
    case 0x9b5f05: fn_009b5f05(c); return true;
    case 0x9b5f10: fn_009b5f10(c); return true;
    case 0x9b5f15: fn_009b5f15(c); return true;
    case 0x9b5f20: fn_009b5f20(c); return true;
    case 0x9b5f25: fn_009b5f25(c); return true;
    case 0x9b5f30: fn_009b5f30(c); return true;
    case 0x9b5f35: fn_009b5f35(c); return true;
    case 0x9b5f40: fn_009b5f40(c); return true;
    case 0x9b5f45: fn_009b5f45(c); return true;
    case 0x9b5f50: fn_009b5f50(c); return true;
    case 0x9b5f55: fn_009b5f55(c); return true;
    case 0x9b5f60: fn_009b5f60(c); return true;
    case 0x9b5f65: fn_009b5f65(c); return true;
    case 0x9b5f70: fn_009b5f70(c); return true;
    case 0x9b5f75: fn_009b5f75(c); return true;
    case 0x9b5f80: fn_009b5f80(c); return true;
    case 0x9b5f85: fn_009b5f85(c); return true;
    case 0x9b5f90: fn_009b5f90(c); return true;
    case 0x9b5f95: fn_009b5f95(c); return true;
    case 0x9b5fa0: fn_009b5fa0(c); return true;
    case 0x9b5fa5: fn_009b5fa5(c); return true;
    case 0x9b5fb0: fn_009b5fb0(c); return true;
    case 0x9b5fb5: fn_009b5fb5(c); return true;
    case 0x9b5fc0: fn_009b5fc0(c); return true;
    case 0x9b5fc5: fn_009b5fc5(c); return true;
    case 0x9b5fd0: fn_009b5fd0(c); return true;
    case 0x9b5fd5: fn_009b5fd5(c); return true;
    case 0x9b5fe0: fn_009b5fe0(c); return true;
    case 0x9b5fe5: fn_009b5fe5(c); return true;
    case 0x9b5ff0: fn_009b5ff0(c); return true;
    case 0x9b6000: fn_009b6000(c); return true;
    case 0x9b6014: fn_009b6014(c); return true;
    case 0x9b6020: fn_009b6020(c); return true;
    case 0x9b6034: fn_009b6034(c); return true;
    case 0x9b603e: fn_009b603e(c); return true;
    case 0x9b6040: fn_009b6040(c); return true;
    case 0x9b6054: fn_009b6054(c); return true;
    case 0x9b605e: fn_009b605e(c); return true;
    case 0x9b6060: fn_009b6060(c); return true;
    case 0x9b6074: fn_009b6074(c); return true;
    case 0x9b607e: fn_009b607e(c); return true;
    case 0x9b6080: fn_009b6080(c); return true;
    case 0x9b6094: fn_009b6094(c); return true;
    case 0x9b609e: fn_009b609e(c); return true;
    case 0x9b60a0: fn_009b60a0(c); return true;
    case 0x9b60b4: fn_009b60b4(c); return true;
    case 0x9b60be: fn_009b60be(c); return true;
    case 0x9b60c0: fn_009b60c0(c); return true;
    case 0x9b60d4: fn_009b60d4(c); return true;
    case 0x9b60de: fn_009b60de(c); return true;
    case 0x9b60e0: fn_009b60e0(c); return true;
    case 0x9b60f4: fn_009b60f4(c); return true;
    case 0x9b60fe: fn_009b60fe(c); return true;
    case 0x9b6100: fn_009b6100(c); return true;
    case 0x9b6114: fn_009b6114(c); return true;
    case 0x9b611e: fn_009b611e(c); return true;
    case 0x9b6120: fn_009b6120(c); return true;
    case 0x9b6134: fn_009b6134(c); return true;
    case 0x9b613e: fn_009b613e(c); return true;
    case 0x9b6140: fn_009b6140(c); return true;
    case 0x9b6154: fn_009b6154(c); return true;
    case 0x9b615e: fn_009b615e(c); return true;
    case 0x9b6160: fn_009b6160(c); return true;
    case 0x9b6174: fn_009b6174(c); return true;
    case 0x9b617e: fn_009b617e(c); return true;
    case 0x9b6180: fn_009b6180(c); return true;
    case 0x9b6194: fn_009b6194(c); return true;
    case 0x9b619e: fn_009b619e(c); return true;
    case 0x9b61a0: fn_009b61a0(c); return true;
    case 0x9b61b4: fn_009b61b4(c); return true;
    case 0x9b61be: fn_009b61be(c); return true;
    case 0x9b61c0: fn_009b61c0(c); return true;
    case 0x9b61d4: fn_009b61d4(c); return true;
    case 0x9b61de: fn_009b61de(c); return true;
    case 0x9b61e0: fn_009b61e0(c); return true;
    case 0x9b61f4: fn_009b61f4(c); return true;
    case 0x9b61fe: fn_009b61fe(c); return true;
    case 0x9b6200: fn_009b6200(c); return true;
    case 0x9b6211: fn_009b6211(c); return true;
    case 0x9b621b: fn_009b621b(c); return true;
    case 0x9b6220: fn_009b6220(c); return true;
    case 0x9b6231: fn_009b6231(c); return true;
    case 0x9b623b: fn_009b623b(c); return true;
    case 0x9b6240: fn_009b6240(c); return true;
    case 0x9b6254: fn_009b6254(c); return true;
    case 0x9b625e: fn_009b625e(c); return true;
    case 0x9b6260: fn_009b6260(c); return true;
    case 0x9b6271: fn_009b6271(c); return true;
    case 0x9b627b: fn_009b627b(c); return true;
    case 0x9b6280: fn_009b6280(c); return true;
    case 0x9b6285: fn_009b6285(c); return true;
    case 0x9b6290: fn_009b6290(c); return true;
    case 0x9b6295: fn_009b6295(c); return true;
    case 0x9b62a0: fn_009b62a0(c); return true;
    case 0x9b62a5: fn_009b62a5(c); return true;
    case 0x9b62b0: fn_009b62b0(c); return true;
    case 0x9b62b5: fn_009b62b5(c); return true;
    case 0x9b62c0: fn_009b62c0(c); return true;
    case 0x9b62c5: fn_009b62c5(c); return true;
    case 0x9b62d0: fn_009b62d0(c); return true;
    case 0x9b62d5: fn_009b62d5(c); return true;
    case 0x9b62e0: fn_009b62e0(c); return true;
    case 0x9b62e5: fn_009b62e5(c); return true;
    case 0x9b62f0: fn_009b62f0(c); return true;
    case 0x9b62f5: fn_009b62f5(c); return true;
    case 0x9b6300: fn_009b6300(c); return true;
    case 0x9b6305: fn_009b6305(c); return true;
    case 0x9b6310: fn_009b6310(c); return true;
    case 0x9b6315: fn_009b6315(c); return true;
    case 0x9b6320: fn_009b6320(c); return true;
    case 0x9b6325: fn_009b6325(c); return true;
    case 0x9b6330: fn_009b6330(c); return true;
    case 0x9b6335: fn_009b6335(c); return true;
    case 0x9b6340: fn_009b6340(c); return true;
    case 0x9b6345: fn_009b6345(c); return true;
    case 0x9b6350: fn_009b6350(c); return true;
    case 0x9b6355: fn_009b6355(c); return true;
    case 0x9b6360: fn_009b6360(c); return true;
    case 0x9b6365: fn_009b6365(c); return true;
    case 0x9b6370: fn_009b6370(c); return true;
    case 0x9b6375: fn_009b6375(c); return true;
    case 0x9b6380: fn_009b6380(c); return true;
    case 0x9b6385: fn_009b6385(c); return true;
    case 0x9b6390: fn_009b6390(c); return true;
    case 0x9b6395: fn_009b6395(c); return true;
    case 0x9b63a0: fn_009b63a0(c); return true;
    case 0x9b63a5: fn_009b63a5(c); return true;
    case 0x9b63b0: fn_009b63b0(c); return true;
    case 0x9b63b5: fn_009b63b5(c); return true;
    case 0x9b63c0: fn_009b63c0(c); return true;
    case 0x9b63c5: fn_009b63c5(c); return true;
    case 0x9b63d0: fn_009b63d0(c); return true;
    case 0x9b63e0: fn_009b63e0(c); return true;
    case 0x9b63e5: fn_009b63e5(c); return true;
    case 0x9b63f0: fn_009b63f0(c); return true;
    case 0x9b63f5: fn_009b63f5(c); return true;
    case 0x9b6400: fn_009b6400(c); return true;
    case 0x9b6405: fn_009b6405(c); return true;
    case 0x9b6410: fn_009b6410(c); return true;
    case 0x9b6415: fn_009b6415(c); return true;
    case 0x9b6420: fn_009b6420(c); return true;
    case 0x9b6425: fn_009b6425(c); return true;
    case 0x9b6430: fn_009b6430(c); return true;
    case 0x9b6435: fn_009b6435(c); return true;
    case 0x9b6440: fn_009b6440(c); return true;
    case 0x9b6445: fn_009b6445(c); return true;
    case 0x9b6450: fn_009b6450(c); return true;
    case 0x9b6455: fn_009b6455(c); return true;
    case 0x9b6460: fn_009b6460(c); return true;
    case 0x9b6465: fn_009b6465(c); return true;
    case 0x9b6470: fn_009b6470(c); return true;
    case 0x9b6475: fn_009b6475(c); return true;
    case 0x9b6480: fn_009b6480(c); return true;
    case 0x9b6485: fn_009b6485(c); return true;
    case 0x9b6490: fn_009b6490(c); return true;
    case 0x9b6495: fn_009b6495(c); return true;
    case 0x9b64a0: fn_009b64a0(c); return true;
    case 0x9b64a5: fn_009b64a5(c); return true;
    case 0x9b64b0: fn_009b64b0(c); return true;
    case 0x9b64b5: fn_009b64b5(c); return true;
    case 0x9b64c0: fn_009b64c0(c); return true;
    case 0x9b64c5: fn_009b64c5(c); return true;
    case 0x9b64d0: fn_009b64d0(c); return true;
    case 0x9b64d5: fn_009b64d5(c); return true;
    case 0x9b64e0: fn_009b64e0(c); return true;
    case 0x9b64e5: fn_009b64e5(c); return true;
    case 0x9b64f0: fn_009b64f0(c); return true;
    case 0x9b64f5: fn_009b64f5(c); return true;
    case 0x9b6500: fn_009b6500(c); return true;
    case 0x9b6505: fn_009b6505(c); return true;
    case 0x9b6510: fn_009b6510(c); return true;
    case 0x9b6515: fn_009b6515(c); return true;
    case 0x9b6520: fn_009b6520(c); return true;
    case 0x9b6525: fn_009b6525(c); return true;
    case 0x9b6530: fn_009b6530(c); return true;
    case 0x9b6540: fn_009b6540(c); return true;
    case 0x9b654b: fn_009b654b(c); return true;
    case 0x9b6555: fn_009b6555(c); return true;
    case 0x9b6560: fn_009b6560(c); return true;
    case 0x9b6571: fn_009b6571(c); return true;
    case 0x9b657b: fn_009b657b(c); return true;
    case 0x9b6580: fn_009b6580(c); return true;
    case 0x9b6591: fn_009b6591(c); return true;
    case 0x9b659b: fn_009b659b(c); return true;
    case 0x9b65a0: fn_009b65a0(c); return true;
    case 0x9b65b1: fn_009b65b1(c); return true;
    case 0x9b65bb: fn_009b65bb(c); return true;
    case 0x9b65c0: fn_009b65c0(c); return true;
    case 0x9b65d4: fn_009b65d4(c); return true;
    case 0x9b65de: fn_009b65de(c); return true;
    case 0x9b65e0: fn_009b65e0(c); return true;
    case 0x9b65f4: fn_009b65f4(c); return true;
    case 0x9b65fe: fn_009b65fe(c); return true;
    case 0x9b6600: fn_009b6600(c); return true;
    case 0x9b6611: fn_009b6611(c); return true;
    case 0x9b661b: fn_009b661b(c); return true;
    case 0x9b6620: fn_009b6620(c); return true;
    case 0x9b6631: fn_009b6631(c); return true;
    case 0x9b663b: fn_009b663b(c); return true;
    case 0x9b6640: fn_009b6640(c); return true;
    case 0x9b664a: fn_009b664a(c); return true;
    case 0x9b6654: fn_009b6654(c); return true;
    case 0x9b6660: fn_009b6660(c); return true;
    case 0x9b6674: fn_009b6674(c); return true;
    case 0x9b667e: fn_009b667e(c); return true;
    case 0x9b6680: fn_009b6680(c); return true;
    case 0x9b6694: fn_009b6694(c); return true;
    case 0x9b669e: fn_009b669e(c); return true;
    case 0x9b66a0: fn_009b66a0(c); return true;
    case 0x9b66b1: fn_009b66b1(c); return true;
    case 0x9b66bb: fn_009b66bb(c); return true;
    case 0x9b66c0: fn_009b66c0(c); return true;
    case 0x9b66d1: fn_009b66d1(c); return true;
    case 0x9b66db: fn_009b66db(c); return true;
    case 0x9b66e0: fn_009b66e0(c); return true;
    case 0x9b66f1: fn_009b66f1(c); return true;
    case 0x9b66fb: fn_009b66fb(c); return true;
    case 0x9b6700: fn_009b6700(c); return true;
    case 0x9b6712: fn_009b6712(c); return true;
    case 0x9b6721: fn_009b6721(c); return true;
    case 0x9b6730: fn_009b6730(c); return true;
    case 0x9b673a: fn_009b673a(c); return true;
    case 0x9b6744: fn_009b6744(c); return true;
    case 0x9b6750: fn_009b6750(c); return true;
    case 0x9b6755: fn_009b6755(c); return true;
    case 0x9b6760: fn_009b6760(c); return true;
    case 0x9b6765: fn_009b6765(c); return true;
    case 0x9b6770: fn_009b6770(c); return true;
    case 0x9b6775: fn_009b6775(c); return true;
    case 0x9b6780: fn_009b6780(c); return true;
    case 0x9b6785: fn_009b6785(c); return true;
    case 0x9b6790: fn_009b6790(c); return true;
    case 0x9b6795: fn_009b6795(c); return true;
    case 0x9b67a0: fn_009b67a0(c); return true;
    case 0x9b67a5: fn_009b67a5(c); return true;
    case 0x9b67b0: fn_009b67b0(c); return true;
    case 0x9b67b5: fn_009b67b5(c); return true;
    case 0x9b67c0: fn_009b67c0(c); return true;
    case 0x9b67c5: fn_009b67c5(c); return true;
    case 0x9b67d0: fn_009b67d0(c); return true;
    case 0x9b67d5: fn_009b67d5(c); return true;
    case 0x9b67e0: fn_009b67e0(c); return true;
    case 0x9b67e5: fn_009b67e5(c); return true;
    case 0x9b67f0: fn_009b67f0(c); return true;
    case 0x9b67f5: fn_009b67f5(c); return true;
    case 0x9b6800: fn_009b6800(c); return true;
    case 0x9b6805: fn_009b6805(c); return true;
    case 0x9b6810: fn_009b6810(c); return true;
    case 0x9b6815: fn_009b6815(c); return true;
    case 0x9b6820: fn_009b6820(c); return true;
    case 0x9b6825: fn_009b6825(c); return true;
    case 0x9b6830: fn_009b6830(c); return true;
    case 0x9b6835: fn_009b6835(c); return true;
    case 0x9b6840: fn_009b6840(c); return true;
    case 0x9b6845: fn_009b6845(c); return true;
    case 0x9b6850: fn_009b6850(c); return true;
    case 0x9b6855: fn_009b6855(c); return true;
    case 0x9b6860: fn_009b6860(c); return true;
    case 0x9b6865: fn_009b6865(c); return true;
    case 0x9b6870: fn_009b6870(c); return true;
    case 0x9b6875: fn_009b6875(c); return true;
    case 0x9b6880: fn_009b6880(c); return true;
    case 0x9b6885: fn_009b6885(c); return true;
    case 0x9b6890: fn_009b6890(c); return true;
    case 0x9b6895: fn_009b6895(c); return true;
    case 0x9b68a0: fn_009b68a0(c); return true;
    case 0x9b68b0: fn_009b68b0(c); return true;
    case 0x9b68c4: fn_009b68c4(c); return true;
    case 0x9b68d0: fn_009b68d0(c); return true;
    case 0x9b68d5: fn_009b68d5(c); return true;
    case 0x9b68e0: fn_009b68e0(c); return true;
    case 0x9b68e5: fn_009b68e5(c); return true;
    case 0x9b68f0: fn_009b68f0(c); return true;
    case 0x9b68f5: fn_009b68f5(c); return true;
    case 0x9b6900: fn_009b6900(c); return true;
    case 0x9b6905: fn_009b6905(c); return true;
    case 0x9b6910: fn_009b6910(c); return true;
    case 0x9b6915: fn_009b6915(c); return true;
    case 0x9b6920: fn_009b6920(c); return true;
    case 0x9b6925: fn_009b6925(c); return true;
    case 0x9b6930: fn_009b6930(c); return true;
    case 0x9b6935: fn_009b6935(c); return true;
    case 0x9b6940: fn_009b6940(c); return true;
    case 0x9b6945: fn_009b6945(c); return true;
    case 0x9b6950: fn_009b6950(c); return true;
    case 0x9b6955: fn_009b6955(c); return true;
    case 0x9b6960: fn_009b6960(c); return true;
    case 0x9b6965: fn_009b6965(c); return true;
    case 0x9b6970: fn_009b6970(c); return true;
    case 0x9b6975: fn_009b6975(c); return true;
    case 0x9b6980: fn_009b6980(c); return true;
    case 0x9b6985: fn_009b6985(c); return true;
    case 0x9b6990: fn_009b6990(c); return true;
    case 0x9b6995: fn_009b6995(c); return true;
    case 0x9b69a0: fn_009b69a0(c); return true;
    case 0x9b69a5: fn_009b69a5(c); return true;
    case 0x9b69b0: fn_009b69b0(c); return true;
    case 0x9b69b5: fn_009b69b5(c); return true;
    case 0x9b69c0: fn_009b69c0(c); return true;
    case 0x9b69c5: fn_009b69c5(c); return true;
    case 0x9b69d0: fn_009b69d0(c); return true;
    case 0x9b69d5: fn_009b69d5(c); return true;
    case 0x9b69e0: fn_009b69e0(c); return true;
    case 0x9b69e5: fn_009b69e5(c); return true;
    case 0x9b69f0: fn_009b69f0(c); return true;
    case 0x9b69f5: fn_009b69f5(c); return true;
    case 0x9b6a00: fn_009b6a00(c); return true;
    case 0x9b6a05: fn_009b6a05(c); return true;
    case 0x9b6a10: fn_009b6a10(c); return true;
    case 0x9b6a15: fn_009b6a15(c); return true;
    case 0x9b6a20: fn_009b6a20(c); return true;
    case 0x9b6a30: fn_009b6a30(c); return true;
    case 0x9b6a44: fn_009b6a44(c); return true;
    case 0x9b6a50: fn_009b6a50(c); return true;
    case 0x9b6a61: fn_009b6a61(c); return true;
    case 0x9b6a70: fn_009b6a70(c); return true;
    case 0x9b6a84: fn_009b6a84(c); return true;
    case 0x9b6a90: fn_009b6a90(c); return true;
    case 0x9b6aa4: fn_009b6aa4(c); return true;
    case 0x9b6ab0: fn_009b6ab0(c); return true;
    case 0x9b6ab5: fn_009b6ab5(c); return true;
    case 0x9b6ac0: fn_009b6ac0(c); return true;
    case 0x9b6ac5: fn_009b6ac5(c); return true;
    case 0x9b6ad0: fn_009b6ad0(c); return true;
    case 0x9b6ad5: fn_009b6ad5(c); return true;
    case 0x9b6ae0: fn_009b6ae0(c); return true;
    case 0x9b6ae5: fn_009b6ae5(c); return true;
    case 0x9b6af0: fn_009b6af0(c); return true;
    case 0x9b6af5: fn_009b6af5(c); return true;
    case 0x9b6b00: fn_009b6b00(c); return true;
    case 0x9b6b05: fn_009b6b05(c); return true;
    case 0x9b6b10: fn_009b6b10(c); return true;
    case 0x9b6b15: fn_009b6b15(c); return true;
    case 0x9b6b20: fn_009b6b20(c); return true;
    case 0x9b6b25: fn_009b6b25(c); return true;
    case 0x9b6b30: fn_009b6b30(c); return true;
    case 0x9b6b35: fn_009b6b35(c); return true;
    case 0x9b6b40: fn_009b6b40(c); return true;
    case 0x9b6b45: fn_009b6b45(c); return true;
    case 0x9b6b50: fn_009b6b50(c); return true;
    case 0x9b6b55: fn_009b6b55(c); return true;
    case 0x9b6b60: fn_009b6b60(c); return true;
    case 0x9b6b65: fn_009b6b65(c); return true;
    case 0x9b6b70: fn_009b6b70(c); return true;
    case 0x9b6b75: fn_009b6b75(c); return true;
    case 0x9b6b80: fn_009b6b80(c); return true;
    case 0x9b6b85: fn_009b6b85(c); return true;
    case 0x9b6b90: fn_009b6b90(c); return true;
    case 0x9b6b95: fn_009b6b95(c); return true;
    case 0x9b6ba0: fn_009b6ba0(c); return true;
    case 0x9b6ba5: fn_009b6ba5(c); return true;
    case 0x9b6bb0: fn_009b6bb0(c); return true;
    case 0x9b6bb5: fn_009b6bb5(c); return true;
    case 0x9b6bc0: fn_009b6bc0(c); return true;
    case 0x9b6bc5: fn_009b6bc5(c); return true;
    case 0x9b6bd0: fn_009b6bd0(c); return true;
    case 0x9b6bd5: fn_009b6bd5(c); return true;
    case 0x9b6be0: fn_009b6be0(c); return true;
    case 0x9b6be5: fn_009b6be5(c); return true;
    case 0x9b6bf0: fn_009b6bf0(c); return true;
    case 0x9b6bf5: fn_009b6bf5(c); return true;
    case 0x9b6c00: fn_009b6c00(c); return true;
    case 0x9b6c10: fn_009b6c10(c); return true;
    case 0x9b6c24: fn_009b6c24(c); return true;
    case 0x9b6c30: fn_009b6c30(c); return true;
    case 0x9b6c35: fn_009b6c35(c); return true;
    case 0x9b6c40: fn_009b6c40(c); return true;
    case 0x9b6c45: fn_009b6c45(c); return true;
    case 0x9b6c50: fn_009b6c50(c); return true;
    case 0x9b6c55: fn_009b6c55(c); return true;
    case 0x9b6c60: fn_009b6c60(c); return true;
    case 0x9b6c65: fn_009b6c65(c); return true;
    case 0x9b6c70: fn_009b6c70(c); return true;
    case 0x9b6c75: fn_009b6c75(c); return true;
    case 0x9b6c80: fn_009b6c80(c); return true;
    case 0x9b6c85: fn_009b6c85(c); return true;
    case 0x9b6c90: fn_009b6c90(c); return true;
    case 0x9b6c95: fn_009b6c95(c); return true;
    case 0x9b6ca0: fn_009b6ca0(c); return true;
    case 0x9b6ca5: fn_009b6ca5(c); return true;
    case 0x9b6cb0: fn_009b6cb0(c); return true;
    case 0x9b6cb5: fn_009b6cb5(c); return true;
    case 0x9b6cc0: fn_009b6cc0(c); return true;
    case 0x9b6cc5: fn_009b6cc5(c); return true;
    case 0x9b6cd0: fn_009b6cd0(c); return true;
    case 0x9b6cd5: fn_009b6cd5(c); return true;
    case 0x9b6ce0: fn_009b6ce0(c); return true;
    case 0x9b6ce5: fn_009b6ce5(c); return true;
    case 0x9b6cf0: fn_009b6cf0(c); return true;
    case 0x9b6cf5: fn_009b6cf5(c); return true;
    case 0x9b6d00: fn_009b6d00(c); return true;
    case 0x9b6d05: fn_009b6d05(c); return true;
    case 0x9b6d10: fn_009b6d10(c); return true;
    case 0x9b6d15: fn_009b6d15(c); return true;
    case 0x9b6d20: fn_009b6d20(c); return true;
    case 0x9b6d25: fn_009b6d25(c); return true;
    case 0x9b6d30: fn_009b6d30(c); return true;
    case 0x9b6d35: fn_009b6d35(c); return true;
    case 0x9b6d40: fn_009b6d40(c); return true;
    case 0x9b6d45: fn_009b6d45(c); return true;
    case 0x9b6d50: fn_009b6d50(c); return true;
    case 0x9b6d55: fn_009b6d55(c); return true;
    case 0x9b6d60: fn_009b6d60(c); return true;
    case 0x9b6d65: fn_009b6d65(c); return true;
    case 0x9b6d70: fn_009b6d70(c); return true;
    case 0x9b6d75: fn_009b6d75(c); return true;
    case 0x9b6d80: fn_009b6d80(c); return true;
    case 0x9b6d90: fn_009b6d90(c); return true;
    case 0x9b6da4: fn_009b6da4(c); return true;
    case 0x9b6dae: fn_009b6dae(c); return true;
    case 0x9b6db0: fn_009b6db0(c); return true;
    case 0x9b6dc4: fn_009b6dc4(c); return true;
    case 0x9b6dce: fn_009b6dce(c); return true;
    case 0x9b6dd0: fn_009b6dd0(c); return true;
    case 0x9b6de4: fn_009b6de4(c); return true;
    case 0x9b6dee: fn_009b6dee(c); return true;
    case 0x9b6df0: fn_009b6df0(c); return true;
    case 0x9b6e04: fn_009b6e04(c); return true;
    case 0x9b6e0e: fn_009b6e0e(c); return true;
    case 0x9b6e10: fn_009b6e10(c); return true;
    case 0x9b6e24: fn_009b6e24(c); return true;
    case 0x9b6e2e: fn_009b6e2e(c); return true;
    case 0x9b6e30: fn_009b6e30(c); return true;
    case 0x9b6e44: fn_009b6e44(c); return true;
    case 0x9b6e4e: fn_009b6e4e(c); return true;
    case 0x9b6e50: fn_009b6e50(c); return true;
    case 0x9b6e64: fn_009b6e64(c); return true;
    case 0x9b6e6e: fn_009b6e6e(c); return true;
    case 0x9b6e70: fn_009b6e70(c); return true;
    case 0x9b6e84: fn_009b6e84(c); return true;
    case 0x9b6e8e: fn_009b6e8e(c); return true;
    case 0x9b6e90: fn_009b6e90(c); return true;
    case 0x9b6ea4: fn_009b6ea4(c); return true;
    case 0x9b6eae: fn_009b6eae(c); return true;
    case 0x9b6eb0: fn_009b6eb0(c); return true;
    case 0x9b6ec4: fn_009b6ec4(c); return true;
    case 0x9b6ece: fn_009b6ece(c); return true;
    case 0x9b6ed0: fn_009b6ed0(c); return true;
    case 0x9b6ee1: fn_009b6ee1(c); return true;
    case 0x9b6eeb: fn_009b6eeb(c); return true;
    case 0x9b6ef0: fn_009b6ef0(c); return true;
    case 0x9b6f01: fn_009b6f01(c); return true;
    case 0x9b6f0b: fn_009b6f0b(c); return true;
    case 0x9b6f10: fn_009b6f10(c); return true;
    case 0x9b6f24: fn_009b6f24(c); return true;
    case 0x9b6f2e: fn_009b6f2e(c); return true;
    case 0x9b6f30: fn_009b6f30(c); return true;
    case 0x9b6f44: fn_009b6f44(c); return true;
    case 0x9b6f4e: fn_009b6f4e(c); return true;
    case 0x9b6f50: fn_009b6f50(c); return true;
    case 0x9b6f64: fn_009b6f64(c); return true;
    case 0x9b6f6e: fn_009b6f6e(c); return true;
    case 0x9b6f70: fn_009b6f70(c); return true;
    case 0x9b6f84: fn_009b6f84(c); return true;
    case 0x9b6f8e: fn_009b6f8e(c); return true;
    case 0x9b6f90: fn_009b6f90(c); return true;
    case 0x9b6fa4: fn_009b6fa4(c); return true;
    case 0x9b6fae: fn_009b6fae(c); return true;
    case 0x9b6fb0: fn_009b6fb0(c); return true;
    case 0x9b6fc4: fn_009b6fc4(c); return true;
    case 0x9b6fce: fn_009b6fce(c); return true;
    case 0x9b6fd0: fn_009b6fd0(c); return true;
    case 0x9b6fe4: fn_009b6fe4(c); return true;
    case 0x9b6fee: fn_009b6fee(c); return true;
    case 0x9b6ff0: fn_009b6ff0(c); return true;
    case 0x9b7004: fn_009b7004(c); return true;
    case 0x9b700e: fn_009b700e(c); return true;
    case 0x9b7010: fn_009b7010(c); return true;
    case 0x9b7024: fn_009b7024(c); return true;
    case 0x9b702e: fn_009b702e(c); return true;
    case 0x9b7030: fn_009b7030(c); return true;
    case 0x9b703a: fn_009b703a(c); return true;
    case 0x9b7044: fn_009b7044(c); return true;
    case 0x9b7050: fn_009b7050(c); return true;
    case 0x9b705a: fn_009b705a(c); return true;
    case 0x9b7064: fn_009b7064(c); return true;
    case 0x9b7070: fn_009b7070(c); return true;
    case 0x9b7075: fn_009b7075(c); return true;
    case 0x9b7080: fn_009b7080(c); return true;
    case 0x9b7085: fn_009b7085(c); return true;
    case 0x9b7090: fn_009b7090(c); return true;
    case 0x9b7095: fn_009b7095(c); return true;
    case 0x9b70a0: fn_009b70a0(c); return true;
    case 0x9b70a5: fn_009b70a5(c); return true;
    case 0x9b70b0: fn_009b70b0(c); return true;
    case 0x9b70b5: fn_009b70b5(c); return true;
    case 0x9b70c0: fn_009b70c0(c); return true;
    case 0x9b70c5: fn_009b70c5(c); return true;
    case 0x9b70d0: fn_009b70d0(c); return true;
    case 0x9b70d5: fn_009b70d5(c); return true;
    case 0x9b70e0: fn_009b70e0(c); return true;
    case 0x9b70e5: fn_009b70e5(c); return true;
    case 0x9b70f0: fn_009b70f0(c); return true;
    case 0x9b70f5: fn_009b70f5(c); return true;
    case 0x9b7100: fn_009b7100(c); return true;
    case 0x9b7105: fn_009b7105(c); return true;
    case 0x9b7110: fn_009b7110(c); return true;
    case 0x9b7115: fn_009b7115(c); return true;
    case 0x9b7120: fn_009b7120(c); return true;
    case 0x9b7125: fn_009b7125(c); return true;
    case 0x9b7130: fn_009b7130(c); return true;
    case 0x9b7135: fn_009b7135(c); return true;
    case 0x9b7140: fn_009b7140(c); return true;
    case 0x9b7145: fn_009b7145(c); return true;
    case 0x9b7150: fn_009b7150(c); return true;
    case 0x9b7155: fn_009b7155(c); return true;
    case 0x9b7160: fn_009b7160(c); return true;
    case 0x9b7165: fn_009b7165(c); return true;
    case 0x9b7170: fn_009b7170(c); return true;
    case 0x9b7175: fn_009b7175(c); return true;
    case 0x9b7180: fn_009b7180(c); return true;
    case 0x9b7185: fn_009b7185(c); return true;
    case 0x9b7190: fn_009b7190(c); return true;
    case 0x9b7195: fn_009b7195(c); return true;
    case 0x9b71a0: fn_009b71a0(c); return true;
    case 0x9b71a5: fn_009b71a5(c); return true;
    case 0x9b71b0: fn_009b71b0(c); return true;
    case 0x9b71b5: fn_009b71b5(c); return true;
    case 0x9b71c0: fn_009b71c0(c); return true;
    case 0x9b71d0: fn_009b71d0(c); return true;
    case 0x9b71e1: fn_009b71e1(c); return true;
    case 0x9b71eb: fn_009b71eb(c); return true;
    case 0x9b71f0: fn_009b71f0(c); return true;
    case 0x9b7201: fn_009b7201(c); return true;
    case 0x9b720b: fn_009b720b(c); return true;
    case 0x9b7210: fn_009b7210(c); return true;
    case 0x9b7221: fn_009b7221(c); return true;
    case 0x9b722b: fn_009b722b(c); return true;
    case 0x9b7230: fn_009b7230(c); return true;
    case 0x9b7241: fn_009b7241(c); return true;
    case 0x9b724b: fn_009b724b(c); return true;
    case 0x9b7250: fn_009b7250(c); return true;
    case 0x9b7261: fn_009b7261(c); return true;
    case 0x9b726b: fn_009b726b(c); return true;
    case 0x9b7270: fn_009b7270(c); return true;
    case 0x9b7284: fn_009b7284(c); return true;
    case 0x9b728e: fn_009b728e(c); return true;
    case 0x9b7290: fn_009b7290(c); return true;
    case 0x9b72a4: fn_009b72a4(c); return true;
    case 0x9b72ae: fn_009b72ae(c); return true;
    case 0x9b72b0: fn_009b72b0(c); return true;
    case 0x9b72c4: fn_009b72c4(c); return true;
    case 0x9b72ce: fn_009b72ce(c); return true;
    case 0x9b72d0: fn_009b72d0(c); return true;
    case 0x9b72e4: fn_009b72e4(c); return true;
    case 0x9b72ee: fn_009b72ee(c); return true;
    case 0x9b72f0: fn_009b72f0(c); return true;
    case 0x9b7304: fn_009b7304(c); return true;
    case 0x9b730e: fn_009b730e(c); return true;
    case 0x9b7310: fn_009b7310(c); return true;
    case 0x9b7324: fn_009b7324(c); return true;
    case 0x9b732e: fn_009b732e(c); return true;
    case 0x9b7330: fn_009b7330(c); return true;
    case 0x9b7344: fn_009b7344(c); return true;
    case 0x9b734e: fn_009b734e(c); return true;
    case 0x9b7350: fn_009b7350(c); return true;
    case 0x9b7364: fn_009b7364(c); return true;
    case 0x9b736e: fn_009b736e(c); return true;
    case 0x9b7370: fn_009b7370(c); return true;
    case 0x9b7384: fn_009b7384(c); return true;
    case 0x9b738e: fn_009b738e(c); return true;
    case 0x9b7390: fn_009b7390(c); return true;
    case 0x9b73a4: fn_009b73a4(c); return true;
    case 0x9b73ae: fn_009b73ae(c); return true;
    case 0x9b73b0: fn_009b73b0(c); return true;
    case 0x9b73c4: fn_009b73c4(c); return true;
    case 0x9b73ce: fn_009b73ce(c); return true;
    case 0x9b73d0: fn_009b73d0(c); return true;
    case 0x9b73e4: fn_009b73e4(c); return true;
    case 0x9b73ee: fn_009b73ee(c); return true;
    case 0x9b73f0: fn_009b73f0(c); return true;
    case 0x9b7404: fn_009b7404(c); return true;
    case 0x9b740e: fn_009b740e(c); return true;
    case 0x9b7410: fn_009b7410(c); return true;
    case 0x9b7424: fn_009b7424(c); return true;
    case 0x9b742e: fn_009b742e(c); return true;
    case 0x9b7430: fn_009b7430(c); return true;
    case 0x9b7444: fn_009b7444(c); return true;
    case 0x9b744e: fn_009b744e(c); return true;
    case 0x9b7450: fn_009b7450(c); return true;
    case 0x9b7464: fn_009b7464(c); return true;
    case 0x9b746e: fn_009b746e(c); return true;
    case 0x9b7470: fn_009b7470(c); return true;
    case 0x9b7484: fn_009b7484(c); return true;
    case 0x9b748e: fn_009b748e(c); return true;
    case 0x9b7490: fn_009b7490(c); return true;
    case 0x9b74a4: fn_009b74a4(c); return true;
    case 0x9b74ae: fn_009b74ae(c); return true;
    case 0x9b74b0: fn_009b74b0(c); return true;
    case 0x9b74c4: fn_009b74c4(c); return true;
    case 0x9b74ce: fn_009b74ce(c); return true;
    case 0x9b74d0: fn_009b74d0(c); return true;
    case 0x9b74e4: fn_009b74e4(c); return true;
    case 0x9b74ee: fn_009b74ee(c); return true;
    case 0x9b74f0: fn_009b74f0(c); return true;
    case 0x9b7504: fn_009b7504(c); return true;
    case 0x9b750e: fn_009b750e(c); return true;
    case 0x9b7510: fn_009b7510(c); return true;
    case 0x9b7524: fn_009b7524(c); return true;
    case 0x9b752e: fn_009b752e(c); return true;
    case 0x9b7530: fn_009b7530(c); return true;
    case 0x9b7544: fn_009b7544(c); return true;
    case 0x9b754e: fn_009b754e(c); return true;
    case 0x9b7550: fn_009b7550(c); return true;
    case 0x9b7564: fn_009b7564(c); return true;
    case 0x9b756e: fn_009b756e(c); return true;
    case 0x9b7570: fn_009b7570(c); return true;
    case 0x9b7584: fn_009b7584(c); return true;
    case 0x9b758e: fn_009b758e(c); return true;
    case 0x9b7590: fn_009b7590(c); return true;
    case 0x9b75a4: fn_009b75a4(c); return true;
    case 0x9b75ae: fn_009b75ae(c); return true;
    case 0x9b75b0: fn_009b75b0(c); return true;
    case 0x9b75c4: fn_009b75c4(c); return true;
    case 0x9b75ce: fn_009b75ce(c); return true;
    case 0x9b75d0: fn_009b75d0(c); return true;
    case 0x9b75e4: fn_009b75e4(c); return true;
    case 0x9b75ee: fn_009b75ee(c); return true;
    case 0x9b75f0: fn_009b75f0(c); return true;
    case 0x9b7604: fn_009b7604(c); return true;
    case 0x9b760e: fn_009b760e(c); return true;
    case 0x9b7610: fn_009b7610(c); return true;
    case 0x9b7624: fn_009b7624(c); return true;
    case 0x9b762e: fn_009b762e(c); return true;
    case 0x9b7630: fn_009b7630(c); return true;
    case 0x9b7644: fn_009b7644(c); return true;
    case 0x9b764e: fn_009b764e(c); return true;
    case 0x9b7650: fn_009b7650(c); return true;
    case 0x9b7664: fn_009b7664(c); return true;
    case 0x9b766e: fn_009b766e(c); return true;
    case 0x9b7670: fn_009b7670(c); return true;
    case 0x9b7684: fn_009b7684(c); return true;
    case 0x9b768e: fn_009b768e(c); return true;
    case 0x9b7690: fn_009b7690(c); return true;
    case 0x9b76a4: fn_009b76a4(c); return true;
    case 0x9b76ae: fn_009b76ae(c); return true;
    case 0x9b76b0: fn_009b76b0(c); return true;
    case 0x9b76c4: fn_009b76c4(c); return true;
    case 0x9b76ce: fn_009b76ce(c); return true;
    case 0x9b76d0: fn_009b76d0(c); return true;
    case 0x9b76e4: fn_009b76e4(c); return true;
    case 0x9b76ee: fn_009b76ee(c); return true;
    case 0x9b76f0: fn_009b76f0(c); return true;
    case 0x9b7704: fn_009b7704(c); return true;
    case 0x9b770e: fn_009b770e(c); return true;
    case 0x9b7710: fn_009b7710(c); return true;
    case 0x9b7724: fn_009b7724(c); return true;
    case 0x9b772e: fn_009b772e(c); return true;
    case 0x9b7730: fn_009b7730(c); return true;
    case 0x9b7744: fn_009b7744(c); return true;
    case 0x9b774e: fn_009b774e(c); return true;
    case 0x9b7750: fn_009b7750(c); return true;
    case 0x9b7764: fn_009b7764(c); return true;
    case 0x9b776e: fn_009b776e(c); return true;
    case 0x9b7770: fn_009b7770(c); return true;
    case 0x9b7784: fn_009b7784(c); return true;
    case 0x9b778e: fn_009b778e(c); return true;
    case 0x9b7790: fn_009b7790(c); return true;
    case 0x9b77a4: fn_009b77a4(c); return true;
    case 0x9b77ae: fn_009b77ae(c); return true;
    case 0x9b77b0: fn_009b77b0(c); return true;
    case 0x9b77c4: fn_009b77c4(c); return true;
    case 0x9b77ce: fn_009b77ce(c); return true;
    case 0x9b77d0: fn_009b77d0(c); return true;
    case 0x9b77e4: fn_009b77e4(c); return true;
    case 0x9b77ee: fn_009b77ee(c); return true;
    case 0x9b77f0: fn_009b77f0(c); return true;
    case 0x9b7804: fn_009b7804(c); return true;
    case 0x9b780e: fn_009b780e(c); return true;
    case 0x9b7810: fn_009b7810(c); return true;
    case 0x9b7824: fn_009b7824(c); return true;
    case 0x9b782e: fn_009b782e(c); return true;
    case 0x9b7830: fn_009b7830(c); return true;
    case 0x9b7844: fn_009b7844(c); return true;
    case 0x9b784e: fn_009b784e(c); return true;
    case 0x9b7850: fn_009b7850(c); return true;
    case 0x9b7864: fn_009b7864(c); return true;
    case 0x9b786e: fn_009b786e(c); return true;
    case 0x9b7870: fn_009b7870(c); return true;
    case 0x9b7884: fn_009b7884(c); return true;
    case 0x9b788e: fn_009b788e(c); return true;
    case 0x9b7890: fn_009b7890(c); return true;
    case 0x9b78a4: fn_009b78a4(c); return true;
    case 0x9b78ae: fn_009b78ae(c); return true;
    case 0x9b78b0: fn_009b78b0(c); return true;
    case 0x9b78c4: fn_009b78c4(c); return true;
    case 0x9b78ce: fn_009b78ce(c); return true;
    case 0x9b78d0: fn_009b78d0(c); return true;
    case 0x9b78e4: fn_009b78e4(c); return true;
    case 0x9b78ee: fn_009b78ee(c); return true;
    case 0x9b78f0: fn_009b78f0(c); return true;
    case 0x9b7904: fn_009b7904(c); return true;
    case 0x9b790e: fn_009b790e(c); return true;
    case 0x9b7910: fn_009b7910(c); return true;
    case 0x9b7924: fn_009b7924(c); return true;
    case 0x9b792e: fn_009b792e(c); return true;
    case 0x9b7930: fn_009b7930(c); return true;
    case 0x9b7944: fn_009b7944(c); return true;
    case 0x9b794e: fn_009b794e(c); return true;
    case 0x9b7950: fn_009b7950(c); return true;
    case 0x9b7964: fn_009b7964(c); return true;
    case 0x9b796e: fn_009b796e(c); return true;
    case 0x9b7970: fn_009b7970(c); return true;
    case 0x9b7984: fn_009b7984(c); return true;
    case 0x9b798e: fn_009b798e(c); return true;
    case 0x9b7990: fn_009b7990(c); return true;
    case 0x9b79a4: fn_009b79a4(c); return true;
    case 0x9b79ae: fn_009b79ae(c); return true;
    case 0x9b79b0: fn_009b79b0(c); return true;
    case 0x9b79c4: fn_009b79c4(c); return true;
    case 0x9b79ce: fn_009b79ce(c); return true;
    case 0x9b79d0: fn_009b79d0(c); return true;
    case 0x9b79e4: fn_009b79e4(c); return true;
    case 0x9b79ee: fn_009b79ee(c); return true;
    case 0x9b79f0: fn_009b79f0(c); return true;
    case 0x9b7a04: fn_009b7a04(c); return true;
    case 0x9b7a0e: fn_009b7a0e(c); return true;
    case 0x9b7a10: fn_009b7a10(c); return true;
    case 0x9b7a24: fn_009b7a24(c); return true;
    case 0x9b7a2e: fn_009b7a2e(c); return true;
    case 0x9b7a30: fn_009b7a30(c); return true;
    case 0x9b7a44: fn_009b7a44(c); return true;
    case 0x9b7a4e: fn_009b7a4e(c); return true;
    case 0x9b7a50: fn_009b7a50(c); return true;
    case 0x9b7a64: fn_009b7a64(c); return true;
    case 0x9b7a6e: fn_009b7a6e(c); return true;
    case 0x9b7a70: fn_009b7a70(c); return true;
    case 0x9b7a84: fn_009b7a84(c); return true;
    case 0x9b7a8e: fn_009b7a8e(c); return true;
    case 0x9b7a90: fn_009b7a90(c); return true;
    case 0x9b7aa4: fn_009b7aa4(c); return true;
    case 0x9b7aae: fn_009b7aae(c); return true;
    case 0x9b7ab0: fn_009b7ab0(c); return true;
    case 0x9b7ac4: fn_009b7ac4(c); return true;
    case 0x9b7ace: fn_009b7ace(c); return true;
    case 0x9b7ad0: fn_009b7ad0(c); return true;
    case 0x9b7ae4: fn_009b7ae4(c); return true;
    case 0x9b7aee: fn_009b7aee(c); return true;
    case 0x9b7af0: fn_009b7af0(c); return true;
    case 0x9b7b04: fn_009b7b04(c); return true;
    case 0x9b7b0e: fn_009b7b0e(c); return true;
    case 0x9b7b10: fn_009b7b10(c); return true;
    case 0x9b7b24: fn_009b7b24(c); return true;
    case 0x9b7b2e: fn_009b7b2e(c); return true;
    case 0x9b7b30: fn_009b7b30(c); return true;
    case 0x9b7b44: fn_009b7b44(c); return true;
    case 0x9b7b4e: fn_009b7b4e(c); return true;
    case 0x9b7b50: fn_009b7b50(c); return true;
    case 0x9b7b64: fn_009b7b64(c); return true;
    case 0x9b7b6e: fn_009b7b6e(c); return true;
    case 0x9b7b70: fn_009b7b70(c); return true;
    case 0x9b7b84: fn_009b7b84(c); return true;
    case 0x9b7b8e: fn_009b7b8e(c); return true;
    case 0x9b7b90: fn_009b7b90(c); return true;
    case 0x9b7ba4: fn_009b7ba4(c); return true;
    case 0x9b7bae: fn_009b7bae(c); return true;
    case 0x9b7bb0: fn_009b7bb0(c); return true;
    case 0x9b7bc4: fn_009b7bc4(c); return true;
    case 0x9b7bce: fn_009b7bce(c); return true;
    case 0x9b7bd0: fn_009b7bd0(c); return true;
    case 0x9b7be4: fn_009b7be4(c); return true;
    case 0x9b7bee: fn_009b7bee(c); return true;
    case 0x9b7bf0: fn_009b7bf0(c); return true;
    case 0x9b7c04: fn_009b7c04(c); return true;
    case 0x9b7c0e: fn_009b7c0e(c); return true;
    case 0x9b7c10: fn_009b7c10(c); return true;
    case 0x9b7c24: fn_009b7c24(c); return true;
    case 0x9b7c2e: fn_009b7c2e(c); return true;
    case 0x9b7c30: fn_009b7c30(c); return true;
    case 0x9b7c44: fn_009b7c44(c); return true;
    case 0x9b7c4e: fn_009b7c4e(c); return true;
    case 0x9b7c50: fn_009b7c50(c); return true;
    case 0x9b7c64: fn_009b7c64(c); return true;
    case 0x9b7c6e: fn_009b7c6e(c); return true;
    case 0x9b7c70: fn_009b7c70(c); return true;
    case 0x9b7c84: fn_009b7c84(c); return true;
    case 0x9b7c8e: fn_009b7c8e(c); return true;
    case 0x9b7c90: fn_009b7c90(c); return true;
    case 0x9b7ca4: fn_009b7ca4(c); return true;
    case 0x9b7cae: fn_009b7cae(c); return true;
    case 0x9b7cb0: fn_009b7cb0(c); return true;
    case 0x9b7cc4: fn_009b7cc4(c); return true;
    case 0x9b7cce: fn_009b7cce(c); return true;
    case 0x9b7cd0: fn_009b7cd0(c); return true;
    case 0x9b7ce4: fn_009b7ce4(c); return true;
    case 0x9b7cee: fn_009b7cee(c); return true;
    case 0x9b7cf0: fn_009b7cf0(c); return true;
    case 0x9b7d04: fn_009b7d04(c); return true;
    case 0x9b7d0e: fn_009b7d0e(c); return true;
    case 0x9b7d10: fn_009b7d10(c); return true;
    case 0x9b7d24: fn_009b7d24(c); return true;
    case 0x9b7d2e: fn_009b7d2e(c); return true;
    case 0x9b7d30: fn_009b7d30(c); return true;
    case 0x9b7d44: fn_009b7d44(c); return true;
    case 0x9b7d4e: fn_009b7d4e(c); return true;
    case 0x9b7d50: fn_009b7d50(c); return true;
    case 0x9b7d64: fn_009b7d64(c); return true;
    case 0x9b7d6e: fn_009b7d6e(c); return true;
    case 0x9b7d70: fn_009b7d70(c); return true;
    case 0x9b7d84: fn_009b7d84(c); return true;
    case 0x9b7d8e: fn_009b7d8e(c); return true;
    case 0x9b7d90: fn_009b7d90(c); return true;
    case 0x9b7da4: fn_009b7da4(c); return true;
    case 0x9b7dae: fn_009b7dae(c); return true;
    case 0x9b7db0: fn_009b7db0(c); return true;
    case 0x9b7dc4: fn_009b7dc4(c); return true;
    case 0x9b7dce: fn_009b7dce(c); return true;
    case 0x9b7dd0: fn_009b7dd0(c); return true;
    case 0x9b7de4: fn_009b7de4(c); return true;
    case 0x9b7dee: fn_009b7dee(c); return true;
    case 0x9b7df0: fn_009b7df0(c); return true;
    case 0x9b7e04: fn_009b7e04(c); return true;
    case 0x9b7e0e: fn_009b7e0e(c); return true;
    case 0x9b7e10: fn_009b7e10(c); return true;
    case 0x9b7e24: fn_009b7e24(c); return true;
    case 0x9b7e2e: fn_009b7e2e(c); return true;
    case 0x9b7e30: fn_009b7e30(c); return true;
    case 0x9b7e44: fn_009b7e44(c); return true;
    case 0x9b7e4e: fn_009b7e4e(c); return true;
    case 0x9b7e50: fn_009b7e50(c); return true;
    case 0x9b7e64: fn_009b7e64(c); return true;
    case 0x9b7e6e: fn_009b7e6e(c); return true;
    case 0x9b7e70: fn_009b7e70(c); return true;
    case 0x9b7e84: fn_009b7e84(c); return true;
    case 0x9b7e8e: fn_009b7e8e(c); return true;
    case 0x9b7e90: fn_009b7e90(c); return true;
    case 0x9b7ea4: fn_009b7ea4(c); return true;
    case 0x9b7eae: fn_009b7eae(c); return true;
    case 0x9b7eb0: fn_009b7eb0(c); return true;
    case 0x9b7ec4: fn_009b7ec4(c); return true;
    case 0x9b7ece: fn_009b7ece(c); return true;
    case 0x9b7ed0: fn_009b7ed0(c); return true;
    case 0x9b7ee4: fn_009b7ee4(c); return true;
    case 0x9b7eee: fn_009b7eee(c); return true;
    case 0x9b7ef0: fn_009b7ef0(c); return true;
    case 0x9b7f04: fn_009b7f04(c); return true;
    case 0x9b7f0e: fn_009b7f0e(c); return true;
    case 0x9b7f10: fn_009b7f10(c); return true;
    case 0x9b7f24: fn_009b7f24(c); return true;
    case 0x9b7f2e: fn_009b7f2e(c); return true;
    case 0x9b7f30: fn_009b7f30(c); return true;
    case 0x9b7f44: fn_009b7f44(c); return true;
    case 0x9b7f4e: fn_009b7f4e(c); return true;
    case 0x9b7f50: fn_009b7f50(c); return true;
    case 0x9b7f64: fn_009b7f64(c); return true;
    case 0x9b7f6e: fn_009b7f6e(c); return true;
    case 0x9b7f70: fn_009b7f70(c); return true;
    case 0x9b7f84: fn_009b7f84(c); return true;
    case 0x9b7f8e: fn_009b7f8e(c); return true;
    case 0x9b7f90: fn_009b7f90(c); return true;
    case 0x9b7fa4: fn_009b7fa4(c); return true;
    case 0x9b7fae: fn_009b7fae(c); return true;
    case 0x9b7fb0: fn_009b7fb0(c); return true;
    case 0x9b7fc4: fn_009b7fc4(c); return true;
    case 0x9b7fce: fn_009b7fce(c); return true;
    case 0x9b7fd0: fn_009b7fd0(c); return true;
    case 0x9b7fe4: fn_009b7fe4(c); return true;
    case 0x9b7fee: fn_009b7fee(c); return true;
    case 0x9b7ff0: fn_009b7ff0(c); return true;
    case 0x9b8004: fn_009b8004(c); return true;
    case 0x9b800e: fn_009b800e(c); return true;
    case 0x9b8010: fn_009b8010(c); return true;
    case 0x9b8024: fn_009b8024(c); return true;
    case 0x9b802e: fn_009b802e(c); return true;
    case 0x9b8030: fn_009b8030(c); return true;
    case 0x9b8044: fn_009b8044(c); return true;
    case 0x9b804e: fn_009b804e(c); return true;
    case 0x9b8050: fn_009b8050(c); return true;
    case 0x9b8064: fn_009b8064(c); return true;
    case 0x9b806e: fn_009b806e(c); return true;
    case 0x9b8070: fn_009b8070(c); return true;
    case 0x9b8084: fn_009b8084(c); return true;
    case 0x9b808e: fn_009b808e(c); return true;
    case 0x9b8090: fn_009b8090(c); return true;
    case 0x9b80a4: fn_009b80a4(c); return true;
    case 0x9b80ae: fn_009b80ae(c); return true;
    case 0x9b80b0: fn_009b80b0(c); return true;
    case 0x9b80c4: fn_009b80c4(c); return true;
    case 0x9b80ce: fn_009b80ce(c); return true;
    case 0x9b80d0: fn_009b80d0(c); return true;
    case 0x9b80d5: fn_009b80d5(c); return true;
    case 0x9b80e0: fn_009b80e0(c); return true;
    case 0x9b80e5: fn_009b80e5(c); return true;
    case 0x9b80f0: fn_009b80f0(c); return true;
    case 0x9b80f5: fn_009b80f5(c); return true;
    case 0x9b8100: fn_009b8100(c); return true;
    case 0x9b8105: fn_009b8105(c); return true;
    case 0x9b8110: fn_009b8110(c); return true;
    case 0x9b8115: fn_009b8115(c); return true;
    case 0x9b8120: fn_009b8120(c); return true;
    case 0x9b8125: fn_009b8125(c); return true;
    case 0x9b8130: fn_009b8130(c); return true;
    case 0x9b8135: fn_009b8135(c); return true;
    case 0x9b8140: fn_009b8140(c); return true;
    case 0x9b8145: fn_009b8145(c); return true;
    case 0x9b8150: fn_009b8150(c); return true;
    case 0x9b8155: fn_009b8155(c); return true;
    case 0x9b8160: fn_009b8160(c); return true;
    case 0x9b8165: fn_009b8165(c); return true;
    case 0x9b8170: fn_009b8170(c); return true;
    case 0x9b8175: fn_009b8175(c); return true;
    case 0x9b8180: fn_009b8180(c); return true;
    case 0x9b8185: fn_009b8185(c); return true;
    case 0x9b8190: fn_009b8190(c); return true;
    case 0x9b8195: fn_009b8195(c); return true;
    case 0x9b81a0: fn_009b81a0(c); return true;
    case 0x9b81a5: fn_009b81a5(c); return true;
    case 0x9b81b0: fn_009b81b0(c); return true;
    case 0x9b81b5: fn_009b81b5(c); return true;
    case 0x9b81c0: fn_009b81c0(c); return true;
    case 0x9b81c5: fn_009b81c5(c); return true;
    case 0x9b81d0: fn_009b81d0(c); return true;
    case 0x9b81d5: fn_009b81d5(c); return true;
    case 0x9b81e0: fn_009b81e0(c); return true;
    case 0x9b81e5: fn_009b81e5(c); return true;
    case 0x9b81f0: fn_009b81f0(c); return true;
    case 0x9b81f5: fn_009b81f5(c); return true;
    case 0x9b8200: fn_009b8200(c); return true;
    case 0x9b8205: fn_009b8205(c); return true;
    case 0x9b8210: fn_009b8210(c); return true;
    case 0x9b8215: fn_009b8215(c); return true;
    case 0x9b8220: fn_009b8220(c); return true;
    case 0x9b8230: fn_009b8230(c); return true;
    case 0x9b8244: fn_009b8244(c); return true;
    case 0x9b824e: fn_009b824e(c); return true;
    case 0x9b8250: fn_009b8250(c); return true;
    case 0x9b8264: fn_009b8264(c); return true;
    case 0x9b826e: fn_009b826e(c); return true;
    case 0x9b8270: fn_009b8270(c); return true;
    case 0x9b8284: fn_009b8284(c); return true;
    case 0x9b828e: fn_009b828e(c); return true;
    case 0x9b8290: fn_009b8290(c); return true;
    case 0x9b82a4: fn_009b82a4(c); return true;
    case 0x9b82ae: fn_009b82ae(c); return true;
    case 0x9b82b0: fn_009b82b0(c); return true;
    case 0x9b82c4: fn_009b82c4(c); return true;
    case 0x9b82ce: fn_009b82ce(c); return true;
    case 0x9b82d0: fn_009b82d0(c); return true;
    case 0x9b82e4: fn_009b82e4(c); return true;
    case 0x9b82ee: fn_009b82ee(c); return true;
    case 0x9b82f0: fn_009b82f0(c); return true;
    case 0x9b8304: fn_009b8304(c); return true;
    case 0x9b830e: fn_009b830e(c); return true;
    case 0x9b8310: fn_009b8310(c); return true;
    case 0x9b8315: fn_009b8315(c); return true;
    case 0x9b8320: fn_009b8320(c); return true;
    case 0x9b8325: fn_009b8325(c); return true;
    case 0x9b8330: fn_009b8330(c); return true;
    case 0x9b8335: fn_009b8335(c); return true;
    case 0x9b8340: fn_009b8340(c); return true;
    case 0x9b8345: fn_009b8345(c); return true;
    case 0x9b8350: fn_009b8350(c); return true;
    case 0x9b8355: fn_009b8355(c); return true;
    case 0x9b8360: fn_009b8360(c); return true;
    case 0x9b8365: fn_009b8365(c); return true;
    case 0x9b8370: fn_009b8370(c); return true;
    case 0x9b8375: fn_009b8375(c); return true;
    case 0x9b8380: fn_009b8380(c); return true;
    case 0x9b8385: fn_009b8385(c); return true;
    case 0x9b8390: fn_009b8390(c); return true;
    case 0x9b8395: fn_009b8395(c); return true;
    case 0x9b83a0: fn_009b83a0(c); return true;
    case 0x9b83a5: fn_009b83a5(c); return true;
    case 0x9b83b0: fn_009b83b0(c); return true;
    case 0x9b83b5: fn_009b83b5(c); return true;
    case 0x9b83c0: fn_009b83c0(c); return true;
    case 0x9b83c5: fn_009b83c5(c); return true;
    case 0x9b83d0: fn_009b83d0(c); return true;
    case 0x9b83d5: fn_009b83d5(c); return true;
    case 0x9b83e0: fn_009b83e0(c); return true;
    case 0x9b83e5: fn_009b83e5(c); return true;
    case 0x9b83f0: fn_009b83f0(c); return true;
    case 0x9b83f5: fn_009b83f5(c); return true;
    case 0x9b8400: fn_009b8400(c); return true;
    case 0x9b8405: fn_009b8405(c); return true;
    case 0x9b8410: fn_009b8410(c); return true;
    case 0x9b8415: fn_009b8415(c); return true;
    case 0x9b8420: fn_009b8420(c); return true;
    case 0x9b8425: fn_009b8425(c); return true;
    case 0x9b8430: fn_009b8430(c); return true;
    case 0x9b8435: fn_009b8435(c); return true;
    case 0x9b8440: fn_009b8440(c); return true;
    case 0x9b8445: fn_009b8445(c); return true;
    case 0x9b8450: fn_009b8450(c); return true;
    case 0x9b8455: fn_009b8455(c); return true;
    case 0x9b8460: fn_009b8460(c); return true;
    case 0x9b8470: fn_009b8470(c); return true;
    case 0x9b8484: fn_009b8484(c); return true;
    case 0x9b848e: fn_009b848e(c); return true;
    case 0x9b8490: fn_009b8490(c); return true;
    case 0x9b84a4: fn_009b84a4(c); return true;
    case 0x9b84ae: fn_009b84ae(c); return true;
    case 0x9b84b0: fn_009b84b0(c); return true;
    case 0x9b84c4: fn_009b84c4(c); return true;
    case 0x9b84ce: fn_009b84ce(c); return true;
    case 0x9b84d0: fn_009b84d0(c); return true;
    case 0x9b84e4: fn_009b84e4(c); return true;
    case 0x9b84ee: fn_009b84ee(c); return true;
    case 0x9b84f0: fn_009b84f0(c); return true;
    case 0x9b8504: fn_009b8504(c); return true;
    case 0x9b850e: fn_009b850e(c); return true;
    case 0x9b8510: fn_009b8510(c); return true;
    case 0x9b8524: fn_009b8524(c); return true;
    case 0x9b852e: fn_009b852e(c); return true;
    case 0x9b8530: fn_009b8530(c); return true;
    case 0x9b8544: fn_009b8544(c); return true;
    case 0x9b854e: fn_009b854e(c); return true;
    case 0x9b8550: fn_009b8550(c); return true;
    case 0x9b8564: fn_009b8564(c); return true;
    case 0x9b856e: fn_009b856e(c); return true;
    case 0x9b8570: fn_009b8570(c); return true;
    case 0x9b8584: fn_009b8584(c); return true;
    case 0x9b858e: fn_009b858e(c); return true;
    case 0x9b8590: fn_009b8590(c); return true;
    case 0x9b85a4: fn_009b85a4(c); return true;
    case 0x9b85ae: fn_009b85ae(c); return true;
    case 0x9b85b0: fn_009b85b0(c); return true;
    case 0x9b85c4: fn_009b85c4(c); return true;
    case 0x9b85ce: fn_009b85ce(c); return true;
    case 0x9b85d0: fn_009b85d0(c); return true;
    case 0x9b85e4: fn_009b85e4(c); return true;
    case 0x9b85ee: fn_009b85ee(c); return true;
    case 0x9b85f0: fn_009b85f0(c); return true;
    case 0x9b8604: fn_009b8604(c); return true;
    case 0x9b860e: fn_009b860e(c); return true;
    case 0x9b8610: fn_009b8610(c); return true;
    case 0x9b8624: fn_009b8624(c); return true;
    case 0x9b862e: fn_009b862e(c); return true;
    case 0x9b8630: fn_009b8630(c); return true;
    case 0x9b8644: fn_009b8644(c); return true;
    case 0x9b864e: fn_009b864e(c); return true;
    case 0x9b8650: fn_009b8650(c); return true;
    case 0x9b8664: fn_009b8664(c); return true;
    case 0x9b866e: fn_009b866e(c); return true;
    case 0x9b8670: fn_009b8670(c); return true;
    case 0x9b8684: fn_009b8684(c); return true;
    case 0x9b868e: fn_009b868e(c); return true;
    case 0x9b8690: fn_009b8690(c); return true;
    case 0x9b86a4: fn_009b86a4(c); return true;
    case 0x9b86ae: fn_009b86ae(c); return true;
    case 0x9b86b0: fn_009b86b0(c); return true;
    case 0x9b86c4: fn_009b86c4(c); return true;
    case 0x9b86ce: fn_009b86ce(c); return true;
    case 0x9b86d0: fn_009b86d0(c); return true;
    case 0x9b86e4: fn_009b86e4(c); return true;
    case 0x9b86ee: fn_009b86ee(c); return true;
    case 0x9b86f0: fn_009b86f0(c); return true;
    case 0x9b8704: fn_009b8704(c); return true;
    case 0x9b870e: fn_009b870e(c); return true;
    case 0x9b8710: fn_009b8710(c); return true;
    case 0x9b8724: fn_009b8724(c); return true;
    case 0x9b872e: fn_009b872e(c); return true;
    case 0x9b8730: fn_009b8730(c); return true;
    case 0x9b8744: fn_009b8744(c); return true;
    case 0x9b874e: fn_009b874e(c); return true;
    case 0x9b8750: fn_009b8750(c); return true;
    case 0x9b8764: fn_009b8764(c); return true;
    case 0x9b876e: fn_009b876e(c); return true;
    case 0x9b8770: fn_009b8770(c); return true;
    case 0x9b8784: fn_009b8784(c); return true;
    case 0x9b878e: fn_009b878e(c); return true;
    case 0x9b8790: fn_009b8790(c); return true;
    case 0x9b87a4: fn_009b87a4(c); return true;
    case 0x9b87ae: fn_009b87ae(c); return true;
    case 0x9b87b0: fn_009b87b0(c); return true;
    case 0x9b87c4: fn_009b87c4(c); return true;
    case 0x9b87ce: fn_009b87ce(c); return true;
    case 0x9b87d0: fn_009b87d0(c); return true;
    case 0x9b87e4: fn_009b87e4(c); return true;
    case 0x9b87ee: fn_009b87ee(c); return true;
    case 0x9b87f0: fn_009b87f0(c); return true;
    case 0x9b8804: fn_009b8804(c); return true;
    case 0x9b880e: fn_009b880e(c); return true;
    case 0x9b8810: fn_009b8810(c); return true;
    case 0x9b8824: fn_009b8824(c); return true;
    case 0x9b882e: fn_009b882e(c); return true;
    case 0x9b8830: fn_009b8830(c); return true;
    case 0x9b8844: fn_009b8844(c); return true;
    case 0x9b884e: fn_009b884e(c); return true;
    case 0x9b8850: fn_009b8850(c); return true;
    case 0x9b8861: fn_009b8861(c); return true;
    case 0x9b886b: fn_009b886b(c); return true;
    case 0x9b8870: fn_009b8870(c); return true;
    case 0x9b8881: fn_009b8881(c); return true;
    case 0x9b888b: fn_009b888b(c); return true;
    case 0x9b8890: fn_009b8890(c); return true;
    case 0x9b88a1: fn_009b88a1(c); return true;
    case 0x9b88ab: fn_009b88ab(c); return true;
    case 0x9b88b0: fn_009b88b0(c); return true;
    case 0x9b88c1: fn_009b88c1(c); return true;
    case 0x9b88cb: fn_009b88cb(c); return true;
    case 0x9b88d0: fn_009b88d0(c); return true;
    case 0x9b88d5: fn_009b88d5(c); return true;
    case 0x9b88e0: fn_009b88e0(c); return true;
    case 0x9b88e5: fn_009b88e5(c); return true;
    case 0x9b88f0: fn_009b88f0(c); return true;
    case 0x9b88f5: fn_009b88f5(c); return true;
    case 0x9b8900: fn_009b8900(c); return true;
    case 0x9b8905: fn_009b8905(c); return true;
    case 0x9b8910: fn_009b8910(c); return true;
    case 0x9b8915: fn_009b8915(c); return true;
    case 0x9b8920: fn_009b8920(c); return true;
    case 0x9b8925: fn_009b8925(c); return true;
    case 0x9b8930: fn_009b8930(c); return true;
    case 0x9b8935: fn_009b8935(c); return true;
    case 0x9b8940: fn_009b8940(c); return true;
    case 0x9b8945: fn_009b8945(c); return true;
    case 0x9b8950: fn_009b8950(c); return true;
    case 0x9b8955: fn_009b8955(c); return true;
    case 0x9b8960: fn_009b8960(c); return true;
    case 0x9b8965: fn_009b8965(c); return true;
    case 0x9b8970: fn_009b8970(c); return true;
    case 0x9b8975: fn_009b8975(c); return true;
    case 0x9b8980: fn_009b8980(c); return true;
    case 0x9b8985: fn_009b8985(c); return true;
    case 0x9b8990: fn_009b8990(c); return true;
    case 0x9b8995: fn_009b8995(c); return true;
    case 0x9b89a0: fn_009b89a0(c); return true;
    case 0x9b89a5: fn_009b89a5(c); return true;
    case 0x9b89b0: fn_009b89b0(c); return true;
    case 0x9b89b5: fn_009b89b5(c); return true;
    case 0x9b89c0: fn_009b89c0(c); return true;
    case 0x9b89c5: fn_009b89c5(c); return true;
    case 0x9b89d0: fn_009b89d0(c); return true;
    case 0x9b89d5: fn_009b89d5(c); return true;
    case 0x9b89e0: fn_009b89e0(c); return true;
    case 0x9b89e5: fn_009b89e5(c); return true;
    case 0x9b89f0: fn_009b89f0(c); return true;
    case 0x9b89f5: fn_009b89f5(c); return true;
    case 0x9b8a00: fn_009b8a00(c); return true;
    case 0x9b8a05: fn_009b8a05(c); return true;
    case 0x9b8a10: fn_009b8a10(c); return true;
    case 0x9b8a15: fn_009b8a15(c); return true;
    case 0x9b8a20: fn_009b8a20(c); return true;
    case 0x9b8a30: fn_009b8a30(c); return true;
    case 0x9b8a44: fn_009b8a44(c); return true;
    case 0x9b8a50: fn_009b8a50(c); return true;
    case 0x9b8a5b: fn_009b8a5b(c); return true;
    case 0x9b8a65: fn_009b8a65(c); return true;
    case 0x9b8a70: fn_009b8a70(c); return true;
    case 0x9b8a7c: fn_009b8a7c(c); return true;
    case 0x9b8a86: fn_009b8a86(c); return true;
    case 0x9b8a90: fn_009b8a90(c); return true;
    case 0x9b8aa1: fn_009b8aa1(c); return true;
    case 0x9b8ab0: fn_009b8ab0(c); return true;
    case 0x9b8ab5: fn_009b8ab5(c); return true;
    case 0x9b8ac0: fn_009b8ac0(c); return true;
    case 0x9b8ac5: fn_009b8ac5(c); return true;
    case 0x9b8ad0: fn_009b8ad0(c); return true;
    case 0x9b8ad5: fn_009b8ad5(c); return true;
    case 0x9b8ae0: fn_009b8ae0(c); return true;
    case 0x9b8ae5: fn_009b8ae5(c); return true;
    case 0x9b8af0: fn_009b8af0(c); return true;
    case 0x9b8af5: fn_009b8af5(c); return true;
    case 0x9b8b00: fn_009b8b00(c); return true;
    case 0x9b8b05: fn_009b8b05(c); return true;
    case 0x9b8b10: fn_009b8b10(c); return true;
    case 0x9b8b15: fn_009b8b15(c); return true;
    case 0x9b8b20: fn_009b8b20(c); return true;
    case 0x9b8b25: fn_009b8b25(c); return true;
    case 0x9b8b30: fn_009b8b30(c); return true;
    case 0x9b8b35: fn_009b8b35(c); return true;
    case 0x9b8b40: fn_009b8b40(c); return true;
    case 0x9b8b45: fn_009b8b45(c); return true;
    case 0x9b8b50: fn_009b8b50(c); return true;
    case 0x9b8b55: fn_009b8b55(c); return true;
    case 0x9b8b60: fn_009b8b60(c); return true;
    case 0x9b8b65: fn_009b8b65(c); return true;
    case 0x9b8b70: fn_009b8b70(c); return true;
    case 0x9b8b75: fn_009b8b75(c); return true;
    case 0x9b8b80: fn_009b8b80(c); return true;
    case 0x9b8b85: fn_009b8b85(c); return true;
    case 0x9b8b90: fn_009b8b90(c); return true;
    case 0x9b8b95: fn_009b8b95(c); return true;
    case 0x9b8ba0: fn_009b8ba0(c); return true;
    case 0x9b8ba5: fn_009b8ba5(c); return true;
    case 0x9b8bb0: fn_009b8bb0(c); return true;
    case 0x9b8bb5: fn_009b8bb5(c); return true;
    case 0x9b8bc0: fn_009b8bc0(c); return true;
    case 0x9b8bc5: fn_009b8bc5(c); return true;
    case 0x9b8bd0: fn_009b8bd0(c); return true;
    case 0x9b8bd5: fn_009b8bd5(c); return true;
    case 0x9b8be0: fn_009b8be0(c); return true;
    case 0x9b8be5: fn_009b8be5(c); return true;
    case 0x9b8bf0: fn_009b8bf0(c); return true;
    case 0x9b8bf5: fn_009b8bf5(c); return true;
    case 0x9b8c00: fn_009b8c00(c); return true;
    case 0x9b8c10: fn_009b8c10(c); return true;
    case 0x9b8c24: fn_009b8c24(c); return true;
    case 0x9b8c30: fn_009b8c30(c); return true;
    case 0x9b8c35: fn_009b8c35(c); return true;
    case 0x9b8c40: fn_009b8c40(c); return true;
    case 0x9b8c45: fn_009b8c45(c); return true;
    case 0x9b8c50: fn_009b8c50(c); return true;
    case 0x9b8c55: fn_009b8c55(c); return true;
    case 0x9b8c60: fn_009b8c60(c); return true;
    case 0x9b8c65: fn_009b8c65(c); return true;
    case 0x9b8c70: fn_009b8c70(c); return true;
    case 0x9b8c75: fn_009b8c75(c); return true;
    case 0x9b8c80: fn_009b8c80(c); return true;
    case 0x9b8c85: fn_009b8c85(c); return true;
    case 0x9b8c90: fn_009b8c90(c); return true;
    case 0x9b8c95: fn_009b8c95(c); return true;
    case 0x9b8ca0: fn_009b8ca0(c); return true;
    case 0x9b8ca5: fn_009b8ca5(c); return true;
    case 0x9b8cb0: fn_009b8cb0(c); return true;
    case 0x9b8cb5: fn_009b8cb5(c); return true;
    case 0x9b8cc0: fn_009b8cc0(c); return true;
    case 0x9b8cc5: fn_009b8cc5(c); return true;
    case 0x9b8cd0: fn_009b8cd0(c); return true;
    case 0x9b8cd5: fn_009b8cd5(c); return true;
    case 0x9b8ce0: fn_009b8ce0(c); return true;
    case 0x9b8ce5: fn_009b8ce5(c); return true;
    case 0x9b8cf0: fn_009b8cf0(c); return true;
    case 0x9b8cf5: fn_009b8cf5(c); return true;
    case 0x9b8d00: fn_009b8d00(c); return true;
    case 0x9b8d05: fn_009b8d05(c); return true;
    case 0x9b8d10: fn_009b8d10(c); return true;
    case 0x9b8d15: fn_009b8d15(c); return true;
    case 0x9b8d20: fn_009b8d20(c); return true;
    case 0x9b8d25: fn_009b8d25(c); return true;
    case 0x9b8d30: fn_009b8d30(c); return true;
    case 0x9b8d35: fn_009b8d35(c); return true;
    case 0x9b8d40: fn_009b8d40(c); return true;
    case 0x9b8d45: fn_009b8d45(c); return true;
    case 0x9b8d50: fn_009b8d50(c); return true;
    case 0x9b8d55: fn_009b8d55(c); return true;
    case 0x9b8d60: fn_009b8d60(c); return true;
    case 0x9b8d65: fn_009b8d65(c); return true;
    case 0x9b8d70: fn_009b8d70(c); return true;
    case 0x9b8d75: fn_009b8d75(c); return true;
    case 0x9b8d80: fn_009b8d80(c); return true;
    case 0x9b8d90: fn_009b8d90(c); return true;
    case 0x9b8da4: fn_009b8da4(c); return true;
    case 0x9b8db0: fn_009b8db0(c); return true;
    case 0x9b8dc4: fn_009b8dc4(c); return true;
    case 0x9b8dd0: fn_009b8dd0(c); return true;
    case 0x9b8dd5: fn_009b8dd5(c); return true;
    case 0x9b8de0: fn_009b8de0(c); return true;
    case 0x9b8de5: fn_009b8de5(c); return true;
    case 0x9b8df0: fn_009b8df0(c); return true;
    case 0x9b8df5: fn_009b8df5(c); return true;
    case 0x9b8e00: fn_009b8e00(c); return true;
    case 0x9b8e05: fn_009b8e05(c); return true;
    case 0x9b8e10: fn_009b8e10(c); return true;
    case 0x9b8e15: fn_009b8e15(c); return true;
    case 0x9b8e20: fn_009b8e20(c); return true;
    case 0x9b8e25: fn_009b8e25(c); return true;
    case 0x9b8e30: fn_009b8e30(c); return true;
    case 0x9b8e35: fn_009b8e35(c); return true;
    case 0x9b8e40: fn_009b8e40(c); return true;
    case 0x9b8e45: fn_009b8e45(c); return true;
    case 0x9b8e50: fn_009b8e50(c); return true;
    case 0x9b8e55: fn_009b8e55(c); return true;
    case 0x9b8e60: fn_009b8e60(c); return true;
    case 0x9b8e65: fn_009b8e65(c); return true;
    case 0x9b8e70: fn_009b8e70(c); return true;
    case 0x9b8e75: fn_009b8e75(c); return true;
    case 0x9b8e80: fn_009b8e80(c); return true;
    case 0x9b8e85: fn_009b8e85(c); return true;
    case 0x9b8e90: fn_009b8e90(c); return true;
    case 0x9b8e95: fn_009b8e95(c); return true;
    case 0x9b8ea0: fn_009b8ea0(c); return true;
    case 0x9b8ea5: fn_009b8ea5(c); return true;
    case 0x9b8eb0: fn_009b8eb0(c); return true;
    case 0x9b8eb5: fn_009b8eb5(c); return true;
    case 0x9b8ec0: fn_009b8ec0(c); return true;
    case 0x9b8ec5: fn_009b8ec5(c); return true;
    case 0x9b8ed0: fn_009b8ed0(c); return true;
    case 0x9b8ed5: fn_009b8ed5(c); return true;
    case 0x9b8ee0: fn_009b8ee0(c); return true;
    case 0x9b8ee5: fn_009b8ee5(c); return true;
    case 0x9b8ef0: fn_009b8ef0(c); return true;
    case 0x9b8ef5: fn_009b8ef5(c); return true;
    case 0x9b8f00: fn_009b8f00(c); return true;
    case 0x9b8f05: fn_009b8f05(c); return true;
    case 0x9b8f10: fn_009b8f10(c); return true;
    case 0x9b8f15: fn_009b8f15(c); return true;
    case 0x9b8f20: fn_009b8f20(c); return true;
    case 0x9b8f30: fn_009b8f30(c); return true;
    case 0x9b8f44: fn_009b8f44(c); return true;
    case 0x9b8f4e: fn_009b8f4e(c); return true;
    case 0x9b8f50: fn_009b8f50(c); return true;
    case 0x9b8f61: fn_009b8f61(c); return true;
    case 0x9b8f6b: fn_009b8f6b(c); return true;
    case 0x9b8f70: fn_009b8f70(c); return true;
    case 0x9b8f84: fn_009b8f84(c); return true;
    case 0x9b8f90: fn_009b8f90(c); return true;
    case 0x9b8f95: fn_009b8f95(c); return true;
    case 0x9b8fa0: fn_009b8fa0(c); return true;
    case 0x9b8fa5: fn_009b8fa5(c); return true;
    case 0x9b8fb0: fn_009b8fb0(c); return true;
    case 0x9b8fb5: fn_009b8fb5(c); return true;
    case 0x9b8fc0: fn_009b8fc0(c); return true;
    case 0x9b8fc5: fn_009b8fc5(c); return true;
    case 0x9b8fd0: fn_009b8fd0(c); return true;
    case 0x9b8fd5: fn_009b8fd5(c); return true;
    case 0x9b8fe0: fn_009b8fe0(c); return true;
    case 0x9b8fe5: fn_009b8fe5(c); return true;
    case 0x9b8ff0: fn_009b8ff0(c); return true;
    case 0x9b8ff5: fn_009b8ff5(c); return true;
    case 0x9b9000: fn_009b9000(c); return true;
    case 0x9b9005: fn_009b9005(c); return true;
    case 0x9b9010: fn_009b9010(c); return true;
    case 0x9b9015: fn_009b9015(c); return true;
    case 0x9b9020: fn_009b9020(c); return true;
    case 0x9b9025: fn_009b9025(c); return true;
    case 0x9b9030: fn_009b9030(c); return true;
    case 0x9b9035: fn_009b9035(c); return true;
    case 0x9b9040: fn_009b9040(c); return true;
    case 0x9b9045: fn_009b9045(c); return true;
    case 0x9b9050: fn_009b9050(c); return true;
    case 0x9b9055: fn_009b9055(c); return true;
    case 0x9b9060: fn_009b9060(c); return true;
    case 0x9b9065: fn_009b9065(c); return true;
    case 0x9b9070: fn_009b9070(c); return true;
    case 0x9b9075: fn_009b9075(c); return true;
    case 0x9b9080: fn_009b9080(c); return true;
    case 0x9b9085: fn_009b9085(c); return true;
    case 0x9b9090: fn_009b9090(c); return true;
    case 0x9b9095: fn_009b9095(c); return true;
    case 0x9b90a0: fn_009b90a0(c); return true;
    case 0x9b90a5: fn_009b90a5(c); return true;
    case 0x9b90b0: fn_009b90b0(c); return true;
    case 0x9b90b5: fn_009b90b5(c); return true;
    case 0x9b90c0: fn_009b90c0(c); return true;
    case 0x9b90c5: fn_009b90c5(c); return true;
    case 0x9b90d0: fn_009b90d0(c); return true;
    case 0x9b90d5: fn_009b90d5(c); return true;
    case 0x9b90e0: fn_009b90e0(c); return true;
    case 0x9b90f0: fn_009b90f0(c); return true;
    case 0x9b90f5: fn_009b90f5(c); return true;
    case 0x9b9100: fn_009b9100(c); return true;
    case 0x9b9105: fn_009b9105(c); return true;
    case 0x9b9110: fn_009b9110(c); return true;
    case 0x9b9115: fn_009b9115(c); return true;
    case 0x9b9120: fn_009b9120(c); return true;
    case 0x9b9125: fn_009b9125(c); return true;
    case 0x9b9130: fn_009b9130(c); return true;
    case 0x9b9135: fn_009b9135(c); return true;
    case 0x9b9140: fn_009b9140(c); return true;
    case 0x9b9145: fn_009b9145(c); return true;
    case 0x9b9150: fn_009b9150(c); return true;
    case 0x9b9155: fn_009b9155(c); return true;
    case 0x9b9160: fn_009b9160(c); return true;
    case 0x9b9165: fn_009b9165(c); return true;
    case 0x9b9170: fn_009b9170(c); return true;
    case 0x9b9175: fn_009b9175(c); return true;
    case 0x9b9180: fn_009b9180(c); return true;
    case 0x9b9185: fn_009b9185(c); return true;
    case 0x9b9190: fn_009b9190(c); return true;
    case 0x9b9195: fn_009b9195(c); return true;
    case 0x9b91a0: fn_009b91a0(c); return true;
    case 0x9b91a5: fn_009b91a5(c); return true;
    case 0x9b91b0: fn_009b91b0(c); return true;
    case 0x9b91b5: fn_009b91b5(c); return true;
    case 0x9b91c0: fn_009b91c0(c); return true;
    case 0x9b91c5: fn_009b91c5(c); return true;
    case 0x9b91d0: fn_009b91d0(c); return true;
    case 0x9b91d5: fn_009b91d5(c); return true;
    case 0x9b91e0: fn_009b91e0(c); return true;
    case 0x9b91e5: fn_009b91e5(c); return true;
    case 0x9b91f0: fn_009b91f0(c); return true;
    case 0x9b91f5: fn_009b91f5(c); return true;
    case 0x9b9200: fn_009b9200(c); return true;
    case 0x9b9205: fn_009b9205(c); return true;
    case 0x9b9210: fn_009b9210(c); return true;
    case 0x9b9215: fn_009b9215(c); return true;
    case 0x9b9220: fn_009b9220(c); return true;
    case 0x9b9225: fn_009b9225(c); return true;
    case 0x9b9230: fn_009b9230(c); return true;
    case 0x9b9235: fn_009b9235(c); return true;
    case 0x9b9240: fn_009b9240(c); return true;
    case 0x9b9250: fn_009b9250(c); return true;
    case 0x9b9264: fn_009b9264(c); return true;
    case 0x9b926e: fn_009b926e(c); return true;
    case 0x9b9270: fn_009b9270(c); return true;
    case 0x9b9284: fn_009b9284(c); return true;
    case 0x9b928e: fn_009b928e(c); return true;
    case 0x9b9290: fn_009b9290(c); return true;
    case 0x9b92a4: fn_009b92a4(c); return true;
    case 0x9b92ae: fn_009b92ae(c); return true;
    case 0x9b92b0: fn_009b92b0(c); return true;
    case 0x9b92c4: fn_009b92c4(c); return true;
    case 0x9b92ce: fn_009b92ce(c); return true;
    case 0x9b92d0: fn_009b92d0(c); return true;
    case 0x9b92e4: fn_009b92e4(c); return true;
    case 0x9b92ee: fn_009b92ee(c); return true;
    case 0x9b92f0: fn_009b92f0(c); return true;
    case 0x9b92f5: fn_009b92f5(c); return true;
    case 0x9b9300: fn_009b9300(c); return true;
    case 0x9b9305: fn_009b9305(c); return true;
    case 0x9b9310: fn_009b9310(c); return true;
    case 0x9b9315: fn_009b9315(c); return true;
    case 0x9b9320: fn_009b9320(c); return true;
    case 0x9b9325: fn_009b9325(c); return true;
    case 0x9b9330: fn_009b9330(c); return true;
    case 0x9b9335: fn_009b9335(c); return true;
    case 0x9b9340: fn_009b9340(c); return true;
    case 0x9b9345: fn_009b9345(c); return true;
    case 0x9b9350: fn_009b9350(c); return true;
    case 0x9b9355: fn_009b9355(c); return true;
    case 0x9b9360: fn_009b9360(c); return true;
    case 0x9b9365: fn_009b9365(c); return true;
    case 0x9b9370: fn_009b9370(c); return true;
    case 0x9b9375: fn_009b9375(c); return true;
    case 0x9b9380: fn_009b9380(c); return true;
    case 0x9b9385: fn_009b9385(c); return true;
    case 0x9b9390: fn_009b9390(c); return true;
    case 0x9b9395: fn_009b9395(c); return true;
    case 0x9b93a0: fn_009b93a0(c); return true;
    case 0x9b93a5: fn_009b93a5(c); return true;
    case 0x9b93b0: fn_009b93b0(c); return true;
    case 0x9b93b5: fn_009b93b5(c); return true;
    case 0x9b93c0: fn_009b93c0(c); return true;
    case 0x9b93c5: fn_009b93c5(c); return true;
    case 0x9b93d0: fn_009b93d0(c); return true;
    case 0x9b93d5: fn_009b93d5(c); return true;
    case 0x9b93e0: fn_009b93e0(c); return true;
    case 0x9b93e5: fn_009b93e5(c); return true;
    case 0x9b93f0: fn_009b93f0(c); return true;
    case 0x9b93f5: fn_009b93f5(c); return true;
    case 0x9b9400: fn_009b9400(c); return true;
    case 0x9b9405: fn_009b9405(c); return true;
    case 0x9b9410: fn_009b9410(c); return true;
    case 0x9b9415: fn_009b9415(c); return true;
    case 0x9b9420: fn_009b9420(c); return true;
    case 0x9b9425: fn_009b9425(c); return true;
    case 0x9b9430: fn_009b9430(c); return true;
    case 0x9b9435: fn_009b9435(c); return true;
    case 0x9b9440: fn_009b9440(c); return true;
    case 0x9b9450: fn_009b9450(c); return true;
    case 0x9b9461: fn_009b9461(c); return true;
    case 0x9b946b: fn_009b946b(c); return true;
    case 0x9b9470: fn_009b9470(c); return true;
    case 0x9b9481: fn_009b9481(c); return true;
    case 0x9b948b: fn_009b948b(c); return true;
    case 0x9b9490: fn_009b9490(c); return true;
    case 0x9b94a1: fn_009b94a1(c); return true;
    case 0x9b94ab: fn_009b94ab(c); return true;
    case 0x9b94b0: fn_009b94b0(c); return true;
    case 0x9b94c1: fn_009b94c1(c); return true;
    case 0x9b94cb: fn_009b94cb(c); return true;
    case 0x9b94d0: fn_009b94d0(c); return true;
    case 0x9b94e1: fn_009b94e1(c); return true;
    case 0x9b94eb: fn_009b94eb(c); return true;
    case 0x9b94f0: fn_009b94f0(c); return true;
    case 0x9b9501: fn_009b9501(c); return true;
    case 0x9b950b: fn_009b950b(c); return true;
    case 0x9b9510: fn_009b9510(c); return true;
    case 0x9b9521: fn_009b9521(c); return true;
    case 0x9b952b: fn_009b952b(c); return true;
    case 0x9b9530: fn_009b9530(c); return true;
    case 0x9b9541: fn_009b9541(c); return true;
    case 0x9b954b: fn_009b954b(c); return true;
    case 0x9b9550: fn_009b9550(c); return true;
    case 0x9b9555: fn_009b9555(c); return true;
    case 0x9b9560: fn_009b9560(c); return true;
    case 0x9b9565: fn_009b9565(c); return true;
    case 0x9b9570: fn_009b9570(c); return true;
    case 0x9b9575: fn_009b9575(c); return true;
    case 0x9b9580: fn_009b9580(c); return true;
    case 0x9b9585: fn_009b9585(c); return true;
    case 0x9b9590: fn_009b9590(c); return true;
    case 0x9b9595: fn_009b9595(c); return true;
    case 0x9b95a0: fn_009b95a0(c); return true;
    case 0x9b95a5: fn_009b95a5(c); return true;
    case 0x9b95b0: fn_009b95b0(c); return true;
    case 0x9b95b5: fn_009b95b5(c); return true;
    case 0x9b95c0: fn_009b95c0(c); return true;
    case 0x9b95c5: fn_009b95c5(c); return true;
    case 0x9b95d0: fn_009b95d0(c); return true;
    case 0x9b95d5: fn_009b95d5(c); return true;
    case 0x9b95e0: fn_009b95e0(c); return true;
    case 0x9b95e5: fn_009b95e5(c); return true;
    case 0x9b95f0: fn_009b95f0(c); return true;
    case 0x9b95f5: fn_009b95f5(c); return true;
    case 0x9b9600: fn_009b9600(c); return true;
    case 0x9b9605: fn_009b9605(c); return true;
    case 0x9b9610: fn_009b9610(c); return true;
    case 0x9b9615: fn_009b9615(c); return true;
    case 0x9b9620: fn_009b9620(c); return true;
    case 0x9b9625: fn_009b9625(c); return true;
    case 0x9b9630: fn_009b9630(c); return true;
    case 0x9b9635: fn_009b9635(c); return true;
    case 0x9b9640: fn_009b9640(c); return true;
    case 0x9b9645: fn_009b9645(c); return true;
    case 0x9b9650: fn_009b9650(c); return true;
    case 0x9b9655: fn_009b9655(c); return true;
    case 0x9b9660: fn_009b9660(c); return true;
    case 0x9b9665: fn_009b9665(c); return true;
    case 0x9b9670: fn_009b9670(c); return true;
    case 0x9b9675: fn_009b9675(c); return true;
    case 0x9b9680: fn_009b9680(c); return true;
    case 0x9b9685: fn_009b9685(c); return true;
    case 0x9b9690: fn_009b9690(c); return true;
    case 0x9b9695: fn_009b9695(c); return true;
    case 0x9b96a0: fn_009b96a0(c); return true;
    case 0x9b96b0: fn_009b96b0(c); return true;
    case 0x9b96c4: fn_009b96c4(c); return true;
    case 0x9b96ce: fn_009b96ce(c); return true;
    case 0x9b96d0: fn_009b96d0(c); return true;
    case 0x9b96e4: fn_009b96e4(c); return true;
    case 0x9b96ee: fn_009b96ee(c); return true;
    case 0x9b96f0: fn_009b96f0(c); return true;
    case 0x9b9704: fn_009b9704(c); return true;
    case 0x9b970e: fn_009b970e(c); return true;
    case 0x9b9710: fn_009b9710(c); return true;
    case 0x9b9724: fn_009b9724(c); return true;
    case 0x9b972e: fn_009b972e(c); return true;
    case 0x9b9730: fn_009b9730(c); return true;
    case 0x9b9744: fn_009b9744(c); return true;
    case 0x9b974e: fn_009b974e(c); return true;
    case 0x9b9750: fn_009b9750(c); return true;
    case 0x9b9761: fn_009b9761(c); return true;
    case 0x9b976b: fn_009b976b(c); return true;
    case 0x9b9770: fn_009b9770(c); return true;
    case 0x9b9784: fn_009b9784(c); return true;
    case 0x9b978e: fn_009b978e(c); return true;
    case 0x9b9790: fn_009b9790(c); return true;
    case 0x9b97a4: fn_009b97a4(c); return true;
    case 0x9b97ae: fn_009b97ae(c); return true;
    case 0x9b97b0: fn_009b97b0(c); return true;
    case 0x9b97c1: fn_009b97c1(c); return true;
    case 0x9b97cb: fn_009b97cb(c); return true;
    case 0x9b97d0: fn_009b97d0(c); return true;
    case 0x9b97e4: fn_009b97e4(c); return true;
    case 0x9b97ee: fn_009b97ee(c); return true;
    case 0x9b97f0: fn_009b97f0(c); return true;
    case 0x9b9804: fn_009b9804(c); return true;
    case 0x9b980e: fn_009b980e(c); return true;
    case 0x9b9810: fn_009b9810(c); return true;
    case 0x9b9824: fn_009b9824(c); return true;
    case 0x9b982e: fn_009b982e(c); return true;
    case 0x9b9830: fn_009b9830(c); return true;
    case 0x9b9844: fn_009b9844(c); return true;
    case 0x9b984e: fn_009b984e(c); return true;
    case 0x9b9850: fn_009b9850(c); return true;
    case 0x9b9864: fn_009b9864(c); return true;
    case 0x9b986e: fn_009b986e(c); return true;
    case 0x9b9870: fn_009b9870(c); return true;
    case 0x9b9884: fn_009b9884(c); return true;
    case 0x9b988e: fn_009b988e(c); return true;
    case 0x9b9890: fn_009b9890(c); return true;
    case 0x9b98a1: fn_009b98a1(c); return true;
    case 0x9b98ab: fn_009b98ab(c); return true;
    case 0x9b98b0: fn_009b98b0(c); return true;
    case 0x9b98c1: fn_009b98c1(c); return true;
    case 0x9b98cb: fn_009b98cb(c); return true;
    case 0x9b98d0: fn_009b98d0(c); return true;
    case 0x9b98e1: fn_009b98e1(c); return true;
    case 0x9b98eb: fn_009b98eb(c); return true;
    case 0x9b98f0: fn_009b98f0(c); return true;
    case 0x9b9901: fn_009b9901(c); return true;
    case 0x9b990b: fn_009b990b(c); return true;
    case 0x9b9910: fn_009b9910(c); return true;
    case 0x9b9924: fn_009b9924(c); return true;
    case 0x9b992e: fn_009b992e(c); return true;
    case 0x9b9930: fn_009b9930(c); return true;
    case 0x9b9935: fn_009b9935(c); return true;
    case 0x9b9940: fn_009b9940(c); return true;
    case 0x9b9945: fn_009b9945(c); return true;
    case 0x9b9950: fn_009b9950(c); return true;
    case 0x9b9955: fn_009b9955(c); return true;
    case 0x9b9960: fn_009b9960(c); return true;
    case 0x9b9965: fn_009b9965(c); return true;
    case 0x9b9970: fn_009b9970(c); return true;
    case 0x9b9975: fn_009b9975(c); return true;
    case 0x9b9980: fn_009b9980(c); return true;
    case 0x9b9985: fn_009b9985(c); return true;
    case 0x9b9990: fn_009b9990(c); return true;
    case 0x9b9995: fn_009b9995(c); return true;
    case 0x9b99a0: fn_009b99a0(c); return true;
    case 0x9b99a5: fn_009b99a5(c); return true;
    case 0x9b99b0: fn_009b99b0(c); return true;
    case 0x9b99b5: fn_009b99b5(c); return true;
    case 0x9b99c0: fn_009b99c0(c); return true;
    case 0x9b99c5: fn_009b99c5(c); return true;
    case 0x9b99d0: fn_009b99d0(c); return true;
    case 0x9b99d5: fn_009b99d5(c); return true;
    case 0x9b99e0: fn_009b99e0(c); return true;
    case 0x9b99e5: fn_009b99e5(c); return true;
    case 0x9b99f0: fn_009b99f0(c); return true;
    case 0x9b99f5: fn_009b99f5(c); return true;
    case 0x9b9a00: fn_009b9a00(c); return true;
    case 0x9b9a05: fn_009b9a05(c); return true;
    case 0x9b9a10: fn_009b9a10(c); return true;
    case 0x9b9a15: fn_009b9a15(c); return true;
    case 0x9b9a20: fn_009b9a20(c); return true;
    case 0x9b9a25: fn_009b9a25(c); return true;
    case 0x9b9a30: fn_009b9a30(c); return true;
    case 0x9b9a35: fn_009b9a35(c); return true;
    case 0x9b9a40: fn_009b9a40(c); return true;
    case 0x9b9a45: fn_009b9a45(c); return true;
    case 0x9b9a50: fn_009b9a50(c); return true;
    case 0x9b9a55: fn_009b9a55(c); return true;
    case 0x9b9a60: fn_009b9a60(c); return true;
    case 0x9b9a65: fn_009b9a65(c); return true;
    case 0x9b9a70: fn_009b9a70(c); return true;
    case 0x9b9a75: fn_009b9a75(c); return true;
    case 0x9b9a80: fn_009b9a80(c); return true;
    case 0x9b9a90: fn_009b9a90(c); return true;
    case 0x9b9a9e: fn_009b9a9e(c); return true;
    case 0x9b9aa8: fn_009b9aa8(c); return true;
    case 0x9b9ab0: fn_009b9ab0(c); return true;
    case 0x9b9abe: fn_009b9abe(c); return true;
    case 0x9b9ac8: fn_009b9ac8(c); return true;
    case 0x9b9ad0: fn_009b9ad0(c); return true;
    case 0x9b9ada: fn_009b9ada(c); return true;
    case 0x9b9ae0: fn_009b9ae0(c); return true;
    case 0x9b9ae5: fn_009b9ae5(c); return true;
    case 0x9b9af0: fn_009b9af0(c); return true;
    case 0x9b9af5: fn_009b9af5(c); return true;
    case 0x9b9b00: fn_009b9b00(c); return true;
    case 0x9b9b05: fn_009b9b05(c); return true;
    case 0x9b9b10: fn_009b9b10(c); return true;
    case 0x9b9b15: fn_009b9b15(c); return true;
    case 0x9b9b20: fn_009b9b20(c); return true;
    case 0x9b9b25: fn_009b9b25(c); return true;
    case 0x9b9b30: fn_009b9b30(c); return true;
    case 0x9b9b35: fn_009b9b35(c); return true;
    case 0x9b9b40: fn_009b9b40(c); return true;
    case 0x9b9b45: fn_009b9b45(c); return true;
    case 0x9b9b50: fn_009b9b50(c); return true;
    case 0x9b9b55: fn_009b9b55(c); return true;
    case 0x9b9b60: fn_009b9b60(c); return true;
    case 0x9b9b65: fn_009b9b65(c); return true;
    case 0x9b9b70: fn_009b9b70(c); return true;
    case 0x9b9b75: fn_009b9b75(c); return true;
    case 0x9b9b80: fn_009b9b80(c); return true;
    case 0x9b9b85: fn_009b9b85(c); return true;
    case 0x9b9b90: fn_009b9b90(c); return true;
    case 0x9b9b95: fn_009b9b95(c); return true;
    case 0x9b9ba0: fn_009b9ba0(c); return true;
    case 0x9b9ba5: fn_009b9ba5(c); return true;
    case 0x9b9bb0: fn_009b9bb0(c); return true;
    case 0x9b9bb5: fn_009b9bb5(c); return true;
    case 0x9b9bc0: fn_009b9bc0(c); return true;
    case 0x9b9bc5: fn_009b9bc5(c); return true;
    case 0x9b9bd0: fn_009b9bd0(c); return true;
    case 0x9b9bd5: fn_009b9bd5(c); return true;
    case 0x9b9be0: fn_009b9be0(c); return true;
    case 0x9b9be5: fn_009b9be5(c); return true;
    case 0x9b9bf0: fn_009b9bf0(c); return true;
    case 0x9b9bf5: fn_009b9bf5(c); return true;
    case 0x9b9c00: fn_009b9c00(c); return true;
    case 0x9b9c05: fn_009b9c05(c); return true;
    case 0x9b9c10: fn_009b9c10(c); return true;
    case 0x9b9c15: fn_009b9c15(c); return true;
    case 0x9b9c20: fn_009b9c20(c); return true;
    case 0x9b9c25: fn_009b9c25(c); return true;
    case 0x9b9c30: fn_009b9c30(c); return true;
    case 0x9b9c40: fn_009b9c40(c); return true;
    case 0x9b9c51: fn_009b9c51(c); return true;
    case 0x9b9c5b: fn_009b9c5b(c); return true;
    case 0x9b9c60: fn_009b9c60(c); return true;
    case 0x9b9c71: fn_009b9c71(c); return true;
    case 0x9b9c7b: fn_009b9c7b(c); return true;
    case 0x9b9c80: fn_009b9c80(c); return true;
    case 0x9b9c91: fn_009b9c91(c); return true;
    case 0x9b9c9b: fn_009b9c9b(c); return true;
    case 0x9b9ca0: fn_009b9ca0(c); return true;
    case 0x9b9cb1: fn_009b9cb1(c); return true;
    case 0x9b9cbb: fn_009b9cbb(c); return true;
    case 0x9b9cc0: fn_009b9cc0(c); return true;
    case 0x9b9cd4: fn_009b9cd4(c); return true;
    case 0x9b9cde: fn_009b9cde(c); return true;
    case 0x9b9ce0: fn_009b9ce0(c); return true;
    case 0x9b9ce5: fn_009b9ce5(c); return true;
    case 0x9b9cf0: fn_009b9cf0(c); return true;
    case 0x9b9d00: fn_009b9d00(c); return true;
    case 0x9b9d0f: fn_009b9d0f(c); return true;
    case 0x9b9d17: fn_009b9d17(c); return true;
    case 0x9b9d20: fn_009b9d20(c); return true;
    case 0x9b9d25: fn_009b9d25(c); return true;
    case 0x9b9d30: fn_009b9d30(c); return true;
    case 0x9b9d35: fn_009b9d35(c); return true;
    case 0x9b9d40: fn_009b9d40(c); return true;
    case 0x9b9d45: fn_009b9d45(c); return true;
    case 0x9b9d50: fn_009b9d50(c); return true;
    case 0x9b9d55: fn_009b9d55(c); return true;
    case 0x9b9d60: fn_009b9d60(c); return true;
    case 0x9b9d65: fn_009b9d65(c); return true;
    case 0x9b9d70: fn_009b9d70(c); return true;
    case 0x9b9d75: fn_009b9d75(c); return true;
    case 0x9b9d80: fn_009b9d80(c); return true;
    case 0x9b9d85: fn_009b9d85(c); return true;
    case 0x9b9d90: fn_009b9d90(c); return true;
    case 0x9b9d95: fn_009b9d95(c); return true;
    case 0x9b9da0: fn_009b9da0(c); return true;
    case 0x9b9da5: fn_009b9da5(c); return true;
    case 0x9b9db0: fn_009b9db0(c); return true;
    case 0x9b9db5: fn_009b9db5(c); return true;
    case 0x9b9dc0: fn_009b9dc0(c); return true;
    case 0x9b9dc5: fn_009b9dc5(c); return true;
    case 0x9b9dd0: fn_009b9dd0(c); return true;
    case 0x9b9dd5: fn_009b9dd5(c); return true;
    case 0x9b9de0: fn_009b9de0(c); return true;
    case 0x9b9de5: fn_009b9de5(c); return true;
    case 0x9b9df0: fn_009b9df0(c); return true;
    case 0x9b9df5: fn_009b9df5(c); return true;
    case 0x9b9e00: fn_009b9e00(c); return true;
    case 0x9b9e05: fn_009b9e05(c); return true;
    case 0x9b9e10: fn_009b9e10(c); return true;
    case 0x9b9e15: fn_009b9e15(c); return true;
    case 0x9b9e20: fn_009b9e20(c); return true;
    case 0x9b9e25: fn_009b9e25(c); return true;
    case 0x9b9e30: fn_009b9e30(c); return true;
    case 0x9b9e35: fn_009b9e35(c); return true;
    case 0x9b9e40: fn_009b9e40(c); return true;
    case 0x9b9e45: fn_009b9e45(c); return true;
    case 0x9b9e50: fn_009b9e50(c); return true;
    case 0x9b9e55: fn_009b9e55(c); return true;
    case 0x9b9e60: fn_009b9e60(c); return true;
    case 0x9b9e65: fn_009b9e65(c); return true;
    case 0x9b9e70: fn_009b9e70(c); return true;
    case 0x9b9e80: fn_009b9e80(c); return true;
    case 0x9b9e85: fn_009b9e85(c); return true;
    case 0x9b9e90: fn_009b9e90(c); return true;
    case 0x9b9e95: fn_009b9e95(c); return true;
    case 0x9b9ea0: fn_009b9ea0(c); return true;
    case 0x9b9ea5: fn_009b9ea5(c); return true;
    case 0x9b9eb0: fn_009b9eb0(c); return true;
    case 0x9b9eb5: fn_009b9eb5(c); return true;
    case 0x9b9ec0: fn_009b9ec0(c); return true;
    case 0x9b9ec5: fn_009b9ec5(c); return true;
    case 0x9b9ed0: fn_009b9ed0(c); return true;
    case 0x9b9ed5: fn_009b9ed5(c); return true;
    case 0x9b9ee0: fn_009b9ee0(c); return true;
    case 0x9b9ee5: fn_009b9ee5(c); return true;
    case 0x9b9ef0: fn_009b9ef0(c); return true;
    case 0x9b9ef5: fn_009b9ef5(c); return true;
    case 0x9b9f00: fn_009b9f00(c); return true;
    case 0x9b9f05: fn_009b9f05(c); return true;
    case 0x9b9f10: fn_009b9f10(c); return true;
    case 0x9b9f15: fn_009b9f15(c); return true;
    case 0x9b9f20: fn_009b9f20(c); return true;
    case 0x9b9f25: fn_009b9f25(c); return true;
    case 0x9b9f30: fn_009b9f30(c); return true;
    case 0x9b9f35: fn_009b9f35(c); return true;
    case 0x9b9f40: fn_009b9f40(c); return true;
    case 0x9b9f45: fn_009b9f45(c); return true;
    case 0x9b9f50: fn_009b9f50(c); return true;
    case 0x9b9f55: fn_009b9f55(c); return true;
    case 0x9b9f60: fn_009b9f60(c); return true;
    case 0x9b9f65: fn_009b9f65(c); return true;
    case 0x9b9f70: fn_009b9f70(c); return true;
    case 0x9b9f75: fn_009b9f75(c); return true;
    case 0x9b9f80: fn_009b9f80(c); return true;
    case 0x9b9f85: fn_009b9f85(c); return true;
    case 0x9b9f90: fn_009b9f90(c); return true;
    case 0x9b9f95: fn_009b9f95(c); return true;
    case 0x9b9fa0: fn_009b9fa0(c); return true;
    case 0x9b9fa5: fn_009b9fa5(c); return true;
    case 0x9b9fb0: fn_009b9fb0(c); return true;
    case 0x9b9fb5: fn_009b9fb5(c); return true;
    case 0x9b9fc0: fn_009b9fc0(c); return true;
    case 0x9b9fc5: fn_009b9fc5(c); return true;
    case 0x9b9fd0: fn_009b9fd0(c); return true;
    case 0x9b9fe0: fn_009b9fe0(c); return true;
    case 0x9b9ff8: fn_009b9ff8(c); return true;
    case 0x9ba002: fn_009ba002(c); return true;
    case 0x9ba010: fn_009ba010(c); return true;
    case 0x9ba01a: fn_009ba01a(c); return true;
    case 0x9ba020: fn_009ba020(c); return true;
    case 0x9ba025: fn_009ba025(c); return true;
    case 0x9ba030: fn_009ba030(c); return true;
    case 0x9ba035: fn_009ba035(c); return true;
    case 0x9ba040: fn_009ba040(c); return true;
    case 0x9ba045: fn_009ba045(c); return true;
    case 0x9ba050: fn_009ba050(c); return true;
    case 0x9ba055: fn_009ba055(c); return true;
    case 0x9ba060: fn_009ba060(c); return true;
    case 0x9ba065: fn_009ba065(c); return true;
    case 0x9ba070: fn_009ba070(c); return true;
    case 0x9ba075: fn_009ba075(c); return true;
    case 0x9ba080: fn_009ba080(c); return true;
    case 0x9ba085: fn_009ba085(c); return true;
    case 0x9ba090: fn_009ba090(c); return true;
    case 0x9ba095: fn_009ba095(c); return true;
    case 0x9ba0a0: fn_009ba0a0(c); return true;
    case 0x9ba0a5: fn_009ba0a5(c); return true;
    case 0x9ba0b0: fn_009ba0b0(c); return true;
    case 0x9ba0b5: fn_009ba0b5(c); return true;
    case 0x9ba0c0: fn_009ba0c0(c); return true;
    case 0x9ba0c5: fn_009ba0c5(c); return true;
    case 0x9ba0d0: fn_009ba0d0(c); return true;
    case 0x9ba0d5: fn_009ba0d5(c); return true;
    case 0x9ba0e0: fn_009ba0e0(c); return true;
    case 0x9ba0e5: fn_009ba0e5(c); return true;
    case 0x9ba0f0: fn_009ba0f0(c); return true;
    case 0x9ba0f5: fn_009ba0f5(c); return true;
    case 0x9ba100: fn_009ba100(c); return true;
    case 0x9ba105: fn_009ba105(c); return true;
    case 0x9ba110: fn_009ba110(c); return true;
    case 0x9ba115: fn_009ba115(c); return true;
    case 0x9ba120: fn_009ba120(c); return true;
    case 0x9ba125: fn_009ba125(c); return true;
    case 0x9ba130: fn_009ba130(c); return true;
    case 0x9ba135: fn_009ba135(c); return true;
    case 0x9ba140: fn_009ba140(c); return true;
    case 0x9ba145: fn_009ba145(c); return true;
    case 0x9ba150: fn_009ba150(c); return true;
    case 0x9ba155: fn_009ba155(c); return true;
    case 0x9ba160: fn_009ba160(c); return true;
    case 0x9ba165: fn_009ba165(c); return true;
    case 0x9ba170: fn_009ba170(c); return true;
    case 0x9ba180: fn_009ba180(c); return true;
    case 0x9ba185: fn_009ba185(c); return true;
    case 0x9ba190: fn_009ba190(c); return true;
    case 0x9ba195: fn_009ba195(c); return true;
    case 0x9ba1a0: fn_009ba1a0(c); return true;
    case 0x9ba1a5: fn_009ba1a5(c); return true;
    case 0x9ba1b0: fn_009ba1b0(c); return true;
    case 0x9ba1b5: fn_009ba1b5(c); return true;
    case 0x9ba1c0: fn_009ba1c0(c); return true;
    case 0x9ba1c5: fn_009ba1c5(c); return true;
    case 0x9ba1d0: fn_009ba1d0(c); return true;
    case 0x9ba1d5: fn_009ba1d5(c); return true;
    case 0x9ba1e0: fn_009ba1e0(c); return true;
    case 0x9ba1e5: fn_009ba1e5(c); return true;
    case 0x9ba1f0: fn_009ba1f0(c); return true;
    case 0x9ba1f5: fn_009ba1f5(c); return true;
    case 0x9ba200: fn_009ba200(c); return true;
    case 0x9ba205: fn_009ba205(c); return true;
    case 0x9ba210: fn_009ba210(c); return true;
    case 0x9ba215: fn_009ba215(c); return true;
    case 0x9ba220: fn_009ba220(c); return true;
    case 0x9ba225: fn_009ba225(c); return true;
    case 0x9ba230: fn_009ba230(c); return true;
    case 0x9ba235: fn_009ba235(c); return true;
    case 0x9ba240: fn_009ba240(c); return true;
    case 0x9ba245: fn_009ba245(c); return true;
    case 0x9ba250: fn_009ba250(c); return true;
    case 0x9ba255: fn_009ba255(c); return true;
    case 0x9ba260: fn_009ba260(c); return true;
    case 0x9ba265: fn_009ba265(c); return true;
    case 0x9ba270: fn_009ba270(c); return true;
    case 0x9ba275: fn_009ba275(c); return true;
    case 0x9ba280: fn_009ba280(c); return true;
    case 0x9ba285: fn_009ba285(c); return true;
    case 0x9ba290: fn_009ba290(c); return true;
    case 0x9ba295: fn_009ba295(c); return true;
    case 0x9ba2a0: fn_009ba2a0(c); return true;
    case 0x9ba2a5: fn_009ba2a5(c); return true;
    case 0x9ba2b0: fn_009ba2b0(c); return true;
    case 0x9ba2b5: fn_009ba2b5(c); return true;
    case 0x9ba2c0: fn_009ba2c0(c); return true;
    case 0x9ba2c5: fn_009ba2c5(c); return true;
    case 0x9ba2d0: fn_009ba2d0(c); return true;
    case 0x9ba2e0: fn_009ba2e0(c); return true;
    case 0x9ba2e5: fn_009ba2e5(c); return true;
    case 0x9ba2f0: fn_009ba2f0(c); return true;
    case 0x9ba2f5: fn_009ba2f5(c); return true;
    case 0x9ba300: fn_009ba300(c); return true;
    case 0x9ba305: fn_009ba305(c); return true;
    case 0x9ba310: fn_009ba310(c); return true;
    case 0x9ba315: fn_009ba315(c); return true;
    case 0x9ba320: fn_009ba320(c); return true;
    case 0x9ba325: fn_009ba325(c); return true;
    case 0x9ba330: fn_009ba330(c); return true;
    case 0x9ba335: fn_009ba335(c); return true;
    case 0x9ba340: fn_009ba340(c); return true;
    case 0x9ba345: fn_009ba345(c); return true;
    case 0x9ba350: fn_009ba350(c); return true;
    case 0x9ba355: fn_009ba355(c); return true;
    case 0x9ba360: fn_009ba360(c); return true;
    case 0x9ba365: fn_009ba365(c); return true;
    case 0x9ba370: fn_009ba370(c); return true;
    case 0x9ba375: fn_009ba375(c); return true;
    case 0x9ba380: fn_009ba380(c); return true;
    case 0x9ba385: fn_009ba385(c); return true;
    case 0x9ba390: fn_009ba390(c); return true;
    case 0x9ba395: fn_009ba395(c); return true;
    case 0x9ba3a0: fn_009ba3a0(c); return true;
    case 0x9ba3a5: fn_009ba3a5(c); return true;
    default: return false;
    }
}
