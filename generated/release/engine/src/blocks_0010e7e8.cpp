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
__attribute__((noinline)) void fn_0050e7e8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadbabcu);  /* 0050e7e8 MOV ECX,dword ptr [0xadbabc] */
    c->r[0] = rd32(c->r[1]);  /* 0050e7ee MOV EAX,dword ptr [ECX] */
    {   /* 0050e7f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e7f2 CALL dword ptr [EAX + 0x90] */
        uint32_t t_ = rd32((c->r[0] + 0x90u));
        c->r[4] -= 4; wr32(c->r[4], 0x50e7f8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50e7f2u; recomp_jump(c, 0x50e7f8u); return;
}
__attribute__((noinline)) void fn_0050e7f8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadbabcu);  /* 0050e7f8 MOV ECX,dword ptr [0xadbabc] */
    {   /* 0050e7fe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad76b4u);  /* 0050e7ff MOV ECX,dword ptr [0xad76b4] */
    {   /* 0050e805 ADD ECX,0x6c */
        uint32_t a_ = c->r[1], b_ = 0x6cu;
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
    {   /* 0050e808 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e80du);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x50e808u; recomp_jump(c, 0x50e80du); return;
}
__attribute__((noinline)) void fn_0050e80d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadbabcu);  /* 0050e80d MOV EDX,dword ptr [0xadbabc] */
    {   /* 0050e813 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e814 PUSH 0xa0e23c */
        uint32_t v_ = 0xa0e23cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7ab4u;  /* 0050e819 MOV ECX,0xad7ab4 */
    {   /* 0050e81e CALL 0x6e3b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e823u);
        recomp_call(c, 0x6e3b90u);
    }
    c->eip = 0x50e81eu; recomp_jump(c, 0x50e823u); return;
}
__attribute__((noinline)) void fn_0050e823(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 0050e823 MOV ECX,dword ptr [0xad76b4] */
    {   /* 0050e829 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e82b PUSH 0xaafb18 */
        uint32_t v_ = 0xaafb18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e830 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e835 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e837 PUSH 0x226 */
        uint32_t v_ = 0x226u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e83c CALL 0x443840 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e841u);
        recomp_call(c, 0x443840u);
    }
    c->eip = 0x50e83cu; recomp_jump(c, 0x50e841u); return;
}
__attribute__((noinline)) void fn_0050e841(X86 *RECOMP_CTX c) {
    {   /* 0050e841 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e842 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x50e847u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x50e842u; recomp_jump(c, 0x50e847u); return;
}
__attribute__((noinline)) void fn_0050e847(X86 *RECOMP_CTX c) {
    {   /* 0050e847 ADD ESP,0x14 */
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
    {   /* 0050e84a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xadbac0u, (uint32_t)(c->r[0]));  /* 0050e84c MOV dword ptr [0xadbac0],EAX */
    if (!c->eflags_zf) { c->eip = 0x50e851u; recomp_jump(c, 0x50e8e0u); return; }  /* 0050e851 JNE 0x50e8e0 */
    c->eip = 0x50e851u; recomp_jump(c, 0x50e857u); return;
}
__attribute__((noinline)) void fn_0050e857(X86 *RECOMP_CTX c) {
    {   /* 0050e857 PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e859 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e85eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x50e859u; recomp_jump(c, 0x50e85eu); return;
}
__attribute__((noinline)) void fn_0050e85e(X86 *RECOMP_CTX c) {
    {   /* 0050e85e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0050e861 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0050e865 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x16u));  /* 0050e867 MOV dword ptr [ESP + 0x10],0x16 */
    if (c->eflags_zf) { c->eip = 0x50e86fu; recomp_jump(c, 0x50e87au); return; }  /* 0050e86f JE 0x50e87a */
    c->eip = 0x50e86fu; recomp_jump(c, 0x50e871u); return;
}
__attribute__((noinline)) void fn_0050e871(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0050e871 MOV ECX,EAX */
    {   /* 0050e873 CALL 0x50d710 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e878u);
        recomp_call(c, 0x50d710u);
    }
    c->eip = 0x50e873u; recomp_jump(c, 0x50e878u); return;
}
__attribute__((noinline)) void fn_0050e878(X86 *RECOMP_CTX c) {
    c->eip = 0x50e878u; recomp_jump(c, 0x50e87cu); return;  /* 0050e878 JMP 0x50e87c */
}
__attribute__((noinline)) void fn_0050e87a(X86 *RECOMP_CTX c) {
    {   /* 0050e87a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x50e87au; recomp_jump(c, 0x50e87cu); return;
}
__attribute__((noinline)) void fn_0050e87c(X86 *RECOMP_CTX c) {
    {   /* 0050e87c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e87e PUSH 0x226 */
        uint32_t v_ = 0x226u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0050e883 MOV ECX,EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0050e885 MOV dword ptr [ESP + 0x18],ESI */
    wr32(0xadbac0u, (uint32_t)(c->r[0]));  /* 0050e889 MOV dword ptr [0xadbac0],EAX */
    {   /* 0050e88e CALL 0x465fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e893u);
        recomp_call(c, 0x465fd0u);
    }
    c->eip = 0x50e88eu; recomp_jump(c, 0x50e893u); return;
}
__attribute__((noinline)) void fn_0050e893(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadbac0u);  /* 0050e893 MOV ECX,dword ptr [0xadbac0] */
    c->r[0] = rd32(c->r[1]);  /* 0050e899 MOV EAX,dword ptr [ECX] */
    {   /* 0050e89b PUSH 0xa0e22c */
        uint32_t v_ = 0xa0e22cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e8a0 CALL dword ptr [EAX + 0xd8] */
        uint32_t t_ = rd32((c->r[0] + 0xd8u));
        c->r[4] -= 4; wr32(c->r[4], 0x50e8a6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50e8a0u; recomp_jump(c, 0x50e8a6u); return;
}
__attribute__((noinline)) void fn_0050e8a6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadbac0u);  /* 0050e8a6 MOV ECX,dword ptr [0xadbac0] */
    c->r[2] = rd32(c->r[1]);  /* 0050e8ac MOV EDX,dword ptr [ECX] */
    {   /* 0050e8ae PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e8b0 CALL dword ptr [EDX + 0x90] */
        uint32_t t_ = rd32((c->r[2] + 0x90u));
        c->r[4] -= 4; wr32(c->r[4], 0x50e8b6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50e8b0u; recomp_jump(c, 0x50e8b6u); return;
}
__attribute__((noinline)) void fn_0050e8b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadbac0u);  /* 0050e8b6 MOV EAX,dword ptr [0xadbac0] */
    c->r[1] = rd32(0xad76b4u);  /* 0050e8bb MOV ECX,dword ptr [0xad76b4] */
    {   /* 0050e8c1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e8c2 ADD ECX,0x6c */
        uint32_t a_ = c->r[1], b_ = 0x6cu;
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
    {   /* 0050e8c5 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e8cau);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x50e8c5u; recomp_jump(c, 0x50e8cau); return;
}
__attribute__((noinline)) void fn_0050e8ca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadbac0u);  /* 0050e8ca MOV ECX,dword ptr [0xadbac0] */
    {   /* 0050e8d0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e8d1 PUSH 0xa0e22c */
        uint32_t v_ = 0xa0e22cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7ab4u;  /* 0050e8d6 MOV ECX,0xad7ab4 */
    {   /* 0050e8db CALL 0x6e3b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e8e0u);
        recomp_call(c, 0x6e3b90u);
    }
    c->eip = 0x50e8dbu; recomp_jump(c, 0x50e8e0u); return;
}
__attribute__((noinline)) void fn_0050e8e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 0050e8e0 MOV ECX,dword ptr [0xad76b4] */
    {   /* 0050e8e6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e8e8 PUSH 0xaafb18 */
        uint32_t v_ = 0xaafb18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e8ed PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e8f2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e8f4 PUSH 0x227 */
        uint32_t v_ = 0x227u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e8f9 CALL 0x443840 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e8feu);
        recomp_call(c, 0x443840u);
    }
    c->eip = 0x50e8f9u; recomp_jump(c, 0x50e8feu); return;
}
__attribute__((noinline)) void fn_0050e8fe(X86 *RECOMP_CTX c) {
    {   /* 0050e8fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e8ff CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x50e904u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x50e8ffu; recomp_jump(c, 0x50e904u); return;
}
__attribute__((noinline)) void fn_0050e904(X86 *RECOMP_CTX c) {
    {   /* 0050e904 ADD ESP,0x14 */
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
    {   /* 0050e907 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xadbac4u, (uint32_t)(c->r[0]));  /* 0050e909 MOV dword ptr [0xadbac4],EAX */
    if (!c->eflags_zf) { c->eip = 0x50e90eu; recomp_jump(c, 0x50e99eu); return; }  /* 0050e90e JNE 0x50e99e */
    c->eip = 0x50e90eu; recomp_jump(c, 0x50e914u); return;
}
__attribute__((noinline)) void fn_0050e914(X86 *RECOMP_CTX c) {
    {   /* 0050e914 PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e916 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e91bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x50e916u; recomp_jump(c, 0x50e91bu); return;
}
__attribute__((noinline)) void fn_0050e91b(X86 *RECOMP_CTX c) {
    {   /* 0050e91b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0050e91e MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0050e922 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x17u));  /* 0050e924 MOV dword ptr [ESP + 0x10],0x17 */
    if (c->eflags_zf) { c->eip = 0x50e92cu; recomp_jump(c, 0x50e937u); return; }  /* 0050e92c JE 0x50e937 */
    c->eip = 0x50e92cu; recomp_jump(c, 0x50e92eu); return;
}
__attribute__((noinline)) void fn_0050e92e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0050e92e MOV ECX,EAX */
    {   /* 0050e930 CALL 0x50d710 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e935u);
        recomp_call(c, 0x50d710u);
    }
    c->eip = 0x50e930u; recomp_jump(c, 0x50e935u); return;
}
__attribute__((noinline)) void fn_0050e935(X86 *RECOMP_CTX c) {
    c->eip = 0x50e935u; recomp_jump(c, 0x50e939u); return;  /* 0050e935 JMP 0x50e939 */
}
__attribute__((noinline)) void fn_0050e937(X86 *RECOMP_CTX c) {
    {   /* 0050e937 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x50e937u; recomp_jump(c, 0x50e939u); return;
}
__attribute__((noinline)) void fn_0050e939(X86 *RECOMP_CTX c) {
    {   /* 0050e939 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e93b PUSH 0x227 */
        uint32_t v_ = 0x227u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0050e940 MOV ECX,EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0050e942 MOV dword ptr [ESP + 0x18],ESI */
    wr32(0xadbac4u, (uint32_t)(c->r[0]));  /* 0050e946 MOV dword ptr [0xadbac4],EAX */
    {   /* 0050e94b CALL 0x465fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e950u);
        recomp_call(c, 0x465fd0u);
    }
    c->eip = 0x50e94bu; recomp_jump(c, 0x50e950u); return;
}
__attribute__((noinline)) void fn_0050e950(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadbac4u);  /* 0050e950 MOV ECX,dword ptr [0xadbac4] */
    c->r[2] = rd32(c->r[1]);  /* 0050e956 MOV EDX,dword ptr [ECX] */
    {   /* 0050e958 PUSH 0xa0e21c */
        uint32_t v_ = 0xa0e21cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e95d CALL dword ptr [EDX + 0xd8] */
        uint32_t t_ = rd32((c->r[2] + 0xd8u));
        c->r[4] -= 4; wr32(c->r[4], 0x50e963u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50e95du; recomp_jump(c, 0x50e963u); return;
}
__attribute__((noinline)) void fn_0050e963(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadbac4u);  /* 0050e963 MOV ECX,dword ptr [0xadbac4] */
    c->r[0] = rd32(c->r[1]);  /* 0050e969 MOV EAX,dword ptr [ECX] */
    {   /* 0050e96b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e96d CALL dword ptr [EAX + 0x90] */
        uint32_t t_ = rd32((c->r[0] + 0x90u));
        c->r[4] -= 4; wr32(c->r[4], 0x50e973u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50e96du; recomp_jump(c, 0x50e973u); return;
}
__attribute__((noinline)) void fn_0050e973(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadbac4u);  /* 0050e973 MOV ECX,dword ptr [0xadbac4] */
    {   /* 0050e979 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad76b4u);  /* 0050e97a MOV ECX,dword ptr [0xad76b4] */
    {   /* 0050e980 ADD ECX,0x6c */
        uint32_t a_ = c->r[1], b_ = 0x6cu;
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
    {   /* 0050e983 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e988u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x50e983u; recomp_jump(c, 0x50e988u); return;
}
__attribute__((noinline)) void fn_0050e988(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadbac4u);  /* 0050e988 MOV EDX,dword ptr [0xadbac4] */
    {   /* 0050e98e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e98f PUSH 0xa0e21c */
        uint32_t v_ = 0xa0e21cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7ab4u;  /* 0050e994 MOV ECX,0xad7ab4 */
    {   /* 0050e999 CALL 0x6e3b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e99eu);
        recomp_call(c, 0x6e3b90u);
    }
    c->eip = 0x50e999u; recomp_jump(c, 0x50e99eu); return;
}
__attribute__((noinline)) void fn_0050e99e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 0050e99e MOV ECX,dword ptr [0xad76b4] */
    {   /* 0050e9a4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e9a6 PUSH 0xaafb18 */
        uint32_t v_ = 0xaafb18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e9ab PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e9b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e9b2 PUSH 0x224 */
        uint32_t v_ = 0x224u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e9b7 CALL 0x443840 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e9bcu);
        recomp_call(c, 0x443840u);
    }
    c->eip = 0x50e9b7u; recomp_jump(c, 0x50e9bcu); return;
}
__attribute__((noinline)) void fn_0050e9bc(X86 *RECOMP_CTX c) {
    {   /* 0050e9bc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e9bd CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x50e9c2u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x50e9bdu; recomp_jump(c, 0x50e9c2u); return;
}
__attribute__((noinline)) void fn_0050e9c2(X86 *RECOMP_CTX c) {
    {   /* 0050e9c2 ADD ESP,0x14 */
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
    {   /* 0050e9c5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xadbac8u, (uint32_t)(c->r[0]));  /* 0050e9c7 MOV dword ptr [0xadbac8],EAX */
    if (!c->eflags_zf) { c->eip = 0x50e9ccu; recomp_jump(c, 0x50ea5bu); return; }  /* 0050e9cc JNE 0x50ea5b */
    c->eip = 0x50e9ccu; recomp_jump(c, 0x50e9d2u); return;
}
__attribute__((noinline)) void fn_0050e9d2(X86 *RECOMP_CTX c) {
    {   /* 0050e9d2 PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e9d4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e9d9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x50e9d4u; recomp_jump(c, 0x50e9d9u); return;
}
__attribute__((noinline)) void fn_0050e9d9(X86 *RECOMP_CTX c) {
    {   /* 0050e9d9 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0050e9dc MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0050e9e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x18u));  /* 0050e9e2 MOV dword ptr [ESP + 0x10],0x18 */
    if (c->eflags_zf) { c->eip = 0x50e9eau; recomp_jump(c, 0x50e9f5u); return; }  /* 0050e9ea JE 0x50e9f5 */
    c->eip = 0x50e9eau; recomp_jump(c, 0x50e9ecu); return;
}
__attribute__((noinline)) void fn_0050e9ec(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0050e9ec MOV ECX,EAX */
    {   /* 0050e9ee CALL 0x50d710 */
        c->r[4] -= 4; wr32(c->r[4], 0x50e9f3u);
        recomp_call(c, 0x50d710u);
    }
    c->eip = 0x50e9eeu; recomp_jump(c, 0x50e9f3u); return;
}
__attribute__((noinline)) void fn_0050e9f3(X86 *RECOMP_CTX c) {
    c->eip = 0x50e9f3u; recomp_jump(c, 0x50e9f7u); return;  /* 0050e9f3 JMP 0x50e9f7 */
}
__attribute__((noinline)) void fn_0050e9f5(X86 *RECOMP_CTX c) {
    {   /* 0050e9f5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x50e9f5u; recomp_jump(c, 0x50e9f7u); return;
}
__attribute__((noinline)) void fn_0050e9f7(X86 *RECOMP_CTX c) {
    {   /* 0050e9f7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050e9f9 PUSH 0x224 */
        uint32_t v_ = 0x224u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0050e9fe MOV ECX,EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0050ea00 MOV dword ptr [ESP + 0x18],ESI */
    wr32(0xadbac8u, (uint32_t)(c->r[0]));  /* 0050ea04 MOV dword ptr [0xadbac8],EAX */
    {   /* 0050ea09 CALL 0x465fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ea0eu);
        recomp_call(c, 0x465fd0u);
    }
    c->eip = 0x50ea09u; recomp_jump(c, 0x50ea0eu); return;
}
__attribute__((noinline)) void fn_0050ea0e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadbac8u);  /* 0050ea0e MOV ECX,dword ptr [0xadbac8] */
    c->r[0] = rd32(c->r[1]);  /* 0050ea14 MOV EAX,dword ptr [ECX] */
    {   /* 0050ea16 PUSH 0xa0e20c */
        uint32_t v_ = 0xa0e20cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ea1b CALL dword ptr [EAX + 0xd8] */
        uint32_t t_ = rd32((c->r[0] + 0xd8u));
        c->r[4] -= 4; wr32(c->r[4], 0x50ea21u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50ea1bu; recomp_jump(c, 0x50ea21u); return;
}
__attribute__((noinline)) void fn_0050ea21(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadbac8u);  /* 0050ea21 MOV ECX,dword ptr [0xadbac8] */
    c->r[2] = rd32(c->r[1]);  /* 0050ea27 MOV EDX,dword ptr [ECX] */
    {   /* 0050ea29 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ea2b CALL dword ptr [EDX + 0x90] */
        uint32_t t_ = rd32((c->r[2] + 0x90u));
        c->r[4] -= 4; wr32(c->r[4], 0x50ea31u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50ea2bu; recomp_jump(c, 0x50ea31u); return;
}
__attribute__((noinline)) void fn_0050ea31(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadbac8u);  /* 0050ea31 MOV EAX,dword ptr [0xadbac8] */
    c->r[1] = rd32(0xad76b4u);  /* 0050ea36 MOV ECX,dword ptr [0xad76b4] */
    {   /* 0050ea3c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ea3d ADD ECX,0x6c */
        uint32_t a_ = c->r[1], b_ = 0x6cu;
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
    {   /* 0050ea40 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ea45u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x50ea40u; recomp_jump(c, 0x50ea45u); return;
}
__attribute__((noinline)) void fn_0050ea45(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadbac8u);  /* 0050ea45 MOV ECX,dword ptr [0xadbac8] */
    {   /* 0050ea4b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ea4c PUSH 0xa0e20c */
        uint32_t v_ = 0xa0e20cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7ab4u;  /* 0050ea51 MOV ECX,0xad7ab4 */
    {   /* 0050ea56 CALL 0x6e3b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ea5bu);
        recomp_call(c, 0x6e3b90u);
    }
    c->eip = 0x50ea56u; recomp_jump(c, 0x50ea5bu); return;
}
__attribute__((noinline)) void fn_0050ea5b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0050ea5b MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0050ea5f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0050ea60 MOV dword ptr FS:[0x0],ECX */
    {   /* 0050ea67 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050ea6a RET */
}
__attribute__((noinline)) void fn_0050ea70(X86 *RECOMP_CTX c) {
    c->eip = 0x50ea70u; recomp_jump(c, 0x4646e0u); return;  /* 0050ea70 JMP 0x4646e0 */
}
__attribute__((noinline)) void fn_0050ea80(X86 *RECOMP_CTX c) {
    {   /* 0050ea80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0050ea81 MOV ESI,ECX */
    {   /* 0050ea83 CALL 0x465060 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ea88u);
        recomp_call(c, 0x465060u);
    }
    c->eip = 0x50ea83u; recomp_jump(c, 0x50ea88u); return;
}
__attribute__((noinline)) void fn_0050ea88(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x18u);  /* 0050ea88 LEA ECX,dword ptr [ESI + 0x18] */
    {   /* 0050ea8b CALL 0x4662b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ea90u);
        recomp_call(c, 0x4662b0u);
    }
    c->eip = 0x50ea8bu; recomp_jump(c, 0x50ea90u); return;
}
__attribute__((noinline)) void fn_0050ea90(X86 *RECOMP_CTX c) {
    {   /* 0050ea90 PUSH 0x4e4f4349 */
        uint32_t v_ = 0x4e4f4349u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x24u);  /* 0050ea95 LEA ECX,dword ptr [ESI + 0x24] */
    {   /* 0050ea98 CALL 0x469510 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ea9du);
        recomp_call(c, 0x469510u);
    }
    c->eip = 0x50ea98u; recomp_jump(c, 0x50ea9du); return;
}
__attribute__((noinline)) void fn_0050ea9d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x30u);  /* 0050ea9d LEA ECX,dword ptr [ESI + 0x30] */
    {   /* 0050eaa0 CALL 0x464100 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eaa5u);
        recomp_call(c, 0x464100u);
    }
    c->eip = 0x50eaa0u; recomp_jump(c, 0x50eaa5u); return;
}
__attribute__((noinline)) void fn_0050eaa5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x38u);  /* 0050eaa5 LEA ECX,dword ptr [ESI + 0x38] */
    {   /* 0050eaa8 CALL 0x468b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eaadu);
        recomp_call(c, 0x468b10u);
    }
    c->eip = 0x50eaa8u; recomp_jump(c, 0x50eaadu); return;
}
__attribute__((noinline)) void fn_0050eaad(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0050eaad MOV ECX,ESI */
    {   /* 0050eaaf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x50eab0u; recomp_jump(c, 0x4650c0u); return;  /* 0050eab0 JMP 0x4650c0 */
}
__attribute__((noinline)) void fn_0050eac0(X86 *RECOMP_CTX c) {
    {   /* 0050eac0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0050eac1 MOV EBP,ESP */
    {   /* 0050eac3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0050eac4 MOV EBX,dword ptr [EBP + 0x8] */
    {   /* 0050eac7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eac8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0050eac9 MOV EDI,ECX */
    {   /* 0050eacb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0050eacc MOV ECX,EBX */
    {   /* 0050eace CALL 0x44be60 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ead3u);
        recomp_call(c, 0x44be60u);
    }
    c->eip = 0x50eaceu; recomp_jump(c, 0x50ead3u); return;
}
__attribute__((noinline)) void fn_0050ead3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0050ead3 MOV ECX,EBX */
    {   /* 0050ead5 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eadau);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x50ead5u; recomp_jump(c, 0x50eadau); return;
}
__attribute__((noinline)) void fn_0050eada(X86 *RECOMP_CTX c) {
    {   /* 0050eada CMP EAX,0x4c4c5546 */
        uint32_t a_ = c->r[0], b_ = 0x4c4c5546u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x50eadfu; recomp_jump(c, 0x50eb58u); return; }  /* 0050eadf JG 0x50eb58 */
    c->eip = 0x50eadfu; recomp_jump(c, 0x50eae1u); return;
}
__attribute__((noinline)) void fn_0050eae1(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x50eae1u; recomp_jump(c, 0x50eb3du); return; }  /* 0050eae1 JE 0x50eb3d */
    c->eip = 0x50eae1u; recomp_jump(c, 0x50eae3u); return;
}
__attribute__((noinline)) void fn_0050eae3(X86 *RECOMP_CTX c) {
    {   /* 0050eae3 CMP EAX,0x43534544 */
        uint32_t a_ = c->r[0], b_ = 0x43534544u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50eae8u; recomp_jump(c, 0x50eb22u); return; }  /* 0050eae8 JE 0x50eb22 */
    c->eip = 0x50eae8u; recomp_jump(c, 0x50eaeau); return;
}
__attribute__((noinline)) void fn_0050eaea(X86 *RECOMP_CTX c) {
    {   /* 0050eaea CMP EAX,0x44494445 */
        uint32_t a_ = c->r[0], b_ = 0x44494445u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50eaefu; recomp_jump(c, 0x50eb9bu); return; }  /* 0050eaef JNE 0x50eb9b */
    c->eip = 0x50eaefu; recomp_jump(c, 0x50eaf5u); return;
}
__attribute__((noinline)) void fn_0050eaf5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x254u));  /* 0050eaf5 MOV EAX,dword ptr [EBX + 0x254] */
    {   /* 0050eafb ADD EAX,0x3 */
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
    {   /* 0050eafe AND EAX,0xfffffffc */
        uint32_t r_ = (c->r[0] & 0xfffffffcu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050eb01 CALL 0x9620e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eb06u);
        recomp_call(c, 0x9620e0u);
    }
    c->eip = 0x50eb01u; recomp_jump(c, 0x50eb06u); return;
}
__attribute__((noinline)) void fn_0050eb06(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[4];  /* 0050eb06 MOV ESI,ESP */
    {   /* 0050eb08 PUSH 0x200 */
        uint32_t v_ = 0x200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eb0d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0050eb0e MOV ECX,EBX */
    {   /* 0050eb10 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eb15u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x50eb10u; recomp_jump(c, 0x50eb15u); return;
}
__attribute__((noinline)) void fn_0050eb15(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0050eb15 MOV EAX,dword ptr [EDI] */
    {   /* 0050eb17 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0050eb18 MOV ECX,EDI */
    {   /* 0050eb1a CALL dword ptr [EAX + 0xd8] */
        uint32_t t_ = rd32((c->r[0] + 0xd8u));
        c->r[4] -= 4; wr32(c->r[4], 0x50eb20u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50eb1au; recomp_jump(c, 0x50eb20u); return;
}
__attribute__((noinline)) void fn_0050eb20(X86 *RECOMP_CTX c) {
    c->eip = 0x50eb20u; recomp_jump(c, 0x50eb9bu); return;  /* 0050eb20 JMP 0x50eb9b */
}
__attribute__((noinline)) void fn_0050eb22(X86 *RECOMP_CTX c) {
    {   /* 0050eb22 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50eb24u; recomp_jump(c, 0x50eb32u); return; }  /* 0050eb24 JE 0x50eb32 */
    c->eip = 0x50eb24u; recomp_jump(c, 0x50eb26u); return;
}
__attribute__((noinline)) void fn_0050eb26(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x30u);  /* 0050eb26 LEA EAX,dword ptr [EDI + 0x30] */
    {   /* 0050eb29 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eb2a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eb2b CALL 0x463f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eb30u);
        recomp_call(c, 0x463f30u);
    }
    c->eip = 0x50eb2bu; recomp_jump(c, 0x50eb30u); return;
}
__attribute__((noinline)) void fn_0050eb30(X86 *RECOMP_CTX c) {
    c->eip = 0x50eb30u; recomp_jump(c, 0x50eb98u); return;  /* 0050eb30 JMP 0x50eb98 */
}
__attribute__((noinline)) void fn_0050eb32(X86 *RECOMP_CTX c) {
    {   /* 0050eb32 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050eb34 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eb35 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eb36 CALL 0x463f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eb3bu);
        recomp_call(c, 0x463f30u);
    }
    c->eip = 0x50eb36u; recomp_jump(c, 0x50eb3bu); return;
}
__attribute__((noinline)) void fn_0050eb3b(X86 *RECOMP_CTX c) {
    c->eip = 0x50eb3bu; recomp_jump(c, 0x50eb98u); return;  /* 0050eb3b JMP 0x50eb98 */
}
__attribute__((noinline)) void fn_0050eb3d(X86 *RECOMP_CTX c) {
    {   /* 0050eb3d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50eb3fu; recomp_jump(c, 0x50eb4du); return; }  /* 0050eb3f JE 0x50eb4d */
    c->eip = 0x50eb3fu; recomp_jump(c, 0x50eb41u); return;
}
__attribute__((noinline)) void fn_0050eb41(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x18u);  /* 0050eb41 LEA EAX,dword ptr [EDI + 0x18] */
    {   /* 0050eb44 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eb45 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eb46 CALL 0x466420 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eb4bu);
        recomp_call(c, 0x466420u);
    }
    c->eip = 0x50eb46u; recomp_jump(c, 0x50eb4bu); return;
}
__attribute__((noinline)) void fn_0050eb4b(X86 *RECOMP_CTX c) {
    c->eip = 0x50eb4bu; recomp_jump(c, 0x50eb98u); return;  /* 0050eb4b JMP 0x50eb98 */
}
__attribute__((noinline)) void fn_0050eb4d(X86 *RECOMP_CTX c) {
    {   /* 0050eb4d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050eb4f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eb50 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eb51 CALL 0x466420 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eb56u);
        recomp_call(c, 0x466420u);
    }
    c->eip = 0x50eb51u; recomp_jump(c, 0x50eb56u); return;
}
__attribute__((noinline)) void fn_0050eb56(X86 *RECOMP_CTX c) {
    c->eip = 0x50eb56u; recomp_jump(c, 0x50eb98u); return;  /* 0050eb56 JMP 0x50eb98 */
}
__attribute__((noinline)) void fn_0050eb58(X86 *RECOMP_CTX c) {
    {   /* 0050eb58 CMP EAX,0x4e4f4349 */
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
    if (c->eflags_zf) { c->eip = 0x50eb5du; recomp_jump(c, 0x50eb86u); return; }  /* 0050eb5d JE 0x50eb86 */
    c->eip = 0x50eb5du; recomp_jump(c, 0x50eb5fu); return;
}
__attribute__((noinline)) void fn_0050eb5f(X86 *RECOMP_CTX c) {
    {   /* 0050eb5f CMP EAX,0x4f4c5053 */
        uint32_t a_ = c->r[0], b_ = 0x4f4c5053u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50eb64u; recomp_jump(c, 0x50eb9bu); return; }  /* 0050eb64 JNE 0x50eb9b */
    c->eip = 0x50eb64u; recomp_jump(c, 0x50eb66u); return;
}
__attribute__((noinline)) void fn_0050eb66(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x8u);  /* 0050eb66 LEA ECX,dword ptr [EBP + 0x8] */
    {   /* 0050eb69 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0050eb6a MOV ECX,EBX */
    wr32((c->r[5] + 0x8u), (uint32_t)(0x0u));  /* 0050eb6c MOV dword ptr [EBP + 0x8],0x0 */
    {   /* 0050eb73 CALL 0x44bcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eb78u);
        recomp_call(c, 0x44bcf0u);
    }
    c->eip = 0x50eb73u; recomp_jump(c, 0x50eb78u); return;
}
__attribute__((noinline)) void fn_0050eb78(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0050eb78 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0050eb7b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x38u);  /* 0050eb7c LEA ECX,dword ptr [EDI + 0x38] */
    {   /* 0050eb7f CALL 0x468a80 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eb84u);
        recomp_call(c, 0x468a80u);
    }
    c->eip = 0x50eb7fu; recomp_jump(c, 0x50eb84u); return;
}
__attribute__((noinline)) void fn_0050eb84(X86 *RECOMP_CTX c) {
    c->eip = 0x50eb84u; recomp_jump(c, 0x50eb9bu); return;  /* 0050eb84 JMP 0x50eb9b */
}
__attribute__((noinline)) void fn_0050eb86(X86 *RECOMP_CTX c) {
    {   /* 0050eb86 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50eb88u; recomp_jump(c, 0x50eb8fu); return; }  /* 0050eb88 JE 0x50eb8f */
    c->eip = 0x50eb88u; recomp_jump(c, 0x50eb8au); return;
}
__attribute__((noinline)) void fn_0050eb8a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x24u);  /* 0050eb8a LEA EAX,dword ptr [EDI + 0x24] */
    c->eip = 0x50eb8du; recomp_jump(c, 0x50eb91u); return;  /* 0050eb8d JMP 0x50eb91 */
}
__attribute__((noinline)) void fn_0050eb8f(X86 *RECOMP_CTX c) {
    {   /* 0050eb8f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x50eb8fu; recomp_jump(c, 0x50eb91u); return;
}
__attribute__((noinline)) void fn_0050eb91(X86 *RECOMP_CTX c) {
    {   /* 0050eb91 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eb92 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eb93 CALL 0x4696b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eb98u);
        recomp_call(c, 0x4696b0u);
    }
    c->eip = 0x50eb93u; recomp_jump(c, 0x50eb98u); return;
}
__attribute__((noinline)) void fn_0050eb98(X86 *RECOMP_CTX c) {
    {   /* 0050eb98 ADD ESP,0x8 */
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
    c->eip = 0x50eb98u; recomp_jump(c, 0x50eb9bu); return;
}
__attribute__((noinline)) void fn_0050eb9b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0050eb9b MOV ECX,EBX */
    {   /* 0050eb9d CALL 0x44abf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eba2u);
        recomp_call(c, 0x44abf0u);
    }
    c->eip = 0x50eb9du; recomp_jump(c, 0x50eba2u); return;
}
__attribute__((noinline)) void fn_0050eba2(X86 *RECOMP_CTX c) {
    {   /* 0050eba2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50eba4u; recomp_jump(c, 0x50ead3u); return; }  /* 0050eba4 JNE 0x50ead3 */
    c->eip = 0x50eba4u; recomp_jump(c, 0x50ebaau); return;
}
__attribute__((noinline)) void fn_0050ebaa(X86 *RECOMP_CTX c) {
    {   /* 0050ebaa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0050ebac MOV ECX,EDI */
    {   /* 0050ebae CALL 0x464b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ebb3u);
        recomp_call(c, 0x464b10u);
    }
    c->eip = 0x50ebaeu; recomp_jump(c, 0x50ebb3u); return;
}
__attribute__((noinline)) void fn_0050ebb3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050ebb3 MOV AL,0x1 */
    c->r[4] = (c->r[5] + 0xfffffff4u);  /* 0050ebb5 LEA ESP,dword ptr [EBP + -0xc] */
    {   /* 0050ebb8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050ebb9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050ebba POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0050ebbb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050ebbc RET 0x4 */
}
__attribute__((noinline)) void fn_0050ebc0(X86 *RECOMP_CTX c) {
    {   /* 0050ebc0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ebc1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0050ebc2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0050ebc6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ebc8 PUSH 0xab19ac */
        uint32_t v_ = 0xab19acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ebcd PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ebd2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ebd4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0050ebd5 MOV ESI,ECX */
    {   /* 0050ebd7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x50ebdcu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x50ebd7u; recomp_jump(c, 0x50ebdcu); return;
}
__attribute__((noinline)) void fn_0050ebdc(X86 *RECOMP_CTX c) {
    {   /* 0050ebdc ADD ESP,0x14 */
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
    {   /* 0050ebdf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50ebe1u; recomp_jump(c, 0x50ebebu); return; }  /* 0050ebe1 JE 0x50ebeb */
    c->eip = 0x50ebe1u; recomp_jump(c, 0x50ebe3u); return;
}
__attribute__((noinline)) void fn_0050ebe3(X86 *RECOMP_CTX c) {
    {   /* 0050ebe3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050ebe4 MOV ECX,ESI */
    {   /* 0050ebe6 CALL 0x464d10 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ebebu);
        recomp_call(c, 0x464d10u);
    }
    c->eip = 0x50ebe6u; recomp_jump(c, 0x50ebebu); return;
}
__attribute__((noinline)) void fn_0050ebeb(X86 *RECOMP_CTX c) {
    {   /* 0050ebeb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050ebec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050ebed RET 0x4 */
}
__attribute__((noinline)) void fn_0050ebf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0050ebf0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0050ebf4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ebf5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ebf7 PUSH 0xab19ac */
        uint32_t v_ = 0xab19acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ebfc PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ec01 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ec03 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0050ec04 MOV ESI,ECX */
    {   /* 0050ec06 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x50ec0bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x50ec06u; recomp_jump(c, 0x50ec0bu); return;
}
__attribute__((noinline)) void fn_0050ec0b(X86 *RECOMP_CTX c) {
    {   /* 0050ec0b ADD ESP,0x14 */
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
    {   /* 0050ec0e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50ec10u; recomp_jump(c, 0x50ec18u); return; }  /* 0050ec10 JNE 0x50ec18 */
    c->eip = 0x50ec10u; recomp_jump(c, 0x50ec12u); return;
}
__attribute__((noinline)) void fn_0050ec12(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050ec12 MOV AL,0x1 */
    {   /* 0050ec14 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050ec15 RET 0x4 */
}
__attribute__((noinline)) void fn_0050ec18(X86 *RECOMP_CTX c) {
    {   /* 0050ec18 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050ec19 MOV ECX,ESI */
    {   /* 0050ec1b CALL 0x464dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ec20u);
        recomp_call(c, 0x464dc0u);
    }
    c->eip = 0x50ec1bu; recomp_jump(c, 0x50ec20u); return;
}
__attribute__((noinline)) void fn_0050ec20(X86 *RECOMP_CTX c) {
    {   /* 0050ec20 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0050ec22 SETNE AL */
    {   /* 0050ec25 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050ec26 RET 0x4 */
}
__attribute__((noinline)) void fn_0050ec30(X86 *RECOMP_CTX c) {
    {   /* 0050ec30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0050ec31 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0050ec33 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0x3u);  /* 0050ec36 SHR EAX,0x3 */
    {   /* 0050ec39 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50ec3bu; recomp_jump(c, 0x50ec4fu); return; }  /* 0050ec3b JNE 0x50ec4f */
    c->eip = 0x50ec3bu; recomp_jump(c, 0x50ec3du); return;
}
__attribute__((noinline)) void fn_0050ec3d(X86 *RECOMP_CTX c) {
    {   /* 0050ec3d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x38u);  /* 0050ec3e LEA ECX,dword ptr [ESI + 0x38] */
    {   /* 0050ec41 CALL 0x469200 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ec46u);
        recomp_call(c, 0x469200u);
    }
    c->eip = 0x50ec41u; recomp_jump(c, 0x50ec46u); return;
}
__attribute__((noinline)) void fn_0050ec46(X86 *RECOMP_CTX c) {
    {   /* 0050ec46 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050ec48 MOV ECX,ESI */
    {   /* 0050ec4a CALL 0x464b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ec4fu);
        recomp_call(c, 0x464b10u);
    }
    c->eip = 0x50ec4au; recomp_jump(c, 0x50ec4fu); return;
}
__attribute__((noinline)) void fn_0050ec4f(X86 *RECOMP_CTX c) {
    {   /* 0050ec4f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050ec50 RET */
}
__attribute__((noinline)) void fn_0050ec60(X86 *RECOMP_CTX c) {
    {   /* 0050ec60 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ec62 PUSH 0x97c63d */
        uint32_t v_ = 0x97c63du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0050ec67 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0050ec6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0050ec6e MOV dword ptr FS:[0x0],ESP */
    {   /* 0050ec75 SUB ESP,0x10 */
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
    {   /* 0050ec78 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ec79 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0050ec7a MOV ESI,ECX */
    {   /* 0050ec7c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x24u);  /* 0050ec7d LEA EDI,dword ptr [ESI + 0x24] */
    c->r[3] = (c->r[6] + 0x38u);  /* 0050ec80 LEA EBX,dword ptr [ESI + 0x38] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0050ec83 MOV dword ptr [ESP + 0x18],ESI */
    wr32(c->r[6], (uint32_t)(0xa0e474u));  /* 0050ec87 MOV dword ptr [ESI],0xa0e474 */
    wr32((c->r[6] + 0x18u), (uint32_t)(0xa0e460u));  /* 0050ec8d MOV dword ptr [ESI + 0x18],0xa0e460 */
    wr32(c->r[7], (uint32_t)(0xa0e444u));  /* 0050ec94 MOV dword ptr [EDI],0xa0e444 */
    wr32((c->r[6] + 0x30u), (uint32_t)(0xa0e42cu));  /* 0050ec9a MOV dword ptr [ESI + 0x30],0xa0e42c */
    wr32(c->r[3], (uint32_t)(0xa0e40cu));  /* 0050eca1 MOV dword ptr [EBX],0xa0e40c */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3u));  /* 0050eca7 MOV dword ptr [ESP + 0x24],0x3 */
    {   /* 0050ecaf CALL 0x465820 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ecb4u);
        recomp_call(c, 0x465820u);
    }
    c->eip = 0x50ecafu; recomp_jump(c, 0x50ecb4u); return;
}
__attribute__((noinline)) void fn_0050ecb4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0050ecb4 MOV ECX,EBX */
    wr8((c->r[4] + 0x24u), (uint8_t)(0x2u));  /* 0050ecb6 MOV byte ptr [ESP + 0x24],0x2 */
    {   /* 0050ecbb CALL 0x468900 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ecc0u);
        recomp_call(c, 0x468900u);
    }
    c->eip = 0x50ecbbu; recomp_jump(c, 0x50ecc0u); return;
}
__attribute__((noinline)) void fn_0050ecc0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0050ecc0 MOV ECX,EDI */
    wr8((c->r[4] + 0x24u), (uint8_t)(0x1u));  /* 0050ecc2 MOV byte ptr [ESP + 0x24],0x1 */
    {   /* 0050ecc7 CALL 0x469860 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ecccu);
        recomp_call(c, 0x469860u);
    }
    c->eip = 0x50ecc7u; recomp_jump(c, 0x50ecccu); return;
}
__attribute__((noinline)) void fn_0050eccc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0050eccc MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0050eccf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ecd0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ecd5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x50ecd0u; recomp_jump(c, 0x50ecd5u); return;
}
__attribute__((noinline)) void fn_0050ecd5(X86 *RECOMP_CTX c) {
    {   /* 0050ecd5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050ecd7 ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 0050ecda MOV ECX,ESI */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 0050ecdc MOV dword ptr [ESI + 0x1c],EAX */
    wr16((c->r[6] + 0x22u), (uint16_t)((uint16_t)c->r[0]));  /* 0050ecdf MOV word ptr [ESI + 0x22],AX */
    wr16((c->r[6] + 0x20u), (uint16_t)((uint16_t)c->r[0]));  /* 0050ece3 MOV word ptr [ESI + 0x20],AX */
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 0050ece7 MOV dword ptr [ESP + 0x24],0xffffffff */
    {   /* 0050ecef CALL 0x465dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ecf4u);
        recomp_call(c, 0x465dd0u);
    }
    c->eip = 0x50ecefu; recomp_jump(c, 0x50ecf4u); return;
}
__attribute__((noinline)) void fn_0050ecf4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0050ecf4 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0050ecf8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050ecf9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050ecfa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0050ecfb MOV dword ptr FS:[0x0],ECX */
    {   /* 0050ed02 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050ed05 RET */
}
__attribute__((noinline)) void fn_0050ed10(X86 *RECOMP_CTX c) {
    {   /* 0050ed10 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ed12 PUSH 0x97c679 */
        uint32_t v_ = 0x97c679u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0050ed17 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0050ed1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0050ed1e MOV dword ptr FS:[0x0],ESP */
    {   /* 0050ed25 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ed26 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ed27 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ed28 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0050ed29 MOV ESI,ECX */
    {   /* 0050ed2b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0050ed2c MOV dword ptr [ESP + 0x10],ESI */
    {   /* 0050ed30 CALL 0x466120 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ed35u);
        recomp_call(c, 0x466120u);
    }
    c->eip = 0x50ed30u; recomp_jump(c, 0x50ed35u); return;
}
__attribute__((noinline)) void fn_0050ed35(X86 *RECOMP_CTX c) {
    {   /* 0050ed35 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x18u), (uint32_t)(0x9ee240u));  /* 0050ed37 MOV dword ptr [ESI + 0x18],0x9ee240 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0050ed3e MOV dword ptr [ESP + 0x1c],EAX */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 0050ed42 MOV dword ptr [ESI + 0x1c],EAX */
    wr16((c->r[6] + 0x20u), (uint16_t)((uint16_t)c->r[0]));  /* 0050ed45 MOV word ptr [ESI + 0x20],AX */
    wr16((c->r[6] + 0x22u), (uint16_t)((uint16_t)c->r[0]));  /* 0050ed49 MOV word ptr [ESI + 0x22],AX */
    c->r[7] = (c->r[6] + 0x24u);  /* 0050ed4d LEA EDI,dword ptr [ESI + 0x24] */
    c->r[1] = c->r[7];  /* 0050ed50 MOV ECX,EDI */
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x1u));  /* 0050ed52 MOV byte ptr [ESP + 0x1c],0x1 */
    {   /* 0050ed57 CALL 0x469800 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ed5cu);
        recomp_call(c, 0x469800u);
    }
    c->eip = 0x50ed57u; recomp_jump(c, 0x50ed5cu); return;
}
__attribute__((noinline)) void fn_0050ed5c(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[6] + 0x30u);  /* 0050ed5c LEA EBX,dword ptr [ESI + 0x30] */
    c->r[1] = c->r[3];  /* 0050ed5f MOV ECX,EBX */
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x2u));  /* 0050ed61 MOV byte ptr [ESP + 0x1c],0x2 */
    {   /* 0050ed66 CALL 0x464260 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ed6bu);
        recomp_call(c, 0x464260u);
    }
    c->eip = 0x50ed66u; recomp_jump(c, 0x50ed6bu); return;
}
__attribute__((noinline)) void fn_0050ed6b(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[6] + 0x38u);  /* 0050ed6b LEA EBP,dword ptr [ESI + 0x38] */
    c->r[1] = c->r[5];  /* 0050ed6e MOV ECX,EBP */
    {   /* 0050ed70 CALL 0x468930 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ed75u);
        recomp_call(c, 0x468930u);
    }
    c->eip = 0x50ed70u; recomp_jump(c, 0x50ed75u); return;
}
__attribute__((noinline)) void fn_0050ed75(X86 *RECOMP_CTX c) {
    {   /* 0050ed75 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050ed77 MOV ECX,ESI */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x3u));  /* 0050ed79 MOV byte ptr [ESP + 0x20],0x3 */
    wr32(c->r[6], (uint32_t)(0xa0e474u));  /* 0050ed7e MOV dword ptr [ESI],0xa0e474 */
    wr32((c->r[6] + 0x18u), (uint32_t)(0xa0e460u));  /* 0050ed84 MOV dword ptr [ESI + 0x18],0xa0e460 */
    wr32(c->r[7], (uint32_t)(0xa0e444u));  /* 0050ed8b MOV dword ptr [EDI],0xa0e444 */
    wr32(c->r[3], (uint32_t)(0xa0e42cu));  /* 0050ed91 MOV dword ptr [EBX],0xa0e42c */
    wr32(c->r[5], (uint32_t)(0xa0e40cu));  /* 0050ed97 MOV dword ptr [EBP],0xa0e40c */
    wr8((c->r[6] + 0x4u), (uint8_t)(0x11u));  /* 0050ed9e MOV byte ptr [ESI + 0x4],0x11 */
    {   /* 0050eda2 CALL 0x464b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eda7u);
        recomp_call(c, 0x464b10u);
    }
    c->eip = 0x50eda2u; recomp_jump(c, 0x50eda7u); return;
}
__attribute__((noinline)) void fn_0050eda7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0050eda7 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0050edab POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0050edac MOV EAX,ESI */
    {   /* 0050edae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050edaf POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0050edb0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0050edb1 MOV dword ptr FS:[0x0],ECX */
    {   /* 0050edb8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050edbb RET */
}
__attribute__((noinline)) void fn_0050edc0(X86 *RECOMP_CTX c) {
    {   /* 0050edc0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0050edc1 MOV ESI,ECX */
    {   /* 0050edc3 CALL 0x50ec60 */
        c->r[4] -= 4; wr32(c->r[4], 0x50edc8u);
        recomp_call(c, 0x50ec60u);
    }
    c->eip = 0x50edc3u; recomp_jump(c, 0x50edc8u); return;
}
__attribute__((noinline)) void fn_0050edc8(X86 *RECOMP_CTX c) {
    {   /* 0050edc8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50edcdu; recomp_jump(c, 0x50edd8u); return; }  /* 0050edcd JE 0x50edd8 */
    c->eip = 0x50edcdu; recomp_jump(c, 0x50edcfu); return;
}
__attribute__((noinline)) void fn_0050edcf(X86 *RECOMP_CTX c) {
    {   /* 0050edcf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050edd0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50edd5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x50edd0u; recomp_jump(c, 0x50edd5u); return;
}
__attribute__((noinline)) void fn_0050edd5(X86 *RECOMP_CTX c) {
    {   /* 0050edd5 ADD ESP,0x4 */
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
    c->eip = 0x50edd5u; recomp_jump(c, 0x50edd8u); return;
}
__attribute__((noinline)) void fn_0050edd8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0050edd8 MOV EAX,ESI */
    {   /* 0050edda POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050eddb RET 0x4 */
}
__attribute__((noinline)) void fn_0050ede0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0050ede0 MOV EAX,ECX */
    {   /* 0050ede2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[0];  /* 0050ede4 MOV EDX,EAX */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 0050ede6 MOV dword ptr [EDX],ECX */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0050ede8 MOV dword ptr [EDX + 0x4],ECX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 0050edeb MOV dword ptr [EDX + 0x8],ECX */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 0050edee MOV dword ptr [EDX + 0xc],ECX */
    wr32((c->r[2] + 0x10u), (uint32_t)(c->r[1]));  /* 0050edf1 MOV dword ptr [EDX + 0x10],ECX */
    wr32((c->r[2] + 0x14u), (uint32_t)(c->r[1]));  /* 0050edf4 MOV dword ptr [EDX + 0x14],ECX */
    wr32((c->r[2] + 0x18u), (uint32_t)(c->r[1]));  /* 0050edf7 MOV dword ptr [EDX + 0x18],ECX */
    wr32((c->r[2] + 0x1cu), (uint32_t)(c->r[1]));  /* 0050edfa MOV dword ptr [EDX + 0x1c],ECX */
    wr32((c->r[2] + 0x20u), (uint32_t)(c->r[1]));  /* 0050edfd MOV dword ptr [EDX + 0x20],ECX */
    wr32((c->r[2] + 0x24u), (uint32_t)(c->r[1]));  /* 0050ee00 MOV dword ptr [EDX + 0x24],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050ee03 RET */
}
__attribute__((noinline)) void fn_0050ee10(X86 *RECOMP_CTX c) {
    {   /* 0050ee10 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x8u));  /* 0050ee11 MOV EDI,dword ptr [ESP + 0x8] */
    {   /* 0050ee15 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50ee17u; recomp_jump(c, 0x50ee61u); return; }  /* 0050ee17 JE 0x50ee61 */
    c->eip = 0x50ee17u; recomp_jump(c, 0x50ee19u); return;
}
__attribute__((noinline)) void fn_0050ee19(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0x4u);  /* 0050ee19 LEA EAX,dword ptr [ECX + 0x4] */
    {   /* 0050ee1c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0050ee1d MOV ESI,ECX */
    {   /* 0050ee1f CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x50ee22u; recomp_jump(c, 0x50ee30u); return; }  /* 0050ee22 JE 0x50ee30 */
    c->eip = 0x50ee22u; recomp_jump(c, 0x50ee24u); return;
}
__attribute__((noinline)) void fn_0050ee24(X86 *RECOMP_CTX c) {
L_0050ee24: ;
    c->r[6] = rd32(c->r[0]);  /* 0050ee24 MOV ESI,dword ptr [EAX] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0050ee26 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0050ee29 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x4u);  /* 0050ee2b LEA EAX,dword ptr [ESI + 0x4] */
    if (!c->eflags_zf) { recomp_jump(c, 0x0050ee24u); }  /* 0050ee2e JNE 0x50ee24 */
    c->eip = 0x50ee2eu; recomp_jump(c, 0x50ee30u); return;
}
__attribute__((noinline)) void fn_0050ee30(X86 *RECOMP_CTX c) {
    {   /* 0050ee30 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x50ee33u; recomp_jump(c, 0x50ee5eu); return; }  /* 0050ee33 JE 0x50ee5e */
    c->eip = 0x50ee33u; recomp_jump(c, 0x50ee35u); return;
}
__attribute__((noinline)) void fn_0050ee35(X86 *RECOMP_CTX c) {
    {   /* 0050ee35 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ee37 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ee3cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x50ee37u; recomp_jump(c, 0x50ee3cu); return;
}
__attribute__((noinline)) void fn_0050ee3c(X86 *RECOMP_CTX c) {
    {   /* 0050ee3c ADD ESP,0x4 */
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
    {   /* 0050ee3f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50ee41u; recomp_jump(c, 0x50ee54u); return; }  /* 0050ee41 JE 0x50ee54 */
    c->eip = 0x50ee41u; recomp_jump(c, 0x50ee43u); return;
}
__attribute__((noinline)) void fn_0050ee43(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0050ee43 MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0050ee45 MOV dword ptr [EAX + 0x4],0x0 */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0050ee4c MOV dword ptr [ESI + 0x4],EAX */
    {   /* 0050ee4f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050ee50 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050ee51 RET 0x4 */
}
__attribute__((noinline)) void fn_0050ee54(X86 *RECOMP_CTX c) {
    {   /* 0050ee54 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0050ee56 MOV dword ptr [ESI + 0x4],EAX */
    {   /* 0050ee59 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050ee5a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050ee5b RET 0x4 */
}
__attribute__((noinline)) void fn_0050ee5e(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0050ee5e MOV dword ptr [ESI],EDI */
    {   /* 0050ee60 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x50ee60u; recomp_jump(c, 0x50ee61u); return;
}
__attribute__((noinline)) void fn_0050ee61(X86 *RECOMP_CTX c) {
    {   /* 0050ee61 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050ee62 RET 0x4 */
}
__attribute__((noinline)) void fn_0050ee70(X86 *RECOMP_CTX c) {
    {   /* 0050ee70 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ee71 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ee72 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ee73 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0050ee74 MOV EBP,ECX */
    {   /* 0050ee76 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x50ee76u; recomp_jump(c, 0x50ee78u); return;
}
__attribute__((noinline)) void fn_0050ee78(X86 *RECOMP_CTX c) {
    {   /* 0050ee78 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050ee7a TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x50ee7cu; recomp_jump(c, 0x50ee87u); return; }  /* 0050ee7c JL 0x50ee87 */
    c->eip = 0x50ee7cu; recomp_jump(c, 0x50ee7eu); return;
}
__attribute__((noinline)) void fn_0050ee7e(X86 *RECOMP_CTX c) {
    {   /* 0050ee7e CMP EBX,0xa */
        uint32_t a_ = c->r[3], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x50ee81u; recomp_jump(c, 0x50ee87u); return; }  /* 0050ee81 JGE 0x50ee87 */
    c->eip = 0x50ee81u; recomp_jump(c, 0x50ee83u); return;
}
__attribute__((noinline)) void fn_0050ee83(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + c->r[3] * 4u));  /* 0050ee83 MOV ESI,dword ptr [EBP + EBX*0x4] */
    c->eip = 0x50ee83u; recomp_jump(c, 0x50ee87u); return;
}
__attribute__((noinline)) void fn_0050ee87(X86 *RECOMP_CTX c) {
    {   /* 0050ee87 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50ee89u; recomp_jump(c, 0x50eee3u); return; }  /* 0050ee89 JE 0x50eee3 */
    c->eip = 0x50ee89u; recomp_jump(c, 0x50ee8bu); return;
}
__attribute__((noinline)) void fn_0050ee8b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0050ee8b MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0050ee8e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50ee90u; recomp_jump(c, 0x50ee97u); return; }  /* 0050ee90 JNE 0x50ee97 */
    c->eip = 0x50ee90u; recomp_jump(c, 0x50ee92u); return;
}
__attribute__((noinline)) void fn_0050ee92(X86 *RECOMP_CTX c) {
    {   /* 0050ee92 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x50ee95u; recomp_jump(c, 0x50eee3u); return; }  /* 0050ee95 JE 0x50eee3 */
    c->eip = 0x50ee95u; recomp_jump(c, 0x50ee97u); return;
}
__attribute__((noinline)) void fn_0050ee97(X86 *RECOMP_CTX c) {
    {   /* 0050ee97 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ee98 PUSH 0x54445343 */
        uint32_t v_ = 0x54445343u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ee9d CALL 0x465bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eea2u);
        recomp_call(c, 0x465bd0u);
    }
    c->eip = 0x50ee9du; recomp_jump(c, 0x50eea2u); return;
}
__attribute__((noinline)) void fn_0050eea2(X86 *RECOMP_CTX c) {
    {   /* 0050eea2 ADD ESP,0x8 */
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
    c->eip = 0x50eea2u; recomp_jump(c, 0x50eea5u); return;
}
__attribute__((noinline)) void fn_0050eea5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0050eea5 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0050eea8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50eeaau; recomp_jump(c, 0x50eeb1u); return; }  /* 0050eeaa JNE 0x50eeb1 */
    c->eip = 0x50eeaau; recomp_jump(c, 0x50eeacu); return;
}
__attribute__((noinline)) void fn_0050eeac(X86 *RECOMP_CTX c) {
    {   /* 0050eeac CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x50eeafu; recomp_jump(c, 0x50eee3u); return; }  /* 0050eeaf JE 0x50eee3 */
    c->eip = 0x50eeafu; recomp_jump(c, 0x50eeb1u); return;
}
__attribute__((noinline)) void fn_0050eeb1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0050eeb1 MOV EDI,dword ptr [ESI] */
    c->r[1] = rd32(c->r[7]);  /* 0050eeb3 MOV ECX,dword ptr [EDI] */
    {   /* 0050eeb5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050eeb7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50eeb9u; recomp_jump(c, 0x50eebeu); return; }  /* 0050eeb9 JE 0x50eebe */
    c->eip = 0x50eeb9u; recomp_jump(c, 0x50eebbu); return;
}
__attribute__((noinline)) void fn_0050eebb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0050eebb MOV EAX,dword ptr [ECX + 0xc] */
    c->eip = 0x50eebbu; recomp_jump(c, 0x50eebeu); return;
}
__attribute__((noinline)) void fn_0050eebe(X86 *RECOMP_CTX c) {
    {   /* 0050eebe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eebf PUSH 0x49445343 */
        uint32_t v_ = 0x49445343u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eec4 CALL 0x465bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eec9u);
        recomp_call(c, 0x465bd0u);
    }
    c->eip = 0x50eec4u; recomp_jump(c, 0x50eec9u); return;
}
__attribute__((noinline)) void fn_0050eec9(X86 *RECOMP_CTX c) {
    {   /* 0050eec9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eecb ADD EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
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
    {   /* 0050eece PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eecf PUSH 0x43445343 */
        uint32_t v_ = 0x43445343u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eed4 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eed9u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x50eed4u; recomp_jump(c, 0x50eed9u); return;
}
__attribute__((noinline)) void fn_0050eed9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0050eed9 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0050eedc ADD ESP,0x14 */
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
    {   /* 0050eedf TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50eee1u; recomp_jump(c, 0x50eea5u); return; }  /* 0050eee1 JNE 0x50eea5 */
    c->eip = 0x50eee1u; recomp_jump(c, 0x50eee3u); return;
}
__attribute__((noinline)) void fn_0050eee3(X86 *RECOMP_CTX c) {
    {   /* 0050eee3 INC EBX */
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
    {   /* 0050eee4 CMP EBX,0xa */
        uint32_t a_ = c->r[3], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x50eee7u; recomp_jump(c, 0x50ee78u); return; }  /* 0050eee7 JL 0x50ee78 */
    c->eip = 0x50eee7u; recomp_jump(c, 0x50eee9u); return;
}
__attribute__((noinline)) void fn_0050eee9(X86 *RECOMP_CTX c) {
    {   /* 0050eee9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050eeea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050eeeb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0050eeec POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050eeed RET */
}
__attribute__((noinline)) void fn_0050eef0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0050eef0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0050eef4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050eef6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0050eef7 MOV EBP,ECX */
    if (!c->eflags_zf) { c->eip = 0x50eef9u; recomp_jump(c, 0x50ef01u); return; }  /* 0050eef9 JNE 0x50ef01 */
    c->eip = 0x50eef9u; recomp_jump(c, 0x50eefbu); return;
}
__attribute__((noinline)) void fn_0050eefb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050eefb MOV AL,0x1 */
    {   /* 0050eefd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050eefe RET 0x4 */
}
__attribute__((noinline)) void fn_0050ef01(X86 *RECOMP_CTX c) {
    {   /* 0050ef01 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ef02 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ef03 XOR CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] ^ (uint8_t)c->r[1]) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050ef05 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x50ef05u; recomp_jump(c, 0x50ef06u); return;
}
__attribute__((noinline)) void fn_0050ef06(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[1]);  /* 0050ef06 MOVSX ESI,CL */
    {   /* 0050ef09 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050ef0b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x50ef0du; recomp_jump(c, 0x50ef18u); return; }  /* 0050ef0d JL 0x50ef18 */
    c->eip = 0x50ef0du; recomp_jump(c, 0x50ef0fu); return;
}
__attribute__((noinline)) void fn_0050ef0f(X86 *RECOMP_CTX c) {
    {   /* 0050ef0f CMP ESI,0xa */
        uint32_t a_ = c->r[6], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x50ef12u; recomp_jump(c, 0x50ef18u); return; }  /* 0050ef12 JGE 0x50ef18 */
    c->eip = 0x50ef12u; recomp_jump(c, 0x50ef14u); return;
}
__attribute__((noinline)) void fn_0050ef14(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + c->r[6] * 4u));  /* 0050ef14 MOV EDX,dword ptr [EBP + ESI*0x4] */
    c->eip = 0x50ef14u; recomp_jump(c, 0x50ef18u); return;
}
__attribute__((noinline)) void fn_0050ef18(X86 *RECOMP_CTX c) {
    {   /* 0050ef18 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050ef1a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x50ef1cu; recomp_jump(c, 0x50ef2au); return; }  /* 0050ef1c JL 0x50ef2a */
    c->eip = 0x50ef1cu; recomp_jump(c, 0x50ef1eu); return;
}
__attribute__((noinline)) void fn_0050ef1e(X86 *RECOMP_CTX c) {
    {   /* 0050ef1e CMP ESI,0xa */
        uint32_t a_ = c->r[6], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x50ef21u; recomp_jump(c, 0x50ef2au); return; }  /* 0050ef21 JGE 0x50ef2a */
    c->eip = 0x50ef21u; recomp_jump(c, 0x50ef23u); return;
}
__attribute__((noinline)) void fn_0050ef23(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0050ef23 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[0] + c->r[6] * 4u));  /* 0050ef27 MOV EAX,dword ptr [EAX + ESI*0x4] */
    c->eip = 0x50ef27u; recomp_jump(c, 0x50ef2au); return;
}
__attribute__((noinline)) void fn_0050ef2a(X86 *RECOMP_CTX c) {
    {   /* 0050ef2a TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50ef2cu; recomp_jump(c, 0x50ef66u); return; }  /* 0050ef2c JE 0x50ef66 */
    c->eip = 0x50ef2cu; recomp_jump(c, 0x50ef2eu); return;
}
__attribute__((noinline)) void fn_0050ef2e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0050ef2e MOV EDI,EDI */
    c->eip = 0x50ef2eu; recomp_jump(c, 0x50ef30u); return;
}
__attribute__((noinline)) void fn_0050ef30(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[2] + 0x4u));  /* 0050ef30 MOV EDI,dword ptr [EDX + 0x4] */
    {   /* 0050ef33 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50ef35u; recomp_jump(c, 0x50ef3cu); return; }  /* 0050ef35 JNE 0x50ef3c */
    c->eip = 0x50ef35u; recomp_jump(c, 0x50ef37u); return;
}
__attribute__((noinline)) void fn_0050ef37(X86 *RECOMP_CTX c) {
    {   /* 0050ef37 CMP dword ptr [EDX],0x0 */
        uint32_t ad_ = c->r[2];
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
    if (c->eflags_zf) { c->eip = 0x50ef3au; recomp_jump(c, 0x50ef7au); return; }  /* 0050ef3a JE 0x50ef7a */
    c->eip = 0x50ef3au; recomp_jump(c, 0x50ef3cu); return;
}
__attribute__((noinline)) void fn_0050ef3c(X86 *RECOMP_CTX c) {
    {   /* 0050ef3c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50ef3eu; recomp_jump(c, 0x50ef7au); return; }  /* 0050ef3e JE 0x50ef7a */
    c->eip = 0x50ef3eu; recomp_jump(c, 0x50ef40u); return;
}
__attribute__((noinline)) void fn_0050ef40(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 0050ef40 MOV ESI,dword ptr [EAX + 0x4] */
    {   /* 0050ef43 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50ef45u; recomp_jump(c, 0x50ef4cu); return; }  /* 0050ef45 JNE 0x50ef4c */
    c->eip = 0x50ef45u; recomp_jump(c, 0x50ef47u); return;
}
__attribute__((noinline)) void fn_0050ef47(X86 *RECOMP_CTX c) {
    {   /* 0050ef47 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x50ef4au; recomp_jump(c, 0x50ef7au); return; }  /* 0050ef4a JE 0x50ef7a */
    c->eip = 0x50ef4au; recomp_jump(c, 0x50ef4cu); return;
}
__attribute__((noinline)) void fn_0050ef4c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[2]);  /* 0050ef4c MOV EDX,dword ptr [EDX] */
    c->r[0] = rd32(c->r[0]);  /* 0050ef4e MOV EAX,dword ptr [EAX] */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[2] + 0x4u))) & 0xffu);  /* 0050ef50 MOV BL,byte ptr [EDX + 0x4] */
    {   /* 0050ef53 CMP BL,byte ptr [EAX + 0x4] */
        uint32_t a_ = (uint8_t)c->r[3], b_ = rd8((c->r[0] + 0x4u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50ef56u; recomp_jump(c, 0x50ef7au); return; }  /* 0050ef56 JNE 0x50ef7a */
    c->eip = 0x50ef56u; recomp_jump(c, 0x50ef58u); return;
}
__attribute__((noinline)) void fn_0050ef58(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[2]);  /* 0050ef58 MOV EDX,dword ptr [EDX] */
    {   /* 0050ef5a CMP EDX,dword ptr [EAX] */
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
    if (!c->eflags_zf) { c->eip = 0x50ef5cu; recomp_jump(c, 0x50ef7au); return; }  /* 0050ef5c JNE 0x50ef7a */
    c->eip = 0x50ef5cu; recomp_jump(c, 0x50ef5eu); return;
}
__attribute__((noinline)) void fn_0050ef5e(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[7];  /* 0050ef5e MOV EDX,EDI */
    {   /* 0050ef60 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 0050ef62 MOV EAX,ESI */
    if (!c->eflags_zf) { c->eip = 0x50ef64u; recomp_jump(c, 0x50ef30u); return; }  /* 0050ef64 JNE 0x50ef30 */
    c->eip = 0x50ef64u; recomp_jump(c, 0x50ef66u); return;
}
__attribute__((noinline)) void fn_0050ef66(X86 *RECOMP_CTX c) {
    {   /* 0050ef66 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50ef68u; recomp_jump(c, 0x50ef7au); return; }  /* 0050ef68 JNE 0x50ef7a */
    c->eip = 0x50ef68u; recomp_jump(c, 0x50ef6au); return;
}
__attribute__((noinline)) void fn_0050ef6a(X86 *RECOMP_CTX c) {
    {   /* 0050ef6a INC CL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050ef6c CMP CL,0xa */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x50ef6fu; recomp_jump(c, 0x50ef06u); return; }  /* 0050ef6f JL 0x50ef06 */
    c->eip = 0x50ef6fu; recomp_jump(c, 0x50ef71u); return;
}
__attribute__((noinline)) void fn_0050ef71(X86 *RECOMP_CTX c) {
    {   /* 0050ef71 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050ef72 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050ef73 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0050ef74 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050ef76 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050ef77 RET 0x4 */
}
__attribute__((noinline)) void fn_0050ef7a(X86 *RECOMP_CTX c) {
    {   /* 0050ef7a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050ef7b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050ef7c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050ef7d MOV AL,0x1 */
    {   /* 0050ef7f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050ef80 RET 0x4 */
}
__attribute__((noinline)) void fn_0050ef90(X86 *RECOMP_CTX c) {
    {   /* 0050ef90 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ef91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0050ef92 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0050ef96 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 0050ef98 MOV EBX,ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x50ef9au; recomp_jump(c, 0x50efecu); return; }  /* 0050ef9a JL 0x50efec */
    c->eip = 0x50ef9au; recomp_jump(c, 0x50ef9cu); return;
}
__attribute__((noinline)) void fn_0050ef9c(X86 *RECOMP_CTX c) {
    {   /* 0050ef9c CMP EDI,0xa */
        uint32_t a_ = c->r[7], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x50ef9fu; recomp_jump(c, 0x50efecu); return; }  /* 0050ef9f JGE 0x50efec */
    c->eip = 0x50ef9fu; recomp_jump(c, 0x50efa1u); return;
}
__attribute__((noinline)) void fn_0050efa1(X86 *RECOMP_CTX c) {
    {   /* 0050efa1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + c->r[7] * 4u));  /* 0050efa2 MOV ESI,dword ptr [EBX + EDI*0x4] */
    {   /* 0050efa5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50efa7u; recomp_jump(c, 0x50efebu); return; }  /* 0050efa7 JE 0x50efeb */
    c->eip = 0x50efa7u; recomp_jump(c, 0x50efa9u); return;
}
__attribute__((noinline)) void fn_0050efa9(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0050efa9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x50efa9u; recomp_jump(c, 0x50efb0u); return;
}
__attribute__((noinline)) void fn_0050efb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0050efb0 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0050efb3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50efb5u; recomp_jump(c, 0x50efbcu); return; }  /* 0050efb5 JNE 0x50efbc */
    c->eip = 0x50efb5u; recomp_jump(c, 0x50efb7u); return;
}
__attribute__((noinline)) void fn_0050efb7(X86 *RECOMP_CTX c) {
    {   /* 0050efb7 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x50efbau; recomp_jump(c, 0x50efebu); return; }  /* 0050efba JE 0x50efeb */
    c->eip = 0x50efbau; recomp_jump(c, 0x50efbcu); return;
}
__attribute__((noinline)) void fn_0050efbc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0050efbc MOV EAX,dword ptr [ESI] */
    {   /* 0050efbe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050efbf CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50efc4u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x50efbfu; recomp_jump(c, 0x50efc4u); return;
}
__attribute__((noinline)) void fn_0050efc4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0050efc4 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0050efc7 ADD ESP,0x4 */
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
    {   /* 0050efca TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50efccu; recomp_jump(c, 0x50efe3u); return; }  /* 0050efcc JE 0x50efe3 */
    c->eip = 0x50efccu; recomp_jump(c, 0x50efceu); return;
}
__attribute__((noinline)) void fn_0050efce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0050efce MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0050efd1 MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32(c->r[0]);  /* 0050efd4 MOV EDX,dword ptr [EAX] */
    {   /* 0050efd6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0050efd7 MOV dword ptr [ESI],EDX */
    {   /* 0050efd9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50efdeu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x50efd9u; recomp_jump(c, 0x50efdeu); return;
}
__attribute__((noinline)) void fn_0050efde(X86 *RECOMP_CTX c) {
    {   /* 0050efde ADD ESP,0x4 */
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
    c->eip = 0x50efe1u; recomp_jump(c, 0x50efb0u); return;  /* 0050efe1 JMP 0x50efb0 */
}
__attribute__((noinline)) void fn_0050efe3(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 0050efe3 MOV dword ptr [ESI],0x0 */
    c->eip = 0x50efe9u; recomp_jump(c, 0x50efb0u); return;  /* 0050efe9 JMP 0x50efb0 */
}
__attribute__((noinline)) void fn_0050efeb(X86 *RECOMP_CTX c) {
    {   /* 0050efeb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x50efebu; recomp_jump(c, 0x50efecu); return;
}
__attribute__((noinline)) void fn_0050efec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + c->r[7] * 4u));  /* 0050efec MOV EAX,dword ptr [EBX + EDI*0x4] */
    {   /* 0050efef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050eff0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50eff5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x50eff0u; recomp_jump(c, 0x50eff5u); return;
}
__attribute__((noinline)) void fn_0050eff5(X86 *RECOMP_CTX c) {
    {   /* 0050eff5 ADD ESP,0x4 */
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
    wr32((c->r[3] + c->r[7] * 4u), (uint32_t)(0x0u));  /* 0050eff8 MOV dword ptr [EBX + EDI*0x4],0x0 */
    {   /* 0050efff POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050f000 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f001 RET 0x4 */
}
__attribute__((noinline)) void fn_0050f010(X86 *RECOMP_CTX c) {
    {   /* 0050f010 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x8u));  /* 0050f011 MOV EBP,dword ptr [ESP + 0x8] */
    {   /* 0050f015 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050f017 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0050f018 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x50f01au; recomp_jump(c, 0x50f0b6u); return; }  /* 0050f01a JE 0x50f0b6 */
    c->eip = 0x50f01au; recomp_jump(c, 0x50f020u); return;
}
__attribute__((noinline)) void fn_0050f020(X86 *RECOMP_CTX c) {
    {   /* 0050f020 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0050f021 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0050f025 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x50f027u; recomp_jump(c, 0x50f0b5u); return; }  /* 0050f027 JL 0x50f0b5 */
    c->eip = 0x50f027u; recomp_jump(c, 0x50f02du); return;
}
__attribute__((noinline)) void fn_0050f02d(X86 *RECOMP_CTX c) {
    {   /* 0050f02d CMP ESI,0xa */
        uint32_t a_ = c->r[6], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x50f030u; recomp_jump(c, 0x50f0b5u); return; }  /* 0050f030 JGE 0x50f0b5 */
    c->eip = 0x50f030u; recomp_jump(c, 0x50f036u); return;
}
__attribute__((noinline)) void fn_0050f036(X86 *RECOMP_CTX c) {
    {   /* 0050f036 CMP dword ptr [EDI + ESI*0x4],0x0 */
        uint32_t ad_ = (c->r[7] + c->r[6] * 4u);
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
    if (!c->eflags_zf) { c->eip = 0x50f03au; recomp_jump(c, 0x50f05eu); return; }  /* 0050f03a JNE 0x50f05e */
    c->eip = 0x50f03au; recomp_jump(c, 0x50f03cu); return;
}
__attribute__((noinline)) void fn_0050f03c(X86 *RECOMP_CTX c) {
    {   /* 0050f03c PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f03e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f043u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x50f03eu; recomp_jump(c, 0x50f043u); return;
}
__attribute__((noinline)) void fn_0050f043(X86 *RECOMP_CTX c) {
    {   /* 0050f043 ADD ESP,0x4 */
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
    {   /* 0050f046 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50f048u; recomp_jump(c, 0x50f059u); return; }  /* 0050f048 JE 0x50f059 */
    c->eip = 0x50f048u; recomp_jump(c, 0x50f04au); return;
}
__attribute__((noinline)) void fn_0050f04a(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0050f04a MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0050f050 MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x50f057u; recomp_jump(c, 0x50f05bu); return;  /* 0050f057 JMP 0x50f05b */
}
__attribute__((noinline)) void fn_0050f059(X86 *RECOMP_CTX c) {
    {   /* 0050f059 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x50f059u; recomp_jump(c, 0x50f05bu); return;
}
__attribute__((noinline)) void fn_0050f05b(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + c->r[6] * 4u), (uint32_t)(c->r[0]));  /* 0050f05b MOV dword ptr [EDI + ESI*0x4],EAX */
    c->eip = 0x50f05bu; recomp_jump(c, 0x50f05eu); return;
}
__attribute__((noinline)) void fn_0050f05e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + c->r[6] * 4u));  /* 0050f05e MOV EAX,dword ptr [EDI + ESI*0x4] */
    {   /* 0050f061 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50f063u; recomp_jump(c, 0x50f087u); return; }  /* 0050f063 JE 0x50f087 */
    c->eip = 0x50f063u; recomp_jump(c, 0x50f065u); return;
}
__attribute__((noinline)) void fn_0050f065(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0050f065 MOV EDX,dword ptr [EAX + 0x4] */
    {   /* 0050f068 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f06au; recomp_jump(c, 0x50f071u); return; }  /* 0050f06a JNE 0x50f071 */
    c->eip = 0x50f06au; recomp_jump(c, 0x50f06cu); return;
}
__attribute__((noinline)) void fn_0050f06c(X86 *RECOMP_CTX c) {
    {   /* 0050f06c CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x50f06fu; recomp_jump(c, 0x50f0a1u); return; }  /* 0050f06f JE 0x50f0a1 */
    c->eip = 0x50f06fu; recomp_jump(c, 0x50f071u); return;
}
__attribute__((noinline)) void fn_0050f071(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0050f071 MOV ECX,dword ptr [EAX] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[1] + 0x4u))) & 0xffu);  /* 0050f073 MOV CL,byte ptr [ECX + 0x4] */
    {   /* 0050f076 CMP CL,byte ptr [EBP + 0x4] */
        uint32_t a_ = (uint8_t)c->r[1], b_ = rd8((c->r[5] + 0x4u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x50f079u; recomp_jump(c, 0x50f0a1u); return; }  /* 0050f079 JA 0x50f0a1 */
    c->eip = 0x50f079u; recomp_jump(c, 0x50f07bu); return;
}
__attribute__((noinline)) void fn_0050f07b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0050f07b MOV ECX,EAX */
    c->r[0] = c->r[2];  /* 0050f07d MOV EAX,EDX */
    {   /* 0050f07f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f081u; recomp_jump(c, 0x50f065u); return; }  /* 0050f081 JNE 0x50f065 */
    c->eip = 0x50f081u; recomp_jump(c, 0x50f083u); return;
}
__attribute__((noinline)) void fn_0050f083(X86 *RECOMP_CTX c) {
    {   /* 0050f083 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f085u; recomp_jump(c, 0x50f0afu); return; }  /* 0050f085 JNE 0x50f0af */
    c->eip = 0x50f085u; recomp_jump(c, 0x50f087u); return;
}
__attribute__((noinline)) void fn_0050f087(X86 *RECOMP_CTX c) {
    {   /* 0050f087 PUSH 0x157 */
        uint32_t v_ = 0x157u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f08c PUSH 0xa0e5ac */
        uint32_t v_ = 0xa0e5acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f091 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f093 CALL 0x818730 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f098u);
        recomp_call(c, 0x818730u);
    }
    c->eip = 0x50f093u; recomp_jump(c, 0x50f098u); return;
}
__attribute__((noinline)) void fn_0050f098(X86 *RECOMP_CTX c) {
    {   /* 0050f098 ADD ESP,0xc */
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
    {   /* 0050f09b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050f09c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050f09d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f09e RET 0x8 */
}
__attribute__((noinline)) void fn_0050f0a1(X86 *RECOMP_CTX c) {
    {   /* 0050f0a1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0050f0a2 MOV ECX,EAX */
    {   /* 0050f0a4 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f0a9u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x50f0a4u; recomp_jump(c, 0x50f0a9u); return;
}
__attribute__((noinline)) void fn_0050f0a9(X86 *RECOMP_CTX c) {
    {   /* 0050f0a9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050f0aa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050f0ab POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f0ac RET 0x8 */
}
__attribute__((noinline)) void fn_0050f0af(X86 *RECOMP_CTX c) {
    {   /* 0050f0af PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f0b0 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f0b5u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x50f0b0u; recomp_jump(c, 0x50f0b5u); return;
}
__attribute__((noinline)) void fn_0050f0b5(X86 *RECOMP_CTX c) {
    {   /* 0050f0b5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x50f0b5u; recomp_jump(c, 0x50f0b6u); return;
}
__attribute__((noinline)) void fn_0050f0b6(X86 *RECOMP_CTX c) {
    {   /* 0050f0b6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050f0b7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f0b8 RET 0x8 */
}
__attribute__((noinline)) void fn_0050f0c0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0050f0c0 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 0050f0c4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f0c5 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050f0c7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050f0c9 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050f0cb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x50f0ccu; recomp_jump(c, 0x50f0d6u); return; }  /* 0050f0cc JL 0x50f0d6 */
    c->eip = 0x50f0ccu; recomp_jump(c, 0x50f0ceu); return;
}
__attribute__((noinline)) void fn_0050f0ce(X86 *RECOMP_CTX c) {
    {   /* 0050f0ce CMP EDX,0xa */
        uint32_t a_ = c->r[2], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x50f0d1u; recomp_jump(c, 0x50f0d6u); return; }  /* 0050f0d1 JGE 0x50f0d6 */
    c->eip = 0x50f0d1u; recomp_jump(c, 0x50f0d3u); return;
}
__attribute__((noinline)) void fn_0050f0d3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 0050f0d3 MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->eip = 0x50f0d3u; recomp_jump(c, 0x50f0d6u); return;
}
__attribute__((noinline)) void fn_0050f0d6(X86 *RECOMP_CTX c) {
    {   /* 0050f0d6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 0050f0d8 MOV EDI,EAX */
    if (c->eflags_zf) { c->eip = 0x50f0dau; recomp_jump(c, 0x50f132u); return; }  /* 0050f0da JE 0x50f132 */
    c->eip = 0x50f0dau; recomp_jump(c, 0x50f0dcu); return;
}
__attribute__((noinline)) void fn_0050f0dc(X86 *RECOMP_CTX c) {
    {   /* 0050f0dc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[1];  /* 0050f0dd LEA ECX,dword ptr [ECX] */
    c->eip = 0x50f0ddu; recomp_jump(c, 0x50f0e0u); return;
}
__attribute__((noinline)) void fn_0050f0e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0050f0e0 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0050f0e3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f0e5u; recomp_jump(c, 0x50f0ecu); return; }  /* 0050f0e5 JNE 0x50f0ec */
    c->eip = 0x50f0e5u; recomp_jump(c, 0x50f0e7u); return;
}
__attribute__((noinline)) void fn_0050f0e7(X86 *RECOMP_CTX c) {
    {   /* 0050f0e7 CMP dword ptr [EDI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x50f0eau; recomp_jump(c, 0x50f12au); return; }  /* 0050f0ea JE 0x50f12a */
    c->eip = 0x50f0eau; recomp_jump(c, 0x50f0ecu); return;
}
__attribute__((noinline)) void fn_0050f0ec(X86 *RECOMP_CTX c) {
    {   /* 0050f0ec TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f0eeu; recomp_jump(c, 0x50f12au); return; }  /* 0050f0ee JNE 0x50f12a */
    c->eip = 0x50f0eeu; recomp_jump(c, 0x50f0f0u); return;
}
__attribute__((noinline)) void fn_0050f0f0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0050f0f0 MOV ESI,dword ptr [EDI] */
    {   /* 0050f0f2 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x50f0f5u; recomp_jump(c, 0x50f123u); return; }  /* 0050f0f5 JE 0x50f123 */
    c->eip = 0x50f0f5u; recomp_jump(c, 0x50f0f7u); return;
}
__attribute__((noinline)) void fn_0050f0f7(X86 *RECOMP_CTX c) {
    {   /* 0050f0f7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f0f8 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f0fdu);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x50f0f8u; recomp_jump(c, 0x50f0fdu); return;
}
__attribute__((noinline)) void fn_0050f0fd(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0050f0fd CDQ */
    c->r[1] = 0x64u;  /* 0050f0fe MOV ECX,0x64 */
    {   /* 0050f103 IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x50f103u);
        if (reob_fault) return;
    }
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0x4u)));  /* 0050f105 MOVZX EAX,byte ptr [ESI + 0x4] */
    {   /* 0050f109 ADD ESP,0x4 */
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
    {   /* 0050f10c CMP EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x50f10eu; recomp_jump(c, 0x50f123u); return; }  /* 0050f10e JGE 0x50f123 */
    c->eip = 0x50f10eu; recomp_jump(c, 0x50f110u); return;
}
__attribute__((noinline)) void fn_0050f110(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0050f110 MOV EAX,dword ptr [ESI] */
    {   /* 0050f112 ADD EAX,0x24 */
        uint32_t a_ = c->r[0], b_ = 0x24u;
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
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0050f115 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0050f118 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f11au; recomp_jump(c, 0x50f121u); return; }  /* 0050f11a JNE 0x50f121 */
    c->eip = 0x50f11au; recomp_jump(c, 0x50f11cu); return;
}
__attribute__((noinline)) void fn_0050f11c(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 0050f11c MOV EAX,0x9eb416 */
    c->eip = 0x50f11cu; recomp_jump(c, 0x50f121u); return;
}
__attribute__((noinline)) void fn_0050f121(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0050f121 MOV EBX,EAX */
    c->eip = 0x50f121u; recomp_jump(c, 0x50f123u); return;
}
__attribute__((noinline)) void fn_0050f123(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0050f123 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0050f126 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f128u; recomp_jump(c, 0x50f0e0u); return; }  /* 0050f128 JNE 0x50f0e0 */
    c->eip = 0x50f128u; recomp_jump(c, 0x50f12au); return;
}
__attribute__((noinline)) void fn_0050f12a(X86 *RECOMP_CTX c) {
    {   /* 0050f12a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050f12b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[3];  /* 0050f12c MOV EAX,EBX */
    {   /* 0050f12e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f12f RET 0x4 */
}
__attribute__((noinline)) void fn_0050f132(X86 *RECOMP_CTX c) {
    {   /* 0050f132 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[3];  /* 0050f133 MOV EAX,EBX */
    {   /* 0050f135 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f136 RET 0x4 */
}
__attribute__((noinline)) void fn_0050f140(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0050f140 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0050f144 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f145 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f146 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050f148 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050f14a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x50f14cu; recomp_jump(c, 0x50f156u); return; }  /* 0050f14c JL 0x50f156 */
    c->eip = 0x50f14cu; recomp_jump(c, 0x50f14eu); return;
}
__attribute__((noinline)) void fn_0050f14e(X86 *RECOMP_CTX c) {
    {   /* 0050f14e CMP EAX,0xa */
        uint32_t a_ = c->r[0], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x50f151u; recomp_jump(c, 0x50f156u); return; }  /* 0050f151 JGE 0x50f156 */
    c->eip = 0x50f151u; recomp_jump(c, 0x50f153u); return;
}
__attribute__((noinline)) void fn_0050f153(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[1] + c->r[0] * 4u));  /* 0050f153 MOV EDI,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x50f153u; recomp_jump(c, 0x50f156u); return;
}
__attribute__((noinline)) void fn_0050f156(X86 *RECOMP_CTX c) {
    {   /* 0050f156 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50f158u; recomp_jump(c, 0x50f1a1u); return; }  /* 0050f158 JE 0x50f1a1 */
    c->eip = 0x50f158u; recomp_jump(c, 0x50f15au); return;
}
__attribute__((noinline)) void fn_0050f15a(X86 *RECOMP_CTX c) {
    {   /* 0050f15a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x50f15bu; recomp_jump(c, 0x50f160u); return;  /* 0050f15b JMP 0x50f160 */
}
__attribute__((noinline)) void fn_0050f160(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0050f160 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0050f163 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f165u; recomp_jump(c, 0x50f16cu); return; }  /* 0050f165 JNE 0x50f16c */
    c->eip = 0x50f165u; recomp_jump(c, 0x50f167u); return;
}
__attribute__((noinline)) void fn_0050f167(X86 *RECOMP_CTX c) {
    {   /* 0050f167 CMP dword ptr [EDI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x50f16au; recomp_jump(c, 0x50f199u); return; }  /* 0050f16a JE 0x50f199 */
    c->eip = 0x50f16au; recomp_jump(c, 0x50f16cu); return;
}
__attribute__((noinline)) void fn_0050f16c(X86 *RECOMP_CTX c) {
    {   /* 0050f16c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f16eu; recomp_jump(c, 0x50f199u); return; }  /* 0050f16e JNE 0x50f199 */
    c->eip = 0x50f16eu; recomp_jump(c, 0x50f170u); return;
}
__attribute__((noinline)) void fn_0050f170(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0050f170 MOV ESI,dword ptr [EDI] */
    {   /* 0050f172 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x50f175u; recomp_jump(c, 0x50f192u); return; }  /* 0050f175 JE 0x50f192 */
    c->eip = 0x50f175u; recomp_jump(c, 0x50f177u); return;
}
__attribute__((noinline)) void fn_0050f177(X86 *RECOMP_CTX c) {
    {   /* 0050f177 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f178 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f17du);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x50f178u; recomp_jump(c, 0x50f17du); return;
}
__attribute__((noinline)) void fn_0050f17d(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0050f17d CDQ */
    c->r[1] = 0x64u;  /* 0050f17e MOV ECX,0x64 */
    {   /* 0050f183 IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x50f183u);
        if (reob_fault) return;
    }
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0x4u)));  /* 0050f185 MOVZX EAX,byte ptr [ESI + 0x4] */
    {   /* 0050f189 ADD ESP,0x4 */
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
    {   /* 0050f18c CMP EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x50f18eu; recomp_jump(c, 0x50f192u); return; }  /* 0050f18e JGE 0x50f192 */
    c->eip = 0x50f18eu; recomp_jump(c, 0x50f190u); return;
}
__attribute__((noinline)) void fn_0050f190(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[6]);  /* 0050f190 MOV EBX,dword ptr [ESI] */
    c->eip = 0x50f190u; recomp_jump(c, 0x50f192u); return;
}
__attribute__((noinline)) void fn_0050f192(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0050f192 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0050f195 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f197u; recomp_jump(c, 0x50f160u); return; }  /* 0050f197 JNE 0x50f160 */
    c->eip = 0x50f197u; recomp_jump(c, 0x50f199u); return;
}
__attribute__((noinline)) void fn_0050f199(X86 *RECOMP_CTX c) {
    {   /* 0050f199 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050f19a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[3];  /* 0050f19b MOV EAX,EBX */
    {   /* 0050f19d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f19e RET 0x4 */
}
__attribute__((noinline)) void fn_0050f1a1(X86 *RECOMP_CTX c) {
    {   /* 0050f1a1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[3];  /* 0050f1a2 MOV EAX,EBX */
    {   /* 0050f1a4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f1a5 RET 0x4 */
}
__attribute__((noinline)) void fn_0050f1b0(X86 *RECOMP_CTX c) {
    {   /* 0050f1b0 SUB ESP,0x10c */
        uint32_t a_ = c->r[4], b_ = 0x10cu;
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
    c->r[0] = rd32(0xad3404u);  /* 0050f1b6 MOV EAX,dword ptr [0xad3404] */
    {   /* 0050f1bb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f1bc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f1bd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x11cu));  /* 0050f1be MOV EDI,dword ptr [ESP + 0x11c] */
    {   /* 0050f1c5 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050f1c7 CMP EDI,EBX */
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
    wr32((c->r[4] + 0x114u), (uint32_t)(c->r[0]));  /* 0050f1c9 MOV dword ptr [ESP + 0x114],EAX */
    c->r[5] = c->r[1];  /* 0050f1d0 MOV EBP,ECX */
    if (c->eflags_zf) { c->eip = 0x50f1d2u; recomp_jump(c, 0x50f300u); return; }  /* 0050f1d2 JE 0x50f300 */
    c->eip = 0x50f1d2u; recomp_jump(c, 0x50f1d8u); return;
}
__attribute__((noinline)) void fn_0050f1d8(X86 *RECOMP_CTX c) {
    {   /* 0050f1d8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0050f1d9 MOV ECX,EDI */
    {   /* 0050f1db CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f1e0u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x50f1dbu; recomp_jump(c, 0x50f1e0u); return;
}
__attribute__((noinline)) void fn_0050f1e0(X86 *RECOMP_CTX c) {
    {   /* 0050f1e0 CMP EAX,0x49445343 */
        uint32_t a_ = c->r[0], b_ = 0x49445343u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[7];  /* 0050f1e5 MOV ECX,EDI */
    if (!c->eflags_zf) { c->eip = 0x50f1e7u; recomp_jump(c, 0x50f271u); return; }  /* 0050f1e7 JNE 0x50f271 */
    c->eip = 0x50f1e7u; recomp_jump(c, 0x50f1edu); return;
}
__attribute__((noinline)) void fn_0050f1ed(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0050f1ed LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0050f1f1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0050f1f2 MOV dword ptr [ESP + 0x14],EBX */
    {   /* 0050f1f6 CALL 0x44bcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f1fbu);
        recomp_call(c, 0x44bcf0u);
    }
    c->eip = 0x50f1f6u; recomp_jump(c, 0x50f1fbu); return;
}
__attribute__((noinline)) void fn_0050f1fb(X86 *RECOMP_CTX c) {
    {   /* 0050f1fb PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f1fd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f202u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x50f1fdu; recomp_jump(c, 0x50f202u); return;
}
__attribute__((noinline)) void fn_0050f202(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0050f202 MOV ESI,EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0050f204 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0050f208 ADD ESP,0x4 */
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
    {   /* 0050f20b CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x50f20du; recomp_jump(c, 0x50f26du); return; }  /* 0050f20d JE 0x50f26d */
    c->eip = 0x50f20du; recomp_jump(c, 0x50f20fu); return;
}
__attribute__((noinline)) void fn_0050f20f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0050f20f LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0050f213 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f214 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f215 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f21au);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x50f215u; recomp_jump(c, 0x50f21au); return;
}
__attribute__((noinline)) void fn_0050f21a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0050f21a MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0050f21e ADD ESP,0x8 */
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
    {   /* 0050f221 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f222 PUSH 0xaafb18 */
        uint32_t v_ = 0xaafb18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f227 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f22c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f22d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f22e CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f233u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x50f22eu; recomp_jump(c, 0x50f233u); return;
}
__attribute__((noinline)) void fn_0050f233(X86 *RECOMP_CTX c) {
    {   /* 0050f233 ADD ESP,0x4 */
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
    {   /* 0050f236 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f237 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x50f23cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x50f237u; recomp_jump(c, 0x50f23cu); return;
}
__attribute__((noinline)) void fn_0050f23c(X86 *RECOMP_CTX c) {
    {   /* 0050f23c ADD ESP,0x14 */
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
    {   /* 0050f23f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0050f241 MOV dword ptr [ESI],EAX */
    if (!c->eflags_zf) { c->eip = 0x50f243u; recomp_jump(c, 0x50f2a6u); return; }  /* 0050f243 JNE 0x50f2a6 */
    c->eip = 0x50f243u; recomp_jump(c, 0x50f245u); return;
}
__attribute__((noinline)) void fn_0050f245(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x128u));  /* 0050f245 MOV ECX,dword ptr [ESP + 0x128] */
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0050f24c MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 0050f24f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[1]);  /* 0050f250 MOV EAX,dword ptr [ECX] */
    {   /* 0050f252 CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x50f258u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50f252u; recomp_jump(c, 0x50f258u); return;
}
__attribute__((noinline)) void fn_0050f258(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0050f258 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0050f25c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f25d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f25e PUSH 0xa0e5e0 */
        uint32_t v_ = 0xa0e5e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f263 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f268u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x50f263u; recomp_jump(c, 0x50f268u); return;
}
__attribute__((noinline)) void fn_0050f268(X86 *RECOMP_CTX c) {
    {   /* 0050f268 ADD ESP,0x10 */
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
    c->eip = 0x50f26bu; recomp_jump(c, 0x50f2a6u); return;  /* 0050f26b JMP 0x50f2a6 */
}
__attribute__((noinline)) void fn_0050f26d(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 0050f26d MOV dword ptr [ESI],EBX */
    c->eip = 0x50f26fu; recomp_jump(c, 0x50f2a6u); return;  /* 0050f26f JMP 0x50f2a6 */
}
__attribute__((noinline)) void fn_0050f271(X86 *RECOMP_CTX c) {
    {   /* 0050f271 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f276u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x50f271u; recomp_jump(c, 0x50f276u); return;
}
__attribute__((noinline)) void fn_0050f276(X86 *RECOMP_CTX c) {
    {   /* 0050f276 CMP EAX,0x46445343 */
        uint32_t a_ = c->r[0], b_ = 0x46445343u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f27bu; recomp_jump(c, 0x50f2e5u); return; }  /* 0050f27b JNE 0x50f2e5 */
    c->eip = 0x50f27bu; recomp_jump(c, 0x50f27du); return;
}
__attribute__((noinline)) void fn_0050f27d(X86 *RECOMP_CTX c) {
    {   /* 0050f27d PUSH 0x104 */
        uint32_t v_ = 0x104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0050f282 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0050f286 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0050f287 MOV ECX,EDI */
    {   /* 0050f289 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f28eu);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x50f289u; recomp_jump(c, 0x50f28eu); return;
}
__attribute__((noinline)) void fn_0050f28e(X86 *RECOMP_CTX c) {
    {   /* 0050f28e PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f290 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f295u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x50f290u; recomp_jump(c, 0x50f295u); return;
}
__attribute__((noinline)) void fn_0050f295(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0050f295 MOV ESI,EAX */
    c->r[0] = (c->r[4] + 0x18u);  /* 0050f297 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0050f29b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f29c CALL 0x50d5c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f2a1u);
        recomp_call(c, 0x50d5c0u);
    }
    c->eip = 0x50f29cu; recomp_jump(c, 0x50f2a1u); return;
}
__attribute__((noinline)) void fn_0050f2a1(X86 *RECOMP_CTX c) {
    {   /* 0050f2a1 ADD ESP,0x8 */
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
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0050f2a4 MOV dword ptr [ESI],EAX */
    c->eip = 0x50f2a4u; recomp_jump(c, 0x50f2a6u); return;
}
__attribute__((noinline)) void fn_0050f2a6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0050f2a6 MOV ECX,EDI */
    {   /* 0050f2a8 CALL 0x44abf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f2adu);
        recomp_call(c, 0x44abf0u);
    }
    c->eip = 0x50f2a8u; recomp_jump(c, 0x50f2adu); return;
}
__attribute__((noinline)) void fn_0050f2ad(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0050f2ad MOV ECX,EDI */
    {   /* 0050f2af CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f2b4u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x50f2afu; recomp_jump(c, 0x50f2b4u); return;
}
__attribute__((noinline)) void fn_0050f2b4(X86 *RECOMP_CTX c) {
    {   /* 0050f2b4 CMP EAX,0x43445343 */
        uint32_t a_ = c->r[0], b_ = 0x43445343u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f2b9u; recomp_jump(c, 0x50f2dcu); return; }  /* 0050f2b9 JNE 0x50f2dc */
    c->eip = 0x50f2b9u; recomp_jump(c, 0x50f2bbu); return;
}
__attribute__((noinline)) void fn_0050f2bb(X86 *RECOMP_CTX c) {
    {   /* 0050f2bb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 0050f2bd LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0050f2c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0050f2c1 MOV ECX,EDI */
    {   /* 0050f2c3 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f2c8u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x50f2c3u; recomp_jump(c, 0x50f2c8u); return;
}
__attribute__((noinline)) void fn_0050f2c8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x124u));  /* 0050f2c8 MOV EDX,dword ptr [ESP + 0x124] */
    {   /* 0050f2cf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f2d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0050f2d1 MOV ECX,EBP */
    {   /* 0050f2d3 CALL 0x50f010 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f2d8u);
        recomp_call(c, 0x50f010u);
    }
    c->eip = 0x50f2d3u; recomp_jump(c, 0x50f2d8u); return;
}
__attribute__((noinline)) void fn_0050f2d8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050f2d8 MOV AL,0x1 */
    c->eip = 0x50f2dau; recomp_jump(c, 0x50f2e7u); return;  /* 0050f2da JMP 0x50f2e7 */
}
__attribute__((noinline)) void fn_0050f2dc(X86 *RECOMP_CTX c) {
    {   /* 0050f2dc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f2dd CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f2e2u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x50f2ddu; recomp_jump(c, 0x50f2e2u); return;
}
__attribute__((noinline)) void fn_0050f2e2(X86 *RECOMP_CTX c) {
    {   /* 0050f2e2 ADD ESP,0x4 */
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
    c->eip = 0x50f2e2u; recomp_jump(c, 0x50f2e5u); return;
}
__attribute__((noinline)) void fn_0050f2e5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0050f2e5 MOV AL,BL */
    c->eip = 0x50f2e5u; recomp_jump(c, 0x50f2e7u); return;
}
__attribute__((noinline)) void fn_0050f2e7(X86 *RECOMP_CTX c) {
    {   /* 0050f2e7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050f2e8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050f2e9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0050f2ea POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x108u));  /* 0050f2eb MOV ECX,dword ptr [ESP + 0x108] */
    {   /* 0050f2f2 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x50f2f7u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x50f2f2u; recomp_jump(c, 0x50f2f7u); return;
}
__attribute__((noinline)) void fn_0050f2f7(X86 *RECOMP_CTX c) {
    {   /* 0050f2f7 ADD ESP,0x10c */
        uint32_t a_ = c->r[4], b_ = 0x10cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0050f2fd RET 0xc */
}
__attribute__((noinline)) void fn_0050f300(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x114u));  /* 0050f300 MOV ECX,dword ptr [ESP + 0x114] */
    {   /* 0050f307 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050f308 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0050f309 MOV AL,BL */
    {   /* 0050f30b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0050f30c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x50f311u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x50f30cu; recomp_jump(c, 0x50f311u); return;
}
__attribute__((noinline)) void fn_0050f311(X86 *RECOMP_CTX c) {
    {   /* 0050f311 ADD ESP,0x10c */
        uint32_t a_ = c->r[4], b_ = 0x10cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0050f317 RET 0xc */
}
__attribute__((noinline)) void fn_0050f320(X86 *RECOMP_CTX c) {
    {   /* 0050f320 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f321 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f322 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0050f323 MOV EBX,ECX */
    {   /* 0050f325 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = 0xau;  /* 0050f327 MOV EDI,0xa */
    c->r[4] = c->r[4];  /* 0050f32c LEA ESP,dword ptr [ESP] */
    c->eip = 0x50f32cu; recomp_jump(c, 0x50f330u); return;
}
__attribute__((noinline)) void fn_0050f330(X86 *RECOMP_CTX c) {
    {   /* 0050f330 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0050f331 MOV ECX,EBX */
    {   /* 0050f333 CALL 0x50ef90 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f338u);
        recomp_call(c, 0x50ef90u);
    }
    c->eip = 0x50f333u; recomp_jump(c, 0x50f338u); return;
}
__attribute__((noinline)) void fn_0050f338(X86 *RECOMP_CTX c) {
    {   /* 0050f338 INC ESI */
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
    {   /* 0050f339 DEC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f33au; recomp_jump(c, 0x50f330u); return; }  /* 0050f33a JNE 0x50f330 */
    c->eip = 0x50f33au; recomp_jump(c, 0x50f33cu); return;
}
__attribute__((noinline)) void fn_0050f33c(X86 *RECOMP_CTX c) {
    {   /* 0050f33c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050f33d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050f33e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050f33f RET */
}
__attribute__((noinline)) void fn_0050f340(X86 *RECOMP_CTX c) {
    {   /* 0050f340 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f341 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f342 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f343 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0050f344 MOV EBP,ECX */
    {   /* 0050f346 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = 0xau;  /* 0050f348 MOV EDI,0xa */
    c->r[1] = c->r[1];  /* 0050f34d LEA ECX,dword ptr [ECX] */
    c->eip = 0x50f34du; recomp_jump(c, 0x50f350u); return;
}
__attribute__((noinline)) void fn_0050f350(X86 *RECOMP_CTX c) {
    {   /* 0050f350 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0050f351 MOV ECX,EBP */
    {   /* 0050f353 CALL 0x50ef90 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f358u);
        recomp_call(c, 0x50ef90u);
    }
    c->eip = 0x50f353u; recomp_jump(c, 0x50f358u); return;
}
__attribute__((noinline)) void fn_0050f358(X86 *RECOMP_CTX c) {
    {   /* 0050f358 INC ESI */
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
    {   /* 0050f359 DEC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f35au; recomp_jump(c, 0x50f350u); return; }  /* 0050f35a JNE 0x50f350 */
    c->eip = 0x50f35au; recomp_jump(c, 0x50f35cu); return;
}
__attribute__((noinline)) void fn_0050f35c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0050f35c MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0050f360 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50f362u; recomp_jump(c, 0x50f3d6u); return; }  /* 0050f362 JE 0x50f3d6 */
    c->eip = 0x50f362u; recomp_jump(c, 0x50f364u); return;
}
__attribute__((noinline)) void fn_0050f364(X86 *RECOMP_CTX c) {
    {   /* 0050f364 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f365 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0050f367 MOV dword ptr [ESP + 0x18],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xau));  /* 0050f36b MOV dword ptr [ESP + 0x10],0xa */
    c->eip = 0x50f36bu; recomp_jump(c, 0x50f373u); return;
}
__attribute__((noinline)) void fn_0050f373(X86 *RECOMP_CTX c) {
    {   /* 0050f373 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050f375 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x50f377u; recomp_jump(c, 0x50f380u); return; }  /* 0050f377 JL 0x50f380 */
    c->eip = 0x50f377u; recomp_jump(c, 0x50f379u); return;
}
__attribute__((noinline)) void fn_0050f379(X86 *RECOMP_CTX c) {
    {   /* 0050f379 CMP EBX,0xa */
        uint32_t a_ = c->r[3], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x50f37cu; recomp_jump(c, 0x50f380u); return; }  /* 0050f37c JGE 0x50f380 */
    c->eip = 0x50f37cu; recomp_jump(c, 0x50f37eu); return;
}
__attribute__((noinline)) void fn_0050f37e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0050f37e MOV ESI,dword ptr [EAX] */
    c->eip = 0x50f37eu; recomp_jump(c, 0x50f380u); return;
}
__attribute__((noinline)) void fn_0050f380(X86 *RECOMP_CTX c) {
    {   /* 0050f380 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50f382u; recomp_jump(c, 0x50f3beu); return; }  /* 0050f382 JE 0x50f3be */
    c->eip = 0x50f382u; recomp_jump(c, 0x50f384u); return;
}
__attribute__((noinline)) void fn_0050f384(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0050f384 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0050f387 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f389u; recomp_jump(c, 0x50f390u); return; }  /* 0050f389 JNE 0x50f390 */
    c->eip = 0x50f389u; recomp_jump(c, 0x50f38bu); return;
}
__attribute__((noinline)) void fn_0050f38b(X86 *RECOMP_CTX c) {
    {   /* 0050f38b CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x50f38eu; recomp_jump(c, 0x50f3beu); return; }  /* 0050f38e JE 0x50f3be */
    c->eip = 0x50f38eu; recomp_jump(c, 0x50f390u); return;
}
__attribute__((noinline)) void fn_0050f390(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0050f390 MOV EDI,dword ptr [ESI] */
    {   /* 0050f392 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f394 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f399u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x50f394u; recomp_jump(c, 0x50f399u); return;
}
__attribute__((noinline)) void fn_0050f399(X86 *RECOMP_CTX c) {
    {   /* 0050f399 ADD ESP,0x4 */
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
    {   /* 0050f39c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50f39eu; recomp_jump(c, 0x50f3aeu); return; }  /* 0050f39e JE 0x50f3ae */
    c->eip = 0x50f39eu; recomp_jump(c, 0x50f3a0u); return;
}
__attribute__((noinline)) void fn_0050f3a0(X86 *RECOMP_CTX c) {
    {   /* 0050f3a0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50f3a2u; recomp_jump(c, 0x50f3aeu); return; }  /* 0050f3a2 JE 0x50f3ae */
    c->eip = 0x50f3a2u; recomp_jump(c, 0x50f3a4u); return;
}
__attribute__((noinline)) void fn_0050f3a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0050f3a4 MOV ECX,dword ptr [EDI] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0050f3a6 MOV dword ptr [EAX],ECX */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[7] + 0x4u))) & 0xffu);  /* 0050f3a8 MOV DL,byte ptr [EDI + 0x4] */
    wr8((c->r[0] + 0x4u), (uint8_t)((uint8_t)c->r[2]));  /* 0050f3ab MOV byte ptr [EAX + 0x4],DL */
    c->eip = 0x50f3abu; recomp_jump(c, 0x50f3aeu); return;
}
__attribute__((noinline)) void fn_0050f3ae(X86 *RECOMP_CTX c) {
    {   /* 0050f3ae PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f3af PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0050f3b0 MOV ECX,EBP */
    {   /* 0050f3b2 CALL 0x50f010 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f3b7u);
        recomp_call(c, 0x50f010u);
    }
    c->eip = 0x50f3b2u; recomp_jump(c, 0x50f3b7u); return;
}
__attribute__((noinline)) void fn_0050f3b7(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0050f3b7 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0050f3ba TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f3bcu; recomp_jump(c, 0x50f384u); return; }  /* 0050f3bc JNE 0x50f384 */
    c->eip = 0x50f3bcu; recomp_jump(c, 0x50f3beu); return;
}
__attribute__((noinline)) void fn_0050f3be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0050f3be MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0050f3c2 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0050f3c6 ADD EAX,0x4 */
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
    {   /* 0050f3c9 INC EBX */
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
    {   /* 0050f3ca DEC ECX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0050f3cb MOV dword ptr [ESP + 0x18],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0050f3cf MOV dword ptr [ESP + 0x10],ECX */
    if (!c->eflags_zf) { c->eip = 0x50f3d3u; recomp_jump(c, 0x50f373u); return; }  /* 0050f3d3 JNE 0x50f373 */
    c->eip = 0x50f3d3u; recomp_jump(c, 0x50f3d5u); return;
}
__attribute__((noinline)) void fn_0050f3d5(X86 *RECOMP_CTX c) {
    {   /* 0050f3d5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x50f3d5u; recomp_jump(c, 0x50f3d6u); return;
}
__attribute__((noinline)) void fn_0050f3d6(X86 *RECOMP_CTX c) {
    {   /* 0050f3d6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050f3d7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050f3d8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0050f3d9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f3da RET 0x4 */
}
__attribute__((noinline)) void fn_0050f3e0(X86 *RECOMP_CTX c) {
L_0050f3e0: ;
    {   /* 0050f3e0 ADD ECX,0x80 */
        uint32_t a_ = c->r[1], b_ = 0x80u;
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
L_0050f3e6: ;
    c->r[0] = rd32(c->r[1]);  /* 0050f3e6 MOV EAX,dword ptr [ECX] */
L_0050f3e8: ;
    {   /* 0050f3e8 JMP dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0050f3f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0050f3f0 MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] + 0x84u), (uint32_t)(c->r[0]));  /* 0050f3f4 MOV dword ptr [ECX + 0x84],EAX */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x4u));  /* 0050f3fa MOV dword ptr [ESP + 0x4],0x4 */
    c->eip = 0x50f402u; recomp_jump(c, 0x464b80u); return;  /* 0050f402 JMP 0x464b80 */
}
__attribute__((noinline)) void fn_0050f410(X86 *RECOMP_CTX c) {
    {   /* 0050f410 CMP byte ptr [ECX + 0x4],0x24 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x24u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050f414 MOV AL,0x1 */
    if (!c->eflags_zf) { c->eip = 0x50f416u; recomp_jump(c, 0x50f429u); return; }  /* 0050f416 JNE 0x50f429 */
    c->eip = 0x50f416u; recomp_jump(c, 0x50f418u); return;
}
__attribute__((noinline)) void fn_0050f418(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x28u));  /* 0050f418 MOV EDX,dword ptr [ECX + 0x28] */
    c->r[2] = shr32_f(c, c->r[2], 0x4u);  /* 0050f41b SHR EDX,0x4 */
    {   /* 0050f41e TEST AL,DL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f420u; recomp_jump(c, 0x50f429u); return; }  /* 0050f420 JNE 0x50f429 */
    c->eip = 0x50f420u; recomp_jump(c, 0x50f422u); return;
}
__attribute__((noinline)) void fn_0050f422(X86 *RECOMP_CTX c) {
    {   /* 0050f422 TEST byte ptr [ECX + 0x28],AL */
        uint32_t r_ = (rd8((c->r[1] + 0x28u)) & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f425u; recomp_jump(c, 0x50f429u); return; }  /* 0050f425 JNE 0x50f429 */
    c->eip = 0x50f425u; recomp_jump(c, 0x50f427u); return;
}
__attribute__((noinline)) void fn_0050f427(X86 *RECOMP_CTX c) {
    {   /* 0050f427 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x50f427u; recomp_jump(c, 0x50f429u); return;
}
__attribute__((noinline)) void fn_0050f429(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050f429 RET */
}
__attribute__((noinline)) void fn_0050f430(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x4u))) & 0xffu);  /* 0050f430 MOV AL,byte ptr [ECX + 0x4] */
    {   /* 0050f433 CMP AL,0x24 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x24u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f435u; recomp_jump(c, 0x50f459u); return; }  /* 0050f435 JNE 0x50f459 */
    c->eip = 0x50f435u; recomp_jump(c, 0x50f437u); return;
}
__attribute__((noinline)) void fn_0050f437(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x28u));  /* 0050f437 MOV EDX,dword ptr [ECX + 0x28] */
    c->r[2] = shr32_f(c, c->r[2], 0x4u);  /* 0050f43a SHR EDX,0x4 */
    {   /* 0050f43d TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f440u; recomp_jump(c, 0x50f448u); return; }  /* 0050f440 JNE 0x50f448 */
    c->eip = 0x50f440u; recomp_jump(c, 0x50f442u); return;
}
__attribute__((noinline)) void fn_0050f442(X86 *RECOMP_CTX c) {
    {   /* 0050f442 TEST byte ptr [ECX + 0x28],0x1 */
        uint32_t r_ = (rd8((c->r[1] + 0x28u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50f446u; recomp_jump(c, 0x50f456u); return; }  /* 0050f446 JE 0x50f456 */
    c->eip = 0x50f446u; recomp_jump(c, 0x50f448u); return;
}
__attribute__((noinline)) void fn_0050f448(X86 *RECOMP_CTX c) {
    {   /* 0050f448 CMP AL,0x24 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x24u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f44au; recomp_jump(c, 0x50f459u); return; }  /* 0050f44a JNE 0x50f459 */
    c->eip = 0x50f44au; recomp_jump(c, 0x50f44cu); return;
}
__attribute__((noinline)) void fn_0050f44c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 0050f44c MOV EAX,dword ptr [ECX + 0x28] */
    c->r[0] = shr32_f(c, c->r[0], 0x12u);  /* 0050f44f SHR EAX,0x12 */
    {   /* 0050f452 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50f454u; recomp_jump(c, 0x50f459u); return; }  /* 0050f454 JE 0x50f459 */
    c->eip = 0x50f454u; recomp_jump(c, 0x50f456u); return;
}
__attribute__((noinline)) void fn_0050f456(X86 *RECOMP_CTX c) {
    {   /* 0050f456 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050f458 RET */
}
__attribute__((noinline)) void fn_0050f459(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050f459 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050f45b RET */
}
__attribute__((noinline)) void fn_0050f460(X86 *RECOMP_CTX c) {
    {   /* 0050f460 CMP byte ptr [ECX + 0x4],0x24 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x24u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050f464 MOV AL,0x1 */
    if (!c->eflags_zf) { c->eip = 0x50f466u; recomp_jump(c, 0x50f479u); return; }  /* 0050f466 JNE 0x50f479 */
    c->eip = 0x50f466u; recomp_jump(c, 0x50f468u); return;
}
__attribute__((noinline)) void fn_0050f468(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x28u));  /* 0050f468 MOV EDX,dword ptr [ECX + 0x28] */
    c->r[2] = shr32_f(c, c->r[2], 0x6u);  /* 0050f46b SHR EDX,0x6 */
    {   /* 0050f46e TEST AL,DL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f470u; recomp_jump(c, 0x50f479u); return; }  /* 0050f470 JNE 0x50f479 */
    c->eip = 0x50f470u; recomp_jump(c, 0x50f472u); return;
}
__attribute__((noinline)) void fn_0050f472(X86 *RECOMP_CTX c) {
    {   /* 0050f472 TEST byte ptr [ECX + 0x28],AL */
        uint32_t r_ = (rd8((c->r[1] + 0x28u)) & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f475u; recomp_jump(c, 0x50f479u); return; }  /* 0050f475 JNE 0x50f479 */
    c->eip = 0x50f475u; recomp_jump(c, 0x50f477u); return;
}
__attribute__((noinline)) void fn_0050f477(X86 *RECOMP_CTX c) {
    {   /* 0050f477 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x50f477u; recomp_jump(c, 0x50f479u); return;
}
__attribute__((noinline)) void fn_0050f479(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050f479 RET */
}
__attribute__((noinline)) void fn_0050f480(X86 *RECOMP_CTX c) {
    {   /* 0050f480 CMP byte ptr [ECX + 0x4],0x24 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x24u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f484u; recomp_jump(c, 0x50f48fu); return; }  /* 0050f484 JNE 0x50f48f */
    c->eip = 0x50f484u; recomp_jump(c, 0x50f486u); return;
}
__attribute__((noinline)) void fn_0050f486(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 0050f486 MOV EAX,dword ptr [ECX + 0x28] */
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 0050f489 SHR EAX,0x5 */
    {   /* 0050f48c AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050f48e RET */
}
__attribute__((noinline)) void fn_0050f48f(X86 *RECOMP_CTX c) {
    {   /* 0050f48f XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050f491 RET */
}
__attribute__((noinline)) void fn_0050f4a0(X86 *RECOMP_CTX c) {
    {   /* 0050f4a0 CMP byte ptr [ECX + 0x4],0x24 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x24u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f4a4u; recomp_jump(c, 0x50f4afu); return; }  /* 0050f4a4 JNE 0x50f4af */
    c->eip = 0x50f4a4u; recomp_jump(c, 0x50f4a6u); return;
}
__attribute__((noinline)) void fn_0050f4a6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 0050f4a6 MOV EAX,dword ptr [ECX + 0x28] */
    c->r[0] = shr32_f(c, c->r[0], 0x2u);  /* 0050f4a9 SHR EAX,0x2 */
    {   /* 0050f4ac AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050f4ae RET */
}
__attribute__((noinline)) void fn_0050f4af(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050f4af MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050f4b1 RET */
}
__attribute__((noinline)) void fn_0050f4c0(X86 *RECOMP_CTX c) {
    {   /* 0050f4c0 CMP byte ptr [ECX + 0x4],0x23 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x23u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f4c4u; recomp_jump(c, 0x50f4cfu); return; }  /* 0050f4c4 JNE 0x50f4cf */
    c->eip = 0x50f4c4u; recomp_jump(c, 0x50f4c6u); return;
}
__attribute__((noinline)) void fn_0050f4c6(X86 *RECOMP_CTX c) {
    {   /* 0050f4c6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x28u))) & 0xffu);  /* 0050f4c8 MOV AL,byte ptr [ECX + 0x28] */
    {   /* 0050f4cb AND EAX,0x1 */
        uint32_t r_ = (c->r[0] & 0x1u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050f4ce RET */
}
__attribute__((noinline)) void fn_0050f4cf(X86 *RECOMP_CTX c) {
    {   /* 0050f4cf OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050f4d2 RET */
}
__attribute__((noinline)) void fn_0050f4e0(X86 *RECOMP_CTX c) {
    {   /* 0050f4e0 CMP byte ptr [ECX + 0x4],0x23 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x23u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f4e4u; recomp_jump(c, 0x50f4efu); return; }  /* 0050f4e4 JNE 0x50f4ef */
    c->eip = 0x50f4e4u; recomp_jump(c, 0x50f4e6u); return;
}
__attribute__((noinline)) void fn_0050f4e6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 0050f4e6 MOV EAX,dword ptr [ECX + 0x28] */
    c->r[0] = shr32_f(c, c->r[0], 0x4u);  /* 0050f4e9 SHR EAX,0x4 */
    {   /* 0050f4ec AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050f4ee RET */
}
__attribute__((noinline)) void fn_0050f4ef(X86 *RECOMP_CTX c) {
    {   /* 0050f4ef XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050f4f1 RET */
}
__attribute__((noinline)) void fn_0050f500(X86 *RECOMP_CTX c) {
    {   /* 0050f500 CMP byte ptr [ECX + 0x4],0x23 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x23u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50f504u; recomp_jump(c, 0x50f52cu); return; }  /* 0050f504 JNE 0x50f52c */
    c->eip = 0x50f504u; recomp_jump(c, 0x50f506u); return;
}
__attribute__((noinline)) void fn_0050f506(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0050f506 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 0050f50a ADD ECX,0x24 */
        uint32_t a_ = c->r[1], b_ = 0x24u;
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
    {   /* 0050f50d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0050f50f MOV EAX,dword ptr [ECX + 0x4] */
    if (c->eflags_zf) { c->eip = 0x50f512u; recomp_jump(c, 0x50f519u); return; }  /* 0050f512 JE 0x50f519 */
    c->eip = 0x50f512u; recomp_jump(c, 0x50f514u); return;
}
__attribute__((noinline)) void fn_0050f514(X86 *RECOMP_CTX c) {
    {   /* 0050f514 OR EAX,0x10 */
        uint32_t r_ = (c->r[0] | 0x10u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x50f517u; recomp_jump(c, 0x50f51cu); return;  /* 0050f517 JMP 0x50f51c */
}
__attribute__((noinline)) void fn_0050f519(X86 *RECOMP_CTX c) {
    {   /* 0050f519 AND EAX,0xffffffef */
        uint32_t r_ = (c->r[0] & 0xffffffefu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x50f519u; recomp_jump(c, 0x50f51cu); return;
}
__attribute__((noinline)) void fn_0050f51c(X86 *RECOMP_CTX c) {
L_0050f51c: ;
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0050f51c MOV dword ptr [ECX + 0x4],EAX */
L_0050f51f: ;
    c->r[0] = rd32(c->r[1]);  /* 0050f51f MOV EAX,dword ptr [ECX] */
L_0050f521: ;
    wr32((c->r[4] + 0x4u), (uint32_t)(0x10u));  /* 0050f521 MOV dword ptr [ESP + 0x4],0x10 */
L_0050f529: ;
    {   /* 0050f529 JMP dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0050f52c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f52c RET 0x4 */
}
__attribute__((noinline)) void fn_0050f530(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0050f530 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 0050f534 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050f536 CMP EDX,0x27 */
        uint32_t a_ = c->r[2], b_ = 0x27u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050f539 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x50f53au; recomp_jump(c, 0x50f66eu); return; }  /* 0050f53a JA 0x50f66e */
    c->eip = 0x50f53au; recomp_jump(c, 0x50f540u); return;
}
__attribute__((noinline)) void fn_0050f540(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)(rd8((c->r[2] + 0x50f6c8u)));  /* 0050f540 MOVZX ESI,byte ptr [EDX + 0x50f6c8] */
    {   /* 0050f547 JMP dword ptr [ESI*0x4 + 0x50f684] */
        uint32_t t_ = rd32((c->r[6] * 4u + 0x50f684u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0050f54e(X86 *RECOMP_CTX c) {
    {   /* 0050f54e PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f550 ADD ECX,0x88 */
        uint32_t a_ = c->r[1], b_ = 0x88u;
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
    {   /* 0050f556 CALL 0x4627b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f55bu);
        recomp_call(c, 0x4627b0u);
    }
    c->eip = 0x50f556u; recomp_jump(c, 0x50f55bu); return;
}
__attribute__((noinline)) void fn_0050f55b(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0050f55b MOVZX EAX,AL */
    {   /* 0050f55e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f55f RET 0x4 */
}
__attribute__((noinline)) void fn_0050f562(X86 *RECOMP_CTX c) {
    {   /* 0050f562 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f564 ADD ECX,0x88 */
        uint32_t a_ = c->r[1], b_ = 0x88u;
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
    {   /* 0050f56a CALL 0x4627b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f56fu);
        recomp_call(c, 0x4627b0u);
    }
    c->eip = 0x50f56au; recomp_jump(c, 0x50f56fu); return;
}
__attribute__((noinline)) void fn_0050f56f(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0050f56f MOVZX EAX,AL */
    {   /* 0050f572 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f573 RET 0x4 */
}
__attribute__((noinline)) void fn_0050f576(X86 *RECOMP_CTX c) {
    {   /* 0050f576 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f578 ADD ECX,0x88 */
        uint32_t a_ = c->r[1], b_ = 0x88u;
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
    {   /* 0050f57e CALL 0x4627b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f583u);
        recomp_call(c, 0x4627b0u);
    }
    c->eip = 0x50f57eu; recomp_jump(c, 0x50f583u); return;
}
__attribute__((noinline)) void fn_0050f583(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0050f583 MOVZX EAX,AL */
    {   /* 0050f586 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f587 RET 0x4 */
}
__attribute__((noinline)) void fn_0050f58a(X86 *RECOMP_CTX c) {
    {   /* 0050f58a PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f58c ADD ECX,0x88 */
        uint32_t a_ = c->r[1], b_ = 0x88u;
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
    {   /* 0050f592 CALL 0x4627b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f597u);
        recomp_call(c, 0x4627b0u);
    }
    c->eip = 0x50f592u; recomp_jump(c, 0x50f597u); return;
}
__attribute__((noinline)) void fn_0050f597(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0050f597 MOVZX EAX,AL */
    {   /* 0050f59a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f59b RET 0x4 */
}
__attribute__((noinline)) void fn_0050f59e(X86 *RECOMP_CTX c) {
    {   /* 0050f59e PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f5a0 ADD ECX,0x88 */
        uint32_t a_ = c->r[1], b_ = 0x88u;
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
    {   /* 0050f5a6 CALL 0x4627b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f5abu);
        recomp_call(c, 0x4627b0u);
    }
    c->eip = 0x50f5a6u; recomp_jump(c, 0x50f5abu); return;
}
__attribute__((noinline)) void fn_0050f5ab(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0050f5ab MOVZX EAX,AL */
    {   /* 0050f5ae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f5af RET 0x4 */
}
__attribute__((noinline)) void fn_0050f5b2(X86 *RECOMP_CTX c) {
    {   /* 0050f5b2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f5b4 ADD ECX,0x88 */
        uint32_t a_ = c->r[1], b_ = 0x88u;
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
    {   /* 0050f5ba CALL 0x4627b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f5bfu);
        recomp_call(c, 0x4627b0u);
    }
    c->eip = 0x50f5bau; recomp_jump(c, 0x50f5bfu); return;
}
__attribute__((noinline)) void fn_0050f5bf(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0050f5bf MOVZX EAX,AL */
    {   /* 0050f5c2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f5c3 RET 0x4 */
}
__attribute__((noinline)) void fn_0050f5c6(X86 *RECOMP_CTX c) {
    {   /* 0050f5c6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f5c8 ADD ECX,0x88 */
        uint32_t a_ = c->r[1], b_ = 0x88u;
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
    {   /* 0050f5ce CALL 0x4627b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f5d3u);
        recomp_call(c, 0x4627b0u);
    }
    c->eip = 0x50f5ceu; recomp_jump(c, 0x50f5d3u); return;
}
__attribute__((noinline)) void fn_0050f5d3(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0050f5d3 MOVZX EAX,AL */
    {   /* 0050f5d6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f5d7 RET 0x4 */
}
__attribute__((noinline)) void fn_0050f5da(X86 *RECOMP_CTX c) {
    {   /* 0050f5da PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f5dc ADD ECX,0x88 */
        uint32_t a_ = c->r[1], b_ = 0x88u;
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
    {   /* 0050f5e2 CALL 0x4627b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f5e7u);
        recomp_call(c, 0x4627b0u);
    }
    c->eip = 0x50f5e2u; recomp_jump(c, 0x50f5e7u); return;
}
__attribute__((noinline)) void fn_0050f5e7(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0050f5e7 MOVZX EAX,AL */
    {   /* 0050f5ea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f5eb RET 0x4 */
}
__attribute__((noinline)) void fn_0050f5ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x80u));  /* 0050f5ee MOV EAX,dword ptr [ECX + 0x80] */
    {   /* 0050f5f4 ADD ECX,0x80 */
        uint32_t a_ = c->r[1], b_ = 0x80u;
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
    {   /* 0050f5fa CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x50f5fdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50f5fau; recomp_jump(c, 0x50f5fdu); return;
}
__attribute__((noinline)) void fn_0050f5fd(X86 *RECOMP_CTX c) {
    {   /* 0050f5fd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f5fe RET 0x4 */
}
__attribute__((noinline)) void fn_0050f601(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x24u));  /* 0050f601 MOV EDX,dword ptr [ECX + 0x24] */
    {   /* 0050f604 ADD ECX,0x24 */
        uint32_t a_ = c->r[1], b_ = 0x24u;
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
    {   /* 0050f607 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x50f60au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50f607u; recomp_jump(c, 0x50f60au); return;
}
__attribute__((noinline)) void fn_0050f60a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0050f60a MOVZX EAX,AX */
    {   /* 0050f60d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f60e RET 0x4 */
}
__attribute__((noinline)) void fn_0050f611(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 0050f611 MOV EAX,dword ptr [ECX + 0x24] */
    {   /* 0050f614 ADD ECX,0x24 */
        uint32_t a_ = c->r[1], b_ = 0x24u;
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
    {   /* 0050f617 CALL dword ptr [EAX + 0x48] */
        uint32_t t_ = rd32((c->r[0] + 0x48u));
        c->r[4] -= 4; wr32(c->r[4], 0x50f61au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50f617u; recomp_jump(c, 0x50f61au); return;
}
__attribute__((noinline)) void fn_0050f61a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0050f61a MOVZX EAX,AX */
    {   /* 0050f61d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f61e RET 0x4 */
}
__attribute__((noinline)) void fn_0050f621(X86 *RECOMP_CTX c) {
    {   /* 0050f621 ADD ECX,0x44 */
        uint32_t a_ = c->r[1], b_ = 0x44u;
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
    {   /* 0050f624 CALL 0x463700 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f629u);
        recomp_call(c, 0x463700u);
    }
    c->eip = 0x50f624u; recomp_jump(c, 0x50f629u); return;
}
__attribute__((noinline)) void fn_0050f629(X86 *RECOMP_CTX c) {
    {   /* 0050f629 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f62eu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x50f629u; recomp_jump(c, 0x50f62eu); return;
}
__attribute__((noinline)) void fn_0050f62e(X86 *RECOMP_CTX c) {
    {   /* 0050f62e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f62f RET 0x4 */
}
__attribute__((noinline)) void fn_0050f632(X86 *RECOMP_CTX c) {
    {   /* 0050f632 ADD ECX,0x68 */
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
    {   /* 0050f635 CALL 0x52d7e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f63au);
        recomp_call(c, 0x52d7e0u);
    }
    c->eip = 0x50f635u; recomp_jump(c, 0x50f63au); return;
}
__attribute__((noinline)) void fn_0050f63a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0050f63a MOVZX EAX,AL */
    {   /* 0050f63d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f63e RET 0x4 */
}
__attribute__((noinline)) void fn_0050f641(X86 *RECOMP_CTX c) {
    {   /* 0050f641 ADD ECX,0x68 */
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
    {   /* 0050f644 CALL 0x461d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f649u);
        recomp_call(c, 0x461d60u);
    }
    c->eip = 0x50f644u; recomp_jump(c, 0x50f649u); return;
}
__attribute__((noinline)) void fn_0050f649(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0050f649 MOVZX EAX,AL */
    {   /* 0050f64c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f64d RET 0x4 */
}
__attribute__((noinline)) void fn_0050f650(X86 *RECOMP_CTX c) {
    {   /* 0050f650 ADD ECX,0x68 */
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
    {   /* 0050f653 CALL 0x461d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f658u);
        recomp_call(c, 0x461d90u);
    }
    c->eip = 0x50f653u; recomp_jump(c, 0x50f658u); return;
}
__attribute__((noinline)) void fn_0050f658(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0050f658 MOVZX EAX,AL */
    {   /* 0050f65b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f65c RET 0x4 */
}
__attribute__((noinline)) void fn_0050f65f(X86 *RECOMP_CTX c) {
    {   /* 0050f65f ADD ECX,0x68 */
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
    {   /* 0050f662 CALL 0x461dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f667u);
        recomp_call(c, 0x461dc0u);
    }
    c->eip = 0x50f662u; recomp_jump(c, 0x50f667u); return;
}
__attribute__((noinline)) void fn_0050f667(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0050f667 MOVZX EAX,AL */
    {   /* 0050f66a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f66b RET 0x4 */
}
__attribute__((noinline)) void fn_0050f66e(X86 *RECOMP_CTX c) {
    {   /* 0050f66e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f66f ADD ECX,0xd0 */
        uint32_t a_ = c->r[1], b_ = 0xd0u;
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
    {   /* 0050f675 CALL 0x648430 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f67au);
        recomp_call(c, 0x648430u);
    }
    c->eip = 0x50f675u; recomp_jump(c, 0x50f67au); return;
}
__attribute__((noinline)) void fn_0050f67a(X86 *RECOMP_CTX c) {
    {   /* 0050f67a CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f67fu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x50f67au; recomp_jump(c, 0x50f67fu); return;
}
__attribute__((noinline)) void fn_0050f67f(X86 *RECOMP_CTX c) {
    {   /* 0050f67f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f680 RET 0x4 */
}
__attribute__((noinline)) void fn_0050f6f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0050f6f0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0050f6f4 CMP EAX,0x27 */
        uint32_t a_ = c->r[0], b_ = 0x27u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050f6f7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0050f6f8 MOV ESI,ECX */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x50f6fau; recomp_jump(c, 0x50f834u); return; }  /* 0050f6fa JA 0x50f834 */
    c->eip = 0x50f6fau; recomp_jump(c, 0x50f700u); return;
}
__attribute__((noinline)) void fn_0050f700(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x50f898u)));  /* 0050f700 MOVZX ECX,byte ptr [EAX + 0x50f898] */
    {   /* 0050f707 JMP dword ptr [ECX*0x4 + 0x50f858] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x50f858u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0050f70e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0050f70e MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0050f712 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f713 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x88u);  /* 0050f715 LEA ECX,dword ptr [ESI + 0x88] */
    {   /* 0050f71b CALL 0x4627d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f720u);
        recomp_call(c, 0x4627d0u);
    }
    c->eip = 0x50f71bu; recomp_jump(c, 0x50f720u); return;
}
__attribute__((noinline)) void fn_0050f720(X86 *RECOMP_CTX c) {
    {   /* 0050f720 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f721 RET 0x8 */
}
__attribute__((noinline)) void fn_0050f724(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0050f724 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0050f728 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f729 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x88u);  /* 0050f72b LEA ECX,dword ptr [ESI + 0x88] */
    {   /* 0050f731 CALL 0x4627d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f736u);
        recomp_call(c, 0x4627d0u);
    }
    c->eip = 0x50f731u; recomp_jump(c, 0x50f736u); return;
}
__attribute__((noinline)) void fn_0050f736(X86 *RECOMP_CTX c) {
    {   /* 0050f736 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f737 RET 0x8 */
}
__attribute__((noinline)) void fn_0050f73a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0050f73a MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0050f73e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f73f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x88u);  /* 0050f741 LEA ECX,dword ptr [ESI + 0x88] */
    {   /* 0050f747 CALL 0x4627d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f74cu);
        recomp_call(c, 0x4627d0u);
    }
    c->eip = 0x50f747u; recomp_jump(c, 0x50f74cu); return;
}
__attribute__((noinline)) void fn_0050f74c(X86 *RECOMP_CTX c) {
    {   /* 0050f74c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f74d RET 0x8 */
}
__attribute__((noinline)) void fn_0050f750(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0050f750 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0050f754 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f755 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x88u);  /* 0050f757 LEA ECX,dword ptr [ESI + 0x88] */
    {   /* 0050f75d CALL 0x4627d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f762u);
        recomp_call(c, 0x4627d0u);
    }
    c->eip = 0x50f75du; recomp_jump(c, 0x50f762u); return;
}
__attribute__((noinline)) void fn_0050f762(X86 *RECOMP_CTX c) {
    {   /* 0050f762 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f763 RET 0x8 */
}
__attribute__((noinline)) void fn_0050f766(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0050f766 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0050f76a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f76b PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x88u);  /* 0050f76d LEA ECX,dword ptr [ESI + 0x88] */
    {   /* 0050f773 CALL 0x4627d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f778u);
        recomp_call(c, 0x4627d0u);
    }
    c->eip = 0x50f773u; recomp_jump(c, 0x50f778u); return;
}
__attribute__((noinline)) void fn_0050f778(X86 *RECOMP_CTX c) {
    {   /* 0050f778 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f779 RET 0x8 */
}
__attribute__((noinline)) void fn_0050f77c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0050f77c MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0050f780 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f781 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x88u);  /* 0050f783 LEA ECX,dword ptr [ESI + 0x88] */
    {   /* 0050f789 CALL 0x4627d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f78eu);
        recomp_call(c, 0x4627d0u);
    }
    c->eip = 0x50f789u; recomp_jump(c, 0x50f78eu); return;
}
__attribute__((noinline)) void fn_0050f78e(X86 *RECOMP_CTX c) {
    {   /* 0050f78e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f78f RET 0x8 */
}
__attribute__((noinline)) void fn_0050f792(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0050f792 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0050f796 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f797 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x88u);  /* 0050f799 LEA ECX,dword ptr [ESI + 0x88] */
    {   /* 0050f79f CALL 0x4627d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f7a4u);
        recomp_call(c, 0x4627d0u);
    }
    c->eip = 0x50f79fu; recomp_jump(c, 0x50f7a4u); return;
}
__attribute__((noinline)) void fn_0050f7a4(X86 *RECOMP_CTX c) {
    {   /* 0050f7a4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f7a5 RET 0x8 */
}
__attribute__((noinline)) void fn_0050f7a8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0050f7a8 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0050f7ac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f7ad PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x88u);  /* 0050f7af LEA ECX,dword ptr [ESI + 0x88] */
    {   /* 0050f7b5 CALL 0x4627d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f7bau);
        recomp_call(c, 0x4627d0u);
    }
    c->eip = 0x50f7b5u; recomp_jump(c, 0x50f7bau); return;
}
__attribute__((noinline)) void fn_0050f7ba(X86 *RECOMP_CTX c) {
    {   /* 0050f7ba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f7bb RET 0x8 */
}
__attribute__((noinline)) void fn_0050f7be(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0050f7be MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0050f7c2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050f7c3 MOV ECX,ESI */
    {   /* 0050f7c5 CALL 0x50f3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f7cau);
        recomp_call(c, 0x50f3f0u);
    }
    c->eip = 0x50f7c5u; recomp_jump(c, 0x50f7cau); return;
}
__attribute__((noinline)) void fn_0050f7ca(X86 *RECOMP_CTX c) {
    {   /* 0050f7ca POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f7cb RET 0x8 */
}
__attribute__((noinline)) void fn_0050f7ce(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0050f7ce MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0050f7d2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x24u);  /* 0050f7d3 LEA ECX,dword ptr [ESI + 0x24] */
    {   /* 0050f7d6 CALL 0x461030 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f7dbu);
        recomp_call(c, 0x461030u);
    }
    c->eip = 0x50f7d6u; recomp_jump(c, 0x50f7dbu); return;
}
__attribute__((noinline)) void fn_0050f7db(X86 *RECOMP_CTX c) {
    {   /* 0050f7db POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f7dc RET 0x8 */
}
__attribute__((noinline)) void fn_0050f7df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0050f7df MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0050f7e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x24u);  /* 0050f7e4 LEA ECX,dword ptr [ESI + 0x24] */
    {   /* 0050f7e7 CALL 0x461010 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f7ecu);
        recomp_call(c, 0x461010u);
    }
    c->eip = 0x50f7e7u; recomp_jump(c, 0x50f7ecu); return;
}
__attribute__((noinline)) void fn_0050f7ec(X86 *RECOMP_CTX c) {
    {   /* 0050f7ec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f7ed RET 0x8 */
}
__attribute__((noinline)) void fn_0050f7f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0050f7f0 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0050f7f4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x68u);  /* 0050f7f5 LEA ECX,dword ptr [ESI + 0x68] */
    {   /* 0050f7f8 CALL 0x461d40 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f7fdu);
        recomp_call(c, 0x461d40u);
    }
    c->eip = 0x50f7f8u; recomp_jump(c, 0x50f7fdu); return;
}
__attribute__((noinline)) void fn_0050f7fd(X86 *RECOMP_CTX c) {
    {   /* 0050f7fd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f7fe RET 0x8 */
}
__attribute__((noinline)) void fn_0050f801(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0050f801 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0050f805 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x68u);  /* 0050f806 LEA ECX,dword ptr [ESI + 0x68] */
    {   /* 0050f809 CALL 0x461d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f80eu);
        recomp_call(c, 0x461d70u);
    }
    c->eip = 0x50f809u; recomp_jump(c, 0x50f80eu); return;
}
__attribute__((noinline)) void fn_0050f80e(X86 *RECOMP_CTX c) {
    {   /* 0050f80e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f80f RET 0x8 */
}
__attribute__((noinline)) void fn_0050f812(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0050f812 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0050f816 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x68u);  /* 0050f817 LEA ECX,dword ptr [ESI + 0x68] */
    {   /* 0050f81a CALL 0x461da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f81fu);
        recomp_call(c, 0x461da0u);
    }
    c->eip = 0x50f81au; recomp_jump(c, 0x50f81fu); return;
}
__attribute__((noinline)) void fn_0050f81f(X86 *RECOMP_CTX c) {
    {   /* 0050f81f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f820 RET 0x8 */
}
__attribute__((noinline)) void fn_0050f823(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0050f823 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0050f827 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x68u);  /* 0050f828 LEA ECX,dword ptr [ESI + 0x68] */
    {   /* 0050f82b CALL 0x461dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f830u);
        recomp_call(c, 0x461dd0u);
    }
    c->eip = 0x50f82bu; recomp_jump(c, 0x50f830u); return;
}
__attribute__((noinline)) void fn_0050f830(X86 *RECOMP_CTX c) {
    {   /* 0050f830 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f831 RET 0x8 */
}
__attribute__((noinline)) void fn_0050f834(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0050f834 FILD dword ptr [ESP + 0xc] */
    {   /* 0050f838 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0xd0u);  /* 0050f839 LEA ECX,dword ptr [ESI + 0xd0] */
    {   /* 0050f83f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0050f842 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f843 CALL 0x6483b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f848u);
        recomp_call(c, 0x6483b0u);
    }
    c->eip = 0x50f843u; recomp_jump(c, 0x50f848u); return;
}
__attribute__((noinline)) void fn_0050f848(X86 *RECOMP_CTX c) {
    {   /* 0050f848 PUSH 0x10000000 */
        uint32_t v_ = 0x10000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050f84d MOV ECX,ESI */
    {   /* 0050f84f CALL 0x464b80 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f854u);
        recomp_call(c, 0x464b80u);
    }
    c->eip = 0x50f84fu; recomp_jump(c, 0x50f854u); return;
}
__attribute__((noinline)) void fn_0050f854(X86 *RECOMP_CTX c) {
    {   /* 0050f854 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0050f855 RET 0x8 */
}
__attribute__((noinline)) void fn_0050f8c0(X86 *RECOMP_CTX c) {
    {   /* 0050f8c0 TEST dword ptr [ESP + 0x4],0x10000000 */
        uint32_t r_ = (rd32((c->r[4] + 0x4u)) & 0x10000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50f8c8u; recomp_jump(c, 0x50f8d5u); return; }  /* 0050f8c8 JE 0x50f8d5 */
    c->eip = 0x50f8c8u; recomp_jump(c, 0x50f8cau); return;
}
__attribute__((noinline)) void fn_0050f8ca(X86 *RECOMP_CTX c) {
    {   /* 0050f8ca ADD ECX,0xd0 */
        uint32_t a_ = c->r[1], b_ = 0xd0u;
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
    {   /* 0050f8d0 CALL 0x648530 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f8d5u);
        recomp_call(c, 0x648530u);
    }
    c->eip = 0x50f8d0u; recomp_jump(c, 0x50f8d5u); return;
}
__attribute__((noinline)) void fn_0050f8d5(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f8d5 RET 0x4 */
}
__attribute__((noinline)) void fn_0050f8e0(X86 *RECOMP_CTX c) {
    {   /* 0050f8e0 SUB ESP,0xc */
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
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0050f8e3 MOV EAX,dword ptr [ESP + 0x10] */
    fpush(c, (double)rdf32(0xa60f94u));  /* 0050f8e7 FLD float ptr [0xa60f94] */
    {   /* 0050f8ed TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));  /* 0050f8ef FST float ptr [ESP + 0x8] */
    {   /* 0050f8f3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0050f8f4 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x50f8f6u; recomp_jump(c, 0x50fb05u); return; }  /* 0050f8f6 JE 0x50fb05 */
    c->eip = 0x50f8f6u; recomp_jump(c, 0x50f8fcu); return;
}
__attribute__((noinline)) void fn_0050f8fc(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x4u)));  /* 0050f8fc MOVZX ECX,byte ptr [EAX + 0x4] */
    {   /* 0050f900 ADD ECX,-0x14 */
        uint32_t a_ = c->r[1], b_ = 0xffffffecu;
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
    {   /* 0050f903 CMP ECX,0xe */
        uint32_t a_ = c->r[1], b_ = 0xeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x50f906u; recomp_jump(c, 0x50fb05u); return; }  /* 0050f906 JA 0x50fb05 */
    c->eip = 0x50f906u; recomp_jump(c, 0x50f90cu); return;
}
__attribute__((noinline)) void fn_0050f90c(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[1] + 0x50fb24u)));  /* 0050f90c MOVZX ECX,byte ptr [ECX + 0x50fb24] */
    {   /* 0050f913 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f914 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f915 JMP dword ptr [ECX*0x4 + 0x50fb0c] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x50fb0cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0050f91c(X86 *RECOMP_CTX c) {
    {   /* 0050f91c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fdrop(c);  /* 0050f91e FSTP ST0 */
    {   /* 0050f920 PUSH 0xab23b4 */
        uint32_t v_ = 0xab23b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f925 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f92a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f92c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f92d CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x50f932u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x50f92du; recomp_jump(c, 0x50f932u); return;
}
__attribute__((noinline)) void fn_0050f932(X86 *RECOMP_CTX c) {
    {   /* 0050f932 ADD ESP,0x14 */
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
    {   /* 0050f935 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50f937u; recomp_jump(c, 0x50faffu); return; }  /* 0050f937 JE 0x50faff */
    c->eip = 0x50f937u; recomp_jump(c, 0x50f93du); return;
}
__attribute__((noinline)) void fn_0050f93d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x74u));  /* 0050f93d MOV EDX,dword ptr [EAX + 0x74] */
    c->r[1] = (c->r[0] + 0x74u);  /* 0050f940 LEA ECX,dword ptr [EAX + 0x74] */
    {   /* 0050f943 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x50f946u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50f943u; recomp_jump(c, 0x50f946u); return;
}
__attribute__((noinline)) void fn_0050f946(X86 *RECOMP_CTX c) {
    {   /* 0050f946 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f947 CALL 0x53c150 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f94cu);
        recomp_call(c, 0x53c150u);
    }
    c->eip = 0x50f947u; recomp_jump(c, 0x50f94cu); return;
}
__attribute__((noinline)) void fn_0050f94c(X86 *RECOMP_CTX c) {
    {   /* 0050f94c ADD ESP,0x4 */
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
    {   /* 0050f94f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050f950 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0050f951 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050f952 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050f955 RET 0x4 */
}
__attribute__((noinline)) void fn_0050f958(X86 *RECOMP_CTX c) {
    {   /* 0050f958 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fdrop(c);  /* 0050f95a FSTP ST0 */
    {   /* 0050f95c PUSH 0xaafcf8 */
        uint32_t v_ = 0xaafcf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f961 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f966 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f968 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f969 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x50f96eu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x50f969u; recomp_jump(c, 0x50f96eu); return;
}
__attribute__((noinline)) void fn_0050f96e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0050f96e MOV EDI,EAX */
    {   /* 0050f970 ADD ESP,0x14 */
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
    {   /* 0050f973 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50f975u; recomp_jump(c, 0x50faffu); return; }  /* 0050f975 JE 0x50faff */
    c->eip = 0x50f975u; recomp_jump(c, 0x50f97bu); return;
}
__attribute__((noinline)) void fn_0050f97b(X86 *RECOMP_CTX c) {
    {   /* 0050f97b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f97c CALL 0x466570 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f981u);
        recomp_call(c, 0x466570u);
    }
    c->eip = 0x50f97cu; recomp_jump(c, 0x50f981u); return;
}
__attribute__((noinline)) void fn_0050f981(X86 *RECOMP_CTX c) {
    {   /* 0050f981 ADD ESP,0x4 */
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
    {   /* 0050f984 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50f986u; recomp_jump(c, 0x50faffu); return; }  /* 0050f986 JE 0x50faff */
    c->eip = 0x50f986u; recomp_jump(c, 0x50f98cu); return;
}
__attribute__((noinline)) void fn_0050f98c(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[6]);  /* 0050f98c MOV EBX,dword ptr [ESI] */
    c->r[1] = c->r[7];  /* 0050f98e MOV ECX,EDI */
    {   /* 0050f990 CALL 0x4b25b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50f995u);
        recomp_call(c, 0x4b25b0u);
    }
    c->eip = 0x50f990u; recomp_jump(c, 0x50f995u); return;
}
__attribute__((noinline)) void fn_0050f995(X86 *RECOMP_CTX c) {
    {   /* 0050f995 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050f996 MOV ECX,ESI */
    {   /* 0050f998 CALL dword ptr [EBX + 0x12c] */
        uint32_t t_ = rd32((c->r[3] + 0x12cu));
        c->r[4] -= 4; wr32(c->r[4], 0x50f99eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50f998u; recomp_jump(c, 0x50f99eu); return;
}
__attribute__((noinline)) void fn_0050f99e(X86 *RECOMP_CTX c) {
    {   /* 0050f99e FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[6]);  /* 0050f9a2 MOV EAX,dword ptr [ESI] */
    {   /* 0050f9a4 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050f9a6 MOV ECX,ESI */
    {   /* 0050f9a8 CALL dword ptr [EAX + 0x12c] */
        uint32_t t_ = rd32((c->r[0] + 0x12cu));
        c->r[4] -= 4; wr32(c->r[4], 0x50f9aeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50f9a8u; recomp_jump(c, 0x50f9aeu); return;
}
__attribute__((noinline)) void fn_0050f9ae(X86 *RECOMP_CTX c) {
    {   /* 0050f9ae FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[6]);  /* 0050f9b2 MOV EDX,dword ptr [ESI] */
    {   /* 0050f9b4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050f9b6 MOV ECX,ESI */
    {   /* 0050f9b8 CALL dword ptr [EDX + 0x128] */
        uint32_t t_ = rd32((c->r[2] + 0x128u));
        c->r[4] -= 4; wr32(c->r[4], 0x50f9beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50f9b8u; recomp_jump(c, 0x50f9beu); return;
}
__attribute__((noinline)) void fn_0050f9be(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0050f9be MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0050f9c2 FILD dword ptr [ESP + 0x1c] */
    c->r[0] = rd32(c->r[6]);  /* 0050f9c6 MOV EAX,dword ptr [ESI] */
    {   /* 0050f9c8 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050f9ca MOV ECX,ESI */
    {   /* 0050f9cc FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0050f9d0 CALL dword ptr [EAX + 0x12c] */
        uint32_t t_ = rd32((c->r[0] + 0x12cu));
        c->r[4] -= 4; wr32(c->r[4], 0x50f9d6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50f9d0u; recomp_jump(c, 0x50f9d6u); return;
}
__attribute__((noinline)) void fn_0050f9d6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x88u));  /* 0050f9d6 MOV EDX,dword ptr [EDI + 0x88] */
    {   /* 0050f9dc FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = (c->r[7] + 0x88u);  /* 0050f9e0 LEA ECX,dword ptr [EDI + 0x88] */
    {   /* 0050f9e6 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x50f9e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50f9e6u; recomp_jump(c, 0x50f9e9u); return;
}
__attribute__((noinline)) void fn_0050f9e9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0050f9e9 FLD float ptr [ESP + 0xc] */
    {   /* 0050f9ed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0050f9ef MOVZX EAX,AX */
    {   /* 0050f9f2 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f9f7 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050f9fc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0050f9fd MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0050fa01 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fa02 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fa07u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x50fa02u; recomp_jump(c, 0x50fa07u); return;
}
__attribute__((noinline)) void fn_0050fa07(X86 *RECOMP_CTX c) {
    {   /* 0050fa07 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0050fa08 FLD float ptr [ESP + 0x28] */
    {   /* 0050fa0c CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fa11u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x50fa0cu; recomp_jump(c, 0x50fa11u); return;
}
__attribute__((noinline)) void fn_0050fa11(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0050fa11 FLD float ptr [ESP + 0x2c] */
    {   /* 0050fa15 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fa16 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fa1bu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x50fa16u; recomp_jump(c, 0x50fa1bu); return;
}
__attribute__((noinline)) void fn_0050fa1b(X86 *RECOMP_CTX c) {
    {   /* 0050fa1b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fa1c CALL 0x53b920 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fa21u);
        recomp_call(c, 0x53b920u);
    }
    c->eip = 0x50fa1cu; recomp_jump(c, 0x50fa21u); return;
}
__attribute__((noinline)) void fn_0050fa21(X86 *RECOMP_CTX c) {
    {   /* 0050fa21 ADD ESP,0x20 */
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
    {   /* 0050fa24 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050fa25 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0050fa26 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050fa27 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050fa2a RET 0x4 */
}
__attribute__((noinline)) void fn_0050fa2d(X86 *RECOMP_CTX c) {
    {   /* 0050fa2d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fdrop(c);  /* 0050fa2f FSTP ST0 */
    {   /* 0050fa31 PUSH 0xab23cc */
        uint32_t v_ = 0xab23ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fa36 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fa3b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fa3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fa3e CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x50fa43u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x50fa3eu; recomp_jump(c, 0x50fa43u); return;
}
__attribute__((noinline)) void fn_0050fa43(X86 *RECOMP_CTX c) {
    {   /* 0050fa43 ADD ESP,0x14 */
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
    {   /* 0050fa46 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fa48u; recomp_jump(c, 0x50faffu); return; }  /* 0050fa48 JE 0x50faff */
    c->eip = 0x50fa48u; recomp_jump(c, 0x50fa4eu); return;
}
__attribute__((noinline)) void fn_0050fa4e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x50u));  /* 0050fa4e MOV EAX,dword ptr [EAX + 0x50] */
    {   /* 0050fa51 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fa52 CALL 0x53c160 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fa57u);
        recomp_call(c, 0x53c160u);
    }
    c->eip = 0x50fa52u; recomp_jump(c, 0x50fa57u); return;
}
__attribute__((noinline)) void fn_0050fa57(X86 *RECOMP_CTX c) {
    {   /* 0050fa57 ADD ESP,0x4 */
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
    {   /* 0050fa5a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050fa5b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0050fa5c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050fa5d ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050fa60 RET 0x4 */
}
__attribute__((noinline)) void fn_0050fa63(X86 *RECOMP_CTX c) {
    {   /* 0050fa63 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fdrop(c);  /* 0050fa65 FSTP ST0 */
    {   /* 0050fa67 PUSH 0xaafd90 */
        uint32_t v_ = 0xaafd90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fa6c PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fa71 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fa73 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fa74 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x50fa79u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x50fa74u; recomp_jump(c, 0x50fa79u); return;
}
__attribute__((noinline)) void fn_0050fa79(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0050fa79 MOV EDI,EAX */
    {   /* 0050fa7b ADD ESP,0x14 */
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
    {   /* 0050fa7e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fa80u; recomp_jump(c, 0x50faffu); return; }  /* 0050fa80 JE 0x50faff */
    c->eip = 0x50fa80u; recomp_jump(c, 0x50fa82u); return;
}
__attribute__((noinline)) void fn_0050fa82(X86 *RECOMP_CTX c) {
    {   /* 0050fa82 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fa83 CALL 0x466570 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fa88u);
        recomp_call(c, 0x466570u);
    }
    c->eip = 0x50fa83u; recomp_jump(c, 0x50fa88u); return;
}
__attribute__((noinline)) void fn_0050fa88(X86 *RECOMP_CTX c) {
    {   /* 0050fa88 ADD ESP,0x4 */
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
    {   /* 0050fa8b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fa8du; recomp_jump(c, 0x50faffu); return; }  /* 0050fa8d JE 0x50faff */
    c->eip = 0x50fa8du; recomp_jump(c, 0x50fa8fu); return;
}
__attribute__((noinline)) void fn_0050fa8f(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[7] + 0xe4u)));  /* 0050fa8f MOVZX ECX,word ptr [EDI + 0xe4] */
    c->r[2] = rd32(c->r[6]);  /* 0050fa96 MOV EDX,dword ptr [ESI] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0050fa98 MOV dword ptr [ESP + 0x1c],ECX */
    {   /* 0050fa9c PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050faa1 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 0050faa3 FILD dword ptr [ESP + 0x24] */
    c->r[1] = c->r[6];  /* 0050faa7 MOV ECX,ESI */
    {   /* 0050faa9 FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0050faaf FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0050fab3 CALL dword ptr [EDX + 0x12c] */
        uint32_t t_ = rd32((c->r[2] + 0x12cu));
        c->r[4] -= 4; wr32(c->r[4], 0x50fab9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50fab3u; recomp_jump(c, 0x50fab9u); return;
}
__attribute__((noinline)) void fn_0050fab9(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[6]);  /* 0050fab9 MOV EBX,dword ptr [ESI] */
    {   /* 0050fabb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0050fabc MOV ECX,EDI */
    {   /* 0050fabe FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0050fac1 CALL 0x4ac380 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fac6u);
        recomp_call(c, 0x4ac380u);
    }
    c->eip = 0x50fac1u; recomp_jump(c, 0x50fac6u); return;
}
__attribute__((noinline)) void fn_0050fac6(X86 *RECOMP_CTX c) {
    {   /* 0050fac6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050fac7 MOV ECX,ESI */
    {   /* 0050fac9 CALL dword ptr [EBX + 0x12c] */
        uint32_t t_ = rd32((c->r[3] + 0x12cu));
        c->r[4] -= 4; wr32(c->r[4], 0x50facfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50fac9u; recomp_jump(c, 0x50facfu); return;
}
__attribute__((noinline)) void fn_0050facf(X86 *RECOMP_CTX c) {
    {   /* 0050facf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fad0 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0050fad3 FLD float ptr [ESP + 0x28] */
    {   /* 0050fad7 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fadcu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x50fad7u; recomp_jump(c, 0x50fadcu); return;
}
__attribute__((noinline)) void fn_0050fadc(X86 *RECOMP_CTX c) {
    {   /* 0050fadc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fadd CALL 0x53bbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fae2u);
        recomp_call(c, 0x53bbc0u);
    }
    c->eip = 0x50faddu; recomp_jump(c, 0x50fae2u); return;
}
__attribute__((noinline)) void fn_0050fae2(X86 *RECOMP_CTX c) {
    {   /* 0050fae2 ADD ESP,0x10 */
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
    {   /* 0050fae5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050fae6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0050fae7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050fae8 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050faeb RET 0x4 */
}
__attribute__((noinline)) void fn_0050faee(X86 *RECOMP_CTX c) {
    {   /* 0050faee POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    fdrop(c);  /* 0050faef FSTP ST0 */
    fpush(c, (double)rdf32(0x9ec940u));  /* 0050faf1 FLD float ptr [0x9ec940] */
    {   /* 0050faf7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0050faf8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050faf9 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050fafc RET 0x4 */
}
__attribute__((noinline)) void fn_0050faff(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0050faff FLD float ptr [ESP + 0x14] */
    c->eip = 0x50faffu; recomp_jump(c, 0x50fb03u); return;
}
__attribute__((noinline)) void fn_0050fb03(X86 *RECOMP_CTX c) {
    {   /* 0050fb03 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050fb04 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x50fb04u; recomp_jump(c, 0x50fb05u); return;
}
__attribute__((noinline)) void fn_0050fb05(X86 *RECOMP_CTX c) {
    {   /* 0050fb05 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050fb06 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050fb09 RET 0x4 */
}
__attribute__((noinline)) void fn_0050fb40(X86 *RECOMP_CTX c) {
    {   /* 0050fb40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fb41 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0050fb42 MOV EDI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0050fb44 MOV ECX,dword ptr [0xad7800] */
    {   /* 0050fb4a XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050fb4c CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fb51u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x50fb4cu; recomp_jump(c, 0x50fb51u); return;
}
__attribute__((noinline)) void fn_0050fb51(X86 *RECOMP_CTX c) {
    {   /* 0050fb51 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fb53u; recomp_jump(c, 0x50fb5au); return; }  /* 0050fb53 JE 0x50fb5a */
    c->eip = 0x50fb53u; recomp_jump(c, 0x50fb55u); return;
}
__attribute__((noinline)) void fn_0050fb55(X86 *RECOMP_CTX c) {
    c->r[6] = 0x6u;  /* 0050fb55 MOV ESI,0x6 */
    c->eip = 0x50fb55u; recomp_jump(c, 0x50fb5au); return;
}
__attribute__((noinline)) void fn_0050fb5a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0050fb5a MOV EAX,dword ptr [0xad7800] */
    {   /* 0050fb5f CMP byte ptr [EAX + 0x80],0x6d */
        uint32_t ad_ = (c->r[0] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x6du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050fb66 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0050fb67 MOV EBX,dword ptr [ESP + 0x10] */
    if (c->eflags_cf) { c->eip = 0x50fb6bu; recomp_jump(c, 0x50fb77u); return; }  /* 0050fb6b JB 0x50fb77 */
    c->eip = 0x50fb6bu; recomp_jump(c, 0x50fb6du); return;
}
__attribute__((noinline)) void fn_0050fb6d(X86 *RECOMP_CTX c) {
    {   /* 0050fb6d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0050fb6e MOV ECX,EDI */
    {   /* 0050fb70 CALL 0x464c00 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fb75u);
        recomp_call(c, 0x464c00u);
    }
    c->eip = 0x50fb70u; recomp_jump(c, 0x50fb75u); return;
}
__attribute__((noinline)) void fn_0050fb75(X86 *RECOMP_CTX c) {
    {   /* 0050fb75 ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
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
    c->eip = 0x50fb75u; recomp_jump(c, 0x50fb77u); return;
}
__attribute__((noinline)) void fn_0050fb77(X86 *RECOMP_CTX c) {
    {   /* 0050fb77 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x88u);  /* 0050fb78 LEA ECX,dword ptr [EDI + 0x88] */
    {   /* 0050fb7e CALL 0x462820 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fb83u);
        recomp_call(c, 0x462820u);
    }
    c->eip = 0x50fb7eu; recomp_jump(c, 0x50fb83u); return;
}
__attribute__((noinline)) void fn_0050fb83(X86 *RECOMP_CTX c) {
    {   /* 0050fb83 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x24u);  /* 0050fb84 LEA ECX,dword ptr [EDI + 0x24] */
    {   /* 0050fb87 ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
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
    {   /* 0050fb89 CALL 0x461630 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fb8eu);
        recomp_call(c, 0x461630u);
    }
    c->eip = 0x50fb89u; recomp_jump(c, 0x50fb8eu); return;
}
__attribute__((noinline)) void fn_0050fb8e(X86 *RECOMP_CTX c) {
    {   /* 0050fb8e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x54u);  /* 0050fb8f LEA ECX,dword ptr [EDI + 0x54] */
    {   /* 0050fb92 ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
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
    {   /* 0050fb94 CALL 0x468c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fb99u);
        recomp_call(c, 0x468c30u);
    }
    c->eip = 0x50fb94u; recomp_jump(c, 0x50fb99u); return;
}
__attribute__((noinline)) void fn_0050fb99(X86 *RECOMP_CTX c) {
    {   /* 0050fb99 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x68u);  /* 0050fb9a LEA ECX,dword ptr [EDI + 0x68] */
    {   /* 0050fb9d ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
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
    {   /* 0050fb9f CALL 0x4621b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fba4u);
        recomp_call(c, 0x4621b0u);
    }
    c->eip = 0x50fb9fu; recomp_jump(c, 0x50fba4u); return;
}
__attribute__((noinline)) void fn_0050fba4(X86 *RECOMP_CTX c) {
    {   /* 0050fba4 ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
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
    {   /* 0050fba6 TEST BL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fba9u; recomp_jump(c, 0x50fbaeu); return; }  /* 0050fba9 JE 0x50fbae */
    c->eip = 0x50fba9u; recomp_jump(c, 0x50fbabu); return;
}
__attribute__((noinline)) void fn_0050fbab(X86 *RECOMP_CTX c) {
    {   /* 0050fbab ADD ESI,0x4 */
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
    c->eip = 0x50fbabu; recomp_jump(c, 0x50fbaeu); return;
}
__attribute__((noinline)) void fn_0050fbae(X86 *RECOMP_CTX c) {
    {   /* 0050fbae TEST EBX,0x10000000 */
        uint32_t r_ = (c->r[3] & 0x10000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fbb4u; recomp_jump(c, 0x50fbc3u); return; }  /* 0050fbb4 JE 0x50fbc3 */
    c->eip = 0x50fbb4u; recomp_jump(c, 0x50fbb6u); return;
}
__attribute__((noinline)) void fn_0050fbb6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0xd0u);  /* 0050fbb6 LEA ECX,dword ptr [EDI + 0xd0] */
    {   /* 0050fbbc CALL 0x647dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fbc1u);
        recomp_call(c, 0x647dd0u);
    }
    c->eip = 0x50fbbcu; recomp_jump(c, 0x50fbc1u); return;
}
__attribute__((noinline)) void fn_0050fbc1(X86 *RECOMP_CTX c) {
    {   /* 0050fbc1 ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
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
    c->eip = 0x50fbc1u; recomp_jump(c, 0x50fbc3u); return;
}
__attribute__((noinline)) void fn_0050fbc3(X86 *RECOMP_CTX c) {
    {   /* 0050fbc3 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050fbc5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (!c->eflags_sf) { c->eip = 0x50fbc6u; recomp_jump(c, 0x50fbebu); return; }  /* 0050fbc6 JNS 0x50fbeb */
    c->eip = 0x50fbc6u; recomp_jump(c, 0x50fbc8u); return;
}
__attribute__((noinline)) void fn_0050fbc8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0xa4u));  /* 0050fbc8 MOV EDI,dword ptr [EDI + 0xa4] */
    {   /* 0050fbce INC ESI */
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
    {   /* 0050fbcf TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 0050fbd1 MOV EAX,EDI */
    if (!c->eflags_zf) { c->eip = 0x50fbd3u; recomp_jump(c, 0x50fbdau); return; }  /* 0050fbd3 JNE 0x50fbda */
    c->eip = 0x50fbd3u; recomp_jump(c, 0x50fbd5u); return;
}
__attribute__((noinline)) void fn_0050fbd5(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 0050fbd5 MOV EAX,0x9eb416 */
    c->eip = 0x50fbd5u; recomp_jump(c, 0x50fbdau); return;
}
__attribute__((noinline)) void fn_0050fbda(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x1u);  /* 0050fbda LEA EDX,dword ptr [EAX + 0x1] */
    c->r[1] = c->r[1];  /* 0050fbdd LEA ECX,dword ptr [ECX] */
    c->eip = 0x50fbddu; recomp_jump(c, 0x50fbe0u); return;
}
__attribute__((noinline)) void fn_0050fbe0(X86 *RECOMP_CTX c) {
L_0050fbe0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0050fbe0 MOV CL,byte ptr [EAX] */
    {   /* 0050fbe2 INC EAX */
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
    {   /* 0050fbe3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0050fbe0u); }  /* 0050fbe5 JNE 0x50fbe0 */
    c->eip = 0x50fbe5u; recomp_jump(c, 0x50fbe7u); return;
}
__attribute__((noinline)) void fn_0050fbe7(X86 *RECOMP_CTX c) {
    {   /* 0050fbe7 SUB EAX,EDX */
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
    {   /* 0050fbe9 ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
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
    c->eip = 0x50fbe9u; recomp_jump(c, 0x50fbebu); return;
}
__attribute__((noinline)) void fn_0050fbeb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 0050fbeb MOV AL,byte ptr [0xad7838] */
    {   /* 0050fbf0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fbf2u; recomp_jump(c, 0x50fc5fu); return; }  /* 0050fbf2 JE 0x50fc5f */
    c->eip = 0x50fbf2u; recomp_jump(c, 0x50fbf4u); return;
}
__attribute__((noinline)) void fn_0050fbf4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0050fbf4 MOV ECX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[1] + 0x88u));  /* 0050fbfa MOV EDI,dword ptr [ECX + 0x88] */
    {   /* 0050fc00 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fc02u; recomp_jump(c, 0x50fc44u); return; }  /* 0050fc02 JE 0x50fc44 */
    c->eip = 0x50fc02u; recomp_jump(c, 0x50fc04u); return;
}
__attribute__((noinline)) void fn_0050fc04(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0050fc04 MOV EDX,dword ptr [EDI] */
    {   /* 0050fc06 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fc07 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fc0cu);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x50fc07u; recomp_jump(c, 0x50fc0cu); return;
}
__attribute__((noinline)) void fn_0050fc0c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x5u));  /* 0050fc0c MOV ECX,dword ptr [EDI + 0x5] */
    c->r[2] = rd32(c->r[0]);  /* 0050fc0f MOV EDX,dword ptr [EAX] */
    {   /* 0050fc11 ADD ESP,0x4 */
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
    {   /* 0050fc14 PUSH 0xa0e630 */
        uint32_t v_ = 0xa0e630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fc19 PUSH 0x207 */
        uint32_t v_ = 0x207u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fc1e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0050fc1f MOV ECX,EAX */
    {   /* 0050fc21 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x50fc27u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50fc21u; recomp_jump(c, 0x50fc27u); return;
}
__attribute__((noinline)) void fn_0050fc27(X86 *RECOMP_CTX c) {
    {   /* 0050fc27 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 0050fc28 MOV EAX,dword ptr [EDI] */
    c->r[1] = (uint32_t)((uint16_t)c->r[6]);  /* 0050fc2a MOVZX ECX,SI */
    {   /* 0050fc2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fc2e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fc2f PUSH 0x9eec60 */
        uint32_t v_ = 0x9eec60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fc34 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fc39u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x50fc34u; recomp_jump(c, 0x50fc39u); return;
}
__attribute__((noinline)) void fn_0050fc39(X86 *RECOMP_CTX c) {
    {   /* 0050fc39 ADD ESP,0x1c */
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
    {   /* 0050fc3c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[6]) & 0xffffu);  /* 0050fc3d MOV AX,SI */
    {   /* 0050fc40 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050fc41 RET 0x4 */
}
__attribute__((noinline)) void fn_0050fc44(X86 *RECOMP_CTX c) {
    {   /* 0050fc44 PUSH 0xa0e630 */
        uint32_t v_ = 0xa0e630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (uint32_t)((uint16_t)c->r[6]);  /* 0050fc49 MOVZX EDX,SI */
    {   /* 0050fc4c PUSH 0x207 */
        uint32_t v_ = 0x207u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fc51 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fc52 PUSH 0x9eec2c */
        uint32_t v_ = 0x9eec2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fc57 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fc5cu);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x50fc57u; recomp_jump(c, 0x50fc5cu); return;
}
__attribute__((noinline)) void fn_0050fc5c(X86 *RECOMP_CTX c) {
    {   /* 0050fc5c ADD ESP,0x10 */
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
    c->eip = 0x50fc5cu; recomp_jump(c, 0x50fc5fu); return;
}
__attribute__((noinline)) void fn_0050fc5f(X86 *RECOMP_CTX c) {
    {   /* 0050fc5f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[6]) & 0xffffu);  /* 0050fc60 MOV AX,SI */
    {   /* 0050fc63 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050fc64 RET 0x4 */
}
__attribute__((noinline)) void fn_0050fc70(X86 *RECOMP_CTX c) {
    {   /* 0050fc70 SUB ESP,0xc */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 0050fc73 MOV AL,byte ptr [0xad7838] */
    {   /* 0050fc78 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fc79 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fc7a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0050fc7b MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0050fc7d MOV ECX,dword ptr [0xad7800] */
    {   /* 0050fc83 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0050fc85 MOV dword ptr [ESP + 0x14],EDI */
    c->r[5] = rd32((c->r[1] + 0x14u));  /* 0050fc89 MOV EBP,dword ptr [ECX + 0x14] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0050fc8c MOV dword ptr [ESP + 0xc],EDI */
    {   /* 0050fc90 CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fc95u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x50fc90u; recomp_jump(c, 0x50fc95u); return;
}
__attribute__((noinline)) void fn_0050fc95(X86 *RECOMP_CTX c) {
    {   /* 0050fc95 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fc97u; recomp_jump(c, 0x50fcccu); return; }  /* 0050fc97 JE 0x50fccc */
    c->eip = 0x50fc97u; recomp_jump(c, 0x50fc99u); return;
}
__attribute__((noinline)) void fn_0050fc99(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0050fc99 MOV ECX,dword ptr [0xad7800] */
    {   /* 0050fc9f PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0050fca1 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0050fca5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x4b4f4c42u));  /* 0050fca6 MOV dword ptr [ESP + 0x18],0x4b4f4c42 */
    {   /* 0050fcae CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fcb3u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x50fcaeu; recomp_jump(c, 0x50fcb3u); return;
}
__attribute__((noinline)) void fn_0050fcb3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0050fcb3 MOV ECX,dword ptr [0xad7800] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 0050fcb9 MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 0050fcbc PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0050fcbe LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0050fcc2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0050fcc3 MOV dword ptr [ESP + 0x14],EDX */
    {   /* 0050fcc7 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fcccu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x50fcc7u; recomp_jump(c, 0x50fcccu); return;
}
__attribute__((noinline)) void fn_0050fccc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0050fccc MOV ECX,dword ptr [0xad7800] */
    {   /* 0050fcd2 CMP byte ptr [ECX + 0x80],0x6d */
        uint32_t ad_ = (c->r[1] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x6du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050fcd9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 0050fcda MOV EBX,dword ptr [ESP + 0x20] */
    if (c->eflags_cf) { c->eip = 0x50fcdeu; recomp_jump(c, 0x50fce8u); return; }  /* 0050fcde JB 0x50fce8 */
    c->eip = 0x50fcdeu; recomp_jump(c, 0x50fce0u); return;
}
__attribute__((noinline)) void fn_0050fce0(X86 *RECOMP_CTX c) {
    {   /* 0050fce0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050fce1 MOV ECX,ESI */
    {   /* 0050fce3 CALL 0x465a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fce8u);
        recomp_call(c, 0x465a00u);
    }
    c->eip = 0x50fce3u; recomp_jump(c, 0x50fce8u); return;
}
__attribute__((noinline)) void fn_0050fce8(X86 *RECOMP_CTX c) {
    {   /* 0050fce8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x88u);  /* 0050fce9 LEA ECX,dword ptr [ESI + 0x88] */
    {   /* 0050fcef CALL 0x462840 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fcf4u);
        recomp_call(c, 0x462840u);
    }
    c->eip = 0x50fcefu; recomp_jump(c, 0x50fcf4u); return;
}
__attribute__((noinline)) void fn_0050fcf4(X86 *RECOMP_CTX c) {
    {   /* 0050fcf4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x24u);  /* 0050fcf5 LEA ECX,dword ptr [ESI + 0x24] */
    {   /* 0050fcf8 CALL 0x461700 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fcfdu);
        recomp_call(c, 0x461700u);
    }
    c->eip = 0x50fcf8u; recomp_jump(c, 0x50fcfdu); return;
}
__attribute__((noinline)) void fn_0050fcfd(X86 *RECOMP_CTX c) {
    {   /* 0050fcfd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x54u);  /* 0050fcfe LEA ECX,dword ptr [ESI + 0x54] */
    {   /* 0050fd01 CALL 0x468d20 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fd06u);
        recomp_call(c, 0x468d20u);
    }
    c->eip = 0x50fd01u; recomp_jump(c, 0x50fd06u); return;
}
__attribute__((noinline)) void fn_0050fd06(X86 *RECOMP_CTX c) {
    {   /* 0050fd06 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x68u);  /* 0050fd07 LEA ECX,dword ptr [ESI + 0x68] */
    {   /* 0050fd0a CALL 0x4621d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fd0fu);
        recomp_call(c, 0x4621d0u);
    }
    c->eip = 0x50fd0au; recomp_jump(c, 0x50fd0fu); return;
}
__attribute__((noinline)) void fn_0050fd0f(X86 *RECOMP_CTX c) {
    {   /* 0050fd0f TEST BL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fd12u; recomp_jump(c, 0x50fd2cu); return; }  /* 0050fd12 JE 0x50fd2c */
    c->eip = 0x50fd12u; recomp_jump(c, 0x50fd14u); return;
}
__attribute__((noinline)) void fn_0050fd14(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x84u));  /* 0050fd14 MOV EDX,dword ptr [ESI + 0x84] */
    {   /* 0050fd1a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 0050fd1c LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 0050fd20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050fd21 MOV ECX,ESI */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 0050fd23 MOV dword ptr [ESP + 0x28],EDX */
    {   /* 0050fd27 CALL 0x464c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fd2cu);
        recomp_call(c, 0x464c20u);
    }
    c->eip = 0x50fd27u; recomp_jump(c, 0x50fd2cu); return;
}
__attribute__((noinline)) void fn_0050fd2c(X86 *RECOMP_CTX c) {
    {   /* 0050fd2c TEST EBX,0x10000000 */
        uint32_t r_ = (c->r[3] & 0x10000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fd32u; recomp_jump(c, 0x50fd3fu); return; }  /* 0050fd32 JE 0x50fd3f */
    c->eip = 0x50fd32u; recomp_jump(c, 0x50fd34u); return;
}
__attribute__((noinline)) void fn_0050fd34(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0xd0u);  /* 0050fd34 LEA ECX,dword ptr [ESI + 0xd0] */
    {   /* 0050fd3a CALL 0x647b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fd3fu);
        recomp_call(c, 0x647b20u);
    }
    c->eip = 0x50fd3au; recomp_jump(c, 0x50fd3fu); return;
}
__attribute__((noinline)) void fn_0050fd3f(X86 *RECOMP_CTX c) {
    {   /* 0050fd3f TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050fd41 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (!c->eflags_sf) { c->eip = 0x50fd42u; recomp_jump(c, 0x50fd8fu); return; }  /* 0050fd42 JNS 0x50fd8f */
    c->eip = 0x50fd42u; recomp_jump(c, 0x50fd44u); return;
}
__attribute__((noinline)) void fn_0050fd44(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xa4u));  /* 0050fd44 MOV EAX,dword ptr [ESI + 0xa4] */
    {   /* 0050fd4a CMP EAX,EDI */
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
    c->r[7] = c->r[0];  /* 0050fd4c MOV EDI,EAX */
    if (!c->eflags_zf) { c->eip = 0x50fd4eu; recomp_jump(c, 0x50fd55u); return; }  /* 0050fd4e JNE 0x50fd55 */
    c->eip = 0x50fd4eu; recomp_jump(c, 0x50fd50u); return;
}
__attribute__((noinline)) void fn_0050fd50(X86 *RECOMP_CTX c) {
    c->r[7] = 0x9eb416u;  /* 0050fd50 MOV EDI,0x9eb416 */
    c->eip = 0x50fd50u; recomp_jump(c, 0x50fd55u); return;
}
__attribute__((noinline)) void fn_0050fd55(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0050fd55 MOV EAX,EDI */
    c->r[2] = (c->r[0] + 0x1u);  /* 0050fd57 LEA EDX,dword ptr [EAX + 0x1] */
    c->r[3] = c->r[3];  /* 0050fd5a LEA EBX,dword ptr [EBX] */
    c->eip = 0x50fd5au; recomp_jump(c, 0x50fd60u); return;
}
__attribute__((noinline)) void fn_0050fd60(X86 *RECOMP_CTX c) {
L_0050fd60: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0050fd60 MOV CL,byte ptr [EAX] */
    {   /* 0050fd62 INC EAX */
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
    {   /* 0050fd63 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0050fd60u); }  /* 0050fd65 JNE 0x50fd60 */
    c->eip = 0x50fd65u; recomp_jump(c, 0x50fd67u); return;
}
__attribute__((noinline)) void fn_0050fd67(X86 *RECOMP_CTX c) {
    {   /* 0050fd67 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0050fd69 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0050fd6d SUB EAX,EDX */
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
    {   /* 0050fd6f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050fd70 MOV ECX,ESI */
    wr8((c->r[4] + 0x24u), (uint8_t)((uint8_t)c->r[0]));  /* 0050fd72 MOV byte ptr [ESP + 0x24],AL */
    {   /* 0050fd76 CALL 0x464c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fd7bu);
        recomp_call(c, 0x464c20u);
    }
    c->eip = 0x50fd76u; recomp_jump(c, 0x50fd7bu); return;
}
__attribute__((noinline)) void fn_0050fd7b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 0050fd7b MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 0050fd7f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fd81u; recomp_jump(c, 0x50fd8fu); return; }  /* 0050fd81 JE 0x50fd8f */
    c->eip = 0x50fd81u; recomp_jump(c, 0x50fd83u); return;
}
__attribute__((noinline)) void fn_0050fd83(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 0050fd83 MOVZX EDX,AL */
    {   /* 0050fd86 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fd87 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050fd88 MOV ECX,ESI */
    {   /* 0050fd8a CALL 0x464c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fd8fu);
        recomp_call(c, 0x464c20u);
    }
    c->eip = 0x50fd8au; recomp_jump(c, 0x50fd8fu); return;
}
__attribute__((noinline)) void fn_0050fd8f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 0050fd8f MOV AL,byte ptr [0xad7838] */
    {   /* 0050fd94 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fd96u; recomp_jump(c, 0x50fdfdu); return; }  /* 0050fd96 JE 0x50fdfd */
    c->eip = 0x50fd96u; recomp_jump(c, 0x50fd98u); return;
}
__attribute__((noinline)) void fn_0050fd98(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0050fd98 MOV EAX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[0] + 0x88u));  /* 0050fd9d MOV EDI,dword ptr [EAX + 0x88] */
    {   /* 0050fda3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[0] + 0x14u));  /* 0050fda5 MOV ESI,dword ptr [EAX + 0x14] */
    if (c->eflags_zf) { c->eip = 0x50fda8u; recomp_jump(c, 0x50fde3u); return; }  /* 0050fda8 JE 0x50fde3 */
    c->eip = 0x50fda8u; recomp_jump(c, 0x50fdaau); return;
}
__attribute__((noinline)) void fn_0050fdaa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0050fdaa MOV EAX,dword ptr [EDI] */
    {   /* 0050fdac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fdad CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fdb2u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x50fdadu; recomp_jump(c, 0x50fdb2u); return;
}
__attribute__((noinline)) void fn_0050fdb2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x5u));  /* 0050fdb2 MOV ECX,dword ptr [EDI + 0x5] */
    c->r[2] = rd32(c->r[0]);  /* 0050fdb5 MOV EDX,dword ptr [EAX] */
    {   /* 0050fdb7 ADD ESP,0x4 */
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
    {   /* 0050fdba PUSH 0xa0e630 */
        uint32_t v_ = 0xa0e630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fdbf PUSH 0x231 */
        uint32_t v_ = 0x231u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fdc4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0050fdc5 MOV ECX,EAX */
    {   /* 0050fdc7 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x50fdcdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50fdc7u; recomp_jump(c, 0x50fdcdu); return;
}
__attribute__((noinline)) void fn_0050fdcd(X86 *RECOMP_CTX c) {
    {   /* 0050fdcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 0050fdce MOV EAX,dword ptr [EDI] */
    {   /* 0050fdd0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fdd1 SUB ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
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
    {   /* 0050fdd3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fdd4 PUSH 0x9eed78 */
        uint32_t v_ = 0x9eed78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fdd9 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fddeu);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x50fdd9u; recomp_jump(c, 0x50fddeu); return;
}
__attribute__((noinline)) void fn_0050fdde(X86 *RECOMP_CTX c) {
    {   /* 0050fdde ADD ESP,0x1c */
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
    c->eip = 0x50fde1u; recomp_jump(c, 0x50fdfdu); return;  /* 0050fde1 JMP 0x50fdfd */
}
__attribute__((noinline)) void fn_0050fde3(X86 *RECOMP_CTX c) {
    {   /* 0050fde3 PUSH 0xa0e630 */
        uint32_t v_ = 0xa0e630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fde8 PUSH 0x231 */
        uint32_t v_ = 0x231u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fded SUB ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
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
    {   /* 0050fdef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fdf0 PUSH 0x9eed44 */
        uint32_t v_ = 0x9eed44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fdf5 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fdfau);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x50fdf5u; recomp_jump(c, 0x50fdfau); return;
}
__attribute__((noinline)) void fn_0050fdfa(X86 *RECOMP_CTX c) {
    {   /* 0050fdfa ADD ESP,0x10 */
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
    c->eip = 0x50fdfau; recomp_jump(c, 0x50fdfdu); return;
}
__attribute__((noinline)) void fn_0050fdfd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0050fdfd MOV ECX,dword ptr [0xad7800] */
    {   /* 0050fe03 CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fe08u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x50fe03u; recomp_jump(c, 0x50fe08u); return;
}
__attribute__((noinline)) void fn_0050fe08(X86 *RECOMP_CTX c) {
    {   /* 0050fe08 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fe0au; recomp_jump(c, 0x50fe3fu); return; }  /* 0050fe0a JE 0x50fe3f */
    c->eip = 0x50fe0au; recomp_jump(c, 0x50fe0cu); return;
}
__attribute__((noinline)) void fn_0050fe0c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0050fe0c MOV ECX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0050fe12 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[6] = rd32((c->r[1] + 0x14u));  /* 0050fe16 MOV ESI,dword ptr [ECX + 0x14] */
    c->r[2] = (c->r[7] + 0xffffu);  /* 0050fe19 LEA EDX,dword ptr [EDI + 0xffff] */
    {   /* 0050fe1f CMP ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x50fe21u; recomp_jump(c, 0x50fe3au); return; }  /* 0050fe21 JBE 0x50fe3a */
    c->eip = 0x50fe21u; recomp_jump(c, 0x50fe23u); return;
}
__attribute__((noinline)) void fn_0050fe23(X86 *RECOMP_CTX c) {
    {   /* 0050fe23 PUSH 0x231 */
        uint32_t v_ = 0x231u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fe28 PUSH 0xa0e630 */
        uint32_t v_ = 0xa0e630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fe2d PUSH 0x9eecf8 */
        uint32_t v_ = 0x9eecf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fe32 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fe37u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x50fe32u; recomp_jump(c, 0x50fe37u); return;
}
__attribute__((noinline)) void fn_0050fe37(X86 *RECOMP_CTX c) {
    {   /* 0050fe37 ADD ESP,0xc */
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
    c->eip = 0x50fe37u; recomp_jump(c, 0x50fe3au); return;
}
__attribute__((noinline)) void fn_0050fe3a(X86 *RECOMP_CTX c) {
    {   /* 0050fe3a SUB ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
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
    wr16(c->r[7], (uint16_t)((uint16_t)c->r[6]));  /* 0050fe3c MOV word ptr [EDI],SI */
    c->eip = 0x50fe3cu; recomp_jump(c, 0x50fe3fu); return;
}
__attribute__((noinline)) void fn_0050fe3f(X86 *RECOMP_CTX c) {
    {   /* 0050fe3f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050fe40 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050fe41 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0050fe42 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0050fe45 RET 0x4 */
}
__attribute__((noinline)) void fn_0050fe50(X86 *RECOMP_CTX c) {
    {   /* 0050fe50 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0050fe51 MOV EBP,ESP */
    {   /* 0050fe53 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050fe56 SUB ESP,0x124 */
        uint32_t a_ = c->r[4], b_ = 0x124u;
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
    c->r[0] = rd32(0xad3404u);  /* 0050fe5c MOV EAX,dword ptr [0xad3404] */
    {   /* 0050fe61 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fe62 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0050fe63 MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0050fe65 MOV ECX,dword ptr [0xad7800] */
    {   /* 0050fe6b XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0050fe6d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x12cu), (uint32_t)(c->r[0]));  /* 0050fe6e MOV dword ptr [ESP + 0x12c],EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0050fe75 MOV dword ptr [ESP + 0x14],EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0050fe79 MOV dword ptr [ESP + 0x18],EBX */
    {   /* 0050fe7d CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fe82u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x50fe7du; recomp_jump(c, 0x50fe82u); return;
}
__attribute__((noinline)) void fn_0050fe82(X86 *RECOMP_CTX c) {
    {   /* 0050fe82 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fe84u; recomp_jump(c, 0x50ff28u); return; }  /* 0050fe84 JE 0x50ff28 */
    c->eip = 0x50fe84u; recomp_jump(c, 0x50fe8au); return;
}
__attribute__((noinline)) void fn_0050fe8a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0050fe8a MOV ECX,dword ptr [0xad7800] */
    {   /* 0050fe90 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 0050fe92 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0050fe96 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fe97 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fe9cu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x50fe97u; recomp_jump(c, 0x50fe9cu); return;
}
__attribute__((noinline)) void fn_0050fe9c(X86 *RECOMP_CTX c) {
    {   /* 0050fe9c CMP dword ptr [ESP + 0x1c],0x4b4f4c42 */
        uint32_t ad_ = (c->r[4] + 0x1cu);
        uint32_t a_ = rd32(ad_), b_ = 0x4b4f4c42u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fea4u; recomp_jump(c, 0x50ff0fu); return; }  /* 0050fea4 JE 0x50ff0f */
    c->eip = 0x50fea4u; recomp_jump(c, 0x50fea6u); return;
}
__attribute__((noinline)) void fn_0050fea6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0050fea6 MOV EAX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[0] + 0x84u));  /* 0050feab MOV EDI,dword ptr [EAX + 0x84] */
    {   /* 0050feb1 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x50feb3u; recomp_jump(c, 0x50fef0u); return; }  /* 0050feb3 JE 0x50fef0 */
    c->eip = 0x50feb3u; recomp_jump(c, 0x50feb5u); return;
}
__attribute__((noinline)) void fn_0050feb5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0050feb5 MOV ECX,dword ptr [EDI] */
    {   /* 0050feb7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050feb8 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x50febdu);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x50feb8u; recomp_jump(c, 0x50febdu); return;
}
__attribute__((noinline)) void fn_0050febd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x5u));  /* 0050febd MOV EDX,dword ptr [EDI + 0x5] */
    c->r[1] = (uint32_t)(rd8((c->r[7] + 0x9u)));  /* 0050fec0 MOVZX ECX,byte ptr [EDI + 0x9] */
    {   /* 0050fec4 ADD ESP,0x4 */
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
    {   /* 0050fec7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[0]);  /* 0050fec8 MOV EDX,dword ptr [EAX] */
    {   /* 0050feca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0050fecb MOV ECX,EAX */
    {   /* 0050fecd CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x50fed3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50fecdu; recomp_jump(c, 0x50fed3u); return;
}
__attribute__((noinline)) void fn_0050fed3(X86 *RECOMP_CTX c) {
    {   /* 0050fed3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 0050fed4 MOV EAX,dword ptr [EDI] */
    {   /* 0050fed6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fed7 PUSH 0x23a */
        uint32_t v_ = 0x23au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fedc PUSH 0xa0e630 */
        uint32_t v_ = 0xa0e630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fee1 PUSH 0x9ef058 */
        uint32_t v_ = 0x9ef058u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fee6 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50feebu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x50fee6u; recomp_jump(c, 0x50feebu); return;
}
__attribute__((noinline)) void fn_0050feeb(X86 *RECOMP_CTX c) {
    {   /* 0050feeb ADD ESP,0x1c */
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
    c->eip = 0x50feeeu; recomp_jump(c, 0x50ff0fu); return;  /* 0050feee JMP 0x50ff0f */
}
__attribute__((noinline)) void fn_0050fef0(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x80u)));  /* 0050fef0 MOVZX ECX,byte ptr [EAX + 0x80] */
    {   /* 0050fef7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fef8 PUSH 0x23a */
        uint32_t v_ = 0x23au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050fefd PUSH 0xa0e630 */
        uint32_t v_ = 0xa0e630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ff02 PUSH 0x9eeff8 */
        uint32_t v_ = 0x9eeff8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ff07 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ff0cu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x50ff07u; recomp_jump(c, 0x50ff0cu); return;
}
__attribute__((noinline)) void fn_0050ff0c(X86 *RECOMP_CTX c) {
    {   /* 0050ff0c ADD ESP,0x10 */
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
    c->eip = 0x50ff0cu; recomp_jump(c, 0x50ff0fu); return;
}
__attribute__((noinline)) void fn_0050ff0f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0050ff0f MOV ECX,dword ptr [0xad7800] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 0050ff15 MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 0050ff18 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0050ff1a LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0050ff1e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 0050ff1f MOV dword ptr [ESP + 0x20],EDX */
    {   /* 0050ff23 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ff28u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x50ff23u; recomp_jump(c, 0x50ff28u); return;
}
__attribute__((noinline)) void fn_0050ff28(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0050ff28 MOV ECX,dword ptr [0xad7800] */
    {   /* 0050ff2e CMP byte ptr [ECX + 0x80],0x6d */
        uint32_t ad_ = (c->r[1] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x6du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 0050ff35 MOV EDI,dword ptr [EBP + 0xc] */
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0050ff38 MOV EBX,dword ptr [EBP + 0x8] */
    if (c->eflags_cf) { c->eip = 0x50ff3bu; recomp_jump(c, 0x50ff46u); return; }  /* 0050ff3b JB 0x50ff46 */
    c->eip = 0x50ff3bu; recomp_jump(c, 0x50ff3du); return;
}
__attribute__((noinline)) void fn_0050ff3d(X86 *RECOMP_CTX c) {
    {   /* 0050ff3d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ff3e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050ff3f MOV ECX,ESI */
    {   /* 0050ff41 CALL 0x465a20 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ff46u);
        recomp_call(c, 0x465a20u);
    }
    c->eip = 0x50ff41u; recomp_jump(c, 0x50ff46u); return;
}
__attribute__((noinline)) void fn_0050ff46(X86 *RECOMP_CTX c) {
    {   /* 0050ff46 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ff47 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x88u);  /* 0050ff48 LEA ECX,dword ptr [ESI + 0x88] */
    {   /* 0050ff4e CALL 0x462860 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ff53u);
        recomp_call(c, 0x462860u);
    }
    c->eip = 0x50ff4eu; recomp_jump(c, 0x50ff53u); return;
}
__attribute__((noinline)) void fn_0050ff53(X86 *RECOMP_CTX c) {
    {   /* 0050ff53 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ff54 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x24u);  /* 0050ff55 LEA ECX,dword ptr [ESI + 0x24] */
    {   /* 0050ff58 CALL 0x4618b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ff5du);
        recomp_call(c, 0x4618b0u);
    }
    c->eip = 0x50ff58u; recomp_jump(c, 0x50ff5du); return;
}
__attribute__((noinline)) void fn_0050ff5d(X86 *RECOMP_CTX c) {
    {   /* 0050ff5d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ff5e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x54u);  /* 0050ff5f LEA ECX,dword ptr [ESI + 0x54] */
    {   /* 0050ff62 CALL 0x468ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ff67u);
        recomp_call(c, 0x468ef0u);
    }
    c->eip = 0x50ff62u; recomp_jump(c, 0x50ff67u); return;
}
__attribute__((noinline)) void fn_0050ff67(X86 *RECOMP_CTX c) {
    {   /* 0050ff67 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050ff68 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x68u);  /* 0050ff69 LEA ECX,dword ptr [ESI + 0x68] */
    {   /* 0050ff6c CALL 0x462230 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ff71u);
        recomp_call(c, 0x462230u);
    }
    c->eip = 0x50ff6cu; recomp_jump(c, 0x50ff71u); return;
}
__attribute__((noinline)) void fn_0050ff71(X86 *RECOMP_CTX c) {
    {   /* 0050ff71 TEST BL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50ff74u; recomp_jump(c, 0x50ff8eu); return; }  /* 0050ff74 JE 0x50ff8e */
    c->eip = 0x50ff74u; recomp_jump(c, 0x50ff76u); return;
}
__attribute__((noinline)) void fn_0050ff76(X86 *RECOMP_CTX c) {
    {   /* 0050ff76 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0050ff78 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0050ff7c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050ff7d MOV ECX,ESI */
    {   /* 0050ff7f CALL 0x464c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ff84u);
        recomp_call(c, 0x464c30u);
    }
    c->eip = 0x50ff7fu; recomp_jump(c, 0x50ff84u); return;
}
__attribute__((noinline)) void fn_0050ff84(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0050ff84 MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[6] + 0x84u), (uint32_t)(c->r[0]));  /* 0050ff88 MOV dword ptr [ESI + 0x84],EAX */
    c->eip = 0x50ff88u; recomp_jump(c, 0x50ff8eu); return;
}
__attribute__((noinline)) void fn_0050ff8e(X86 *RECOMP_CTX c) {
    {   /* 0050ff8e TEST EBX,0x10000000 */
        uint32_t r_ = (c->r[3] & 0x10000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50ff94u; recomp_jump(c, 0x50ffa1u); return; }  /* 0050ff94 JE 0x50ffa1 */
    c->eip = 0x50ff94u; recomp_jump(c, 0x50ff96u); return;
}
__attribute__((noinline)) void fn_0050ff96(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0xd0u);  /* 0050ff96 LEA ECX,dword ptr [ESI + 0xd0] */
    {   /* 0050ff9c CALL 0x648450 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ffa1u);
        recomp_call(c, 0x648450u);
    }
    c->eip = 0x50ff9cu; recomp_jump(c, 0x50ffa1u); return;
}
__attribute__((noinline)) void fn_0050ffa1(X86 *RECOMP_CTX c) {
    {   /* 0050ffa1 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x50ffa3u; recomp_jump(c, 0x50ffeau); return; }  /* 0050ffa3 JNS 0x50ffea */
    c->eip = 0x50ffa3u; recomp_jump(c, 0x50ffa5u); return;
}
__attribute__((noinline)) void fn_0050ffa5(X86 *RECOMP_CTX c) {
    {   /* 0050ffa5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0x41u;  /* 0050ffa7 MOV ECX,0x41 */
    c->r[7] = (c->r[4] + 0x20u);  /* 0050ffac LEA EDI,dword ptr [ESP + 0x20] */
    rep_stosd(c);  /* 0050ffb0 STOSD.REP */
    {   /* 0050ffb2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x17u);  /* 0050ffb4 LEA ECX,dword ptr [ESP + 0x17] */
    {   /* 0050ffb8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050ffb9 MOV ECX,ESI */
    {   /* 0050ffbb CALL 0x464c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ffc0u);
        recomp_call(c, 0x464c30u);
    }
    c->eip = 0x50ffbbu; recomp_jump(c, 0x50ffc0u); return;
}
__attribute__((noinline)) void fn_0050ffc0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0050ffc0 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0050ffc4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50ffc6u; recomp_jump(c, 0x50ffd8u); return; }  /* 0050ffc6 JE 0x50ffd8 */
    c->eip = 0x50ffc6u; recomp_jump(c, 0x50ffc8u); return;
}
__attribute__((noinline)) void fn_0050ffc8(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 0050ffc8 MOVZX EDX,AL */
    {   /* 0050ffcb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 0050ffcc LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 0050ffd0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050ffd1 MOV ECX,ESI */
    {   /* 0050ffd3 CALL 0x464c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ffd8u);
        recomp_call(c, 0x464c30u);
    }
    c->eip = 0x50ffd3u; recomp_jump(c, 0x50ffd8u); return;
}
__attribute__((noinline)) void fn_0050ffd8(X86 *RECOMP_CTX c) {
    {   /* 0050ffd8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0050ffda LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0050ffde PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0xa4u);  /* 0050ffdf LEA ECX,dword ptr [ESI + 0xa4] */
    {   /* 0050ffe5 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x50ffeau);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x50ffe5u; recomp_jump(c, 0x50ffeau); return;
}
__attribute__((noinline)) void fn_0050ffea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0050ffea MOV ECX,dword ptr [0xad7800] */
    {   /* 0050fff0 CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x50fff5u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x50fff0u; recomp_jump(c, 0x50fff5u); return;
}
__attribute__((noinline)) void fn_0050fff5(X86 *RECOMP_CTX c) {
    {   /* 0050fff5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50fff7u; recomp_jump(c, 0x510120u); return; }  /* 0050fff7 JE 0x510120 */
    c->eip = 0x50fff7u; recomp_jump(c, 0x50fffdu); return;
}
__attribute__((noinline)) void fn_0050fffd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0050fffd MOV ECX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[1] + 0x84u));  /* 00510003 MOV EDI,dword ptr [ECX + 0x84] */
    {   /* 00510009 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[1] + 0x14u));  /* 0051000b MOV ESI,dword ptr [ECX + 0x14] */
    if (c->eflags_zf) { c->eip = 0x51000eu; recomp_jump(c, 0x5100ccu); return; }  /* 0051000e JE 0x5100cc */
    c->eip = 0x51000eu; recomp_jump(c, 0x510014u); return;
}
bool unit_0050e7e8(X86* c, uint32_t va) {
    switch (va) {
    case 0x50e7e8: fn_0050e7e8(c); return true;
    case 0x50e7f8: fn_0050e7f8(c); return true;
    case 0x50e80d: fn_0050e80d(c); return true;
    case 0x50e823: fn_0050e823(c); return true;
    case 0x50e841: fn_0050e841(c); return true;
    case 0x50e847: fn_0050e847(c); return true;
    case 0x50e857: fn_0050e857(c); return true;
    case 0x50e85e: fn_0050e85e(c); return true;
    case 0x50e871: fn_0050e871(c); return true;
    case 0x50e878: fn_0050e878(c); return true;
    case 0x50e87a: fn_0050e87a(c); return true;
    case 0x50e87c: fn_0050e87c(c); return true;
    case 0x50e893: fn_0050e893(c); return true;
    case 0x50e8a6: fn_0050e8a6(c); return true;
    case 0x50e8b6: fn_0050e8b6(c); return true;
    case 0x50e8ca: fn_0050e8ca(c); return true;
    case 0x50e8e0: fn_0050e8e0(c); return true;
    case 0x50e8fe: fn_0050e8fe(c); return true;
    case 0x50e904: fn_0050e904(c); return true;
    case 0x50e914: fn_0050e914(c); return true;
    case 0x50e91b: fn_0050e91b(c); return true;
    case 0x50e92e: fn_0050e92e(c); return true;
    case 0x50e935: fn_0050e935(c); return true;
    case 0x50e937: fn_0050e937(c); return true;
    case 0x50e939: fn_0050e939(c); return true;
    case 0x50e950: fn_0050e950(c); return true;
    case 0x50e963: fn_0050e963(c); return true;
    case 0x50e973: fn_0050e973(c); return true;
    case 0x50e988: fn_0050e988(c); return true;
    case 0x50e99e: fn_0050e99e(c); return true;
    case 0x50e9bc: fn_0050e9bc(c); return true;
    case 0x50e9c2: fn_0050e9c2(c); return true;
    case 0x50e9d2: fn_0050e9d2(c); return true;
    case 0x50e9d9: fn_0050e9d9(c); return true;
    case 0x50e9ec: fn_0050e9ec(c); return true;
    case 0x50e9f3: fn_0050e9f3(c); return true;
    case 0x50e9f5: fn_0050e9f5(c); return true;
    case 0x50e9f7: fn_0050e9f7(c); return true;
    case 0x50ea0e: fn_0050ea0e(c); return true;
    case 0x50ea21: fn_0050ea21(c); return true;
    case 0x50ea31: fn_0050ea31(c); return true;
    case 0x50ea45: fn_0050ea45(c); return true;
    case 0x50ea5b: fn_0050ea5b(c); return true;
    case 0x50ea70: fn_0050ea70(c); return true;
    case 0x50ea80: fn_0050ea80(c); return true;
    case 0x50ea88: fn_0050ea88(c); return true;
    case 0x50ea90: fn_0050ea90(c); return true;
    case 0x50ea9d: fn_0050ea9d(c); return true;
    case 0x50eaa5: fn_0050eaa5(c); return true;
    case 0x50eaad: fn_0050eaad(c); return true;
    case 0x50eac0: fn_0050eac0(c); return true;
    case 0x50ead3: fn_0050ead3(c); return true;
    case 0x50eada: fn_0050eada(c); return true;
    case 0x50eae1: fn_0050eae1(c); return true;
    case 0x50eae3: fn_0050eae3(c); return true;
    case 0x50eaea: fn_0050eaea(c); return true;
    case 0x50eaf5: fn_0050eaf5(c); return true;
    case 0x50eb06: fn_0050eb06(c); return true;
    case 0x50eb15: fn_0050eb15(c); return true;
    case 0x50eb20: fn_0050eb20(c); return true;
    case 0x50eb22: fn_0050eb22(c); return true;
    case 0x50eb26: fn_0050eb26(c); return true;
    case 0x50eb30: fn_0050eb30(c); return true;
    case 0x50eb32: fn_0050eb32(c); return true;
    case 0x50eb3b: fn_0050eb3b(c); return true;
    case 0x50eb3d: fn_0050eb3d(c); return true;
    case 0x50eb41: fn_0050eb41(c); return true;
    case 0x50eb4b: fn_0050eb4b(c); return true;
    case 0x50eb4d: fn_0050eb4d(c); return true;
    case 0x50eb56: fn_0050eb56(c); return true;
    case 0x50eb58: fn_0050eb58(c); return true;
    case 0x50eb5f: fn_0050eb5f(c); return true;
    case 0x50eb66: fn_0050eb66(c); return true;
    case 0x50eb78: fn_0050eb78(c); return true;
    case 0x50eb84: fn_0050eb84(c); return true;
    case 0x50eb86: fn_0050eb86(c); return true;
    case 0x50eb8a: fn_0050eb8a(c); return true;
    case 0x50eb8f: fn_0050eb8f(c); return true;
    case 0x50eb91: fn_0050eb91(c); return true;
    case 0x50eb98: fn_0050eb98(c); return true;
    case 0x50eb9b: fn_0050eb9b(c); return true;
    case 0x50eba2: fn_0050eba2(c); return true;
    case 0x50ebaa: fn_0050ebaa(c); return true;
    case 0x50ebb3: fn_0050ebb3(c); return true;
    case 0x50ebc0: fn_0050ebc0(c); return true;
    case 0x50ebdc: fn_0050ebdc(c); return true;
    case 0x50ebe3: fn_0050ebe3(c); return true;
    case 0x50ebeb: fn_0050ebeb(c); return true;
    case 0x50ebf0: fn_0050ebf0(c); return true;
    case 0x50ec0b: fn_0050ec0b(c); return true;
    case 0x50ec12: fn_0050ec12(c); return true;
    case 0x50ec18: fn_0050ec18(c); return true;
    case 0x50ec20: fn_0050ec20(c); return true;
    case 0x50ec30: fn_0050ec30(c); return true;
    case 0x50ec3d: fn_0050ec3d(c); return true;
    case 0x50ec46: fn_0050ec46(c); return true;
    case 0x50ec4f: fn_0050ec4f(c); return true;
    case 0x50ec60: fn_0050ec60(c); return true;
    case 0x50ecb4: fn_0050ecb4(c); return true;
    case 0x50ecc0: fn_0050ecc0(c); return true;
    case 0x50eccc: fn_0050eccc(c); return true;
    case 0x50ecd5: fn_0050ecd5(c); return true;
    case 0x50ecf4: fn_0050ecf4(c); return true;
    case 0x50ed10: fn_0050ed10(c); return true;
    case 0x50ed35: fn_0050ed35(c); return true;
    case 0x50ed5c: fn_0050ed5c(c); return true;
    case 0x50ed6b: fn_0050ed6b(c); return true;
    case 0x50ed75: fn_0050ed75(c); return true;
    case 0x50eda7: fn_0050eda7(c); return true;
    case 0x50edc0: fn_0050edc0(c); return true;
    case 0x50edc8: fn_0050edc8(c); return true;
    case 0x50edcf: fn_0050edcf(c); return true;
    case 0x50edd5: fn_0050edd5(c); return true;
    case 0x50edd8: fn_0050edd8(c); return true;
    case 0x50ede0: fn_0050ede0(c); return true;
    case 0x50ee10: fn_0050ee10(c); return true;
    case 0x50ee19: fn_0050ee19(c); return true;
    case 0x50ee24: fn_0050ee24(c); return true;
    case 0x50ee30: fn_0050ee30(c); return true;
    case 0x50ee35: fn_0050ee35(c); return true;
    case 0x50ee3c: fn_0050ee3c(c); return true;
    case 0x50ee43: fn_0050ee43(c); return true;
    case 0x50ee54: fn_0050ee54(c); return true;
    case 0x50ee5e: fn_0050ee5e(c); return true;
    case 0x50ee61: fn_0050ee61(c); return true;
    case 0x50ee70: fn_0050ee70(c); return true;
    case 0x50ee78: fn_0050ee78(c); return true;
    case 0x50ee7e: fn_0050ee7e(c); return true;
    case 0x50ee83: fn_0050ee83(c); return true;
    case 0x50ee87: fn_0050ee87(c); return true;
    case 0x50ee8b: fn_0050ee8b(c); return true;
    case 0x50ee92: fn_0050ee92(c); return true;
    case 0x50ee97: fn_0050ee97(c); return true;
    case 0x50eea2: fn_0050eea2(c); return true;
    case 0x50eea5: fn_0050eea5(c); return true;
    case 0x50eeac: fn_0050eeac(c); return true;
    case 0x50eeb1: fn_0050eeb1(c); return true;
    case 0x50eebb: fn_0050eebb(c); return true;
    case 0x50eebe: fn_0050eebe(c); return true;
    case 0x50eec9: fn_0050eec9(c); return true;
    case 0x50eed9: fn_0050eed9(c); return true;
    case 0x50eee3: fn_0050eee3(c); return true;
    case 0x50eee9: fn_0050eee9(c); return true;
    case 0x50eef0: fn_0050eef0(c); return true;
    case 0x50eefb: fn_0050eefb(c); return true;
    case 0x50ef01: fn_0050ef01(c); return true;
    case 0x50ef06: fn_0050ef06(c); return true;
    case 0x50ef0f: fn_0050ef0f(c); return true;
    case 0x50ef14: fn_0050ef14(c); return true;
    case 0x50ef18: fn_0050ef18(c); return true;
    case 0x50ef1e: fn_0050ef1e(c); return true;
    case 0x50ef23: fn_0050ef23(c); return true;
    case 0x50ef2a: fn_0050ef2a(c); return true;
    case 0x50ef2e: fn_0050ef2e(c); return true;
    case 0x50ef30: fn_0050ef30(c); return true;
    case 0x50ef37: fn_0050ef37(c); return true;
    case 0x50ef3c: fn_0050ef3c(c); return true;
    case 0x50ef40: fn_0050ef40(c); return true;
    case 0x50ef47: fn_0050ef47(c); return true;
    case 0x50ef4c: fn_0050ef4c(c); return true;
    case 0x50ef58: fn_0050ef58(c); return true;
    case 0x50ef5e: fn_0050ef5e(c); return true;
    case 0x50ef66: fn_0050ef66(c); return true;
    case 0x50ef6a: fn_0050ef6a(c); return true;
    case 0x50ef71: fn_0050ef71(c); return true;
    case 0x50ef7a: fn_0050ef7a(c); return true;
    case 0x50ef90: fn_0050ef90(c); return true;
    case 0x50ef9c: fn_0050ef9c(c); return true;
    case 0x50efa1: fn_0050efa1(c); return true;
    case 0x50efa9: fn_0050efa9(c); return true;
    case 0x50efb0: fn_0050efb0(c); return true;
    case 0x50efb7: fn_0050efb7(c); return true;
    case 0x50efbc: fn_0050efbc(c); return true;
    case 0x50efc4: fn_0050efc4(c); return true;
    case 0x50efce: fn_0050efce(c); return true;
    case 0x50efde: fn_0050efde(c); return true;
    case 0x50efe3: fn_0050efe3(c); return true;
    case 0x50efeb: fn_0050efeb(c); return true;
    case 0x50efec: fn_0050efec(c); return true;
    case 0x50eff5: fn_0050eff5(c); return true;
    case 0x50f010: fn_0050f010(c); return true;
    case 0x50f020: fn_0050f020(c); return true;
    case 0x50f02d: fn_0050f02d(c); return true;
    case 0x50f036: fn_0050f036(c); return true;
    case 0x50f03c: fn_0050f03c(c); return true;
    case 0x50f043: fn_0050f043(c); return true;
    case 0x50f04a: fn_0050f04a(c); return true;
    case 0x50f059: fn_0050f059(c); return true;
    case 0x50f05b: fn_0050f05b(c); return true;
    case 0x50f05e: fn_0050f05e(c); return true;
    case 0x50f065: fn_0050f065(c); return true;
    case 0x50f06c: fn_0050f06c(c); return true;
    case 0x50f071: fn_0050f071(c); return true;
    case 0x50f07b: fn_0050f07b(c); return true;
    case 0x50f083: fn_0050f083(c); return true;
    case 0x50f087: fn_0050f087(c); return true;
    case 0x50f098: fn_0050f098(c); return true;
    case 0x50f0a1: fn_0050f0a1(c); return true;
    case 0x50f0a9: fn_0050f0a9(c); return true;
    case 0x50f0af: fn_0050f0af(c); return true;
    case 0x50f0b5: fn_0050f0b5(c); return true;
    case 0x50f0b6: fn_0050f0b6(c); return true;
    case 0x50f0c0: fn_0050f0c0(c); return true;
    case 0x50f0ce: fn_0050f0ce(c); return true;
    case 0x50f0d3: fn_0050f0d3(c); return true;
    case 0x50f0d6: fn_0050f0d6(c); return true;
    case 0x50f0dc: fn_0050f0dc(c); return true;
    case 0x50f0e0: fn_0050f0e0(c); return true;
    case 0x50f0e7: fn_0050f0e7(c); return true;
    case 0x50f0ec: fn_0050f0ec(c); return true;
    case 0x50f0f0: fn_0050f0f0(c); return true;
    case 0x50f0f7: fn_0050f0f7(c); return true;
    case 0x50f0fd: fn_0050f0fd(c); return true;
    case 0x50f110: fn_0050f110(c); return true;
    case 0x50f11c: fn_0050f11c(c); return true;
    case 0x50f121: fn_0050f121(c); return true;
    case 0x50f123: fn_0050f123(c); return true;
    case 0x50f12a: fn_0050f12a(c); return true;
    case 0x50f132: fn_0050f132(c); return true;
    case 0x50f140: fn_0050f140(c); return true;
    case 0x50f14e: fn_0050f14e(c); return true;
    case 0x50f153: fn_0050f153(c); return true;
    case 0x50f156: fn_0050f156(c); return true;
    case 0x50f15a: fn_0050f15a(c); return true;
    case 0x50f160: fn_0050f160(c); return true;
    case 0x50f167: fn_0050f167(c); return true;
    case 0x50f16c: fn_0050f16c(c); return true;
    case 0x50f170: fn_0050f170(c); return true;
    case 0x50f177: fn_0050f177(c); return true;
    case 0x50f17d: fn_0050f17d(c); return true;
    case 0x50f190: fn_0050f190(c); return true;
    case 0x50f192: fn_0050f192(c); return true;
    case 0x50f199: fn_0050f199(c); return true;
    case 0x50f1a1: fn_0050f1a1(c); return true;
    case 0x50f1b0: fn_0050f1b0(c); return true;
    case 0x50f1d8: fn_0050f1d8(c); return true;
    case 0x50f1e0: fn_0050f1e0(c); return true;
    case 0x50f1ed: fn_0050f1ed(c); return true;
    case 0x50f1fb: fn_0050f1fb(c); return true;
    case 0x50f202: fn_0050f202(c); return true;
    case 0x50f20f: fn_0050f20f(c); return true;
    case 0x50f21a: fn_0050f21a(c); return true;
    case 0x50f233: fn_0050f233(c); return true;
    case 0x50f23c: fn_0050f23c(c); return true;
    case 0x50f245: fn_0050f245(c); return true;
    case 0x50f258: fn_0050f258(c); return true;
    case 0x50f268: fn_0050f268(c); return true;
    case 0x50f26d: fn_0050f26d(c); return true;
    case 0x50f271: fn_0050f271(c); return true;
    case 0x50f276: fn_0050f276(c); return true;
    case 0x50f27d: fn_0050f27d(c); return true;
    case 0x50f28e: fn_0050f28e(c); return true;
    case 0x50f295: fn_0050f295(c); return true;
    case 0x50f2a1: fn_0050f2a1(c); return true;
    case 0x50f2a6: fn_0050f2a6(c); return true;
    case 0x50f2ad: fn_0050f2ad(c); return true;
    case 0x50f2b4: fn_0050f2b4(c); return true;
    case 0x50f2bb: fn_0050f2bb(c); return true;
    case 0x50f2c8: fn_0050f2c8(c); return true;
    case 0x50f2d8: fn_0050f2d8(c); return true;
    case 0x50f2dc: fn_0050f2dc(c); return true;
    case 0x50f2e2: fn_0050f2e2(c); return true;
    case 0x50f2e5: fn_0050f2e5(c); return true;
    case 0x50f2e7: fn_0050f2e7(c); return true;
    case 0x50f2f7: fn_0050f2f7(c); return true;
    case 0x50f300: fn_0050f300(c); return true;
    case 0x50f311: fn_0050f311(c); return true;
    case 0x50f320: fn_0050f320(c); return true;
    case 0x50f330: fn_0050f330(c); return true;
    case 0x50f338: fn_0050f338(c); return true;
    case 0x50f33c: fn_0050f33c(c); return true;
    case 0x50f340: fn_0050f340(c); return true;
    case 0x50f350: fn_0050f350(c); return true;
    case 0x50f358: fn_0050f358(c); return true;
    case 0x50f35c: fn_0050f35c(c); return true;
    case 0x50f364: fn_0050f364(c); return true;
    case 0x50f373: fn_0050f373(c); return true;
    case 0x50f379: fn_0050f379(c); return true;
    case 0x50f37e: fn_0050f37e(c); return true;
    case 0x50f380: fn_0050f380(c); return true;
    case 0x50f384: fn_0050f384(c); return true;
    case 0x50f38b: fn_0050f38b(c); return true;
    case 0x50f390: fn_0050f390(c); return true;
    case 0x50f399: fn_0050f399(c); return true;
    case 0x50f3a0: fn_0050f3a0(c); return true;
    case 0x50f3a4: fn_0050f3a4(c); return true;
    case 0x50f3ae: fn_0050f3ae(c); return true;
    case 0x50f3b7: fn_0050f3b7(c); return true;
    case 0x50f3be: fn_0050f3be(c); return true;
    case 0x50f3d5: fn_0050f3d5(c); return true;
    case 0x50f3d6: fn_0050f3d6(c); return true;
    case 0x50f3e0: fn_0050f3e0(c); return true;
    case 0x50f3f0: fn_0050f3f0(c); return true;
    case 0x50f410: fn_0050f410(c); return true;
    case 0x50f418: fn_0050f418(c); return true;
    case 0x50f422: fn_0050f422(c); return true;
    case 0x50f427: fn_0050f427(c); return true;
    case 0x50f429: fn_0050f429(c); return true;
    case 0x50f430: fn_0050f430(c); return true;
    case 0x50f437: fn_0050f437(c); return true;
    case 0x50f442: fn_0050f442(c); return true;
    case 0x50f448: fn_0050f448(c); return true;
    case 0x50f44c: fn_0050f44c(c); return true;
    case 0x50f456: fn_0050f456(c); return true;
    case 0x50f459: fn_0050f459(c); return true;
    case 0x50f460: fn_0050f460(c); return true;
    case 0x50f468: fn_0050f468(c); return true;
    case 0x50f472: fn_0050f472(c); return true;
    case 0x50f477: fn_0050f477(c); return true;
    case 0x50f479: fn_0050f479(c); return true;
    case 0x50f480: fn_0050f480(c); return true;
    case 0x50f486: fn_0050f486(c); return true;
    case 0x50f48f: fn_0050f48f(c); return true;
    case 0x50f4a0: fn_0050f4a0(c); return true;
    case 0x50f4a6: fn_0050f4a6(c); return true;
    case 0x50f4af: fn_0050f4af(c); return true;
    case 0x50f4c0: fn_0050f4c0(c); return true;
    case 0x50f4c6: fn_0050f4c6(c); return true;
    case 0x50f4cf: fn_0050f4cf(c); return true;
    case 0x50f4e0: fn_0050f4e0(c); return true;
    case 0x50f4e6: fn_0050f4e6(c); return true;
    case 0x50f4ef: fn_0050f4ef(c); return true;
    case 0x50f500: fn_0050f500(c); return true;
    case 0x50f506: fn_0050f506(c); return true;
    case 0x50f514: fn_0050f514(c); return true;
    case 0x50f519: fn_0050f519(c); return true;
    case 0x50f51c: fn_0050f51c(c); return true;
    case 0x50f52c: fn_0050f52c(c); return true;
    case 0x50f530: fn_0050f530(c); return true;
    case 0x50f540: fn_0050f540(c); return true;
    case 0x50f54e: fn_0050f54e(c); return true;
    case 0x50f55b: fn_0050f55b(c); return true;
    case 0x50f562: fn_0050f562(c); return true;
    case 0x50f56f: fn_0050f56f(c); return true;
    case 0x50f576: fn_0050f576(c); return true;
    case 0x50f583: fn_0050f583(c); return true;
    case 0x50f58a: fn_0050f58a(c); return true;
    case 0x50f597: fn_0050f597(c); return true;
    case 0x50f59e: fn_0050f59e(c); return true;
    case 0x50f5ab: fn_0050f5ab(c); return true;
    case 0x50f5b2: fn_0050f5b2(c); return true;
    case 0x50f5bf: fn_0050f5bf(c); return true;
    case 0x50f5c6: fn_0050f5c6(c); return true;
    case 0x50f5d3: fn_0050f5d3(c); return true;
    case 0x50f5da: fn_0050f5da(c); return true;
    case 0x50f5e7: fn_0050f5e7(c); return true;
    case 0x50f5ee: fn_0050f5ee(c); return true;
    case 0x50f5fd: fn_0050f5fd(c); return true;
    case 0x50f601: fn_0050f601(c); return true;
    case 0x50f60a: fn_0050f60a(c); return true;
    case 0x50f611: fn_0050f611(c); return true;
    case 0x50f61a: fn_0050f61a(c); return true;
    case 0x50f621: fn_0050f621(c); return true;
    case 0x50f629: fn_0050f629(c); return true;
    case 0x50f62e: fn_0050f62e(c); return true;
    case 0x50f632: fn_0050f632(c); return true;
    case 0x50f63a: fn_0050f63a(c); return true;
    case 0x50f641: fn_0050f641(c); return true;
    case 0x50f649: fn_0050f649(c); return true;
    case 0x50f650: fn_0050f650(c); return true;
    case 0x50f658: fn_0050f658(c); return true;
    case 0x50f65f: fn_0050f65f(c); return true;
    case 0x50f667: fn_0050f667(c); return true;
    case 0x50f66e: fn_0050f66e(c); return true;
    case 0x50f67a: fn_0050f67a(c); return true;
    case 0x50f67f: fn_0050f67f(c); return true;
    case 0x50f6f0: fn_0050f6f0(c); return true;
    case 0x50f700: fn_0050f700(c); return true;
    case 0x50f70e: fn_0050f70e(c); return true;
    case 0x50f720: fn_0050f720(c); return true;
    case 0x50f724: fn_0050f724(c); return true;
    case 0x50f736: fn_0050f736(c); return true;
    case 0x50f73a: fn_0050f73a(c); return true;
    case 0x50f74c: fn_0050f74c(c); return true;
    case 0x50f750: fn_0050f750(c); return true;
    case 0x50f762: fn_0050f762(c); return true;
    case 0x50f766: fn_0050f766(c); return true;
    case 0x50f778: fn_0050f778(c); return true;
    case 0x50f77c: fn_0050f77c(c); return true;
    case 0x50f78e: fn_0050f78e(c); return true;
    case 0x50f792: fn_0050f792(c); return true;
    case 0x50f7a4: fn_0050f7a4(c); return true;
    case 0x50f7a8: fn_0050f7a8(c); return true;
    case 0x50f7ba: fn_0050f7ba(c); return true;
    case 0x50f7be: fn_0050f7be(c); return true;
    case 0x50f7ca: fn_0050f7ca(c); return true;
    case 0x50f7ce: fn_0050f7ce(c); return true;
    case 0x50f7db: fn_0050f7db(c); return true;
    case 0x50f7df: fn_0050f7df(c); return true;
    case 0x50f7ec: fn_0050f7ec(c); return true;
    case 0x50f7f0: fn_0050f7f0(c); return true;
    case 0x50f7fd: fn_0050f7fd(c); return true;
    case 0x50f801: fn_0050f801(c); return true;
    case 0x50f80e: fn_0050f80e(c); return true;
    case 0x50f812: fn_0050f812(c); return true;
    case 0x50f81f: fn_0050f81f(c); return true;
    case 0x50f823: fn_0050f823(c); return true;
    case 0x50f830: fn_0050f830(c); return true;
    case 0x50f834: fn_0050f834(c); return true;
    case 0x50f848: fn_0050f848(c); return true;
    case 0x50f854: fn_0050f854(c); return true;
    case 0x50f8c0: fn_0050f8c0(c); return true;
    case 0x50f8ca: fn_0050f8ca(c); return true;
    case 0x50f8d5: fn_0050f8d5(c); return true;
    case 0x50f8e0: fn_0050f8e0(c); return true;
    case 0x50f8fc: fn_0050f8fc(c); return true;
    case 0x50f90c: fn_0050f90c(c); return true;
    case 0x50f91c: fn_0050f91c(c); return true;
    case 0x50f932: fn_0050f932(c); return true;
    case 0x50f93d: fn_0050f93d(c); return true;
    case 0x50f946: fn_0050f946(c); return true;
    case 0x50f94c: fn_0050f94c(c); return true;
    case 0x50f958: fn_0050f958(c); return true;
    case 0x50f96e: fn_0050f96e(c); return true;
    case 0x50f97b: fn_0050f97b(c); return true;
    case 0x50f981: fn_0050f981(c); return true;
    case 0x50f98c: fn_0050f98c(c); return true;
    case 0x50f995: fn_0050f995(c); return true;
    case 0x50f99e: fn_0050f99e(c); return true;
    case 0x50f9ae: fn_0050f9ae(c); return true;
    case 0x50f9be: fn_0050f9be(c); return true;
    case 0x50f9d6: fn_0050f9d6(c); return true;
    case 0x50f9e9: fn_0050f9e9(c); return true;
    case 0x50fa07: fn_0050fa07(c); return true;
    case 0x50fa11: fn_0050fa11(c); return true;
    case 0x50fa1b: fn_0050fa1b(c); return true;
    case 0x50fa21: fn_0050fa21(c); return true;
    case 0x50fa2d: fn_0050fa2d(c); return true;
    case 0x50fa43: fn_0050fa43(c); return true;
    case 0x50fa4e: fn_0050fa4e(c); return true;
    case 0x50fa57: fn_0050fa57(c); return true;
    case 0x50fa63: fn_0050fa63(c); return true;
    case 0x50fa79: fn_0050fa79(c); return true;
    case 0x50fa82: fn_0050fa82(c); return true;
    case 0x50fa88: fn_0050fa88(c); return true;
    case 0x50fa8f: fn_0050fa8f(c); return true;
    case 0x50fab9: fn_0050fab9(c); return true;
    case 0x50fac6: fn_0050fac6(c); return true;
    case 0x50facf: fn_0050facf(c); return true;
    case 0x50fadc: fn_0050fadc(c); return true;
    case 0x50fae2: fn_0050fae2(c); return true;
    case 0x50faee: fn_0050faee(c); return true;
    case 0x50faff: fn_0050faff(c); return true;
    case 0x50fb03: fn_0050fb03(c); return true;
    case 0x50fb05: fn_0050fb05(c); return true;
    case 0x50fb40: fn_0050fb40(c); return true;
    case 0x50fb51: fn_0050fb51(c); return true;
    case 0x50fb55: fn_0050fb55(c); return true;
    case 0x50fb5a: fn_0050fb5a(c); return true;
    case 0x50fb6d: fn_0050fb6d(c); return true;
    case 0x50fb75: fn_0050fb75(c); return true;
    case 0x50fb77: fn_0050fb77(c); return true;
    case 0x50fb83: fn_0050fb83(c); return true;
    case 0x50fb8e: fn_0050fb8e(c); return true;
    case 0x50fb99: fn_0050fb99(c); return true;
    case 0x50fba4: fn_0050fba4(c); return true;
    case 0x50fbab: fn_0050fbab(c); return true;
    case 0x50fbae: fn_0050fbae(c); return true;
    case 0x50fbb6: fn_0050fbb6(c); return true;
    case 0x50fbc1: fn_0050fbc1(c); return true;
    case 0x50fbc3: fn_0050fbc3(c); return true;
    case 0x50fbc8: fn_0050fbc8(c); return true;
    case 0x50fbd5: fn_0050fbd5(c); return true;
    case 0x50fbda: fn_0050fbda(c); return true;
    case 0x50fbe0: fn_0050fbe0(c); return true;
    case 0x50fbe7: fn_0050fbe7(c); return true;
    case 0x50fbeb: fn_0050fbeb(c); return true;
    case 0x50fbf4: fn_0050fbf4(c); return true;
    case 0x50fc04: fn_0050fc04(c); return true;
    case 0x50fc0c: fn_0050fc0c(c); return true;
    case 0x50fc27: fn_0050fc27(c); return true;
    case 0x50fc39: fn_0050fc39(c); return true;
    case 0x50fc44: fn_0050fc44(c); return true;
    case 0x50fc5c: fn_0050fc5c(c); return true;
    case 0x50fc5f: fn_0050fc5f(c); return true;
    case 0x50fc70: fn_0050fc70(c); return true;
    case 0x50fc95: fn_0050fc95(c); return true;
    case 0x50fc99: fn_0050fc99(c); return true;
    case 0x50fcb3: fn_0050fcb3(c); return true;
    case 0x50fccc: fn_0050fccc(c); return true;
    case 0x50fce0: fn_0050fce0(c); return true;
    case 0x50fce8: fn_0050fce8(c); return true;
    case 0x50fcf4: fn_0050fcf4(c); return true;
    case 0x50fcfd: fn_0050fcfd(c); return true;
    case 0x50fd06: fn_0050fd06(c); return true;
    case 0x50fd0f: fn_0050fd0f(c); return true;
    case 0x50fd14: fn_0050fd14(c); return true;
    case 0x50fd2c: fn_0050fd2c(c); return true;
    case 0x50fd34: fn_0050fd34(c); return true;
    case 0x50fd3f: fn_0050fd3f(c); return true;
    case 0x50fd44: fn_0050fd44(c); return true;
    case 0x50fd50: fn_0050fd50(c); return true;
    case 0x50fd55: fn_0050fd55(c); return true;
    case 0x50fd60: fn_0050fd60(c); return true;
    case 0x50fd67: fn_0050fd67(c); return true;
    case 0x50fd7b: fn_0050fd7b(c); return true;
    case 0x50fd83: fn_0050fd83(c); return true;
    case 0x50fd8f: fn_0050fd8f(c); return true;
    case 0x50fd98: fn_0050fd98(c); return true;
    case 0x50fdaa: fn_0050fdaa(c); return true;
    case 0x50fdb2: fn_0050fdb2(c); return true;
    case 0x50fdcd: fn_0050fdcd(c); return true;
    case 0x50fdde: fn_0050fdde(c); return true;
    case 0x50fde3: fn_0050fde3(c); return true;
    case 0x50fdfa: fn_0050fdfa(c); return true;
    case 0x50fdfd: fn_0050fdfd(c); return true;
    case 0x50fe08: fn_0050fe08(c); return true;
    case 0x50fe0c: fn_0050fe0c(c); return true;
    case 0x50fe23: fn_0050fe23(c); return true;
    case 0x50fe37: fn_0050fe37(c); return true;
    case 0x50fe3a: fn_0050fe3a(c); return true;
    case 0x50fe3f: fn_0050fe3f(c); return true;
    case 0x50fe50: fn_0050fe50(c); return true;
    case 0x50fe82: fn_0050fe82(c); return true;
    case 0x50fe8a: fn_0050fe8a(c); return true;
    case 0x50fe9c: fn_0050fe9c(c); return true;
    case 0x50fea6: fn_0050fea6(c); return true;
    case 0x50feb5: fn_0050feb5(c); return true;
    case 0x50febd: fn_0050febd(c); return true;
    case 0x50fed3: fn_0050fed3(c); return true;
    case 0x50feeb: fn_0050feeb(c); return true;
    case 0x50fef0: fn_0050fef0(c); return true;
    case 0x50ff0c: fn_0050ff0c(c); return true;
    case 0x50ff0f: fn_0050ff0f(c); return true;
    case 0x50ff28: fn_0050ff28(c); return true;
    case 0x50ff3d: fn_0050ff3d(c); return true;
    case 0x50ff46: fn_0050ff46(c); return true;
    case 0x50ff53: fn_0050ff53(c); return true;
    case 0x50ff5d: fn_0050ff5d(c); return true;
    case 0x50ff67: fn_0050ff67(c); return true;
    case 0x50ff71: fn_0050ff71(c); return true;
    case 0x50ff76: fn_0050ff76(c); return true;
    case 0x50ff84: fn_0050ff84(c); return true;
    case 0x50ff8e: fn_0050ff8e(c); return true;
    case 0x50ff96: fn_0050ff96(c); return true;
    case 0x50ffa1: fn_0050ffa1(c); return true;
    case 0x50ffa5: fn_0050ffa5(c); return true;
    case 0x50ffc0: fn_0050ffc0(c); return true;
    case 0x50ffc8: fn_0050ffc8(c); return true;
    case 0x50ffd8: fn_0050ffd8(c); return true;
    case 0x50ffea: fn_0050ffea(c); return true;
    case 0x50fff5: fn_0050fff5(c); return true;
    case 0x50fffd: fn_0050fffd(c); return true;
    default: return false;
    }
}
