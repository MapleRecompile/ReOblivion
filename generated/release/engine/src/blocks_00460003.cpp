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
__attribute__((noinline)) void fn_00860003(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 00860003 MOV EAX,dword ptr [ESI + 0x2c] */
    {   /* 00860006 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x860008u; recomp_jump(c, 0x86009fu); return; }  /* 00860008 JNE 0x86009f */
    c->eip = 0x860008u; recomp_jump(c, 0x86000eu); return;
}
__attribute__((noinline)) void fn_0086000e(X86 *RECOMP_CTX c) {
    {   /* 0086000e PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860010 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x860015u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x860010u; recomp_jump(c, 0x860015u); return;
}
__attribute__((noinline)) void fn_00860015(X86 *RECOMP_CTX c) {
    {   /* 00860015 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00860018 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0086001c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 0086001e MOV dword ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x860026u; recomp_jump(c, 0x860037u); return; }  /* 00860026 JE 0x860037 */
    c->eip = 0x860026u; recomp_jump(c, 0x860028u); return;
}
__attribute__((noinline)) void fn_00860028(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 00860028 MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 0086002b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0086002c MOV ECX,EAX */
    {   /* 0086002e CALL 0x8b7b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x860033u);
        recomp_call(c, 0x8b7b30u);
    }
    c->eip = 0x86002eu; recomp_jump(c, 0x860033u); return;
}
__attribute__((noinline)) void fn_00860033(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00860033 MOV EBX,EAX */
    c->eip = 0x860035u; recomp_jump(c, 0x860039u); return;  /* 00860035 JMP 0x860039 */
}
__attribute__((noinline)) void fn_00860037(X86 *RECOMP_CTX c) {
    {   /* 00860037 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x860037u; recomp_jump(c, 0x860039u); return;
}
__attribute__((noinline)) void fn_00860039(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x2cu));  /* 00860039 MOV EDI,dword ptr [ESI + 0x2c] */
    {   /* 0086003c CMP EDI,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0086003e MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x860046u; recomp_jump(c, 0x860077u); return; }  /* 00860046 JE 0x860077 */
    c->eip = 0x860046u; recomp_jump(c, 0x860048u); return;
}
__attribute__((noinline)) void fn_00860048(X86 *RECOMP_CTX c) {
    {   /* 00860048 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86004au; recomp_jump(c, 0x860066u); return; }  /* 0086004a JE 0x860066 */
    c->eip = 0x86004au; recomp_jump(c, 0x86004cu); return;
}
__attribute__((noinline)) void fn_0086004c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0086004c LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0086004f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860050 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x860056u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860050u; recomp_jump(c, 0x860056u); return;
}
__attribute__((noinline)) void fn_00860056(X86 *RECOMP_CTX c) {
    {   /* 00860056 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x860058u; recomp_jump(c, 0x860066u); return; }  /* 00860058 JNE 0x860066 */
    c->eip = 0x860058u; recomp_jump(c, 0x86005au); return;
}
__attribute__((noinline)) void fn_0086005a(X86 *RECOMP_CTX c) {
    {   /* 0086005a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86005cu; recomp_jump(c, 0x860066u); return; }  /* 0086005c JE 0x860066 */
    c->eip = 0x86005cu; recomp_jump(c, 0x86005eu); return;
}
__attribute__((noinline)) void fn_0086005e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0086005e MOV EAX,dword ptr [EDI] */
    {   /* 00860060 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00860062 MOV ECX,EDI */
    {   /* 00860064 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x860066u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860064u; recomp_jump(c, 0x860066u); return;
}
__attribute__((noinline)) void fn_00860066(X86 *RECOMP_CTX c) {
    {   /* 00860066 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[3]));  /* 00860068 MOV dword ptr [ESI + 0x2c],EBX */
    if (c->eflags_zf) { c->eip = 0x86006bu; recomp_jump(c, 0x860077u); return; }  /* 0086006b JE 0x860077 */
    c->eip = 0x86006bu; recomp_jump(c, 0x86006du); return;
}
__attribute__((noinline)) void fn_0086006d(X86 *RECOMP_CTX c) {
    {   /* 0086006d ADD EBX,0x4 */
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
    {   /* 00860070 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860071 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x860077u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860071u; recomp_jump(c, 0x860077u); return;
}
__attribute__((noinline)) void fn_00860077(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 00860077 MOV ECX,dword ptr [ESI + 0x2c] */
    c->r[2] = rd32(c->r[1]);  /* 0086007a MOV EDX,dword ptr [ECX] */
    {   /* 0086007c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086007e PUSH 0xb4f590 */
        uint32_t v_ = 0xb4f590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860083 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860085 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860087 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086008c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086008e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860090 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860092 PUSH 0x10000004 */
        uint32_t v_ = 0x10000004u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860097 PUSH 0xa589ec */
        uint32_t v_ = 0xa589ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086009c CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x86009fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86009cu; recomp_jump(c, 0x86009fu); return;
}
__attribute__((noinline)) void fn_0086009f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0086009f MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 008600a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008600a4 MOV ECX,ESI */
    {   /* 008600a6 CALL 0x6df8a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8600abu);
        recomp_call(c, 0x6df8a0u);
    }
    c->eip = 0x8600a6u; recomp_jump(c, 0x8600abu); return;
}
__attribute__((noinline)) void fn_008600ab(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008600ab MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 008600af POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008600b0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008600b1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008600b2 MOV dword ptr FS:[0x0],ECX */
    {   /* 008600b9 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008600bc RET 0x4 */
}
__attribute__((noinline)) void fn_008600c0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 008600c0 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[1] + 0x18u));  /* 008600c4 MOV ECX,dword ptr [ECX + 0x18] */
    c->r[2] = rd32((c->r[2] + 0x28u));  /* 008600c7 MOV EDX,dword ptr [EDX + 0x28] */
    c->r[0] = rd32(c->r[1]);  /* 008600ca MOV EAX,dword ptr [ECX] */
    {   /* 008600cc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008600cd CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x8600d0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8600cdu; recomp_jump(c, 0x8600d0u); return;
}
__attribute__((noinline)) void fn_008600d0(X86 *RECOMP_CTX c) {
    {   /* 008600d0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 008600d2 RET 0x1c */
}
__attribute__((noinline)) void fn_008600e0(X86 *RECOMP_CTX c) {
    {   /* 008600e0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 008600e1 MOV EBP,ESP */
    {   /* 008600e3 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008600e6 SUB ESP,0x2bc */
        uint32_t a_ = c->r[4], b_ = 0x2bcu;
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
    c->r[0] = rd32(0xad3404u);  /* 008600ec MOV EAX,dword ptr [0xad3404] */
    {   /* 008600f1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008600f2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008600f3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 008600f4 MOV EBX,ECX */
    {   /* 008600f6 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2c4u), (uint32_t)(c->r[0]));  /* 008600f8 MOV dword ptr [ESP + 0x2c4],EAX */
    {   /* 008600ff XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0x11u;  /* 00860101 MOV ECX,0x11 */
    c->r[7] = (c->r[4] + 0x68u);  /* 00860106 LEA EDI,dword ptr [ESP + 0x68] */
    wr32((c->r[4] + 0x60u), (uint32_t)(0xa58a38u));  /* 0086010a MOV dword ptr [ESP + 0x60],0xa58a38 */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[2]));  /* 00860112 MOV dword ptr [ESP + 0x64],EDX */
    rep_stosd(c);  /* 00860116 STOSD.REP */
    c->r[1] = 0x11u;  /* 00860118 MOV ECX,0x11 */
    c->r[7] = (c->r[4] + 0x18u);  /* 0086011d LEA EDI,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xa58a18u));  /* 00860121 MOV dword ptr [ESP + 0x10],0xa58a18 */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 00860129 MOV dword ptr [ESP + 0x14],EDX */
    rep_stosd(c);  /* 0086012d STOSD.REP */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f365u)) & 0xffu);  /* 0086012f MOV AL,byte ptr [0xb4f365] */
    {   /* 00860134 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = 0xa55de0u;  /* 00860136 MOV ESI,0xa55de0 */
    wr32((c->r[4] + 0xcu), (uint32_t)(0xa55dc8u));  /* 0086013b MOV dword ptr [ESP + 0xc],0xa55dc8 */
    if (c->eflags_zf) { c->eip = 0x860143u; recomp_jump(c, 0x860152u); return; }  /* 00860143 JE 0x860152 */
    c->eip = 0x860143u; recomp_jump(c, 0x860145u); return;
}
__attribute__((noinline)) void fn_00860145(X86 *RECOMP_CTX c) {
    c->r[6] = 0xa55dd8u;  /* 00860145 MOV ESI,0xa55dd8 */
    wr32((c->r[4] + 0xcu), (uint32_t)(0xa55dc0u));  /* 0086014a MOV dword ptr [ESP + 0xc],0xa55dc0 */
    c->eip = 0x86014au; recomp_jump(c, 0x860152u); return;
}
__attribute__((noinline)) void fn_00860152(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x60u));  /* 00860152 MOV EAX,dword ptr [ESP + 0x60] */
    {   /* 00860156 CMP EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x860158u; recomp_jump(c, 0x8601e2u); return; }  /* 00860158 JE 0x8601e2 */
    c->eip = 0x860158u; recomp_jump(c, 0x86015eu); return;
}
__attribute__((noinline)) void fn_0086015e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1b8u);  /* 0086015e LEA ECX,dword ptr [ESP + 0x1b8] */
    {   /* 00860165 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860166 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860167 CALL 0x8b0560 */
        c->r[4] -= 4; wr32(c->r[4], 0x86016cu);
        recomp_call(c, 0x8b0560u);
    }
    c->eip = 0x860167u; recomp_jump(c, 0x86016cu); return;
}
__attribute__((noinline)) void fn_0086016c(X86 *RECOMP_CTX c) {
    {   /* 0086016c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xbcu);  /* 0086016e LEA EDX,dword ptr [ESP + 0xbc] */
    {   /* 00860175 PUSH 0xa58a08 */
        uint32_t v_ = 0xa58a08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086017a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086017b CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x860180u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x86017bu; recomp_jump(c, 0x860180u); return;
}
__attribute__((noinline)) void fn_00860180(X86 *RECOMP_CTX c) {
    {   /* 00860180 ADD ESP,0x14 */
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
    {   /* 00860183 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860185 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xb8u);  /* 00860187 LEA EAX,dword ptr [ESP + 0xb8] */
    {   /* 0086018e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086018f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x74u);  /* 00860190 LEA ECX,dword ptr [ESP + 0x74] */
    {   /* 00860194 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1ccu);  /* 00860195 LEA EDX,dword ptr [ESP + 0x1cc] */
    {   /* 0086019c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0086019d MOV ECX,EBX */
    {   /* 0086019f CALL 0x8b09f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8601a4u);
        recomp_call(c, 0x8b09f0u);
    }
    c->eip = 0x86019fu; recomp_jump(c, 0x8601a4u); return;
}
__attribute__((noinline)) void fn_008601a4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x98u));  /* 008601a4 MOV ESI,dword ptr [EBX + 0x98] */
    c->r[7] = c->r[0];  /* 008601aa MOV EDI,EAX */
    {   /* 008601ac CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x8601aeu; recomp_jump(c, 0x8601e2u); return; }  /* 008601ae JE 0x8601e2 */
    c->eip = 0x8601aeu; recomp_jump(c, 0x8601b0u); return;
}
__attribute__((noinline)) void fn_008601b0(X86 *RECOMP_CTX c) {
    {   /* 008601b0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8601b2u; recomp_jump(c, 0x8601ceu); return; }  /* 008601b2 JE 0x8601ce */
    c->eip = 0x8601b2u; recomp_jump(c, 0x8601b4u); return;
}
__attribute__((noinline)) void fn_008601b4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 008601b4 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 008601b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008601b8 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8601beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8601b8u; recomp_jump(c, 0x8601beu); return;
}
__attribute__((noinline)) void fn_008601be(X86 *RECOMP_CTX c) {
    {   /* 008601be TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8601c0u; recomp_jump(c, 0x8601ceu); return; }  /* 008601c0 JNE 0x8601ce */
    c->eip = 0x8601c0u; recomp_jump(c, 0x8601c2u); return;
}
__attribute__((noinline)) void fn_008601c2(X86 *RECOMP_CTX c) {
    {   /* 008601c2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8601c4u; recomp_jump(c, 0x8601ceu); return; }  /* 008601c4 JE 0x8601ce */
    c->eip = 0x8601c4u; recomp_jump(c, 0x8601c6u); return;
}
__attribute__((noinline)) void fn_008601c6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008601c6 MOV EDX,dword ptr [ESI] */
    {   /* 008601c8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008601ca MOV ECX,ESI */
    {   /* 008601cc CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8601ceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8601ccu; recomp_jump(c, 0x8601ceu); return;
}
__attribute__((noinline)) void fn_008601ce(X86 *RECOMP_CTX c) {
    {   /* 008601ce TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x98u), (uint32_t)(c->r[7]));  /* 008601d0 MOV dword ptr [EBX + 0x98],EDI */
    if (c->eflags_zf) { c->eip = 0x8601d6u; recomp_jump(c, 0x8601e2u); return; }  /* 008601d6 JE 0x8601e2 */
    c->eip = 0x8601d6u; recomp_jump(c, 0x8601d8u); return;
}
__attribute__((noinline)) void fn_008601d8(X86 *RECOMP_CTX c) {
    {   /* 008601d8 ADD EDI,0x4 */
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
    {   /* 008601db PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008601dc CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8601e2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8601dcu; recomp_jump(c, 0x8601e2u); return;
}
__attribute__((noinline)) void fn_008601e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008601e2 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 008601e6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8601e8u; recomp_jump(c, 0x860276u); return; }  /* 008601e8 JE 0x860276 */
    c->eip = 0x8601e8u; recomp_jump(c, 0x8601eeu); return;
}
__attribute__((noinline)) void fn_008601ee(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1b8u);  /* 008601ee LEA ECX,dword ptr [ESP + 0x1b8] */
    {   /* 008601f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008601f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008601f7 CALL 0x8b0560 */
        c->r[4] -= 4; wr32(c->r[4], 0x8601fcu);
        recomp_call(c, 0x8b0560u);
    }
    c->eip = 0x8601f7u; recomp_jump(c, 0x8601fcu); return;
}
__attribute__((noinline)) void fn_008601fc(X86 *RECOMP_CTX c) {
    {   /* 008601fc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xbcu);  /* 008601fe LEA EDX,dword ptr [ESP + 0xbc] */
    {   /* 00860205 PUSH 0xa589f8 */
        uint32_t v_ = 0xa589f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086020a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086020b CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x860210u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x86020bu; recomp_jump(c, 0x860210u); return;
}
__attribute__((noinline)) void fn_00860210(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00860210 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 00860214 ADD ESP,0x14 */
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
    {   /* 00860217 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860219 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xb8u);  /* 0086021b LEA EAX,dword ptr [ESP + 0xb8] */
    {   /* 00860222 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860223 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 00860224 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 00860228 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1ccu);  /* 00860229 LEA EAX,dword ptr [ESP + 0x1cc] */
    {   /* 00860230 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00860231 MOV ECX,EBX */
    {   /* 00860233 CALL 0x8b1180 */
        c->r[4] -= 4; wr32(c->r[4], 0x860238u);
        recomp_call(c, 0x8b1180u);
    }
    c->eip = 0x860233u; recomp_jump(c, 0x860238u); return;
}
__attribute__((noinline)) void fn_00860238(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x9cu));  /* 00860238 MOV ESI,dword ptr [EBX + 0x9c] */
    c->r[7] = c->r[0];  /* 0086023e MOV EDI,EAX */
    {   /* 00860240 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x860242u; recomp_jump(c, 0x860276u); return; }  /* 00860242 JE 0x860276 */
    c->eip = 0x860242u; recomp_jump(c, 0x860244u); return;
}
__attribute__((noinline)) void fn_00860244(X86 *RECOMP_CTX c) {
    {   /* 00860244 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x860246u; recomp_jump(c, 0x860262u); return; }  /* 00860246 JE 0x860262 */
    c->eip = 0x860246u; recomp_jump(c, 0x860248u); return;
}
__attribute__((noinline)) void fn_00860248(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 00860248 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0086024b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086024c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x860252u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86024cu; recomp_jump(c, 0x860252u); return;
}
__attribute__((noinline)) void fn_00860252(X86 *RECOMP_CTX c) {
    {   /* 00860252 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x860254u; recomp_jump(c, 0x860262u); return; }  /* 00860254 JNE 0x860262 */
    c->eip = 0x860254u; recomp_jump(c, 0x860256u); return;
}
__attribute__((noinline)) void fn_00860256(X86 *RECOMP_CTX c) {
    {   /* 00860256 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x860258u; recomp_jump(c, 0x860262u); return; }  /* 00860258 JE 0x860262 */
    c->eip = 0x860258u; recomp_jump(c, 0x86025au); return;
}
__attribute__((noinline)) void fn_0086025a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0086025a MOV EDX,dword ptr [ESI] */
    {   /* 0086025c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0086025e MOV ECX,ESI */
    {   /* 00860260 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x860262u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860260u; recomp_jump(c, 0x860262u); return;
}
__attribute__((noinline)) void fn_00860262(X86 *RECOMP_CTX c) {
    {   /* 00860262 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x9cu), (uint32_t)(c->r[7]));  /* 00860264 MOV dword ptr [EBX + 0x9c],EDI */
    if (c->eflags_zf) { c->eip = 0x86026au; recomp_jump(c, 0x860276u); return; }  /* 0086026a JE 0x860276 */
    c->eip = 0x86026au; recomp_jump(c, 0x86026cu); return;
}
__attribute__((noinline)) void fn_0086026c(X86 *RECOMP_CTX c) {
    {   /* 0086026c ADD EDI,0x4 */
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
    {   /* 0086026f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860270 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x860276u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860270u; recomp_jump(c, 0x860276u); return;
}
__attribute__((noinline)) void fn_00860276(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2c4u));  /* 00860276 MOV ECX,dword ptr [ESP + 0x2c4] */
    {   /* 0086027d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x860282u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x86027du; recomp_jump(c, 0x860282u); return;
}
__attribute__((noinline)) void fn_00860282(X86 *RECOMP_CTX c) {
    {   /* 00860282 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00860283 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00860284 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 00860285 MOV ESP,EBP */
    {   /* 00860287 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00860288 RET */
}
__attribute__((noinline)) void fn_00860290(X86 *RECOMP_CTX c) {
    {   /* 00860290 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860292 PUSH 0x98e370 */
        uint32_t v_ = 0x98e370u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00860297 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0086029d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0086029e MOV dword ptr FS:[0x0],ESP */
    {   /* 008602a5 SUB ESP,0x8 */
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
    {   /* 008602a8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008602a9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008602aa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008602ab XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008602ad PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 008602ae MOV EDI,ECX */
    {   /* 008602b0 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 008602b2 MOV dword ptr [ESP + 0x10],ESI */
    c->r[0] = (c->r[4] + 0x14u);  /* 008602b6 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 008602ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 008602bb MOV dword ptr [ESP + 0x24],EBX */
    {   /* 008602bf CALL 0x6c4f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8602c4u);
        recomp_call(c, 0x6c4f50u);
    }
    c->eip = 0x8602bfu; recomp_jump(c, 0x8602c4u); return;
}
__attribute__((noinline)) void fn_008602c4(X86 *RECOMP_CTX c) {
    {   /* 008602c4 ADD ESP,0x4 */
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
    c->r[5] = c->r[0];  /* 008602c7 MOV EBP,EAX */
    c->r[1] = rd32((c->r[7] + 0x94u));  /* 008602c9 MOV ECX,dword ptr [EDI + 0x94] */
    {   /* 008602cf CMP ECX,dword ptr [EBP] */
        uint32_t a_ = c->r[1], b_ = rd32(c->r[5]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)(0x1u));  /* 008602d2 MOV byte ptr [ESP + 0x20],0x1 */
    if (c->eflags_zf) { c->eip = 0x8602d7u; recomp_jump(c, 0x8602f7u); return; }  /* 008602d7 JE 0x8602f7 */
    c->eip = 0x8602d7u; recomp_jump(c, 0x8602d9u); return;
}
__attribute__((noinline)) void fn_008602d9(X86 *RECOMP_CTX c) {
    {   /* 008602d9 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8602dbu; recomp_jump(c, 0x8602e7u); return; }  /* 008602db JE 0x8602e7 */
    c->eip = 0x8602dbu; recomp_jump(c, 0x8602ddu); return;
}
__attribute__((noinline)) void fn_008602dd(X86 *RECOMP_CTX c) {
    {   /* 008602dd DEC dword ptr [ECX + 0x60] */
        uint32_t ad_ = (c->r[1] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x8602e0u; recomp_jump(c, 0x8602e7u); return; }  /* 008602e0 JNE 0x8602e7 */
    c->eip = 0x8602e0u; recomp_jump(c, 0x8602e2u); return;
}
__attribute__((noinline)) void fn_008602e2(X86 *RECOMP_CTX c) {
    {   /* 008602e2 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x8602e7u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x8602e2u; recomp_jump(c, 0x8602e7u); return;
}
__attribute__((noinline)) void fn_008602e7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 008602e7 MOV EAX,dword ptr [EBP] */
    {   /* 008602ea CMP EAX,EBX */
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
    wr32((c->r[7] + 0x94u), (uint32_t)(c->r[0]));  /* 008602ec MOV dword ptr [EDI + 0x94],EAX */
    if (c->eflags_zf) { c->eip = 0x8602f2u; recomp_jump(c, 0x8602f7u); return; }  /* 008602f2 JE 0x8602f7 */
    c->eip = 0x8602f2u; recomp_jump(c, 0x8602f4u); return;
}
__attribute__((noinline)) void fn_008602f4(X86 *RECOMP_CTX c) {
    {   /* 008602f4 INC dword ptr [EAX + 0x60] */
        uint32_t ad_ = (c->r[0] + 0x60u);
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
    c->eip = 0x8602f4u; recomp_jump(c, 0x8602f7u); return;
}
__attribute__((noinline)) void fn_008602f7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 008602f7 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 008602fb CMP EAX,EBX */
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
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[3]));  /* 008602fd MOV byte ptr [ESP + 0x20],BL */
    if (c->eflags_zf) { c->eip = 0x860301u; recomp_jump(c, 0x860319u); return; }  /* 00860301 JE 0x860319 */
    c->eip = 0x860301u; recomp_jump(c, 0x860303u); return;
}
__attribute__((noinline)) void fn_00860303(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[0] + 0x60u));  /* 00860303 MOV EBP,dword ptr [EAX + 0x60] */
    c->r[1] = c->r[0];  /* 00860306 MOV ECX,EAX */
    {   /* 00860308 ADD EAX,0x60 */
        uint32_t a_ = c->r[0], b_ = 0x60u;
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
    {   /* 0086030b DEC EBP */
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
    c->r[2] = c->r[5];  /* 0086030c MOV EDX,EBP */
    {   /* 0086030e CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 00860310 MOV dword ptr [EAX],EBP */
    if (!c->eflags_zf) { c->eip = 0x860312u; recomp_jump(c, 0x860319u); return; }  /* 00860312 JNE 0x860319 */
    c->eip = 0x860312u; recomp_jump(c, 0x860314u); return;
}
__attribute__((noinline)) void fn_00860314(X86 *RECOMP_CTX c) {
    {   /* 00860314 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x860319u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x860314u; recomp_jump(c, 0x860319u); return;
}
__attribute__((noinline)) void fn_00860319(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 00860319 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0086031d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086031e CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x860323u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x86031eu; recomp_jump(c, 0x860323u); return;
}
__attribute__((noinline)) void fn_00860323(X86 *RECOMP_CTX c) {
    {   /* 00860323 ADD ESP,0x4 */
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
    c->r[0] = rd32(c->r[0]);  /* 00860326 MOV EAX,dword ptr [EAX] */
    {   /* 00860328 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x86032au; recomp_jump(c, 0x860339u); return; }  /* 0086032a JE 0x860339 */
    c->eip = 0x86032au; recomp_jump(c, 0x86032cu); return;
}
__attribute__((noinline)) void fn_0086032c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0086032c MOV ESI,EAX */
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 0086032e MOV EAX,dword ptr [ESI + 0x5c] */
    {   /* 00860331 INC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 00860332 MOV dword ptr [ESP + 0x10],ESI */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[0]));  /* 00860336 MOV dword ptr [ESI + 0x5c],EAX */
    c->eip = 0x860336u; recomp_jump(c, 0x860339u); return;
}
__attribute__((noinline)) void fn_00860339(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00860339 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0086033d CMP EAX,EBX */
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
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[3]));  /* 0086033f MOV byte ptr [ESP + 0x20],BL */
    if (c->eflags_zf) { c->eip = 0x860343u; recomp_jump(c, 0x86035bu); return; }  /* 00860343 JE 0x86035b */
    c->eip = 0x860343u; recomp_jump(c, 0x860345u); return;
}
__attribute__((noinline)) void fn_00860345(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[0] + 0x5cu));  /* 00860345 MOV EBP,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 00860348 MOV ECX,EAX */
    {   /* 0086034a ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 0086034d DEC EBP */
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
    c->r[2] = c->r[5];  /* 0086034e MOV EDX,EBP */
    {   /* 00860350 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 00860352 MOV dword ptr [EAX],EBP */
    if (!c->eflags_zf) { c->eip = 0x860354u; recomp_jump(c, 0x86035bu); return; }  /* 00860354 JNE 0x86035b */
    c->eip = 0x860354u; recomp_jump(c, 0x860356u); return;
}
__attribute__((noinline)) void fn_00860356(X86 *RECOMP_CTX c) {
    {   /* 00860356 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x86035bu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x860356u; recomp_jump(c, 0x86035bu); return;
}
__attribute__((noinline)) void fn_0086035b(X86 *RECOMP_CTX c) {
    {   /* 0086035b PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086035d PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086035f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860360 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860361 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x860366u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x860361u; recomp_jump(c, 0x860366u); return;
}
__attribute__((noinline)) void fn_00860366(X86 *RECOMP_CTX c) {
    {   /* 00860366 ADD ESP,0x10 */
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
    {   /* 00860369 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0086036b MOV ECX,ESI */
    {   /* 0086036d CALL 0x6d63d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x860372u);
        recomp_call(c, 0x6d63d0u);
    }
    c->eip = 0x86036du; recomp_jump(c, 0x860372u); return;
}
__attribute__((noinline)) void fn_00860372(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x94u));  /* 00860372 MOV ECX,dword ptr [EDI + 0x94] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 00860378 MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 0086037b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086037c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086037d CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x860382u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x86037du; recomp_jump(c, 0x860382u); return;
}
__attribute__((noinline)) void fn_00860382(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 00860382 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 00860386 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860387 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x86038cu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x860387u; recomp_jump(c, 0x86038cu); return;
}
__attribute__((noinline)) void fn_0086038c(X86 *RECOMP_CTX c) {
    {   /* 0086038c ADD ESP,0x4 */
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
    c->r[5] = c->r[0];  /* 0086038f MOV EBP,EAX */
    {   /* 00860391 CMP ESI,dword ptr [EBP] */
        uint32_t a_ = c->r[6], b_ = rd32(c->r[5]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)(0x3u));  /* 00860394 MOV byte ptr [ESP + 0x20],0x3 */
    if (c->eflags_zf) { c->eip = 0x860399u; recomp_jump(c, 0x8603b9u); return; }  /* 00860399 JE 0x8603b9 */
    c->eip = 0x860399u; recomp_jump(c, 0x86039bu); return;
}
__attribute__((noinline)) void fn_0086039b(X86 *RECOMP_CTX c) {
    {   /* 0086039b CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x86039du; recomp_jump(c, 0x8603abu); return; }  /* 0086039d JE 0x8603ab */
    c->eip = 0x86039du; recomp_jump(c, 0x86039fu); return;
}
__attribute__((noinline)) void fn_0086039f(X86 *RECOMP_CTX c) {
    {   /* 0086039f DEC dword ptr [ESI + 0x5c] */
        uint32_t ad_ = (c->r[6] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8603a2u; recomp_jump(c, 0x8603abu); return; }  /* 008603a2 JNE 0x8603ab */
    c->eip = 0x8603a2u; recomp_jump(c, 0x8603a4u); return;
}
__attribute__((noinline)) void fn_008603a4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008603a4 MOV ECX,ESI */
    {   /* 008603a6 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8603abu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8603a6u; recomp_jump(c, 0x8603abu); return;
}
__attribute__((noinline)) void fn_008603ab(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[5]);  /* 008603ab MOV ESI,dword ptr [EBP] */
    {   /* 008603ae CMP ESI,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 008603b0 MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x8603b4u; recomp_jump(c, 0x8603b9u); return; }  /* 008603b4 JE 0x8603b9 */
    c->eip = 0x8603b4u; recomp_jump(c, 0x8603b6u); return;
}
__attribute__((noinline)) void fn_008603b6(X86 *RECOMP_CTX c) {
    {   /* 008603b6 INC dword ptr [ESI + 0x5c] */
        uint32_t ad_ = (c->r[6] + 0x5cu);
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
    c->eip = 0x8603b6u; recomp_jump(c, 0x8603b9u); return;
}
__attribute__((noinline)) void fn_008603b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 008603b9 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 008603bd CMP EAX,EBX */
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
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[3]));  /* 008603bf MOV byte ptr [ESP + 0x20],BL */
    if (c->eflags_zf) { c->eip = 0x8603c3u; recomp_jump(c, 0x8603dbu); return; }  /* 008603c3 JE 0x8603db */
    c->eip = 0x8603c3u; recomp_jump(c, 0x8603c5u); return;
}
__attribute__((noinline)) void fn_008603c5(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[0] + 0x5cu));  /* 008603c5 MOV EBP,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008603c8 MOV ECX,EAX */
    {   /* 008603ca ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008603cd DEC EBP */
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
    c->r[2] = c->r[5];  /* 008603ce MOV EDX,EBP */
    {   /* 008603d0 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 008603d2 MOV dword ptr [EAX],EBP */
    if (!c->eflags_zf) { c->eip = 0x8603d4u; recomp_jump(c, 0x8603dbu); return; }  /* 008603d4 JNE 0x8603db */
    c->eip = 0x8603d4u; recomp_jump(c, 0x8603d6u); return;
}
__attribute__((noinline)) void fn_008603d6(X86 *RECOMP_CTX c) {
    {   /* 008603d6 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8603dbu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8603d6u; recomp_jump(c, 0x8603dbu); return;
}
__attribute__((noinline)) void fn_008603db(X86 *RECOMP_CTX c) {
    {   /* 008603db PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008603dd PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008603df PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008603e1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008603e2 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8603e7u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8603e2u; recomp_jump(c, 0x8603e7u); return;
}
__attribute__((noinline)) void fn_008603e7(X86 *RECOMP_CTX c) {
    {   /* 008603e7 ADD ESP,0x10 */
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
    {   /* 008603ea PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008603eb MOV ECX,ESI */
    {   /* 008603ed CALL 0x6d63d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8603f2u);
        recomp_call(c, 0x6d63d0u);
    }
    c->eip = 0x8603edu; recomp_jump(c, 0x8603f2u); return;
}
__attribute__((noinline)) void fn_008603f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x94u));  /* 008603f2 MOV ECX,dword ptr [EDI + 0x94] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 008603f8 MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 008603fb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008603fc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008603fd CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x860402u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8603fdu; recomp_jump(c, 0x860402u); return;
}
__attribute__((noinline)) void fn_00860402(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x94u));  /* 00860402 MOV EBP,dword ptr [EDI + 0x94] */
    {   /* 00860408 CMP dword ptr [EBP + 0x30],EBX */
        uint32_t ad_ = (c->r[5] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x86040bu; recomp_jump(c, 0x860415u); return; }  /* 0086040b JNE 0x860415 */
    c->eip = 0x86040bu; recomp_jump(c, 0x86040du); return;
}
__attribute__((noinline)) void fn_0086040d(X86 *RECOMP_CTX c) {
    {   /* 0086040d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x860412u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x86040du; recomp_jump(c, 0x860412u); return;
}
__attribute__((noinline)) void fn_00860412(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 00860412 MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x860412u; recomp_jump(c, 0x860415u); return;
}
__attribute__((noinline)) void fn_00860415(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x30u));  /* 00860415 MOV ECX,dword ptr [EBP + 0x30] */
    {   /* 00860418 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860419 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086041a PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086041c CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x860421u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x86041cu; recomp_jump(c, 0x860421u); return;
}
__attribute__((noinline)) void fn_00860421(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x94u));  /* 00860421 MOV EBP,dword ptr [EDI + 0x94] */
    {   /* 00860427 CMP dword ptr [EBP + 0x30],EBX */
        uint32_t ad_ = (c->r[5] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x86042au; recomp_jump(c, 0x860434u); return; }  /* 0086042a JNE 0x860434 */
    c->eip = 0x86042au; recomp_jump(c, 0x86042cu); return;
}
__attribute__((noinline)) void fn_0086042c(X86 *RECOMP_CTX c) {
    {   /* 0086042c CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x860431u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x86042cu; recomp_jump(c, 0x860431u); return;
}
__attribute__((noinline)) void fn_00860431(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 00860431 MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x860431u; recomp_jump(c, 0x860434u); return;
}
__attribute__((noinline)) void fn_00860434(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x30u));  /* 00860434 MOV ECX,dword ptr [EBP + 0x30] */
    {   /* 00860437 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860438 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860439 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086043b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x860440u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x86043bu; recomp_jump(c, 0x860440u); return;
}
__attribute__((noinline)) void fn_00860440(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x94u));  /* 00860440 MOV EBP,dword ptr [EDI + 0x94] */
    {   /* 00860446 CMP dword ptr [EBP + 0x30],EBX */
        uint32_t ad_ = (c->r[5] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x860449u; recomp_jump(c, 0x860453u); return; }  /* 00860449 JNE 0x860453 */
    c->eip = 0x860449u; recomp_jump(c, 0x86044bu); return;
}
__attribute__((noinline)) void fn_0086044b(X86 *RECOMP_CTX c) {
    {   /* 0086044b CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x860450u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x86044bu; recomp_jump(c, 0x860450u); return;
}
__attribute__((noinline)) void fn_00860450(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 00860450 MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x860450u; recomp_jump(c, 0x860453u); return;
}
__attribute__((noinline)) void fn_00860453(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x30u));  /* 00860453 MOV ECX,dword ptr [EBP + 0x30] */
    {   /* 00860456 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860457 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860458 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086045a CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x86045fu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x86045au; recomp_jump(c, 0x86045fu); return;
}
__attribute__((noinline)) void fn_0086045f(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x94u));  /* 0086045f MOV EBP,dword ptr [EDI + 0x94] */
    {   /* 00860465 CMP dword ptr [EBP + 0x30],EBX */
        uint32_t ad_ = (c->r[5] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x860468u; recomp_jump(c, 0x860472u); return; }  /* 00860468 JNE 0x860472 */
    c->eip = 0x860468u; recomp_jump(c, 0x86046au); return;
}
__attribute__((noinline)) void fn_0086046a(X86 *RECOMP_CTX c) {
    {   /* 0086046a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x86046fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x86046au; recomp_jump(c, 0x86046fu); return;
}
__attribute__((noinline)) void fn_0086046f(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 0086046f MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x86046fu; recomp_jump(c, 0x860472u); return;
}
__attribute__((noinline)) void fn_00860472(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x30u));  /* 00860472 MOV ECX,dword ptr [EBP + 0x30] */
    {   /* 00860475 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860476 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860477 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860479 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x86047eu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x860479u; recomp_jump(c, 0x86047eu); return;
}
__attribute__((noinline)) void fn_0086047e(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x94u));  /* 0086047e MOV EBP,dword ptr [EDI + 0x94] */
    {   /* 00860484 CMP dword ptr [EBP + 0x30],EBX */
        uint32_t ad_ = (c->r[5] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x860487u; recomp_jump(c, 0x860491u); return; }  /* 00860487 JNE 0x860491 */
    c->eip = 0x860487u; recomp_jump(c, 0x860489u); return;
}
__attribute__((noinline)) void fn_00860489(X86 *RECOMP_CTX c) {
    {   /* 00860489 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x86048eu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x860489u; recomp_jump(c, 0x86048eu); return;
}
__attribute__((noinline)) void fn_0086048e(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 0086048e MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x86048eu; recomp_jump(c, 0x860491u); return;
}
__attribute__((noinline)) void fn_00860491(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x30u));  /* 00860491 MOV ECX,dword ptr [EBP + 0x30] */
    {   /* 00860494 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860495 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860497 PUSH 0xa8 */
        uint32_t v_ = 0xa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086049c CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8604a1u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x86049cu; recomp_jump(c, 0x8604a1u); return;
}
__attribute__((noinline)) void fn_008604a1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008604a1 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 008604a3 MOV ECX,EDI */
    {   /* 008604a5 CALL dword ptr [EAX + 0xb8] */
        uint32_t t_ = rd32((c->r[0] + 0xb8u));
        c->r[4] -= 4; wr32(c->r[4], 0x8604abu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8604a5u; recomp_jump(c, 0x8604abu); return;
}
__attribute__((noinline)) void fn_008604ab(X86 *RECOMP_CTX c) {
    {   /* 008604ab CMP ESI,EBX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 008604ad MOV dword ptr [ESP + 0x20],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x8604b5u; recomp_jump(c, 0x8604c3u); return; }  /* 008604b5 JE 0x8604c3 */
    c->eip = 0x8604b5u; recomp_jump(c, 0x8604b7u); return;
}
__attribute__((noinline)) void fn_008604b7(X86 *RECOMP_CTX c) {
    {   /* 008604b7 DEC dword ptr [ESI + 0x5c] */
        uint32_t ad_ = (c->r[6] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x8604bau; recomp_jump(c, 0x8604c3u); return; }  /* 008604ba JNE 0x8604c3 */
    c->eip = 0x8604bau; recomp_jump(c, 0x8604bcu); return;
}
__attribute__((noinline)) void fn_008604bc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008604bc MOV ECX,ESI */
    {   /* 008604be CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8604c3u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8604beu; recomp_jump(c, 0x8604c3u); return;
}
__attribute__((noinline)) void fn_008604c3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008604c3 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008604c7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008604c8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008604c9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 008604ca MOV AL,0x1 */
    {   /* 008604cc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008604cd MOV dword ptr FS:[0x0],ECX */
    {   /* 008604d4 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008604d7 RET */
}
__attribute__((noinline)) void fn_008604e0(X86 *RECOMP_CTX c) {
    {   /* 008604e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008604e1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008604e2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 008604e3 MOV EBX,ECX */
    c->r[6] = rd32((c->r[3] + 0x94u));  /* 008604e5 MOV ESI,dword ptr [EBX + 0x94] */
    c->r[5] = rd32((c->r[3] + 0x98u));  /* 008604eb MOV EBP,dword ptr [EBX + 0x98] */
    {   /* 008604f1 ADD ESI,0x58 */
        uint32_t a_ = c->r[6], b_ = 0x58u;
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
    {   /* 008604f4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[6]);  /* 008604f5 MOV EDI,dword ptr [ESI] */
    {   /* 008604f7 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x8604f9u; recomp_jump(c, 0x860529u); return; }  /* 008604f9 JE 0x860529 */
    c->eip = 0x8604f9u; recomp_jump(c, 0x8604fbu); return;
}
__attribute__((noinline)) void fn_008604fb(X86 *RECOMP_CTX c) {
    {   /* 008604fb TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8604fdu; recomp_jump(c, 0x860519u); return; }  /* 008604fd JE 0x860519 */
    c->eip = 0x8604fdu; recomp_jump(c, 0x8604ffu); return;
}
__attribute__((noinline)) void fn_008604ff(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008604ff LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00860502 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860503 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x860509u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860503u; recomp_jump(c, 0x860509u); return;
}
__attribute__((noinline)) void fn_00860509(X86 *RECOMP_CTX c) {
    {   /* 00860509 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x86050bu; recomp_jump(c, 0x860519u); return; }  /* 0086050b JNE 0x860519 */
    c->eip = 0x86050bu; recomp_jump(c, 0x86050du); return;
}
__attribute__((noinline)) void fn_0086050d(X86 *RECOMP_CTX c) {
    {   /* 0086050d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86050fu; recomp_jump(c, 0x860519u); return; }  /* 0086050f JE 0x860519 */
    c->eip = 0x86050fu; recomp_jump(c, 0x860511u); return;
}
__attribute__((noinline)) void fn_00860511(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00860511 MOV EDX,dword ptr [EDI] */
    {   /* 00860513 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00860515 MOV ECX,EDI */
    {   /* 00860517 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x860519u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860517u; recomp_jump(c, 0x860519u); return;
}
__attribute__((noinline)) void fn_00860519(X86 *RECOMP_CTX c) {
    {   /* 00860519 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[5]));  /* 0086051b MOV dword ptr [ESI],EBP */
    if (c->eflags_zf) { c->eip = 0x86051du; recomp_jump(c, 0x860529u); return; }  /* 0086051d JE 0x860529 */
    c->eip = 0x86051du; recomp_jump(c, 0x86051fu); return;
}
__attribute__((noinline)) void fn_0086051f(X86 *RECOMP_CTX c) {
    {   /* 0086051f ADD EBP,0x4 */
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
    {   /* 00860522 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860523 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x860529u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860523u; recomp_jump(c, 0x860529u); return;
}
__attribute__((noinline)) void fn_00860529(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x9cu));  /* 00860529 MOV EDI,dword ptr [EBX + 0x9c] */
    c->r[3] = rd32((c->r[3] + 0x94u));  /* 0086052f MOV EBX,dword ptr [EBX + 0x94] */
    c->r[6] = rd32((c->r[3] + 0x44u));  /* 00860535 MOV ESI,dword ptr [EBX + 0x44] */
    {   /* 00860538 ADD EBX,0x44 */
        uint32_t a_ = c->r[3], b_ = 0x44u;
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
    {   /* 0086053b CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x86053du; recomp_jump(c, 0x86056du); return; }  /* 0086053d JE 0x86056d */
    c->eip = 0x86053du; recomp_jump(c, 0x86053fu); return;
}
__attribute__((noinline)) void fn_0086053f(X86 *RECOMP_CTX c) {
    {   /* 0086053f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x860541u; recomp_jump(c, 0x86055du); return; }  /* 00860541 JE 0x86055d */
    c->eip = 0x860541u; recomp_jump(c, 0x860543u); return;
}
__attribute__((noinline)) void fn_00860543(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00860543 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00860546 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860547 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x86054du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860547u; recomp_jump(c, 0x86054du); return;
}
__attribute__((noinline)) void fn_0086054d(X86 *RECOMP_CTX c) {
    {   /* 0086054d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x86054fu; recomp_jump(c, 0x86055du); return; }  /* 0086054f JNE 0x86055d */
    c->eip = 0x86054fu; recomp_jump(c, 0x860551u); return;
}
__attribute__((noinline)) void fn_00860551(X86 *RECOMP_CTX c) {
    {   /* 00860551 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x860553u; recomp_jump(c, 0x86055du); return; }  /* 00860553 JE 0x86055d */
    c->eip = 0x860553u; recomp_jump(c, 0x860555u); return;
}
__attribute__((noinline)) void fn_00860555(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00860555 MOV EDX,dword ptr [ESI] */
    {   /* 00860557 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00860559 MOV ECX,ESI */
    {   /* 0086055b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x86055du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86055bu; recomp_jump(c, 0x86055du); return;
}
__attribute__((noinline)) void fn_0086055d(X86 *RECOMP_CTX c) {
    {   /* 0086055d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[3], (uint32_t)(c->r[7]));  /* 0086055f MOV dword ptr [EBX],EDI */
    if (c->eflags_zf) { c->eip = 0x860561u; recomp_jump(c, 0x86056du); return; }  /* 00860561 JE 0x86056d */
    c->eip = 0x860561u; recomp_jump(c, 0x860563u); return;
}
__attribute__((noinline)) void fn_00860563(X86 *RECOMP_CTX c) {
    {   /* 00860563 ADD EDI,0x4 */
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
    {   /* 00860566 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860567 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x86056du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860567u; recomp_jump(c, 0x86056du); return;
}
__attribute__((noinline)) void fn_0086056d(X86 *RECOMP_CTX c) {
    {   /* 0086056d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0086056e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0086056f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00860570 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00860571 RET */
}
__attribute__((noinline)) void fn_00860580(X86 *RECOMP_CTX c) {
    {   /* 00860580 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860582 PUSH 0x98e388 */
        uint32_t v_ = 0x98e388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00860587 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0086058d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0086058e MOV dword ptr FS:[0x0],ESP */
    {   /* 00860595 SUB ESP,0x20 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f19cu)) & 0xffu);  /* 00860598 MOV AL,byte ptr [0xb4f19c] */
    {   /* 0086059d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0086059f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008605a0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x3cu));  /* 008605a1 MOV EBP,dword ptr [ESP + 0x3c] */
    {   /* 008605a5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 008605a6 MOV EBX,ECX */
    {   /* 008605a8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 008605a9 MOV dword ptr [ESP + 0x14],EBX */
    if (c->eflags_zf) { c->eip = 0x8605adu; recomp_jump(c, 0x8605c4u); return; }  /* 008605ad JE 0x8605c4 */
    c->eip = 0x8605adu; recomp_jump(c, 0x8605afu); return;
}
__attribute__((noinline)) void fn_008605af(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x44u), (uint32_t)(0x3f800000u));  /* 008605af MOV dword ptr [ESP + 0x44],0x3f800000 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 008605b7 MOV dword ptr [ESP + 0x10],0x3f800000 */
    c->eip = 0x8605bfu; recomp_jump(c, 0x860713u); return;  /* 008605bf JMP 0x860713 */
}
__attribute__((noinline)) void fn_008605c4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x48u));  /* 008605c4 MOV EDI,dword ptr [ESP + 0x48] */
    c->r[0] = rd32(c->r[7]);  /* 008605c8 MOV EAX,dword ptr [EDI] */
    {   /* 008605ca TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8605ccu; recomp_jump(c, 0x860669u); return; }  /* 008605cc JE 0x860669 */
    c->eip = 0x8605ccu; recomp_jump(c, 0x8605d2u); return;
}
__attribute__((noinline)) void fn_008605d2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 008605d2 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 008605d5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8605d7u; recomp_jump(c, 0x8605e2u); return; }  /* 008605d7 JE 0x8605e2 */
    c->eip = 0x8605d7u; recomp_jump(c, 0x8605d9u); return;
}
__attribute__((noinline)) void fn_008605d9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 008605d9 MOV EAX,dword ptr [ECX] */
    {   /* 008605db CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x8605deu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8605dbu; recomp_jump(c, 0x8605deu); return;
}
__attribute__((noinline)) void fn_008605de(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 008605de MOV ESI,EAX */
    c->eip = 0x8605e0u; recomp_jump(c, 0x8605e4u); return;  /* 008605e0 JMP 0x8605e4 */
}
__attribute__((noinline)) void fn_008605e2(X86 *RECOMP_CTX c) {
    {   /* 008605e2 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8605e2u; recomp_jump(c, 0x8605e4u); return;
}
__attribute__((noinline)) void fn_008605e4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 008605e4 MOV EAX,dword ptr [EBP] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 008605e7 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 008605ea TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8605ecu; recomp_jump(c, 0x8605f5u); return; }  /* 008605ec JE 0x8605f5 */
    c->eip = 0x8605ecu; recomp_jump(c, 0x8605eeu); return;
}
__attribute__((noinline)) void fn_008605ee(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 008605ee MOV EDX,dword ptr [ECX] */
    {   /* 008605f0 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x8605f3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8605f0u; recomp_jump(c, 0x8605f3u); return;
}
__attribute__((noinline)) void fn_008605f3(X86 *RECOMP_CTX c) {
    c->eip = 0x8605f3u; recomp_jump(c, 0x8605f7u); return;  /* 008605f3 JMP 0x8605f7 */
}
__attribute__((noinline)) void fn_008605f5(X86 *RECOMP_CTX c) {
    {   /* 008605f5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8605f5u; recomp_jump(c, 0x8605f7u); return;
}
__attribute__((noinline)) void fn_008605f7(X86 *RECOMP_CTX c) {
    {   /* 008605f7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[6]));  /* 008605f9 MOV dword ptr [ESP + 0x44],ESI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x44u)));  /* 008605fd FILD dword ptr [ESP + 0x44] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x860601u; recomp_jump(c, 0x860609u); return; }  /* 00860601 JGE 0x860609 */
    c->eip = 0x860601u; recomp_jump(c, 0x860603u); return;
}
__attribute__((noinline)) void fn_00860603(X86 *RECOMP_CTX c) {
    {   /* 00860603 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x860603u; recomp_jump(c, 0x860609u); return;
}
__attribute__((noinline)) void fn_00860609(X86 *RECOMP_CTX c) {
    {   /* 00860609 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 0086060b MOV dword ptr [ESP + 0x44],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x44u)));  /* 0086060f FILD dword ptr [ESP + 0x44] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x860613u; recomp_jump(c, 0x86061bu); return; }  /* 00860613 JGE 0x86061b */
    c->eip = 0x860613u; recomp_jump(c, 0x860615u); return;
}
__attribute__((noinline)) void fn_00860615(X86 *RECOMP_CTX c) {
    {   /* 00860615 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x860615u; recomp_jump(c, 0x86061bu); return;
}
__attribute__((noinline)) void fn_0086061b(X86 *RECOMP_CTX c) {
    {   /* 0086061b FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[7]);  /* 0086061d MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0086061f MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 00860622 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00860624 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x860628u; recomp_jump(c, 0x860633u); return; }  /* 00860628 JE 0x860633 */
    c->eip = 0x860628u; recomp_jump(c, 0x86062au); return;
}
__attribute__((noinline)) void fn_0086062a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0086062a MOV EAX,dword ptr [ECX] */
    {   /* 0086062c CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x86062fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86062cu; recomp_jump(c, 0x86062fu); return;
}
__attribute__((noinline)) void fn_0086062f(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0086062f MOV ESI,EAX */
    c->eip = 0x860631u; recomp_jump(c, 0x860635u); return;  /* 00860631 JMP 0x860635 */
}
__attribute__((noinline)) void fn_00860633(X86 *RECOMP_CTX c) {
    {   /* 00860633 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x860633u; recomp_jump(c, 0x860635u); return;
}
__attribute__((noinline)) void fn_00860635(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 00860635 MOV EAX,dword ptr [EBP] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 00860638 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0086063b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86063du; recomp_jump(c, 0x860646u); return; }  /* 0086063d JE 0x860646 */
    c->eip = 0x86063du; recomp_jump(c, 0x86063fu); return;
}
__attribute__((noinline)) void fn_0086063f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0086063f MOV EDX,dword ptr [ECX] */
    {   /* 00860641 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x860644u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860641u; recomp_jump(c, 0x860644u); return;
}
__attribute__((noinline)) void fn_00860644(X86 *RECOMP_CTX c) {
    c->eip = 0x860644u; recomp_jump(c, 0x860648u); return;  /* 00860644 JMP 0x860648 */
}
__attribute__((noinline)) void fn_00860646(X86 *RECOMP_CTX c) {
    {   /* 00860646 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x860646u; recomp_jump(c, 0x860648u); return;
}
__attribute__((noinline)) void fn_00860648(X86 *RECOMP_CTX c) {
    {   /* 00860648 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0086064a MOV dword ptr [ESP + 0x18],ESI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0086064e FILD dword ptr [ESP + 0x18] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x860652u; recomp_jump(c, 0x86065au); return; }  /* 00860652 JGE 0x86065a */
    c->eip = 0x860652u; recomp_jump(c, 0x860654u); return;
}
__attribute__((noinline)) void fn_00860654(X86 *RECOMP_CTX c) {
    {   /* 00860654 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x860654u; recomp_jump(c, 0x86065au); return;
}
__attribute__((noinline)) void fn_0086065a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0086065a MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0086065e FILD dword ptr [ESP + 0x18] */
    {   /* 00860662 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x860664u; recomp_jump(c, 0x860705u); return;  /* 00860664 JMP 0x860705 */
}
__attribute__((noinline)) void fn_00860669(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 00860669 MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32(c->r[1]);  /* 0086066f MOV EAX,dword ptr [ECX] */
    {   /* 00860671 CALL dword ptr [EAX + 0x7c] */
        uint32_t t_ = rd32((c->r[0] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x860674u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860671u; recomp_jump(c, 0x860674u); return;
}
__attribute__((noinline)) void fn_00860674(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00860674 MOV ESI,EAX */
    c->r[0] = rd32(c->r[5]);  /* 00860676 MOV EAX,dword ptr [EBP] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 00860679 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0086067c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86067eu; recomp_jump(c, 0x860689u); return; }  /* 0086067e JE 0x860689 */
    c->eip = 0x86067eu; recomp_jump(c, 0x860680u); return;
}
__attribute__((noinline)) void fn_00860680(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00860680 MOV EDX,dword ptr [ECX] */
    {   /* 00860682 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x860685u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860682u; recomp_jump(c, 0x860685u); return;
}
__attribute__((noinline)) void fn_00860685(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00860685 MOV EDI,EAX */
    c->eip = 0x860687u; recomp_jump(c, 0x86068bu); return;  /* 00860687 JMP 0x86068b */
}
__attribute__((noinline)) void fn_00860689(X86 *RECOMP_CTX c) {
    {   /* 00860689 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x860689u; recomp_jump(c, 0x86068bu); return;
}
__attribute__((noinline)) void fn_0086068b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0086068b MOV EAX,dword ptr [ESI] */
    {   /* 0086068d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0086068f MOV ECX,ESI */
    {   /* 00860691 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x860694u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860691u; recomp_jump(c, 0x860694u); return;
}
__attribute__((noinline)) void fn_00860694(X86 *RECOMP_CTX c) {
    {   /* 00860694 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 00860696 MOV dword ptr [ESP + 0x44],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x44u)));  /* 0086069a FILD dword ptr [ESP + 0x44] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x86069eu; recomp_jump(c, 0x8606a6u); return; }  /* 0086069e JGE 0x8606a6 */
    c->eip = 0x86069eu; recomp_jump(c, 0x8606a0u); return;
}
__attribute__((noinline)) void fn_008606a0(X86 *RECOMP_CTX c) {
    {   /* 008606a0 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x8606a0u; recomp_jump(c, 0x8606a6u); return;
}
__attribute__((noinline)) void fn_008606a6(X86 *RECOMP_CTX c) {
    {   /* 008606a6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 008606a8 MOV dword ptr [ESP + 0x44],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x44u)));  /* 008606ac FILD dword ptr [ESP + 0x44] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x8606b0u; recomp_jump(c, 0x8606b8u); return; }  /* 008606b0 JGE 0x8606b8 */
    c->eip = 0x8606b0u; recomp_jump(c, 0x8606b2u); return;
}
__attribute__((noinline)) void fn_008606b2(X86 *RECOMP_CTX c) {
    {   /* 008606b2 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x8606b2u; recomp_jump(c, 0x8606b8u); return;
}
__attribute__((noinline)) void fn_008606b8(X86 *RECOMP_CTX c) {
    {   /* 008606b8 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    c->r[1] = rd32(0xae8000u);  /* 008606ba MOV ECX,dword ptr [0xae8000] */
    c->r[2] = rd32(c->r[1]);  /* 008606c0 MOV EDX,dword ptr [ECX] */
    {   /* 008606c2 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 008606c6 CALL dword ptr [EDX + 0x7c] */
        uint32_t t_ = rd32((c->r[2] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x8606c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8606c6u; recomp_jump(c, 0x8606c9u); return;
}
__attribute__((noinline)) void fn_008606c9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 008606c9 MOV ESI,EAX */
    c->r[0] = rd32(c->r[5]);  /* 008606cb MOV EAX,dword ptr [EBP] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 008606ce MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 008606d1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8606d3u; recomp_jump(c, 0x8606deu); return; }  /* 008606d3 JE 0x8606de */
    c->eip = 0x8606d3u; recomp_jump(c, 0x8606d5u); return;
}
__attribute__((noinline)) void fn_008606d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 008606d5 MOV EAX,dword ptr [ECX] */
    {   /* 008606d7 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x8606dau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8606d7u; recomp_jump(c, 0x8606dau); return;
}
__attribute__((noinline)) void fn_008606da(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 008606da MOV EDI,EAX */
    c->eip = 0x8606dcu; recomp_jump(c, 0x8606e0u); return;  /* 008606dc JMP 0x8606e0 */
}
__attribute__((noinline)) void fn_008606de(X86 *RECOMP_CTX c) {
    {   /* 008606de XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8606deu; recomp_jump(c, 0x8606e0u); return;
}
__attribute__((noinline)) void fn_008606e0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008606e0 MOV EDX,dword ptr [ESI] */
    {   /* 008606e2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008606e4 MOV ECX,ESI */
    {   /* 008606e6 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x8606e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8606e6u; recomp_jump(c, 0x8606e9u); return;
}
__attribute__((noinline)) void fn_008606e9(X86 *RECOMP_CTX c) {
    {   /* 008606e9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 008606eb MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 008606ef FILD dword ptr [ESP + 0x18] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x8606f3u; recomp_jump(c, 0x8606fbu); return; }  /* 008606f3 JGE 0x8606fb */
    c->eip = 0x8606f3u; recomp_jump(c, 0x8606f5u); return;
}
__attribute__((noinline)) void fn_008606f5(X86 *RECOMP_CTX c) {
    {   /* 008606f5 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x8606f5u; recomp_jump(c, 0x8606fbu); return;
}
__attribute__((noinline)) void fn_008606fb(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 008606fb MOV dword ptr [ESP + 0x18],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 008606ff FILD dword ptr [ESP + 0x18] */
    {   /* 00860703 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x860703u; recomp_jump(c, 0x860705u); return;
}
__attribute__((noinline)) void fn_00860705(X86 *RECOMP_CTX c) {
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x860705u; recomp_jump(c, 0x86070du); return; }  /* 00860705 JGE 0x86070d */
    c->eip = 0x860705u; recomp_jump(c, 0x860707u); return;
}
__attribute__((noinline)) void fn_00860707(X86 *RECOMP_CTX c) {
    {   /* 00860707 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x860707u; recomp_jump(c, 0x86070du); return;
}
__attribute__((noinline)) void fn_0086070d(X86 *RECOMP_CTX c) {
    {   /* 0086070d FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 0086070f FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x86070fu; recomp_jump(c, 0x860713u); return;
}
__attribute__((noinline)) void fn_00860713(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 00860713 MOV EAX,dword ptr [EBP] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00860716 MOV dword ptr [ESP + 0x20],0x0 */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3f800000u));  /* 0086071e MOV dword ptr [ESP + 0x24],0x3f800000 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3f800000u));  /* 00860726 MOV dword ptr [ESP + 0x28],0x3f800000 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 0086072e MOV dword ptr [ESP + 0x2c],0x0 */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 00860736 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 00860739 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86073bu; recomp_jump(c, 0x860744u); return; }  /* 0086073b JE 0x860744 */
    c->eip = 0x86073bu; recomp_jump(c, 0x86073du); return;
}
__attribute__((noinline)) void fn_0086073d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0086073d MOV EAX,dword ptr [ECX] */
    {   /* 0086073f CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x860742u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86073fu; recomp_jump(c, 0x860742u); return;
}
__attribute__((noinline)) void fn_00860742(X86 *RECOMP_CTX c) {
    c->eip = 0x860742u; recomp_jump(c, 0x860746u); return;  /* 00860742 JMP 0x860746 */
}
__attribute__((noinline)) void fn_00860744(X86 *RECOMP_CTX c) {
    {   /* 00860744 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x860744u; recomp_jump(c, 0x860746u); return;
}
__attribute__((noinline)) void fn_00860746(X86 *RECOMP_CTX c) {
    {   /* 00860746 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00860748 MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0086074c FILD dword ptr [ESP + 0x18] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x860750u; recomp_jump(c, 0x860758u); return; }  /* 00860750 JGE 0x860758 */
    c->eip = 0x860750u; recomp_jump(c, 0x860752u); return;
}
__attribute__((noinline)) void fn_00860752(X86 *RECOMP_CTX c) {
    {   /* 00860752 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x860752u; recomp_jump(c, 0x860758u); return;
}
__attribute__((noinline)) void fn_00860758(X86 *RECOMP_CTX c) {
    {   /* 00860758 FDIVR float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[0] = rd32(c->r[5]);  /* 0086075e MOV EAX,dword ptr [EBP] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 00860761 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 00860764 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00860766 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x86076au; recomp_jump(c, 0x860773u); return; }  /* 0086076a JE 0x860773 */
    c->eip = 0x86076au; recomp_jump(c, 0x86076cu); return;
}
__attribute__((noinline)) void fn_0086076c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0086076c MOV EDX,dword ptr [ECX] */
    {   /* 0086076e CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x860771u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86076eu; recomp_jump(c, 0x860771u); return;
}
__attribute__((noinline)) void fn_00860771(X86 *RECOMP_CTX c) {
    c->eip = 0x860771u; recomp_jump(c, 0x860775u); return;  /* 00860771 JMP 0x860775 */
}
__attribute__((noinline)) void fn_00860773(X86 *RECOMP_CTX c) {
    {   /* 00860773 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x860773u; recomp_jump(c, 0x860775u); return;
}
__attribute__((noinline)) void fn_00860775(X86 *RECOMP_CTX c) {
    {   /* 00860775 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00860777 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0086077b FILD dword ptr [ESP + 0x1c] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x86077fu; recomp_jump(c, 0x860787u); return; }  /* 0086077f JGE 0x860787 */
    c->eip = 0x86077fu; recomp_jump(c, 0x860781u); return;
}
__attribute__((noinline)) void fn_00860781(X86 *RECOMP_CTX c) {
    {   /* 00860781 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x860781u; recomp_jump(c, 0x860787u); return;
}
__attribute__((noinline)) void fn_00860787(X86 *RECOMP_CTX c) {
    {   /* 00860787 FDIVR float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 0086078d MOV EAX,dword ptr [ESP + 0x44] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00860791 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00860795 MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[3] + 0xa0u), (uint32_t)(c->r[0]));  /* 00860799 MOV dword ptr [EBX + 0xa0],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4cu))) & 0xffu);  /* 0086079f MOV AL,byte ptr [ESP + 0x4c] */
    {   /* 008607a3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0xa4u), (uint32_t)(c->r[1]));  /* 008607a5 MOV dword ptr [EBX + 0xa4],ECX */
    wr32((c->r[3] + 0xa8u), (uint32_t)(c->r[2]));  /* 008607ab MOV dword ptr [EBX + 0xa8],EDX */
    wr32((c->r[3] + 0x90u), (uint32_t)(0x0u));  /* 008607b1 MOV dword ptr [EBX + 0x90],0x0 */
    {   /* 008607bb FSTP float ptr [EBX + 0xac] */
        wrf32((c->r[3] + 0xacu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x8607c1u; recomp_jump(c, 0x8607d5u); return; }  /* 008607c1 JE 0x8607d5 */
    c->eip = 0x8607c1u; recomp_jump(c, 0x8607c3u); return;
}
__attribute__((noinline)) void fn_008607c3(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x24u), (uint32_t)(0x3f800000u));  /* 008607c3 MOV dword ptr [ESP + 0x24],0x3f800000 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3f800000u));  /* 008607cb MOV dword ptr [ESP + 0x28],0x3f800000 */
    c->eip = 0x8607d3u; recomp_jump(c, 0x8607e5u); return;  /* 008607d3 JMP 0x8607e5 */
}
__attribute__((noinline)) void fn_008607d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 008607d5 MOV EAX,dword ptr [ESP + 0x44] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 008607d9 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008607dd MOV dword ptr [ESP + 0x24],EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 008607e1 MOV dword ptr [ESP + 0x28],ECX */
    c->eip = 0x8607e1u; recomp_jump(c, 0x8607e5u); return;
}
__attribute__((noinline)) void fn_008607e5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 008607e5 MOV EDX,dword ptr [EBP] */
    {   /* 008607e8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008607e9 MOV ECX,EBX */
    {   /* 008607eb CALL 0x8bc620 */
        c->r[4] -= 4; wr32(c->r[4], 0x8607f0u);
        recomp_call(c, 0x8bc620u);
    }
    c->eip = 0x8607ebu; recomp_jump(c, 0x8607f0u); return;
}
__attribute__((noinline)) void fn_008607f0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f365u)) & 0xffu);  /* 008607f0 MOV AL,byte ptr [0xb4f365] */
    {   /* 008607f5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32(0x9eb07cu);  /* 008607f7 MOV EBP,dword ptr [0x9eb07c] */
    c->r[3] = 0x1u;  /* 008607fd MOV EBX,0x1 */
    if (!c->eflags_zf) { c->eip = 0x860802u; recomp_jump(c, 0x86085au); return; }  /* 00860802 JNE 0x86085a */
    c->eip = 0x860802u; recomp_jump(c, 0x860804u); return;
}
__attribute__((noinline)) void fn_00860804(X86 *RECOMP_CTX c) {
    {   /* 00860804 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860806 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x54u);  /* 00860807 LEA EAX,dword ptr [ESP + 0x54] */
    {   /* 0086080b PUSH 0xa58a58 */
        uint32_t v_ = 0xa58a58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860810 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860811 CALL 0x850840 */
        c->r[4] -= 4; wr32(c->r[4], 0x860816u);
        recomp_call(c, 0x850840u);
    }
    c->eip = 0x860811u; recomp_jump(c, 0x860816u); return;
}
__attribute__((noinline)) void fn_00860816(X86 *RECOMP_CTX c) {
    {   /* 00860816 ADD ESP,0x10 */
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
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 00860819 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0086081d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0xb4u);  /* 0086081e LEA ECX,dword ptr [EDI + 0xb4] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x0u));  /* 00860824 MOV dword ptr [ESP + 0x3c],0x0 */
    {   /* 0086082c CALL 0x6fd120 */
        c->r[4] -= 4; wr32(c->r[4], 0x860831u);
        recomp_call(c, 0x6fd120u);
    }
    c->eip = 0x86082cu; recomp_jump(c, 0x860831u); return;
}
__attribute__((noinline)) void fn_00860831(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 00860831 MOV EAX,dword ptr [ESP + 0x4c] */
    {   /* 00860835 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(0xffffffffu));  /* 00860837 MOV dword ptr [ESP + 0x38],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x86083fu; recomp_jump(c, 0x86085eu); return; }  /* 0086083f JE 0x86085e */
    c->eip = 0x86083fu; recomp_jump(c, 0x860841u); return;
}
__attribute__((noinline)) void fn_00860841(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00860841 MOV ESI,EAX */
    {   /* 00860843 ADD EAX,0x4 */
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
    {   /* 00860846 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860847 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x860849u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860847u; recomp_jump(c, 0x860849u); return;
}
__attribute__((noinline)) void fn_00860849(X86 *RECOMP_CTX c) {
    {   /* 00860849 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x86084bu; recomp_jump(c, 0x86085eu); return; }  /* 0086084b JNE 0x86085e */
    c->eip = 0x86084bu; recomp_jump(c, 0x86084du); return;
}
__attribute__((noinline)) void fn_0086084d(X86 *RECOMP_CTX c) {
    {   /* 0086084d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86084fu; recomp_jump(c, 0x86085eu); return; }  /* 0086084f JE 0x86085e */
    c->eip = 0x86084fu; recomp_jump(c, 0x860851u); return;
}
__attribute__((noinline)) void fn_00860851(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00860851 MOV EDX,dword ptr [ESI] */
    {   /* 00860853 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00860854 MOV ECX,ESI */
    {   /* 00860856 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x860858u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860856u; recomp_jump(c, 0x860858u); return;
}
__attribute__((noinline)) void fn_00860858(X86 *RECOMP_CTX c) {
    c->eip = 0x860858u; recomp_jump(c, 0x86085eu); return;  /* 00860858 JMP 0x86085e */
}
__attribute__((noinline)) void fn_0086085a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0086085a MOV EDI,dword ptr [ESP + 0x14] */
    c->eip = 0x86085au; recomp_jump(c, 0x86085eu); return;
}
__attribute__((noinline)) void fn_0086085e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0086085e MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32((c->r[1] + 0x200u));  /* 00860864 MOV EAX,dword ptr [ECX + 0x200] */
    {   /* 0086086a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x86086cu; recomp_jump(c, 0x8608a1u); return; }  /* 0086086c JNE 0x8608a1 */
    c->eip = 0x86086cu; recomp_jump(c, 0x86086eu); return;
}
__attribute__((noinline)) void fn_0086086e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x204u));  /* 0086086e MOV EAX,dword ptr [ECX + 0x204] */
    {   /* 00860874 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x860876u; recomp_jump(c, 0x8608a1u); return; }  /* 00860876 JNE 0x8608a1 */
    c->eip = 0x860876u; recomp_jump(c, 0x860878u); return;
}
__attribute__((noinline)) void fn_00860878(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 00860878 MOV EAX,dword ptr [ESP + 0x48] */
    c->r[1] = rd32(c->r[0]);  /* 0086087c MOV ECX,dword ptr [EAX] */
    {   /* 0086087e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x860880u; recomp_jump(c, 0x860890u); return; }  /* 00860880 JE 0x860890 */
    c->eip = 0x860880u; recomp_jump(c, 0x860882u); return;
}
__attribute__((noinline)) void fn_00860882(X86 *RECOMP_CTX c) {
    {   /* 00860882 CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x860887u);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x860882u; recomp_jump(c, 0x860887u); return;
}
__attribute__((noinline)) void fn_00860887(X86 *RECOMP_CTX c) {
    {   /* 00860887 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860888 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860889 CALL 0x87b200 */
        c->r[4] -= 4; wr32(c->r[4], 0x86088eu);
        recomp_call(c, 0x87b200u);
    }
    c->eip = 0x860889u; recomp_jump(c, 0x86088eu); return;
}
__attribute__((noinline)) void fn_0086088e(X86 *RECOMP_CTX c) {
    c->eip = 0x86088eu; recomp_jump(c, 0x860898u); return;  /* 0086088e JMP 0x860898 */
}
__attribute__((noinline)) void fn_00860890(X86 *RECOMP_CTX c) {
    {   /* 00860890 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860892 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860893 CALL 0x87b130 */
        c->r[4] -= 4; wr32(c->r[4], 0x860898u);
        recomp_call(c, 0x87b130u);
    }
    c->eip = 0x860893u; recomp_jump(c, 0x860898u); return;
}
__attribute__((noinline)) void fn_00860898(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 00860898 MOV ECX,dword ptr [0xae8000] */
    {   /* 0086089e ADD ESP,0x8 */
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
    c->eip = 0x86089eu; recomp_jump(c, 0x8608a1u); return;
}
__attribute__((noinline)) void fn_008608a1(X86 *RECOMP_CTX c) {
    {   /* 008608a1 CMP dword ptr [ECX + 0x200],EBX */
        uint32_t ad_ = (c->r[1] + 0x200u);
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
    if (c->eflags_zf) { c->eip = 0x8608a7u; recomp_jump(c, 0x8608b1u); return; }  /* 008608a7 JE 0x8608b1 */
    c->eip = 0x8608a7u; recomp_jump(c, 0x8608a9u); return;
}
__attribute__((noinline)) void fn_008608a9(X86 *RECOMP_CTX c) {
    {   /* 008608a9 CMP dword ptr [ECX + 0x204],EBX */
        uint32_t ad_ = (c->r[1] + 0x204u);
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
    if (!c->eflags_zf) { c->eip = 0x8608afu; recomp_jump(c, 0x8608ccu); return; }  /* 008608af JNE 0x8608cc */
    c->eip = 0x8608afu; recomp_jump(c, 0x8608b1u); return;
}
__attribute__((noinline)) void fn_008608b1(X86 *RECOMP_CTX c) {
    {   /* 008608b1 CMP byte ptr [ECX + 0x20c],BL */
        uint32_t ad_ = (c->r[1] + 0x20cu);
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
    if (!c->eflags_zf) { c->eip = 0x8608b7u; recomp_jump(c, 0x8608ccu); return; }  /* 008608b7 JNE 0x8608cc */
    c->eip = 0x8608b7u; recomp_jump(c, 0x8608b9u); return;
}
__attribute__((noinline)) void fn_008608b9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 008608b9 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[4] + 0x20u);  /* 008608bb LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 008608bf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008608c0 CALL dword ptr [EDX + 0x144] */
        uint32_t t_ = rd32((c->r[2] + 0x144u));
        c->r[4] -= 4; wr32(c->r[4], 0x8608c6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8608c0u; recomp_jump(c, 0x8608c6u); return;
}
__attribute__((noinline)) void fn_008608c6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 008608c6 MOV ECX,dword ptr [0xae8000] */
    c->eip = 0x8608c6u; recomp_jump(c, 0x8608ccu); return;
}
__attribute__((noinline)) void fn_008608cc(X86 *RECOMP_CTX c) {
    {   /* 008608cc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 008608cd MOV ECX,dword ptr [ESP + 0x44] */
    {   /* 008608d1 CALL 0x7004f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8608d6u);
        recomp_call(c, 0x7004f0u);
    }
    c->eip = 0x8608d1u; recomp_jump(c, 0x8608d6u); return;
}
__attribute__((noinline)) void fn_008608d6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0xb4u));  /* 008608d6 MOV ESI,dword ptr [EDI + 0xb4] */
    {   /* 008608dc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8608deu; recomp_jump(c, 0x8608ffu); return; }  /* 008608de JE 0x8608ff */
    c->eip = 0x8608deu; recomp_jump(c, 0x8608e0u); return;
}
__attribute__((noinline)) void fn_008608e0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 008608e0 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 008608e3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008608e4 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x8608e6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8608e4u; recomp_jump(c, 0x8608e6u); return;
}
__attribute__((noinline)) void fn_008608e6(X86 *RECOMP_CTX c) {
    {   /* 008608e6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8608e8u; recomp_jump(c, 0x8608f5u); return; }  /* 008608e8 JNE 0x8608f5 */
    c->eip = 0x8608e8u; recomp_jump(c, 0x8608eau); return;
}
__attribute__((noinline)) void fn_008608ea(X86 *RECOMP_CTX c) {
    {   /* 008608ea TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8608ecu; recomp_jump(c, 0x8608f5u); return; }  /* 008608ec JE 0x8608f5 */
    c->eip = 0x8608ecu; recomp_jump(c, 0x8608eeu); return;
}
__attribute__((noinline)) void fn_008608ee(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008608ee MOV EDX,dword ptr [ESI] */
    {   /* 008608f0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008608f1 MOV ECX,ESI */
    {   /* 008608f3 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8608f5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8608f3u; recomp_jump(c, 0x8608f5u); return;
}
__attribute__((noinline)) void fn_008608f5(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0xb4u), (uint32_t)(0x0u));  /* 008608f5 MOV dword ptr [EDI + 0xb4],0x0 */
    c->eip = 0x8608f5u; recomp_jump(c, 0x8608ffu); return;
}
__attribute__((noinline)) void fn_008608ff(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008608ff MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00860903 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00860904 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00860905 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00860906 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00860907 MOV dword ptr FS:[0x0],ECX */
    {   /* 0086090e ADD ESP,0x2c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00860911 RET 0x10 */
}
bool unit_00860003(X86* c, uint32_t va) {
    switch (va) {
    case 0x860003: fn_00860003(c); return true;
    case 0x86000e: fn_0086000e(c); return true;
    case 0x860015: fn_00860015(c); return true;
    case 0x860028: fn_00860028(c); return true;
    case 0x860033: fn_00860033(c); return true;
    case 0x860037: fn_00860037(c); return true;
    case 0x860039: fn_00860039(c); return true;
    case 0x860048: fn_00860048(c); return true;
    case 0x86004c: fn_0086004c(c); return true;
    case 0x860056: fn_00860056(c); return true;
    case 0x86005a: fn_0086005a(c); return true;
    case 0x86005e: fn_0086005e(c); return true;
    case 0x860066: fn_00860066(c); return true;
    case 0x86006d: fn_0086006d(c); return true;
    case 0x860077: fn_00860077(c); return true;
    case 0x86009f: fn_0086009f(c); return true;
    case 0x8600ab: fn_008600ab(c); return true;
    case 0x8600c0: fn_008600c0(c); return true;
    case 0x8600d0: fn_008600d0(c); return true;
    case 0x8600e0: fn_008600e0(c); return true;
    case 0x860145: fn_00860145(c); return true;
    case 0x860152: fn_00860152(c); return true;
    case 0x86015e: fn_0086015e(c); return true;
    case 0x86016c: fn_0086016c(c); return true;
    case 0x860180: fn_00860180(c); return true;
    case 0x8601a4: fn_008601a4(c); return true;
    case 0x8601b0: fn_008601b0(c); return true;
    case 0x8601b4: fn_008601b4(c); return true;
    case 0x8601be: fn_008601be(c); return true;
    case 0x8601c2: fn_008601c2(c); return true;
    case 0x8601c6: fn_008601c6(c); return true;
    case 0x8601ce: fn_008601ce(c); return true;
    case 0x8601d8: fn_008601d8(c); return true;
    case 0x8601e2: fn_008601e2(c); return true;
    case 0x8601ee: fn_008601ee(c); return true;
    case 0x8601fc: fn_008601fc(c); return true;
    case 0x860210: fn_00860210(c); return true;
    case 0x860238: fn_00860238(c); return true;
    case 0x860244: fn_00860244(c); return true;
    case 0x860248: fn_00860248(c); return true;
    case 0x860252: fn_00860252(c); return true;
    case 0x860256: fn_00860256(c); return true;
    case 0x86025a: fn_0086025a(c); return true;
    case 0x860262: fn_00860262(c); return true;
    case 0x86026c: fn_0086026c(c); return true;
    case 0x860276: fn_00860276(c); return true;
    case 0x860282: fn_00860282(c); return true;
    case 0x860290: fn_00860290(c); return true;
    case 0x8602c4: fn_008602c4(c); return true;
    case 0x8602d9: fn_008602d9(c); return true;
    case 0x8602dd: fn_008602dd(c); return true;
    case 0x8602e2: fn_008602e2(c); return true;
    case 0x8602e7: fn_008602e7(c); return true;
    case 0x8602f4: fn_008602f4(c); return true;
    case 0x8602f7: fn_008602f7(c); return true;
    case 0x860303: fn_00860303(c); return true;
    case 0x860314: fn_00860314(c); return true;
    case 0x860319: fn_00860319(c); return true;
    case 0x860323: fn_00860323(c); return true;
    case 0x86032c: fn_0086032c(c); return true;
    case 0x860339: fn_00860339(c); return true;
    case 0x860345: fn_00860345(c); return true;
    case 0x860356: fn_00860356(c); return true;
    case 0x86035b: fn_0086035b(c); return true;
    case 0x860366: fn_00860366(c); return true;
    case 0x860372: fn_00860372(c); return true;
    case 0x860382: fn_00860382(c); return true;
    case 0x86038c: fn_0086038c(c); return true;
    case 0x86039b: fn_0086039b(c); return true;
    case 0x86039f: fn_0086039f(c); return true;
    case 0x8603a4: fn_008603a4(c); return true;
    case 0x8603ab: fn_008603ab(c); return true;
    case 0x8603b6: fn_008603b6(c); return true;
    case 0x8603b9: fn_008603b9(c); return true;
    case 0x8603c5: fn_008603c5(c); return true;
    case 0x8603d6: fn_008603d6(c); return true;
    case 0x8603db: fn_008603db(c); return true;
    case 0x8603e7: fn_008603e7(c); return true;
    case 0x8603f2: fn_008603f2(c); return true;
    case 0x860402: fn_00860402(c); return true;
    case 0x86040d: fn_0086040d(c); return true;
    case 0x860412: fn_00860412(c); return true;
    case 0x860415: fn_00860415(c); return true;
    case 0x860421: fn_00860421(c); return true;
    case 0x86042c: fn_0086042c(c); return true;
    case 0x860431: fn_00860431(c); return true;
    case 0x860434: fn_00860434(c); return true;
    case 0x860440: fn_00860440(c); return true;
    case 0x86044b: fn_0086044b(c); return true;
    case 0x860450: fn_00860450(c); return true;
    case 0x860453: fn_00860453(c); return true;
    case 0x86045f: fn_0086045f(c); return true;
    case 0x86046a: fn_0086046a(c); return true;
    case 0x86046f: fn_0086046f(c); return true;
    case 0x860472: fn_00860472(c); return true;
    case 0x86047e: fn_0086047e(c); return true;
    case 0x860489: fn_00860489(c); return true;
    case 0x86048e: fn_0086048e(c); return true;
    case 0x860491: fn_00860491(c); return true;
    case 0x8604a1: fn_008604a1(c); return true;
    case 0x8604ab: fn_008604ab(c); return true;
    case 0x8604b7: fn_008604b7(c); return true;
    case 0x8604bc: fn_008604bc(c); return true;
    case 0x8604c3: fn_008604c3(c); return true;
    case 0x8604e0: fn_008604e0(c); return true;
    case 0x8604fb: fn_008604fb(c); return true;
    case 0x8604ff: fn_008604ff(c); return true;
    case 0x860509: fn_00860509(c); return true;
    case 0x86050d: fn_0086050d(c); return true;
    case 0x860511: fn_00860511(c); return true;
    case 0x860519: fn_00860519(c); return true;
    case 0x86051f: fn_0086051f(c); return true;
    case 0x860529: fn_00860529(c); return true;
    case 0x86053f: fn_0086053f(c); return true;
    case 0x860543: fn_00860543(c); return true;
    case 0x86054d: fn_0086054d(c); return true;
    case 0x860551: fn_00860551(c); return true;
    case 0x860555: fn_00860555(c); return true;
    case 0x86055d: fn_0086055d(c); return true;
    case 0x860563: fn_00860563(c); return true;
    case 0x86056d: fn_0086056d(c); return true;
    case 0x860580: fn_00860580(c); return true;
    case 0x8605af: fn_008605af(c); return true;
    case 0x8605c4: fn_008605c4(c); return true;
    case 0x8605d2: fn_008605d2(c); return true;
    case 0x8605d9: fn_008605d9(c); return true;
    case 0x8605de: fn_008605de(c); return true;
    case 0x8605e2: fn_008605e2(c); return true;
    case 0x8605e4: fn_008605e4(c); return true;
    case 0x8605ee: fn_008605ee(c); return true;
    case 0x8605f3: fn_008605f3(c); return true;
    case 0x8605f5: fn_008605f5(c); return true;
    case 0x8605f7: fn_008605f7(c); return true;
    case 0x860603: fn_00860603(c); return true;
    case 0x860609: fn_00860609(c); return true;
    case 0x860615: fn_00860615(c); return true;
    case 0x86061b: fn_0086061b(c); return true;
    case 0x86062a: fn_0086062a(c); return true;
    case 0x86062f: fn_0086062f(c); return true;
    case 0x860633: fn_00860633(c); return true;
    case 0x860635: fn_00860635(c); return true;
    case 0x86063f: fn_0086063f(c); return true;
    case 0x860644: fn_00860644(c); return true;
    case 0x860646: fn_00860646(c); return true;
    case 0x860648: fn_00860648(c); return true;
    case 0x860654: fn_00860654(c); return true;
    case 0x86065a: fn_0086065a(c); return true;
    case 0x860669: fn_00860669(c); return true;
    case 0x860674: fn_00860674(c); return true;
    case 0x860680: fn_00860680(c); return true;
    case 0x860685: fn_00860685(c); return true;
    case 0x860689: fn_00860689(c); return true;
    case 0x86068b: fn_0086068b(c); return true;
    case 0x860694: fn_00860694(c); return true;
    case 0x8606a0: fn_008606a0(c); return true;
    case 0x8606a6: fn_008606a6(c); return true;
    case 0x8606b2: fn_008606b2(c); return true;
    case 0x8606b8: fn_008606b8(c); return true;
    case 0x8606c9: fn_008606c9(c); return true;
    case 0x8606d5: fn_008606d5(c); return true;
    case 0x8606da: fn_008606da(c); return true;
    case 0x8606de: fn_008606de(c); return true;
    case 0x8606e0: fn_008606e0(c); return true;
    case 0x8606e9: fn_008606e9(c); return true;
    case 0x8606f5: fn_008606f5(c); return true;
    case 0x8606fb: fn_008606fb(c); return true;
    case 0x860705: fn_00860705(c); return true;
    case 0x860707: fn_00860707(c); return true;
    case 0x86070d: fn_0086070d(c); return true;
    case 0x860713: fn_00860713(c); return true;
    case 0x86073d: fn_0086073d(c); return true;
    case 0x860742: fn_00860742(c); return true;
    case 0x860744: fn_00860744(c); return true;
    case 0x860746: fn_00860746(c); return true;
    case 0x860752: fn_00860752(c); return true;
    case 0x860758: fn_00860758(c); return true;
    case 0x86076c: fn_0086076c(c); return true;
    case 0x860771: fn_00860771(c); return true;
    case 0x860773: fn_00860773(c); return true;
    case 0x860775: fn_00860775(c); return true;
    case 0x860781: fn_00860781(c); return true;
    case 0x860787: fn_00860787(c); return true;
    case 0x8607c3: fn_008607c3(c); return true;
    case 0x8607d5: fn_008607d5(c); return true;
    case 0x8607e5: fn_008607e5(c); return true;
    case 0x8607f0: fn_008607f0(c); return true;
    case 0x860804: fn_00860804(c); return true;
    case 0x860816: fn_00860816(c); return true;
    case 0x860831: fn_00860831(c); return true;
    case 0x860841: fn_00860841(c); return true;
    case 0x860849: fn_00860849(c); return true;
    case 0x86084d: fn_0086084d(c); return true;
    case 0x860851: fn_00860851(c); return true;
    case 0x860858: fn_00860858(c); return true;
    case 0x86085a: fn_0086085a(c); return true;
    case 0x86085e: fn_0086085e(c); return true;
    case 0x86086e: fn_0086086e(c); return true;
    case 0x860878: fn_00860878(c); return true;
    case 0x860882: fn_00860882(c); return true;
    case 0x860887: fn_00860887(c); return true;
    case 0x86088e: fn_0086088e(c); return true;
    case 0x860890: fn_00860890(c); return true;
    case 0x860898: fn_00860898(c); return true;
    case 0x8608a1: fn_008608a1(c); return true;
    case 0x8608a9: fn_008608a9(c); return true;
    case 0x8608b1: fn_008608b1(c); return true;
    case 0x8608b9: fn_008608b9(c); return true;
    case 0x8608c6: fn_008608c6(c); return true;
    case 0x8608cc: fn_008608cc(c); return true;
    case 0x8608d6: fn_008608d6(c); return true;
    case 0x8608e0: fn_008608e0(c); return true;
    case 0x8608e6: fn_008608e6(c); return true;
    case 0x8608ea: fn_008608ea(c); return true;
    case 0x8608ee: fn_008608ee(c); return true;
    case 0x8608f5: fn_008608f5(c); return true;
    case 0x8608ff: fn_008608ff(c); return true;
    default: return false;
    }
}
