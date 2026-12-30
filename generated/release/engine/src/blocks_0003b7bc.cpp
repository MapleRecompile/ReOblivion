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
__attribute__((noinline)) void fn_0043b7bc(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 0043b7bc LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 0043b7bf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0043b7c0 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x43b7c6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x43b7c0u; recomp_jump(c, 0x43b7c6u); return;
}
__attribute__((noinline)) void fn_0043b7c6(X86 *RECOMP_CTX c) {
    {   /* 0043b7c6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x43b7c8u; recomp_jump(c, 0x43b7d2u); return; }  /* 0043b7c8 JNE 0x43b7d2 */
    c->eip = 0x43b7c8u; recomp_jump(c, 0x43b7cau); return;
}
__attribute__((noinline)) void fn_0043b7ca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0043b7ca MOV EAX,dword ptr [EBX] */
    {   /* 0043b7cc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0043b7ce MOV ECX,EBX */
    {   /* 0043b7d0 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x43b7d2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x43b7d0u; recomp_jump(c, 0x43b7d2u); return;
}
__attribute__((noinline)) void fn_0043b7d2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0043b7d2 MOV ECX,dword ptr [ESP + 0x14] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0043b7d6 MOV dword ptr FS:[0x0],ECX */
    {   /* 0043b7dd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0043b7de POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0043b7df POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0043b7e0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0043b7e1 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0043b7e4 RET 0x8 */
}
__attribute__((noinline)) void fn_0043b7e7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0043b7e7 MOV EDX,dword ptr [ESI] */
    {   /* 0043b7e9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0043b7ea MOV ECX,ESI */
    {   /* 0043b7ec CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x43b7efu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x43b7ecu; recomp_jump(c, 0x43b7efu); return;
}
__attribute__((noinline)) void fn_0043b7ef(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x28u));  /* 0043b7ef MOV EBX,dword ptr [ESP + 0x28] */
    {   /* 0043b7f3 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0043b7f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[4];  /* 0043b7f6 MOV EAX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 0043b7f8 MOV dword ptr [ESP + 0x28],ESP */
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0043b7fc MOV dword ptr [EAX],EBX */
    if (c->eflags_zf) { c->eip = 0x43b7feu; recomp_jump(c, 0x43b80au); return; }  /* 0043b7fe JE 0x43b80a */
    c->eip = 0x43b7feu; recomp_jump(c, 0x43b800u); return;
}
__attribute__((noinline)) void fn_0043b800(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 0043b800 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0043b803 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0043b804 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x43b80au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x43b804u; recomp_jump(c, 0x43b80au); return;
}
__attribute__((noinline)) void fn_0043b80a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0043b80a MOV EDX,dword ptr [ESI] */
    {   /* 0043b80c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0043b80d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0043b80e MOV ECX,ESI */
    {   /* 0043b810 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x43b813u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x43b810u; recomp_jump(c, 0x43b813u); return;
}
__attribute__((noinline)) void fn_0043b813(X86 *RECOMP_CTX c) {
    {   /* 0043b813 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0043b815 MOV dword ptr [ESP + 0x1c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x43b81du; recomp_jump(c, 0x43b7d2u); return; }  /* 0043b81d JE 0x43b7d2 */
    c->eip = 0x43b81du; recomp_jump(c, 0x43b81fu); return;
}
__attribute__((noinline)) void fn_0043b81f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 0043b81f LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0043b822 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0043b823 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x43b829u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x43b823u; recomp_jump(c, 0x43b829u); return;
}
__attribute__((noinline)) void fn_0043b829(X86 *RECOMP_CTX c) {
    {   /* 0043b829 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x43b82bu; recomp_jump(c, 0x43b7d2u); return; }  /* 0043b82b JNE 0x43b7d2 */
    c->eip = 0x43b82bu; recomp_jump(c, 0x43b82du); return;
}
__attribute__((noinline)) void fn_0043b82d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0043b82d MOV EDX,dword ptr [EBX] */
    {   /* 0043b82f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0043b831 MOV ECX,EBX */
    {   /* 0043b833 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x43b835u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x43b833u; recomp_jump(c, 0x43b835u); return;
}
__attribute__((noinline)) void fn_0043b835(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0043b835 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0043b839 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0043b83a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0043b83b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0043b83c MOV dword ptr FS:[0x0],ECX */
    {   /* 0043b843 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0043b844 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0043b847 RET 0x8 */
}
__attribute__((noinline)) void fn_0043b850(X86 *RECOMP_CTX c) {
    {   /* 0043b850 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0043b852 PUSH 0x9764a8 */
        uint32_t v_ = 0x9764a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0043b857 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0043b85d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0043b85e MOV dword ptr FS:[0x0],ESP */
    {   /* 0043b865 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0043b866 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0043b867 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0043b868 MOV ESI,ECX */
    {   /* 0043b86a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0x9f240cu));  /* 0043b86c MOV dword ptr [ESI],0x9f240c */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 0043b872 MOV dword ptr [ESI + 0x4],EDI */
    {   /* 0043b875 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0043b876 MOV dword ptr [ESI + 0x8],EDI */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0043b879 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0043b87c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0043b87e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0043b87f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0043b880 MOV dword ptr [ESP + 0x18],ESI */
    wr32((c->r[6] + 0xcu), (uint32_t)(0x1u));  /* 0043b884 MOV dword ptr [ESI + 0xc],0x1 */
    {   /* 0043b88b CALL dword ptr [0x9eb130] */
        uint32_t t_ = rd32(0x9eb130u);
        c->r[4] -= 4; wr32(c->r[4], 0x43b891u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x43b88bu; recomp_jump(c, 0x43b891u); return;
}
__attribute__((noinline)) void fn_0043b891(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0043b891 MOV dword ptr [ESI + 0x10],EAX */
    c->r[1] = (c->r[6] + 0x180u);  /* 0043b894 LEA ECX,dword ptr [ESI + 0x180] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0043b89a MOV dword ptr [ESP + 0x14],EDI */
    wr32(c->r[6], (uint32_t)(0x9f2ffcu));  /* 0043b89e MOV dword ptr [ESI],0x9f2ffc */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[7]));  /* 0043b8a4 MOV dword ptr [ESI + 0x18],EDI */
    {   /* 0043b8a7 CALL 0x401000 */
        c->r[4] -= 4; wr32(c->r[4], 0x43b8acu);
        recomp_call(c, 0x401000u);
    }
    c->eip = 0x43b8a7u; recomp_jump(c, 0x43b8acu); return;
}
__attribute__((noinline)) void fn_0043b8ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0043b8ac MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0043b8b0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0043b8b1 MOV EAX,ESI */
    {   /* 0043b8b3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0043b8b4 MOV dword ptr FS:[0x0],ECX */
    {   /* 0043b8bb ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0043b8be RET */
}
__attribute__((noinline)) void fn_0043b8c0(X86 *RECOMP_CTX c) {
    {   /* 0043b8c0 CALL 0x4e5490 */
        c->r[4] -= 4; wr32(c->r[4], 0x43b8c5u);
        recomp_call(c, 0x4e5490u);
    }
    c->eip = 0x43b8c0u; recomp_jump(c, 0x43b8c5u); return;
}
__attribute__((noinline)) void fn_0043b8c5(X86 *RECOMP_CTX c) {
    {   /* 0043b8c5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x43b8c7u; recomp_jump(c, 0x43b8e4u); return; }  /* 0043b8c7 JE 0x43b8e4 */
    c->eip = 0x43b8c7u; recomp_jump(c, 0x43b8c9u); return;
}
__attribute__((noinline)) void fn_0043b8c9(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[0] + 0x20au)));  /* 0043b8c9 MOVZX EDX,word ptr [EAX + 0x20a] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0043b8d0 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0043b8d4 CMP EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x43b8d6u; recomp_jump(c, 0x43b8e4u); return; }  /* 0043b8d6 JBE 0x43b8e4 */
    c->eip = 0x43b8d6u; recomp_jump(c, 0x43b8d8u); return;
}
__attribute__((noinline)) void fn_0043b8d8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x204u));  /* 0043b8d8 MOV EAX,dword ptr [EAX + 0x204] */
    c->r[0] = rd32((c->r[0] + c->r[1] * 4u));  /* 0043b8de MOV EAX,dword ptr [EAX + ECX*0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0043b8e1 RET 0x4 */
}
__attribute__((noinline)) void fn_0043b8e4(X86 *RECOMP_CTX c) {
    {   /* 0043b8e4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0043b8e6 RET 0x4 */
}
__attribute__((noinline)) void fn_0043b8f0(X86 *RECOMP_CTX c) {
    {   /* 0043b8f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0043b8f1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0043b8f5 ADD ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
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
    {   /* 0043b8f8 CALL 0x4e5490 */
        c->r[4] -= 4; wr32(c->r[4], 0x43b8fdu);
        recomp_call(c, 0x4e5490u);
    }
    c->eip = 0x43b8f8u; recomp_jump(c, 0x43b8fdu); return;
}
__attribute__((noinline)) void fn_0043b8fd(X86 *RECOMP_CTX c) {
    {   /* 0043b8fd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x43b8ffu; recomp_jump(c, 0x43b935u); return; }  /* 0043b8ff JE 0x43b935 */
    c->eip = 0x43b8ffu; recomp_jump(c, 0x43b901u); return;
}
__attribute__((noinline)) void fn_0043b901(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[0] + 0x20au)));  /* 0043b901 MOVZX ECX,word ptr [EAX + 0x20a] */
    {   /* 0043b908 CMP ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x43b90au; recomp_jump(c, 0x43b935u); return; }  /* 0043b90a JBE 0x43b935 */
    c->eip = 0x43b90au; recomp_jump(c, 0x43b90cu); return;
}
__attribute__((noinline)) void fn_0043b90c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x204u));  /* 0043b90c MOV EDX,dword ptr [EAX + 0x204] */
    c->r[0] = rd32((c->r[2] + c->r[6] * 4u));  /* 0043b912 MOV EAX,dword ptr [EDX + ESI*0x4] */
    {   /* 0043b915 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x43b917u; recomp_jump(c, 0x43b935u); return; }  /* 0043b917 JE 0x43b935 */
    c->eip = 0x43b917u; recomp_jump(c, 0x43b919u); return;
}
__attribute__((noinline)) void fn_0043b919(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[0] + 0x20au)));  /* 0043b919 MOVZX EDX,word ptr [EAX + 0x20a] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0043b920 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0043b924 CMP EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x43b926u; recomp_jump(c, 0x43b935u); return; }  /* 0043b926 JBE 0x43b935 */
    c->eip = 0x43b926u; recomp_jump(c, 0x43b928u); return;
}
__attribute__((noinline)) void fn_0043b928(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x204u));  /* 0043b928 MOV EAX,dword ptr [EAX + 0x204] */
    c->r[0] = rd32((c->r[0] + c->r[1] * 4u));  /* 0043b92e MOV EAX,dword ptr [EAX + ECX*0x4] */
    {   /* 0043b931 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0043b932 RET 0x8 */
}
__attribute__((noinline)) void fn_0043b935(X86 *RECOMP_CTX c) {
    {   /* 0043b935 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0043b937 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0043b938 RET 0x8 */
}
__attribute__((noinline)) void fn_0043b940(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f3c8u);  /* 0043b940 MOV EAX,dword ptr [0xb4f3c8] */
    {   /* 0043b945 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x8u));  /* 0043b946 MOV EDI,dword ptr [ESP + 0x8] */
    {   /* 0043b94a CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x43b94cu; recomp_jump(c, 0x43b984u); return; }  /* 0043b94c JE 0x43b984 */
    c->eip = 0x43b94cu; recomp_jump(c, 0x43b94eu); return;
}
__attribute__((noinline)) void fn_0043b94e(X86 *RECOMP_CTX c) {
    {   /* 0043b94e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x43b950u; recomp_jump(c, 0x43b970u); return; }  /* 0043b950 JE 0x43b970 */
    c->eip = 0x43b950u; recomp_jump(c, 0x43b952u); return;
}
__attribute__((noinline)) void fn_0043b952(X86 *RECOMP_CTX c) {
    {   /* 0043b952 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0043b953 MOV ESI,EAX */
    {   /* 0043b955 ADD EAX,0x4 */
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
    {   /* 0043b958 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0043b959 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x43b95fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x43b959u; recomp_jump(c, 0x43b95fu); return;
}
__attribute__((noinline)) void fn_0043b95f(X86 *RECOMP_CTX c) {
    {   /* 0043b95f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x43b961u; recomp_jump(c, 0x43b96fu); return; }  /* 0043b961 JNE 0x43b96f */
    c->eip = 0x43b961u; recomp_jump(c, 0x43b963u); return;
}
__attribute__((noinline)) void fn_0043b963(X86 *RECOMP_CTX c) {
    {   /* 0043b963 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x43b965u; recomp_jump(c, 0x43b96fu); return; }  /* 0043b965 JE 0x43b96f */
    c->eip = 0x43b965u; recomp_jump(c, 0x43b967u); return;
}
__attribute__((noinline)) void fn_0043b967(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0043b967 MOV EAX,dword ptr [ESI] */
    {   /* 0043b969 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0043b96b MOV ECX,ESI */
    {   /* 0043b96d CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x43b96fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x43b96du; recomp_jump(c, 0x43b96fu); return;
}
__attribute__((noinline)) void fn_0043b96f(X86 *RECOMP_CTX c) {
    {   /* 0043b96f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x43b96fu; recomp_jump(c, 0x43b970u); return;
}
__attribute__((noinline)) void fn_0043b970(X86 *RECOMP_CTX c) {
    {   /* 0043b970 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb4f3c8u, (uint32_t)(c->r[7]));  /* 0043b972 MOV dword ptr [0xb4f3c8],EDI */
    if (c->eflags_zf) { c->eip = 0x43b978u; recomp_jump(c, 0x43b984u); return; }  /* 0043b978 JE 0x43b984 */
    c->eip = 0x43b978u; recomp_jump(c, 0x43b97au); return;
}
__attribute__((noinline)) void fn_0043b97a(X86 *RECOMP_CTX c) {
    {   /* 0043b97a ADD EDI,0x4 */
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
    {   /* 0043b97d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0043b97e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x43b984u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x43b97eu; recomp_jump(c, 0x43b984u); return;
}
__attribute__((noinline)) void fn_0043b984(X86 *RECOMP_CTX c) {
    {   /* 0043b984 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0043b985 RET */
}
__attribute__((noinline)) void fn_0043b990(X86 *RECOMP_CTX c) {
    {   /* 0043b990 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0043b991 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0043b992 MOV EBX,ECX */
    c->r[6] = rd32((c->r[3] + 0x14u));  /* 0043b994 MOV ESI,dword ptr [EBX + 0x14] */
    {   /* 0043b997 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0043b998 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0043b99c CMP ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x43b99eu; recomp_jump(c, 0x43b9cfu); return; }  /* 0043b99e JE 0x43b9cf */
    c->eip = 0x43b99eu; recomp_jump(c, 0x43b9a0u); return;
}
__attribute__((noinline)) void fn_0043b9a0(X86 *RECOMP_CTX c) {
    {   /* 0043b9a0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x43b9a2u; recomp_jump(c, 0x43b9beu); return; }  /* 0043b9a2 JE 0x43b9be */
    c->eip = 0x43b9a2u; recomp_jump(c, 0x43b9a4u); return;
}
__attribute__((noinline)) void fn_0043b9a4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0043b9a4 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0043b9a7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0043b9a8 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x43b9aeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x43b9a8u; recomp_jump(c, 0x43b9aeu); return;
}
__attribute__((noinline)) void fn_0043b9ae(X86 *RECOMP_CTX c) {
    {   /* 0043b9ae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x43b9b0u; recomp_jump(c, 0x43b9beu); return; }  /* 0043b9b0 JNE 0x43b9be */
    c->eip = 0x43b9b0u; recomp_jump(c, 0x43b9b2u); return;
}
__attribute__((noinline)) void fn_0043b9b2(X86 *RECOMP_CTX c) {
    {   /* 0043b9b2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x43b9b4u; recomp_jump(c, 0x43b9beu); return; }  /* 0043b9b4 JE 0x43b9be */
    c->eip = 0x43b9b4u; recomp_jump(c, 0x43b9b6u); return;
}
__attribute__((noinline)) void fn_0043b9b6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0043b9b6 MOV EDX,dword ptr [ESI] */
    {   /* 0043b9b8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0043b9ba MOV ECX,ESI */
    {   /* 0043b9bc CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x43b9beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x43b9bcu; recomp_jump(c, 0x43b9beu); return;
}
__attribute__((noinline)) void fn_0043b9be(X86 *RECOMP_CTX c) {
    {   /* 0043b9be TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x14u), (uint32_t)(c->r[7]));  /* 0043b9c0 MOV dword ptr [EBX + 0x14],EDI */
    if (c->eflags_zf) { c->eip = 0x43b9c3u; recomp_jump(c, 0x43b9cfu); return; }  /* 0043b9c3 JE 0x43b9cf */
    c->eip = 0x43b9c3u; recomp_jump(c, 0x43b9c5u); return;
}
__attribute__((noinline)) void fn_0043b9c5(X86 *RECOMP_CTX c) {
    {   /* 0043b9c5 ADD EDI,0x4 */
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
    {   /* 0043b9c8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0043b9c9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x43b9cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x43b9c9u; recomp_jump(c, 0x43b9cfu); return;
}
__attribute__((noinline)) void fn_0043b9cf(X86 *RECOMP_CTX c) {
    {   /* 0043b9cf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0043b9d0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0043b9d1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0043b9d2 RET 0x4 */
}
__attribute__((noinline)) void fn_0043b9e0(X86 *RECOMP_CTX c) {
    {   /* 0043b9e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0043b9e1 MOV ESI,ECX */
    {   /* 0043b9e3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x54u));  /* 0043b9e4 MOV EDI,dword ptr [ESI + 0x54] */
    {   /* 0043b9e7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x43b9e9u; recomp_jump(c, 0x43b9fbu); return; }  /* 0043b9e9 JE 0x43b9fb */
    c->eip = 0x43b9e9u; recomp_jump(c, 0x43b9ebu); return;
}
__attribute__((noinline)) void fn_0043b9eb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0043b9eb MOV ECX,EDI */
    {   /* 0043b9ed CALL 0x495d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x43b9f2u);
        recomp_call(c, 0x495d60u);
    }
    c->eip = 0x43b9edu; recomp_jump(c, 0x43b9f2u); return;
}
__attribute__((noinline)) void fn_0043b9f2(X86 *RECOMP_CTX c) {
    {   /* 0043b9f2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0043b9f3 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x43b9f8u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x43b9f3u; recomp_jump(c, 0x43b9f8u); return;
}
__attribute__((noinline)) void fn_0043b9f8(X86 *RECOMP_CTX c) {
    {   /* 0043b9f8 ADD ESP,0x4 */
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
    c->eip = 0x43b9f8u; recomp_jump(c, 0x43b9fbu); return;
}
__attribute__((noinline)) void fn_0043b9fb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 0043b9fb MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 0043b9fe TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x43ba00u; recomp_jump(c, 0x43ba12u); return; }  /* 0043ba00 JE 0x43ba12 */
    c->eip = 0x43ba00u; recomp_jump(c, 0x43ba02u); return;
}
__attribute__((noinline)) void fn_0043ba02(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0043ba02 MOV ECX,EDI */
    {   /* 0043ba04 CALL 0x495ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x43ba09u);
        recomp_call(c, 0x495ef0u);
    }
    c->eip = 0x43ba04u; recomp_jump(c, 0x43ba09u); return;
}
bool unit_0043b7bc(X86* c, uint32_t va) {
    switch (va) {
    case 0x43b7bc: fn_0043b7bc(c); return true;
    case 0x43b7c6: fn_0043b7c6(c); return true;
    case 0x43b7ca: fn_0043b7ca(c); return true;
    case 0x43b7d2: fn_0043b7d2(c); return true;
    case 0x43b7e7: fn_0043b7e7(c); return true;
    case 0x43b7ef: fn_0043b7ef(c); return true;
    case 0x43b800: fn_0043b800(c); return true;
    case 0x43b80a: fn_0043b80a(c); return true;
    case 0x43b813: fn_0043b813(c); return true;
    case 0x43b81f: fn_0043b81f(c); return true;
    case 0x43b829: fn_0043b829(c); return true;
    case 0x43b82d: fn_0043b82d(c); return true;
    case 0x43b835: fn_0043b835(c); return true;
    case 0x43b850: fn_0043b850(c); return true;
    case 0x43b891: fn_0043b891(c); return true;
    case 0x43b8ac: fn_0043b8ac(c); return true;
    case 0x43b8c0: fn_0043b8c0(c); return true;
    case 0x43b8c5: fn_0043b8c5(c); return true;
    case 0x43b8c9: fn_0043b8c9(c); return true;
    case 0x43b8d8: fn_0043b8d8(c); return true;
    case 0x43b8e4: fn_0043b8e4(c); return true;
    case 0x43b8f0: fn_0043b8f0(c); return true;
    case 0x43b8fd: fn_0043b8fd(c); return true;
    case 0x43b901: fn_0043b901(c); return true;
    case 0x43b90c: fn_0043b90c(c); return true;
    case 0x43b919: fn_0043b919(c); return true;
    case 0x43b928: fn_0043b928(c); return true;
    case 0x43b935: fn_0043b935(c); return true;
    case 0x43b940: fn_0043b940(c); return true;
    case 0x43b94e: fn_0043b94e(c); return true;
    case 0x43b952: fn_0043b952(c); return true;
    case 0x43b95f: fn_0043b95f(c); return true;
    case 0x43b963: fn_0043b963(c); return true;
    case 0x43b967: fn_0043b967(c); return true;
    case 0x43b96f: fn_0043b96f(c); return true;
    case 0x43b970: fn_0043b970(c); return true;
    case 0x43b97a: fn_0043b97a(c); return true;
    case 0x43b984: fn_0043b984(c); return true;
    case 0x43b990: fn_0043b990(c); return true;
    case 0x43b9a0: fn_0043b9a0(c); return true;
    case 0x43b9a4: fn_0043b9a4(c); return true;
    case 0x43b9ae: fn_0043b9ae(c); return true;
    case 0x43b9b2: fn_0043b9b2(c); return true;
    case 0x43b9b6: fn_0043b9b6(c); return true;
    case 0x43b9be: fn_0043b9be(c); return true;
    case 0x43b9c5: fn_0043b9c5(c); return true;
    case 0x43b9cf: fn_0043b9cf(c); return true;
    case 0x43b9e0: fn_0043b9e0(c); return true;
    case 0x43b9eb: fn_0043b9eb(c); return true;
    case 0x43b9f2: fn_0043b9f2(c); return true;
    case 0x43b9f8: fn_0043b9f8(c); return true;
    case 0x43b9fb: fn_0043b9fb(c); return true;
    case 0x43ba02: fn_0043ba02(c); return true;
    default: return false;
    }
}
