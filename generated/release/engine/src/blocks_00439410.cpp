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
__attribute__((noinline)) void fn_00839410(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4eaf4u);  /* 00839410 MOV ECX,dword ptr [0xb4eaf4] */
    {   /* 00839416 PUSH 0x8393e0 */
        uint32_t v_ = 0x8393e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083941b PUSH 0xa54ce8 */
        uint32_t v_ = 0xa54ce8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00839420 CALL 0x83ab90 */
        c->r[4] -= 4; wr32(c->r[4], 0x839425u);
        recomp_call(c, 0x83ab90u);
    }
    c->eip = 0x839420u; recomp_jump(c, 0x839425u); return;
}
__attribute__((noinline)) void fn_00839425(X86 *RECOMP_CTX c) {
    wr32(0xb4eae8u, (uint32_t)(c->r[0]));  /* 00839425 MOV dword ptr [0xb4eae8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0083942a RET */
}
__attribute__((noinline)) void fn_0083a4f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4eaf4u);  /* 0083a4f0 MOV ECX,dword ptr [0xb4eaf4] */
    {   /* 0083a4f6 PUSH 0x83a4c0 */
        uint32_t v_ = 0x83a4c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083a4fb PUSH 0xa54d1c */
        uint32_t v_ = 0xa54d1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083a500 CALL 0x83ab90 */
        c->r[4] -= 4; wr32(c->r[4], 0x83a505u);
        recomp_call(c, 0x83ab90u);
    }
    c->eip = 0x83a500u; recomp_jump(c, 0x83a505u); return;
}
__attribute__((noinline)) void fn_0083a505(X86 *RECOMP_CTX c) {
    wr32(0xb4eaecu, (uint32_t)(c->r[0]));  /* 0083a505 MOV dword ptr [0xb4eaec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0083a50a RET */
}
__attribute__((noinline)) void fn_0083a7b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4eaf4u);  /* 0083a7b0 MOV ECX,dword ptr [0xb4eaf4] */
    {   /* 0083a7b6 PUSH 0x83a720 */
        uint32_t v_ = 0x83a720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083a7bb PUSH 0xa45be4 */
        uint32_t v_ = 0xa45be4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083a7c0 CALL 0x83ab90 */
        c->r[4] -= 4; wr32(c->r[4], 0x83a7c5u);
        recomp_call(c, 0x83ab90u);
    }
    c->eip = 0x83a7c0u; recomp_jump(c, 0x83a7c5u); return;
}
__attribute__((noinline)) void fn_0083a7c5(X86 *RECOMP_CTX c) {
    wr32(0xb4eaf0u, (uint32_t)(c->r[0]));  /* 0083a7c5 MOV dword ptr [0xb4eaf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0083a7ca RET */
}
__attribute__((noinline)) void fn_0083aa40(X86 *RECOMP_CTX c) {
    {   /* 0083aa40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0083aa41 MOV ESI,ECX */
    wr16((c->r[6] + 0x6u), (uint16_t)(0x1u));  /* 0083aa43 MOV word ptr [ESI + 0x6],0x1 */
    wr32(c->r[6], (uint32_t)(0xa54dd8u));  /* 0083aa49 MOV dword ptr [ESI],0xa54dd8 */
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 0083aa4f MOV dword ptr [ESI + 0x8],0x0 */
    {   /* 0083aa56 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 0083aa57 MOV dword ptr [ESI + 0xc],0x0 */
    wr32((c->r[6] + 0x10u), (uint32_t)(0x0u));  /* 0083aa5e MOV dword ptr [ESI + 0x10],0x0 */
    wr32((c->r[6] + 0x14u), (uint32_t)(0x80000000u));  /* 0083aa65 MOV dword ptr [ESI + 0x14],0x80000000 */
    c->r[1] = rd32(0xb49468u);  /* 0083aa6c MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 0083aa72 MOV EAX,dword ptr [ECX] */
    {   /* 0083aa74 PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083aa76 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083aa78 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x83aa7bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x83aa78u; recomp_jump(c, 0x83aa7bu); return;
}
__attribute__((noinline)) void fn_0083aa7b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0083aa7b MOV EDI,EAX */
    {   /* 0083aa7d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x83aa7fu; recomp_jump(c, 0x83aa95u); return; }  /* 0083aa7f JE 0x83aa95 */
    c->eip = 0x83aa7fu; recomp_jump(c, 0x83aa81u); return;
}
__attribute__((noinline)) void fn_0083aa81(X86 *RECOMP_CTX c) {
    {   /* 0083aa81 PUSH 0x7d0 */
        uint32_t v_ = 0x7d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083aa86 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083aa87 CALL dword ptr [0x9eb170] */
        uint32_t t_ = rd32(0x9eb170u);
        c->r[4] -= 4; wr32(c->r[4], 0x83aa8du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x83aa87u; recomp_jump(c, 0x83aa8du); return;
}
__attribute__((noinline)) void fn_0083aa8d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[7]));  /* 0083aa8d MOV dword ptr [ESI + 0x18],EDI */
    {   /* 0083aa90 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0083aa91 MOV EAX,ESI */
    {   /* 0083aa93 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0083aa94 RET */
}
__attribute__((noinline)) void fn_0083aa95(X86 *RECOMP_CTX c) {
    {   /* 0083aa95 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0083aa97 MOV dword ptr [ESI + 0x18],EAX */
    {   /* 0083aa9a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0083aa9b MOV EAX,ESI */
    {   /* 0083aa9d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0083aa9e RET */
}
__attribute__((noinline)) void fn_0083aaa0(X86 *RECOMP_CTX c) {
    {   /* 0083aaa0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0083aaa1 MOV ESI,ECX */
    {   /* 0083aaa3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x18u));  /* 0083aaa4 MOV EDI,dword ptr [ESI + 0x18] */
    {   /* 0083aaa7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa54dd8u));  /* 0083aaa9 MOV dword ptr [ESI],0xa54dd8 */
    if (c->eflags_zf) { c->eip = 0x83aaafu; recomp_jump(c, 0x83aac8u); return; }  /* 0083aaaf JE 0x83aac8 */
    c->eip = 0x83aaafu; recomp_jump(c, 0x83aab1u); return;
}
__attribute__((noinline)) void fn_0083aab1(X86 *RECOMP_CTX c) {
    {   /* 0083aab1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083aab2 CALL dword ptr [0x9eb068] */
        uint32_t t_ = rd32(0x9eb068u);
        c->r[4] -= 4; wr32(c->r[4], 0x83aab8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x83aab2u; recomp_jump(c, 0x83aab8u); return;
}
__attribute__((noinline)) void fn_0083aab8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 0083aab8 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 0083aabe MOV EAX,dword ptr [ECX] */
    {   /* 0083aac0 PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083aac2 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083aac4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083aac5 CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x83aac8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x83aac5u; recomp_jump(c, 0x83aac8u); return;
}
__attribute__((noinline)) void fn_0083aac8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0083aac8 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0083aacb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x83aacdu; recomp_jump(c, 0x83aaf2u); return; }  /* 0083aacd JLE 0x83aaf2 */
    c->eip = 0x83aacdu; recomp_jump(c, 0x83aacfu); return;
}
__attribute__((noinline)) void fn_0083aacf(X86 *RECOMP_CTX c) {
    {   /* 0083aacf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083aad0 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[0];  /* 0083aad2 MOV EBX,EAX */
    c->eip = 0x83aad2u; recomp_jump(c, 0x83aad4u); return;
}
__attribute__((noinline)) void fn_0083aad4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0083aad4 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[1] + c->r[7]));  /* 0083aad7 MOV ECX,dword ptr [ECX + EDI*0x1] */
    c->r[0] = rd32((c->r[1] + 0xfffffffcu));  /* 0083aada MOV EAX,dword ptr [ECX + -0x4] */
    {   /* 0083aadd SUB ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 0083aae0 DEC EAX */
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
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0083aae1 MOV dword ptr [ECX + 0x8],EAX */
    if (!c->eflags_sf) { c->eip = 0x83aae4u; recomp_jump(c, 0x83aaebu); return; }  /* 0083aae4 JNS 0x83aaeb */
    c->eip = 0x83aae4u; recomp_jump(c, 0x83aae6u); return;
}
__attribute__((noinline)) void fn_0083aae6(X86 *RECOMP_CTX c) {
    {   /* 0083aae6 CALL 0x759120 */
        c->r[4] -= 4; wr32(c->r[4], 0x83aaebu);
        recomp_call(c, 0x759120u);
    }
    c->eip = 0x83aae6u; recomp_jump(c, 0x83aaebu); return;
}
__attribute__((noinline)) void fn_0083aaeb(X86 *RECOMP_CTX c) {
    {   /* 0083aaeb ADD EDI,0xc */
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
    {   /* 0083aaee DEC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x83aaefu; recomp_jump(c, 0x83aad4u); return; }  /* 0083aaef JNE 0x83aad4 */
    c->eip = 0x83aaefu; recomp_jump(c, 0x83aaf1u); return;
}
__attribute__((noinline)) void fn_0083aaf1(X86 *RECOMP_CTX c) {
    {   /* 0083aaf1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x83aaf1u; recomp_jump(c, 0x83aaf2u); return;
}
__attribute__((noinline)) void fn_0083aaf2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0083aaf2 MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0083aaf5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x83aaf7u; recomp_jump(c, 0x83ab30u); return; }  /* 0083aaf7 JS 0x83ab30 */
    c->eip = 0x83aaf7u; recomp_jump(c, 0x83aaf9u); return;
}
__attribute__((noinline)) void fn_0083aaf9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 0083aaf9 MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 0083ab00 MOV EDX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->r[1] + c->r[2] * 4u));  /* 0083ab06 MOV EDX,dword ptr [ECX + EDX*0x4] */
    c->r[1] = rd32((c->r[2] + 0x19cu));  /* 0083ab09 MOV ECX,dword ptr [EDX + 0x19c] */
    {   /* 0083ab0f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x83ab11u; recomp_jump(c, 0x83ab19u); return; }  /* 0083ab11 JNE 0x83ab19 */
    c->eip = 0x83ab11u; recomp_jump(c, 0x83ab13u); return;
}
__attribute__((noinline)) void fn_0083ab13(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0083ab13 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x83ab13u; recomp_jump(c, 0x83ab19u); return;
}
__attribute__((noinline)) void fn_0083ab19(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0083ab19 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 0083ab1c AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0083ab21 LEA EAX,dword ptr [EAX + EAX*0x2] */
    {   /* 0083ab24 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0083ab26 SHL EAX,0x2 */
    {   /* 0083ab29 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ab2a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ab2b CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x83ab30u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x83ab2bu; recomp_jump(c, 0x83ab30u); return;
}
__attribute__((noinline)) void fn_0083ab30(X86 *RECOMP_CTX c) {
    {   /* 0083ab30 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[6], (uint32_t)(0xa01ce4u));  /* 0083ab31 MOV dword ptr [ESI],0xa01ce4 */
    {   /* 0083ab37 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0083ab38 RET */
}
__attribute__((noinline)) void fn_0083ab40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 0083ab40 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 0083ab46 MOV EAX,dword ptr [ECX] */
    {   /* 0083ab48 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ab4a PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ab4c CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x83ab4fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x83ab4cu; recomp_jump(c, 0x83ab4fu); return;
}
__attribute__((noinline)) void fn_0083ab4f(X86 *RECOMP_CTX c) {
    wr16((c->r[0] + 0x4u), (uint16_t)(0x1cu));  /* 0083ab4f MOV word ptr [EAX + 0x4],0x1c */
    c->r[1] = c->r[0];  /* 0083ab55 MOV ECX,EAX */
    c->eip = 0x83ab57u; recomp_jump(c, 0x83aa40u); return;  /* 0083ab57 JMP 0x83aa40 */
}
__attribute__((noinline)) void fn_0083ab60(X86 *RECOMP_CTX c) {
    {   /* 0083ab60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0083ab61 MOV ESI,ECX */
    {   /* 0083ab63 CALL 0x83aaa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x83ab68u);
        recomp_call(c, 0x83aaa0u);
    }
    c->eip = 0x83ab63u; recomp_jump(c, 0x83ab68u); return;
}
__attribute__((noinline)) void fn_0083ab68(X86 *RECOMP_CTX c) {
    {   /* 0083ab68 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x83ab6du; recomp_jump(c, 0x83ab82u); return; }  /* 0083ab6d JE 0x83ab82 */
    c->eip = 0x83ab6du; recomp_jump(c, 0x83ab6fu); return;
}
__attribute__((noinline)) void fn_0083ab6f(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x4u)));  /* 0083ab6f MOVZX EDX,word ptr [ESI + 0x4] */
    c->r[1] = rd32(0xb49468u);  /* 0083ab73 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 0083ab79 MOV EAX,dword ptr [ECX] */
    {   /* 0083ab7b PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ab7d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ab7e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ab7f CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x83ab82u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x83ab7fu; recomp_jump(c, 0x83ab82u); return;
}
__attribute__((noinline)) void fn_0083ab82(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0083ab82 MOV EAX,ESI */
    {   /* 0083ab84 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0083ab85 RET 0x4 */
}
__attribute__((noinline)) void fn_0083ab90(X86 *RECOMP_CTX c) {
    {   /* 0083ab90 SUB ESP,0x18 */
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
    {   /* 0083ab93 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ab94 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ab95 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0083ab96 MOV EBP,ECX */
    c->r[1] = rd32((c->r[5] + 0x18u));  /* 0083ab98 MOV ECX,dword ptr [EBP + 0x18] */
    {   /* 0083ab9b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0083ab9c MOV dword ptr [ESP + 0x10],EBP */
    {   /* 0083aba0 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)(0x0u));  /* 0083aba2 MOV byte ptr [ESP + 0x14],0x0 */
    {   /* 0083aba7 CALL 0x74b920 */
        c->r[4] -= 4; wr32(c->r[4], 0x83abacu);
        recomp_call(c, 0x74b920u);
    }
    c->eip = 0x83aba7u; recomp_jump(c, 0x83abacu); return;
}
__attribute__((noinline)) void fn_0083abac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0083abac MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 0083abaf XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0083abb1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x83abb3u; recomp_jump(c, 0x83abf9u); return; }  /* 0083abb3 JLE 0x83abf9 */
    c->eip = 0x83abb3u; recomp_jump(c, 0x83abb5u); return;
}
__attribute__((noinline)) void fn_0083abb5(X86 *RECOMP_CTX c) {
    {   /* 0083abb5 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x83abb7u; recomp_jump(c, 0x83abc0u); return;  /* 0083abb7 JMP 0x83abc0 */
}
__attribute__((noinline)) void fn_0083abc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0083abc0 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0083abc3 MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[0] = rd32((c->r[7] + c->r[0]));  /* 0083abc7 MOV EAX,dword ptr [EDI + EAX*0x1] */
    {   /* 0083abca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083abcb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083abcc CALL 0x412720 */
        c->r[4] -= 4; wr32(c->r[4], 0x83abd1u);
        recomp_call(c, 0x412720u);
    }
    c->eip = 0x83abccu; recomp_jump(c, 0x83abd1u); return;
}
__attribute__((noinline)) void fn_0083abd1(X86 *RECOMP_CTX c) {
    {   /* 0083abd1 ADD ESP,0x8 */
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
    {   /* 0083abd4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x83abd6u; recomp_jump(c, 0x83abe2u); return; }  /* 0083abd6 JNE 0x83abe2 */
    c->eip = 0x83abd6u; recomp_jump(c, 0x83abd8u); return;
}
__attribute__((noinline)) void fn_0083abd8(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 0083abd8 MOV ESI,dword ptr [EBP + 0xc] */
    {   /* 0083abdb ADD ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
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
    wr8((c->r[4] + 0x14u), (uint8_t)(0x1u));  /* 0083abdd MOV byte ptr [ESP + 0x14],0x1 */
    c->eip = 0x83abddu; recomp_jump(c, 0x83abe2u); return;
}
__attribute__((noinline)) void fn_0083abe2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0083abe2 MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 0083abe5 INC EBX */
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
    {   /* 0083abe6 ADD EDI,0xc */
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
    {   /* 0083abe9 CMP EBX,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x83abebu; recomp_jump(c, 0x83abc0u); return; }  /* 0083abeb JL 0x83abc0 */
    c->eip = 0x83abebu; recomp_jump(c, 0x83abedu); return;
}
__attribute__((noinline)) void fn_0083abed(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0083abed MOV AL,byte ptr [ESP + 0x14] */
    {   /* 0083abf1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x83abf3u; recomp_jump(c, 0x83ae03u); return; }  /* 0083abf3 JNE 0x83ae03 */
    c->eip = 0x83abf3u; recomp_jump(c, 0x83abf9u); return;
}
__attribute__((noinline)) void fn_0083abf9(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x10u));  /* 0083abf9 MOV EBX,dword ptr [EBP + 0x10] */
    c->r[7] = (c->r[5] + 0xcu);  /* 0083abfc LEA EDI,dword ptr [EBP + 0xc] */
    c->r[1] = (c->r[3] + 0x1u);  /* 0083abff LEA ECX,dword ptr [EBX + 0x1] */
    {   /* 0083ac02 CMP ECX,EBX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x83ac04u; recomp_jump(c, 0x83ac35u); return; }  /* 0083ac04 JGE 0x83ac35 */
    c->eip = 0x83ac04u; recomp_jump(c, 0x83ac06u); return;
}
__attribute__((noinline)) void fn_0083ac06(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[1] + c->r[1] * 2u);  /* 0083ac06 LEA ESI,dword ptr [ECX + ECX*0x2] */
    c->r[5] = c->r[3];  /* 0083ac09 MOV EBP,EBX */
    c->r[6] = shl32_f(c, c->r[6], 0x2u);  /* 0083ac0b SHL ESI,0x2 */
    {   /* 0083ac0e SUB EBP,ECX */
        uint32_t a_ = c->r[5], b_ = c->r[1];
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
    c->eip = 0x83ac0eu; recomp_jump(c, 0x83ac10u); return;
}
__attribute__((noinline)) void fn_0083ac10(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0083ac10 MOV EDX,dword ptr [EDI] */
    c->r[1] = rd32((c->r[6] + c->r[2]));  /* 0083ac12 MOV ECX,dword ptr [ESI + EDX*0x1] */
    c->r[0] = rd32((c->r[1] + 0xfffffffcu));  /* 0083ac15 MOV EAX,dword ptr [ECX + -0x4] */
    {   /* 0083ac18 SUB ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 0083ac1b DEC EAX */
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
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0083ac1c MOV dword ptr [ECX + 0x8],EAX */
    if (!c->eflags_sf) { c->eip = 0x83ac1fu; recomp_jump(c, 0x83ac26u); return; }  /* 0083ac1f JNS 0x83ac26 */
    c->eip = 0x83ac1fu; recomp_jump(c, 0x83ac21u); return;
}
__attribute__((noinline)) void fn_0083ac21(X86 *RECOMP_CTX c) {
    {   /* 0083ac21 CALL 0x759120 */
        c->r[4] -= 4; wr32(c->r[4], 0x83ac26u);
        recomp_call(c, 0x759120u);
    }
    c->eip = 0x83ac21u; recomp_jump(c, 0x83ac26u); return;
}
__attribute__((noinline)) void fn_0083ac26(X86 *RECOMP_CTX c) {
    {   /* 0083ac26 ADD ESI,0xc */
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
    {   /* 0083ac29 DEC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x83ac2au; recomp_jump(c, 0x83ac10u); return; }  /* 0083ac2a JNE 0x83ac10 */
    c->eip = 0x83ac2au; recomp_jump(c, 0x83ac2cu); return;
}
__attribute__((noinline)) void fn_0083ac2c(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0083ac2c MOV EBP,dword ptr [ESP + 0x10] */
    c->eip = 0x83ac30u; recomp_jump(c, 0x83ad66u); return;  /* 0083ac30 JMP 0x83ad66 */
}
__attribute__((noinline)) void fn_0083ac35(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 0083ac35 MOV ESI,dword ptr [EDI + 0x8] */
    c->r[0] = c->r[6];  /* 0083ac38 MOV EAX,ESI */
    {   /* 0083ac3a AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0083ac3f CMP ECX,EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0083ac41 MOV dword ptr [ESP + 0x18],ESI */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x83ac45u; recomp_jump(c, 0x83ad3au); return; }  /* 0083ac45 JLE 0x83ad3a */
    c->eip = 0x83ac45u; recomp_jump(c, 0x83ac4bu); return;
}
__attribute__((noinline)) void fn_0083ac4b(X86 *RECOMP_CTX c) {
    {   /* 0083ac4b ADD EAX,EAX */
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
    {   /* 0083ac4d CMP ECX,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x83ac4fu; recomp_jump(c, 0x83ac53u); return; }  /* 0083ac4f JL 0x83ac53 */
    c->eip = 0x83ac4fu; recomp_jump(c, 0x83ac51u); return;
}
__attribute__((noinline)) void fn_0083ac51(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0083ac51 MOV EAX,ECX */
    c->eip = 0x83ac51u; recomp_jump(c, 0x83ac53u); return;
}
__attribute__((noinline)) void fn_0083ac53(X86 *RECOMP_CTX c) {
    {   /* 0083ac53 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32(c->r[7]);  /* 0083ac55 MOV EBP,dword ptr [EDI] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 0083ac57 MOV dword ptr [ESP + 0x1c],EBP */
    wr32(c->r[7], (uint32_t)(0x0u));  /* 0083ac5b MOV dword ptr [EDI],0x0 */
    wr32((c->r[7] + 0x4u), (uint32_t)(0x0u));  /* 0083ac61 MOV dword ptr [EDI + 0x4],0x0 */
    wr32((c->r[7] + 0x8u), (uint32_t)(0x80000000u));  /* 0083ac68 MOV dword ptr [EDI + 0x8],0x80000000 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x83ac6fu; recomp_jump(c, 0x83ac87u); return; }  /* 0083ac6f JLE 0x83ac87 */
    c->eip = 0x83ac6fu; recomp_jump(c, 0x83ac71u); return;
}
__attribute__((noinline)) void fn_0083ac71(X86 *RECOMP_CTX c) {
    {   /* 0083ac71 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0083ac73 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_sf != c->eflags_of) ? 1u : 0u) & 0xffu);  /* 0083ac75 SETL CL */
    {   /* 0083ac78 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ac7a DEC ECX */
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
    {   /* 0083ac7b AND EAX,ECX */
        uint32_t r_ = (c->r[0] & c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0083ac7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ac7e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ac7f CALL 0x7495f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x83ac84u);
        recomp_call(c, 0x7495f0u);
    }
    c->eip = 0x83ac7fu; recomp_jump(c, 0x83ac84u); return;
}
__attribute__((noinline)) void fn_0083ac84(X86 *RECOMP_CTX c) {
    {   /* 0083ac84 ADD ESP,0xc */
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
    c->eip = 0x83ac84u; recomp_jump(c, 0x83ac87u); return;
}
__attribute__((noinline)) void fn_0083ac87(X86 *RECOMP_CTX c) {
    {   /* 0083ac87 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[7]);  /* 0083ac89 MOV EAX,dword ptr [EDI] */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x83ac8bu; recomp_jump(c, 0x83acc9u); return; }  /* 0083ac8b JLE 0x83acc9 */
    c->eip = 0x83ac8bu; recomp_jump(c, 0x83ac8du); return;
}
__attribute__((noinline)) void fn_0083ac8d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[5];  /* 0083ac8d MOV ESI,EBP */
    c->r[2] = c->r[5];  /* 0083ac8f MOV EDX,EBP */
    c->r[1] = (c->r[0] + 0x4u);  /* 0083ac91 LEA ECX,dword ptr [EAX + 0x4] */
    {   /* 0083ac94 SUB ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = c->r[3];  /* 0083ac96 MOV EBP,EBX */
    c->eip = 0x83ac96u; recomp_jump(c, 0x83ac98u); return;
}
__attribute__((noinline)) void fn_0083ac98(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0xfffffffcu);  /* 0083ac98 LEA EAX,dword ptr [ECX + -0x4] */
    {   /* 0083ac9b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x83ac9du; recomp_jump(c, 0x83acb8u); return; }  /* 0083ac9d JE 0x83acb8 */
    c->eip = 0x83ac9du; recomp_jump(c, 0x83ac9fu); return;
}
__attribute__((noinline)) void fn_0083ac9f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[2]);  /* 0083ac9f MOV EAX,dword ptr [EDX] */
    {   /* 0083aca1 SUB EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    {   /* 0083aca4 INC dword ptr [EAX + 0x8] */
        uint32_t ad_ = (c->r[0] + 0x8u);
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
    {   /* 0083aca7 ADD EAX,0xc */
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
    wr32((c->r[1] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 0083acaa MOV dword ptr [ECX + -0x4],EAX */
    c->r[0] = rd32((c->r[6] + c->r[1]));  /* 0083acad MOV EAX,dword ptr [ESI + ECX*0x1] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0083acb0 MOV dword ptr [ECX],EAX */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0083acb2 MOV EAX,dword ptr [EDX + 0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0083acb5 MOV dword ptr [ECX + 0x4],EAX */
    c->eip = 0x83acb5u; recomp_jump(c, 0x83acb8u); return;
}
__attribute__((noinline)) void fn_0083acb8(X86 *RECOMP_CTX c) {
    {   /* 0083acb8 ADD ECX,0xc */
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
    {   /* 0083acbb ADD EDX,0xc */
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
    {   /* 0083acbe DEC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x83acbfu; recomp_jump(c, 0x83ac98u); return; }  /* 0083acbf JNE 0x83ac98 */
    c->eip = 0x83acbfu; recomp_jump(c, 0x83acc1u); return;
}
__attribute__((noinline)) void fn_0083acc1(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 0083acc1 MOV EBP,dword ptr [ESP + 0x1c] */
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0083acc5 MOV ESI,dword ptr [ESP + 0x18] */
    c->eip = 0x83acc5u; recomp_jump(c, 0x83acc9u); return;
}
__attribute__((noinline)) void fn_0083acc9(X86 *RECOMP_CTX c) {
    {   /* 0083acc9 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[3]));  /* 0083accb MOV dword ptr [EDI + 0x4],EBX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x83acceu; recomp_jump(c, 0x83acfbu); return; }  /* 0083acce JLE 0x83acfb */
    c->eip = 0x83acceu; recomp_jump(c, 0x83acd0u); return;
}
__attribute__((noinline)) void fn_0083acd0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[5];  /* 0083acd0 MOV ESI,EBP */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0083acd2 MOV dword ptr [ESP + 0x14],EBX */
    c->eip = 0x83acd2u; recomp_jump(c, 0x83acd6u); return;
}
__attribute__((noinline)) void fn_0083acd6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0083acd6 MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[1] + 0xfffffffcu));  /* 0083acd8 MOV EAX,dword ptr [ECX + -0x4] */
    {   /* 0083acdb SUB ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 0083acde DEC EAX */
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
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0083acdf MOV dword ptr [ECX + 0x8],EAX */
    if (!c->eflags_sf) { c->eip = 0x83ace2u; recomp_jump(c, 0x83ace9u); return; }  /* 0083ace2 JNS 0x83ace9 */
    c->eip = 0x83ace2u; recomp_jump(c, 0x83ace4u); return;
}
__attribute__((noinline)) void fn_0083ace4(X86 *RECOMP_CTX c) {
    {   /* 0083ace4 CALL 0x759120 */
        c->r[4] -= 4; wr32(c->r[4], 0x83ace9u);
        recomp_call(c, 0x759120u);
    }
    c->eip = 0x83ace4u; recomp_jump(c, 0x83ace9u); return;
}
__attribute__((noinline)) void fn_0083ace9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0083ace9 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0083aced ADD ESI,0xc */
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
    {   /* 0083acf0 DEC EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0083acf1 MOV dword ptr [ESP + 0x14],EAX */
    if (!c->eflags_zf) { c->eip = 0x83acf5u; recomp_jump(c, 0x83acd6u); return; }  /* 0083acf5 JNE 0x83acd6 */
    c->eip = 0x83acf5u; recomp_jump(c, 0x83acf7u); return;
}
__attribute__((noinline)) void fn_0083acf7(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0083acf7 MOV ESI,dword ptr [ESP + 0x18] */
    c->eip = 0x83acf7u; recomp_jump(c, 0x83acfbu); return;
}
__attribute__((noinline)) void fn_0083acfb(X86 *RECOMP_CTX c) {
    {   /* 0083acfb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x83acfdu; recomp_jump(c, 0x83ad36u); return; }  /* 0083acfd JS 0x83ad36 */
    c->eip = 0x83acfdu; recomp_jump(c, 0x83acffu); return;
}
__attribute__((noinline)) void fn_0083acff(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 0083acff MOV ECX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 0083ad05 MOV EDX,dword ptr FS:[0x2c] */
    c->r[0] = rd32((c->r[2] + c->r[1] * 4u));  /* 0083ad0c MOV EAX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[0] + 0x19cu));  /* 0083ad0f MOV ECX,dword ptr [EAX + 0x19c] */
    {   /* 0083ad15 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x83ad17u; recomp_jump(c, 0x83ad1fu); return; }  /* 0083ad17 JNE 0x83ad1f */
    c->eip = 0x83ad17u; recomp_jump(c, 0x83ad19u); return;
}
__attribute__((noinline)) void fn_0083ad19(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0083ad19 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x83ad19u; recomp_jump(c, 0x83ad1fu); return;
}
__attribute__((noinline)) void fn_0083ad1f(X86 *RECOMP_CTX c) {
    {   /* 0083ad1f AND ESI,0x3fffffff */
        uint32_t r_ = (c->r[6] & 0x3fffffffu) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 0083ad25 MOV EAX,ESI */
    c->r[2] = (c->r[0] + c->r[0] * 2u);  /* 0083ad27 LEA EDX,dword ptr [EAX + EAX*0x2] */
    {   /* 0083ad2a PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 0083ad2c SHL EDX,0x2 */
    {   /* 0083ad2f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ad30 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ad31 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x83ad36u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x83ad31u; recomp_jump(c, 0x83ad36u); return;
}
__attribute__((noinline)) void fn_0083ad36(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0083ad36 MOV EBP,dword ptr [ESP + 0x10] */
    c->eip = 0x83ad36u; recomp_jump(c, 0x83ad3au); return;
}
__attribute__((noinline)) void fn_0083ad3a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0083ad3a MOV EAX,dword ptr [EDI] */
    c->r[1] = (c->r[3] + 0x1u);  /* 0083ad3c LEA ECX,dword ptr [EBX + 0x1] */
    {   /* 0083ad3f CMP EBX,ECX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x83ad41u; recomp_jump(c, 0x83ad66u); return; }  /* 0083ad41 JGE 0x83ad66 */
    c->eip = 0x83ad41u; recomp_jump(c, 0x83ad43u); return;
}
__attribute__((noinline)) void fn_0083ad43(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + c->r[3] * 2u);  /* 0083ad43 LEA EDX,dword ptr [EBX + EBX*0x2] */
    c->r[0] = (c->r[0] + c->r[2] * 4u);  /* 0083ad46 LEA EAX,dword ptr [EAX + EDX*0x4] */
    {   /* 0083ad49 SUB ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    c->eip = 0x83ad4bu; recomp_jump(c, 0x83ad50u); return;  /* 0083ad4b JMP 0x83ad50 */
}
__attribute__((noinline)) void fn_0083ad50(X86 *RECOMP_CTX c) {
    {   /* 0083ad50 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x83ad52u; recomp_jump(c, 0x83ad60u); return; }  /* 0083ad52 JE 0x83ad60 */
    c->eip = 0x83ad52u; recomp_jump(c, 0x83ad54u); return;
}
__attribute__((noinline)) void fn_0083ad54(X86 *RECOMP_CTX c) {
    {   /* 0083ad54 INC dword ptr [0xb49830] */
        uint32_t ad_ = 0xb49830u;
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
    wr32(c->r[0], (uint32_t)(0xb49834u));  /* 0083ad5a MOV dword ptr [EAX],0xb49834 */
    c->eip = 0x83ad5au; recomp_jump(c, 0x83ad60u); return;
}
__attribute__((noinline)) void fn_0083ad60(X86 *RECOMP_CTX c) {
    {   /* 0083ad60 ADD EAX,0xc */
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
    {   /* 0083ad63 DEC ECX */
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
    if (!c->eflags_zf) { c->eip = 0x83ad64u; recomp_jump(c, 0x83ad50u); return; }  /* 0083ad64 JNE 0x83ad50 */
    c->eip = 0x83ad64u; recomp_jump(c, 0x83ad66u); return;
}
__attribute__((noinline)) void fn_0083ad66(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0083ad66 MOV ECX,dword ptr [EDI] */
    c->r[0] = (c->r[3] + 0x1u);  /* 0083ad68 LEA EAX,dword ptr [EBX + 0x1] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 0083ad6b MOV dword ptr [EDI + 0x4],EAX */
    c->r[0] = (c->r[3] + c->r[3] * 2u);  /* 0083ad6e LEA EAX,dword ptr [EBX + EBX*0x2] */
    c->r[3] = rd32((c->r[4] + 0x2cu));  /* 0083ad71 MOV EBX,dword ptr [ESP + 0x2c] */
    {   /* 0083ad75 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = (c->r[1] + c->r[0] * 4u);  /* 0083ad77 LEA ESI,dword ptr [ECX + EAX*0x4] */
    if (c->eflags_zf) { c->eip = 0x83ad7au; recomp_jump(c, 0x83add4u); return; }  /* 0083ad7a JE 0x83add4 */
    c->eip = 0x83ad7au; recomp_jump(c, 0x83ad7cu); return;
}
__attribute__((noinline)) void fn_0083ad7c(X86 *RECOMP_CTX c) {
    {   /* 0083ad7c CMP byte ptr [EBX],0x0 */
        uint32_t ad_ = c->r[3];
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
    if (c->eflags_zf) { c->eip = 0x83ad7fu; recomp_jump(c, 0x83add4u); return; }  /* 0083ad7f JE 0x83add4 */
    c->eip = 0x83ad7fu; recomp_jump(c, 0x83ad81u); return;
}
__attribute__((noinline)) void fn_0083ad81(X86 *RECOMP_CTX c) {
    {   /* 0083ad81 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ad82 CALL 0x759050 */
        c->r[4] -= 4; wr32(c->r[4], 0x83ad87u);
        recomp_call(c, 0x759050u);
    }
    c->eip = 0x83ad82u; recomp_jump(c, 0x83ad87u); return;
}
__attribute__((noinline)) void fn_0083ad87(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0083ad87 MOV EDI,EAX */
    c->r[0] = rd32(c->r[6]);  /* 0083ad89 MOV EAX,dword ptr [ESI] */
    c->r[1] = rd32((c->r[0] + 0xfffffff8u));  /* 0083ad8b MOV ECX,dword ptr [EAX + -0x8] */
    {   /* 0083ad8e ADD ESP,0x4 */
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
    {   /* 0083ad91 CMP ECX,EDI */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x83ad93u; recomp_jump(c, 0x83ad9cu); return; }  /* 0083ad93 JL 0x83ad9c */
    c->eip = 0x83ad93u; recomp_jump(c, 0x83ad95u); return;
}
__attribute__((noinline)) void fn_0083ad95(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 0083ad95 MOV ECX,dword ptr [EAX + -0x4] */
    {   /* 0083ad98 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x83ad9au; recomp_jump(c, 0x83adbdu); return; }  /* 0083ad9a JLE 0x83adbd */
    c->eip = 0x83ad9au; recomp_jump(c, 0x83ad9cu); return;
}
__attribute__((noinline)) void fn_0083ad9c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 0083ad9c MOV ECX,dword ptr [EAX + -0x4] */
    {   /* 0083ad9f ADD EAX,-0xc */
        uint32_t a_ = c->r[0], b_ = 0xfffffff4u;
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
    {   /* 0083ada2 DEC ECX */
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
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0083ada3 MOV dword ptr [EAX + 0x8],ECX */
    if (!c->eflags_sf) { c->eip = 0x83ada6u; recomp_jump(c, 0x83adafu); return; }  /* 0083ada6 JNS 0x83adaf */
    c->eip = 0x83ada6u; recomp_jump(c, 0x83ada8u); return;
}
__attribute__((noinline)) void fn_0083ada8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0083ada8 MOV ECX,EAX */
    {   /* 0083adaa CALL 0x759120 */
        c->r[4] -= 4; wr32(c->r[4], 0x83adafu);
        recomp_call(c, 0x759120u);
    }
    c->eip = 0x83adaau; recomp_jump(c, 0x83adafu); return;
}
__attribute__((noinline)) void fn_0083adaf(X86 *RECOMP_CTX c) {
    {   /* 0083adaf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083adb0 CALL 0x759140 */
        c->r[4] -= 4; wr32(c->r[4], 0x83adb5u);
        recomp_call(c, 0x759140u);
    }
    c->eip = 0x83adb0u; recomp_jump(c, 0x83adb5u); return;
}
__attribute__((noinline)) void fn_0083adb5(X86 *RECOMP_CTX c) {
    {   /* 0083adb5 ADD ESP,0x4 */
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
    {   /* 0083adb8 ADD EAX,0xc */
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
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0083adbb MOV dword ptr [ESI],EAX */
    c->eip = 0x83adbbu; recomp_jump(c, 0x83adbdu); return;
}
__attribute__((noinline)) void fn_0083adbd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0083adbd MOV EAX,dword ptr [ESI] */
    c->r[2] = (c->r[7] + 0x1u);  /* 0083adbf LEA EDX,dword ptr [EDI + 0x1] */
    {   /* 0083adc2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083adc3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083adc4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083adc5 CALL 0x759080 */
        c->r[4] -= 4; wr32(c->r[4], 0x83adcau);
        recomp_call(c, 0x759080u);
    }
    c->eip = 0x83adc5u; recomp_jump(c, 0x83adcau); return;
}
__attribute__((noinline)) void fn_0083adca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0083adca MOV ECX,dword ptr [ESI] */
    {   /* 0083adcc ADD ESP,0xc */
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
    wr32((c->r[1] + 0xfffffff4u), (uint32_t)(c->r[7]));  /* 0083adcf MOV dword ptr [ECX + -0xc],EDI */
    c->eip = 0x83add2u; recomp_jump(c, 0x83adf3u); return;  /* 0083add2 JMP 0x83adf3 */
}
__attribute__((noinline)) void fn_0083add4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0083add4 MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[1] + 0xfffffffcu));  /* 0083add6 MOV EAX,dword ptr [ECX + -0x4] */
    {   /* 0083add9 SUB ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 0083addc DEC EAX */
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
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0083addd MOV dword ptr [ECX + 0x8],EAX */
    if (!c->eflags_sf) { c->eip = 0x83ade0u; recomp_jump(c, 0x83ade7u); return; }  /* 0083ade0 JNS 0x83ade7 */
    c->eip = 0x83ade0u; recomp_jump(c, 0x83ade2u); return;
}
__attribute__((noinline)) void fn_0083ade2(X86 *RECOMP_CTX c) {
    {   /* 0083ade2 CALL 0x759120 */
        c->r[4] -= 4; wr32(c->r[4], 0x83ade7u);
        recomp_call(c, 0x759120u);
    }
    c->eip = 0x83ade2u; recomp_jump(c, 0x83ade7u); return;
}
__attribute__((noinline)) void fn_0083ade7(X86 *RECOMP_CTX c) {
    {   /* 0083ade7 INC dword ptr [0xb49830] */
        uint32_t ad_ = 0xb49830u;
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
    wr32(c->r[6], (uint32_t)(0xb49834u));  /* 0083aded MOV dword ptr [ESI],0xb49834 */
    c->eip = 0x83adedu; recomp_jump(c, 0x83adf3u); return;
}
__attribute__((noinline)) void fn_0083adf3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0083adf3 MOV EDX,dword ptr [ESP + 0x30] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0083adf7 MOV dword ptr [ESI + 0x4],EDX */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0083adfa MOV EAX,dword ptr [EBP + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0083adfd MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0083ae00 INC dword ptr [EBP + 0x8] */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    c->eip = 0x83ae00u; recomp_jump(c, 0x83ae03u); return;
}
__attribute__((noinline)) void fn_0083ae03(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x18u));  /* 0083ae03 MOV ECX,dword ptr [EBP + 0x18] */
    {   /* 0083ae06 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083ae07 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x83ae0du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x83ae07u; recomp_jump(c, 0x83ae0du); return;
}
__attribute__((noinline)) void fn_0083ae0d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0083ae0d MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0083ae10 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0083ae11 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0083ae12 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0083ae13 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0083ae14 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0083ae17 RET 0x8 */
}
__attribute__((noinline)) void fn_0083eaa0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 0083eaa0 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 0083eaa6 MOV EAX,dword ptr [ECX] */
    {   /* 0083eaa8 PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083eaaa PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083eaac CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x83eaafu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x83eaacu; recomp_jump(c, 0x83eaafu); return;
}
__attribute__((noinline)) void fn_0083eaaf(X86 *RECOMP_CTX c) {
    wr16((c->r[0] + 0x4u), (uint16_t)(0x14u));  /* 0083eaaf MOV word ptr [EAX + 0x4],0x14 */
    wr16((c->r[0] + 0x6u), (uint16_t)(0x1u));  /* 0083eab5 MOV word ptr [EAX + 0x6],0x1 */
    wr32(c->r[0], (uint32_t)(0xa54fa0u));  /* 0083eabb MOV dword ptr [EAX],0xa54fa0 */
    {   /* 0083eac1 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0083eac3 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0083eac6 MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x10u), (uint32_t)(0x80000000u));  /* 0083eac9 MOV dword ptr [EAX + 0x10],0x80000000 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0083ead0 RET */
}
__attribute__((noinline)) void fn_0083eae0(X86 *RECOMP_CTX c) {
    {   /* 0083eae0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0083eae1 MOV ESI,ECX */
    {   /* 0083eae3 CALL 0x83eb10 */
        c->r[4] -= 4; wr32(c->r[4], 0x83eae8u);
        recomp_call(c, 0x83eb10u);
    }
    c->eip = 0x83eae3u; recomp_jump(c, 0x83eae8u); return;
}
__attribute__((noinline)) void fn_0083eae8(X86 *RECOMP_CTX c) {
    {   /* 0083eae8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x83eaedu; recomp_jump(c, 0x83eb02u); return; }  /* 0083eaed JE 0x83eb02 */
    c->eip = 0x83eaedu; recomp_jump(c, 0x83eaefu); return;
}
__attribute__((noinline)) void fn_0083eaef(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x4u)));  /* 0083eaef MOVZX EDX,word ptr [ESI + 0x4] */
    c->r[1] = rd32(0xb49468u);  /* 0083eaf3 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 0083eaf9 MOV EAX,dword ptr [ECX] */
    {   /* 0083eafb PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083eafd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083eafe PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083eaff CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x83eb02u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x83eaffu; recomp_jump(c, 0x83eb02u); return;
}
__attribute__((noinline)) void fn_0083eb02(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0083eb02 MOV EAX,ESI */
    {   /* 0083eb04 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0083eb05 RET 0x4 */
}
__attribute__((noinline)) void fn_0083eb10(X86 *RECOMP_CTX c) {
    {   /* 0083eb10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0083eb11 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0083eb13 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0083eb16 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x83eb18u; recomp_jump(c, 0x83eb4eu); return; }  /* 0083eb18 JS 0x83eb4e */
    c->eip = 0x83eb18u; recomp_jump(c, 0x83eb1au); return;
}
__attribute__((noinline)) void fn_0083eb1a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 0083eb1a MOV ECX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 0083eb20 MOV EDX,dword ptr FS:[0x2c] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0083eb27 MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0083eb2a MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0083eb30 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x83eb32u; recomp_jump(c, 0x83eb3au); return; }  /* 0083eb32 JNE 0x83eb3a */
    c->eip = 0x83eb32u; recomp_jump(c, 0x83eb34u); return;
}
__attribute__((noinline)) void fn_0083eb34(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0083eb34 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x83eb34u; recomp_jump(c, 0x83eb3au); return;
}
__attribute__((noinline)) void fn_0083eb3a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0083eb3a MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0083eb3d AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0083eb42 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x3u);  /* 0083eb44 SHL EAX,0x3 */
    {   /* 0083eb47 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083eb48 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0083eb49 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x83eb4eu);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x83eb49u; recomp_jump(c, 0x83eb4eu); return;
}
__attribute__((noinline)) void fn_0083eb4e(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa01ce4u));  /* 0083eb4e MOV dword ptr [ESI],0xa01ce4 */
    {   /* 0083eb54 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0083eb55 RET */
}
bool unit_00839410(X86* c, uint32_t va) {
    switch (va) {
    case 0x839410: fn_00839410(c); return true;
    case 0x839425: fn_00839425(c); return true;
    case 0x83a4f0: fn_0083a4f0(c); return true;
    case 0x83a505: fn_0083a505(c); return true;
    case 0x83a7b0: fn_0083a7b0(c); return true;
    case 0x83a7c5: fn_0083a7c5(c); return true;
    case 0x83aa40: fn_0083aa40(c); return true;
    case 0x83aa7b: fn_0083aa7b(c); return true;
    case 0x83aa81: fn_0083aa81(c); return true;
    case 0x83aa8d: fn_0083aa8d(c); return true;
    case 0x83aa95: fn_0083aa95(c); return true;
    case 0x83aaa0: fn_0083aaa0(c); return true;
    case 0x83aab1: fn_0083aab1(c); return true;
    case 0x83aab8: fn_0083aab8(c); return true;
    case 0x83aac8: fn_0083aac8(c); return true;
    case 0x83aacf: fn_0083aacf(c); return true;
    case 0x83aad4: fn_0083aad4(c); return true;
    case 0x83aae6: fn_0083aae6(c); return true;
    case 0x83aaeb: fn_0083aaeb(c); return true;
    case 0x83aaf1: fn_0083aaf1(c); return true;
    case 0x83aaf2: fn_0083aaf2(c); return true;
    case 0x83aaf9: fn_0083aaf9(c); return true;
    case 0x83ab13: fn_0083ab13(c); return true;
    case 0x83ab19: fn_0083ab19(c); return true;
    case 0x83ab30: fn_0083ab30(c); return true;
    case 0x83ab40: fn_0083ab40(c); return true;
    case 0x83ab4f: fn_0083ab4f(c); return true;
    case 0x83ab60: fn_0083ab60(c); return true;
    case 0x83ab68: fn_0083ab68(c); return true;
    case 0x83ab6f: fn_0083ab6f(c); return true;
    case 0x83ab82: fn_0083ab82(c); return true;
    case 0x83ab90: fn_0083ab90(c); return true;
    case 0x83abac: fn_0083abac(c); return true;
    case 0x83abb5: fn_0083abb5(c); return true;
    case 0x83abc0: fn_0083abc0(c); return true;
    case 0x83abd1: fn_0083abd1(c); return true;
    case 0x83abd8: fn_0083abd8(c); return true;
    case 0x83abe2: fn_0083abe2(c); return true;
    case 0x83abed: fn_0083abed(c); return true;
    case 0x83abf9: fn_0083abf9(c); return true;
    case 0x83ac06: fn_0083ac06(c); return true;
    case 0x83ac10: fn_0083ac10(c); return true;
    case 0x83ac21: fn_0083ac21(c); return true;
    case 0x83ac26: fn_0083ac26(c); return true;
    case 0x83ac2c: fn_0083ac2c(c); return true;
    case 0x83ac35: fn_0083ac35(c); return true;
    case 0x83ac4b: fn_0083ac4b(c); return true;
    case 0x83ac51: fn_0083ac51(c); return true;
    case 0x83ac53: fn_0083ac53(c); return true;
    case 0x83ac71: fn_0083ac71(c); return true;
    case 0x83ac84: fn_0083ac84(c); return true;
    case 0x83ac87: fn_0083ac87(c); return true;
    case 0x83ac8d: fn_0083ac8d(c); return true;
    case 0x83ac98: fn_0083ac98(c); return true;
    case 0x83ac9f: fn_0083ac9f(c); return true;
    case 0x83acb8: fn_0083acb8(c); return true;
    case 0x83acc1: fn_0083acc1(c); return true;
    case 0x83acc9: fn_0083acc9(c); return true;
    case 0x83acd0: fn_0083acd0(c); return true;
    case 0x83acd6: fn_0083acd6(c); return true;
    case 0x83ace4: fn_0083ace4(c); return true;
    case 0x83ace9: fn_0083ace9(c); return true;
    case 0x83acf7: fn_0083acf7(c); return true;
    case 0x83acfb: fn_0083acfb(c); return true;
    case 0x83acff: fn_0083acff(c); return true;
    case 0x83ad19: fn_0083ad19(c); return true;
    case 0x83ad1f: fn_0083ad1f(c); return true;
    case 0x83ad36: fn_0083ad36(c); return true;
    case 0x83ad3a: fn_0083ad3a(c); return true;
    case 0x83ad43: fn_0083ad43(c); return true;
    case 0x83ad50: fn_0083ad50(c); return true;
    case 0x83ad54: fn_0083ad54(c); return true;
    case 0x83ad60: fn_0083ad60(c); return true;
    case 0x83ad66: fn_0083ad66(c); return true;
    case 0x83ad7c: fn_0083ad7c(c); return true;
    case 0x83ad81: fn_0083ad81(c); return true;
    case 0x83ad87: fn_0083ad87(c); return true;
    case 0x83ad95: fn_0083ad95(c); return true;
    case 0x83ad9c: fn_0083ad9c(c); return true;
    case 0x83ada8: fn_0083ada8(c); return true;
    case 0x83adaf: fn_0083adaf(c); return true;
    case 0x83adb5: fn_0083adb5(c); return true;
    case 0x83adbd: fn_0083adbd(c); return true;
    case 0x83adca: fn_0083adca(c); return true;
    case 0x83add4: fn_0083add4(c); return true;
    case 0x83ade2: fn_0083ade2(c); return true;
    case 0x83ade7: fn_0083ade7(c); return true;
    case 0x83adf3: fn_0083adf3(c); return true;
    case 0x83ae03: fn_0083ae03(c); return true;
    case 0x83ae0d: fn_0083ae0d(c); return true;
    case 0x83eaa0: fn_0083eaa0(c); return true;
    case 0x83eaaf: fn_0083eaaf(c); return true;
    case 0x83eae0: fn_0083eae0(c); return true;
    case 0x83eae8: fn_0083eae8(c); return true;
    case 0x83eaef: fn_0083eaef(c); return true;
    case 0x83eb02: fn_0083eb02(c); return true;
    case 0x83eb10: fn_0083eb10(c); return true;
    case 0x83eb1a: fn_0083eb1a(c); return true;
    case 0x83eb34: fn_0083eb34(c); return true;
    case 0x83eb3a: fn_0083eb3a(c); return true;
    case 0x83eb4e: fn_0083eb4e(c); return true;
    default: return false;
    }
}
